# 程序与客户端接入

先读[统一 JSONL／接口契约参考](CRED-JSONL-CONTRACT-REFERENCE.md)，确定输入文件、版本、消费者及副作用，再按本文选择 HTTP／Broker／CLI／文件接口。新增字段、集合、执行能力的步骤及当前解析差异也在该参考中；不把历史 API gateway 的旧 JSON 或 Native 后端作为现行接口。

中转配置入口：先按 [Proxy/Git JSONL 手册](CRED-JSONL-PROXY-GIT.md#代理的端口开机启动与独立托盘) 准备配置和程序，再由可信管理方填写凭证和确认授权。`listen` 是唯一监听配置；`auto_start=false`、`stop_on_app_exit=true` 为默认。`auto_start` 指用户登录后启动，非打开管理器即启动。GUI 与 CLI 共用运行控制模块。

> 更新：2026-11-26 · 面向接口调用者。界面操作见[用户手册](CRED-USER-MANUAL.md)，当前验证见 [STATUS](../log/STATUS.md)。本文示例使用虚构数据；启动、签名文件生成和网络调用仍有实际副作用，应在准备好的测试环境运行。

按执行设备存放授权事件、统一 Node/Broker/GUI 权威目录，以及维护仓外凭证夹的可复制 AI 指令，见 [permissions-directory-1 适配指南](CRED-JSONL-PERMISSIONS-DIRECTORY-1.md)。该布局保留 grant schema 1 和凭证 v3；旧 grants 文件不自动迁移或回退，apply 与验证状态以当批回执为准。

## 1. 先选现有入口

| 任务 | 接口与前提 | 不能据此推断 |
|---|---|---|
| SDK 的 base_url + API key | Node HTTP 中转；地址来自配置 `listen`，新建示例为 `127.0.0.1:4011`；管理者配置 route/service/credential、enforce_auth 和有效授权 | 端口未必空闲；不能默认改动现有服务、客户端资料或关闭认证 |
| 固定工具操作 | Broker 命名管道，mock.status / mock.echo / git.ls_remote / http.request | 没有通用 shell、SSH、部署或新操作 API |
| 自动化只读诊断 | cred.exe list / folder-check / grant-check 的现有 JSON 输出 | grant-check 不是认证令牌，不能绕过运行入口的重查 |
| 跨项目公开元数据 | fleet-public v0 文件＋外层 manifest＋校验工具 | 不是 REST、授权、任务队列或来源签名 |

签发／撤销、credential/service 写入、AI auth_key、helper 安装由人类或明确获准的管理工具执行，不作为 AI 默认工具集。文档分类不实现 OS 隔离：同 Windows 用户可读明文 JSONL 和 auth_key。配置归属、默认值和层间差异见[配置来源表](../design/engineering/CRED-CONFIGURATION-OWNERSHIP.md)。

旧独立账号／VS Code／4010 原型见[4b-lite 历史验收](CRED-4B-LITE.md)；这不是当前固定端口或当前机器的运行检测。产品现已提供[原生开发空间双开关](../design/engineering/CRED-AI-DESKTOP-PROVISIONING.md#9-原生配置模块与双开关2026-11-25)，复用账号／ACL与客户端准备链。同用户可读的接口限制、旧部署记录和当前版本逐机验收是三类不同证据，不互相替代。

CLI 的 list、folder-check、grant-check、grant-issue/revoke、placement-check、实体 upsert 与 ai-plan 结果默认 JSON；现有调用的 `--json` 仍可接受，输出只有一套实现。list 使用集合契约发现字段并返回字符串值，自定义字段参与筛选，hidden 字段不输出、secret 字段掩码，时间保留原始值。Git credential、SSH 和 Broker 的协议输出按原协议处理。GUI 与 CLI 复用业务模块；普通JSONL编辑直接调用共享能力，但中转进程控制、开发空间及部分权限／配置检查仍有受控脚本或CLI子进程，不能推定所有GUI路径都在进程内完成。

输出 JSON 不代表只读：`ai-plan` 即使没有 `--apply` 也会写计划文件（默认 `build/ai-plan.jsonl`）；实体写入、helper、签名等命令各有副作用。先确认具体命令契约，不能把缺少 `--apply` 当作所有 CLI 都不落盘的保证。

## 2. HTTP：请求与结果

直接启动命令为 `node src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs --config D:/demo/proxy.jsonl`；日常通过 GUI 或 `scripts/setup/run-gateway.ps1` 可获得按配置的所有权核对与启停控制。配置是 v3 修订 JSONL，格式见[Proxy/Git 配置说明](CRED-JSONL-PROXY-GIT.md)。路由按最长完整路径段前缀匹配，客户端用 Bearer 或 x-api-key 传递 `placeholder`。要求授权的 route 从 body 取合法 model，再检查 identity/binding/run/node/placement 和 grant。虚拟密钥不是上游密钥，也不提供 Broker HMAC 防重放。

普通 `direct` 路由用 `service_id/credential_id`，Node 注入本地秘密；`mode=proxy` 连接另一个持钥桥接服务，以 `upstream_placeholder` 调用，不能把普通厂商 API 当作该桥接端。Node 已支持 `model_service_id` 目录引用的 direct 路径，但 C++ 保存器仍要求直接引用；GUI 的模型目录选择转换成直接路由与 `allowed_models`，不等于整链动态引用已交付。

当前入口差异必须由调用者明确处理：

| 规则 | Node HTTP 中转 | Broker HTTP RPC |
|---|---|---|
| 身份认证 | 路由虚拟密钥；`enforce_auth=true` 才执行完整身份与 grant 检查 | 真实 HTTP 操作始终要求签名、binding/run 与 grant |
| 请求形式 | 不接受 URL query；开启授权时必须取得合法 model；正文用 Node JSON 解析 | query 可由服务策略接受；模型受限时只接受规定 POST JSON 形式，并检查重复键与最终发送形态 |
| 传输 | direct 使用服务 HTTPS；proxy 桥接可使用 HTTP；显式 SOCKS5(h) 可用于 HTTPS | WinHTTP HTTPS；可显式配置外部 HTTP proxy |
| 响应与上限 | 流式转发并脱敏，按服务 `max_response_bytes` 限制原始累计字节（默认4 MiB、最高16 MiB），超限中止双边流；3xx 转回客户端，不自动跟随 | 非流式最多512 KiB，流式按服务上限；3xx 拒绝；输出 Broker envelope／帧 |

两端都不承诺可靠审计送达。Node 没有复用 Broker 全部 service 校验、私网限制、模型严格解析或错误顺序，不能用其中一端的成功作为另一端等价证明。现有 `enforce_auth=false` 兼容路由不会自动升级；不要把它用于需要完整授权的隔离工作流。

Node 合成例由 opencode_gateway_tests 建立临时 route、授权和动态 loopback 端口：POST `/cred/opencode/v1/chat/completions`，Authorization 为 `Bearer cred-local-opencode`，JSON 为 `{"model":"gpt-6-sol","messages":[]}`，返回 200；把 placeholder 改为 wrong 返回 401，把 model 改为 denied-model 返回 403。该测试使用本地 HTTP 假上游的 proxy 模式，不是 provider／TLS／真实 direct 线路验证；direct、秘密回显和额外拒绝由同一测试的 gateway_security_cases 合成覆盖。

Native 重复后端和 --native-config 已删除。Responses 与其他受支持路由统一使用 Node 配置；GUI 启动参数为 --proxy-config。

## 3. Broker：签名请求、输出和流

管理者启动 broker-serve 并提供 folder/grants/authority；默认管道 `\\.\pipe\CredLedgerBroker`，可用独立 synthetic pipe 做测试。真实 git.ls_remote 和 http.request 总要求 run 认证；mock 在 --run-auth 下也要求。请求必填 request_id、AI run_id、subject_type/subject_id、execution_node_id、resource_type/resource_id、action=proxy_exec、operation_id；input 由操作决定。精确白名单及 auth 字段见 [Broker v0](../design/access/CRED-BROKER-v0.md)。

```json
{"request_id":"synthetic-1","run_id":"synthetic-run","subject_type":"ai","subject_id":"synthetic-ai","execution_node_id":"synthetic-node","resource_type":"credential","resource_id":"synthetic-credential","action":"proxy_exec","operation_id":"mock.status","input":{}}
```

由测试管理者在虚构 folder 中配置身份 key、binding 和有效 grant；使用现有命令签名，不手写 proof：

```powershell
.\build\vs\bin\Debug\cred.exe broker-sign --folder D:/demo/creds --request D:/demo/request.json --out D:/demo/signed.json
.\build\vs\bin\Debug\cred.exe broker-call --pipe CredLedgerSynthetic --request D:/demo/signed.json
```

以上为契约示例，需与测试 Broker 的 pipe/broker-id 一致；改管道名不自动改变签名 audience。签名覆盖完整请求和 auth 声明（去掉 proof）；默认 skew ±300 s，run TTL 默认 3600 s 并受 binding 到期限制。同一 subject/run 内尚在防重放窗口的 nonce 或 request_id 重复返回 replay；认证成功即消耗，即使随后业务拒绝。状态在进程内，重启／多实例不构成持久防重放。签名后不得修改 body/body_b64。允许示例的 JSON 含 `allow:true, code:"allow", exit_code:0, grant_id, event_id, message, output:{broker:"ok",operation:"mock.status"}`；无匹配 grant 返回 `allow:false,code:"default_deny",exit_code:11`，无 output。认证失败和网络异常通常13；usage／管道不可用为2；撤销为12，具体 code 见专题。当前顶层白名单不接受 `environment`、`artifact_digest` 或自报 `model`，专用 `ai-auth-key` 命令已移除。

HTTP input 为 method、相对 path、可选 query/headers、body 或 body_b64（二选一）、可选 stream；不能选择 service_id/endpoint_id/url/host。F2 从签名原始 body 识别 Known/Missing/Opaque，有限模型权限只接受可证明模型的 POST responses、chat/completions、completions、embeddings JSON；explicit 空资源拒绝，placed 必须有实际 placement。builder 后还要验证最终发送形式，service auth 注入不能绕过。GET models 在模型受限时不能作为模型证据。完整字段、错误和 F1/F2 边界维护于 [HTTP RPC](../design/access/CRED-BROKER-HTTP-RPC.md)。

非流式 output 包含 operation/status/headers/body/truncated，最多512 KiB原始响应体；完成的上游4xx/5xx仍可能 allow=true，必须读取 output.status。请求 `input.stream=true` 时客户端使用流式读取；`--stream` 可显式选择，`--frames` 配合流式模式输出 NDJSON。顺序为 start → 多个 base64 chunk（递增 seq）→ end，失败为 error。F1 先跨字节块脱敏再 base64，chunk 边界不等于 transport 块，end.bytes 统计接受的原始字节；sink 失败不再尝试末帧。`--stream` 数据到 stdout、元数据到 stderr；客户端丢失 end 不得当成功。前置校验可能返回普通 deny JSON；CLI在收到首个流帧前接纳普通响应并保留其exit_code，已经进入流式后不允许切回普通响应。`--timeout-ms` 在流式模式仅控制忙管道等待，不是整段同步读取的时限。无远端送达／可靠审计承诺。

合成成功、拒绝、篡改／replay、F1/F2 和假 Git 由以下现有测试覆盖；按变更影响选择运行，不代表阅读本文时已经执行：

```powershell
ctest --preset debug -R 'cred_broker(_http|_auth)?_tests' --output-on-failure
```

## 4. CLI：诊断，不授予权限

```powershell
.\build\vs\bin\Debug\cred.exe list --folder examples/creds-demo --file L0_2-ServiceKeys.jsonl --json
.\build\vs\bin\Debug\cred.exe folder-check --folder examples/creds-demo --json
node tests/integration/cred_grant_cli_contract_tests.mjs build/vs/bin/Debug/cred.exe
```

list 的 --folder 走契约声明的集合摘要，未传 --file 时汇总 credential 实体，不默认某个物理文件名；--file 指定实际单集合。输出字段为字符串投影，secret 按契约掩码、hidden 省略，不可当原始 JSONL 回写。folder-check 输出检查结果，不检验远端凭证；默认 warning 不失败，--strict 会失败。参数以当前 `cred --help` 和 CLI 实现为准；加载／usage 错误可能只写 stderr，不保证都有 JSON envelope。

grant-check 的参数为 --grants、--authority-id、--authority-epoch、--subject-type、--subject-id、AI --run-id、--node、--resource-type、--resource-id、--action；可带 --operation-id、--model、--now、--json 等现有选项。上面的合成契约脚本固定时间并实际调用当前 exe：允许时六字段 `allow/code/exit_code/grant_id/event_id/message`；改 model 为哨兵返回 constraint_model/13；空 grants 返回 default_deny/11 并省略空 ID；非法 now 返回 usage/2。它不是运行认证，不加载完整入口的 service/route/秘密和 HMAC。脚本通过不授权修改真实 grants。

`grant-list --grants DIR_OR_FILE [--node ID]` 只读返回 JSON `{ok,items:[{issue,revoke?}],partitions:[{path,node?,tail_event_id}]}`，先验证整个授权目录，再按设备筛选。写入的 `--expected-event-id` 使用目标分区尾事件，空目标使用 `--expect-empty`，不使用目录全局尾；未传 `--apply` 的 grant 写命令仍为 dry run。人工空设备仅匹配空设备请求，AI 始终要求非空设备。凭证夹 v3、秘密字段契约、完整历史转换与具体核对命令见[适配指南](CRED-JSONL-PERMISSIONS-DIRECTORY-1.md)，无运行时自动迁移。

## 5. 文件投影：完整性与新鲜度

wire schema 固定 `credledger/fleet-public/v0`；概念／文件名 ai-identities，envelope 键 ai_identities。冻结的设备、身份、服务对象字段不变。候选版本和每个文件摘要见[候选包](../../tests/fixtures/fleet-public/README.md)；manifest 在投影外。生成／验证入口保留 PowerShell，使用现有 Node 前提：

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/setup/project-fleet-public.ps1 -Folder tests/fixtures/fleet-public -Out build/opt-01-work/fleet.json -SourceId credledger-synthetic-v1 -GeneratedAtUtc 2026-11-17T00:00:00Z
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/verify-fleet-public.ps1 -Folder tests/fixtures/fleet-public -PublicFile build/opt-01-work/fleet.json -ArtifactCheck -ExpectedSha256 7dc6c7c370f60b5dcfd0ff95a5de3e824f869e38f8cf9f01016d99defd29e9fa -PolicyFile tests/fixtures/fleet-public/policy.synthetic.json -NowUtc 2026-11-17T00:30:00Z
```

预期 exit=0；把 ExpectedSha256 换成 64 个 0，应 exit=1、integrity_mismatch。字段、类型、重复键、IP/URL、严格 UTC、大小和显式 freshness 策略失败也固定 code、exit=1，不回显源值。生成失败保留原输出；固定参数和相同输入产生相同字节。默认 structure 模式检查文档结构并依据本地源秘密执行扫描，不验证投影与本地源数据相等，也不检查摘要或新鲜度；artifact 模式在此基础上验证显式摘要及策略（含新鲜度）。两种模式均不验证来源真实性，不能以自产摘要证明来源。签名、信任根、独立摘要交付、消费者共同接受、部署和任务队列未完成。

## 6. 撤销和验证范围

每请求在原读取点检查；后续读取观察撤销后拒绝，已判允许／已发送不保证中止。folder/grants 不是跨文件原子快照；Node 的目录引用复查也不构成事务。调用方不得因错误自动降权、改入口或重放可能已执行的请求。同用户秘密可读、进程内 replay 和审计可靠性仍有边界。

历史 HTTP/Broker、CLI／投影复现见 [OPT-01 回执](../log/OPT-01-EXECUTION-RECEIPT.md)；其中“本批执行”只属于当时环境。当前源码、Release／SkipLive 与安装包状态统一见 [STATUS](../log/STATUS.md)。真实客户端、provider、目标机器账号／ACL和服务部署必须另有实机证据，不能从旧命令示例或合成通过推导。

当前主窗口包含可选的原生开发空间入口及双状态控制，旧 OPT-02 五页布局只见[历史回执](../log/OPT-02-EXECUTION-RECEIPT.md)。页面变更不另造 HTTP/Broker/CLI/file 协议；中转运行所有权独立于页面，开发空间账号／窗口生命周期则按其专用协议核验。
