# 本地 API 中转、独立托盘与隔离开发工作流

> 文件版号：v3 · 更新：2026-11-26 · 状态：当前设计与实现边界 · 来源：当前中转／配置／开发空间源码及专用契约 · 读者：开发者、部署维护者。本文说明中转、托盘与隔离客户端的协作；当前验证以 [STATUS](../../log/STATUS.md) 为准，实际操作证据保留在执行回执中。

## 1. 当前范围与历史部署

当前产品包含 Node 本地 API 中转、管理盾牌与中转钥匙托盘，以及原生开发空间配置页面。开发空间复用 L3_6 的账号、ACL、客户端准备和会话控制，提供独立的账号／窗口状态；不再以旧外部脚本或模态配置窗口作为默认操作流程。具体双状态协议见[桌面配置规范第9节](../engineering/CRED-AI-DESKTOP-PROVISIONING.md#9-原生配置模块与双开关2026-11-25)。

[4b-lite 说明](../../manuals/CRED-4B-LITE.md)保留了 2026-11-15 独立账号／ACL／VS Code／Codex→4010 的历史验收记录。用户曾报告使用该原型；`4010` 是当时部署值，不是当前固定端口，也不表示现在仍有同一监听进程。已有部署应保留，迁移前按所在机器的实际配置核对。历史成功不证明当前版本已实机验收，当前未验也不否定旧记录。

早期中转生命周期与托盘按 2:1 投入的安排已结束，不作为当前排期或架构约束。后续工作按实际缺口和用户授权确定；源代码实现、合成检查、旧机部署与当前版本实机验证分别记录。阅读或修订本设计不授权接管已有监听者、修改真实账号／ACL／客户端资料、调用 provider 或发布部署。

## 2. 人类管理、代理持钥、AI 使用

```text
Human / trusted management
  → credential folder + folder-contract.jsonl
  → select device / AI application instance / model service / credential
  → trusted grant issue / narrow / revoke
  → explicit proxy configuration + Start

Isolated AI client
  → loopback address + route prefix + placeholder
  → proxy: match route / placeholder → resolve records / model
  → enforce_auth=true: check identity / binding / device / run / grant / revision
  → supported upstream: inject actual credential → response redaction → result
```

人负责填写与维护凭证夹，真实密钥由可信中转进程读取和注入。客户端配置本地地址与虚拟密钥（配置字段 `placeholder`），不接收上游真实密钥；上游服务仍会收到其认证所需密钥。虚拟密钥只匹配路由，不等于操作授权或 Windows 身份。当前编辑器生成 `enforce_auth=true` 路由；运行端仍保留 `false` 兼容路径，因此不能声称所有已有路由均执行完整授权。隔离工作流必须使用开启校验的路由，不为通过测试关闭校验。

独立 Windows 账号和目录 ACL 是限制客户端直接读取凭证的边界。VS Code profile、扩展、CLI wrapper 或插件配置本身不等于 OS 隔离；同一可读账号下仅隐藏 UI 字段无法阻止工具读取文件。隔离模块的存在不代表所有备份、审计、进程内存、继承环境和跨用户通道均已验证。不要把“中转不把密钥返回给客户端”写成静态加密或完整系统隔离承诺。

## 3. 设备与身份关系只存一条真实链

| 对象／关系 | 当前存储与职责 | 边界 |
|---|---|---|
| 执行设备 | `device.id`；代理路由 `node`；授权 `execution_node_id` | 设备名是配置身份，不仅靠本机昵称猜测 |
| AI 身份与应用实例 | `ai-binding.ai_id/device_id/run_id`，应用与执行环境引用 | 所属／父子关系不自动继承权限；同元组多实例不等于应用级隔离 |
| 模型服务 | `model-service.id/model_id/api_base_url/credential_id`；新目录绑定的 `ai-binding.model_id` 引用其稳定 ID | 请求实际模型 ID 与目录记录 ID 不同；资料关系不保证厂商协议兼容 |
| 密钥与账号／服务 | `credential.id/secret/app_id/service_id` 及原归属引用 | 不复制秘密到代理或模型目录，不把资料归属当授权 |
| 运行路由与授权 | 路由 `subject_id/binding_id/run_id/node`；grant 绑定凭证、动作、模型、时效及资源修订 | Node 的实际请求仍需校验，不因页面显示 active 就放行 |

上述目录与选择界面已实现。当前编辑器可从模型服务目录筛选有效模型与凭证组合，但保存的仍是 `service_id/credential_id` 直接路由，并通过 `allowed_models` 收窄模型；这不等于保存动态的模型目录引用。Node 当前入口已接入 `model_service_id` 解析；C++ 保存校验器仍要求 `service_id/credential_id`，不能把 Node 支持扩写成编辑器与部署整链已经接通。

Node 引用路由要求 `mode=direct`、`enforce_auth=true`，且不混写直接路由的两项引用。模型服务确定 HTTPS 端点、实际模型和凭证；仅支持明确声明的透明 `json-model` 请求，客户端模型必须一致，不自动补 latest／fallback，也不转换 OpenAI／Anthropic 协议。缺失、草稿、删除或歧义引用不执行；跨异步阶段复核非秘密事实，但不提供跨文件事务。无密钥本地模型可作为资料，不能凭空造凭证绕过当前 credential-only 授权。该引用路径的客户端与保存端整合仍是开放项。

## 4. JSONL 地址就是正常代理地址

`listen` 是中转配置的字符串，例如 `127.0.0.1:4011`，经共享配置解析器与实际启动链消费。地址由对应工作区的 JSONL 驱动，不增加专用“测试端口模式”或平行运行配置。新配置生成器从 `4011` 分配示例端口，但不保证该端口空闲；受管启动发现其他监听者时返回冲突，不接管。已有配置保持自己的端口。受管启动要求 `127.0.0.1:1..65535`，不开放公开网卡监听；Node 入口的默认值不替代受管配置的显式校验。

配置仍使用 `folder/cred/audit/grants/routes` 等现存字段及 v3 修订，`grants` 应显式指向与权限 UI 一致的权威目录；GUI 默认与 Node 未配置时的默认路径并不相同，见[授权目录规范](../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md)。路由前缀、模型允许范围、认证与服务 API 限制保持原契约，不能通过换端口扩大权限。

运行后端保留 Node。直接模式由代理注入真实凭证；`mode=proxy` 连接持钥桥接服务并使用其占位协议，不能把普通厂商 API 当成该桥接服务。端口监听只证明有人监听，不证明它属于本项目、凭证可用或上游服务健康。

## 5. 启停与观察、所有权

现有 `ProxyRuntime` 按规范化配置路径维护实例，后台任务不持有页面指针；页面切换、关闭编辑器、重新选择配置不会销毁已受管实例。`Select` 先查询，`known/running/owned` 分别表达已确认、运行及受管所有权，未知不能等同停止。

| 动作／事实 | 预期行为与现有实现对应 |
|---|---|
| 打开配置或点击首页标题 | 导航／查询；不自动启动，不凭端口收编其他服务 |
| 点击首页中转开关 | 对选中实例显式启停；未选中时仅在配置唯一且有效时启动，多配置转列表选择，不猜选；没有工作区时进入设置 |
| 明确 Start | 当前配置状态允许才派发；启动中不重复派发；未知先查询 |
| 观察已运行实例 | 只有运行记录的配置路径、Node路径、PID、创建时间和实际命令行匹配才进入受管控制；单看PID或端口不够 |
| 明确 Stop | 只停止匹配且受管的选中实例；StopAll 只处理 owned 集合 |
| 保存配置 | 追加修订/CAS；运行实例标记 pending_restart，不偷偷重启 |
| 运行失败／异常退出 | 反馈固定原因，重新观察；未知保留最后状态和宿主，不伪报 OFF |

当前 GUI 控制路径是 `ProxyRuntime → GatewayController → L4_3_3-GatewayProcess.ps1 → Node`，CLI脚本 `scripts/setup/run-gateway.ps1` 调用同一生产模块。旧固定计划任务适配与单个PID文件不再作为新实例控制路径；既有部署脚本／任务保留，不改动它们来腾位置。

运行记录和日志默认位于当前用户 `%LOCALAPPDATA%/CredLedger/proxy/<normalized-config-path-sha256>/`，配置路径是控制身份，端口是JSONL业务值。进程记录包含 PID、创建时间、Node／配置／cred 可执行文件路径及启动端口，不复制秘密。Status先匹配已持有的进程，运行中编辑listen仍报告实际启动端口；显式停止后再启动才读取新地址。配置损坏或删除仍可按原记录停止；没有所有权时只报告端口冲突，不根据端口杀进程。创建时间核对处理Win32_Process与Process的精度差异；锁仅防止同配置的控制动作重叠，不引入请求队列或通用调度框架。

`managed=true`在stopped状态表示配置有效且可由该控制器启动，不表示已占有其他监听者；只有running且身份匹配才取得运行所有权。状态输出只含固定code、布尔和端口等数字，不回显配置、命令行或异常。此所有权机制不是同Windows用户之间的安全隔离，凭证访问仍由实际运行账号及ACL决定；读取受限真实凭证的实例应由可信管理账号启动。

停止进程或连接不保证上游已撤销正在执行的操作。请求取消、超时、流式结果和审计继续原协议，不自动重试或降低授权。

## 6. 独立代理托盘与管理托盘

沿用已确认的[首页／托盘规则](../ui/CRED-CREDENTIAL-PROXY-HOME-DECISION.md)：管理盾牌与代理钥匙代表独立职责。当前 `AiAccessTray` 使用独立图标 ID、菜单和消息，`ProxyRuntime` 为同一实际状态源；独立托盘不是要求另起一个 EXE，也不应把另一个图标说成另一个 OS 隔离边界。

| 用户动作／状态 | 管理窗口与盾牌 | 代理运行与钥匙 |
|---|---|---|
| 普通无受管实例冷启动 | 打开管理；默认不驻留 | OFF，无钥匙；不影响其他已有监听者 |
| 明确启动并确认受管实例 | 管理界面可继续使用 | ON，显示钥匙 |
| 关闭管理窗口／退出管理 | 处理草稿与剪贴板，关闭管理驻留 | 默认停止该实例；stop_on_app_exit=false 时运行及钥匙保留 |
| 代理页面返回或关闭编辑窗口 | 仅导航／处理草稿 | 不启停 |
| 停止选中／停止受管代理 | 保留管理界面 | 等确认停止再移除钥匙；失败不能假报OFF |
| 代理菜单“停止并退出” | 若管理仍打开则保留 | 停止受管集合；全部确认停止后释放代理驻留 |
| 无管理驻留且无运行／未知／忙实例 | 无窗口可退出 | 才结束宿主消息循环 |

当前宿主还会在受管状态未知时保留钥匙和继续检查；首次启动中不提前亮 ON。Explorer 重启会请求重建图标；图标添加失败显式反馈并仅回滚本次新启动，不能停止此前无关监听者。系统托盘折叠区和 Shell 故障不满足“图标绝对即时可见”，运行事实不能仅以图标是否肉眼可见判断。源码与合成检查覆盖不替代目标机器的真实托盘、关闭及恢复验证。

### 6.1 开机启动与退出策略

`auto_start` 在 Windows 中表示本用户登录后通过 Startup 快捷方式启动，默认 false；不是打开主管理器即启动，也不创建登录前服务或计划任务。Linux 等平台的会话启动适配尚未交付。`stop_on_app_exit` 默认 true；需要关闭管理窗口后继续常驻时可设为 false。主表与首页开关共用运行状态源，状态不落盘伪造。

保存时配置按原修订/CAS落盘，再异步同步匹配的启动入口；失败显式反馈，不把保存成功说成启动注册成功。CLI 的 startup 操作与 GUI 共用 GatewayProcess。隐藏入口 `--proxy-only --startup` 只运行钥匙托盘，启动前检查最新 JSONL。关闭主管理器过程中已派发的 Start 会在结果返回后按退出策略停止，常驻实例保留。具体字段和命令见[Proxy/Git手册](../../manuals/CRED-JSONL-PROXY-GIT.md#代理的端口开机启动与独立托盘)；[回执§50](../../log/OPT-04-EXECUTION-RECEIPT.md#50-jsonl生命周期策略开机入口与主表胶囊)是该阶段的历史验证记录。

## 7. 原生开发空间、Git 与可信授权

首页“ACL 安全 AI 开发空间”和左侧“AI 开发空间”进入当前工作区的原生配置列表。四项核心数据功能之外，此入口提供可选的隔离开发配置；首页初始化向导和 `setup-guide.jsonl` 仍负责工作区引导，不替代开发空间管理页面。配置保存在 `RunWorkspaces/ai_workspace`，使用独立的 `folder-contract.jsonl` 与 `workspaces.jsonl`，密码不进入该配置集合。

新建时选择项目、VS Code、现有中转及路由、客户端与模型；已有路由主体优先复用，不自动签发授权或启动中转。保存只写草稿，预览只查询前置条件；明确应用后通过 UAC 和原生确认框准备账号、ACL 及客户端资料。GUI 不要求键入 `APPLY`，旧直接脚本交互仍保留该确认。新配置默认允许创建标准账号及桌面快捷方式；已有账号缺少凭据时拒绝，不重置密码。失败保留回执，不承诺跨文件或系统操作原子回滚。

| 控制 | 当前行为 |
|---|---|
| VS Code 开关 | 开启账号后启动／恢复对应 profile 并请求置前，核验窗口才显示 ON；关闭窗口保留账号，保存取消时按实际状态显示 |
| ACL 账号开关 | 管理独立 LSA 登录令牌；关闭前正常关闭该受管登录内窗口，确认令牌会话释放后才显示 OFF；同 SID 配置共享账号状态 |
| 管理窗口退出 | 不结束开发空间宿主或编辑器；此策略与中转的 `stop_on_app_exit` 分开 |
| 桌面快捷方式 | 首次成功打开窗口后按选项创建；保存／应用不提前创建，关闭或删除配置不删除已有快捷方式、账号、ACL 或资料 |

`WorkspaceRuntime → ManagedWorkspace → CredWorkspaceHost` 使用 `protocol:2`，分别返回账号和窗口状态。`session_kind=managed_logon` 是共享交互桌面上的独立登录 SID／LUID，不是独立 RDP 或控制台桌面。宿主核验账号、登录身份、PID 创建时间和 profile；检测到未受管登录／进程时拒绝扩大控制范围，不用强杀或 `WTSLogoffSession` 实现账号关闭。旧 `protocol:1` 仅保留兼容，旧部署不自动导入或接管。

已应用项的运行字段及快捷方式选项暂不能原地修改；`Prompt` 来源不支持本页面的后台账号开关。实机 UAC、账号登录／退出、保存取消、共享账号多窗口、前台切换、ACL 拒读与重启恢复仍需逐机验证。完整接口和限制见[桌面配置规范第9节](../engineering/CRED-AI-DESKTOP-PROVISIONING.md#9-原生配置模块与双开关2026-11-25)及[CC实机接续](../../manuals/CRED-AI-WORKSPACE-CC-HANDOFF.md)；[回执§51](../../log/OPT-04-EXECUTION-RECEIPT.md#51-首页初始化向导与可选隔离模块)只说明早期向导阶段。

权限页按授权使用方设备分区，可信管理入口签发、收窄和撤销 grant；展示资料与授权事件分离，不把普通 JSONL 编辑器变为事件修改工具。原授权修订、资源 CAS／约束、审计及退出码保持。

Git 同设备下保留用户全局与单仓库配置，继续用原 `global` 布尔值和 `repo/folder/key/url`。全局可分别保存 GitHub／Gitea 等 URL 记录，空草稿不安装 helper。保存记录不修改实际 Git；预览、明确应用、移除走原确认和修订复核。Git helper 仍是独立的凭证使用路径，不能宣称所有 Git 操作经过模型 HTTP 代理。Gitea 也可承担以后源码传递，与凭证数据备份和授权状态是不同职责。

## 8. 验证范围与最小验收

中转已有无秘密、无上游的本地实例启停记录，见[历史回执§49](../../log/OPT-04-EXECUTION-RECEIPT.md#49-稳定设计归档与按jsonl独立控制代理)。2026-11-26 的 Release／SkipLive 验证已记录在 [STATUS](../../log/STATUS.md)，不能继续概称实现或全量检查“待开始”；这些结果同样不能代替真实账号／ACL／provider、安装升级和跨机验收。验证必须记录对应源码、产物、机器与时间，不从旧 PASS 推导当前部署已通过。

1. 使用合成凭证和独立测试配置，按 JSONL `listen` 检查端口与进程身份。保留已有服务、任务和客户端资料；权限不足就记录未确认，不凭端口试探或终止进程。验证 Start、状态确认、保存后待重启、退出策略、Stop 和未知状态恢复。
2. 真实客户端链仅在对应操作获准后验证：按原生页面预览并应用测试账号／ACL，核对标准账号、项目可访问、受保护凭证目录拒读、客户端仅有中转地址与虚拟密钥。验证窗口关闭、保存取消、账号关闭、管理窗口退出与重启恢复；不接管未登记旧窗口。
3. 需要 provider 验证时，由用户将专用临时密钥保存于仓外受保护凭证目录；不贴聊天，不写源码、fixture、日志或 Git。明确服务、模型、额度、时段与请求次数后，验证最少允许请求、模型／权限拒绝及撤销后拒绝。拒绝请求不得到达上游。提供方密钥撤销与本地 grant 撤销是不同操作；日志只保留允许的元数据与脱敏结果。
4. 只执行变化涉及的检查；已有通过记录在出现新改动或明确风险时才重跑。异常按失败点限定调查，不临时关闭 `enforce_auth`、把上游密钥直配客户端或接管已有部署来取得成功。测试结束清理本次受管实例；真实账号、ACL 和资料按已批准的恢复方案处理，不自动删除。

最小成功标准：配置端口确实被消费；身份／配置归属可验证；中转和开发空间分别遵守其生命周期策略；钥匙与两个状态开关由实际观察驱动；允许／拒绝／撤销符合策略；上游密钥未进入客户端可读配置、响应、日志与仓库；既有服务／任务／客户端配置未被测试破坏。保存实际命令、退出码、版本与时间，并明确未验证项。

## 9. 跨设备复核

桌面机与另一台 Windows 设备复核时，明确源码 commit；携带编译产物则记录 EXE 及依赖 hash，目标机重建则记录实际二进制 hash，不假定两台构建字节必然一致。同时记录 Node、Windows、构建工具版本、设备 ID、本地端口和脱敏结果。源码可通过获准的仓库传递，产物可通过对应发布渠道取得；历史私人 Gitea 备份不是公开下载入口，也不授权自动推拉或部署。

目标机采用自己的本地配置、账号边界和专用密钥，重新确认端口与授权设备／run；不拷贝桌面机真实密钥、原用户 home、任务或 ACL，不把设备 ID 相同视为已有权限。密钥与本地运行配置由用户在目标机准备，按原生页面完成对应系统准备。仍按上述流程复核允许、拒绝、撤销和托盘／窗口／账号生命周期，不为跨机测试增加自动同步或远程控制平台。

## 10. 当前实现索引

| 来源 | 负责的事实 |
|---|---|
| [ProxyRuntime](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)、[ProxyState](../../../src/pipeline/L1-Core/L1-ProxyState.cpp) | 实例选择、观察／所有权、显式启停、轮询与宿主保留 |
| [AiAccessTray](../../../src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.cpp)、[AppWindow](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp) | 双托盘菜单、关闭管理、图标恢复与运行状态同步 |
| [GatewayController](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp)、[GatewayProcess](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayProcess.ps1) | 当前配置／监听者控制及本用户 Startup 快捷方式 |
| [Gateway](../../../src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs)、[GatewayConfig](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayConfig.mjs)、[GatewayReferences](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayReferences.mjs) | Node 请求、JSONL 配置消费与模型目录引用解析 |
| [C++ 配置与候选](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)、[GatewayEditor](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp) | 当前编辑器生成直接引用路由；与 Node 目录引用路径的区别 |
| [WorkspaceModule](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)、[IsolationApply](../../../src/pipeline/L3_6-Isolation/L4_6_2-IsolationApply.ps1) | 原生配置列表、双开关及账号／ACL／客户端准备 |
| [WorkspaceRuntime](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1)、[ManagedWorkspace](../../../src/pipeline/L3_6-Isolation/L4_6_3-ManagedWorkspace.ps1)、[WorkspaceHost](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp) | protocol 2 账号／窗口状态与受管登录身份 |
| [GatewayTaskSupport](../../../scripts/setup/4b-lite/GatewayTaskSupport.ps1)、[Start-AiSession](../../../scripts/setup/4b-lite/Start-AiSession.ps1)、[Test-AiIsolation](../../../scripts/setup/4b-lite/Test-AiIsolation.ps1) | 历史 4b-lite 部署与检查工具，不是当前原生页面默认链路 |
| [代理/Git配置](../../manuals/CRED-JSONL-PROXY-GIT.md)、[AI接入](../../manuals/CRED-AI-INTEGRATION.md) | 各自现存协议、保存与执行边界 |

历史回执保留当时的阶段和环境，不覆盖当前实现。中转 HTTP 后端仅保留 Node；历史 Native／双后端描述不再生效。`CredWorkspaceHost` 是 Windows 账号／窗口宿主，与已移除的 Native HTTP 后端无关。当前验证与剩余缺口统一见 [STATUS](../../log/STATUS.md)，本页不重复维护执行进度。
