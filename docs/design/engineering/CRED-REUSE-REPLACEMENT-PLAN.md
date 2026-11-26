# 复用核对与函数替换设计

> 文件版号：v2 · 状态：保留原始核对基线，实施状态逐项更新 · 来源：三份专项源码审阅、冻结候选基线与独立实施回执；不代表用户批准全部方案。

## 1. 三阶段结果与边界

1. **首次全量粗筛基线**：1544个定义／匿名块参加1,191,196次两两比较，列出1118对候选，涉及766个函数；778个未命中仍完整保留。没有top3截断。
2. **专项核对**：三位子代理分别核对基础、UI、运行／授权，覆盖旧清单的50个职责组，以及新粗筛中的60个具体候选对；具体对判定：只复用公共部分7对、保留现实现53对。
3. **替换设计与实施**：基线形成14项设计，其中可直接替换5项、只复用公共部分8项、证据／契约待明确1项。现已实施并验证5项，尚未验证完成9项；原始审阅JSON保持当时的未实施状态，当前状态以本页与实施回执为准。

**首次专项当时留下1058对未逐对核对。** 后续全量初审和深审见下文，历史计数不代表当前积压量。已核对职责组不等于其中所有组合两两等价；778个零命中函数也不能判定没有相似项。粗筛对数、职责组数和替换方案数不可相加。

当前源码重新粗筛：1587个定义／匿名块，1196对候选。行号和成员随实现变化，不能把旧核对结论自动覆盖新候选；历史证据保存在冻结基线，避免为了检查通过重写旧审阅。

[全量粗筛及零命中名单](CRED-REUSE-CANDIDATES.md) · [完整候选JSON](../../guide/reuse-candidates.json) · [逐函数总索引](../../../Index_1-All.md)

### 当前全量初审

[全量核对表](CRED-REUSE-COMPLETE-REVIEW.md)覆盖R01前基线的1111对候选与780个零命中函数；原1058待审是历史统计。初审留下282条深入核对项，已由下述深审接续；静态结论不能记为已证明运行时等价。

### 当前分支深审与统一设计

初审的282条未决项现已有68份[分支/生命周期矩阵](CRED-REUSE-DEEP-REVIEW.md)：87条能共享明确片段、172条保留领域分支、23条需设计取舍。静态边界核对完成不表示运行时等价已验证。11个分片问题归并为[五组接口提案](CRED-REUSE-UNIFIED-DESIGN.md)，实施进度由阶段回执单独记录。

### 当前实施规格

[五组接口实施规格](CRED-REUSE-EXECUTION-SPEC.md)已将10工作组排为8个阶段，列出明确消费者和等价/修正边界。旧9项未完方案并入该顺序，不再按原次序机械执行；阶段R编号与首批FR/UI方案分开计量，当前结果见实施回执。

## 2. 替换顺序

FR01/FR02/FR03/FR04与UI-01为已完成的首批小范围同义替换，状态见下文。后续已完成全量核对、深审与统一设计，按R01–R08推进，不再照原9项顺序直接执行。UI-02、FR06、FR07、RT01、RT02已与跨模块机会归并；FR05读上限、FR08秘密生命周期、UI-03展示规则按已记录差异矩阵执行。RT03环境块属于行为改进，不能混入无行为变化的复用提交。

暂保留的相似实现累积在[设计讨论清单](CRED-REUSE-DESIGN-DISCUSSION.md)，包含具体阻碍、设计方向和待集中讨论的问题；暂保留不等于永久不能复用。

实现时遵守：共享接口应有现有消费者；删除被替换副本；保留错误码、缺省、时序、锁、返回值和资源所有权；按影响选择合成测试。只有实际代码改动与验证完成后，方案才可改记已实施。

## 3. 专业替换方案

### FR01 严格JSON布尔值读取

**可直接替换 · 已实施并验证**。原始设计：[CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json)

**公共接口／落点**

bool json_true(const nlohmann::json& object, const std::string& key); 非对象、缺字段、null及非bool返回false，仅bool true返回true。

归属：src/pipeline/L2-Common/L2_1-FolderModel.h/.cpp，与现有json_string并列，不创建JSON工具框架。

| 替换对象／消费者（审阅时基线） | 基线行 |
|---|---:|
| [cred::ui::&lt;anonymous-namespace&gt;::Flag](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp) | 19 |
| [cred::ui::&lt;anonymous-namespace&gt;::B](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp) | 43 |

**设计迁移顺序**

- 先在L2实现并核对全部JSON类型。
- 将WorkspaceController的Flag调用及WorkspaceModule的B调用迁移，删除两份私有实现。
- CanStart/CanClose/SuccessfulScript保留原状态与exit_code判据，逐个检查原调用点。

**必须保留**

- 不把字符串true、整数1当作true。
- 保持只读，不抛类型转换异常。
- 不把状态机判定搬到JSON getter。

**设计验证要求（实际结果见实施回执）**

- 合成对象true/false、缺失、null、数字、字符串、数组及非对象。
- 现有workspace_contract_tests --ai-workspace-module：未知/失败/账号和窗口双状态。

**前置条件**


**交叉审查**

- [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json)：可直接替换。UI调用方核对通过。Flag与B均只接受JSON boolean true；数组/null/数字/string的find不能产生有效成员。替换严格getter可保持现有能力判据；不得把SuccessfulScript的code/exit_code条件一并简化。
- [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json)：可直接替换。同意严格bool getter；只替换读取原语，必须保留WorkspaceCanStart/Close的state白名单及SuccessfulScript的exit_code条件。

**实施回执**

- json_true类型反例和非对象输入通过；管线91项通过。
- 开发空间17项：原能力和双状态判据通过。

### FR02 删除state字符串读取重复实现

**可直接替换 · 已实施并验证**。原始设计：[CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json)

**公共接口／落点**

直接使用现有std::string json_string(const nlohmann::json&, const std::string&)，固定键"state"；无需新接口。

归属：src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp迁移至现有L2 getter。

| 替换对象／消费者（审阅时基线） | 基线行 |
|---|---:|
| [cred::ui::&lt;anonymous-namespace&gt;::State](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp) | 22 |
| [cred::ui::WorkspaceCanStart](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp) | 28 |
| [cred::ui::WorkspaceCanClose](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp) | 32 |

**设计迁移顺序**

- 将State(value)逐处改成cred::json_string(value,"state")。
- 删除私有State定义；核对Poll、CanStart、CanClose语义不变。

**必须保留**

- 缺失/非对象/非字符串仍返回空串。
- 不使用field_raw进行数值字符串化。
- 状态白名单保持原样。

**设计验证要求（实际结果见实施回执）**

- 现有json_string类型反例。
- CanStart/CanClose在未知state、null和数字state时禁止动作。

**前置条件**


**交叉审查**

- [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json)：可直接替换。State的对象/缺键/非字符串行为与json_string完全相同，UI及Poll消费者保持固定state键和状态白名单即可；不能用field_raw将数值转成字符串。
- [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json)：可直接替换。同意State改调json_string；二者非对象/缺失/非字符串均空串，状态策略不下沉getter。

**实施回执**

- 开发空间17项通过，包含未知与错误state类型的拒绝。
- Poll保留原非空state检查，未改变退出码和观察进程生命周期。

### FR03 权限两窗UTC秒格式化

**可直接替换 · 已实施并验证**。原始设计：[CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json)

**公共接口／落点**

inline std::string permission_duration::FormatUtc(int64_t epoch); 先按原实现time_t转换、零初始化tm、gmtime_s和32字节strftime返回。

归属：src/pipeline/L3_2-Permissions/L4_2_3-PermissionDuration.h（已有共同依赖）；此阶段不扩展L1-Utc公共契约。

| 替换对象／消费者（审阅时基线） | 基线行 |
|---|---:|
| [cred::ui::&lt;anonymous-namespace&gt;::Time](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp) | 124 |
| [cred::ui::&lt;anonymous-namespace&gt;::Time](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp) | 114 |

**设计迁移顺序**

- 把两窗完全相同的格式化放入现有权限期限辅助头。
- 迁移两处issued_at/not_before/expires_at生成，删除Time。
- 后续若扩展FolderSupport::now_iso8601_utc，另核对平台分支、失败和缓冲语义，不纳入本次直接替换。

**必须保留**

- 不把本地today_iso合并成UTC。
- 保留现有对gmtime_s失败的处理方式，不能借重构悄悄把失败改成异常或不同哨兵。
- 长期期限和绑定cap裁剪仍由Expiry处理。

**设计验证要求（实际结果见实施回执）**

- 0、典型当前时间、闰日、跨年、2038之后、现有3000上限与原Time逐字对照。
- 现有权限UI/签发测试核对事件时间不变。

**前置条件**


**交叉审查**

- [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json)：可直接替换。同一权限领域的两处Time格式字符串、time_t转换、tm零初始化和gmtime_s/strftime序列一致，公共头位置合适且两消费者已include。允许输入域内直接复用；不要借此把CRT失败行为转换为异常或空哨兵。
- [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json)：可直接替换。同意仅权限域格式函数；两实现相同gmtime_s/strftime且忽略失败。保留该历史行为的等价提取，不把本地时间或严格UTC解析纳入。

**实施回执**

- 固定UTC结果覆盖epoch0、闰日、2038后与3000年，通过。
- 权限界面96项通过，签发/续期仍使用原期限与确认逻辑。

### FR04 存在且非重解析点平台查询

**可直接替换 · 已实施并验证**。原始设计：[CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json)

**公共接口／落点**

bool path_exists_without_reparse(const std::filesystem::path& path); GetFileAttributesW失败false，存在且不含FILE_ATTRIBUTE_REPARSE_POINT为true。

归属：src/pipeline/L2-Common/L2_2-Platform.h/.cpp。

| 替换对象／消费者（审阅时基线） | 基线行 |
|---|---:|
| [cred::ui::&lt;anonymous-namespace&gt;::PlainPath](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp) | 70 |
| [cred::ui::&lt;anonymous-namespace&gt;::Plain](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp) | 48 |

**设计迁移顺序**

- 新增单一平台查询，保持两个原函数的精确布尔规则。
- 迁移IsolationSetup文件/父目录/launcher检查及WorkspaceModule::ManifestValid调用。
- 删除两个私有实现；SshKey::is_reparse_point保留，不用取反替代。

**必须保留**

- 检查失败按false，而is_reparse_point检查失败为false的既有语义不能混用。
- 不声明保证安全路径；不替代绝对路径、普通文件、父路径、等价目录、账号匹配校验。
- 不改变真实ACL。

**设计验证要求（实际结果见实施回执）**

- 临时普通文件/目录true，缺失false。
- 用可注入属性查询测试INVALID_FILE_ATTRIBUTES和REPARSE位，不要求真实junction权限。
- 现有开发空间manifest及隔离预览反例。

**前置条件**


**交叉审查**

- [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json)：可直接替换。Plain/PlainPath均要求属性查询成功且没有REPARSE位；false既可能不存在也可能查询失败，重构必须保留。UI还单独检查绝对路径、父目录和manifest内容，这些不能被新helper替代。
- [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json)：可直接替换。同意两个精确属性谓词合并；名称必须表达存在且非reparse，仍仅查询当前路径，不能表示全路径安全或权限成立。

**实施回执**

- 合成普通文件/目录与缺失路径反例通过；Windows属性判据保持原表达式。
- 开发空间17项通过；未修改ACL，未执行真实junction专项。

### FR05 配置有界字节读取原语

**只复用公共部分 · 未实施**。原始设计：[CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json)

**公共接口／落点**

enum class FileReadStatus { ok, missing, stat_failed, not_regular, open_failed, too_large, read_failed }; struct FileBytes { FileReadStatus status; std::string bytes; }; FileBytes read_bounded_file(const std::filesystem::path&, size_t max_bytes); 循环每块限制剩余额度，最多读max_bytes+1以判超限。

归属：src/pipeline/L2-Common/L2_1-FolderSupport.h/.cpp；上层分别映射领域错误。

| 替换对象／消费者（审阅时基线） | 基线行 |
|---|---:|
| [cred::&lt;anonymous-namespace&gt;::Read](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp) | 52 |
| [cred::ui::&lt;anonymous-namespace&gt;::Read](../../../src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp) | 10 |
| [cred::&lt;anonymous-namespace&gt;::ReadRaw](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp) | 117 |

**设计迁移顺序**

- 先锁定旧reader的missing/空文件/权限/超限错误矩阵，确保新原语不吞read失败。
- UserConfig保留绝对路径检查、缺失合法、kWorkspaceMaxBytes和错误代码映射，可先迁移。
- Gateway读取增长超1MiB的处理是单独语义收紧：先记录反例并在独立变更中决定，不能声称无行为变化。
- GrantWrite与CLI当前无上限；在契约未批准统一上限前仅保留为后续候选，不强制迁移。

**必须保留**

- 原字节不去BOM不改换行；JSON/BOM由上层解析。
- 不存在与空文件必须区分。
- 原字节CAS仍由调用者在原锁内执行。
- read失败不得变成成功的部分数据。

**设计验证要求（实际结果见实施回执）**

- 0字节、恰好上限、上限+1、missing、目录、open失败、分块读取中增长/失败。
- 现有偏好CAS与Proxy配置快照冲突测试。

**前置条件**

- 先明确Gateway读中增长的契约变化；GrantWrite/CLI无上限不能直接替换。

**交叉审查**

- [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json)：只复用公共部分。同意先设计有界reader但不能当所有消费者等价替换。UserConfig已有读后size复验；Gateway只有读前size，收紧读中增长是行为改进。GrantWrite原无限制不应强加上限。max_bytes+1需避免SIZE_MAX溢出，失败结果不得泄出可被误用的半成品bytes。

### FR06 唯一行扫描复用已有模板

**只复用公共部分 · 未实施**。原始设计：[CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json)

**公共接口／落点**

复用现有template<class Matches> const FolderRow* find_unique_row(const FolderFile*, bool& ambiguous, Matches)；外层公开签名保持不变。

归属：src/pipeline/L2-Common/L2_1-SnapshotQuery.h为扫描原语；L2_1-FolderProjection.cpp显式包含该头。

| 替换对象／消费者（审阅时基线） | 基线行 |
|---|---:|
| [cred::find_current_row](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp) | 587 |
| [cred::&lt;anonymous-namespace&gt;::FindUniqueCurrent](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp) | 35 |
| [cred::find_unique_id](../../../src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp) | 18 |

**设计迁移顺序**

- find_current_row用field_raw(id)谓词调用find_unique_row，随后仍排除deleted。
- 保留find_current_row空id可匹配原行为；不能直接委托拒绝空id的find_unique_id。
- FindUniqueCurrent已经复用，不再为已有复用重复计算节省；检查其它手写scan时按谓词与墓碑差异逐一替换。

**必须保留**

- 重复扫描包括墓碑，不能先滤墓碑再判唯一。
- row.key或id匹配仍只在EntityWrite。
- 返回指针借用原快照，不返回临时collect副本中的地址。
- 保留空id行为。

**设计验证要求（实际结果见实施回执）**

- 现有cred_foundation_tests：null、missing、重复、墓碑。
- 补空id与deleted/live同id两行，核对ambiguous及返回指针原容器身份。

**前置条件**


**交叉审查**

- [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json)：只复用公共部分。同意只复用遍历原语且保留墓碑参与去重、空ID与key匹配差异，禁止把返回借用指针改成临时容器地址。

### FR07 单备份日志轮转原语

**只复用公共部分 · 未实施**。原始设计：[CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json)

**公共接口／落点**

void rotate_file_single_backup(const std::filesystem::path& path, std::uintmax_t max_bytes); 仅大小>max_bytes时尽力删除path+.1再rename，无流句柄或全局锁状态。

归属：src/pipeline/L2-Common/L2_1-FolderSupport.h/.cpp；FolderAudit与Log均已依赖此模块。

| 替换对象／消费者（审阅时基线） | 基线行 |
|---|---:|
| [cred::&lt;anonymous-namespace&gt;::RotateIfNeeded](../../../src/pipeline/L2-Common/L2_1-FolderAudit.cpp) | 27 |
| [cred::&lt;anonymous-namespace&gt;::RotatePath](../../../src/pipeline/L2-Common/L2_2-Log.cpp) | 104 |
| [cred::&lt;anonymous-namespace&gt;::MaybeRotateLocked](../../../src/pipeline/L2-Common/L2_2-Log.cpp) | 131 |

**设计迁移顺序**

- 将两处file_size/remove/rename共有步骤提到FolderSupport，仍使用error_code而非异常。
- FolderAudit调用保持先轮转后append；Log::OpenLocked和MaybeRotateLocked保留关闭流/重开与g_mutex。
- 删除RotateIfNeeded/RotatePath重复体。

**必须保留**

- 阈值等于1MiB不轮转，只在超过时。
- 只保留.1，不引入多代历史。
- 既有轮转错误仍不升级为业务失败。
- 不声明跨进程原子性，保持两处锁范围不同。

**设计验证要求（实际结果见实施回执）**

- 临时文件小于/等于/大于阈值、已有.1覆盖、missing及无法rename的合成失败。
- 现有审计追加和诊断日志测试核对字段、通知及流继续可写。

**前置条件**


**交叉审查**

- [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json)：只复用公共部分。同意仅提取单备份file_size/remove/rename；Log必须先关流、后重开并保留锁，FolderAudit不能被强加诊断日志状态。仍不声称原子轮转。

### FR08 借用字符串的清零作用域

**只复用公共部分 · 未实施**。原始设计：[CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json)

**公共接口／落点**

class StringWipeScope { public: explicit StringWipeScope(std::string&) noexcept; ~StringWipeScope() noexcept; StringWipeScope(const StringWipeScope&)=delete; StringWipeScope& operator=(const StringWipeScope&)=delete; }; 只存引用，析构清零当时size字节，不clear。

归属：src/pipeline/L2-Common/L2_2-Platform.h/.cpp；实现Windows SecureZeroMemory，非Windows保持当前std::fill等效退化。

| 替换对象／消费者（审阅时基线） | 基线行 |
|---|---:|
| [&lt;anonymous-namespace&gt;::SecretZero::~SecretZero](../../../src/pipeline/L0-Pre/L0-Cli.cpp) | 711 |
| [cred::KeyClear::~KeyClear](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.cpp) | 406 |
| [cred::KeyZero::~KeyZero](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp) | 508 |
| [cred::SecretZero::~SecretZero](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp) | 403 |

**设计迁移顺序**

- 先核对四个调用所在target均已有Platform链接，禁止为复用强加UI链接。
- 用scope guard替代四个本地struct，构造点保持原位置，字符串所有者必须活得更久。
- 保留CLI upsert.secret的独立清理；Git ClearSecret同时clear，暂不迁移。
- 不扩大到无关Buffer/JSON副本，单独审阅异常路径的其它副本。

**必须保留**

- 不复制秘密，不移动引用所有者；删除copy/move避免双重生命周期。
- 析构保持字符串size，不改变后续输出行为。
- 不承诺擦除临时副本、capacity或全部系统内存。
- 非Windows保留现有行为，不把本次重构当编译器抗优化安全提升证明。

**设计验证要求（实际结果见实施回执）**

- 合成哨兵正常离开/异常展开/空串/作用域内重新赋值后，原字符串size不变且内容全零。
- 链接检查四个现有target，不构造真实认证请求。
- 现有Broker认证与HTTP用例错误退出路径。

**前置条件**

- 需要链接图确认和独立秘密副本审计，不能只按相同析构合并。

**交叉审查**

- [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json)：只复用公共部分。同意清零借用scope，不应转为拥有string的按值包装，避免新增副本。必须核对构造点/销毁顺序、所有者移动或重分配的边界；只擦析构时size，不承诺旧分配/capacity或其它副本。已有CLI upsert.secret仍须独立擦除。

### UI-01 手写字段共同初始化

**可直接替换 · 已实施并验证**。原始设计：[CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json)

**公共接口／落点**

在L2_3-WorkspaceContract.h/.cpp增加 ContractField MakeEditableField(std::string key, WorkspaceLabel label, std::string type = "string"); 仅赋key、label、type、access="editable"，其他成员沿用默认值；不自动赋id、views、required、collection或options。

归属：src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp

| 替换对象／消费者（审阅时基线） | 基线行 |
|---|---:|
| [Guided::&lt;lambda add&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp) | 83 |
| [FormFields::&lt;lambda add&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp) | 167 |

**设计迁移顺序**

- 先加入小工厂并用两消费者现有输入核对产物逐字段相等。
- Guided的局部add保留push_back语句但由MakeEditableField构造，不复制初始化。
- FormFields的局部add用同一工厂，required及applied只读条件仍在领域层设置。
- 核对引用、其他初始化位点；仅语义完全相同的位点才使用，FormField/IssuanceField无label的转换描述不强行迁移。

**必须保留**

- id与views仍默认空，避免意外参与契约路由
- 参数字符串大小写、双语label、字段顺序、enum options不变
- applied只读复验和领域save回调不变

**设计验证要求（实际结果见实施回执）**

- 纯构造字段与旧局部lambda结果逐字段相等，包括所有默认成员
- 现有--guided-editor新建/编辑/返回/取消与--ai-workspace-module已应用只读用例

**前置条件**

- 无产品行为变更；先实现再单独测两消费者

**交叉审查**

- [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json)：可直接替换。共同初始化与两个现有lambda一致。WorkspaceModule必须在工厂返回后继续设置required与readonly/access，Gateway保留默认required=false；不可顺手填id/views或在helper推断sensitive。

**实施回执**

- 默认字段全成员约束和中英文标签反例通过；引导编辑99项通过。
- 开发空间17项通过，必填和已应用只读判据仍由领域设置。

### UI-02 字段限制匹配公共谓词

**只复用公共部分 · 未实施**。原始设计：[CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json)

**公共接口／落点**

在L2_1-FolderModel.h声明 bool field_or_child_matches(const std::string& pattern,const std::string& field); 实现保持 field_matches(pattern,field) || (!field.empty() && field.front()=='/' && field.rfind("/"+pattern+"/",0)==0)。只替换相同谓词，不改变field_matches本身。

归属：src/pipeline/L2-Common/L2_1-FolderProjection.cpp

| 替换对象／消费者（审阅时基线） | 基线行 |
|---|---:|
| [is_secret_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp) | 54 |
| [is_readonly_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp) | 59 |
| [is_hidden_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp) | 172 |
| [Restricted](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp) | 19 |

**设计迁移顺序**

- 先固定exact/numeric-star/child-pointer等旧表达式真值表。
- secret、hidden、readonly列表any_of及WorkspaceFields隐藏列表改调用公共谓词。
- is_readonly_field前置派生/引用判断原顺序保留。
- PermissionProjection::Restricted仅用field_matches处理hidden；保留原实现并登记差异，不能直接强行套用新增子路径匹配。

**必须保留**

- 星号仅数字尾缀、0禁止和JSON Pointer前缀的现有精确定义
- 不把字符串前缀匹配扩大成任意正则/任意嵌套通配符
- 禁止通过统一显示规则扩大secret可搜索/可复制范围
- 子路径分支拼接字面pattern：secret-*不匹配/secret-1/x；不对JSON Pointer做~0/~1解码，不扩展成通用glob。

**设计验证要求（实际结果见实施回执）**

- 模式name/name-*/secret与name-1/name-0/name-abc、/secret/token、secretary及空字段真值表
- 现有字段隐藏/只读/引用/复制合成测试；增加嵌套secret不会进引用标签反例
- 额外固定空pattern、以/开头pattern、~0/~1字面转义、secret-*与/secret-1/x不匹配，以及/secret-*/x字面前缀行为；与旧表达式逐项相等。

**前置条件**

- 基础代理需确认L2 predicate归属；与label安全策略设计分开

**交叉审查**

- [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json)：只复用公共部分。支持仅提取现有表达式，不扩大hidden/secret/readonly策略集合。尤其pattern=secret-*时，当前子路径前缀使用字面pattern，不等价于/secret-1/的模式递归；不能借helper把通配符应用到任意子路径。保留readonly前置派生/反向引用判据和PermissionProjection不同的hidden匹配。建议增空pattern、/前缀、转义~0/~1、非数字星号后缀反例。

### UI-03 主表可见性规则移入领域适配器

**只复用公共部分 · 未实施**。原始设计：[CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json)

**公共接口／落点**

WorkspaceAdapter增加 std::function<bool(const FolderRow&, const WorkspaceViewFilter&)> visible；WorkspaceViewFilter含bool include_history和int scope_selection=0。scope_selection只传现有控件索引，含义完全由领域适配器解释；空回调表示true。

归属：src/pipeline/L2-Common/L2_3-WorkspaceAdapter.h

| 替换对象／消费者（审阅时基线） | 基线行 |
|---|---:|
| [PopulateTable](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp) | 514 |
| [PermissionWorkspaceAdapter](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp) | 18 |
| [GitWorkspaceAdapter](../../../src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp) | 16 |

**设计迁移顺序**

- FolderUi仍先用query_folder_rows排除墓碑，构造include_history=show_deleted及scope_selection=git_scope。只迁移PopulateTable现有谓词，本阶段不宣称所有Git专用控件布局也已解耦。
- 权限visible仅在!include_history时要求_permission_effective。Git visible先保留_git_current条件，再保持scope_selection非0时比较_git_global==(scope_selection==1)的原规则。
- 把主表两段workspace名字if删除，按adapter.visible统一调用，随后保留MatchesFilter与渲染。
- L5只选择adapter，旧工具动作和runtime所有权暂不迁移。

**必须保留**

- 历史开关语义、Git无效scope显示、空适配器普通记录行为
- 先当前行筛选再搜索，选择保留与行身份不变
- 回调同步纯读，不捕获HWND或runtime，后台project生命周期不变
- scope_selection精确保留：0不过滤、1仅global、其余所有非0（含CB_ERR=-1）只保留non-global；不clamp也不将非法值改为0。
- _permission_effective/_git_current/_git_global仍调用原obj.value(key,false)：缺键false；已有null/string/number可能抛nlohmann类型异常。此提取不使用json_true替代，不吞异常。

**设计验证要求（实际结果见实施回执）**

- 旧/新谓词对权限effective、墓碑、Git current/global、三个scope的笛卡尔真值表逐项相等
- 现有--proxy-ui、--git-ui、权限主表/历史以及适配边界检查
- 静态边界检查禁止FolderUi继续包含_permission_effective/_git_current/_git_global解释分支
- scope_selection逐项覆盖-1、0、1、2、3及其它非0值，比较原谓词和新回调返回结果。
- 对三个派生bool字段分别覆盖缺失、true、false、null、string、number；原路径抛异常时新路径须同样抛异常，不能以false掩盖。

**前置条件**

- 只传当前视图值，适配器解释scope索引；不创造跨领域的虚构Primary/Secondary语义。
- 只移已存在筛选，不新增权限或主表功能
- FR01严格布尔getter只用于已严格读取的调用点；不得扩展到本方案现有obj.value布尔读取。

**交叉审查**

- [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json)：只复用公共部分。支持只移动原谓词，当前设计能保留scope索引原义：0不过滤，1仅global，其它非0（包括CB_ERR=-1）均按非global。必须将-1、2、3和其它非法值加入真值表；不能规范化非法值为0。当前obj.value布尔字段缺失默认false，但存在null/字符串/数字可能抛类型异常，不能借FR01严格getter把异常改成false。query_folder_rows和MatchesFilter顺序保持；空callback普通记录true。

### RT01 复用桌面CLI的进程I/O壳

**只复用公共部分 · 未实施**。原始设计：[CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json)

**公共接口／落点**

同文件新增私有 Invoke-DesktopJsonProcess([string]$Executable,[string[]]$Arguments,[string]$ErrorPrefix,[bool]$RedirectInput,[scriptblock]$WriteInput=$null)。返回已解析的JSON对象。$WriteInput仅在Store时接受StandardInput.BaseStream；RedirectInput独立控制是否重定向，不能由WriteInput是否为空推断。helper只管理I/O、固定错误和Dispose；参数和secret清理仍由调用者闭包拥有。

归属：L3_6-Isolation/L4_6_2-DesktopRuntime.ps1；已有点源使用方式不变，不引入全局命令或新的脚本模块。

| 替换对象／消费者（审阅时基线） | 基线行 |
|---|---:|
| [Invoke-DesktopAccount](../../../src/pipeline/L3_6-Isolation/L4_6_2-DesktopRuntime.ps1) | 4 |
| [Invoke-DesktopReferencePrepare](../../../src/pipeline/L3_6-Isolation/L4_6_2-DesktopRuntime.ps1) | 32 |

**设计迁移顺序**

- 先在同文件抽取参数校验、现有双引号拼接、ProcessStartInfo、UTF-8输出、并行排空两条管道、JSON解析/退出码和finally Dispose，保留当前无超时行为；显式传RedirectInput而不由WriteInput推导。
- Invoke-DesktopReferencePrepare只构造参数并传reference错误前缀、RedirectInput=false；保持原来的stdin继承，不主动关闭或重定向该句柄。先验证这个无秘密消费者的旧错误码。
- Invoke-DesktopAccount三种Mode均传RedirectInput=true；Metadata/Read立即关闭输入形成EOF，Store传写入闭包并保留BSTR与byte[]在原try/finally清零；helper finally只在已重定向时关闭stdin，输入失败也Dispose进程。
- 删除两个消费者重复的进程创建／stdout-stderr排空／解析／Dispose代码；保留各自的参数与敏感输入处理。
- 不要同时迁移Invoke-ManagedWorkspaceNative：其20秒后停止观察、protocol=2及manifest核验是不同协议，另批再考虑仅复用更低层I/O。

**必须保留**

- 参数拒绝双引号/CR/LF及既有尾斜杠处理暂不改变；参数转义修正应另列行为变更。
- account_arguments_invalid、account_cli_invalid_response、account_cli_failed及reference对应错误原文必须不变。
- 非零退出且ok=false的领域拒绝可返回JSON；非零退出且ok=true继续拒绝；坏JSON拒绝。
- 秘密不进入命令行、日志、stderr回显；输入缓冲由原所有者清零，不能因抽取复制明文或捕获长期闭包。
- Account的Metadata/Read都保持重定向stdin并及时EOF，Store发送一次完整JSON行后EOF；ReferencePrepare保持stdin继承，不与Account混同。

**设计验证要求（实际结果见实施回执）**

- 现有tests/integration/cred_desktop_account_cli_tests.mjs验证CLI契约，tests/integration/isolation_plan_tests.ps1和managed_workspace_tests.ps1验证消费者合成流程。
- 新增专用假CLI返回：有效/坏JSON、空输出、退出0+ok=false、退出非0+ok=false、退出非0+ok=true，逐一对比旧错误前缀。
- 假CLI同时写足量stdout/stderr，验证两管道可排空；读取Store输入哨兵且不在命令行，输入写入失败也执行清零和Dispose。
- 只用合成进程与临时目录，不创建账号、不登录、不修改ACL。
- 交叉审查追加：假CLI区分stdin继承/重定向，Metadata/Read必须EOF，ReferencePrepare不被helper主动关stdin。

**前置条件**

- 需先把两个旧实现行为锁定为合成反例；不依赖任何产品schema迁移。

**交叉审查**

- [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json)：只复用公共部分。总体可复用，但当前设计签名缺少stdin重定向模式：Account三种Mode均RedirectStandardInput=true，ReferencePrepare未重定向而继承stdin。若通用helper对Reference也重定向/关闭EOF就不是等价替换。增加显式RedirectInput参数，或仅在调用者创建StartInfo后传入。保持原无超时等待、双管道异步排空、非零退出+ok=false仍可返回JSON、稳定错误前缀。写入闭包必须避免任何输出进入PowerShell成功流，秘密BSTR/byte[]继续原作用域finally清零。

### RT02 复用既有WIL句柄所有者，保留领域结束策略

**只复用公共部分 · 未实施**。原始设计：[CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json)

**公共接口／落点**

无需新业务函数。使用已有 <wil/resource.h> 的wil::unique_handle拥有null失败值的进程/线程/token，CreateFileW/CreateNamedPipeW等INVALID_HANDLE_VALUE失败值用wil::unique_hfile。用get()/put()/reset()/release()明确借用、接管与转移；PROCESS_INFORMATION可用既有wil::unique_process_information。

归属：vendor WIL是已有依赖；每个L3类持有自己的资源owner，不建立共享进程单例或统一Stop。CredWorkspaceHost仍是独立可执行文件，仅使用已在include path中的header，不链接GUI/core。

| 替换对象／消费者（审阅时基线） | 基线行 |
|---|---:|
| [GatewayController::~GatewayController / Begin / Poll](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp) | 45 |
| [WorkspaceController::~WorkspaceController / Begin / Poll](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp) | 37 |
| [Handle / StartWindow](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp) | 28 |

**设计迁移顺序**

- 先分类每个WinAPI的无效句柄值和拥有/借用关系，禁止把GetCurrentProcess伪句柄等借用值交给owner关闭。
- GatewayController成员process_替换为unique_handle，保留析构和20秒超时分支的TerminateProcess，再reset；临时结果文件删除条件不改。
- WorkspaceController成员同样替换；析构与超时仅reset，Apply仍不限时，运行中的结果文件仍保留供诊断。
- WorkspaceHost逐调用点选择unique_handle/unique_hfile，替换本地Handle；手动CloseHandle后设null转换为reset；进程/token身份校验调用只借用get()。
- 删除被替换的自有Handle和重复CloseHandle分支；不触碰GDI字体、后台ReadTask和窗口生命周期。

**必须保留**

- Gateway只终止自己启动的控制脚本，不能把结果解释为Node已停止。
- Workspace关闭管理器或超时不能杀脚本/编辑器；Apply经UAC且没有45秒终止。
- 进程和线程句柄各释放一次；ShellExecuteExW返回句柄所有权正确接管。
- PID/创建时间/SID/LUID检查、所有权决策与等待顺序不变。
- 独立宿主的链接边界不因句柄复用被扩大。
- WinAPI失败后先保存GetLastError，再执行owner.reset/临时析构；避免清理覆盖ERROR_CANCELLED等原诊断。

**设计验证要求（实际结果见实施回执）**

- tests/integration/workspace_native_tests.cpp中同进程合成窗口/令牌检查与tests/integration/managed_workspace_tests.ps1的双状态流程。
- tests/ui/workspace_contract_tests.cpp相关代理/隔离分支；新增fake API或合成睡眠子进程，验证析构后Gateway控制脚本结束而Workspace工作继续。
- 区分空句柄、INVALID_HANDLE_VALUE、正常进程和线程，记录每个只关闭一次；无需真实账号/ACL。
- 单独构建CredWorkspaceHost验证不链接cred_ui/cred_folder_core；仅在实现批次执行，此设计审阅未运行构建。

**前置条件**

- 已有WIL头文件可从src/vendor访问；先确认每个API使用正确无效值traits。
- 不依赖RT01。

**交叉审查**

- [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json)：只复用公共部分。同意以现有WIL资源owner替代手写Handle/CloseHandle，不能合并停止策略。必须先capture GetLastError再发生reset/自动析构，明确转移点，不把伪句柄或借用句柄接管。Gateway析构/20秒超时仍TerminateProcess；Workspace析构/45秒仅停止观察且运行中结果文件保留，Apply无超时。宿主确有vendor include且无core/ui链接，可保持独立编译。

### RT03 候选行为改进：显式子进程环境块

**证据／契约待明确 · 未实施**。原始设计：[CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json)

**公共接口／落点**

若作为独立行为改进接受，设计轻量header-only ChildEnvironment，以GetEnvironmentStringsW快照和大小写不敏感键覆盖构造排序、双NUL结尾的UTF-16块；CreateProcessW配CREATE_UNICODE_ENVIRONMENT传block.data()。析构清零拥有的环境副本。不通过新的RPC/服务统一两个进程。

归属：未来可置L2平台独立轻量头供Broker和独立宿主编译使用；不与当前Platform.cpp整体链接。

| 替换对象／消费者（审阅时基线） | 基线行 |
|---|---:|
| [SaveEnv / RestoreEnv / RunGitLsRemote](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp) | 225 |
| [StartWindow](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp) | 212 |

**设计迁移顺序**

- 先制定不存在/空值、Unicode、继承、特殊=驱动变量和大小写重复的契约，并验证两个调用者当前可观察行为。
- 再为Broker创建仅包含四个覆盖键的子进程环境块；取消父环境暂改和SaveEnv/RestoreEnv，保留15秒超时与控制脚本清理。
- 最后迁移WorkspaceHost配置环境继承；不改变运行账号和登录令牌。

**必须保留**

- 不能把当前串行父环境修改到独立block称为纯等价重构：其他线程的可见性和失败时的行为会变化。
- 秘密环境块必须清零，不能写日志；无关继承变量和用户账号环境来源仍应正确。
- 不改变CreateProcess身份、工作目录、句柄继承和超时。

**设计验证要求（实际结果见实施回执）**

- 设计前置：合成子进程输出白名单非秘密环境键，验证空/缺失/覆盖/Unicode；同时验证父环境不变。
- 并发合成启动互不污染；secret只用哨兵且验证block析构擦除，不记录原值。

**前置条件**

- 这不是已核实的等价复用机会，不计可立即替换数量；需要独立行为变更审查。
- 不能先以通用scope guard掩盖当前父进程环境修改的并发边界。

**交叉审查**

- [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json)：证据／契约待明确。显式环境块是独立并发行为改进，不能算成等价复用完成。赞成保持单独设计和测试，尤其不存在/空值、驱动器变量、用户令牌环境来源及敏感副本清零；目前不应与RT01/RT02打包宣称纯重构。

## 4. 职责组核对

| 组 | 判定 | 依据／边界 | 详细证据 |
|---|---|---|---|
| S01 | 只复用公共部分 | State可直接调用现有json_string；Grants与Broker的ReadString缺失输出、必填及空串行为不同；审计Text还会脱敏，禁止全替换。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| S02 | 只复用公共部分 | Flag与B可共用严格JSON布尔getter；CanStart/CanClose/SuccessfulScript必须保留状态与exit_code附加条件。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| S03 | 保留现实现 | 不同输入来源、缺省和错误输出不能合并为一份数值校验。CLI整型已经共享；JSON port允许字符串，ReadInt只允许整型。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| S04 | 保留现实现 | field_strings丢弃无效项，Grants数组拒绝空数组/重复/通配符，Broker允许空数组/重复，不能合并外层validator。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| S05 | 保留现实现 | lower_ascii使用locale相关tolower，to_lower_ascii只转ASCII；宽字符路径及主机规范化另有规则。替换前须单列行为变化，不能按名称认定等价。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| S06 | 保留现实现 | Split名称相同但一个拆分多选标签、一个拆标题/副标题；trim_copy受isspace影响，trim_text使用明确字符集。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| S07 | 保留现实现 | 稳定ID、placement、模型、SSH文件名和JSONL模式是不同语言。可复用单字符集合测试，但收益不足以引入通用策略框架。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| S08 | 保留现实现 | GUI W包装已共用Platform。独立宿主Wide会拒绝非法UTF8而GUI转换允许替换，且宿主链接边界不同。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| S09 | 保留现实现 | 两控制器argv已合并；Git Quote仍是窄字符串shell命令，宿主是独立二进制。此次没有新增需立刻合并的同义项。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| S10 | 只复用公共部分 | 新增发现权限两窗Time完全同义，可在现有权限期限辅助头复用。严格授权秒解析、宽松本地显示、审计毫秒时区均保留。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| S11 | 只复用公共部分 | 可设计共同有界字节读取；Gateway仅读前file_size限额，UserConfig还查读后大小，GrantWrite无上限并区分不存在。直接替换会改变上限或错误语义。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| S12 | 保留现实现 | JSONL词法已经共享，但Workspace严格重复键、授权事件schema与普通行投影有不同契约；不能用宽松JsonlReader替代验证。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| S13 | 只复用公共部分 | 可让find_current_row委托已存在find_unique_row扫描，必须保留空ID匹配行为、先判重复后过滤墓碑。不能直接改成find_unique_id，因为后者拒绝空ID。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| S14 | 保留现实现 | 基础遍历可复用但各领域筛选不同。gateway_config_files列物理来源不是授权；PlacedCredentials要求精确device且present；列表显示不等于允许请求。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| S15 | 保留现实现 | Platform已有共同路径接口；Node有独立语言和bundled/adjacent执行程序缺省。config_path与expand_home不是互换函数。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| S16 | 只复用公共部分 | PlainPath与Plain可直接共用“存在且非重解析点”；SshKey is_reparse_point在查询失败时返回false，不能取反代替。目录归属/普通文件判断继续留领域。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| S17 | 保留现实现 | Windows锁操作形式相同但GrantFileLock区分busy/write_failed及退出码，FolderWriteSession重复Acquire直接true；可另抽句柄，当前不合并锁契约。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| S18 | 保留现实现 | 整份UI快照、单字段presence、授权尾事件以及Git审阅配置不等价，不设计统一Equal或CAS。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| S19 | 保留现实现 | 保存底层已经共享。Gateway含整字节CAS和备份，UserConfig持有另一套临时文件/重读替换，不能为了统一删掉检查或附带启动。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| S20 | 保留现实现 | 初始化writer已共用，权限按事件分区、Git按设备/credential、Proxy按binding/placement生成的领域逻辑不可混为统一映射。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| S21 | 保留现实现 | 认证随机数必须保持BCrypt。RandomId已委托；NewId含前缀/时钟/random_device属于非秘密记录命名，不强制统一输出格式。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| S22 | 只复用公共部分 | 4处借用std::string的清零析构可设计共同scope guard，必须不复制秘密、析构时不clear长度、不声称清除其它副本。Git ClearSecret另有clear行为，暂不替换。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| S23 | 保留现实现 | GUI已经委托公共复制/审计，剩余包装保留读取/授权和墓碑策略；只删薄包装收益小且可能影响调用者清晰度。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| S24 | 只复用公共部分 | 单备份轮转原语可共用；不同日志格式、锁与流控制不合并。Clean和SanitizeText阈值及危险字符策略不等价。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| S25 | 保留现实现 | Node和C++跨语言流式脱敏保留；可共用测试向量，不能互换具体输出。C++合并重叠覆盖区间，Node最长模式逐段替换，掩码也不同。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| S26 | 保留现实现 | 已有范围子集复用。候选覆盖和正式授权的输入信任、时间与返回语义不同，不再合并三个流程；单纯集合查找不足以形成新抽象。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |
| S27 | 保留现实现 | 共用核心CLI判定和快照查询是正确边界；不把GUI候选、HMAC认证和配置路由认证合并成单个allow。跨入口规则差异应以合成反例审查。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |
| S28 | 只复用公共部分 | 确认可共享的是词法测试向量及协议要求，不能直接替换解析实现。模型证据对等属于行为变更，需要单独契约决定，不计本轮等价函数替换。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |
| S29 | 保留现实现 | 职责阶段相同不表示可共用实现；当前各语言内部已有单一请求装配入口。保持配置允许路径、认证覆盖及秘密来源差异。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |
| S30 | 保留现实现 | HTTP字节流、命名管道帧、WinHTTP传输分别有不同所有权和终态；不通过统一回调壳抹平协议。复用共享脱敏与合成向量，不合并整个Send/response流程。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |
| S31 | 只复用公共部分 | argv已共用；可继续复用纯句柄拥有/释放和临时文件清理原语。整体Begin/Poll和析构策略必须留在领域，见RT02。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |
| S32 | 保留现实现 | 不得用通用running/busy/stopped枚举覆盖双状态和代理所有权；只读布尔getter可由基础组单独抽取。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |
| S33 | 保留现实现 | 三种归属证据不同；不抽象为仅按PID/路径的统一拥有权检查，也不以共享端口占用替代强身份。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |
| S34 | 只复用公共部分 | GUI与CLI可共用安全查询原语，但搜索的字符规则与审计过滤不同。GUI现已调用folder_search_text和query_folder_rows，不建议另造一套查询框架。 | [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) |
| S35 | 保留现实现 | 权限事件、Git全历史、代理跨设备投影有不同身份与时间语义；保留独立投影器，继续复用WorkspaceAdapter和RenderRecordList。 | [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) |
| S36 | 只复用公共部分 | 可把手写ContractField的共同初始化集中；字段来源、权限及applied限制不可合并。ProjectFileFields和MergeWorkspaceField已有契约合并语义。 | [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) |
| S37 | 保留现实现 | 控件读写、纯值转换、草稿合成是上下游步骤而非重复实现。ReadDraft已调用ReadContractFieldValue，后者调用convert_editor_value；保留现有分层，继续清除绕行调用。 | [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) |
| S38 | 保留现实现 | 各编辑器已复用ShowFieldDialog；领域验证/CAS保存/创建路径不可合并为万能Save。共享步骤导航继续由FieldDialog负责。 | [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) |
| S39 | 保留现实现 | Proc共同主题、DPI、窗口壳已在RunModal/PageStyle复用；领域消息如启停、授权预览不可合并成巨型通用窗口过程。 | [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) |
| S40 | 只复用公共部分 | ChildLayout已共用批量移动与重绘。滚动clamp几行相似但坐标、视口来源与固定底栏不同，不单独增加框架；可在继续出现重复时提取纯计算。 | [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) |
| S41 | 保留现实现 | 相同确认交互已集中ResolveWorkspaceDraft；FieldDialog自管草稿，普通modal可代理。必须保持一个草稿一个确认所有者，不合并所有关闭路径。 | [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) |
| S42 | 只复用公共部分 | 应共享显示键与稳定保存值的控件封装，不能复用一个领域候选筛选。现有昵称读取保护不一致，直接替换会改变安全/标签格式；先明确显示策略。 | [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) |
| S43 | 只复用公共部分 | Adapter已隔离project/edit/runtime，但共享FolderUi仍根据workspace名字解释权限/Git标记。可把可见性谓词移入领域适配器，主表只提供视图过滤选项。 | [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) |
| S44 | 保留现实现 | 相似默认字段或目录遍历不代表同一schema；继续用现有contract/default与seed writer，不设计万能Default或CanCreate替换。专有草稿字段可由UI专项继续收敛。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |
| S45 | 保留现实现 | 底层Result原则可以一致，协议错误对象/退出码与UI反馈不同；WorkspaceFeedback只是控件写入，不能代替领域失败对象或自动展示secret。 | [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) |
| S46 | 保留现实现 | issue_reviewed_permission已复用确认后的重新读取验证；AI签发、人类签发、撤销的参数和CAS不同。不要因按钮路径相似把用例混成一个模式函数。 | [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) |
| S47 | 保留现实现 | 已有真实用例复用；为三段短lambda再引入通用高阶模板收益不足且隐藏顺序。保留安装/移除及只读预览差别。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |
| S48 | 只复用公共部分 | 确认可抽取的是同文件两个CLI适配的I/O壳，见RT01；不合并核心账号操作、引用补建和原生登录。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |
| S49 | 证据／契约待明确 | 存在共享Windows环境原语机会，但直接改成子进程环境块会改变失败/并发/继承语义，不能当等价复用。RT03记录可设计方向及前置确认，不计已批准替换。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |
| S50 | 只复用公共部分 | 优先复用已引入的WIL句柄类型，不增加另一套万能生命周期类；业务终止、等待和清理条件保留，见RT02。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |

## 5. 已核对的具体候选

| 候选ID | 判定 | 原因 | 详细证据 |
|---|---|---|---|
| P-022723aa5428cb03 | 保留现实现 | ProxyInstance::Busy聚合内部任务和startup_requested；ProxyRuntime::RetainHost聚合Running/Unknown/Busy决定宿主生存期。把未知状态当忙或反向替换会改变退出行为。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |
| P-043e6c9d88d571fc | 保留现实现 | 两处都是CB_GETCURSEL单行包装；确实等价，但没有独立复杂规则，保留局部包装或直接使用现有Win32调用，不新增跨模块业务接口。 | [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) |
| P-071aef574bd2fe4a | 只复用公共部分 | 同一LoadImageW资源加载操作，资源ID不同且LR_SHARED生命周期相同；可用模块内LoadIconResource(id,size)消除两行重复，但保留AppIcon/ProxyIcon命名入口，不优先新增公共层接口。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| P-0b6e88639b10b474 | 保留现实现 | 结构归一化掩盖Audit与Folder枚举及pending与invalidated不同字段；这是不同订阅者响应，不是等价回调。 | [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) |
| P-10cb5c7b391bd01b | 保留现实现 | selector只拒控制字符；桌面秘密映射字段同时拒空白和控制字符；空格行为不同，不互换。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |
| P-143ea97e7fbc0c18 | 保留现实现 | isdigit与iscntrl为不同字符分类，结构分数1.0是误报；例如数字1在前者真后者假。 | [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) |
| P-173a08c452ceb284 | 保留现实现 | 两个一行Require实现等价，但WorkspaceHost是独立二进制，强拉UI契约依赖代价大；保留局部异常断言，错误代码仍由调用者决定。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |
| P-17726c60949c3324 | 保留现实现 | isspace与iscntrl为不同字符分类，空格前者真后者假；不能按结构相同替换。 | [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) |
| P-204a1e038d729343 | 保留现实现 | 误报：iscntrl拒绝控制字符，isspace识别空白；例如空格是空白但非控制，NUL是控制但非空白，不能替换。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| P-20735970832eb8b5 | 保留现实现 | 字段名控制字符拒绝与JSONL空白识别语义不同；空格必须分别允许/裁边处理。 | [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) |
| P-240c60be54a3af8f | 保留现实现 | 误报：tolower与toupper方向相反；HTTP方法大写不能替代主机/媒体类型小写。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| P-25bab515518d668c | 保留现实现 | 同一解析器through分支和数组分支使用file+id局部去重；保留查询路径和循环访问状态，不合并外层流程。 | [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) |
| P-27bb7c9fe9158aab | 保留现实现 | isspace与isdigit含义不同；数字字符、空格是明确反例。 | [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) |
| P-28d8d53989ef7b1f | 保留现实现 | 同一isspace谓词处于裁边与整行空白跳过两个不同操作；基础一行保留，不能统一外层while删除与all_of跳行流程。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| P-29a2585c55ffd5ab | 保留现实现 | 相同iscntrl单字节谓词分别服务type_view selector与自定义字段名；外层验证不同，保留标准库原语调用。 | [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) |
| P-2ae3c5c71508d035 | 保留现实现 | HTTP token只允许isalnum及短横线且仅拒空；nonce要求16..64并允许下划线。不能替换验证器；抽字符配置框架收益不足。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |
| P-31d3bba1f96feb32 | 保留现实现 | 误报：isspace与iscntrl字符分类不同，不能以结构相同合并。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| P-365aadfa3eeb25c9 | 保留现实现 | 误报：tolower与toupper方向相反。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| P-37bfa7428e1dccbf | 保留现实现 | iscntrl与isdigit含义不同；控制字符与数字是明确反例。 | [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) |
| P-40e77f8a3dfb1b43 | 保留现实现 | profile能力白名单与Git credential协议get/store/erase词表语义不同；保留具名谓词。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |
| P-4e442c1dc517a6d7 | 保留现实现 | x/y投影分别用横向/纵向原点与40/50设计尺度，虽然形状相同却不能代换；同一绘图局部两个lambda可读性更好。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| P-4fcc2f0cebd1d8c5 | 保留现实现 | 相同iscntrl谓词分别服务required_fields声明与自定义字段名；单谓词不足以合并完整校验。 | [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) |
| P-5129f5be07506869 | 保留现实现 | 误报：a.file排序维护文件稳定顺序，a.order排序维护契约动作/字段顺序；成员类型与排序语义不同。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| P-55f63dd0599da539 | 只复用公共部分 | 两处均比较entry.key和before_revision，一处find历史快照、一处count检查唯一性；可复用同一局部predicate，不能删count或只find一次就宣称唯一。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| P-5e696abe3c18c99a | 保留现实现 | placement ID最长192允许点及@，nonce长度16..64不允许这些字符；同样是循环字符验证也不是同一格式。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |
| P-5f6368db991631c1 | 保留现实现 | 字段编辑候选与through引用路径都按file+id去重但资料来源不同；共用现有FileFieldReferences，不抽一个空泛去重框架。 | [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) |
| P-64d9616dc860f843 | 保留现实现 | is_required_field检查契约必填/键集合；StepContains检查当前步骤普通/高级字段集合。两个OR-of-find的结构一致不代表用途或输入可互换。 | [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) |
| P-65facddd16cc4ec2 | 保留现实现 | const与非const operator-&gt;分别返回const T*/T*，是必要重载而非待删复制。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| P-68642d0b973bcba0 | 保留现实现 | 误报：iscntrl与isspace字符分类不同；JSONL空行判断不是字段名安全判断。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| P-6dc4aae5e0472aef | 保留现实现 | 两个公开wrapper已委托同一HandleBrokerRequestInternal，仅显式传nullptr或sink指针；已完成内部复用，公开缓冲/流API应保留。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |
| P-7195ef4cf2cab9a8 | 只复用公共部分 | 两者原值读取可使用现有json_string，但AuditView::Text必须保留Clean脱敏/规范化后处理；不能整函数替换为RequestString。与FR02共用现有getter方向一致，需另检查Audit调用者。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |
| P-74102ed8fe35e6b3 | 保留现实现 | std::find向量成员判断等价，但只有一条表达式且输入领域不同。没有独立复杂规则，暂不为此新增跨层泛型接口；不是功能缺口。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |
| P-7444981f7d116fe3 | 只复用公共部分 | secret和hidden列表共享匹配机制，但它们的政策含义不同。抽取UI-02的底层匹配谓词，保留两个具名入口及各自集合。 | [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) |
| P-76e8ec6890604625 | 保留现实现 | 均是std::find，但一个接受GrantEvent，一个接受动作vector；保留局部可读包装，不把简单成员判断另建框架。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |
| P-7f97509f7f6c9164 | 保留现实现 | 误报：返回类型HttpModelEvidence/HttpBindingDecision和固定安全错误文案不同，分别对应模型解析与授权上限，不应统一为无类型错误。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| P-81273bd65f6a4229 | 保留现实现 | 相同file+id去重谓词，前者收集可选引用，后者递归展开数组引用；保留不同生命周期的局部集合，不为一行去重新建框架。 | [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) |
| P-826ddedf6e30b522 | 保留现实现 | query key允许点且最长128；nonce无点且16..64。字符和长度边界不同，不合并。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |
| P-83be79a874e59611 | 保留现实现 | 实体ID允许点、最长128且拒控制字符；nonce长度16..64且只允许字母数字_-，不能互换。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |
| P-88880a7c631b1e8c | 保留现实现 | present/missing属于placement状态集合，git.ls_remote/http.request属于必须认证的操作集合；只因两个or长得像，不能合并业务策略。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |
| P-8a8859a51b980f16 | 保留现实现 | 日志保留字段ts/level/event与授权profile full/manage/use_only无同一业务规则；不能统一词表。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |
| P-8cec283a814bc52a | 保留现实现 | 一个按file排列展开的文件尾段，一个按issue.id排列授权聚合；字段、容器、排序区间不同，保留局部比较器。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |
| P-95b150f3a61508cf | 保留现实现 | issue校验要求匹配issue.event_id且未撤销；revoke校验要求撤销事件ID及prev_event_id链正确，现已共用FindGrant。抽万能谓词会隐藏安全关系，不合并。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |
| P-99c92e80d6b60a8f | 保留现实现 | isdigit与isspace分类不同，结构分数不是等价证据。 | [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) |
| P-9d9b22c4551f56b8 | 保留现实现 | const&amp;与可变&amp; operator*保留const安全性；属于必要访问器重载。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| P-aa80596894e6dcfd | 只复用公共部分 | FormFields与Defaults重复判定账号集合形状；可先共享命名的集合判据，候选列表保留去重和已选值、默认选择保留优先文件名/唯一性策略。需与runtime设计合并。 | [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) |
| P-b85d125fa1ecf912 | 保留现实现 | OperationRequiresAuth是两个远程操作的认证策略；is_known_operation是Git凭证协议词法，两者既不覆盖同一域也不能互换。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |
| P-bac7163db8595ac3 | 只复用公共部分 | readonly与hidden列表使用同一字段及子路径匹配谓词；可按UI-02抽取，readonly前置派生检查必须保留。 | [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) |
| P-bd38b23ddf058f67 | 保留现实现 | WorkspaceContract按order做stable_sort，授权按issue.id做sort；稳定性和比较字段均不同，结构相似是误报。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |
| P-c2ec6e47d8591735 | 保留现实现 | WorkspaceFieldFor按字段key返回ContractField，WorkspaceActionFor按command返回ContractAction，错误码不同；可泛化find但仅一行并会模糊领域异常，保留两个具名入口。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| P-cae86b79681d39a2 | 保留现实现 | JSONL用all_of空白判断跳过空行；桌面映射字段用any_of空白或控制字符拒绝字段名。聚合方式和字符集合不同，保留。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |
| P-d052d70a59cbc85b | 保留现实现 | 同一iscntrl谓词用于type_view selector及required_fields校验，两个外层错误与允许字符不同；保留局部一行谓词，不能合并整个validator。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| P-d3c48c969d0c6557 | 保留现实现 | required_fields控制字符拒绝与数字后缀通配检查不同，禁止合并。 | [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) |
| P-d84b59787146490b | 保留现实现 | 两处均对HTTP方法toupper，一处载入白名单、一处构建请求；单行转换可复用但收益小，白名单校验与请求错误路径必须保留。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| P-d928745d35f589f5 | 保留现实现 | 日志字段保护与Git子命令校验无同一输入契约；一行or结构不是可复用职责。 | [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) |
| P-dda6c0da8d28a240 | 保留现实现 | 误报：isspace与iscntrl字符分类不同。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| P-dff5429ce3e2a2c6 | 保留现实现 | Result的右值operator*与value是刻意提供的两种API；均move出T，删除其中之一破坏调用接口，额外模板委托没有实质架构收益。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| P-e019904fe48c43cf | 只复用公共部分 | 两处完全相同的字段/子路径匹配表达式可进入UI-02，列表仍分别是secret和readonly。 | [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) |
| P-ece60a640a31d3e4 | 保留现实现 | Contains同样调用std::find，但UI集合包含与Broker认证上下文不同；仅一行标准库封装，无需新增跨层框架，不能合并外层规则。 | [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) |
| P-f4f8cf41103ff733 | 保留现实现 | 误报：audit_dir返回目录，log_path在该目录追加日志文件名；后一函数已复用前者，不是重复实现。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |
| P-fd11019ef6998013 | 保留现实现 | Result const左值访问器同样保留API和值类别；不为一行取值新增共享模板。 | [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) |

## 6. 单独行为问题与后续核对

- **UI-B01 引用昵称保密判据不一致**：这是展示安全语义与格式差异，不是可直接替换的等价重复。统一保护会改变旧行为，必须作为独立修正设计与测试，不混入等价抽取。 证据见[CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json)。

引用昵称秘密／隐藏保护、Node/C++模型解析以及RT03环境策略差异属于行为问题，不能为了统一函数而悄悄扩大或收紧原契约。相关改变单独设计和验证。

报告保留三份独立审阅JSON、原始候选和源码摘要以及交叉意见。`generate-reuse-review.py --check`检查汇总漂移；旧审阅引用冻结基线，实施回执单独校验当前源码摘要。自动检查不证明语义正确，也不把零命中项当作已审核。
