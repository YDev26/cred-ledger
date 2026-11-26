# CredLedger AI 桌面配置：JSONL 驱动的隔离与启动链

> 文件版号：v2 · 状态：当前原生实现与验证边界 · 来源：WorkspaceModule／Controller、隔离脚本、账号宿主及当前结构执行回执。

> 更新：2026-11-26 · 当前原生配置与会话接口见[第9节](#9-原生配置模块与双开关2026-11-25)。源码已实现程序内配置、系统准备和窗口／账号双开关；真实账号、ACL、客户端及跨机闭环仍待验收。实际结果以 [STATUS](../../log/STATUS.md) 和[结构回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)为准。

## 当前流程与阅读顺序

- 从首页或侧栏进入“AI 开发空间”，新建并保存配置；使用已有本地中转及路由，内部 ID 由程序生成或复用。保存只写配置修订。
- 对当前配置执行“预览系统配置”（Plan），查看账号、引用、资料目录和冲突；预览绑定该配置的 ID 与修订，修改后需重新预览。
- 明确“应用系统配置”（Apply），经过 UAC 与原生确认框后才创建所需账号／凭据、写入引用、应用 ACL 和准备客户端资料。应用成功不自动登录账号或打开编辑器。
- 分别操作“ACL 账号”和“VS Code”开关。窗口关闭不注销账号；账号关闭正常处理受管窗口和保存提示，再核验登录释放。关闭 CredLedger 不结束这些会话。
- 快捷方式按已保存选项在首次成功开窗后创建。已应用配置的运行字段及该选项只读；删除配置不卸载账号、ACL 或资料。

第2—4节说明账号与计划契约，第9节说明当前原生流程与协议2；第5节保留旧模态入口／协议1供兼容追溯，第6节列共享实现。第1.2节和第8节是历史设计及接续背景，不用于判断当前界面是否已实现。[CC实机任务单](../../manuals/CRED-AI-WORKSPACE-CC-HANDOFF.md)列部署验证步骤；历史通过不替代本版验收。构建与检查见[开发手册](../../manuals/CRED-DEV-MANUAL.md)，安装器及载荷见[分发手册](../../manuals/CRED-WINDOWS-DISTRIBUTION.md)。

早期实施证据保留在 [OPT-04 回执](../../log/OPT-04-EXECUTION-RECEIPT.md)，范围调整见[第10节](#10-历史范围决定)。本文不授予真实账号、ACL、客户端、安装或发布操作权限。

## 1. 目标与模块边界

用户在 Windows 设备安装或构建 CredLedger，选定凭证工作区，在原生“AI 开发空间”页面管理配置。可信管理者预览并明确应用后，程序配置标准子账号、目标凭证夹 ACL 和独立客户端资料；随后通过两个开关分别管理受管账号登录与编辑器窗口。目标凭证夹的拒读效果仍需实际 ACL 验证。

凭证、权限、本地中转和 Git 四项功能之外，开发空间是可选的系统配置入口，复用 `L3_6-Isolation`；不新增第二套账号或 ACL 引擎。GUI 通过同一 PowerShell／原生宿主生产链操作。Inno 安装器负责程序文件、运行资源、卸载登记及主程序入口，不静默创建账号、应用 ACL、启动中转或签发授权。

当前首页交互：功能标题进入相应配置页面，中转胶囊复用中转运行模块；开发空间进入原生配置列表。没有凭证工作区时先完成初始化。进入页面、切换模块和选中记录都不启动服务、创建账号或修改 ACL。

### 1.1 面向用户的价值与准确表述

首页使用“连接无界，授权有界。／Connect freely. Authorize precisely.”和“凭证管理／Credential Management”。产品管理凭证、授权、服务接入与 Git 配置；编码客户端通过本地中转调用服务，是其中一个具体用途。当前资源与入口可核对 [ui_text.jsonl](../../../src/pipeline/L2-Common/assets/ui_text.jsonl) 和 [AppWindow](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)。

本地中转给客户端虚拟 API 密钥，由中转按所选路由处理上游认证；授权校验取决于路由配置。虚拟密钥也是访问凭据，不能称为绑定 Windows 账号或进程的提供方子密钥。真实凭证会用于向指定上游认证，不能宣称“永不出本机”。

独立标准账号与目标目录 ACL 用于限制客户端直接读取凭证夹；受管登录与管理者共享交互桌面，不等于独立 RDP 桌面或完整系统沙箱。界面掩码不加密文件，修订历史不替代备份，恢复记录不回滚系统操作。当前实现和历史部署证据应分别说明，不能把合成检查写成真实隔离验收。

### 1.2 历史首页文案与落地记录（2026-11-23）

以下保留当日设计迭代和实现记录。段内“当前”“本轮”“最新”均指当时；旧标语、独立预览状态、模态选择与启动脚本描述已被本页开头和第9节的原生流程取代。安全边界仍需保留，旧布局／文案不作为现行界面要求。

当时的首页交互原设计：

- 功能标题进入配置页面；代理胶囊承担启停操作。未设置凭证夹时打开初始化向导，已设置时直接启停所配置代理；成功／失败按真实进程结果更新状态及托盘，不把点击视作启动成功。已有凭证夹但配置缺失或无效时显示原因并引导补齐，不另建一套启动逻辑。
- “ACL 安全 AI 开发空间”作为独立首页入口，复用已有计划、预览、应用与启动流水线。首次使用先完成配置；已有配置时提供启动操作。创建账号和应用 ACL 继续使用现有明确应用流程，开启代理本身不触发系统配置。

主标语定稿（2026-11-23，用户确认）：首页大标题采用“连接无界，授权有界。”，英文为“Connect freely. Authorize precisely.”；左上角继续使用“CredLedger／凭证管理”。标语表达方便服务接入、明确授权范围的产品方向，不作为任意服务接入、外部网络可达或完整安全保障的技术承诺；能力说明以功能介绍及实际实现为准。该决定替代更早的“凭证有序，访问有界。”；下文旧稿保留追溯。

优势说明细化（2026-11-23）：页脚用用户收益表达“变更有迹可循 / Trace record changes”“误删记录可恢复 / Restore deleted records”，点击解释追加修订和逻辑删除／恢复；另设“更多优势”承接本地文件可检查及自行备份、契约声明字段／展示、GUI与CLI复用生产模块、稳定ID与可编辑昵称、编辑／删除时检测过期修订。展示必须区分边界：历史不是独立备份，恢复记录不回滚外部操作，机器必填与授权约束仍有效，修订检查不是跨文件原子事务；不宣传无限自由编辑或全部操作可撤销。

首页页脚补充（2026-11-23）：在数据说明右侧、退出按钮之前，以低视觉权重展示“修订历史 / Revision history”和“非硬删除 / Soft deletion”。提示分别解释编辑追加新修订、删除追加标记且保留历史记录；只说明记录留存，不扩大为所有系统操作可回滚或自动备份。保留中英同屏。

整页文案旧稿（2026-11-23，GPT-6 Astra，早于上面的标语定稿）：当时保留“凭证有序，访问有界。”主标题；主说明采用“在本地管理凭证与授权，让AI经中转调用服务，减少真实密钥在配置和上下文中的暴露。”五项入口依次说明本地凭证关系／修订、按设备及AI身份设置凭证／期限／续期撤销、虚拟密钥及中转完成上游认证、Git当前用户全局／单仓库及预览应用、Windows标准账号及文件ACL。首页交代用途与机制，现有详情弹窗承接限制，不增加新区域或安全功能。流程用“选择凭证夹→添加凭证→设置授权→启用本地中转”，可选开发空间说明配置独立账号并以其启动开发工具。英文开发空间名称统一为“ACL-protected AI Workspace”。页脚为“数据保存在本地；凭证记录使用JSONL，界面掩码不等于文件加密”，涵盖凭证夹还可能包含秘密文件的事实。此前各轮文字作为迭代依据，当时独立预览采用本段整页方案，现行标语及界面见第1.1节和第9节。

最新表述（2026-11-23，开发者准确性复核）：本地API中转让客户端通过虚拟API密钥间接调用服务，由可信中转读取真实凭证并完成上游认证。首页说明“通过虚拟API密钥调用服务，减少真实密钥进入AI上下文或被误上传的风险”。控制范围与有效期继续由权限功能和详情说明。这里表达减少暴露路径，不承诺密钥绝不会进入上下文：其他可读副本、手工粘贴或日志仍可能造成暴露，凭证夹隔离需要实际配置ACL。虚拟密钥本身也是访问凭据，泄露后可能被用于当前可达且仍获授权的中转入口；认证信息按协议发送至指定上游是正常服务认证，不等于“真实密钥永不出本机”。早前文案作为迭代依据保留，以本段作为当前准确性约定。

用户界面命名约定（2026-11-23，按最新定位修订）：保留CredLedger品牌，左上角副标题使用“凭证管理 / Credential Management”，聚焦凭证管理、授权控制及减少密钥暴露，不再用“安全卫士”概括产品；提供虚拟密钥的常驻钥匙模块使用“本地 API 中转 / Local API Relay”，操作文案简写“本地中转”。首页、向导、按钮、提示及托盘面向用户采用同一套名称，避免混用Agent、代理或安全代理。虚拟密钥说明仍为“本地中转为AI提供虚拟API密钥，调用范围与有效期由你授权”。当时只统一独立HTML预览，名称随后在原生首页落地时同步；技术路径、JSONL键名、CLI及协议标识继续保持现有契约。

首页介绍先说明解决的问题：“让 AI 使用模型与工具，不必把真实密钥交给它。”凭证管理减少分散记录，权限管理限定可用凭证及期限，代理代用提供方密钥，Git助手减少重复配置；开发空间以独立标准账号和目标目录ACL限制客户端直接读取凭证夹。五个入口分别说明用途，组合完成“账号隔离＋受控代用密钥＋限时授权”。

一小时授权示例应写为：“允许指定设备上的Codex使用指定凭证一小时；对启用授权校验的代理路由，到期拒绝后续请求。”2026-11-23代码核对：GatewayAuthorization在每次请求检查绑定expires_at及grant，L1-GrantEvaluation拒绝过期grant；GatewayResponse按流传输，没有按授权到期时间中止已在进行的响应。因此不承诺到期瞬间断开已有流或所有模型；本地模型、其他凭证、替代授权及绕过代理的访问不由该次授权统一关闭。此为代码核对，不是新实机验收。

该定位是AI凭证与访问控制，不等于VPN、完整系统沙箱或恶意软件扫描。代用密钥避免将真实密钥保存在AI客户端配置，但发给上游模型服务的提示词、代码及其他上下文仍会到达该服务方。隔离账号仍可执行其权限允许的文件与网络操作；不宣传“阻断所有提示注入或攻击”，也不将病毒扫描扩入本轮范围。实际Windows账号、ACL及客户端隔离仍待实机验收。

2026-11-23经GPT-6 Astra复核，首页文案采用“用途＋控制范围”：Git明确“按设备与服务管理凭证助手，当前用户全局或单仓库配置”，不扩大为Git作者姓名／邮箱管理；权限说明有效期、续期和撤销；凭证说明设备／服务关联与修订历史。用户要求聚焦“本地中转提供虚拟密钥”，不以替代密钥为主叙述；再次Astra复核后，首页入口草案更新为“本地 API 中转 / Local API Relay”，说明为“本地中转为 AI 提供虚拟 API 密钥，调用范围与有效期由你授权。”英文为“Your local relay provides AI with a virtual API key. You control the scope and duration of access.”本地描述运行位置，访问范围仍由监听及网络配置决定；不据此宣称现有产品已支持外部接入。此为显示文案，不更改生产功能标识或字段。

客户端配置中的`placeholder`可称“代理访问令牌 / Proxy Access Token”，面向用户可解释为“本地虚拟密钥”；它不是提供方API Key，不是新签发的提供方子密钥。默认`127.0.0.1:4011`属于本机回环，不应表述为整个局域网。控制脚本只接受127.0.0.1端口，而Node直接启动代码按listen绑定；不宣称所有入口强制本机绑定。回环限制服务入口的可达范围，不将令牌加密绑定到Windows账号、设备硬件或进程；GatewayRequest的authOk按Bearer／x-api-key匹配路由令牌，后续按路由配置检查身份及授权。同机其他进程持有令牌也可能使用该路由，转发入口会改变其可达范围。服务端检查设备／AI身份配置不等于认证连接进程的OS身份；不能承诺令牌被复制后绝对不可用。期限由路由对应的绑定／grant决定，不是placeholder本身包含到期时间。此处只记录术语与当前事实，不增加令牌生成或身份绑定机制。


2026-11-23原生首页落地：采用“连接无界，授权有界。”及“凭证管理 / CREDENTIAL MANAGEMENT”定位，左侧向导／示例、右侧五项功能与页脚说明同屏。无凭证来源的中转胶囊和开发空间入口进入现有初始化向导；已有唯一中转配置时，胶囊复用原运行模块，多个配置要求显式选择，标题只进入配置。开发空间没有匹配启动资料时进入原隔离配置；已有资料时仅列出当前凭证夹对应、完整且非重解析点的管理清单，明确选择后调用原受保护Start-Client.ps1。真实账号切换、ACL与客户端兼容仍需实机验收；本轮仅合成账号元数据、假运行适配器及临时无副作用启动脚本验证。该次事实和命令见[STATUS](../../log/STATUS.md)及[结构回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md#2026-11-23-gitea同步与原生首页落地)。

## 2. 单一账号来源与关系

账号保存在凭证夹契约登记为 `app` 实体的集合中，例如基础设施账号集合。默认字段为 `username-1`、`secret-1`、`device_id`、`ai_identity_id`。集合可通过 `ui.desktop_account` 声明 `account`、`password`、`device`、`ai_identity` 对应字段；读写使用相同映射，不依赖固定文件名，也不在身份记录重复保存密码。

例如 `ui.desktop_account` 可配置为 `{"account":"username-1","password":"secret-1","device":"device_id","ai_identity":"ai_identity_id"}`。四项需同时声明、互不重复、可编辑，密码字段必须在 `secret_fields` 中；集合按 `id` 作主键。已有共享凭证引用的账号不能再写入重复的内联密码。

关系为“执行设备 → 本机账号 → AI 身份”；账号、设备和 AI 身份使用稳定 ID，昵称可编辑。新账号记录要求有效设备与 AI 引用；已有账号不能被重新绑定到另一设备或 AI 身份。关系资料不授予运行权限。

默认 `credential_source=CredentialFolder`，登录密码只保存在凭证夹账号记录。可选 `Prompt` 交互输入，不保存密码，日常启动仍需输入。不增加 DPAPI／Credential Manager 第二存储。隔离计划、客户端资料、快捷方式和结果输出不携带 Windows 密码；凭证夹为明文，备份按秘密处理。

## 3. 共享受控账号接口

```powershell
./cred.exe desktop-account --folder ./private-creds --id app-ai-host-1 --device Host-1
```

默认输出 `ok`、`code`、`id`、`account`、`device_id`、`has_password`、`ai_identity_id` 等元数据。新记录还需明确 `--file`、`--account` 和 `--ai-id`；`--file` 必须是契约登记的账号集合。

可信启动器显式使用 `--read-secret` 获取登录密码；`--store-secret` 从标准输入接收 `{"password":"..."}`，密码不放命令行。保存沿既有追加修订、CAS 与审计语义。秘密输出不可记录到终端日志或仓库。

## 4. JSONL 计划

| 字段 | 用途 |
|---|---|
| `folder` | 保护的凭证夹，也是默认账号来源 |
| `device_id` / `account_id` | 执行设备与账号记录稳定 ID |
| `account_file` / `ai_identity_id` | 新账号的契约集合与 AI 身份引用 |
| `account` | Windows 标准账号名，应与已有账号记录一致 |
| `credential_source` | 默认 CredentialFolder；可选 Prompt |
| `create_account` | 不存在时创建标准账号；当前 GUI 新建默认 true，计划必须明确提供布尔值 |
| `gateway_config` / `route_prefix` | 所选代理 JSONL 与路由，地址不写死 |
| `model` / `client` | 实际模型 ID 与 Codex／Claude Code／OpenCode 模板 |
| `project` / `editor` | 项目目录与 VS Code 程序 |
| `desktop_shortcut` | 当前 GUI 新建默认 true；首次成功打开窗口后创建客户端桌面入口，计划必须明确提供布尔值 |
| `owner_sid` / `owner_desktop` / `owner_data` | 提权前记录管理方归属；不是 AI 自填的授权 |

底层计划的相对路径按计划 JSONL 所在目录解析；当前 GUI 保存的 `project/editor/gateway_config` 要求绝对路径。生成本机系统入口时使用本机路径；跨设备重新生成，不复制旧账号 SID 或快捷方式。

## 5. 同一流水线的预览、应用与启动

**兼容资料：本节保留早期脚本／模态入口与协议1。** 当前原生一级模块、无终端 GUI 确认、引用准备及双开关协议以[第9节](#9-原生配置模块与双开关2026-11-25)为准。下述旧窗口步骤不是新用户操作路径；底层命令仍供开发者诊断，真实 Apply 仍需具体授权。

旧模态路径为首页“初始化向导”→“可选隔离与开发工具”，共享编辑器保存单次计划。底层脚本入口默认 Plan：

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File src/pipeline/L3_6-Isolation/L4_6_2-IsolationApply.ps1 -Operation Plan -Config ./local-setup/isolation.jsonl -CredPath ./build/vs/bin/Debug/cred.exe
```

分发包中阶段位于 `runtime/pipeline/L3_6-Isolation`。可用 `-CredPath` 指定同版 CLI；包内默认使用根目录 `cred.exe`。Plan 校验路径、契约、账号引用、路由与客户端模板、资料及快捷方式冲突，只输出元数据；不建账号、不改 ACL、不生成客户端资料、不发 provider 请求。`-NonInteractive` 供无副作用预览，不能绕过 Apply 确认。

以下为自有凭证夹与项目的计划形状，保存在 `local-setup/isolation.jsonl`；路径、ID、账号和模型必须换成实际记录。账号记录存在且有密码时无需新建字段；新建时 `account_file` 必须使用契约中的真实集合名。代理路由必须已配置且主体与 AI 身份一致，示例不自动签发授权或启动服务。

```jsonl
{"v":3,"id":"isolation","folder":"../private-creds","device_id":"Host-1","account_id":"app-ai-host-1","account_file":"L1_5-InfrastructureAccounts.jsonl","ai_identity_id":"ai-work-1","account":"CredLedgerAI","credential_source":"CredentialFolder","create_account":false,"gateway_config":"../workspaces/credential_proxy/proxy.jsonl","route_prefix":"/cred/codex","model":"your-model-id","client":"codex","project":"../project","editor":"C:/Program Files/Microsoft VS Code/Code.exe","desktop_shortcut":false}
```

GUI 自动填写发起用户 SID、桌面和资料目录。直接使用脚本时默认取当前用户；跨账号提权前应明确填写原管理方归属，Apply 会校验计划文件拥有者与目标目录。

直接脚本 Apply 使用管理员权限并要求输入 `APPLY`；当前 GUI 使用 UAC 与原生确认框。确认后依次检查或创建标准账号、关联账号凭证、保存 SDDL 后应用指定凭证夹拒绝规则、生成独立客户端资料与可信启动器；快捷方式改为首次成功开窗后创建。已有 Windows 账号不静默重设密码，当前用户或管理员账号不可作为隔离账号。上面的脚本示例明确关闭创建账号和快捷方式；当前 GUI 新建默认开启两项。已有资料或同名快捷方式拒绝覆盖。

客户端资料只含本地代理地址、占位认证和模型，不含真实提供方密钥。日常启动由管理方受保护的启动资料指向账号来源；切换到预期账号 SID 后才读取 AI 可编辑的客户端配置，并使用独立 VS Code 用户目录与扩展目录。模块不安装编辑器或插件、不自动启动代理、安装 Git helper 或签发 grant。

系统账号、ACL 与 JSONL 不构成原子事务。失败保留已完成阶段、错误码和 ACL 备份，恢复时按实际输出逐项处理，不能盲目重试或删除已有账号。

### 5.1 管理窗口与结果反馈

旧模态配置编辑器保存计划后，管理窗口先运行 Plan，显示校验结果；只有收到 `code:"planned"` 才启用“应用配置”。原终端确认要求输入 `APPLY`，现行 GUI 已改用 UAC 与原生确认框。窗口读取脚本的实际结果，只有退出成功且 `code:"applied"` 才表示应用完成；启动了 PowerShell 不代表配置成功。失败显示阶段与回执／ACL 备份路径，继续沿原恢复流程处理。

旧选择窗口按当前凭证夹筛选 `manager.json`，选择后查询状态，提供“启动”“关闭会话”“刷新”“添加配置”“关闭窗口”。该单会话界面已由第9节原生配置列表与双开关取代；旧入口仍不另存登录密码。“关闭窗口”仅结束观察，`Prompt` 的限制见第5.3节。

### 5.2 本地 PowerShell 适配契约

以下为旧 GUI 与产品脚本之间的本地接口及协议1结果，不是 HTTP 管理 API，也不改变 `cred.exe desktop-account` 的契约。当前 `Status` 走协议2，`Start/Close` 在受管模式映射到新操作；第9.3节给出当前接口。命令从仓根执行；`C:/synthetic/...` 仅示意调用形状，不能原样用作真实部署。

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File src/pipeline/L3_6-Isolation/L4_6_2-IsolationApply.ps1 -Operation Plan -Config C:/synthetic/isolation.jsonl -CredPath C:/synthetic/cred.exe -NonInteractive -ResultPath C:/synthetic/plan-result.json
powershell -NoProfile -ExecutionPolicy Bypass -File src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1 -Operation Status -Manifest C:/synthetic/manager.json -ResultPath C:/synthetic/session-result.json
```

| 接口 | 输入和结果 |
|---|---|
| `IsolationApply.ps1` | `-Operation Plan\|Apply`、`-Config`、可选 `-CredPath`／`-ResultPath`；`-NonInteractive` 仅供 Plan。stdout 输出一条结果 JSON，可选结果文件保存相同对象。Plan 成功码为 `planned`，Apply 成功码为 `applied`；失败保留错误码、`stage`、已完成对象及回执／备份信息。Apply 部分完成不能视作自动回滚 |
| `WorkspaceRuntime.ps1` | `-Operation Status\|Start\|Close`、绝对路径 `-Manifest`、可选绝对路径 `-ResultPath`；默认 Status。stdout 输出一条 JSON；指定结果文件时写入同一结果。没有密码或客户端环境令牌输出 |
| `IsolatedClient.ps1` 内部调用 | `-Manifest`、`-Operation Start\|Status\|Close`，默认 Start 保留原快捷方式调用。Start 可带内部 `-SessionToken`；Status／Close 的 `-ResultPath` 限定为该 profile 下 `workspace-control-<32hex>.json`，供管理侧读取本次结果，不是通用任意路径写入接口 |
| 会话结果 | `protocol:1`、布尔 `ok`、`state`、`code`、布尔 `can_start`／`can_close`，以及可用时的 `manifest`／`session_file`。失败返回保守状态并以非零退出；结果文件无法写入同样是失败。配置结果与会话结果是两个对象契约，不能假定配置结果含全部会话字段 |

GUI 用独立 PowerShell 进程调用，定时回收结果；非 Apply 操作超过等待时限显示未知，不强杀脚本或编辑器。Apply 可以停留在人工确认，不能以等候时间推断完成。调用者应根据结果字段及退出状态报告结果，不能解析终端显示文字推断成功。

### 5.3 会话状态、身份与正常关闭

旧协议1中，每个 profile 的 `workspace-session.json` 保存协议版本、清单和用户资料路径、目标 SID，以及已观察编辑器的 PID、创建时间和可执行文件路径。PID 是进程编号，可能在进程退出后被复用；状态文件本身不证明它仍属于本会话。每次查询及关闭前，运行时重新核对进程创建时间、实际拥有者 SID、可执行路径与精确 `--user-data-dir`。新会话还使用短期启动标记与同 profile 文件锁，避免重复启动和相互覆盖。该标记不是访问令牌。当前原生宿主另核验登录 SID／LUID，见第9.2节。

普通管理账号不一定有权读取另一账号的进程详情或关闭其窗口。因此 `CredentialFolder` 模式的管理侧 Status／Close 沿已有受控凭据链，临时以目标账号运行同一 `IsolatedClient.ps1` 的固定操作；目标侧核对身份后再查询或请求关闭。它不读取客户端环境、不启动编辑器，不增加常驻服务器或保存新的登录凭据。尚无目标账号可读取的当前代码副本时，初次查询返回 `needs_preparation/helper_preparation_required`，允许用户明确点击“启动”准备代码；此状态不证明编辑器已停止。准备流程与现有部署复用规则见第6节。管理侧只等待限定于该 profile 的本次结果，并校验协议版本与清单；等候10秒仍无结果则返回 `unknown/account_query_timeout`，不终止 helper 或编辑器。profile 内结果文件可被该账号写入，不能作为独立 ACL 或抗恶意账号的证明。

`Prompt` 模式没有可供后台再次登录的保存凭据，轮询不会反复弹出密码框。管理侧 Status／Close 返回 `unknown/query_requires_login`，启动与关闭按钮都不启用；原可信启动器仍可交互输入密码启动。当前不提供 Prompt 模式的持续会话管理，也不承诺一次输入密码后永久获得查询能力。

| 状态 | 含义与可用操作 |
|---|---|
| `needs_preparation` | 还没有当前受信任运行代码的可用副本；允许明确启动以准备，再查询实际进程状态；不代表无会话 |
| `stopped` | 相关进程已确认不存在；允许启动 |
| `starting` | 已发出启动请求，受限账号侧尚未确认实际编辑器；暂不重复启动或关闭 |
| `running` | 实际编辑器身份与登记会话一致；允许请求关闭 |
| `closing` | 已请求正常关闭，编辑器仍在；可能正在等待保存提示，可刷新或再次请求 |
| `still_running` | 无法向主窗口发出关闭请求；会话仍在，不强制结束 |
| `unknown` | 进程信息不可读、身份不匹配、多个候选、启动未确认，或旧窗口没有可信会话记录；禁止启动和关闭 |
| `needs_update` | 当前运行模块或启动入口不支持所需协议；禁止启动和关闭 |

VS Code 可能由初始进程转交窗口，不能把启动器退出当作会话停止；运行时按实际用户资料目录寻找主进程。查询权限不足也不能当作“已停止”。目标账号执行链、客户端保存提示和真实 VS Code 进程关系需要在部署机器验证。

“关闭会话”仅请求已核对主窗口正常关闭，不调用强杀；未保存的内容由编辑器提示处理。取消保存、窗口拒绝关闭或仍有匹配进程时继续显示运行／关闭中状态。关闭会话不删除账号、不撤销或恢复 ACL、不删除 profile，也不改变代理和授权。关闭 CredLedger 或此管理窗口只解除观察，编辑器会话继续存在。

## 6. 模块复用与旧部署

| 模块 | 职责 |
|---|---|
| `L4_6_1-WorkspaceModule.cpp` | 当前原生配置列表、字段编辑、修订绑定预览／应用及双开关 |
| `L4_6_1-IsolationSetup.cpp` | 保留的旧计划编辑与模态会话入口 |
| `L4_6_1-WorkspaceController.h/.cpp` | GUI 异步启动固定操作、回收结果及保守启停能力判定 |
| `L4_6_2-IsolationApply.ps1` | Plan／Apply、引用准备、账号、ACL、客户端资料及受保护清单 |
| `L4_6_3-IsolatedClient.ps1` | 保留的凭据切换及交互启动／旧会话控制 |
| `L4_6_3-WorkspaceRuntime.ps1` | 固定操作分派、受保护运行副本与结果；保留旧协议适配 |
| `L4_6_3-ManagedWorkspace.ps1` / `L4_6_3-WorkspaceHost.cpp` | 当前账号登录与窗口控制、身份核验、协议2结果及成功开窗后的快捷方式 |
| `cred desktop-account` / `desktop-reference-prepare` | 契约账号解析与受控修订写入／设备和 AI 引用准备 |
| `L2-Common/assets/setup-guide.jsonl` / `ai_workspace.jsonl` / `ui_text.jsonl` | 旧向导字段与模板／当前模块和文案声明 |
| Inno / CMake install | 打包相同阶段，不带个人配置或凭证 |

早期 `scripts/4b-lite` 保留为既有部署历史工具。本轮不接管其 4010、任务、账号或客户端 home，不复制其中机器路径作为新默认值。新入口使用 `src/pipeline`，不另外实现第二套账号／ACL 引擎。

已应用的启动器是当时复制的代码，更新 CredLedger 不会自动改写旧副本。显式启动需要准备运行组件时，运行时先检查有效 `manager.json` 的受保护父目录拥有者和允许规则，再在其中追加 `workspace-runtime-<contenthash>` 目录，复制 IsolatedClient、WorkspaceRuntime、DesktopRuntime，以及当前受管模式的 ManagedWorkspace 和 CredWorkspaceHost，继承原有 ACL。副本按内容版本区分，不覆盖旧入口、不编辑 ACL 或账号；已存在的对应副本必须通过内容摘要检查，否则返回 `unknown/runtime_copy_mismatch`。具体运行身份仍须重新核验，代码摘要不证明账号或 ACL 正确。

准备成功后仍须核验原 profile 的实际进程；未登记的旧窗口不能重复启动或接管。原账号、profile 与凭据来源保持不变。旧 Apply 曾登记 `runtime_protocol:1`；当前新 Apply 登记 `runtime_protocol:2`，并由原生宿主管理账号登录和窗口。不能通过再次 Apply 覆盖原 profile 来“升级”。没有 `manager.json` 的旧4b-lite部署不自动导入，用户需自行正常关闭旧窗口后再建立可管理的新会话。

## 7. 跨设备与验证边界

每台 Windows 设备需准备客户端和 Node、核对设备 ID、应用本机账号及 ACL。复制凭证夹不会复制 Windows 账号、SID 或快捷方式；有密码记录也不表示目标机账号已经匹配。per-user Inno 包使用者不需要 VS 或 CMake，源码使用者需构建。安装程序不会自动完成隔离。

账号与 ACL 要求管理员权限及支持 ACL 的本地文件系统。Linux 系统／桌面适配、自动更新、签名与真实安装／卸载分别跟踪。合成解析、账号修订与计划检查不能替代真实 Apply、Windows 登录、ACL 拒绝、客户端协议、provider 调用和笔记本验收，结果按实际执行记录。

## 8. 已有部署机器的接续说明（2026-11-25）

当前原生双开关版本的可执行接续顺序、机器前置条件、GUI验证判据、失败回执与打包边界见[CC实机任务单](../../manuals/CRED-AI-WORKSPACE-CC-HANDOFF.md)。**以下保留2026-11-25较早阶段的部署对账任务，不是当前执行指令或新的操作授权。** 旧模态窗口、单会话按钮和历史helper描述不替代第9节当前协议；私人Gitea同步要求仅属当时交接背景。

此说明供用户交给已有ACL／独立账号部署的机器，不表示当前机器已执行系统更改。目标是核对并完善现有功能在当前产品中的闭环，按查出的差异补齐，而非重写一套隔离引擎。能否小改完成取决于源码差异与当前版本实测，先不承诺工时。

已核对的起点：L5-WelcomeUi创建开发空间入口，L5-AppWindow调用ShowDevelopmentWorkspace；L4_6_1-IsolationSetup在没有匹配资料时进入配置，有资料时提供受保护启动器选择。L3_6已有账号解析／修订、JSONL Plan／Apply、ACL和独立客户端阶段。[旧4b-lite记录](../../manuals/CRED-4B-LITE.md)记载2026-11-15的账号／ACL／VS Code及Codex→4010成功；该记录不自动证明当前集成版已在那台机器验证。

本轮源码补齐了这个起点中缺少的结果与会话管理：以前启动脚本后关闭选择窗口，无法显示实际编辑器状态或请求正常关闭；当前按第5节维护状态与关闭操作。这是产品实现范围的更新，不是部署机器的验收记录。原 desktop-account Unicode helper 失败在本轮重建与加强后的合成用例中未复现，不能据此声称已定位并修复原根因；确切执行结果由 STATUS 记录。

请接续机器按以下范围工作：

1. 先记录本机源码提交、未提交改动与现有部署版本，对比当前L3_6生产链，列清已实现、缺失、失效与未验证项。保留既有工作和正常部署，不照抄旧固定路径、账号SID或4010到新默认配置。
2. 核对首页→未配置时配置→Plan预览→明确Apply→已配置时选择／查询／启动／关闭会话的完整交互。特别核对取消编辑器保存提示时仍显示运行、关闭管理窗口后编辑器继续运行，以及旧有效清单的新会话复用；只补齐发现的缺口。复用现有账号来源、契约和启动模块，不增加第二份密码来源或另一套ACL引擎。
3. 在该机重跑保留 Unicode、引号、反斜杠与换行密码的账号合成回归；如复现 helper 失败，记录实际环境并定位，不通过删除断言、改用纯英文数据或跳过检查宣布修复。获得对应真实操作授权后，核对客户端确在预期标准账号运行、工作项目可访问、目标凭证目录被拒读，客户端配置只有中转地址与虚拟密钥；合成测试不替代这些验收。
4. 自动验证优先使用合成数据及隔离测试目录。真实账号／ACL／provider操作继续遵守仓库边界和现有明确授权，按既有预览／确认流程执行；没有实机证据的项标为未验证，不从旧PASS推导本版PASS。不接管既有4010、任务或个人client home作为测试捷径。
5. 更新当前STATUS和同一执行回执，明确测试通过、失败、未跑以及在哪台机器／哪个提交验证。英文README用于人类展示，应有图片与演示，不以AI token约束篇幅；中文README保持精简，链接本设计／契约。功能未配置、运行失败和发布暂缓是不同状态，首页按事实表达，不能统一写成未实现或直接宣称安全隔离已验收。
6. 按用户安排仅将本批明确文件正常提交／推送私人Gitea，排除秘密、账号密码、个人配置、真实日志、build与第三方依赖副本；不强推、不GitHub发布。交回提交SHA、修改文件、差异摘要和验证记录，供审阅机器拉取后合并。审阅机器当前仍有大量未提交注释／架构／文档工作，接续时必须逐项保留，不能用reset或整文件覆盖清理。

收到提交后，审阅机器核对实际增量，再更新ACL展示和说明，继续逐文件文档／代码审阅。新仓库和独立历史仍在双方确认最终快照之后建立。

## 9. 原生配置模块与双开关（2026-11-25）

用户已确认[双开关交互稿](../ui/CRED-AI-WORKSPACE-MODULE-PREVIEW.md)，并要求新用户通过程序完成账号创建。当前源码已接入一级 AI 开发空间页面；交互稿中的“拟新增”及旧模态窗口描述保留设计背景，本节描述现行实现。第5节的 protocol 1 是前一阶段接口，不代表本节双状态协议。实际构建、合成检查和未验证项由 [STATUS](../../log/STATUS.md) 记录。

### 9.1 用户流程与数据归属

首页“ACL 安全 AI 开发空间”或左侧“AI 开发空间”进入当前凭证工作区的配置列表。新建时填写名称、项目、VS Code 路径、已有本地中转及路由、客户端和模型；程序生成配置、设备、AI 与账号记录 ID，兼容标准账号集合的默认映射。已有路由主体优先复用，不自动签发授权或启动中转。新配置默认允许创建标准账号、默认创建桌面快捷方式。已应用配置的运行字段不可原地改写；失败的系统准备保留回执，不承诺原子回滚。

配置保存在 `RunWorkspaces/ai_workspace/folder-contract.jsonl` 与 `workspaces.jsonl`。沿用 Proxy／Git 严格配置的契约 `identity:"id"`、主键 `id`，业务行 `v:3,entity:"ai-workspace"`；严格连续 `rev/op/updated_ts`，使用共享锁、追加修订和冲突检测。字段包括 `name/description/notes`、`folder/project/editor/client/model`、`gateway_config/route_prefix`、`device_id/ai_identity_id/account_id/account_file/account`、`credential_source/create_account/desktop_shortcut`；系统完成后记录 `setup_state/manifest/profile/receipt`。密码不进入该配置集合。`plans` 子目录保存各次只读计划，受保护的 `manager.json` 与会话状态不是配置行的替代品。

保存草稿不会改账号或 ACL。预览在配置目录下生成单次计划，查询并展示前置条件；它会写本次计划文件，但不创建账号、改ACL或写入设备／AI引用。只有成功收到 `planned`，且所选配置 ID 与修订仍匹配该预览时才能应用。修改配置或切换所选记录使旧预览失效。应用通过 UAC 后在原生确认框点击“是”，才准备缺失的设备／AI 元数据、创建标准账号及其凭据、应用 ACL 和生成客户端资料。GUI 不要求输入 `APPLY`，不弹出密码命令行。已有账号缺少凭据时拒绝并显示原因，不重设已有密码。生成密码经 SecureString 和标准输入交给已有 `desktop-account` writer，结果、参数和回执不含密码。直接脚本的旧交互模式仍保留 `APPLY`；`-NonInteractive` 不允许 Apply，`-GuiConfirmed` 仍须真实原生确认。

只有脚本退出成功且返回 `applied` 才写回配置的清单、资料和回执引用；写回仍需修订检查。Apply 不自动登录账号、不打开编辑器、不创建快捷方式。失败显示实际阶段与回执；部分系统变更或应用成功后配置写回失败需按证据恢复，不能将配置仍为草稿理解为系统毫无变化，也不能盲目重跑 Apply。

### 9.2 两个真实状态开关

| 开关 | 生效与确认 |
|---|---|
| VS Code | 账号开启后启动或恢复对应 profile 的窗口并请求置前；只有核验实际窗口才显示 ON。点击窗口 X 或程序的关闭开关正常关闭，账号保持 ON。Windows 不允许抢前台时通过 `focus_state` 如实报告 |
| ACL 账号 | 建立由原生宿主持有的独立 Windows 登录令牌；关闭时正常关闭该受管账号登录内的窗口，等待保存提示，再确认登录令牌会话释放。取消保存或仍在运行时不显示 OFF。多个配置引用同一账号 SID 时共享账号状态 |

账号 OFF 时打开 VS Code，GUI 先询问是否启用账号并开窗；确认后先 `AccountStart`，只有核验 `signed_in` 才继续 `WindowStart`。单独开启账号不会顺带开窗。注销账号先显示同账号受影响范围；查询失败、身份不符或范围不明时停用相应动作，不将未知状态当作 OFF。

`session_kind:"managed_logon"` 表示真实 LSA 登录会话，**不是独立 RDP／控制台桌面**。它与管理者共享交互桌面，但登录 SID 和 AuthenticationId（LUID）独立。关闭账号开关只注销 CredLedger 核验的受管登录，不注销当前管理者或其他 Windows 登录；检测到该账号存在未经管理的登录／进程时显示未知并拒绝扩大范围。禁止用 `WTSLogoffSession` 或强杀来实现此开关。

宿主逐次核验账号 SID、登录 SID／LUID、PID 创建时间和 profile；命名管道先接收有界请求，再模拟客户端验证管理方 SID。`managed-logon-<SID>.json` 只记录核验后的非秘密登录身份，用于宿主退出后继续确认 LSA 会话已经释放；不能单靠进程消失宣布账号 OFF。关闭 CredLedger 不结束宿主或编辑器。

首次成功打开窗口后才按 `desktop_shortcut` 创建快捷方式；保存／Apply 不提前创建。关闭窗口、注销账号或删除配置不删除已有快捷方式、Windows 账号、ACL 或资料。已应用项的快捷方式选项暂只读，避免配置行与受保护清单之间产生双重真相；原地更新属于后续工作。

已应用配置只有在窗口确认 `stopped`、账号确认 `signed_out` 且没有进行中操作时允许删除。删除沿共享 writer 追加记录删除标记并保留历史，不表示卸载系统配置；`Prompt` 等无法核验状态的情况不能借删除绕过限制。

### 9.3 本地接口

`cred desktop-reference-prepare --folder DIR --device DEVICE --ai-id AI [--apply]` 默认只预览两个引用，返回 `ok/code/proposed/created/reused`。Apply 通过共享 writer 持锁重读、校验所选集合身份／必填项后追加。已有 ID 必须唯一、活动且身份正确；墓碑、只读、歧义或缺少集合拒绝。不创建 grant，不赋予设备远程执行权。两集合不是事务，部分写入失败的 `created` 必须保留供恢复。

`WorkspaceRuntime.ps1 -Operation Status|AccountStart|AccountStop|WindowStart|WindowClose|Focus|OpenShortcut -Manifest <absolute path> [-ResultPath <absolute path>]` 为固定操作接口。`OpenShortcut` 供生成的桌面入口在必要时登录账号后开窗；兼容的 `Start/Close` 在受管模式映射为 `OpenShortcut/WindowClose`，不表示注销账号。新结果 `protocol:2` 含 `ok/state/code/window_state/account_state/can_start/can_close/can_account_start/can_account_stop/session_kind`；可附带受影响窗口、快捷方式和前台结果。账号状态为 `signed_out/signed_in/unknown`，窗口状态为 `stopped/starting/running/closing/still_running/unknown`。失败或不可核验时不沿用旧 ON／能力标志；真实保存取消仍按实际状态返回。调用者同时校验进程退出码，不能因收到 JSON 就判断成功。

`CredWorkspaceHost.exe` 与相关脚本随 CMake install 分发。旧有效清单只能在用户明确启动时准备当前按内容摘要隔离的组件，不覆盖原 profile 或改写 ACL；不接管原有未登记窗口。`Prompt` 保留原交互启动边界，不支持本页面的后台账号开关。

### 9.4 构建与实机验证的区别

部署包必须同时包含同版 `CredLedger.exe`、`cred.exe`、`CredWorkspaceHost.exe` 及隔离脚本，不能只重建GUI或沿用旧双EXE载荷。编译和合成测试能够检查协议、拒绝分支与界面状态；不能证明部署机器的 UAC、标准账号登录、保存取消、共享账号多窗口、前台切换、ACL拒读和重启恢复已通过。这些项目按实机任务单逐项记录，旧机器及旧安装包的结果不转记为本版通过。

本节源码依据：[WorkspaceModule](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)（草稿、默认值、修订绑定和开关顺序）、[WorkspaceController](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)（UAC、原生确认和结果检查）、[IsolationApply](../../../src/pipeline/L3_6-Isolation/L4_6_2-IsolationApply.ps1)（系统准备）、[WorkspaceRuntime](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1)、[ManagedWorkspace](../../../src/pipeline/L3_6-Isolation/L4_6_3-ManagedWorkspace.ps1)和[WorkspaceHost](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)（运行时与受管登录）。这是静态实现核对，不是实机验收记录。

## 10. 历史范围决定

- 2026-11-25早期，用户将桌面账号／ACL隔离与独立客户端启动列入暂缓的V2范围，不扩展也不删除；当时的desktop-account PowerShell Unicode helper失败不阻塞架构优化和共同审阅。暂缓不代表测试通过。
- 同日后续澄清：V2是范围安排，不表示功能尚未实现；旧4b-lite机器有历史实机记录，当前集成版与跨设备闭环仍需核对。建议从已有部署机核对差异，再按当时安排同步私人Gitea；这不是当前发布授权。
- 同日后续实施授权覆盖GUI Plan／Apply结果、Start／Status／Close及旧有效清单的新会话复用，随后扩展为第9节的原生配置和双开关。未增加新的HTTP管理服务或第二套账号／ACL引擎。关闭会话保留账号和ACL，关闭管理窗口只解除观察；实现不等于V2全部或真实部署验收完成。
