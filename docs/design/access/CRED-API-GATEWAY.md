# API 网关 / 目标软件接驳（2026-11-14）

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 历史设计与当日部署证据保留。当前只有 Node 后端，代理配置为修订 JSONL；旧 JSON、路径、工具版本和 PASS 不代表当前状态。现行格式／调用见[统一契约参考](../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)、[Proxy 手册](../../manuals/CRED-JSONL-PROXY-GIT.md)和[AI 接入](../../manuals/CRED-AI-INTEGRATION.md)；不要照下文历史命令直接部署。

> 当前配置已改为实际v3修订JSONL，只有Node代理后端；本页旧JSON、旧路径及Native条目保留历史，不作为新部署指令。使用与离线适配见[Proxy/Git实际配置](../../manuals/CRED-JSONL-PROXY-GIT.md)。

> OPT-01：下文机器路径、安装配置和供应商实测是原日期的历史记录，本批未读取或复验。当前能力由合成测试与源码核对；本页描述 Node 的独立实现，不能套用 Native 的限制、proxy 语法、审计门槛或 F2 Broker 证据规则。当前入口见[AI 接入](../../manuals/CRED-AI-INTEGRATION.md)；[配置来源表](../engineering/CRED-CONFIGURATION-OWNERSHIP.md)记录实际默认和差异。后续读取观察撤销才拒绝，不保证终止已发送请求。

> 路径：`docs/design/access/CRED-API-GATEWAY.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-API-GATEWAY.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> 读者：维护者、CC、Hermes ｜ 状态：v0 原型（Codex + BeeAPI 已实测）
> **目标架构已冻结：** 原生端点进 CredLedger，Node gateway / SOCKS5 / codex-bridge 退为原型。见 [目标架构](../engineering/CRED-TARGET-ARCHITECTURE.md)。
> 相关：[服务 API 配置](CRED-SERVICE-API-CONFIG.md) · [Broker HTTP RPC](CRED-BROKER-HTTP-RPC.md) · [ROUND-15](../../log/history/CRED-ROUND-15-SERVICE-API-2026-11-14.md)

> 2026-11-16 修复分支：H1–H5/UX-A 与 M1–M5 已完成合成验证，真实接驳仍待 维护者。鉴权 route 要求有效契约目录、active identity/binding/device、有效 profile/scope/expiry、当前 placement 与模型范围；每请求复用 `cred placement-check`。资源版本始终取当前凭证 rev，route.resource_revision 不再覆盖。客户端 query 全部拒绝；model 必须是 1–160 个可打印 ASCII 标识，不含空白、控制字符或 `?=&*`。旧 binding/模型兼容性需 维护者 核对，不自动迁移。详见 [续做回执](../../log/history/CRED-ROUND-29-FOLLOWUP-RECEIPT.md)。

## 1. 三个层次别混

| 层 | 作用 | 当前实现 |
| --- | --- | --- |
| 网络代理 | 把流量送到直连/首尔出口 | CloudConnectivity / mihomo `127.0.0.1:7890` |
| API 网关 | 目标软件用占位 key + localhost base_url；网关按 route 注入真实 key | Node 4010 保留；可选 [原生 Responses 4011 v0](CRED-NATIVE-ENDPOINT.md)，合成验证 |
| 目标软件适配器 | 写 Codex/opencode 的 base_url/占位 key，不写真实 key | Codex 已做；opencode 适配器与草案已做，live 待 维护者 |
| broker 客户端 | AI 主动发 `http.request`，一次一请求 | `scripts/setup/broker-http.ps1` |

`service.api` 是 **broker/网关** 的出站策略，不是网络代理，也不是目标软件配置。

## 2. API 网关 v0

启动：

```powershell
node src/adapters/gateway/cred-gateway.mjs --config D:\secure\cred-gateway.json
```

配置（不含真实 key）：

```json
{
  "listen": "127.0.0.1:4010",
  "folder": "D:\\Backup\\creds",
  "audit": "D:\\Backup\\creds-audit\\gateway-audit.jsonl",
  "routes": [{
    "name": "deepseek",
    "prefix": "/cred/deepseek",
    "service_id": "svc-deepseek",
    "credential_id": "deepseek-host-a",
    "placeholder": "cred-local-deepseek"
  }]
}
```

目标软件使用：

```text
base_url = http://127.0.0.1:4010/cred/deepseek
Authorization: Bearer cred-local-deepseek
```

网关行为：

- 只接受匹配 placeholder 的请求；
- 读取最新 active credential / service.api；
- 校验 method/path；
- 注入真实 Bearer/header/query/basic；
- 流式转发上游响应；
- audit 记录 route/service/credential/method/path/status/bytes，不写 body/key；
- 无回落直连。

已实测：

- `GET /cred/deepseek/models` → 200；
- `POST /cred/deepseek/chat/completions`（`deepseek-flash`，1 token）→ 200；
- gateway audit 无 key/body。

## 3. Codex 接驳（BeeAPI，已 PASS）

Codex CLI 0.135 只接受 OpenAI Responses API。BeeAPI 原生支持 Responses，所以**去掉 codex-bridge**，gateway 直接注入 key 并经首尔 SOCKS5 出境：

```text
Codex
  → gateway 127.0.0.1:4010/cred/codex
     placeholder: cred-local-codex
     enforce: ai-codex + bind-codex-host-a-01 + grant(models)
  → SOCKS5 192.0.2.14:1080
  → beeapi.ai/v1/responses
```

- `svc-beeapi` rev=3：`/v1/models` + `/v1/responses`，Bearer；
- `credential=beeapi-shared`（host-a placement 已存在）；
- 真实 key 只在台式 gateway 内存；不复制到首尔；
- Codex 配置：[configure-codex.ps1](../../../scripts/setup/configure-codex.ps1)
  - 2026-11-14 起用默认 home `C:\Users\ExampleUser\.codex`（“甲”方案，用户级 `CODEX_HOME` 已移除）；VSCode 扩展只读 `CODEX_HOME`/默认 home，默认 home 对任何启动方式都生效；
  - `base_url=http://127.0.0.1:4010/cred/codex`（不带 `/v1`）、`wire_api=responses`；
  - auth.json 只放 `cred-local-codex`；
  - `D:\secure\codex-cred` 保留为休眠占位副本，不再被读取。

实测：

```text
codex exec "say ok" -> ok
```

- 模型 `gpt-6-sol`；BeeAPI 探测列表还包括 `gpt-6.1-sol`、`gpt-5.6-sol`、`gpt-6-astra`、`codex-auto-review`；
- grant constraints `models` 覆盖这些模型；
- gateway audit：`subject_id=ai-codex`、`binding_id=bind-codex-host-a-01`、`POST /v1/responses` 200、136753 bytes；
- 撤销 grant 后 403，不回落；
- Codex 配置/认证里没有真实 key。

### 3.1 DeepSeek 回退

DeepSeek 仍需 Responses→Chat 翻译，保留 `D:\Projects\AI_Projects\codex-bridge` 与 `run-codex-bridge.ps1` 作为回退；BeeAPI 主路径不使用它。

## 4. broker 显式代理

`cred broker-serve --http-proxy 127.0.0.1:7890`：

- 默认空 = 直连；
- 非空时 WinHTTP 使用 `WINHTTP_ACCESS_TYPE_NAMED_PROXY`；
- 不读取系统代理、不改 TLS/授权；
- 用于让 broker 经 CloudConnectivity 出口访问国际站（BeeAPI 等）；
- 语法是 **`host:port`**（如 `127.0.0.1:7890`），不要带 `http://` 前缀；
- 代理项目回执里提到的 `--http-proxy http://127.0.0.1:7890` 不适用于本 CLI；Node gateway 的 `route.proxy` 目前只实现 SOCKS5，尚无 HTTP 代理分支。模型路径继续走现有 `socks5h://192.0.2.14:1080`。

## 5. opencode

Hermes 已安装 opencode 1.19.5，并安装 VSCode 扩展 `sst-dev.opencode`；配置路径/字段见 ROUND-16 回执。CC 尚未写 `opencode.json` 和 `/cred/opencode` route；下一步按真实 schema 接 gateway（placeholder + gateway base URL）。

## 6. 安全边界

- **direct 路由**（如 `/cred/deepseek`）v0 不检查 grants；route + placeholder + active credential 是准入条件；
- **proxy/codex 路由**（`/cred/codex`）会检查 ai-identity + binding + grant + model；
- 同一 Windows 用户下，AI 仍可读 `D:\Backup\creds`、keys、配置；
- 网关/适配器只保证**真实 key 不进入 AI 上下文/目标软件配置/日志**；
- 真正的边界仍是 4b（独立账号/ACL/受保护 IPC），本轮未做；
- placeholder 不是安全凭证，只是路由键；不要把它当密码复用。
# ROUND-29 opencode 接驳

`examples/opencode-draft.json` 是合成身份/binding/route 设计，路由 `/cred/opencode` 使用现有 Node 的 identity → binding/run/device → `grant-check --model` → service.api 链，不新增绕过授权的入口。客户端 baseURL 使用 `/cred/opencode/v1`，由 OpenAI-compatible SDK 附加 `/chat/completions`；服务策略必须显式允许最终 `/v1/chat/completions`，模型须同时在 route/grant 的上限内。`GET /models` 仍可能因 model 为空而被拒绝，适配器静态声明模型，不放宽模型检查。

运行 `node scripts/setup/configure-opencode.mjs --target <绝对临时路径>/opencode.json` 查看仅含 placeholder 的 provider 预览，再按输出快照加 `--apply --expected <sha256或absent> --confirm`；已有文件保留其他设置并备份，冲突拒绝覆盖。合成测试：`node tests/integration/opencode_adapter_tests.mjs`。不自动编辑 Gateway live 配置、身份、binding 或 grants，不代表真实 opencode 请求验收。

