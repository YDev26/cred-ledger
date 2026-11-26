# OPT-02：统一工作区、凭证代理与双托盘

> 文件版号：v3 · 日期：2026-11-19 · 状态：实施历史保留；§14 单独 R6 稿尚未发送，已由 R6/R7 合并任务书取代，见本节下方入口 · 读者：用户 / 设计会话 / Sol · 来源：用户已确认的[首页与托盘规则](../ui/CRED-CREDENTIAL-PROXY-HOME-DECISION.md)、[统一工作区](../ui/CRED-UNIFIED-WORKSPACE-DECISION.md)、当前 UI 源码与 OPT-01 复核；唯一项目状态见 [STATUS](../../log/STATUS.md)。

**当前唯一待发送任务书：[R6/R7 配置驱动工作区计划](CRED-OPT-02-R67-CONFIG-WORKSPACE-PLAN.md)。** 用户确认 R6 尚未转交，要求本轮纳入功能/用户 JSONL 和公共逻辑迁移；本文旧英文交接不再作为当前指令。

## 1. 本轮结果与分工

人类通过同一个主窗口使用凭证管理、Git 助手和凭证代理；主要功能使用大页面，聚焦编辑最多二级，只读提示才可三级。首页保留原视觉语言，新增凭证代理入口与 OFF / ON。绿色盾牌代表管理，绿色描边白色钥匙代表运行中的代理。

本会话完成设计和独立复核，Sol 实施、验证并返回回执。OPT-01 不重做。此次不新增 AI 协议、端口、daemon、开机任务、依赖框架或自动安装流程；不修改授权、修订/CAS、HTTP、审计与 CLI 返回码语义。改动范围为 UI、必要的 host 生命周期装配、资源、相关测试及文档。后台状态适配可复用已有控制器，不重新实现业务判据。

## 2. 当前实现与迁移入口

| 当前入口 | 本轮目标 |
|---|---|
| `WelcomeUi` / `AppActions` | 首页新入口，标题与右侧状态胶囊均导航到代理页，点击不启停；两者各有键盘焦点 |
| `AppWindow` / `PageLayer` | 首页、凭证管理、Git、代理、权限五类主页面；页面替换不销毁运行服务或丢弃草稿 |
| `CredFolderUi` / `CredFolderController` | 保留集合与列表能力，接统一页面导航、详情和编辑状态 |
| `GitHelperUi` 的 `ShowGitHelperDialog` | 主任务迁入一级页面；复用现有构建预览、应用、移除逻辑 |
| `CredGatewayDialog` 的 `ShowAiAccessDialog` | 主任务迁入代理一级页面，配置、路由、授权摘要、运行状态在页内展示 |
| `CredGatewayEditor` / `CredRecordDialog` / `CredRawDialog` | 聚焦编辑为二级；原始 JSON 为高级编辑路径，仍受校验，不要求普通用户使用 |
| `CredPermissionDialog` / `CredAiHttpDialog` / `CredGrantScopeDialog` / `CredRouteRequirementDialog` / `CredServiceApiDialog` | 权限主面板为一级，签发/续期/范围等聚焦任务为二级；从二级再打开的编辑改为当前编辑窗口内部区域或步骤 |
| `CredAuditDialog` / `CredHistoryDialog` / `CredNetworkDialog` | 逐项核对调用者；可在一级页签或二级展示，编辑内容不得落入三级 |
| `AiAccessTray` / `GatewayController` / `NativeEndpoint` | 分离管理托盘与代理托盘身份，复用服务状态来源；移除代理托盘独立复选框 |
| `AppIcon` / `src/resources` | 绿色盾牌原样保留，独立新增钥匙图标资源与可复现生成来源 |

执行前现状证据（原字节与旧测试已留存）：AppWindow 的 AppState 同时持有 gateway、native、tray；WM_CLOSE 按 tray.Enabled 隐藏窗口；WM_DESTROY 直接 PostQuitMessage。AiAccessTray 当前使用盾牌且菜单混合启动代理与退出管理器。不能只换图标而保留这套耦合关系。

Sol 开始时把所有可达编辑入口补入迁移表并标出实际调用链。系统文件选择器保留原生实现，列为平台对话框例外；不要为了窗口层级重写文件选择器。

## 3. 一级页面与草稿约定

共用页面标题、对象来源、返回/导航、主体与结果反馈。首页保留打开凭证夹、Git 助手，新增凭证代理于 Git 下方、退出上方；已有其他入口核实后保留，不把网络隧道并入凭证代理。

| 页面 | 主体布局 | 主要动作 |
|---|---|---|
| 凭证管理 | 集合导航、记录表格、选中记录详情 | 打开、搜索、增改删/恢复；权限和历史沿用既有校验 |
| Git 助手 | 仓库/范围/凭证选择、当前状态、变更预览 | 先预览再应用，移除使用原逻辑；不会因保存草稿安装 helper |
| 凭证代理 | 当前控制对象与配置、路由列表、服务/授权摘要、运行状态 | 选择/编辑配置、保存、启动/停止；展示生效配置与待应用修改的区别 |

统一流程为打开对象、读取字段契约、显示表头/内容、编辑草稿、校验、保存/应用、刷新。复用 FileContract/ui-contract.jsonl 的实际能力和数据字段；英文键、中文标签，敏感/隐藏/只读规则不弱化。JSONL 没有表头行，不新造“表头记录”。Git 和代理配置不复制成另一份 JSONL。

草稿按对象持有，不寄存在即将被 PageLayer 销毁的控件内。离开有未保存修改的页面或关闭编辑器时提供保存/放弃/取消；保存失败或冲突停留原处并保留草稿。页面返回恢复选中项、筛选和滚动；后台回调不得写入已经销毁的窗口。保存配置不会自动重启代理；签发、撤销、Git 应用、代理启停分别调用既有业务操作。

## 4. 代理控制范围与状态

本轮复用两个已存在的后端：进程内 NativeEndpoint 和 GatewayController 管理的明确 Node 配置。它们的认证、协议能力和端口差异不统一。代理页必须显示当前选中的控制对象；首次没有配置时点击胶囊进入代理页选择配置，保持 OFF，不能自动寻找真实凭证。

代理页显式启动命令只启动用户当前选定、校验通过的一个对象，不同时启动所有后端。控制器记录本 UI 已明确接管的实例集合；只要集合中有运行实例，首页为 ON 并显示一个代理托盘。多个实例时状态区显示数量与各实例，托盘“停止代理”停止该受管集合；首页 OFF/ON 仅导航，逐项报告结果；单项停止放在代理页。不得接管或停止未选择的外部实例，不能仅凭某端口监听判断它属于本项目。

普通冷启动不自动恢复运行，为 OFF 且无代理托盘；现有显式 `--native-config` 启动语义保留并汇入同一状态源。选择已运行的受管 Node 配置时先核实并显示 ON，不能为了“默认 OFF”停止它。配置重选不丢失旧运行实例的控制；已有实例需按规范路径/后端身份去重。状态“运行中”只证明本地后端运行，不证明上游凭证有效或 provider 可用。

| 状态/事件 | 页面与开关 | 代理托盘 |
|---|---|---|
| 全部确认停止 | OFF | 无 |
| 启动中 | 显示启动中，防重复操作；不提前报告 ON | 首个实例尚未成功时不创建 |
| 至少一个实例已确认运行 | ON | 绿色描边白色钥匙 |
| 停止中 | 显示停止中，不能提前报告 OFF | 保留至确认全部停止 |
| 启动失败且无运行实例 | OFF，显示原因和恢复动作 | 无 |
| 部分停止失败，仍有运行实例 | ON，标出失败实例 | 保留 |
| 最后一个实例意外停止 | OFF，记录原因并通知 | 移除 |
| 状态查询失败/未知 | 显示“状态待确认”，首页导航保持可用；显式启动受校验限制，保留最后确认状态及时间并重查 | 不凭一次查询失败删除可能仍运行的图标 |

状态未知是异常恢复，不是第三种正常工作模式；不得把未知编码为 stopped。窗口隐藏、打开二级窗口时仍应进行状态同步，不能沿用 IsWindowEnabled 为 false 就永远停止轮询的路径。

## 5. 双托盘与生命周期

默认关闭管理界面时不保留盾牌托盘；若代理运行，后台宿主仅为代理继续存在，关闭管理不能销毁 NativeEndpoint。可提供会话内显式“最小化到管理托盘”，沿用盾牌，不新增持久用户配置文件。两个托盘使用独立 ID/回调与资源；可同时存在，任一退出不误关另一功能。

| 入口 | 操作 |
|---|---|
| 管理盾牌双击/菜单 | 打开凭证管理；退出凭证管理 |
| 代理钥匙双击/菜单 | 打开凭证代理；只读运行摘要；停止代理；停止并退出代理 |
| 管理窗口关闭/首页退出 | 处理草稿与既有剪贴板清理；移除管理托盘；代理继续运行时保留宿主，页面可重建 |
| 代理页面返回/关闭主窗口 | 页面关闭，运行服务和钥匙托盘保留；有草稿先处理 |
| 停止并退出代理 | 确认受管集合均停止后移除钥匙托盘；管理界面若仍打开则保留 |
| 无窗口、无管理驻留、无运行/待确认代理且无待完成操作 | 才可结束宿主消息循环 |

不要用“是否有 HWND”决定服务生命期，也不要为两个图标新增两个可执行程序。可抽出应用会话/代理运行控制器，让页面仅订阅状态；宿主窗口或隐藏消息窗口负责通知和计时。服务开始/停止不得阻塞界面，沿用后端既有请求终止语义并告知用户，不承诺上游请求被撤销。

图标采用代码/矢量来源，透明背景、白色钥匙主体与绿色轮廓，适配 16/20/24/32/48 像素及高 DPI；不替换应用盾牌图标。轮廓在明暗任务栏均可辨认；提示文字区分管理/代理，状态不能只靠颜色表达。无需引入图像生成服务或运行时 Python/Pillow 依赖。

Shell_NotifyIcon 添加失败：保持可见错误界面，对本次新启动实例尝试停止回滚；若回滚失败或既有实例仍运行，明确报告状态，不能伪报 OFF 或直接静默退出。Explorer 重启后依据当前状态重建所需图标，停止后不得复活钥匙。系统托盘可能在折叠区域，手册解释位置；正常产品规则仍是代理运行才有钥匙，不以图标加入成功单独证明服务运行。

## 6. 分批待办（U0–U5，共 24 项）

### U0：基线与窗口清点

- [x] U0.1 保存 HEAD、工作区状态、相关文件摘要和现有测试注册，保留未提交工作；根项少于 16。
- [x] U0.2 补齐第 2 节窗口/调用者/目标层级迁移表，覆盖嵌套编辑及系统选择器例外。
- [x] U0.3 固定第 4、5 节状态与关闭矩阵，记录现有 Native/Node 兼容入口与运行所有权。
- [x] U0.4 用合成配置建立可复跑的旧行为基线，区分本批有意改变的 UI 行为与必须保留的业务语义。

### U1：运行状态与双托盘

- [x] U1.1 抽离运行控制与页面生命周期，接入 Native/Node 状态、集合去重、隐藏窗口持续刷新。
- [x] U1.2 实现状态转换及启停去重、部分失败、未知状态重查；普通启动 OFF、显式启动兼容。
- [x] U1.3 拆分管理/代理托盘身份与菜单，新增钥匙资源及生成来源，去掉代理托盘独立复选框。
- [x] U1.4 实现关闭/退出矩阵、最后宿主释放、Explorer 重建、图标失败恢复及对应合成测试。

### U2：首页与一级页面

- [x] U2.1 首页新增凭证代理入口与可键盘操作的 OFF / ON；原标题导航/胶囊启停已由 R5 改为共同导航，历史证据保留。
- [x] U2.2 复用 PageLayer/布局能力构建原四页面导航（R5 扩为五类），凭证夹上下文独立保存；创建页面失败保留原页面。
- [x] U2.3 Git 主任务迁入一级，保持预览/应用/移除逻辑及配置范围；测试只用临时仓库和隔离配置。
- [x] U2.4 代理主任务迁入一级，显示控制对象、配置/路由/授权摘要及实际运行状态，保留原高级入口能力。

### U3：二级编辑与共享交互

- [x] U3.1 把迁移表中的嵌套编辑收敛到二级内部步骤/分区，保留签发/重验/CAS、焦点和取消语义。
- [x] U3.2 从现有消费者提取共享字段描述/列表详情/校验反馈，至少在实际页面复用，不建空框架。
- [x] U3.3 落实草稿保存/放弃/取消、配置保存与应用分离、冲突保留及返回恢复；不持久化秘密草稿。
- [x] U3.4 错误就地反馈，必要只读提示最多三级；核对所有可达编辑入口，不以隐藏按钮代替迁移。

### U4：验证与体验

- [x] U4.1 状态/生命周期合成矩阵通过，覆盖失败、服务异常终止、菜单路由、反复打开关闭及迟到回调。
- [x] U4.2 页面/编辑合成回归通过，覆盖保存失败、取消、CAS 冲突、敏感字段、Git 预览与代理配置不自动启用。
- [x] U4.3 完成双语、键盘焦点、96–240 DPI、小屏滚动检查；提供可复现预览，实机检查与自动结果分列。
- [x] U4.4 Debug/Release 构建和全量 CTest、原版 SkipLive、结构/链接/反例检查通过；失败据实修复和记录。

### U5：文档与交回

- [x] U5.1 更新用户手册关闭/退出/托盘指南、运行状态与失败恢复；AI 文档只修受影响的 GUI 定位。
- [x] U5.2 更新模块责任、资源和源码索引；新增文件归原有目录，不增加根项。
- [x] U5.3 更新本计划复选框、STATUS 与单独 OPT-02 执行回执，记录命令/退出码、偏差和未验证项。
- [x] U5.4 重生成离线页并检查漂移，完成文件保全与范围审计，返回给设计会话复核。

## 7. 验收证据与边界

必要测试必须针对行为：管理关闭后代理仍可服务，停止代理后管理仍可编辑；代理 OFF 没有钥匙、ON 有钥匙；停止失败不伪报 OFF；未配置/重复点击不误启动；旧显式启动汇入状态；多个受管实例部分停止失败；隐藏/模态期间状态更新；Explorer 恢复与通知失败；草稿/CAS/敏感字段及页面生命周期。Shell、服务状态使用可注入适配做合成验证，真实 Explorer/图标可见性另列人工验收，不能用模拟 PASS 冒充实机。

执行 AGENTS 的共享预设与完整验证命令；追加 `node tests/integration/structure_checks_tests.mjs` 和 `node scripts/dev/generate-guide.mjs --check`。保留原测试名，新增必要测试优先加入现有 UI 目标。真实桌面、真实任务/ACL、客户端 home 和 provider 请求不在自动执行范围。没有 live 环境不阻止合成实现交付，但回执明确标为未验收。

本计划要求的状态变化是 UI/生命周期有意变更，授权与网络行为不是。若当前后端不能可靠确认停止或无法保留运行所有权，报告具体证据，不靠删除托盘、杀未知进程或重装任务掩盖。常规布局、命名和重构由 Sol 自主完成；确需改变已确认用户行为的冲突交回设计会话，同时继续独立任务。

## 8. 给 Sol 的执行指令

```text
Implement docs/design/engineering/CRED-OPT-02-WORKSPACE-AND-TRAYS-PLAN.md,
U0 through U5 (24 tasks), after reading AGENTS.md and the required entry/status.
Preserve all existing uncommitted work. OPT-01 is complete; do not redo it.
Follow the confirmed workspace, window-level, proxy state, and dual-tray rules.
Use the current Native and managed Node adapters without changing authorization,
HTTP contracts, audit semantics, revisions/CAS, CLI behavior, or installed tasks.
Keep application runtime ownership independent of visible page lifetime.
Use synthetic fixtures, isolated Git configuration, and explicit SkipLive only.
Update task checkboxes with actual evidence, STATUS.md, and create
docs/log/OPT-02-EXECUTION-RECEIPT.md with its direct-parent index entry.
Regenerate the offline guide and run the required checks. Record actual commands,
exit codes, deviations, and unverified desktop/live behavior. Do not commit,
push, deploy, contact providers, or modify live credentials/tasks/client homes.
Return a concise Chinese receipt for the separate design/review session.
```

## 9. 执行证据

窗口调用链、兼容/关闭矩阵、失败修正和验证见 [OPT-02 执行回执](../../log/OPT-02-EXECUTION-RECEIPT.md)。复选框只按实际证据更新；桌面/live 仍另验。

逐项证据见回执 §8；U4.3 的完成指双语／焦点／DPI／小屏合成检查及可复现预览交付，真实桌面、任务栏和多屏验收仍开放，不以勾选替代实机验收。

## 10. 独立复核补修（R1–R3，已完成）

U0–U5 保留实施历史，不撤销已有成果；2026-11-18 独立复核发现以下问题，当时要求补修后再交回。原复现见执行回执 §9，已完成的返工与回归见 §10–§11；独立设计复核与真实桌面/live 验收仍另行记录。

- [x] R1（P2）：恢复 `--native-config` 的相对配置文件路径兼容。现有 loader 接受相对文件路径，ProxyRuntime::Select 新增 is_absolute 拒绝，AppWindow 的 WM_APP+92 又忽略 Select 失败。按调用时工作目录解析并保存稳定绝对路径，再规范化去重；配置内容内部的绝对路径要求保持。选择失败不得继续 StartSelected 启动之前选中的对象，须给出可见错误。补充相对/绝对路径指向同一配置、失败不误启动旧选择的回归。
- [x] R2（P2）：运行实例停止不依赖磁盘配置仍有效。CredGatewayDialog::RenderStatus 为运行实例启用 Stop，但 Control 在调用 runtime->StopSelected 前无条件 `if(!state.valid)return`，配置丢失/损坏并刷新后按钮无效。只对确实需要有效配置的启动操作施加校验，停止使用已持有实例身份和现有后端控制边界；若 Node 后端自身无法验证，应显示实际失败并保留运行/未知状态，不绕过验证或杀未知进程。补充 Native 假运行实例在文件缺失/无效时仍发出停止请求、停止失败仍保留 ON 的页面行为测试。
- [x] R3（P3）：恢复首页已确认辅助说明：“允许应用在授权范围内调用服务，无需向其提供真实密钥”；英文：“Let applications call services within their granted permissions without receiving the actual keys.” 当前 WelcomeUi 改成“本地代理 · 配置与运行状态”，不是已确认措辞。根据文本长度调整换行/高度，检查中英文、小屏与 DPI，不为放下文案截断关键信息。

Sol 顺序处理 R1、R2、R3，保留现有未提交改动，先复现再修复前两项并加入行为回归；不重做整个 U0–U5。修复后按本计划完成受影响测试与两配置/SkipLive 验证，更新本节复选框、同一 OPT-02 回执和 STATUS；不要另开一套当前状态。真实桌面/live 继续分列。设计会话本次未修改产品代码。

## 11. 当前唯一任务单：R4 动态 DPI 回归稳定性

本节 R4 保留；用户后续追加首页问题，当前同一批范围扩展为 **R4 + 第 12 节 R5**。下方旧交接中的“只做 R4”由第 12 节统一指令替代，仍不启动 OPT-03。

2026-11-18 设计复核确认 R1–R3 的实现与相应测试已补齐，原文档锚点已修复。但独立运行 UI 两项时，cred_ui_tests 在输出 138 条 OPT-02 断言通过后失败于 `Top-level window must handle WM_DPICHANGED`；同命令一次复跑 2/2 通过。根因未确认，不能宣称产品 DPI 缺陷或环境问题已定性。证据见同一执行回执 §12。

本任务取代先前口头“立即启动 OPT-03”的交接。按用户要求严格采用“设计任务 → Sol 执行 → 设计复核”，本次只做 R4，完成后交回；不自动继续 OPT-03，不重做已完成 R1–R3。

- [x] R4.1 保全当前源码与测试基线、首次失败日志及一次重跑通过记录。给 DPI Change/TestWindowDpi 和调用阶段加入最小失败诊断：调用用例、窗口类、HWND 是否有效、parent/root/owner、线程、发送前后 DPI、目标 DPI、DpiUpdating 和关键消息次序；不输出配置体或秘密。
- [x] R4.2 有界复现并定位：优先检查 TestOpt02 后的 TestDynamicDpi/TestAdditionalDpiTools、计时器驱动、窗口查找/复用、销毁/消息重入、DPI 更新标记寿命。区分生产错误、测试目标/顺序错误和 OS 事件交互；相邻原 Workspace bounds 间歇失败只作线索，不预设同根。保存每次结果，不以循环跑到绿为验收。
- [x] R4.3 按证据最小修复，并构造能稳定触发对应次序/条件的回归。不得删除/放宽 DPI 断言、固定忽略某个缩放、吞掉失败、增加自动重试或以长 sleep 掩盖问题。若不能确认根因，明确未解决并返回证据，不把“未再出现”写成修复完成。
- [ ] R4.4 根因修复后以预先固定的少量运行验证（建议 Debug 聚焦 UI 连续 3 次，任何一次失败都保留），再执行两配置全量构建/CTest 与原版 SkipLive；更新同一回执、STATUS、计划及离线页，分列实机/live 边界，交回设计会话。若只增加诊断而未修复，不声称本项完成。

```text
Execute only section 11 (R4.1-R4.4) of
docs/design/engineering/CRED-OPT-02-WORKSPACE-AND-TRAYS-PLAN.md.
Evidence is in OPT-02-EXECUTION-RECEIPT.md section 12 and
build/opt-02-review/review-r123-dpi-failure.log.
Preserve R1-R3 fixes and all uncommitted work. Diagnose the intermittent DPI
failure before assigning a cause; keep every failed run and do not retry to green.
Apply the smallest evidence-backed production or test fix and a deterministic
regression. Retain existing assertions and all registered tests.
Update the same receipt, STATUS, plan and offline guide with actual results.
Return to the design session after R4. Do not start OPT-03, commit, push,
deploy, change live configuration/tasks/client homes, or contact providers.
```


R1–R3 已在本批返工完成：相对路径先解析为稳定绝对身份并拒绝空选择继续启动；停止动作不再受失效磁盘配置阻挡；首页说明恢复中英文确认文本并按字体测量布局。新增合成回归见回执 §10–§11，真实桌面/live 边界仍不变。

## 12. 首页补充：R5 布局层级、胶囊导航与双语

用户报告当前首页胶囊不可用、层级错乱，明确要求优化层级、胶囊点击与“凭证代理”按钮相同、中英文首页均优化。此处“凭证代理”沿用 Credential Proxy，不改成 Voucher Agent。当前用户要求覆盖前文“标题导航、胶囊直接启停”的旧交互；旧实施回执保留历史。

### 当前交互与布局约束

- 胶囊和凭证代理标题是同一一级工作区的两个入口，调用同一导航动作，不新开小窗口，不因点击任何一个入口启动或停止服务。保留胶囊形态和实际 OFF / ON 状态展示，作为可点击状态入口；可访问名称/提示用“打开凭证代理，当前状态……”表达，不能向辅助工具声称它是直接切换服务的开关。
- 未配置、OFF、ON、启动中、停止中、状态未知都能进入代理页查看/处理。不能因为后端 Busy/Unknown 就禁用入口；模态编辑/未保存草稿仍服从统一导航规则，不绕过二级窗口。胶囊与标题的行为保持一致。
- 代理页与托盘沿用现有显式启停命令；托盘仍按实际运行事实显示。首页点击不修改运行状态，不缓存第二份 ON/OFF。过渡/未知状态就近明确说明，不用无反馈的禁用状态代替解释。
- “层级”先按首页视觉排列、控件父子/Z 顺序、页面导航及一级/二级窗口关系一起核对，不预设具体根因。主要内容为品牌/简介、主功能入口卡、辅助说明/页脚；主功能依次保留打开凭证夹、Git 助手、凭证代理、退出，代理说明隶属代理行。避免卡片、说明、退出、页脚互相覆盖或残影。
- 中英文分别用实际字体测量。中文模式以中文为主，英文模式以英文为主；产品名及 OFF / ON 保留，已确认用途说明完整。主要操作在常用小窗口优先重排/换行/纵向滚动，不以横向滚动才能看见主要入口作为默认优化结果。极小视口的兜底边界明确记录。保留既有键盘、焦点、DPI 功能，不重做整套主题。

### R5 待办

**入口命名与权限一级页补充（2026-11-18）：** 所有人类界面中的代理功能入口统一为“凭证代理 / Credential Proxy”，包括凭证夹侧栏当前硬编码的 AI Access / Gateway、主导航、标题、提示和托盘；技术后端名称 Native/Node Gateway、协议/CLI 标识及历史回执不做机械替换。权限管理提升为同一主窗口的一级工作区，与凭证管理、Git 助手、凭证代理同级，连同首页形成五类页面；旧四页数量或权限主面板必须模态的断言属于此次有意调整。

权限一级页显示当前凭证夹/授权对象上下文、主体与授权列表、筛选/分组、选中项详情及操作区，复用现有权限能力，不新增授权规则或数据源。主导航增加“权限管理 / Permissions Management”；凭证夹侧栏、代理页的权限入口均进入同一权限工作区，并保留调用方的明确凭证夹上下文，不能静默使用另一个夹的 grant。未选择凭证夹时展示明确空态与选择入口，不读取默认真实目录。切换凭证夹需刷新数据与失效选择，不带入上一夹的编辑对象；返回恢复仍有效的上下文。

权限主面板不再是小弹窗。签发/续期/范围等聚焦编辑属于二级，在其内部用步骤/分区容纳后续编辑；三级只读提示。保留原 Human/AI 导航、独立重验、确认、CAS、撤销、审计及错误语义。权限数据改变后刷新权限页与相关凭证/代理摘要，不把刷新消息错误发给当时恰好激活的无关页面。权限页接入 R5.5 的返回历史、草稿保护、键盘与 DPI 规则；无需额外独立进程或托盘，也不要求改动已确认首页入口顺序。

**右上角返回补充（2026-11-18）：** 主窗口一级工作区的内容标题栏右上角增加“返回”（中文）/“Back”（英文），不占用系统关闭按钮区域。返回实际上一页，不固定跳首页；例如首页 → Git → 代理，返回应先到 Git，再到首页。保留页面对象、筛选、选中项、草稿和滚动上下文。只在导航成功后登记历史，点击当前页不重复入栈；返回失败或草稿选择取消时历史不弹出。首页无历史时隐藏；直接从托盘打开且没有历史时，允许返回首页作为兜底。只保留会话导航状态，不保存秘密到历史、不自动重开已关闭凭证夹。返回不启停代理，不创建新窗口；二级模态/内部步骤沿用自身返回与草稿约定，主窗口返回不能越过活动模态。控件有 Tab 焦点与 Enter/Space 操作，中英文及高 DPI 下不得遮住标题或主要动作。

- [x] R5.1 用 synthetic 场景核对胶囊消息路由、enabled 状态和布局/窗口层级，记录具体根因与中英文修改前预览；没有真实桌面证据时明确只做离屏/合成观察。与 R4 DPI 问题分别归因。
- [x] R5.2 让标题与胶囊共享一级导航；移除胶囊直接 StartSelected/StopAll 和因代理忙/未知而禁用导航的旧逻辑，保留模态/草稿保护。验证鼠标、Tab、Enter/Space 等价可达。
- [x] R5.3 按新层级整理首页布局与中英文文案/换行，覆盖 96/120/144/192/240 DPI、窗口缩放、返回页面和重绘，修正遮挡/重叠/焦点不可达。提供中文和英文的修改后可复现预览及尺寸/DPI 信息。
- [ ] R5.4 验证无配置、OFF、ON、Busy、Unknown 下两入口导航一致且启停计数不变；代理页/托盘显式启停仍有效、双托盘/关闭规则不变。更新用户手册和设计规则，保留历史证据；与 R4 合并进行最终两配置/SkipLive/文档检查，交回同一回执。
- [x] R5.5 实现标题栏右上角本地化“返回 / Back”与会话页面历史，覆盖跨功能逐页返回、首次进入兜底、重复导航、失败/取消不消耗历史、页面上下文恢复和运行状态不变。把中文/英文返回控件加入布局预览及小窗口/DPI/键盘验证，与 R5.4 一起收尾。

### 当前统一交接指令

- [x] R5.6 核对并统一当前人类界面的代理入口名称，修复凭证夹侧栏硬编码 AI Access / Gateway，使用同一语言资源；覆盖中英文入口文本和导航一致性，不改技术协议标识。
- [x] R5.7 把权限主面板迁入一级工作区并接入主导航、凭证夹/代理入口及 Back；复用既有权限内容和业务链，聚焦编辑保留二级。验证不同凭证夹上下文、空态、切换后的过期选择、返回与修改后的关联刷新。
- [ ] R5.8 补权限一级页/二级编辑层级、中英文、小窗口/DPI/焦点回归及可复现预览；保留签发/撤销/续期/CAS 等旧业务测试。与 R4/R5 其余项统一验收、更新同一回执；不另起并行批。

```text
Update the active OPT-02 scope to section 11 R4 plus section 12 R5.
Preserve completed R1-R3 work; this is one sequential batch, not a parallel task.
The user's latest instruction supersedes the original capsule-toggle behavior:
both homepage capsule and Credential Proxy title must navigate to the same
primary proxy workspace. Neither click starts or stops a service.
Keep OFF/ON as actual-state presentation; navigation remains usable while the
backend is busy or unknown, subject to the same modal/draft navigation rules.
Repair homepage hierarchy/layout and optimize Chinese and English presentation.
Include R5.5: add a top-right localized Back button in the workspace content
header, with actual previous-page history, draft/modal protection, and preserved
page context. Back navigation must not start/stop services or open extra windows.
Include R5.6-R5.8: unify human-facing proxy entry labels as Credential Proxy,
including the credential-folder sidebar. Promote Permissions Management to a
primary workspace page with shared navigation/Back, explicit folder context,
and existing permission workflows. Keep focused editors at level two, retain
authorization/CAS/audit semantics, and validate context changes and refreshes.
Retain explicit start/stop in the proxy page/tray and existing runtime semantics.
Diagnose R4 independently; do not assume the homepage changes cure the DPI failure.
Use synthetic tests and reproducible bilingual previews; record desktop limits.
Update the same OPT-02 receipt, STATUS, plan, manuals and offline guide.
Return to the design session after R4/R5. Do not start OPT-03 or deploy/commit.
```

## 13. 用户最新修正：同屏双语与验证成本（2026-11-19）

本节覆盖前文“中文模式/英文模式”的单语解释。用户确认所有应用界面本轮统一同屏中英文：中文在前、英文在后，短标签用斜线，长文可上下两行；协议标识、路径与用户数据不变。复用固定词汇表与绘制层，不增添另一套运行状态。Windows 系统选择器/运行库框由系统决定语言。旧单语预览保留历史，当前预览见回执追加节。

用户要求日常迭代采用受影响范围的聚焦验证，不重复无变化的全量回归。全量用于阶段收尾/发布前/跨模块风险；本轮已实际执行的全量与失败照实保留，当前官方 SkipLive 的 UI timeout 不能记为通过。R4.4、R5.4/R5.8 的统一验收部分仍开放，产品实现证据与实机/live 分开。

## 14. 下一份唯一任务单：R6 可读性与稳定性收尾（2026-11-19）

**后续修订：** 此标题及下方待办保留起草历史，R6 单独稿尚未发出，已并入 [R6/R7 唯一任务书](CRED-OPT-02-R67-CONFIG-WORKSPACE-PLAN.md)。其中 C0–C5 重排实现/布局/验证顺序；本节作为缺口与约束参考，不要求先独立完成本节再做新功能。

本单由设计会话复核回执 §13–§16 后编制，供用户转交 Sol；不表示已开工。不重做已交付的同屏翻译、首页导航或权限迁移，不启动 OPT-03。用户关于聚焦验证及任务结束后个人 Gitea 备份的最新要求覆盖本计划旧交接中机械全测和禁止 commit/push 的指令；merge、部署和公开发布仍不在范围。

### 复核输入与具体缺口

设计复核及证据边界见同一[回执 §17](../../log/OPT-02-EXECUTION-RECEIPT.md#17-r4r5-及同屏双语独立设计复核2026-11-19)。已核对聚焦测试、正式验收失败原日志及交付源码摘要，没有重新运行产品测试。

1. **R6-A，可读性：** `UiTheme.cpp` 的混合文本绘制为塞进固定控件，允许字号降至 8 逻辑像素；权限页预览中的多个动作按钮和字段标签明显过小。用户接受控件变大，不能用缩字代替布局。
2. **R6-B，说明完整性：** `CredPermissionDialog.cpp::Layout` 给 Concepts 固定 126 逻辑像素；`PermissionConcepts()` 拼接完整中文块与英文块，现有预览只露出英文 Resource 开头，后续英文被截断。词汇表包含翻译不等于用户能读到翻译。
3. **R6-C，稳定性证据：** WM_CREATE 就绪次序已具确定性修正；另一次 DPI 焦点失败和测试进程 abort 原因仍开放。后续定向通过不能证明已修复，也不直接推断产品存在同样崩溃。

### R6 待办（10 项）

- [ ] R6.1 保存实际 dirty 基线、交付摘要、失败日志及二进制/PDB 身份；复用既有证据，不 reset/clean/stash 或覆盖其他会话输入。明确本批文件与既有未提交成果归属。
- [ ] R6.2 修正共享双语呈现：主要动作保持现有 14 逻辑像素角色，辅助标签使用现有 12 逻辑像素角色，随 DPI 缩放；不再自动降到 8。优先增高/增宽、分行及重排，空间不足时采用有明确滚动的内容区。保持同一控件的点击/焦点/禁用语义，文字完整性按最终实际字体测量。
- [ ] R6.3 让权限概念说明完整可读：按实际中英文内容和可用宽度计算高度，列表/操作区随之布局；可使用独立可滚动说明区，但不能靠 tooltip 隐藏正文或叠出新的编辑窗口。保留 F1 展开、收起及焦点规则。覆盖完整英文最后一句，不只测试第一行或字符串存在。
- [ ] R6.4 审查共享绘制调用方，修正本次字体下限导致的受影响按钮/标签尺寸；首页、Git、代理、权限和代表性二级编辑分别抽查。对齐首页状态的中英文呈现与已定 OFF/ON 语义；不得因翻译改变运行状态判定。表格窄列可截断预览，但须有可达的完整字段详情；关键操作、错误及权限说明不得只有被裁掉的文本。交付代表性的 96/144/240 DPI、窄/宽窗口预览，标明合成来源。
- [ ] R6.5 分开调查 abort 与焦点：读取已有阶段日志，审查测试线程/计时器/异常跨 Windows 回调/窗口销毁与后台对象寿命；这些只是线索，不预设根因。最小诊断须能定位失败阶段、窗口/线程和焦点变化；栈地址需配相同二进制/PDB及模块基址或相对地址，确保可解析。日志不得包含真实凭据、配置体或剪贴板内容。
- [ ] R6.6 有界诊断：预先记录至多 3 次相关进程执行的调查预算，可用独立合成探针替代整套 UI；任一次失败先停止重复并分析原日志。确认原因才最小修复并加入能触发对应条件的回归。无证据则如实交回“诊断已补齐、原因未确认”，不无限延长调查、不降低断言或给产品增加自动重试。
- [ ] R6.7 聚焦验证：构建 Debug 的 `CredLedger`、`cred_ui_tests`，执行受影响测试及一轮两个现有 UI CTest；若修复了间歇原因，额外稳定性采样预先限定最多 3 次相关用例。预算按调查与修复后验证分列，不为凑通过次数循环。保留原授权/CAS/撤销与导航断言。除非出现跨模块影响，不跑 Debug/Release 全量或正式 SkipLive；发生新失败先定位，再决定是否需要新验证。
- [ ] R6.8 更新 AGENTS 的验证与交付说明，使之明确区分日常聚焦验证和发布/跨模块全量；保留共享命令入口。更新本计划复选框、同一回执、STATUS、相关手册与生成页，结构/链接/漂移检查通过。R4.4/R5.4/R5.8 拆开说明实现、聚焦证据、未解决稳定性和历史正式验收失败，不能改历史失败为 PASS，也不再把日常推进绑在重复正式全测上。
- [ ] R6.9 按用户授权备份：核实当前 remote 是否为个人 Gitea、当前工作分支及 upstream；不输出含认证信息的 URL。对本批及待备份的既有交付分别核对依赖、diff 与归属，用明确路径暂存，保留其他未提交输入；不使用无差别 `git add -A`。若当前改动依赖未提交前批成果，先整理已确认交付为可追溯基线提交，再提交本批，或说明合并提交的范围。排除秘密、本机 .gitconfig 与 build 产物。普通 commit/push 到确认的个人工作分支，不强推、不合并、不部署。缺少可确认的远端、凭据或明确归属时只报告该阻塞，不猜测目标；稳定性未解决可以作为明确标注的开发检查点备份，不称为验收完成。
- [ ] R6.10 交回中文摘要与同一回执：列明修复证据、实际命令/退出码、未解决问题、commit hash、分支与 push 结果。使用两阶段记录避免自引用：代码/文档提交后，将其 hash 与 push 结果追加为轻量回执提交；最终回执提交的 hash 由会话摘要报告，无须再写回自身。备份失败不伪报成功；不自动继续 OPT-03。

### 给 Sol 的英文指令

原 R6-only 交接已被替换，请使用 [R6/R7 合并任务书 §8](CRED-OPT-02-R67-CONFIG-WORKSPACE-PLAN.md#8-给-sol-的唯一英文交接)。
