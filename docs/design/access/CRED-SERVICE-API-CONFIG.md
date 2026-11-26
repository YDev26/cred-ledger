# 服务 API 配置（service.api）：调用方式与 adapter 边界

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 本文保留早期设计与 2026-11-14 部署记录，旧文件名、脚本位置和 live 结论仅供追溯。当前字段／调用入口见[统一契约参考](../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)，精确 Broker HTTP 语义见 [HTTP RPC](CRED-BROKER-HTTP-RPC.md)，运行实现分别核对 ServiceApi 与 Node。下文“broker 不支持代理”已被后续显式 `broker-serve --http-proxy` 入口替代，不能当作现行限制。

> 路径：`docs/design/access/CRED-SERVICE-API-CONFIG.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-SERVICE-API-CONFIG.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> 更新：2026-11-14 ｜ 读者：维护者、CC、Hermes
> 相关：[HTTP RPC](CRED-BROKER-HTTP-RPC.md) · [AI × 机器模型](CRED-AI-MACHINE-MODEL.md) · [用户说明书](../../manuals/CRED-USER-MANUAL.md) · [Hermes 回执](../../log/history/CRED-HERMES-RECEIPT-2026-11-14.md)

## 1. 一句话

调用方式存在 **service 层**，不是和 key 一起塞在 credential 里。

```text
credentials.jsonl  = secret + 归属
services.jsonl.api = 声明式调用 profile（endpoint/auth/method/path/headers/caps）
ai-bindings.jsonl  = 谁、在哪台机器、允许哪些 operation/resource
broker             = 通用 http.request 执行器
```

## 2. 为什么不是 credential

- 同一把 key 可能被多个客户端/协议使用；
- 调用方式可能随 provider 站点、消费软件、协议变化；
- credential 的职责是“值 + 归属”，不是 URL/方法策略；
- 把 endpoint/method 写进 credential 会让授权、轮换和审计都变混乱。

## 3. `service.api` 字段

| 字段 | 说明 |
|---|---|
| `endpoint_id` | 指向本 service `network.endpoints[]` 的 **HTTPS URL** 端点 |
| `auth.model` | `bearer / header / query / basic / none` |
| `auth.header` / `scheme` / `query_param` | 按 auth model 使用 |
| `allowed_methods` | 非空；GET/POST 等 |
| `allowed_path_prefixes` | **最终路径**白名单（含 endpoint base path） |
| `allowed_request_headers` | 默认 Accept / Content-Type；Authorization 等禁止 |
| `max_request_bytes` / `max_response_bytes` | 默认 256KiB / 4MiB |
| `timeout_seconds` | 默认 120，上限 300 |
| `allow_private_network` | 默认 false；broker 不支持私网/loopback/代理 |

注意：`allowed_path_prefixes` 匹配的是 **endpoint base path + 相对 path**。所以：

- DeepSeek base `https://api.deepseek.com` → `/models`、`/chat/completions`；
- SiliconFlow base `https://api.siliconflow.cn/v1` → `/v1/models`、`/v1/chat/completions`；
- DashScope base `.../compatible-mode/v1` → `/compatible-mode/v1/models`。

一个 `service.api` 只能选一个 endpoint。DeepSeek 的 `/anthropic`、GLM 的国内/国际站不能塞进同一个 api；需要时另建 service 或后续 profile。

## 4. GUI

### 4.1 服务行 → 配置 API

`services.jsonl` → 选中 service → `更多(More) → 配置 API(Configure API)`：

- 端点下拉：本 service 的 HTTPS URL endpoints；
- 认证方式：Bearer / Header / Query / Basic / None；
- Header / Scheme / Query 参数；
- 方法复选框 GET/POST/PUT/PATCH/DELETE；
- 路径前缀（一行一个）；
- 请求头（一行一个）；
- 请求/响应字节上限、超时；
- `OpenAI 兼容预设`：填 Bearer、GET+POST、`<base>/models`、`<base>/chat/completions`、Accept/Content-Type、默认 caps/timeout；
- `校验` / `保存`。

保存走 `UpsertService`：锁、备份、写后校验、`service_write` audit；不是裸 JSONL 写入。私网固定 false。

### 4.2 AI 绑定 → 授权 HTTP 凭证

`ai-bindings.jsonl` → 选中 binding → `更多 → 授权 HTTP 凭证`：

- 列出**所有 active AI 凭证**；
- 列显示 `API 已配置` / `API 未配置: code`；
- 未配置也可保存 binding，但会先警告“调用会失败”；
- 只改 binding，不签发 grant。

## 5. 什么时候需要单独 adapter

| 场景 | 方案 |
|---|---|
| HTTPS + Bearer/header/query/basic + 固定方法/路径 | 通用 `service.api`，不写 adapter |
| OpenAI-compatible chat/models | 通用 `service.api` + OpenAI 预设 |
| Tavily 必须 body `api_key` | 通用 http.request 不支持 body 注入 → 暂不配，等 adapter |
| OAuth 刷新 / mTLS / AWS SigV4 / 多 header 签名 | 单独 adapter |
| Anthropic 专用 `x-api-key` + `anthropic-version` + `/v1/messages` | 可先用 header/basic 组合验证；复杂再 adapter |
| websocket / 二进制 / 非 HTTP 协议 | 单独 adapter（类似 Git/SSH） |

本轮不引入 `api.adapter` 字段；先在 ROUND-15 brief 标注每个 provider 属于 generic 还是 needs-adapter，等第一个真实复杂 provider 再加。

## 6. 当前 live

- `svc-deepseek`：**rev=2，已配置 `api`**；`ep-deepseek-api`，GET `/models` + POST `/chat/completions`，Bearer，private=false；**2026-11-14 真实 `GET /models` 与 `POST /chat/completions` pilot 均 PASS**（200，无 key 泄漏，已 revoke）。
- `svc-dashscope`：rev=3，窄 `GET /compatible-mode/v1/models`；ROUND-14 真实调用在 WinHTTP 层 timeout，未通过；不要把 timeout 归因于 provider 或放宽策略。
- `svc-siliconflow` / `svc-zhipu-glm` / `svc-tavily`：Hermes 已确认可用，但本轮未写 live；需要时用配置器配。
- `svc-qwen-tokenplan`：chat 403 未购买，暂不配。
- `svc-beeapi`：rev=3，已配置 `api`（`/v1/models` + `/v1/responses`）；gateway 经 SOCKS5 `192.0.2.14:1080` 出境，Codex 实测 PASS。broker 仍默认直连；代理是 gateway route 选项。

`service.api` 在 broker 所在机器执行；broker 当前不走代理。`127.0.0.1:4000` 是客户端/自研代理，不是 broker egress；不要写进 `service.api`。调用方可用 `scripts/broker-http.ps1` 直接发 broker 请求，不必自己拼 signed JSON；详细记录见 [ROUND-15](../../log/history/CRED-ROUND-15-SERVICE-API-2026-11-14.md)。

## 7. ROUND-15

请求文档在（仓库外）：

`D:\Projects\_briefs\凭证管理器\ROUND-15-service-api配置-给Hermes.md`

Hermes 返回 provider/软件配置表与真/假 key 探测后，CC 先审，再只给 DeepSeek 配 `GET /models` 做下一次 pilot。
