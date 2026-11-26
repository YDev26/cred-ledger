# 统一复用实施规格

> 文件版号：v2 · 状态：接口已定稿，阶段结果单独记录 · 来源：三份冻结接口规格、已验证源码迁移、10组工作清单和深审矩阵；本页由generate-reuse-execution-spec.py生成。

本规格完成从“相似候选”到“具体共享接口与消费者迁移”的设计收敛。用户要求先全审后优化，当前沿此顺序完成静态深审；原5项已验证改动不重做。本文中的测试向量是后续验收要求，不是测试已通过。

## 1. 实施顺序

8个阶段覆盖10个工作组；阶段包含等价替换和另列的行为修正。每阶段按实际范围拆小批次验证，不把静态设计当成产品完成或减行成果。

### R01 复用已有查询与文本入口

状态：已实施并验证。

前置：无；工作组：U01, U04, U05。

RequestId/RequestString调用现有json_string，AppContext日志路径委托DefaultLogPath；find_current_row用现有find_unique_row扫描。保留空ID、墓碑参与唯一性和返回原容器借用指针。

等价边界：删去同义局部实现，公共入口已存在；不改变路径来源优先级或错误码。

独立行为修正：无，不借重构改变行为。

- JSON非对象/缺失/错类型/空串
- 日志目录环境来源
- 重复ID含墓碑、空ID、指针属于原容器
- 相关核心/管线回归

退出条件：原实现移除，相关调用者全部迁移，目标构建和限定反例通过。

实际验证：Debug CredLedger/基础/Broker/认证/HTTP测试目标构建exit0。；聚焦CTest 4/4通过：cred_foundation_tests、cred_broker_tests、cred_broker_auth_tests、cred_broker_http_tests。；新增请求ID类型、空ID/墓碑歧义和返回容器地址反例；无真实provider/账号/ACL。

### R02 字段限制与字面路径匹配

状态：已实施并验证。

前置：R01；工作组：U02。

只集中field_matches与既有字面子路径组合谓词；secret/hidden/readonly各自列表与前置限制不变。

等价边界：保持~0/~1、数字星号、直接键中斜杠和PermissionProjection特殊hidden规则。

独立行为修正：无，不借重构改变行为。

- 匹配真值表
- secret-*不扩大为任意后代
- 派生只读前置条件
- 显式敏感复制仍保留确认/审计/清理

退出条件：重复谓词移除，字段可见/可复制/可编辑范围与既有规则一致。

实际验证：Debug CredLedger/基础/工作区/UI目标构建exit0；基础与同屏双语CTest2/2通过。；27行匹配真值表；secret/hidden/readonly独立集合、派生与引用只读前置分支、隐藏字段及链接限制反例通过。；通用编辑器47、模型服务85、共享密码61、权限界面96项通过；敏感复制、嵌套引用只读和保存取消保留。；两处旧UI断言已按契约修正：引用窗不再依赖英文ID标题，非当前类型SSH组允许隐藏；不修改产品行为。

### R03 读取结果与文件维护原语

状态：已实施并验证。

前置：R01；工作组：U03, U04。

按A规格先落地有界原始字节结果与单备份轮转；只迁移容量/失败矩阵已明确的消费者。首行读取、JSONL迭代逐个核对，不统一schema。

等价边界：保留原字节、缺失/空文件差异、Log流锁与审计字段；不对无限制消费者强加限额。

独立行为修正：load_contracts/max_rev_for_key完整读取失败拒绝部分结果；Gateway读取中增长超过既有限额的检测（独立于机械替换）

- 容量边界与SIZE_MAX
- 打开/属性/读取错误
- 读中增长/中断
- 原字节CAS
- 先关流再轮转和恢复失败

退出条件：每个迁移消费者的错误映射明确，故障注入不把部分前缀当成功，原协议回归通过。

实际验证：Debug GUI、基础、管线和工作区目标构建exit0；基础与管线CTest2/2，编辑器/偏好管线CTest1/1通过。；有界读取保留原字节，0/SIZE_MAX/边界/缺失/目录/共享锁打开失败、增长和坏流反例通过；失败不返回前缀。；契约与修订流扫描坏流拒绝部分结果；日志/审计复用单备份轮转，原锁和关闭顺序保留。；偏好、代理、界面资源各自保留错误映射；未向无限制凭证/授权读取新增容量限制。

### R04 任务与进程资源所有权

状态：已实施并验证。

前置：R01；工作组：U08。

现有WIL owner、ReadTask类型约束/worker票据、私有桌面CLI I/O壳逐项迁移；错误码先保存后清理。

等价边界：释放句柄不意味着终止进程，保持两控制器超时/析构区别；Account stdin EOF与ReferencePrepare继承不混用。

独立行为修正：同步cmd执行部分API失败映射改进另列测试；显式ChildEnvironment替代父环境暂改属于独立并发行为改进

- null与INVALID_HANDLE_VALUE
- 四种结果类型nothrow及throwing T编译反例
- 只释放一次
- 双管道与stdin模式
- 关闭窗口不误杀外部工作

退出条件：句柄/线程票据归属可追踪，限定进程/取消反例通过；不得将未测环境改进算成完成。

实际验证：Debug GUI/CLI、基础、代理、工作区及原生宿主测试目标构建通过；定向CTest8/8通过。；ReadWorkers唯一Lease替换手工Begin/End，当前Result类型无异常移动约束编译通过；代理生命周期与取消/配额回归通过。；两控制器/独立宿主改用WIL，自有句柄释放不改终止策略；借用秘密清零合并为ScopedSecretWipe。；ChildEnvironment不修改父环境，合成cmd进程确认环境继承和大小写覆盖；Capture保留非零业务退出并严格区分API失败。；桌面私有JSON进程壳7个假CLI场景通过，涵盖stdin EOF/秘密输入/合法拒绝/坏输出；保留原PowerShell UTF8 BOM。；最终边界复核将SecretWipe声明拆成窄头，Broker HTTP不依赖整套Platform或Windows；throwing move编译反例按约束拒绝。

### R05 模态选项与文件选择器

状态：已实施并验证。

前置：R02；工作组：U06, U07。

ModalOptions具名参数，旧签名兼容桥只转发到单一消息循环；文件选择器按现有PickDataFile增加必要过滤参数，几何计算先纯函数化。

等价边界：旧窗口类草稿映射由桥保留；栈/堆State、WM_QUIT、焦点/owner恢复仍原样。

独立行为修正：无，不借重构改变行为。

- 新旧选项相同
- 保存失败留窗口/取消一次确认
- 嵌套窗口/WM_QUIT
- DPI/滚动固定底栏
- 选择取消保持原输出

退出条件：所有迁移页面仍调用同一宿主，实际二级窗口及所选UI-smoke通过，无重复消息循环。

协作约束：若与R04同时修改任务所有权接口，先同步该等价子批的接口；不等待Capture或ChildEnvironment行为修正。ModalOptions自身不依赖进程或环境块。

实际验证：所有产品/测试RunModal调用迁移为ModalOptions，删除类名草稿登记与旧参数接口，仅保留一份消息循环。；Debug GUI/UI/工作区构建、同屏双语及编辑器管线CTest2/2通过；引导字段51、代理引导99及权限表单/签发通过。；纯几何测试验证负坐标显示器边界与原位保留；共享文件选择器保持取消输出不变和代理JSONL过滤。

### R06 领域投影与安全引用

状态：已实施并验证。

前置：R02, R05；工作组：U05, U06。

WorkspaceAdapter可见性回调接收原始筛选值，公共主表不解释私有标志；引用沿用file/id并保证快照寿命。

等价边界：保留invalid scope、JSON类型异常、各领域历史语义及via/recursive/through不同遍历。

独立行为修正：引用标签secret/hidden泄露路径独立修正；选择恢复从可变展示字段迁移稳定键时单独比较行为

- scope=0/1/-1/其它值
- 同ID跨文件、空/多候选
- 标签掩码与显式复制
- via一层/recursive不截断/through防环
- 取消不写入

退出条件：领域筛选迁移后主表只调用adapter，稳定身份及访问限制反例通过。

实际验证：Debug GUI/基础/工作区构建及基础、编辑器管线CTest2/2通过；模型服务85、权限96、Git19项通过。；共享主表只调用adapter.visible，保留history及原始scope=0/1/-1/其它整数和布尔类型异常。；公共标签判据阻止隐藏/秘密昵称输出；file/id比较忽略label，复杂引用遍历仍保留原算法。；已有主表file/key稳定恢复保留；单独代理ProjectionSelection的object_name方案继续作为明确设计延期，不将其宣称改完。

### R07 跨语言协议失败矩阵

状态：已实施并验证。

前置：R03, R04；工作组：U01, U09。

统一输入/成功判据反例，保留身份来源；先实现明确错误修正，再评估模型/profile事实共享，不建跨进程逐字符RPC。

等价边界：命名/字符原语可共享，最终授权始终逐请求重验，平台传输适配不合并。

独立行为修正：grantCheck必须兼顾进程结果与显式allow；stream:null明确作为非法输入；坏JSON/重复键/模型证据的差异按统一协议迁移

- 非零退出但stdout allow
- 结果非对象/非布尔
- null/重复键/坏JSON
- 模型wire与修订变化
- 授权链序和流start/chunk/end/error

退出条件：固定机器错误和无秘密输出，C++/Node共同反例通过，无真实provider调用。

实际验证：Debug GUI/CLI、HTTP策略和Broker HTTP构建通过；策略、Broker HTTP、Node管线、grant CLI契约CTest4/4通过。；grant过程成功和boolean allow同时成立才允许；非法对象/字段拒绝、合法deny保留原code和固定字段提示。；ServiceApi的stream:null改为正常bad_input，不发生类型异常；11个共享模型向量分别锁定C++/Node现行差异，未擅自改变Node解析政策。

### R08 局部绘图及低收益重复复核

状态：已实施并验证。

前置：R05, R06；工作组：U10。

图标/圆角仅在所属模块内参数化；低收益小包装可保留，把理由留在讨论表。

等价边界：LR_SHARED与自有GDI资源分开，保留透明、DPI和既有视觉。

独立行为修正：无，不借重构改变行为。

- 资源ID/尺寸/DPI
- GDI选回旧对象和释放
- 真实截图与无额外全局耦合

退出条件：只接受有第二个实际消费者且减重复收益明确的抽取；不以候选归零衡量完成。

实际验证：AppIcon/ProxyIcon共用同文件SharedIcon；主题Card接受半径和物理线宽，首页Rounded委托既有主题层。LR_SHARED及GDI恢复/释放顺序保留。；Debug GUI/UI/工作区构建通过；9张实际前后BMP逐字节一致，PNG已目视检查。；首页153项通过，6帧半屏高度/滚动像素差为0；歧义选择夹具改为两份合法单实例配置，未修改产品导航。

## 2. 五组接口与迁移契约

### A 接口组

采用有界原始字节小原语＋领域错误适配，不建立万能存储/解析框架。先实现核心和偏好消费者；读取失败、读中增长和旧scanner完整性分别标为correction，不以等价重构掩盖行为收紧。资料格式、锁/CAS和授权事件链不进入公共reader。

**ByteReadStatus / ByteReadPhase / ByteReadResult**

```text
enum class ByteReadStatus { ok, missing, stat_failed, not_regular, open_failed, too_large, read_failed }; enum class ByteReadPhase { existence, size, open, read, complete }; struct ByteReadResult { ByteReadStatus status; ByteReadPhase phase; std::string bytes; };
```

归属：src/pipeline/L2-Common/L2_1-FolderSupport.h

契约：成功status=ok、phase=complete且bytes为完整原字节；所有非ok结果bytes必须为空。phase只用于保留现有领域错误映射，不能推断权限。missing只表示存在性查询明确不存在；任何查询错误为stat_failed。结果不含输入原文、secret或路径诊断。默认初始化为read_failed/read，不默认成功。

**read_file_bytes**

```text
ByteReadResult read_file_bytes(const std::filesystem::path& path, std::size_t max_bytes);
```

归属：src/pipeline/L2-Common/L2_1-FolderSupport.cpp

契约：显式max_bytes，无默认上限。先无异常存在性/文件类别/大小检查；已超限不打开不分配整文件。使用固定大小缓冲逐块读取，只追加最多剩余额度，达到限额后额外读取至多1字节用于判超限，不计算max_bytes+1。内存不按file_size直接预分配；增长和短读按实际读结果处理。正常EOF且无bad为成功；bad或非EOF fail为read_failed，销毁局部部分bytes后返回空。保留BOM、CRLF、空白及NUL，不负责secret清零、schema、修订或CAS。std::bad_alloc作为资源异常传播，不写成missing/业务拒绝。非原子快照，调用者仍按原锁和比较策略处理并发。 phase映射固定：exists查询失败为existence；regular-file/file_size失败及not_regular为size；打开失败为open；读中增长超限或读取失败为read；正常完整EOF为complete。

**mapped_user_config_read**

```text
bool Read(const std::filesystem::path& path, std::string& bytes, bool& exists, std::string& error);
```

归属：src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp（保留私有适配签名）

契约：先保留empty/nonabsolute=>user_config_path_unavailable。missing=>true、exists=false、bytes空；存在性阶段stat_failed=>user_config_stat_failed；size阶段stat_failed/not_regular/too_large=>user_config_size；open/read阶段失败或读中too_large=>user_config_read_failed。成功exists=true且移动完整bytes。Load/Save仍使用原默认回退、repair与两次快照比较；任何失败不向caller提供部分byte内容。

**JsonlReader completeness contract**

```text
bool JsonlReader::Next(JsonlRow& row); // existing; caller checks stream.bad() after iteration
```

归属：src/pipeline/L2-Common/L2_1-JsonlReader.cpp 与 L2_1-FolderModel.cpp（本阶段不新增泛型迭代器）

契约：现有Next只表示得到一行，不代表schema合法或完整EOF。load_contracts/max_rev_for_key循环结束后检查in.bad；失败禁止把已读前缀或部分max_rev当作完整事实。该修正单列，不新增授权文件容量限制。

**消费者迁移**

- [L4_5_1-UserConfig.cpp](../../../src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp)：Read, LoadUserConfig, SaveUserConfig。Read私有适配委托read_file_bytes(path,kWorkspaceMaxBytes)并按phase映射现有固定错误；移除istreambuf_iterator整文件分配。LoadUserConfig/SaveUserConfig调用结构与默认/repair/CAS流程不变。（等价替换）
- [L2_3-WorkspaceContract.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：WorkspaceResource。仅permissions_management文件资源分支委托read_file_bytes(file,kWorkspaceMaxBytes)；missing/stat/not_regular/open维持workspace_definition_missing，too_large维持workspace_resource_too_large；新read_failed映射workspace_resource_unreadable。其他RCDATA分支原样保留。（行为修正，单独验证）
- [L4_3_1-GatewayConfig.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：Read, load_gateway_config, save_gateway_config。Read委托read_file_bytes(path,1024*1024)；任何非ok返回false。加载仍code=config_unreadable，保存原字节比较仍code=config_conflict。新增读中增长超过1MiB即拒绝，明确标为行为收紧，不能与纯等价提交混合。（行为修正，单独验证）
- [L2_1-FolderModel.cpp](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：load_contracts, max_rev_for_key。各自JsonlReader循环后检查in.bad。load_contracts失败清除候选contracts，返回false、code=contract_invalid、固定无secret诊断“读取 folder-contract.jsonl 失败”；max_rev_for_key失败重置max_rev=0/found=false并返回false、固定“读取文件失败: <contract.file>”，原writer停止追加。缺失可创建策略不变，不新增大小上限。（行为修正，单独验证）

**验收向量（定稿要求；实际执行结果见阶段记录）**

- 不存在路径 / 存在性查询permission denied → missing/existence/空bytes 与 stat_failed/existence/空bytes必须区分；偏好分别视为未创建和user_config_stat_failed。
- 普通0字节文件，max_bytes=0 → ok/complete，bytes为空；该结果与missing不同。
- 1字节文件，max_bytes=0；恰好N字节文件，max_bytes=N → 前者too_large，后者ok；不得因0容量或边界+1溢出产生误判。
- file_size>N，max_bytes=N → too_large/size，未整文件分配；偏好=>user_config_size，代理=>false。
- 读前size<=N，读取途中变为N+1或Read故障 → too_large/read或read_failed/read，bytes为空；偏好=>user_config_read_failed，代理按既有load/save分支分别映射。
- 带BOM、CRLF和NUL的N以内原始文件 → reader原样返回；解析/secret预处理由原调用者完成。
- SIZE_MAX上限与小文件 → 小文件正常读完，不计算max_bytes+1、不按SIZE_MAX分配；allocation故障不伪装missing。
- 授权/CLI当前无限制文件消费者 → 本阶段不迁移、不附加1MiB或其它默认限制。
- load_contracts/max_rev在合法前缀后发生badbit → 失败，不返回可用部分契约/部分max_rev；追加writer不执行；正常EOF保持原行为。
- 偏好保存比较间隙被外部修改 → 原有冲突检查与时间窗口不被reader声称原子化；不改变repair/备份/替换顺序。

**保留／延期设计**

- L0-Cli::read_secret_source：当前上限检查在BOM及全部尾CR/LF去除后执行；直接按64KiB原字节限额会拒绝旧输入。文件与stdin还涉及secret生命周期。待先规定原始容量政策，不混入此次reader迁移。
- CliSupport::read_json_object_file、GrantWrite::ReadRaw：两者当前没有文件上限；禁止为了共用有界reader擅自加上限。可另行设计无上限流式读取/显式容量策略后迁移。
- 共享所有JSONL schema与CAS：JsonlReader只共享词法/行号，普通rev、目标授权事件尾和多文件目录不是同一事务。继续保留领域校验。
- WindowsHandle完全统一读取器：本阶段沿用std::ifstream和filesystem错误语义；若需要原子身份/禁止reparse打开，需单独设计，不承诺reader消除TOCTOU。

**实施约束**

- 新状态phase是为保持现有错误映射，不得使UI显示原始文件内容或secret。
- 标为equivalent的偏好迁移仅指外部成功/失败与错误码语义；失败bytes清空是更强内部不变量，需确认所有caller在false时都不继续使用。
- 权限UI资源读取和Gateway读中增长、scanner badbit是独立correction，必须用单独回归记录。

### B 接口组

先收敛精确字段匹配、同步可见性与模态具名选项；不迁移统一主窗口，不合并各领域WndProc。全部为待实施规范，原5项已完成实现不重复计数。

**field_or_child_matches**

```text
bool field_or_child_matches(const std::string& pattern, const std::string& field);
```

归属：src/pipeline/L2-Common/L2_1-FolderModel.h；实现在L2_1-FolderProjection.cpp，与field_matches同模块。

契约：实现严格保持field_matches(pattern,field) || (!field.empty() && field.front()=='/' && field.rfind("/"+pattern+"/",0)==0)。只抽取表达式，不规范化字符串、不解码~0/~1。；field_matches现有规则保持不变：字面相等或数字尾缀星号匹配；secret-*不因子路径规则匹配/secret-1/x。；secret/hidden/readonly仍是独立集合；readonly的派生字段及引用只读前置分支保持原顺序。；PermissionProjection::Restricted的hidden只调用field_matches；该不同规则不迁移到新子路径表达式。

**WorkspaceAdapter.visible**

```text
struct WorkspaceViewFilter { bool include_history=false; int scope_selection=0; }; std::function<bool(const FolderRow&, const WorkspaceViewFilter&)> visible;
```

归属：src/pipeline/L2-Common/L2_3-WorkspaceAdapter.h；领域回调分别在PermissionProjection.cpp与GitProjection.cpp。

契约：空回调返回视图可见；仅同步读取投影行，不捕获HWND/runtime，不写数据，不作授权判定。；FolderUi先调用query_folder_rows(*file,{show_deleted})，再adapter.visible(row,{show_deleted,git_scope})，再MatchesFilter和行渲染；短路顺序保持。；权限回调返回include_history || row.obj.value("_permission_effective",false)。Git回调先排除!include_history && !obj.value("_git_current",false)，然后返回scope_selection==0 || obj.value("_git_global",false)==(scope_selection==1)。；scope_selection是原始整型控件值，0不筛、1全局、其余非0含-1均非全局，禁止clamp。obj.value缺失false，null/string/number仍按现有nlohmann类型异常传播，不改用json_true。；只有FolderUi现有权限/Git筛选分支迁移；同文件其余功能展示条件未在本批承诺删除。

**ModalOptions与RunModal新重载**

```text
struct ModalGeometry { int width, height, x, y; }; struct ModalOptions { ModalGeometry geometry; bool dialog_messages=true; DWORD extra_style=0; int minimum_content_height=0; ModalDraftOwner draft_owner=ModalDraftOwner::Host; int save_command=0; int cancel_command=IDCANCEL; }; bool RunModal(HWND owner,const wchar_t* class_name,WNDPROC proc,const std::wstring& title,void* parameter,const ModalOptions& options);
```

归属：src/pipeline/L2-Common/L2_3-UiModal.h/.cpp。

契约：geometry四值必须由调用方全部提供，单位仍为屏幕像素；minimum_content_height仍为逻辑尺寸。不要增加默认居中或自动改尺寸策略。；新重载不根据class_name猜save/cancel。draft_owner==Dialog时忽略宿主save/cancel；Host且save_command==0时不跟踪草稿；Host且save_command!=0时沿用现有通知/关闭确认路径。；现有位置参数签名暂保留为兼容适配器：仅构造options、查现有7个class登记的save/cancel，然后委托新重载。窗口注册、创建、嵌入、滚动、焦点、消息循环只保留新重载的一份。；逐消费者迁移完成后删除兼容适配器与class登记表，不并存第二个模态实现。返回bool仍仅代表窗口成功运行，不能当作保存成功。；保留ToolLayer对原owner启用/焦点恢复、嵌入子窗隐藏/恢复、WM_QUIT重投递、Dialog自行确认草稿、WM_SIZE有限二次布局和滚动逻辑，不引入统一State所有权。；FieldDialog不是永久Dialog模式：必须保留confirm_dirty_close条件选择；false时原class登记会启用Host的12001/12002。

**消费者迁移**

- [L2_1-FolderProjection.cpp](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：is_secret_field, is_readonly_field, is_hidden_field。将三个any_of的相同尾部匹配表达式委托field_or_child_matches；is_readonly_field前置派生/引用检查不改。（等价替换）
- [L2_3-WorkspaceFields.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：Restricted。只将hidden any_of内的相同表达式委托field_or_child_matches；is_secret_field调用保留。（等价替换）
- [L4_2_3-PermissionProjection.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：PermissionWorkspaceAdapter。提供权限visible回调；不修改本文件Restricted的hidden规则和正式授权判定。（等价替换）
- [L4_4_3-GitProjection.cpp](../../../src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp)：GitWorkspaceAdapter。提供Git current/history及raw scope回调，不改变当前obj.value错误类型行为。（等价替换）
- [L4_1_3-FolderUi.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：PopulateTable。删除该函数内两段workspace名称筛选，改调用adapter.visible；query_folder_rows->领域visible->MatchesFilter->渲染顺序不改。（等价替换）
- [L2_3-UiModal.cpp](../../../src/pipeline/L2-Common/L2_3-UiModal.cpp)：RunModal, ModalStyleProc。将现有唯一循环移动为options重载；旧签名查class草稿登记并委托。ModalStyleProc接收既有ModalScroll，不能另开第二套draft状态。（等价替换）
- [L2_3-FieldDialog.cpp](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：ShowFieldDialog。改调用options重载，原geometry/dialog_messages/style/height逐值迁移；draft_owner仍为state.confirm_dirty_close ? Dialog : Host。Dialog时save=0；Host时按原class登记保持12001/12002，不强行把全部字段窗变成Dialog。（等价替换）
- [L4_2_3-PermissionForms.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：Show。现有尺寸与最小高度逐值迁移，Host、save_command=13811、cancel_command=13812；保存成功仍由State的结果决定。（等价替换）
- [L4_2_3-GrantScopeDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：EditGrantScope。options显式Host、save=15005、cancel=15006；不改变ApplyScope校验、已签发范围及取消后不写行为。（等价替换）
- [L4_2_3-RouteRequirementDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：EditRouteRequirement。options显式Host、save=IDOK、cancel=IDCANCEL，保留480逻辑最小高度及现有几何。仅替换该函数现有RunModal调用。（等价替换）
- [L2_3-AuditDialog.cpp](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：ShowRequestAuditDialog。只读窗口options保留Host但save=0、cancel=IDCANCEL；保留独立的取消ReadTask/退订，不能由模态宿主接管后台任务。（等价替换）

**验收向量（定稿要求；实际执行结果见阶段记录）**

- pattern=secret, field=/secret/token → field_or_child_matches=true；原secret/hidden/readonly集合各自使用
- pattern=secret-*, fields=secret-1, secret-0, secret-abc, /secret-1/x → 依次true,false,false,false；不把数字星号扩成任意嵌套通配
- pattern=a~1b, field=/a~1b/x → 字面前缀匹配true，不把~1解码成/；其他调用field_matches本身仍原规则
- PermissionProjection hidden=[name], field=/name/x → 仍使用本文件field_matches-only规则，不因公共predicate扩大hidden
- 权限include_history=false；_permission_effective分别true,false,缺失 → 依次显示、不显示、不显示；include_history=true时不读取此值并显示
- Git scope_selection=0,1,2,-1；_git_global=true/false → 0全部；1仅true；2与-1仅false；不把-1钳制为0
- _git_global或_permission_effective=null/字符串/数值，且该分支实际读取 → 保留原obj.value<bool>类型异常；短路未读取时不新增异常
- options Host/save=0；Host/save!=0；Dialog/save!=0 → 分别无宿主草稿跟踪、既有通知/确认、只由dialog负责；不双重确认
- 嵌入工具窗创建失败/成功后返回，owner原先禁用 → 按原实现还原被隐藏子控件；不擅自启用owner；不新增顶层窗口
- 嵌套消息循环收到WM_QUIT → 原退出码重投递外层，不吞进程退出
- 敏感值显式复制并确认/取消 → 保留CopyFileField确认、gui-copy审计、序列号清理；禁止泄入搜索、标签、普通复制

**保留／延期设计**

- 所有WndProc统一函数：栈/堆State、异步观察、秘密清零、退订和取消次序不同，继续复用宿主而不合并业务消息过程。
- 自动布局DSL、领域控件全量声明：先完成visible和ModalOptions小范围迁移；只有新增两个以上等价消费者才扩大接口，不先建框架。
- 将scope规范为枚举或统一坏JSON为false：会改变-1与错误类型行为，必须单列行为修正，不纳入等价迁移。
- 其余class登记消费者：每个实际RunModal调用均需逐值迁移；旧适配器保留到ServiceApiDialog、AiHttpDialog、PreferenceEditor、History/Raw/Network等调用全部覆盖后才删除，禁止假称上述样本已覆盖所有调用。

**实施约束**

- ModalOptions.geometry无默认居中，所有旧调用必须保持原像素/逻辑尺寸区分；不得把minimum_content_height再缩放一次。
- 可见性回调不得移到后台线程或捕获短命State；false仅影响视图，不可据此改变授权。
- Win32结构与std::function添加可能影响复制路径；现有WorkspaceAdapter按值捕获project的后台代码必须仍只捕获所需窄回调。
- 静态等价结论仍须现有permissions/git/proxy/guided/scroll合成测试，不引用历史PASS代替当前验证。

### C 接口组

采用严格类型与明确过程结果，选定stream:null为非法输入bad_input；选择grant结果必须进程成功且业务显式允许才允许。两个行为修正独立于复用提交。C++与Node模型实现暂不强合并，先维护共同向量与差异表。

**read_service_stream_flag**

```text
bool read_service_stream_flag(const nlohmann::json& input, bool& stream);
```

归属：src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp（私有helper，若仅一个调用点可直接内联同逻辑，不新增公共API）

契约：先stream=false。stream缺失=>true；字段存在且为boolean=>赋值并true；包括null在内的其它类型=>false。无字符串/整数转换，不抛json类型异常。调用者沿用code=bad_input与message=stream 必须是布尔值，失败不注入认证或发送请求。

**decodeGrantProcessResult**

```text
function decodeGrantProcessResult(result) -> { ok, code, grant_id, event_id, fields };
```

归属：src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs（纯私有decoder；为测试可具名export，不接受执行命令/目录参数）

契约：result.error优先=>{ok:false,code:grant_spawn}；stdout按原trim解析失败=>grant_output。parsed必须非null非array object，allow必须boolean；code/grant_id/event_id/message若出现必须string，否则grant_output。result.status不是整数或不为0时一律ok=false；若parsed.allow===true返回新增固定grant_process_failed，若parsed.allow===false保留其非空code或grant_denied。仅status===0且parsed.allow===true可ok=true；成功code沿用非空parsed.code或allow。输出grant_id/event_id仍使用允许字段、缺失空串；fields只从固定7项名单匹配parsed.message产生，不转发原stdout/stderr或任意对象。

**GrantProcessResult shape**

```text
{ error?: Error, status: number | null, stdout: string | Buffer | null, signal?: string | null }
```

归属：Node child_process.spawnSync既有返回值；不用自建统一进程类型

契约：decoder只读，不启动进程；当前grantCheck继续构造原args、执行原spawnSync、传入完整原始结果。placementAllows输出使用allowed/enforce，不套allow decoder，仅保留已有status===0条件。

**Model evidence vectors**

```text
No new shared runtime API in this batch; retain inspect_http_model(input) and parseModel(body)
```

归属：tests/core/cred_http_access_policy_tests.cpp、tests/integration/gateway_pipeline_tests.mjs及跨语言差异表

契约：当前C++区分Opaque/Missing/Known并拒绝重复键；Node坏JSON返回空串、重复键后值。先以同一fixture描述当前输出和目标严格输出，严禁直接把Node空串解释为C++Missing。等各路由类型映射确定后再单独实施Node严格解析，不引入RPC或两个返回形态的隐式兼容。

**消费者迁移**

- [L4_3_1-ServiceApi.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：build_service_http_request。现有stream前检改为字段存在必须boolean；null明确返回bad_input/stream 必须是布尔值。之后只取已验证bool或缺省false，消除value<bool>对null抛错路径。保持其它字段校验顺序、body原字节、认证注入与wire gate不变。（行为修正，单独验证）
- [L4_3_2-GatewayAuthorization.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)：createAuthorizationStages, grantCheck。提取decodeGrantProcessResult后由grantCheck委托；先保留当前正常allow与deny返回字段，独立加入exit status/对象/字段类型校验。允许只在status=0且boolean allow=true时成立。合法deny的现有constraint_model/default_deny/usage等code继续保留，不以新增code覆盖正常拒绝诊断。（行为修正，单独验证）
- [L4_3_2-GatewayAuthorization.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)：placementAllows, authorizeRoute。不迁移placement至grant decoder；允许字段allowed与enforce含义不同。authorizeRoute现有identity→binding/placement→grant→发送顺序和403输出继续保留；不缓存allow、不放宽enforce_auth=false/true分支范围。（等价替换）
- [gateway_pipeline_tests.mjs](../../../tests/integration/gateway_pipeline_tests.mjs)：parseModel contract vectors, authorization stage vectors。扩充纯decoder测试，并为Node模型解析列当前/目标差异；测试缺失、坏JSON、重复键、非对象、model null/number/空串；本阶段不改变parseModel产品返回形态。（等价替换）

**验收向量（定稿要求；实际执行结果见阶段记录）**

- ServiceApi input缺失stream、stream=false、stream=true → 分别成功false、成功false、成功true，保持原行为。
- ServiceApi stream=null/0/1/"true"/[]/{} → 统一正常失败结果code=bad_input、message=stream 必须是布尔值，无异常逃逸、无认证注入、无传输。null从异常变正常拒绝为correction。
- grant spawn error，stdout含allow=true → grant_spawn优先，ok=false，不解析stdout作为许可。
- status=0，stdout={allow:true,code:"allow",grant_id:"g",event_id:"e"} → ok=true；字段与原成功投影一致。
- status=13/11/2，stdout为合法allow=false与constraint_model/default_deny/usage → ok=false；保留现有code、合法ID及固定fields提示，不当作进程成功但也不丢失原拒绝理由。
- status=13或null，stdout={allow:true,code:"allow"} → ok=false、code=grant_process_failed；不接受进程失败后的成功样式JSON。
- status=0，stdout坏JSON/null/[]/数字，或allow="true"/1/缺失 → grant_output且ok=false；不把truthy当true，不抛异常。
- status=0/13且allow=false，code或ID或message为对象/数组/数字 → grant_output；不向HTTP响应或审计转发任意非字符串对象。
- Node bad JSON / 重复model键 / 无model对象，与C++同一输入 → 差异表明确当前Node空串/后值和C++invalid/missing；暂不声称行为已统一。
- 有效业务deny code=constraint_model message含model且含其它任意字串 → fields只输出固定allowlist中的model；stderr及完整message不转发。
- grant subprocess valid status=0但allow=false → 仍拒绝，不因进程成功而允许；实际许可需两个条件同时成立。

**保留／延期设计**

- Node模型解析立即换成C++语义：坏JSON、重复键、非JSON请求与Opaque的区别会影响proxy/direct和引用路由；本阶段先共同向量，不通过简单JSON.parse包装伪装统一。
- 通用placement/grant同一decoder：placement的allowed/enforce和grant的allow/追踪ID不是同一schema；共享spawn事实不应共享最终业务判断。
- 自动新增grant spawn timeout/maxBuffer/进程终止：属于进程生命周期政策变化，交给D组；C只修成功判据，不顺便改变超时、终止或重试策略。
- 自动修改enforce_auth=false配置或补齐配置字段：这是既有显式配置分支，不属于成功判定复用；不能默默扩大授权启用范围。

**实施约束**

- 新增grant_process_failed需同步用户错误映射/测试，但不能回退到allow样式以兼容；新增条件只收紧失败路径。
- decoder类型校验会使异常畸形输出变成正常拒绝，必须以独立correction记录。
- 模型共同向量区分current与target，避免只改测试期望宣称产品已统一。
- 没有构建、调用provider或真实CLI；本文件是可执行设计范围，不是运行验收结果。

### D 接口组

定稿采用现有WIL owner、ReadTask结果类型约束与计数票据、DesktopRuntime私有JSON进程壳。先做当前消费者行为不变的迁移；可靠同步捕获与显式子进程环境块为独立correction阶段。业务模块仍决定等待/终止/协议校验，不建立统一ProcessRunner。本规格未实施，不代表用户已逐条批准行为更改。

**existing_wil_owners**

```text
wil::unique_handle; wil::unique_hfile; wil::unique_process_information; get()/put()/reset()/release()
```

归属：沿用src/vendor/wil/resource.h；各Controller与WorkspaceHost在本地持有，不新增自有句柄框架。

契约：OpenProcess/token和ShellExecuteExW返回的自有HANDLE用unique_handle；CreateFileW/CreateNamedPipeW/CreateToolhelp32Snapshot用unique_hfile。两类WIL is_valid都排除nullptr/INVALID_HANDLE_VALUE，但默认哨兵不同，按API输出使用put/reset。PROCESS_INFORMATION可用unique_process_information。GetCurrentProcess/GetCurrentThread/GetStdHandle及传入HANDLE只借用，不接管。owner只CloseHandle，不自动TerminateProcess、不删结果文件、不授予权限。需要原错误码时先保存DWORD，再清理；借用调用只传get()。

**read_task_value_constraint**

```text
template<class T> class ReadTask { static_assert(std::is_nothrow_move_constructible_v<cred::Result<T>>, "ReadTask requires a nonthrowing result move"); /* keep Start/Take/Cancel */ };
```

归属：src/pipeline/L2-Common/L2_3-UiReadTask.h

契约：仅约束邮箱emplace/Take的Result移动。FolderLoad、FolderReadSnapshot、ProxyObservation、RequestAuditPage已由独立MSVC探针确认满足，未来不满足类型编译拒绝。不是全部线程操作noexcept保证：read回调异常仍转换background_failed；分配、mutex、错误结果构造、detach仍可能失败。Cancel只丢结果不终止读取，Busy到done后的Take才解除。

**read_worker_lease**

```text
class ReadWorkers::Lease { public: Lease(Lease&&) noexcept; Lease& operator=(Lease&&)=delete; ~Lease() noexcept; Lease(const Lease&)=delete; private: ReadWorkers* owner_; }; std::optional<ReadWorkers::Lease> ReadWorkers::Acquire();
```

归属：src/pipeline/L2-Common/L2_3-UiReadTask.h；Lease为ReadWorkers嵌套类型，仅Acquire能构造有效票据。

契约：Acquire在原mutex下检查count<4并增加，满额返回nullopt。Lease析构仅owner_非空时执行原End；移动置空源，禁止复制。Start先建mailbox再Acquire，将唯一Lease按值move进worker闭包；闭包销毁负责恰好一次归还。线程构造失败由局部/闭包Lease析构归还，删除原手工End，不能同时保留两条清理。票据只管理计数，不负责Stop/join，也不解决detach失败或OOM。

**desktop_json_process**

```text
function Invoke-DesktopJsonProcess([string]$Executable,[string[]]$Arguments,[ValidateSet('account','reference')][string]$ErrorPrefix,[bool]$RedirectInput,[scriptblock]$WriteInput=$null)
```

归属：src/pipeline/L3_6-Isolation/L4_6_2-DesktopRuntime.ps1；仅供本脚本两个包装调用的私有约定函数。

契约：参数保持原双引号/CR/LF拒绝和TrimEnd反斜杠后包引号；对应错误为ErrorPrefix+'_arguments_invalid'。保持UseShellExecute=false、CreateNoWindow=true、stdout/stderr重定向、stdout UTF8无BOM。RedirectInput=true时执行内部WriteInput或空writer，然后Close输入；false时不重定向也不Close。初批保留写入/关闭后才启动两个ReadToEndAsync的次序，无新增timeout。WaitForExit后排空两流，坏JSON为*_cli_invalid_response；空/false结果或非零退出且result.ok为真为*_cli_failed；非零且ok=false仍返回结构化对象，不强化ok类型。finally Dispose并清本地输出引用，原始stderr不回显。Start/写入/等待异常保留原异常；只有返回结果输出到PowerShell成功管道。

**borrowed_secret_wipe**

```text
class ScopedSecretWipe final { public: explicit ScopedSecretWipe(std::string&) noexcept; ~ScopedSecretWipe() noexcept; ScopedSecretWipe(const ScopedSecretWipe&)=delete; ScopedSecretWipe& operator=(const ScopedSecretWipe&)=delete; ScopedSecretWipe(ScopedSecretWipe&&)=delete; ScopedSecretWipe& operator=(ScopedSecretWipe&&)=delete; private: std::string& value_; };
```

归属：src/pipeline/L2-Common/L2_2-Platform.h/.cpp；当前CLI/Broker均链接此模块，不将独立WorkspaceHost拉入core。

契约：只借用string对象，不复制、不缓存data指针。析构按当时data()/size()清零，不clear、不改变size。Windows保留SecureZeroMemory，非Windows保留现有分支行为。被借用对象必须更长寿，不可移动出scope。只保证当前分配size内擦除，不保证capacity、旧分配或JSON/编码等副本；upsert.secret仍单独清理。

**captured_command_result**

```text
enum class CaptureStatus { completed, pipe_failed, inherit_failed, start_failed, read_failed, wait_failed, exit_query_failed }; struct CapturedCommand { CaptureStatus status; unsigned long system_error=0; int exit_code=-1; std::string output; }; CapturedCommand capture_command(const std::string& command);
```

归属：第二阶段correction置src/pipeline/L2-Common/L2_2-Platform.h/.cpp；当前bool run_command_capture签名先保留。

契约：仍执行cmd.exe /c已有shell命令、合并stdout/stderr、继承stdin、无限等待，不是argv执行器，不加入timeout。分别检查CreatePipe/SetHandleInformation/CreateProcess/ReadFile/Wait/GetExitCodeProcess并在cleanup前存系统错误。ERROR_BROKEN_PIPE为EOF，其余read错误不算completed。completed只代表采集/等待/退出查询完整，不代表exit_code==0；失败partial output仅作诊断，不能当业务结果。收紧原部分失败返回true属于correction，不能在等价owner迁移时顺便改动。

**child_environment_block**

```text
class ChildEnvironment final { public: ChildEnvironment(); void Set(const std::wstring& name,const std::wstring& value); void Erase(const std::wstring& name); const wchar_t* data() const noexcept; ~ChildEnvironment() noexcept; ChildEnvironment(const ChildEnvironment&)=delete; ChildEnvironment& operator=(const ChildEnvironment&)=delete; ChildEnvironment(ChildEnvironment&&)=delete; ChildEnvironment& operator=(ChildEnvironment&&)=delete; };
```

归属：后续correction用src/pipeline/L2-Common/L2_2-ChildEnvironment.h轻量header-only；Broker和独立WorkspaceHost只包含头，不扩大Host链接依赖。

契约：构造函数复制GetEnvironmentStringsW并FreeEnvironmentStringsW；普通键OrdinalIgnoreCase覆盖，保留特殊=驱动项，输出按Windows环境约定排序/双NUL结尾。Set空值与Erase不同；普通名拒空、NUL及=，值拒NUL。继承未覆盖项，CreateProcessW用CREATE_UNICODE_ENVIRONMENT/data()，不改父环境。清理自有块size范围和替换前旧值；禁复制，不声称擦除分配器旧容量/临时string全部副本。父环境并发可见性和失败行为改变，必须独立验证。 Set/Erase成功时立即重建私有排序块，data()仅借用已构建的连续缓冲，不分配；后续修改会使旧data指针失效。每个调用者在本地直接构造，不返回需要复制/移动的环境对象。

**消费者迁移**

- [L4_3_3-GatewayController.h](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h)：GatewayController::Busy, GatewayController::process_。process_改unique_handle、Busy用显式bool，其他公开接口保持。（等价替换）
- [L4_3_3-GatewayController.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp)：GatewayController::~GatewayController, GatewayController::Begin, GatewayController::Poll。CreateProcess句柄分别接管，线程立即释放，Poll/析构用get/reset；20秒超时及析构仍显式TerminateProcess自有控制脚本，正常done不终止；result_原位置清理。snapshot/允许动作不变，不能把脚本结束当Node已停止。（等价替换）
- [L4_6_1-WorkspaceController.h](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h)：WorkspaceController::Busy, WorkspaceController::process_。process_改unique_handle，Busy用显式bool；不导入GatewaySnapshot或代理状态规则。（等价替换）
- [L4_6_1-WorkspaceController.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)：WorkspaceController::~WorkspaceController, WorkspaceController::Begin, WorkspaceController::Poll。ShellExecuteEx成功后接管hProcess；CreateProcess分别接管线程/进程。创建失败先保存GetLastError，再reset/删文件。Apply无超时，其余45秒只关闭观察句柄、不杀外部工作；运行中析构保留结果文件；exit_code/协议/未知能力判定原样。（等价替换）
- [L4_6_3-WorkspaceHost.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：Handle, ProcessIdentity, OtherLogonProcesses, Owned, Processes, CloseWindows, Refresh, StartWindow, AuthenticatedRequest, Host, Client。按API类别将本地Handle改WIL；.value变get、&value变put、close+null变reset。GetCurrentProcess等只借用。保留所有SID/LUID/创建时间/二进制校验、RevertToSelf、DACL、WM_CLOSE和等待顺序；删除本地Handle，不合并Host/Client业务流程。（等价替换）
- [L2_3-UiReadTask.h](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：ReadWorkers::Begin, ReadWorkers::End, ReadWorkers::Drain, ReadTask::Start, ReadTask::Take, ReadTask::Cancel。以Acquire/Lease替换Start的Begin及两处手工End；票据捕获进线程后由唯一owner归还。加Result<T>无异常移动编译约束。保留Cancel不join、未Take仍Busy、最终进程Drain，以及thread启动失败不发布mailbox。不支持任意throwing T，不扩为任务调度框架。（等价替换）
- [L4_6_2-DesktopRuntime.ps1](../../../src/pipeline/L3_6-Isolation/L4_6_2-DesktopRuntime.ps1)：Invoke-DesktopAccount, Invoke-DesktopReferencePrepare, Invoke-DesktopJsonProcess。两个包装只保留参数组合和领域输入/输出，共有启动/管道/解析/finally移至私有函数。Account三种Mode均RedirectInput=true，Metadata/Read无writer只EOF；Store writer保留BSTR→UTF8 JSON行→写/flush及finally清inputBytes、ZeroFreeBSTR。Reference RedirectInput=false。不新增timeout/kill、不输出原始stderr；删两份重复壳。（等价替换）
- [L0-Cli.cpp](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：command_credential_upsert。在原scope建ScopedSecretWipe(secret)，删除局部struct；upsert.secret独立擦除保持原位置。（等价替换）
- [L4_3_2-BrokerCli.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.cpp)：broker_cli_sign。原KeyClear scope改ScopedSecretWipe(key)，保持所有解析/签名失败的清理覆盖及返回码。（等价替换）
- [L4_3_2-BrokerAuth.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：verify_broker_auth。原KeyZero改借用ScopedSecretWipe，HMAC/nonce/常量时间比较次序及跨平台清零语义不变。（等价替换）
- [L4_3_2-BrokerHttpUseCase.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：BrokerHttpUseCase::Execute。原SecretZero同scope借用credential.secret；同步/流发送和错误返回后仍擦当前对象，不提前清理仍使用的认证输入。（等价替换）
- [L2_2-Platform.cpp](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：capture_command, run_command_capture。先实现新详细结果API，旧签名保留。只有独立错误语义修正批次才让wrapper以status==completed返回；不在句柄等价迁移中强化错误。（行为修正，单独验证）
- [L4_4_2-GitConfig.cpp](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：ValidateRepo, ReadExistingValues, ApplyGitHelper, RemoveGitHelper。逐调用点迁移新Capture结果，采集失败独立报错，完整采集后的Git非零仍按原领域规则处理（如get-all视无键、预清理unset可尽力）；cmd引用规则不改。逐个保留现在的中文错误信息和哪些预清理命令忽略退出状态的规则。（行为修正，单独验证）
- [L4_3_2-Broker.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：RunGitLsRemote, SaveEnv, RestoreEnv。后续独立批次本地构造ChildEnvironment并覆盖四键并传Unicode环境块，删除父环境Save/Set/Restore；保持15秒自有Git超时终止、64KiB/16KiB输出限制、脱敏/临时文件清理；输入password和环境块各自擦除。（行为修正，单独验证）
- [L4_6_3-WorkspaceHost.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：StartWindow。本地构造ChildEnvironment取得目标登录宿主的环境，以launch.json.environment覆盖；CreateProcess传Unicode块，删除父环境暂改/恢复。保持SID/LUID、工作目录、inheritHandles=false和窗口跟踪。该批修改父环境可见性，单独记correction。（行为修正，单独验证）

**验收向量（定稿要求；实际执行结果见阶段记录）**

- OpenProcess/token失败null；CreateFile/NamedPipe/snapshot失败INVALID_HANDLE_VALUE；正常自有句柄；伪句柄和借用HANDLE → 失败/借用不关闭，正常自有恰好关闭一次；GetLastError在cleanup前保存；不扩大查询/终止权限。
- Gateway控制脚本20秒未结束，Workspace普通操作45秒未结束，Apply等人工确认，窗口析构 → Gateway仅终止自有控制脚本并清文件；Workspace只释放观察、Apply不限时；不误杀编辑器/Node，结果文件按原条件清理。
- ReadTask四票据在途，再申请第五个；线程构造失败；完成但未Take；Cancel在读中 → 第五个拒绝，构造失败票据一次归还，不发布邮箱；完成后配额回收但槽仍Busy直到Take；Cancel不join/不杀，结果丢弃且不访问已销毁窗口。
- 四个当前Result<T>和合成ThrowingMove类型 → 当前四型编译通过；新的ReadTask<ThrowingMove>因约束编译拒绝。只证明移动性质，不把它扩为所有线程异常安全。
- Account Metadata/Read/Store和ReferencePrepare；Store写入成功/异常 → Account均重定向并EOF，Reference继承stdin；Store秘密只进JSON行stdin，BSTR和字节finally清理，命令行/日志无秘密。
- 桌面CLI退出0+ok=true、退出0+ok=false、非零+ok=false、非零+ok=true、空输出、坏JSON → 前三项按原规则返回，非零+ok=true或空/false对象抛*_cli_failed，坏JSON抛*_cli_invalid_response；不把过程结果当授权。
- 假CLI两输出管道满、Start/Write/Wait失败 → 共享壳保留原顺序并Dispose，不回显原始stderr；锁定旧行为后，提前排流改善单列correction，不宣称现写入前不排流可支持任意I/O协议。
- ScopedSecretWipe正常/早退/异常，string重分配，存在另一upsert.secret副本 → 析构擦当前size不改长度，旧分配/容量不保证，第二副本独立擦除；不增加按值拷贝，对象不得提前销毁或移走。
- 新Capture的pipe/inherit/start/read/wait/exit-query故障以及ERROR_BROKEN_PIPE → 分别给状态和原error，broken pipe为EOF，其他读失败不是completed；非零业务exit与采集失败分开，partial output不作可靠业务数据。
- 环境键缺失/空值、A/a重复、=C:、Unicode值、NUL/非法普通名、无关继承键 → Set空值和Erase不同，普通键大小写覆盖，驱动项和继承项保留，非法输入不启动，输出排序/双NUL正确。
- 两合成子进程并行不同环境覆盖、CreateProcess失败、环境块销毁 → 父环境不变、子进程不互相污染，失败无父环境残留，自有块擦除，不输出秘密、不保证分配器所有旧副本。
- 独立编译CredWorkspaceHost和现有身份/管道合成测试 → 仅系统库和vendor头依赖，不链接core/UI；SID/LUID/创建时间/二进制校验和权限拒绝顺序不变。

**保留／延期设计**

- 统一所有进程控制器或使用可配置自动kill析构器：不采用；Gateway20秒终止、Workspace45秒解除观察、Apply不限时、ManagedWorkspace20秒查询协议是不同领域。不让资源owner承担生命周期政策。
- 将Invoke-ManagedWorkspaceNative也迁入DesktopRuntime私有壳：本次不适用；它有20秒WaitForExit、protocol=2/manifest验证和原native错误码，需独立协议适配设计，不能借调用相似直接合并。
- 任意throwing-move结果和万能异常恢复：先限定已验证四型。Lease不解决mutex/错误结果分配/detach失败，未来扩展另设异常契约；不把潜在模板问题称当前生产已证实故障。
- 桌面进程提前排流/统一超时或取消：修改调度和终止语义，独立correction；初次等价提取保留现有顺序，不能因新helper自动加timeout。
- 立即统一可靠同步Capture/子进程环境块：两者都是推荐的后续correction，需要确认失败/继承行为及故障注入后再迁移，不与owner/Lease等价批次混合。
- 拥有秘密值的泛型Secret容器替换所有JSON/HTTP对象：范围过大且可能新增副本。先仅借用scope清理，不为当前少数析构重复引入全局秘密对象模型。

**实施约束**

- 这是可实施设计，不是已验证实现；未来每批仍需构建和聚焦合成用例，不借用历史测试声称新代码通过。
- WinAPI错误在cleanup前保存，所有borrowed句柄保持借用；归还资源不能代表业务成功或子进程已退出。
- 独立WorkspaceHost不能因为复用L2平台.cpp而链接完整UI/core；只使用既有vendor WIL及专门header。
- ReadWorkers::Lease只集中计数归还，不能笼统声明read线程所有异常可恢复；相关内存分配/锁/detach异常保持明确限制。
- DesktopRuntime历史参数包引号/TrimEnd不是通用Windows argv转义；本组不顺便替换其引用策略或WorkspaceHost的Quote。
- ChildEnvironment会复制继承环境，可能含敏感值；禁止日志/序列化，构建中临时string和旧分配清理需要专项验证，不用析构包办全部安全承诺。

### E 接口组

先复用FileReferenceTarget与唯一查询，标签仅共享公开可读性判据，不统一不同文本转换或显示格式。跨来源显式保存目录；隐私保护修正与稳定选择键迁移分别标correction。

**same_file_reference**

```text
bool same_file_reference(const FileReferenceTarget& left, const FileReferenceTarget& right);
```

归属：src/pipeline/L2-Common/L2_3-WorkspaceFields.h/.cpp

契约：比较left.file==right.file && left.id==right.id，忽略label；仅比较同一FolderLoad来源内的目标，不自动规范化路径、不在比较时读磁盘。；跨目录调用者必须另存原来源目录并分别比较，不能因两个file/id相同就视为同记录。保持FileReferenceTarget布局，不增加source字段造成全图重构。；选择器沿用现有ChooseFileReference返回bool和输出参数；空/取消不修改selected，单候选仍自动选择，多候选仍弹现有菜单。

**is_public_label_field**

```text
bool is_public_label_field(const FileContract& contract,const std::string& field);
```

归属：src/pipeline/L2-Common/L2_1-FolderModel.h；实现在L2_1-FolderProjection.cpp。

契约：只返回!is_secret_field(contract,field) && hidden_fields中没有field_or_child_matches命中；不读取记录值，不做路径查找、文本转换、拼接或默认值。；不同调用者保留各自转换：folder_reference_label与ResolveReferences用field_raw，Nick用json_string，不能借共享把数字name转换成Nick可显示文字。；不可读label由原调用方回退稳定id，格式继续分别是name (id)、单name或parent → child；不会新增全局格式枚举。；新增Nick隐藏name保护及folder_reference_label秘密/隐藏name保护是独立correction；原ResolveReferences最终label已检查Restricted，可以同义委托。；此函数只用于公开标签，不适用于显式敏感复制、原始秘密读取或权限判定；CopyFileField原流程完全保留。

**既有find_unique_row而非新增通用解析器**

```text
template<class Matches> const FolderRow* find_unique_row(const FolderFile* file,bool& ambiguous,Matches matches);
```

归属：复用src/pipeline/L2-Common/L2_1-SnapshotQuery.h，不新增重叠API。

契约：匹配谓词由消费者提供；先在全部current_rows判定唯一，再按原消费者规则排除deleted。；find_unique_id继续拒绝空id；find_current_row若保留空id原行为，不得委托find_unique_id，改委托find_unique_row并用原field_raw(id)匹配。；返回指针只借用原快照，不能返回局部投影/临时vector元素；复杂ResolveReferences保留原过程。

**消费者迁移**

- [L2_3-WorkspaceFields.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：ResolveReferences。将两处目标去重表达式委托same_file_reference，保留不同路径遍历次序；不改变via/recursive/through算法。（等价替换）
- [L2_1-FolderProjection.cpp](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：find_current_row。用现有find_unique_row承载遍历，原id谓词、空id行为及先唯一后deleted保持；不引入新容器。（等价替换）
- [L2_1-SnapshotQuery.cpp](../../../src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp)：folder_reference_label。保留原file/row唯一查找与field_raw转换，仅在读取name前用is_public_label_field判断；受限时回退原id。保留name==id或空只出id，其余name (id)格式；新增保护单列correction。（行为修正，单独验证）
- [L4_3_4-GatewayEditor.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：Nick, BuildChoices。Nick原file存在与json_string转换保留，将只查secret改为is_public_label_field("name")；只新增hidden-name保护，回退仍json_string(id)。RouteChoice稳定key/references和筛选保持。（行为修正，单独验证）
- [L2_3-WorkspaceFields.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：ResolveReferences。ResolveReferences只在最终label读取处用is_public_label_field替代与之同义的!Restricted，field_raw/utf8转换和格式保持；字段本身Restricted及所有分支不动。（等价替换）

**验收向量（定稿要求；实际执行结果见阶段记录）**

- targets file/id相同、label不同；file不同但id相同 → 前者身份相同，后者不同；标签不能当身份
- 两个来源目录中相同file/id → 调用者source不同即不相同，不仅调用same_file_reference就恢复选择
- ChooseFileReference空候选或菜单取消，selected已有值 → false且selected保留；一个候选沿用自动选中；多个候选返回被点击的file/id
- label_field=name且secret/hidden；label空或label==id → 普通标签回退稳定id，folder_reference_label不再拼敏感name；显式敏感复制流程保持可确认执行
- find_current_row空id；find_unique_id空id；两行相同id其中一行deleted → 分别保持各自旧空id策略；重复仍ambiguous，不先滤deleted后错误选中live行
- via链在中间引用再次声明via → 按现有规则拒绝，不递归增加第二层中间关联
- recursive存在超过任意固定层数的有效链及(file,id)环 → 不新增深度截断；按已加载快照与visited(file,id)终止，顺序保持
- through存在同file/id不同field路径以及真正三元组循环 → 不同field独立解析，active(file,id,field)只截断实际循环并在返回后erase
- 同昵称多个实体、删除目标、通配field里一个值找不到目标或受限 → 稳定ID区分；deleted跳过；保留当前整体失败/清空结果规则，不悄悄变部分成功
- ProjectionSelection在重复object_name的列表刷新 → 本批不改其旧行为；待显式稳定身份迁移修正时另加回归，不套用同义重构。

**保留／延期设计**

- 通用RelationResolver/图引擎：via限制、recursive visited与through active语义不同；当前只提取身份比较与安全label，完整解析继续单一ResolveReferences。
- ProjectionSelection的object_name改稳定key：现有恢复规则基于昵称且可能重复；需要确定运行实例/路由/配置三类身份，属于行为修正，不是删两行代码。
- 全局ReferenceTarget增加绝对source目录：当前FileFieldReferences单来源快照已经足够；跨源身份由拥有者显式保存，待两个实际跨源控件再增加统一对象。
- 改变候选缺失时部分成功规则、增加递归深度上限：会改变现有引用有效性与结果集，禁止在复用批次实施。

**实施约束**

- 安全标签函数失败退回稳定id不是授权；最终使用仍须实时重验binding/placement/资源修订。
- 普通标签不得复用敏感CopyValue；两种路径返回值信任等级不同。
- 一个snapshot内返回的借用指针不能越过reload/异步边界，UI只保存owned file/id/label值。
- 选择恢复修正、标签隐私修正与等价查询迁移需分别提交验证证据，禁止把当前差异写成既已统一。

## 3. 跟踪与证据

实现后更新实际实施回执、规模统计和相关源索引；保留本轮定稿所依据的静态审阅。新增相似或当前保留项继续积累在[设计讨论清单](CRED-REUSE-DESIGN-DISCUSSION.md)，不推导为永久不可复用。

[深审矩阵](CRED-REUSE-DEEP-REVIEW.md) · [五组设计理由](CRED-REUSE-UNIFIED-DESIGN.md) · [实施回执](CRED-REUSE-IMPLEMENTATION.json)
