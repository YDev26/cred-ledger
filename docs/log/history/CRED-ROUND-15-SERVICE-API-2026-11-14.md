# ROUND-15：service.api 配置落地（DeepSeek）+ 台式 broker 无代理边界

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

> 更新：2026-11-14 ｜ 读者：维护者、CC、Hermes
> 依据：`_briefs/凭证管理器/ROUND-15-回执-service-api配置-给CC.md`（Hermes 只读探测，不含 secret）
> 相关：[服务 API 配置](../../design/access/CRED-SERVICE-API-CONFIG.md) · [Broker HTTP RPC](../../design/access/CRED-BROKER-HTTP-RPC.md) · [当前交接](CRED-HANDOFF-2026-11-14.md)

## 1. 已落地

| service | 结果 | 说明 |
| --- | --- | --- |
| `svc-deepseek` | **rev=2，已配置 `api`** | canonical `ep-deepseek-api`；GET `/models`、POST `/chat/completions`；Bearer；private=false |
| `svc-dashscope` | 保持 rev=3 窄策略 | 只 GET `/compatible-mode/v1/models`；chat 429 限流，不扩 |
| `svc-siliconflow` | 未配置（可用） | 文档/探测确认 Bearer + `/v1/models`、`/v1/chat/completions` |
| `svc-zhipu-glm` | 未配置（可用） | canonical 国内站 `ep-zhipu-cn`；另一站保留不选 |
| `svc-tavily` | 未配置（可用） | 官方支持 Bearer；不需要 body-key adapter |
| `svc-qwen-tokenplan` | **暂不配置** | 列模型 200，chat 403 `AccessDenied.Unpurchased` |
| `svc-beeapi` | **暂不配置** | 国内 DNS 污染，必须经首尔代理；台式 broker 无代理 |

DeepSeek 写入备份：

`D:\Backup\creds-snapshots\2026-11-14T11-39-04Z-39692-service-upsert\services.jsonl`

## 2. 代理边界

- `service.api` 是 **台式 broker** 的声明式调用配置；broker 的 `CredHttpTransport` 当前 **不支持代理**。
- Codex 的 `127.0.0.1:4000` 是客户端/自研代理，不是 broker 的 egress。
- 需要代理的 provider（当前 `svc-beeapi`）在 broker 代理能力/自研代理接驳前不配置。
- 服务 API 配置窗口已加提示：“service.api 在 broker 所在机器执行；broker 当前不走代理。”

## 3. DeepSeek 配置

```json
{
  "endpoint_id": "ep-deepseek-api",
  "auth": {"model": "bearer", "header": "Authorization", "scheme": "Bearer"},
  "allowed_methods": ["GET", "POST"],
  "allowed_path_prefixes": ["/models", "/chat/completions"],
  "allowed_request_headers": ["Content-Type", "Accept"],
  "max_request_bytes": 262144,
  "max_response_bytes": 4194304,
  "timeout_seconds": 120,
  "allow_private_network": false
}
```

未配置 `/anthropic`：`api.endpoint_id` 只能一个；以后另建 service/profile，用 `x-api-key` + `anthropic-version` + `/anthropic/v1/messages`。

## 4. DS pilot 结果：PASS

- binding `bind-hermes-host-a-01` rev=3，`operation_ids=http.request`，`resource_ids` 含 `deepseek-host-a`；
- grant：
  - `grant-ai-bind-hermes-host-a-01-deepseek-host-a-38628dc7c8`
  - `event_id=ev-apply-issue-1794656662231-0`
  - 只允许 `http.request`，1 小时有效；
- broker 调 `GET https://api.deepseek.com/models`：
  - **HTTP 200**，802 bytes，172 ms；
  - 返回模型列表（`deepseek-flash`、`deepseek-v4-pro` 等）；
  - 响应不含 key；audit 记录 method/path/status/bytes，不记录 body/secret；
- revoke：`ev-ds-revoke-1`；同一请求新 `request_id` 返回 `grant_revoked`；
- broker 已停止；binding、`svc-deepseek.api`、auth_key 保留；没有 active grant；
- `folder-check` 0 errors / 8 warnings。

这说明 **AI → broker → grant → service.api → 注入 DeepSeek key → GET /models → 返回结果** 的真实链路已打通。DashScope 的 timeout 是 DashScope/该次 transport 的独立问题，不再阻塞 DeepSeek。

### 4.1 Chat POST 也 PASS

- grant：`grant-ai-bind-hermes-host-a-01-deepseek-host-a-79b502c77c`
  - `event_id=ev-apply-issue-1794656872238-0`
  - 仍只允许 `http.request`，1 小时；
- `POST https://api.deepseek.com/chat/completions`
  - body：`{"model":"deepseek-flash","messages":[{"role":"user","content":"ping"}],"max_tokens":1,"stream":false}`
  - **HTTP 200**，531 bytes，359 ms；
  - 返回 `object=chat.completion`、`model=deepseek-flash`、`choices[0].message`；
  - `usage.completion_tokens=1`；因 `max_tokens=1`，`finish_reason=length`，content 为空（reasoning token 占满），属预期；
  - 响应不含 key；audit 只记 method/path/status/bytes；
- revoke：`ev-ds-chat-revoke-1`；新 request_id 返回 `grant_revoked`；
- broker 已停止，无 active grant；binding/service.api/auth_key 保留。

### 4.2 稳定客户端脚本也 PASS

`scripts/broker-http.ps1`（内部构建 request → broker-sign → broker-call → 清理临时文件）：

- GET `/models`：PASS；
- POST `/chat/completions`（`deepseek-flash`，1 token）：PASS；
- 输出只有 broker JSON，不打印 key/signed 路径；
- revoke 后脚本返回 `grant_revoked`（exit 12）；
- broker 已停止，无 active grant。

这是后续 `cred broker-http` C++ 命令或 daemon 的行为基线；本轮不引入 daemon/自启。

### 4.3 目标软件接驳 v0

- `scripts/cred-gateway.mjs`：direct route 占位 key → CredLedger secret → DeepSeek；GET `/models`、POST `/chat/completions` 实测 PASS。
- Codex 0.135 只接受 Responses；使用现有 MIT `codex-bridge` 做 Responses→Chat：
  - Codex → 网关 4010 `/cred/codex`（检查 ai-hermes + binding + grant + model）
  - → codex-bridge 4000（真实 key 只在子进程环境）
  - → DeepSeek
  - `scripts/run-codex-bridge.ps1` 从 CredLedger 取 key；`scripts/configure-codex.ps1` 生成占位 auth；`codex exec "say hi"` PASS。
- grant constraints 已加 `models`；gateway 调 `grant-check --model` 校验；撤销 grant 后 403，不回落。
- broker 新增 `--http-proxy`，默认直连；CloudConnectivity 可作 egress。
- opencode 未安装，配置适配器下一阶段。
- 详细拓扑/边界：[API 网关](../../design/access/CRED-API-GATEWAY.md)。

## 5. 未做

- 不配置 BeeAPI（代理）、Qwen（403）、DeepSeek Anthropic 口；
- 不给 broker 增加代理，不接 `127.0.0.1:4000`；
- 不做 4b/daemon/自启。
