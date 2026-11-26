# 本地中转与 Git 配置 JSONL

契约查阅、四功能必填输入、HTTP／CLI 调用及新增能力步骤见[统一参考](CRED-JSONL-CONTRACT-REFERENCE.md)。本文负责配置字段、页面操作与运行控制，不将保存配置等同于执行。
> 更新：2026-11-26 · 当前配置、界面与运行控制说明。实际验证以 [STATUS](../log/STATUS.md) 为准；授权目录格式见[设备授权规范](CRED-JSONL-PERMISSIONS-DIRECTORY-1.md)。保存配置、启动进程和修改 Git 是不同操作。

## 使用路径

当前 Debug／Release 都先显示首页；未完成引导时首次点击核心功能进入唯一向导。个人容器配套 `creds` 与 `RunWorkspaces`，授权／代理／Git 位于选定工作区，模板只用于创建副本；不因 Debug 启动就自动绑定源码示例或在 examples 中初始化个人工作区。`--workspace DIR` 可显式指定工作区，`--folder DIR` 指定凭证来源。路径归属以[配置来源](../design/engineering/CRED-CONFIGURATION-OWNERSHIP.md)、[当前状态](../log/STATUS.md)及实际启动参数为准，不能从安装目录推断可写个人目录。

程序复用同一加载器和修订写入器：设备登记生成空授权分区，已有grants事件按原execution_node_id分文件；code-host服务及凭证生成Git引用草稿；AI binding、placement和API凭证生成强制授权的代理草稿。仅创建缺失文件，重启不覆盖用户修改，也不自动重签授权、应用Git或启动代理。新生成引用尽可能相对所属JSONL保存，跨盘无法相对表示时保留明确绝对路径。生成目录仍被Git忽略，包含随机占位令牌，不能直接提交为源码样例；已有记录不会自动迁移。

使用演示来源时，按其中的设备、绑定、placement和凭证生成对应的授权空分区、Git草稿与中转草稿；数量取决于实际来源，不是固定设备数或固定一份中转。Git仓库、服务API与授权仍须按用途确认，没有自动签发或执行。基础模板中的空 `proxy.jsonl`／`helpers.jsonl` 可用于手动新增；演示复制与个人空白初始化不是同一结果。

Git设备视图批新增按设备初始化的用户全局草稿：每个设备的缺失helpers-device-*.jsonl从打包的git_templates.jsonl读取GitHub和Gitea示例。GitHub默认URL为https://github.com，Gitea自建URL和两者凭证引用留空；模板可以编辑、删除或增加服务，渲染器不固定服务名单。已有设备文件不覆盖，删除过的示例不会每次启动重新添加。原先生成而没有device_id的仓库草稿仍留在未归属分组，不根据凭证位置或当前电脑猜测归属。

两功能共用主页面、文件导航、表格、只读详情和记录编辑器。个人空白模板不预填真实凭证或机器；用户选择演示后创建的是虚构数据的独立可编辑副本。

| 功能 | 工作区根目录内的实际目录 | 文件与记录 | 保存后的消费方 |
|---|---|---|---|
| 凭证代理 | credential_proxy | proxy.jsonl 或 proxy-*.jsonl；每文件一个稳定 id | 选中记录后打开工具；运行时和 Node 直接读取该文件最新有效修订 |
| Git 助手 | git_assistant | helpers.jsonl 或 helpers-*.jsonl；同文件可有多个 id | 选中记录后打开工具；预览、应用、移除按该文件/id 读取 |

中转页新增配置时，标准契约下进入昵称、模型／凭证／使用环境、确认保存三步；候选来自当前凭证目录中有效的服务、凭证、身份、设备与绑定。已有路由为可匹配的单条强制授权路由时沿用引导；多路由、自定义字段／契约或不能匹配的旧配置使用通用记录编辑器，保留已有数据。Git 继续使用共享记录编辑器。编辑、删除与恢复均追加修订；`folder-contract.jsonl` 定义集合、默认值和展示／脱敏规则，不是业务记录。

保存追加配置修订；开机启动选项还会同步当前配置的用户登录启动入口，失败会提示，且不回滚已保存的JSONL。主表开关或工具启停选中实例；首页开关没有选中实例时，仅在配置唯一且有效时直接启动，多配置进入列表选择，不猜选。首页标题用于导航。保存运行中实例后提示手动重启；删除配置不会停止已经运行的进程，停止仍核对原实例身份。Git 的预览不写 Git；应用／移除沿用确认与修订复核。删除 Git 配置不会卸载已应用 helper，应先执行移除。外部修改或删除后须重新审阅。

中转启动、状态和停止共用 `src/pipeline/L3_3-Proxy/L4_3_3-GatewayProcess.ps1`。GUI 通过 GatewayController 调用，脚本 CLI 通过 `scripts/setup/run-gateway.ps1` 调用；监听端口由配置 `listen` 决定。每份配置独立保存本机运行记录／日志，不依赖固定计划任务名或共用 PID 文件。已有部署使用自己的端口，历史4010不作为默认值；新配置也须检查端口冲突。读取受限凭证须使用有权的管理账号。配置改端口后先明确停止再启动；运行中状态与停止针对原实例，即使原配置已损坏或删除。

以下是虚构执行示例。先完成配置并确认权限与端口，`start`／`stop` 会实际操作进程：

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/setup/run-gateway.ps1 -Action status -Config D:/demo/credential_proxy/proxy-test.jsonl
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/setup/run-gateway.ps1 -Action start -Config D:/demo/credential_proxy/proxy-test.jsonl
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/setup/run-gateway.ps1 -Action stop -Config D:/demo/credential_proxy/proxy-test.jsonl
```

本机内部记录默认在 `%LOCALAPPDATA%/CredLedger/proxy/<config-path-sha256>/`，可通过脚本RuntimeRoot参数改到专用合成目录。它不是业务配置的另一来源，不保存真实密钥。详细稳定设计见[统一设计入口](../design/CRED-CONFIRMED-DESIGN.md)。

状态包含 `code/port/running/managed/automatic/last_result`；`managed=true` 且停止只表示该配置可管理，不代表占有其他监听者。运行身份核对配置路径、Node路径、PID、创建时间与命令行，不凭端口杀进程。CLI 的 start／startup 未达到目标状态时退出2；status／stop 仍应检查 JSON 中的 code 和布尔值，不能只看脚本退出码。

### 代理的端口、开机启动与独立托盘

每份代理 JSONL 管一份实例。表格显示监听地址、开机启动、随主管理器退出及实际状态；选中行后通过共享二级编辑窗口修改，运行胶囊控制该行的实例。机器字段仍只有 listen，不额外保存一份可能冲突的 port。folder-contract.jsonl 的 ui.editor_formats.listen=loopback_port 使编辑窗口只要求填写端口数字，例如 4011，保存成 127.0.0.1:4011；已有显式展示契约继续优先，不重写用户文件。

| JSONL 字段 | 默认值 | 含义 |
|---|---|---|
| listen | 127.0.0.1:4011（新建示例） | 可修改的回环地址；现有实例不改端口 |
| auto_start | false | 开机后自动启动；当前 Windows 实现为当前用户登录后启动 |
| stop_on_app_exit | true | 关闭主管理器时停止该受管代理；false 则保留钥匙托盘与代理 |

两项策略必须是真正的 JSON 布尔值。它们不是凭证或授权字段；关联凭证夹、授权目录和路由仍由同一行 folder/grants/routes 确定。启动时按现有模块加载，不自动签发权限。正在运行时改端口或路由不重启，需明确关掉胶囊再开启。

绿色盾牌属于管理器，绿边白钥匙属于代理。退出管理器按每个实例的 stop_on_app_exit 决定是否停止；启动尚未结束时也会等待并停止自己刚启动的实例。设为 false 的代理继续运行，钥匙可重开代理页或停止并退出。关闭二级编辑窗口、切换页面不会停止代理。两托盘共用宿主与运行状态模块，独立的是生命周期，不要求重复的进程控制实现。

开机入口使用当前用户 Startup 中按配置路径摘要命名的快捷方式，运行 CredLedger.exe --proxy-config CONFIG --proxy-only --startup。它只显示代理托盘，不打开主管理器；每次仍检查 JSONL 的 auto_start，已关闭、损坏或删除的配置不会被旧入口重新启动。关闭 auto_start 后保存会移除匹配的入口。手改 JSONL 后，可明确调用同一 CLI 适配模块同步入口：

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/setup/run-gateway.ps1 -Action startup -Config D:/demo/credential_proxy/proxy-test.jsonl -HostPath D:/demo/cred-ledger/build/vs/bin/Debug/CredLedger.exe
```

使用已构建分发包或先构建项目，再由有权读取凭证的账号完成配置；源码示例没有真实密钥。程序位置改变后重新同步入口，旧目录的路径不会自动追踪；若旧入口仍指向已移动的二进制，需先人工清除该旧入口，再同步，不覆盖归属不匹配的快捷方式。开机启动需要登录到配置所属用户；当前没有实现登录前系统服务或 Linux 后端。未来 Linux 复用 auto_start/stop_on_app_exit 和实例生命周期接口，另接用户会话启动适配，不在跨平台业务字段中保存 Windows 任务名。

接入顺序：取得程序 → 按契约准备凭证目录与中转配置 → 管理者填写受保护凭证 → 确认授权目录及 grants → 设置空闲端口与两项策略 → 开启该行开关 → 核对实际状态与钥匙托盘。日常常驻可设 `auto_start=true, stop_on_app_exit=false`。停止并退出保留开机选项；取消下次登录启动需关闭 auto_start 并保存。完整允许／拒绝／撤销与隔离需相应验收，不以监听成功代替。

### 共享主表与契约来源

四个功能使用同一主表、当前行详情和记录编辑器，公共列序为自定义昵称、功能说明、前置依赖、后续关联、类型、必要专有列、状态、唯一标识 ID、备注。昵称使用可编辑name，标识显示原id，引用始终保存机器ID；权限昵称沿已有补充展示资料单独保存，不改授权事件。列由 `folder-contract.jsonl` 的 `ui.columns` 经共享 `derive_table_fields` 推导，功能元数据不再另行覆盖主列。

已有本地目录未声明 `ui.columns` 时，`WorkspaceFolderViewContract` 在读取时补充产品默认契约的展示分组和字段标签，已有局部声明仍优先；已显式声明列的本地契约保持自己的布局。真实默认业务值、秘密／只读／隐藏约束和运行字段保留，不重写本地配置或已生成工作区，不建立迁移镜像。源码默认配置的更新不意味着既有业务记录被修改。

### 代理页布局

代理页左侧按routes[].node显示设备ID.jsonl分组，同时保留来源设备实体中的有效空设备；缺失node的配置列入unscoped.jsonl。右侧按名称、功能说明、前置依赖、后续关联、路由模式、监听地址、运行状态、备注展示，窄窗口可水平滚动，详情在右侧或下方。路由模式只汇总当前设备分支中实际routes[].mode，如direct/proxy；不新增backend字段或虚构运行类型，也无需为此建立类型分组模板。使用身份、所用凭证、执行设备和路由binding对应应用实例仍按真实ID引用查看；这些是配置关系，不代表已授权或已配置外部客户端。

设备、使用身份和所用凭证是代理的前置条件；后续应用实例来自路由实际binding_id，不把凭证称为代理输出。详情按基本、依赖与使用方、监听与来源、实际运行状态、备注和折叠机器字段共用分组。未被本程序查询的运行状态为未查询，不表示已停止；这里只呈现本机运行时持有的状态，不是远端设备进程探测。

设备ID.jsonl 是视图标签，磁盘实际文件仍为 proxy.jsonl 或 proxy-*.jsonl。多设备路由的同一配置可出现在多个分组，启停仍作用于同一实例。每文件只保存一个中转 id；选中行的编辑、历史、原文、删除与恢复使用原文件。分组展示字段不落盘，保存、浏览和切换页面不自动启动中转；周期刷新读取无变化时保留控件。代理视图以当前配置为主，不把 Git 的全量物理历史显示规则套用到这里。

### Git 助手设备布局

左侧按记录的device_id显示设备ID.jsonl分组，同时保留凭证来源中已登记的有效空设备；没有device_id的记录显示在unscoped.jsonl。这里也是分组视图，物理文件仍为helpers*.jsonl；选中行保留实际file/id，新增和编辑复用共享记录窗口，历史与删除恢复使用原文件，不把展示字段写回配置。

右表按名称、功能说明、前置依赖、后续关联、类型、仓库路径、服务地址、配置状态、备注展示；全局与单仓库记录可在同一设备中共存，范围下拉筛选全部/用户全局/单仓库。类型由原布尔global只读显示为用户全局／单仓库，不另存type。`ui.type_view.selector=global`按true/false选择全局／仓库详情组，保留已有repo等其他组资料；不因切换范围自动清空仓库路径。实际记录继续保存JSON布尔值，不改成字符串。

未勾选显示历史时显示当前有效条目，勾选时显示全部物理条目，包括旧修订和墓碑；历史条目只读，不用于应用配置。用户全局指当前登录用户的Git配置作用域，不是所有设备或所有Windows用户；不同服务仍按URL匹配。

主表预览、应用和移除复用原二级工具与确认流程；浏览和保存JSONL不会修改Git配置。带device_id的配置只允许在匹配本机身份的设备执行，没有远端Git执行功能。缺少归属的原配置沿用本地执行含义。空草稿可以保存，但缺失凭证来源/引用或单仓库路径时不能应用；完整有效性仍由原执行流程核对。撤销复用原元数据历史，只撤销名称、备注、标签、分类，不撤销凭证引用、URL、作用范围、仓库路径或已应用的Git设置。

CMake 只在目标缺失时放置空白初始文件，重新配置或构建不覆盖保存的数据。源码 assets 中只保留空白模板和 UI 契约，不应写入真实配置。两份字段/动作元数据已移到 assets 根目录并作为 RC 资源打包，不再在业务目录展示 definition.jsonl。

类型分组只安排展示，未知／缺失类型回退原分组，草稿和自定义字段保留；required/secret/readonly/auth 仍是原契约边界。grant 事件只读，签发／续期／撤销走授权工具。早期布局与滚动记录见[回执§46](../log/OPT-04-EXECUTION-RECEIPT.md#46-类型驱动详情与滚动重绘)、[§47](../log/OPT-04-EXECUTION-RECEIPT.md#47-四核心功能共享类型主表与契约分组)；后续滚动修复和验证已在 STATUS 更新，不能把旧阶段“未完成”当作当前结论，也不把自动绘图检查扩大为所有设备的实际体验通过。

## 当前记录格式

使用 UTF-8 JSONL；每个对象占一个物理行，数组/对象保持原 JSON 类型。每个 id 的首条记录为 v:3、rev:1、op:create，后续 rev 连续递增。updated_ts 为非空时间字符串；GUI 自动生成 UTC 时间。合法操作为 create → update/delete，delete 后只能 restore。当前 delete 或 state:deleted 不可执行；不能跳修订或换 id 代替编辑。Node 与 C++ 均拒绝坏历史，不回退到旧 JSON。

共享写入器管理 v、rev、op、updated_ts、state，以及既有 created/created_ts/origin/entity 元数据；不要将这些字段作为业务参数手动维护。GUI 沿用锁与修订 CAS；未知可选字段保留，已有对象/数组按原类型编辑。routes 整体包含 placeholder，因此表格、搜索、详情按秘密处理，未更改的掩码保存时保留原数组。标准单路由引导从所选资料生成引用；复杂配置回到通用编辑器时才编辑完整合法数组，不能把掩码当真实值覆盖。

| 配置 | 当前业务字段 |
|---|---|
| Proxy | name、listen、folder、cred、audit、grants、routes、auto_start、stop_on_app_exit；已有 authority_id / authority_epoch 等可选项保留 |
| Git | name、repo、folder、key、url、global、可选 device_id；global 是布尔值 |

Proxy listen 必须是127.0.0.1的有效端口。folder必填；folder、cred、audit、grants的相对路径统一按所属JSONL的父目录解析，不按当前工作目录。cred留空表示使用GUI旁或分发包根目录的cred.exe；源码脚本入口可用-CredPath明确指定。grants为空时仍使用凭证目录下permissions。routes沿用原数组结构与授权规则，不改变身份、placement、模型、审计或HTTP协议。完整绝对路径仍可用于明确的外部目录；`C:relative`、`\\relative`等依赖当前盘符的部分根路径不接受。解析只作用于执行快照，不把解析后的绝对路径写回JSONL。

Node 直接启动且 `cred` 为空时，先取 `--cred-executable`，再尝试分发包的 cred.exe，最后取 Node 可执行文件旁的 cred；源码环境应显式指定。`grants` 最好明确指向权限页使用的同一权威目录，不能依赖不同入口的默认路径恰好相同。

普通路由使用 `prefix/service_id/credential_id/placeholder`；`enforce_auth=true` 时还要有 `subject_id/binding_id/run_id/node`，每请求核对实际授权。`allowed_models` 仅收窄范围，不创建授权。Node 保留 `enforce_auth=false` 兼容路径，不能把它用于需要完整授权的隔离接入。`mode=proxy` 连接持钥桥接服务，`upstream` 和 `upstream_placeholder` 不是厂商直连配置；`proxy` 字段则是传输用 SOCKS5(h) 地址，两者含义不同。

Node 的 `model_service_id` 引用路由要求 direct、强制授权且不同时保存 service_id/credential_id；C++ 保存器目前仍要求这两个直接引用。标准编辑器的模型目录选择只是生成直接路由与模型限制，不是动态引用链已完全接通。响应大小、模型严格解析和私网策略等入口差异见[程序接入](CRED-AI-INTEGRATION.md#2-http请求与结果)。

Git记录使用非空id，repo/folder/key/url保留字符串类型，global保留布尔类型，device_id存在时为字符串。repo和folder同样相对所属JSONL解析；保存允许未完整草稿，执行仍要求有效凭证来源和仓库。已安装到Git配置的helper命令必须使用明确绝对路径，因为Git可能从任意目录调用它；迁移设备后需在新设备重新预览和应用，不能复制旧设备的Git配置。url可空；若需在凭证移除后仍可卸载helper，保存明确HTTP(S) url。

以下仅为虚构格式示例，路径必须由维护者替换；不随程序自动生成：

```jsonl
{"v":3,"id":"proxy-demo","rev":1,"op":"create","updated_ts":"2026-11-20T00:00:00Z","name":"Demo","listen":"127.0.0.1:4011","folder":"D:/synthetic/credentials","cred":"D:/synthetic/bin/cred.exe","audit":"","grants":"D:/synthetic/permissions","auto_start":false,"stop_on_app_exit":true,"routes":[{"prefix":"/cred/demo","service_id":"demo-service","credential_id":"demo-key","placeholder":"synthetic-placeholder","mode":"direct","enforce_auth":true,"subject_id":"demo-ai","binding_id":"demo-binding","run_id":"demo-run","node":"demo-device","allowed_models":["demo-model"]}]}
```

```jsonl
{"v":3,"id":"git-demo","rev":1,"op":"create","updated_ts":"2026-11-20T00:00:00Z","name":"Demo","repo":"D:/synthetic/repo","folder":"D:/synthetic/credentials","key":"demo-key","url":"https://example.invalid","global":false}
```

Node 启动明确选定文件：

```powershell
node src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs --config D:/synthetic/proxy.jsonl
```

示例只展示配置结构；引用的身份、绑定、placement、服务和 grant 必须在测试数据中准备，真实部署应生成新的随机虚拟密钥。配置可解析或端口监听成功不表示示例请求已经获准。

## 仓外配置维护与旧数据适配

各功能目录的folder-contract.jsonl只声明该目录的集合、字段和显示规则。凭证夹契约不保存代理参数；credential_proxy目录的契约可以声明代理记录的默认值，但实际监听端口、开机自启、退出策略来自该目录中选定的proxy-*.jsonl。新配置默认127.0.0.1:4011、auto_start:false、stop_on_app_exit:true。现有记录不会被模板覆盖；旧目录的模板也不会在每次构建时自动改写。

代理页主表胶囊控制当前选中记录对应的本地实例。确认启动后出现钥匙托盘，确认停止后移除；等待首次启动或启动失败时不显示运行图标。停止期间保留最后确认的运行图标，直到后端确认停止；多个代理实例中仍有一个运行时，钥匙图标保留。未知状态不等同于已停止，失败时应查看状态列与窗口标题中的原因，再重试。

### Windows 跨设备首次核对

1. 取得对应版本的 Release 便携包，或按开发手册从源码构建；构建需要 VS2022 C++／Windows SDK 和 CMake。中转需要 Node>=20，是否随包提供以产物清单为准；当前本机包有随包 Node，不应再假定总使用 PATH。公开下载与内部构建记录见[分发说明](CRED-WINDOWS-DISTRIBUTION.md)。
2. 使用本机演示来源初始化，或显式选择安全传输的凭证夹。相对引用的目录整体搬移且保持相对布局即可；旧的明确绝对路径、跨盘路径和设备授权身份仍需核对，不自动重写或授予权限。
3. 先保持开机自启关闭，核对所选 `listen`；4011只是新建示例。如端口被占用，先识别来源或选择另一空闲端口，不接管已有服务。完成一次启停、钥匙托盘与复制核对，再决定是否启用登录启动及后台常驻。
4. 需要真实AI调用时，再核对执行设备／AI应用身份、绑定凭证与授权记录，在明确授权的测试密钥下验证允许／拒绝／撤销。ACL隔离、真实客户端、开机登录触发和笔记本实测均需另行验收；安装器和Linux适配不阻塞Windows便携运行。

历史未带修订的代理 JSON 如需转换，只在已备份的离线副本操作：保留业务含义，将整个配置序列化为单条 v3 JSONL，补稳定 id、rev:1、op:create、updated_ts，并核对当前监听、路径与授权要求。不要把 routes 展开成多个代理身份，不把真实秘密复制到仓内。转换不升级旧 Native 后端，也不自动修复过期引用、签发授权或修改部署任务。当前运行端没有旧 JSON 自动兼容、镜像或双写。

原 Git 会话选项需要明确保存为 helpers.jsonl 记录；每条 helper 使用不同稳定 id，global 保留布尔类型。配置值与 Git 实际安装状态是两回事，导入或保存不自动应用。已有修订 JSONL 应完整保留历史并顺序追加，不能重新从 rev:1 覆写。仅改扩展名无法将旧 JSON 转成合法修订文件；没有旧 JSON 自动兼容、镜像或双写。
