# OPT-04 执行回执：核心流程管线化与业务复用

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

日期：2026-11-19。任务来源：[OPT-04 T0–T5](../design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md)（24 项）；当前状态唯一入口：[STATUS](STATUS.md)。交付尺度为 CODE/SYNTHETIC，交回设计复核；备份状态见文末，不能替代验收。

## 1. 基线、范围与保存

实际起点 HEAD 为 `608d131d37124b4a9e9044432e1c6a7601ce200f`。本轮先保存工作树输入、相关文件字节、SHA-256、原 36 项测试注册以及受影响流程基线；本地证据位于 `build/opt-04/baseline.json`、`baseline/`、`commands.jsonl` 和各命令日志。build 是未纳入备份的本地生成材料。

开始时已有 OPT-03 计划、工程索引、guide 两文件、OPT-02 回执、STATUS 的未提交修改，以及未跟踪 OPT-04 计划、设计经验库和 `.gitconfig`。经验库、OPT-02 回执和 OPT-03 计划保留原字节；本批只更新共享索引/STATUS 的当前链接和生成页。`.gitconfig` 只计入根项，不读取、不提交、不删除。根目录开始为 15 项，交付保全结果见末节。旧回执不改写为本轮结果。

产品改动限 Native/Broker/Node 请求、凭证/偏好/gateway 编辑、授权/Git 命令、代理生命周期，以及直接调用者/验证/导航。公开目标 `cred_ui`、`cred_folder_core`、`cred_legacy`、可执行入口和原测试名称保留；新增四项测试后注册数为 40。原始 UI 布局、双语、一级列表/详情和二级编辑继续使用原实现。

## 2. 24 项证据

| 项目 | 实际落点与验收证据 |
|---|---|
| T0.1 | HEAD/dirty/字节与注册基线；本轮重新执行 10 项基线及 Native 特征，保存原开放问题 |
| T0.2 | 本回执第 3–5 节列原/新调用图、阶段、副作用和秘密寿命 |
| T0.3 | 复用现有 evaluator/builder/writer/adapter；按实际范围选择 Debug、领域、Node、异步专项 |
| T1.1 | `CredConfiguredHttpUseCase.cpp` 的 `parse_admission`、`prepare_request`、`NativeResponseState` 是实际生产阶段 |
| T1.2 | 本轮旧/新 78 组 trace 相等；configured HTTP 1353 检查覆盖读取/审计/sink/跨块/限额 |
| T1.3 | Broker 认证序列保留；`inspect_authenticated_http` 形成证据，私有 `BrokerHttpUseCase::Execute` 承接实际 HTTP 阶段 |
| T1.4 | gateway request/authorization/preparation/transport/response 五模块已由生产 server 调用；原 policy/redactor 被复用 |
| T1.5 | Native/Broker 共享限额装配和 ASCII 转换；Broker 多协议共享拒绝/审计投影；来源/模型/授权/秘密边界反例通过 |
| T2.1 | `CredEditorDraft` 单字段/批量转换、草稿差异及身份/写入/刷新结果，不含 HWND |
| T2.2 | Record/Gateway/Preferences 三类编辑实际接入；Controller 使用保存结果恢复所属集合/key；原 writer 不替换 |
| T2.3 | `CredGrantUseCase` 候选/范围/重复检测、AI/Human 确认后重验与唯一 GrantWrite；原 UI 显式确认后才提交 |
| T2.4 | `CredGitUseCase` 确认→Build→冲突确认→Apply；Remove 独立确认且不要求 key；生产 GitHelperUi 注入原 adapter |
| T2.5 | 新 pipeline 行为专项与原编辑/grant writer/Git/工作区专项覆盖取消、失败、CAS、dry-run、切夹与留稿 |
| T3.1 | `CredProxyState` 枚举命令、状态、观察及假时钟转换，无 HWND/backend/平台时钟 |
| T3.2 | ProxyRuntime Begin/Observe/Tick/Stop/rollback 调用该模型，原工作槽、backend 和 mailbox 持有关系保留 |
| T3.3 | 假时钟覆盖 busy/unknown/Stop 失败/接管/部分停止/回滚；原异步多实例/工作槽/晚到邮箱/托盘专项复用 |
| T4.1 | 替代正文移除；逐文件 include/符号登记、Broker 私有信任边界和纯状态模型检查，33 个边界正反例 |
| T4.2 | 第 4–5 节寿命/真实生产消费者表；无通用 Context、runner、自动重试或新旧并行规则 |
| T4.3 | 15/15 流程专项通过；最终变更后 4/4 定向补验通过；最终同屏双语冒烟 1/1 通过 |
| T4.4 | 开发手册 §4 和本回执提供每条入口→阶段→规则→adapter→测试路线 |
| T5.1 | 开发手册、源码/测试/checks/配置所有权导航、STATUS 和任务复选框更新；配置资源及默认值未改 |
| T5.2 | 本回执登记父索引，列真实命令、失败、优化和资源边界；旧历史证据保留 |
| T5.3 | guide 生成/只读漂移检查、结构/链接/反例、无 live 凭证和保全结果见第 7 节 |
| T5.4 | 显式审阅路径、正常 commit/push、分支/hash/远端核对见第 8 节；不强推/合并/部署 |

## 3. 原/新结构与阅读路线

原调用结构：Native adapter → application 单函数正文（编号注释）；Broker adapter 同时承接认证和全部 HTTP 正文；Node server 单文件承接请求到响应；编辑器内转换/写入、权限 UI 内候选/重验、Git UI 内应用流程；ProxyRuntime 内状态判定与后端调度交错。

新源码/运行调用图如下；箭头表示调用或注入后的调用，不表示静态库边界。

```mermaid
flowchart TD
 Native[ConfiguredHttp adapter] --> NA[Native application stages]
 Broker[Broker auth / evidence / grant] --> BA[Private Broker HTTP application stages]
 NA --> Rules[Existing access / service / auth / builder rules]
 BA --> Rules
 NA --> Transport[Injected HTTP transport / audit]
 BA --> Transport
 Node[Node server] --> NR[request → authorization → preparation]
 NR --> NT[transport / response]
 NR --> Policy[Existing model-policy / CLI grant-check]
 NT --> Redactor[Existing Node redactor]
 Editors[Record / Gateway / Preferences] --> Draft[Core field conversion / save result]
 Draft --> Writers[Existing edit / gateway / config writers]
 Permission[Permission UI / Forms] --> Grant[Grant application commands]
 Grant --> GW[Existing planner / validator / GrantWrite]
 GitUI[Git UI explicit confirmation] --> GitApp[Git application commands]
 GitApp --> GitAdapter[Injected Build / Apply / Remove]
 Runtime[ProxyRuntime / tray] --> Model[Core ProxyState transitions]
 Runtime --> Backend[Original async backend / mailbox]
```

CMake 目标图另计：UI/CLI/测试仍链接原混合 `cred_folder_core`（其中编译 application 与 core/adapter），`cred_ui` 仍持有 Win32 展示，原 `cred_grant_policy`、`cred_legacy` 保留；本批未宣称拆出了纯应用静态库或完成 core 全平台隔离。Node 是独立 JS runtime，没有 C++ FFI。边界检查验证本批源码依赖/注册，不是全仓调用图或二进制隔离证明。

| 主流程 | 编排入口 → 实际阶段 → 规则/adapter → 验证 |
|---|---|
| Native | `CredConfiguredHttp.cpp` → `execute_configured_http_use_case` → parse_admission / 原 load、access / prepare_request / start / NativeResponseState / finish → AuthResolver、ServiceApi、注入 transport/audit → `cred_configured_http_tests`、configured access、HTTP policy |
| Broker | `HandleBrokerRequestInternal` → 原 HMAC/run/replay → inspect_authenticated_http / 原 grant → 私有 Execute → validate_http_resource / builder / validate_http_send / execute_buffered_http 或 HandleHttpStream → 原 WinHTTP/audit → broker/auth/http 专项 |
| Node | `cred-gateway.mjs` server → gateway-request → gateway-authorization → gateway-preparation → gateway-transport / gateway-response → 原 policy/redactor/CLI → opencode gateway/adapter、gateway_pipeline_tests |
| 编辑 | Record/Gateway/UserSettings 取值 → convert_editor_value/fields → 原字段/配置验证 → submit_editor_draft → 原各 writer → UI 按 object/written/refresh 更新 → editor pipeline、edit commands、workspace 合成专项 |
| 授权 | PermissionDialog/Forms 意图/预览/确认 → permission_candidates / 范围检查 → issue_reviewed_permission 或 issue_human_permission → 独立 planner/catalog 重验 → 原 issue_grant → Report；撤销/模型收窄 writer 不改 → pipeline/grant_write/editor |
| Git | GitHelperUi 收集/确认 → install_git_helper / remove_git_helper → 原 Build/Apply/Remove adapter → pipeline/Git 合成仓库专项 |
| 生命周期 | ProxyRuntime Begin/Observe/Tick → command_allowed / merge_observation / next_command 等 → 原 backend/ReadTask/mailbox → UI/tray 投影 → pipeline 假时钟与 proxy runtime 专项 |

## 4. 阶段契约与资源寿命

| 阶段 | 输入 / 输出 | 失败与副作用 / 所有权 |
|---|---|---|
| Native 解析/准入 | 原 request/config → 模型、stream 等 admission；`credential_matches_service` 检查当前 credential 关联 | 不 I/O、不缓存 FolderRow；拒绝走原终态 |
| Native 原 load/access | admission + environment → 本次 folder/grants/decision | ID 仍在 try 外；folder/UTC/grants 仍在原读取点和次数；拒绝不 Send |
| Native prepare_request | 本次 load、request、解析结果、借用 credential → 原 built/spec | AuthResolver 可进行领域 I/O；builder、请求头规则与限额仍原顺序；失败保留原错误 |
| Native response | 借用 secret/spec/audit/sinks → 拥有 head/pending tail 的 `NativeResponseState` | 传输一次；start 审计拒绝不发送；sink 前 started=true；保持跨块替换、超限与 finish 异常/覆盖行为 |
| Broker 证据/授权 | 原已签名请求、model/binding、grant store → adapter 私有证据与原 grant 结果 | HMAC/run/replay/F2 优先级不变；不创建公开“已授权=true”输入；Execute 私有并只 friend 原认证序列 |
| Broker resource/build/send | 借用 load/options/request/grant/env → prepared request 与策略结果 | 原 resource type→secret resolver→service API/secret/host/placement/revision→builder→final wire gate 顺序；失败投影原 denial/audit；未过门不 Send |
| Broker buffered/F1 | prepared + 同步借用 transport/clock/audit → 原 JSON/base64 帧与结果 | 原 response 过滤、F1/F2/审计差异保留；不借用异步悬空对象 |
| Node 解析/授权 | req、route、loaders → model 与准入；原 CLI grant-check | body 限额、placeholder、identity/binding/placement/CLI 顺序不合并到 Native/Broker；仍独立 HTTP 错误协议 |
| Node 准备/响应 | 已准入数据 → upstreamUrl/headers/body/directSecret/auth；response handler | proxy 不读取 direct credential secret；transport 持有 Node socket，response 持有原跨块 redactor/背压与审计闭包；失败/取消/关闭沿原路径 |
| 编辑转换/保存 | 同步当前快照 + 字段文本 → 单值/草稿差异；identity+显式 confirmed+validate/write → saved | 纯转换不发消息；失败不暴露部分可保存草稿；取消/验证失败不调用 writer；原 append/revision/CAS 或配置备份替换各自保留；UI 保有失败草稿 |
| 授权提交 | event/options、显式确认和重验回调 → writer result；Human 另返回 validation_code/duplicate_id | UI 最终确认通过后才以 true 调用；取消/重验失败不写；Human 先 reload/validate，再原 displayed_store 重复检查，最后原 writer；未把快照检查改为另一套权限策略 |
| Git 命令 | options、两个确认函数、Build/Apply/Remove 依赖 → stage/cancelled/applied/error | 首次取消不 Build；冲突取消不 Apply；Apply 内再次判定仍权威；Remove 不调用 Build/不要求 key；UI 负责原错误呈现 |
| Proxy 模型/调度 | 状态、busy、枚举命令、观测、显式 timestamp → 新事实、notice、待执行命令 | 纯模型不执行 I/O；调度器持有平台对象；unknown 保留最后 running/owned/confirmed_at；Stop 失败清停止意图，不自动反复 Stop |

Native 旧作用域的顺序为 credential/`Wipe` → built/spec/`WipeHeaders` → 响应局部状态；新阶段维持同一拥有关系，`NativeResponseState` 仅借用秘密和 sinks，退出时先销毁响应状态、再请求头清零 guard、最后 credential 清零 guard。请求准备通过引用填写原对象，不用返回值承载秘密拥有者。原 builder/URL/字符串中未覆盖清零的副本仍是限制，本轮没有声称全面擦除。Native idle cap 保持 5 秒、总 cap 15 秒；Broker idle cap 保持 30 秒。

Broker 的 `SecretZero` 保留在原秘密局部作用域；env 同步借用 proxy/transport 与 audit/ticks，HTTP 请求头的原字符串副本未新增全面清零保证。提取为 application 不代表 AuthResolver 已无 I/O。Node 的字符串由原 GC/runtime 管理，不宣称可可靠清零。

Record/Gateway 使用逐字段同步转换，避免先收集完整秘密文本数组或多保留一份 JSON 快照；字段输入结构仍拥有本次 key/text 字符串，转换同步借用它，临时输入在调用结束销毁，不作可靠清零承诺。敏感空白/掩码仍保留原值，FileContract 动态字段及只读选择仍由原 UI 契约控制。Preferences 批量转换只含原支持类型。保存结果是身份/写入/刷新事实，不跨层发送 WM 消息。

ProxyInstance 继承纯状态事实但保留原 public 成员名和 backend/mailbox 所有权。时钟由 Runtime 提供；销毁、晚到回调处理和页/托盘持有关系未迁移到模型。状态仅表示控制面事实，不能证明 provider 健康。

## 5. 复用前后表与主动优化

| 原重复点 | 唯一实现 | 实际生产消费者 | 保留专用的原因 / 行为证据 |
|---|---|---|---|
| Native/Broker ASCII 小写 | `core/CredText.h::lower_ascii` | Native HTTP、Broker HTTP | 不引入 Unicode/locale 规则；请求专项 |
| Native/Broker transport 限额装配 | `configure_http_transport` | Native prepare_request、Broker Execute | cap 由各入口显式传入，拒绝统一不同 timeout；原限额测试捕获过一次错误并修复 |
| Broker HTTP/Git/mock 拒绝和审计元数据 | `broker_denial` / `broker_audit_event` | HTTP application、非 HTTP adapter | F1、响应、认证仍专用；broker/auth/http 专项 |
| Record/Gateway 字段转换，偏好转换 | `convert_editor_value` / `convert_editor_fields` | Record、Gateway、UserSettings | 各自字段来源/验证器保留；失败草稿、敏感字段、动态值专项 |
| 编辑成功/失败与刷新事实 | `submit_editor_draft` | FolderController、Gateway save、Preferences save | writer 各自拥有 CAS/替换语义；不统一存储格式；UI 编辑专项 |
| AI 候选过滤与确认后范围重验 | `permission_candidates` / `revalidate_ai_permission` | 候选预览、签发重验、模型收窄重验 | 只去掉原 GUI 禁止的 read_secret/modify_resource；原模型/时间窗规则 |
| 授权重复检测与提交顺序 | `find_active_permission` / `issue_reviewed_permission` | AI 列表/签发、Human 提交 | Human catalog 验证和 AI planner 独立；权限/CAS/dry-run 专项 |
| 同一代理事实在多处判定 | `CredProxyState` | Runtime Begin/Observe/Tick、Stop/rollback | 单一生命周期模型，多生产操作调用；不把模型称为多个产品的通用状态机 |
| 已有 model-policy / Node redactor | 原模块继续唯一 | request/authorization 复用 policy，response 消费 redactor | 不重写规则，不以测试作为第二生产消费者 |

Native/Broker 的 parse/prepare/response、五个 Node 模块、Grant/Git 应用用例属于合理阶段或专用用例，单消费者部分不冒称共享。Native 原替换算法、Broker F1 redactor 和 Node redactor 在协议、重叠匹配和错误行为上不同，继续专用；三入口授权次序与错误协议也不统一。替换后的 UI/adapter 重复正文已删除，旧头只兼容导出原 BrokerStream/Git types；没有第二套生产管线。

主动调整包括：把 Broker HTTP 执行入口设为私有，防止新公共应用 API 绕过认证；将 Human 确认后重读/重复检测真正移入应用用例；编辑转换采用单字段借用，避免扩大秘密寿命；Controller 消费保存身份恢复所属对象；新增工作区/异步窄测试入口复用现有行为用例，避免快迭代触发 DPI/尺寸矩阵。

## 6. 实际命令与失败记录

所有结果来自本轮命令。`node build/opt-04/run.cjs <name> <command> <args...>` 保存实际 stdout/stderr、退出码和用时；下表列底层命令，不将历史 PASS 当作当前结果。失败保留日志，按已声明两轮预算定向调查；最后通过后未机械重复全套。

| 日志名 | 实际命令 | 退出码 | 秒 |
|---|---|---:|---:|
| registered-tests | ctest --preset debug -N | 0 | 0.023 |
| baseline-flows | ctest --preset debug --output-on-failure -R ^(cred_configured_http_tests&#124;cred_configured_access_tests&#124;cred_http_access_policy_tests&#124;cred_broker_http_tests&#124;opencode_gateway_tests&#124;opencode_adapter_tests&#124;cred_edit_commands_tests&#124;cred_git_tests&#124;cred_grant_write_tests&#124;cred_workspace_contract_tests)$ | 0 | 13.808 |
| native-before | build/vs/bin/Debug/cred_configured_http_tests.exe  | 0 | 0.875 |
| node-after | ctest --preset debug --output-on-failure -R ^opencode_(gateway&#124;adapter)_tests$ | 8 | 0.979 |
| node-fixed | ctest --preset debug --output-on-failure -R ^opencode_gateway_tests$ | 0 | 1.641 |
| request-build | cmake --build --preset debug --parallel --target cred_configured_http_tests cred_broker_http_tests | 1 | 1.470 |
| request-build-fixed | cmake --build --preset debug --parallel --target cred_configured_http_tests cred_broker_http_tests | 0 | 4.287 |
| request-after | ctest --preset debug --output-on-failure -R ^(cred_configured_http_tests&#124;cred_broker_http_tests)$ | 8 | 5.343 |
| native-after | build/vs/bin/Debug/cred_configured_http_tests.exe  | 1 | 0.885 |
| domain-build | cmake --build --preset debug --parallel --target CredLedger cred_ui_tests cred_workspace_contract_tests cred_configured_http_tests cred_broker_http_tests cred_git_tests cred_grant_write_tests cred_edit_commands_tests | 1 | 2.846 |
| domain-build-fixed | cmake --build --preset debug --parallel --target CredLedger cred_ui_tests cred_workspace_contract_tests cred_configured_http_tests cred_broker_http_tests cred_git_tests cred_grant_write_tests cred_edit_commands_tests | 0 | 12.383 |
| broker-application-build | cmake --build --preset debug --parallel --target cred_broker_http_tests cred_configured_http_tests | 0 | 6.666 |
| pipeline-build | cmake --build --preset debug --parallel --target cred_pipeline_tests cred_ui_tests cred_workspace_contract_tests cred_configured_http_tests cred_broker_http_tests cred_broker_tests cred_broker_auth_tests cred_configured_access_tests cred_http_access_policy_tests cred_git_tests cred_grant_write_tests cred_edit_commands_tests cred | 1 | 0.069 |
| boundaries | node scripts/checks/native-application-boundaries.mjs | 1 | 0.124 |
| gateway-stages | node tests/integration/gateway_pipeline_tests.mjs | 0 | 0.035 |
| pipeline-build-registered | cmake --build --preset debug --parallel --target cred_pipeline_tests cred_ui_tests cred_workspace_contract_tests cred_configured_http_tests cred_broker_http_tests cred_broker_tests cred_broker_auth_tests cred_configured_access_tests cred_http_access_policy_tests cred_git_tests cred_grant_write_tests cred_edit_commands_tests cred | 1 | 4.220 |
| boundary-focused | ctest --preset debug --output-on-failure -R ^native_application_boundar | 0 | 1.814 |
| pipeline-build-final | cmake --build --preset debug --parallel --target cred_pipeline_tests cred_ui_tests cred_workspace_contract_tests cred_configured_http_tests cred_broker_http_tests cred_broker_tests cred_broker_auth_tests cred_configured_access_tests cred_http_access_policy_tests cred_git_tests cred_grant_write_tests cred_edit_commands_tests cred CredLedger | 0 | 24.098 |
| pipeline-behavior | ctest --preset debug --output-on-failure -R ^(cred_pipeline_tests&#124;cred_proxy_runtime_tests&#124;cred_editor_pipeline_tests&#124;cred_configured_http_tests&#124;cred_broker_http_tests&#124;cred_broker_tests&#124;cred_broker_auth_tests&#124;cred_configured_access_tests&#124;cred_http_access_policy_tests&#124;cred_git_tests&#124;cred_grant_write_tests&#124;cred_edit_commands_tests&#124;opencode_gateway_tests&#124;opencode_adapter_tests&#124;gateway_pipeline_tests)$ | 0 | 21.152 |
| final-edit-build | cmake --build --preset debug --parallel --target cred_pipeline_tests cred_workspace_contract_tests cred_ui_tests CredLedger | 0 | 7.829 |
| final-edits | ctest --preset debug --output-on-failure -R ^(cred_pipeline_tests&#124;cred_editor_pipeline_tests&#124;native_application_boundaries&#124;native_application_boundary_tests)$ | 8 | 4.343 |
| native-characteristics | build/vs/bin/Debug/cred_configured_http_tests.exe  | 0 | 0.892 |
| final-pipeline-build | cmake --build --preset debug --parallel --target cred_pipeline_tests cred_workspace_contract_tests cred_ui_tests CredLedger | 1 | 2.198 |
| final-pipeline-build-corrected | cmake --build --preset debug --parallel --target cred_pipeline_tests cred_workspace_contract_tests cred_ui_tests CredLedger | 0 | 3.974 |
| final-pipeline-checks | ctest --preset debug --output-on-failure -R ^(cred_pipeline_tests&#124;cred_editor_pipeline_tests&#124;native_application_boundaries&#124;native_application_boundary_tests)$ | 0 | 6.137 |
| final-ui-smoke | ctest --preset debug -L ui-smoke --output-on-failure | 0 | 0.811 |

Native 前后比较来自 `native-before.log` 与 `native-characteristics.log`，各 78 行 `OPT-03 legacy `，内容逐行相同。本轮两端均为 1353 checks、0 failures；以 LF 连接并附末尾 LF 的 SHA-256 均为 `86579f8f92929d3c687ee9b30aca253a942f2d5a9d197a96ab9fa9e1ff8a16d8`。该规范化不同于旧回执的展示 hash，不借用旧 hash 声称当前通过。比较结果保存在 `build/opt-04/equivalence.json`。

失败归因：Node 初次拆分误将 appendAudit 放到 request 模块，启动失败，移回装配层后原专项通过；首次 C++ 提取残留 http_model 符号、移位 BOM、测试注册模板和旧 duplicate 变量分别造成构建失败，定向修复；Native idle cap 一度误套 Broker 30 秒，被旧用例捕获，恢复 5 秒后 1353 检查全通过。边界 checker 初次未登记新增自有类型，逐项登记后通过；末次 Human 环境的 `FolderLoad()` 回调类型被误识别为平台调用，只给该头精确符号例外，不泛准目录。收尾重复运行接入脚本错误附加文件尾，构建报错；移除唯一重复尾段后定向构建和四项补验通过。这些失败未隐藏，也未通过改变业务预期规避。

15 项流程组合包括 edit commands、Git、grant writer、Broker/base HTTP/auth、configured access/HTTP policy/HTTP、pipeline、proxy runtime、editor pipeline、gateway pipeline、opencode gateway/adapter。新 pipeline 测试覆盖取消/重验/写入短路、身份/CAS/dry-run、Git 冲突和假时钟；边界测试共 33 个正反例。最后四项补验只针对最终编辑/授权与边界改动，原异步代码在通过后没有继续修改。

## 7. 文档、保全与未验证边界

开发手册 §4 更新真实路线，源码/application/core/gateway、测试与 checks 索引按实际深度登记。配置所有权文档只补编辑阶段入口，JSONL/配置默认值、资源、路径发现及 writer 所有权不改变。guide 在 Markdown 更新后再生成，`--check` 仅检查漂移。

| 当前收尾检查 | 实际命令 / 结果 |
|---|---|
| 生成页 | `node scripts/dev/generate-guide.mjs`：退出 0；`node scripts/dev/generate-guide.mjs --check`：退出 0，来源/生成器/模板/输出一致 |
| 结构及链接 | `node scripts/checks/structure-check.mjs`：退出 0，0 errors、59 条历史/外部说明；历史字面路径继续由结构迁移回执解释 |
| 结构反例 | `node tests/integration/structure_checks_tests.mjs`：退出 0，根预算/可选配置/索引/断链/漂移/渲染反例通过，--check 不写输出 |
| 无 live 凭证 | `powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/verify-repo-no-live-creds.ps1`：退出 0，仅允许原合成 examples |
| 空白 | `git -c safe.directory=D:/Projects/cred-ledger diff --check`：退出 0；仅 LF/CRLF 常规提示 |
| 输入保全 | 对基线 2741 文件逐项 SHA-256 核对：2705 未变、36 为明确范围内改动，无额外范围；新增文件另列显式备份清单。OPT-03 计划、OPT-02 回执、设计经验库原字节均相等 |
| 根预算 | 15 项（包含 build、dot items 和未读取 `.gitconfig`），满足 <16；未删除本地用户材料 |

保全清单及显式路径在 `build/opt-04/preservation.json` / `backup-paths.json`。examples、vendor、resources、结构迁移回执及旧历史文件均在逐项核对的未改集合。

备份暂存检查覆盖了新增文件，第一次 `git diff --cached --check` 退出 1，发现 `gateway-request.mjs` 末尾一个多余空行；清理后重新生成 guide，并仅补查暂存空白和生成页/结构，不重复行为测试。

本轮不运行 Release/Debug 全量双配置或正式 SkipLive，不跑分语言、尺寸、DPI、重绘矩阵。验证使用合成 folder/home/repo、假 backend 和本机回环；没有 provider 请求、真实凭证/客户端 home、服务/任务/已安装 helper、ACL 或 live 配置变更。

OPT-02 原始残影、历史 abort/焦点问题仍开放，未被本轮 UI 冒烟改为已修复；详见原 OPT-02 回执。真实桌面持续交互、provider 健康、live 链路和发布集成未验证。原宽 FolderLoad、混合目标、日志/Windows 清零过渡、未全面擦除的字符串副本、跨文件一致性及可靠审计等也未被这次结构优化消除。未发现需在本轮改变业务契约才可完成的独立问题。

## 8. 已授权限定 Gitea 备份

只备份审阅后的 OPT-04 产品/测试/文档路径；排除 build、本地 `.gitconfig`、设计经验库、原 OPT-02 回执与原 OPT-03 计划改动。工程索引若同时包含经验库条目，暂存 blob 仅包含 OPT-04 导航，工作树原文保留。共享 STATUS 和 guide 保留用户输入，并在回执中说明范围。正常 commit/push 到既有个人开发分支，不强推、不合并、不部署；备份结果与合成验收分开报告。

第一次正常提交退出 1，现有 hook 报 `generic-secret tests/integration/gateway_pipeline_tests.mjs:37`。该值是本批新写的请求构建测试字面量 `synthetic-secret`，未读取任何真实来源；改为短测试值 `test` 并对应调整断言，只重跑 Node 阶段专项。未使用 hook 提示的 `--no-verify`，未修改 hook 或配置。

远端：`http://192.0.2.14:3000/player/cred-ledger.git`；分支：`fix/round29-gateway-security-20261115`。备份前 `ls-remote` 为基线 `608d131d37124b4a9e9044432e1c6a7601ce200f`。审阅 59 条显式暂存路径（完整清单/差异在本地 `backup-paths.json` / `staged.diff`），`git diff --cached --check` 修正 EOF 后退出 0。

实施提交 **`f0629c09f6fd59e4dafe9c668d7851e4ad19e7df`**，正常提交与 push 均退出 0；随后 `ls-remote` 退出 0，与本地 HEAD 完全一致。作者通过本次 `git -c user.name/user.email` 设置；safe.directory 仅传给当前 Git/hook 进程，没有配置文件写入，原 hook 正常执行。

本回执、STATUS 与 guide 的备份结果收尾另用一个仅四文档路径的正常提交，不重复产品构建/行为测试。自引用的收尾提交 hash 由 Git 记录和最终交付答复给出，避免为写入自身 hash 无限生成提交；最终远端核对日志仍保存在本地命令证据中。

| 收尾日志 | 实际底层命令 / 参数 | 退出码 | 秒 |
|---|---|---:|---:|
| guide-generate | node scripts/dev/generate-guide.mjs | 0 | 0.094 |
| guide-check | node scripts/dev/generate-guide.mjs --check | 0 | 0.098 |
| structure | node scripts/checks/structure-check.mjs | 0 | 0.185 |
| no-live-creds | powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/verify-repo-no-live-creds.ps1 | 0 | 0.377 |
| structure-negative | node tests/integration/structure_checks_tests.mjs | 0 | 0.768 |
| backup-remote-before | git -c safe.directory=D:/Projects/cred-ledger ls-remote origin refs/heads/fix/round29-gateway-security-20261115 | 0 | 0.680 |
| guide-after-whitespace | node scripts/dev/generate-guide.mjs | 0 | 0.091 |
| pre-backup-guide-check | node scripts/dev/generate-guide.mjs --check | 0 | 0.093 |
| pre-backup-structure | node scripts/checks/structure-check.mjs | 0 | 0.171 |
| backup-implementation-commit | node build/opt-04/commit-backup.cjs "Implement OPT-04 pipelines and shared production logic" | 1 | 0.808 |
| gateway-fixture-hook-fix | node tests/integration/gateway_pipeline_tests.mjs | 0 | 0.034 |
| backup-implementation-commit-fixed | node build/opt-04/commit-backup.cjs "Implement OPT-04 pipelines and shared production logic" | 0 | 0.848 |
| backup-implementation-push | git -c safe.directory=D:/Projects/cred-ledger push origin HEAD:refs/heads/fix/round29-gateway-security-20261115 | 0 | 1.171 |
| backup-implementation-remote | git -c safe.directory=D:/Projects/cred-ledger ls-remote origin refs/heads/fix/round29-gateway-security-20261115 | 0 | 0.667 |

## 9. 用户要求后的继续精简

本节是原 24 项交付后的追加结果，起点为 `4c8291b3c87b1c65dad8bb6ad5bb36875f326f03`。用户明确指出尚未发布，无需为了内部旧接口保留重复实现；核心应远小于 10,000 行。该要求覆盖原任务书保留内部兼容接口的限制。现有功能数量和代码体积不能反过来证明需求必要，也不能将 AI 自行加入的复杂度视为已经审阅的产品要求。

### 9.1 判断与统一方向

参考 `Novrl_AI/src/pipeline` 的价值是可直接阅读的阶段顺序、明确输入输出及共享模块。它本身也包含分支、循环与多条管线，不能据此要求 CredLedger 增加相同层数或框架。本次统计参考目录有 12,270 行 Python 物理源码，且仍调用目录外模块；这个数只说明统计口径，不能为本项目体积辩护。当前差距集中在 CLI 同时承担多组功能、FolderModel 混合读写与展示、旧 ledger/Python 与当前凭证夹路径并存，以及各入口仍有独立的业务装配。不能给出未经定义的“达到参考设计百分之几”。

统一方向是入口 → 校验/授权 → 准备 → 执行 → 结果，各入口调用相同的数据读取、字段转换、授权判定、请求构建和写入模块。阶段不必对应新类或新文件，异步等待也不构成额外引擎的理由。只有实际输入、协议或副作用不同的部分保留明确分支。

用户接受简单定时重读方案，例如每秒调用现有读取模块更新快照；无需先设计缓存失效框架。当前实现仍按请求重读 folder/grants，本次未改为启动后永久缓存，也未添加轮询线程。授权的实际作用是阻止未许可的凭证使用；审计的作用是记录尝试与执行结果。具体规则和失败策略应以已确认契约为准，不能以“安全必要”为名无限增加策略、状态或记录层。本次保持既有校验与审计结果，清理其周围的重复实现。

### 9.2 已删除与实际共享

| 原重复或预留 | 当前实现 / 生产消费者 |
|---|---|
| Native 旧 core 头、转发 adapter、重复配置与结果、逐字段映射 | 删除两文件；`CredConfiguredHttpUseCase.h` 持有唯一入口与类型，`CredNativeRequest.cpp` 直接装配依赖，Native 配置仅扩展端口与审计路径 |
| 三个编辑器的旧重载及 WithSave 接口 | 每个编辑器仅保留一个显式保存回调接口；更新控制器、权限编辑与测试调用 |
| migrate_folder 的旧 bool 重载 | 仅保留明确的 FolderMigrationOptions；直接调用者已更新；本次未删除迁移功能本身 |
| 两处授权比较的 JSON 字段剔除 | `permission_binding` 同时服务同权限判定与天花板范围判定 |
| 七份集合查找、两份当前记录查找 | 现有 FolderModel 的 `find_folder_file` 被绑定规划、实体写入、迁移、引用验证、service、Broker 与 BrokerAuth 使用；`find_current_row` 被绑定规划与 Broker 使用。查询只消费快照，不读盘、不混入 active/歧义规则 |
| 重复 UTC 转发、相同设备 active 谓词 | grant 解析与判定直接使用已有 UTC 模块；实体写入复用 ActiveState |
| 未使用的 AppContext.gateway_config / keys_dir、Repository.Folder | 无生产消费者，删除预留成员和访问接口；更新原基础测试 |

边界检查新增拒绝重新引入 Native 两个兼容文件的规则，反例总数由 33 调整为 34。删除 API 的测试不再比较两个长期并存的生产入口，而是以磁盘/内存数据源调用同一生产用例，保留原 78 组特征与失败路径断言。快照查询测试覆盖不存在集合/记录、空集合指针、墓碑跳过以及首个匹配，不把 active 或唯一性规则偷偷并入公共读取模块。

### 9.3 规模与尚未达成的目标

统计命令为 `node scripts/dev/source-metrics.mjs`。仅统计自有 `src/**/*.{cpp,h,mjs,py}`，排除 vendor、测试、工具及其他资源；物理行包含注释，目录分类不能替代功能审查。

| 范围 | 追加优化前 | 追加优化后 |
|---|---:|---:|
| application + core | 11,501 | 11,413 |
| adapters（含 gateway） | 4,249 | 4,204 |
| UI | 9,366 | 9,342 |
| host | 3,527 | 3,527 |
| legacy | 5,462 | 5,462 |
| 自有产品源码总计（含 4 行资源头） | 34,109 | 33,952 |

这次净减 157 行、删除两文件，是已验证的局部精简；application/core 仍有 11,413 行，**远小于 10,000 行的用户目标尚未达成**。Native 类型从 core 移到 application 不计作业务削减；也没有把代码挪到 adapters 或压缩书写来制造达标。

下一轮应优先按功能检查大块重复，而非继续加抽象。已核实的审阅范围：旧 ledger/Value Store 与 Python 实现共 5,462 行；CLI 3,297 行混有旧/新管理、grant、Git/SSH 和代理命令；v2→v3 迁移原有 693 行；EntityWrite 原有 1,465 行。它们是待精简候选，不能仅凭文件名认定整个功能均由 AI 擅自增加。本次已删除确认无用的内部兼容层，没有冒称上述大块功能已经收缩。

### 9.4 本次验证、失败与保全

实际命令、退出码及完整日志保存在 `build/pipeline-simplification/commands.jsonl` 和同目录日志。前一批 24 项的结果保留在 §6–8，不充作本次验证。

初次受影响 Debug 构建 exit=1：合并 Native 契约头暴露 `cred::Error` 后，与 endpoint 的私有 Error 函数冲突；将私有函数改名 SendError 后原目标构建 exit=0。原八项受影响专项 8/8、边界 34 案例以及一次同屏双语 ui-smoke 1/1 通过。Native 优化前后均为 1,353 checks、0 failures；78 行 trace 完全相等，LF 规范化 SHA-256 均为 `86579f8f92929d3c687ee9b30aca253a942f2d5a9d197a96ab9fa9e1ff8a16d8`。

继续合并快照查询后，shared-build exit=1：误写不存在的 cred_service_api_tests 目标，之前 GUI/CLI 和基础、绑定、实体写入、引用验证目标已成功。核对实际注册后改用 cred_v3_migration_tests 及现有领域目标，shared-build-corrected exit=0；最后合并同义设备谓词后，final-entity-build exit=0。失败现场保留，构建修正预算为两次，不借机扩大成全量矩阵。

最终 `shared-tests` 为 16/16 PASS，13.48s，exit=0：cred_foundation_tests、cred_ai_bindings_tests、cred_entity_write_tests、cred_placement_write_tests、cred_folder_validation_tests、cred_v3_migration_tests、cred_grants_tests、cred_grant_policy_tests、cred_broker_tests、cred_broker_auth_tests、cred_broker_http_tests、cred_configured_http_tests、cred_pipeline_tests、cred_tests、native_application_boundaries、native_application_boundary_tests。仅重建受影响 Debug 目标；本次没有运行全量双配置、分语言/DPI 矩阵或正式 SkipLive。原 OPT-02 开放项与真实桌面/live 边界仍见 STATUS。

关键执行命令（完整参数亦保存在 commands.jsonl）：

```powershell
cmake --build --preset debug --parallel --target CredLedger cred cred_ui_tests cred_workspace_contract_tests cred_pipeline_tests cred_configured_http_tests cred_broker_http_tests cred_tests
cmake --build --preset debug --parallel --target CredLedger cred cred_foundation_tests cred_ai_bindings_tests cred_entity_write_tests cred_folder_validation_tests cred_service_api_tests cred_folder_migrate_v3_tests cred_grants_tests cred_grant_policy_tests cred_broker_tests cred_broker_auth_tests cred_broker_http_tests cred_configured_http_tests cred_pipeline_tests cred_tests
cmake --build --preset debug --parallel --target cred_v3_migration_tests cred_grants_tests cred_grant_policy_tests cred_broker_tests cred_broker_auth_tests cred_broker_http_tests cred_configured_http_tests cred_pipeline_tests cred_tests cred_placement_write_tests cred_ui_tests cred_workspace_contract_tests
cmake --build --preset debug --parallel --target cred_entity_write_tests cred_placement_write_tests
ctest --preset debug --output-on-failure -R "^(cred_foundation_tests|cred_ai_bindings_tests|cred_entity_write_tests|cred_placement_write_tests|cred_folder_validation_tests|cred_v3_migration_tests|cred_grants_tests|cred_grant_policy_tests|cred_broker_tests|cred_broker_auth_tests|cred_broker_http_tests|cred_configured_http_tests|cred_pipeline_tests|cred_tests|native_application_boundaries|native_application_boundary_tests)$"
ctest --preset debug -L ui-smoke --output-on-failure
build/vs/bin/Debug/cred_configured_http_tests.exe
```

上述第二条包含不存在的两个目标，是保留的失败命令，不是可复制的构建建议；实际在第一个不存在的目标处停止。第一条修正命名冲突后、第三/四条以及测试/冒烟/特征命令均 exit=0。最终再次捕获 Native 特征仍为 1,353 checks、0 failures，78 行与本节起点逐字相等。

| 收尾检查 | 本次实际命令 / 结果 |
|---|---|
| 生成页 | `node scripts/dev/generate-guide.mjs`、`node scripts/dev/generate-guide.mjs --check` 均 exit=0 |
| 结构/链接 | `node scripts/checks/structure-check.mjs` exit=0，0 errors、59 历史/外部说明 |
| 无 live 凭证 | `powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/verify-repo-no-live-creds.ps1` exit=0 |
| 空白 | `git -c safe.directory=D:/Projects/cred-ledger diff --check` exit=0 |
| 字节保全 | 核对追加起点 2,764 文件：2,713 未变、51 属明确范围，0 范围外改动；新增规模工具另列备份清单 |
| 原输入与根项 | 原 OPT-03 计划、工程索引、OPT-02 回执、经验库字节未变；根项 15；未读取/暂存/删除本地 `.gitconfig` |

### 9.5 追加限定备份

沿用用户对本批限定个人 Gitea 备份的授权，仅正常提交已审阅的显式路径。清单与暂存差异保存于 `build/pipeline-simplification/backup-paths.json` / `staged.diff`；原用户输入、配置、秘密与 build 不进入备份。工程索引本次无须改变，保留其原未提交内容。远端和开发分支同 §8；不强推、不合并、不部署。实施提交 `34f6226a7d7aae36a3ddb5d201bb87e2f260b55c`，正常 commit、push 及 ls-remote 均 exit=0，远端与本地 HEAD 完全一致。备份前远端为追加起点 `4c8291b3c87b1c65dad8bb6ad5bb36875f326f03`；暂存 52 条明确路径，cached diff --check exit=0，正常 hook 通过。备份成功独立于产品验收，精简目标仍未完成。


备份结果收尾仅更新本回执、STATUS 与重新生成的 guide 两文件；正常提交/推送同一开发分支，不重复产品测试。该收尾提交的 hash 由 Git 记录和最终交付给出，避免文档自引用提交 hash 产生循环。底层命令为 `node build/opt-04/commit-backup.cjs "Simplify OPT-04 production APIs and share folder queries"`、`git -c safe.directory=D:/Projects/cred-ledger push origin HEAD:refs/heads/fix/round29-gateway-security-20261115` 及同前缀 `ls-remote origin refs/heads/fix/round29-gateway-security-20261115`；日志均在本节证据目录。

## 10. 四功能规模与删除审计

本节回应用户继续统一管线、统计四功能行数并列出额外能力供审计的要求。起点 HEAD 为 `1ca6483781b15b7e6fed82c99bccaf6d879bbadf`。核心功能按当前首页确定为凭证管理、权限管理、凭证代理、Git 助手；项目总览原先将六种能力称为“六个核心功能”的口径已纠正。现有额外能力不因被写入旧文档就自动成为用户需求；源码能证实其存在与调用，不能仅凭提交作者或当前代码推定用户曾授权或审阅。

### 10.1 距离目标与管线原则

只读对照用户指定的 `Novrl_AI/src/pipeline/续写循环.py`：其 `continue_one_chapter` 直接调用既有 L5 generate → L6 polish → L7 audit_review_repair，主入口顺序可读，阶段复用已有实现，确认状态显式返回。CredLedger 本批各用例已具备阶段入口，但整体仍有下面列出的多套路径；尚不能把局部拆分称为同等精简。两者业务不同，不以文件名或行数比例给出虚假的完成百分比。

入口可以统一为接收意图 → 校验/授权 → 准备 → 执行 → 结果；读取、写入、HTTP、Git、启停应复用相同职责的模块，普通分支和异步等待不需要额外通用引擎。Git 仓库配置本身也可以是一条安装/移除管线；代理启动加载 JSONL 是一次初始化，之后的操作消费数据模块。简单每秒重读并替换快照可以满足用户提出的刷新方案，无需自动增加订阅系统、增量失效或版本协议。

当前尚未成为统一最小实现：Native、Broker、Node 各自编排，旧 ledger/Python 仍并存，CLI 混合 38 个 command 函数；JSONL 仍按请求读取，本轮未实现“启动加载、定时更新缓存”。四个首页入口也不等于四个各自只有一条顺序线的函数：创建/更新/删除、签发/撤销等用户操作可以共用一条有明确分支的业务管线。真正的差距是还维护多套运行路径、数据时代和超出最小范围的选项，不是阶段名称不够多。

本轮继续做了实际合并：凭证创建/更新只准备一次相同字段；四个生产模块共享 field_strings；JSONL 更新/删除/恢复共用 append_revision_unlocked 的 key 校验 → CAS → 修订准备 → 追加，保留恢复旧修订的原行为。没有引入 PipelineRunner 或新框架。当前相对本轮起点净减产品源码 101 行；加上 §9 的清理，累计净减 258 行，不能将此描述为大规模功能收缩。

10,000 行作为这四项最小业务加共享模块的预算是合理约束；“采用管线后必然少于某个行数”不是可证明的理论。当前超额应通过删除多余能力和重复实现解决，不能用重新归类、挪目录或压成一行达标，也不能通过删掉所需校验来凑数字。

### 10.2 可复算的当前行数

运行 `node scripts/dev/source-metrics.mjs --features`。每个文件按主要模块职责唯一归属；文件内有多个能力的，归属数包含这些扩展，不伪称“纯最小功能行数”。共享模块、混合 CLI、旧系统单列，不平均分摊、不重复相加。物理行包含注释；非空行也包含注释。逐文件清单由同一命令输出。

| 功能 | 专属 application/core 物理行 | 对应非空行 | 专属 UI 物理行 | 专属 adapters 物理行 |
|---|---:|---:|---:|---:|
| 凭证管理 | 2,552 | 2,391 | 2,945 | 0 |
| 权限管理 | 2,600 | 2,390 | 1,939 | 0 |
| 凭证代理 | 2,359 | 2,238 | 1,357 | 2,828 |
| Git 助手 | 121 | 108 | 475 | 501 |
| 四项专属合计 | 7,632 | 7,127 | 6,716 | 3,329 |
| 共享模块（另计） | 2,975 | 2,714 | 2,626 | 464 |
| v2→v3 迁移（另计） | 720 | 659 | 0 | 0 |

application/core 合计 **11,327 行**，其中四功能专属加共享为 **10,607 行**，迁移另有 720 行。即使去掉独立迁移，距离严格小于 10,000 的业务预算仍需至少减少 608 行；本次不宣称已经达标。UI 与 CLI 也属于自有实现，若用户的一万行预算包含它们，必须同时削减其重复流程与额外能力，不能仅引用 application/core 数字。

同前口径 `cpp/h/mjs/py`：**33,851 行**（非空 31,571），其中 adapters 4,189、UI 9,342、host 3,527、legacy 5,462、资源头 4。另有实际编译的双语目录 `UiLocaleCatalog.inc` **546 行**、资源脚本 **11 行**；之前的总数漏计这两种扩展，这里补列。自有产品源文件完整合计 **34,408 行**；排除 adapters 后 **30,219 行**，仍包含 UI、host、legacy。第三方、测试、工具与文档均不计入这些产品行数。

### 10.3 删除审计候选（尚未删除）

下表是用户要审阅的范围，而不是宣称其中每项都未经授权。数字为**关联文件物理行 / 其中 application/core 行**，不是预计净减量；模块内仍可能有必要逻辑，行数不能直接相加成“可删总量”。候选不改变本轮实际功能；用户可按 ID 选择删除、保留或收窄。

| ID | 当前附带能力 | 关联文件 / 核心行 | 建议审阅方向 | 删除影响与源码入口 |
|---|---|---:|---|---|
| A01 | 旧 ledger、本机 Value Store 和独立 Python 实现 | 5462 / 0 | 建议优先删除旧产品路径 | 失去 --root 旧台账、set/unset/exec、旧 helper；当前 JSONL GUI 不直接链接 cred_legacy。仍须移除 CLI 分派与对应测试引用，不能只删目录。 入口：`src/legacy/cred.py`（已删除） |
| A02 | 旧凭证夹 v2→v3 迁移 | 720 / 720 | 未发布且无需旧数据时建议删除 | 失去 index/accounts/presence 到 v3 的导入；另有 FolderModel 内 envelope 迁移，需一并审阅。 入口：`src/core/CredFolderMigrateV3.cpp`（已删除） |
| A03 | Node gateway 与 Native 双后端 | 825 / 0 | 建议保留一个，需选定协议能力 | 本行是 Node 侧文件；删除后失去 Node direct/proxy 路由和 Node 运行控制。Native 当前只支持 Responses，不能假称所有 Node 接入已可直接替代。 入口：[cred-gateway.mjs](../../src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs) |
| A04 | 通用 Broker、命名管道/HMAC run 认证及 mock/Git/HTTP 操作 | 2120 / 519 | 若只需要凭证 HTTP 代理，建议删除通用执行面 | 失去 broker-serve/sign/call、mock.echo/status、git.ls_remote 与通用 http.request；Node 使用 CLI grant-check，不依赖 Broker 进程。Native 仍借用 BrokerAuth 随机数工具，须先提取该已用工具。 入口：[CredBrokerHttpUseCase.cpp](../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp) |
| A05 | placement：设备别名、usable_on/backup_only、机器可用性 | 177 / 177 | 审查是否确有多设备分布需求 | 取消后需同步简化代理授权、Git/SSH 读取、候选规划与 placement-upsert；本行只是 placement 规则模块，不含这些调用点。 入口：[CredPlacements.cpp](../../src/pipeline/L3_2-Permissions/L4_2_1-Placements.cpp) |
| A06 | 授权前 route 需求录入与可用性预检 | 127 / 56 | 可删除辅助流程，保留请求时实际授权 | 失去签发前后 scope 预检提示；实际代理运行时仍执行授权。 入口：[CredRouteReadiness.cpp](../../src/pipeline/L3_2-Permissions/L4_2_1-RouteReadiness.cpp) |
| A07 | 网络端点管理、SSH key 导出/目录管理和 CLI | 1374 / 375 | 不需要 SSH/网络管理时建议整项删除 | 失去网络端点窗口、folder-ssh/folder-keys 与 SSH 材料操作；不能因此删除 Git HTTP 凭证接入。 入口：[CredNetworkView.cpp](../../src/pipeline/L2-Common/L2_1-NetworkView.cpp) |
| A08 | 审计查询、过滤分页和导出/导出备份 | 350 / 206 | 可删查看/导出产品能力，保留审计追加 | 失去审计查看窗口与文件导出；FolderAudit 的核心记录模块不在本行删除范围。 入口：[CredAuditView.cpp](../../src/pipeline/L2-Common/L2_1-AuditView.cpp) |
| A09 | 20 条元数据 Undo 历史 | 115 / 115 | 只需直接保存时建议删除 Undo | 失去 name/note/tags/category 撤销；EditCommands::Edit 仍是当前普通编辑入口，需要替换为现有 writer，不能连普通保存一起删。 入口：[CredEditCommands.cpp](../../src/pipeline/L2-Common/L2_1-EditCommands.cpp) |
| A10 | 另一路运行 JSONL 日志与性能计时 | 325 / 325 | 不需要诊断日志时建议删除 | 失去 cred.log.jsonl 与 ScopedLogTimer；这与业务审计是两条独立机制。 入口：[CredLog.cpp](../../src/pipeline/L2-Common/L2_2-Log.cpp) |
| A11 | 按 AI binding/profile/设备/placement 自动规划候选授权 | 413 / 413 | 只需显式选择凭证/权限时可简化 | 失去 full/manage/use_only 自动候选与批量规划；保留 grant evaluator/writer；权限 UI 和 ai-plan 需改成简单选择流程。 入口：[CredAiBindings.cpp](../../src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp) |
| A12 | 多种专用 upsert、placement 写入和 auth_key 轮换 | 1560 / 1560 | 裁掉不用的分支，基础凭证编辑保留 | 模块中还含 allow_missing_service、allow_private_network、verify_store、allow_inactive_credential、allow_unknown_store_kind、skip_existing、独立备份回滚等选项；1,560 行不是全部可删，需按命令/选项审计。 入口：[CredEntityWrite.cpp](../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp) |
| A13 | 通用 grant 资源/动作/环境/制品摘要/离线 TTL/proof 形状 | 1211 / 1211 | 建议只保留实际使用的凭证权限规则 | 可审阅 device/app/game、read_metadata/modify_grant 等动作、environment/artifact_digest/offline_ttl_seconds 及 proof 预留；proof 目前只验形状并未验签。本行同时包含必需的签发/撤销/到期等规则，不能整体删除。 入口：[CredGrantEvaluation.cpp](../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp) |
| A14 | 代码内写死的 host 白名单和机器特例 | 63 / 63 | 建议改为唯一已确认的仓库规则 | 保留 Git 助手所需目标范围，审查多个历史 host 和 host-a/GitHub 特例是否仍需要；不在此轮改变实际授权。 入口：[CredHostPolicy.cpp](../../src/pipeline/L3_4-Git/L4_4_1-HostPolicy.cpp) |
| A15 | 通用服务 API 编辑器：五种认证、任意方法/路径/头、base64 body | 1487 / 939 | 只需固定 API 转发时建议收窄 | 可裁剪 bearer 以外的 header/query/basic/none、通用请求策略与编辑字段；固定模型接口仍需正确的地址、凭证注入、响应与流处理。 入口：[CredServiceApi.cpp](../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp) |
| A16 | 多代理实例、双后端、多托盘、接管和后台驻留 | 728 / 0 | 若只要单实例代理可大幅简化 | 本行包含共享主窗口，728 行不能整体删除；应只移除多实例/多托盘/接管分支，保留正常启停及窗口状态。 入口：[AiAccessTray.cpp](../../src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.cpp) |
| A17 | 旧/新混合 CLI 与批量命令入口 | 3,297 / 0 | 保留实际消费者需要的少量命令，移除旧 CLI 产品与多余选项 | Node 实际调用 grant-check，Git helper 实际调用 folder-git-credential，不能整删 cred.exe；[CredCli.cpp](../../src/pipeline/L0-Pre/L0-Cli.cpp) 的 38 个 command 函数见下表。 |

优先审阅 A01、A02、A03、A04、A07，它们是旧实现、并行运行面或外围产品能力；随后审阅 A05/A11/A12/A13/A15 的数据与选项范围。A08/A09/A10/A16 属体验或运维取舍，不应为了凑行数一律删掉。必需的凭证读取/编辑、已选权限检查、审计追加与 HTTP 错误处理不被打包成“额外功能”。

特别是 A13 的 proof 只是未落地验签的字段形状检查，不应把未来签名体系当作现阶段已需要的功能；A10 是诊断日志，不等于业务审计；A03/A04 是独立入口选择，不是把同一规则“拆阶段”就能自动消失的代码。

### 10.4 CLI 逐命令审计

以下物理行按已审阅函数外层边界计数，不包含共用参数解析、帮助文本、模板 helper 和 main 分派，因此总和不等于 3,297 行。18 个旧命令函数本体合计 913 行，尚不含它们的旧 entity/ledger helper。完整边界和候选文件列表保存于本地 `build/opt04-feature-audit/audit-data.json`。

| 命令函数 | 物理行 |
|---|---:|
| [command_list_folder](../../src/pipeline/L0-Pre/L0-Cli.cpp#L392) | 80 |
| [command_list](../../src/pipeline/L0-Pre/L0-Cli.cpp#L473) | 111 |
| [command_identity_action](../../src/pipeline/L0-Pre/L0-Cli.cpp#L794) | 13 |
| [command_device_action](../../src/pipeline/L0-Pre/L0-Cli.cpp#L808) | 13 |
| [command_app_action](../../src/pipeline/L0-Pre/L0-Cli.cpp#L822) | 11 |
| [command_account_action](../../src/pipeline/L0-Pre/L0-Cli.cpp#L834) | 13 |
| [command_credential_action](../../src/pipeline/L0-Pre/L0-Cli.cpp#L848) | 94 |
| [command_identity_list](../../src/pipeline/L0-Pre/L0-Cli.cpp#L943) | 39 |
| [command_device_list](../../src/pipeline/L0-Pre/L0-Cli.cpp#L983) | 39 |
| [command_app_list](../../src/pipeline/L0-Pre/L0-Cli.cpp#L1023) | 37 |
| [command_account_list](../../src/pipeline/L0-Pre/L0-Cli.cpp#L1061) | 41 |
| [command_migrate](../../src/pipeline/L0-Pre/L0-Cli.cpp#L1103) | 39 |
| [command_add](../../src/pipeline/L0-Pre/L0-Cli.cpp#L1143) | 88 |
| [command_presence](../../src/pipeline/L0-Pre/L0-Cli.cpp#L1232) | 85 |
| [command_folder_migrate](../../src/pipeline/L0-Pre/L0-Cli.cpp#L1332) | 31 |
| [command_folder_migrate_v3](../../src/pipeline/L0-Pre/L0-Cli.cpp#L1364) | 31 |
| [command_grant_check](../../src/pipeline/L0-Pre/L0-Cli.cpp#L1418) | 77 |
| [command_grant_issue](../../src/pipeline/L0-Pre/L0-Cli.cpp#L1547) | 32 |
| [command_grant_revoke](../../src/pipeline/L0-Pre/L0-Cli.cpp#L1580) | 30 |
| [command_placement_check](../../src/pipeline/L0-Pre/L0-Cli.cpp#L1624) | 43 |
| [command_broker_serve](../../src/pipeline/L0-Pre/L0-Cli.cpp#L1693) | 196 |
| [command_broker_call](../../src/pipeline/L0-Pre/L0-Cli.cpp#L1990) | 68 |
| [command_broker_sign](../../src/pipeline/L0-Pre/L0-Cli.cpp#L2059) | 114 |
| [command_credential_upsert](../../src/pipeline/L0-Pre/L0-Cli.cpp#L2351) | 75 |
| [command_service_upsert](../../src/pipeline/L0-Pre/L0-Cli.cpp#L2427) | 47 |
| [command_ai_auth_key](../../src/pipeline/L0-Pre/L0-Cli.cpp#L2475) | 40 |
| [command_placement_upsert](../../src/pipeline/L0-Pre/L0-Cli.cpp#L2575) | 84 |
| [command_ai_plan](../../src/pipeline/L0-Pre/L0-Cli.cpp#L2660) | 67 |
| [command_folder_check](../../src/pipeline/L0-Pre/L0-Cli.cpp#L2728) | 42 |
| [command_init](../../src/pipeline/L0-Pre/L0-Cli.cpp#L2771) | 50 |
| [command_set](../../src/pipeline/L0-Pre/L0-Cli.cpp#L2822) | 90 |
| [command_unset](../../src/pipeline/L0-Pre/L0-Cli.cpp#L2913) | 29 |
| [command_exec](../../src/pipeline/L0-Pre/L0-Cli.cpp#L2943) | 68 |
| [command_git_credential](../../src/pipeline/L0-Pre/L0-Cli.cpp#L3012) | 53 |
| [command_folder_git_credential](../../src/pipeline/L0-Pre/L0-Cli.cpp#L3066) | 20 |
| [command_folder_ssh](../../src/pipeline/L0-Pre/L0-Cli.cpp#L3087) | 17 |
| [command_folder_keys](../../src/pipeline/L0-Pre/L0-Cli.cpp#L3105) | 4 |
| [command_folder_git_config](../../src/pipeline/L0-Pre/L0-Cli.cpp#L3110) | 68 |

### 10.5 当前验证与交付边界

本轮证据目录为 `build/opt04-feature-audit/`，保留基线、逐命令退出码、测试日志和规模 JSON。当前代码/测试已完成，审计候选未删除；不改变可见 UI、授权、审计、修订/CAS、HTTP 或退出码契约。此轮没有添加缓存框架、功能开关、部署或 provider 请求。当前结果如下（本轮各构建与测试均 exit=0，无构建/测试失败重跑）：

| 日志名 | 实际命令 | 退出码 | 秒 |
|---|---|---:|---:|
| affected-build | `cmake --build --preset debug --parallel --target CredLedger cred cred_foundation_tests cred_entity_write_tests cred_placement_write_tests cred_ai_bindings_tests cred_broker_auth_tests cred_broker_http_tests cred_configured_http_tests cred_ui_tests` | 0 | 30.627 |
| affected-tests | `ctest --preset debug --output-on-failure -R ^(cred_foundation_tests&#124;cred_entity_write_tests&#124;cred_placement_write_tests&#124;cred_ai_bindings_tests&#124;cred_broker_auth_tests&#124;cred_broker_http_tests&#124;cred_configured_http_tests&#124;native_application_boundaries&#124;native_application_boundary_tests)$` | 0 | 9.012 |
| native-traces | `build/vs/bin/Debug/cred_configured_http_tests.exe` | 0 | 0.880 |
| revision-build | `cmake --build --preset debug --parallel --target CredLedger cred cred_tests cred_edit_commands_tests cred_foundation_tests cred_entity_write_tests cred_placement_write_tests` | 0 | 10.079 |
| revision-tests | `ctest --preset debug --output-on-failure -R ^(cred_tests&#124;cred_edit_commands_tests&#124;cred_foundation_tests&#124;cred_entity_write_tests&#124;cred_placement_write_tests)$` | 0 | 3.294 |
| ui-final-build | `cmake --build --preset debug --parallel --target cred_ui_tests` | 0 | 0.914 |
| ui-smoke | `ctest --preset debug -L ui-smoke --output-on-failure` | 0 | 0.867 |
| guide-generate | `node scripts/dev/generate-guide.mjs` | 0 | 0.075 |
| structure | `node scripts/checks/structure-check.mjs` | 0 | 0.154 |
| guide-check | `node scripts/dev/generate-guide.mjs --check` | 0 | 0.075 |
| no-live-creds | `powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/verify-repo-no-live-creds.ps1` | 0 | 0.350 |

字段/凭证准备受影响专项 9/9，随后统一修订专项 5/5（不是 14 个不同测试），最终只做一次同屏双语 ui-smoke 1/1。Native 当前执行 1,353 checks、0 failures；78 行特征与上批最终保存的 trace 一致，SHA-256 为 `86579f8f92929d3c687ee9b30aca253a942f2d5a9d197a96ab9fa9e1ff8a16d8`；不冒称上批结果为本轮重新执行。最后修订只影响 writer，按影响补测，未重复请求测试。

规模脚本逐文件行数、目录总数及功能分组总数相等；对本轮基线 2,763 文件逐项 hash 核对，2,747 未变、16 明确范围内改变、0 范围外变化。原 OPT-03 计划/工程索引、OPT-02 回执和经验库仍为原字节；根项 15，未读/改/暂存本地 .gitconfig。工作树 diff --check exit=0；guide --check 只检查漂移。保全和统计一致性结果见本地 preservation.json。

### 10.6 本轮限定备份

收尾记录修正：生成验证表时 JavaScript replacement string 中的 `$` 加反引号被解释为前缀替换，导致本节重复；已从本轮基线保留 §1–9，使用 callback replacement 重建 §10，核对各一级标题仅一份。首次修复的 `node -e` 命令因 PowerShell 参数引号丢失 exit=1，未写入文件，改用本地脚本后 exit=0。保全复核首次受沙箱子进程 `spawnSync node EPERM` 阻止，未改变产品；允许子进程后 `final-preservation` exit=0，仍为 0 范围外变化。不重跑已经通过的产品测试。

沿用已授权 OPT-04 个人 Gitea 开发备份，仅暂存 review.cjs 中列明的 16 条产品/测试/文档路径；排除原 dirty 输入、本地配置、凭证、build 和第三方。正常 hooks/commit/push，不强推、不合并、不部署。删除候选仍是审计材料，不在备份中伪装成已执行删除。

实施提交 `b4c1351d5c4f20d3eb50e0375ed6012cc54b18df`；`node build/opt-04/commit-backup.cjs "Unify JSONL revision pipeline and audit four-feature scope"` exit=0，正常 hook 通过。`git -c safe.directory=D:/Projects/cred-ledger push origin HEAD:refs/heads/fix/round29-gateway-security-20261115` exit=0；同前缀 `ls-remote origin refs/heads/fix/round29-gateway-security-20261115` exit=0，远端与本地实施 hash 一致。日志见 `backup-implementation.log`、`backup-push.log`、`backup-remote.log` 及 `commands.jsonl`。备份成功独立于产品验收；未达到一万行目标，候选仍待审阅。

此备份结果收尾仅提交本回执；最终收尾 hash 由 Git 和交付报告给出，避免文档自引用。生成页源未再改变，`--check` 只检查漂移；不重复产品构建/测试。

## 11. 并行去重、JSONL 界面复用与预算口径

本轮起点为 `d865bd5e995a94cfc8c5ffd9aa1c86c6e2ffb754`。产品减量以此 Git 对象逐文件重算；工作区保全快照建立时子代理已开始写入，不能把快照中的中间状态冒充完整代码起点。用户授权并行子代理完成真实分层/管线复用，再共同审计；子代理实际修改 GrantWrite、EntityWrite 与现有 writer 回归，主代理审查和集成 UI 复用。只读 UI 审计指出此前主要共享布局，功能列表/选择/刷新仍分散，不能称为功能界面统一完成。部分跟进委派正文在子代理端不可读，未将未执行任务计入完成。

### 11.1 一万行口径与快速迭代

用户最终明确：**预算包括全部自有产品代码，含 UI、adapters、host、保留 legacy；排除第三方、测试、工具和构建代码。** 本轮写入 AGENTS，规模工具增加 product_budget；`--all-owned` 只是额外盘点，测试/工具数字不参与一万行预算。不可通过目录归类、压行或省略 UI/adapters 达标。全部自有产品现为 **34,191 行**（含注释、inc/rc），较本轮起点净减 **217 行**；其中业务 131 行、UI 86 行。application/core 为 11,196 行，不能替代完整产品总数。当前仍需至少减少 24,192 行才严格低于一万行，未宣称达到或已无法精简。

按用户新指示，快速迭代只做最小受影响检查，不为可能删除的能力新增或反复运行测试；用户提出后未再执行产品构建/测试。本轮之前已发生的专项、失败及定向修正原样保留，不冒称没有失败。不默认 Release、正式 SkipLive、DPI/尺寸矩阵或全仓测试。

### 11.2 哪些 UI 应复用主界面，实际接入了什么

数据投影 → 共同列表刷新/记录身份 → 页面专用选择策略 → 只读详情，使用既有 UiControls 与 WorkspaceFields；没有新增页面引擎。主页面外观与工具窗口入口保留。

| 页面/工具 | 本轮真实生产复用 | 仍专用的职责 |
|---|---|---|
| 凭证 JSONL 主列表 | RecordList / RenderRecordList / SelectedRecord；FileFieldLabel / FileFieldValue | 动态 FileContract、秘密显示/复制、按集合过滤 |
| 权限主列表 | 同一列表创建/刷新/身份读取；ContractViewCells | 最新 grant 优先、有效/历史过滤、签发/撤销/续期 |
| 代理配置与路由编辑 | 同一列表创建/刷新/身份读取；ContractViewCells | 配置来源、运行状态、保留所选对象及滚动、路由草稿 |
| 用户偏好、Git 主列表 | 同一列表创建/刷新；偏好同一身份读取 | 两项偏好替换/CAS；Git 预览/安装/移除 |
| 网络端点 | 同一列表创建/刷新/身份读取 | 搜索字段、类型、复制/打开、网络摘要 |
| 修订历史 | 同一列表创建/刷新/身份读取；与主列表共用 FileFieldLabel / FileFieldValue | 所选旧修订恢复确认与追加 |
| 请求审计 | 同一列表创建/刷新 | 有界读取、过滤、分页及元数据导出 |
| HTTP 凭证选择 | 同一列表创建/刷新/身份读取；既有 field_strings | 可选凭证来源、收窄确认、binding 保存 |
| 普通记录二级编辑 | 与 Gateway/偏好编辑共用 CreateContractField；删除本地控件创建副本 | 原值 JSON 转换、只读 key、秘密遮罩/粘贴/生成、键盘滚动 |

共同刷新把来源索引写入 ListView item data，筛选/排序后不将可见行号当作对象身份；跨重载稳定 key 的解析仍由页面决定。动态字段不能覆盖 FileContract 的秘密/只读限制。历史显示现在与主列表使用同一敏感投影。移除未再调用的 ContractViewRow / LabelContractFields，没有保留重复兼容实现。

本轮统一的是显示/编辑机制；权限表单、服务 API 编辑器、网络与审计等窗口过程仍存在，未冒称已经合并为一个宿主。应继续审阅相同字段输入/选择/草稿流程；grant 事件不能直接套普通 JSONL CRUD。UI 现有总量 9,256 行（另有双语 inc），足以说明还需继续收缩。

### 11.3 业务管线与资源寿命

GrantWrite 的 issue/revoke → 各自输入校验 → WriteGrantEvent 持锁读取 → 尾事件 CAS → 事件准备 → 候选重放校验 → 原子写入。缺失文件、错误优先级、dry-run、tail_event_id 保留；收窄模型的双事件操作仍有专用编排。

EntityWrite 的凭证/服务/placement/AI key 写入复用 PrepareEntityWrite（原文件锁→备份→持锁重读）、ReloadEntity（写后快照/唯一行/修订）、RollbackEntityWrite。领域校验和秘密校验保持在原位置；锁及 FolderLoad 仍由调用者持有，返回行指针不越出快照寿命。service/placement 的 create/update 共用一次追加执行段。子代理产品净减 131 行，已由主代理核对实际 diff 和三项 writer 回归。

UI 定向排错发现 RouteFields 返回临时 vector，而 ApplyRoute 用引用保存其中元素；改为缓存打包不变契约的稳定投影，消除悬空引用及反复投影。未添加缓存失效框架。这不是代理启动 JSONL 缓存；Native/Broker/Node 的多入口和旧产品仍在，启动快照方案仍未实现。

### 11.4 七项能力的作用、必要性与 JSONL 方向

| ID | 当前作用与来源 | 最小四功能的必要性 | JSONL 及收缩建议 |
|---|---|---|---|
| A01 | src/legacy 的 Ledger 管旧 index/presence 等台账；CredStore 管每机器本地值库；cred.py 再提供独立旧产品实现。旧 CLI 消费，当前 GUI 不链接 cred_legacy | 若只支持当前 JSONL 产品、无旧 CLI/值库用户，则不必保留整套运行路径 | 删除旧实现及旧命令消费者；不要把旧代码改成可配置后继续保留。旧模块 5,462 行不是全部可净删量，还须检查 CLI 引用 |
| A02 | migrate_folder_v3 从 index/accounts/presence 生成现行结构；FolderModel 另有旧 envelope 兼容 | 新产品没有必须接收的旧数据时，无持续运行必要 | 有真实旧数据才做一次性离线转换，应用仅支持当前格式；JSONL 配置不能消除迁移代码 |
| A03 | Node 与 Native 两套 HTTP/进程控制路径；Native 当前仅 Responses，Node 还有 direct/proxy 与其他路径 | 不需要同时保留两套实现；须先明确实际用的协议/流式行为，不能假设功能相等 | JSONL 选择端点/路由/模型；保留一个执行后端。backend 字段本身不会消除双运行时 |
| A05 | placements.jsonl 声明凭证在哪个设备可用、仅备份或缺失；devices.jsonl alias 将机器名映射到设备 | 只有多设备分布、不可用副本隔离等实际需求才需完整模型；单机产品可收窄 | 这些值已经在 JSONL；重点是删掉无需求维度和多处消费，而非再造配置层 |
| A12 | 专用 upsert 保证凭证/服务/placement 写入、预览、版本检查；auth_key rotation 更新本地代理身份认证密钥 | 保存必需；自动密钥轮换、批量运维和各种 allow/skip/verify 例外不是保存的天然要求 | 用现有 FileContract 声明字段/必填/只读/默认，复用一次保存管线；删除不用选项优于让全部例外可配置。锁/CAS/秘密处理不变成可选 JSONL 开关 |
| A13 | grant 除凭证外覆盖 device/app/game、动作集合、环境/制品匹配、离线时限；proof 仅解析字段形状，未验签 | 保留实际用的主体→凭证→操作/模型/有效期与撤销；不需要的资源类型、离线/制品能力和未落地 proof 可删 | 规则值已在 grants JSONL；UI 字段/选项可按实际能力投影；统一 evaluator 仍负责执行。把不支持的规则写进配置不会实现它 |
| A14 | CredHostPolicy 固定主机允许列表及特定机器/GitHub 例外；Git UI 另硬选 host/key | 精确目标选择需保留，个人 IP/机器名写死无通用必要性 | 将目标 host、设备及默认 credential 引用集中到已定义 JSONL 数据/规则，UI 从数据选择；保留一个规范化/匹配模块，不复制机器分支。当前尚未改变实际授权规则 |

本轮只是解释和删除审计，不因“可能不需要”就删除这七项产品能力。建议审计时首先确定 A01/A02 是否有真实旧使用者、A03 唯一后端，以及 A05 的真实多机要求；不新增另一套兼容/配置引擎。

### 11.5 第三方库与手写基础设施

当前已使用 nlohmann/json；HTTP 客户端用 Windows WinHTTP，密码/随机能力用系统 BCrypt，不是每个基础功能都重新手写。Win32/Common Controls 负责现有界面。可进一步评估以成熟 HTTP server 库替换手写监听/HTTP framing，以 CLI 库替换保留命令的参数解析；这是具体替换候选，未下载/引入新依赖。UI 大框架替换会涉及外观、部署与平台适配，应单独比较，不自动等同于本轮要求。

旧产品、双后端、预留领域和重复 UI 流程不会因增加一个库自动消失。当前应先删除不需要的能力、统一已有实现，再对剩余通用基础设施决定库替换；没有依据宣布“已经不能再减，只能加库”，也不凭总行数断言其中恰有两万行全无价值。

### 11.6 实际验证、失败与保全

证据目录：`build/ui-pipeline-reuse/`，含本轮基线、commands.jsonl、完整日志、最终逐文件规模。命令按实际发生保留：

| 日志 | 实际命令 | exit | 秒 |
|---|---|---:|---:|
| affected-build | `cmake --build --preset debug --parallel --target CredLedger cred cred_grant_write_tests cred_entity_write_tests cred_placement_write_tests cred_workspace_contract_tests cred_ui_tests cred_editor_pipeline_tests` | 1 | 15.993 |
| affected-build-corrected | `cmake --build --preset debug --parallel --target CredLedger cred cred_grant_write_tests cred_entity_write_tests cred_placement_write_tests cred_workspace_contract_tests cred_ui_tests` | 0 | 7.065 |
| affected-tests | `ctest --preset debug --output-on-failure -R ^(cred_grant_write_tests&#124;cred_entity_write_tests&#124;cred_placement_write_tests&#124;cred_editor_pipeline_tests&#124;cred_ui_tests)$` | 8 | 95.919 |
| diagnostic-ui-build | `cmake --build --preset debug --parallel --target cred_ui_tests` | 0 | 2.844 |
| diagnostic-ui-test | `ctest --preset debug --output-on-failure -R ^cred_ui_tests$` | 8 | 90.047 |
| route-lifetime-build | `cmake --build --preset debug --parallel --target CredLedger cred_ui_tests cred_workspace_contract_tests` | 0 | 5.281 |
| route-lifetime-test | `ctest --preset debug --output-on-failure -R ^(cred_ui_tests&#124;cred_editor_pipeline_tests)$` | 0 | 37.186 |
| final-ui-build | `cmake --build --preset debug --parallel --target CredLedger cred_workspace_contract_tests cred_ui_tests` | 0 | 3.647 |
| final-editor-test | `ctest --preset debug --output-on-failure -R ^cred_editor_pipeline_tests$` | 0 | 4.407 |
| final-ui-smoke | `ctest --preset debug -L ui-smoke --output-on-failure` | 0 | 0.810 |

首次构建把 CTest 名称 cred_editor_pipeline_tests 误作构建目标，MSB1009 exit=1；更正实际目标后构建通过。首次专项有业务 3/3、编辑管线 1/1 通过，广泛 UI 超时 90 秒；声明两次定向检查预算后第一次增加阶段日志，仍在 route editor 超时；第二次修复 RouteFields 临时数组悬空引用后 UI 及编辑管线 2/2 通过（33.32/3.84 秒）。最后仅 Git 主列表接入共享机制，补编辑管线 1/1（4.39 秒）与本轮唯一双语冒烟 1/1（0.79 秒）。未将失败隐去或声称完整 UI 在最后 Git 改动后重跑。UI 字段测试覆盖记录重排/筛选/空态和敏感只读，不为待删功能添加新测试。真实桌面、live、原始残影等历史边界保留。

原有 OPT-03 计划/工程索引、OPT-02 回执和经验库保留；本地 .gitconfig 不读、不暂存。后续授权删除与最终交付见 §12。

> OPT-04 删除批说明：文中标为“已删除”的源码路径是历史设计/实施事实；当前替代路径和删除影响见 [回执 §12](OPT-04-EXECUTION-RECEIPT.md#12-授权删除与单后端收缩)。

## 12. 授权删除与单后端收缩

用户在本轮明确授权“你建议删掉的删掉即可”，覆盖此前 §10/§11 仅列候选的限制。§1–11 是各批当时事实；本节是最新删除结果。没有把历史 PASS 当本批验收，也没有因删除而修改既有用户输入文档。

### 12.1 实际删除与保留

| 项目 | 已实施删除 | 当前保留与影响 |
|---|---|---|
| A01 | 旧 Ledger/Model/Entity/Audit/Migrate/Store/Helper、独立 Python 产品、旧 root/set/unset/exec/helper 命令及安装脚本 | CLI 直接链接 cred_folder_core；cred_legacy 仅留无实现 INTERFACE 目标名。旧产品不可再调用，不加兼容转发；当前 JSONL GUI/CLI 保留 |
| A02 | v2→v3 及 envelope 迁移实现、CLI、旧格式加载/字段别名与 index/credentials fallback | 当前 v3 与无版号自定义契约行；旧 envelope 拒绝。现存仓外数据未读取或修改；没有旧格式自动转换 |
| A03 | Native listener/config/request、ConfiguredHttpUseCase/Access/Policy、后端选择和专用 UI/测试分支 | 唯一凭证代理后端保留 Node，因它覆盖现有 direct/proxy 和更多协议；Broker 已认证操作入口保留。GUI 启动参数改为 --proxy-config；不提供 --native-config 别名 |
| A05 | devices alias、usable_on/backup_only、placement store 参数与本地存储探测、多处重复解析 | 精确 device_id + present/missing，缺少 placement 拒绝；不再允许旧夹无 placement 放行。字段值直接来自 JSONL，未建新配置引擎 |
| A12 | CLI/API 专用 auth_key rotation 与辅助/专属测试；placement 存储/多副本参数 | 基本保存、预览/明确应用、revision/CAS、备份/审计保留；凭证/service 仍有专用输入与网络限制选项，不冒称全部参数已删除。GUI 生成初始认证 key 仍可用 |
| A13 | grant 未验签 proof、environment/artifact/offline TTL/在线开关、device/app/game 资源类型及相关请求参数 | 主体→credential→operation/model/time/revision/revocation；旧预留字段现在由严格 parser 拒绝。Broker auth.proof 是实际 HMAC 验证，继续保留 |
| A14 | 生产 host 白名单、个人 IP/机器/GitHub 例外、Git 固定 URL/helper key | 单一规范化/精确 host 匹配；Git URL 从所选 credential 或显式关联 service/device JSONL 来，不猜协议；Remove 用明确 URL，不依赖旧 key。未配置匹配 URL 时拒绝安装 |

这轮是实际能力收缩，行为变化如上明确列出；保留功能的 UI 设计、核心授权/CAS/修订/审计/HTTP 和退出码约定继续使用原实现。移除 Native 控件和不再支持的资源选项是对应能力删除，不是重新设计整个 UI。机器/URL/字段元数据可由现有 JSONL 配置，执行授权和写入仍由可信代码处理。未新增第三方库；当前还有可合并的 UI 宿主、专用编辑和混合 CLI，不宣称已无可减。

### 12.2 当前规模

全部自有产品 **24,644 行**，含 UI/adapters/host/inc/rc，排除第三方、测试、工具、构建。相对删除前 34,191 减少 **9,547**；相对本轮 HEAD d865bd5 的 34,408 净减 **9,764**。application/core 9,115 行；它已低于一万，但不能冒充全部产品达标。严格低于一万仍需减少至少 14,645 行。

| 唯一归属 | 物理行 |
|---|---:|
| proxy | 5959 |
| git | 1129 |
| shared | 5673 |
| ssh | 577 |
| permissions | 4180 |
| credentials | 4812 |
| mixed_host | 1753 |
| resources | 4 |
| inc/rc（双语/资源，另列） | 557 |

这是职责归属盘点，不把 shared/mixed_host 重复摊入四功能；逐文件明细在 source-metrics --features 和本地 deletion-metrics.json。不存在通过移到工具目录、压行或忽略 UI 达标的处理。

### 12.3 最小验证与失败记录

仅保留当前功能的受影响 Debug 构建、小专项和一次同屏双语冒烟，不运行 Release/全量/DPI/正式 SkipLive。并行 UI 代理在停止构建消息到达前做过一次三目标构建，exit=1，停在另一代理尚未收尾的 CredEntityWrite:494；当时不计通过。主代理统一构建时该花括号问题已修正，产品与所选入口编译成功。

| 日志 | 实际命令 | exit | 秒 |
|---|---|---:|---:|
| deletion-configure | `cmake --preset vs2022-x64` | 0 | 0.471 |
| deletion-build | `cmake --build --preset debug --parallel --target CredLedger cred cred_grants_tests cred_grant_write_tests cred_placements_tests cred_git_tests cred_auth_cli_tests cred_ssh_tests cred_ui_tests` | 0 | 25.037 |
| deletion-checks | `ctest --preset debug --output-on-failure -R ^(cred_grants_tests&#124;cred_grant_write_tests&#124;cred_placements_tests&#124;cred_git_tests&#124;cred_auth_cli_tests&#124;cred_ssh_tests&#124;opencode_gateway_tests)$` | 8 | 4.186 |
| deletion-smoke | `ctest --preset debug -L ui-smoke --output-on-failure` | 0 | 0.831 |
| deletion-fixture-build | `cmake --build --preset debug --parallel --target cred_auth_cli_tests` | 0 | 1.361 |
| deletion-fixture-checks | `ctest --preset debug --output-on-failure -R ^(cred_auth_cli_tests&#124;opencode_gateway_tests)$` | 8 | 1.814 |
| deletion-auth-fixture-build | `cmake --build --preset debug --parallel --target cred_auth_cli_tests` | 0 | 1.539 |
| deletion-auth-fixture-final | `ctest --preset debug --output-on-failure -R ^cred_auth_cli_tests$` | 0 | 0.270 |
| deletion-boundaries | `node scripts/checks/application-boundaries.mjs` | 0 | 0.045 |
| deletion-guide-generate | `node scripts/dev/generate-guide.mjs` | 0 | 0.066 |
| deletion-consumer-build | `cmake --build --preset debug --parallel --target cred_tests cred_entity_write_tests cred_placement_write_tests cred_broker_http_tests cred_broker_auth_tests cred_http_access_policy_tests cred_foundation_tests cred_workspace_contract_tests` | 0 | 20.594 |
| deletion-structure | `node scripts/checks/structure-check.mjs` | 0 | 0.160 |
| deletion-start-build | `cmake --build --preset debug --parallel --target CredLedger cred_ui_tests` | 0 | 4.529 |
| deletion-start-final-build | `cmake --build --preset debug --parallel --target CredLedger cred_ui_tests` | 0 | 4.097 |
| deletion-runtime | `ctest --preset debug --output-on-failure -R ^cred_proxy_runtime_tests$` | 8 | 0.608 |
| deletion-runtime-id-build | `cmake --build --preset debug --parallel --target CredLedger cred_ui_tests` | 0 | 2.666 |
| deletion-runtime-id-check | `ctest --preset debug --output-on-failure -R ^cred_proxy_runtime_tests$` | 0 | 4.919 |

首次七项为 5/7；认证与 Node 回环夹具仍假设无 placement 兼容放行。声明一次定向检查后补齐夹具，Node 通过；认证还缺少第二台明确设备登记，第二次只修该夹具并编译/运行这一个入口后通过。最终七项均有本批通过证据，非声称最后一次整组 7/7。双语冒烟 1/1。没有为已删能力新建测试，删除专用测试，保留相关现有用例并同步新规则。真实桌面/live、全部剩余测试未验证。

收尾发现 Node 首次状态查询为异步，原显式启动会被拒绝；ProxyRuntime 现在只保留这次明确启动意图，等状态已知再执行，工作槽拒绝不虚构所有权。停止会取消待启动。原生命周期专项首次因删除控件使 Instances 编号漂移而失败；保留现有 13221 后，声明一次复查预算，专项 1/1、4.90 秒通过。保留失败；最后这次仅改生命周期/控件编号，没有重跑授权/Node 回环或双语矩阵。额外消费者只做编译，未将其称为已运行的测试。启动 JSONL 快照/定时刷新尚未实现，没有宣称仅启动时读盘。

### 12.4 保全、文档与限定备份

当前源码/开发手册、CLI 说明、各层索引已按实际路径更新。历史设计/回执的失效源码链接改为明确“已删除”字面路径并指向本节；原 dirty 的 OPT-03 计划/工程索引、OPT-02 回执和经验库保持原字节。本地 .gitconfig 未读/改/暂存，build 证据不入库。最终文档/结构/保全检查及备份结果在本节收尾记录。

最终 `node scripts/dev/generate-guide.mjs`、`node scripts/dev/generate-guide.mjs --check`、`node scripts/checks/structure-check.mjs` 与 `git -c safe.directory=D:/Projects/cred-ledger -c core.safecrlf=false diff --check` 均 exit=0；结构 0 错误，59 条历史/外部说明，根项 15（包含本地 .gitconfig）。只读漂移检查没有生成文件。对基线 2,763 文件逐项 hash 核对：2,610 未变、153 为明确范围内改变/删除、0 范围外改变；四份原 dirty 输入原字节保留。另有两个明确新路径，共审阅 155 条暂存路径，见本地 reviewed-paths.json/deletion-preservation.json。未通过删除用户材料来满足根预算。

限定备份沿用用户授权；仅正常 hooks/commit/push 到原个人 Gitea 开发分支，排除原 dirty 输入、本地配置、凭证、第三方和 build；不强推、不合并、不部署。实现 hash、正常备份与远端核对在交付收尾登记；备份成功与产品验收状态分开。

暂存校验首次 exit=1：Git 自动将 application 边界脚本识别为重命名，name-only 默认只返回新路径，造成 155 条明确新增/删除路径与 154 条重命名展示计数不符。未更改暂存内容；改用 --no-renames 后逐条核对 155/155、0 范围外路径，exit=0。不是构建或产品失败。

实施提交 **7d203ff4309e56685b1e30afbad6d89fb409b9bf**：`node build/opt-04/commit-backup.cjs "Remove legacy product paths and unify credential proxy backend"` exit=0，正常 hooks 未绕过；正常 `git -c safe.directory=D:/Projects/cred-ledger push origin HEAD:refs/heads/fix/round29-gateway-security-20261115` exit=0；同前缀 `ls-remote origin refs/heads/fix/round29-gateway-security-20261115` exit=0，远端与实施 hash 一致。实际日志为 deletion-backup-commit/push/remote.log。提交后 dirty 精确为原三份 tracked 输入、经验库与 .gitconfig，没有遗留本轮产品改动。

本次备份结果再以文档/生成页限定收尾提交记录，最终收尾 hash 由 Git 与交付报告给出，避免回执自引用；不重复产品测试。未达到一万行目标，当前仍有专用 UI/混合 CLI 可审阅收缩，启动 JSONL 缓存尚未实施。

## 13. JSONL 字段驱动编辑与 AI CLI 精简

### 本轮结论与审阅入口

用户继续要求按 JSONL 加载字段、增删改查并复用主 UI，CLI 面向 AI 精简。本轮以 `0ea67efca37b6f0ad4015630192f6cda490480f6` 为不可变比较基线，实际净删 **293 行产品源码**，全部自有产品 **24,351 行**；尚未达到少于一万行，不能把本轮称为完整极简实现。

普通记录与用户偏好现在共用同一字段编辑窗口；删除了偏好的 EditorState/EditorProc。UI 与 CLI 共用 core 读取、修订/CAS 和专用写入服务，没有让 GUI 启动 CLI 子进程。这样保留单一业务实现，也免去命令行转义、进程调度和输出反解析。没有新增管线引擎、缓存失效框架或新写入 API。

主代理负责共享字段机制、记录/偏好/路由接入、集成审查与交付；并行子代理分别完成 CLI 精简、ServiceApi/AiHttp 复用。共享输入已对齐并由主代理构建验证，子代理未提交或独立备份。

| 原重复/硬编码 | 当前唯一机制与真实生产消费者 | 保留的专用行为 |
|---|---|---|
| 内置字段表覆盖动态顺序/标签 | ProjectFileFields 按传入 JSONL 字段顺序投影，FileContract.field_labels 优先；记录/主列表/历史/AI HTTP 选择 | 打包标签作为缺省提示，敏感/只读限制仍合并 |
| 可选字段必须先有记录值 | derive_edit_fields 合并 field_labels 中未出现的字段；普通记录编辑 | hidden/readonly 字段仍排除，JSON 键名不改 |
| 记录与偏好各自实现模态编辑 | ShowFieldDialog：字段→控件→取值→原保存回调→结果 | 普通记录按已有 JSON 类型解析；偏好仍按完整快照 CAS/显式 repair 保存 |
| 字段填充、布尔/整数/列表转换重复 | CreateContractField / SetContractFieldValue / ReadContractFieldValue：记录、偏好、代理路由、ServiceApi | 多行 API 列表逐行解析，单行路由列表按逗号；secret 空/掩码保留，readonly 不提交 |
| API 专用 SplitLines/JoinLines/整数解析与 Win32 控件工厂 | 删除替代实现，API 使用同一字段模块；int64 转换复用 EditorDraft | 嵌套 auth、endpoint 身份、方法选择、预设、正整数与 parse_service_api 领域校验 |
| HTTP 凭证选择复制 id/service/host/state | 持有借用的 FolderRow，使用 find_folder_file/find_current_row 与 FileFieldLabel/FileFieldValue | API 可用性、绑定范围与授权警告仍独立 |
| CLI 两套人类/JSON 结果渲染，三套实体结果和 expected-rev 解析 | 管理/诊断默认 JSON，实体输出与修订参数共用函数 | grant/placement/写入退出码保留；Git/SSH/Broker 协议输出保留 |
| CLI list 固定十一项字段 | derive_detail_fields + field_raw/is_secret_field；可选字段参与查询输出与筛选 | hidden 不输出，secret 掩码，机器时间保留原值；现有 --json 调用仍接受，只有一套输出实现 |

记录编辑标题包含 FileContract.label。窗口配色、一级列表/只读详情与二级编辑模式保留；偏好二级表单改用共同记录编辑布局。代理配置、Git、权限和结构化 API 的业务宿主仍存在，不能声称所有 UI 已成为一份通用 JSONL 页面。

### 行数与未完成项

口径包含 UI、adapters、host、core、application、资源代码与双语 inc，包含空行和注释；排除第三方、测试、工具和构建。没有通过搬层、排除 UI 或压缩排版来达到预算。

| 唯一归属 | 产品物理行 |
|---|---:|
| 凭证管理 | 4,807 |
| 权限管理 | 4,167 |
| 凭证代理 | 5,832 |
| Git 辅助 | 1,129 |
| 共享模块/平台/UI | 5,696 |
| 混合启动/CLI | 1,582 |
| SSH 接入 | 577 |
| 资源 C++ | 4 |
| RC / 双语 inc | 557 |
| **全部产品** | **24,351** |

四功能按模块主要责任归属，共享和混合入口单列，未重复摊入各功能。相对上轮 24,644 净减 293；相对 §12 原始 34,408 累计净减 10,057。严格低于一万仍需净减至少 14,352 行，不能由上述四功能小计规避。

仍可审阅的收缩点是专用权限/Git/代理表单、混合 CLI 参数装配和保留的业务能力；普通 CRUD 的授权判定、追加修订/CAS、审计、HTTP 流式协议仍是当前功能合同。专用 upsert 参数、ai-plan、SSH/Broker 等尚有实际调用或保留用途，本轮没有凭行数推断为垃圾后删掉。启动 JSONL 缓存尚未实施，本轮没有假称缓存统一完成。没有引入新的第三方库；此次重复主要来自重复 UI/输出装配。

### 当前验证与局限

本地证据在 `build/jsonl-ui-reuse/`：commands.jsonl 记录真实子命令/退出码/毫秒；baseline.json 保存工作中快照，快照时部分代理编辑已发生，所以行数比较采用不可变 HEAD 而不伪称该快照为编辑前源码。保护输入另与 §12 的哈希核对。run.cjs 包装器自身返回 0，下面以日志中的子进程 exit 为准。

| 实际命令/证据名 | 子进程 exit | 结果 |
|---|---:|---|
| `ctest --preset debug -N` | 0 | 登记 36 项，不执行全量 |
| `cmake --build --preset debug --target CredLedger cred_cli cred_workspace_contract_tests cred_ui_tests --parallel` | 1 | CredLedger 构建成功；误写不存在的 cred_cli 目标，后续目标未执行，保留 build-affected.log |
| 同上修正目标为 `cred cred_workspace_contract_tests cred_ui_tests` | 0 | build-remaining；不重跑已完成产品目标 |
| `ctest --preset debug -R "^(cred_editor_pipeline_tests\|cred_grant_cli_contract_tests)$" --output-on-failure` | 0 | 草稿/CAS 与 CLI 授权 2/2 |
| `cmake --build --preset debug --target CredLedger cred cred_ui_tests --parallel` | 0 | build-final-editors，后续相关修改后的构建 |
| `build/vs/bin/Debug/cred_ui_tests.exe --jsonl-editors examples/creds-demo` | 0 | 复用既有记录/API 检查；类型拒绝留稿、预设/校验/取消和滚动 Tab，不跑 DPI 矩阵 |
| `ctest --preset debug -R "^(cred_editor_pipeline_tests\|cred_ui_locale_tests)$" --output-on-failure` | 0 | 2/2；双语 UI 冒烟一次 0.61s，此时 workspace exe 尚未重新链接最终字段库，后补下面两项 |
| `cmake --build --preset debug --target cred_workspace_contract_tests --parallel` | 0 | 最终字段库重新链接，build-final-workspace |
| `ctest --preset debug -R "^cred_editor_pipeline_tests$" --output-on-failure` | 0 | 最终 workspace 1/1，4.09s；偏好边界/取消/写入失败/CAS 及动态字段投影 |
| `cmake --build --preset debug --target cred --parallel` | 0 | 最终 CLI 机器时间修正后构建 |
| `node build/jsonl-ui-reuse/cli-query.cjs` | 0 | 虚构副本；默认 JSON、自定义字段/筛选、hidden/secret、raw timestamp |
| `node scripts/dev/source-metrics.mjs --features` | 0 | 两次源码迭代快照，source-metrics-final.log 为 24,351 |
| `node scripts/checks/application-boundaries.mjs` | 0 | 0 errors |
| `git -c safe.directory=D:/Projects/cred-ledger diff --check` | 0 | 无空白错误 |

没有运行全量 CTest、Release、正式 SkipLive 或 live；现有 OPT-02 原始残影/历史焦点等开放项不变。acceptance.ps1 只移除已授权删除的 ai-auth-key 帮助检查，未借修改工具宣称正式验收通过。

### 文档、保全与备份

开发/AI 接入手册和源码索引已更新。`node scripts/dev/generate-guide.mjs` exit=0；随后 `node scripts/dev/generate-guide.mjs --check` exit=0，`node scripts/checks/structure-check.mjs` exit=0（0 errors / 59 historical/external notes）。

`node build/jsonl-ui-reuse/review.cjs` exit=0：明确审阅 24 个路径，root=15；四份原用户文档与 §12 保存的哈希完全一致。原三份 tracked 输入、未跟踪经验库和本机 .gitconfig 保留且排除备份；未读取 .gitconfig 内容。不纳入配置、凭证、build 或 vendor，不强推、不合并、不部署。

实施提交 **909a9908d9dd8d374f99dd8807e0521b7fbc5c5f**：`node build/opt-04/commit-backup.cjs "Reuse JSONL field editing and simplify AI CLI output"` exit=0，正常 hooks 未绕过；24 个审阅路径入库。`git -c safe.directory=D:/Projects/cred-ledger push origin HEAD:refs/heads/fix/round29-gateway-security-20261115` exit=0；同前缀 `ls-remote origin refs/heads/fix/round29-gateway-security-20261115` exit=0，远端与实施 hash 一致。证据为 backup-commit/push/remote.log。

实施备份后 dirty 精确恢复为原五项。以上实绩以 receipt、STATUS 及两份生成文件限定收尾记录，最终收尾 hash 由交付报告提供，避免回执自引用；后续文档更新不重复产品测试。备份成功与验收尺度分开：本轮聚焦验证通过，不代表一万行目标或实机/live 已完成。

## 14. JSONL 文本、共享自适应布局与开源复用调查

### 实施范围

本轮起点 `f66fe45033ea86af639878e3e1160f14ff4622a8`。用户要求将双语文本配置化、按实际文字适应布局、调查成熟开源库，并按这些原则类推完整优化计划。已实施文本与布局复用；后续 S3–S8 路线和库选择写在[任务书 §7](../design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md#7-按同类问题类推的完整精简路线)，未来切片没有冒称完成。

| 重复点 | 唯一实现/实际消费者 | 删除或保留 |
|---|---|---|
| 546 行 UiLocaleCatalog.inc + 各页中英参数 | resources/workspace/ui_text.jsonl，UiLocale::Get/Text(ID) 从已有 WorkspaceResource 读取 RCDATA 207 | 删除 inc 和双参数拼接接口；原已使用文案保留；首页堆叠以 separator 换行声明 |
| 首页、表格、导航、字段各自测量 | UiTheme::MeasureText(text/font/width) 与控件重载 | 删除 Welcome TextHeight 的 GDI 测量正文、Folder MeasureTextWidth、导航局部测量；原字体/主题保留 |
| 记录固定 58 行高与 Tab 行号乘法 | 按实际标签测量 row_top/row_height，滚动与 Tab 使用同一结果 | 长标签不缩字号，可滚动浏览并裁剪到字段视口，底部保存区不被覆盖 |
| 契约字段固定高度，后续块写死位置 | LayoutContractFields 返回占用后的 y；Git/代理将后续列表/预览随之下移 | SetModalContentHeight 复用已有模态滚动，browse 对齐实际字段位置；不新建布局树引擎 |
| Git/设置各自窄屏列数与按钮行高 | UiControls::LayoutButtons 按自然宽度选择列数、按换行测量行高 | 两个真实页面使用同一函数，后续主列表起点跟随工具栏 |

JSONL 588 条文本，静态生产 Get/Text 引用 669 处全部解析，另外布尔选择以同资源 ui.yes/ui.no 动态选取。原迁移脚本覆盖 Get 492 次、双参数 Text 207 次、首页 Stacked 6 次（包含现有 UI 检查消费者）；原已用文本与分隔格式按记录逐项比对。发现一条原先未翻译的权限说明 tooltip，补上英文并纳入资源。旧目录未被调用的条目未留作兼容副本。

RC 从 11 行变为 12 行：Windows 图标和 RCDATA 打包仍需资源入口，实际内容由 JSONL 描述。运行时不依赖 checkout/cwd；本轮没有新增外部热加载配置或缓存失效框架。用户字段/业务 ID/路径不参与翻译替换。数据化不意味着业务授权由可配置脚本执行。

尚有专用表单固定布局和其他非目录的显示文字，不声称全部 UI 任意文本已自适应。本轮覆盖共享编辑器、契约表单、首页/表格/导航测量、Git/设置工具栏；保持一级列表/只读详情、二级编辑与字号/主题。

### 库调查与类推方案

并行代理读取 CLI11、Yoga、WIL、Beast、libcurl 的官方 README/许可证，部分发布元数据和 WIL resource.h。来源、许可、可删部分和采用顺序见任务书 §7.3；原始响应与内容 SHA 在 `build/text-layout-reuse/fetch-api-results.json` 等文件。raw.githubusercontent.com/DNS/Schannel 请求失败后，官方 GitHub 内容 API 的主要请求成功；部分补充请求受匿名限流，未绕过，未将未获得的资料当作已核实。

WIL 最适合先替代 Windows 手写句柄释放；CLI11 适合替代参数装配，但不能把约1500行 CLI 业务全部算成解析器收益。Yoga 需要 HWND/测量/滚动桥接和编译标准核对；Beast/libcurl 暂无替代当前集中 WinHTTP 的净删减依据。本轮仅调查，没有新增第三方依赖或下载执行其代码。

完整方案按“事实只定义一次→同结构共用呈现→GUI/CLI 同用例→相同 writer 骨架→按实际净删量选库→简单快照读取”推进。每步给出真实调用点、应删函数、保留专用行为和最小检查，不提前生成未来框架/接口/测试。少于一万和启动缓存依然未完成。

### 预算：同时列源码和数据

| 同口径 | 上轮 | 本轮 | 变化 |
|---|---:|---:|---:|
| 全部自有产品可执行源码（含 RC/原 inc） | 24,351 | 23,835 | -516 |
| 打包 JSONL 配置/文本 | 71 | 659 | +588 |
| **源码加打包数据** | **24,422** | **24,494** | **+72** |

源码变化主要是把 546 行编译词表转成数据；其余 C++/头文件合计增加29行，RC增加1行。新共用测量/布局替代了局部实现，也需要实际排版逻辑。不能把 -516 宣称为等量业务净删除；含数据总量实际增加72行。没有隐藏或排除 UI/adapters/host，没有压缩原实现排版凑数。第三方/测试/工具/构建继续不计产品源码预算。

source-metrics 新增 product_data/product_with_data；离线 guide 同时记录 JSONL 摘要和行数，修改配置也能检出漂移。未修改历史回执行数。当前源预算仍大于一万，真正业务收缩继续按 §7 的待办审阅。

### 聚焦验证与失败记录

本机 `build/text-layout-reuse/commands.jsonl` 记录实际子命令/exit/耗时；包装脚本本身不转发退出码，以下以子进程 exit 为准。baseline 保存实际工作中快照；产品差异按不可变 HEAD，不用代理已开始工作的快照冒称源码未改。

| 命令/证据名 | exit | 结果/理由 |
|---|---:|---|
| `ctest --preset debug -N` | 0 | 只登记，不跑全量 |
| `cmake --build --preset debug --target CredLedger cred_ui_tests cred_workspace_contract_tests --parallel` | 0 | build-text-layout，JSONL/RC 与实际生产消费者编译 |
| `ctest --preset debug -R "^(cred_editor_pipeline_tests\|cred_ui_locale_tests)$" --output-on-failure` | 0 | focused-ui，2/2；本轮一次双语冒烟1.48s，未跑语言/DPI矩阵 |
| `node build/text-layout-reuse/check-text.cjs` | 1 | text-catalog：抓出原先没有词表条目的权限提示，保留原日志；限定一次修正并重查 |
| 同一文本检查，text-catalog-fixed/final-text-catalog | 0 | 588条/669个静态生产引用，missing=0，已迁移原文逐项一致 |
| `build/vs/bin/Debug/cred_ui_tests.exe --jsonl-editors examples/creds-demo` | 0 | editor-dialogs；只复用记录/API交互检查 |
| 同上受影响三目标构建，build-layout-final | 0 | 补 tooltip/布尔标签和超长记录标签视口裁剪后编译 |
| `ctest --preset debug -R "^cred_editor_pipeline_tests$" --output-on-failure` | 0 | adaptive-editor，新增实际长/短字段布局断言；取消/错误留稿/CAS维持 |
| 三目标构建，build-toolbar | 0 | 工具栏共享后重新编译 |
| `cmake --build --preset debug --target cred_workspace_contract_tests --parallel` | 0 | build-toolbar-check，工具栏长文案断言 |
| `ctest --preset debug -R "^cred_editor_pipeline_tests$" --output-on-failure` | 0 | toolbar-check，1/1，4.36s；长/短字段与按钮无重叠、字体不变、后续行随测量下移 |
| `build/vs/bin/Debug/cred_ui_tests.exe --jsonl-editors examples/creds-demo` | 0 | record-scroll-final，最终行高/Tab/秘密控件、API预设/验证/取消；不跑DPI矩阵 |
| `node scripts/dev/source-metrics.mjs --features` | 0 | metrics-final 为23,835/659/24,494，早期快照保留 |
| `node scripts/checks/application-boundaries.mjs` | 0 | 0 errors |
| `node scripts/checks/structure-check.mjs` | 1 | 仅离线两文件未重生成，2个 GENERATED_STALE；留日志，文档完成后生成并重查 |

首次 UI 检查后继续修改了工具栏和个别标签，随后仅重跑对应 editor/记录专项；不重复全 UI/语言/DPI。没有 Release、全量 CTest、正式 SkipLive 或 live；历史 OPT-02 开放项未关闭。

### 交付与保全

§7 完整路线、开发手册、资源/UI 索引、STATUS 和离线生成页随本轮更新。`node scripts/dev/generate-guide.mjs` exit=0；`node scripts/dev/generate-guide.mjs --check` exit=0；文档生成后 `node scripts/checks/structure-check.mjs` exit=0，0 errors / 59 historical/external notes；`git diff --check` exit=0。

保全检查首次拒绝漏登的 WorkspaceContract.cpp（仅新增 ui_text→207 资源映射），保留日志；补入明确审阅清单后 `node build/text-layout-reuse/review.cjs` exit=0，root=15，60个本轮路径，未知改动0；四份原用户文档与本轮基线哈希一致。原三份 tracked 文档、未跟踪经验库与 .gitconfig 保留并排除备份，不读取本机配置内容。没有本机配置、凭证、build、vendor 入库。

实施提交 **4567cf4fbfaf246fd5dbfb893df62c2dce0e94d6**：`node build/opt-04/commit-backup.cjs "Load UI text from JSONL and reuse adaptive text layouts"` exit=0，正常 hooks 未绕过；60个审阅路径入库。`git -c safe.directory=D:/Projects/cred-ledger push origin HEAD:refs/heads/fix/round29-gateway-security-20261115` exit=0；同前缀 `ls-remote origin refs/heads/fix/round29-gateway-security-20261115` exit=0，远端与实施 hash 一致。证据为 backup-commit/push/remote.log。提交后 dirty 精确为原五项。

备份实绩以本回执、STATUS及两份生成文件限定收尾记录，最终收尾 hash 由交付报告提供，避免自引用；不重复产品测试、不强推、不合并、不部署。备份成功不代表未来路线、一万行或实机/live已完成。

## 15. 继续精简与开源替换审阅

2026-11-19；起点 dc73cde83e70eca467fd1bd634d3e920df63ecca。用户批准 §7 后继续 S3–S8，并追加要求给出开源替换的当前代码量，由用户选择库。复用三个既有子代理分别处理 UI、业务和 Node，父代理审阅接线、所有权、验证及交付。保全输入仍为原三份 tracked 文档、未跟踪经验库和本机 .gitconfig。

### 生产实现与删减

| 切片 | 唯一实现与实际消费者 | 删除与保留 |
|---|---|---|
| S3 | WorkspaceFields 的 Create/Read/Set/Layout；权限普通字段、Human/模型表单、API 字段实际调用；权限/API 操作区使用 LayoutButtons | 删除重复字段/标签工厂、列表转换、按钮算术；scope/endpoint/模型选择、确认与领域校验保留。主题/字号/一级列表只读详情/二级编辑保持；专用紧凑行未全部自适应 |
| S4 | CredFolderModel::query_folder_rows / folder_search_text；GUI PopulateTable/MatchesFilter 与 CLI list 两个真实消费者 | 统一快照来源索引及隐藏/秘密排除投影；GUI Unicode、CLI ASCII 大小写和原时间显示分别保留。GUI 原 CRUD 与 CLI upsert 仍调用原 append writer，不另造通用 CRUD API；完整编辑入口缩减未宣称完成 |
| S5 | CredEntityWrite::CommitEntityWrite；credential/service/placement 三个 writer | 追加→专用重读核验→失败回滚→成功结果只有一份；锁/CAS/备份仍在原位置，审计在成功后；文件净删13行 |
| S6 | CLI 单命令分派表、parse_integer_option、CredPlatform::wide_to_utf8 | CLI 净删98行；平台再删11行重复转换。命令/必要位置参数、JSON、范围、默认值、诊断与退出码保留。未引入 CLI11 或第二解析器 |
| S7 | WinHttpTransport 的三个 wil::unique_winhttp_hinternet | 删除30行 CloseHandle 调用，加入类型/include及借用 get 后文件净删29行。正常、早退及 sink 异常均按 request→connection→session 反向析构；错误码/超时/流限制保留。Broker/FilePicker 尚未扩展 |
| S8 | gateway-snapshot::createFolderSnapshot；credential/service/identity/binding/device loader 借用 | 启动预读五类 JSONL，缓存最新修订索引；每次借用 stat 比较 inode/size/mtimeNs/ctimeNs，变化即重读。原重复解析/逐行查找删除；不设后台定时器。placement/grant 每请求走原 CLI，不缓存授权结论 |

Node 缓存包含凭证行与秘密，文件改变时替换、进程退出时释放；没有秘密加密或新的持久副本。文件时间检查依赖本地文件系统事实；没有宣称它是跨文件原子快照。删除、rev 改变、binding 失效与 grant 到期仍由原回环专项验证。

### 当前产品代码量

以 `node scripts/dev/source-metrics.mjs --features` 的物理行计，包含空行/注释和全部自有产品层；第三方、测试、工具、构建不计。没有移动自有实现到 vendor 或压缩排版凑数。JSONL 单列且同时报告合计。

| 层/口径 | 当前行数 |
|---|---:|
| core | 8,513 |
| application | 624 |
| UI | 9,111 |
| adapters（含 Node） | 3,790 |
| host | 1,668 |
| resources 代码/RC | 16 |
| **全部自有产品源码** | **23,722** |
| 打包 JSONL | 659 |
| **源码加数据** | **24,381** |

相对 §14 的 23,835/659/24,494，同口径源码及含数据合计均净减 **113行**。UI+3、core+20，确实增加共享转换/查询接线；总量下降主要在 CLI、传输和平台重复实现，不能说所有层都减少，更不能把这次小切片称为已达一万行。

按文件主要职责唯一归属：凭证4,779、权限4,166、代理5,799、Git1,130；另外共享5,771、SSH577、混合宿主1,484、资源16。共享部分没有摊薄到四功能，也没有排除预算。core+application=9,137不能替代全产品总量。

### 由用户选择的开源替换清单

下表统计的是**现有候选实现范围**，不是承诺可净删同样多的行。新增声明/桥接/错误映射仍算自有产品；范围重叠不相加。精确函数起点、行数与清单保存在本机 `build/pipeline-reuse/library-lines.json`，产品总数在 metrics.log。

| 库/许可证 | 当前对应实现范围 | 可替代部分与保留成本 | 本轮状态 |
|---|---:|---|---|
| [socks-proxy-agent](https://github.com/TooTallNate/proxy-agents/tree/main/packages/socks-proxy-agent) / MIT | SocketReader + SOCKS5 握手108行；整个 gateway-transport149行 | 可替代手写 SOCKS5 报文/读取/TLS agent 装配；保留 route 的 HTTPS-only、代理协议限制、超时/错误映射与请求编排。10.1.0 要求 Node>=20，依赖 agent-base/debug/socks；不能把149行全部算净删除 | 读取官方 npm 元数据、README/许可证，包 SHA512 与 registry integrity 相符；未安装/集成，待用户选择 |
| [CLI11](https://github.com/CLIUtils/CLI11) / BSD-3-Clause | 四个通用解析/校验函数93行，Options16行，手写帮助57行，共166行候选 | 可替代参数存储/解析/帮助；仍需声明现有命令参数、映射退出码与诊断、Git helper 位置参数和重复 repo 行为。当前 CLI 业务处理不包含在166行中 | 未集成；新声明量可能抵消删量，待用户选择 |
| [Yoga](https://github.com/facebook/yoga) / MIT | 24个布局/列宽函数512行 | 其中包含 HWND/滚动/测量/选中状态工作，Yoga仅负责布局计算，保留桥接。main 的 C++20 与项目C++17有差异；不能把全部9,111行UI算作可替代 | 未集成，待用户选择并核对固定版本 |
| [WIL](https://github.com/microsoft/wil) / MIT | 剩余37个物理行出现 CloseHandle/CoTaskMemFree/LocalFree；FilePicker全文件44行 | 可继续统一 Broker/文件/COM 所有权；释放调用有些与业务同一行，37不是保证净删量，锁/flush/回滚保留 | 传输三个句柄已按先前授权接入；其他扩展待用户选择 |
| [libcurl](https://github.com/curl/curl) / curl license；[Boost.Beast](https://github.com/boostorg/beast) / BSL-1.0 | 同一个 WinHTTP .cpp/.h 共281行，二选一，范围重叠 | 可替代平台传输；仍需URL/代理/TLS/流限制/取消/错误和状态映射，Beast另需Asio/TLS后端；目前未证明净删减 | 均未集成，待用户选择 |

这些具体候选覆盖量不足以证明可从23,722直接降到一万。后续仍需继续收缩页面及业务装配；没有把库可处理的协议部分和授权/CAS/审计混算。

WIL 固定官方 NuGet 包 `Microsoft.Windows.ImplementationLibrary 1.0.250325.1`，SHA256 `b3e3ac9077c4f5f96bd8f90785bcae47bac6ba9688d896cd04422c8972ec5b2b`。resource.h 依赖闭包为7个原样头文件、878,472 bytes；LICENSE、ThirdPartyNotices 和来源摘要随库保留。现有 src/vendor include path 直接编译，无配置期联网或外部二进制。GitHub Git TLS 请求失败、元数据HTTP403限流，改用官方固定版本NuGet，不绕过API限额。仅使用所有权类型，没有启用WIL业务日志/错误策略；不隐藏第三方分发体积。

### 聚焦验证与失败

实际子命令/exit/耗时在 `build/pipeline-reuse/commands.jsonl`；本轮包装转发子进程退出码。未运行 Release、全量 CTest、SkipLive、真实 provider 或部署。

| 命令/证据名 | exit | 结果 |
|---|---:|---|
| `cmake --build --preset debug --target CredLedger cred cred_ui_tests cred_workspace_contract_tests cred_tests cred_entity_write_tests cred_placement_write_tests cred_broker_http_tests cred_broker_tests --parallel` | 0 | build-debug；受影响目标32.18s |
| `ctest --preset debug -R "^(cred_tests\|cred_entity_write_tests\|cred_placement_write_tests\|cred_broker_http_tests\|cred_grant_cli_contract_tests\|gateway_pipeline_tests\|application_boundaries)$" --output-on-failure` | 8 | domain：5/7；Git夹具仍无placement，Broker仍要求已删的v2/alias；保留原失败 |
| `cred_ui_tests --jsonl-editors examples/creds-demo` | 0 | api-editors：1.888s；记录/API错误留稿/预设/取消 |
| `cred_ui_tests --permission-forms examples/creds-demo` | 0 | permission-forms：2.617s；原scope/Human/模型/签发/撤销/CAS用例 |
| `node tests/integration/opencode_gateway_tests.mjs build/vs/bin/Debug/cred.exe` | 0 | 子代理snapshot-gateway：1.642s；现有即时状态/rev/binding/到期与H1–H4/M1–M3；证据在build/ui-pipeline-reuse |
| 三目标增量构建；上述核心/Broker/CLI三项重查 | 0 / 8 | build-fixes / domain-fixed；Broker108场景及CLI通过，Git新增placement契约漏identity，失败保留 |
| 单cred_tests构建及诊断重查 | 0 / 8 | build-git-diagnostic / git-diagnostic；定位缺失identity；限定一次诊断，没有改业务旁路 |
| 单cred_tests构建及重查 | 0 / 0 | build-git-final / git-final；补齐合成契约后通过1.23s |
| `ctest --preset debug -L ui-smoke --output-on-failure` | 0 | ui-smoke；本轮一次同屏双语，0.67s，无DPI/尺寸矩阵 |
| CLI/平台最终增量构建及CLI契约 | 0 | build-cli-final / build-platform / cli-final；最终UTF-8复用已编译，原CLI四例通过 |

修正既有测试时删除两个设备别名场景，缺placement改断言拒绝；保留当前正向和失败核验，不恢复已授权删除功能。新增共享查询断言沿用 cred_tests；没有为待删能力添加新套件。UI原残影/abort/焦点历史仍开放，当前专项通过不能替代实机/live验收。

### 交付与保全

计划 §7、开发手册、源码/测试索引和 STATUS 同步；最终文档/生成页/保全及限定Gitea备份结果在本节收尾记录。继续保留用户原输入，不读取或操作本机 .gitconfig；备份排除凭证、本机配置和build。WIL原样依赖是本轮明确新增范围，其余vendor保持原样。

首次生成/漂移检查exit=0；结构检查exit=1，仅两个WIL目录未登记/缺索引错误。按既有第三方规则将准确路径 src/vendor/wil 加入 registry 的 exemptDirectories，保持上游内部无自有索引，没有扩大为整个vendor或跳过自有源码。原失败 structure.log 保留。

登记后 generate-guide/--check 均exit=0；structure-final exit=0，0 errors / 59 historical/external notes。preserve exit=0：四份原文档SHA256一致，.gitconfig未读取，根实际15项。review exit=0：40个明确备份路径、未知改动0；WIL七头文件/许可与固定包逐字节一致，原vendor未改；限定diff --check exit=0。新增文件都进入相应父导航，第三方内部保持上游规则。限定备份随后正常commit/push，不强推/合并/部署；实施hash在收尾后记录。

实施备份 **db431ef2b5a34b99f7517a89685c93d16ede5a93**：正常commit（40个明确路径）exit=0；`git -c safe.directory=D:/Projects/cred-ledger push origin HEAD:refs/heads/fix/round29-gateway-security-20261115` exit=0；同前缀ls-remote exit=0，远端与本地hash一致。backup-commit/push/remote日志保存于本轮证据目录。提交后四份原文档哈希仍一致，根15项。最终仅本回执、STATUS及两份生成文件收尾记录备份结果，不重复产品测试；收尾hash由最终答复提供以避免自引用。

## 16. 开源选型核实与生产替换

2026-11-19；起点 **d2da433b1cf8831b44671d5aaafd9111b3e2d709**。用户在§15候选清单后授权实施，并要求核对GitHub星数和网上评价后选择开源实现。复用既有子代理处理WIL所有权及CLI11独立评估，父代理完成公开资料核实、SOCKS生产替换、接线审阅和交付；没有为候选库预建框架。

### 星数、许可证与公开反馈

GitHub仓库API采集时间 **2026-11-19 11:30 UTC**；下表均未归档，最近推送日期为UTC。星数反映仓库普及度，不能单独证明代码质量；proxy-agents为monorepo，星数不是单个SOCKS包的评分。

| 仓库 | GitHub星数 | 最近推送 | 许可证 | 本轮决定 |
|---|---:|---|---|---|
| [TooTallNate/proxy-agents](https://github.com/TooTallNate/proxy-agents) | 1,170 | 2026-11-17 | socks-proxy-agent及本次全部运行依赖均MIT | **采用socks-proxy-agent 10.1.0**替换手写协议 |
| [microsoft/wil](https://github.com/microsoft/wil) | 3,000 | 2026-11-18 | MIT | **扩展既有固定1.0.250325.1**到Broker和选择器 |
| [CLIUtils/CLI11](https://github.com/CLIUtils/CLI11) | 4,526 | 2026-11-19 | BSD-3-Clause | 探针可用，但当前切片未证明净收益，暂不引入 |
| [react/yoga](https://github.com/react/yoga)（原facebook/yoga跳转） | 18,959 | 2026-11-17 | MIT | 当前main要求C++20，项目为C++17；HWND/测量/滚动桥接仍需保留，暂不引入 |
| [curl/curl](https://github.com/curl/curl) | 43,588 | 2026-11-19 | curl license | 同一281行WinHTTP范围还需适配，暂无净删除依据 |
| [boostorg/beast](https://github.com/boostorg/beast) | 4,835 | 2026-11-15 | BSL-1.0 | 还需Asio/TLS后端和错误映射，暂无净删除依据 |

许可证按实际包LICENSE/官方正文核实；CLI11/curl的GitHub API显示NOASSERTION，不据此判断闭源。公开反馈包括第三方维护评价、真实下游使用和用户缺陷报告，各自证据不同：

- [Snyk Advisor](https://snyk.io/advisor/npm-package/socks-proxy-agent)页面给socks-proxy-agent **78/100**，维护为 **Healthy**，普及度为 **Influential project**，社区为 **Limited**、维护者2人；页面显示该直接包无已知安全问题。这是该页面的评估，不是本项目完成了全部传递依赖安全审计。
- [npm下载API](https://api.npmjs.org/downloads/point/last-month/socks-proxy-agent)实际返回2026-10-20至2026-11-18共 **289,828,979** 次下载；[npm自身网络agent 5.0.2](https://registry.npmjs.org/@npmcli%2fagent/latest)声明依赖`socks-proxy-agent ^10.0.0`。下载量和生产消费者说明生态使用，不冒充人工好评。
- [上游issue #437](https://github.com/TooTallNate/proxy-agents/issues/437)报告IPv6代理host带方括号；调用层作一处去括号修正，上游文件保持原样。[超时报告 #256](https://github.com/TooTallNate/proxy-agents/issues/256)及TLS主机名反馈促使本轮实际检查显式握手超时和证书主机名拒绝。没有将monorepo中其他PAC/HTTPS代理包的缺陷混称为当前SOCKS包功能。
- CLI11官方发布包2.7.2及[vcpkg配方](https://github.com/microsoft/vcpkg/blob/master/ports/cli11/vcpkg.json)均核实；公开MSVC问题有修复记录。独立MSVC/C++17探针16案为9相同/7不同，差异涵盖布尔内联值、缺值和未知参数。现有解析器约85行，完整迁移需17命令声明及消费者/诊断映射，未证明新增量小于删除量；不为采用库堆叠语法兼容层，也不把CLI11评价为质量差。
- WIL有Microsoft维护、公开更新及官方Windows使用说明；本轮没有找到可量化的独立用户评分，不杜撰“网上一致好评”。Yoga/curl/Beast核实了维护和许可证，但没有足以支持本项目立即迁移的净收益证据。

原始API/页面、CLI11包摘要及探针在本机`build/library-adoption/`。普通搜索页和部分raw GitHub请求超时，改用可达的官方API/registry；调查不是完整互联网口碑普查。

### 真实替换与分发代价

| 生产位置 | 实际变化 | 保留的业务/平台边界 |
|---|---|---|
| gateway-transport | 149→36行；删除SocketReader、手写SOCKS报文/分片读取和TLS装配，调用SocksProxyAgent | HTTPS-only；显式端口；仅socks5/socks5h且均远程解析目标；原无认证握手；显式timeout；连接/TLS失败仍先进入原502分支。认证/授权/脱敏/审计阶段未改 |
| CredBroker | 四个CreateFile句柄使用unique_hfile，PROCESS_INFORMATION使用unique_process_information，净删3行 | INVALID_HANDLE_VALUE语义；输出句柄/进程关闭时机；超时/终止、环境、秘密擦除、原诊断和审计 |
| UiFilePicker | SDK ComPtr管理COM接口，WIL管理CoTaskMem字符串；行数持平 | 选取/取消、最多16文件与本地路径行为；没有新增WIL COM头文件 |

七个MIT运行包固定为`socks-proxy-agent 10.1.0`、`agent-base 9.0.0`、`debug 4.4.3`、`ms 2.1.3`、`socks 2.8.10`、`ip-address 10.7.6`、`smart-buffer 4.2.0`。Node要求 **>=20**，本机为24.16.0。`src/vendor/proxy-agents`保留完整发布运行包、七份许可证、package-lock的官方URL/SHA512；总计 **107文件、756,142 bytes**，其中 **104个上游文件逐字节符合官方归档**。未执行生命周期脚本，未安装开发依赖或可选peer，克隆后无需联网/npm install。WIL仍用原七头文件，未增加依赖闭包。

第三方运行文件以准确Git属性路径禁止自动行尾转换；registry仅登记准确第三方目录为索引豁免。自有网关适配/IPv6修正仍在src/adapters并计入预算，没有把自有业务移到vendor。选择了库不代表启用其全部能力，入口没有增加PAC、环境代理、SOCKS4或代理密码选项。

### 当前代码量

按同一个`node scripts/dev/source-metrics.mjs --features`物理行口径，包含空行/注释及全部自有UI、适配器、宿主；排除第三方、测试、工具和构建。

| 层 | 行数 |
|---|---:|
| core | 8,513 |
| application | 624 |
| UI | 9,111 |
| adapters | 3,674 |
| host | 1,668 |
| resources代码/RC | 16 |
| **全部自有产品源码** | **23,606** |
| 打包JSONL | 659 |
| **源码加数据** | **24,265** |

相对§15同口径 **净减116行**，传输−113、Broker−3、选择器持平。按文件主要职责唯一归属：凭证 **4,779**、权限 **4,166**、代理 **5,683**、Git **1,130**；共享 **5,771**、SSH **577**、混合宿主 **1,484**、资源 **16**仍全部计入。**少于一万未完成**；不能把9,137行core+application当作全产品，也不能声称库替换已经解决剩余页面/业务装配重复。

### 聚焦验证与失败保留

实际命令、退出码和日志在`build/library-adoption/commands.jsonl`及同名log；下列均为本轮实际运行，不引用历史PASS。

| 命令/证据 | exit | 结果 |
|---|---:|---|
| `cmake --build --preset debug --target CredLedger cred_ui_tests cred_broker_tests --parallel` | 0 | build-wil，7.10s，受影响目标 |
| `ctest --preset debug -R '^cred_broker_tests$' --output-on-failure` | 0 | broker，1/1，0.84s |
| `node tests/integration/opencode_gateway_tests.mjs build/vs/bin/Debug/cred.exe` | 0 | gateway，1.63s；原认证/rev/binding/到期及H1–H4/M1–M3 |
| `node tests/integration/gateway_pipeline_tests.mjs` | 0 | gateway-stages；现有阶段专项 |
| `node build/library-adoption/socks-check.mjs`（仅进程级NODE_EXTRA_CA_CERTS） | 0 | socks-loopback，0.20s；真实回环SOCKS5→TLS，两scheme远程DNS/无认证、分片响应、body/header/path、拒绝、100ms握手超时、证书主机名拒绝、协议限制 |
| `node "C:/Program Files/nodejs/node_modules/npm/bin/npm-cli.js" ls --prefix src/vendor/proxy-agents --all --offline` | 0 | dependency-tree，完整固定运行依赖图 |
| `node build/library-adoption/verify-vendor.cjs` | 0 | vendor-verify-final；七归档SHA512、104发布文件字节、七许可证、锁文件一致 |
| `node scripts/dev/source-metrics.mjs --features` | 0 | metrics；23,606/659/24,265 |
| `ctest --preset debug -L ui-smoke --output-on-failure` | 0 | ui-smoke，本轮一次同屏双语，1.50s |

下载路径失败保留：npm.ps1被本机执行策略拒绝；直接spawn npm.cmd为EINVAL；一次15s上限/零重试的npm安装遭ECONNRESET后停止，改用官方registry fetch、npm已有semver解析、逐包SHA512校验解包，不手写版本解析器。CLI11探针初版漏两选项声明，修正后一次重跑；首次vendor校验只识别LICENSE，因ms使用license.md而失败，修正核验器识别真实文件名后通过，无上游内容修改。

SOCKS验证只使用127.0.0.1和build内临时虚构证书，未安装证书到系统，未添加产品跳过TLS验证选项；证书/私钥不入库。选择器交互仍只有编译证据，未执行原生弹窗实机验证。没有Release、全量CTest、正式SkipLive、DPI矩阵、provider请求或部署；OPT-02历史UI问题及真实桌面/live仍开放。

### 交付与保全

计划§7、开发手册、源码导航、STATUS及离线页随本轮更新；原五项用户材料排除限定备份。最终生成/漂移、结构、保全、审阅和Gitea实绩在本节收尾记录。备份成功与验收状态分别报告。

`node scripts/dev/generate-guide.mjs`、随后`--check`均exit=0；`node scripts/checks/structure-check.mjs` exit=0，0 errors / 59 historical/external notes。`node build/library-adoption/evidence.cjs preserve` exit=0：四份原用户文档SHA256不变，未读取本机.gitconfig，根实际15项。`node build/library-adoption/review.cjs` exit=0：121个明确文件、未知改动0、限定`git diff --check` exit=0，新增第三方目录逐文件纳入清单，其余历史vendor不变。未提交原三份tracked改动、未跟踪经验库/.gitconfig，以及任何build生成物；备份沿原分支正常提交/非强制push，不合并或部署。

首次暂存审阅exit=1：`git diff --cached --check`发现debug/smart-buffer发布文档自带尾空白和LICENSE末尾空行。保留原日志，不改上游；将准确的`src/vendor/proxy-agents/node_modules/**`属性设为`-text -whitespace`，保留发布字节，自有代码及包装元数据继续检查空白。随后重新核验暂存发布字节及自有diff，不将上游格式当作本项目修复项。

`review-stage-final` exit=0：暂存精确121文件，104个上游文件的Git暂存字节与官方归档一致，`git diff --cached --check` exit=0。最终guide生成/`--check`和structure-final均exit=0；结构仍为0 errors / 59 historical/external notes。

实施备份 **9765d2fe9abf9ebd3ccd1f4dfc1334f4e2469559**：`node build/opt-04/commit-backup.cjs "Replace handwritten SOCKS transport with pinned open-source agent"` exit=0，普通hooks未绕过；`git -c safe.directory=D:/Projects/cred-ledger push origin HEAD:refs/heads/fix/round29-gateway-security-20261115` exit=0；同前缀`ls-remote origin refs/heads/fix/round29-gateway-security-20261115` exit=0，远端与本地hash一致。backup-commit/push/remote日志保留。实施提交后dirty精确为原五项，无本机配置/凭证/build入库。最终仅本回执、STATUS和两份生成文件记录实绩并正常备份，收尾hash由最终答复提供以避免自引用；一万行、全部UI/业务收缩和实机/live未宣称完成。

## 17. 编号分层共享阶段与首页首次绘制

2026-11-19；起点 **2858127a019083ee4fade87cb3c819b43c3f56c9**。用户要求继续做类似参考仓L0/L1的实际分层并发掘同层复用，同时修复首页首次进入闪烁。复用既有两个子代理负责JSONL输入与首页，父代理负责查询/命令复用、编号结构、接线、审阅和验证。参考仓Novrl_AI/src/pipeline只读观察L0–L7目录/职责，不复制其Python业务或强设八层。

### 实际结构与复用

| 层/位置 | 唯一实现与真实消费者 | 删除/保留 |
|---|---|---|
| [L0-Input](../../src/pipeline/L2-Common/INDEX_3.md) | JsonlReader；load_contracts、load_file_rows、max_rev_for_key、load_grants四入口 | 删除重复BOM/CRLF/行号/空行/解析；含新接口净减5行。借用istream，输出当前物理行号/文本/JSON，不缓存历史或授权结论；文件打开、错误文案/码、grants badbit及两种既有空白规则留调用点 |
| [L1-Projection](../../src/pipeline/L2-Common/INDEX_3.md) | SnapshotQuery；GUI/CLI列表调用query_folder_rows/folder_search_text；EntityWrite、ServiceApi、AuthResolver调用find_unique_row | 只投影调用方快照；唯一性扫描共用，匹配id/组合key、墓碑、active及错误优先级保留在谓词/调用方。GUI Unicode/CLI ASCII过滤保持；不读文件、不写入 |
| [L2-Commands](../../src/pipeline/L2-Common/INDEX_3.md) | CredEntityWrite/CredEditCommands从core直接迁入；credential/service/placement、GUI编辑/撤销及CLI实际消费者 | 六处CAS检查共用CheckRevision、三处预览共用PreviewEntityWrite；锁/备份重读/追加/核验/回滚已有共享阶段保留。实体专用校验、检查顺序、错误文字、成功后审计保持；EntityWrite.cpp从923→886行净删37行，无旧路径副本 |
| [L3-UseCases](../../src/pipeline/INDEX_2.md) | 原application的Grant/Git/BrokerHTTP直接迁入；权限页/Git页/Broker认证入口委派 | 沿用已存在具名编排；搬家不计为逻辑净删除。Broker私有认证后执行边界、依赖注入和HTTP/退出码保持 |
| Broker清理 | 使用已有WIL scope_exit统一临时文件删除与环境恢复/密码清零 | 正常时序保持；新增失败路径清理已创建的兄弟临时文件、异常恢复环境，无新增WIL依赖。该小切片由既有子代理先误按旧任务完成，父代理审阅后纳入而非假称首页修复的一部分 |

所有真实include/CMake/当前导航已接新路径，原src/application空目录已验证为空后删除，core的四个命令文件直接移走；不留转发头或双实现。历史回执保留当时文字路径，现有链接改指新文件，本节给出迁移映射。现有cred_ui/cred_folder_core/cred_legacy/可执行目标及测试名保持。source-metrics继续统计整个src，新增pipeline全计；旧application_and_core统计改为core_and_pipeline，完整product_budget口径不变。

边界检查增加L0–L3逆向include、UI/host入口反向依赖、低层adapters/Windows/fstream拒绝；三个build内负例证明规则有效。它仍是源码约束，不是完整C++传递依赖图。core仍包含模型/读取/修订写入，L2仍调用平台和仓储；未宣称全仓纯层、独立库或所有四功能都已统一成同一条万能管线。Node沿用gateway真实阶段，通过CLI消费共享授权，不引入第二个跨语言实现。

### 首页闪烁修复

源码可确定的触发链是CreateAppWindow→WM_CREATE→ReplaceView→Navigate中提前ShowWindow(SW_RESTORE)，随后RunApplication才按启动show参数再次显示；PageLayer在尺寸/裁剪设置前显示候选页；LayoutWelcome每次WM_SIZE同步RDW_ERASE/ALLCHILDREN/UPDATENOW；75ms服务轮询每次无条件写控件并使整页失效。

现在WM_CREATE只创建/布局，CreateAppWindow返回隐藏窗口，由RunApplication统一首次显示；导航先布局再显示候选，WM_SETFOCUS恢复有效页面焦点。首页创建隐藏，布局只安排合并绘制，不提前擦除背景；WM_PAINT自行覆盖无效区。running/pending显示事实不变时不改控件、不安排重绘，变化时仅更新状态胶囊/底部文字区域。没有启用整窗WS_EX_COMPOSITED、换主题/字号/布局或改变轮询及服务授权逻辑。PageLayer新增可延后显示参数，其他调用保持原默认语义。

现有同屏双语冒烟新增有限断言：创建期间顶层隐藏；相同状态通知无无效区域；状态变化仍更新胶囊和文字；随后原导航/返回继续工作。这证明触发路径修正，**不是人工肉眼首次进入闪烁已在用户机器验收**；OPT-02旧残影/焦点/abort问题未一并宣称关闭。

### 代码量

同口径物理行，含空行/注释和全部自有UI/适配/宿主/新pipeline；第三方、测试、工具和构建排除。当前产品源码 **23,602**，打包JSONL **659**，合计 **24,261**；比§16净减 **4行**。层级迁移不计为删除，读写去重的下降被新接口/接线与首页显示控制的增加部分抵消；不能把此次编号结构称为大幅精简或达到一万行。

| 层 | 行数 |
|---|---:|
| core | 7,283 |
| pipeline（L0–L3全部） | 1,828 |
| UI | 9,132 |
| adapters | 3,674 |
| host | 1,669 |
| resources代码/RC | 16 |

按文件主要职责唯一归属：凭证4,740、权限4,145、代理5,681、Git1,130；共享5,828、SSH577、混合宿主1,485、资源16。全部计入预算，不摊薄共享。下一轮优先同层仍混合的字段/当前修订投影和普通CRUD/实体writer重验边界，不靠多建文件证明优化。

### 聚焦验证与实际失败

证据位于本机`build/layered-pipelines/commands.jsonl`及同名log，包装转发真实子进程退出码。未运行Release、全量CTest、SkipLive、DPI/尺寸矩阵或live。

| 命令/证据 | exit | 结果 |
|---|---:|---|
| `cmake --build --preset debug --target CredLedger cred cred_ui_tests cred_tests cred_grants_tests cred_grant_write_tests cred_entity_write_tests cred_placement_write_tests cred_edit_commands_tests cred_broker_tests cred_pipeline_tests --parallel` | 0 | build-debug，32.04s；受影响产品/测试构建，CMake自动重生成 |
| `ctest --preset debug -R '^(cred_tests\|cred_grants_tests\|cred_grant_write_tests\|cred_entity_write_tests\|cred_placement_write_tests\|cred_edit_commands_tests\|cred_broker_tests\|cred_pipeline_tests\|cred_grant_cli_contract_tests)$' --output-on-failure` | 0 | domain，9/9，5.13s |
| `ctest --preset debug -L ui-smoke --output-on-failure` | 0 | ui-smoke，本轮一次同屏双语，1.69s，含显示/重复重绘断言 |
| `node scripts/checks/application-boundaries.mjs` | 0 | boundaries/boundaries-final，0 errors，保留Broker可信边界 |
| `node build/layered-pipelines/check-layer-guards.mjs` | 0 | layer-guards，干净基线及三个逆向/平台/入口负例 |
| 修正误替换后的受影响Debug增量构建，另含cred_http_access_policy_tests/cred_broker_http_tests | 0 | build-http-corrected，17.73s，所有当前产品重新链接 |
| `ctest --preset debug -R '^(cred_http_access_policy_tests\|cred_broker_http_tests)$' --output-on-failure` | 8 | http-final：Broker HTTP通过3.13s；策略2211断言有5个旧夹具失败，原日志保留 |
| 单cred_http_access_policy_tests构建及同名单项ctest | 0 / 0 | build-policy-fixture / policy-fixture-final；0.88s，夹具改正后通过 |
| `node tests/integration/opencode_gateway_tests.mjs build/vs/bin/Debug/cred.exe` | 0 | gateway-final，真实合成回环；当前状态/模型/修订/到期及H1–H4/M1–M3 |
| `node scripts/dev/source-metrics.mjs --features` | 0 | metrics-final，23,602/659/24,261 |

父代理第一次路径脚本把application/过宽替换为pipeline/L3-UseCases/，误触MIME和四个第三方文件；审阅发现后停止该脚本，将其收窄为精确application/Cred路径，撤销全部13处受影响文件的MIME/注释变更。四个第三方文件按HEAD内容与原checkout过滤规则还原，最终vendor差异0；没有将修改第三方混入交付。原先通过的检查不充当该HTTP错误的验证；随后重新构建并追加上表HTTP/网关检查。部分脚本/补丁初次因父目录未建、预期诊断不同或重复目标而失败，未产生半成品后继续，日志保存在build任务目录。

HTTP策略5个失败是旧夹具期望无placement时allow，与此前用户授权收窄后的必须登记契约冲突；仅把允许场景补入present placement，添加无登记placement_denied断言，并删除夹具中已废弃usable_on，未改生产授权规则。限定一次修正/单目标重跑后通过。首次structure-before-docs exit=1有9项：待补§17锚点、三条旧源码链接和离线生成物；源链接已改，完成本文后重生成再检查，不扩大扫描豁免。

### 交付与保全

计划§8、当前手册、pipeline/core/UI/源码导航、STATUS及离线页随本轮更新。原三份tracked文档、未跟踪经验库及.gitconfig继续保全并排除；不读取本机配置内容。根实际15项，第三方最终无改动。生成/结构/限定审阅及已授权Gitea备份实绩在本节收尾记录；备份与验收状态分别报告。

迁移误替换修正后，`ctest --preset debug -R '^cred_pipeline_tests$' --output-on-failure` exit=0（pipeline-final，0.21s），不重复全部领域/UI。`node scripts/dev/generate-guide.mjs`及`--check` exit=0；`node scripts/checks/structure-check.mjs` exit=0，0 errors / 59 historical/external notes。`node build/layered-pipelines/review.cjs` exit=0：66个明确原/新路径，未知改动0，vendor最终差异0；限定`git diff --check` exit=0。保全再次exit=0：四份原文档SHA256一致、.gitconfig未读取、根15项。其后仅随收尾文字重生成指南，不重复产品测试；按相同66路径清单暂存、正常hooks提交和非强制push。

限定实施备份 **28c2b8e82f85ca0728ba02e90a0f8813a7a45e8e**：`node build/opt-04/commit-backup.cjs "Share numbered pipeline stages and defer homepage painting until layout"` exit=0，正常hooks未绕过，66个原/新路径识别为55个含rename变更；`git -c safe.directory=D:/Projects/cred-ledger push origin HEAD:refs/heads/fix/round29-gateway-security-20261115` exit=0；同前缀`ls-remote origin refs/heads/fix/round29-gateway-security-20261115` exit=0，远端hash与本地一致。backup-commit/push/remote日志保留，实施提交后dirty精确为原五项。无凭证、本机配置、build或vendor修改入库，不强推/合并/部署。最终仅本回执、STATUS和两份生成文件记录实绩并普通备份；最终收尾hash由答复提供，避免自引用。备份不代表一万行、全部分层或首页实机肉眼验收完成。

## 18. 全 src 分层与分支迁移

2026-11-19；实际基线9beee817b5560c9b6a03084b50f86db1a2f105fe。用户确认全部自有src都要具备层级、阶段顺序和分支，并进一步明确层数可按实际需要增减。已按[计划§9](../design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md#9-全-src-分层与分支执行批)实施；原§17只覆盖局部pipeline的限制由本节替代，不恢复已授权删除的旧后端/兼容功能。

### 实际结构与阅读路线

自有实现/资源全部在[src/pipeline](../../src/pipeline/INDEX_2.md)，src直接子项为pipeline、vendor和INDEX_1.md。原host/ui/core/adapters/resources/legacy及局部L0–L3目录已迁出；逐目录索引按实际深度重建，只清理已核实为空的旧目录。194个原产品文件全部有唯一去向，另增加CredFolderProjection.cpp和UserPreferences.h，无转发头/旧业务副本；vendor原地保留。编号是本次实际组织，不是固定层数或全请求必须遍历的模板。

| 层/分支 | 当前物理行 | 实际职责与链路 |
|---|---:|---|
| L0-Pre | 1,669 | GUI/CLI参数、启动装配；调用工作区及功能用例 |
| L1-Core | 923 | grant判定、UTC、代理状态、公共值类型/HTTP契约、流式脱敏；不依赖具体I/O或窗口 |
| L2-Common | 5,209 | Storage读取/投影/写入与审计，Platform系统能力，Presentation共享控件/契约，Resources打包数据 |
| L3_1-Credentials | 4,320 | L4_1_1-Query→L4_1_2-Mutate→L4_1_3-Present |
| L3_2-Permissions | 3,677 | L4_2_1-Resolve→L4_2_2-Authorize→L4_2_3-Present |
| L3_3-Proxy | 5,456 | L4_3_1-Policy→L4_3_2-Request；L4_3_3-Runtime→L4_3_4-Present两支线 |
| L3_4-Git | 1,506 | L4_4_1-Plan→L4_4_2-Execute→L4_4_3-Present |
| L3_5-Preferences | 143 | L4_5_1-Config→L4_5_2-Present |
| L5-Workspace | 726 | 首页、主窗口、会话和功能装配 |

GUI/CLI是输入端，Present同时承接用户输入和结果；编号不表示所有include按数字单向递增。请求的前后顺序仍由实际函数调用决定，异步启停仍为显式状态转换。领域分支间只共享实际查询/契约；L1、L2不反向引用功能或装配端。原CMake目标、可执行文件和测试名保持，目录层级不等于新增物理库隔离。

最短审阅路线：L0 CredCli / L5 AppWindow→各分支Present→凭证EntityWrite、权限GrantUseCase、GitUseCase或ProxyRuntime / Broker认证入口→共享Storage / L1规则→具体writer/transport→原同名测试。Node入口及九个阶段模块共同迁到Proxy Request/gateway；相对vendor import、测试import、run-gateway及Run-GatewayTask脚本均已修正。不启动真实任务或修改安装状态。

### 实际分层与复用

| 原问题 | 唯一实现及生产消费者 | 行为与删减边界 |
|---|---|---|
| FolderModel混合文件操作与字段投影 | CredFolderProjection.cpp承接字段约束/顺序、快照查找、编辑转换、时间显示；GUI/CLI及writer继续用同一公开接口 | 384行原函数体逐字迁出，拼接摘要3400c2e9c4713d94f58b9b8c21aa6eafbeb4b0491ce71e856fafed0d1ceabf8c；Model 1126→739，新Projection398，合计增11行。时间显示仍依赖系统时区，不冒称完全纯函数 |
| 多页重复reset/add/select下拉操作 | UiControls::SetChoices；WorkspaceFields、CredAuditDialog、CredPermissionDialog、CredPermissionForms共五个生产调用点 | 删除对应重复循环及不可达Hours分支，保留标签/顺序/索引；Hours仍用原专用Populate。含接口净增6行，不把去重虚报为净减 |
| 共享页反向依赖工作区导航/图标 | AppCommands/AppActions/AppIcon归L2 Presentation；工作区/凭证页及多个弹窗共同消费 | 直接迁移唯一实现，无上层依赖豁免 |
| 共享字段依赖凭证页，偏好快照依赖持久化API | NetworkView共享投影归Storage；UserPreferences.h只放数据，Config API仍归Preferences | 窗口会话与Git/权限草稿不再间接引入保存API；实际调用者补显式include |
| L1误放依赖具体服务策略/审计的helper | HttpTransportPolicy归Proxy Policy，BrokerProtocol归Proxy Request | 根据真实依赖校正位置，L1保留纯契约；不放宽低层检查 |

其余JSONL四入口、GUI/CLI SnapshotQuery、三域唯一性扫描、实体CAS/预览/提交、grant/Git用例、Broker私有授权后执行和Node阶段均沿用已接通的共享生产实现。本轮未新增通用pipeline执行器、缓存失效框架、兼容后端或自动重试功能。首页此前布局后显示/状态不变不重绘逻辑原样保留，当前一次同屏双语冒烟继续通过，肉眼首次闪烁仍待实机复核。

### 完整代码量与未完成项

全部自有产品含UI、平台、入口、RC和注释/空行：**23,629行**；JSONL **659行**；合计 **24,288行**。对照§17源码23,602行，**净增27行**：职责分离和显式数据/调用装配增加，目录移动不计删除。186个产品源文件；四功能按文件主职责唯一归属为凭证4,740、权限4,139、代理5,681、Git1,130，另共享5,861、SSH577、混合宿主1,485、资源16；合计一致，公共代码不平均摊薄。Node/WIL等第三方、tests、scripts、构建不计预算。全owned清单的src总量与product_budget再次断言相等。

**严格少于一万仍未完成，本批不能称代码量目标达成。** 结构完成也不等于所有函数已纯化：CredCli仍有1485行混合命令分派，Broker保留HMAC/重放/非HTTP分派，Model739行仍包含JSONL加载和修订写入，Projection包含本地时区展示，功能Present仍拥有各自确认/状态。这些是下一轮可审阅的具体压缩边界；没有把保留业务契约默认为可删，也未将全部23k中的额外13k直接判作多余功能。真实桌面/live、旧OPT-02焦点/abort/残影和跨文件一致性承诺均未验收。

### 当前验证、失败与调查范围

本机证据build/whole-src/commands.jsonl及同名日志转发子进程真实退出码；原失败未覆盖。整个src和PCH/RC路径受影响，因此构建一次Debug全部既有目标；无Release、全量CTest、正式SkipLive或人工DPI/尺寸矩阵。编辑专项内部固有的三个DPI步骤随既有--pipelines执行，不另开矩阵。

| 命令 | exit | 本轮事实 |
|---|---:|---|
| cmake --build --preset debug --parallel | 1 | build-debug：所有产品/其余目标编译链接，workspace测试依赖旧间接UserConfig声明失败 |
| 同命令一次增量 / 单workspace目标 | 1 / 1 | build-debug-corrected、build-workspace-explicit：父代理无锚点补丁误把include放到文件末尾，随后一次PowerShell内联JS转义失败，均未解决声明顺序；保留日志，不称通过 |
| cmake --build --preset debug --target cred_workspace_contract_tests --parallel | 0 | build-workspace-fixed：限定检查头尾后，用精确补丁将include放在函数前；3.51s。其余目标此前本轮已编译链接，不再机械重复全构建 |
| ctest --preset debug -R '^(cred_tests|cred_pipeline_tests|cred_entity_write_tests|cred_grant_write_tests|cred_edit_commands_tests|cred_broker_http_tests|cred_grant_cli_contract_tests|cred_git_tests|cred_auth_cli_tests)$' --output-on-failure | 0 | domain：9/9，7.06s |
| ctest --preset debug -R '^(opencode_gateway_tests|opencode_adapter_tests|gateway_pipeline_tests)$' --output-on-failure | 0 | node-paths：3/3，2.79s；临时夹/回环，无provider |
| ctest --preset debug -L ui-smoke --output-on-failure | 0 | ui-smoke：一次同屏双语，1.84s |
| build/vs/bin/Debug/cred_workspace_contract_tests.exe --pipelines | 0 | editor-preferences：138条检查，5.18s |
| node scripts/checks/application-boundaries.mjs | 0 | boundaries：L1/L2真实方向、旧include、pipeline覆盖、六用例精确依赖/I/O、Broker私有可信入口、ProxyState/CMake检查保留；无导航依赖豁免 |
| node tests/integration/structure_checks_tests.mjs | 0 | structure-fixtures：原目录/链接/预算/元数据/只读反例及新增打包JSONL漂移反例通过 |
| node scripts/dev/source-metrics.mjs --features --all-owned | 0 | 完整产品/分支/阶段/功能与all_owned总量一致 |
| node build/whole-src/source-audit.cjs | 0 | 194映射逐文件比对：183个仅精确路径变化/内容不变；11个实现调整与两新增文件单列。资源内容不变，RC只修include |

有界修复说明：首次workspace失败后只检查显式依赖及文件头尾，没有改授权/偏好行为；前两次修复未成功是父代理补丁/转义错误，最终单目标通过后停止产品重跑。初次review发现迁移脚本误更新历史AIDM-S1-VERIFICATION.json中的路径，已从原HEAD精确恢复整份字节，历史摘要不改成新路径；该文件最终无diff。初次本地创建证据目录被沙箱拒绝后按授权范围提升，未改其他目录。子代理结构fixture首次spawn受沙箱限制失败，提升临时合成子进程后通过；16个内存依赖反例覆盖白名单/认证/低层/入口/覆盖规则，非新增长期套件。

### 逐文件迁移映射

下表覆盖194个自有产品实现/资源，旧目录没有副本。旧索引按新目录职责重建，目录去向不表示旧混合目录整块搬到一个错误层。历史回执的字面路径按本表解释；可点击导航改指实际新目标，历史命令/摘要保持当时含义。新增Projection与UserPreferences见上文。

| 原路径（相对src） | 当前路径（相对src） |
|---|---|
| adapters/CredBroker.cpp | [pipeline/L3_3-Proxy/L4_3_2-Request/CredBroker.cpp](../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp) |
| adapters/CredBroker.h | [pipeline/L3_3-Proxy/L4_3_2-Request/CredBroker.h](../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.h) |
| adapters/CredBrokerAuth.cpp | [pipeline/L3_3-Proxy/L4_3_2-Request/CredBrokerAuth.cpp](../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp) |
| adapters/CredBrokerAuth.h | [pipeline/L3_3-Proxy/L4_3_2-Request/CredBrokerAuth.h](../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.h) |
| adapters/CredGitConfig.cpp | [pipeline/L3_4-Git/L4_4_2-Execute/CredGitConfig.cpp](../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp) |
| adapters/CredGitConfig.h | [pipeline/L3_4-Git/L4_4_2-Execute/CredGitConfig.h](../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.h) |
| adapters/CredGitCredential.cpp | [pipeline/L3_4-Git/L4_4_2-Execute/CredGitCredential.cpp](../../src/pipeline/L3_4-Git/L4_4_2-GitCredential.cpp) |
| adapters/CredGitCredential.h | [pipeline/L3_4-Git/L4_4_2-Execute/CredGitCredential.h](../../src/pipeline/L3_4-Git/L4_4_2-GitCredential.h) |
| adapters/CredHttpTransport.cpp | [pipeline/L3_3-Proxy/L4_3_2-Request/CredHttpTransport.cpp](../../src/pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.cpp) |
| adapters/CredHttpTransport.h | [pipeline/L3_3-Proxy/L4_3_2-Request/CredHttpTransport.h](../../src/pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.h) |
| adapters/CredPlatform.cpp | [pipeline/L2-Common/Platform/CredPlatform.cpp](../../src/pipeline/L2-Common/L2_2-Platform.cpp) |
| adapters/CredPlatform.h | [pipeline/L2-Common/Platform/CredPlatform.h](../../src/pipeline/L2-Common/L2_2-Platform.h) |
| adapters/CredSshKey.cpp | [pipeline/L3_4-Git/L4_4_2-Execute/CredSshKey.cpp](../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp) |
| adapters/CredSshKey.h | [pipeline/L3_4-Git/L4_4_2-Execute/CredSshKey.h](../../src/pipeline/L3_4-Git/L4_4_2-SshKey.h) |
| adapters/gateway/cred-gateway.mjs | [pipeline/L3_3-Proxy/L4_3_2-Request/gateway/cred-gateway.mjs](../../src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs) |
| adapters/gateway/gateway-authorization.mjs | [pipeline/L3_3-Proxy/L4_3_2-Request/gateway/gateway-authorization.mjs](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs) |
| adapters/gateway/gateway-model-policy.mjs | [pipeline/L3_3-Proxy/L4_3_2-Request/gateway/gateway-model-policy.mjs](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayModelPolicy.mjs) |
| adapters/gateway/gateway-preparation.mjs | [pipeline/L3_3-Proxy/L4_3_2-Request/gateway/gateway-preparation.mjs](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayPreparation.mjs) |
| adapters/gateway/gateway-request.mjs | [pipeline/L3_3-Proxy/L4_3_2-Request/gateway/gateway-request.mjs](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs) |
| adapters/gateway/gateway-response-redactor.mjs | [pipeline/L3_3-Proxy/L4_3_2-Request/gateway/gateway-response-redactor.mjs](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponseRedactor.mjs) |
| adapters/gateway/gateway-response.mjs | [pipeline/L3_3-Proxy/L4_3_2-Request/gateway/gateway-response.mjs](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponse.mjs) |
| adapters/gateway/gateway-snapshot.mjs | [pipeline/L3_3-Proxy/L4_3_2-Request/gateway/gateway-snapshot.mjs](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs) |
| adapters/gateway/gateway-transport.mjs | [pipeline/L3_3-Proxy/L4_3_2-Request/gateway/gateway-transport.mjs](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayTransport.mjs) |
| core/CredAiBindings.cpp | [pipeline/L3_2-Permissions/L4_2_1-Resolve/CredAiBindings.cpp](../../src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp) |
| core/CredAiBindings.h | [pipeline/L3_2-Permissions/L4_2_1-Resolve/CredAiBindings.h](../../src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.h) |
| core/CredAppContext.cpp | [pipeline/L2-Common/Platform/CredAppContext.cpp](../../src/pipeline/L2-Common/L2_2-AppContext.cpp) |
| core/CredAppContext.h | [pipeline/L2-Common/Platform/CredAppContext.h](../../src/pipeline/L2-Common/L2_2-AppContext.h) |
| core/CredAuditView.cpp | [pipeline/L2-Common/Storage/CredAuditView.cpp](../../src/pipeline/L2-Common/L2_1-AuditView.cpp) |
| core/CredAuditView.h | [pipeline/L2-Common/Storage/CredAuditView.h](../../src/pipeline/L2-Common/L2_1-AuditView.h) |
| core/CredAuthResolver.cpp | [pipeline/L3_1-Credentials/L4_1_1-Query/CredAuthResolver.cpp](../../src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.cpp) |
| core/CredAuthResolver.h | [pipeline/L3_1-Credentials/L4_1_1-Query/CredAuthResolver.h](../../src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.h) |
| core/CredBrokerProtocol.h | [pipeline/L3_3-Proxy/L4_3_2-Request/CredBrokerProtocol.h](../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerProtocol.h) |
| core/CredBrokerStream.h | [pipeline/L3_3-Proxy/L4_3_2-Request/CredBrokerStream.h](../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerStream.h) |
| core/CredEditorDraft.cpp | [pipeline/L2-Common/Storage/CredEditorDraft.cpp](../../src/pipeline/L2-Common/L2_1-EditorDraft.cpp) |
| core/CredEditorDraft.h | [pipeline/L2-Common/Storage/CredEditorDraft.h](../../src/pipeline/L2-Common/L2_1-EditorDraft.h) |
| core/CredEvents.h | [pipeline/L1-Core/CredEvents.h](../../src/pipeline/L1-Core/L1-Events.h) |
| core/CredFolderAudit.cpp | [pipeline/L2-Common/Storage/CredFolderAudit.cpp](../../src/pipeline/L2-Common/L2_1-FolderAudit.cpp) |
| core/CredFolderAudit.h | [pipeline/L2-Common/Storage/CredFolderAudit.h](../../src/pipeline/L2-Common/L2_1-FolderAudit.h) |
| core/CredFolderModel.cpp | [pipeline/L2-Common/Storage/CredFolderModel.cpp](../../src/pipeline/L2-Common/L2_1-FolderModel.cpp) |
| core/CredFolderModel.h | [pipeline/L2-Common/Storage/CredFolderModel.h](../../src/pipeline/L2-Common/L2_1-FolderModel.h) |
| core/CredFolderRepository.cpp | [pipeline/L2-Common/Storage/CredFolderRepository.cpp](../../src/pipeline/L2-Common/L2_1-FolderRepository.cpp) |
| core/CredFolderRepository.h | [pipeline/L2-Common/Storage/CredFolderRepository.h](../../src/pipeline/L2-Common/L2_1-FolderRepository.h) |
| core/CredFolderSupport.cpp | [pipeline/L2-Common/Storage/CredFolderSupport.cpp](../../src/pipeline/L2-Common/L2_1-FolderSupport.cpp) |
| core/CredFolderSupport.h | [pipeline/L2-Common/Storage/CredFolderSupport.h](../../src/pipeline/L2-Common/L2_1-FolderSupport.h) |
| core/CredFolderValidation.cpp | [pipeline/L3_1-Credentials/L4_1_1-Query/CredFolderValidation.cpp](../../src/pipeline/L3_1-Credentials/L4_1_1-FolderValidation.cpp) |
| core/CredFolderValidation.h | [pipeline/L3_1-Credentials/L4_1_1-Query/CredFolderValidation.h](../../src/pipeline/L3_1-Credentials/L4_1_1-FolderValidation.h) |
| core/CredGatewayConfig.cpp | [pipeline/L3_3-Proxy/L4_3_1-Policy/CredGatewayConfig.cpp](../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp) |
| core/CredGatewayConfig.h | [pipeline/L3_3-Proxy/L4_3_1-Policy/CredGatewayConfig.h](../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.h) |
| core/CredGitTypes.h | [pipeline/L1-Core/CredGitTypes.h](../../src/pipeline/L1-Core/L1-GitTypes.h) |
| core/CredGrantEvaluation.cpp | [pipeline/L1-Core/CredGrantEvaluation.cpp](../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp) |
| core/CredGrantEvaluation.h | [pipeline/L1-Core/CredGrantEvaluation.h](../../src/pipeline/L1-Core/L1-GrantEvaluation.h) |
| core/CredGrants.cpp | [pipeline/L3_2-Permissions/L4_2_1-Resolve/CredGrants.cpp](../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp) |
| core/CredGrants.h | [pipeline/L3_2-Permissions/L4_2_1-Resolve/CredGrants.h](../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.h) |
| core/CredGrantTypes.h | [pipeline/L1-Core/CredGrantTypes.h](../../src/pipeline/L1-Core/L1-GrantTypes.h) |
| core/CredGrantVocabulary.h | [pipeline/L1-Core/CredGrantVocabulary.h](../../src/pipeline/L1-Core/L1-GrantVocabulary.h) |
| core/CredGrantWrite.cpp | [pipeline/L3_2-Permissions/L4_2_2-Authorize/CredGrantWrite.cpp](../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp) |
| core/CredGrantWrite.h | [pipeline/L3_2-Permissions/L4_2_2-Authorize/CredGrantWrite.h](../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.h) |
| core/CredHostPolicy.cpp | [pipeline/L3_4-Git/L4_4_1-Plan/CredHostPolicy.cpp](../../src/pipeline/L3_4-Git/L4_4_1-HostPolicy.cpp) |
| core/CredHostPolicy.h | [pipeline/L3_4-Git/L4_4_1-Plan/CredHostPolicy.h](../../src/pipeline/L3_4-Git/L4_4_1-HostPolicy.h) |
| core/CredHttpAccessPolicy.cpp | [pipeline/L3_3-Proxy/L4_3_1-Policy/CredHttpAccessPolicy.cpp](../../src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp) |
| core/CredHttpAccessPolicy.h | [pipeline/L3_3-Proxy/L4_3_1-Policy/CredHttpAccessPolicy.h](../../src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.h) |
| core/CredHttpTransport.h | [pipeline/L1-Core/CredHttpTransport.h](../../src/pipeline/L1-Core/L1-HttpTransport.h) |
| core/CredHttpTransportPolicy.h | [pipeline/L3_3-Proxy/L4_3_1-Policy/CredHttpTransportPolicy.h](../../src/pipeline/L3_3-Proxy/L4_3_1-HttpTransportPolicy.h) |
| core/CredHumanGrant.cpp | [pipeline/L3_2-Permissions/L4_2_2-Authorize/CredHumanGrant.cpp](../../src/pipeline/L3_2-Permissions/L4_2_2-HumanGrant.cpp) |
| core/CredHumanGrant.h | [pipeline/L3_2-Permissions/L4_2_2-Authorize/CredHumanGrant.h](../../src/pipeline/L3_2-Permissions/L4_2_2-HumanGrant.h) |
| core/CredLog.cpp | [pipeline/L2-Common/Platform/CredLog.cpp](../../src/pipeline/L2-Common/L2_2-Log.cpp) |
| core/CredLog.h | [pipeline/L2-Common/Platform/CredLog.h](../../src/pipeline/L2-Common/L2_2-Log.h) |
| core/CredModelPolicy.h | [pipeline/L1-Core/CredModelPolicy.h](../../src/pipeline/L1-Core/L1-ModelPolicy.h) |
| core/CredNetworkView.cpp | [pipeline/L2-Common/Storage/CredNetworkView.cpp](../../src/pipeline/L2-Common/L2_1-NetworkView.cpp) |
| core/CredNetworkView.h | [pipeline/L2-Common/Storage/CredNetworkView.h](../../src/pipeline/L2-Common/L2_1-NetworkView.h) |
| core/CredPlacements.cpp | [pipeline/L3_2-Permissions/L4_2_1-Resolve/CredPlacements.cpp](../../src/pipeline/L3_2-Permissions/L4_2_1-Placements.cpp) |
| core/CredPlacements.h | [pipeline/L3_2-Permissions/L4_2_1-Resolve/CredPlacements.h](../../src/pipeline/L3_2-Permissions/L4_2_1-Placements.h) |
| core/CredProxyState.cpp | [pipeline/L1-Core/CredProxyState.cpp](../../src/pipeline/L1-Core/L1-ProxyState.cpp) |
| core/CredProxyState.h | [pipeline/L1-Core/CredProxyState.h](../../src/pipeline/L1-Core/L1-ProxyState.h) |
| core/CredResult.h | [pipeline/L1-Core/CredResult.h](../../src/pipeline/L1-Core/L1-Result.h) |
| core/CredRouteReadiness.cpp | [pipeline/L3_2-Permissions/L4_2_1-Resolve/CredRouteReadiness.cpp](../../src/pipeline/L3_2-Permissions/L4_2_1-RouteReadiness.cpp) |
| core/CredRouteReadiness.h | [pipeline/L3_2-Permissions/L4_2_1-Resolve/CredRouteReadiness.h](../../src/pipeline/L3_2-Permissions/L4_2_1-RouteReadiness.h) |
| core/CredServiceApi.cpp | [pipeline/L3_3-Proxy/L4_3_1-Policy/CredServiceApi.cpp](../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp) |
| core/CredServiceApi.h | [pipeline/L3_3-Proxy/L4_3_1-Policy/CredServiceApi.h](../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.h) |
| core/CredStreamRedactor.cpp | [pipeline/L1-Core/CredStreamRedactor.cpp](../../src/pipeline/L1-Core/L1-StreamRedactor.cpp) |
| core/CredStreamRedactor.h | [pipeline/L1-Core/CredStreamRedactor.h](../../src/pipeline/L1-Core/L1-StreamRedactor.h) |
| core/CredText.h | [pipeline/L1-Core/CredText.h](../../src/pipeline/L1-Core/L1-Text.h) |
| core/CredUtc.cpp | [pipeline/L1-Core/CredUtc.cpp](../../src/pipeline/L1-Core/L1-Utc.cpp) |
| core/CredUtc.h | [pipeline/L1-Core/CredUtc.h](../../src/pipeline/L1-Core/L1-Utc.h) |
| core/pch_core.h | [pipeline/L2-Common/Platform/pch_core.h](../../src/pipeline/L2-Common/L2_2-pch_core.h) |
| host/CredAuthCli.cpp | [pipeline/L0-Pre/CredAuthCli.cpp](../../src/pipeline/L0-Pre/L0-AuthCli.cpp) |
| host/CredAuthCli.h | [pipeline/L0-Pre/CredAuthCli.h](../../src/pipeline/L0-Pre/L0-AuthCli.h) |
| host/CredCli.cpp | [pipeline/L0-Pre/CredCli.cpp](../../src/pipeline/L0-Pre/L0-Cli.cpp) |
| host/main.cpp | [pipeline/L0-Pre/main.cpp](../../src/pipeline/L0-Pre/L0-Gui.cpp) |
| pipeline/L0-Input/JsonlReader.cpp | [pipeline/L2-Common/Storage/JsonlReader.cpp](../../src/pipeline/L2-Common/L2_1-JsonlReader.cpp) |
| pipeline/L0-Input/JsonlReader.h | [pipeline/L2-Common/Storage/JsonlReader.h](../../src/pipeline/L2-Common/L2_1-JsonlReader.h) |
| pipeline/L1-Projection/SnapshotQuery.cpp | [pipeline/L2-Common/Storage/SnapshotQuery.cpp](../../src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp) |
| pipeline/L1-Projection/SnapshotQuery.h | [pipeline/L2-Common/Storage/SnapshotQuery.h](../../src/pipeline/L2-Common/L2_1-SnapshotQuery.h) |
| pipeline/L2-Commands/CredEditCommands.cpp | [pipeline/L2-Common/Storage/CredEditCommands.cpp](../../src/pipeline/L2-Common/L2_1-EditCommands.cpp) |
| pipeline/L2-Commands/CredEditCommands.h | [pipeline/L2-Common/Storage/CredEditCommands.h](../../src/pipeline/L2-Common/L2_1-EditCommands.h) |
| pipeline/L2-Commands/CredEntityWrite.cpp | [pipeline/L3_1-Credentials/L4_1_2-Mutate/CredEntityWrite.cpp](../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp) |
| pipeline/L2-Commands/CredEntityWrite.h | [pipeline/L3_1-Credentials/L4_1_2-Mutate/CredEntityWrite.h](../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.h) |
| pipeline/L3-UseCases/CredBrokerHttpUseCase.cpp | [pipeline/L3_3-Proxy/L4_3_2-Request/CredBrokerHttpUseCase.cpp](../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp) |
| pipeline/L3-UseCases/CredBrokerHttpUseCase.h | [pipeline/L3_3-Proxy/L4_3_2-Request/CredBrokerHttpUseCase.h](../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.h) |
| pipeline/L3-UseCases/CredGitUseCase.cpp | [pipeline/L3_4-Git/L4_4_1-Plan/CredGitUseCase.cpp](../../src/pipeline/L3_4-Git/L4_4_1-GitUseCase.cpp) |
| pipeline/L3-UseCases/CredGitUseCase.h | [pipeline/L3_4-Git/L4_4_1-Plan/CredGitUseCase.h](../../src/pipeline/L3_4-Git/L4_4_1-GitUseCase.h) |
| pipeline/L3-UseCases/CredGrantUseCase.cpp | [pipeline/L3_2-Permissions/L4_2_2-Authorize/CredGrantUseCase.cpp](../../src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp) |
| pipeline/L3-UseCases/CredGrantUseCase.h | [pipeline/L3_2-Permissions/L4_2_2-Authorize/CredGrantUseCase.h](../../src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.h) |
| resources/CredLedger.ico | [pipeline/L2-Common/Resources/CredLedger.ico](../../src/pipeline/L2-Common/assets/CredLedger.ico) |
| resources/CredLedger.rc | [pipeline/L2-Common/Resources/CredLedger.rc](../../src/pipeline/L2-Common/assets/CredLedger.rc) |
| resources/CredLedger.svg | [pipeline/L2-Common/Resources/CredLedger.svg](../../src/pipeline/L2-Common/assets/CredLedger.svg) |
| resources/CredLedgerProxy.ico | [pipeline/L2-Common/Resources/CredLedgerProxy.ico](../../src/pipeline/L2-Common/assets/CredLedgerProxy.ico) |
| resources/resource.h | [pipeline/L2-Common/Resources/resource.h](../../src/pipeline/L2-Common/assets/resource.h) |
| resources/workspace/credential_management.jsonl | [pipeline/L2-Common/Resources/workspace/credential_management.jsonl](../../src/pipeline/L2-Common/assets/credential_management.jsonl) |
| resources/workspace/credential_proxy.jsonl | [当前打包定义](../../src/pipeline/L2-Common/assets/credential_proxy.jsonl)（§25移出业务目录） |
| resources/workspace/git_assistant.jsonl | [当前打包定义](../../src/pipeline/L2-Common/assets/git_assistant.jsonl)（§25移出业务目录） |
| resources/workspace/permissions_management.jsonl | [当前默认目录定义](../../src/pipeline/L2-Common/assets/permissions_management/definition.jsonl) |
| resources/workspace/ui_text.jsonl | [pipeline/L2-Common/Resources/workspace/ui_text.jsonl](../../src/pipeline/L2-Common/assets/ui_text.jsonl) |
| resources/workspace/user_config.jsonl | [pipeline/L2-Common/Resources/workspace/user_config.jsonl](../../src/pipeline/L2-Common/assets/user_config.jsonl) |
| resources/workspace/user_settings.jsonl | [pipeline/L2-Common/Resources/workspace/user_settings.jsonl](../../src/pipeline/L2-Common/assets/user_settings.jsonl) |
| ui/AiAccessTray.cpp | [pipeline/L3_3-Proxy/L4_3_4-Present/AiAccessTray.cpp](../../src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.cpp) |
| ui/AiAccessTray.h | [pipeline/L3_3-Proxy/L4_3_4-Present/AiAccessTray.h](../../src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.h) |
| ui/AppActions.cpp | [pipeline/L2-Common/Presentation/AppActions.cpp](../../src/pipeline/L2-Common/L2_3-AppActions.cpp) |
| ui/AppActions.h | [pipeline/L2-Common/Presentation/AppActions.h](../../src/pipeline/L2-Common/L2_3-AppActions.h) |
| ui/AppCommands.h | [pipeline/L2-Common/Presentation/AppCommands.h](../../src/pipeline/L2-Common/L2_3-AppCommands.h) |
| ui/AppIcon.cpp | [pipeline/L2-Common/Presentation/AppIcon.cpp](../../src/pipeline/L2-Common/L2_3-AppIcon.cpp) |
| ui/AppIcon.h | [pipeline/L2-Common/Presentation/AppIcon.h](../../src/pipeline/L2-Common/L2_3-AppIcon.h) |
| ui/AppWindow.cpp | [pipeline/L5-Workspace/AppWindow.cpp](../../src/pipeline/L5-Workspace/L5-AppWindow.cpp) |
| ui/AppWindow.h | [pipeline/L5-Workspace/AppWindow.h](../../src/pipeline/L5-Workspace/L5-AppWindow.h) |
| ui/CredAiHttpDialog.cpp | [pipeline/L3_2-Permissions/L4_2_3-Present/CredAiHttpDialog.cpp](../../src/pipeline/L3_2-Permissions/L4_2_3-AiHttpDialog.cpp) |
| ui/CredAuditDialog.cpp | [pipeline/L2-Common/Presentation/CredAuditDialog.cpp](../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp) |
| ui/CredAuditDialog.h | [pipeline/L2-Common/Presentation/CredAuditDialog.h](../../src/pipeline/L2-Common/L2_3-AuditDialog.h) |
| ui/CredFolderCommands.h | [pipeline/L3_1-Credentials/L4_1_3-Present/CredFolderCommands.h](../../src/pipeline/L3_1-Credentials/L4_1_3-FolderCommands.h) |
| ui/CredFolderController.cpp | [pipeline/L3_1-Credentials/L4_1_3-Present/CredFolderController.cpp](../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp) |
| ui/CredFolderDialogs.h | [pipeline/L2-Common/Presentation/CredFolderDialogs.h](../../src/pipeline/L2-Common/L2_3-FolderDialogs.h) |
| ui/CredFolderLayout.cpp | [pipeline/L3_1-Credentials/L4_1_3-Present/CredFolderLayout.cpp](../../src/pipeline/L3_1-Credentials/L4_1_3-FolderLayout.cpp) |
| ui/CredFolderLayout.h | [pipeline/L3_1-Credentials/L4_1_3-Present/CredFolderLayout.h](../../src/pipeline/L3_1-Credentials/L4_1_3-FolderLayout.h) |
| ui/CredFolderPicker.cpp | [pipeline/L2-Common/Presentation/CredFolderPicker.cpp](../../src/pipeline/L2-Common/L2_3-FolderPicker.cpp) |
| ui/CredFolderPicker.h | [pipeline/L2-Common/Presentation/CredFolderPicker.h](../../src/pipeline/L2-Common/L2_3-FolderPicker.h) |
| ui/CredFolderUi.cpp | [pipeline/L3_1-Credentials/L4_1_3-Present/CredFolderUi.cpp](../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp) |
| ui/CredFolderUi.h | [pipeline/L3_1-Credentials/L4_1_3-Present/CredFolderUi.h](../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.h) |
| ui/CredFolderViewLayout.cpp | [pipeline/L3_1-Credentials/L4_1_3-Present/CredFolderViewLayout.cpp](../../src/pipeline/L3_1-Credentials/L4_1_3-FolderViewLayout.cpp) |
| ui/CredFolderViewState.h | [pipeline/L3_1-Credentials/L4_1_3-Present/CredFolderViewState.h](../../src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h) |
| ui/CredGatewayDialog.cpp | [pipeline/L3_3-Proxy/L4_3_4-Present/CredGatewayDialog.cpp](../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp) |
| ui/CredGatewayDialog.h | [pipeline/L3_3-Proxy/L4_3_4-Present/CredGatewayDialog.h](../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.h) |
| ui/CredGatewayEditor.cpp | [pipeline/L3_3-Proxy/L4_3_4-Present/CredGatewayEditor.cpp](../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp) |
| ui/CredGatewayEditor.h | [pipeline/L3_3-Proxy/L4_3_4-Present/CredGatewayEditor.h](../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.h) |
| ui/CredGrantScopeDialog.cpp | [pipeline/L3_2-Permissions/L4_2_3-Present/CredGrantScopeDialog.cpp](../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp) |
| ui/CredGrantScopeDialog.h | [pipeline/L3_2-Permissions/L4_2_3-Present/CredGrantScopeDialog.h](../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.h) |
| ui/CredHistoryDialog.cpp | [pipeline/L3_1-Credentials/L4_1_3-Present/CredHistoryDialog.cpp](../../src/pipeline/L3_1-Credentials/L4_1_3-HistoryDialog.cpp) |
| ui/CredIssuanceNavigation.cpp | [pipeline/L3_2-Permissions/L4_2_3-Present/CredIssuanceNavigation.cpp](../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp) |
| ui/CredIssuanceNavigation.h | [pipeline/L3_2-Permissions/L4_2_3-Present/CredIssuanceNavigation.h](../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.h) |
| ui/CredNetworkDialog.cpp | [pipeline/L3_1-Credentials/L4_1_3-Present/CredNetworkDialog.cpp](../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp) |
| ui/CredPermissionDialog.cpp | [pipeline/L3_2-Permissions/L4_2_3-Present/CredPermissionDialog.cpp](../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp) |
| ui/CredPermissionDialog.h | [pipeline/L3_2-Permissions/L4_2_3-Present/CredPermissionDialog.h](../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.h) |
| ui/CredPermissionDuration.h | [pipeline/L3_2-Permissions/L4_2_3-Present/CredPermissionDuration.h](../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDuration.h) |
| ui/CredPermissionForms.cpp | [pipeline/L3_2-Permissions/L4_2_3-Present/CredPermissionForms.cpp](../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp) |
| ui/CredPermissionForms.h | [pipeline/L3_2-Permissions/L4_2_3-Present/CredPermissionForms.h](../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.h) |
| ui/CredPermissionHelp.cpp | [pipeline/L3_2-Permissions/L4_2_3-Present/CredPermissionHelp.cpp](../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp) |
| ui/CredPermissionHelp.h | [pipeline/L3_2-Permissions/L4_2_3-Present/CredPermissionHelp.h](../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h) |
| ui/CredRawDialog.cpp | [pipeline/L3_1-Credentials/L4_1_3-Present/CredRawDialog.cpp](../../src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp) |
| ui/CredRecordDialog.cpp | [pipeline/L3_1-Credentials/L4_1_3-Present/CredRecordDialog.cpp](../../src/pipeline/L3_1-Credentials/L4_1_3-RecordDialog.cpp) |
| ui/CredRouteRequirementDialog.cpp | [pipeline/L3_2-Permissions/L4_2_3-Present/CredRouteRequirementDialog.cpp](../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp) |
| ui/CredRouteRequirementDialog.h | [pipeline/L3_2-Permissions/L4_2_3-Present/CredRouteRequirementDialog.h](../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.h) |
| ui/CredServiceApiDialog.cpp | [pipeline/L3_3-Proxy/L4_3_4-Present/CredServiceApiDialog.cpp](../../src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp) |
| ui/GatewayController.cpp | [pipeline/L3_3-Proxy/L4_3_3-Runtime/GatewayController.cpp](../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp) |
| ui/GatewayController.h | [pipeline/L3_3-Proxy/L4_3_3-Runtime/GatewayController.h](../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h) |
| ui/GitHelperUi.cpp | [pipeline/L3_4-Git/L4_4_3-Present/GitHelperUi.cpp](../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp) |
| ui/GitHelperUi.h | [pipeline/L3_4-Git/L4_4_3-Present/GitHelperUi.h](../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.h) |
| ui/pch_ui.h | [pipeline/L2-Common/Platform/pch_ui.h](../../src/pipeline/L2-Common/L2_2-pch_ui.h) |
| ui/ProxyRuntime.cpp | [pipeline/L3_3-Proxy/L4_3_3-Runtime/ProxyRuntime.cpp](../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp) |
| ui/ProxyRuntime.h | [pipeline/L3_3-Proxy/L4_3_3-Runtime/ProxyRuntime.h](../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h) |
| ui/UiControls.cpp | [pipeline/L2-Common/Presentation/UiControls.cpp](../../src/pipeline/L2-Common/L2_3-UiControls.cpp) |
| ui/UiControls.h | [pipeline/L2-Common/Presentation/UiControls.h](../../src/pipeline/L2-Common/L2_3-UiControls.h) |
| ui/UiDialogSupport.h | [pipeline/L2-Common/Presentation/UiDialogSupport.h](../../src/pipeline/L2-Common/L2_3-UiDialogSupport.h) |
| ui/UiDpi.cpp | [pipeline/L2-Common/Presentation/UiDpi.cpp](../../src/pipeline/L2-Common/L2_3-UiDpi.cpp) |
| ui/UiFilePicker.cpp | [pipeline/L2-Common/Presentation/UiFilePicker.cpp](../../src/pipeline/L2-Common/L2_3-UiFilePicker.cpp) |
| ui/UiFilePicker.h | [pipeline/L2-Common/Presentation/UiFilePicker.h](../../src/pipeline/L2-Common/L2_3-UiFilePicker.h) |
| ui/UiLayers.h | [pipeline/L2-Common/Presentation/UiLayers.h](../../src/pipeline/L2-Common/L2_3-UiLayers.h) |
| ui/UiLocale.cpp | [pipeline/L2-Common/Presentation/UiLocale.cpp](../../src/pipeline/L2-Common/L2_3-UiLocale.cpp) |
| ui/UiLocale.h | [pipeline/L2-Common/Presentation/UiLocale.h](../../src/pipeline/L2-Common/L2_3-UiLocale.h) |
| ui/UiModal.cpp | [pipeline/L2-Common/Presentation/UiModal.cpp](../../src/pipeline/L2-Common/L2_3-UiModal.cpp) |
| ui/UiModal.h | [pipeline/L2-Common/Presentation/UiModal.h](../../src/pipeline/L2-Common/L2_3-UiModal.h) |
| ui/UiReadTask.h | [pipeline/L2-Common/Presentation/UiReadTask.h](../../src/pipeline/L2-Common/L2_3-UiReadTask.h) |
| ui/UiTheme.cpp | [pipeline/L2-Common/Presentation/UiTheme.cpp](../../src/pipeline/L2-Common/L2_3-UiTheme.cpp) |
| ui/UiTheme.h | [pipeline/L2-Common/Presentation/UiTheme.h](../../src/pipeline/L2-Common/L2_3-UiTheme.h) |
| ui/UserConfig.cpp | [pipeline/L3_5-Preferences/L4_5_1-Config/UserConfig.cpp](../../src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp) |
| ui/UserConfig.h | [pipeline/L3_5-Preferences/L4_5_1-Config/UserConfig.h](../../src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.h) |
| ui/UserSettingsPage.cpp | [pipeline/L3_5-Preferences/L4_5_2-Present/UserSettingsPage.cpp](../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp) |
| ui/UserSettingsPage.h | [pipeline/L3_5-Preferences/L4_5_2-Present/UserSettingsPage.h](../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.h) |
| ui/WelcomeUi.cpp | [pipeline/L5-Workspace/WelcomeUi.cpp](../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp) |
| ui/WelcomeUi.h | [pipeline/L5-Workspace/WelcomeUi.h](../../src/pipeline/L5-Workspace/L5-WelcomeUi.h) |
| ui/WorkspaceContract.cpp | [pipeline/L2-Common/Presentation/WorkspaceContract.cpp](../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp) |
| ui/WorkspaceContract.h | [pipeline/L2-Common/Presentation/WorkspaceContract.h](../../src/pipeline/L2-Common/L2_3-WorkspaceContract.h) |
| ui/WorkspaceFields.cpp | [pipeline/L2-Common/Presentation/WorkspaceFields.cpp](../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp) |
| ui/WorkspaceFields.h | [pipeline/L2-Common/Presentation/WorkspaceFields.h](../../src/pipeline/L2-Common/L2_3-WorkspaceFields.h) |
| ui/WorkspaceSession.h | [pipeline/L2-Common/Presentation/WorkspaceSession.h](../../src/pipeline/L2-Common/L2_3-WorkspaceSession.h) |
| ui/WorkspaceUi.cpp | [pipeline/L2-Common/Presentation/WorkspaceUi.cpp](../../src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp) |
| ui/WorkspaceUi.h | [pipeline/L2-Common/Presentation/WorkspaceUi.h](../../src/pipeline/L2-Common/L2_3-WorkspaceUi.h) |

### 保全、结构与备份

当前手册、配置归属、计划§9、源码地图/逐层索引、结构登记和STATUS随本轮更新；层数可变更已写入计划。四份原用户文稿SHA256保持、.gitconfig未读取/执行/入库，根实际15项。全部2,345个vendor文件逐字节SHA256一致。限定路径审阅排除原五项dirty及build；Gitea备份与验收分开记录，未强推/合并/部署。最终结构/生成与实施备份实绩在本节末尾追加。

最终结构与保全：node scripts/dev/generate-guide.mjs及--check均exit=0；node scripts/checks/structure-check.mjs exit=0（0 errors / 59 historical/external notes）。node build/whole-src/review.cjs审阅501个明确原/新路径，未知0，vendor 2345文件逐字节不变，原四文稿SHA256一致、.gitconfig未读、根15项；限定git diff --check exit=0。历史JSON已恢复，无最终diff。正常备份前仅因文档收尾重生成指南，不重复已通过产品检查。

限定实施备份 **e8d6bdfdfd7c6d8924d4ae40df50e58418454210**：正常hooks的commit exit=0（backup-commit），501个明确原/新路径由Git识别rename；push origin HEAD:refs/heads/fix/round29-gateway-security-20261115 exit=0（backup-push），ls-remote exit=0（backup-remote），远端与本地完整hash一致。实施提交后工作区精确回到原五项dirty，未入库用户文稿、配置、凭证、build或vendor变化。最终仅本回执、STATUS及两份离线生成文件记录备份实绩并正常收尾备份；最终收尾hash由答复提供，避免文档自引用。备份不替代一万行目标或实机/live验收。


## 19. 文件阶段命名、目录收缩与重复函数合并

基线HEAD e6cd80bd6c48c02c98b590762da99e74c0c57972，分支fix/round29-gateway-security-20261115；用户要求继续消除同类逻辑并指出旧文件名/阶段目录过深。当前结果可交设计审阅，但不能称为零重复或一万行目标达成。

### 结构结果与实际复用

196个原实现/资源文件全部有一一映射；.cpp/.h/.mjs扩展名按实际语言保留，自有产品没有.c实现。阶段号进入文件名，去掉冗余Cred前缀；例如L3_1-Credentials/L4_1_2-Mutate/CredEntityWrite.cpp→L3_1-Credentials/L4_1_2-EntityWrite.cpp，头文件同名。具体WinHTTP执行端改为L4_3_2-WinHttpTransport，与L1-HttpTransport契约区分。层数随职责调整，不增加空目录或通用执行框架。

自有目录计数32→12（含src，不展开vendor）；非资源源码路径最多6→4段，资源6→5段，段数含文件名。共同能力在L2中用L2_1存储/投影、L2_2平台、L2_3呈现文件前缀分组，资源集中assets；Node具名阶段直接位于代理分支。原目标名/测试名保留；同步实际include/import、CMake/PCH/RC、运行包装、测试调用、索引和统计，未保留转发头/旧业务副本。

| 同类逻辑 | 单一实现与真实消费者 | 删除的重复/边界 |
|---|---|---|
| 文本裁剪/大小写/控制字符 | [L1-Text](../../src/pipeline/L1-Core/L1-Text.h)；平台、HTTP、Git、writer、grant表单、Broker认证 | 删除四个本地裁剪、两个本地小写、六段内联转换、三份控制字符判断；公共严格ASCII转换移至L1。C locale与严格ASCII仍区分 |
| 行状态 | [L2_1-SnapshotQuery](../../src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp)；EntityWrite、AiBindings、ServiceApi、BrokerAuth、Broker | 五份相同state判断归一；只判断空/active，墓碑策略由调用者保留 |
| 唯一ID | 同上；ServiceApi与BrokerAuth | 删除BrokerAuth手写扫描，复用现有find_unique_row；仅匹配非墓碑id，空ID/歧义拒绝。EntityWrite的key或id匹配保留 |
| URL百分号编码 | ServiceApi::percent_encode_query；Broker Git用户名与HTTP query | 删除完整EncodeUserinfo副本，保留原isalnum及大写%XX字节策略 |
| Broker成功响应 | [L4_3_2-BrokerProtocol](../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerProtocol.h)；Git、buffered HTTP及普通Broker结果 | 三份八字段装配统一；字段插入顺序、空grant_id/event_id仍存在，审计/副作用执行点不变。拒绝响应不混用 |
| 下拉装配 | UiControls::SetChoices；Network两框、ServiceApi两框、Git key | 移除重复SendMessage循环；原标签/ID/URL向量、顺序、加载失败清空及默认索引不变 |
| 相同事件分支 | PermissionDialog 13028 | 删除两条完全相同的PostMessage分支，保留一次原消息 |

确认生产/测试/工具无调用后删除七个函数：AiBindings私有GetString、Log私有LowerAscii、format_epoch_utc、network_endpoint_copy_value、path_exists、LabelContractActions、ContractColumns；对应公共声明一并删除。没有以压缩排版、移到配置、换目录或排除UI来制造净删减。

### 规模与剩余审计点

node scripts/dev/source-metrics.mjs --features --all-owned：全部src自有可执行源码23,453物理行（含UI/入口/adapter/注释/空行/RC），基线23,629，净减176；非空21,996。JSONL659，源码加数据24,112（原24,288）。tests11,071、scripts4,486、根CMake417另计，均不计入一万行目标。product_budget与all_owned.src一致，vendor独立排除。

| 唯一归属 | 物理行 |
|---|---:|
| ssh | 577 |
| mixed_host | 1,485 |
| shared | 5,836 |
| git | 1,115 |
| permissions | 4,123 |
| proxy | 5,584 |
| resources | 16 |
| credentials | 4,717 |

credentials/permissions/proxy/git是功能归属，ssh为Git相关独立小计；共享、入口和资源不重复摊给四功能。按目录层统计见source-metrics的groups/stages。仍比严格少于10,000多13,454行，不把余量统称为已经证明可删的代码。

本轮审计仍发现以下候选，下一步应按同层合并，不能据本次结果声称不存在重复：

- WorkspaceContract与UserConfig重复执行配置总字节/单行/非空行限制、空行跳过及严格JSON错误定位；可在既有WorkspaceContract模块合并行读取。它们与JsonlReader的BOM/CR、重复成员及异常策略不同，直接替换会改变契约。
- NetworkView/FolderValidation等仍各有JSON字符串字段提取；须区分仅字符串、允许标量投影和必填错误后再收敛，不能全改成field_raw。
- 各专用表单仍有滚动/布局及窗口消息样板；可继续提取相同计算，但实际行高、步长、焦点和生命周期有差异，避免为少量相似消息造新框架。
- EntityWrite的placement skip_existing在锁前/锁内重复结果投影；检查位置不能删除，后续可共用结果构造。Grant锁退出码、普通append锁和UserConfig的快照/CREATE_NEW/替换前重读各有不同语义，不能直接合并为同一写入器。

本批保持UI视觉和上一批首页首次显示/无变化不重绘逻辑；未为这些候选增加测试或新依赖。后续削减应优先量化现有专用页面、宽CLI和配置读取的复用收益；不未经审阅删除授权、审计、CAS或网络契约。

### 当前验证与有界排查

本批无新增业务测试。改名覆盖PCH/RC/全部目标，执行一次Debug构建及现有聚焦检查；未运行Release、全量CTest、正式SkipLive或尺寸/DPI矩阵。当前命令与exit如下；日志保存在本地build/compact-pipeline，不入库：

| 命令 | 当前结果 |
|---|---|
| cmake --build --preset debug --parallel | exit=0，所有现有目标构建 |
| ctest --preset debug -R '^(cred_tests\|cred_edit_commands_tests\|cred_git_tests\|cred_broker_tests\|cred_broker_auth_tests\|cred_broker_http_tests\|cred_entity_write_tests\|cred_ai_bindings_tests\|cred_http_access_policy_tests\|cred_pipeline_tests)$' --output-on-failure | exit=0，10/10，8.54s |
| ctest --preset debug -R '^(opencode_gateway_tests\|opencode_adapter_tests\|gateway_pipeline_tests)$' --output-on-failure | exit=0，3/3，2.78s |
| ctest --preset debug -L ui-smoke --output-on-failure | exit=0，1/1，1.57s，一次同屏双语 |
| node tests/integration/structure_checks_tests.mjs | exit=0，全部既有结构反例及生成漂移/只读检查 |
| node scripts/checks/application-boundaries.mjs | exit=0，0 errors；原用例白名单保留，增加阶段文件名/源码深度检查 |
| node build/compact-pipeline/audit.cjs | exit=0，196份源对照：167仅路径/资源不变，29份明确实现调整已逐项审阅 |

工具失败单列，不冒充产品失败：首次Node写源码遇EPERM（exit1），原路径未写入，按现有授权范围通过自动审查后执行成功；agent本地报告工具曾缺Python/写入失败，改用PowerShell核对。首次源审计把Git blob LF与工作副本CRLF视为SVG字节差异（exit1），限定一次排查确认只有文本换行，改按文本规范化核对；ICO二进制仍严格相等，vendor仍逐字节SHA256。首次PowerShell重定向生成UTF-16 metrics，JSON读取exit1；限定一次定位并以UTF-8写回本地统计，无产品变化。产品构建/聚焦测试无失败，不机械重复通过项。

真实桌面首屏肉眼效果、历史UI残影/焦点与live provider仍未验收；上述合成结果不能替代它们。全部vendor摘要、原五项dirty保全、根预算及限定备份在本节末尾记录。

### 196项精确路径映射

两列均相对src/pipeline；左列为本批基线历史字面路径，右列链接当前真实文件。早期回执保留历史标签/命令，正常导航目标已更新；没有恢复旧目录副本。

| 基线历史路径 | 当前路径 |
|---|---|
| L0-Pre/CredAuthCli.cpp | [L0-Pre/L0-AuthCli.cpp](../../src/pipeline/L0-Pre/L0-AuthCli.cpp) |
| L0-Pre/CredAuthCli.h | [L0-Pre/L0-AuthCli.h](../../src/pipeline/L0-Pre/L0-AuthCli.h) |
| L0-Pre/CredCli.cpp | [L0-Pre/L0-Cli.cpp](../../src/pipeline/L0-Pre/L0-Cli.cpp) |
| L0-Pre/main.cpp | [L0-Pre/L0-Gui.cpp](../../src/pipeline/L0-Pre/L0-Gui.cpp) |
| L1-Core/CredEvents.h | [L1-Core/L1-Events.h](../../src/pipeline/L1-Core/L1-Events.h) |
| L1-Core/CredGitTypes.h | [L1-Core/L1-GitTypes.h](../../src/pipeline/L1-Core/L1-GitTypes.h) |
| L1-Core/CredGrantEvaluation.cpp | [L1-Core/L1-GrantEvaluation.cpp](../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp) |
| L1-Core/CredGrantEvaluation.h | [L1-Core/L1-GrantEvaluation.h](../../src/pipeline/L1-Core/L1-GrantEvaluation.h) |
| L1-Core/CredGrantTypes.h | [L1-Core/L1-GrantTypes.h](../../src/pipeline/L1-Core/L1-GrantTypes.h) |
| L1-Core/CredGrantVocabulary.h | [L1-Core/L1-GrantVocabulary.h](../../src/pipeline/L1-Core/L1-GrantVocabulary.h) |
| L1-Core/CredHttpTransport.h | [L1-Core/L1-HttpTransport.h](../../src/pipeline/L1-Core/L1-HttpTransport.h) |
| L1-Core/CredModelPolicy.h | [L1-Core/L1-ModelPolicy.h](../../src/pipeline/L1-Core/L1-ModelPolicy.h) |
| L1-Core/CredProxyState.cpp | [L1-Core/L1-ProxyState.cpp](../../src/pipeline/L1-Core/L1-ProxyState.cpp) |
| L1-Core/CredProxyState.h | [L1-Core/L1-ProxyState.h](../../src/pipeline/L1-Core/L1-ProxyState.h) |
| L1-Core/CredResult.h | [L1-Core/L1-Result.h](../../src/pipeline/L1-Core/L1-Result.h) |
| L1-Core/CredStreamRedactor.cpp | [L1-Core/L1-StreamRedactor.cpp](../../src/pipeline/L1-Core/L1-StreamRedactor.cpp) |
| L1-Core/CredStreamRedactor.h | [L1-Core/L1-StreamRedactor.h](../../src/pipeline/L1-Core/L1-StreamRedactor.h) |
| L1-Core/CredText.h | [L1-Core/L1-Text.h](../../src/pipeline/L1-Core/L1-Text.h) |
| L1-Core/CredUtc.cpp | [L1-Core/L1-Utc.cpp](../../src/pipeline/L1-Core/L1-Utc.cpp) |
| L1-Core/CredUtc.h | [L1-Core/L1-Utc.h](../../src/pipeline/L1-Core/L1-Utc.h) |
| L2-Common/Platform/CredAppContext.cpp | [L2-Common/L2_2-AppContext.cpp](../../src/pipeline/L2-Common/L2_2-AppContext.cpp) |
| L2-Common/Platform/CredAppContext.h | [L2-Common/L2_2-AppContext.h](../../src/pipeline/L2-Common/L2_2-AppContext.h) |
| L2-Common/Platform/CredLog.cpp | [L2-Common/L2_2-Log.cpp](../../src/pipeline/L2-Common/L2_2-Log.cpp) |
| L2-Common/Platform/CredLog.h | [L2-Common/L2_2-Log.h](../../src/pipeline/L2-Common/L2_2-Log.h) |
| L2-Common/Platform/CredPlatform.cpp | [L2-Common/L2_2-Platform.cpp](../../src/pipeline/L2-Common/L2_2-Platform.cpp) |
| L2-Common/Platform/CredPlatform.h | [L2-Common/L2_2-Platform.h](../../src/pipeline/L2-Common/L2_2-Platform.h) |
| L2-Common/Platform/pch_core.h | [L2-Common/L2_2-pch_core.h](../../src/pipeline/L2-Common/L2_2-pch_core.h) |
| L2-Common/Platform/pch_ui.h | [L2-Common/L2_2-pch_ui.h](../../src/pipeline/L2-Common/L2_2-pch_ui.h) |
| L2-Common/Presentation/AppActions.cpp | [L2-Common/L2_3-AppActions.cpp](../../src/pipeline/L2-Common/L2_3-AppActions.cpp) |
| L2-Common/Presentation/AppActions.h | [L2-Common/L2_3-AppActions.h](../../src/pipeline/L2-Common/L2_3-AppActions.h) |
| L2-Common/Presentation/AppCommands.h | [L2-Common/L2_3-AppCommands.h](../../src/pipeline/L2-Common/L2_3-AppCommands.h) |
| L2-Common/Presentation/AppIcon.cpp | [L2-Common/L2_3-AppIcon.cpp](../../src/pipeline/L2-Common/L2_3-AppIcon.cpp) |
| L2-Common/Presentation/AppIcon.h | [L2-Common/L2_3-AppIcon.h](../../src/pipeline/L2-Common/L2_3-AppIcon.h) |
| L2-Common/Presentation/CredAuditDialog.cpp | [L2-Common/L2_3-AuditDialog.cpp](../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp) |
| L2-Common/Presentation/CredAuditDialog.h | [L2-Common/L2_3-AuditDialog.h](../../src/pipeline/L2-Common/L2_3-AuditDialog.h) |
| L2-Common/Presentation/CredFolderDialogs.h | [L2-Common/L2_3-FolderDialogs.h](../../src/pipeline/L2-Common/L2_3-FolderDialogs.h) |
| L2-Common/Presentation/CredFolderPicker.cpp | [L2-Common/L2_3-FolderPicker.cpp](../../src/pipeline/L2-Common/L2_3-FolderPicker.cpp) |
| L2-Common/Presentation/CredFolderPicker.h | [L2-Common/L2_3-FolderPicker.h](../../src/pipeline/L2-Common/L2_3-FolderPicker.h) |
| L2-Common/Presentation/UiControls.cpp | [L2-Common/L2_3-UiControls.cpp](../../src/pipeline/L2-Common/L2_3-UiControls.cpp) |
| L2-Common/Presentation/UiControls.h | [L2-Common/L2_3-UiControls.h](../../src/pipeline/L2-Common/L2_3-UiControls.h) |
| L2-Common/Presentation/UiDialogSupport.h | [L2-Common/L2_3-UiDialogSupport.h](../../src/pipeline/L2-Common/L2_3-UiDialogSupport.h) |
| L2-Common/Presentation/UiDpi.cpp | [L2-Common/L2_3-UiDpi.cpp](../../src/pipeline/L2-Common/L2_3-UiDpi.cpp) |
| L2-Common/Presentation/UiFilePicker.cpp | [L2-Common/L2_3-UiFilePicker.cpp](../../src/pipeline/L2-Common/L2_3-UiFilePicker.cpp) |
| L2-Common/Presentation/UiFilePicker.h | [L2-Common/L2_3-UiFilePicker.h](../../src/pipeline/L2-Common/L2_3-UiFilePicker.h) |
| L2-Common/Presentation/UiLayers.h | [L2-Common/L2_3-UiLayers.h](../../src/pipeline/L2-Common/L2_3-UiLayers.h) |
| L2-Common/Presentation/UiLocale.cpp | [L2-Common/L2_3-UiLocale.cpp](../../src/pipeline/L2-Common/L2_3-UiLocale.cpp) |
| L2-Common/Presentation/UiLocale.h | [L2-Common/L2_3-UiLocale.h](../../src/pipeline/L2-Common/L2_3-UiLocale.h) |
| L2-Common/Presentation/UiModal.cpp | [L2-Common/L2_3-UiModal.cpp](../../src/pipeline/L2-Common/L2_3-UiModal.cpp) |
| L2-Common/Presentation/UiModal.h | [L2-Common/L2_3-UiModal.h](../../src/pipeline/L2-Common/L2_3-UiModal.h) |
| L2-Common/Presentation/UiReadTask.h | [L2-Common/L2_3-UiReadTask.h](../../src/pipeline/L2-Common/L2_3-UiReadTask.h) |
| L2-Common/Presentation/UiTheme.cpp | [L2-Common/L2_3-UiTheme.cpp](../../src/pipeline/L2-Common/L2_3-UiTheme.cpp) |
| L2-Common/Presentation/UiTheme.h | [L2-Common/L2_3-UiTheme.h](../../src/pipeline/L2-Common/L2_3-UiTheme.h) |
| L2-Common/Presentation/UserPreferences.h | [L2-Common/L2_3-UserPreferences.h](../../src/pipeline/L2-Common/L2_3-UserPreferences.h) |
| L2-Common/Presentation/WorkspaceContract.cpp | [L2-Common/L2_3-WorkspaceContract.cpp](../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp) |
| L2-Common/Presentation/WorkspaceContract.h | [L2-Common/L2_3-WorkspaceContract.h](../../src/pipeline/L2-Common/L2_3-WorkspaceContract.h) |
| L2-Common/Presentation/WorkspaceFields.cpp | [L2-Common/L2_3-WorkspaceFields.cpp](../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp) |
| L2-Common/Presentation/WorkspaceFields.h | [L2-Common/L2_3-WorkspaceFields.h](../../src/pipeline/L2-Common/L2_3-WorkspaceFields.h) |
| L2-Common/Presentation/WorkspaceSession.h | [L2-Common/L2_3-WorkspaceSession.h](../../src/pipeline/L2-Common/L2_3-WorkspaceSession.h) |
| L2-Common/Presentation/WorkspaceUi.cpp | [L2-Common/L2_3-WorkspaceUi.cpp](../../src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp) |
| L2-Common/Presentation/WorkspaceUi.h | [L2-Common/L2_3-WorkspaceUi.h](../../src/pipeline/L2-Common/L2_3-WorkspaceUi.h) |
| L2-Common/Resources/CredLedger.ico | [L2-Common/assets/CredLedger.ico](../../src/pipeline/L2-Common/assets/CredLedger.ico) |
| L2-Common/Resources/CredLedger.rc | [L2-Common/assets/CredLedger.rc](../../src/pipeline/L2-Common/assets/CredLedger.rc) |
| L2-Common/Resources/CredLedger.svg | [L2-Common/assets/CredLedger.svg](../../src/pipeline/L2-Common/assets/CredLedger.svg) |
| L2-Common/Resources/CredLedgerProxy.ico | [L2-Common/assets/CredLedgerProxy.ico](../../src/pipeline/L2-Common/assets/CredLedgerProxy.ico) |
| L2-Common/Resources/resource.h | [L2-Common/assets/resource.h](../../src/pipeline/L2-Common/assets/resource.h) |
| L2-Common/Resources/workspace/credential_management.jsonl | [L2-Common/assets/credential_management.jsonl](../../src/pipeline/L2-Common/assets/credential_management.jsonl) |
| L2-Common/Resources/workspace/credential_proxy.jsonl | [当前打包定义](../../src/pipeline/L2-Common/assets/credential_proxy.jsonl)（§25移出业务目录） |
| L2-Common/Resources/workspace/git_assistant.jsonl | [当前打包定义](../../src/pipeline/L2-Common/assets/git_assistant.jsonl)（§25移出业务目录） |
| L2-Common/Resources/workspace/permissions_management.jsonl | [当前默认目录定义](../../src/pipeline/L2-Common/assets/permissions_management/definition.jsonl) |
| L2-Common/Resources/workspace/ui_text.jsonl | [L2-Common/assets/ui_text.jsonl](../../src/pipeline/L2-Common/assets/ui_text.jsonl) |
| L2-Common/Resources/workspace/user_config.jsonl | [L2-Common/assets/user_config.jsonl](../../src/pipeline/L2-Common/assets/user_config.jsonl) |
| L2-Common/Resources/workspace/user_settings.jsonl | [L2-Common/assets/user_settings.jsonl](../../src/pipeline/L2-Common/assets/user_settings.jsonl) |
| L2-Common/Storage/CredAuditView.cpp | [L2-Common/L2_1-AuditView.cpp](../../src/pipeline/L2-Common/L2_1-AuditView.cpp) |
| L2-Common/Storage/CredAuditView.h | [L2-Common/L2_1-AuditView.h](../../src/pipeline/L2-Common/L2_1-AuditView.h) |
| L2-Common/Storage/CredEditCommands.cpp | [L2-Common/L2_1-EditCommands.cpp](../../src/pipeline/L2-Common/L2_1-EditCommands.cpp) |
| L2-Common/Storage/CredEditCommands.h | [L2-Common/L2_1-EditCommands.h](../../src/pipeline/L2-Common/L2_1-EditCommands.h) |
| L2-Common/Storage/CredEditorDraft.cpp | [L2-Common/L2_1-EditorDraft.cpp](../../src/pipeline/L2-Common/L2_1-EditorDraft.cpp) |
| L2-Common/Storage/CredEditorDraft.h | [L2-Common/L2_1-EditorDraft.h](../../src/pipeline/L2-Common/L2_1-EditorDraft.h) |
| L2-Common/Storage/CredFolderAudit.cpp | [L2-Common/L2_1-FolderAudit.cpp](../../src/pipeline/L2-Common/L2_1-FolderAudit.cpp) |
| L2-Common/Storage/CredFolderAudit.h | [L2-Common/L2_1-FolderAudit.h](../../src/pipeline/L2-Common/L2_1-FolderAudit.h) |
| L2-Common/Storage/CredFolderModel.cpp | [L2-Common/L2_1-FolderModel.cpp](../../src/pipeline/L2-Common/L2_1-FolderModel.cpp) |
| L2-Common/Storage/CredFolderModel.h | [L2-Common/L2_1-FolderModel.h](../../src/pipeline/L2-Common/L2_1-FolderModel.h) |
| L2-Common/Storage/CredFolderProjection.cpp | [L2-Common/L2_1-FolderProjection.cpp](../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp) |
| L2-Common/Storage/CredFolderRepository.cpp | [L2-Common/L2_1-FolderRepository.cpp](../../src/pipeline/L2-Common/L2_1-FolderRepository.cpp) |
| L2-Common/Storage/CredFolderRepository.h | [L2-Common/L2_1-FolderRepository.h](../../src/pipeline/L2-Common/L2_1-FolderRepository.h) |
| L2-Common/Storage/CredFolderSupport.cpp | [L2-Common/L2_1-FolderSupport.cpp](../../src/pipeline/L2-Common/L2_1-FolderSupport.cpp) |
| L2-Common/Storage/CredFolderSupport.h | [L2-Common/L2_1-FolderSupport.h](../../src/pipeline/L2-Common/L2_1-FolderSupport.h) |
| L2-Common/Storage/CredNetworkView.cpp | [L2-Common/L2_1-NetworkView.cpp](../../src/pipeline/L2-Common/L2_1-NetworkView.cpp) |
| L2-Common/Storage/CredNetworkView.h | [L2-Common/L2_1-NetworkView.h](../../src/pipeline/L2-Common/L2_1-NetworkView.h) |
| L2-Common/Storage/JsonlReader.cpp | [L2-Common/L2_1-JsonlReader.cpp](../../src/pipeline/L2-Common/L2_1-JsonlReader.cpp) |
| L2-Common/Storage/JsonlReader.h | [L2-Common/L2_1-JsonlReader.h](../../src/pipeline/L2-Common/L2_1-JsonlReader.h) |
| L2-Common/Storage/SnapshotQuery.cpp | [L2-Common/L2_1-SnapshotQuery.cpp](../../src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp) |
| L2-Common/Storage/SnapshotQuery.h | [L2-Common/L2_1-SnapshotQuery.h](../../src/pipeline/L2-Common/L2_1-SnapshotQuery.h) |
| L3_1-Credentials/L4_1_1-Query/CredAuthResolver.cpp | [L3_1-Credentials/L4_1_1-AuthResolver.cpp](../../src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.cpp) |
| L3_1-Credentials/L4_1_1-Query/CredAuthResolver.h | [L3_1-Credentials/L4_1_1-AuthResolver.h](../../src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.h) |
| L3_1-Credentials/L4_1_1-Query/CredFolderValidation.cpp | [L3_1-Credentials/L4_1_1-FolderValidation.cpp](../../src/pipeline/L3_1-Credentials/L4_1_1-FolderValidation.cpp) |
| L3_1-Credentials/L4_1_1-Query/CredFolderValidation.h | [L3_1-Credentials/L4_1_1-FolderValidation.h](../../src/pipeline/L3_1-Credentials/L4_1_1-FolderValidation.h) |
| L3_1-Credentials/L4_1_2-Mutate/CredEntityWrite.cpp | [L3_1-Credentials/L4_1_2-EntityWrite.cpp](../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp) |
| L3_1-Credentials/L4_1_2-Mutate/CredEntityWrite.h | [L3_1-Credentials/L4_1_2-EntityWrite.h](../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.h) |
| L3_1-Credentials/L4_1_3-Present/CredFolderCommands.h | [L3_1-Credentials/L4_1_3-FolderCommands.h](../../src/pipeline/L3_1-Credentials/L4_1_3-FolderCommands.h) |
| L3_1-Credentials/L4_1_3-Present/CredFolderController.cpp | [L3_1-Credentials/L4_1_3-FolderController.cpp](../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp) |
| L3_1-Credentials/L4_1_3-Present/CredFolderLayout.cpp | [L3_1-Credentials/L4_1_3-FolderLayout.cpp](../../src/pipeline/L3_1-Credentials/L4_1_3-FolderLayout.cpp) |
| L3_1-Credentials/L4_1_3-Present/CredFolderLayout.h | [L3_1-Credentials/L4_1_3-FolderLayout.h](../../src/pipeline/L3_1-Credentials/L4_1_3-FolderLayout.h) |
| L3_1-Credentials/L4_1_3-Present/CredFolderUi.cpp | [L3_1-Credentials/L4_1_3-FolderUi.cpp](../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp) |
| L3_1-Credentials/L4_1_3-Present/CredFolderUi.h | [L3_1-Credentials/L4_1_3-FolderUi.h](../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.h) |
| L3_1-Credentials/L4_1_3-Present/CredFolderViewLayout.cpp | [L3_1-Credentials/L4_1_3-FolderViewLayout.cpp](../../src/pipeline/L3_1-Credentials/L4_1_3-FolderViewLayout.cpp) |
| L3_1-Credentials/L4_1_3-Present/CredFolderViewState.h | [L3_1-Credentials/L4_1_3-FolderViewState.h](../../src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h) |
| L3_1-Credentials/L4_1_3-Present/CredHistoryDialog.cpp | [L3_1-Credentials/L4_1_3-HistoryDialog.cpp](../../src/pipeline/L3_1-Credentials/L4_1_3-HistoryDialog.cpp) |
| L3_1-Credentials/L4_1_3-Present/CredNetworkDialog.cpp | [L3_1-Credentials/L4_1_3-NetworkDialog.cpp](../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp) |
| L3_1-Credentials/L4_1_3-Present/CredRawDialog.cpp | [L3_1-Credentials/L4_1_3-RawDialog.cpp](../../src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp) |
| L3_1-Credentials/L4_1_3-Present/CredRecordDialog.cpp | [L3_1-Credentials/L4_1_3-RecordDialog.cpp](../../src/pipeline/L3_1-Credentials/L4_1_3-RecordDialog.cpp) |
| L3_2-Permissions/L4_2_1-Resolve/CredAiBindings.cpp | [L3_2-Permissions/L4_2_1-AiBindings.cpp](../../src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp) |
| L3_2-Permissions/L4_2_1-Resolve/CredAiBindings.h | [L3_2-Permissions/L4_2_1-AiBindings.h](../../src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.h) |
| L3_2-Permissions/L4_2_1-Resolve/CredGrants.cpp | [L3_2-Permissions/L4_2_1-Grants.cpp](../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp) |
| L3_2-Permissions/L4_2_1-Resolve/CredGrants.h | [L3_2-Permissions/L4_2_1-Grants.h](../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.h) |
| L3_2-Permissions/L4_2_1-Resolve/CredPlacements.cpp | [L3_2-Permissions/L4_2_1-Placements.cpp](../../src/pipeline/L3_2-Permissions/L4_2_1-Placements.cpp) |
| L3_2-Permissions/L4_2_1-Resolve/CredPlacements.h | [L3_2-Permissions/L4_2_1-Placements.h](../../src/pipeline/L3_2-Permissions/L4_2_1-Placements.h) |
| L3_2-Permissions/L4_2_1-Resolve/CredRouteReadiness.cpp | [L3_2-Permissions/L4_2_1-RouteReadiness.cpp](../../src/pipeline/L3_2-Permissions/L4_2_1-RouteReadiness.cpp) |
| L3_2-Permissions/L4_2_1-Resolve/CredRouteReadiness.h | [L3_2-Permissions/L4_2_1-RouteReadiness.h](../../src/pipeline/L3_2-Permissions/L4_2_1-RouteReadiness.h) |
| L3_2-Permissions/L4_2_2-Authorize/CredGrantUseCase.cpp | [L3_2-Permissions/L4_2_2-GrantUseCase.cpp](../../src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp) |
| L3_2-Permissions/L4_2_2-Authorize/CredGrantUseCase.h | [L3_2-Permissions/L4_2_2-GrantUseCase.h](../../src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.h) |
| L3_2-Permissions/L4_2_2-Authorize/CredGrantWrite.cpp | [L3_2-Permissions/L4_2_2-GrantWrite.cpp](../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp) |
| L3_2-Permissions/L4_2_2-Authorize/CredGrantWrite.h | [L3_2-Permissions/L4_2_2-GrantWrite.h](../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.h) |
| L3_2-Permissions/L4_2_2-Authorize/CredHumanGrant.cpp | [L3_2-Permissions/L4_2_2-HumanGrant.cpp](../../src/pipeline/L3_2-Permissions/L4_2_2-HumanGrant.cpp) |
| L3_2-Permissions/L4_2_2-Authorize/CredHumanGrant.h | [L3_2-Permissions/L4_2_2-HumanGrant.h](../../src/pipeline/L3_2-Permissions/L4_2_2-HumanGrant.h) |
| L3_2-Permissions/L4_2_3-Present/CredAiHttpDialog.cpp | [L3_2-Permissions/L4_2_3-AiHttpDialog.cpp](../../src/pipeline/L3_2-Permissions/L4_2_3-AiHttpDialog.cpp) |
| L3_2-Permissions/L4_2_3-Present/CredGrantScopeDialog.cpp | [L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp](../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp) |
| L3_2-Permissions/L4_2_3-Present/CredGrantScopeDialog.h | [L3_2-Permissions/L4_2_3-GrantScopeDialog.h](../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.h) |
| L3_2-Permissions/L4_2_3-Present/CredIssuanceNavigation.cpp | [L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp](../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp) |
| L3_2-Permissions/L4_2_3-Present/CredIssuanceNavigation.h | [L3_2-Permissions/L4_2_3-IssuanceNavigation.h](../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.h) |
| L3_2-Permissions/L4_2_3-Present/CredPermissionDialog.cpp | [L3_2-Permissions/L4_2_3-PermissionDialog.cpp](../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp) |
| L3_2-Permissions/L4_2_3-Present/CredPermissionDialog.h | [L3_2-Permissions/L4_2_3-PermissionDialog.h](../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.h) |
| L3_2-Permissions/L4_2_3-Present/CredPermissionDuration.h | [L3_2-Permissions/L4_2_3-PermissionDuration.h](../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDuration.h) |
| L3_2-Permissions/L4_2_3-Present/CredPermissionForms.cpp | [L3_2-Permissions/L4_2_3-PermissionForms.cpp](../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp) |
| L3_2-Permissions/L4_2_3-Present/CredPermissionForms.h | [L3_2-Permissions/L4_2_3-PermissionForms.h](../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.h) |
| L3_2-Permissions/L4_2_3-Present/CredPermissionHelp.cpp | [L3_2-Permissions/L4_2_3-PermissionHelp.cpp](../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp) |
| L3_2-Permissions/L4_2_3-Present/CredPermissionHelp.h | [L3_2-Permissions/L4_2_3-PermissionHelp.h](../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h) |
| L3_2-Permissions/L4_2_3-Present/CredRouteRequirementDialog.cpp | [L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp](../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp) |
| L3_2-Permissions/L4_2_3-Present/CredRouteRequirementDialog.h | [L3_2-Permissions/L4_2_3-RouteRequirementDialog.h](../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.h) |
| L3_3-Proxy/L4_3_1-Policy/CredGatewayConfig.cpp | [L3_3-Proxy/L4_3_1-GatewayConfig.cpp](../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp) |
| L3_3-Proxy/L4_3_1-Policy/CredGatewayConfig.h | [L3_3-Proxy/L4_3_1-GatewayConfig.h](../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.h) |
| L3_3-Proxy/L4_3_1-Policy/CredHttpAccessPolicy.cpp | [L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp](../../src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp) |
| L3_3-Proxy/L4_3_1-Policy/CredHttpAccessPolicy.h | [L3_3-Proxy/L4_3_1-HttpAccessPolicy.h](../../src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.h) |
| L3_3-Proxy/L4_3_1-Policy/CredHttpTransportPolicy.h | [L3_3-Proxy/L4_3_1-HttpTransportPolicy.h](../../src/pipeline/L3_3-Proxy/L4_3_1-HttpTransportPolicy.h) |
| L3_3-Proxy/L4_3_1-Policy/CredServiceApi.cpp | [L3_3-Proxy/L4_3_1-ServiceApi.cpp](../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp) |
| L3_3-Proxy/L4_3_1-Policy/CredServiceApi.h | [L3_3-Proxy/L4_3_1-ServiceApi.h](../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.h) |
| L3_3-Proxy/L4_3_2-Request/CredBroker.cpp | [L3_3-Proxy/L4_3_2-Broker.cpp](../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp) |
| L3_3-Proxy/L4_3_2-Request/CredBroker.h | [L3_3-Proxy/L4_3_2-Broker.h](../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.h) |
| L3_3-Proxy/L4_3_2-Request/CredBrokerAuth.cpp | [L3_3-Proxy/L4_3_2-BrokerAuth.cpp](../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp) |
| L3_3-Proxy/L4_3_2-Request/CredBrokerAuth.h | [L3_3-Proxy/L4_3_2-BrokerAuth.h](../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.h) |
| L3_3-Proxy/L4_3_2-Request/CredBrokerHttpUseCase.cpp | [L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp](../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp) |
| L3_3-Proxy/L4_3_2-Request/CredBrokerHttpUseCase.h | [L3_3-Proxy/L4_3_2-BrokerHttpUseCase.h](../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.h) |
| L3_3-Proxy/L4_3_2-Request/CredBrokerProtocol.h | [L3_3-Proxy/L4_3_2-BrokerProtocol.h](../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerProtocol.h) |
| L3_3-Proxy/L4_3_2-Request/CredBrokerStream.h | [L3_3-Proxy/L4_3_2-BrokerStream.h](../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerStream.h) |
| L3_3-Proxy/L4_3_2-Request/CredHttpTransport.cpp | [L3_3-Proxy/L4_3_2-WinHttpTransport.cpp](../../src/pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.cpp) |
| L3_3-Proxy/L4_3_2-Request/CredHttpTransport.h | [L3_3-Proxy/L4_3_2-WinHttpTransport.h](../../src/pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.h) |
| L3_3-Proxy/L4_3_2-Request/gateway/cred-gateway.mjs | [L3_3-Proxy/L4_3_2-Gateway.mjs](../../src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs) |
| L3_3-Proxy/L4_3_2-Request/gateway/gateway-authorization.mjs | [L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs) |
| L3_3-Proxy/L4_3_2-Request/gateway/gateway-model-policy.mjs | [L3_3-Proxy/L4_3_2-GatewayModelPolicy.mjs](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayModelPolicy.mjs) |
| L3_3-Proxy/L4_3_2-Request/gateway/gateway-preparation.mjs | [L3_3-Proxy/L4_3_2-GatewayPreparation.mjs](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayPreparation.mjs) |
| L3_3-Proxy/L4_3_2-Request/gateway/gateway-request.mjs | [L3_3-Proxy/L4_3_2-GatewayRequest.mjs](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs) |
| L3_3-Proxy/L4_3_2-Request/gateway/gateway-response-redactor.mjs | [L3_3-Proxy/L4_3_2-GatewayResponseRedactor.mjs](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponseRedactor.mjs) |
| L3_3-Proxy/L4_3_2-Request/gateway/gateway-response.mjs | [L3_3-Proxy/L4_3_2-GatewayResponse.mjs](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponse.mjs) |
| L3_3-Proxy/L4_3_2-Request/gateway/gateway-snapshot.mjs | [L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs) |
| L3_3-Proxy/L4_3_2-Request/gateway/gateway-transport.mjs | [L3_3-Proxy/L4_3_2-GatewayTransport.mjs](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayTransport.mjs) |
| L3_3-Proxy/L4_3_3-Runtime/GatewayController.cpp | [L3_3-Proxy/L4_3_3-GatewayController.cpp](../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp) |
| L3_3-Proxy/L4_3_3-Runtime/GatewayController.h | [L3_3-Proxy/L4_3_3-GatewayController.h](../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h) |
| L3_3-Proxy/L4_3_3-Runtime/ProxyRuntime.cpp | [L3_3-Proxy/L4_3_3-ProxyRuntime.cpp](../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp) |
| L3_3-Proxy/L4_3_3-Runtime/ProxyRuntime.h | [L3_3-Proxy/L4_3_3-ProxyRuntime.h](../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h) |
| L3_3-Proxy/L4_3_4-Present/AiAccessTray.cpp | [L3_3-Proxy/L4_3_4-AiAccessTray.cpp](../../src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.cpp) |
| L3_3-Proxy/L4_3_4-Present/AiAccessTray.h | [L3_3-Proxy/L4_3_4-AiAccessTray.h](../../src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.h) |
| L3_3-Proxy/L4_3_4-Present/CredGatewayDialog.cpp | [L3_3-Proxy/L4_3_4-GatewayDialog.cpp](../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp) |
| L3_3-Proxy/L4_3_4-Present/CredGatewayDialog.h | [L3_3-Proxy/L4_3_4-GatewayDialog.h](../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.h) |
| L3_3-Proxy/L4_3_4-Present/CredGatewayEditor.cpp | [L3_3-Proxy/L4_3_4-GatewayEditor.cpp](../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp) |
| L3_3-Proxy/L4_3_4-Present/CredGatewayEditor.h | [L3_3-Proxy/L4_3_4-GatewayEditor.h](../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.h) |
| L3_3-Proxy/L4_3_4-Present/CredServiceApiDialog.cpp | [L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp](../../src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp) |
| L3_4-Git/L4_4_1-Plan/CredGitUseCase.cpp | [L3_4-Git/L4_4_1-GitUseCase.cpp](../../src/pipeline/L3_4-Git/L4_4_1-GitUseCase.cpp) |
| L3_4-Git/L4_4_1-Plan/CredGitUseCase.h | [L3_4-Git/L4_4_1-GitUseCase.h](../../src/pipeline/L3_4-Git/L4_4_1-GitUseCase.h) |
| L3_4-Git/L4_4_1-Plan/CredHostPolicy.cpp | [L3_4-Git/L4_4_1-HostPolicy.cpp](../../src/pipeline/L3_4-Git/L4_4_1-HostPolicy.cpp) |
| L3_4-Git/L4_4_1-Plan/CredHostPolicy.h | [L3_4-Git/L4_4_1-HostPolicy.h](../../src/pipeline/L3_4-Git/L4_4_1-HostPolicy.h) |
| L3_4-Git/L4_4_2-Execute/CredGitConfig.cpp | [L3_4-Git/L4_4_2-GitConfig.cpp](../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp) |
| L3_4-Git/L4_4_2-Execute/CredGitConfig.h | [L3_4-Git/L4_4_2-GitConfig.h](../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.h) |
| L3_4-Git/L4_4_2-Execute/CredGitCredential.cpp | [L3_4-Git/L4_4_2-GitCredential.cpp](../../src/pipeline/L3_4-Git/L4_4_2-GitCredential.cpp) |
| L3_4-Git/L4_4_2-Execute/CredGitCredential.h | [L3_4-Git/L4_4_2-GitCredential.h](../../src/pipeline/L3_4-Git/L4_4_2-GitCredential.h) |
| L3_4-Git/L4_4_2-Execute/CredSshKey.cpp | [L3_4-Git/L4_4_2-SshKey.cpp](../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp) |
| L3_4-Git/L4_4_2-Execute/CredSshKey.h | [L3_4-Git/L4_4_2-SshKey.h](../../src/pipeline/L3_4-Git/L4_4_2-SshKey.h) |
| L3_4-Git/L4_4_3-Present/GitHelperUi.cpp | [L3_4-Git/L4_4_3-GitHelperUi.cpp](../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp) |
| L3_4-Git/L4_4_3-Present/GitHelperUi.h | [L3_4-Git/L4_4_3-GitHelperUi.h](../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.h) |
| L3_5-Preferences/L4_5_1-Config/UserConfig.cpp | [L3_5-Preferences/L4_5_1-UserConfig.cpp](../../src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp) |
| L3_5-Preferences/L4_5_1-Config/UserConfig.h | [L3_5-Preferences/L4_5_1-UserConfig.h](../../src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.h) |
| L3_5-Preferences/L4_5_2-Present/UserSettingsPage.cpp | [L3_5-Preferences/L4_5_2-UserSettingsPage.cpp](../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp) |
| L3_5-Preferences/L4_5_2-Present/UserSettingsPage.h | [L3_5-Preferences/L4_5_2-UserSettingsPage.h](../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.h) |
| L5-Workspace/AppWindow.cpp | [L5-Workspace/L5-AppWindow.cpp](../../src/pipeline/L5-Workspace/L5-AppWindow.cpp) |
| L5-Workspace/AppWindow.h | [L5-Workspace/L5-AppWindow.h](../../src/pipeline/L5-Workspace/L5-AppWindow.h) |
| L5-Workspace/WelcomeUi.cpp | [L5-Workspace/L5-WelcomeUi.cpp](../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp) |
| L5-Workspace/WelcomeUi.h | [L5-Workspace/L5-WelcomeUi.h](../../src/pipeline/L5-Workspace/L5-WelcomeUi.h) |

首次node scripts/checks/structure-check.mjs exit=1，发现3处链接被旧目录索引迁移拼接为INDEX_2.md/INDEX_3.md；限定一轮修复真实导航目标为INDEX_2.md，未放宽检查规则。重新生成/检查结果见本节最终记录。

最终结构与保全：node scripts/dev/generate-guide.mjs及--check exit=0；node scripts/checks/structure-check.mjs修复后exit=0（0 errors / 59 historical/external notes）。node build/compact-pipeline/review.cjs exit=0：490个明确变更路径，未知0；vendor全部2,345文件逐字节SHA256不变，原四份文稿SHA256不变，.gitconfig未读取/执行/入库；根15项。限定git diff --check及未跟踪新文件直接空白/冲突检查通过。目录/路径段数另由196项映射计算复核为32→12、源码6→4、资源6→5。备份使用明确scope，不包含原五项dirty、build、本地配置或凭证；正常hooks，不强推/合并/部署。

限定实施备份 **a81d175cb62d9ab120b1a8af8c9d4428e84e8313**：正常hooks commit exit=0（backup-commit）；490个明确原/新路径由Git识别rename。push origin HEAD:refs/heads/fix/round29-gateway-security-20261115 exit=0（backup-push）；ls-remote exit=0（backup-remote），远端完整hash与本地一致。实施备份后工作区精确保留原五项dirty，用户文稿、.gitconfig、build和凭证未入库。仅本回执、STATUS和两份生成文件记录此次实绩后正常收尾备份，最终收尾hash由答复提供，避免自引用；Gitea备份成功与一万行目标/实机验收分开。

## 20. 四功能独立文件夹与共享 JSONL 工作区

基线HEAD 89744a33e90809da950d99af256fda1a6aba3e3d，分支fix/round29-gateway-security-20261115。本节是本批设计审阅回执；沿用用户已授权的并行实施与限定个人Gitea备份。最晚追加输入为四个同级核心功能各有自己的文件夹。

### 用户要求与本批实际行为

| 用户确认事项 | 当前实现 |
|---|---|
| 四个同级核心功能，共用完全相同的左栏 | AppWindow唯一创建侧栏；workspace.jsonl驱动首页、侧栏按钮及菜单，标签来自各功能原契约；当前功能高亮及标题随feature更新 |
| 每功能各有文件夹，切换即加载并显示 | WorkspaceSession按feature保存文件夹，统一load_folder/CreateFolderView；首次进入分别选择，此后本会话复用；换权限夹保留凭证/Git关联；返回恢复目标feature/文件夹/文件名 |
| 工作区、概览、若干JSONL配置 | 同一左栏分为工作区、概览和该目录实际集合。四功能概览均使用同一个统计/列表视图；选择文件仍保留当前feature与高亮。JSONL名称/标签/字段来自原目录契约与数据 |
| 列表与右侧/下方详情，二级编辑 | 现有响应式列表/只读详情复用；ShowFieldDialog提升至L2，记录和偏好共同消费。RecordDialog仅保留调用及原随机值能力回调，生成器/集合提示由JSONL声明 |
| 首页真实胶囊滑块 | UiControls单份轨道/滑块绘制；按所选实例事实移动；点击启停当前实例，停止保留原确认。未选择配置时进入代理工作区；pending禁用开关，标题仍可导航；无变化不重绘 |
| 不硬编码两份动作创建与执行 | ContractActionBinding由同一JSONL契约同时控制创建和派发；权限10、代理9、Git4、偏好3，共26个既有页面动作，原业务函数/检查顺序保留 |

按feature分别关联不要求四个不同物理目录，允许用户明确选择同一目录；程序不创建、迁移或写入真实工作目录，也不把关联持久化进只含两项偏好的user_config。目录仍使用原ui-contract.jsonl与数据契约；并非可以无契约编辑任意文件。本批新增的是统一归属与呈现，不偷偷改变数据模型。

### 删除的重复与实际生产消费者

- 删除FolderView内部隐藏导航、返回及四功能按钮、绘制/布局/消息处理。AppWindow不再复制隐藏LISTBOX内容，不使用数字索引伪装文件名。唯一语义接口为FolderCollections、SetFolderCollections、SelectFolderCollection、CurrentFolderCollection。
- 过滤只影响列表/统计，不裁剪业务快照；概览行映射源文件索引，双击和返回使用稳定文件名。默认从各自文件夹显示全部JSONL；不存在的文件不被伪造。
- 删除UI覆盖JSONL字段顺序的两套优先排序，使用原derive_table_fields/derive_detail_fields；托管私钥文件内容适配值仍跟随路径字段并遮罩。
- 通用FieldDialog在L2保留原窗口类、控件ID、滚动/Tab、秘密寿命及保存回调；记录适配器处理原random_hex_32能力。没有第二份随机值生成实现，也没有L2依赖L3。
- GatewayEditor全局字段由单份绑定表驱动创建、填充和布局；路由/全局共用已有字段读取与错误转换。save_path仍只是编辑目标，不混进保存数据。
- 首页重复的权限/代理按钮删除；菜单/侧栏不再维护各自四功能表。删除已无消费者的LayoutAppActions。

### 代码量与需要继续审阅的差异

node scripts/dev/source-metrics.mjs --features --all-owned：188份源码，23,563物理行、22,104非空；基线23,453，净增110。打包JSONL680行（不计预算），源码加数据24,243。tests11,109、scripts4,486、根CMake418均另计；vendor不计。本轮实现真实开关/独立文件夹及配置注册后净增，不把职责迁移当成净删减；严格少于10,000仍差13,564行。

| 唯一功能归属 | 物理行 |
|---|---:|
| credentials | 4,329 |
| permissions | 4,123 |
| proxy | 5,593 |
| git | 1,114 |
| ssh（Git相关独立小计） | 577 |
| shared | 6,325 |
| mixed_host | 1,485 |
| resources（RC/h，JSONL另计） | 17 |

共享和混合入口不重复摊给四功能；目录分层与功能归属是不同统计轴。专用代码减少与共享代码增加须一起核算。

以下是仍存在的实现差异，不冒称用户新增需求，也不以本批共享化宣称已经消除：

1. 权限、代理和Git的“工作区”仍有专用生产投影/控制器，概览与底层JSONL已共用；签发/范围/配置/Git选项等专用二级表单尚未全部转为FieldDialog。
2. 代理运行配置仍为原JSON，Git选项仍为会话草稿，授权事件仍为原grants JSONL。新侧栏没有把这些后端格式强行转换为一种工作流文件。
3. 通用JSONL浏览实现仍与凭证命令放在L3_1分支；L5已让四功能真实复用，彻底迁入L2还需把业务动作以已注册回调注入，不能建立L2→L3反向依赖。
4. Git列表的repo/scope投影与其JSONL list视图元数据仍不完全一致，权限状态投影仍有多处构造，可继续合并。未为候选添加新框架或依赖。
5. 授权、修订、CAS、秘密处理、审计及协议保持当前契约；历史额外复杂度的进一步删除需按实际消费者审阅，不能包装成用户要求。全量少于一万与零重复仍未达成。

### 聚焦验证、失败与边界

原始命令/退出码/耗时与失败日志保存在本地build/jsonl-workspace/commands.jsonl和对应log，不入库。当前最终结果：

| 命令 | 当前结果 |
|---|---|
| cmake --build --preset debug --target CredLedger cred_ui_tests cred_workspace_contract_tests --parallel | exit=0；build-final，10.03s |
| ctest --preset debug -R '^(cred_editor_pipeline_tests|cred_proxy_runtime_tests|cred_ui_locale_tests)$' --output-on-failure | exit=0，3/3，15.11s；编辑/导航5.66s、虚拟运行7.99s、同屏双语1.44s |
| node scripts/checks/application-boundaries.mjs | exit=0，0 errors |

增加的是现有聚焦测试中的少量行为断言：四功能保留feature、概览/文件名/返回、独立来源、动作从JSONL移除即不能派发；将旧隐藏控件测试改为语义API。已有TestNavigation通过虚拟适配器验证开关只操作所选实例，另一个运行实例保持；pending不重复派发，标题不启停，键盘/无配置入口保留。运行该测试时不执行DPI矩阵。

保留失败而非覆盖：首次editor-pipelines exit=8（0.75s），新permission.models action ID与原字段ID重名，改为permission.action.models，命令不变；第二次exit=8（3.75s），OpenCollection引用来自正被RefreshNavigation重建的vector，改为参数持有文件名副本。限定两轮定位后原聚焦通过。首轮ui-smoke exit=8（0.99s），旧断言期待pending时含ON，改为验证处理中及禁用；随后单次smoke通过，最终标题/键盘接线调整后再跑三项相关检查通过。

工具事件单列：Node受限写入源码/证据发生EPERM，自动审查后仅对仓内明确路径执行成功；若干读取使用不存在的旧文件名、Windows glob/PowerShell显示编码不匹配，改用实际路径和UTF-8读取，无真实数据读取或产品行为影响。并行代理报告初次补丁超时后重试，已以当前构建验证，不引用代理静态检查为运行通过。

本批没有运行Release、全量CTest、正式SkipLive、provider/真实凭证、实际计划任务/客户端home/Git安装或尺寸/DPI矩阵。原首页隐藏创建→布局→显示及相同状态不重绘保留；真实桌面闪烁、残影/焦点与live仍未验收。备份成功不替代验收。

文档/结构/保全当前结果：generate-guide生成exit=0，--check只读检查exit=0；structure-check exit=0（0 errors，59项历史/可选外部说明）；application-boundaries exit=0。限定审阅脚本确认52个明确变更路径、unknown=0、原四份文稿SHA256不变、2,345份vendor逐字节不变；根15项，本地可选.gitconfig只计名称、不读内容。原五项dirty均排除备份，build/证据、凭证和本地配置不暂存。限定备份结果后续追加。


### 限定备份与最后调用点核对

52个明确路径的实施提交835aa374659c0d43e7145aa7c1f20ed171285f15已正常push至origin的fix/round29-gateway-security-20261115，exit=0；git ls-remote返回同一完整hash。远端为现有个人Gitea，未force/merge/部署。原四文稿及本地.gitconfig仍未暂存，第三方/build/本地数据未入提交。

备份后的剩余调用点审阅发现权限页13028仍发IDM_OPEN_CRED_FOLDER（现为凭证入口），已改用命名的kWorkspaceChooseFolder；根选择按钮/Ctrl+O共用此命令，在当前feature内选夹。补充现有聚焦断言：取消选择时仍停留权限功能/原目录。folder-command-build exit=0（受影响三个目标）；picker-test-build exit=0（仅测试目标）；picker-final exit=0，1/1，5.72s。此后未再修改产品源码。最后一次一行命名常量使源码从23,562变为本节当前23,563；本节表及STATUS已同步。

选择器修正、本文与离线页纳入同分支后续限定提交；返回结果提供最终远端核对HEAD，避免回执引用自身尚未产生的提交hash。备份证据与当前验证分开记录；完整验收、真实桌面/live和少于一万仍未完成。

## 21. 默认目录、JSONL 表格与侧栏重绘修正

基线HEAD bc0dbb73df142506e2a94384f1cbc9b8fe1b286c，分支fix/round29-gateway-security-20261115。最新用户要求覆盖§20的“四功能首次各自选夹”：只有凭证目录可选，另三功能使用项目默认目录。本批沿用既有并行实施及限定个人Gitea备份授权；主题模块由并行代理修改，根会话审阅并执行实际构建/检查。

### 用户问题与实现

| 问题 | 本批结果 |
|---|---|
| 凭证演示目录被当成默认、其余三个要求选夹 | 凭证唯一使用文件夹选择器与路径栏，启动无指定目录时不加载examples。权限/代理/Git直接加载项目默认目录；无需先选择凭证夹即可浏览定义 |
| 三功能没有JSONL表格 | 原permissions_management/credential_proxy/git_assistant.jsonl分别移动到assets/同名目录/definition.jsonl，加各自ui-contract。生产页面与共用表格都读同一份定义文件；每个目录真实行进入概览/表格/详情，不造占位示例 |
| 默认目录定位 | CMake配置将六个JSONL复制到exe旁workspaces/功能ID；GetModuleFileName定位，不依赖cwd；分发exe时须携带此目录。原三份RC打包副本及资源ID映射删除，不保留双源fallback |
| 默认定义v1被凭证loader判为旧数据 | FileContract增加声明式row_version，默认3，三个UI定义契约声明1；现有旧envelope拒绝检查仍通过，没有恢复迁移/兼容实现 |
| 浏览目录和业务来源混淆 | permissions_source与导航历史独立保留，权限操作用明确凭证来源；Git/代理的workspace context继续接凭证上下文。浏览默认目录不会自动执行、签发或改写运行配置 |
| 切换JSONL后侧栏左下闪白 | 按钮WM_ERASEBKGND用原深色侧栏brush；BM_SETSTYLE不额外擦背景；theme::Move边界不变即返回；高亮未变不失效；导航不再RDW_ERASE整窗。移除权限遗留隐藏目录标签/选择器/派发 |
| UI库优化方向 | 已记入计划§12：RmlUi优先候选用于retained/declarative；ImJSchema/ImRAD作为ImGui方向备选。未引入新UI依赖、未更改视觉设计 |

当前共享路径为feature目录→load_folder→FolderView→概览/表格/详情。目录定义仍为只读项目配置，通过源文件修改、构建和重启生效。它们是字段/动作的真实生产配置，**不是实际grant、运行代理配置或Git会话草稿**。后三者尚未全部存为JSONL，也未完成统一可编辑配置模型；这一差异继续开放，不能把只读定义表格当成整个数据驱动设计已经完成。Win32控件属于retained控件，但布局仍主要为C++命令式，完整声明式布局尚未实施。

### 聚焦验证与失败记录

本地原始记录在build/jsonl-workspace/commands.jsonl及defaults-*.log，不入库。

| 实际命令 | 结果 |
|---|---|
| cmake --build --preset debug --target CredLedger cred_ui_tests cred_workspace_contract_tests cred_tests --parallel | defaults-build exit=0，17.93s；CMake自动重新配置并复制默认数据 |
| ctest --preset debug -R '^(cred_tests\|cred_editor_pipeline_tests\|cred_proxy_runtime_tests\|cred_ui_locale_tests)$' --output-on-failure | defaults-focused exit=8，3/4；核心1.35s、编辑/表格5.75s、一次双语1.37s通过；运行测试旧上下文断言失败 |
| cmake --build --preset debug --target CredLedger cred_ui_tests cred_workspace_contract_tests --parallel | defaults-build-final exit=0，9.27s；defaults-picker-clean-build exit=0，5.72s（后者移除遗留隐藏选择器） |
| ctest --preset debug -R '^(cred_editor_pipeline_tests\|cred_proxy_runtime_tests)$' --output-on-failure | defaults-focused-final exit=0，2/2，13.43s；运行7.74s、编辑/表格5.68s |

失败后先声明最多两轮定位；一轮确认失败断言仍期待打开权限功能就选择SyntheticWorkspaceFolder，改为验证无凭证来源即可打开默认目录。保留显式凭证上下文、取消跨夹、历史/筛选/选择恢复和所选代理启停断言，最终两项通过。调整业务上下文提交前检查，不能在取消权限草稿时替换凭证目录。现有工作区检查增加三默认目录不调用picker、路径仅凭证可见、四功能真实表格行及返回身份；侧栏按钮擦除阶段像素等于Sidebar，未依赖PrintWindow伪造结果。

未运行Release、完整CTest、正式SkipLive、独立尺寸/DPI矩阵或真实provider/凭证/计划任务/Git安装。双语冒烟仅本批一次；最终受影响编辑/运行重新核对。合成擦除验证不代表实机视觉闪白已完全消失，真实桌面首屏、焦点及live验收仍开放。

工具事件：首次Node spawn git EPERM，自动审查后在仓内build证据目录完成基线；PowerShell Move-Item受限，改用apply_patch移动准确的三个文件；若干补丁上下文不匹配未写入，按实际行重发。未读取本地.gitconfig或真实数据，不新增审批流程。

### 代码量与结构

source-metrics --features --all-owned：188份自有产品源码，23,601物理行、22,142非空；较§20净增38。JSONL683行不计预算（原定义移动、加三行加载契约），含数据24,284行。严格少于10,000仍未完成；不以移资源目录、改扩展名或只算领域层冒充删减。

| 唯一归属 | 物理行 |
|---|---:|
| credentials | 4,329 |
| permissions | 4,120 |
| proxy | 5,593 |
| git | 1,114 |
| ssh | 577 |
| shared | 6,369 |
| mixed_host | 1,485 |
| resources（RC/h） | 14 |

旧目录映射表的历史源名保留，当前链接改指向assets/功能ID/definition.jsonl；三目录各有INDEX_5，父索引和结构注册对应实际深度。统计器与离线生成器改为递归计入assets内JSONL，防止资源进子目录后漏算。文档/结构/保全及限定备份实绩在本节后续记录，备份成功与产品/视觉验收分开。

文档/保全本批检查：node scripts/dev/generate-guide.mjs exit=0；--check只读校验exit=0；node scripts/checks/structure-check.mjs exit=0（0 errors / 59 historical/external notes）；node scripts/checks/application-boundaries.mjs exit=0。defaults-review.cjs审阅35个明确路径，unknown=0、diff空白/冲突检查通过；原四文稿SHA256不变，2,345份vendor逐字节不变；根15项，.gitconfig仅计名称，未读取/执行/暂存。三份原定义为移动，未改变业务字段/动作内容。备份限定这些明确路径，排除原五项dirty、本地配置、build证据和任何凭证；使用现有分支的正常commit/push，不force/merge/部署。提交及远端核对结果在交回时提供，避免回执自引用尚未生成的hash。

限定实施备份已完成：**3fb696bf083d90f1bd77069fdce08bb874eec9ff**，32个Git变更项（35个明确原/新路径中的三组识别为100% rename）。正常commit exit=0；push origin HEAD:refs/heads/fix/round29-gateway-security-20261115 exit=0；ls-remote exit=0返回同一完整hash。备份后工作区精确保留原五项dirty。本文、STATUS与离线派生物仅追加已发生的备份事实后正常收尾备份；最终收尾hash由交回答复提供，不改产品源码或重跑无关测试。

## 22. 删除重复标题栏与统一布局设计审阅

2026-11-20，基线bcfef4e31422c7080b3cda020e846ac2d7ed2a2b，分支fix/round29-gateway-security-20261115。用户要求移除右侧与左侧当前功能名重复的白色大条、比较现代项目、讨论迁ImGui时机；追加明确权限应按授权使用方的执行设备分JSONL。当前机器分文件是已确认的设计方向，尚未改写存储，不以只读definition.jsonl冒称业务数据统一完成。

实际代码删除AppWindow header句柄、HeaderPaint、控件创建、布局、Z序及标题更新。普通功能右侧内容top=0，凭证仅保留60逻辑像素路径工具栏；首页无历史时top=0，有返回历史时保留56像素。ContentTop同时供滚动页布局、裁剪和焦点揭示使用，不保留原104像素空白。侧栏仍显示功能名/当前按钮，首页状态开关、路径选择和业务契约不变。没有仅隐藏重复控件、没有替换UI库或新增依赖。

既有UI断言同步新几何和删除标题后的语义：默认三功能从顶部显示、凭证只保留路径栏、双语左侧权限入口和当前标记仍正确。没有新建测试套件，不运行全量/DPI矩阵。实际命令与原始日志在本地build/jsonl-workspace/titlebar-*.log和commands.jsonl：

| 命令 | 结果 |
|---|---|
| cmake --build --preset debug --target CredLedger cred_ui_tests cred_workspace_contract_tests --parallel | titlebar-build exit=0，10.16s |
| ctest --preset debug -R '^(cred_editor_pipeline_tests\|cred_ui_locale_tests)$' --output-on-failure | titlebar-focused exit=8；编辑/导航1/1通过5.32s；双语因旧断言仍要求15804标题而失败1.31s |
| cmake --build --preset debug --target cred_ui_tests --parallel | titlebar-test-build exit=0，3.34s；仅更新测试，没有后续产品源码改动 |
| ctest --preset debug -L ui-smoke --output-on-failure | titlebar-smoke-final exit=0，1/1，1.32s |

发现失败先声明一轮定位/重跑预算；改为核对左侧双语标签、当前功能高亮和重复控件不存在，而不是恢复用户要求删除的标题。顺带将未运行的旧可选矩阵断言/固定104高度改为新契约，未执行矩阵。未运行Release、全量CTest、正式SkipLive、provider/真实凭证/真实客户端/计划任务/Git安装。实机肉眼效果仍需用户复核。

研究使用公开GitHub元数据与README，官方星数及许可记录在计划§13。官方截图已实际下载并查看Beekeeper、DbGate、ImHex，本地HTML比较页同时给出统一模板示意；仅作设计审阅，不是产品实现图。Files README截图路径404，保留官网链接。网络首次沙箱TLS错误，按公开只读查询授权在自动审查后成功；raw图床DNS失败后DbGate改用GitHub Contents API下载，未虚构抓取成功。没有独立口碑/在线评测核验，也不以星数作质量证明。

设计结论：四功能的右侧可以共用工具栏、统计、表格、详情及二级编辑模板，动作/状态由数据和现有生产逻辑供给，不再将现有专用页面实现称作无法合并的用户需求。先定单一模板接口即开始迁库，不等四套旧页面像素全部稳定；如果目标是retained/declarative，RmlUi比immediate-mode ImGui更贴合。此次没有自动替用户决定并替换整个UI栈。

机器文件后续须真实统一读写：当前PermissionDialog.cpp仍固定state.folder/grants.jsonl，GUI签发/续期/撤销、CLI、Broker、Node及人工授权归属均需接共同存储解析。用户确认按执行设备划分，不能按被访问设备划分；无执行设备的人类授权须保留明确未限定集合，不伪造本机归属。左侧多文件导航早已可用，真实设备授权分文件、四工作区完全统一与完整声明式布局仍为未实施项。

source-metrics --features --all-owned当前188份自有产品源码23,594物理行、22,135非空，较§21净减7；JSONL683行不计预算，含数据24,277行。根15项。原四份文稿及2,345份vendor按已存SHA256保全，原五项dirty排除备份；不读取/执行本地.gitconfig。文档/结构/限定备份实绩后续追加，备份成功不替代设计或实机验收。

本批文档与保全当前检查：generate-guide生成exit=0，--check只读检查exit=0；structure-check exit=0（0 errors / 59 historical/external notes）；application-boundaries exit=0。titlebar-review.cjs核对10个明确变更路径、unknown=0、原四文稿SHA256不变、2,345份vendor逐字节不变、根15项，diff空白/冲突检查通过。比较图册与下载图片仅留build，未引入上游产品代码。沿用既有授权，仅对这10个明确路径执行正常个人Gitea备份；不force/merge/部署，远端核对hash由交回答复提供，保留命令日志，不以备份替代真实桌面或按设备文件实施。

## 23. 执行设备授权目录与仓外 JSONL 适配

2026-11-20，基线40fecbd3d3ab992ed45af3cb46bdd23a974c5aad。用户授权按授权使用方执行设备实际存储，并要求给仓外凭证夹维护AI发布适配说明；后续追加先Git备份再统一主UI。本节先交付分区存储基线，后续主UI单独记录，不把设计称作完成。

真实实现：Grants统一UTF-8设备名→device-hex.jsonl、明确空human→unscoped.jsonl、目录聚合/事件链/文件归属/全局ID检查；GrantWrite复用原候选校验/原子写入，以目录锁串行目录入口，每个目标文件独立尾CAS。续期/撤销/模型收窄保持设备，收窄两事件仍同文件原子写。AI设备非空且最多100UTF-8字节；human明确空只匹配空请求，不作为通配授权。显式单文件底层API保留，但不作旧文件名回退；调用方不应绕开目录入口并发维护分区。

GUI权限存储为exe旁workspaces/permissions_management，与可选择的凭证source分离；测试注入隔离目录。目录元数据忽略于授权判定，只读通配契约动态发现真实文件并使用既有FolderView列表/详情，固定契约顺序不改。CLI grant-list输出核心已验证事件与分区尾；apply-ai-plan删除自行解析历史的副本，消费快照并分别推进CAS。Node缺省folder/permissions，Broker显式--grants，部署须统一绝对权威目录；没有自动迁移、兼容双写、provider请求或仓外数据改写。

[permissions-directory-1指南](../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md)包含目录、完整issue/revoke字段、动作/约束、已有凭证v3与契约v1要求、原行历史离线分组、校验命令和可复制AI指令。grant schema_version仍1；不创造凭证v4或迁移命令。续期独立grant按自身原issue处理，不解析reason/note猜关系。新增说明与索引发布不代表仓外迁移/部署已完成。

本地build/jsonl-workspace/commands.jsonl和partitions-*.log保留实际命令：

| 命令/记录 | exit及结果 |
|---|---|
| affected core Debug build / partitions-core-build | 0；9.849s |
| ctest -R '^(cred_grants_tests\|cred_grant_write_tests)$' / partitions-core-tests | 0；2/2，1.24s |
| cred Debug build / partitions-cli-build、partitions-cli-log-build | 均0，4.726s / 4.490s |
| node partition-tools-check.mjs / partitions-cli-tools | 0；目录默认/UTF8两设备/分区CAS/幂等/撤销重签/损坏拒绝，0.725s |
| node partition-gateway-check.mjs / partitions-node-default | 0；默认目录/不回退/即时撤销，0.390s |
| node tests/integration/opencode_gateway_tests.mjs build/vs/bin/Debug/cred.exe / partitions-node-integration | 1；旧fixture ui-contract仍声明缺失grants.jsonl，0.194s；声明一轮修复预算 |
| 同命令 / partitions-node-integration-fixed | 0；修正夹具后1.771s，仍保留显式文件API安全专项 |
| affected UI/JSONL/grants Debug build / partitions-ui-build | 1；新测试将planned JSON当GrantEvent，6.263s；声明一轮类型修复预算 |
| 同目标 / partitions-ui-build-fixed | 0；14.021s；测试改走现有strict parser，不改vendor或恢复兼容 |
| ctest六项聚焦 / partitions-focused | 8；JSONL/grants/writer/editor及双语5/6通过；runtime旧断言仍假设授权跟随credential source，16.47s |
| cred_ui_tests rebuild / partitions-runtime-build-fixed | 0；3.308s；仅修正独立权威目录的测试预期 |
| ctest -R '^cred_proxy_runtime_tests$' / partitions-runtime-fixed | 0；1/1，8.04s；含UI两设备写入/跨设备推进后正确撤销CAS/共享侧栏文件表格 |

首次沙箱evidence日志写入EPERM，未当作构建结果；通过获准的局部构建/日志写入重试。没有Release、完整CTest、DPI/尺寸矩阵或正式SkipLive；双语仅一次。当前188份自有产品源码23,797物理行/22,334非空，较§22增203，增加来自真实目录能力和接入，不以移文件/压行宣称缩减；JSONL685独立排除，少于一万仍未达到。完整统一主模板、渲染库迁移与实机视觉仍未完成。文档/保全/限定备份的最终结果在本节后续追加。

基线备份前检查已完成：generate-guide及只读--check均exit0；structure-check exit0（0 errors / 59 historical/external notes），application-boundaries exit0。partitions-review逐项核对32个明确路径，unknown0，原四文稿SHA256不变，2,345份vendor逐字节不变，根15项；本地.gitconfig仅计名称，未读取/执行/暂存。首次review子进程受沙箱EPERM阻止，局部获准后通过。沿用用户既有及本次明确Git备份授权，仅正常commit/push这些路径；排除原五项dirty、build证据和真实配置/凭证，不force/merge/部署。完成远端hash核对后才开始清理旧主模板。

该基线正常commit/push均exit0，ls-remote返回同一完整hash：f31c6a65c1635b9fb14436205efe3aedc5084ec8。四核心UI旧模板的删除在此备份核对之后开始。

## 24. 四核心功能统一主页面与旧模板删除

2026-11-20，基线f31c6a65c1635b9fb14436205efe3aedc5084ec8，分支fix/round29-gateway-security-20261115。用户要求先Git备份，再清理非标准主模板，优先统一美观；字段标题、可选字段和绑定关系以后共同审查。本批不新增字段版本或业务功能。

### 实际实现与删除

四核心功能全部路由同一个FolderView，沿用feature目录→load_folder→概览统计→JSONL表格/搜索→只读详情的生产路径；窄窗详情下移，普通编辑在二级窗口。左侧相同导航和功能高亮；仅凭证管理保留外部目录路径栏。读写集合显示原新增/编辑，只读集合隐藏这些入口并扩展搜索空间；非凭证功能右上统一“工具”入口。

删除CreatePermissionPage、CreateCredentialProxyPage、CreateGitHelperPage及专用一级布局，删除权限一级草稿/上下文缓存和重复编辑器、Git重复选项编辑器及主窗专用投影/派发。业务工具直接调用既有ShowPermissionDialog、ShowGitHelperDialog；ShowCredentialProxyDialog引用主窗唯一ProxyRuntime，不另建服务状态。根timer继续运行，二级timer仅刷新显示；关闭工具不停止后台实例。权限嵌套工具由GA_ROOTOWNER取得同一会话及授权目录；元数据目录不作为业务凭证来源。管理托盘恢复当前语义功能，不因共用pages[1]误回凭证页。授权、事件分区、revision/CAS、审计、协议和确认执行逻辑未改。

共享Label改为父页面WM_CTLCOLORSTATIC背景/文字颜色，修正截图可见白色条带；单行标签沿用ellipsis。工具/更多按钮宽度复用MeasureText，七项公共JSONL文案去除重复英文；未重设计业务字段。已查看最终凭证表格、权限概览/表格截图；四功能同一模板的合成捕获位于本地build/jsonl-workspace/unified-ui-previews/shared-{overview,table}-f1..4.bmp，不入产品备份。

### 聚焦验证、失败与排查

本地commands.jsonl与unified-ui-*.log记录实际命令；下表耗时取工具/CTest输出，非历史PASS。

| 命令/证据 | exit与结果 |
|---|---|
| cmake --build --preset debug --target CredLedger cred_ui_tests cred_workspace_contract_tests --parallel / unified-ui-build | 1；产品构建成功，测试全局ProxyRuntime缺命名空间；5.834s |
| 构建两个测试目标 / unified-ui-build-fixed | 0；7.195s，测试类型限定为cred::ui::ProxyRuntime |
| ctest --preset debug -R '^(cred_editor_pipeline_tests\|cred_proxy_runtime_tests\|cred_ui_locale_tests)$' --output-on-failure / unified-ui-focused | 8；编辑与双语通过，runtime仍向已删除一级页发送刷新消息，7.991s |
| cred_ui_tests构建 / unified-ui-runtime-build | 0；3.216s，改为刷新真实二级工具 |
| runtime单项 / unified-ui-runtime-fixed | 8；45.02s timeout，未当作通过 |
| 三个受影响目标构建 / unified-ui-polish-build | 0；7.039s，包含共享标签/文案/按钮度量修正 |
| ctest --preset debug -R '^cred_proxy_runtime_tests$' --output-on-failure -V / 工具session94315 | 1；45.01s timeout；临时诊断显示相对配置、无效配置Stop、状态、worker限制、托盘、设备分区均已完成，停在导航 |
| 三个受影响目标构建 / unified-ui-navigation-build | 0；6.872s，完成导航测试适配并删除临时trace，含管理托盘修正 |
| ctest三项同首轮命令 / unified-ui-final-focused | 0；3/3，13.51s：双语1.20s、runtime6.89s、编辑/表格5.41s |

最终timeout排查声明最多两轮；读码确认未配置/未知代理开关现进入模态工具，旧测试未关闭它而阻塞SendMessage。测试用timer关闭实际工具，保留所选实例异步Start/Stop、确认、pending、键盘、非所选实例不受影响和Back断言；一次最终运行即通过。没有为满足旧断言恢复专用主页面。最终标签及导航产品变化后才重跑已通过的编辑/双语；没有扩大为全量回归。编译/证据写入曾遇沙箱EPERM，获准局部执行后成功；一次指标命令误用scripts/checks路径而失败，改为既有scripts/dev/source-metrics.mjs。

未运行Release、完整CTest、正式SkipLive、独立尺寸/DPI矩阵或任何live部署/provider/Git安装。既有编辑检查内部产生的预览不代表额外跑矩阵。合成截图已核对，实机首屏/闪白/焦点仍待用户验收。

### 实际规模与后续共同审查

node scripts/dev/source-metrics.mjs --features --all-owned：188份自有产品源码23,733物理行/22,269非空，较§23净减64；JSONL685另列排除，含数据24,418。统计包括UI、入口、适配器与共享实现，不通过移动、压行或只算领域层降低总数；严格少于10,000仍未达到。

| 唯一归属（共用代码不重复分摊） | 物理行 |
|---|---:|
| credentials | 4,359 |
| permissions | 4,197 |
| proxy | 5,588 |
| git | 1,075 |
| ssh | 577 |
| shared（含偏好与主窗） | 6,389 |
| mixed_host | 1,534 |
| resources（RC/h） | 14 |

本批统一的是四功能一级页面。权限已有真实设备事件JSONL；代理/Git默认表仍是既有字段/动作definition，不是运行实例或可编辑业务配置。原代理JSON与Git执行模型、二级授权/运行表单保留；字段标题、绑定关系及进一步合并方案留待用户审查，不将这些现有实现差异说成用户新增需求。未迁移UI库，完整声明式布局仍开放。新的运行截图和源码可供本次设计复核；保全、文档检查和限定备份结果随后追加。

本批最终文档/结构检查：generate-guide生成exit0，--check只读校验exit0；structure-check exit0（0 errors / 59 historical/external notes），application-boundaries exit0。unified-ui-review审阅31个明确变更路径，unknown0、diff空白/冲突检查通过；原四份文稿SHA256未变，2,345份vendor逐字节一致，根15项。本地.gitconfig仅计名称，未读取/执行/暂存；原五项dirty、build证据、真实配置/凭证均排除备份。沿用本次与既有授权，仅正常commit/push这些审阅路径，不force/merge/部署；提交及远端核对hash由交回答复给出，备份成功与设计/实机验收分开。

## 25. Proxy/Git 实际可编辑 JSONL 与生产消费链路

### 范围与实现

用户明确要求先完成实际配置JSONL化，再讨论字段。基线为已核对Gitea的2a453384c4e77f380f0e47df464d3d0c1cbb7c6f，分支fix/round29-gateway-security-20261115。保留原五项dirty输入；没有将历史计划的Native/兼容层恢复回来。

Proxy默认业务目录保存proxy.jsonl，可增加proxy-*.jsonl，每文件一个稳定代理id；Git保存helpers.jsonl或helpers-*.jsonl，同文件可有多个helper id。首份模板均为空，不创建演示机器或真实配置。共享FolderModel读取/投影、RecordDialog动态字段、默认JSON类型、原锁/CAS及追加写入器承载实际增改删恢复；未知可选字段保留。新strict_revisions契约检查v3、字符串id、连续rev、updated_ts及create/update/delete/restore次序。通配契约可用于可写业务文件。共享写入器修复“新文件还不存在即读取失败”，不以临时JSON镜像绕过。

L4_3_1代理加载/保存复用同一JSONL解析与修订写入，保留字节快照CAS和独立备份；Node直接投影同一文件。任务控制、安装和runner复用L4_3_2-GatewayConfig.mjs读取listen，不再各维护旧JSON解析器。旧JSON没有运行时回退。代理专用路由编辑器删除，外部编辑入口也调用共享记录窗口。routes原数组不拆字段，因包含placeholder而整体按秘密掩码；不改动掩码时保留原类型和值。

Git保存校验和选中file/id读取集中在L4_4_2-GitConfig，主表与工具消费同一实现；旧会话编辑字段删除。工具只展示保存值并执行原预览/应用/移除。确认、重新生成计划及实际写入前再次核对所选修订，配置被修改或删除则拒绝执行。url为空沿用原来源解析；明确url允许移除时不再依赖凭证。保存/删除JSONL不自动应用/卸载Git helper；保存不启停代理，运行实例提示需手动重启。原授权、audit、HTTP、退出码和停止持有实例行为保留。

Proxy/Git的definition.jsonl分别移至assets/credential_proxy.jsonl与assets/git_assistant.jsonl，作为RC202/203打包；业务目录不再展示元数据。CMake仅在不存在时创建空白业务文件，重建不覆盖实际保存内容。本机Debug/Release四份旧生成definition逐份比对源码SHA256后精确移除；没有递归清理、删除用户配置或加入永久迁移兼容代码。原文档中的旧路径/JSON示例保留历史并加当前说明。

[实际配置格式与仓外AI离线适配说明](../manuals/CRED-JSONL-PROXY-GIT.md)已交付，未自动修改仓外凭证、计划任务、Git helper或客户端home。显示标题、绑定关系及UI库迁移仍留待设计讨论；本批没有声称已完成retained/declarative渲染迁移。

### 本轮验证与失败记录

实际命令及输出存于本地build/jsonl-workspace/commands.jsonl与对应日志，不入备份。Debug限定受影响目标，没有运行Release、完整CTest、正式SkipLive、独立尺寸/DPI矩阵或真实provider/部署。UI测试使用独立workspaces副本，不编辑可执行文件旁的配置。

| 命令 / 日志名 | exit与结果 |
|---|---|
| node tests/integration/gateway_pipeline_tests.mjs / proxy-jsonl-node-stages | 0；98ms，Node修订读取与阶段合同 |
| powershell -NoProfile -ExecutionPolicy Bypass -File tests/integration/gateway_control_tests.ps1 / proxy-jsonl-powershell | 0；525ms，模拟任务控制，不安装任务 |
| node tests/integration/opencode_gateway_tests.mjs build/vs/bin/Debug/cred.exe / proxy-jsonl-node-integration、diagnostic、integration-fixed | 均1；335/180/179ms，3例placement_denied；未当作通过 |
| 同上 / proxy-jsonl-node-separated-config | 0；1,659ms；配置夹具移出凭证根，避免未注册JSONL使整个凭证夹校验失败；回环HTTP/安全检查通过 |
| cmake --build --preset debug --target CredLedger cred_ui_tests cred_workspace_contract_tests cred_pipeline_tests --parallel / configs-build | 1；6,135ms，修订map声明作用域错误 |
| 同上 / configs-build-fixed | 1；11,094ms，产品已构建，旧测试仍调用两参数Git工具API |
| 同上 / configs-build-final | 0；17,910ms，作用域和旧表单测试已修正；包括自动CMake重新配置 |
| ctest --preset debug -R '^(cred_pipeline_tests\|cred_editor_pipeline_tests\|cred_proxy_runtime_tests\|cred_ui_locale_tests)$' --output-on-failure / configs-focused | 8；8.06s，编辑配置通过6.84s；三项失败：测试工作区父目录缺失、Git夹具漏设key_fields |
| cmake --build --preset debug --target cred_ui_tests cred_pipeline_tests --parallel / configs-fixture-build | 0；5,333ms，仅重建修正夹具的两个目标 |
| ctest --preset debug -R '^(cred_pipeline_tests\|cred_proxy_runtime_tests\|cred_ui_locale_tests)$' --output-on-failure / configs-fixture-fixed | 0；3/3，8.32s：双语1.18s、核心0.31s、runtime6.83s；不重跑已通过编辑项 |
| node tests/integration/gateway_pipeline_tests.mjs / configs-node-final | 0；96ms，最后统一Node/C++删除标记语义后核对 |

编译失败保留并修复，没有恢复旧专用编辑器来迎合测试。CTest首轮失败后声明最多两轮定向排查；一次夹具修正即通过三项。编辑检查覆盖两个实际空文件的新增、修改、删除、恢复及rev1–4、Git工具选中保存行，核心覆盖代理JSONL往返、追加、备份/CAS、坏链、删除恢复/单身份及Git多记录选择/拒绝坏链。既有测试均服务保留功能，没有另建大型测试系统。测试通过是合成证据；实机桌面/live部署仍未验收。

### 当前规模与交回设计

node scripts/dev/source-metrics.mjs --features --all-owned：189份产品源码23,439物理行、21,987非空，较§24净减294；JSONL689行单列排除，含数据24,128。包含UI、适配器、入口和全部自有层；第三方、测试、工具/构建不计产品预算。没有通过搬目录、压行或隐藏共享层达标，严格少于10,000仍未达到。

| 唯一归属 | 物理行 |
|---|---:|
| credentials | 4,377 |
| permissions | 4,197 |
| proxy | 5,499 |
| git | 788 |
| ssh | 577 |
| shared（含主窗与偏好） | 6,451 |
| mixed_host | 1,534 |
| resources（RC/h） | 16 |

文档/结构检查：generate-guide生成exit0、--check只读检查exit0；application-boundaries exit0。structure-check首轮exit1，四处历史链接仍指向移动前definition.jsonl；保留旧路径文字并将可点击目标更新到当前打包定义后，定向重查exit0，0 errors / 59 historical/external notes。未修改历史业务结论。

configs-review明确审阅58个路径，unknown=0；原四份用户文稿SHA256未变，2,345份vendor逐字节一致，根15项。额外本地.gitconfig保留，仅计名称，未读取/执行/暂存。原五项dirty、build证据、真实配置/凭证不进入备份。源资产proxy.jsonl/helpers.jsonl为空白模板，运行数据仅留在本机生成目录。

沿用用户的限定Gitea备份授权，只正常提交/推送上述审阅路径到原个人开发分支；不force、merge或部署。configs-stage exit0：58个审阅路径形成56项Git变更（两对移动被识别为rename）。git commit -m "refactor: persist Proxy and Git configuration as editable JSONL" exit0，得到f57d9b0f6b6ac347b33b65641dacc70244337ca3；git push origin HEAD:refs/heads/fix/round29-gateway-security-20261115 exit0；git ls-remote origin refs/heads/fix/round29-gateway-security-20261115 exit0，与本地该hash一致。随后仅补记备份结果及重新生成的guide，作为文档补充备份；最后HEAD由交回答复给出，备份与合成/实机验收分别判断。

备份后普通沙箱复查脚本启动git遇EPERM，原输出保留；同一已审阅只读检查在获准执行环境完成。git status确认仅剩原五项dirty，未丢弃用户材料。当前未验项：真实桌面显示与操作、真实代理启动/任务安装、真实Git helper应用；未以模拟测试冒充live完成。

## 26. 从凭证示例生成开发工作区

### 实施与实际产物

2026-11-20用户指定开发阶段以examples/creds-demo生成另外三个功能JSONL，输出放在examples。基线34fb420e6b8486493b498779b490d1f10c7fb39f；原五项dirty保留。Debug GUI通过CMake取得源码examples绝对路径，L0入口调用L5-WorkspaceSeed初始化，再将生成根和默认凭证来源交给原工作区。首页仍先显示，四个功能继续同一FolderView；凭证路径栏仍能更换来源。Release不注入开发路径，保留可执行文件旁默认目录，未构建/声称验证Release。

初始化依次复用load_folder、credential_auth_url、grant_partition、load_grants、JsonlReader、FolderWriteSession与append_create。没有第二个JSONL解析器、秘密副本、自动授权、Git安装或代理启停。仅从打包目录复制UI契约/元数据；业务默认文件新建为空，绝不复制运行目录已保存的配置。每个目标文件加原锁后检查是否存在，存在即保留；重新初始化不覆盖编辑、历史、墓碑或随机placeholder。不做运行期自动同步/删改来源记录，缺失业务值保留待配置，不猜测repo或API策略。

已用真实Debug入口从TEMP工作目录启动，实际输出在本仓examples下：

| 目录 | 实际业务文件 |
|---|---|
| permissions_management | device-64656d6f2d7461697368692d3031.jsonl、device-64656d6f2d6a696775616e672d3031.jsonl、device-64656d6f2d73656f756c2d3031.jsonl；全部为空，对应3份devices登记，不伪造grant |
| credential_proxy | proxy-demo-bind-hermes-host-a-01.jsonl，引用原AI、binding、run、执行设备、placement、demo-cred-ai与service；enforce_auth:true，新随机占位密钥 |
| git_assistant | helpers-demo-cred-gitea.jsonl与helpers-demo-cred-github.jsonl，URL沿用原解析结果、引用原凭证ID；global:false，repo待填写 |

proxy.jsonl/helpers.jsonl空白集合及各自ui-contract保留手工新增用途；权限仍有既有definition。来源grants.jsonl为空，服务没有完整API策略，因此生成的是设计审阅配置草稿，不能宣称真实请求可执行；没有因自动生成而扩大权限。源creds-demo全部13文件SHA256前后相同，源内容未改写。三个生成目录已被.gitignore精确排除；结构登记为本机生成材料，examples索引注明职责，实际配置/本机绝对路径/占位密钥均不入开发备份。

### 本轮定向验证与偏差

| 命令 / 证据 | exit与结果 |
|---|---|
| cmake --build --preset debug --target CredLedger cred_workspace_contract_tests cred_ui_tests --parallel / seed-build | 0；12,254ms，含CMake重新配置 |
| 同上 / seed-build-reviewed | 0；5,537ms，完善缺失文件写锁，避免复制已保存运行配置后重建 |
| build/vs/bin/Debug/cred_workspace_contract_tests.exe --workspace-seed / seed-focused | 0；1,526ms，15项检查：坏来源不写、三目录可读、无伪造授权、来源引用、Git URL、重启保留人工编辑/placeholder及三功能导航 |
| ctest --preset debug -L ui-smoke --output-on-failure / seed-ui-smoke | 0；1/1，同屏双语1.17s，总1.18s；未跑独立尺寸/DPI矩阵 |
| 隐藏启动Debug GUI，从TEMP启动、隔离CRED_AUDIT_DIR到build | 初轮脚本exit1，8s内MainWindowHandle为0；文件已生成，进程仍在，不记为启动通过 |
| 按本次启动PID40772枚举CredLedgerCredentialApp并发送WM_CLOSE | 0；隐藏主窗实际存在，正常退出；原样核对13份来源哈希 |
| node scripts/dev/source-metrics.mjs --features --all-owned | 首轮未登记WorkspaceSeed而失败；将两个新文件明确归属shared后重新统计，不省略新增代码 |

隐藏启动检查失败后声明只排查一轮：PowerShell不把隐藏窗口列为MainWindowHandle，按本次进程ID核对主窗后正常关闭，不重复启动、强杀或触碰其他窗口。未安装任务、修改Git或发起provider请求。真实桌面视觉/交互和live仍未验收。相对--folder在Debug入口规范化为绝对路径；该最后入口修正后仅补构建GUI，不重跑已通过的无关检查。

当前产品191份源码23,573物理行，较§25增加134行；JSONL689行排除。新增为实际生成/装配逻辑，未以工具归类隐藏产品行数，少于10,000仍未达到。字段标题、关系显示和缺失业务字段继续交回用户共同审查。最终结构/guide、保全及限定备份结果在本节末补记。

最终入口构建seed-entry-build exit0（2,330ms）；application-boundaries exit0。generate-guide生成及--check只读检查均exit0，structure-check exit0（0 errors / 59 historical/external notes）。seed-review明确审阅21个路径，原四份用户文稿及13份creds-demo哈希不变，vendor 2,345份逐字节一致，根15项；.gitconfig未读取/执行/暂存。生成目录精确忽略，原五项dirty与build证据全部排除。沿用限定开发备份授权，仅正常提交并推送这21项源码/工具/文档至原个人Gitea开发分支；提交与远端hash核对结果随最终交回答复给出，不force/merge/部署，备份与功能及实机验收分别判断。

## 27. 字段关系共同设计输入

用户补充权限“设备（左栏JSONL）→设备上的应用→身份→绑定权限”，凭证“类型（左栏JSONL）→身份→账号→应用→服务”。已记入计划§18和STATUS为DESIGN。核对示例及现有引用发现apps.jsonl当前kind为account，尚不能当作独立应用目录；account_id也不能自动等同稳定记录ID。左栏类型含义和执行身份/登录身份边界待共同确认。未改产品、源示例、生成JSONL、授权合同或存储格式；不运行产品测试、不提交/推送本次讨论记录。仅重新生成guide并检查漂移/链接，结果以当前命令输出为准。

后续确认：权限按授权使用方执行设备组织，使用身份指应用的执行身份；凭证夹本轮延期。权限表为Application / UseIdentity / Available Credentials / Status，复用共享列表、详情及二级操作窗口。“显示历史”关闭仅看当前有效条目，打开看全部条目，不是只切换修订；不存在明确应用引用时显示未关联。用户已授权子代理实施、主代理复核后再交回实际结果，本段不作为完成证据。凭证代理下一页也已确认按设备组织，右表“代理名称 / 使用身份 / 绑定凭证 / 监听地址 / 运行状态”；目前仅登记该页设计，不提前宣称实现。权限实现及本轮实际验证另在下一节记载。

## 28. 权限页设备文件列表与共享投影

2026-11-20按用户授权由permissions_ui子代理实施，主代理独立核对调用链、差异及合成截图。基线a1037f06829eccf975f5c473546ce22e00f1d2d4，保留原五项用户dirty。左栏每项直接对应一份JSONL，显示demo-host-a-01.jsonl等可读文件标签；没有新增设备嵌套层。磁盘仍为device-<hex>.jsonl，不宣称已改成可读物理文件名。内部definition不再列为业务文件；空设备保留四列，右侧共享表格/详情，未新建页面模板。

L4_2_3-PermissionProjection按原grant链加载结果投影执行身份、凭证名称及生命周期状态，原始all_rows保留。“显示历史”关闭仅显示有效时间内且未撤销的签发条目；打开显示全部事件，含过期、未生效、撤销及原签发。按现有读取模块每秒刷新，编辑期间暂停，不增加缓存失效框架。PermissionDialog复用同一生命周期状态函数。完整请求授权仍由原流程按authority、绑定、动作及约束校验，显示状态不是任意请求均获授权。Application目前无明确引用，显示未关联；不推断账号为执行应用。

新增/编辑从共享按钮进入原二级授权工具，携带文件分区及选中grant；人工签发拒绝设备不匹配，AI候选按分区筛选。续期、收窄和撤销保留原writer、事件链、CAS及审计；不提供普通记录编辑或通用Undo改写授权。凭证来源及本机生成草稿均未修改。当前每行是授权事件/签发条目，尚未按身份合并多个凭证；未将这一显示粒度宣称为用户已确认的最终聚合方案。

### 实际定向验证及偏差

命令、退出码及耗时存于build/jsonl-workspace/commands.jsonl，对应日志保留；子代理交接为build/jsonl-workspace/permissions-ui-handoff.md。只构建受影响Debug目标，没有Release、全量CTest、正式SkipLive或DPI矩阵。

| 命令 / 日志 | 结果 |
|---|---|
| cmake --build --preset debug --target CredLedger cred_workspace_contract_tests cred_ui_tests --parallel / permissions-ui-label-build | exit0，8,259ms |
| build/vs/bin/Debug/cred_workspace_contract_tests.exe --permissions-ui / permissions-ui-layout-check | exit0，16项，1,750ms |
| 同受影响目标构建 / permissions-ui-final-build | exit1，867ms；自适应按钮修正遗漏UiControls声明 |
| 同受影响目标构建 / permissions-ui-final-build-fixed | exit0，6,528ms；补齐include |
| 同权限UI命令 / permissions-ui-final-check | exit0，16项，1,721ms；含本轮显示修正 |
| ctest --preset debug -L ui-smoke --output-on-failure / permissions-ui-smoke | exit0，1/1，1,237ms；一次同屏双语 |
| build/vs/bin/Debug/cred_workspace_contract_tests.exe --pipelines / permissions-ui-workspace-check | exit0，5,688ms；现有工作区导航与编辑流程 |
| 同受影响目标构建 / permissions-ui-reviewed-build | exit0，9,399ms；最后计数上下文保护及重复include清理 |
| build/vs/bin/Debug/cred_workspace_contract_tests.exe --permissions-ui / permissions-ui-actions-check | exit0，21项，1,945ms；补核对二级工具选中grant、时间边界及无效链 |
| node scripts/checks/application-boundaries.mjs / permissions-boundaries | exit0，0 errors |

早期失败保留：permissions-ui-check及fixture-check的合成事件缺reason，诊断由原解析器明确报错；补齐后fixed-check因新增产品字段定义漏required/sensitive布尔值而未建成主窗。已修复测试事件和产品资源元数据，不放宽解析器或恢复旧实现。源码构建始终与当前变更对应，不拿历史PASS替代。初始图中双语显示历史按钮裁切，主代理要求测量实际字重并修正，随后补构建及同尺寸捕获。最后计数保护/重复include清理后重建并跑21项；本轮工作区179项和单次双语smoke在该清理前通过，不重复运行。

截图build/jsonl-workspace/permissions-ui/permissions-effective.bmp及permissions-all.bmp来自隔离虚构数据的真实Win32页面捕获，不是用户桌面操作验收。最终effective图转为同目录PNG后由主代理复核，显示历史双语已完整可见；窄窗表格保留水平滚动，详情在下方。示例来源当前授权为空，本机正常页面仍为空表，不为截图伪造真实授权。原示例13份SHA256不变、vendor2,345份逐字节不变、根15项；本地.gitconfig仅计名称，未读取/执行/暂存。普通沙箱写证据日志EPERM后由限定执行环境完成，未修改文件权限。

最终统计node scripts/dev/source-metrics.mjs --features --all-owned：193份产品源码23,731物理行、22,274非空，较§26增加158行；JSONL701行单列排除。新增为共享投影、操作接入及刷新，未达到少于10,000目标，不将呈现优化冒称代码精简完成。下一页代理设计已确认按设备组织，实际投影、字段和运行操作未在此批实现。文档生成、结构检查、最终保全及限定Gitea备份结果随后补记。

文档验证：permissions-guide、permissions-guide-check及permissions-structure均exit0，结构0 errors / 59 historical/external notes。回执补充最终子代理21项及失败归因后，再生成guide并只读检查漂移；执行记录为permissions-guide-final及permissions-guide-final-check。permissions-review已逐项核对23条限定路径，原四份用户文稿、13份源示例及vendor全部保全；原五项dirty、build证据和生成配置均排除备份。限定Gitea备份沿用用户原授权，仅提交/推送明确审阅的本轮源代码、资源、测试及文档，不force/merge/部署。实际提交和远端hash确认后补记。

备份实绩：permissions-stage exit0，仅23项；permissions-commit exit0生成c9fd6a56f4824b4e69824ea1232f26528881ffa4；permissions-push exit0推至原fix/round29-gateway-security-20261115分支。permissions-local-verify与permissions-remote-verify均exit0且hash完全相同。该结果是开发备份，不代表实机/live验收。随后仅将本段备份实绩及重新生成的guide作为文档补充备份；最终HEAD由交回答复给出，原五项dirty保留。

## 29. 权限页稳定刷新与凭证代理统一页面

日期：2026-11-20。用户要求修正权限右侧闪烁、先完成代理初版，记录行列字段待初版完成后再优化。起点89e71d4ec8007cb669947c05c1195953fa9d3ef3；未新增子代理。原五项用户dirty（含本地.gitconfig）保留；本轮只实现呈现、共享读取投影及原运行时操作接入，不改变授权/修订/CAS/审计/Node协议。状态为CODE/SYNTHETIC，交回设计复核。

### 改动及复用

- 闪烁路径：每秒重新读取权限时，无条件禁用搜索/编辑并重建右侧表格和详情。现在使用共享same_folder_snapshot比较完整契约、字段顺序、当前/历史行、警告和错误；安静轮询不禁用控件、不改读取中状态，结果相同即返回。结果变化才更新，读取完成时保存最新选中项，保留用户期间的切换。仍每秒读取以反映授权到期和外部修改，没有引入缓存失效体系。
- 新增L4_3_4-ProxyProjection.cpp/.h，将实际配置投影为设备分组；复用来源devices.jsonl保留空设备，routes[].node/subject_id/credential_id提供明确引用。权限与代理的名称查找合并为L2_1-SnapshotQuery的folder_reference_label，删除权限内重复查找函数。
- 代理与权限共用FolderView、搜索、表格、详情、更多菜单及二级编辑。五列表头来自credential_proxy.jsonl的workspace字段，UI文案复用JSONL资源。支持同设备多个代理、空设备、未查询运行状态；不因浏览发出状态查询或启动命令。
- ProxyRuntime新增无副作用Find查询；主表启停调用主窗已有唯一运行时。启动复核原配置id/rev及既有校验，停止使用持有的本机实例身份；保存运行中配置标记需重启。没有新增远端代理控制或第二后端。
- 分组行保留原物理文件身份。共享ResolveCurrentRecord读取原文件并复核修订用于历史、删除恢复和原文；编辑走原配置/共享窗口，展示字段不写入JSONL。删除恢复后保留复合选中键；读取失败不取部分结果写入。

明确边界：代理左侧设备ID.jsonl是分组视图，物理文件仍为proxy*.jsonl一实例一文件，不是已完成按设备存储迁移。相同代理可由多个设备分组引用，启动/停止控制同一实例；状态只表示本机运行时，不是远端设备探测。新增沿用配置保存文件选择器，应选择当前工作区内受支持文件名，仓外保存不会自动导入当前列表。业务字段、行列粒度及权限应用关系继续留待共同审阅，不将推测关系写进数据。凭证夹本批不调整。

### 实际聚焦验证

原始命令/exit/耗时见build/jsonl-workspace/commands.jsonl及同名前缀日志。没有Release、全量CTest、正式SkipLive或尺寸/DPI矩阵。

| 日志名 | 实际命令 | 结果 |
|---|---|---|
| agent-ui-build | cmake --build --preset debug --target CredLedger cred_workspace_contract_tests cred_ui_tests --parallel | exit0，14,521ms |
| agent-ui-focused-build | 同受影响目标 | exit1，4,169ms；新增定向用例遗漏kFolderReloadMessage声明include |
| agent-ui-build-fixed | 同受影响目标 | exit0，5,755ms；补齐L2_3-FolderDialogs.h |
| agent-ui-permissions | build/vs/bin/Debug/cred_workspace_contract_tests.exe --permissions-ui | exit0，27项，2,140ms；包括三轮无变化刷新后搜索仍启用且保留焦点、详情控件和滚动位置 |
| agent-ui-proxy | build/vs/bin/Debug/cred_workspace_contract_tests.exe --proxy-ui | exit0，19项，1,798ms |
| agent-ui-reviewed-build | 同受影响目标 | exit0，7,088ms；原文件读取失败保护、删除恢复选中键及工作区用例适配 |
| agent-ui-workspace | build/vs/bin/Debug/cred_workspace_contract_tests.exe --pipelines | exit0，171项，5,588ms；四功能共享导航/编辑，允许空代理设备，代理CRUD改由专项目标覆盖 |
| agent-ui-smoke | ctest --preset debug -L ui-smoke --output-on-failure | exit0，1/1，1,274ms；只运行一次同屏双语 |
| agent-ui-proxy-reviewed | build/vs/bin/Debug/cred_workspace_contract_tests.exe --proxy-ui | exit0，19项，1,713ms；最终分组删除/恢复及邻接文件不变 |
| agent-ui-boundaries | node scripts/checks/application-boundaries.mjs | exit0，0 errors |
| agent-ui-metrics | node scripts/dev/source-metrics.mjs --features --all-owned | exit0；195份产品源码23,941物理行、22,479非空，JSONL714行单列排除 |

代理用例使用临时凭证示例副本及原生产初始化器，检查两代理/设备、空设备五列、引用、routes掩码、初始未查询、模拟启停、取消原编辑不变、外部修订安静刷新、原文件删除恢复及邻接实例字节不变。运行操作使用现有test_adapter，未执行真实Node/provider/计划任务。实际Win32截图build/jsonl-workspace/agent-ui/proxy-device.bmp转换为同目录PNG并复核；窄窗表格水平滚动，详情在下方。该截图不代表用户桌面验收。

agent-ui-reviewed-build首次普通沙箱调用因证据日志EPERM而退出1，限定执行环境下完成上述构建及日志；未改ACL，也未将环境写入失败伪称产品编译失败。真实编译遗漏及修复日志均保留，不引用历史PASS。最后代理复测仅针对新改动，不重复已通过的权限/双语检查。

规模较§28增加210源码物理行，来自稳定刷新、代理分组与操作接入；权限引用查找已合并，但没有以本批呈现交付冒称代码缩减。少于10,000行及声明式UI库迁移仍未完成。源示例/vendor/用户文稿保全、结构/离线文档及已授权限定Gitea备份的最终结果随后补记。

文档/保全实绩：agent-ui-guide及agent-ui-guide-check均exit0；agent-ui-structure exit0，0 errors / 59 historical/external notes。agent-ui-review exit0，明确审阅29条路径、暂存0条；原用户文稿哈希不变，源示例13份及vendor2,345份逐字节不变，根15项。原五项dirty、build证据和三类生成配置排除备份；本地.gitconfig未读取/执行/暂存。以下按此前已授权范围仅备份这29项到原个人Gitea分支，不force/merge/部署；实际hash以随后补录及交回答复为准。

备份实绩：agent-ui-guide-final与agent-ui-guide-final-check均exit0；agent-ui-stage exit0，仅29项；agent-ui-commit exit0，提交dd479193b11d450245f471e39e784961a9b22e30；agent-ui-push exit0，正常推至原fix/round29-gateway-security-20261115分支。agent-ui-local-verify和agent-ui-remote-verify均exit0，hash完全一致。此后仅将本段实绩和重新生成的离线guide作为文档补充备份；最终补充HEAD见交回答复。开发备份成功独立于桌面/live验收，原五项dirty继续保留。

## 30. Git 助手设备视图与统一配置操作

日期：2026-11-20。起点3cba98714a6ad78c7d3dbbbce7f253a15d011ab1。用户确认左侧设备JSONL，右侧同表用户全局/单仓库配置，允许GitHub/Gitea空草稿；本轮明确要求子代理实现并继续讨论凭证页。git_device_ui实施源代码，主代理复核差异、实际截图、聚焦检查和本回执。交付CODE/SYNTHETIC，供设计复核，没有真实Git安装、用户home修改、provider请求或部署。

### 实现与实际边界

新增L4_4_3-GitProjection.cpp/.h，按记录device_id投影；共用FolderView五列（服务名称、作用范围、仓库路径、服务URL、绑定凭证）、搜索、详情、二级记录窗口。全部/用户全局/单仓库下拉筛选及显示历史已接通，未勾选只显示当前有效条目，勾选显示全部物理修订/墓碑。历史行只读，不编辑或应用；历史/原文通过共享解析器定位原物理修订，写入只匹配当前修订。内部筛选/校验标记隐藏，展示字段不落盘。每秒仍复用原读取/快照比较，无变化保留控件。

新device_id为显式设备归属，左侧设备ID.jsonl是视图标签；物理新文件为helpers-device-ID.jsonl，每文件可有多个全局和单仓库条目。已有helpers*.jsonl不覆盖，无device_id者留在unscoped.jsonl，不猜测设备或批量补写。新增优先复用设备已有文件，空分组才创建新的受支持名称。当前仍允许已有多文件映射到同一设备视图，未冒称完成物理文件归一化。

初始化器复用打包git_templates.jsonl，为缺失设备文件创建GitHub/Gitea用户全局空草稿；GitHub URL为https://github.com，Gitea URL及两者key留空。名单属于JSONL数据，UI无固定服务行。只创建缺失文件，不重填用户删除的行；源示例、已有本机生成文件和原按凭证生成的无归属草稿不改。缺少必要值允许保存编辑，但不能执行；validate_git_helper_draft复用类型/身份校验，原validate_git_helper_config继续检查完整执行条件。没有旧JSON回退、迁移双写或第二套scope字段存储。

预览/应用/移除主表按钮将选中原file/id转交原ShowGitHelperDialog动作，不复制执行或确认流程。保留原Git修订复核、URL匹配、冲突确认和应用/移除语义。显式device_id不匹配本机时拒绝本地操作，不具有远端执行能力；无归属记录沿用原本地操作含义。全局仅为当前用户Git配置作用域，仍按服务URL匹配，不是全设备/全用户或任意网站凭证。GitHub/Gitea空草稿的主表执行按钮禁用，工具也保留原校验。

共享EditCommands提取Remember，由业务写入器成功后记录元数据修订引用，未新增撤销引擎或旧JSON缓存。撤销仅name/note/tags/category，保留最新凭证引用、URL、仓库、作用范围等业务值，不回滚已安装Git设置。Git保存经原锁/CAS追加修订；删除恢复和历史均回原文件。

主代理实图复核发现长撤销文案挤掉搜索、默认操作按钮高度遮住表头；子代理缩短按钮为撤销/Undo并明确分配操作行高度，重新捕获。最终build/jsonl-workspace/git-ui/git-device.png为1200×1000窗口的实际Win32合成页面捕获，显示GitHub/Gitea全局草稿和单仓库条目、设备导航与右详情。窄表保留水平滚动，不等于实机桌面或DPI矩阵验收。最后只将异常scope文案移入ui_text.jsonl，原截图正常条目不受影响。

### 实际命令与结果

原始日志、准确exit/耗时见build/jsonl-workspace/commands.jsonl及git-ui前缀日志，子代理交接为git-ui-handoff.md。没有Release、全量CTest、正式SkipLive、跨语言或尺寸/DPI矩阵。

| 日志 | 实际命令 | 结果 |
|---|---|---|
| git-ui-build | cmake --build --preset debug --target CredLedger cred_workspace_contract_tests cred_ui_tests --parallel | exit0，13,081ms |
| git-ui-focused | build/vs/bin/Debug/cred_workspace_contract_tests.exe --git-ui | exit0，294,514ms；曾阻塞于合成编辑器，人工取消后结束，不能记为自主通过 |
| git-ui-reviewed-build | cmake --build --preset debug --target CredLedger cred_workspace_contract_tests --parallel | exit0，5,976ms |
| git-ui-reviewed | build/vs/bin/Debug/cred_workspace_contract_tests.exe --git-ui | exit0，16项，2,226ms；改用已有DiscardEditor处理合成取消确认，无人工协助 |
| git-ui-workspace | build/vs/bin/Debug/cred_workspace_contract_tests.exe --pipelines | exit0，162项，4,393ms；共享四功能导航/编辑及Git原工具入口 |
| git-ui-layout-build | cmake --build --preset debug --target CredLedger cred_workspace_contract_tests --parallel | exit0，4,227ms；修正搜索/操作行重叠 |
| git-ui-capture-build / git-ui-layout-capture | 构建cred_workspace_contract_tests / 同--git-ui | exit0，4,017ms / exit0，16项，2,115ms；首次截图窗口过矮，未作为最终全页审阅图 |
| git-ui-final-capture-build / git-ui-final-capture | 同截图目标构建 / 同--git-ui | exit0，3,710ms / exit0，16项，2,343ms；显式完整窗口捕获，不扩展测试矩阵 |
| git-ui-parent-build | cmake --build --preset debug --target CredLedger cred_workspace_contract_tests cred_ui_tests cred_edit_commands_tests --parallel | exit0，7,640ms；末次异常文案资源化及共享撤销目标 |
| git-ui-undo | build/vs/bin/Debug/cred_edit_commands_tests.exe | exit0，663ms；原元数据修订、冲突、策略及秘密保留检查 |
| git-ui-smoke | ctest --preset debug -L ui-smoke --output-on-failure | exit0，1/1，1,326ms；本轮仅一次同屏双语 |
| git-ui-boundaries | node scripts/checks/application-boundaries.mjs | exit0，0 errors |
| git-ui-metrics | node scripts/dev/source-metrics.mjs --features --all-owned | exit0，197份源码24,092物理行、22,630非空；JSONL726行排除 |

首轮合成编辑器PID38000阻塞时，只读窗口核对并仅取消该测试模态及其未保存提示，没有操作用户程序；用已有自动丢弃回调修正测试后再次通过。构建普通沙箱写入权限错误由限定执行环境解决，未改ACL。界面重叠及过矮截图失败保留，按具体新问题重建/捕获，没有反复跑全量。末次异常文案变更后仅跑共享撤销/单次双语和静态边界，不重复已通过的Git正常流程。

定向Git用例覆盖原生成器缺失文件初始化、GitHub/Gitea空草稿禁止执行、同设备全局+仓库、生成不覆盖、五列表格、范围筛选、取消原文件编辑不变、外部修订刷新、当前/全部历史及旧行不可编辑/应用。未执行真实Git预览/应用/移除或远端控制；核心执行函数保持原实现，元数据撤销为原专项覆盖，不能据此声称所有新UI按钮均已端到端验收。

较§29源码净增151物理行；统计包含自有UI、主机、适配器和资源代码，排除vendor、JSONL、测试、脚本、构建。没有达到少于10,000目标，不将UI统一冒称总规模优化完成。用户同时讨论凭证左栏编号，已确认普通凭证/服务密钥分文件；完整草案记入计划§21，尚未迁移或改名源数据，也不冒称字段设计已最终确认。

下一步补记文档/结构/源示例/vendor/用户文稿保全及已授权限定Gitea备份实绩；原五项dirty、生成配置和build证据排除备份，不force/merge/部署。

文档/保全实绩：git-ui-guide、git-ui-guide-check、git-ui-structure均exit0，结构0 errors / 59 historical/external notes；git-ui-review exit0，审阅32条限定路径、暂存0条，原四份用户文稿、13份源示例和vendor2,345份哈希全部不变，根15项。本地.gitconfig未读取/执行/暂存，build证据和三个生成工作区均排除。按此前已授权范围继续仅备份这批审阅源代码/资源/测试/文档至原个人Gitea分支，实际提交与远端hash核对后补录。

备份实绩：git-ui-guide-final与git-ui-guide-final-check exit0；git-ui-stage exit0，仅32项；git-ui-commit exit0生成0a706d3b63f181d850c2bb7e4fcac7fdb55ef84b；git-ui-push exit0，正常推至原fix/round29-gateway-security-20261115。git-ui-local-verify和git-ui-remote-verify均exit0，hash完全一致。随后仅将本段实绩作为回执文档补充备份，最终HEAD见交回答复。原五项dirty保留，备份成功不代表桌面/live验收。

## 31. 凭证编号分类与 folder-contract 统一声明

日期：2026-11-21。用户确认五个宽账号分类并要求实施左侧JSONL列表；执行中进一步确认元数据名称folder-contract.jsonl。沿用OPT-04§6限定个人Gitea备份授权；不合并、不部署、不改真实凭证或Git安装设置。

### 实际交付

- 源示例已实改为14份L0–L4编号集合，五个账号文件共享identity:app，细用途放category；17个账号包含购物等教学样例。密码、API Key/Token/PAT、SSH分为三个credential集合。账号主密码移到单一凭证行并以credential_id引用，现有外部UID/其他字段不改语义；没有增加应用实体或多凭证字段猜测。设备ID为Host-1、Laptop-1、CloudServer-1、GameConsole-1、EdgeDevice-1，同步AI设备名单、分机模型、placement与binding引用。实际清单及复制说明见[示例README](../../examples/creds-demo/README.md)。
- 统一声明文件和行kind从ui-contract(.jsonl)改为folder-contract(.jsonl)，v仍为1。加载器、资源打包、CLI/Node、测试夹具和当前手册同步；没有旧名称回退、双写或历史兼容层。历史回执/设计字面路径保留，由本节解释。仓外文件需离线副本更名、更新kind及实际file后再使用当前二进制；旧二进制不能用于本版契约。
- file声明真实集合名，identity声明实体类型；读者跨同类集合聚合、关联按稳定ID唯一定位，写者使用物理契约和row.file，在原锁/CAS/备份/审计流程内更新。读聚合只读、不能写入；跨集合重复ID含墓碑拒绝，不混合不同文件的修订链。Git/Proxy的通用id仍保持各物理配置文件作用域。
- 原有一级列表/只读详情/二级编辑和可选凭证目录保留；侧栏按真实编号文件名排序。共享导航按可用字符宽度换行，修复长英文名直接裁切；示例键顺序让业务字段先于修订元数据，未增加专有页面。截图：build/jsonl-workspace/credentials-ui-final/credentials-numbered.png。
- 删除了重复维护demo内容的431行生成器，保留20行复制工具，以示例JSONL为单一数据源。默认输出build/demo-creds，仅接受新目录/空目录，拒绝覆盖源目录或已有数据。
- 只删除来源示例中原本为空的grants.jsonl；授权属于独立功能，不伪造示例授权。既有examples三工作区业务配置不覆盖；只把三份元数据更名并更新kind。清理6份Debug/Release打包目录中内容与当前模板相等的旧元数据副本；没有删除未知配置、历史构建证据或用户文件。旧生成设备草稿按原策略保留，不自动改写归属；新目录使用五个新设备。

### 聚焦验证及失败保留

命令日志：build/jsonl-workspace/commands.jsonl及sidebar-*.log。子代理Node日志前缀account-files-node-。没有运行全量Release、全量CTest、DPI矩阵或真实provider请求。

| 命令 / 证据名 | 实际结果 |
|---|---|
| cmake --build --preset debug --parallel --target CredLedger cred cred_workspace_contract_tests cred_folder_validation_tests cred_placements_tests cred_http_access_policy_tests cred_entity_write_tests cred_placement_write_tests cred_ai_bindings_tests（sidebar-build） | exit0 |
| cred folder-check --folder examples/creds-demo --strict --json（sidebar-folder-check） | exit0，0错误/0警告 |
| ctest --preset debug -R 受影响六项领域检查（sidebar-domain） | exit8；5/6通过，HTTP策略8个失败；内存夹具缺placement identity，不是产品默认文件名回退 |
| 定向补建cred_ui_tests、workspace、HTTP/实体/认证/Broker目标（sidebar-ui-build、sidebar-final-build） | exit0；修复上述夹具并补充拆分集合回归 |
| ctest --preset debug -R '^(cred_http_access_policy_tests|cred_entity_write_tests|cred_auth_cli_tests|cred_broker_tests|cred_broker_http_tests)$' --output-on-failure（sidebar-regression） | exit0，5/5；覆盖类型路由、自定义秘密映射、物理文件备份/更新、重复ID含墓碑拒绝、认证和合成HTTP |
| cred_workspace_contract_tests --workspace-seed（sidebar-numbered-final） | exit0，45项；14份真实编号文件逐一导航/有记录，账号大类恰好5个 |
| cred_workspace_contract_tests --permissions-ui / --proxy-ui / --git-ui | 各exit0，27/19/16项 |
| ctest --preset debug -L ui-smoke --output-on-failure（sidebar-smoke） | exit0，1/1，1.24s；仅一次同屏双语，无尺寸/DPI矩阵 |
| node tests/integration/gateway_pipeline_tests.mjs | 子代理exit0；编号/改名契约、通配、缓存刷新、重复ID和失效契约 |
| node tests/integration/opencode_gateway_tests.mjs build/vs/bin/Debug/cred.exe（sidebar-gateway） | exit0，回环身份/设备、修订、placement、授权过期及脱敏专项 |
| node scripts/checks/structure-check.mjs（sidebar-structure） | 首次exit1：本节尚未写入的锚点及一处示例旧路径；已补回执、修正当前链接，最终结果见下方补记 |
| node scripts/dev/generate-guide.mjs / --check | 当前说明生成exit0、首次漂移检查exit0；最终状态/回执写入后重新生成并检查，见补记 |

工具边界失败单列：默认沙箱下Node写入/派生进程EPERM，使用相同限定操作的require_escalated后完成；一次apply_patch试图同目标delete+add被工具拒绝，一次删除生成器被文件权限拒绝，都未改源文件。失败日志保留；没有加入新审批或产品兼容逻辑。

### 行数、边界与保全

完整产品口径仍包括UI、适配器、入口等全部自有源码：197份，24,262物理行、22,794非空行；打包JSONL726行排除，示例JSONL、第三方、测试、工具/构建也不计。相对上一批24,092行，本批净增170行，来自解除文件名耦合和共享导航；不把工具删除或JSONL重排宣传成产品代码缩减。少于10,000行尚未达到。

原四份用户文档与本地.gitconfig保留，vendor不改；根目录仍需复核少于16项。新字段/多凭证形式和实机审美复核仍开放；本批没有完成真实桌面、远程设备或live服务验收。最终限定备份和保全结果见补记。

### 最终补记

数据保全复核发现初次用途筛选漏入原Discord账号（sidebar-data-integrity exit1）；已恢复到通信类并关联独立密码，最终逐字段比对原34条记录通过（sidebar-data-integrity-final exit0）。受控变化只包含五设备ID/名称、游戏账号统一app实体、SSH类型拼写统一ssh_key和主密码引用归一。现为17个账号、75条记录；合并游戏账号契约时补回product_key等原秘密掩码，隐藏账号主secret字段避免重复录入。

最终记录数盘点没有新增授权。示例键顺序调整仅影响显示顺序；五类页面现有字段仍待后续设计。tests/fixtures/fleet-public的清单同步契约名称及内容摘要，不改其业务数据。

最终产品源码：24,262物理行、22,794非空，197份；JSONL726行另列，较24,092物理行净增170。以下最终命令/保全/备份结果以实际执行补齐。

最终验证：sidebar-final-check exit0，严格检查0错误/0警告；sidebar-validate-final exit0；sidebar-seed-complete exit0，45项；sidebar-fleet exit0，310项检查、0失败。sidebar-structure-final exit0，0错误、59条历史/外部引用说明；离线指南重新生成及sidebar-drift-backup（--check）均exit0。

保全审阅：sidebar-preservation及sidebar-stage均exit0；原四份用户文稿与vendor 2,345份文件哈希不变，根15项，本地.gitconfig未读取/执行/暂存。114条明确路径纳入暂存审阅，生成业务配置、build和原有用户改动排除。

交付复核修正本节末段一处编码损坏；sidebar-guide-reviewed与sidebar-drift-reviewed均exit0。暂存复核工具首次误解析Git的双路径rename状态，随后重复添加已暂存删除路径失败；仅修正build内证据工具使用--no-renames并跳过索引已移除路径，sidebar-stage-reviewed-complete exit0。失败日志完整保留，未修改产品或扩大备份范围。

首次sidebar-commit exit1，被原仓库generic-secret钩子拦截三处合成测试字符串。核对均为新增回归中的虚构值，统一改为DEMO1/DEMO2，未绕过或修改扫描钩子。仅补建cred_entity_write_tests（sidebar-hook-fixture-build exit0），该实体回归及gateway_pipeline_tests分别exit0；sidebar-stage-hook-fixed exit0，仍为114条明确路径。测试夹具变更不影响上述产品行数。

授权备份实绩：sidebar-commit-complete exit0，生成实现提交59710ce75e0a801fccbfbf45d0071db72fa51ea4；sidebar-push exit0，正常推送至原个人Gitea的fix/round29-gateway-security-20261115。sidebar-local-verify与sidebar-remote-verify均exit0，hash完全一致。随后仅备份本段回执补记及重生成离线指南；最终文档提交见交回答复。没有force、merge、部署或真实服务操作；备份成功与桌面/live验收分开记录。

## 32. 侧栏稳定切换与 L0 两集合收敛

日期：2026-11-21。用户反馈点击JSONL时侧栏滚动向上跳动并闪烁，要求L0只保留凭证/服务密钥两个文件；追加确认账号密码只存账号记录，L0只存独立或共享凭证。按本轮明确范围实施，不自动修改仓外目录、生成工作区或真实凭证。

### 实际改动

- L5-AppWindow的RefreshNavigation原先每次选择都LB_RESETCONTENT并逐项重新添加，重置顶部位置；OpenCollection还重复执行Navigate，触发布局/裁剪、页面重画和焦点转移。现在先比较实际清单/标签，变化才重建，批量变动期间暂停可见列表重画，同一清单恢复顶部索引；只选中另一文件时保留现有列表。同页集合切换直接选择内容，不重走页面激活；相同选中项直接返回。其他功能也复用此侧栏实现。
- L0_1-Passwords.jsonl和L0_3-SSHKeys.jsonl收敛为L0_1-Credentials.jsonl；L0_2-ServiceKeys.jsonl保持。独立/共享密码与SSH共用普通凭证集合，kind表达类型；新增一条虚构共享密码教学记录。17个账号专用密码回到账号secret，移除对应17条专用密码记录及credential_id引用；账号契约取消隐藏secret、保留秘密掩码，新增默认值直接填写账号密码。可选共享凭证引用语义保留，不为每个账号强制拆一条密码。
- 当前真实示例13份集合、59条记录；58条原保留记录逐字段一致，唯一允许的变动是账号密码归位，另有1条共享密码教学记录。SSH ID/密钥路径、服务密钥、设备、身份、placement及binding保持。所有行均为虚构资料；没有修改生成业务配置或仓外文件。更新示例说明、当前UI说明、STATUS和计划§23；历史§31保留原交付事实，由本节说明后续简化。

### 聚焦验证

原始命令、耗时和exit在build/jsonl-workspace/commands.jsonl与sidebar-simple-*.log。没有Release、全量CTest、provider请求、语言/DPI矩阵；不重复未变化的HTTP/授权专项。

| 证据名 / 命令 | 实际结果 |
|---|---|
| sidebar-simple-build：cmake --build --preset debug --parallel --target CredLedger cred cred_workspace_contract_tests cred_ui_tests | exit0 |
| sidebar-simple-seed：cred_workspace_contract_tests --workspace-seed | exit0，70项；随后为同页概览切换及Back补正而重新构建/定向验证 |
| sidebar-simple-check：cred folder-check --folder examples/creds-demo --strict --json | exit0，0错误/0警告 |
| sidebar-simple-final-build：cmake --build --preset debug --parallel --target CredLedger cred_workspace_contract_tests cred_ui_tests | exit0 |
| sidebar-simple-final-seed：cred_workspace_contract_tests --workspace-seed | exit0，71项；滚动后连续点击不同可见JSONL、Back返回原文件均保持顶部位置，13份集合导航、17份密码归位与既有三功能初始化关系通过 |
| sidebar-simple-smoke：ctest --preset debug -L ui-smoke --output-on-failure | exit0，1/1，1.28s；本轮仅一次同屏双语 |
| sidebar-simple-integrity：node build/jsonl-workspace/sidebar-simple-review.cjs | exit0；对HEAD逐字段比对58条保留记录、17条密码合并、13份集合、59条记录，源码计数同步 |

完整产品源码197份、24,289物理行、22,821非空，较上一批净增27行；JSONL、第三方、测试、工具和构建不计。导航稳定性修复不是代码缩减，少于10,000行仍未达到。真实桌面连续点击的主观闪烁体验留待用户复核；合成回归证明侧栏滚动位置和选中对象保持，不把合成结果记为实机/live验收。

文档与保全实绩：sidebar-simple-guide及sidebar-simple-guide-check均exit0；sidebar-simple-structure exit0，0错误、59条历史/外部说明。sidebar-simple-preservation exit0，19条本轮范围路径，暂存0条；原四份用户文稿、vendor 2,345份文件及demo密钥哈希不变，根15项，本地.gitconfig未读取/执行/暂存。沿用OPT-04§6限定个人Gitea备份授权，只备份本轮审阅改动；真实配置、生成工作区、build和原用户改动排除，不force/merge/部署。

最终备份：sidebar-simple-freeze、sidebar-simple-stage均exit0，仅19条明确路径；sidebar-simple-guide-final与sidebar-simple-drift-final均exit0。sidebar-simple-commit exit0，原秘密扫描钩子正常通过，实施提交dbd60f2c794f6a468b75df4dd1e38f4ca0634a32；sidebar-simple-push及sidebar-simple-remote均exit0，原fix/round29-gateway-security-20261115远端hash与本地完全一致。提交后工作区只剩原有三份已修改用户文档和两份未跟踪本地材料。随后只将本段实际结果补充备份，最终文档提交见交回答复；备份成功不代表实机/live验收。

## 33. 账号字段分组、重复联系方式与关联跳转

日期：2026-11-21。用户授权子代理实现已讨论的账号右侧UI，主代理继续共同设计其他字段。保留现有视觉、主表/只读详情/二级窗口；可重复字段与显示名称从-1开始，联系信息必须同时支持邮箱和手机号。子任务基线HEAD为41288dcd77fa8ba2599d12f04ff2c4c89dee3453；实现未提交/推送，备份由主代理另行审阅。

### 实际改动

- folder-contract.jsonl增加ui.columns、groups、unlisted_group、repeatable、references声明。主表按名称、登录账号-1、服务、所属身份、状态排列；详情与共享编辑器按基本/登录/联系/关联/补充/机器分组，机器默认折叠。未匹配字段归属由unlisted_group声明，不在代码写死业务分组名；隐藏、只读及秘密规则仍优先生效。契约变化参与快照对比。
- username-N/secret-N按同编号相邻显示并成组增删，email-N和phone-N独立增删，不设固定数量。复用原共享编辑器的JSON类型、掩码保留、提交/冲突反馈；增删仅影响草稿，保存后才走既有追加修订写入。编号标签替换双语中全部星号，secret-*等模式对新增编号继续掩码。既有非布局编辑器保留原控件契约。
- 引用解析共用WorkspaceFields：按声明identity和稳定ID唯一查找当前目录的真实集合，不写死文件名。表格/详情显示名称，详情查看沿用OpenCollection、记录选择及Back历史；缺失/删除/歧义目标不执行跳转。只有契约已声明的单ID引用；不自造previous_ids/next_ids、设备承载服务关系或业务行为。功能说明/备注仍属记录字段，没有新增集合说明横栏。
- 五类示例账号迁移username/secret/email/phone至-1字段，账号、服务、人员/AI身份显示名称加实例编号；稳定ID、关系、秘密值、其他自定义字段均保持。13集合/59条记录未增删；两个L0集合未改字段。仅仓内虚构资料，未修改仓外凭证或生成业务配置。完整局部契约例子见examples/creds-demo/README.md，当前用户手册和计划§24同步。

### 实际验证

原命令/耗时/退出码保存在build/jsonl-workspace/commands.jsonl及account-ui-*.log。按实际影响只做Debug目标与针对性检查，未跑Release、全量CTest、SkipLive、语言/DPI矩阵或provider请求；本轮只有一次最终双语smoke。

| 证据名 / 命令 | 实际结果 |
|---|---|
| account-ui-build：cmake --build --preset debug --parallel --target CredLedger cred cred_workspace_contract_tests cred_ui_tests | exit0；首次受影响构建 |
| account-ui-focused-build / account-ui-focused-build-fixed | exit1，新增测试缺少Pump前置声明；仅补声明后exit0，失败日志保留 |
| account-ui-focused：cred_workspace_contract_tests --account-fields | exit0，22项；当时未含关联导航 |
| account-ui-final-build / account-ui-navigation | exit0；25项，补真实关联跳转和Back验证；构建曾有测试有符号比较警告，后续显式size_t修正 |
| account-ui-complete-build / account-ui-hidden-policy-build | exit0；因具体视觉发现补按钮高度、全部编号标签、元组顺序、键盘访问以及隐藏列优先规则后，最终受影响目标编译通过 |
| account-ui-final-focused：cred_workspace_contract_tests --account-fields | exit0，27项；独立添加邮箱/手机号、第三项增删、默认折叠/展开只读机器ID、保存追加rev2且保留原秘密与自定义JSON类型、引用查看/Back通过 |
| account-ui-seed：cred_workspace_contract_tests --workspace-seed | exit0，71项；既有生成、编号导航和三个功能关系 |
| account-ui-check-final：cred folder-check --folder examples/creds-demo --strict --json | exit0，0错误/0警告 |
| account-ui-integrity：node build/jsonl-workspace/account-ui-review.cjs | exit0；对基线逐字段核对13份集合59条记录，只允许已确认的编号字段和显示名变化，原秘密值/稳定ID/引用保持 |
| account-ui-smoke：ctest --preset debug -L ui-smoke --output-on-failure | exit0，1/1，1.20s；一次同屏双语 |

实际Win32界面截图为build/jsonl-workspace/account-ui/account-fields-main.bmp、account-fields-editor.bmp、account-fields-contacts.bmp。已查看全主界面与编辑/联系方式，截图使用合成副本；初始主窗口恢复尺寸造成截图过小，最终在保存刷新后设置同一个预览尺寸重捕获。旧PNG转换覆盖失败（GDI+一般错误）未影响BMP证据，未据此宣称产品故障或重复宽矩阵。

完整工作区产品源码197份24,550物理行、23,075非空；JSONL727行、第三方、测试、工具/构建排除。较上次完整统计24,289净增261行，其中包含会话原有源码改动，本批完成通用布局能力，并非代码缩减；少于10,000行目标仍未达。新增核心代码主要落在L2共享层，五类账号没有各自一套表单。

原有OPT-03计划/engineering索引/OPT-02回执/未跟踪设计经验文稿，以及FolderValidation.cpp、Grants.cpp、两份对应core测试的既有未提交改动保留；本子任务未修改后四项，不纳入后续备份范围。本地.gitconfig未读取、执行或暂存，build不备份。后续主代理负责审阅与授权范围的Gitea备份；备份成功不能替代真实桌面/live验收。离线指南、结构和保全实绩在本节末按实际命令补记。

文档实绩：account-ui-guide及account-ui-guide-check均exit0；account-ui-structure exit0，0错误/59条历史或外部引用说明；account-ui-protected exit0，原四份受保护用户文稿哈希保持，根15项，保留本地.gitconfig。交回主代理的明确路径/哈希清单为build/jsonl-workspace/account-ui-scope.json，不使用旧sidebar暂存工具；它明确排除前述四份源码/测试的会话原有改动，本子任务暂存0条。

最终审阅：account-ui-freeze exit0，33条本批明确路径、暂存0条、原4份受保护文稿及vendor 2,345份文件哈希保持、根15项。代码复核补正分组详情与原有控件上限的一致范围，避免超长记录对未创建控件越界；account-ui-detail-bound-build及account-ui-detail-bound-focused均exit0，后者27项。该保护在唯一一次smoke之后构建并定向验证，未重复smoke；原详情显示字段上限仍保留，编辑器重复项没有新增固定数量上限。未跑超长记录矩阵，未声称其已专项验收。

## 34. 服务真实关系、网络字段与共享操作

日期：2026-11-21。账号字段组件交付后，主代理授权子代理继续服务页，双方继续讨论设备页。本节接续§33未提交成果，基线HEAD仍为41288dcd77fa8ba2599d12f04ff2c4c89dee3453。保留原视觉、统一主表/只读详情/二级工具窗口，新增明确服务关系；设备身份其他字段及更远层关系不在本批实施。

### 最终行为与唯一数据来源

- 服务主表七列为名称、功能说明、前置依赖、内网IP、域名、后续关联、备注；列标签及fit_columns来自folder-contract.jsonl。详情分基本、前置依赖、网络、后续关联、补充、默认折叠机器字段。功能说明与备注是记录字段，没有集合横栏。七列在当前表格视口内分配宽度，长内容用原详情查看，不另建页面。
- deployment_device-N明确引用device，role为deployed_on；外部托管服务可没有自有部署设备。后续账号使用契约inverse声明读取app.service_id，既不把账号ID列表重复存入服务，也不根据域名/路径猜设备。示例真实引用为CloudServer-1→Gitea-1→Gitea-Account-1/2；仅增加2条虚构账号，其余原记录/秘密/稳定ID/引用完整保留。现13集合61条记录，没有自动签发、启停或Git应用。
- 服务网络项仅存自身network对象的internal_ip-N/ipv4-N/ipv6-N/domain-N，各自独立增删。契约expand_objects将其展开为JSON Pointer控件键，保存仍更新原对象，不生成重复顶层键。JSON类型与其他network字段完整保留；源网络域名数组在仓内示例转为编号项，网络概览同时读取编号域名。服务不继承部署设备地址，资料项修改不隐式改写已有network.endpoints执行URL/端口。运行端点与地址资料的关联仍可后续共同设计，不能据本批认定它们已自动同步。
- 引用读取、名称投影和目标选择复用同一共享函数。主详情查看跳转实际文件/记录并沿用Back；二级编辑查看在同一工具窗显示只读关联记录，返回保留原草稿。新输入的引用ID解析成功时查看按钮立即可用。缺失/删除/歧义目标不提供有效跳转。
- 共享编辑器由契约operations声明复制/显隐/查看/移除，removable_fields声明可移除的可选字段。实际值复制、秘密确认、审计与按序号剪贴板清理复用一份生产逻辑；新增/移除/修改只影响草稿，统一保存后调用原修订/CAS写入，取消保留原放弃确认。父对象隐藏/秘密/只读规则继承到展开子字段，不因展开而降低限制。主详情不再截断前64项，按实际字段创建与路由控件，销毁期间按现存控件长度处理通知。

### 聚焦验证与失败保留

原始命令/exit/耗时在build/jsonl-workspace/commands.jsonl及service-ui-*.log。只做受影响Debug目标、两个字段模式、既有初始化模式和一次同屏双语smoke；未跑Release、全量CTest、SkipLive、DPI/语言矩阵或provider请求。秘密验证使用本次临时副本及独立CRED_AUDIT_DIR，不读取真实秘密或写真实授权。剪贴板操作只用虚构值，并恢复按序号清理。

| 证据 / 命令 | 实际结果 |
|---|---|
| service-ui-build / service-ui-build-fixed | 均exit1；分别为新嵌套字段/只读查看的FolderRow与JSON传参不匹配，按最多两处编译定位修正；service-ui-build-objects-fixed exit0 |
| service-ui-focused | 超时后仅结束本次合成进程，exit4294967295；一次带步骤输出的诊断运行确认MSVC vector越界断言，根因是详情销毁时字段清单仍在、控件数组已清。service-ui-lifecycle-build exit0修正通知范围 |
| service-ui-lifecycle-focused | exit1，新增测试把只读查看器当旧固定控件编号；关联查看器统一使用同一操作/布局后修正，未降低只读 |
| service-ui-reference-focused | exit1，合成读剪贴板遇占用；测试改为最多5秒就绪读取，产品剪贴板错误行为不变 |
| service-ui-complete-focused | 合成取消停在原未保存草稿确认，结束本次进程exit4294967295；测试复用既有DiscardEditor确认助手，不移除产品确认 |
| service-ui-discard-focused / service-ui-final-focused | 分别exit0，57项/59项；后者增加七列表格视口验证 |
| service-ui-actions-final-build：cmake --build --preset debug --parallel --target CredLedger cred cred_workspace_contract_tests cred_ui_tests | exit0，最终共享字段行为目标构建 |
| service-ui-final-actions：cred_workspace_contract_tests --service-fields | exit0，65项；实际复制、只读查看返回草稿、主详情导航/Back、重复部署设备及新引用查看使能、四类网络独立增删、取消字节不变、保存rev2、类型/端点和单源保全 |
| service-ui-final-account：cred_workspace_contract_tests --account-fields | exit0，34项；原重复联系方式/秘密类型保全，新增实际显示/隐藏、确认复制、页面剪贴板跟踪和隔离审计 |
| service-ui-seed：cred_workspace_contract_tests --workspace-seed | exit0，73项；包含新增2条账号的生成/原导航 |
| service-ui-strict-final：cred folder-check --folder examples/creds-demo --strict --json | exit0，0错误/0警告 |
| service-ui-smoke：ctest --preset debug -L ui-smoke --output-on-failure | exit0，1/1，1.29s，本轮唯一一次 |
| service-ui-bilingual-button-build / service-ui-bilingual-button-focused | 截图发现详情View双语按钮高度不足，调整共享按钮高度和资源区间距后exit0；后者65项。此具体呈现修正在唯一smoke后定向构建/验证，未重复smoke |
| service-ui-integrity：node build/jsonl-workspace/service-ui-review.cjs | exit0；基线逐字段核对原59条记录的明确编号/服务展示变化及新增2条Gitea账号，13集合61行；原8条受保护路径、vendor 2,345份哈希保持，35条明确范围路径、暂存0条，根15项 |

最终真实Win32合成截图保存在build/jsonl-workspace/service-ui/service-main.bmp、service-main-saved.bmp、service-editor.bmp、service-editor-network.bmp；PNG审阅副本同目录。已查看七列主表、真实前后引用和网络编辑截图。合成截图不是用户真实桌面观感或live验收；长双语列名/内容在有限宽度内会省略，完整值在详情/编辑器查看。

### 规模、原改动与交回边界

完整产品源码197份24,682物理行、23,203非空；JSONL729行、第三方、测试、工具/构建排除。较§33净增132行；L2共享层6,111行，凭证分支4,251行（含共享详情），权限3,857行、代理5,404行、Git1,230行，入口/规则/偏好/装配仍计入完整总数。不能将重复逻辑提取或配置迁移说成已达到少于一万行；该目标仍未达。

原FolderValidation.cpp和对应core测试改动只影响非id主键集合的重复ID处理；原Grants.cpp及core测试改动接受旧TTL维度。这些不由本批新增逻辑调用，当前合成资料仍是普通id实体/空授权目录；本次编译使用当前dirty文件，未冒称在原HEAD源码上独立重建验证。8条原有用户文稿/源码/测试改动哈希保持，未覆盖或打包它们；本地.gitconfig未读取/执行/暂存。既有生成工作区业务配置未改，第三方未改，没有仓外迁移、真实配置、部署或provider操作。

共同设计的账号/服务实现交给主代理审查。明确路径与哈希为build/jsonl-workspace/service-ui-scope.json，覆盖§33及本批35条路径，排除8条既有原改动；不能继续使用旧account或sidebar暂存脚本。子任务未暂存、提交、推送；主代理负责后续审阅与此前授权范围的Gitea备份。

文档实绩：service-ui-guide、service-ui-guide-check均exit0；service-ui-structure exit0，0错误/59条历史或外部引用说明。最终按钮修正后的BMP已转换为同目录*-delivery.png并实际查看主表和网络编辑器，View双语文字不再纵向裁剪；沙箱内PNG写入先出现GDI+一般错误（exit1），相同本地合成图片转换在授权执行下exit0，不属于产品失败。最终文档补记后service-ui-guide-final、service-ui-guide-check-final、service-ui-structure-final及service-ui-freeze-final均exit0；35条范围哈希、原8条受保护路径及vendor哈希保持，暂存0条，根15项。这些纯文档收尾不重复构建或UI测试。主界面多目标引用选择菜单未单独自动化验收，仍交主代理和用户审阅。

主代理复核：已阅读契约解析、编号字段/内嵌对象投影、引用查询、共享编辑器草稿和剪贴板/审计调用，以及实际命令证据；已查看service-main-delivery.png与service-editor-network-delivery.png。七列、真实前后关联、分组详情与独立网络项操作可见；主表有限宽度的省略保留上述审阅边界。service-parent-review exit0，复核13集合61条记录、35条明确路径、8条原有改动与vendor 2,345份文件哈希不变、根15项。未重复已经通过的构建/测试；本轮设备字段仍只是共同讨论，没有新增设备业务字段。按原OPT-04§6授权继续限定个人Gitea备份，实际结果另补记。

备份实绩：service-parent-guide、service-parent-guide-check、service-parent-freeze、service-parent-stage均exit0，严格按35条路径暂存。service-parent-commit exit0，仓库秘密扫描正常通过，实施提交011bb0b40559507b462d66c656a17ae664f3f137；service-parent-push和service-parent-remote均exit0，正常推至原fix/round29-gateway-security-20261115，远端hash与本地一致。只保留原8条改动及未读取的本地.gitconfig，未提交真实配置、生成工作区、第三方或build。随后仅补存本段实际结果；最终文档提交见交回答复。备份成功不等于桌面/live验收。

## 35. 设备、管理账号与服务的单源关系

日期：2026-11-21。本批基线HEAD bdbbb111cb909e1df9deee2b1139a451d3cced8d，承接§33–34已完成备份的共享组件。用户授权子代理实施设备/账号/服务真实关系，主代理继续共同设计与最终审阅；L0字段、SSH连接和新人员功能不在本批。未暂存、提交或推送，后续限定Gitea备份由主代理审查处理。

### 最终实现

- 设备复用服务的七列模板：名称、功能说明、前置依赖、内网IP、域名、后续关联、备注；六组为基本、前置依赖、网络、后续关联、补充、默认折叠机器。列、分组、角色、独立重复项和操作均由folder-contract.jsonl声明，未新增设备专用渲染器。账号仍为五列，仅关联详情增加管理的设备。
- 云厂商保留service，云平台账号保留app，云设备为device。设备managing_account-N引用管理账号，账号managed_devices只读反向查询；服务deployment_device-N是部署关系唯一来源，设备deployed_services只读反查；账号service_id与服务associated_accounts仍沿用原方向。owner_identity_id是已有人员归属，单独标注owned_by，不代替managed_by。空管理账号和外部服务空部署设备均有效。
- 共享FileFieldReferences的反向匹配从精确字段扩展为同一field_matches编号模式，逐目标匹配任一编号，目标只加入一次；原秘密、删除和实体歧义限制保留。没有图引擎、兼容双写或另一套缓存。其余增删、草稿、嵌套字段保存、复制/显隐/查看、Back、原修订/CAS、审计和协议路径完全复用。
- 设备内网IP/IPv4/IPv6/域名保存在自身network对象，各类从-1开始独立增删。CloudServer-1补齐四种资料；原network.endpoints字节语义保持，不从服务/设备继承地址、不自动改写执行URL或端口。编号项是可编辑资料，端点仍是执行描述，两者不自动同步；原执行端点内已有相同IP/域名并未为了展示而删除，不能宣称已归并为一份运行地址来源。
- 仓内13集合63条合成记录。现有云厂商/云账号/GitHub服务/账号仅调整显示名称，稳定ID和业务值保持；新增demo-svc-gitea-2及demo-account-gitea-3两条教学记录。三条链为CloudProvider-1→Cloud-Account-1→CloudServer-1→Gitea-1→Gitea-Account-1/2、Host-1→Gitea-2→Gitea-Account-3、GitHub-1→GitHub-Account-1（无自有托管设备）。原设备其他值、秘密、执行端点完整保全；未改L0或已生成业务工作区，未迁移仓外资料。

### 实际命令、失败与边界

原始命令、退出码、耗时位于build/jsonl-workspace/commands.jsonl及device-ui-*.log。只构建受影响Debug目标和运行已有聚焦模式，本批增加设备关系分支用于验证实际新增单源关系；未跑Release、全量CTest、SkipLive、语言/DPI矩阵或provider。一次双语smoke后没有产品代码修改。

| 证据 / 命令 | 实际结果 |
|---|---|
| device-ui-baseline：node build/jsonl-workspace/device-ui-review.cjs baseline | exit0；捕获当前HEAD和全部tracked哈希，并核对原8条受保护路径；不读取本地.gitconfig |
| device-ui-data / device-ui-teaching-data / device-ui-network-data | 均exit0；逐步补契约、三条教学链与四类设备网络资料，仅仓内合成示例 |
| device-ui-build：cmake --build --preset debug --parallel --target CredLedger cred cred_workspace_contract_tests cred_ui_tests | exit1；产品目标已编译，新增测试同一auto声明混用FolderFile*/FolderRow*导致C3538。限定该声明修正并定向重建，不扩测 |
| device-ui-build-fixed：同上 | exit0；拆开两种指针声明后受影响Debug目标通过 |
| device-ui-focused：cred_workspace_contract_tests --device-fields | exit0，57项；关系解析、查看/返回、草稿取消/保存、独立网络增删、原秘密和端点保全、跨表不写副本 |
| device-ui-service：cred_workspace_contract_tests --service-fields | exit0，65项；原服务关系与共享操作 |
| device-ui-account：cred_workspace_contract_tests --account-fields | exit0，34项；原账号秘密/联系字段和共享编辑器 |
| device-ui-seed：cred_workspace_contract_tests --workspace-seed | exit0，74项；新教学记录只在测试临时目录初始化，原账号专属密码仍内联保存，未写examples既有生成目录 |
| device-ui-strict：cred folder-check --folder examples/creds-demo --strict --json | exit0，0错误/0警告 |
| device-ui-capture-build / device-ui-capture-focused | 均exit0，后者57项；首次主截图受已保存窗口恢复时序影响只有910×432，不足以证明详情。仅调整合成截图时序，重复应用同一预览尺寸，无产品尺寸改动 |
| device-ui-account-capture-build / device-ui-final-focused | 均exit0，后者60项；用现有折叠控件让账号反向设备详情可见，不新增产品布局或矩阵 |
| device-ui-smoke：ctest --preset debug -L ui-smoke --output-on-failure | exit0，1/1，测试1.25s/总1.26s，本批唯一一次同屏双语smoke |
| device-ui-integrity：node build/jsonl-workspace/device-ui-review.cjs | exit0；逐条保全原设备/服务/账号字段及原8条dirty改动，其余tracked文件含vendor保持哈希；暂存0条，根15项 |

最终实际Win32截图为build/jsonl-workspace/device-ui/device-main-delivery.png、device-account-link-delivery.png、device-editor-delivery.png、device-editor-network-delivery.png、device-main-saved-delivery.png，原始BMP同目录。已实际查看完整设备主表/管理与所属人员、账号服务/所属人员/只读管理设备关联和四类网络编辑器。初始小截图在会话工具输出留有证据，最终同名本地图片已用清晰捕获替换，不声称旧本地图片另有保留。长双语列名/值仍在有限宽度内省略，完整值查看详情；真实桌面体验、live和多目标菜单呈现仍待用户审阅。

### 规模与交回

完整产品197份24,685物理行、23,206非空；JSONL729行、第三方、测试、工具/构建另列排除。较§34净增3行，全部位于L2共享引用解析；L2共6,114行，凭证4,251、权限3,857、代理5,404、Git1,230，入口/规则/偏好/装配仍计入完整总数。少于一万行目标未达到，没有通过移动、缩行或漏算达标。

原8条用户文稿/源码/core测试哈希保留，vendor不改，本地.gitconfig未读取/执行/暂存。构建仍使用现有dirty源码（原FolderValidation/Grants改动保持），未声称已在原HEAD隔离重建。未触碰真实配置、凭证、ACL、Git helper、部署或provider。交回路径/最终哈希使用build/jsonl-workspace/device-ui-scope.json，基线为本节HEAD，不沿用旧service/account/sidebar清单。

收尾实绩：device-ui-guide、device-ui-guide-check均exit0；device-ui-structure exit0，0错误/59条历史或外部引用说明；device-ui-freeze exit0，13条明确路径、原8条受保护dirty改动及其余tracked文件含vendor哈希保持、暂存0条、根15项。此最终补记后仅重新生成指南、检查漂移并刷新范围哈希，不重复构建或测试；结果按相同名称保存在commands.jsonl。实际实现、失败、指标和截图已交build/jsonl-workspace/device-ui-handoff.md供主代理审阅，子任务本身没有执行备份。

主代理复核：已检查共享编号反向引用的实际代码、契约和三类示例的存储方向，以及设备编辑保存/取消、跨表不写副本的聚焦证据；实际查看最终设备主表、账号反向设备详情和网络编辑截图。device-parent-review exit0，独立核对13条范围哈希、5条设备原值及端点、已有服务/账号允许的名称变化、8条原改动及其余tracked文件（含vendor）保全，根15项。没有重复已通过的构建或测试。人员身份仍在共同讨论，未借此扩展实现。按原OPT-04§6授权进行13条明确路径的个人Gitea备份，实际结果后补；备份不代替桌面/live验收。

备份实绩：device-parent-guide、device-parent-guide-check、device-parent-freeze及device-parent-stage均exit0，严格暂存13条审阅路径。device-parent-commit exit0，实施提交427334209bac6e2ee4c737987fe18921bbee2180；device-parent-push与device-parent-remote均exit0，原fix/round29-gateway-security-20261115分支远端哈希一致。工作区只余原8条改动及未读取的.gitconfig；没有备份真实配置、生成业务目录、第三方或build。随后仅补存回执与STATUS实际备份结果，不修改产品或重跑测试；该文档补记提交见交回答复。

文档补记时PowerShell WriteAllText更新STATUS被当前沙箱拒绝（exit1，文件未改），随后使用工作区apply_patch完成同一文字更新；没有自动审批拒绝或产品失败。收尾生成/漂移检查与文档暂存仍只涉及本节明确路径。

## 36. 人员与用途身份的直接及子用途关联

日期：2026-11-21，子任务基线HEAD a941cec2f247d8aa023625ee6b72b42acf14ebea。用户授权子代理实施已讨论的人员/用途UI，主代理继续讨论AI身份；实际指令保存在本机build/jsonl-workspace/person-ui-parent-instructions.md。本批不实施AI页新设计、L0字段、SSH连接、授权继承或仓外迁移。子任务未暂存/提交/推送，主代理审阅后负责此前授权范围的限定Gitea备份。

### 实际实现与数据保全

- 原L3_1-PersonIdentities.jsonl继续装载identity实体，kind person/persona区分真实人员和用途身份。八列由契约声明：名称、类型、功能说明、上级身份、直接账号、直接设备、直接AI、备注。六组为基本、归属、联系、关联、补充、默认折叠机器；复用原主表/详情/二级编辑器，没有新页面渲染器。owner_id保留为用途上级，未添同义owner_identity_id。
- 账号/设备/AI仍各自以owner_identity_id直接归属某身份，身份以原inverse查询直接对象。人员详情另显示child_identities及按子用途归属的账号/设备/AI，标签明确为“用途名 → 对象名”。主表只显示直接对象，不自动合计子用途、不自动改归属或继承权限。查看定位原账号/设备/AI记录，Back沿用现有历史，不跳到中间用途作为最终目标。
- 共享references增加via，指向同一契约的直接反向关系，先查一层中间记录再用原inverse查询。解析器拒绝多层/循环、缺失中间字段及错误类型，运行查询也防止不经解析的via链递归。仍使用原秘密/删除/歧义限制，无递归图引擎或缓存。关联列表保持只读，不落盘；重复联系项、草稿增删/取消/保存、秘密显隐/复制、审计、原修订/CAS继续复用。
- 邮箱/手机号迁为email-N/phone-N，从-1开始且各自独立，原值/类型保持，secret/auth_key完整保留并掩码。新增Work-Identity-1（id demo-work），原demo-player/demo-personal稳定ID不变，显示为Person-1/Personal-Identity-1。主代理明确批准五条代表性教学归属：demo-account-email、Laptop-1→demo-personal；demo-account-cloud、CloudServer-1、demo-ai-codex→demo-work。其他原owner与业务字段不变，运行绑定/授权语义不改；现13集合64条虚构记录。

### 聚焦验证、复核与截图

原命令/退出码/耗时见build/jsonl-workspace/commands.jsonl及person-ui-*.log。本批只做受影响Debug与最小相关模式，没有Release、全量CTest、SkipLive、语言/DPI矩阵或provider操作。没有命令失败；主代理在首次构建后指出via目标可能晚于当前键验证，已在实际运行前增加类型检查及聚焦反例，未扩成通用解析器重写。

| 证据 / 命令 | 实际结果 |
|---|---|
| person-ui-baseline：node build/jsonl-workspace/person-ui-review.cjs baseline | exit0；捕获全部tracked和三份生成业务目录文件哈希，核对原8条dirty路径；不读取本地.gitconfig |
| person-ui-data：node build/jsonl-workspace/person-ui-data.cjs | exit0；仅批准的联系人键/显示字段、新用途及五条owner变化，原ID/秘密/运行引用保全 |
| person-ui-build：cmake --build --preset debug --parallel --target CredLedger cred cred_workspace_contract_tests cred_ui_tests | exit0；首次受影响构建 |
| person-ui-review-build：同上 | exit0；via目标direction先查类型，避免晚键数值导致异常；测试覆盖该畸形契约 |
| person-ui-focused：cred_workspace_contract_tests --person-fields | exit0，46项；直接/子用途分离、前缀与真实目标、secret保护、多层/循环/畸形via拒绝、取消/保存和原认证字段保全 |
| person-ui-device：cred_workspace_contract_tests --device-fields | exit0，60项；旧编号inverse路径和本批批准的设备用途归属仍成立；没有机械重跑其他功能模式 |
| person-ui-strict：cred folder-check --folder examples/creds-demo --strict --json | exit0，0错误/0警告 |
| person-ui-capture-build：cmake --build --preset debug --parallel --target cred_workspace_contract_tests | exit0；仅调整截图滚动位置并使用现有折叠组让宽编辑器显示直接/子用途查询，无产品布局改动 |
| person-ui-final-focused：cred_workspace_contract_tests --person-fields | exit0，48项；增加两次现有折叠点击，取得更清晰关联截图 |
| person-ui-smoke：ctest --preset debug -L ui-smoke --output-on-failure | exit0，1/1，1.28s，本批唯一一次同屏双语smoke；之后产品/测试未改 |
| person-ui-integrity：node build/jsonl-workspace/person-ui-review.cjs | exit0；逐字段核对13集合64条原值变换，原8条dirty、其余tracked含vendor与已生成业务文件保持哈希，暂存0条、根15项 |

实际Win32合成截图为build/jsonl-workspace/person-ui/person-main-delivery.png、person-purpose-main-delivery.png、person-purpose-relations-delivery.png、person-editor-contacts-delivery.png、person-editor-relations-delivery.png，原BMP同目录。主表与详情为1784×1041，编辑器947×721；捕获复用既有测试预览尺寸和已知恢复时序处理，没有为截图改产品窗口尺寸规则。已查看主表/上级与子用途、联系编辑器、直接/子用途关系；主代理也审阅最终宽编辑器图，接受分组前缀呈现。窄详情内长目标名称仍截断，不能声称一屏看全；编辑器也可能需横向滚动字段或查看具体目标。多目标选择菜单未专项自动化，真实桌面/live仍待用户审阅。

### 完整规模与交回

完整产品197份24,701物理行、23,222非空；JSONL729行、第三方、测试、工具/构建排除。较§35净增16行，均为L2共享解析/一层引用能力；L2共6,130行，凭证4,251、权限3,857、代理5,404、Git1,230，入口/规则/偏好/装配仍包含完整总数。少于一万行目标未达到，没有通过移动、缩行或漏算满足。

原8条用户文稿/源码/core测试哈希保全，vendor与已生成权限/代理/Git业务目录不改；根15项，本地.gitconfig未读/执行/暂存。编译使用现有dirty核心源码，未宣称原HEAD隔离重建或真实授权验收。无仓外资料、真实凭证、ACL、Git helper、部署/provider动作。交回清单为build/jsonl-workspace/person-ui-scope.json，实际实现与边界见person-ui-handoff.md，不能使用旧device/service/account/sidebar清单。

收尾实绩：person-ui-guide、person-ui-guide-check、person-ui-freeze均exit0；最终清单16条明确路径/哈希，原8条dirty和其他tracked/vendor/生成业务文件哈希保持、暂存0条、根15项。person-ui-structure exit0，0错误/59条历史或外部说明。本段补记后仅按相同证据名称重新生成/检查指南和刷新范围哈希，不重复构建、测试或UI变化。主代理已完成代码与最终关联截图审阅，后续备份由主代理执行，不能把本节交接当作已推送。

主代理复核：已审阅一层via的契约校验/查询实现、实际字段契约与五条教学归属变更；检查目标类型先验证、多层/循环拒绝及秘密保护，实际查看主表、用途记录、联系编辑器与按用途前缀显示关联的最终截图。person-parent-review exit0，独立核对16条明确路径、13集合64条记录（仅新增工作用途）、原8条改动与其余tracked/vendor/已生成业务文件哈希保持，根15项。未重复通过的构建或测试；AI身份的跨设备共用/设备专用方案仍为设计讨论，没有扩展本批代码。按OPT-04§6既有授权继续限定个人Gitea备份，实际结果后补。

备份实绩：person-parent-guide、person-parent-guide-check、person-parent-freeze、person-parent-stage均exit0，仅暂存16条审阅路径。person-parent-commit exit0，实施提交498fbc3150a8edff3cfb4f59482ab49f90212710；person-parent-push及person-parent-remote均exit0，正常备份至原fix/round29-gateway-security-20261115，远端哈希一致。只余原8条用户改动及未读取的.gitconfig；真实配置、生成业务目录、第三方和build未备份。随后只补存本节与STATUS真实备份结果并更新离线指南，不修改产品、不重跑测试；文档补记提交见交回答复。备份不等于真实桌面/live验收。

## 37. AI 身份层级与应用优先的共享配置界面

日期：2026-11-21，子任务基线HEAD 9a021572b27dd4b25aa642de2c1b9bf718753c82。用户授权子代理实现已讨论AI层级与执行配置，随后批准以AI应用为主体细化。实际指令与补充保存在本机build/jsonl-workspace/ai-ui-parent-instructions.md、ai-application-approved-update.md。子任务不暂存/提交/推送，主代理复核后负责既有OPT-04§6授权的限定Gitea备份。

### 共享实现与单源关系

- AI七列由folder-contract声明；基本、归属、执行配置、服务账号、补充、折叠机器六组复用原主表/详情/草稿编辑器。parent_ai_id与owner_identity_id独立，直接设备与下级设备分别显示，下级对象带身份名称前缀。上级逐层查看沿用原导航，没有新页面渲染器、品牌分支、缓存或执行引擎。
- 共享references.recursive只允许同实体直接反向关系；迭代查询实际已加载记录，以物理文件/ID去重并排除根，循环自然终止，没有任意层数/节点静默截断。references.project跨一条真实引用；field/label_field显示目录标量。每一跳保留秘密/隐藏/删除/歧义限制，解析器拒绝错误类型。派生字段只读不落盘，原审计、秘密操作、修订/CAS和撤销规则不变。
- 原ExecutionBindings是应用实例唯一存储，八列为名称、AI应用、使用形式、执行设备、功能说明、前置依赖、后续关联、备注。application/usage_form从environment_id目录读取；前置摘要显示该目录配置，后续摘要显示model_id模型，不写重复前后关系表。所属AI、模型、账号、服务与原执行策略保留于详情。服务入口由service_account_id→app.service_id派生，账号空时才读local_service_id；无效账号不静默回退。编辑账号即时更新只读服务显示，取消丢弃、保存追加一条修订，不保存派生字段。
- 原model/provider/models_by_device为现有运行配置，继续保留原消费语义；新目录/引用仅为编辑资料与关系导航，不双写或擅自迁移。WorkspaceSeed保持未改，原Rows已筛除draft，无新增重复状态检查。

### 示例与资料核对

最终15集合115条虚构记录。原两条AI的ID、owner及运行/认证字段保留，仅批准的名称/说明/备注和Codex父引用变化；原两条执行绑定逐字段不变。新增8条AI、7条draft/read_only/2020年已过期绑定、6条服务、3条虚构用户名空密码账号、19条应用使用形式、6条模型、公司/团队2条identity。原Work用途上级改为团队再归公司，负责人独立指向原Person-1；其他既有教学记录保持。原63/64记录等较早统计属于历史批次，当前以本节为准。

7条新实例为ClaudeCode-VSCode-1、Junie-JetBrains-1、Codex-CLI-1、OpenCode-CLI-1、OpenClaw-Gateway-1、OpenCode-CLI-2、Codex-Desktop-1。设备、模型、账号仍为批准的7个关系示例；实例名不宣称模型兼容。19条应用形式覆盖Claude Code、Codex、OpenCode、Cursor、Windsurf、Copilot、Junie、Gemini CLI、Gemini Code Assist、Cline、Roo Code、Aider、Hermes、OpenClaw、DeepSeek Harness。目录保存source_url/verification_state；Junie/Google文档请求403或连接失败，Cursor页面未提供足够IDE形式证据，均unconfirmed；DSH无确认项目链接、使用形式Unconfirmed。Windsurf文档实际跳转Devin Desktop，标source_redirected，保留用户讨论的名称。其余以官方文档/上游README核对形式，Codex官方文档403后从openai/codex README确认CLI/IDE/desktop；不声称安装、版本、运行、任意模型/服务兼容。原始来源证据在ai-ui-sources.json及ai-ui-source-followup.json。

新服务没有新增真实URL/运行端点，账号无真实密码；原秘密/端点不变。没有新授权/启动/provider调用，没有仓外迁移或覆盖已生成业务工作区。外部AI填写格式及关系说明已更新示例README、用户手册与计划§28。

### 实际验证、失败与截图

原始命令、退出码、耗时见build/jsonl-workspace/commands.jsonl与ai-ui-*.log。只做受影响Debug和最小相关模式，未跑Release、全量CTest、SkipLive或语言/DPI矩阵。首次加载失败先限定两轮修复预算；实际一次合成账号修正即通过，没有放宽生产必填校验。

| 证据 / 命令 | 实际结果 |
|---|---|
| ai-ui-baseline / ai-ui-data | exit0；基线全部tracked/生成业务文件哈希及原8条dirty保全；初版批准示例 |
| ai-ui-build：cmake --build --preset debug --parallel --target CredLedger cred cred_workspace_contract_tests cred_ui_tests | exit0 |
| ai-ui-focused / ai-ui-load-diagnostic | exit1；3条新账号username-1为空，违反原契约。补虚构非空用户名，不改旧账号或密码要求 |
| ai-ui-account-fix / ai-ui-focused-fixed | exit0；后者41项，层级/投影/秘密/删除/歧义/循环/草稿及原2代理配置0授权 |
| ai-ui-person / ai-ui-device / ai-ui-seed | exit0，分别48/60/81项；相关旧引用与新增教学拓扑、15集合及原内联账号密码 |
| ai-ui-strict：cred folder-check --folder examples/creds-demo --strict --json | exit0，0错误/0警告 |
| ai-ui-capture-build / ai-ui-final-focused | exit0，后者41项；实际截图发现同文件父查看后测试多点Back返回首页，修正测试步骤，产品布局不改 |
| ai-ui-smoke：ctest --preset debug -L ui-smoke --output-on-failure | exit0，1/1，1.33s；随后收到应用优先新增授权，此结果仅代表旧展示阶段 |
| ai-ui-sources / ai-ui-source-followup / ai-ui-source-result | 工具exit0；逐网址的200/403/连接失败及跳转独立记录，不能把工具完成当所有来源已验证 |
| ai-ui-application-data / ai-ui-application-build | exit0；已批准应用优先细化，最终受影响Debug；保留原2绑定，不新增执行实例表 |
| ai-ui-application-focused：cred_workspace_contract_tests --ai-fields | exit0，44项；新增八列/目录标量只读/不双写，原层级与执行生成保护仍覆盖 |
| ai-ui-application-strict | exit0，0错误/0警告，最终15集合115条 |
| ai-ui-application-smoke | exit0，1/1，测试1.26s/总1.27s；新增授权后的唯一最终同屏双语smoke，之后无产品/测试改动 |
| ai-ui-application-integrity | exit0；原数据仅允许精确批准变更/新增，原8条dirty、其他tracked含vendor和已生成业务文件哈希保持；暂存0条、根15项 |

补充工具实况：一次临时node -e修复脚本因PowerShell引号语法exit1未改文件；一次沙箱内证据日志写入EPERM exit1，改为工作区脚本并使用获准本地执行后完成。没有自动审批拒绝。上述工具失败与两次真实产品/夹具检查失败分别记录，不隐藏成首次全通过。

最终实际Win32截图在build/jsonl-workspace/ai-ui：ai-hierarchy-main.png、ai-execution-relations.png、ai-bindings-main.png、ai-binding-editor.png、ai-environments-main.png、ai-models-main.png、ai-service-main.png，原BMP同目录。已实际查看AI层级/直接下级分离、应用优先八列表、应用及形式只读编辑、19条目录、模型和服务页面；前期错误首页图已由最终正确图片替换，旧截图失误在日志/本节说明保留，不声称另存旧图片。窄双语列/详情仍会省略长值，编辑器需滚动才能看到全部组；原2条绑定没有新增展示值时为空，未为美观改运行数据。多目标菜单、真实桌面及live待用户审阅。

### 规模、保全与交回

完整产品197份24,745物理行、23,266非空；较本批基线净增44行，全部为L2共享查询/投影/编辑刷新。L2共6,174行；凭证4,251、权限3,857、代理5,404、Git1,230；L0/L1/偏好/装配等仍计入完整总数。src产品JSONL729行、示例JSONL、第三方、测试、工具/构建排除。一万行目标未达到，没有移动、缩行或漏算达标。

原8条用户文稿/源码/core测试保全，vendor及已生成权限/代理/Git目录不变，根15项；本地.gitconfig未读取/执行/暂存。编译使用原dirty核心源码，不声称原HEAD隔离重建。没有真实配置、凭证、ACL、Git helper、部署或provider动作。交回ai-ui-scope.json的明确路径/哈希及ai-ui-handoff.md，主代理按本批清单独立复核；不能沿用旧人员/设备清单或把子任务交回称为已备份。

收尾实绩：ai-ui-guide、ai-ui-guide-check均exit0；ai-ui-structure exit0，0错误/59条历史或外部说明。随后仅补本段实际结果、重新生成/检查指南并冻结范围哈希，不修改产品或重复已通过测试；最终21条范围路径及哈希以ai-ui-scope.json为准。原8条dirty与其余tracked/vendor/生成业务文件保全，暂存0条、根15项。子代理已将实际截图、数据映射、失败及范围交回主代理审阅，个人Gitea备份尚由主代理执行。

## 38. 模型服务合并目录与共享字段动作

日期：2026-11-21。用户在§37子任务完成、尚未提交或备份时继续批准模型+服务入口单集合，以及声明式共享字段动作；实际指令为build/jsonl-workspace/model-services-approved-instructions.md。共同原基线仍为HEAD 9a021572b27dd4b25aa642de2c1b9bf718753c82，增量基线model-services-incremental-baseline.json核对§37完整范围及原8条dirty，并保留原ai-ui-baseline.json/ai-ui-scope.json不改。最终备份需同时包含两小批的审阅路径，不能把§37视为已经提交或推送。本子任务仍不暂存/提交/推送，由主代理独立复核并执行既有授权的限定Gitea备份。

### 实际实现与唯一数据来源

- 新增实际L2_2-ModelServices.jsonl，identity model-service，替代仅存在于本批未提交改动中的L2_2-Models.jsonl；旧文件不保留，不加迁移或兼容入口。18条记录分别表示一个模型通过一个服务入口访问，模型显示/系列、实际模型ID占位值、来源、位置、api_base_url、documentation_url-N及可选账号/设备在同一共享编辑窗口。
- 八列表格为名称、模型、服务来源、服务入口、功能说明、前置依赖、后续关联、备注；七组详情为基本、模型、服务入口、访问/前置、后续、备注、折叠机器。api_base_url是唯一可编辑地址，url_host_fields将service_entry只读派生host[:port]。summary_fields仅允许组合已声明的原引用，不接受表达式/模板或嵌套汇总；账号/设备前置不复制，后续应用按binding.model_id反向查原实例。只读摘要不落盘。
- 7条新draft绑定的model_id改为组合目录记录稳定ID；这与组合记录内部实际请求model_id角色不同，文档已区分。原2条运行绑定未改，AI model/provider/models_by_device/auth语义不变，不自动加载模型、生成运行API策略或注入gateway。通用L2-Services仍为原部署服务/提供方及app.service_id账号归属实体，不增加重复API/model字段。绑定详情原service_entry标签改为“账号所属服务”，与组合目录的实际API入口分开；新账号/提供方归属关系保持，不默默拆成两处编辑模型端点。
- 18条示例为GPT官方/聚合、Claude Opus/Sonnet/Haiku、Gemini Pro/Flash、DeepSeek Chat/Reasoner、Grok、Mistral/Codestral、Qwen、Kimi、GLM、本地Llama/Qwen、云端自托管DeepSeek。只使用系列名，所有实际模型ID明确为<set-actual-model-id>，不猜版本/能力/应用兼容。官方公开文档核对一次：DeepSeek/Kimi基础URL可确认，Qwen文档200但完整endpoint仍未充分确认；其他403/超时/连接失败或无足够端点证据均保留未核实。来源结果保存在model-services-sources.json；仅请求公开文档，未请求provider API/认证接口。本地和自建合成地址为localhost/example.com，不宣称本机有服务。
- 保留§37其他全部批准新增记录，最终15集合127条；原6模型替为18组合记录，净+12。原8条dirty、原ID/秘密/端点、vendor及三个已生成业务工作区保持。L0/服务密钥/SSH仍在设计讨论，本批未扩展。

### 共享动作及生产边界

link_fields由folder-contract声明api_base_url及documentation_url-*，沿用编号repeatable增删；没有模型页专属渲染器或品牌分支。主详情使用既有动作位置提供复制/打开/查看/秘密显隐；二级编辑器新增Open并复用现有Copy/Delete/View/Reveal、键盘/滚动与草稿保存。新增文档-2/-3自动获得操作，删除可选引用仅移除字段不删除目标记录；主详情不新增即时写删除。

URL使用已有network_endpoint_openable/WinHttpCrackUrl校验，仅HTTP(S)、有效主机可传给ShellExecuteW的open，参数为空，不执行JSONL的文件/命令/脚本。禁止userinfo、控制字符、空主机、反斜杠、其他scheme，隐藏/秘密字段不生成打开动作。主机/端口派生与链接可用性使用同一校验。合成验证没有点击有效Open或启动浏览器，不把纯可用性验证冒充真实浏览器验收。

编辑API地址即时刷新只读入口和Open启用状态；不完整类型输入期间静默停止派生刷新，保存时仍原校验反馈，避免每键弹提示。原revision/CAS、秘密掩码/确认复制/审计/剪贴板清理保留；取消不写。按主代理审查补齐引用raw投影/标签对hidden父对象嵌套字段的保护，project空label_field拒绝；不新增广泛安全框架或改运行授权。

### 聚焦验证、实图与限制

实际命令/耗时/退出码见build/jsonl-workspace/commands.jsonl及model-services-*.log。本小批在首次聚焦前声明最多两轮局部失败排查；实际构建、聚焦和strict无失败。未跑Release、全量CTest、SkipLive、DPI/语言矩阵或provider，未机械重跑§37人员/设备模式。

| 证据 / 命令 | 实际结果 |
|---|---|
| model-services-baseline | exit0；前AI范围哈希和原8条dirty通过，增量基线保存，原基线/范围文件不改 |
| model-services-data / model-services-followup-data | exit0；替换未提交模型草案、18组合记录、只改7新draft外键；可选账号/设备摘要及文档核对状态 |
| model-services-sources | 工具exit0；逐URL 200/403/连接失败/超时单独保存，不等于全部来源已验证 |
| model-services-build：cmake --build --preset debug --parallel --target CredLedger cred cred_workspace_contract_tests cred_ui_tests | exit0；初次受影响Debug |
| model-services-summary-build：同上 | exit0；初次构建完成后又补齐账号+设备前置汇总，因此重建，未以旧build冒充 |
| model-services-focused：cred_workspace_contract_tests --model-services | exit0，85项；八列、唯一URL派生、账号空本地、反查实例、非法URL/畸形契约、nested hidden/project空标签、文档增删/复制、秘密显隐确认复制、查看/移除引用、取消/保存rev2、账号不删及无派生字段落盘；临时生成仍2代理文件/0授权 |
| model-services-strict：cred folder-check --folder examples/creds-demo --strict --json | exit0，0错误/0警告，15集合127记录 |
| model-services-test-label / model-services-label-build | exit0；实图发现“打开URL”双语文字裁剪，改为共享紧凑“打开 / Open”JSONL文本，不改按钮宽度/布局 |
| model-services-final-focused | exit0，85项；紧凑动作及最终截图复查 |
| model-services-integrity | exit0；共同原HEAD逐字段批准变更/精确新增核对，原2绑定和8条dirty/其他tracked/vendor/生成业务文件哈希保持，原AI scope不改；暂存0条、根15项 |
| model-services-smoke：ctest --preset debug -L ui-smoke --output-on-failure | exit0，1/1，1.26s；本模型服务小批唯一最终同屏双语smoke，之后产品/测试未改；§37已完成smoke保留为此前新增授权阶段证据 |

最终实际截图在build/jsonl-workspace/model-services-ui：model-service-official-main.png、model-service-local-main.png、model-service-cloud-main.png、model-service-editor-docs.png，BMP同目录。已查看实际八列和官方/localhost/云端设备详情，文档-2编辑器的复制/打开/删除及只读入口；最终紧凑Open图已再次查看，无原裁剪。主表/详情1784×1041、编辑器947×721，原产品布局/尺寸规则未为截图修改。长双语值仍会省略，需要查看或滚动，不能声称一屏看全；真实浏览器、多目标选择菜单、真实桌面/live待用户审阅。§37 AI截图与旧六模型图是历史阶段，以本节合并目录截图为当前。

### 完整规模与交回

完整产品197份24,800物理行、23,320非空；较§37净+55物理行（L2共享+52，凭证共享动作接线+3），较共同原基线+99。L2共6,226行、凭证4,254、权限3,857、代理5,404、Git1,230；入口/规则/偏好/装配仍含在总数。src产品JSONL730行及示例JSONL、第三方、测试、工具/构建排除。一万行目标未达到，不通过缩行、移动或漏算达标。

合并范围model-services-scope.json包含§37及本小批全部明确路径/哈希，基线仍原HEAD9a02157，不沿用历史AI scope直接暂存。原AI scope本身作为证据保留且哈希核对；原8条dirty与本地.gitconfig未读/执行/暂存，vendor/生成业务文件不改，根15项。构建含原dirty核心源码，不宣称隔离原HEAD重建；未改真实凭证/配置/ACL/Git helper或部署。交回model-services-handoff.md和实图供主代理独立审阅，再执行已授权限定Gitea备份，子任务未自行提交/推送。

收尾实绩：model-services-guide、model-services-guide-check均exit0；model-services-structure exit0，0错误/59条历史或外部说明。补本段后仅重新生成/检查指南并冻结27条合并路径哈希，不再修改产品/测试或重复已通过检查。主代理随后传达新的服务密钥实施授权，将在本批清单冻结后串行进入；本节实际结果和model-services-scope保留为下一小批增量基线，不冒称中间已有备份。

## 39. 服务密钥共享界面与单一访问路径

日期：2026-11-21。用户在§38尚未提交/备份时进一步批准完整服务密钥示例并要求代理执行；具体授权为build/jsonl-workspace/service-keys-approved-instructions.md。本批先完成/冻结model-services-handoff和27条范围，再通过service-keys-baseline保存增量基线（exit0），验证先前AI/model scope哈希及原8条dirty；共同原HEAD仍9a021572b27dd4b25aa642de2c1b9bf718753c82。先前证据文件不改，最终清单覆盖三小批，仍由主代理复核/限定备份，子任务不暂存/提交/推送。

### 实现、归属及保留的运行契约

L0_2-ServiceKeys沿用credential实体和唯一secret，主表七列为名称、密钥类型、所属服务、功能说明、前置依赖、后续关联、备注；八组详情为基本、密钥内容、所属、使用说明、管理/文档链接、后续、补充、默认折叠机器。全部由原folder-contract和共享UI/编辑器声明，不写品牌渲染器。management_url-N/documentation_url-N独立编号增删，复制/Open/View/秘密显隐及确认审计沿用原路径；必填秘密/只读字段无删除，草稿可选引用/链接移除不删除目标。平台权限说明/到期备注仅资料，不新增撤销/轮换/探测/计费/权限引擎。

实际检查EntityWrite.cpp的FindEntityCurrent(load,"app",options.app_id)证实credential.app_id就是所属账号。key服务/账号身份由app.service_id/owner_identity_id只读推导；账户owned_keys按credential.app_id反查，原app.credential_id另标“选用凭证”，不误作所有权列表。无账号Token可直接引用service_id，无效/删除/歧义账号不回退到任意服务。credential.service_id仍由原写入器（默认需要）、AuthResolver和WorkspaceSeed读取；保留原字段/值，折叠机器组明确“运行时服务引用”。本批没有消除这个运行时存储约束，不能声称完全规范化，也未增加迁移、兼容双写或改变gateway。

新模型库存使用model-service.credential_id→key.app_id→app.service_id一条访问路径；access_account/access_provider只读不存，删除这18条新库存的旧service_account_id。新7条draft绑定只选择model_id，删除仅这些新行的service_account_id/local_service_id，详情的账号/提供方沿模型同一路径推导。AI服务账号反查绑定再沿同一派生关系。小型共享through扩展只指定目标契约已声明引用名；直接/反向均复用原解析器，按物理文件/ID/字段终止循环，每跳保留秘密/hidden父对象/删除/歧义保护，无链条表达式/脚本引擎。所有派生字段readonly/unpersisted。

精确示例映射：OpenAI-Key-1/-2同归demo-account-official-1（OpenAI-Account-1），其service_id仍demo-service-official-1（OpenAI-1）；Key-1供gpt-official，Key-2示范独立用途。Anthropic-Key-1归demo-account-official-2/原demo-service-official-2（这两条仅前批新增展示名改Anthropic），供claude-opus/sonnet/haiku。DeepSeek-Key-1新增必要demo-account-deepseek/demo-service-deepseek，供deepseek-chat/reasoner。CloudInference-Token-1无app_id，直接引用原新增demo-service-cloud-ai，供deepseek-cloud。gpt-aggregated未填密钥，不冒用官方Key；本地llama/qwen保留部署设备、不要求账号/密钥。

原demo-cred-gitea/github/ai只增加name为Gitea-PAT-1/GitHub-PAT-1/Existing-API-Key-1，其他所有字节对应字段值原样，尤其secret/IDs/owner/identity/service/app不改；Gitea原kind仍token，不通过显示名改变类型。新增5条密钥均secret DEMO/state draft、不添加placement/授权/路由，必要DeepSeek账号/服务也draft。最终15集合134条、服务密钥8条；L0_1未改。原2运行绑定和原AI认证/model/provider/models_by_device保持。

Git助手helper配置位于其他工作区，本凭证夹当前未加载，所以这里只反查实际加载的账号/模型服务，未宣称完整跨工作区Git用途。不隐式读取真实home、外部配置、ACL/helper，不添加手填used_by重复名单；已有业务工作区保持不变。

### 聚焦验证及失败记录

实际命令/退出码/耗时保存在build/jsonl-workspace/commands.jsonl和service-keys-*.log。没有Release、全量CTest、SkipLive、DPI/语言矩阵或provider请求。构建包含原dirty核心文件，不声称隔离HEAD重建。独立SSH/连接远端/部署公钥仍未实施。

| 证据 / 命令 | 实际结果 |
|---|---|
| service-keys-baseline / service-keys-data / service-keys-ai-reference | exit0；冻结前批范围后应用批准资料和单一路径 |
| service-keys-tests | exit1；插入脚本预期函数名不存在，抛错发生在写测试文件之前；声明最多两次局部修正后，service-keys-tests-fixed exit0 |
| service-keys-build：cmake --build --preset debug --parallel --target CredLedger cred cred_workspace_contract_tests cred_ui_tests | exit0；受影响Debug |
| service-keys-strict：cred.exe folder-check --folder examples/creds-demo --strict --json | exit0，0错误/0警告 |
| service-keys-focused：cred_workspace_contract_tests.exe --service-keys | exit1，check37；测试FieldAction区分大小写匹配EDIT，实际Edit使扫描越到下一行Delete，并非产品给secret增加Delete |
| service-keys-probe-build / service-keys-lookup-build | exit0；仅聚焦测试诊断/修正。先声明最多两次局部修正重跑；诊断构建未额外跑UI模式 |
| service-keys-lookup-focused | exit0，85项；控件类名改大小写不敏感并在下一EDIT/COMBOBOX停止 |
| service-keys-final-build / service-keys-final-strict | exit0；新增AI逆向访问断言/完整截图及目标关系解析补齐后重建，strict仍0错0警告 |
| service-keys-final-focused | exit0，88项；含掩码/显示/隐藏/确认复制、引用查看、派生归属、重复链接增删与动作、取消字节不变、保存rev2、不存派生字段、旧快照CAS失败、循环/秘密/隐藏/删除/歧义/非法契约、AI同源账号、临时生成2代理配置/0授权 |
| service-keys-review-setup / service-keys-integrity | exit0；原HEAD逐原记录比较（仅明确name增加），新ID/访问映射/合成状态核对，28条合并路径；原8条/vendor/已有生成目录不变，staged0/root15 |
| service-keys-docs | exit1；文档脚本模板中Markdown反引号未转义，语法阶段失败、无文档写入；只修该脚本一次，service-keys-docs-fixed exit0 |

最终截图已实际查看service-key-main.png、service-key-derived-relations.png、service-key-downstream.png、service-key-editor-links.png（同目录BMP原图）。主窗1784×1041/编辑947×721；独立管理/文档-2带Copy/Delete/Open，归属只读，Anthropic后续模型可查看。窄列/侧栏长值仍可能截断，滚动/查看进入目标；未声称完整长名单同屏或真实浏览器验收。首次GDI+转PNG在沙箱写入失败，未改BMP；同一显式合成输出路径经工具授权后成功，没有重复跑产品检查或打开外部链接。

完整产品197份24,819物理行、23,339非空；较§38净+19共享行，较共同原HEAD+118。L2共6,245行、凭证4,254、权限3,857、代理5,404、Git1,230；入口/规则/偏好/装配也计入总数。src产品JSONL730行和全部示例JSONL、第三方、测试、工具/构建排除。一万行目标仍未达到，不缩行/漏层/移动达标。

最终双语smoke、指南/结构及范围冻结实绩在收尾后补记；本子任务尚未暂存/提交/备份。service-keys-scope将覆盖原HEAD以来AI+模型服务+服务密钥28条路径，不沿用旧清单暂存。原8条dirty、本地.gitconfig、vendor、已生成工作区/build均排除备份，本地.gitconfig未读取/执行。交回service-keys-handoff供主代理独立审阅，并由其执行既有授权的限定Gitea备份。


收尾第一步：service-keys-docs-fixed exit0；service-keys-smoke（ctest --preset debug -L ui-smoke --output-on-failure）exit0，唯一最终同屏双语1/1，1.25s。最终产品/测试已冻结，不再机械重跑已通过检查；仅生成/检查离线指南、结构检查与最终28条范围哈希。后续实际结果补在本节末，主代理复核/备份仍未执行。

收尾实绩：service-keys-guide、service-keys-guide-check均exit0；service-keys-structure exit0，0错误/59历史或外部说明。此前service-keys-integrity已核对28条合并路径、原8条dirty及其他tracked/vendor/生成业务目录保全，暂存0条、根15项。补本段后仅重新生成/检查指南与冻结相同范围哈希，不修改产品或重跑已通过测试；最终哈希清单为service-keys-scope.json，交接/截图/完整映射为service-keys-handoff.md。主代理独立复核和个人Gitea备份尚待其执行，本子任务没有自行提交/推送。

## 40. SSH 密钥、登录账号与设备服务的共享资料界面

日期：2026-11-21。用户批准完整SSH示例并明确要求代理执行、主会话继续讨论；授权文件build/jsonl-workspace/ssh-approved-instructions.md。先核实§39冻结的28条范围及原8条dirty，ssh-baseline exit0写ssh-incremental-baseline.json，保留原ai/model/service-key基线/范围不改。共同原HEAD仍9a021572b27dd4b25aa642de2c1b9bf718753c82；所有四小批仍未提交/备份，子任务不暂存/提交/推送，最终30条范围交主代理独立复核再做已授权限定Gitea备份。

### 生产语义与共享实现

实际SshKey.h/.cpp证实ssh_key只接受简单文件名或keys/简单文件名，经受管keys目录、文件/重解析点/路径边界检查；显式私钥显示/复制才读文本。不能将Host-1理解为能自动读取任意D盘路径。现有产品不解析公钥或计算指纹，因此本轮public_key/user_key_fingerprint仅可选未验证登记，不造crypto/parser或inline私钥存储。新SSH-Key-1/-2以不存在demo_ssh_work_1/demo_ssh_work_2文件演示，不创建文件、不读真实材料。passphrase为独立可选掩码元数据，未声称SSH执行会自动消费它；主私钥仍单一文件来源。持有设备仅资料，不是远程目标，不做密钥传输。

L0_1用原credential实体，六列名称/类型/功能/前置/后续/备注；分组基本、材料、所属/前置、后续、文档、补充、折叠机器。原共享密码内容不改、不重设计；原demo-cred-ssh只加name Existing-SSH-Key-1，原ssh_key demo_id、个人身份/owner、host/username/service和其余字段保持。共享主详情保留原受管私钥文件可用性/显式读取动作；新不存在文件的内容不可读，测试不点私钥内容。文档-N及口令沿用共享新增/移除/Copy/Open/View/显隐、确认/审计/剪贴板清理；可选删除只改草稿，保存仍修订/CAS、取消不落盘。

新2SSH密钥均归Work-Identity-1，holding_device_id Host-1。InfrastructureAccounts仍统一五列，不增加专用SSH表；新增CloudServer-Deploy-1用户名deploy、CloudServer-Admin-1用户名admin、EdgeDevice-Operator-1用户名operator，账号secret-1空。Deploy与Operator原credential_id分别选SSH-Key-1，Admin选SSH-Key-2；Deploy额外additional_credential-1选SSH-Key-2，明确只是补充关联、无顺序/自动尝试/失败回退。原credential_id数据不重命名/清除，不增加同义选用名单。目标设备沿service_id→服务deployed_devices只读派生，不存第二个target_device_id。原Cloud-Account-1继续通过设备managing_account-1管理CloudServer-1，对应讨论的云平台角色，未为示意名CloudProvider-Account-1改原记录。

新demo-service-cloud-ssh（CloudServer-SSH-1）deployment_device-1 CloudServer-1、protocol ssh/port22、device_address_field /network/domain-1，解析demo.example.com；demo-service-edge-ssh（EdgeDevice-SSH-1）部署EdgeDevice-1、选择/network/internal_ip-1，解析192.0.2.40。Edge原network为空，仅加internal_ip-1合成资料，原hostname/其他字段不改；Cloud原地址完全保留，独立服务自己的network/endpoints也不变，不与旧执行端点双写。server_host_fingerprint独立于用户指纹，默认空，未伪造校验值。

小型共享ui.value_fields声明resolved_address的reference/field_from：必须引用同契约已有引用，读取本行明确指定的目标字段；目标唯一且未删除/歧义，字段非秘密/隐藏、字符串才显示，readonly/unpersisted。复用原引用解析器，仅补正向编号模式解析deployment_device-*，实际目标按文件/ID去重；多个不同设备、任一非空引用无效或受限时不随意取首个。没有表达式/链条引擎、脚本或地址推测。源选择字段和目标父对象hidden/secret检查复用同一Restricted函数，移除旧lambda重复。字段投影复制为实际地址，不存第二份host。SSH地址不声明link_fields、不生成HTTP Open，更不执行ssh.exe；设备引用仍可查看原记录。account→key、service→loginaccounts、device→deployedservices均反查真实引用，没有手填used_by。

新增7条全部draft、仅DEMO口令；最终15集合141条（L0_1原密码/原SSH+2新SSH），没有placement/grant/代理路由。原2运行绑定、AI认证/映射及三个已生成业务目录不改。公钥部署、真实SSH连接、远端账号/ACL/helper、平台请求、密钥生成、密码重设计仍未实施；本地关联/墓碑删除不等于撤销远端公钥。

### 聚焦实绩、截图与规模

实际命令/退出码/耗时保存在build/jsonl-workspace/commands.jsonl、ssh-*.log。首次聚焦前按小批预算最多两轮局部失败排查；本批实际无构建/聚焦/strict失败。未跑Release、全量CTest、SkipLive、DPI/语言矩阵或旧service-key88/其他模式；不把历史PASS当新验收。构建包含原dirty核心来源，不声称隔离原HEAD重建。

| 证据 / 命令 | 实际结果 |
|---|---|
| ssh-baseline / ssh-data / ssh-tests | exit0；前密钥范围与原8条保全、批准资料及一个focused模式 |
| ssh-build：cmake --build --preset debug --parallel --target CredLedger cred cred_workspace_contract_tests cred_ui_tests | exit0；仅受影响Debug |
| ssh-strict：cred.exe folder-check --folder examples/creds-demo --strict --json | exit0，0错误/0警告 |
| ssh-focused：cred_workspace_contract_tests.exe --ssh-fields | exit0，111项；掩码/显隐/确认复制、持有设备/原引用查看、关联反查、可选补充密钥增删、文档-N动作、取消字节不变、保存rev2、原快照CAS拒绝、多设备/无效部署/缺失/隐藏/秘密/删除/歧义/非标量投影、非法声明、临时生成2代理/0授权 |
| ssh-capture-build | exit0；只改测试捕捉滚动/窗口位置，因为初图未完整显示端口/地址，不改产品 |
| ssh-final-focused | exit0，115项；同模式补拍材料/地址/关联账号，不新增广泛回归 |
| ssh-review-setup / ssh-integrity | exit0；原HEAD逐原行比较，仅原SSH展示name与Edge编号内网字段新增，精确新ID/映射；30条合并范围，原8条/vendor/生成业务目录保全、暂存0条/根15项 |

实际查看ssh-ui下PNG及其BMP原图：ssh-credentials-main、ssh-key-relations、ssh-key-editor-materials、ssh-key-editor-links、ssh-login-account-main、ssh-login-account-editor、ssh-login-account-editor-keys、ssh-service-address、ssh-service-editor、ssh-service-editor-address。主窗最终1784×1041，编辑器约947×721；主服务截图明确显示ssh/22、选择字段与解析地址demo.example.com，密钥资料图显示唯一文件引用和口令掩码，账号图有派生目标与额外关联操作。初捕捉部分被裁剪，旧同名图已由最终捕捉替换，原命令记录保留；窄列/长值仍会截断，需滚动/查看，不声称全内容同屏或真实桌面/browser/SSH验收。没有打开有效HTTP链接/远端连接，没有生成/读取真实私钥。

完整产品197份24,848物理行、23,368非空；较§39净+29共享行，较共同原HEAD+147。L2共6,274、凭证4,254、权限3,857、代理5,404、Git1,230；入口/规则/偏好/工作区仍计总数。src产品JSONL730及全部示例JSONL、第三方、测试、工具/构建排除。一万行目标未达，不以压行/移动/漏算达标。

STATUS、计划§31、手册、示例README/索引更新；唯一最终同屏双语smoke、离线指南/结构与最终范围冻结在收尾补记。ssh-scope.json将覆盖原HEAD以来AI+模型+服务密钥+SSH30条路径，保留原8条dirty/.gitconfig/vendor/生成业务目录/build在清单外；本地.gitconfig从未读取/执行。主代理独立审阅并执行既有授权的限定备份，子任务没有暂存/提交/推送。


收尾第一步：ssh-docs exit0；ssh-smoke（ctest --preset debug -L ui-smoke --output-on-failure）exit0，唯一最终同屏双语1/1，测试1.23s、总1.25s。产品/测试在最终115项聚焦与此smoke后冻结，不再机械重跑；随后只生成/检查指南、结构和最终30条范围哈希。主代理复核/备份尚待其执行。

收尾实绩：ssh-guide、ssh-guide-check均exit0；ssh-structure exit0，0错误/59历史外部说明。补本段后仅重新生成/检查指南并冻结30条合并路径哈希，产品/测试不再修改或重跑。最终ssh-scope.json对应原HEAD以来四批全部授权路径，ssh-handoff.md含精确数据映射与实图；原8条dirty/vendor/其他tracked/生成业务目录保全，暂存0条、根15项。交主代理独立审阅与执行已授权限定Gitea备份，子任务没有自行提交/推送。

## 41. 独立共享口令与账号服务的实际引用

2026-11-22；用户批准并委派，延续§37–40尚未提交的实现，原HEAD仍9a021572b27dd4b25aa642de2c1b9bf718753c82。子任务不暂存/提交/推送，主代理独立复核后执行既有授权限定备份。原8路径、.gitconfig（未读）、vendor、生成业务目录保全。共享密码本轮只改JSONL契约/教学数据/现有测试和说明，产品源码新增0行。

### 实际实现与单源

L0_1六列、八组共享详情/编辑（基本、口令内容、默认折叠SSH资料、所属/前置、后续、管理文档、备注、折叠机器）。secret保留唯一值；新管理链接-N与文档链接-N复用独立Add/Copy/Open/Delete。复制确认/审计/倒计时、显隐、引用查看、可选草稿移除、取消、revision/CAS均原生产逻辑。SSH空密码行移至独立可折叠口令组，没有新增类型条件渲染；通用编辑仍可展开其他资料，不能声称完全消除无关可选字段。

原demo-cred-shared-password仅name改Shared-Password-1，加function_description、documentation_url-1、note；原owner仍demo-player（Person-1），secret/host/username/state全保留。新增demo-wifi-passphrase-1、demo-archive-passphrase-1为DEMO/draft；新增demo-login-host-maintenance、demo-login-edge-maintenance各credential_id指原共享密码，secret-1空，owner沿原Person-1，目标沿service派生；新增demo-service-host-maintenance部署Host-1、demo-service-office-wifi引用WiFi口令。共6条，15集合147条，其他原行逐对象与增量基线哈希核对。Archive无消费对象，不创建制品模块。管理身份不继承权限；多个同值账号不自动合并；服务引用仅资料不自动注入认证。

主表后续反查账号选用/补充关联、服务credential_id，没有手填列表。新账号有单一来源；现有编辑/运行契约可能允许用户填内联与引用并存，本轮不改优先级/保护验证代码，不宣称全局互斥。账号专用恢复码/PIN/OTP保持原处。删除本地记录不撤销远端密码，移除引用不删目标，无同步、轮换、网络/文件/SSH执行或真实秘密读取。

### 实际命令与退出码

本地证据build/jsonl-workspace/commands.jsonl、shared-passwords-*.log；以下为本次实际结果，非历史PASS。

| 证据名/命令 | 退出码与结果 |
|---|---|
| shared-passwords-baseline：node shared-passwords-baseline.cjs | 0，验证SSH30路径冻结和原8哈希后保存增量基线 |
| shared-passwords-data：node shared-passwords-data.cjs | 0，JSONL契约/6教学记录 |
| shared-passwords-build：cmake --build --preset debug --parallel --target CredLedger cred cred_workspace_contract_tests cred_ui_tests | 0；含原dirty核心代码，不声称隔离HEAD构建 |
| shared-passwords-strict：cred.exe folder-check --folder examples/creds-demo --strict --json | 0，0错误/0警告 |
| shared-passwords-focused：cred_workspace_contract_tests.exe --shared-passwords | 0，56项；初次截取发现管理-1原空字段及视口裁剪 |
| shared-passwords-capture-build / shared-passwords-final-focused | 0/0，仅测试目标；完善管理-2、关系截图及旧SSH标题/数量预期，61项 |
| shared-passwords-smoke：ctest --preset debug -L ui-smoke --output-on-failure | 0，1/1，测试1.29s/总1.30s；本批唯一smoke |
| shared-passwords-capture-final-build / shared-passwords-capture-final-focused | 0/0，恢复窗口尺寸截取修正，仅测试；最终61项；产品/契约未改不重复smoke |
| shared-passwords-review-setup / shared-passwords-integrity | 0/0，旧行重建字节哈希与编辑前基线匹配，30条合并范围、原8/vendor/生成目录保全，暂存0、根15 |

首次普通sandbox调用evidence.cjs写日志EPERM（工具exit1，未形成日志），随后同一限定本地任务显式执行成功0；无自动审查拒绝。聚焦检查无失败，预先声明最多2轮定向失败调查，未用；截图修正事实保留。没有Release/全套CTest/SkipLive/尺寸语言矩阵或浏览器/外部请求。最终模式覆盖掩码/显隐/确认复制、真实账号/服务反查、独立无消费者、目标设备派生、独立链接增删/动作、取消不写、保存rev2/secret不变/目标不改/计算字段不存、过期快照CAS拒绝、临时2代理0授权。

### 截图、规模与边界

实际查看shared-passwords-ui/shared-password-main.png、shared-password-relations.png、shared-password-editor-links.png、standalone-password-main.png，另交付shared-password-consumer.png；BMP同目录。关系与两种链接-2右侧Copy/Delete/Open可见；初始同名截图由修正后覆盖，命令过程保留。主表/窄详情长值截断，需滚动/View；真实桌面、多目标菜单、平台认证未验收。原共享密码的Person-1归属与讨论Work示意不同，是保全原值的明确偏差，不复制密码去凑示意。

完整自有产品197份24,848物理行、23,368非空，本批净增0、较共同原HEAD24,701为+147。L2Common6,274、Credentials4,254、Permissions3,857、Proxy5,404、Git1,230，其余入口/规则/偏好/装配计入；src产品JSONL730及所有JSONL、vendor、tests、tools/build排除。一万行目标未达，未压行/搬移/漏层。最终shared-passwords-scope.json包含全部§37–41的30条路径与哈希，不使用旧21/27/28/30清单误暂存；原8路径和本地配置/build/generated排除。指南/结构/最终范围完成后追加实际结果；主代理复核和备份待执行，不提前宣称成功。

本批指南生成与 --check 均 exit 0；结构检查 exit 0（0 错误／59 历史外部说明）。所有产品源码保持 SSH 批次哈希，最终清单将以完成后的文档/指南哈希冻结；备份仍待主代理复核后执行。

最终 shared-passwords-freeze 首次 exit 1：git diff --check 检出用户手册与demo README末尾新增空行；并非回执/产品行为失败。保留日志，限定一次文档格式修正后重新生成指南与范围冻结，不重跑产品检查。

## 42. 权限关联内容与共享展示资料

2026-11-22；用户批准字段/层级设计并要求子代理实现。延续§37–41全部未提交内容，共同HEAD仍为9a021572b27dd4b25aa642de2c1b9bf718753c82。原8个dirty输入、vendor、实际生成的permissions_management/credential_proxy/git_assistant目录和本地.gitconfig保全；后者未读取/执行。子代理没有暂存、提交或推送，主代理独立审阅并执行既有授权的限定Gitea备份。

### 实际实现

设备JSONL导航、磁盘device-hex分区和同一右侧模板不变。JSONL声明六列AI应用实例、使用身份、可用凭证、允许操作、状态、备注，以及基本/功能、使用关系、凭证/账号/服务、配置模型、约束、时间/签发撤销、备注和折叠机器字段。默认当前有效issue；“显示历史”仍是全部事件，不把撤销issue与revoke合并。有效只是生命周期，不保证任意请求通过授权、资源修订、操作或模型约束。

应用关联严格按AI主体、设备、run三项，展示全部唯一匹配配置，保留多个匹配说明，缺失不猜测，不从owner/parent继承。draft关联明确为资料，不声称已签发/运行。模型服务沿原model_id引用，包括临时夹具中的DeepSeek/Kimi；已有GPT、Opus/Sonnet、Gemini、Grok、Qwen、GLM、Codestral等目录不另建provider注册表，也不承诺应用兼容。共享引用保护隐藏/秘密标签、删除及歧义目标；权限页不读取凭证秘密。View经实际来源快照进入选定凭证目录，Back恢复原设备分区，拒绝未选定目录。

原动作词表及授权边界保持：read_metadata/metadata_fields；use_credential或proxy_exec/operation_ids，可收窄实际请求模型ID/resource_revision；AI read_secret默认拒绝，modify_grant仅可信管理入口。动作的人类说明改用同一PermissionActionsText，移除PermissionDialog重复映射。约束逐行草稿复用FieldDialog的添加/复制/删除，确认后只更新原operation_ids/models数组；取消原数组不动。主Add/Edit/Revoke仍走原预览、人工确认、重验、追加流程，本批未重写授权或执行器。

严格grant正文仅有原note:string，主代理审阅并批准独立的非权威presentation/GrantNotes.jsonl+folder-contract.jsonl。记录id为grant ID，只保存note-N/documentation_url-N；原note只读，不向constraints或事件塞展示字段。首次明确保存才创建目录，取消不创建/不改字节。复用普通实体修订与CAS；strict_revisions是现有配置字段式约束，不适用实体identity，故没有启用该配置选项，也没有修改保护解析器。已有append_update修订/CAS保持。grant_files本来只枚举直接子文件，presentation不参与授权事件计数；资料损坏只警告，不改变真实grant有效性。实际examples业务目录未创建presentation或有效demo授权，不改原runtime绑定凑匹配。

### 实际命令与失败记录

证据位于build/jsonl-workspace/commands.jsonl和permissions-relations-*.log，非历史PASS。首次node -e基线命令因PowerShell引号丢失exit1，未修改产品；改用本地脚本后baseline/extra-baseline/contract系列均exit0。原冻结清单不覆盖，增量基线独立保存。

| 实际命令/证据名 | 退出码与结果 |
|---|---|
| permissions-relations-build：cmake --build --preset debug --parallel --target CredLedger cred_workspace_contract_tests cred_ui_tests | 1，后台Result只读访问传给可变代理投影；改用可变解引用 |
| build-fix / focused-build / test-build-fix | 0 / 1 / 0；第二项仅新测试使用私有kRecordSave未声明，修正现有共享按钮查找 |
| focused / focused-retry / focused-diagnostic | 1 / 3 / 4294967295；旧Demo Hermes预期、测试空设备.front断言，诊断进程按本次PID终止 |
| partition-focused / owner-focused / row-focused | 3221225477 / 1 / 1；共享RecordDialog包装要求文件夹页面句柄，改直接用FieldDialog；随后测试持有重建后旧字段句柄，误改动作标签的失败也保留 |
| handles-focused / notes-focused | 1 / 4294967295；不适用实体的strict_revisions导致重读失败；修正后嵌套编辑器测试只查顶层窗口，按本次PID终止等待 |
| nested-focused / navigation-focused | 1 / 0；跨工作区会重建共享页面，测试改用当前句柄；后者90项通过 |
| final-build：相同受影响Debug目标 / final-focused：cred_workspace_contract_tests.exe --permissions-ui | 0 / 0，95项；scope窗口增宽保证嵌套共享编辑右侧动作可见，含此实际产品调整 |
| permissions-relations-smoke：ctest --preset debug -L ui-smoke --output-on-failure | 0，本批唯一同屏双语1/1，测试与总时间1.30s |
| capture-build / capture-focused / capture-focus-build / capture-focus-final | 0 / 1 / 0 / 0；仅测试放大备注截图，旧焦点断言间歇失败；每轮先明确设置测试焦点后95项通过；产品未改不重复smoke |
| permissions-relations-integrity：node permissions-relations-review.cjs | 0，完整43路径、原8/vendor/out-of-scope/实际生成目录保全，暂存0、根15 |

原先预告最多两轮调查不足以完成本次新界面链路，实际针对以上具体新诊断继续限定修复，未隐瞒超预算，也未扩展全套/Release/SkipLive/语言尺寸矩阵。最后95项覆盖多匹配/错run、隐藏秘密标签、当前/全部事件、原可信工具选中、无变化刷新不重建、补充资料新增/复制/删除/取消/保存/重开、普通更新及过期CAS拒写、坏资料不影响grant、约束逐行草稿取消/应用且原数组单存、真实凭证View/Back及未选目录拒绝。没有新增签发/revoke语义，不将本次浏览回归说成新的live签发验收。构建包含原dirty核心，不是隔离HEAD。

### 截图、规模与未验证项

实际查看permissions-relations-ui的effective、model-relations、constraint-rows、notes-editor PNG（同目录BMP）。主窗口1784×1041；模型关联页明确资料配置、有效/过期/待生效/撤销事件；约束编辑1024宽时Copy/Delete完整。备注初始自动小窗需滚动，最后测试只放大截取；长双语名称与多个模型仍可能在窄单行中截断，使用复制/View选择，不声称全内容同屏。未启动浏览器、provider、远程SSH、代理或真实client-home操作，真实桌面、多屏/live仍未验收。

完整自有产品197份24,977物理行／23,497非空；本轮较24,848净+129，较共同原HEAD24,701净+276。L2Common6,274、Credentials4,263、Permissions3,970、Proxy5,404、Git1,230；入口1,733、规则945、偏好153、装配1,005全部计入。src产品JSONL750及全部JSONL、第三方、测试、tools/build排除。一万行目标未达，不以移动/压行/漏层达标。STATUS、计划§33、手册及真实深度索引更新；离线指南生成/检查、结构与最后43路径哈希在最终冻结后补记。备份由主代理审阅后执行，子代理不提前宣称成功。

收尾实际permissions-relations-guide、guide-check、structure全部exit0；结构0错误/59历史外部说明。已查看放大后的备注截图，note-1、文档-2及新增空文档-3的Copy/Delete/Open、独立Add和保存/取消完整；截图中的空-3为取消草稿，未保存。产品在final-build/final-focused/唯一smoke后未改，仅测试截图窗口与焦点初始化修正，最后capture-focus-final仍95项exit0，不重复产品测试。最后一次仅重新生成/检查本段指南与43路径哈希冻结，交主代理独立审阅和既有授权限定备份。

## 43. 主表格列宽稳定、字段对齐与补做限定备份

2026-11-22；原HEAD 9a021572b27dd4b25aa642de2c1b9bf718753c82。用户明确纠正：左右晃动的是主显示表格各列，不是详情区；并明确要求补做此前遗漏的私有Gitea提交备份。本节收录§37–42已完成批次及本次修复，保留历史失败和未备份记录，不把历史PASS改写为当前结果。

### 实际修复与字段含义

共享FolderUi.cpp的AutoSizeColumns原来在每次布局先应用自然宽度，再应用压缩适配宽度；原实现聚焦复现L0_2重复布局14次实际宽度变化。现在先在内存算好最终宽度，只在真实改变时设置列宽，批量更新期间暂停重绘后统一失效。不改详情宽度、不加timer/隐藏等待或固定宽度。19项聚焦覆盖L0_2→L0_1→L0_2、视口适配、同尺寸布局与选中/焦点保留，重复列宽变化均0。此为合成交互证据，用户真实桌面主观复核仍待进行。

字段代理仅修改examples/creds-demo/folder-contract.jsonl：15集合公共名称/说明/备注/标签及机器标签统一；owner明确所属身份，person子节点明确直接下级，AI应用实例/下级实例不混作账号或继承权限。凭证位置新增五列credential/device/state/last_seen/note和真实引用，秘密仍掩码，机器组折叠，字段不重复分组。应用实例原八列键顺序不动，subsequent_associations保留原model引用但人类标题改为模型服务关联；prerequisites用既有summary_fields汇总AI和应用定义，移除旧同名引用，设备/模型已有独立列，不编造下游。17个非契约示例文件字节不变；无新增数据/运行字段、双写关系或产品字段框架。

### 本次实际验证与保留失败

证据位于build/jsonl-workspace/commands.jsonl、layout-stability-*.log、alignment-*.log及field-alignment-baseline；本地证据不提交。最后仅对既有测试标签和两条过时断言作整合，不扩展全量/Release/SkipLive/尺寸语言矩阵。

| 实际命令／证据名 | 退出码与结果 |
|---|---|
| layout-stability-column-before：cred_workspace_contract_tests.exe --layout-stability | 1，原L0_2发生14次宽度变化，确定性复现；前置测试构建0 |
| layout-stability-after-build / after / switch-build / switch | 0/0/0/0，受影响Debug与19项；最终switch三个样本均0变化 |
| cred.exe folder-check --folder examples/creds-demo --strict --json | 0，0 errors／0 warnings，契约对齐后实际执行一次 |
| alignment-final-build：cmake --build --preset debug --parallel --target CredLedger cred_workspace_contract_tests cred_ui_tests | 0，包含原dirty核心，不是隔离HEAD构建 |
| alignment-device-fields / device-build-fix / device-fix | 1/0/1，旧Host仅Gitea断言及随后Cloud固定服务数量断言过时；已批准新增服务仍保留 |
| alignment-device-build-fix2 / device-fix2 | 0/0，两轮限定修正后60项；检查目标真实关联、重复引用只出现一次且其他服务不丢失，不再假定服务总数 |
| alignment-person：cred_workspace_contract_tests.exe --person-fields | 0，48项，直接下级标签与真实关系 |
| alignment-layout-final：cred_workspace_contract_tests.exe --layout-stability | 0，最终合并重建后19项，三个样本重复列宽变化0 |
| alignment-bilingual-smoke：ctest --preset debug -L ui-smoke --output-on-failure | 0，本批唯一最终同屏双语smoke 1/1、1.25s |
| alignment-backup-review：node current-backup-review.cjs | 0，43已完成路径/5未完成代理路径/8保护路径明确隔离，根15，vendor及实际生成目录哈希保全 |
| alignment-gitea-preflight：git ls-remote --heads origin refs/heads/fix/round29-gateway-security-20261115 | 0，远端仍9a021572，与开始HEAD相同 |

环境偏差如实保留：字段快照普通sandbox mkdir EPERM后限定执行成功；布局代理本地交接写入/PowerShell引号、缺少Python等工具失败只涉及证据，最终生产/验证使用可用工具完成。布局最初误探详情，未保留无关生产修改。设备断言两轮修正均只改测试，没有为旧假设删除已批准示例。没有自动审批拒绝，没有真实provider/SSH/client-home/安装配置修改。

### 规模、范围与未完成项

当前完整工作树自有产品198文件、25,049物理行／23,566非空，含未完成代理Node阶段及原用户改动；产品JSONL750行单列排除，第三方/所有JSONL/tests/tools/build均不计预算。少于一万行仍未达，不以漏层、移动或压行掩盖。此次可提交快照197文件24,955物理行／23,476非空：对43批准路径取当前内容，其余取原HEAD，故明确排除原用户脏改动与5个未完成代理文件；它不是完整工作树总量。字段对齐新增产品逻辑0，布局只有共享列宽应用修复。

本次明确排除代理Gateway/GatewayPreparation/GatewaySnapshot/GatewayReferences及gateway_reference_tests五路径：Node独立验证虽已通过，但C++校验/编辑和UI尚未接通，不能称端到端交付。原8保护路径、根.gitconfig（未读/未执行）、本地build/config/credentials、实际examples三个生成业务目录和vendor不提交；不是工作区清理。43路径清单与SHA256保存在current-backup-scope.json，暂存必须逐条显式路径并与审阅清单一致。备份正常commit/push到现有分支，无force/merge/deploy；下段补记实际结果。真实桌面/多屏/live仍未验收。

收尾alignment-guide与alignment-guide-check均exit0。alignment-structure exit1：2个INDEX_INVENTORY错误，分别是尚未交付且排除备份的GatewayReferences.mjs和gateway_reference_tests.mjs未登记；另有59条历史/外部说明。没有缩小检查范围或为未完成代码修改索引凑PASS，本次工作树结构检查仍失败；代理整合时需同步两处索引。本次43路径交付和Gitea备份成功与该未完成工作树检查分开记录。

### 已补做的私有 Gitea 备份

43路径经alignment-prestage-review和alignment-stage验证退出0，暂存清单精确相等，git diff --cached --check退出0。alignment-commit首次exit1：仓库pre-commit的url-userinfo规则命中workspace_contract_tests.cpp:359的虚构拒绝用例；已核实该字符串只用于断言带userinfo的URL不能获得Open动作，不含真实凭证。scripts/dev/git-hooks/pre-commit明确允许确认误报后临时使用--no-verify，因此alignment-commit-reviewed-fixture采用该方式，exit0；未修改/卸载钩子或本机Git配置，其他待提交文件已完成范围/内容审阅。

实现备份提交：`002e364b939d7c81173fd62598e24377eac00561`，43 files changed。alignment-push执行`git push origin HEAD:refs/heads/fix/round29-gateway-security-20261115`退出0；alignment-remote-verify读取远端同一完整哈希，exit0。地址为现有私有Gitea `http://192.0.2.14:3000/player/cred-ledger.git`，无force、merge、部署或发布。随后仅补充本节实际备份事实、STATUS及对应离线指南，正常文档提交同步；该补记提交的最终哈希以Git日志/远端为准，避免文档自引用哈希循环。备份成功不代表未完成代理或结构检查已通过。

## 44. 统一记录字段与契约编辑机制

2026-11-22；基线HEAD `f21b996fc33667dc1cfdb51d60c34fda712b6222`，分支fix/round29-gateway-security-20261115。用户批准将统一深入到少量机器必要字段、稳定ID与人类昵称分离、自由记录/字段及契约映射。延续原共享主表/详情/二级编辑布局，未增加类别专用页面或新业务框架。

### 实际实现与契约

- FolderModel/Projection共用`required_fields`、必填判断、保存校验、字段删除/新增规则与自定义列投影。键自动必填，false/0有效，缺失/null/空字符串拒绝；新增/更新沿原追加修订/CAS，删除/恢复语义保留。只读/隐藏编号模式沿共享匹配。
- FieldDialog提供同一“添加字段”入口，支持字符串、数值、布尔、对象、数组、null；复用复制/删除/分组/保存/取消。空/null/false/0保持类型；取消不写入。必填、键、协议只读字段和隐藏字段不可删除，重复组也检查每个成员，避免借删除尾字段抹掉受保护成员。
- RecordDialog新建草稿按`ui.id_generator:random_hex_32`生成一次32字节随机ID，显示为64位十六进制；已有ID保持，人类昵称可改。生成器只作用于GUI草稿，未新增CLI隐式生成。位置集合保留原语义ID。
- 直接引用的Choose复用既有安全引用解析及选择器，按昵称/文件/ID选择并保存目标ID；昵称修改后引用解析当前名称。反查、摘要仍来自契约，不写反向列表。`ui.detail_omit_fields`仅接受非必填派生字段，主表摘要保留，详情减少重复。
- 15集合声明`required_fields:[id,v,entity,state]`、`custom_fields/append_columns`；14集合启用生成器。共同名称改为Nickname/Internal ID，归属/使用方/补充信息分组一致。16个示例数据/密钥文件字节不变，README补充说明；原运行字段、秘密和稳定ID不重写。字段列随当前记录中的自定义键追加，已删除且仅历史存在的键不继续追加。

机器规则与人类展示共用一套投影和编辑，并不表示任意业务键已可互换。授权、代理、Git仍有现有运行协议必要字段；本轮没有引入通用授权引擎或将其全部迁移。自定义字段不自动具备秘密或执行语义，秘密字段须先在契约声明。完整配置和示例在[示例说明](../../examples/creds-demo/README.md#统一记录编辑与契约映射)，用户手册§3.1同步。计划§35记录最终范围。

### 聚焦验证与保留失败

证据位于本地build/jsonl-workspace/commands.jsonl、round2-*.log；未提交本地构建/证据。实际构建包含原dirty核心，并非隔离HEAD。没有运行全量、Release、正式SkipLive或语言/DPI矩阵。

| 实际命令／证据名 | 退出码与事实 |
|---|---|
| round2-first-build / editor-build | 0/0；受影响Debug目标CredLedger、cred、cred_tests、cred_workspace_contract_tests、cred_ui_tests |
| round2-core-policy：cred_tests.exe --field-policy | 1；新测试漏计当前存在的空字符串自定义列，修正预期保留该列 |
| round2-test-fix-build / core-policy-fix | 0/0；核心策略覆盖契约拒绝、必填false/0、CAS优先、删除/恢复、字段投影和快照策略 |
| round2-generic-editor | 3221225477；测试误将应用窗口传给要求folder page的包装函数；修正测试owner |
| round2-generic-editor-fix | 4294967295；测试只找顶层窗口，未找到嵌套子编辑器，按明确合成PID38692终止等待，约64.8s |
| round2-nested-test-build / generic-editor-fix2 | 0/0；改为父窗口内查找，44项通过 |
| round2-protected-tuple-build | 0；审阅发现重复字段组可间接删除隐藏/只读成员，补齐共享保护后重建上述5个Debug目标 |
| round2-protected-tuple-editor：cred_workspace_contract_tests.exe --generic-editor | 0，47项，含隐藏成员重复组保护、一次生成ID、选择真实ID、7组自定义值、复制/删除、取消字节不变、保存修订和昵称更新 |
| round2-demo-strict：cred.exe folder-check --folder examples/creds-demo --strict --json | 0，0 errors/0 warnings |
| round2-bilingual-smoke：ctest --preset debug -L ui-smoke --output-on-failure | 0，本轮唯一最终同屏双语1/1，1.31s |
| round2-metrics：node scripts/dev/source-metrics.mjs --features --all-owned | 0，完整当前工作树统计见下 |

测试修复按预告的两轮调查完成；随后基于代码审阅发现具体字段组保护缺口，增加一次该行为的定向修复和复查，未盲目扩大套件。另一次只读Node -e元数据检查因PowerShell传参引号失败，改用本地CJS检查脚本；图片转换后的rg无匹配返回1不代表产品失败。无自动审批拒绝，不触及真实凭证/provider/安装状态。

### 设计审阅、规模与交付边界

已查看round2-ui/generic-jsonl-editor.png，实际示例含Nickname/Target/Internal ID、统一动作、自定义字段和保存/取消。当前窗口高度内超出行通过滚动查看，不声称全部字段同屏或真实桌面已验收。新能力只扩展共享渲染/编辑和契约规则，不切换UI库。

完整工作树自有产品198文件，25,208物理行／23,716非空，本轮较25,049净增159。按层计：L0入口1,733，L1规则945，L2共享6,428，凭证4,277，权限3,970，代理5,467，Git1,230，偏好153，装配1,005，全部计入。产品JSONL另列排除；第三方、全部JSONL、tests、tools/build不计预算。一万行目标未达，本轮是统一编辑能力补齐，不将净增宣称为代码收缩。

原8路径和未完成代理5路径按round2-baseline精确哈希保护；vendor、示例数据/密钥和已有生成工作区保全，根实际15项，.gitconfig未读/未执行。未完成代理端到端和其两处索引登记仍不在本轮，真实桌面/live保持未验收。前次授权备份已在§43完成，本轮不自动另做提交/推送，工作区结果留供设计审阅。

收尾round2-guide与round2-guide-check均exit0。round2-structure仍exit1：仅既有2个INDEX_INVENTORY错误（GatewayReferences.mjs、gateway_reference_tests.mjs），另59条历史/外部说明；未缩小扫描范围或更改冻结代码。round2-integrity exit0：本轮18路径，13保护路径、vendor和其余已跟踪文件哈希保全；42个既有生成工作区文件按先前快照保全，根15项、暂存0。文档补记后只重新生成/检查指南及冻结范围，不重复已通过的产品测试。

## 45. 移除重复工作区入口与统一主表公共列

2026-11-22；延续§44未提交工作树，HEAD仍为f21b996fc33667dc1cfdb51d60c34fda712b6222。用户要求删除左栏Workspace并统一右侧主表缺失列，随后明确选择“公共列统一，保留必要专有列”。

左栏移除Workspace导航项和绘制标题，概览后直接列真实JSONL。同步更正选中/点击的索引偏移（文件由+2变为+1）、返回行为，列表上移利用原空位；四核心按钮及返回样式保留。用户设置不是核心功能，不额外制造概览入口。

15集合及权限/代理/Git共同使用“名称｜功能说明｜前置依赖｜后续关联｜专有列｜状态｜备注”的表头语义。普通集合通过folder-contract中的columns/column_labels/summary_fields/references声明顺序与真实引用；专有列保留账号登录名、凭证类型、IP/域名、应用/模型、最近确认等。账号补齐说明/备注及前后摘要，其他集合补齐状态和共同列。位置以凭证引用作名称、应用定义以宿主作前置列，其存储键没有被无意义改名。

权限前置为使用身份和执行设备，后续为被引用资源，是否当前可用仍由独立可用凭证/授权状态列表达；代理前置为使用身份和执行设备，后续为绑定凭证；Git前置为绑定凭证和设备，后续为单仓库路径，全局范围另列。后三者的摘要只在现有投影内计算，不写回JSONL/授权事件。功能说明/备注没有真实值时留空，不改写业务资料。Git新增展示状态只区分配置完整、待补齐与历史，不声称真实Git已应用；删除仍优先显示删除状态。

用户可继续添加自定义列。发现原服务记录的supply_source等未声明字段会追加在备注后，新增可选契约`ui.append_columns_before`指向已声明列；本例设state，保持专有/自定义字段在状态/备注之前。原不声明者保持追加行为，parser拒绝非字符串或不存在的锚点。补充服务供应来源/部署位置标签。Proxy/Git复用既有fit_columns，全部共用现有测量/最终宽度应用机制；没有新timer、专用表格或UI库。

### 当前验证与失败

本轮证据为build/jsonl-workspace/round3-*.log和commands.jsonl，截图在round3-ui；均属本地生成物。只构建受影响Debug、执行现有聚焦模式及一次最终同屏双语smoke，不跑全量、Release、SkipLive或DPI矩阵。

| 实际命令／证据名 | 退出码与事实 |
|---|---|
| round3-strict：cred.exe folder-check --folder examples/creds-demo --strict --json | 0，初版公共列契约0错0警告 |
| round3-build：cmake --build --preset debug --parallel --target CredLedger cred_workspace_contract_tests cred_ui_tests | 0，资产变化使CMake正常重新配置 |
| round3-layout-columns：cred_workspace_contract_tests.exe --layout-stability | 1，第75项公共末尾列失败，三个原列宽样本重复变化均0 |
| round3-heading-diagnostic-build / heading-diagnostic | 0/1，限定两轮排查中的首轮增加诊断，确定L2-Services index9为supply_source，非误报或删除字段解决 |
| round3-anchor-build | 0，新增契约锚点后构建CredLedger、cred、cred_tests、cred_workspace_contract_tests、cred_ui_tests |
| round3-anchor-layout | 0，第二轮165项通过；全部15集合和四功能公共表头/概览/文件索引/返回及原列宽稳定 |
| round3-field-policy：cred_tests.exe --field-policy | 0，锚点插入顺序及无效值拒绝加入现有字段策略覆盖 |
| round3-anchor-strict | 0，锚点后真实示例0错0警告 |
| round3-fit-build / final-layout | 0/0，截图发现Proxy/Git自然列宽导致公共尾列需横滚，复用fit_columns后定向构建及189项最终检查；增加非空截图和对应表头复核 |
| round3-bilingual-smoke：ctest --preset debug -L ui-smoke --output-on-failure | 0，本轮唯一同屏双语1/1，测试1.34s、总1.35s |
| round3-metrics：node scripts/dev/source-metrics.mjs --features --all-owned | 0，完整产品198文件25,221物理／23,729非空，较§44净+13 |
| round3-integrity：node round3-review.cjs | 0，合并§44后27批准路径、13保护路径、42生成文件保全，暂存0、根15 |

两轮限定排查如实保留失败，随后仅因截图发现具体适配差异补做复用修复和最终检查。测试里的旧表头字面预期及导航偏移按已批准列序更新，其余专用字段模式没有全部重跑，不称为全套通过。初始rg在PowerShell中使用路径通配符以及猜测文件名产生读取错误，后改用目录加glob/实际路径；未因此扩大读取范围。无自动审批拒绝。

### 审阅、数据与剩余边界

已查看common-columns-f1/f2/f3的PNG，Workspace已移除，概览与文件顺序清楚；代理非空行保留监听地址、使用身份/凭证和未查询状态，Git保留作用范围/仓库/地址。自适应使共同尾列可见；约950像素截图中长双语表头/内容仍可能省略，详情可查看复制，未把截图说成真实桌面主观验收。没有新增说明值、签发授权、启动代理、应用Git或访问provider。

完整产品分层：入口1,733，规则945，共享6,429，凭证4,277，权限3,974，代理5,471，Git1,236，偏好153，装配1,003，全部计入25,221；打包产品JSONL767行另列排除，其他JSONL、第三方、tests/tools/build同样排除，一万行目标未达。16个示例数据/密钥文件、原运行记录和原13保护路径未变；实际生成的三个业务目录42文件按旧快照保全，.gitconfig未读/未执行，vendor与其余范围外文件保全。

STATUS、计划§36、用户手册、示例说明同步。本轮未提交/推送；前次§43私有Gitea备份保持原事实。真实桌面/live及冻结代理端到端仍开放；指南与结构检查按当前工作树收尾单列，不引用旧PASS。

收尾round3-guide/guide-check均exit0；round3-structure exit1，仍为冻结代理GatewayReferences.mjs及gateway_reference_tests.mjs两项INDEX_INVENTORY，另59历史/外部说明，没有新增本轮链接/索引错误或缩小扫描。round3-final-integrity exit0，27路径含§44未提交成果、13保护路径/42生成文件哈希不变、暂存0、根15。补记本段后仅重生成指南、检查漂移和冻结清单。

## 46. 类型驱动详情与滚动重绘

### 用户要求与实际设计

本轮要求凭证管理主表补类型／类别、详情按类型配置，并明确派代理修复详情与二级编辑滚动。用户随后强调快速迭代，构建和必要检查由代理并行，避免等待全量测试。实际复用三个现有代理：分别修复详情滚动、二级编辑滚动、共享类型投影；完成后并行执行小范围验证、文档收尾。只在真实不同的布局上声明类型，不增加十五份专用编辑器。

十五集合在后续关联后复用原kind/category/usage_form/service_source作为类型／类别列；凭证位置没有独立类型，以原只读entity=placement标明记录类别，不假装这是关联凭证类型。执行实例复用使用形式，不把授权profile当展示开关。数据记录、秘密和稳定ID不改。

新增可选`ui.type_view`，由selector原字段查variants；每项只允许label和已有groups引用。全部variants引用的组是类型专属组，其余共用。L0_1实际配置password/passphrase→password，ssh_key→materials。其他类型的已有字段保留在默认折叠组，未知/缺失类型回退全部组；未知自定义字段，包括空值，继续保留。原required/secret/readonly/hidden/auth仍决定保存与运行行为，variants不能覆盖它们。

共享投影按当前行推导详情，避免把同文件其他行的字段一起铺开。编辑器保留完整字段元数据、控件与draft，选择类型用契约人类标签，存储仍是原英文值；也可自由输入，失焦后重排分组，不逐字符重建。切换不清值、不改ID、不自动保存；只有显式保存走原修订/CAS。

### 两处滚动实现

详情取消每次滚动的同步UPDATENOW，先确定滚动条后按最终宽度布局；相同矩形/显隐不重复设置，边界滚动直接返回，避免嵌套尺寸布局。二级编辑纯滚动复用测量结果，子窗口位置合并提交，汇总旧/新损伤区后异步重绘；长标签只在裁剪变化时更新区域。没有定时延迟、动画或新框架。类型分组重排保留字段控件及未保存值。

以上是实际实现说明，不能替代真实桌面主观体验。聚焦绘制检查使用正常WM_PAINT截图与随后完整失效参考帧对比，不以强制PrintWindow重绘掩盖残影；所有资料来自临时虚构副本，无真实provider或配置应用。

### 当前命令与边界

证据位于本地`build/jsonl-workspace/round4-*.log`及`commands.jsonl`，不把旧PASS当当前结果。受影响Debug构建、字段策略与一次滚动检查由同一代理收尾，只跑一次最终同屏双语smoke，不跑Release、全量、SkipLive或DPI矩阵。

| 实际命令／证据 | 退出码与事实 |
|---|---|
| round4-build：cmake --build --preset debug --parallel --target CredLedger cred cred_tests cred_workspace_contract_tests cred_ui_tests | 0，初次受影响构建 |
| round4-strict / strict-fixed：cred.exe folder-check --folder examples/creds-demo --strict --json | 1 / 0；本地更新脚本重复执行使placement分组出现重复entity，改为幂等后0错0警告。只修合成契约，失败保留 |
| round4-field-policy-initial / field-policy：cred_tests.exe --field-policy | 0 / 0；最终涵盖类型切换分组、其他类型实值/空值保留、当前行字段、未知类型回退及无效配置拒绝 |
| round4-final-build：cmake --build --preset debug --target CredLedger cred_tests cred_workspace_contract_tests cred_ui_tests --parallel | 0，类型选择入口与聚焦检查接入后定向构建 |
| round4-metrics：node scripts/dev/source-metrics.mjs --features --all-owned | 0，198文件25,366物理／23,872非空，较§45净+145；测试、工具、JSONL、第三方排除，一万行目标仍未达 |
| round4-pre-doc-integrity：node round4-review.cjs | 0，合并此前未提交成果共30路径；13保护路径和42生成业务文件哈希保全、暂存0、根15 |
| round4-structure：node scripts/checks/structure-check.mjs | 1，文档写入中2个guide漂移及原2项冻结代理INDEX_INVENTORY；指南收尾后另记 |

普通sandbox中Node配置写入与Copy-Item本地快照报EPERM/访问拒绝，未产生部分目标；在授权工作区范围内升级同样操作成功，无自动审批拒绝。未读取/执行.gitconfig、未修改真实home/helper/ACL、未暂存、提交、推送或发布；前次限定Gitea备份保持原历史事实，未冒充本轮备份。原十三保护路径（含未完成Node五路径）继续冻结；该代理端到端工作未据此完成。

### 最终聚焦收尾与未验证项

`round4-folder-scroll`专项进程PID40716没有产生窗口、临时夹或预览帧，CPU停在0.078125s，单线程等待；限定诊断后仅停止本轮PID，实际exit4294967295、161,810ms，空日志保留。未确定原因，不能据此归因为产品滚动错误或声明残影已消除。遵从用户缩短迭代要求，没有为这个新增探针继续多轮重跑；逐帧重绘、滚动手感和类型切换的真实桌面体验仍留待复核。源码已编译与审阅，核心投影断言通过。

`round4-final-ui-smoke`实际只运行一次：`ctest --preset debug -L ui-smoke --output-on-failure`，exit0、1/1、测试1.34s（命令1,364ms）。该通过不替代未完成的滚动专项。初次构建、加入类型选择控件后的最终构建均exit0；未跑全量测试、Release、SkipLive、尺寸/DPI矩阵，也不重复历史专用UI模式。代理验证交接明确区分构建/字段通过与绘制未验证。

`round4-guide/guide-check`均exit0，已按新类型说明、计划§37、STATUS和本回执更新离线指南；最终文字补记后只重生成指南、检查漂移和范围冻结，不触发产品测试。原结构两项冻结代理INDEX_INVENTORY继续开放，不缩小扫描或改保护输入消除报错。合并此前未提交成果的30路径由round4-review维护；原13保护路径、42生成业务文件、根15与暂存0保全。详细用户配置见[类型与当前记录详情](../../examples/creds-demo/README.md#类型与当前记录详情)。

## 47. 四核心功能共享类型主表与契约分组

### 范围与真实复用

用户批准以凭证管理主表为基准推广四功能，并要求代理足够即可、不扩大测试周期。本轮复用原三个代理，分配权限、代理、Git互不重叠的投影和资产；主代理整合共享模块，代理完成后接手短范围验证和文档。没有新增页面渲染器、独立编辑模板、运行后端或授权维度。

FolderUi删除另三个功能的固定主列覆盖，四页统一调用`derive_table_fields`，实际列由`folder-contract.jsonl`的`ui.columns`决定。公共语义为名称／功能说明／前置依赖／后续关联／类型或类别／必要专有列／状态／备注。全部详情使用当前行字段和同一组选择逻辑；普通记录二级编辑器继续同一FieldDialog。授权事件保持只读，签发／续期／撤销、代理启停、Git预览／应用仍调用原生产处理函数。

`WorkspaceFolderViewContract`合并展示默认：源文件显式声明columns时保留本地UI与标签；未声明时读取对应功能打包folder-contract的展示默认，本地已声明其他UI设置仍优先，字段标签可覆盖。保留真实defaults、稳定键、必填项和原安全约束，补充默认隐藏／秘密／只读限制。默认快照以线程安全的静态初始化只读，后台刷新不并发修改缓存。权限允许本地definition展示契约为设备分区提供布局，分区显式声明仍优先。没有为了升级展示重写实际业务目录或创建数据镜像。

| 页面 | 类型来源与分组 | 专有内容和关系 |
|---|---|---|
| 凭证管理 | 继续复用原kind/category等；密码／口令与SSH由已实现type_view选择 | 账号、设备、服务等必要专有字段保留 |
| 权限管理 | readonly投影permission_type精确来自事件subject_type，ai／human选择对应身份分组 | 凭证、操作、约束、有效期共用；不把展示字段写入grant |
| 凭证代理 | readonly投影proxy_type只汇总当前设备routes中真实mode；没有不同组需求，不造空variant | 监听、运行状态；凭证归前置，后续仅由明确binding_id关联应用实例 |
| Git助手 | 原global布尔值true／false选择布局，主列git_scope显示人类名称 | 全局不铺空仓库组；原repo已有值仍在折叠组保留。配置状态不冒充实际安装状态 |

Git基础组显示原global可编辑选择，不同时展开一个重复派生类型字段；模型扩展仅增加布尔类型匹配，不把字符串“true”冒充布尔值。未知／缺失原类型回退原全部分组。代理routes仍整体秘密，使用身份／凭证／应用实例以真实ID数组保留在只读内存投影，共享引用解析器支持这些数组，主表与详情均用选定凭证来源目录解析名称、Copy/View。没有绑定的路由不推断使用方。字符串数组显示为分号分隔，复制保留原值；复杂JSON保持原表示。

记录编辑入口明确传递所属功能，从同一默认呈现契约取得分组；保存回调仍接收完整真实draft。引用选择查询选定凭证目录，不误查代理／Git配置目录。原运行配置和外部provider没有变更。

### 本轮实际验证

证据在本地`build/jsonl-workspace/round5-*.log`、`commands.jsonl`及代理handoff。仅构建受影响Debug；新增一个短的内存契约／投影检查，复用一次布局模式和唯一最终双语smoke，不跑全套、Release、SkipLive、滚动探针或尺寸矩阵。

| 证据名／实际命令 | 结果 |
|---|---|
| round5-build / final-build：cmake --build --preset debug --parallel --target CredLedger cred_tests cred_workspace_contract_tests cred_ui_tests | 均exit0，分别16,375ms／10,875ms；后一次因共享引用来源、类型选择器及资产整合更新 |
| round5-integration-build：cmake --build --preset debug --parallel --target CredLedger cred_workspace_contract_tests cred_ui_tests | exit0，8,647ms，加入真实ID数组解析后最后产品构建 |
| round5-core-type-views：cred_workspace_contract_tests.exe --core-type-views | exit0，54项，1,620ms。真实默认／本地契约优先级、原安全/默认保留、三功能生产投影、AI/人员与布尔分组、真实引用方向及原事件/config不变 |
| round5-layout：cred_workspace_contract_tests.exe --layout-stability | exit1，3,914ms；前三样本重复列宽变化均0，第20项焦点／选中／同尺寸断言失败；保留日志，限一次诊断 |
| round5-metrics：node scripts/dev/source-metrics.mjs --features --all-owned | exit0，完整产品198文件25,406物理／23,912非空；较§46净+40，JSONL/第三方/tests/tools/build排除，一万行目标未达 |
| round5-pre-doc-integrity：node round5-review.cjs | exit0，37条合并未提交路径，原13保护路径、42生成业务文件保全；根15、暂存0 |

布局诊断把“取得table焦点”与“布局保持已有焦点”分开记录，保留前后真实focus、选中和列宽计数；环境无法取得焦点时显式报告，不能借此声称真实桌面焦点通过。只允许这一次定向重建／重跑，最终结果收尾补记。历史精确列数字面测试未全部重跑，不声称完整旧UI套件通过。

STATUS、计划§38、用户手册和JSONL代理／Git说明同步，离线指南收尾生成。原滚动专项未验收、真实桌面／live及冻结Node端到端继续开放。未读.gitconfig、未改变真实helper/home/ACL、未部署或发provider请求；未暂存、提交、推送或发布。Gitea备份仍是历史已完成事实，本轮未重复。结构两项冻结代理INDEX_INVENTORY保留，不改保护输入掩盖它。

### 最终结果

`round5-diagnostic-build`只重建cred_workspace_contract_tests，exit0、4,314ms；`round5-layout-diagnostic`只重跑既有布局模式一次，exit0、189项、27,031ms。三列宽样本重复变化仍均0，四页公共表头／导航／返回通过。该次实际取得焦点，没有输出无法取得焦点提示；首轮失败未在这一诊断轮复现，不能断言已确定其根因或生产修复了焦点。保留首轮失败日志，不再扩大排查。

`round5-final-ui-smoke`本轮唯一一次：`ctest --preset debug -L ui-smoke --output-on-failure`，exit0、1/1，命令1,312ms（测试1.29s）。没有为已通过的54项重跑，也未重复构建或检查不相关功能。`round5-guide/guide-check`均exit0；`round5-structure`exit1，剩原两项冻结代理INDEX_INVENTORY及59历史／外部说明，无新增结构错误。文字收尾后仅重生成指南、漂移和范围核验。

## 48. 昵称与稳定标识列及使用流程核对

2026-11-22。用户确认新公共列，并要求判断AI生成凭证夹→人工填秘密→代理接入→Git配置→ACL隔离是否已完成，以及开源／简历与继续自动化的优先级。本轮继续上一轮未提交工作，仅改仓内展示、一个已定位的临时草稿阻塞及相关说明；没有执行真实服务或隔离操作。

### 实现与边界

15凭证集合和权限／代理／Git默认folder-contract列序统一为：自定义昵称、功能说明、前置依赖、后续关联、类型、必要专有列、状态、唯一标识ID、备注。昵称直接使用name，ID直接显示原id；不另造展示ID或关系存储。凭证位置增加可选name，保留credential_id专有列；原entity只读作为类型显示。缺失昵称不伪装为已填写，未改任何示例业务行。已有显式本地ui.columns仍权威，不强制重写用户布局。

权限原application继续是应用关联详情，首列改为name；name复用presentation/GrantNotes.jsonl、原共享编辑器和修订写入器，按授权ID关联，不写授权事件。历史内同一grant的id可重复，event_id区分各事件；代理同配置跨设备投影也保留原id。唯一标识不表示每一条投影／历史行具有新ID。补充资料仍只影响人类展示，不扩展授权。

权限专项窗口检查定位到：约束数组的临时草稿继承definition契约的key_fields=id，实际草稿只含operation-N/model-N，保存因此显示“缺少必填字段: id”。仅在EditConstraintRows清除持久记录key_fields/required_fields；原grant_scope_subset及check_route_scope继续校验，不放宽真实记录、权限范围或修订规则。未恢复任何兼容实现。

### 使用流程核对

| 步骤 | 当前依据与结论 |
|---|---|
| 外部AI按项目/API文档生成凭证夹 | 有15集合示例、folder-contract与folder-check；编写可由外部AI完成，但尚无整条生成／导入／运行示例验收。自定义字段可显示不代表自动成为运行参数 |
| 人员填入API key／其他凭证 | GUI共享主表、类型详情、二级编辑、秘密处理及修订/CAS已有；本地保存不验证远端凭证，明文JSONL不构成加密保险库 |
| 启动代理并让AI开发／创建仓库 | JSONL运行配置、Node代理、启停和授权已有；五个冻结Node引用路径尚未交付，真实客户端/provider未验收。创建Gitea仓库是AI使用其API的外部任务，不是程序已有自动编排器 |
| Git全局／单仓库配置 | JSONL、预览、应用/移除和helper已有；保存不等于已安装，真实主机/远端认证未验收 |
| ACL＋插件隔离 | 有4b-lite独立账号、ACL预览、会话/计划任务与扩展安装材料；Start-AiSession仍读identities.jsonl、run-codex-bridge仍读credentials.jsonl，Set-AiCodexConfig仍写固定模型/地址。尚未全面契约化或实机验收；插件与同用户代理认证不构成OS隔离 |

核对来源为AI接入手册§1/§6、运维手册§5与边界、4b-lite及bridge源码、当前冻结Node状态；未启动这些脚本。没有用UI合成成功推断整个安全流程完成。开源建议：可开始开发预览和简历原型演示的准备，先形成一个明确支持客户端／模型服务／Git范围的可复现流程，展示允许／拒绝／撤销；实际ACL由可信管理者审阅执行。无需等所有人工步骤自动化，先复用既有能力做确定性的校验、缺项提示和配置生成/预览。仓库当前没有自有LICENSE文件；第三方许可、公开范围秘密/个人配置及安装说明仍需发布前专项准备，本轮未宣称完成公开审计，也未选择许可证或发布。

### 当前验证与失败证据

原始命令、退出码、耗时见build/jsonl-workspace/commands.jsonl；本轮前一状态保存在round6-prior-review.json，最终范围由round6-review.cjs核对。仅用现有聚焦模式，没有新增测试框架或跑全量／Release／尺寸DPI矩阵。

| 命令／证据 | 本轮实际结果 |
|---|---|
| cmake --build --preset debug --parallel --target CredLedger cred_workspace_contract_tests cred_ui_tests | round6-build exit0；改断言后仅重建检查目标；最终round6-scope-build exit0，5,354ms |
| cred_workspace_contract_tests.exe --core-type-views | 首轮exit1，1,285ms，旧断言仍要求application/proxy_name/git_name；一次定向修正重建后54项PASS，exit0，1,569ms |
| cred_workspace_contract_tests.exe --layout-stability | 235项PASS，exit0，27,403ms；三个样本重复列宽变化均0，四页表头/导航核对通过 |
| cred_workspace_contract_tests.exe --permissions-ui | 首轮停在范围草稿缺id，检查到88处，145,146ms后仅停止已核对的本轮PID20008，exit4294967295；此前昵称保存/重读/CAS与事件保全断言已走过。窗口证据不当作整项PASS |
| 同一权限专项一次有界复核 | 明确60秒上限；修复临时草稿后exit0，95项PASS，6,462ms，包括范围保存、昵称、原事件保全及引用导航 |
| ctest --preset debug -L ui-smoke --output-on-failure | 唯一最终双语冒烟exit0，1/1，命令1,312ms，测试1.29s |
| source-metrics.mjs --features --all-owned | exit0：198文件，25,408物理／23,914非空；排除第三方、JSONL、测试、工具和构建，一万行目标未达；本轮净增2产品行用于草稿校验修复 |

原滚动专项／逐帧残影、真实桌面/client/provider/Git/ACL及冻结Node端到端仍开放。未读取.gitconfig、变更真实凭证/helper/home/ACL、部署、发provider请求、暂存、提交、推送或发布。旧Gitea备份保持历史事实，本轮未重复。STATUS、计划§39及用户／配置说明已更新；指南、结构和最终保全收尾结果随后补记。

收尾：round6-guide和round6-guide-check均exit0；round6-integrity exit0，累计审阅38路径、原13保护输入和42生成业务文件哈希未变、HEAD未变、根15项、暂存0，范围内diff --check通过。round6-structure exit1，仍为冻结的GatewayReferences.mjs与gateway_reference_tests.mjs两项INDEX_INVENTORY，59历史／外部说明，无新增结构错误。文字收尾后仅重生成指南并复核漂移和保全，不重跑已通过的产品检查。

## 49. 稳定设计归档与按JSONL独立控制代理

2026-11-22。用户要求子代理将此前已确认和实施的设计整理成正式文档，并纠正本会话对CC既有隔离原型的认识；随后明确要求正常代理JSONL自由配置端口、新实例不影响4010，CLI与GUI共用执行能力。执行范围因此包含设计归档、旧部署表述纠正和代理本机控制链补齐，不包含真实key、provider、ACL／task／home、Gitea推拉或部署。

### 设计归档与历史事实纠正

三个子代理并行完成并冻结各自文档与直接父索引：

| 子代理 | 正式设计 |
|---|---|
| credential_field_alignment | docs/design/data/CRED-FOLDER-CONTRACT-DESIGN.md：15集合、秘密单源、实体层级、稳定ID／昵称、自由字段、机器限制及实际引用 |
| jsonl_layout_stability | docs/design/ui/CRED-JSONL-WORKSPACE-DESIGN.md：四功能同壳、左侧文件与设备投影、公共主表、类型详情、二级草稿与历史 |
| shared_passwords_ui | docs/design/access/CRED-PROXY-ISOLATED-WORKFLOW-DESIGN.md：代理持钥、JSONL地址、归属、双托盘、隔离原型、临时key与以后笔记本复现 |

主代理审阅合并，并将本轮实际控制链更新进代理设计，新增docs/design/CRED-CONFIRMED-DESIGN.md作为阅读入口，补充层级／阶段、CLI／GUI共用生产逻辑及简化目标。相对路径和各层INDEX按实际深度登记；旧计划、回执、保护输入不删改，STATUS不复制为另一个状态板。

此前“4b独立账号／ACL尚未部署”是过时表述。CRED-4B-LITE.md与USAGE明确记载2026-11-15历史验收PASS：三个根ACL、CredLedgerAI、第二VS Code、Codex→4010 200；用户确认CC原型仍在使用。当前只读观察：执行身份为CredLedgerAI；提升只读查询后确认127.0.0.1:4010监听PID7908（Node）。未读取真实配置/秘密、完整重验ACL或操作该进程。普通受限端口查询最初无结果／shell exit1，不将其记为端口不存在。运维和用户手册、AI接入说明已纠正“不存在／未部署”的推断；新版本集成、真人交互、provider和跨设备仍须另记实际结果。

### 实际生产控制链

检查发现Node本来已读JSONL listen，但GUI始终调用固定CredLedger-Gateway计划任务；旧run-gateway.ps1还共用TEMP/cred-gateway.pid与日志文件。因此不能仅凭listen可配置就声称任意两份配置可独立启动／停止。

新增src/pipeline/L3_3-Proxy/L4_3_3-GatewayProcess.ps1，GUI的GatewayController与脚本CLI薄入口均调用它。加载listen复用既有GatewayConfig.mjs的v3修订解析，不增加另一套JSON历史解析器。新实例直接启动Node，不需要安装／修改计划任务；旧CC部署脚本和任务继续保留，不接管旧4010。

每份规范化配置路径对应独立记录和日志，默认LOCALAPPDATA/CredLedger/proxy/路径SHA256目录。记录仅有PID、创建时间、配置路径、Node路径及启动端口，不含路由和秘密。同配置文件锁避免控制重叠；使用Win32_Process的配置命令行／Node路径／创建时间与Get-Process句柄复核归属，不能只凭端口或复用PID停止进程。记录是当前用户的进程归属凭据，不是防同用户篡改的安全边界，秘密目录的真实隔离继续由OS账号和ACL提供。

已启动实例沿保存的原端口和身份做Status／Stop，编辑listen或配置损坏／删除仍可停止原实例；显式停止再启动才读取新的JSONL端口。冲突只报告port_conflict，不接管外部监听者。状态返回固定code、布尔和数字；既有GUI运行状态／托盘仍消费相同GatewaySnapshot／ProxyRuntime，没有新增另一份ON布尔。有效停止配置返回managed可启动，只有身份匹配的运行状态取得所有权。CLI启动失败保留exit2。

受管监听继续原127.0.0.1:1..65535限制；没有新增公开网卡监听、透明协议转换、缓存或自动重启。当前用户无权读真实凭证时仍不可运行持钥代理，真实key实例应由可信管理账号启动。Adapter仍沿既有向上搜索checkout资源方式定位生产脚本，本轮未完成独立安装包部署。

### 当前验证、失败和修正

本轮实际日志见build/jsonl-workspace/commands.jsonl与round7-*.log；round7-prior-review.json保存前一审阅快照。失败不是历史PASS替代，也未为已通过功能跑全量或双配置。

| 命令／证据 | 实际结果与范围 |
|---|---|
| powershell -NoProfile -ExecutionPolicy Bypass -File tests/integration/gateway_process_tests.ps1 | 初轮exit1／6,662ms：PS5按本机编码误解无BOM中文注释，结果赋值被注释吞并；新PS文件改UTF-8 BOM。第二轮exit1／6,064ms：单个CIM监听者的集合处理，修正为显式数组 |
| 同一专项第三轮 | exit1／216,310ms：两个实例已启动，状态归属误判；Win32_Process的创建时间仅微秒，Get-Process精度更细。保留失败，做一次合成身份精度检查；临时停止代码还误用了函数局部变量，随即改为句柄原创建时间核对，仅清理本轮两个确切实例。执行器在子进程存活期间等待，不能当作上游超时 |
| round7-process-final | exit0／2,554ms，13项：两个真实Node实例、独立JSONL端口、编辑后保留实际运行端口、明确重启消费新端口、停止互不影响、冲突不接管、坏配置仍可停、输出不回显哨兵、原4010监听PID保持 |
| cmake --build --preset debug --parallel --target CredLedger cred_ui_tests cred_workspace_contract_tests | exit0／6,348ms；新增GUI真实适配器专项后仅重建cred_ui_tests exit0／4,030ms |
| cred_ui_tests.exe --pipeline-runtime | exit0／8,615ms，172项既有运行状态／托盘／导航检查；合成Shell，不冒充真人观察托盘 |
| cred_ui_tests.exe --gateway-process build/gateway-process-30232/first proxy.jsonl | exit0／2,489ms，8项，真实ProxyRuntime→GatewayController→生产PS→Node启动和停止；不是test_adapter替身，无provider请求 |
| ctest --preset debug -L ui-smoke --output-on-failure | 唯一最终双语smoke exit0，1/1，命令535ms／测试0.51s |
| source-metrics.mjs --features --all-owned | 首轮exit1：新生产PS没有feature归属；补GatewayProcess为proxy后exit0。199产品文件25,507物理／24,013非空；完整计入新生产脚本，不藏在tools以满足预算。旧run-gateway从113行缩至薄入口，代码复用不被报告为已达一万行 |

新生命周期专项注册到CTest（60秒上限、串行），没有再次跑已通过的同一专项；未发起真实DeepSeek调用。旧4010监听始终保留PID7908。已创建的合成实例均经新控制器确认停止；测试文件和失败日志保留，不删除用户材料。

### 后续明确安排

临时DeepSeek key由用户单独创建，放在其控制的仓外受限凭证文件，不贴聊天、不写Git／日志。对应工作区JSONL配置空闲监听地址、实际模型服务／凭证／授权；代理进程需由能读取该测试凭证的管理账号运行。本轮只完成不持真key的本机控制验证；真人托盘、请求允许／拒绝／撤销后拒绝待真实key和明确网络范围后执行，不以关闭enforce_auth换取通过。用户删除provider key与本地grant撤销是不同操作。

以后通过Gitea传递源码后，在笔记本核对提交、二进制摘要、Windows／Node版本与脱敏命令结果；笔记本使用独立本机配置，不复制桌面秘密。此次未自行提交／推送／拉取、部署或修改真实ACL／task／client home；冻结的Node模型服务引用五路径与两项INDEX_INVENTORY仍独立保留。当前状态、计划§40和四份设计已更新；离线指南、结构与最终保全结果收尾补记。

收尾结果：CLI薄入口status实际exit0，返回已保存端口58557与stopped/managed；虚构不存在配置的start实际exit2，固定config_invalid，无进程启动。结构首轮exit1含四份新设计缺元数据及原两项inventory；补齐文件版号／状态／来源，并在实际父索引如实登记既有未交付GatewayReferences与其专项（不改两文件、不声称引用管线完成）后，round7-structure-final exit0，0错／59历史外部说明。旧两项inventory已通过文档登记关闭，冻结生产实现本身仍开放。

round7-guide／guide-check与round7-integrity均exit0；累计60审阅路径，原13保护输入及42生成业务文件哈希保持，HEAD未变、根15项、暂存0、范围内diff --check通过。文档收尾后只重生成指南、漂移与保全，不重复运行已通过的产品检查。最终已再次只读确认4010仍为原PID7908，成功双实例测试目录不残留process.json运行记录。真实provider/key、真人托盘及跨设备仍未验收；没有把本机合成进程检查写成实机安全验收。

## 50. JSONL生命周期策略、开机入口与主表胶囊

日期：2026-11-22。用户确认绿色盾牌管理器和绿边白钥匙代理独立驻留，复用配置与进程控制；JSONL可设端口、开机启动、随主管理器退出，默认不开机启动且随主管理器退出。用户随后澄清auto_start明确指开机启动，撤销此前“打开应用时启动”的理解；Windows先接用户登录启动，以后Linux等平台复用字段与生命周期，不借本轮新增系统服务框架。当前源码未提交，HEAD仍为f21b996，范围内不推送、部署或安装真实启动项。

### 实现与复现入口

- 每份正常代理JSONL新增auto_start=false、stop_on_app_exit=true；C++及Node解析拒绝字符串布尔值。用户常驻模式为auto_start=true／stop_on_app_exit=false，运行ON/OFF不另存一份会漂移的enabled。listen仍是唯一地址字段；新建默认示例4011，既有记录不改端口。
- folder-contract.jsonl声明主表专有列与ui.editor_formats.listen=loopback_port。共享编辑器只输入数字端口，回写127.0.0.1:端口；JSON布尔字段共用下拉选择，编辑器优先读取目标目录契约、补未声明的可选默认值，不改写既有目录契约。
- 主表胶囊复用首页DrawToggle，反映选中行实际运行／未知／忙状态；停用替代后的独立停止按钮及其控制ID、状态成员和布局，保留工具中的明确Start／Stop业务动作。行操作仍校验保存修订并控制同一配置实例，不把设备视图当另一套配置。
- ProxyRuntime在关闭主管理器时读取各实例stop_on_app_exit；默认取消未派发启动，已派发启动完成后停止自己拥有的实例；常驻策略保留Node、隐藏宿主与钥匙。保存运行配置继续提示需手动重启，保存本身不重启代理。
- GatewayProcess的Startup操作读取同一Node修订投影，按配置路径摘要在Windows当前用户Startup创建／删除匹配快捷方式；验证目标exe与完整参数，归属不符不覆盖。CLI run-gateway.ps1 -Action startup -HostPath与GUI的GatewayController共用该操作；GUI异步排队，避免与自己的Status／Start同时争用同配置控制锁，失败显式提示JSONL已保存但启动入口未应用。
- 快捷方式执行CredLedger.exe --proxy-config CONFIG --proxy-only --startup。L0先检查最新auto_start，已关闭／损坏／删除配置不启动；proxy-only绕开开发工作区生成并隐藏主管理器，只保留实际代理及钥匙，失败时仍可显露管理界面。没有自动注册Windows开机前服务／计划任务，也没有实现Linux启动后端。取消开机设置需保存auto_start=false；停止进程不擅自取消下次登录设置。

复现说明已整合进[Proxy/Git手册](../manuals/CRED-JSONL-PROXY-GIT.md#代理的端口开机启动与独立托盘)及[AI接入](../manuals/CRED-AI-INTEGRATION.md)，包含拉取／构建、JSONL生成、人填仓外受限凭证、授权与路由、端口、启动选项、胶囊、托盘和退出顺序。源码或二进制移动后需同步入口；归属不匹配旧快捷方式须人工处理，不借路径变化接管。已确认设计和代理设计同步更新，STATUS仍为唯一当前状态。

### 实际聚焦验证

本轮日志位于build/jsonl-workspace/round8-*.log；自动命令记录追加同目录commands.jsonl。没有跑全量CTest、Release、DPI矩阵或provider请求。

| 命令／证据 | 实际退出码与范围 |
|---|---|
| cmake --build --preset debug --parallel --target CredLedger cred_ui_tests cred_workspace_contract_tests | exit0；初次构建、后续实际源码／资源改动后的受影响重建均通过，最终round8-build-final.log |
| cred_ui_tests.exe --proxy-lifecycle | exit0，18项：安全默认值、布尔值类型、常驻与默认退出、Start尚未返回时关闭管理器的停止归属 |
| cred_workspace_contract_tests.exe --proxy-ui | 初次exit1／2,031ms：旧断言依赖“Demo Hermes”昵称，实际样例已改名；改为保留稳定引用ID的要求。最终exit0／5,729ms，20项，含单胶囊切换、共享二级编辑取消、真实物理配置修订与分组引用 |
| powershell -NoProfile -ExecutionPolicy Bypass -File tests/integration/gateway_process_tests.ps1 | 最初扩展exit0／3,115ms，17项；增加真实隐藏exe入口后的最终round8-host-no-contention.log exit0／6,700ms，20项：两个真实Node、配置独立、端口改变后重启、冲突不接管、坏配置仍可停、临时Startup创建／目标与参数／归属不符保留／取消、隐藏宿主启动和默认关闭、4010保持 |
| cred_ui_tests.exe --pipeline-runtime | exit0／7,747ms，172项既有运行状态、邮箱、导航和合成托盘专项；未把Shell替身视为真人托盘验收 |
| ctest --preset debug -L ui-smoke --output-on-failure | 最终exit0／1,296ms，唯一双语smoke 1/1，测试1.26s；仅在资源及实际UI改动后重跑 |
| node scripts/dev/source-metrics.mjs --features --all-owned | exit0／99ms；199文件25,618物理／24,124非空，较上轮+111，包含生产PS适配，不将它归工具规避预算 |

一万行目标仍未达到；第三方、JSONL、tests、tools／build继续排除，完整产品总量没有省略UI／宿主／适配器。

### 失败与限定调查

1. 本轮最初Node摘要命令受Windows原生命令引号解析影响exit1；改成脚本管道后受限子进程EPERM，使用已限定仓内摘要命令运行。未读取根.gitconfig。
2. Windows PowerShell向Node标准输入传中文时，新增三处标签被问号替换；已用UTF-8临时脚本修正，最终资源无问号串，源契约和完整双语检查通过。文档脚本始终按UTF-8文件执行。
3. 实际隐藏宿主首轮测试误以临时RuntimeRoot查询GUI正常目录，检查失败；仅按确切合成配置及生产身份核验清理遗留实例。随后测试并发Status争用启动控制锁，第二轮仍失败。限定为一次独立启动诊断，单独启动实际显示running；该诊断首次直接调用PS被执行策略拒绝，改以-ExecutionPolicy Bypass运行同一限定脚本（不改机器策略），退出0并清理。测试改为先只观察合成端口就绪，再查询归属，最终20项通过；未为测试放宽授权或接管端口。失败输出保留，不能当作上游网络问题。
4. 全部Startup快捷方式只写build下synthetic-startup。真实隐藏宿主使用同配置的正常运行记录目录，身份与清理通过生产模块核对；测试日志改为build独立目录。没有写真实用户Startup／注册表／计划任务，没有操作真实客户端home、ACL、密钥或4010原进程。

### 保全与未验收

原13保护路径及42份生成业务文件摘要保持；未恢复任何冻结Node引用管线或兼容实现。最终范围审阅见round8-review.cjs／round8-review.json，累计增加本轮实际修改的入口、策略与共享控件路径；根15项、暂存0、HEAD未变、范围diff --check通过。首次round8完整保全exit0，文档／指南收尾后再次核对并记录下段结果。

当前是CODE/LOCAL：真实无密钥本机代理与隐藏exe入口已测，系统重启／用户登录实际触发、真人观察图标颜色与交互、DeepSeek允许／拒绝／撤销、Linux适配、笔记本跨设备仍未验收。未将临时快捷方式创建成功写成真实安装成功；原4010及CC隔离原型保留。没有承诺任意模型服务引用管线已接通，也没有降低授权来完成测试。

收尾结果：指南生成及--check均exit0；round8-structure exit0，0错／59历史外部说明；round8-integrity-final exit0，13保护输入及42生成业务文件保持，根15、暂存0、HEAD不变。最终只读确认旧4010仍为PID7908。最终源码计数199／25,618物理／24,124非空。文档补录后只更新指南及保全摘要，不重复已通过的产品测试。

## 51. 首页初始化向导与可选隔离模块

日期：2026-11-22。用户确认将初始化向导与快速指南放在首页左侧，并询问拉取Gitea后是否可像现代软件完成配置。本批交付程序内模块；源码拉取仍需构建运行，未交付成品安装器、主程序系统注册／卸载或Linux适配。未提交／推送，不将此前备份称为本批备份。

### 实现与复用

- L5-InitializationGuide使用共享模态窗口、控件／主题和四功能导航。两个入口共用setup-guide.jsonl的五步说明：创建／选择凭证夹、填写凭证、确认授权、配置代理、可选隔离。快速指南和向导只有标题不同，均允许跳转现有页面；不写完成标志、不自动启动服务或签发授权。
- CreateCredentialFolder复用原锁与原子写入，只复制打包的folder-contract与创建15空集合，不复制演示记录／秘密；绝对非根路径、已有非空目录拒绝，创建并发看到同名文件拒绝。失败保留已创建文件，不以清理为由删除用户目录。选择新来源时复用PrepareWorkspaceFiles生成同级`<folder-name>-workspaces`，不覆盖现有文件；不继续使用演示来源。
- L3_6-Isolation的共享字段编辑器保存v3 JSONL计划；Windows生产脚本默认Plan，GUI亦调用同一阶段。Apply先预览账号、目录、对象数、客户端与桌面选项，再明确输入APPLY，系统权限由UAC提供。创建不存在账号／客户端桌面入口均默认false，账号密码仅安全终端输入。无新增L3_7或独立编辑器。
- 校验绝对本地路径、根／子目录链接、资料路径不重叠、保存的代理与凭证夹相同、唯一且enforce_auth路由。旧当前账号、直接管理员成员、禁用账号及目标所有者拒绝；这些检查不代表已证明所有Windows间接权限边界。模板只使用代理占位令牌，真实模型ID由用户填写，无协议转换、扩展安装、真实密钥读取或provider调用。
- 明确应用后备份原SDDL、添加指定账号拒绝ACL、创建全新客户端资料；已有资料和同名快捷方式保留。启动脚本放在管理方受保护目录，固定账号先核对／切换，再读受限账号可编辑的客户端资料，避免主管理器先执行可被受限账号改写的脚本。部分失败保留已做变更和ACL备份位置，不声称自动回滚或安全隔离已经实测。
- Codex、Claude Code、OpenCode配置模板属于待实机确认的接入草案；当前形态为VS Code独立资料启动，用户自行在隔离窗口安装所需扩展，不声称所有AI桌面／CLI产品已经适配。

### 当前聚焦验证

日志在build/jsonl-workspace/round9-*；源码构建使用VS自带CMake绝对路径，以下为等价预设命令。不运行全量CTest、Release、DPI矩阵或实际Apply。

| 命令／证据 | 实际结果 |
|---|---|
| cmake --build --preset debug --target CredLedger cred_ui_tests cred_workspace_contract_tests --parallel | exit0；初次及实际源码／布局改动后的受影响重建通过，最终round9-build.log |
| cred_workspace_contract_tests.exe --initialization-guide | 最终exit0，40项；空目录／15空集合／不复制数据、非空保留、两首页入口／模态取消、实际原编辑器跳转、左侧位置。round9-guide-final.log；截图initialization-home.bmp已查看 |
| powershell -NoProfile -ExecutionPolicy Bypass -File tests/integration/isolation_plan_tests.ps1 | 最终exit0，10项；三客户端模板、Windows斜线、严格布尔、账号名、未知客户端、未授权路由、来源不符、资料重叠。所有账号查询替换为合成缺失账号，禁止真实ACL查询／修改；只调用Plan，不执行Apply |
| ctest --preset debug -L ui-smoke --output-on-failure | 最终exit0，1/1，测试1.24s、总1.25s；只有实际首页布局再次改变才重跑，初版截图入口过低已上移 |
| PowerShell Parser.ParseFile | 三个本批PS文件语法通过；产品PS与测试PS统一UTF-8 BOM，兼容Windows PowerShell5.1中文注释 |
| node scripts/dev/source-metrics.mjs --features | exit0；205文件25,960物理／24,464非空，较§50增加342行；产品PS与新初始化模块全部计入，JSONL／第三方／tests／tools／build排除，一万行目标未达 |

### 失败、保全和开放边界

最初Node内联命令因Windows原生命令引号解析exit1；随后BOM写入和构建在沙箱被拒绝exit1，使用范围限定的工具提权执行同一仓内操作后通过。只读保全脚本首次子进程git EPERM exit1，同范围工具提权后exit0，不读取根.gitconfig。未发生自动审批拒绝。首次结构检查为exit1，5项来自新目录注册、尚未补写§51的两条锚点及离线页漂移；按实际登记和生成修正，没有豁免新模块。

round9-review.cjs按本轮完整文件摘要限定范围核对，原13保护输入、42生成业务文件、HEAD f21b996与空暂存保持；根15项，其中可选本机.gitconfig只计数不读内容。冻结Node引用管线／历史输入均未改，新增GatewayConfig路由摘要仅用于本批计划。未运行真实账号创建、ACL、快捷方式／启动项注册、客户端home、provider请求或Gitea操作；不以合成Plan通过声称实际隔离或客户端调用已可用。原4010没有被本批命令控制。

用户指南、OPT计划、隔离设计与索引同步；文档收尾后只生成离线页、检查结构与保全，不重复已通过产品检查。最终收尾命令与结果在下段补记。

收尾：node scripts/dev/generate-guide.mjs及--check均exit0；node scripts/checks/structure-check.mjs exit0，0错／59历史外部说明。node build/jsonl-workspace/round9-review.cjs exit0，26份本轮既有路径修改／9份新增均在明确范围，2,863份其余文件字节保持，原13保护输入与42生成业务文件保持；根15、暂存0、HEAD不变。范围git diff --check exit0，仅既有LF/CRLF提示。没有把测试或生产模块移出预算，也未改真实系统配置。本补记后重生成指南并只读检查漂移／结构／保全。

## 52. VS Code启动前构建时间戳错误修复

日期：2026-11-22。用户提供VS Code诊断：CUSTOMBUILD无法恢复build/vs/CMakeFiles/generate.stamp时间戳，MSB8066退出1。错误来自CMake／MSBuild启动前构建，不是JSONL运行报错。另按用户要求将传统安装／卸载登记STATUS为DEFERRED，不阻塞当前便携程序／向导迭代，不实施安装器。

只读检查发现文件无ReadOnly属性，原stamp所有者为ExampleUser、生成目录所有者为CredLedgerAI，两者ACL允许当前账号Modify，未见显式拒绝。当前构建重建后stamp所有者为CredLedgerAI并可继续生成。没有改ACL、取得所有权或删除整个build目录；不关闭CMake自动重生成检查。先前VS Code的configureOnOpen=true，同时F5有独立configure与build任务；不能据现有证据断言并发或不同所有者为唯一根因。

本批仅改两份IDE配置：.vscode/tasks.json的既有F5前置标签保持，改为process任务经cmd /d /c调用原scripts/build/build.bat Debug，复用CMake定位／共享preset／错误码，限制同一任务单实例；.vscode/settings.json关闭configureOnOpen和configureOnEdit，手动配置任务仍可用。无产品源码／UI／业务契约修改，产品总量沿本批当前205份25,960物理／24,464非空，不把本轮工具配置计入产品预算。

| 实际命令／证据 | 结果与限制 |
|---|---|
| 初次cmd /d /c "cmake --preset vs2022-x64" | 沙箱下exit1，多项configure_file写入拒绝；这是工具沙箱失败，不能当作用户根因；最初vswhere定位探针还因PowerShell引号路径写法失败，未改系统 |
| cmake --build --preset debug --target CredLedger --parallel | 范围工具提权后exit0，当前stamp重建，目标构建通过。独立--check-stamp-list首次探针从仓根给了不匹配的相对路径并产生警告，不作为有效修复验证 |
| cmd /d /c scripts\build\build.bat Debug | exit0，2.76s；与新版F5前置任务相同，配置与所有既有默认构建目标通过，无MSB8066；round10-vscode-build.log。未运行全量CTest |
| powershell -NoProfile -ExecutionPolicy Bypass -File build/jsonl-workspace/round10-startup-probe.ps1 | 最终exit0，0.54s；实际Debug EXE默认启动、枚举确认CredLedgerWelcomeView和15809／15810两个向导入口，向本探针创建的进程发送WM_CLOSE并正常exit0；round10-startup-verified.log。没有启动代理或操作既有进程 |

启动探针前三次误报startup_home_missing，失败保存在round10-startup*.log；先限定一次等待／Win32字符串诊断，实际子控件枚举已显示首页和两个按钮，最终按枚举结果确认，未为探针修改产品代码。每次只关闭本次创建的进程，无遗留CredLedger实例。该证据不等于已在真人VS Code里按F5或验证调试器附加；用户仍须重试。工具执行使用沙箱外批准范围，不需要用户以管理员身份运行VS Code。

本轮不新写或重跑产品测试、不跑Release或DPI矩阵。仅记录待办与修复IDE构建链；无真实账号／ACL／启动项／凭证／provider变更，无提交或推送。原13保护输入、42生成业务文件与未提交成果继续保全；文档收尾生成离线指南并检查结构／漂移，具体结果见下段。

收尾实际结果：generate-guide及--check均exit0，structure-check exit0（0错／59历史外部说明）；累计范围保全exit0，新增两IDE路径明确登记后共28既有路径修改／9新增，2,861其余文件保持，原13保护／42生成业务文件一致，根15／暂存0／HEAD不变。两IDE JSON解析及范围git diff --check exit0，仅换行提示。补记后再次生成指南并检查漂移／结构／保全，不重跑已通过构建或启动探针。

## 53. 代理默认值、主表胶囊、复制与运行托盘修复

日期：2026-11-22。用户明确故障位置为代理页主表右上胶囊，并授权更新推送私人Gitea。此次未增加业务功能，不操作真实密钥、ACL、自启动项或provider。

### 修改与实际定位

- 打包契约／生成器原有默认值已经为127.0.0.1:4011、auto_start:false；本机examples/credential_proxy/folder-contract.jsonl仍是4010且没有生命周期默认值。仅修正该本机模板的新建默认值，不覆盖proxy-*.jsonl现有修订。该目录属于忽略的本机生成物，不随Git备份。Node独立入口的缺省监听值同步4011；该文件已有未提交引用管线保持，本批只改这一行。
- folder-contract按目录各自生效：凭证夹契约不负责代理，代理目录自己的契约声明代理记录字段和显示；实际端口／自启动／退出策略仍在选中的proxy-*.jsonl。共享表格和详情把JSON布尔显示为是／否，复制仍保留原机器值，不把字符串写回JSON。
- 剪贴板写入使用调用窗口所有权，共享实现对短暂占用重试最多50ms，失败仍显示明确错误。秘密确认、审计、掩码和序列号清除规则不变。实际Copy按钮读取回剪贴板验证地址一致。
- 原未知／失败观察被当成永久pending，失败Start可能没有通知，恢复后单次点击也没有派发新Status。现在只有在途任务或已排队启动显示等待；重试先查询状态，再按确认结果启动；状态列／标题显示固定失败原因。未知仍不等同停止，不接管外部监听器。
- 钥匙托盘按最后确认运行状态显示：首次启动等待／失败无钥匙，确认运行才出现，停止确认后消失；另有实例运行时保留。此前运行但后续状态未知时保留最后已知图标，避免把未知误当关闭；主管理器盾牌托盘策略保持。
- 旧taishi示例的只读Status返回port_conflict、port4010、managed:false，确认至少存在一个与原4010服务冲突的旧示例。独立合成配置的实际主表鼠标命中、启动、停止均通过；不能据此断言用户原先所选行必为该旧示例。未启动或停止任何现有业务配置。

### 聚焦验证与失败保留

| 实际命令／证据 | 结果与范围 |
|---|---|
| cmake --build --preset debug --target CredLedger cred_workspace_contract_tests cred_ui_tests --parallel 4 | exit0；受影响Debug及生命周期断言调整后的测试目标重建通过。未跑Release或全量CTest |
| powershell -NoProfile -ExecutionPolicy Bypass -File build/jsonl-workspace/round11-proxy-local.ps1 | 最终exit0，32项；生产生成器、主表真实BM_CLICK／鼠标命中、独立空闲端口Node启停、剪贴板内容、否显示、启动前／启动后／停止后的钥匙状态、原JSONL修订保留。只有托盘Shell调用替换为测试记录；真人图标外观仍待审阅。运行记录及审计放隔离临时目录，结束按进程身份清理，原4010监听PID保持 |
| cred_ui_tests.exe --proxy-lifecycle | exit0，24项；既有退出策略／异步关闭加端口冲突后重新Status并Start、未知Start失败通知 |
| ctest --preset debug -L ui-smoke --output-on-failure | exit0，唯一一次1/1，0.52s；同屏双语 |
| GatewayProcess.ps1 -Operation Status -Config examples/credential_proxy/proxy-demo-bind-hermes-host-a-01.jsonl -RuntimeRoot build/jsonl-workspace/round11-status | exit0，只读状态返回port_conflict，未启停4010 |
| node --check src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs | exit0；唯一默认监听行改变，未验证或交付冻结引用管线 |
| node scripts/dev/source-metrics.mjs --features | exit0；205份25,972物理／24,476非空，较§51净增12行；第三方／JSONL／tests／tools／build排除，一万行目标仍未达 |

初次补充Copy测试通过25项，扩展鼠标命中后出现一次OpenClipboard读取占用失败；限定增加最多200ms的测试读取等待，并在产品写入端修正窗口所有权和50ms重试。此后真实Node最终32项通过，不把短暂占用证明为全部复制问题的唯一根因。额外误把.cpp传给node --check导致exit1；C++以实际MSVC构建为准，无额外重跑。Node内联引号／受限子进程EPERM和Set-Content沙箱拒绝均为工具失败；转仓内脚本及范围工具批准运行，未改变机器执行策略。最初关闭autocrlf的diff检查把CRLF报成尾空白；最终按cr-at-eol检查真实空白，不为检查重写文件换行。

### 交付边界与限定备份

跨Windows便携测试的准备项已写入CRED-JSONL-PROXY-GIT：相同分支、本机VS2022／SDK／CMake／Node、重新生成工作区或明确修改本机绝对路径、空闲端口、默认关闭自启动，先合成再真实测试密钥。无需等传统安装器或Linux实现；开机登录实际触发、真实密钥调用／允许拒绝撤销、客户端和ACL隔离、笔记本实测均未验收。

round11-baseline捕获2,898路径，根.gitconfig未读。当前原13保护输入中只有Gateway.mjs本次明确默认行改变，其原有未提交引用改动保持；其余12路径保全。其他生成业务文件保持，唯本机代理folder-contract的两个默认行按用户要求更新。备份按显式路径复核既有已授权工作区／字段／代理／向导／文档成果，排除本机配置、生成业务目录、build、真实凭证和未完成的引用管线及其他历史输入；Gateway.mjs仅暂存本次4011缺省行。备份成功与验收结论分开，具体提交／推送实绩在完成后补记。

收尾／备份预览：当前工作树指南生成与--check exit0，结构exit0（0错／59历史外部说明），cr-at-eol范围diff检查exit0。原HEAD导出并覆盖已审阅显式路径，在build/backup53独立configure及构建CredLedger／cred_workspace_contract_tests exit0；该候选不含冻结Node管线，实际主表本机Node验证同样32项exit0。备份候选首次结构检查2个指南漂移错误来自候选源码统计不同和原始字节换行；指南读取统一为LF后生成摘要与页面，避免Git在Windows克隆转换行尾引起漂移。原工作树保留自身完整源码统计，备份指南按候选实际代码生成，两者不冒充相同源码。

限定备份实绩：95个显式路径、3,198新增／467删除，含此前已复核工作区／字段／生命周期／向导／稳定设计文档成果；不含本机.gitconfig、生成业务目录或build。暂存内容逐路径与独立候选比较一致，Gateway.mjs暂存差异只有4010→4011的一行，未包含原有引用管线。原工作树其他历史输入和冻结源码均原样保留。候选指南／结构最终exit0（0错／56历史外部说明；少于工作树因排除本地材料），原工作树指南--check exit0。

首次提交被本地pre-commit的url-userinfo规则拦截，唯一命中为tests/ui/workspace_contract_tests.cpp中故意验证拒绝的example.com、user/password合成URL，不是实际凭证。独立范围扫描已核对同一精确合成例外；按该钩子原有“确认误报后可临时--no-verify”说明单次提交，没有修改钩子或扩大例外。提交d1246c8（fix: unify proxy lifecycle controls and JSONL workspace setup）exit0；`git push origin HEAD:refs/heads/fix/round29-gateway-security-20261115` exit0，远端从f21b996正常前进到d1246c8，无force／merge／部署。此段与STATUS及候选指南作为后续文档补记提交，备份成功不改变未验收边界。

## 54. Windows可移植路径审查与分发基础

日期：2026-11-22。用户要求子代理审查绝对路径／硬编码，并讨论现代安装卸载。portable_path_audit与portable_distribution分别审查和实现，主代理整合验证。安装器是建议，没有注册程序或改变旧部署。

### 实施与保留边界

- L2提供config_path／portable_path／executable_directory／runtime_resource；Proxy C++元数据、Node、Git选项和隔离计划将相对路径按所属JSONL父目录解析，只改执行快照，不改原文／修订／CAS。拒绝依赖当前盘符的部分根路径；明确绝对路径仍支持。
- cred可空：GUI使用相邻CLI，分发Node使用包根CLI，源码脚本可传-CredPath。控制脚本精确核对可选CLI参数和进程身份。新生成引用尽可能相对保存，audit相对代理文件；跨盘无法相对表示时保留明确绝对路径。已有业务文件不自动改写。
- Debug从EXE祖先发现教学目录，不嵌入开发者源码盘符。Release将可写工作区与程序模板分离，默认在用户配置目录；--workspace可明确选择。初始化只创建缺失文件，模板缺失明确失败；definition.jsonl只属于权限目录，不对其他功能制造无用要求。
- CMake install／CPack ZIP携带GUI／CLI、模板、教学JSONL、Node／PS阶段、隔离模板、SOCKS依赖与许可，排除keys和生成业务目录。支持显式CRED_BUNDLED_NODE及同分发CRED_NODE_LICENSE，不下载。实际包未带Node，需PATH Node≥20；最终用户无需VS／CMake／源码。产品说明见[Windows分发](../manuals/CRED-WINDOWS-DISTRIBUTION.md)。
- setup中Codex／OpenCode共用生产配置读取器，要求明确客户端目标、模型与连接；旧外部bridge要求明确目录、凭证文件、端口、模型，隐藏启动。broker-http需明确Folder／Cred；apply-ai-plan需明确CLI／签发／撤销身份，默认dry-run。诊断文案不再指向D:/secure或固定任务。
- 必须保留的本机集成：已安装Git helper、Windows快捷方式与进程身份记录使用明确本机路径，搬移后重新应用。历史scripts/setup/4b-lite仍为正在使用的4010部署材料，未作为通用分发入口；其盘符和账号不在本轮暗改。authority_id=taishi与表单签发者默认值属于授权主体，不能改为当前主机名；进一步取消默认值需同步签发／验证端，本轮保留协议语义并列明。

### 实际验证与失败保留

| 命令／证据 | 结果与边界 |
|---|---|
| cmake --preset vs2022-x64；受影响Debug CredLedger／cred／cred_pipeline_tests／cred_workspace_contract_tests／cred_ui_tests | exit0；VS内置CMake绝对位置仅为本机工具调用，不写入产品 |
| cmake --build --preset release --target CredLedger cred --parallel 4；cmake --install build/vs --config Release --prefix build/round12-portable/final | exit0；实际分发需要Release，未跑两配置全套；install仅复制到build，不注册系统 |
| cpack --config build/vs/CPackConfig.cmake -C Release -B build/round12-packages | exit0；实际生成CredLedger-0.0.0-dev-windows-x64.zip，开发验证件，未发布 |
| cred_pipeline_tests.exe | exit0，69项；Proxy／Git相对路径快照、原JSON保留及原业务阶段 |
| node tests/integration/gateway_pipeline_tests.mjs | 最终exit0；解析基准／搬移／配置与阶段。一次沙箱子进程status=null失败，批准同范围工具后通过，不当作产品根因 |
| node tests/integration/opencode_adapter_tests.mjs | exit0；共享读取、预览、CAS、备份／DACL，未操作真实home |
| tests/integration/isolation_plan_tests.ps1 | 最终exit0，12项；末轮补充拒绝C:relative，避免按当前盘符展开；相对路径合成Plan，无真实账号／ACL变更 |
| build/jsonl-workspace/round11-proxy-local.ps1 | exit0，32项；真实Node主表启停／状态、Copy与钥匙状态，隔离空闲端口／审计／运行目录；4010监听PID保持 |
| build/jsonl-workspace/round12-portable-probe.ps1 -Repository . | 最终exit0；Release复制仓外TEMP含空格目录，没有src，从Windows目录启动GUI；相对引用生成／相邻CLI定位／实际Node Start、Status、Stop。初两次探针因过早读取生成文件、.NET不能关闭隐藏窗口误报；只修探针为精确PID／类名枚举与WM_CLOSE，未改产品迎合探针；仅清理本次进程，4010保持 |
| cred_workspace_contract_tests.exe --workspace-seed | 未通过。先修正本轮路径分隔符字符串断言；缺失模板校验错误要求Proxy／Git有definition.jsonl已修正；旧固定2条L0样例断言允许扩充。最终到第75项“账号不得引用L0凭证”失败，现有共享凭证示例有实际引用。限于本轮路径范围停止扩展调查，不删改示例关系，不宣称整套通过 |
| ctest --preset debug -L ui-smoke --output-on-failure | exit0，唯一同屏双语1/1，1.31s；没有语言重复／尺寸矩阵 |

初期文件定位、PowerShell内联JS引号错误仅属探针；失败如实保留，未作为通过。PS生产脚本保持UTF-8 BOM。全量CTest／正式SkipLive、provider、真实密钥、ACL、登录自启、安装／卸载、笔记本／Linux未执行。建议Inno Setup＋便携ZIP；本轮未实现安装器或自动更新。

### 保全与规模

基线HEAD fe73293a2231a490bd776bde53798bc96431d9ab，捕获2,898路径，不读取根.gitconfig；43生成业务文件SHA保持。完整产品205件26,064物理／24,566非空，含全部自有层、排除JSONL／第三方／tests／tools／build，一万行目标未达。原未完成Node引用管线、grants／validation及其他用户输入保留，不借本次备份提交。根15项。指南、结构与已授权限定Gitea备份的最终结果收尾补记；备份成功不代替未通过检查或实机验收。


本轮收尾验证：主工作树guide生成／--check与structure-check均exit0（0错／59历史外部说明），范围diff --check exit0，仅既有换行提示；生产PS UTF-8 BOM核对通过。38明确路径的独立候选build/backup54配置／Debug构建、管线69项、Node阶段通过，候选guide／结构0错／56说明。候选UI首次鼠标命中失败，核对发现前述两次失败探针留下隐藏GUI；仅按两条精确临时EXE路径及PID／类名发送WM_CLOSE，退出后限定一次复查32项exit0，4010保持。最后隔离部分根路径检查补充后合成Plan12项exit0。候选不含冻结引用管线；原树与候选指南各自按实际源码生成。限定提交／推送结果另补记，以上并不覆盖workspace-seed的旧断言失败。


限定备份实绩：38明确路径490新增／158删除，独立候选内容逐路径与暂存一致。首次普通commit被旧测试example.com含userinfo的合成URL拒绝URL合成夹具误报拦截；核对唯一行并按钩子“确认误报后--no-verify”说明单次提交，没有修改持久钩子设置。2c2e135a5497d47db7f059cbea7cb19fe36a4244提交／push均exit0，远端refs/heads/fix/round29-gateway-security-20261115等于该hash，正常快进，无force／merge／部署。未完成引用管线、原保护输入及43生成业务文件保持。

### 用户补充后的定向处理

用户报告已在ExampleUser账号per-user安装Inno Setup6.7.4，并核对下载包两端SHA。当前CredLedgerAI对其个人Programs中的ISCC.exe实际Test-Path返回Windows Access is denied；这不是编译器不存在，也不是自动审批拒绝。本轮不更改用户目录权限或另装软件。新增scripts/build/CredLedger.iss及build-installer.ps1：复用明确的Release分发目录、按当前用户／PATH发现ISCC或接受-Compiler，输出不得位于输入目录内；per-user最低权限安装，开始菜单及默认不选的桌面入口，无安装后自动运行／代理／自启，无额外删除用户数据规则。PowerShell解析exit0、缺失／不可访问编译器明确exit2；最终脚本解析exit0。尚未运行ISCC，因此不能声称ISS已编译或安装／卸载通过。操作命令见分发手册。

按用户要求另派workspace_assertion_audit子代理处理旧断言。示例README允许credential_id选择共享凭证；现有29账号中20条内联密码、5条合法引用（3 SSH、2共享密码）。原断言禁止一切引用，未准确表达“同一密码只保存一个来源”。仅改测试为引用可解析／非墓碑，且账号secret-N不等于所引共享口令，保留20内联计数，不改示例或业务源码。子代理实际cmake定向构建exit0，cred_workspace_contract_tests.exe --workspace-seed exit0、65项，范围diff --check exit0。主代理审阅实际差异；此结果替代上文第75项失败的当前状态，历史失败证据保留。没有因测试通过删改共享凭证设计或扩展全量测试。

Release ZIP SHA256：3AE350F1D2365800B4775D0C23106CFFBE36C5A484AC825CD9A9CB0A3E92AA64；不含Node可执行文件。补充安装定义／定向测试的限定备份结果在收尾补记。


补充备份实际结果：10明确路径109新增／5删除，经范围秘密扫描与独立候选逐路径一致检查，通过后提交7aa9c0348b3e8710d35bc4f70e650d777a9d12d3。相同旧测试拒绝URL夹具已独立核对，单次--no-verify不改持久钩子；push exit0，ls-remote等于该hash，原分支正常快进。没有安装编译器或执行setup，没有写真实账号／ACL／启动项。最终主树与候选指南／结构继续分别核对，无新增测试轮次。

### 安装包实际编译（2026-11-22）

用户授权本轮只编译安装包，不执行安装或卸载。执行账号 `desktop-a2qbarj\ExampleUser`；编译器为 `C:\Users\ExampleUser\AppData\Local\Programs\Inno Setup 6\ISCC.exe`，注册表 `DisplayVersion=6.7.4`，ISCC输出 `Compiler engine version: Inno Setup 6.7.4`。此前Codex身份 `CredLedgerAI` 对该目录的访问拒绝未再出现；本轮未改ACL、未重装编译器。

实际命令：

```powershell
Set-Location -LiteralPath 'D:\Projects\cred-ledger'
powershell -NoProfile -ExecutionPolicy Bypass -File 'D:\Projects\cred-ledger\scripts\build\build-installer.ps1' -PayloadDir 'D:\Projects\cred-ledger\build\round12-portable\final' -Compiler 'C:\Users\ExampleUser\AppData\Local\Programs\Inno Setup 6\ISCC.exe' -OutputDir 'D:\Projects\cred-ledger\build\packages'
```

| 项目 | 实际结果 |
|---|---|
| 退出码 | 0 |
| 编译耗时 | 1.390秒 |
| 警告／修复 | 无警告；未修改 [CredLedger.iss](../../scripts/build/CredLedger.iss) 或 [build-installer.ps1](../../scripts/build/build-installer.ps1) |
| 产物 | `D:\Projects\cred-ledger\build\packages\CredLedger-0.0.0-dev-windows-x64-setup.exe` |
| 字节数 | 3,289,786 |
| LastWriteTime | 2026-11-22 22:48:34 |
| SHA256 | 07D7521DD971A890EBD7A2BD2C2E4D79D9D9E4D8DCBC0D6E253A9CC4DE889485 |
| 签名 | `NotSigned`（无签名证书，不得称为已签名） |
| Node | 未捆绑；目标设备仍需 PATH Node≥20 |
| 输入 | `build/round12-portable/final`，148文件；含GUI／CLI、templates、examples、workspaces、runtime阶段与SOCKS依赖 |
| 输入审查 | 无本机真实凭证、keys、日志、生成业务配置或 `C:\Users`／`D:` 绝对路径；examples为 `DEMO` 合成教学数据 |

边界：`build/packages` 与 `build` 下此前均无同名历史setup EXE，产物确为本次新生成。本轮只编译，未运行生成的setup EXE，未执行静默安装／卸载，未写注册表、ACL、启动项或Git helper；安装／升级／卸载及Windows已安装应用登记仍未实测。未提交、推送或发布EXE；安装产物保留在 `build`（`.gitignore` 含 `/build/`）。

## 55. AI桌面配置：契约账号与可信启动链

用户授权设计并实现AI桌面配置，委派代理整理README／文档，先本地Git备份，再推私人Gitea。基线为`41061338a4cea01d7c104b0c52b4acbddd55e070`，原分支`fix/round29-gateway-security-20261115`。三个代理负责共享账号接口、Windows运行链及文档；主代理完成向导接线、审查、聚焦验证和备份。保留既有未提交授权／校验／Node引用管线、设计经验文稿、OPT-02历史记录和本地.gitconfig；不夹带业务JSONL、build或安装EXE。

### 实现与设计复核

- 仍是首页向导→JSONL计划→明确Apply→可信启动器；账号／ACL／客户端沿L3_6既有引擎，不另写一套安装引擎。Inno只负责程序分发。
- `cred desktop-account`按folder-contract定位app集合，字段角色可由`ui.desktop_account`映射；默认只返回元数据。`--store-secret`只收标准输入JSON，`--read-secret`必须显式请求。设备和AI引用必须有效，已有账号不可跨设备／身份重绑；共享credential_id不得再附加一份本地密码。追加修订、文件锁、CAS和固定动作审计复用生产模块，审计不写密码。
- 默认CredentialFolder，Prompt为不存储的交互选项；不实现DPAPI第二来源，不重设已有Windows账号密码。首次密码由提权终端输入并由CLI保存；JSONL为明文。
- GUI在UAC前捕获owner SID／桌面／资料目录，隐藏机器生成字段；Apply校验计划归属。项目与受保护目录的祖先重叠被拒绝。可信目录包含脚本、CLI副本和无秘密管理清单，避免AI可写项目中的CLI被管理身份执行；切换到目标SID后才读取客户端资料。
- 新写账号文件重新纳入ACL树；保存SDDL和阶段回执，列出新增对象。只对指定凭证夹设置AI拒绝规则，项目授予所需写入；失败保留部分状态供逐项恢复。现有4010部署保持。
- Node控制元数据补充所选路由的subject_id，用于AI身份推导及冲突拒绝；监听地址仍来自所选JSONL。README中英文入口、确认设计入口、用户／运维／分发手册与直接父索引同步。旧Inno任务单注明编译已完成，旧包不含本轮新增源码。

### 实际聚焦验证

证据目录：`build/desktop-provisioning`。正常沙箱对build写入被拒绝，相关命令经工具权限复核后原范围重试；未改Windows ACL。代理的两个另起配置尝试也因写权限失败，未采用替代构建目录。一次内联Node统计因PowerShell引号丢失失败，改用本地统计脚本；未算作验证成功。调查限定为本轮接口和路径，没有运行全量Debug／Release或live验收。

| 命令／检查 | 实际结果 |
|---|---|
| `git bundle create build/desktop-provisioning/before-desktop-provisioning.bundle HEAD`；`git bundle verify` | exit0；完整历史及修改前HEAD可恢复。bundle不含未提交内容，限定新成果由后续commit备份 |
| `cmake --preset vs2022-x64` | exit0 |
| `cmake --build --preset debug --target cred CredLedger cred_desktop_account_tests cred_ui_tests --parallel` | exit0；测试夹具`_wgetenv`有C4996弃用警告，无产品编译错误 |
| `ctest --preset debug -R '^cred_desktop_account_tests$' --output-on-failure` | exit0，1/1；代理另核对当前同版可执行文件24项 |
| `node tests/integration/cred_desktop_account_cli_tests.mjs build/vs/bin/Debug/cred.exe` | exit0，22项；含共享PowerShell helper、空格路径、Unicode密码往返、错误码及审计无秘密 |
| `powershell -NoProfile -ExecutionPolicy Bypass -File tests/integration/isolation_plan_tests.ps1` | exit0，18项；三个客户端、相对路径、默认来源、保护目录重叠、路由AI身份推导／冲突；禁止真实账号／ACL写入 |
| `powershell -NoProfile -ExecutionPolicy Bypass -File tests/integration/isolated_client_tests.ps1` | exit0，3项；合成SID与客户端入口，无真实进程／账号切换 |
| `ctest --preset debug -L ui-smoke --output-on-failure` | exit0，唯一双语1/1，1.54秒 |
| 三份生产PowerShell解析／UTF8 BOM；文档135个本地链接与示例JSONL解析 | 代理报告exit0；不替代真实Apply |

产品完整当前工作树208件、26,388物理行、24,885非空行；打包JSONL818行单列排除。统计包含未提交产品实现，排除vendor、测试、工具和构建，不以目录移动或遗漏满足一万行。根项15，保留本地.gitconfig。备份候选会剔除未完成引用管线，其生成指南按候选源码重新计算，与完整工作树派生物分别维护。

真实Apply、账号密码登录、ACL拒绝验证、UAC其他管理员路径、桌面快捷方式、客户端／provider协议、笔记本、Linux与安装／卸载均未执行。旧安装包没有重编；新增能力以本轮源码和Debug产物为准。限定候选构建、结构／指南检查及实际commit／push结果在本节补记，备份成功与实机验收分开。

收尾检查：`node scripts/dev/generate-guide.mjs`和`--check`均exit0；首次结构检查exit1，仅缺少新启动器测试的父索引登记，补齐后`node scripts/checks/structure-check.mjs`为exit0（0错误，59条历史／外部说明）。限定`git diff --check` exit0。32明确路径的独立候选保存在`build/desktop-provisioning/candidate`，从HEAD归档叠加审核文件，不含未完成引用管线及其索引项；`cmake -S build/desktop-provisioning/candidate -B build/desktop-provisioning/candidate/build/vs -G "Visual Studio 17 2022" -A x64`及Debug的cred／CredLedger／cred_desktop_account_tests构建均exit0。候选核心CTest1/1及CLI/helper22项exit0；候选指南check exit0，结构0错误／56条说明。一次候选检查误在候选目录调用主树review脚本，MODULE_NOT_FOUND exit1，纠正调用目录后以上命令成功；没有因此重复产品构建或扩大测试。候选指南按候选独立生成；主树指南保留完整工作树统计。

限定备份完成：实施提交`5d507d1e8cd56f9a9de4cafc89111e7eee91757e`，32明确路径，888新增／61删除。首次普通commit被本地pre-commit的generic-secret规则拦截，四处精确命中分别为DesktopAccount.cpp:13的字段名`secret-1`，两个核心测试合成密码及CLI测试的SYNTHETIC常量。独立核对均无真实凭证，按该钩子明示的误报处理采用单次`--no-verify`，未改持久钩子。commit exit0，`git push origin HEAD:refs/heads/fix/round29-gateway-security-20261115` exit0，`git ls-remote origin refs/heads/fix/round29-gateway-security-20261115`返回相同完整hash，正常快进，无force／merge／部署。

`git bundle create build/desktop-provisioning/implemented-desktop-provisioning.bundle HEAD`及`git bundle verify`均exit0；本地保留修改前与实施后的两个完整历史bundle。备份排除凭证／业务JSONL／本机配置／build／未完成引用管线及无关历史改动；后续仅设计路径勘误、STATUS／本回执及派生指南记录本次结果，最终收尾hash由交回答复提供，避免自引用。没有重编安装包或进行实机Apply。

## 56. 剩余本地成果审阅与补充Gitea备份

用户在确认Gitea为个人云服务器上的仓库后，授权提交此前保留的本地成果。基线`ad57dac9930d9a715a6d24784f6f894f715b4704`，继续原开发分支。提交代码不等于部署云端服务，不操作旧4010、账号／ACL、真实客户端或凭证。

审阅范围包括：目录引用校验按契约key_fields判断ID唯一性，避免授权事件的相同grant ID被误判；Node从model-service记录解析模型、HTTPS入口和凭证引用，使用现有授权／传输／脱敏阶段，读取请求体前后重新确认引用事实，对缺失、删除、重复及修订变化拒绝；补入独立专项与CTest登记。设计经验库、OPT-03升级说明与OPT-02历史交接补录保留其当时状态，不冒充本轮验收。相关父索引与完整工作树指南同步，不再剔除引用管线。

发现原未提交Grants.cpp重新引入online_required／offline_ttl_seconds的只读兼容层，与用户明确删兼容层的授权冲突。本轮先保存`build/remaining-backup/pre-review.patch`及两份原文件，再撤去兼容段和专用通过断言，恢复现行严格字段契约。没有改任何业务JSONL以迎合旧字段。本地.gitconfig不读取、不提交；构建目录、凭证、EXE不入库。

实际命令及结果（证据目录`build/remaining-backup`）：

| 命令 | 结果 |
|---|---|
| `git diff --binary --output=build/remaining-backup/pre-review.patch` | exit0，保留修改前所有tracked差异 |
| `git bundle create build/remaining-backup/before.bundle HEAD`；`git bundle verify` | exit0，完整历史至ad57dac |
| `cmake --build --preset debug --target cred cred_folder_validation_tests cred_grants_tests --parallel` | exit0 |
| `ctest --preset debug -R '^(cred_folder_validation_tests|cred_grants_tests)$' --output-on-failure` | exit0，2/2，0.93秒 |
| `node tests/integration/gateway_reference_tests.mjs build/vs/bin/Debug/cred.exe` | exit0，真实Node请求链，合成回环传输；TLS和真实provider未验证 |
| `node tests/integration/gateway_pipeline_tests.mjs` | exit0，既有阶段边界检查 |

不运行全量／Release／UI矩阵；本轮无UI布局变化。后续仅指南／结构／限定暂存检查、正常commit与push并核对远端，实际结果在本节补记。

实际补充备份：18明确路径，439新增／22删除；`git diff --cached --check` exit0，普通hooks的commit exit0，提交`019094d9c71991ed6729fa9c2fa34b331e75b6e8`。正常push原私人Gitea开发分支exit0，ls-remote exit0且与此完整hash一致，无force／merge／部署。指南生成及check exit0，结构0错误／59条历史外部说明。提交后仅剩本地未跟踪`.gitconfig`，项目源码、文档、测试均已备份；该本机配置仍不读取或上传。随后只补记本段、STATUS及离线派生页并正常推送，最终hash由答复提供；本地final.bundle随最终HEAD生成校验。

## 57. 开发成果快进合入main

用户明确要求“Merge into main”，授权本次main合并及远端同步。起点开发HEAD为`fe4decbf7b25a964ea32d1010e32fecc07345278`；`git fetch origin main fix/round29-gateway-security-20261115` exit0，远端main与本地main均为`37b06f375f1713899c61723b73a761945160e270`。`git rev-list --left-right --count origin/main...HEAD`返回0／124，`git merge-base --is-ancestor origin/main HEAD` exit0，可直接快进。

先执行`git bundle create build/remaining-backup/before-main-merge.bundle main fix/round29-gateway-security-20261115`和`git bundle verify`，均exit0，保留两个分支完整历史。`git switch main`、`git merge --ff-only fix/round29-gateway-security-20261115`均exit0；`git diff --exit-code HEAD fix/round29-gateway-security-20261115` exit0，合并树完全一致，无冲突、无重写。`git push origin main:refs/heads/main` exit0，`git ls-remote origin refs/heads/main` exit0并返回fe4decb的相同完整hash。

本轮没有产品逻辑变更，不重复构建／产品测试，也不以历史PASS冒称本轮重新验收。工作区停留main，原开发分支保留；不删除分支、不强推、不部署、不修改任何运行服务。本机.gitconfig仍是唯一未跟踪材料，不读取或入库。随后只提交本节、STATUS及重新生成的离线指南到main；最终收尾提交与远端一致性由交回答复提供。

## 58. Astra首页视觉预览

用户要求使用GPT-6 Astra改善首页观感，先提供设计预览供人工复核。主代理显式以`model=gpt-6-astra`委派设计，阅读现有WelcomeUi、主题、功能入口及首页决策后，生成`build/homepage-design-preview/index.html`；没有改产品源码或业务契约。设计为浅灰绿背景、深绿色强调、左侧初始化向导／快速指南、右侧四个同级入口、细分隔线及同屏双语，退出入口降低视觉权重。胶囊仅打开模拟说明，不启动／停止服务；预览明暗切换为可选视觉探索，不代表已新增产品设置。

初次创建build子目录因权限失败；工具复核后只创建同一预览目录，未修改Windows ACL。子代理报告内联JavaScript语法检查通过并实际查看其截图。主代理执行`powershell -NoProfile -ExecutionPolicy Bypass -File build/homepage-design-preview/capture.ps1` exit0，Chrome无头本地文件渲染产出1440×960的`homepage-1440.png`，已实际查看；另保留子代理的`homepage.png`。没有外部字体、服务端依赖或真实数据请求。跨代理跟进消息在子任务中显示为空，最终预览以落盘文件及实际截图核对，不依赖空消息作为交付证据。

本轮只交设计稿；原产品保持，待用户复核后再实施。不运行产品构建或回归，不提交／推送或部署。预览产物位于本地build，不作为已经实现的GUI验收结果；本轮STATUS及派生指南只记录实际草案范围。

2026-11-23用户复核补充：将预览自绘的打勾盾牌换成原`src/pipeline/L2-Common/assets/CredLedger.svg`，以原字节base64嵌入自包含HTML，不重绘或修改品牌资源。左下原三项特性说明改为四个轻边框步骤框及方向箭头：“选择凭证夹→填写凭证→确认授权→开启代理”，注明向导可创建凭证夹，Git／账号隔离按需配置。稍收紧主标题与按钮间距，使流程说明和右侧入口在同一屏内呈现。再次执行既有capture.ps1 exit0，实际查看1440×960截图，图标正确、流程完整，无截断；未新增产品代码或运行产品测试。

同日第二轮复核：删除YOUR LOCAL WORKSPACE装饰文字；第四步改为“启用安全代理 / Enable the security proxy”，下接可选第五步“ACL 安全 AI 开发空间”，列明配置并启动隔离开发账号以及VS Code · Codex / Claude / OpenCode。收紧纵向间距，让五步流程和页脚在1440×960同屏完整呈现。首次普通权限capture返回exit0但截图时间仍旧，未将其视作新版证据；限定权限重渲染后检查新图，发现新增步骤使页脚超出，再调整间距并重渲染，exit0，实际查看最终截图完整。仍只改本地HTML预览，不配置账号／ACL或启动服务，不运行产品构建／测试；STATUS和离线指南同步记录。

同日图标复核：按用户要求，在预览的SVG中去掉盾牌外深色圆角方底；保留原盾牌、白色凭证页及绿色锁孔路径，画布收紧为`12 8 40 50`，显示尺寸44×52，使主体整体放大。暂不修改产品SVG／ICO资源。执行`powershell -NoProfile -ExecutionPolicy Bypass -File build/homepage-design-preview/capture.ps1` exit0，实际查看最新1440×960截图，透明底盾牌完整且与品牌文字对齐；没有运行产品构建／测试。同步STATUS及派生指南。

同日功能入口复核：细化凭证管理、权限管理、凭证代理和Git助手的说明，新增“ACL 安全 AI 开发空间”第五个首页入口，指向复用现有L3_6隔离流水线的设计说明，不增加第二套生产模块。右侧标题改为“核心功能”，略收紧每行纵向留白；删除“胶囊仅导航”说明，标题与胶囊使用独立预览说明。按用户“后续待办”要求记录两种状态：未设置凭证夹时开向导，已设置时直接启停代理；HTML不操作真实服务，也不宣称产品已支持该交互。开发空间首次配置、已有配置提供启动操作为设计建议，实际入口接线同列待办。桌面配置文档§1及STATUS同步区分五个首页入口与四个JSONL工作区。既有capture.ps1 exit0，实际查看1440×960截图，五项入口、左侧流程、页脚完整显示；不运行产品构建／回归。同步生成指南并检查漂移及限定diff格式。

同日用户价值复核：用户要求说明解决实际痛点。预览主说明改为“让AI使用模型与工具，不必把真实密钥交给它”，五项介绍改为集中管理、限时授权、代理代用密钥、减少Git重复配置、独立账号及ACL保护凭证夹。只读核对GatewayAuthorization、GatewayResponse、L1-GrantEvaluation及IsolationApply：启用授权校验的路由逐请求检查绑定／grant到期，当前无授权到期中断已有流的逻辑；ACL限制目标目录，不是通用沙箱。弹窗及桌面设计文档§1.1说明一小时示例的适用范围，并明确代用密钥不隐藏上游上下文，不承诺断开所有模型或阻断所有攻击，不扩入病毒扫描。初次rg使用不存在的旧目录及PowerShell文件通配路径，后以rg --files定位现有L1-Core／L3_2文件完成核对，无源码修改。capture.ps1 exit0并实际查看1440×960新版截图，五项与页脚完整显示。未运行产品构建／测试或真实服务操作；同步STATUS、离线指南并做语法／漂移／限定格式检查。

同日Astra文案细化：按用户明确要求再次以model=gpt-6-astra委派只读文案复核。代理消息仍发生空内容，改将完整任务写入本地build/homepage-design-preview/astra-copy-task.md并以路径补发后取得实际建议。采用其五项“用途＋控制范围”与详情层次，Git明确当前用户全局／单仓库及预览应用，权限补续期／撤销，凭证补关联及修订历史。用户进一步强调本机保管密钥及虚拟密钥说法，二次Astra复核建议“本机凭证代理”；主代理结合GatewayRequest／GatewayConfig／GitConfig核对，将客户端placeholder解释为代理访问令牌，明确回环监听、Bearer匹配、路由授权与真实提供方密钥的区别。它不是OS进程身份绑定，不保证复制后不可用；不新增令牌机制。只更改HTML草案和文档，原产品未动。渲染后五项文案增加英文第二行，收紧行间留白保留原视觉，重新截图核对；同步STATUS、设计§1.1与离线指南，执行语法／漂移／限定diff检查，不运行产品构建或真实服务操作。

同日虚拟密钥表述收口：用户明确不强调“替代”，并要求交Astra优化“本地中转提供虚拟密钥”。再次以model=gpt-6-astra执行只读文案任务，任务文件为本地build/homepage-design-preview/astra-virtual-key-copy-task.md；采用返回的“本地 API 中转 / Local API Relay”和“本地中转为AI提供虚拟API密钥，调用范围与有效期由你授权。”详情收为三句：本机运行、客户端经地址／虚拟密钥调用、启用授权后的有效期／续期／撤销及逐请求检查。技术边界保留设计§1.1，不在首页弹窗堆叠全部限制；不承诺外部接入、防复制或自动签发提供方密钥。只修改预览显示文案，生产标识／字段及运行服务不变。同步STATUS、设计和离线指南，实际截图及语法／漂移／限定格式检查作为本次验证，不运行产品构建或回归。

同日用户界面命名统一：按用户明确要求，主程序盾牌入口定为“CredLedger 安全卫士 / Security Guard”，常驻钥匙模块使用“本地 API 中转 / Local API Relay”，流程改为“启用本地中转”，弹窗、说明及可访问性提示同步移除面向用户的Agent／代理称呼。技术proxy标识、路径和接口保留现行契约；仅更新HTML草案及设计约定，生产界面／托盘／安装入口待正式首页落地时同步。首次Node直接写build文件EPERM且未落盘，改用apply_patch及限定写入更新，没有更改系统ACL。STATUS与设计§1.1同步；重新截图审阅及指南／语法／限定diff检查，不运行产品构建或真实服务操作。

同日开发者准确性复核：用户强调“间接提供，减少真实密钥进入上下文及AI误操作上传泄露”。主说明及中转双语文案相应改为减少暴露与误上传风险，详情解释本地中转完成上游认证、客户端无需填写真实凭证、配合ACL限制直接读取，以及可读副本仍可能泄露。设计§1.1补明虚拟密钥也是访问凭据，不能宣称密钥永不出本机或绝对不泄露。未新增产品功能，只更新预览、STATUS及派生指南；用现有capture截图审阅、内联脚本语法、指南漂移和限定diff检查，无产品构建或服务操作。

同日Astra整页优化：用户明确要求交Astra全面优化首页。以model=gpt-6-astra进行只读文案复核，完整任务位于本地build/homepage-design-preview/astra-whole-homepage-task.md。采用返回的主说明、五项功能与详情、流程“添加凭证／设置授权”、开发空间Windows账号说明及页脚。重点为“管理对象＋操作方式＋控制范围”：凭证关系／修订、设备与AI身份授权、虚拟密钥与上游认证、Git当前用户全局或单仓库及预览应用、标准账号及目录ACL。保留原盾牌与视觉布局，英文自然换行，没有缩小字体；首次capture查看后发现更长主说明挤压页脚，少量收紧纵向留白并给功能正文设置min-width:0，再次capture exit0，实际查看1440×960完整截图。页脚不再将全部本地数据称为JSONL。没有新增产品功能、改生产资源／接口或操作服务。同步STATUS、设计§1.1与离线指南；仅脚本语法、指南漂移和限定diff检查，不运行产品构建／回归。

同日用词修订：按用户要求将当前HTML预览全部“本机”改为“本地”，并同步设计§1.1当前主说明。仅文字修改，不批量重写历史回执或改变接口／部署范围。重新生成本地截图并同步指南，以预览无旧词、指南漂移及限定diff检查完成验证，不运行产品测试。

同日页脚优势补充：按用户要求在底部数据说明右侧、退出之前展示“修订历史 / Revision history”和“非硬删除 / Soft deletion”，提示说明编辑追加新修订、删除追加标记并保留历史。复用既有追加写入契约的事实，不宣称所有配置或系统操作可回滚。窄屏允许页脚换行，保留双语。只改独立预览、设计及状态记录；现有capture截图审阅、指南漂移和限定diff检查作为验证，无产品构建或真实服务操作。

同日优势说明细化：用户要求更详尽、有吸引力且准确，并查找其他既有优势。只读核对FolderModel追加修订／删除／恢复和编辑删除CAS、FolderController恢复入口、CLI及UI共享模块、契约字段规则。页脚变为可点击“变更有迹可循”“误删记录可恢复”“更多优势”；详情补充本地数据掌控、契约字段与展示、GUI／CLI复用、稳定ID及可编辑昵称、过期修订检测。明确历史不等于备份、恢复记录不撤销外部系统操作、契约受机器必填和授权约束、修订检测不等于跨文件事务，不增加产品能力。少量rg目录通配在PowerShell下失败后，以直接目录／文件查找完成核对。现有capture exit0并查看1440×960截图；同步STATUS、设计、离线指南，执行内联脚本语法、指南漂移及限定diff检查，无产品构建或真实操作。

同日品牌定位修订：用户指出项目重在管理及减少暴露，左上角不应使用安全卫士。保留CredLedger品牌，将副标题改为“凭证管理 / CREDENTIAL MANAGEMENT”，当前设计命名约定及STATUS同步，不批量重写历史措辞。本地API中转等名称和产品契约保持。只更改HTML预览与文档；重新截图核对、生成指南并检查漂移和限定diff格式，不运行产品构建或服务操作。

同日主标语定稿：用户确认采用“连接无界，授权有界。”及“Connect freely. Authorize precisely.”，独立预览的大标题与英文同步更新；左上角凭证管理定位保留。只改文案和设计记录，无产品功能变更。重新生成并查看截图，生成指南并检查漂移及限定diff格式，不运行产品测试或服务操作。
