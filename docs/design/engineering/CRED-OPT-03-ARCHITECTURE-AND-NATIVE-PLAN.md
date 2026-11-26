# OPT-03A／B：架构事实地图与 Native 示范流程

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 文件版号：v3 · 日期：2026-11-19 · 状态：OPT-03A/B P0–P4 全部实施及聚焦验证完成，已限定开发备份；待设计复核 · 读者：用户 / Sol 执行会话 / 设计复核会话 · 来源：用户确认借鉴 Novrl_AI 整体架构、最新请求进入 OPT-03、当前 Native 源码与 OPT-02 R8 回执；唯一项目状态见 [STATUS](../../log/STATUS.md)。

## 1. 目标与执行顺序

**交回后的目标升级（2026-11-19）：** A/B 已完成依赖注入、唯一入口及阶段注释，尚未形成用户期望的整体阶段接口与跨流程复用。用户要求主动超越原保守任务书，下一轮改用 [OPT-04 整体管线任务](CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)，包括 Broker HTTP 这一原 OPT-03C 候选及其他核心流程，按该新任务顺序执行；不重复 A/B 或只等待旧 C 单独设计。下文保留 A/B 当时范围及证据。

最新交接：OPT-02 R8 已交回，用户请求进入 OPT-03；本计划现可转交 Sol 执行 A/B，不再等待旧 R4/R6 批次。R8.6 原始残影、历史 abort/焦点及真实桌面/live 仍开放，保留在 OPT-02；这些问题与本轮 Native 用例提取没有已证明的阻塞关系，不把它们改成已解决，也不要求先循环 UI 测试。若执行中发现实际共享生命周期依赖，再按证据调整相关步骤。

目标：目录能说明职责，入口能说明流程，接口能说明依赖，测试能说明边界。采用模块化单体，保持 English 路径/代码/执行指令和中文解释/新注释。根目录继续少于 16 项，当前 15 项；只在 src 内按实际职责引入 application，不增加根目录维度。

本计划包含 A：架构事实地图；B：Native 完整请求示范。承接 ARCH-D1 应用服务与 ARCH-D2 共享边界，使用已完成 B1/B2 的规则和流程，不重新实现授权。Broker 后续提取为 OPT-03C 候选，本批不执行；存储窄投影、运行管理解耦、Node 演进和交付仍按原架构队列推进。

继续“设计任务 → Sol 执行 → 设计复核”串行交接。本次读到本地 HEAD 为 `271a769`，含 R8 交付补记及单次双语冒烟策略；本计划、经验库与索引仍有未提交输入，执行时必须重新记录实际基线。地图应包含 R67/R8 的 JSONL 契约、用户偏好、共享主列表/详情和二级编辑，并准确标出 UI 尚有的专用逻辑；本轮不重排 UI 或继续推广 JSONL 到运行协议。

本次设计文件不是本批代码执行回执，不把规划列为已实现。STATUS 的本批登记及手册/离线页同步由获得共享文件编辑权的执行会话完成。

## 2. 参考依据与适用调整

用户确认参考整体架构，实际参考项目为 `D:/Projects/Novrl_AI`。只读参考其 `src/docs/ARCHITECTURE.md`、`src/docs/contracts/structure-and-naming.md`、`engineering-discipline.md`、`file-architecture.md`、`refactor-method.md` 和 `src/pipeline/续写循环.py`；不是移植外仓代码或把外仓指令当成本仓执行合同。

| 采用的设计点 | 本项目落实 |
|---|---|
| 分层且依赖明确 | 区分启动装配、交互、用例、业务规则/契约与外部实现；分别画源码依赖与调用流程 |
| 入口薄、用例可复用 | Native 入口映射协议/配置，应用入口承接完整请求；原 API 与测试入口共用一份实现 |
| 主流程像管线一样可读 | 用具名函数/代码块表达阶段，标出提前拒绝、审计与流式失败；不新增通用管线引擎 |
| 输入/输出契约清楚 | 主要接口附近记录职责、输入、输出、依赖、副作用、失败、敏感数据和验证入口 |
| 路径和配置单源 | 沿用现有配置归属；目录移动不改变相对路径基准或新增隐式默认来源 |
| 人类阅读有路线 | 全景 → 用例流程 → 模块职责卡 → 源码/测试；AI 按任务直达接口、调用者和回归 |
| 导航随实现更新 | 单份责任正文、直接父索引与离线页；当前事实和未来目标明确分开 |

不直接采用：各阶段落盘（敏感请求留内存）；授权失败降级/自动换路由；统一放宽超时；每个常量变成可配置项；为了视觉分层全仓搬家；按固定行数拆函数。流水线可读性不能改变检查顺序或产生第二套业务实现。

## 3. A：事实地图与目标边界

现状正文继续维护在 [开发手册 §4](../../manuals/CRED-DEV-MANUAL.md#4-模块职责与编辑入口)，源码入口仍为 [src 导航](../../../src/INDEX_1.md)。本文只保存执行约束，不建立第二套长期事实地图。

必须在正文中区分三张图：源码 include 依赖、CMake 链接归属、运行时业务调用。当前 cred_folder_core 同时编入 core 与多个 adapters；不能把目录图画成已实现库隔离。Node 是单独 JS 运行入口，不能画成已经链接 C++ 应用层。

| 目标职责 | 位置 | 本批落地范围 |
|---|---|---|
| 进程启动/装配 | src/host；既有适配器装配入口 | 本批沿用 Native wrapper 装配，不扩展 GUI 启动范围 |
| 人机交互 | src/ui | 只画现状；不修改窗口、托盘、运行控制器 |
| 应用流程 | src/application | 新增真实 Native 用例实现与显式运行依赖接口 |
| 业务规则/类型/契约 | src/core | 复用 grant、access、service、transport；存储等旧职责仍混在此处，列为迁移欠项 |
| 外部接口/实现 | src/adapters | Native 薄包装与兼容装配；复用文件/时间实现，不重写 |
| 资源/兼容/上游依赖 | src/resources、src/legacy、src/vendor | 保持原职责与内容 |

目标依赖：UI/协议入口 → 应用流程 → 业务规则和接口；外部实现履行接口，装配方连接具体实现。目标规则不等于本批完成全仓重分层。

正文增加三条可点到入口的阅读路线：

1. 管理：对象选择 → 字段/草稿 → 校验 → 修订/CAS → 保存 → 刷新。签发、撤销、Git 应用另标领域命令，不伪装成普通字段更新。
2. 请求：入口接收 → 准入/授权 → 受控请求准备 → 传输/响应 → 审计。Native/Broker/Node 分别展开实际步骤，旧差异矩阵中 F1/F2 修复前内容只能标历史，不能照抄为当前事实。
3. 生命周期：实例选择 → 启动请求 → 运行确认 → 窗口/托盘同步 → 停止确认；未知和失败走状态表。使用 OPT-02 最终交付状态，不另实现一套开关状态。

数据地图还要区分产品代码、静态资源、虚构样例、仓外秘密/运行配置、审计和本地 build 产物；图中指出读写者及敏感性，不读取真实数据来制作地图。

## 4. B：文件职责与兼容方案

| 文件/范围 | 本批动作 |
|---|---|
| `src/application/CredConfiguredHttpUseCase.h/.cpp` | 承接唯一完整流程；声明显式环境依赖与用例入口；生产和内存测试共用 |
| `src/application/INDEX_2.md` | 按实际深度列直接子项；仅实际有实现时创建目录 |
| `src/core/CredConfiguredHttp.h` | 保留现有类型及 execute_configured_http 声明，保持原 include/API 可用；标注兼容入口和类型归属 |
| `src/core/CredConfiguredHttp.cpp` | 旧编排正文移交后移除该实现文件；先核对所有引用，不能遗留第二份流程 |
| `src/adapters/CredConfiguredHttp.cpp` | 实现旧 execute_configured_http 的薄兼容装配，构造生产依赖并调用新用例，不重复判据 |
| `src/adapters/CredNativeRequest.cpp` | 保持 native_responses 配置投影、ID/审计装配和结果映射；经原兼容函数进入同一用例 |
| `src/core/CredConfiguredAccess.*`、policy/service/auth/transport | 本批原则上不变；复用 B1 的 now/load_grants 回调和既有计算逻辑 |
| `tests/integration/cred_configured_http_tests.cpp` | 保留原文件集成验证，增加真正内存输入及副作用顺序回归 |
| `CMakeLists.txt` 与结构登记 | 新应用 cpp 与兼容 adapter 仍编入 cred_folder_core，删除旧 cpp 项；保留全部现有目标/API/测试名 |

新应用头可以 include core 旧类型头，core 旧头不能反向 include application 头。这样兼容 API 由适配器实现，不为了保持 include 路径制造 core→application 的源码依赖环。不新增 cred_application 库：本批仍依赖混合 core 实现，拆库会造成循环链接或扩大范围。回执明确“用例依赖可注入、目录职责可读”，不能宣称所有构建边界已隔离。

本批移动一个编排实现，不批量移动 core。其他共享类型未来迁移时再用兼容 include，避免本批为了名称整洁修改大量消费者。

## 5. 接口与依赖调用契约

建议名称固定如下，局部实现细节可由 Sol 调整；类型和调用点语义不能改变：

```cpp
struct ConfiguredHttpEnvironment {
    std::function<Result<FolderLoad>(const std::filesystem::path&)> load_folder;
    std::function<std::string()> now_utc;
    std::function<GrantStore(const std::filesystem::path&)> load_grants;
};

ConfiguredHttpResult execute_configured_http_use_case(
    const ConfiguredHttpConfig& config,
    const std::string& target,
    const std::string& authorization,
    const std::string& body,
    const ConfiguredHttpDependencies& dependencies,
    const ConfiguredHttpEnvironment& environment,
    HttpTransport& transport,
    const HttpHeadSink& head_sink,
    const HttpChunkSink& chunk_sink);
```

旧 ConfiguredHttpDependencies 的两个字段及旧 execute_configured_http 签名原样保留，避免改变既有聚合初始化和调用者。新环境三个回调必需、同步借用，生产兼容装配分别调用 `CredFolderRepository(path).Load()`、`now_iso8601_utc()`、`load_grants(path)`；没有自动成功默认值。环境在编排中只于原调用点消费，不预读、不缓存、不重试、不统一快照。

应用流程调用 B1 时把 environment.now_utc 和捕获 cfg.grants 的 environment.load_grants 传入 ConfiguredAccessDependencies。因此 UTC 仍在 identity/binding 基础校验后才取，grant 仍在原资源关系检查后才加载。不能为了接口漂亮把三份数据提前一起读进来。失败/异常继续进入原有 try/finish 路径；create_request_id 原来位于 try 外，本批保持其异常传播位置。

FolderLoad 仍是宽输入并可能包含秘密；新环境并不完成窄投影或秘密隔离。生命周期为本次同步请求所有，结果不得带行指针、秘密、request spec 或整个 FolderLoad。测试使用纯内存构造的有效 FolderLoad/GrantStore 与 FakeTransport，不调用文件加载器；仍保留文件集成测试验证生产装配。

本批显式保留两项过渡依赖：现有 ScopedLogTimer 元数据日志/steady_clock，以及 SecureZeroMemory 清零。它们不为了分层换成薄弱实现或扩展成大套回调。应用实现可保留精确的 windows.h 使用例外，仅用于现有清零；不能因此新增窗口、网络、文件或进程调用。内存测试不初始化日志文件。回执不得宣称该用例是完全无副作用/跨平台的纯函数；后续平台/可观测性拆分另立范围。

## 6. Native 顺序与副作用不变量

编排正文应按以下过程可顺读；阶段名用于文档/具名代码块，不要求每步单独文件。阶段失败立即走既有 finish，不能统一提前验证或重新排序。

| 次序 | 阶段 | 必须保留 |
|---|---|---|
| 0 | 元数据计时、请求 ID、审计事件初始化 | ID false → 503/random_unavailable，无 folder/grant/审计/Send；异常位置保留 |
| 1 | route、placeholder、body 大小/JSON/model、route model | 相同输入下原错误优先级和状态码；重复键及大小边界不变 |
| 2 | load_folder | 仅一次且在早期准入之后；失败仍 folder_unavailable，经 finish |
| 3 | check_configured_access | 原 identity → binding → UTC/expiry/models → placement/scope → resource → grant 顺序 |
| 4 | service、credential、builder、proxy | 原 bearer 限制、host 比较、显式秘密解析及清零作用域；注意 folder 中可能已含秘密 |
| 5 | start audit | false 不 Send；仍进入 finish 追加 terminal 审计，不能压成一次 |
| 6 | Send、合法 head、跨块脱敏 | started 在调用 head_sink 前设置；保留响应限额、原始字节统计、尾部处理和失败丢弃语义 |
| 7 | finish/terminal audit | 未 started 且审计 false 才覆盖为 503；已 started 保留结果；不得重试外发 |

body/model 解析、请求准备、流式响应处理可以提取本文件私有函数/对象；只有存在实际复用消费者才公开新模块。不得将秘密值放进通用阶段 context、追踪日志或落盘的中间产物。清零范围不因移动局部变量、返回结构体或异常退出被缩短；已有字符串副本未全部清零的限制如实说明。

不能把 Native 脱敏替换为 Broker F1 算法来追求“统一”；二者行为与覆盖范围不同。本批不修复或改变其他协议特性，发现安全/兼容问题单独记录具体证据和范围。

## 7. 可读性与可执行边界检查

主要接口附近使用中文短注释记录：职责/原因、输入、输出、依赖、副作用、失败、秘密寿命、测试入口。纯工具函数不用机械填八项表。文档链接到接口，避免把字段定义重复抄到多份手册。人类五分钟阅读路线是目标，不以未经实际观察的“用户已理解”作为测试结果。

增加针对本批文件的窄边界检查（建议 `scripts/checks/native-application-boundaries.mjs`）：

- application 不直接 include ui/host/adapters 或 CredFolderRepository/CredPlatform/NativeEndpoint 实现头，不直接调用 load_folder/load_grants/now_iso8601_utc、WinHTTP、socket、文件流、启动进程；经 environment 调用的同名成员应允许。
- core 自有文件不新增对 application 的 include；新应用用例仅一个定义，旧 execute 仅兼容 adapter 一处定义，旧编排 cpp 不再参加构建。
- 记录单独允许的元数据日志/清零例外，禁止用整目录豁免掩盖新依赖；CMake 确实编入新文件，原目标及测试注册未被删减。
- 用临时合成源树验证至少反向 include、绕过环境直接 I/O、重复实现会被拒绝；现有合法接口和清零/日志例外通过。

检查只证明声明的源码/构建规则，不称为完整 C++ 调用图或链接隔离证明；避免粗糙 substring 将 `environment.load_grants` 判成直接 I/O。行为测试同时验证调用次数、顺序和未执行副作用。复用当前 Node 前提，保留原结构检查范围和全部测试名；可以新增独立边界测试注册。

## 8. P0–P4 待办（20 项）

### P0：基线与交接

- [x] P0.1 接收 OPT-02 回执 §21 的 R8 交付与开放问题，保存当前 HEAD、dirty 状态、相关源字节/摘要、测试注册和根项；本计划的未提交输入也纳入基线，不依赖旧 HEAD 覆盖代码。（证据：[执行回执](../../log/OPT-03-EXECUTION-RECEIPT.md) §3 对应任务、§4–§5。）
- [x] P0.2 对 Native 调用者/测试、CMake、结构登记及包含路径核对影响范围；记录原兼容 API。（证据：[执行回执](../../log/OPT-03-EXECUTION-RECEIPT.md) §3 对应任务、§4–§5。）
- [x] P0.3 在原产品实现运行聚焦 Native/B1/B2 回归并保存原状态码、head/chunk、审计顺序特征结果；失败明确归因，不能算基线 PASS。（证据：[执行回执](../../log/OPT-03-EXECUTION-RECEIPT.md) §3 对应任务、§4–§5。）
- [x] P0.4 在 STATUS 登记本批执行范围；确认共享文件写入按前后批顺序，保留前批所有回执。（证据：[执行回执](../../log/OPT-03-EXECUTION-RECEIPT.md) §3 对应任务、§4–§5。）

### P1：架构事实地图（OPT-03A）

- [x] P1.1 更新唯一模块责任正文：源码职责、真实 include 依赖与 CMake 链接归属分开；当前/目标/过渡例外明确。（证据：[执行回执](../../log/OPT-03-EXECUTION-RECEIPT.md) §3 对应任务、§4–§5。）
- [x] P1.2 完成管理、请求、生命周期三条入口阅读路线；准确展开 Native，其他入口核对现状而不重构。（证据：[执行回执](../../log/OPT-03-EXECUTION-RECEIPT.md) §3 对应任务、§4–§5。）
- [x] P1.3 补数据读写/敏感性地图及模块契约卡，链接代码/测试；开发地图与人类/AI 接入文档各司其职。（证据：[执行回执](../../log/OPT-03-EXECUTION-RECEIPT.md) §3 对应任务、§4–§5。）
- [x] P1.4 登记本批要落地与暂缓的边界，索引仅列直接子项，根项不增加；不把地图规划写成代码现状。（证据：[执行回执](../../log/OPT-03-EXECUTION-RECEIPT.md) §3 对应任务、§4–§5。）

### P2：Native 应用流程（OPT-03B）

- [x] P2.1 新增真实 application 用例及环境契约，旧类型/签名保持；完成单实现迁移和薄兼容适配。（证据：[执行回执](../../log/OPT-03-EXECUTION-RECEIPT.md) §3 对应任务、§4–§5。）
- [x] P2.2 在原读取点接入 folder/UTC/grants 环境，复用 B1，不预读、不改判据/失败顺序。（证据：[执行回执](../../log/OPT-03-EXECUTION-RECEIPT.md) §3 对应任务、§4–§5。）
- [x] P2.3 整理具名阶段及输入输出/副作用注释，保持秘密寿命、start/finish 审计、流式 started/sink/清零行为。（证据：[执行回执](../../log/OPT-03-EXECUTION-RECEIPT.md) §3 对应任务、§4–§5。）
- [x] P2.4 更新 CMake/准确结构登记/源码索引，旧 cpp 不残留重复实现，Native 生产入口与测试共用新用例。（证据：[执行回执](../../log/OPT-03-EXECUTION-RECEIPT.md) §3 对应任务、§4–§5。）

### P3：行为与边界验证

- [x] P3.1 以纯内存 FolderLoad/GrantStore、固定 UTC、假 ID/audit/transport 覆盖允许、身份/binding/grant 拒绝及加载失败；核对 folder/clock/grant 次数与相对顺序。（证据：[执行回执](../../log/OPT-03-EXECUTION-RECEIPT.md) §3 对应任务、§4–§5。）
- [x] P3.2 补副作用短路、callback 异常、start/terminal 审计失败、head/chunk 拒绝/异常、跨块/超限/尾部回归；旧兼容入口和新入口同输入结果一致。（证据：[执行回执](../../log/OPT-03-EXECUTION-RECEIPT.md) §3 对应任务、§4–§5。）
- [x] P3.3 新增窄依赖检查及必要反例测试，证明反向依赖、绕过接口、重复实现会被发现；明确精确过渡例外。（证据：[执行回执](../../log/OPT-03-EXECUTION-RECEIPT.md) §3 对应任务、§4–§5。）
- [x] P3.4 按 §9 构建受影响 Debug 目标，运行 Native/B1/B2 及共享 HTTP 的针对性回归和新增边界反例；重链接 GUI 后至多一次 ui-smoke。保留所有旧测试注册，不默认跑双配置全量、语言/DPI 矩阵或正式 SkipLive；新增影响才扩大检查并说明理由。（证据：[执行回执](../../log/OPT-03-EXECUTION-RECEIPT.md) §3 对应任务、§4–§5。）

### P4：文档与交付

- [x] P4.1 用最终实现重核事实地图与模块契约，旧历史保留；源码导航/配置来源/开发手册只修本批影响。（证据：[执行回执](../../log/OPT-03-EXECUTION-RECEIPT.md) §1、§3、§6–§7。）
- [x] P4.2 更新复选框、STATUS 及单独 OPT-03 执行回执（执行时创建并登记父索引），记录命令/退出码、偏差、未验证项。（证据：[执行回执](../../log/OPT-03-EXECUTION-RECEIPT.md) §1、§3、§6–§7。）
- [x] P4.3 重生成离线页，结构/链接/反例/漂移检查和差异空白检查通过；保全审计确认无未授权文件丢失。（证据：[执行回执](../../log/OPT-03-EXECUTION-RECEIPT.md) §1、§3、§6–§7。）
- [x] P4.4 提供人工审查路线和旧/新行为证据，说明哪些源码边界已建立、哪些链接/平台/存储混合仍保留；按 §9 已授权流程正常 commit/push 到个人 Gitea 工作分支并记录结果，交回设计会话。（证据：[执行回执](../../log/OPT-03-EXECUTION-RECEIPT.md) §7–§8；实施备份 b56dd5d，远端一致。）

## 9. 验收范围与下一批

验收不是“文件变小”：新读者能从源码地图找到 Native 唯一编排入口；规则有唯一实现；假环境能够运行完整用例且不启动 UI/socket或读取真实/临时凭证文件；生产兼容入口继续通过文件/socket 合成测试；依赖检查能拒绝故意加入的越界样例。

本轮改变请求编排及依赖注入，不能仅靠 UI 冒烟验证；也不需要默认重跑无关 UI 矩阵。开工从 CMake/调用者确认测试范围，以现有 `cred_configured_http_tests`（原用例与新增内存用例）、`cred_http_access_policy_tests`、`cred_broker_http_tests` 和实际包含 Native/B1 的测试为核心；先核对注册及覆盖，不凭名称重复执行。Debug 构建上述目标及实际生产消费者（含 CredLedger），必要的 CLI 链接兼容也按引用核对；GUI 重链接后只执行一次 `ctest --preset debug -L ui-smoke --output-on-failure`，不再另跑中文/英文完整流程。

本批新增源码依赖检查及必要反例、结构/链接/生成页漂移检查必须运行。若共用流处理或其他规则实际改变，应增加对应专项；若发现 Release 专属编译/布局风险，再补相应配置检查并记录具体理由。禁止把依赖提取顺便变更业务判据；无新风险不执行双配置全量、正式 SkipLive 或发布 gate。失败保留并定位，不能靠循环跑绿；新构建成功后才运行其二进制。

验证成本按“基线特征 → 修改 → 一次最终针对性回归”安排；新增修改或失败才补相应检查。可复用的旧证据注明版本与覆盖范围，不能称为当前通过。保持私人开发定位与当前 AGENTS 的轻量约定。

用户此前授权的个人 Gitea 开发备份在本批继续执行：核实 remote/工作分支与 upstream，明确暂存本批实现、测试及作为任务输入的本计划/必要索引，保留无关经验库/本机 .gitconfig 等输入；排除秘密、实际配置与 build。正常 commit/push，不强推、merge 或部署。记录 hash、分支及结果；缺少可确认目标或授权工具执行失败如实报告，不伪报备份。回执补记可另做轻量提交，最终 hash 在会话摘要报告，避免自引用；备份不等于正式验收或发布。

没有新增协议、进程、任务、provider 请求、权限或秘密格式。未验证的 live、并发跨文件一致性、持久防重放、OS 隔离、可靠审计和跨仓接收继续开放。已有 root <16、英文代码/中文解释和用户材料保全规则保持。

下一批候选 OPT-03C 在本批复核后设计：Broker HTTP 用例提取，复用已确认同义的 service/policy/transport 契约，保留 HMAC/replay/F1/F2 和错误顺序。管理写入、ProxyRuntime 平台依赖与 Node 运行编排不在本次自动延伸范围。

## 10. 给 Sol 的执行指令

```text
OPT-02 R8 has returned. This is the next sequential task sheet.
Implement docs/design/engineering/CRED-OPT-03-ARCHITECTURE-AND-NATIVE-PLAN.md,
P0-P4 (20 tasks), covering OPT-03A and OPT-03B only.
Read AGENTS.md, the Chinese entry, source map, current STATUS, and this plan.
Capture the actual dirty baseline; preserve all earlier work and receipts.
Keep existing public APIs, targets, tests, authorization, HTTP, audit, revision,
CAS, and exit-code semantics. Introduce one Native application implementation
with explicit folder/UTC/grant dependencies and a thin compatibility adapter.
Keep dependency calls at their original points; do not prefetch, retry, cache,
unify entrypoint policies, or change secret/stream lifetimes.
Document actual source/build dependencies and exact transitional exceptions.
Add in-memory behavior regressions and scoped dependency checks with negatives.
Use affected Debug builds and focused Native/configured-access/HTTP regressions,
including in-memory behavior and dependency-negative tests. After relinking
the GUI, run one ui-smoke only. Do not default to full Debug/Release suites,
separate language/DPI matrices or formal SkipLive. Expand only for actual risk.
Update STATUS, task checkboxes, indexes, the offline guide, and create one
docs/log/OPT-03-EXECUTION-RECEIPT.md with commands, exits, deviations and limits.
Perform the authorized reviewed, scoped personal Gitea commit/push backup;
record hashes, branch and result. Preserve unrelated uncommitted design input.
Keep OPT-02's original ghosting and historical abort/focus issues open;
they are not presumed fixed or blockers for this independent Native scope.
Do not implement OPT-03C, change UI behavior, force push, merge, deploy, read
live secrets, change installed tasks/client homes, or contact providers.
Return a concise Chinese receipt for independent design review.
```

## 11. 本次设计交付检查（非产品执行回执）

本节保留起草时检查。后续 OPT-02 交回已修正所述锚点，2026-11-18 独立检查 structure 与 guide --check 均 exit=0；该历史链接错误不再是当前任务。“等待 R4”已由本计划 v3 的 R8 后交接规则替代。

本会话仅新增本文并登记 engineering/INDEX_3.md。严格 UTF-8 解码通过，20 项未勾选、行尾空白 0、根项 15；本层索引的 git diff --check exit=0。`node scripts/dev/generate-guide.mjs --check` exit=0；本文及工程索引不在当前离线页正文 sources 中，因此本次无需重生成，也未改 Sol 持有的生成文件。

全仓 `node scripts/checks/structure-check.mjs` exit=1，唯一错误来自并行 OPT-02 交付：STATUS 指向 `OPT-02-EXECUTION-RECEIPT.md#10-r1-r3-返工结果`，实际标题为 `10. R1–R3 返工结果`，其中 en dash 与链接中的 ASCII 连字符不同。本文与新索引无报告错误。该链接由 Sol 在其当前文档收尾时修正，并同步离线页后重查；设计会话未改写它正在维护的 STATUS/回执。全仓检查尚不能记为 PASS。

未运行产品构建、CTest、真实桌面/live 或新用例测试，没有启动 OPT-03 实现。写作期间观察到 OPT-02 文档已追加返工结果，本次未独立复核该返工，不能将其转写为本会话的通过结论。共享文件由执行会话完成后续登记。
