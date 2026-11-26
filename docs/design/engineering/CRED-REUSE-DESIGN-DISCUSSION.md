# 暂缓复用项与集中设计讨论清单

> 文件版号：v1 · 状态：待积累后集中讨论，未实施替换 · 来源：用户要求把暂不复用的相似项积累成一批，再由用户提出设计；依据本轮[基础审阅](CRED-REUSE-FOUNDATION-REVIEW.json)、[界面审阅](CRED-REUSE-UI-REVIEW.json)、[运行审阅](CRED-REUSE-RUNTIME-REVIEW.json)及其中列出的源码证据。以下是代理审阅与设计候选，不代表用户已认可方案。

**暂保留 ≠ 永久不复用。** 有些函数当前不能直接替换，是因为输入约定、失败处理、所有权或业务职责不同；也可能通过重新设计公共层减少重复。本表把“当前行为必须保留什么”和“未来可怎样设计”分别记录。当前保留的函数不因此被认定为最终架构。

本轮按推荐的小接口方案完成[实施规格](CRED-REUSE-EXECUTION-SPEC.md)，已能执行的等价迁移不必重复提问。保留的讨论聚焦范围扩大与行为取舍：无限制资料容量政策、跨语言严格模型证据、广义关系引擎和更大范围的声明式布局；这些不能仅凭相似性分数决定。

后续[全量职责初审](CRED-REUSE-COMPLETE-REVIEW.md)已登记R01前基线的1111对候选和780个零命中函数，提出34个方向并归并为10组；其中66对及216个函数随后完成下述深审。按用户要求先核对、统一设计后再替换，现已实施R01–R08。下列10个讨论主题继续积累，不因某对被标retain就删除未来设计空间；也不将282个技术深审项全部转成用户决策题。先补证据，仅把真实产品取舍集中请用户讨论。

上述282条现已完成[静态分支深审](CRED-REUSE-DEEP-REVIEW.md)：87条可共享明确片段，172条保留领域分支，23条涉及设计选择。11个分片问题归并为[五组接口提案](CRED-REUSE-UNIFIED-DESIGN.md)：I/O完整读取、契约呈现、跨入口成功语义、任务/进程生命周期、稳定身份与引用。这里保留最初10主题作积累，不逐条问用户；后续集中以五组提案讨论。没有将静态结论等同于运行验收。

用户的思路是先全量粗筛，再由子代理核对相似项，最后设计可实施的替换；对暂时不能合并的部分，本表继续积累，不逐项打断用户。下列问题供后续一批集中讨论，此刻不要求用户回答。每项状态均为 `deferred-for-user-design`；状态表示设计待讨论，不是授权改变现有行为，也不阻止另立问题修复已证实的缺陷。

## 当前延期范围

R01–R08的可执行范围已完成，以下历史主题保留追溯。子进程环境块、秘密清理、匹配、轮转及模态选项已有实现，不再视为全部待办；仍需产品取舍的是：原无限制输入的容量政策、Node模型严格解析的跨路由兼容、通用关系引擎、代理子表object_name到稳定身份的迁移，以及更大范围的声明式布局。继续积累，不作永久不可复用结论。

## D01 文件读取上限与失败模型

- **具体函数／路径：** `Read`：[GatewayConfig](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)、[UserConfig](../../../src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp)；`ReadRaw`：[GrantWrite](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)。关联 FR05、S11。
- **当前不能直接合并：** Gateway 的读前大小检查与 UserConfig 的读后大小检查不同；GrantWrite 当前没有同样的读取上限。不存在、空文件、读取失败和原字节快照各有含义。统一函数若同时统一上限或错误，会改变行为。
- **可替代设计方向：** 公共层只返回有界原始字节与明确状态；按配置、审计、授权事件等资料类别规定上限和失败映射，解析与 CAS 留在领域层。可先迁移约定一致的消费者。
- **后续集中讨论问题：** 是否按资料类别设独立容量策略？超限时希望明确报错，还是由专门的大文件读取流程接管？哪些错误需要在界面上区分？
- **权限／行为影响：** 不存在不能冒充空文件，部分读取不能冒充成功；锁内原字节比较、失败不覆盖原资料及领域错误码须单独保留。扩大或收紧容量均按行为变化验收。
- **当前状态：** `deferred-for-user-design`。

## D02 秘密字符串的所有权与清理范围

- **具体函数／路径：** `SecretZero::~SecretZero`：[L0-Cli](../../../src/pipeline/L0-Pre/L0-Cli.cpp)、[BrokerHttpUseCase](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)；`KeyClear::~KeyClear`：[BrokerCli](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.cpp)；`KeyZero::~KeyZero`：[BrokerAuth](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)。关联 FR08、S22。
- **当前不能直接合并：** 相同清零语句不证明秘密副本、异常路径和销毁次序相同；有些工具还会清空字符串长度。借用引用的清零对象不能随意变成按值对象，否则会新增秘密副本。
- **可替代设计方向：** 第一层只抽取不可复制的借用清零作用域；若之后需要限制复制，再评估专门的秘密值类型，并明确与 JSON、HTTP、CLI 输出缓冲的边界。
- **后续集中讨论问题：** 先采用兼容现有字符串的最小清理封装，还是准备一轮限制秘密复制的类型改造？需要覆盖哪些秘密的完整生命周期？
- **权限／行为影响：** 不改变谁可以读取秘密，也不把一次清零宣称为所有副本已擦除。必须保留异常路径清理、原字符串生命周期、未被迁移副本的独立清理及不记录明文的约束。
- **当前状态：** `deferred-for-user-design`。

## D03 引用标签与候选选择的统一模型

- **具体函数／路径：** `folder_reference_label`：[SnapshotQuery](../../../src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp)；`Nick`、`BuildChoices`：[GatewayEditor](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)；`ResolveReferences`、`ChooseFileReference`：[WorkspaceFields](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)；`FormFields`：[WorkspaceModule](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)。关联 S42、UI-B01。
- **当前不能直接合并：** 有的标签带 ID，有的只显示昵称；`folder_reference_label`、`Nick`、`ResolveReferences`对秘密／隐藏名称的处理不一致。候选来源还包含不同的状态、身份和关系约束，统一显示不能顺便统一授权候选。
- **可替代设计方向：** 公共展示对象保存稳定身份、可读标签和说明；领域只提供经过筛选的候选。敏感名称回退为安全标签。候选生成、最终提交验证和显示控件分别承担职责。
- **后续集中讨论问题：** 默认显示“昵称＋短 ID”还是昵称为主、展开再看身份？秘密／隐藏名称应回退为稳定 ID 还是匿名说明？一个对象有多个物理来源时如何解释？
- **权限／行为影响：** 不把秘密／隐藏名称显示给用户作为设计选项。现有保护差异需要独立缺陷核验与修正，不能伪装成等价抽取。稳定保存值、多候选明确选择和提交时重新校验不得随显示设计改变。
- **当前状态：** `deferred-for-user-design`。

## D04 共享主表与领域筛选的职责分配

- **具体函数／路径：** `PopulateTable`：[FolderUi](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)；`PermissionWorkspaceAdapter`：[PermissionProjection](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)；`GitWorkspaceAdapter`：[GitProjection](../../../src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp)；`WorkspaceAdapter`：[公共接口](../../../src/pipeline/L2-Common/L2_3-WorkspaceAdapter.h)。关联 UI-03、S43。
- **当前不能直接合并：** 主表现在解释权限有效性与 Git 当前／历史、全局／仓库标记；功能含义不同，不能用一个通用“active”替代。现有 scope 索引与错误类型行为也需保留。
- **可替代设计方向：** 先把可见性谓词移至领域适配器，主表只传筛选状态并渲染。后续再决定筛选控件是否也由领域声明，避免只移动 if 而未整理长期职责。
- **后续集中讨论问题：** 四功能应维持统一的一排筛选控件，还是允许各自声明筛选项但共用布局？“历史”和“无效”应分开呈现还是保留现有入口？
- **权限／行为影响：** 筛选只影响可见行，不授予操作权限。兼容迁移须保留 scope=0 不筛、1 为全局、其他非零（包括 -1）为非全局，以及现有 `obj.value` 类型异常；若要改正这些约定，应另立行为变更。
- **当前状态：** `deferred-for-user-design`。

## D05 桌面脚本的公共进程 I/O

- **具体函数／路径：** `Invoke-DesktopAccount`、`Invoke-DesktopReferencePrepare`：[DesktopRuntime](../../../src/pipeline/L3_6-Isolation/L4_6_2-DesktopRuntime.ps1)。关联 RT01、S48。
- **当前不能直接合并：** 两者的输入继承／重定向规则不同；Account 的 Store 还涉及秘密缓冲清理。错误前缀、退出码与响应 JSON 的组合也不是普通“执行成功／失败”两态。
- **可替代设计方向：** 在现有脚本内抽取只管理进程、管道、JSON 响应和释放的私有函数；明确传入 stdin 策略，秘密写入与清理留在原调用方。以后新增进程调用按同一契约登记。
- **后续集中讨论问题：** 是否需要统一的等待超时、取消和进度模型？若需要，取消意味着停止观察还是终止自有辅助进程？不同操作可否采用不同策略？
- **权限／行为影响：** 不把凭证放进命令行或日志；Account 的 Metadata／Read 仍提供 EOF，ReferencePrepare 保持 stdin 继承。增加超时或终止策略属于新行为，不能默认为等价抽取。
- **当前状态：** `deferred-for-user-design`。

## D06 子进程环境的隔离方式

- **具体函数／路径：** `SaveEnv`、`RestoreEnv`、`RunGitLsRemote`：[Broker](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)；`StartWindow`：[WorkspaceHost](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)。关联 RT03、S49。
- **当前不能直接合并：** 当前暂改父进程环境再恢复的逻辑，与独立子进程环境块对并发、继承和失败恢复的可观察行为不同；一个通用 scope guard 不能消除该差异。
- **可替代设计方向：** 设计显式子进程环境块，基于快照做大小写不敏感的覆盖，保留未修改变量和 Windows 特殊驱动变量；仅子进程得到覆盖后的环境。
- **后续集中讨论问题：** 产品是否统一要求启动操作不得暂改父进程环境？哪些变量必须继承，哪些只在对应操作中出现？是否需要对并行启动提供明确隔离保证？
- **权限／行为影响：** 不改变运行账号、令牌或目录。秘密环境副本须清理；空值与不存在、Unicode、特殊 `=X:` 变量及失败恢复需独立定义和验证。这项目前属于行为改进，不是已证明的等价替换。
- **当前状态：** `deferred-for-user-design`。

## D07 C++ 与 Node 的模型证据契约

- **具体函数／路径：** `valid_model_id`：[ModelPolicy](../../../src/pipeline/L1-Core/L1-ModelPolicy.h)；`validModelId`：[GatewayModelPolicy](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayModelPolicy.mjs)；`inspect_http_model`：[HttpAccessPolicy](../../../src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp)；`parseModel`：[GatewayRequest](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs)；`resolveReferenceRoute`：[GatewayReferences](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayReferences.mjs)。关联 S28。
- **当前不能直接合并：** 词法规则可以对齐，但 C++ SAX 拒绝重复键并区分 Missing／Opaque／Invalid；Node JSON.parse 与空串／null 结果不同。模型目录引用还包含关系核验，不能当成字符串解析替换。
- **可替代设计方向：** 先定义共同的模型证据状态和输入／输出测试向量，再各语言实现。跨语言复用重点放在协议和测试，不为解析每个请求引入跨进程调用。
- **后续集中讨论问题：** 两入口是否统一拒绝重复模型键、无法识别的载荷和缺模型请求？兼容旧客户端时，应明确限制哪些路由，而不是把未知模型等同无限制？
- **权限／行为影响：** 模型范围直接影响授权，不能因合并放宽未知模型、目录关联或最终发送前验证。统一拒绝规则可能影响旧请求，应独立记录兼容变化与错误码。
- **当前状态：** `deferred-for-user-design`。

## D08 滚动宿主与固定区域

- **具体函数／路径：** `ScrollFieldDialog`、`LayoutFieldDialog`：[FieldDialog](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)；`ScrollDetail`、`LayoutDetailChildren`：[FolderUi](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)；`ScrollChildren`、`SetScroll`：[UiModal](../../../src/pipeline/L2-Common/L2_3-UiModal.cpp)。关联 S40。
- **当前不能直接合并：** 字段编辑器有固定底栏与缓存测量，详情有分组和操作按钮，普通 modal 移动整组子窗口；视口来源与坐标规则不同。只抽取三行 clamp 收益很小，合并完整布局又可能引入残影或焦点问题。
- **可替代设计方向：** 在既有 ChildLayout 上明确“滚动内容区域＋固定区域”的宿主模型；内容尺寸由页面计算，宿主统一处理滚动输入、位置和可见区域刷新，不接管业务字段布局。
- **后续集中讨论问题：** 二级窗口是否统一固定操作栏，仅内容滚动？折叠分组、切换步骤和重新打开时，滚动位置与焦点如何保留？
- **权限／行为影响：** 不改变保存／取消含义；需要验证键盘焦点可见、展开后字段可达、底栏固定与连续反向滚动。UI 自动检查通过不等于用户实际设备的残影问题已经解决。
- **当前状态：** `deferred-for-user-design`。

## D09 字段读取的“缺失／空值／错误类型”契约

- **具体函数／路径：** `json_string`：[FolderModel](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)；`ReadString`：[Grants](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)、[Broker](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)；`Text`：[AuditView](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)。关联 S01。
- **当前不能直接合并：** 普通 getter 返回空串；授权解析允许或拒绝空串的规则不同；Broker 可选字段缺失时保留已有输出；审计展示还包含清洗。一个宽松 getter 会隐藏协议输入错误。
- **可替代设计方向：** 分开普通查询、严格协议解析与脱敏展示。严格解析器可以返回明确的缺失／错误类型状态，由调用方映射既有错误；避免让大量布尔参数控制一个万能读取器。
- **后续集中讨论问题：** 希望缺失、空字符串和错误类型在哪些界面／API层面区分？可选输入缺失是“保留原值”还是“清空”，是否按操作类型明确声明？
- **权限／行为影响：** 授权与签名输入不能从严格校验退化为静默空串；审计输出仍须脱敏。新错误区分若改变外部响应，需要另行兼容验收。
- **当前状态：** `deferred-for-user-design`。

## D10 诊断日志、审计事件与轮转策略

- **具体函数／路径：** `RotateIfNeeded`：[FolderAudit](../../../src/pipeline/L2-Common/L2_1-FolderAudit.cpp)；`RotatePath`、`MaybeRotateLocked`、`SanitizeText`：[Log](../../../src/pipeline/L2-Common/L2_2-Log.cpp)；`Clean`：[AuditView](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)。关联 FR07、S24。
- **当前不能直接合并：** 单备份文件移动步骤相似，但锁、打开的流、错误传播和数据用途不同。审计展示会整体遮蔽某些文本，诊断日志则替换控制字符并按另一上限截断，两者不能互换。
- **可替代设计方向：** 先复用不拥有流的最小轮转原语；长期分别定义诊断保留与审计保留策略，共用安全文本工具的明确子能力，不混用日志 schema。
- **后续集中讨论问题：** 是否需要按日志用途分别设置保留数量／容量？审计写入失败如何向用户表达，哪些行为需要保留可追溯证据？
- **权限／行为影响：** 不能把普通日志写入成功当成审计成功；不得扩大秘密输出。轮转失败是否继续业务、是否保留原文件等变化须明确，不能在提取公共函数时顺便改变。
- **当前状态：** `deferred-for-user-design`。

## 积累与后续更新

新发现有实质设计空间的相似项继续加入本表，保留来源、具体函数与现行差异。后续集中讨论形成方向后，再补正式接口、逐调用点迁移、删除旧实现和验收矩阵；实施状态仍以当前 STATUS 和执行回执为准。本表不替代源码相似性统计，也不把尚未核对的候选推定为已确认重复。
