# ROUND-29 回执 · 剩余功能

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

> 历史回执：18/18 和当时未合并状态保留为 WIP 阶段记录。后续已完成 P1/ROUND-29 集成、H1–H5/UX-A 和 M1–M5/LOW 续做；当前代码/21 项测试/人工验收边界见 [2026-11-16 交接](CRED-HANDOFF-2026-11-16.md)。

日期：2026-11-15；执行：CodexGPT。工作单：`_briefs/凭证管理器/ROUND-29-剩余功能-给CodexGPT.md`。

结果：**PARTIAL（五项 P1 代码与合成验证 PASS；真实桌面/任务/客户端验收待 维护者）**。

完成项：

- 可选托盘：AI Access 勾选后启用，仅本次进程；默认关闭主窗口退出，启用后关闭隐藏，双击恢复，右键打开/状态/受管 Node Gateway 启停/退出。创建图标失败时保留默认退出。复用 `GatewayController`，只有已验证且匹配的任务可启停；任务不随 UI 退出自动停止。
- AI Access 为附属窗口：所选配置的端点/端口、route/client/service/credential/binding、匹配未撤销签发数/模型、任务运行/冲突/错误、最近请求健康、权限及请求审计入口。签发数可能包含过期记录，不宣称当前权限健康。原生端点提供独立启动/停止/状态。
- opencode：`scripts/configure-opencode.mjs` 生成 `@ai-sdk/openai-compatible` provider，固定 `cred-local-opencode` + `/cred/opencode/v1`。默认只预览专用 provider 和目标快照；显式目标、确认、快照匹配后锁/备份/同目录原子替换，保留其他设置/provider。`examples/opencode-draft.json` 提供 `ai-opencode` / `bind-opencode-host-a-01` / `/cred/opencode` 合成草案，不导入 live。
- 原生 Responses v0：Winsock/127.0.0.1、单 worker、单路由、可选 4011；`--native-config` 或 AI Access 显式选配置启动。每请求重新检查 identity/binding/run/device、profile/scope/expiry/model、placement、grant/model/revision、service.api，再注入 bearer。复用 WinHTTP HTTPS/外部 HTTP CONNECT 代理；chunked/SSE、有界读写、跨 chunk key 回显脱敏、固定响应头和错误码、显式目标审计。沿用 Node 请求审计已有 `model` 元数据，未新增台账契约字段。保留 Node 4010；原生配置禁止使用 4010。
- 网络动作：官网/显式 HTTP(S) URL 打开；仅 `kind=service` + `service=ssh` + 显式 `host` 可复制 SSH host。不从域名/IP/端口22/ssh URL 推导，不执行 SSH；多项先选，尊重契约 secret/hidden。
- 审计：最多 16 个显式文件/轮转文件，去重所选路径、UTC 时间合并排序、秒/毫秒兼容、分页；客户端/资源/服务/模型/结果精确 AND 筛选。脱敏导出明确为当前页，固定元数据字段，确认/备份/锁/CAS/原子替换，禁止覆盖所选审计源。正文、key、headers、query、note、错误原文、raw JSON、完整源路径不进入表格/搜索/导出；文件选择摘要仅显示 source basename，basename 不进入导出。

未完成项：

- 维护者 的真实桌面托盘操作、真实配置保存/重启、计划任务启停。
- opencode 真实 home 写入、live 身份/binding/grant 签发与 CLI/扩展请求。
- 原生端点的真实 Codex/BeeAPI/外部代理端到端验收；已给出 `codex exec` baseURL 接法，没有发起 live 请求。
- P2（OTP、加密/Value Store、完整 4b、SSH/云执行、多机、完整动态 DPI）不在本轮实现；ROUND-28 `_fleet` 发布未改。

设计/计划路径：

- `docs/CRED-ROUND-29-PLAN.md`
- `docs/CRED-NATIVE-ENDPOINT.md`（Winsock/http.sys 选择、线程、HTTP framing、SSE、超时/停止、错误与 Codex 接法）
- `docs/CRED-USER-MANUAL.md`、`docs/CRED-CLIENT-MATRIX.md`、`docs/CRED-API-GATEWAY.md`、`docs/CRED-UI-NETWORK-BACKLOG.md` 已同步。

代码变更范围：

- UI：`AppWindow`、`AppActions`、新增 `AiAccessTray` / `GatewayController`、`CredGatewayDialog`、`CredAuditDialog`、`UiFilePicker`、网络资源入口。
- core：新增 `CredNativeEndpoint` / `CredNativeRequest`，扩展 `CredFolderAudit` 显式路径和既有 model 元数据、`CredAuditView`、`CredNetworkView`。
- 接驳：opencode 适配器/合成草案，Node Gateway 代码未改。
- 测试：`round29_tests.cpp` 合入原 `cred_ui_tests`；扩展 broker HTTP / network 测试；新增 opencode adapter / gateway 合成测试，CTest target 数保持 18。

测试与构建：

- MSVC `cmake --build build/vs --config Debug --parallel 4`：PASS，无新增编译警告。
- `ctest --test-dir build/vs -C Debug --output-on-failure --timeout 45`：**18/18 PASS**，最后一轮 20.17 秒。
- `node tests/opencode_adapter_tests.mjs`：PASS；provider/placeholder、默认预览、确认、快照冲突、原配置保留、备份、非法输入。
- `node tests/opencode_gateway_tests.mjs`：PASS；实际 Node Gateway + `cred grant-check`，临时文件/临时 loopback 上游验证 placeholder、identity/device、binding/run、route/grant 模型、修订、过期拒绝。没有读取真实 key，也没有连接公网。
- `tests/gateway_control_tests.ps1`、`tests/ai_session_tests.ps1`：PASS，均 mock 任务/服务控制。
- `tests/fleet_projection_tests.ps1`：PASS，使用临时 demo 副本，未写 `_fleet`。
- 原生回归：配置拒绝公网地址/4010/未强制授权/SOCKS5、错误 placeholder/query/model/重复 JSON key/stream 类型拒绝、audit 不可写时不出站、修订/撤销重查、失败/截断流不正常终结、跨 chunk key 脱敏、固定响应头、临时端口冲突、CL/TE/重复头/Host 拒绝、未完成请求停止、重启、审计不含合成 key。
- UI/审计回归：菜单启停/忙碌/未配置状态、控制器 Start/Stop、冲突错误、显式托盘选项、多文件顺序/毫秒/重复路径、组合筛选、隐藏字段不可搜索、导出备份/CAS/失败原文件保留。
- `git diff --check`：PASS。提交 hook 正常执行，未绕过秘密扫描。

真实桌面/任务验收：**未执行，待 维护者**。以上仅代码与合成证据，不替代真实验收。

风险/未决：

- 原生是有界单线程 v0：Connection: close；不支持 keep-alive/并行请求/GET models/请求 chunked/压缩/CONNECT/upgrade。读取头 16 KiB、body 256 KiB，响应上限服从 service.api。上游读取预算最多 15 秒、idle 最多 5 秒，DNS/connect 等沿用 transport 等待；停止等待在途 WinHTTP 超时后 join，可能耗时数十秒。长 reasoning/多客户端后续另做。
- placeholder/配置内 run/device 是同用户路由标识，不新增 OS 隔离边界；未放宽现有 broker HMAC。
- secret 出站前检查 audit 可写；完成审计写失败无法撤回已经发送的响应。审计只读每文件最近 4 MiB，保留最新 20000 条匹配项，截断有提示；导出仅当前页。
- opencode 适配器拒绝 JSONC/非法 JSON，不自动改 opencode auth；首次 live 接驳仍需 维护者 审核 provider schema/模型可用性与真实客户端行为。备份可能保留用户原 provider 内容，保存在目标旁，未改 ACL。
- 未读/改 live 凭证/key/token/auth_key/grants/bindings/Gateway 配置/audit、ACL、代理；不新增台账契约字段或发布字段。

本地提交：`1aaeaae`（托盘/状态）、`0dcc708`（opencode）、`37b06f3`（原生）、保留 Player/CC 中断快照 `71e3cdc`（网络/审计及其余进展）、`6fc08aa`（最终原生 model 审计与边界回归）。当前分支 `wip/round29-20261115`；未 push，未重写历史。

secret：未包含。
