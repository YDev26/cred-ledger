# 完整动态 DPI 最小实施与交接（A14 / T6）

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 路径：`docs/design/ui/CRED-DYNAMIC-DPI-PLAN.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-DYNAMIC-DPI-PLAN.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

日期：2026-11-17。续做已实现每窗口动态 DPI 和合成回归，状态为 **CODE/SYNTHETIC**；真实多屏验收仍归 维护者。

## 实施前已核实的限制（历史基线）

- `main.cpp` 使用 `SetProcessDPIAware()`，属于系统 DPI 感知，不是 Per-Monitor V2。
- `UiTheme.cpp::Resources` 启动时读屏幕 DPI，单例同时持有全部字号；`Px/Logical/Box/Move` 都依赖这一个值。任意一个窗口改变全局 DPI 会错误缩放另一个屏幕上的工具窗口。
- `AppWindow.cpp` 和 `UiModal.cpp` 没有 WM_DPICHANGED 处理。`RunModal` 调用者已把宽高转成像素，scroll.minimum/position 也以像素存储。
- ListView 列宽、行高 image list、导航 LB item height、Combo 下拉宽高、tooltip max width 在创建阶段设置。单纯重新 WM_SIZE 不会更新这些值。
- Folder view、长表单以及详情滚动含会话状态；重建控件会丢焦点/选择/未保存文本，并可能打断秘密剪贴板计时和后台读取。

因此不能只替换进程 DPI API，再把“窗口会变大”当作完整动态 DPI。需要一个完整的窗口资源/布局刷新链。

## 最小修复架构：每窗口 DPI，原地刷新

1. 启动时动态解析并启用 Per-Monitor V2，旧系统回退现有模式；在创建任何窗口前设置。测试进程独立设置，不能在测试中假定宿主已是 PMv2。
2. `UiTheme` 添加以 DPI 为键的不可变字体资源缓存，以及按 HWND 获取 DPI 的转换 API。保持不同监视器窗口同时使用各自资源；不修改单个全局 dpi。
3. 若为减少现有调用改动而采用作用域 DPI context，必须覆盖窗口 proc 入口、创建/模态调用、owner-draw 与嵌套同步消息，使用 RAII 保存/恢复；不能在线程中留一个永久“当前窗口 DPI”。字体控件记录语义 role（Body/Small/Strong/...），换 DPI 时按 role 重新绑定。
4. App 与所有 modal 顶层处理 WM_DPICHANGED，采用系统 suggested rectangle 一次；同一刷新事务更新字体→公共控件度量→布局→滚动范围→绘制。不要 Destroy/Create 页面，不重新加载目录，不触发表单 EN_CHANGE 写入。
5. 子窗口在父窗口刷新时接收明确的 DPI/layout 通知；注意 PMv2 的 BEFOREPARENT/AFTERPARENT 时序，防止同一比例被重复套用。所有尺寸从固定逻辑尺寸计算，不按上一轮像素乘比率。
6. 最小窗口尺寸用目标监视器 DPI/工作区计算；极小工作区沿用可滚动表单，按钮与焦点可达。限制 resize/layout 重入，跳过后台结果应用直至刷新事务结束。

## 文件与刷新矩阵

| 文件/区域 | 必须更新的状态 | 必须保留的状态 |
| --- | --- | --- |
| `main.cpp`、`AppWindow.cpp` | PMv2、窗口 DPI、suggested rect、min track | 当前 page、folder read、Gateway/tray 控制 |
| `UiTheme.{h,cpp}`、`UiControls.cpp` | 字体缓存/role、Px/Logical/Box/Move 的窗口归属 | 不释放仍被控件引用的 font，不无限增长 GDI 缓存 |
| `UiModal.cpp` | 最小内容逻辑高度、滚动位置转换、WM_DPICHANGED、聚焦滚入 | owner enabled、ToolLayer、原焦点、未提交草案 |
| `CredFolderUi.cpp`、`CredFolderViewLayout.cpp`、`CredFolderLayout.cpp` | 导航/列表列/行高 image list、detail scroll、布局 | collection/key/filter、隐藏秘密、clipboard sequence/倒计时、undo 引用 |
| `CredPermissionDialog.cpp`、`CredGrantScopeDialog.cpp`、`CredPermissionForms.cpp`、`CredRouteRequirementDialog.cpp` | 列宽、下拉尺寸、tooltip、长表单 | 主体/binding/scope/model 勾选、ID 选择、CAS 快照、未签发状态 |
| 其余 Gateway/audit/network/raw/history/record/picker 工具 | 各自布局、列表/文本/图标度量 | 编辑文本、选择、分页、展开状态、原有确认 |

系统文件选择器本身使用 Windows 行为；应用不得通过重启选择器来刷新 DPI。不要读真实 home/配置来测试。

## 分批实施与合成验收

- 第一批：DPI context/字体缓存 + synthetic host，96/120/144/192/240 DPI 转换、往返无累计漂移、双窗口 context 嵌套恢复、font role/GDI 生命周期测试。此时仍不全局启用 PMv2。
- 第二批：App/Modal/Folder 原地刷新接线，补 WM_DPICHANGED 合成消息和重入测试，验证数据/焦点/clipboard/task 不丢；记录 ListView/Combo/navigation/sidebar/details 物理 bounds。
- 第三批：遍历全部工具接度量刷新；中文/英文长文本、长表单在对应逻辑宽高下检查按钮可达与不重叠。完成全窗口覆盖后才启用 PMv2，Debug build + `ctest --preset debug` 全绿。
- 合成投递 DPI 消息只能验证应用处理；不能证明 Windows 在不同真实屏幕的消息、非客户区、缩放字体渲染正确。

## 维护者 验收矩阵

两屏不同缩放（100↔150%、100↔200%），含非主屏首次打开、窗口跨屏/最大化/还原、主窗和模态分别在不同屏、反复往返 10 次；检查 list/header/tooltip/dropdown、英文长文本、未保存编辑、键盘/屏幕阅读器、长表单滚动与焦点。不得截取秘密或使用 live grant 签发验证纯布局。

## 续做实现（取代首次调查的未实施状态）

- `main.cpp` 在创建窗口前启用 PMv2，动态解析系统 API，旧系统回退；`UiTheme.{h,cpp}` 与新增 `UiDpi.cpp` 提供每窗口 DPI、可嵌套恢复的 RAII context、按 DPI 缓存的字体/brush 与字体 role。顶层初始 DPI 提前记录，避免首次 WM_DPICHANGED 时丢失旧值。
- `AppWindow.cpp`、`UiModal.cpp` 统一处理 WM_DPICHANGED：字体和控件度量先刷新，通知子窗口，再使用 suggested rect/目标工作区布局。列宽、combo 高度/下拉宽度、edit margin 和 tooltip 宽度保存初始有理比例，往返不反复舍入；下拉宽度在缩小布局后设置，避免 Windows 按旧控件宽度截断。
- `CredFolderUi.cpp` 原地更新列表行高、导航行高和 detail scroll；所有 feature proc 进入对应窗口 context。没有销毁页面、重载目录、重新创建 detail/edit 或改写草案。DPI 事务中暂停应用后台读取结果。
- 主窗保留 960×760 逻辑工作区，小工作区提供双向滚动；模态保留预期内容宽度和各自最小高度，键盘焦点可滚入。Record 编辑器继续使用自己的垂直滚动。Network 改由公共模态层按 owner 所在屏幕定位，Git helper 保留限宽前的预期内容尺寸。

代码文件：`UiTheme.{h,cpp}`、`UiDpi.cpp`、`UiControls.cpp`、`UiModal.cpp`、`AppWindow.cpp`、`main.cpp`、`WelcomeUi.cpp`、`CredFolderUi.cpp`、`GitHelperUi.cpp`，以及 `CredAiHttpDialog.cpp`、`CredAuditDialog.cpp`、`CredGatewayDialog.cpp`、`CredGatewayEditor.cpp`、`CredGrantScopeDialog.cpp`、`CredHistoryDialog.cpp`、`CredNetworkDialog.cpp`、`CredPermissionDialog.cpp`、`CredPermissionForms.cpp`、`CredPermissionHelp.cpp`、`CredRawDialog.cpp`、`CredRecordDialog.cpp`、`CredRouteRequirementDialog.cpp`、`CredServiceApiDialog.cpp` 和新签发导航。构建入口 `CMakeLists.txt` 已接入。

合成证据：新增 `tests/ui_dpi_tests.{h,cpp}`，接入 `cred_ui_tests.cpp`、`round23_tests.cpp`、`round29_tests.cpp`、`round31_ui_tests.cpp`。覆盖 96/120/144/192/240 DPI，多轮往返列宽/下拉宽度/edit margin 无漂移、字体 role、缓存 GDI 数量稳定、双窗口独立/嵌套 context 恢复、草案/焦点/光标/选择保留、活跃记录 detail 控件与掩码状态不重建、小窗口滚动可达和工具动作不重叠。实际各工具窗口接收合成 DPI 消息；英文进程覆盖 shell 与 synthetic host，不能据此宣称全部英文工具视觉验收。

Debug build 与全量 CTest 结果见 [执行回执](../../log/history/CRED-ROUND-31-GPT-RECEIPT.md)。上述代码/合成验证完成；Windows 真实跨屏通知、非客户区、首次在副屏打开、tooltip/dropdown 渲染、系统图标清晰度、中英文实际文本与辅助技术仍须按 维护者 矩阵验收。Gate G 不变，不将合成结果标为 live PASS。
