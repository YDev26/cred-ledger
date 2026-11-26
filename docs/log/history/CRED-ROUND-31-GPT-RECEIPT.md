# ROUND-31 GPT 执行回执

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

起点 `5b59f46`；用户已确认执行顺序与范围。本文记录逐项交付，状态以 [状态板](CRED-STATUS-BOARD-2026-11-16.md) 为准。A0–A8 与 S1/S2 不代跑，不读写 live 配置或秘密，不 push/merge main。

2026-11-17 续做结果：**A9–A15 代码/合成验证全部完成，app/service 三方案设计已交付**。A14/A15 初次设计交接后，按用户“继续完成可做项”的指令实施；下文已更新为当前结果。最终 Debug build PASS，`ctest --preset debug --timeout 45` **23/23 PASS，23.47 秒**。维护者 真实桌面/live 未验收；audit symlink 子用例 SKIP。

## A9 / A10 — route 范围预检与结果

- 文件：`CredLedger/src/cred/CredRouteReadiness.{h,cpp}`、`CredLedger/src/CredRouteRequirementDialog.{h,cpp}`、`CredPermissionDialog.cpp`、`CredGrantScopeDialog.{h,cpp}`、`CMakeLists.txt`、`tests/cred_grant_write_tests.cpp`、`tests/round31_ui_tests.cpp`、`tests/cred_ui_tests.cpp`，以及本回执/状态板。
- 主窗口提供人工填写 route 要求入口；仅 prefix、AI subject、Run、node、credential、目标模型元数据。输入不读取配置文件、不持久化、不写日志。固定检查 `proxy_exec + http.request`，范围子集复用 `grant_scope_subset`，不改变 schema/writer/evaluator/gateway。
- 缺项在范围编辑器 Apply 和主窗口 Issue/Renew 前阻止；无要求或有限 grant 未指定目标模型为“未验证 route”，最终确认明确告知继续即接受该状态。候选、选中 grant 和签发结果共用三态摘要。
- “范围可用于”仅针对人工提供的要求，明确每请求仍需绑定、有效期、revision、模型与运行状态检查；不是 route 在线或 live 可用证明。不会自动猜测/读取真实 route。
- Debug `cmake --build --preset debug --parallel 4` PASS；`ctest --preset debug --timeout 45` **23/23 PASS**。新用例覆盖 use-only 缺 proxy、ready/missing/unverified、有限模型、Run 不匹配、拒绝 query/config 输入、真实合成 UI 入口/阻止/签发成功结果。
- 未验证：人工要求与真实 route 的一致性、真实布局/签发体验，需 维护者。A0–A8 状态不变。

## A13 — 当前范围拒绝诊断

- 文件：`CredLedger/src/cred/CredGrants.cpp`、`tests/cred_grants_tests.cpp`、`docs/CRED-GRANTS-EVALUATOR.md`、本回执/状态板。
- 主体/Run/node/resource/authority 相同且时间有效、未撤销的 grant 存在，但没有一个允许请求 action 时，返回稳定码 `no_active_grant_for_action`、exit 13，并关联当前 grant。当前 action 匹配但 operation/model/policy 不通过时，优先当前拒绝；全为历史失效 grant 时仍沿用历史时间/撤销原因。未合并不同 grant 的权限。
- 仅变更拒绝诊断，`StaticMatch` 的 action 与后续 policy/constraints allow 路径保持原有检查。新测试覆盖新 use-only + 旧 revoked proxy、反向顺序、新旧签发时间、operation 缺项、合法 allow、全失效与不同 node 不误关联。
- Debug build PASS；`ctest --preset debug --timeout 45` **23/23 PASS**。维护者 需核验真实 403 文案与审计关联；本轮不发 live 请求。提交前 A9/A10 为 `2fd248b`。

## A12 — 未限制模型空态

- 文件：`CredLedger/src/CredPermissionForms.cpp`、`CredLedger/src/CredGrantScopeDialog.cpp`、`tests/round31_ui_tests.cpp`、本回执/状态板。
- 空模型列表显示“允许所有模型（未限制）”并说明可追加具体模型；不伪造 model ID 或默认勾选。范围编辑器随模型文本变化显示无限制/受限/无效状态，有限名单仍不能清空放宽。
- 合成 UI 验证空态 markup、自定义追加、全不选恢复无限制提示、取消不写；已有有限模型子集/清空拒绝测试继续通过。
- Debug build PASS；`ctest --preset debug --timeout 45` **23/23 PASS**。维护者 仍需真实中英文布局/屏幕阅读器验收。A13 提交 `b9117df`。

## A11 — 权限列表分组

- 文件：`CredLedger/src/CredPermissionDialog.cpp`、`tests/cred_ui_tests.cpp`、`tests/round31_ui_tests.cpp`、本回执/状态板。
- 默认有效组（未撤销且 not_before ≤ now < expires），另有历史（撤销/过期）、待生效、全部；显示各组计数与 72 小时到期数。这里“有效”仅指 grant 时间/撤销状态，不代表当前绑定/资源/请求 allow。
- 显示行显式映射 store 索引，选中摘要、tooltip、撤销、续期、模型收窄均使用映射；保留 Grant ID/Run/Device 列。成功签发选有效/待生效组，撤销结果选历史组并定位该 ID。
- 筛选和到期计时只重绘内存快照，不刷新 grants tail CAS；模态确认 owner 禁用时跳过 timer。已有续期/撤销/模型替换/并发 CAS 全流程继续通过。
- 新用例覆盖有效/撤销/过期/待生效混合文件、默认分组、四种筛选/计数、过滤后 ID、计时无写入；原测试按显示 Grant ID 选中，避免 store 顺序假设。
- Debug build PASS；`ctest --preset debug --timeout 45` **23/23 PASS**。维护者 需真实历史数据/布局验收；未访问 live。A12 提交 `3543c53`。

## 收尾回归 — A9 直接 Issue 与 A11 到期选择

- 文件：`CredLedger/src/CredPermissionDialog.cpp`、`tests/round31_ui_tests.cpp`、`CredLedger/src/cred/CredGrants.cpp`（仅澄清诊断排序注释）、`docs/CRED-GRANTS-EVALUATOR.md`、本回执。
- A9 补测完整范围下人工 route 的 node 不匹配：主窗口直接 Issue 必须给出 execution_node_id 原因，且 grants event_count 仍为 0；恢复匹配后沿用原 writer 成功签发。
- A11 修复 timer 到期移出分组后的摘要：选中行变为剩余有效 grant 时，同步显示该 ID；无剩余行时提示切换历史/全部。保持原 CAS 快照，无文件重载或写入。
- 临时到期 fixture 实测“初始有效 → 到期移出 → 新选中 ID 与摘要一致”，有 5 秒有界等待，不调用 live 配置或 维护者 脚本。
- A13 evaluator 文档移除过时的固定 deny-code 优先级，记录当前拒绝优先、组内最新 issuance 与新 exit 13 代码。
- 最终代码 Debug build PASS；`ctest --preset debug --timeout 45` **23/23 PASS，21.92 秒**。审计 symlink 子用例仍 **SKIP**；未改 ACL。此结果覆盖本轮代码，不能替代 维护者 实机/真实 403 验收。

## app/service 授权模型 — 仅设计

- 文件：新增 `docs/CRED-APP-SERVICE-GRANT-MODEL.md`；更新本回执/状态板。
- 对比 AI credential-only、app/service 一等执行资源、credential 加精确 app/service 约束；逐项覆盖能力/限制、威胁、schema/evaluator/planner/broker/UI/审计、迁移及测试矩阵。
- 澄清源码事实：资源 closed set 已有 app，但 service 未进入；Human app 元数据授权不等于 AI app 执行或秘密访问。近期建议维持 AI credential-only，账号/服务可作为未来元数据筛选。
- 验证：设计对照仓库源码；无行为变更，无新增测试。最终现有代码 Debug build + `ctest --preset debug` **23/23 PASS**，不代表备选模型实现通过。
- 未完成：方案选择、任何新筛选/约束/资源语义及迁移均未实施。未来实现需临时数据安全矩阵与 维护者 真实账号/客户端验证；本轮无需 live 操作。
- 2026-11-17 用户决定：近期采用方案 1（AI credential-only）；方案 3（精确 app/service 约束）记录为后续候选；不新增 JSONL，`credentials.jsonl`/`apps.jsonl` 维持两类；方案 1 的筛选 UI 仍未实施。

## A15 — AI / Human 统一签发导航与摘要

- 文件：新增 `CredLedger/src/CredIssuanceNavigation.{h,cpp}`；修改 `CredPermissionDialog.cpp`、`CredRouteRequirementDialog.cpp`、`CMakeLists.txt`、`tests/round31_ui_tests.cpp`；设计与实现记录 `docs/CRED-HUMAN-AI-ISSUANCE-DESIGN.md`，以及本回执/状态板。
- 新增“新建授权…”入口，首次无默认主体，未选不能继续；明确 AI/Human 后清空旧 AI candidate/scope/route。AI 要求重新选择 binding/候选，Human 使用现有独立表单。导航取消无写入且不清旧草案。Human 原直达入口保留。
- 两条路径共用只读确认摘要：subject_type、human issuer、subject、动作/资源/Run/node/operation/model/expiry；Human 标 human_id 和 AI route 不适用。没有共用或绕过 AI planner 与 Human validator，没有扩展资源/动作语义，原重验与 writer/CAS 保留。
- 新合成 UI 测试覆盖未选/取消/切换、AI fresh candidate、Human 入口保留、AI subject 与 human issuer 分离、Human 成功写入与精确结果 ID、确认期间并发追加使 Human 写入 CAS 失败且不重试。沿用现有 binding ceiling、模型、Human 动作矩阵、有效期等回归；测试使用 demo 副本/临时文件。
- 验证：最终 Debug build PASS；全量 `ctest --preset debug --timeout 45` **23/23 PASS，23.47 秒**。代码/合成完成；仍需 维护者 真实签发、键盘/辅助技术与中英文视觉验收。本轮没有代跑。

## A14 / T6 — 每窗口动态 DPI 与小屏可达布局

- 基础文件：新增 `CredLedger/src/UiDpi.cpp`；修改 `UiTheme.{h,cpp}`、`UiControls.cpp`、`UiModal.cpp`、`AppWindow.cpp`、`main.cpp`、`WelcomeUi.cpp`、`CredFolderUi.cpp`、`GitHelperUi.cpp`、`CMakeLists.txt`。
- 工具接线文件：`CredAiHttpDialog.cpp`、`CredAuditDialog.cpp`、`CredGatewayDialog.cpp`、`CredGatewayEditor.cpp`、`CredGrantScopeDialog.cpp`、`CredHistoryDialog.cpp`、`CredNetworkDialog.cpp`、`CredPermissionDialog.cpp`、`CredPermissionForms.cpp`、`CredPermissionHelp.cpp`、`CredRawDialog.cpp`、`CredRecordDialog.cpp`、`CredRouteRequirementDialog.cpp`、`CredServiceApiDialog.cpp`，以及新导航。
- 测试文件：新增 `tests/ui_dpi_tests.{h,cpp}`；修改 `tests/cred_ui_tests.cpp`、`tests/round23_tests.cpp`、`tests/round29_tests.cpp`、`tests/round31_ui_tests.cpp`。设计/证据文档：`docs/CRED-DYNAMIC-DPI-PLAN.md`、本回执/状态板。
- 实施 PMv2、每窗口 DPI 与 RAII 嵌套恢复、按 DPI 缓存字体和 role、公共字体/列/下拉框/edit margin/tooltip 度量刷新、列表/导航行高、原地重排与滚动位置转换。首次 DPI 提前记录；奇数像素度量按原比例缩放避免漂移；下拉宽度在布局后应用避免 Windows 旧宽度下限。
- 主窗小屏保留完整逻辑工作区并可双向滚动；工具保留最小内容宽高，焦点可滚入。Network 使用 owner 屏幕工作区，Git helper 保留限宽前内容范围；不重建页面/detail、不重载目录、不改未保存草案，刷新期间暂缓后台结果应用。
- 合成覆盖 96/120/144/192/240 多轮往返、独立双窗口与 context 恢复、字体 role/GDI 缓存稳定、奇数宽度无漂移、焦点/光标/草案/list/combo 选择、活跃记录 detail 控件/掩码/clipboard 状态保留、长表单双向滚动与各工具动作可达/不重叠。英文进程覆盖 shell/synthetic host；不能声称全部英文工具视觉验收。
- 验证：最终 Debug build PASS；全量 `ctest --preset debug --timeout 45` **23/23 PASS，23.47 秒**；`git diff --check` PASS。代码/合成完成；真实双屏 100↔150/200%、首次副屏、跨屏/最大化、tooltip/dropdown、系统图标/非客户区、键盘/辅助技术仍需 维护者。Gate G 未验收。

## 提交与交付边界

| 提交 | 内容 |
| --- | --- |
| `2fd248b` | A9/A10 route 范围预检与结果、核心/合成 UI 测试 |
| `b9117df` | A13 当前拒绝诊断与 evaluator 回归 |
| `3543c53` | A12 未限制模型空态 |
| `ff428fa` | A11 有效/历史/待生效/全部筛选与 ID 映射 |
| `23fc5f9` | A9 直接 Issue 阻止回归、A11 到期摘要、evaluator 文档 |
| `6c5492d` | app/service 三方案、A15 流程设计及 A14 首次调查交接 |
| `8c753d4` | A14/T6 动态 DPI 与 A15 统一导航代码、全窗口接线与合成回归 |

续做文档同步本回执、状态板、DPI 计划、AI/Human 设计及 ROUND-30 剩余清单；文档提交 ID 以 `git log` 为准。文件清单逐项列于上文，代码提交共 33 文件。

A9–A15 代码与合成验证完成；app/service 仅设计，任何新授权模型语义/迁移未实施。A0–A8 Gate 与 S1/S2 仍归 维护者；未读取/写入 live secret/config/home/审计或 `D:\Backup\creds`，未改 credential helper/ACL，未运行 维护者 验收脚本，未 push/merge main。sccache 本轮不做。审计 symlink 子用例仍 SKIP（权限），有权限环境需 维护者 补验。
