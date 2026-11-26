# Broker HTTP RPC：受授权的 HTTPS 调用

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 文件版号：v2 · 状态：当前 Windows 命名管道 `http.request` 协议 · 来源：Broker HTTP生产代码及现有回执；核对日期2026-11-26。包含流式脱敏与模型／资源上限检查；不等同于 Node HTTP 中转。接入选择见[程序接入](../../manuals/CRED-AI-INTEGRATION.md)，实际验证与限制见 [STATUS](../../log/STATUS.md)。
> 相关：[Broker v0](CRED-BROKER-v0.md) · [数据模型](../data/CRED-DATA-MODEL-v3.md) · [网络模型](../data/CRED-NETWORK-MODEL.md) · [授权边界](CRED-AUTH-BOUNDARY.md)

## 1. 它解决什么

客户端通过固定操作使用 API 凭证，由可信 Broker 读取密钥并构造请求：

```text
AI -> broker（命名管道 + run 认证）
   -> 校验 binding / grant / credential / service
   -> broker 自己加载 key
   -> broker 请求上游 API
   -> 只把 status / body / 流式 chunks 返回给 AI
```

AI 看到的是“调用结果”，不是 `secret`。

命名管道不是 OS 隔离边界：具有文件权限的同用户进程仍能读取凭证集合和 `auth_key`。该接口负责：

- 不把上游 key 作为接口输出，并按已知秘密模式处理响应；调用方仍须避免自行把秘密放入输入或日志；
- 把 API 使用限制在固定 service / endpoint / method / path；
- 每次请求检查 grant 并按现有路径尝试 audit；Broker 的 append 失败不形成可靠送达承诺；
- 保持固定的签名、授权、请求装配与结果协议。产品另有 Node 中转和原生账号／ACL模块，三者不共享完全相同的认证或传输实现。

## 2. 通用到什么程度

### 2.1 通用

service 策略可描述下列 HTTPS 交换，但模型受限时还必须满足 F2 的可验证模型契约：

```text
HTTPS base URL + method + path + query + headers + body + auth 方式
```

就可以复用同一条 `http.request` 路径，不需要为每个供应商写 C++。例如：

- GLM / DeepSeek / OpenAI-compatible：`POST /chat/completions`，`Authorization: Bearer`；
- 搜索 API：`GET /search`，`x-api-key`；
- 某些云 API：header/query/basic auth。

### 2.2 不通用

- SSH / 数据库 / SMTP / 二进制启动器：需要各自 adapter；
- 不能配置 base URL 的软件：需要本地代理端口或启动器；
- OAuth 刷新、mTLS、AWS SigV4、多 header 组合、请求体流式、websocket：第一版不做；
- 任意 URL / 任意 shell：永远不做。

### 2.3 两种形态

| 形态 | 适用 | 状态 |
| --- | --- | --- |
| RPC `http.request` | AI 工具调用、每次请求走 broker | 已有实现，F1/F2 合成回归 |
| 本地中转端口 | SDK/软件使用 `base_url` + placeholder | 当前仅保留 Node；地址来自所选 JSONL 的 `listen`，新建示例为 4011，无固定 4010 |

Node 的使用形态如下；当前配置与启停见 [Proxy/Git 手册](../../manuals/CRED-JSONL-PROXY-GIT.md)。它不把每个 HTTP 请求转换成命名管道 Broker 请求：

```text
软件 -> http://127.0.0.1:PORT/<service-path>
     -> proxy token（不是真实 key）
     -> Node 中转校验路由并注入真实 auth
     -> 上游 API
```

Native HTTP 重复后端和 `--native-config` 已移除；不能按历史 Native 文档新建部署。Node 的虚拟密钥、路由身份和 grant-check 与 Broker HMAC/run 防重放不同，不宣称两个入口策略完全等价。

## 3. 数据模型

### 3.1 服务集合的 `api` 对象

GUI 路径：服务集合的记录 → `更多 → 配置 API`；当前标准文件为 `L2-Services.jsonl`，凭证集合为 `L0_1-Credentials.jsonl`／`L0_2-ServiceKeys.jsonl`，绑定为 `L4_2-ExecutionBindings.jsonl`。下面的 services／credentials／ai-bindings 指实体职责，不要求旧文件名；字段说明和 OpenAI 预设见 [服务 API 配置](CRED-SERVICE-API-CONFIG.md)。以下 JSON 是底层契约。

不要把新字段塞进现有 `auth_model`；`auth_model` 仍表示人工登录模型。API 使用独立对象：

```json
{
  "id": "svc-glm",
  "name": "GLM",
  "kind": "ai",
  "category": "ai",
  "api": {
    "endpoint_id": "ep-glm-api",
    "auth": {
      "model": "bearer",
      "header": "Authorization",
      "scheme": "Bearer"
    },
    "allowed_methods": ["POST"],
    "allowed_path_prefixes": ["/api/paas/v4/chat/completions"],
    "allowed_request_headers": ["Content-Type", "Accept"],
    "max_request_bytes": 262144,
    "max_response_bytes": 4194304,
    "timeout_seconds": 120,
    "allow_private_network": false
  },
  "network": {
    "endpoints": [{
      "id": "ep-glm-api",
      "kind": "url",
      "label": "API",
      "url": "https://open.bigmodel.cn/api/paas/v4",
      "host": "open.bigmodel.cn",
      "scheme": "https",
      "port": 443
    }]
  },
  "state": "active"
}
```

规则：

- `api.endpoint_id` 必须精确指向本 service 的 `network.endpoints[]` 一项；
- endpoint 必须 `kind=url`、HTTPS、无 userinfo/query/fragment；
- `allowed_methods` / `allowed_path_prefixes` 必须显式配置；
- `allowed_path_prefixes` 匹配**最终路径**（endpoint base path + 请求相对 path），按路径段边界；
- `allow_private_network=false` 时按主机文本拒绝 localhost 及已识别的私网／链路本地／Tailscale IP；不是 DNS 解析结果的 IP 固定或完整 SSRF 保证；
- `auth.model`：`bearer`、`header`、`query`、`basic`、`none`。
- 默认请求体 262144 字节、响应体 4194304 字节、超时 120 秒；实现上限分别为 1 MiB、16 MiB、300 秒。未配置请求头白名单时使用 Content-Type／Accept。非流式返回还受 512 KiB 上限约束；这些是 Broker C++ 规则，不推定 Node 相同。

### 3.2 凭证集合

- `secret` 存 API key/token；
- `service_id` 必须指向 active service；
- `host` 可选；非空时必须与 endpoint host 一致；
- `username` 只有 `basic` 必填；
- `ssh_key`-only credential 不能用于 HTTP。

### 3.3 ai-bindings / grants

- binding 的 `operation_ids` 加 `http.request`；
- GUI 快捷方式：`ai-bindings` 行 → `更多 → 授权 HTTP 凭证`，选一个已配置 `service.api` 的凭证；保存会自动追加 `http.request` 和该凭证到 `resource_ids`，不需要手写数组；
- 已认证 binding 的 scope 必须为 explicit 或 placed；explicit 的 resource_ids 必须非空且含 credential，空列表返回 binding_resource_invalid。placed 的非空列表仍为上限，并要求实际 placement；scope 缺失／非法拒绝，不自动修补数据；
- grant 仍是 `resource_type=credential`、`actions=["proxy_exec"]`、`operation_ids` 含 `http.request`；
- grant 的 `resource_revision` 绑定 credential rev；时间/撤销/节点照旧。

## 4. RPC 协议

### 4.1 请求

`input` 不允许 `service_id` / `endpoint_id` / `url` / `host`；service 从 credential 推导：

```json
{
  "method": "POST",
  "path": "chat/completions",
  "query": {"api-version": "2024-06-01"},
  "headers": {"Content-Type": "application/json", "Accept": "text/event-stream"},
  "body": "{\"model\":\"glm-4\",\"messages\":[{\"role\":\"user\",\"content\":\"hello\"}]}",
  "stream": false
}
```

- `path` 是**相对路径**，不以 `/` 开头；不允许 `?`/`#`/`\`/`..`/encoded dot/slash；
- `body` 与 `body_b64` 二选一；`body_b64` 用于二进制；
- `headers` 只能在 `allowed_request_headers`；`Authorization/Cookie/Host/Content-Length` 等禁止；
- `stream=true` 使用流式响应。
- F2 仅从签名原始 body/body_b64 解码模型，不接受新 caller model 字段。支持证据为 POST 相对 responses、chat/completions、completions、embeddings，无 query，只含 Content-Type/Accept 约定头；JSON object 必须无重复键（含嵌套），深度有界，model 为合法标识。空 body／缺 model 为 Missing，未知路径／媒体类型／额外头等为 Opaque；无效 JSON／model 返回 http_model_invalid。
- binding 或匹配 grant 有模型限制时，Missing/Opaque 不能放行；两层均不限模型才可能继续原 service 检查。Known 缺 Content-Type 时只在派生 input 补 application/json，原签名请求和 body 字节不变。builder 后有限模型请求再验证 POST、原 body、无 query、唯一 JSON Content-Type、identity 编码及限定头；service auth 注入不能绕过，query auth／未知自定义 auth header 会拒绝。

### 4.2 非流式响应

```json
{
  "request_id": "req-1",
  "allow": true,
  "code": "allow",
  "exit_code": 0,
  "grant_id": "g1",
  "event_id": "e1",
  "message": "grant matched",
  "output": {
    "operation": "http.request",
    "status": 200,
    "headers": {"content-type": "application/json"},
    "body": "...",
    "truncated": false
  }
}
```

- 上游 4xx/5xx 仍是完成的 HTTP 交换：`allow=true`，返回 status/body；
- 非流式 body 上限约 512 KiB；超过返回 `response_too_large`，提示用 stream；
- 网络/校验失败才是 broker deny。

### 4.3 流式响应

同一 message-mode 管道多条 JSON frame：

```jsonl
{"type":"start","protocol":"cred-http-stream-v1","request_id":"req-1","allow":true,"status":200,"headers":{"content-type":"text/event-stream"}}
{"type":"chunk","request_id":"req-1","seq":0,"encoding":"base64","data":"ZGF0YTog..."}
{"type":"end","request_id":"req-1","bytes":12345,"truncated":false}
```

错误终止：

```json
{"type":"error","request_id":"req-1","allow":false,"code":"timeout","exit_code":13,"message":"..."}
```

- F1 在 base64 前做有界跨字节块脱敏：raw secret，以及 query auth 的 URL 编码或 basic auth 的 base64(user:secret)；去重后的模式总长度最多 64 KiB。重叠／相邻匹配合并。chunk 边界及个数可能变化，seq 是输出帧序号，不等于 transport 块；正常 EOF 才 flush 未决尾部。
- end.bytes 是 cap 内接受的原始输入字节，不能当成脱敏后输出长度或远端消费量；end 只用于完整成功。超限／truncated／abort／异常丢弃未决尾部并返回固定安全错误；sink 失败不再写终帧，客户端缺 end 必须当成不完整。初始化容量超限在发 start／调用 transport 前返回 redaction_unavailable；
- chunk 一律 base64；避免二进制/UTF-8 边界；
- `broker-call --stream` 解码数据写 stdout，元数据写 stderr；`--timeout-ms` 在该模式仅控制忙管道等待，不是整个流的读取超时；
- `--frames` 输出 NDJSON frame，便于调试；
- 认证/binding/grant/credential/service/input 与脱敏初始化全部通过前不发 start/chunk；前置失败可返回普通 deny JSON。CLI在首个流帧前识别普通响应并透传其exit_code；收到流帧后不接受普通响应，仍要求流式终态。消费方也应区分这两种结果。

### 4.4 稳定客户端脚本

包装脚本构造请求、签名并立即调用，不提供 dry-run；仅在目标 Broker、凭证和网络请求已获准时执行。`-Folder` 和 `-Cred` 必填，`-ResourceRevision` 应明确填写当前凭证修订，不能盲用默认1。以下为占位示例：

```powershell
# GET /models
.\scripts\setup\broker-http.ps1 `
  -Folder D:/synthetic/creds -Cred D:/synthetic/bin/cred.exe `
  -SubjectId synthetic-ai -RunId synthetic-run -Node synthetic-node `
  -Credential synthetic-key -ResourceRevision 1 -Method GET -Path models

# POST /chat/completions
.\scripts\setup\broker-http.ps1 `
  -Folder D:/synthetic/creds -Cred D:/synthetic/bin/cred.exe `
  -SubjectId synthetic-ai -RunId synthetic-run -Node synthetic-node `
  -Credential synthetic-key -ResourceRevision 1 -Method POST -Path chat/completions `
  -BodyFile D:/synthetic/chat-body.json
```

- 脚本内部构建 request、写临时文件、调用 `broker-sign` 和 `broker-call`，最后清理临时文件；清理不等于磁盘安全擦除；
- 只输出 broker 的 JSON/流；不打印 key、不打印 signed 路径；
- `-BodyFile` 与 `-BodyStdin` 二选一；`-Stream` / `-Frames` 支持流式；
- 退出码透传 `broker-call`：通常0完成、2 usage/不可用、11默认拒绝、12授权失效、13认证／传输失败；流式前置拒绝按第4.3节交付普通响应；
- 仍要求 broker 在跑、binding 有 `http.request`、grant 有效、`service.api` 已配置。
- `-Pipe` 和 `-BrokerId` 分别指定通信管道与签名 audience，均默认 `CredLedgerBroker`；改管道名不自动改 audience。脚本仅支持 GET/POST/PUT/PATCH/DELETE 与有限头部，不覆盖底层 RPC 的所有输入能力。
- GET models 只有在 binding 与匹配 grant 都不限制模型时才可能继续通过；它不能证明某个模型获得授权。

## 5. 历史 C1 教程（供应商、路径与时间仅为当时示例）

本节保留历史设计来源，不直接执行到真实环境；其中 GET models 在 F2 模型受限授权下不具备模型证据。当前可复现的纯合成成功／拒绝例在[AI 接入](../../manuals/CRED-AI-INTEGRATION.md)，历史 key 占位不能换成真实值提交。

2026-11-14 的 DeepSeek models／chat 调用记录及 DashScope 超时见 [ROUND-15](../../log/history/CRED-ROUND-15-SERVICE-API-2026-11-14.md)、[ROUND-14](../../log/history/CRED-ROUND-14-AI-PILOT-2026-11-14.md)。这些只证明当日场景，不表示当前 provider 健康或当前版本已实测。

### 第 1 步：AI 提议 service 元数据（不含 key）

AI 可以生成上面的 `services.jsonl` 片段；你审核：

- endpoint 是否真的是官方 API；
- auth model 是否正确（GLM OpenAI-compatible 通常 `bearer`）；
- 允许的 method/path 是否够窄。

审核后在 GUI 的 `services` 集合新增/编辑。**AI 不写 secret。**

### 第 2 步：你人工新增 credential

在 GUI 的 `credentials` 集合新增：

```json
{
  "id": "cred-glm",
  "kind": "api_key",
  "category": "ai",
  "service_id": "svc-glm",
  "host": "open.bigmodel.cn",
  "secret": "<key>",
  "state": "active"
}
```

不要把 key 发到聊天、脚本、文档或 Git。

### 第 3 步：binding

在 `ai-bindings` 中给目标 AI 加/改一条：

```json
{
  "id": "bind-glm-host-a",
  "ai_id": "ai-glm",
  "device_id": "host-a-01",
  "profile": "use_only",
  "scope": "explicit",
  "resource_ids": ["cred-glm"],
  "run_id": "glm-run-20261114-1",
  "operation_ids": ["http.request"],
  "expires_at": "2026-11-14T18:00:00Z",
  "state": "active"
}
```

同时确认 AI 身份：

- `auth_key` 已设置；
- `allowed_devices` 含当前节点；
- `capabilities` 含 `proxy_exec`。

### 第 4 步：grant

用 `ai-plan` 生成草案（固定 `--now`），或手写：

```json
{
  "actions": ["proxy_exec"],
  "resource_type": "credential",
  "resource_id": "cred-glm",
  "constraints": {
    "online_required": true,
    "operation_ids": ["http.request"],
    "resource_revision": "<cred-glm 的 rev>"
  }
}
```

签发仍走 `grant-issue` / `apply-ai-plan.mjs`；测试后 revoke。

### 第 5 步：启动 broker

```powershell
.\cred.exe broker-serve --grants D:\Backup\creds\grants.jsonl `
  --folder D:\Backup\creds --run-auth `
  --authority-id host-a --authority-epoch 1 `
  --pipe CredLedgerBroker
```

### 第 6 步：写请求并签名

`request.json`：

```json
{
  "request_id": "req-glm-1",
  "run_id": "glm-run-20261114-1",
  "subject_type": "ai",
  "subject_id": "ai-glm",
  "execution_node_id": "host-a-01",
  "resource_type": "credential",
  "resource_id": "cred-glm",
  "action": "proxy_exec",
  "operation_id": "http.request",
  "resource_revision": "<cred-glm 的 rev>",
  "input": {
    "method": "POST",
    "path": "chat/completions",
    "headers": {"Content-Type": "application/json"},
    "body": "{\"model\":\"glm-4\",\"messages\":[{\"role\":\"user\",\"content\":\"hello\"}]}",
    "stream": false
  }
}
```

```powershell
.\cred.exe broker-sign --folder D:\Backup\creds `
  --request request.json --out signed.json
.\cred.exe broker-call --pipe CredLedgerBroker --request signed.json
```

### 第 7 步：流式

把未签名请求的 `stream` 改成 `true` 并更换 `request_id`，重新运行 `broker-sign` 生成带新 nonce 的签名请求，再调用；不能修改已经签名的正文，签名器不会自动更换 request_id：

```powershell
.\cred.exe broker-call --pipe CredLedgerBroker --request signed.json --stream
```

stdout 是解码后的 SSE/数据；stderr 是 start/end 元数据。

### 第 8 步：检查与撤销

- 检查响应 status/body；
- 按当前审计目录配置检查 `audit.jsonl` 的 service/method/path/status/bytes；旧机器路径不是默认值；
- 检查 grants 只读 tab；
- 测试后 `grant-revoke`，停止 broker。

## 6. 实现逻辑

1. **B2 run 认证**：校验 `auth` HMAC、nonce/request_id 防重放、AI 身份、设备、capability、binding、run/TTL。
2. **模型与 binding 上限**：认证之后用同次 FolderLoad 的已选 binding，检查 explicit/placed、资源／模型／placement；模型来自签名 body 的 Known/Missing/Opaque 证据，不重新选择另一个 binding。
3. **grant**：原 evaluator 检查 subject/run/node/resource/action/operation/revision/时间/撤销及提取的模型，默认拒绝；策略前置拒绝仍消耗原 replay 状态。
4. **credential**：active、secret、service_id、rev、placement；host 非空时匹配 endpoint。
5. **service.api**：endpoint、HTTPS、auth model、method/path/header/caps/timeout/私网开关。
6. **输入**：相对 path、method、query、headers、body/body_b64、stream；拒绝 service/endpoint/URL 自选。
7. **注入 auth**：
   - bearer → `Authorization: Bearer <secret>`
   - header → `<header>: [scheme ]<secret>`
   - query → `<param>=<percent-encoded secret>`
   - basic → `Authorization: Basic base64(user:secret)`
   - none → 不注入
8. **最终发送门槛与 HTTP**：有限模型请求在 builder 后验证 wire 形式；WinHTTP HTTPS-only；禁重定向、默认不用系统代理，可显式外部 HTTP proxy；TLS 1.2+；总 deadline；请求/响应/头/帧上限。
9. **返回**：非流式 status/body；流式 start/chunk/end；响应体脱敏 raw/base64/urlencoded secret。
10. **audit**：service/method/path/status/bytes/duration/request/run/grant/event；不写 body/query/headers/secret。

## 7. 错误码

| code | 含义 |
| --- | --- |
| `service_not_found` / `service_api_missing` / `service_api_invalid` / `service_endpoint_missing` | service/endpoint 配置问题 |
| `private_network_denied` | 私网 endpoint 未显式允许 |
| `unsupported_auth` | auth model 不支持 |
| `credential_not_found` / `credential_inactive` / `secret_missing` | credential 问题 |
| `binding_resource_denied` | resource 不在 binding.resource_ids |
| `binding_scope_invalid` / `binding_resource_invalid` / `binding_model_invalid` | binding 范围或集合声明无效 |
| `binding_model_required` / `binding_model_unverifiable` / `binding_model_denied` | 模型证据缺失、不可验证或超出 binding |
| `http_model_invalid` / `http_model_unverifiable` / `http_policy_error` | 模型正文、最终发送形式或策略上下文无效 |
| `redaction_unavailable` | 不能安全初始化流式脱敏，不发送上游请求 |
| `method_not_allowed` / `path_not_allowed` / `header_not_allowed` | 输入超出 service 策略 |
| `request_too_large` / `response_too_large` | 大小上限 |
| `redirect_denied` | 3xx 拒绝 |
| `http_failed` / `timeout` / `stream_aborted` | 传输失败 |
| `stream_not_supported` | 非流式入口收到 stream=true |
| `stream_ok` | 流式完成（非错误） |

## 8. 安全边界与限制

- 固定目标：AI 不能选 service/endpoint/URL/host/port；只能走 credential 绑定的 service。
- HTTPS only；证书校验；TLS 1.2+；禁重定向，不读取系统代理，显式外部 HTTP proxy 可选；默认拒绝私网。
- 路径/方法/header/query/caps/timeout 全部限制；拒绝 encoded dot/slash、CR/LF、hop-by-hop/auth 头。
- 脱敏 raw secret、base64 basic、urlencoded secret；局部秘密与 header 守卫在作用域退出清理，但不保证所有字符串副本／系统缓冲均已擦除。
- 上游 4xx/5xx 是完成交换；3xx 拒绝。
- Broker 不授予 OS 隔离：具有读取权限的同用户进程仍可绕过。原生账号／ACL模块需单独准备与实机验证，不能由管道认证替代。
- Broker 默认直连；可显式加 `broker-serve --http-proxy 127.0.0.1:7890` 使用已配置的外部 HTTP 代理，不读取系统代理，也不改变 TLS／授权。目标软件经虚拟密钥接入 Node 的当前操作见 [Proxy/Git 手册](../../manuals/CRED-JSONL-PROXY-GIT.md)。
- 单实例管道：流式期间阻塞其他请求；v1 接受并文档化。
- 非流式响应 >512 KiB 需改用 stream。
- DNS rebinding 残余风险：固定 host + 证书校验降低风险，但不等于 IP pin。

## 9. 实现定位与仍需验证的边界

当前入口依次为 `BrokerCli`／`Broker`、`BrokerAuth`、`HttpAccessPolicy`、`BrokerHttpUseCase`、`ServiceApi` 和 `WinHttpTransport`，均位于 `src/pipeline/L3_3-Proxy`。历史类名前缀 `Cred` 不代表另一套保留实现。F1 流式脱敏和 F2 模型／范围检查已经接入；共同构建与合成结果由 STATUS 记录。

真实 provider、部署机器的账号／ACL、签名分发和跨设备环境不能由合成测试代替。Node 已提供本地监听，旧 C1 的“新增 listener”待办不再适用；Node 与 Broker 的重复策略差异仍应逐项核对，不能通过恢复 Native HTTP 后端解决。
