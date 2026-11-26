# 逐函数清单与复用审阅

> 文件版号：v1 · 日期：2026-11-25 · 状态：全源码语法索引已生成，本轮合并及选择修复已验证；人工语义审阅按明确范围记录 · 来源：当前`src/pipeline`、[功能规范对照](CRED-FUNCTION-REUSE-MAP.md)、语法树与实际调用代码。当前测试及交付状态以[STATUS](../../log/STATUS.md)为准。

## 1. 查看完整清单

[完整Markdown索引](../../../Index_1-All.md)、[可搜索文档](../../guide/function-index.html)及[机器可读清单](../../guide/function-index.json)由同一语法数据生成。当前240文件共2203条：1286个命名定义、615个声明、292个C++／JavaScript匿名函数、9个PowerShell匿名脚本块，以及1个嵌入C#原生接口声明。Markdown和JSON保留全部记录，没有HTML每页300条的显示限制。

JSON与HTML中每条包含名称／类型、源文件与起止行、签名、功能组及其规范、调用文本和可能的下游函数／调用者、函数体摘要、审阅标记；Markdown按文件列出完整函数签名。解析220个C++／JS／PowerShell文件，另外20个资源文件没有可按这些语言解析的函数。C#源码来自PowerShell的`Add-Type`常量，这段也解析，不执行脚本或动态编译。

原有INDEX不是这份清单：INDEX负责文件导航，41功能组负责业务功能到规范的映射，本页和索引负责逐函数核对。三者相互链接，不把其中一种覆盖率当作另一种。

[职责相似性清单](CRED-FUNCTION-SIMILARITY.md)与[交互对照](../../guide/function-similarity.html)进一步按语义展开50组、431个不同函数／匿名块、450个成员条目，另列32对结构检索候选。全部1587个定义／匿名块中，1156个尚未进入人工职责组，完整保留在JSON并可搜索；这不表示1156个都不相似。11组相同函数体只是另一种较窄的统计，不能用作全部相似功能数量。每组记具体位置、角色、规范、共同职责、必要差异、复用出口和验收关注。

[全量粗筛](CRED-REUSE-CANDIDATES.md)取消top3截断：当前1587个定义／匿名块共1,258,491次比较，登记1196对候选，806个函数未命中。最初1544函数／1118候选的核对保存在冻结基线，其中专项核对60对；后续全量初审另有下述完整基线，不把旧结论自动标给变化后的新候选。首批5项实施及原9项设计见[替换方案](CRED-REUSE-REPLACEMENT-PLAN.md)，统一阶段R01–R08已完成；容量政策、广义关系和模型解析统一等延期事项仍集中记录。待保留差异集中在[用户设计讨论清单](CRED-REUSE-DESIGN-DISCUSSION.md)，不将当前保留判断写成永久不可复用。

### 覆盖与限制

[全量初审](CRED-REUSE-COMPLETE-REVIEW.md)完整核对R01前基线的1111对候选和780个规则未命中函数，逐项保留理由与对照对象；不再仅审前60对。当时66对及216个函数需要深入核对，后续34个方向归并为10组。该基线冻结保存，当前源码须通过已验证实施记录与它衔接，完整记录不等于完整行为证明。

当前后续进度见[282条静态深审](CRED-REUSE-DEEP-REVIEW.md)和[实施规格](CRED-REUSE-EXECUTION-SPEC.md)：68个分支矩阵将其中87条定位为可共享片段、172条保留领域分支、23条定位为设计取舍；不是新的87个实施任务。R01–R08当时实施与定向验证已完成；当时产品221文件30,729物理行，排除空白与纯注释后27,191行，打包JSONL954行另列。后续分层审阅修复后的当前统计及验证见[集中修复07](../../guide/learning.md#集中修复07审阅问题修复与验证)，不重写R01前基线。

- C++使用Tree-sitter C++，包含类内实现、模板、重载、构造／析构、默认／删除定义、声明和lambda；保留源码中的条件编译分支，不枚举编译器隐式生成或宏展开之后的新符号。
- JavaScript使用Tree-sitter JavaScript，包含命名函数、函数表达式、箭头、生成器、类方法。PowerShell用系统原生Parser枚举定义／类方法／脚本块；`Add-Type`静态C#用对应语法树解析。不存在的动态生成代码不推断为已覆盖。
- 全量粗筛时修正PowerShell的UTF-16字符偏移与UTF-8字节偏移混用，以及嵌入C#正文起点；中文／emoji／BOM前缀有反例覆盖。此次修正索引定位，不改变产品脚本行为或函数数量。
- 已知解析适配只有Windows调用约定宏等宽置空和C++默认空初始化`{}`的52个已识别grammar节点；其余ERROR／missing节点会让生成失败，不默默跳过。源码本身不修改。文件与工具摘要在输出中，文本按LF归一化。
- 调用者／下游是按调用文本末段匹配的候选，不能证明重载、虚调用、闭包捕获或动态命令的最终目标。没有调用者候选不等于死代码。
- 每条默认标记“未逐项人工审阅”。已核对的具体修改与保留决定见下节；进入职责组也不表示每条已逐行审计。

## 2. 从规范确认后实施的改动

| 对象与原函数 | 规范／实际语义 | 实施与验证 |
|---|---|---|
| `FolderModel::row_string`、`NetworkView::GetString`、`FolderValidation::GetString`、`GatewayConfig/Editor/Dialog::Text`、`IsolationSetup::Text`、`WorkspaceModule::S`，共8处 | [JSONL契约](../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)：读取顶层字符串，不把对象、数字或缺失值转换成文字 | 统一为L2 `json_string`，原8份实现删除。与支持JSON Pointer／类型展示的`field_raw`保持不同接口。新增类型／缺失／非对象反例，目录和UI相关回归通过 |
| `GrantScopeDialog/PermissionDialog/PermissionHelp/PermissionForms::Join`，共4处 | [共享UI](../ui/CRED-JSONL-WORKSPACE-DESIGN.md)：相同UTF-8列表转宽字摘要；原行为保留空项的分隔符 | 合并为现有L2对话辅助头的`dialog::JoinValues`，原4份删除。不用于JSON序列化或授权判断。空列表／空元素测试及95项权限UI通过 |
| `WorkspaceModule::Defaults`与`L5-AppWindow`中转候选枚举 | [共享工作区](../ui/CRED-JSONL-WORKSPACE-DESIGN.md)与[桌面配置](CRED-AI-DESKTOP-PROVISIONING.md)：资料引用要明确，不能自动选择多对象之一 | 复用L3 `gateway_config_files`，无效目录无候选、墓碑排除、物理路径去重。开发空间只有唯一候选才自动填入，多个时留空让用户选择。已删除“遍历到第一份就break”的代码；加入实际二级表单多候选反例 |
| `GatewayController::Quote`与`WorkspaceController::Quote` | Windows进程argv参数引用规则相同，调用者的进程生命周期不同 | 合并为L2 `quote_process_argument`；保留独立宿主的链接边界及Git的cmd命令转义。空值、空格、尾斜杠、内嵌引号及中文路径由Windows解析器回读验证；不启动真实进程 |

这些是本轮实际代码修改，不是仅在清单标记“建议复用”。`gateway_route_choices`为上一轮已下沉的业务筛选，本轮保持；保存／授权／账号／ACL／HTTP契约不扩大。

本轮进一步实施FR01–FR04、UI-01：严格布尔读取和state复用、两权限窗UTC格式、路径属性查询、两表单字段初始化。删除7个局部辅助实现，新增4个具名共享实现，函数净少3个；物理行增加12，不作减行成果。实际验证与源码摘要见[实施回执](CRED-REUSE-IMPLEMENTATION.json)。

R01删除Broker的RequestId及BrokerAuth的RequestString，迁移现有json_string；AppContext日志路径委托DefaultLogPath；find_current_row复用find_unique_row并保留field_raw谓词。两个具名函数减少、一个lambda增加，定义／匿名块净少1；物理行净少13，非空非纯注释行净少12。Debug构建及基础／Broker／认证／HTTP四项回归通过，错误类型请求ID、空ID、墓碑歧义与原容器借用指针语义保留。

R02新增field_or_child_matches，将秘密／隐藏／只读判定、引用Restricted、编辑器删除保护和链接判断中的六处相同表达式集中；PermissionProjection的hidden-only规则及派生只读前置分支保持。增加1个定义和1个声明，物理行净增7、非空非纯注释行净增5，这是减少规则副本而非减行。27行匹配真值表、基础/双语CTest及相关编辑器/引用/敏感复制/权限UI通过。

R03–R08继续完成有界读取及完整性拒绝、日志轮转、WIL所有权、后台票据、私有子进程环境、模态具名选项、领域可见性、安全引用标签、机器结果解码与局部绘图。每阶段证据见实施回执。新增状态类型、明确资源责任和测试接口会增加函数数；不把粗筛候选增加解释为重复实现必然增加，也不声称达到一万行目标。

## 3. 相同函数体候选的保留决定

语法树按函数体token摘要找出相同实现候选；阈值12个token，只排除注释，不重命名参数。变量名不同或近似逻辑不会自动归为相同，因此不是全部重复代码证明。R08后有11组候选。以下保留历史对照编号，已替换项明确标出；当前精确成员以机器索引为准，不把历史表当作当前11组的逐项编号。

| 组 | 相同函数体候选 | 决定及理由 |
|---|---|---|
| 1（已替换） | L0 CLI `SecretZero`与Broker CLI `KeyClear`析构 | R04共用ScopedSecretWipe；同一借用字符串当前size清零，其它秘密副本仍由各领域处理 |
| 2–4 | L1 `Result`的`operator*`、`operator->`、`value` | 保留const／可变／引用重载及正常接口委托，返回类型和调用约定有意义 |
| 5 | `EditCommands`两处历史记录匹配lambda | 保留当前操作内的局部谓词，服务不同检查阶段；不为一行表达式新增全局接口 |
| 6 | `FolderModel`与`FolderProjection`检查字符的lambda | 保留在各自校验上下文；是微小公共表达式，不表示外层字段规则相同 |
| 7（已替换） | `FolderProjection`只读／隐藏字段匹配lambda | R02已委托field_or_child_matches；各自列表及只读前置条件保留，原重复表达式移除 |
| 8 | `FieldDialog`与`WorkspaceFields`引用候选去重lambda | 保留局部集合类型与生命周期；当前不单独抽象一个泛型去重框架 |
| 9 | `WorkspaceContract::Require`与`WorkspaceHost::Require` | 相同异常检查包装处于不同信任／编译边界；不让独立账号宿主依赖UI契约解析器 |
| 10 | `Grants`单文件与目录聚合的排序lambda | 保留同一稳定排序表达式，不改变事件链校验／尾CAS差异 |
| 11 | 权限工具`Selection`与`Selected`下拉索引包装 | 保留一行Win32边界包装，接口上下文不同；不是新建共享业务层的理由 |
| 12 | `ServiceApi`两处HTTP方法大写lambda | 配置读取与请求匹配的两阶段局部转换，保留；共同白名单策略仍在同一模块 |
| 13（已替换） | Broker认证与HTTP用例清零析构 | R04共用ScopedSecretWipe；HTTP用例只依赖窄清理接口，不依赖整套Platform |
| 14 | `WorkspaceModule`两处账号集合筛选lambda | 一处列候选、一处默认选择，外层行为不同；保留微小谓词，默认多对象猜选问题已另修复 |
| 15 | `FolderProjection`与`SnapshotQuery`按ID比较的lambda | R01已复用同一个唯一扫描器；局部ID谓词返回原领域匹配，保留空ID及field_raw语义，不为一行表达式另增公共层 |

相同函数体不等于必须合并；不同函数体也不等于不能复用。针对后者，仍需按[功能对照中的D01–D09](CRED-FUNCTION-REUSE-MAP.md#3-按功能规范核对后的复用决策)继续做语义审阅。

## 4. 仍需处理的解耦工作

| 工作 | 当前结论／下一出口 |
|---|---|
| 公共FolderView仍在Credentials | 领域命令／投影已通过WorkspaceAdapter注入，主表不再直接调用三领域投影和编辑器；视图目录归属和部分展示条件仍可继续整理。SSH文件读取保持其现有安全模块，不为消除include重写 |
| L5 `WorkspaceSeed`配置派生 | 已分别拆到权限／Git／中转领域模块，共用缺失文件初始化writer；L5仅读取模板与编排。保留旧多路由生成语义，没有套用新手的严格单路由候选 |
| 开发空间专有表单／字段默认值 | 本轮只修多中转猜选并复用查询；账号／窗口双状态仍应保留领域流程，未重做整页 |
| C++普通路由与Node `model_service_id`引用路由不对等 | 先统一协议要求和反例，再改变两个消费者；本轮不放宽保存校验 |
| 全量逐函数人工审阅 | 清单现已具备逐项位置、规范和调用候选，但不能把批量生成当作全部审阅完成 |

## 5. 更新方法

仓根`Index_1-All.md`由同一生成器完整输出，不是手抄清单；新增函数、声明和匿名回调会同时改变Markdown、HTML、JSON，检查器逐条核对三者。根项现为15项，新增这个用户指定的文档后仍满足少于16项的约束。

工具依赖安装到仓内忽略的build目录，不修改全局Python或产品依赖：

```powershell
python -m pip install --target build/function-inventory-deps -r scripts/dev/function-inventory-requirements.txt
python scripts/dev/generate-function-inventory.py
python scripts/dev/generate-function-inventory.py --check
python tests/integration/function_inventory_tests.py
node tests/integration/function_inventory_view_tests.mjs
python scripts/dev/generate-function-similarity.py
python scripts/dev/generate-function-similarity.py --check
python tests/integration/function_similarity_tests.py
node tests/integration/function_similarity_view_tests.mjs
```

`--check`重新解析并比较，只读且发现源码／提取器漂移就失败。CMake中的`function_inventory_view_tests`不依赖Python，核对所有源文件／提取器摘要、完整文件覆盖及离线搜索过滤，因此在现有文件中新增函数也不能沿用旧索引通过。重新生成与Python语法反例需要上述解析依赖，缺失应明确报错，不使用正则降级后声称覆盖。更新本页／功能规范之后仍运行指南生成及结构检查；不自动提交或发布。

职责生成器消费上述语法索引，结构检索的正则token化只负责候选排序，不替代函数解析。新增函数先更新全索引，再搜索现有职责组、核对调用者及规范，明确复用或保留理由；修改公共实现须重新检查全部消费者。删除／改名导致职责规则失效会直接报错。CTest的职责检查验证源码／规则／索引指纹、分组与未分组互补、离线搜索和具体成员；重新生成报告不会自动产生人工审阅结论。
