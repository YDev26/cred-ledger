# ROUND-29 WIP 代码审查（2026-11-15）

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

> 审查范围：`main..wip/round29-20261115`，并在 `integrate/p1-round29-20261115` 上复核。
> 审查者：CC；性质：只报告，不修改 Codex 功能/UX。
> 结论：机械合并和 CTest 19/19 通过；**HIGH 项阻止真实 opencode/direct Gateway 验收**，需 Codex 修复、维护者 实测。

## 1. 说明

Node Gateway `scripts/cred-gateway.mjs` 本身不在 ROUND-29 WIP 的改动文件里；下列 Gateway 问题很多是既有实现。但 WIP 新增 opencode 接驳和 direct 模式使用同一路径，因此它们现在是必须处理的验收风险，而不是只存在于旧原型的理论问题。

本轮已完成：合并、构建、CTest 19/19、opencode adapter/gateway 合成测试、PowerShell 合成测试、`acceptance.ps1 -SkipLive`、仓库无 live 凭证扫描。

## 2. HIGH

### H1. Gateway direct 模式可能把真实 key 经上游响应回显给 AI 客户端

- `scripts/cred-gateway.mjs:481-486` 注入 bearer/header/query/basic。
- `scripts/cred-gateway.mjs:494-503` 把上游响应 chunk 原样写给客户端，没有对注入值做替换。
- `auth.model === "query"` 时 key 在 URL query 中，上游错误页/错误 JSON 更可能回显。
- Native endpoint 已做跨 chunk key 替换（`CredLedger/src/cred/CredNativeRequest.cpp:139-151`），Node 没有。
- 影响：违反 `docs/CRED-API-GATEWAY.md` 的“真实 key 不进入 AI 上下文”主张；opencode 新测试强制 proxy、且 credential 无 secret（`tests/opencode_gateway_tests.mjs:21,31-32`），覆盖不到。

**要求**：Codex 为 direct 响应增加与 native 等价的 key 脱敏和回归测试；维护者 用真实上游验证。

### H2. Gateway direct 路径允许编码后的 traversal

- `scripts/cred-gateway.mjs:454-462` 用 `new URL()`/字符串拼接构造 `finalPath`；`:103-112` 只做前缀比较。
- `%2e%2e%2f`、`%2f`、`%5c` 不会被 `new URL()` 规范化；`/cred/opencode/v1/%2e%2e%2fadmin` 可通过 `/v1` 前缀检查，再由上游解码越界。
- Native 的服务策略构建器已拒绝编码点/斜杠（`CredLedger/src/cred/CredServiceApi.cpp:627-633`），Node 未对齐；还会转发任意客户端 query（`:446,:463`），native 拒绝 query。

**要求**：Codex 在 Node 侧拒绝 encoded dot/slash 和不允许的 query，并加回归测试。

### H3. Gateway 读取非 active 的 identity/service/credential/binding

- `scripts/cred-gateway.mjs:89-93` 的 `loadRow` 只排除 `archived` 和 `deleted`；`suspended`、`retired`、`disabled`、`revoked` 仍会被使用。
- `devices.jsonl` 从未检查（`:316-330`）。
- Native 要求各 row `state == "active"`（`CredNativeRequest.cpp:22-25,90-93`）。

**要求**：Codex 改为 fail-closed；维护者 用 live ledger 状态验证。

### H4. Gateway binding 过期检查 fail-open

- `scripts/cred-gateway.mjs:300` 只在 `binding.expires_at` 存在且可解析时判断过期；缺失/非法值直接跳过。
- Binding schema 要求 `expires_at`；Native 严格解析并拒绝（`CredNativeRequest.cpp:96-97`）。
- 新测试只测 grant 过期（`tests/opencode_gateway_tests.mjs:52`），没有 binding 过期用例。

**要求**：Codex 补缺失/非法/过期 binding 的拒绝测试。

## 3. MEDIUM-HIGH

### M1. Gateway 忽略 binding profile/scope/placement/models

- `scripts/cred-gateway.mjs:288-314` 只检查 ai/device/run/operation 和可选的 resource_ids；不检查 `profile`、`scope`、placement、binding `models`。
- `scope:"placed"` 无 placement 仍可通过；`scope:"explicit"` 且 `resource_ids` 为空等于不限制。
- Native 在 `CredNativeRequest.cpp:94-107` 有这些检查。

### M2. Gateway grant 检查可被固定到旧资源版本

- `scripts/cred-gateway.mjs:343` 使用 `route.resource_revision || credential.rev || 1`；配置里的旧 revision 可覆盖 live revision，削弱轮换/撤销检测。
- Native 总是用 live row revision（`CredNativeRequest.cpp:112`）。
- 新测试没有覆盖 `route.resource_revision` 覆盖场景。

### M3. `audit.model` 在校验长度前写入

- `CredNativeRequest.cpp:86-88` 先 `audit.model = model`，之后才检查 `size() > 160`；`CredFolderAudit.cpp:59` 原样写审计。
- 恶意客户端可用接近 256 KiB 的 model 写审计、加速轮转并挤掉历史；审计 UI 会因超长行判为 malformed。
- Node 路径同样在 `scripts/cred-gateway.mjs:405,509` 写入 model。

### M4. 新的 binding.models 加固没有测试覆盖

- `CredNativeRequest.cpp:100-104` 拒绝非字符串、空、`*`、重复 model；测试 fixture 没有 `models` 字段（`tests/cred_broker_http_tests.cpp:152-164`）。
- fail-closed 方向正确，但重复/旧的 live binding 可能被整体拒绝；需要 Codex 补测试，维护者 验证现有数据。

### M5. opencode Gateway 测试没有覆盖 direct 模式/真实 secret

- `tests/opencode_gateway_tests.mjs:31-32` 把 draft 的 `mode:"direct"` 改成 `proxy`，credential 无 secret（`:21`）。
- 因此 H1/H2 的 direct 注入、回显、路径检查完全没有自动覆盖。
- 该测试也不在 CTest/acceptance 中，只是手动 Node 测试。

### M6. 拒绝原因/授权 ID 报当前最相关 grant（诊断 bug）

- `CredLedger/src/cred/CredGrants.cpp:919-940` 把 expired 固定排在 revoked 前；
  较旧的 expired 会覆盖较新的 revoked。
- 生产证据：16:42:37Z 的 403 `grant_expired` 引用 `...36b14d7089`（11-14 15:29:53Z
  已过期）；当时 `4blite6` 是 16:41:18Z **revoked**，尚未到 16:44Z 到期。
- `tests/cred_grants_tests.cpp:347-360` 把该行为写成期望，固化了错误。
- 影响：403 结果仍正确，但错误码/grant_id 误导用户以为刚签的 24h grant 过期了。
- 修复：按最新/最相关匹配 grant 报拒绝；补 newer-revoked + older-expired、多 expired、
  精确边界测试。

### M7. 权限签发 UI 不可核对签发对象

- `CredPermissionDialog.cpp:131-133` 候选只显示 subject→resource/operations/models，
  不显示 binding_id/run/device；`bind-codex-host-b-01` 与 `bind-codex-host-a-01`
  难以区分。
- 真实案例：`grant-ui-ea25...` 被签成 `codex-host-b/host-b-01` +
  `mock.status/mock.echo`，gateway 需要 `codex-host-a/host-a-01/http.request`。
- 签发确认/结果没有新 grant id、binding/run/device 摘要，用户不知道签了哪条。
- 要求：候选/确认/结果完整显示 binding/run/device/operation/models/grant id/expiry；
  默认/上次选择明确；错误指出不匹配字段。

## 4. LOW / 需要 Codex 或 维护者 确认

- `configure-opencode.mjs:33-41` 原子替换不保留目标原 ACL；备份文件可能含其他 provider 的真实 key。维护者 需在真实 home 验证 ACL。
- 审计导出“不得覆盖源文件”的检查只在对话框（`CredAuditDialog.cpp:34-35`），核心 `save_request_audit_export`（`CredAuditView.cpp:111-123`）没有；建议移到核心 API 并测 symlink/hardlink。
- `CredAuditDialog.cpp:18-19` 会显示源文件 basename，而回执声称源路径不进入展示；至少统一措辞，必要时隐藏文件名。
- `CredAuditView.cpp:24-35` 只接受 `...Z`，带数字偏移或小写 `z` 的历史审计行会变成 malformed；需确认旧日志兼容。
- `CredNetworkView.cpp:119-122` 对 SSH host 校验较松（允许前导 `-`、任意 `:`/`[]`）；虽只复制不执行，仍建议拒绝前导 `-` 并校验 bracket/port。
- `UiFilePicker.cpp:30-39` 选择超过 16 个文件时静默失败，用户体验问题。

## 5. 已验证/无需立即修改

- Native endpoint 对响应中的注入 key 有跨 chunk redaction，测试有合成 key 不落入审计/响应（`tests/cred_broker_http_tests.cpp:593,601,638`）。
- 审计导出测试检查固定元数据投影（`tests/round29_tests.cpp:42`）。
- 未发现 WIP 新增测试/脚本包含真实 key；均为 `SYNTHETIC-*` / `FAKE-*` / `demo-*`。
- P1 的 `Result`/`CredLog`/`CredFolderRepository` 不被 WIP 新 API 使用；无编译冲突；native 直接 `load_folder` 保持其审计语义，是否迁移由 Codex/Player 决定。

## 6. 处理建议

1. H1–H5 修复前，不把 opencode/direct Gateway 当作可用的真实接驳；proxy 模式也需 维护者 实测。
2. Codex 优先修 H1/H2/H3/H4，并补 direct secret、encoded path、非 active row、binding expiry 测试；
   H5 和 UX-A 同分支处理，修正拒绝原因和签发对象可见性。
3. 维护者 只在修复后做 live opencode/Codex/BeeAPI/外部代理验收。
4. 本文不修改业务代码；集成分支保留为可构建的机械合并基线。
