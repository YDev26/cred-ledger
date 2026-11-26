# CredLedger Broker：命名管道、请求认证与固定操作

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 文件版号：v2 · 状态：当前 Windows Broker 契约 · 来源：Broker生产代码及现有回执；核对日期2026-11-26。文件名保留早期版本标识；B2/C1 是历史阶段名。接入选择见[程序接入](../../manuals/CRED-AI-INTEGRATION.md)，HTTP 细节见[HTTP RPC](CRED-BROKER-HTTP-RPC.md)，验证结果见 [STATUS](../../log/STATUS.md)。

授权依据见 [Grants](CRED-GRANTS-v1.md) 与[授权边界](CRED-AUTH-BOUNDARY.md)。[2026-11-14 交接](../../log/history/CRED-HANDOFF-2026-11-14.md)和[早期下一阶段计划](CRED-GRANTS-BROKER-NEXT.md)保留历史背景，不作为当前功能清单。

## 1. 职责与隔离边界

Broker 提供 HMAC 请求认证、binding/run 校验和进程内防重放，但命名管道 **不隔离同用户进程**：

- 具有文件读取权限的进程仍可绕过 Broker 读取凭证集合或密钥文件；物理文件名由目录契约决定；
- 命名管道默认 DACL，同一用户可连接；
- `ai-identities.auth_key` 也是同用户可读的明文 JSONL 字段；
- 能读 key 的同用户进程可以自己签请求；
- 防重放状态只在当前 broker 进程内，重启/多实例会重置；
- `broker-serve` 不安装独立账号、ACL 或系统服务。

`http.request` 调用凭证关联 service 的 HTTPS API，Broker 注入 credential 的 key；响应按既有规则脱敏。service 策略限制 endpoint/method/path/headers/caps，流式通过多条管道 frame 返回。

它的用途是固定操作、grant 判定和结构化结果，不是通用 shell。产品已另有[原生开发空间与账号／ACL模块](../engineering/CRED-AI-DESKTOP-PROVISIONING.md#9-原生配置模块与双开关2026-11-25)，该模块的存在不改变本接口的同用户边界，也不证明目标机器已完成隔离验收。

## 2. 启动

```powershell
.\cred.exe broker-serve --grants D:/synthetic/permissions `
  --folder D:/synthetic/creds --run-auth `
  --authority-id synthetic-authority --authority-epoch 1 `
  --pipe CredLedgerBroker
```

- 默认 pipe：`\\.\pipe\CredLedgerBroker`。
- 每个服务循环创建一个消息模式管道实例，串行处理请求；流式响应期间不处理下一请求。
- `--once` 处理一条后退出。
- `--max-requests N` 处理 N 条后退出；默认循环。
- 每次请求重新加载 grants 和 `ai-identities` / `ai-bindings` / `devices`，后续读取观察撤销／过期后拒绝；已判允许或已发送请求不保证中止，读取不是跨文件原子快照。
- `--folder` 是 run 认证、`git.ls_remote` 和 `http.request` 必需的。
- `--run-auth` 让 mock 操作也要求认证；两个真实操作无论是否加该开关都要求认证。
- `--run-ttl-seconds` 为 1..86400，默认 3600；`--auth-skew-seconds` 为 1..300，默认 300；`--broker-id` 默认 `CredLedgerBroker`，不由管道名自动推导。
- `--http-proxy host:port` 可显式指定 Broker 的外部 HTTP 代理；不读取系统代理。它与 Node 的 SOCKS 配置不同。
- `authority_id/authority_epoch` 来自服务端配置，不信任请求。

## 3. 调用

```powershell
.\cred.exe broker-call --pipe CredLedgerBroker --request .\request.json
```

- 读请求文件，发送到管道，打印响应 JSON。
- 普通响应返回整数 `exit_code`；Broker 不可用或响应不是 JSON 对象时退出2，响应对象缺少整数退出码时当前回退11。流式前置普通拒绝的差异见 [HTTP RPC](CRED-BROKER-HTTP-RPC.md#43-流式响应)。
- 不附加凭证 secret；`mock.echo` 会原样返回调用者提供的文本，不应向它发送秘密。
- 请求序列化后不得超过 1 MiB。`--timeout-ms` 默认 5000；流式时用于等待忙管道，不是同步读取全过程的总 deadline。`--frames` 应与 `--stream` 或请求 `input.stream=true` 配合。

请求示例：

```json
{
  "request_id": "req-1",
  "run_id": "run-1",
  "subject_type": "ai",
  "subject_id": "ai-demo",
  "execution_node_id": "seoul-02",
  "resource_type": "credential",
  "resource_id": "cred-demo",
  "action": "proxy_exec",
  "operation_id": "mock.status",
  "input": {}
}
```

响应：

```json
{"request_id":"req-1","allow":true,"code":"allow","exit_code":0,"grant_id":"g1","event_id":"e1","message":"grant matched","output":{"broker":"ok","operation":"mock.status"}}
```

拒绝无 `output`，`message` 不回显请求值。上面是未启用 `--run-auth` 时的 mock 示例；启用后 mock 也要先 `broker-sign`。

## 4. 请求字段

严格白名单，未知字段 → `usage`（2）：

`request_id, run_id, subject_type, subject_id, execution_node_id, resource_type, resource_id, action, operation_id, input, metadata_fields, resource_revision, auth`

旧计划中的 `environment`、`artifact_digest` 不是当前请求字段；`model` 也不能作为顶层字段自报，HTTP 模型从签名正文提取。

- `request_id` 非空。
- AI 必须有 `run_id`；human 可空（但 real operation 只接受已认证 AI）。
- `action` 只支持 `proxy_exec`；其他动作 → `broker_action_not_supported`（13）。
- `operation_id` 必须是 broker 白名单。
- `git.ls_remote`、`http.request` 和 `--run-auth` 下的请求必须带 `auth`；见 §4.1。
- 服务端固定 `online=true`、`trusted_management_entry=false`。

### 4.1 run 认证

请求增加：

```json
"auth": {
  "version": 1,
  "timestamp": 1794571200,
  "nonce": "0123456789abcdef0123456789abcdef",
  "audience": "CredLedgerBroker",
  "proof": "<64 lowercase hex>"
}
```

- `timestamp` 为 UTC epoch 秒；默认允许 ±300 秒。
- `nonce` 16–64 字符，`[A-Za-z0-9_-]`；`request_id` 也参与防重放。
- `audience` 必须等于 broker 的 `--broker-id`（默认 `CredLedgerBroker`）。
- `proof = HMAC-SHA256(auth_key, "cred-broker-auth-v1\n" + canonical_json(request 去掉 auth.proof))`。
- 签名覆盖 `version/timestamp/nonce/audience` 和整个请求正文；修改任一字段都会失败。
- key 来自 `ai-identities.jsonl` 的 `auth_key`；空 key → `auth_key_missing`。
- `auth_key` 没有 32 字节下限，只要求非空且 ≤4096 字节；手写短口令可用但不建议。推荐 32 字节随机值（64 位小写 hex）。
- `auth_key` 由可信管理方按身份集合契约维护，不能交给无权读取凭证的客户端。历史专用 `ai-auth-key` 生成／轮换命令已移除，不应按旧教程调用。
- 身份必须 active、`allowed_devices` 包含执行节点、`capabilities` 包含 `proxy_exec`。
- `ai-bindings.jsonl` 必须有 active、未过期、`ai_id/device_id/run_id` 匹配、`operation_ids` 含该操作的 binding。
- 首次通过后注册 run；TTL = min(binding `expires_at`, now + `--run-ttl-seconds`)；run 过期需换新 `run_id`。
- 同一 subject/run 内，仍在防重放窗口的 `nonce` 或 `request_id` 再次出现 → `replay`。认证成功即记录，即使后续 grant 拒绝也消耗该签名；标记按时间清理，不是永久请求档案。
- 状态只在本 Broker 进程内；重启会清空。首次注册的 run 到期后拒绝，不因后续请求续期；过期记录保留一段时间后清理。调用者应更换 run ID，不能依赖清理或重启延长授权。

调用方不要手写 proof，使用：

```powershell
.\cred.exe broker-sign --folder D:/synthetic/creds `
  --request request.json --out signed.json
```

`broker-sign` 读取 `ai-identities.auth_key` 并填入 `auth`，不打印 key；`broker-call` 发送 `signed.json`。请求/签名文件放在凭证夹外，否则未登记 JSONL 会让 `load_folder` 拒绝整个夹。

### 4.2 `http.request`

通用 HTTPS API 调用，详细教程见 [HTTP RPC](CRED-BROKER-HTTP-RPC.md)。

请求 `input`：

```json
{
  "method": "POST",
  "path": "chat/completions",
  "headers": {"Content-Type": "application/json"},
  "body": "{\"model\":\"glm-4\",\"messages\":[...]}",
  "stream": false
}
```

- service 从 `credential.service_id` 推导；AI 不能传 `service_id/endpoint/url/host`。
- service 的 `api` 对象配置 endpoint、auth model、allowed methods/paths/headers、caps/timeout。
- `path` 是相对路径；broker 拼接 endpoint base path。
- binding 的 scope 必须是 `explicit` 或 `placed`；explicit 的资源列表必须非空且包含 credential，placed 要求实际 placement，非空资源列表仍为上限；`operation_ids` 必须含 `http.request`。模型限制及最终发送检查见 HTTP RPC。
- 非流式返回 `output.status/headers/body`；流式通过 `start/chunk/end/error` frame 返回。
- `broker-call --stream` 解码 chunk 写 stdout；`--frames` 输出 NDJSON。
- 上游 4xx/5xx 是完成交换；3xx 拒绝；网络/校验失败才 deny。

## 5. mock 操作

| operation_id | 输入 | 输出 |
|---|---|---|
| `mock.status` | 无 | `{"broker":"ok","operation":"mock.status"}` |
| `mock.echo` | `input.text` ≤512 UTF-8 字节 | `{"text":"..."}` |

- 不做真实部署/烧录/SSH/云 API。
- 不读 credential secret。
- 输入错误/超长 → `bad_input`（13）。
- grant 允许但 operation 不在白名单 → `unknown_operation`（13）。

## 6. 退出码

| exit | code | 含义 |
|---|---|---|
| 0 | `allow` | 操作完成；HTTP 上游状态仍需检查，4xx/5xx 不等于 Broker 拒绝 |
| 2 | `usage` | 请求/参数错误 |
| 10 | `grants_unreadable` / `grants_invalid` | grants 不可读/schema 错 |
| 11 | `default_deny` | 没有可用 grant；当前 action 不匹配时改用 exit 13 的 `no_active_grant_for_action` |
| 12 | `grant_revoked` / `grant_expired` / `grant_not_yet_valid` / `authority_epoch_mismatch` | 授权状态拒绝 |
| 13 | `no_active_grant_for_action` | 有 active grant 但缺少请求 action；避免误报旧 revoked/expired grant |
| 13 | `broker_action_not_supported` / `unknown_operation` / `bad_input` / `constraint_*` | broker/约束拒绝 |
| 13 | `service_*` / `credential_*` / `secret_missing` / `binding_resource_denied` / `method_not_allowed` / `path_not_allowed` / `header_not_allowed` / `request_too_large` / `response_too_large` / `redirect_denied` / `http_failed` / `timeout` / `stream_aborted` | HTTP RPC 拒绝/失败 |
| 13 | `auth_required` / `auth_bad_input` / `auth_unknown_subject` / `auth_key_missing` / `auth_key_invalid` / `auth_binding_missing` / `auth_binding_inactive` / `auth_ambiguous` / `auth_subject_not_ai` / `auth_audience_mismatch` / `auth_timestamp_skew` / `auth_proof_invalid` / `run_expired` / `run_mismatch` / `device_not_allowed` / `operation_not_allowed` / `capability_denied` / `replay` / `auth_state_full` | run 认证/绑定/重放拒绝 |
| 14 | `chain_conflict` | grant 事件链冲突 |

`broker-call` 进程直接返回响应 `exit_code`。

## 7. audit

allow/deny 按既有路径尝试写本地 audit；当前 Audit 不检查 append 返回值，失败不保证阻止执行，也不保证完整留痕。例：

```json
{"ts":"...","device":"host-a","credential_id":"cred-demo","action":"exec","caller":"broker","result":"ok"}
```

- allow → `ok`；deny → `denied`。
- 不写 input/secret；note 是稳定 code。
- 文件名为 `audit.jsonl`；目录依次取 `CRED_AUDIT_DIR`、`~/.config/cred/audit-dir` 首行、默认密钥目录（`CRED_KEYS_DIR` 或 `~/.keys`）。不固定在 `--folder` 下，也不使用旧机器的绝对路径。
- audit 失败不影响 broker 响应。

## 8. 代码/测试

- [CredBroker.h](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.h) / [CredBroker.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)
- [CredBrokerAuth.h](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.h) / [CredBrokerAuth.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)
- [CredServiceApi.h](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.h) / [CredServiceApi.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)
- [CredHttpTransport.h](../../../src/pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.h) / [CredHttpTransport.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.cpp)
- CLI：`broker-serve` / `broker-sign` / `broker-call` 在 [CredCli.cpp](../../../src/pipeline/L0-Pre/L0-Cli.cpp)
- `tests/integration/cred_broker_tests.cpp`：allow、default deny、revoke、epoch、action 拒绝、operation 拒绝、usage、mock.echo、audit；`git.ls_remote` 用 fake `git.exe` 验证成功返回 refs、host/revision 拒绝、secret 不外泄；B2 覆盖认证、篡改、过期、replay、设备不匹配。
- `tests/integration/cred_broker_auth_tests.cpp`：RFC 4231 HMAC 向量、规范原文覆盖 auth claims、随机 nonce、UTC 解析。
- `tests/integration/cred_broker_http_tests.cpp`：fake transport/sink；bearer/header/query/basic、path/method/header/caps、redaction、binding resource、流式 frame。
- 全量 `ctest` 以当前输出为准，当前结果见 [STATUS](../../log/STATUS.md)。

## 9. 当前未覆盖与历史计划

持久 run 注册表、跨进程防重放和独立 Broker 服务安装未实现；部署、烧录、SSH 不在固定操作白名单中。原生开发空间已实现独立账号／ACL准备及会话控制，不能继续列为产品完全未做。早期签名快照和 Gitea 分发设想不是 Broker 协议承诺，发布与系统变更需按实际任务授权。

## 10. `git.ls_remote`

`broker-serve --folder D:/synthetic/creds --run-auth ...` 支持只读 Git 操作；`git.ls_remote` 本身始终要求认证。以下只展示操作相关字段，应合并进第3节完整请求，再签名：

```json
{
  "operation_id": "git.ls_remote",
  "resource_type": "credential",
  "resource_id": "gitea-host-a-push",
  "input": { "remote": "https://gitea.example.com/owner/repo.git" },
  "auth": { "version": 1, "timestamp": 1794571200, "nonce": "0123456789abcdef0123456789abcdef", "audience": "CredLedgerBroker", "proof": "<hex>" }
}
```

用 `broker-sign` 生成 `auth`，不要手写 proof。

- 请求必须是已认证 AI，且 `ai-bindings` 的 `operation_ids` 含 `git.ls_remote`；
- 只接受 `https://host/path`，不接受 userinfo、http/ssh/file；拒绝引号、空白和控制字符，避免 URL 注入 git 参数；
- host 必须匹配 credential host 或 service domains；
- credential 必须 active、service 是 code-host、placement 允许当前节点；
- `resource_revision` 若非空，必须等于 credential 当前 rev；
- 首版只支持 `secret`/token，不支持 ssh_key；
- secret 只通过子进程环境/`GIT_ASKPASS` 使用，不进入 argv、响应、audit、日志；
- 15 秒进程等待、最多返回 64 KiB refs；读取被截断时检查 `output.truncated`，不能当作完整远端清单。Git 的临时输出文件不等于磁盘容量硬限额；
- 密码通过本次子进程私有环境和临时 askpass 脚本使用，不修改父进程环境。不能据局部清理声称所有系统副本已擦除；
- 仍是同用户 Broker，防直接读文件依赖实际账号／ACL权限。
