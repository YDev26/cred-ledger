# 功能、规范与复用对照清单

> 文件版号：v1 · 日期：2026-11-25 · 状态：当前功能地图与首轮架构核对，不是全产品验收报告 · 来源：当前工作树、[已确认设计](../CRED-CONFIRMED-DESIGN.md)、下列功能规范及公开入口。实际测试与交付状态只见[STATUS](../../log/STATUS.md)。

## 1. 清单用途与覆盖口径

原有`INDEX_*.md`回答“文件在哪里”，部分条目只有层号；本清单回答“功能由谁负责、遵循什么规范、已有能力能否复用”。不逐个罗列局部变量或Win32消息处理函数，也不把文件全部登记误称为逐函数证明。

逐函数补充已在[函数审阅文档](CRED-FUNCTION-AUDIT.md)及[完整离线索引](../../guide/function-index.html)提供，包含定义、声明、匿名回调和静态嵌入C#；本页继续维护业务功能与规范映射。

阅读顺序：功能行→规范→公开入口／源码→实际调用者→对应测试。先核对L1规则、L2存储／界面，再核对L3用例和L5装配。每次增加功能、源文件或改变行为，同步维护所属行和差异表。`node scripts/checks/function-map-check.mjs`从磁盘检查每个自有产品文件恰好归属一个功能组；新文件遗漏、重复归属、空匹配和失效规范引用都会失败。它只证明清单覆盖，不证明调用链、授权或交互正确。

下表“验证定位”是应阅读的现有测试；不是本轮重跑声明。细分子功能用同一行的公开入口定位。资源也登记，但代码行数单独计算；排除第三方、测试、构建产物和目录索引。历史Native后端、旧Ledger／Value Store／迁移兼容不作为待恢复功能。

现有通配模式内新增文件会自动归入对应组；新增函数也不会因清单检查自动获准。仍须结合离线指南的源码差异、规范审阅与本表行为描述检查新增能力，不能用“237个文件均有归属”代替功能完整性验收。

## 2. 功能与实现清单

<!-- inventory:start -->
<!-- source-root: src/pipeline/L0-Pre -->

| ID | 功能／公开入口 | 规范 | 源文件 | 复用与边界 | 验证定位 |
|---|---|---|---|---|---|
| F01 | GUI启动、代理专用模式、CLI命令分派：`wWinMain`、`main` | [USER] [API] | `L0-Gui.cpp`, `L0-Cli.cpp` | 解析输入后调用生产模块；入口不是第二业务实现 | [TUI] [TINT] |
| F02 | Git凭证／SSH材料与受管目录CLI：`run_folder_git_credential`、`run_folder_ssh_identity`、`run_folder_ensure_keys` | [API] [DATA] | `L0-AuthCli.*` | AuthResolver、SshKey；敏感输出只在显式机器接口 | [TINT] |

<!-- source-root: src/pipeline/L1-Core -->

| ID | 功能／公开入口 | 规范 | 源文件 | 复用与边界 | 验证定位 |
|---|---|---|---|---|---|
| F03 | 授权事件类型、动作词表及纯判定：`evaluate_grants` | [PERM] [API] | `L1-Events.h`, `L1-Grant*` | CLI／Broker共用，Node经CLI消费；不把UI候选当allow | [TCORE] |
| F04 | 代理状态转换与Git输入类型：`ProxyState`、`GitHelperOptions` | [PXY] [OPT] | `L1-ProxyState.*`, `L1-GitTypes.h` | 规则与实际启动／写Git分离，状态不触发I/O | [TCORE] [TINT] |
| F05 | HTTP传输端口及跨块脱敏：`HttpTransport`、`StreamRedactor` | [API] | `L1-HttpTransport.h`, `L1-StreamRedactor.*` | Broker使用；Node保留JS流适配与同类反例 | [TCORE] [TINT] |
| F06 | 模型ID、UTC、字节文本、结果类型：`valid_model_id`、`parse_utc_rfc3339` | [API] [OPT] | `L1-ModelPolicy.h`, `L1-Utc.*`, `L1-Text.h`, `L1-Result.h` | 纯规则供各用例复用；格式合法不等于获权 | [TCORE] |

<!-- source-root: src/pipeline/L2-Common -->

| ID | 功能／公开入口 | 规范 | 源文件 | 复用与边界 | 验证定位 |
|---|---|---|---|---|---|
| F07 | JSONL加载、目录契约、普通修订、锁与配置保存：`load_folder`、`append_create/update`、`save_config_record` | [DATA] [API] | `L2_1-FolderModel.*`, `L2_1-JsonlReader.*`, `L2_1-FolderRepository.*`, `L2_1-FolderSupport.*` | 普通记录writer复用；grant链及整文件快照CAS有独立语义 | [TCORE] [TUI] |
| F08 | 字段投影、唯一定位、搜索：`derive_*_fields`、`find_unique_id`、`query_folder_rows` | [DATA] [UI] | `L2_1-FolderProjection.cpp`, `L2_1-SnapshotQuery.*` | 返回借用指针；重载失效。实体聚合不能当物理写入目标 | [TUI] |
| F09 | 撤销、恢复、编辑提交与刷新决策：`EditCommands`、`submit_editor_draft` | [UI] [API] | `L2_1-EditCommands.*`, `L2_1-EditorDraft.*` | UI和writer分离；取消不写，冲突不覆盖 | [TUI] |
| F10 | 审计扫描／展示、网络及资源链接：`resource_links`、`network_endpoints` | [DATA] [UI] | `L2_1-FolderAudit.*`, `L2_1-AuditView.*`, `L2_1-NetworkView.*` | 只读投影与可打开URL判据，不探测真实网络 | [TCORE] [TUI] |
| F11 | 环境、路径、日志、CLI输入帮助：`AppContext`、`config_path`、`portable_path` | [OWN] [API] | `L2_2-AppContext.*`, `L2_2-Platform.*`, `L2_2-ChildEnvironment.h`, `L2_2-SecretWipe.h`, `L2_2-Log.*`, `L2_2-CliSupport.*`, `L2_2-pch_*` | 平台细节集中；路径存在不等于可授权 | [TCORE] [TINT] |
| F12 | 契约字段与值转换：`ProjectFileFields`、`CreateContractField`、`ReadContractFieldValue` | [DATA] [UI] | `L2_3-WorkspaceContract.*`, `L2_3-WorkspaceFields.*` | 显示昵称与稳定值分离；JSON类型、秘密占位复用 | [TUI] |
| F13 | 通用二级表单、分步和高级折叠：`ShowFieldDialog`、`FieldDialogGuide` | [UI] [NEW] | `L2_3-FieldDialog.*` | 凭证／Git／偏好／开发空间及中转共用；领域通过回调校验 | [TUI] |
| F14 | 共享控件、测量、批量布局、DPI／主题／双语：`ChildLayout`、`RenderRecordList` | [UI] | `L2_3-UiControls.*`, `L2_3-UiDpi.cpp`, `L2_3-UiTheme.*`, `L2_3-UiLocale.*` | FolderView／FieldDialog／UiModal复用布局；保留各自滚动所有权 | [TUI] |
| F15 | 模态、焦点、异步邮箱、草稿关闭和工作区会话：`RunModal`、`ModalDraftOwner`、`ReadTask` | [UI] [OPT] | `L2_3-UiModal.*`, `L2_3-UiDialogSupport.h`, `L2_3-UiLayers.h`, `L2_3-UiReadTask.h`, `L2_3-WorkspaceSession.h`, `L2_3-WorkspaceAdapter.h` | 宿主管生命周期；有草稿的表单拥有保存决定，领域投影和编辑通过窄适配注入 | [TUI] |
| F16 | 菜单／命令、图标、选择器、审计弹窗与功能标识 | [UI] [OWN] | `L2_3-AppActions.*`, `L2_3-AppCommands.h`, `L2_3-AppIcon.*`, `L2_3-AuditDialog.*`, `L2_3-FolderDialogs.h`, `L2_3-FolderPicker.*`, `L2_3-UiFilePicker.*`, `L2_3-WorkspaceUi.*`, `L2_3-UserPreferences.h` | 功能动作注册与领域执行分开；选择文件不是修改系统 | [TUI] |
| F17 | 打包契约、模板、locale、图标与Windows资源 | [DATA] [UI] [OWN] [DIST] | `assets/**` | 声明元数据，不产生第二份业务状态；含资源代码与非代码文件 | [TUI] [TINT] |

<!-- source-root: src/pipeline/L3_1-Credentials -->

| ID | 功能／公开入口 | 规范 | 源文件 | 复用与边界 | 验证定位 |
|---|---|---|---|---|---|
| F18 | 认证材料解析与跨集合验证：`resolve_auth`、`resolve_credential_secret` | [DATA] [API] | `L4_1_1-*` | HTTP／Git／SSH共用；秘密提取不等于授权 | [TCORE] [TINT] |
| F19 | 实体创建／修改、引用保护与稳定ID | [DATA] [API] | `L4_1_2-*` | 调用L2 writer；领域检查不塞进通用控件 | [TCORE] [TUI] |
| F20 | 四核心功能统一主表、详情、筛选、导航与命令 | [UI] [OPT] | `L4_1_3-Folder*` | 通过L2接口注入三领域投影／编辑；宿主目录与部分展示条件仍待整理，见D01 | [TUI] |
| F21 | 普通记录／历史／原始数据／网络二级窗口：`ShowRecordDialog` | [UI] [DATA] | `L4_1_3-RecordDialog.cpp`, `L4_1_3-HistoryDialog.cpp`, `L4_1_3-RawDialog.cpp`, `L4_1_3-NetworkDialog.cpp` | RecordDialog投影后委托F13；其余只读窗口不复制writer | [TUI] |

<!-- source-root: src/pipeline/L3_2-Permissions -->

| ID | 功能／公开入口 | 规范 | 源文件 | 复用与边界 | 验证定位 |
|---|---|---|---|---|---|
| F22 | 授权事件读取、设备分区、placement与AI候选：`load_grants`、`grant_partition`、`plan_ai_grants`、`check_placement` | [PERM] [API] | `L4_2_1-*` | 候选／范围提示／位置登记都是授权前置条件，不能替代F03 | [TCORE] [TINT] |
| F23 | 人工／AI签发、重验、续期／撤销与事件CAS：`issue_reviewed_permission`、`issue_human_permission` | [PERM] [API] | `L4_2_2-*` | UI／CLI共用用例；事件尾CAS与普通rev不可互换 | [TCORE] [TINT] |
| F24 | 授权工具、关联导航、时长／约束／路由提示与补充展示 | [PERM] [UI] | `L4_2_3-*` | 主表F20、表单F13；presentation保存不改变权威grant事件 | [TUI] |

<!-- source-root: src/pipeline/L3_3-Proxy -->

| ID | 功能／公开入口 | 规范 | 源文件 | 复用与边界 | 验证定位 |
|---|---|---|---|---|---|
| F25 | 中转配置加载、候选资料、校验／CAS：`load_gateway_config`、`gateway_route_choices`、`save_gateway_config` | [PXY] [API] [NEW] | `L4_3_1-GatewayConfig.*` | 本轮把候选规则从UI下沉至此；复用L2定位／writer，输入显式时间 | [TUI] [TINT] |
| F26 | HTTP服务白名单、模型证据、binding与发送约束 | [API] | `L4_3_1-Http*`, `L4_3_1-ServiceApi.*` | Broker共用；Node语言实现保留自己的transport与配置语义 | [TCORE] [TINT] |
| F27 | Broker认证、CLI／管道、请求／流协议：`Broker`、`BrokerHttpUseCase` | [API] | `L4_3_2-Broker*`, `L4_3_2-WinHttpTransport.*` | HMAC／重放防护与Node占位认证不同，不能为了复用移除信任边界 | [TINT] |
| F28 | Node HTTP入口、快照、路由引用及配置加载 | [API] [PXY] | `L4_3_2-Gateway.mjs`, `L4_3_2-GatewayConfig.mjs`, `L4_3_2-GatewaySnapshot.mjs`, `L4_3_2-GatewayReferences.mjs` | grant／placement调用现有CLI；model_service_id支持与C++不同，见D04 | [TINT] |
| F29 | Node授权、模型、请求准备、上游传输及响应脱敏 | [API] | `L4_3_2-GatewayAuthorization.mjs`, `L4_3_2-GatewayModelPolicy.mjs`, `L4_3_2-GatewayRequest.mjs`, `L4_3_2-GatewayPreparation.mjs`, `L4_3_2-GatewayTransport.mjs`, `L4_3_2-GatewayResponse*.mjs` | 按阶段组合；每次请求重判，流脱敏保留跨块缓冲与终态 | [TINT] |
| F30 | 实例启动／观察／停止、登录启动及会话调度：`ProxyRuntime`、`GatewayController` | [PXY] [OPT] | `L4_3_3-*` | GUI和脚本CLI共用GatewayProcess；状态机F04，停止需所有权 | [TINT] [TUI] |
| F31 | 中转新增／编辑、设备投影、运行工具、托盘及服务API表单 | [UI] [PXY] [NEW] | `L4_3_4-*` | 候选F25、字段F13、运行F30；复杂配置回退完整表单 | [TUI] |

<!-- source-root: src/pipeline/L3_4-Git -->

| ID | 功能／公开入口 | 规范 | 源文件 | 复用与边界 | 验证定位 |
|---|---|---|---|---|---|
| F32 | Git预览／确认／冲突／应用／移除、host策略：`install_git_helper`、`remove_git_helper` | [PXY] [API] | `L4_4_1-*` | UI／CLI共用依赖注入用例，Remove不依赖仍存在的秘密 | [TINT] |
| F33 | Git配置读取与草稿、实际helper／SSH执行 | [PXY] [DATA] | `L4_4_2-*` | 保存草稿复用F07；执行复用F18，但保存不应用Git | [TINT] [TUI] |
| F34 | Git设备／范围投影和二级运行工具 | [UI] [PXY] | `L4_4_3-*` | 主表F20、字段F13；一个物理文件可有多个helper ID | [TUI] |

<!-- source-root: src/pipeline/L3_5-Preferences -->

| ID | 功能／公开入口 | 规范 | 源文件 | 复用与边界 | 验证定位 |
|---|---|---|---|---|---|
| F35 | 偏好读取、来源优先级、快照保存及设置页 | [OWN] [UI] | `L4_5_*` | 字段F12／F13；文件快照冲突与默认值分离 | [TUI] |

<!-- source-root: src/pipeline/L3_6-Isolation -->

| ID | 功能／公开入口 | 规范 | 源文件 | 复用与边界 | 验证定位 |
|---|---|---|---|---|---|
| F36 | 受管账号元数据／秘密定位与修订 | [DESK] [DATA] | `L4_6_1-DesktopAccount.*` | L2锁／writer及目录映射复用；不新设密码来源 | [TCORE] [TINT] |
| F37 | 开发空间配置、详情、Plan／Apply及双状态UI | [DESK] [UI] | `L4_6_1-IsolationSetup.*`, `L4_6_1-WorkspaceModule.cpp`, `L4_6_1-WorkspaceController.*` | 表单F13／列表F14，专有布局与默认引用仍见D03 | [TUI] [TINT] |
| F38 | 计划校验、显式账号／ACL应用及管理侧账号访问 | [DESK] | `L4_6_2-*` | 管理／目标账号责任分离；Plan不执行Apply | [TINT] |
| F39 | 受保护启动链、账号登录／注销、编辑器开关和原生宿主 | [DESK] | `L4_6_3-*` | 复用固定协议与受管账号，窗口关闭不等于账号注销；旧入口有实际调用，不能直接删 | [TINT] |

<!-- source-root: src/pipeline/L5-Workspace -->

| ID | 功能／公开入口 | 规范 | 源文件 | 复用与边界 | 验证定位 |
|---|---|---|---|---|---|
| F40 | 工作区／页面装配、导航、托盘与首页 | [UI] [OPT] | `L5-AppWindow.*`, `L5-WelcomeUi.*` | 同一FolderView、Runtime与各领域writer；仍有跨功能导航编排 | [TUI] |
| F41 | 唯一首次向导、创建／选择／演示、工作区配置生成 | [USER] [OWN] [OPT] | `L5-InitializationGuide.*`, `L5-WorkspaceSeed.*` | L5负责目录／模板与编排，调用三领域派生，共用缺失文件writer；不覆盖旧资料 | [TUI] |
<!-- inventory:end -->

## 3. 按功能规范核对后的复用决策

| ID | 发现／规范依据 | 决策与验收出口 |
|---|---|---|
| D01 | F20公用宿主原来在Controller内直接调用Proxy／Git／Permissions编辑与投影 | 已引入L2窄WorkspaceAdapter，各领域提供投影／编辑，L5仅装配。原生主表仍在Credentials且保留部分展示类型分支，未宣称目录及展示彻底通用化；实际编辑／后台投影不再硬连三领域模块 |
| D02 | F41原来按binding／placement派生代理路由和Git配置，与F25单路由候选有不同兼容语义 | 已把领域派生放回L3，L5只编排模板和目录；缺失文件writer与初始化行筛选共用L2。保留端口顺序、多路由和已有文件，不将新手严格候选替换旧行为 |
| D03 | F37复用字段和控件，但专有列表／详情和手写字段/defaults仍存在；此前从目录取首个代理配置 | 逐函数审阅批次已改为与首页共用`gateway_config_files`，只有唯一候选自动填入，多个留空。其余资料关联／共享列表评估未完成；双状态不能硬塞进普通记录开关，HTML同窗补建仍未实现 |
| D04 | [API]明确Node接受`model_service_id`引用路由，C++保存仍要求`service_id/credential_id` | 属于功能对等缺口，不能称为已统一；本轮保持旧协议。后续先制定同一契约，再用两入口相同反例验收，避免复制一份宽松validator |
| D05 | F31新手UI曾包含binding／设备／模型／凭证候选筛选 | 本轮已下沉为F25 `gateway_route_choices(source,now)`；UI仅生成安全昵称和摘要。无HWND的候选测试及原生导览回归验证。后续领域派生器可复用，不必从窗口取值 |
| D06 | F07、F23、F25、F35都“保存”，但分别为普通rev、授权尾事件、原字节快照CAS | 共用合适的锁／追加底层，保留各自冲突条件、备份和副作用；不合成万能保存函数。F25保存也不等于启用中转 |
| D07 | F05和F29都有跨块脱敏，C++／Node各有实现；F26／F29模型判断也有同类规则 | 语言与传输边界是保留理由，使用共同输入／反例核对语义；不通过跨进程往返复用每个字节处理。重复规则的漂移仍需持续测试 |
| D08 | F12／F13／F14已被多个模块消费，普通表单、分步表单、只读工具存在真实交互差异 | 保持可选步骤和明确草稿所有权；不再为新手重造完整表单。UI输入校验和领域提交校验都需要，前者不替代后者 |
| D09 | F22 `check_placement`在空device时取本机；新手候选是明确device的静态present筛选，执行还要重新判定 | 不因函数相似直接互换。若统一，先约定空device、missing／present冲突和时间快照语义。当前两者用途不同，不把候选标成可执行 |
| D10 | 原INDEX多为层号；已有规范与测试入口分散，功能易遗漏 | 本页41功能组，机械检查每个自有产品文件唯一归属、每行有规范与验证入口；INDEX仍保留文件导航，不复制本表。机械覆盖与实际人工审阅分开报告 |

## 4. 后续工作顺序与验收原则

逐函数的相似职责现单独展开在[50组职责对照](CRED-FUNCTION-SIMILARITY.md)，本表仍维护41个业务功能组；两种组数不互相替代。本轮将代理与开发空间两份进程参数引用合并到L2 `quote_process_argument`，进程结束／销毁策略继续由各领域管理，防止复用导致误终止外部工作。

先D03明确代理选择，再D02拆出派生用例，再D01解开公用宿主的领域依赖；D04作为契约对等工作单独处理。每项在本表更新实际出口和STATUS，不把“待复用”计入已完成。新增共享函数必须至少有现有调用者和明确语义，禁止为了以后可能使用建立泛型框架。

首轮完成D05与D10；后续逐函数批次增加全源码索引、公共字符串读取／列表摘要复用，并修复D03的多代理自动猜选，详见[函数审阅](CRED-FUNCTION-AUDIT.md)。其余条目是已定位债务或应保留边界，不表示全部函数完成了人工语义审计，也不表示产品已达到一万行。最新规模、当前测试和旧包边界见STATUS。

## 5. 从功能到现有测试的入口

下列是回归选择索引，明确区分测试代码存在与当前通过。上层索引负责其余历史测试，本表不代替完整测试注册。

| 功能组 | 直接测试入口 | 要验证的行为 |
|---|---|---|
| F01–F02、F18–F19 | [核心集成](../../../tests/core/cred_tests.cpp)、[Git集成](../../../tests/integration/cred_git_tests.cpp)、[目录校验](../../../tests/core/cred_folder_validation_tests.cpp) | CLI输出、稳定定位、只读与写入边界 |
| F03、F22–F23 | [授权判定](../../../tests/core/cred_grant_policy_tests.cpp)、[事件写入](../../../tests/core/cred_grant_write_tests.cpp)、[CLI契约](../../../tests/integration/cred_grant_cli_contract_tests.mjs) | 时效／范围／资源修订、确认后重验、事件CAS |
| F04、F30 | [控制脚本](../../../tests/integration/gateway_control_tests.ps1)、[进程边界](../../../tests/integration/gateway_process_tests.ps1)、[UI工作区](../../../tests/ui/workspace_contract_tests.cpp) `--proxy-ui` | 所有权、失败、未知状态、启停／保存分离 |
| F05–F06、F26–F29 | [HTTP策略](../../../tests/core/cred_http_access_policy_tests.cpp)、[Broker请求](../../../tests/integration/cred_broker_http_tests.cpp)、[Node管线](../../../tests/integration/gateway_pipeline_tests.mjs)、[引用路由](../../../tests/integration/gateway_reference_tests.mjs) | 模型证据、发送前复验、流终态、语言间边界 |
| F07–F17、F20–F21、F24–F25、F31、F34–F35、F40–F41 | [工作区契约](../../../tests/ui/workspace_contract_tests.cpp)、[实际重绘](../../../tests/ui/workspace_repaint_tests.cpp)、[双语UI](../../../tests/ui/cred_ui_tests.cpp) | 字段类型、草稿、引用、取消、导航／筛选；专项参数`--guided-editor`、`--proxy-ui`、`--git-ui`、`--folder-scroll`、`--workspace-seed` |
| F32–F33 | [Git集成](../../../tests/integration/cred_git_tests.cpp)、[工作区契约](../../../tests/ui/workspace_contract_tests.cpp) `--git-ui` | 配置草稿与安装分开、冲突／取消、多ID／仓库范围 |
| F36–F39 | [账号元数据](../../../tests/core/cred_desktop_account_tests.cpp)、[隔离计划](../../../tests/integration/isolation_plan_tests.ps1)、[双状态适配](../../../tests/integration/managed_workspace_tests.ps1)、[原生宿主](../../../tests/integration/workspace_native_tests.cpp)、[工作区契约](../../../tests/ui/workspace_contract_tests.cpp) `--ai-workspace-module` | 资料来源、Plan／Apply、登录／窗口分离及合成状态；真实ACL和账号仍另行验收 |

[USER]: ../../manuals/CRED-USER-MANUAL.md
[API]: ../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md
[DATA]: ../data/CRED-FOLDER-CONTRACT-DESIGN.md
[UI]: ../ui/CRED-JSONL-WORKSPACE-DESIGN.md
[PXY]: ../../manuals/CRED-JSONL-PROXY-GIT.md
[PERM]: ../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md
[DESK]: CRED-AI-DESKTOP-PROVISIONING.md
[OPT]: CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md
[OWN]: CRED-CONFIGURATION-OWNERSHIP.md
[DIST]: ../../manuals/CRED-WINDOWS-DISTRIBUTION.md
[NEW]: ../ui/CRED-BEGINNER-CREATION-PREVIEW.md
[TCORE]: ../../../tests/core/INDEX_2.md
[TUI]: ../../../tests/ui/INDEX_2.md
[TINT]: ../../../tests/integration/INDEX_2.md
