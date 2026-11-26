# OPT-04：核心流程管线化与业务复用

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 文件版号：v1 · 日期：2026-11-19 · 状态：T0–T5 已实施并聚焦验证，限定备份见回执，待设计复核 · 读者：用户 / Sol / 设计复核者 · 来源：用户要求超越原任务书的保守实现、整体优化逻辑与复用；OPT-03 实际源码、回执及开发地图。当前进度只在 [STATUS](../../log/STATUS.md)。

## 1. 目标授权与交付尺度

用户希望项目像参考架构一样分层、管线清楚、依赖明确、易复用和审阅。OPT-03A/B 已建立应用入口与环境注入，但 Native 主要正文仍在一个函数，仅用注释标识阶段；本轮以实际结构达到目标，不以“上一计划允许这样做”为完成标准。

这是同一份串行任务：Native → Broker/Node 请求 → JSONL/配置编辑 → 授权/Git 命令 → 代理生命周期 → 收尾。Sol 可以主动提取同义重复逻辑、调整必要文件/接口和补直接调用方，不需为每个常规实现选择重新请求批准；在回执说明理由与证据。不能只完成 Native 示范就宣布本轮目标完成。不同阶段可做检查点提交，但不要求每阶段交回设计会话重新授权。

目标范围内主动优化，边界仍明确：保持既有可见 UI、双语、一级列表/只读详情、二级编辑、公开 API 兼容和协议/权限/错误优先级/存储行为；发现独立业务缺陷记录并隔离，不把规则改变伪装为重构。不触及真实凭证、安装服务/任务/helper、客户端 home 或 provider。不能把敏感操作做成可配置脚本。

## 2. 什么才算管线化

- 主编排能直接读出阶段顺序、输入来源、失败出口和不可逆操作；解析、策略、I/O 和展示不再混在长段实现里。
- 阶段是实际调用的具名函数或有状态组件，具有窄输入/输出和可测试行为；只有注释分段、调用一层仍装着全部旧正文的包装函数不算完成。
- 阶段按职责拆，不按行数、固定八层或“一步一个文件”拆。相邻私有函数可在同一实现文件；真正被多个消费者复用的规则再公开。
- 数据流显式传递；不建立含全部请求/秘密/窗口的万能可变 Context，不以全局变量串联阶段。结果包含所需事实和错误，不能伪装成“已授权”绕过后续检查。
- 同义公共能力实际服务至少两个生产调用点时才称共享；单消费者的合理阶段称内部模块，不凑复用数量。测试替身属于验证消费者，不冒充第二个生产消费者。
- 数据验证阶段可以无副作用；写入/审计/外发阶段显式声明副作用、次数和失败后果。状态机适用于异步生命周期，不能强行改成同步直线管道。

不需要通用 PipelineRunner、任务 DAG 引擎、阶段落盘/重放、自动重试或回退。JSONL 继续描述界面/配置，可信处理器决定业务；布局和主题留在 UI。目录分层与 CMake 实际链接分开报告，允许仍用现有目标，不为拆库制造循环依赖。

## 3. 五类流程的具体落点

### 3.1 请求：Native、Broker、Node

Native 主线：请求初始化 → 请求解析/路由准入 → 按需加载 → 授权 → 请求准备 → start 审计 → 传输/响应处理 → finish。拆分起点为 `src/application/CredConfiguredHttpUseCase.cpp`。纯解析应产出模型/stream 等窄数据；服务/凭证请求准备明确秘密所有权；响应处理使用有界状态对象保存 head/字节/跨块尾部，而非藏在大函数捕获列表中。主入口只编排阶段与失败收尾。

保留 create_request_id 在 try 外、原 folder/UTC/grant 读取点与次数；每个拒绝仍走对应原终态路径。start 审计拒绝不 Send，head sink 前设置 started，finish 的异常/覆盖规则不改变。提取秘密和请求头对象时先列旧作用域与销毁顺序，避免返回/移动/复制导致额外秘密副本或提前/延后清零。阶段结果不持有悬空 FolderRow 指针；原未覆盖的字符串副本限制如实保留。

Broker 不只把 HandleHttpRequest 搬家：从 `CredBroker.cpp` 分开已认证输入、模型/binding 证据、grant、请求构建、最终发送检查、缓冲/流式响应及审计。HMAC/run/replay 和非 HTTP Git 请求分派仍由其原适配层负责；应用阶段必须消费绑定于原请求的可信验证结果，不能增加接受 caller 自称已授权的公开入口。生产旧入口要实际委派到新编排。保留 F1、F2、base64 流帧、错误优先级及审计差异。

Node 的 `cred-gateway.mjs` 同样拆为可顺读的 JS 阶段和模块，复用已有 model-policy/redactor，而非引入 C++ FFI 或第二套规则。direct/proxy、enforce_auth、CLI grant-check 时机、认证和取消/流式处理保留原义。先用现有差异地图核对，再共享同语言内确实同义的能力；不能把三入口强制统一为相同检查顺序或错误协议。

### 3.2 管理：JSONL 与配置编辑

主线：定位当前对象/来源 → 加载快照与字段契约 → 生成安全显示投影 → 形成草稿 → 校验 → 调用原保存服务 → 输出变更描述 → 刷新所属对象。一级列表/详情和二级编辑外观保持。

检查 `WorkspaceContract/Fields/Session`、`CredFolderController/RecordDialog`、`UserConfig/UserSettingsPage`、`CredGatewayEditor`：将 HWND 取值/呈现与纯字段转换、草稿差异、验证错误、保存结果投影分开。公共机制由至少两个实际编辑器使用；FileContract 动态字段与敏感/只读约束保持。不重新写 append/revision/CAS，也不把用户配置替换文件语义强制套成 JSONL 追加修订。

保存结果应携带对象身份、是否写入和需要刷新的事实，由 UI 层恢复选择/滚动；业务层不发 WM 消息。失败留稿、取消不写、切夹/返回不串用快照。请求依赖与管理依赖分开命名，避免所有东西塞进同一个 Service。

### 3.3 授权与 Git：专用命令

授权主线：收集用户意图 → 生成候选/预览 → 用户确认 → 独立重读重验 → 原 writer 锁/CAS/写入 → 结果投影。将 `CredPermissionDialog/Forms` 中可脱离 HWND 的候选和提交编排移入适合的应用模块；确认由 UI 显式返回结果，不能迁移成默认 true。权限天花板、重复授权、时间窗、模型子集、dry-run、撤销与审计顺序维持。不要将重验挪到确认前后不等价的位置。

Git 主线：明确仓库/scope/凭证来源 → 原 BuildGitHelperPlan → 预览/确认 → Apply/Remove → 结果。UI 负责收集和确认，既有 adapter 负责 Git 实际读写，应用层承接可测试的操作编排；当前仅用于绘制的函数不必迁到 application。原可信 host、优选 key、force/conflict 和 Remove 不要求 key 存在的语义保留。共享的是意图/草稿/结果模式，不是把 Git 和 grant 硬塞同一 writer。

### 3.4 生命周期：显式状态转换

以 `ProxyRuntime::Begin/Observe/Tick` 为起点，分开命令判定、异步后端执行、观测归并、UI 状态投影。提取不含 HWND、GatewayController 或 NativeEndpoint 所有权的状态/转换模型，通过枚举/结构表达操作与观测，保留外部 API；Win32 时钟/工作槽/Node 与 Native 具体调用留在执行适配层。

状态需要表示 known/running/owned/busy 及停止意图，不能简化为单个 ON/OFF。纯判定输出允许的命令/状态变化，调度器再执行；重复点击、未知保留最后事实、停止失败不自动反复 Stop、接管/回滚、多实例及晚到回调均保持。对象销毁与邮箱生命周期不因拆模块改变；不增加自动重启、后台轮询频率或服务权限。

### 3.5 共享模块的治理

执行前后各有一张简短复用表：原重复点 → 唯一实现 → 实际调用点 → 保留专用原因 → 行为证据。删除被替代的重复实现，不留两套“新旧管线”长期并行。兼容旧函数只能是薄装配/委派，不再复制规则。

`src/application` 放用例编排，`src/core` 放可独立理解的规则/契约，`src/adapters` 放平台/协议执行，`src/ui` 放呈现/输入/确认。Node 保留在 gateway 域按相同职责拆。先检查现有函数是否已满足职责，复用它，不为图漂亮新建等价模块。复杂度以职责与依赖改善证明，不能仅用新增文件数、总行数下降或阶段名数量证明。

## 4. 顺序待办（24 项）

### T0：基线与架构落点

- [x] T0.1 保存实际 HEAD/dirty、任务输入与相关测试注册；核对 OPT-03 回执及 78 组特征数据，保留 UI 开放问题和既有证据。
- [x] T0.2 形成五类流程的阶段表：实际函数、输入/输出、调用者、副作用/失败、秘密/对象寿命、重复点；源码调用图与目标图分别记录。
- [x] T0.3 基于真实调用点确定文件及依赖调整，识别会改变契约的独立问题并分列；按修改范围选择基线回归，不先跑全仓矩阵。

### T1：请求管线

- [x] T1.1 Native 实现解析/准入、请求准备、响应状态组件等真实阶段；主用例只串联顺序与原收尾，明确所有权，保留原 API/依赖点。
- [x] T1.2 旧/新特征对照及阶段测试覆盖早退、副作用次数、审计异常、sink 拒绝/异常、跨块和超限；禁止只有注释分段的完成结论。
- [x] T1.3 Broker HTTP 提取可信输入边界与实际阶段编排，生产入口委派；保留 HMAC/replay、F1/F2、缓冲/流式和非 HTTP 分派。
- [x] T1.4 Node gateway 分开解析、授权、准备、传输/响应模块，生产入口接入且复用现有 policy/redactor；现有 direct/proxy 特征与专项通过。
- [x] T1.5 对照三入口差异，提取确实同义的共享能力，记录专用原因与真实生产消费者；新增来源/权限/流式越界反例，不追求统一错误输出。

### T2：编辑与专用命令

- [x] T2.1 从至少两个编辑器提取共用字段转换、草稿/验证/结果投影；UI 只取值呈现，现有存储服务仍处理各自写入语义。
- [x] T2.2 凭证、用户偏好与代理配置编辑实际接入，保留一级列表/只读详情、二级编辑、秘密限制、保存失败/冲突留稿和按对象刷新。
- [x] T2.3 授权候选/提交编排脱离 HWND，确认与重验顺序明确，原 grant writer 唯一；权限 UI 生产调用新用例。
- [x] T2.4 Git 应用/移除流程与 UI 分离，调用已有 Build/Apply/Remove，预览确认及 scope/conflict 语义保留；原 CLI/公开接口保持。
- [x] T2.5 对管理/授权/Git 补窄输入与失败短路测试，证明取消/校验拒绝不写、错误留稿、不同夹不串用，不能仅断言新函数被调用。

### T3：代理生命周期

- [x] T3.1 提取命令允许条件与观测归并的状态模型，不含窗口/平台对象；写明旧状态到新状态及待执行动作。
- [x] T3.2 ProxyRuntime 生产路径使用该模型与现有后端执行器，保持实例所有权、工作槽、异步 mailbox 和宿主/托盘生命周期。
- [x] T3.3 以假时钟/后端事件覆盖重复、忙、未知、失败、接管、部分停止、回滚和晚到回调；关联 UI/托盘行为只做受影响验证。

### T4：边界与验收

- [x] T4.1 删除替代后的重复实现，检查新 application 不直接依赖 UI/平台实现；精确登记日志/清零等既有例外。根据新增流程更新现有边界检查和必要反例，不能放宽成整目录豁免。
- [x] T4.2 重核最终阶段输入/输出/错误/资源寿命，测试生产入口确实走新管线；记录真实共享消费者与仍专用能力，未迁移点有事实而非“以后再说”。
- [x] T4.3 运行受影响 Debug 构建与各流程专项、Node 专项；修改后只补相应检查。最终 GUI 一次同屏双语冒烟，不默认分语言/DPI/尺寸/双配置全量或正式 SkipLive。
- [x] T4.4 对每条主流程提供“编排入口 → 阶段 → 领域规则 → adapter → 测试”的短阅读路线；由代码支撑，注释/图不能替代实现。

### T5：交付

- [x] T5.1 更新开发手册唯一事实地图、源码/配置/测试索引和本任务复选框；STATUS 分开本轮完成、已知开放问题和未验证项。
- [x] T5.2 新建 `docs/log/OPT-04-EXECUTION-RECEIPT.md` 并登记父索引；记录实际命令/退出码、偏差/主动优化、原/新调用图、复用表和兼容证据，保留旧回执。
- [x] T5.3 生成页/结构/链接/保全检查通过；根项 <16，不清理用户材料，未提交经验库等输入保留。按需使用串行检查点，不把部分阶段完成称整轮完成。
- [x] T5.4 按已授权个人 Gitea 开发备份审阅明确范围并正常 commit/push；排除真实配置/秘密/build，不强推/合并/部署。回报 hash、分支与结果，交回设计会话。

## 5. 测试与推进尺度

此次实际改动横跨多个业务流程，测试应覆盖对应行为，不能用一次 UI 冒烟代替请求/授权/写入/生命周期验证。优先复用现有 configured HTTP、Broker/F1/F2、Node gateway、edit commands、grant writer、Git、workspace、ProxyRuntime 合成用例；新增阶段测试覆盖难以从集成入口定位的关键失败。无需为每个 getter 或纯包装写镜像测试。

每阶段记录采用的检查及理由；一轮检查通过且无后续相关改动，不反复执行。发生失败保存现场并定向分析；若需多次复现，先声明有界预算。旧 UI 原始残影和历史 abort/焦点不阻塞独立任务、不被改成已修复；本轮引入的新失败必须归因处理，不能借旧问题掩盖。

对范围内的例行结构/接口选择自主决策。若某项涉及未获授权的外部变更或必须改变业务契约，先完成其他可独立工作，明确具体冲突；不得以“原任务没列每个函数”为由停止主动优化。所有真实写入只在合成夹、临时 home/仓库和假 backend；生产能力测试不能修改实际安装环境。

## 6. 给 Sol 的执行指令

```text
Implement docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md,
T0-T5 (24 tasks), as one sequential architecture task.
The user explicitly asks for outcome-driven improvement beyond the earlier
conservative brief. OPT-03's dependency injection and numbered comments
are groundwork, not the intended final pipeline architecture.

Deliver real named stages with explicit inputs, outputs, failure paths and
resource ownership across Native, Broker/Node HTTP, JSONL/config editing,
grant/Git commands, and proxy lifecycle state transitions. Connect production
callers and remove replaced duplication. Reuse existing domain rules and
adapters; do not create a generic workflow engine or force unlike policies
into one pipeline. A file move or a wrapper around the old monolith is not done.

Act autonomously on ordinary design/implementation choices and actual duplicate
logic within this scope. Preserve public APIs and behavioral contracts,
authorization/check order, audit, CAS, secret lifetime and current UI design.
Keep primary lists/read-only details and secondary editors intact.

Use affected Debug/domain/Node tests and one final bilingual UI smoke, not
automatic full suites or language/DPI matrices. Preserve evidence and open
OPT-02 issues. Update maps, indexes, STATUS and the new OPT-04 receipt.
Perform reviewed scoped personal Gitea commit/push backup under the existing
authorization. No force push, merge, deployment, real credentials/home/tasks/
helpers or provider requests. Return a Chinese receipt for design review.
```

## 本批交回

24 项实际实现、命令/失败、共享生产消费者、秘密寿命及备份证据见 [OPT-04 回执](../../log/OPT-04-EXECUTION-RECEIPT.md)。完成表示本批代码/合成尺度，保留 OPT-02 开放项和真实桌面/live 未验证边界。

用户随后要求：尚未发布，删除不必要的内部兼容和预留接口；以少量共享模块统一流程，核心应远小于 10,000 行。此要求覆盖本文保留内部旧 API 的限制；追加实施与未达成的精简目标见同一回执 §9。定时调用现有读取模块更新快照是可采用的简单方向，不预设必须增加缓存失效框架。

用户进一步授权“你建议删掉的删掉即可”：旧产品/迁移、Native 重复后端、密钥轮换和授权预留等已连同消费者删除，placement 收窄、主机目标改取 JSONL；当前实际交付以[同一回执 §12](../../log/OPT-04-EXECUTION-RECEIPT.md#12-授权删除与单后端收缩)为准。早期复选框记录当时 T0–T5 的实施，不要求恢复已授权删除的阶段或兼容层。一万行目标包含全部自有产品，排除第三方、测试、工具和构建，尚未达标。

后续 JSONL UI/CLI 精简见[同一回执 §13](../../log/OPT-04-EXECUTION-RECEIPT.md#13-jsonl-字段驱动编辑与-ai-cli-精简)：记录与偏好共用编辑窗口，记录/偏好/路由/API 共用字段转换；标签/顺序/可选字段由 JSONL 驱动，CLI 默认 JSON 并按契约查询动态字段。GUI/CLI 共用 core，不增加子进程包装。完整产品 24,351 行，少于一万与启动 JSONL 缓存仍未完成。

## 7. 按同类问题类推的完整精简路线

用户进一步要求把双语词表数据化、共享自适应布局、寻找成熟开源实现，并将这些思路类推到整个项目。本节扩展同一任务，不要求重新恢复已删功能；区分已实施和后续方案。当前源码事实、命令与预算见[回执 §14](../../log/OPT-04-EXECUTION-RECEIPT.md#14-jsonl-文本共享自适应布局与开源复用调查)。

### 7.1 采用的设计规则

1. **同一事实只定义一次。** JSONL 放字段、标签、可选项、显示文本和受支持配置；C++ 保留可信业务操作、平台所有权与协议。数据变化不再要求复制表单/输出分支。UI 文本采用稳定 ID，业务 ID 和用户数据不进入翻译替换。
2. **同一结构由一个实现呈现。** 列表、只读详情、字段、操作按钮、错误反馈分别共享；专用页只声明数据源、字段映射和必要动作。布局根据实际字体/可用宽度测量，再排后续内容；保持字号，内容超出时使用既有滚动，不靠每页机器/DPI/字符串特例补丁。
3. **GUI 与 CLI 接同一用例。** GUI 收集/确认输入，CLI 解析机器请求；之后调用相同查询/写入服务，入口只负责输出。默认不让 GUI 启动 CLI，也不建立一份 CLI 专用规则副本。当前简单 CRUD 服务与 grant/HTTP 专用业务共享机制但保留各自检查顺序。
4. **先复用现有生产模块，再选库。** 用库要能够指出被删的实现及新增适配；不能把整份业务代码算成第三方可替代量。只引入实际调用的模块，锁版本/许可证，离线可构建；不默认把所有候选一起引入。
5. **用实际删除证明简化。** 每个切片记录原实现→唯一实现→至少两个真实消费者→删除文件/函数→保留的专用原因。分别列源码和 JSONL 数据；搬到配置不冒充业务净删除，拆文件不冒充分层。

### 7.2 顺序与具体出口

| 优先级/状态 | 切片与实际落点 | 删除/合并对象 | 出口与最小验证 |
|---|---|---|---|
| S1 本轮完成 | UiLocale → resources/workspace/ui_text.jsonl；固定文本统一 Get/Text(ID) | 编译词表 inc、散落的双语参数和首页独立拼接；RC 只保留图标及资源打包 | 文本 ID 全部可解析，旧已用文字不变；产品/现有 UI 冒烟 |
| S2 本轮完成 | UiTheme::MeasureText + WorkspaceFields + UiControls::LayoutButtons | 首页/表格/导航的重复测量，字段固定行高，Git/设置分支布局算术 | 长/短标签推动后续行，字号不变；一次现有 editor 专项；当前宿主的滚动/Tab |
| S3 已实施 | CredPermissionForms/Dialog、CredServiceApiDialog 普通字段/转换/操作区接入 WorkspaceFields、LayoutButtons | 删除旧列表转换、字段/标签工厂及重复按钮排版 | 编辑与权限专项通过；endpoint、scope、模型选择和签发确认保留，专用紧凑行仍有固定布局 |
| S4 查询切片已实施 | GUI PopulateTable 与 CLI list 共用 query_folder_rows / folder_search_text；写入继续调用原 append/EditCommands/upsert | 可见行/搜索字段循环统一，保留入口的大小写/时间投影 | 核心查询专项通过；不为合并 GUI 普通 CRUD 与 CLI 专用 upsert 另造 API；完整写入入口收缩仍可审阅 |
| S5 已实施 | CredEntityWrite 新增唯一 CommitEntityWrite，三个实体生产调用 | 追加→专用核验→失败回滚→成功结果的三份骨架合一 | entity/placement 专项通过；锁/CAS/备份/专用校验和成功后审计保留 |
| S6 已实施切片，CLI11 暂不采用 | CLI 单命令分派表、统一整数转换、平台 UTF-8 转换 | 重复 if 分派、整数异常处理、UTF-8 实现 | CLI11 2.7.2 独立编译/16案比较完成；当前解析器约85行，17命令声明/投影成本未证明净收益；不引入第二解析器 |
| S7 传输及所有权切片已实施 | WinHTTP/Broker 文件及进程使用固定 WIL；选择器使用 WIL 内存/SDK ComPtr；Node SOCKS 使用 socks-proxy-agent | 删除手写 SOCKS/TLS 装配，149→36行；Broker净删3行，选择器行数持平 | Debug、Broker、Node、真实回环SOCKS/TLS和一次双语冒烟通过；固定版本、许可、发布字节与离线运行核实；全部所有权迁移仍未完成 |
| S8 已实施 | gateway-snapshot 启动预读五类 JSONL；原 loader 按文件事实按需重读 | 跨请求重复解析及全行查找 | Node现有回环专项通过；placement/grant 每请求判定，不缓存授权结论；无定时器/版本总线 |
| S9 本轮持续 | source-metrics、STATUS、回执和保全 | 重复状态、错误行数口径与无实际删减的完成宣称 | 每批只做受影响构建/现有检查，数据与源码同时列出，保留原用户输入与 scoped backup |

以上标注各切片的实际范围；查询统一不代表所有编辑命令已合一，传输所有权不代表全项目所有权迁移。当前实现、星数和公开反馈见[回执 §16](../../log/OPT-04-EXECUTION-RECEIPT.md#16-开源选型核实与生产替换)。不为暂不采用的库提前建立适配器或第二实现。

### 7.3 已核实的开源候选

2026-11-19 读取官方 README/许可证和部分源码；初次调查在 `build/text-layout-reuse/`，追加星数、公开反馈、实际替换和编译证据在 `build/library-adoption/`。用户最新授权由执行者核对开源质量并选择；本轮采用 socks-proxy-agent 并扩展既有 WIL，其他候选不强行引入。GitHub星数、Snyk页面、npm真实消费者和公开issue分别说明普及度、维护评价与已知缺陷，不把星数当作质量保证。

| 库/许可证 | 当前可替代部分 | 采用判断 |
|---|---|---|
| [socks-proxy-agent](https://github.com/TooTallNate/proxy-agents/tree/main/packages/socks-proxy-agent) / MIT | SOCKS5握手、分片读取和TLS agent装配 | 已采用10.1.0，七个固定MIT运行包原样离线纳入；要求Node>=20。调用边界、超时/错误映射和IPv6修正留在自有代码；传输文件净删113行 |
| [WIL](https://github.com/microsoft/wil) / [MIT](https://github.com/microsoft/wil/blob/master/LICENSE) | Windows RAII；resource.h 的文件/进程/WinHTTP/COM内存所有权 | 已采用固定1.0.250325.1并扩展Broker/选择器；SDK ComPtr处理COM接口，无新增WIL头文件；不用错误/日志宏改变业务返回 |
| [CLI11](https://github.com/CLIUtils/CLI11) / [BSD-3-Clause](https://github.com/CLIUtils/CLI11/blob/main/LICENSE) | 子命令、参数类型/范围、帮助、Windows Unicode argv | v2.7.2探针已在MSVC/C++17编译。当前解析已精简，替换需命令声明/消费者迁移/错误映射，尚无净删减证据；本切片不采用 |
| [Yoga](https://github.com/facebook/yoga) / [MIT](https://github.com/facebook/yoga/blob/main/LICENSE) | Flexbox 排版计算 | 暂不引入。main 的 C++20 要求与当前 C++17 不同；HWND、测量、DPI、滚动仍需桥接。先完成共享表单/布局，再以一个页面检验净收益；不据此更换 UI 技术栈 |
| [Boost.Beast](https://github.com/boostorg/beast) / [BSL-1.0](https://github.com/boostorg/beast/blob/develop/LICENSE_1_0.txt) | HTTP/WebSocket 协议组件 | 当前不引入。项目调用 WinHTTP/Node 系统 HTTP，未手写完整 HTTP/TLS；换 Beast 还需 Asio/TLS/取消/错误适配，没有净删减依据 |
| [libcurl](https://github.com/curl/curl) / [curl license](https://github.com/curl/curl/blob/master/COPYING) | 成熟跨平台传输/代理和流回调 | 可作未来跨平台传输候选；当前 Windows 产品已有集中的 WinHTTP，暂无实际净删除证据 |

实际生产采用限定为 socks-proxy-agent 和 WIL；其余为调查或独立探针。第三方许可、分发成本与自有适配代码一起审阅；新代理依赖目录共107文件、756,142 bytes，104个上游文件与官方归档逐字节相符。

### 7.4 控制复杂度与预算

优先审阅最大的混合模块：CredCli、CredFolderModel、CredFolderUi、CredEntityWrite、CredServiceApi、CredBroker 和 CredPermissionDialog。按函数/调用点辨认普通 CRUD、协议/授权和额外功能；文件大不自动等于全部可删。用户已授权的旧后端/兼容路径持续保持删除；保留能力的新删除项必须列出实际消费者及影响，不能把未获授权的业务改变包装为复用。

每批同时报告“可执行源码”“打包 JSONL”“两者合计”和相对同口径基线的变化。最新源码23,606行、打包JSONL659行、合计24,265行，较§15净减116行；第三方、测试、工具、构建不计，自有UI/适配/宿主仍全计。严格少于一万仍是未完成目标；后续继续删除真正的重复实现，不靠重分类达标。

## 8. 编号分层与首页首次进入

用户继续要求像参考项目L0/L1一样建立可审阅的实际结构，并在同层继续识别复用。当前入口为[src/pipeline](../../../src/pipeline/INDEX_2.md)；本节取代§3.5的旧application路径安排，不恢复已删除的Native后端。参考仓仅观察L0–L7结构及职责入口，不复制其阶段数或业务框架。

| 层 | 本轮实际生产代码 | 同层删除/复用 |
|---|---|---|
| L0-Input | JsonlReader，四个folder/grant入口 | BOM/CRLF/物理行号/空行与JSON解析唯一实现；领域诊断及文件策略仍在原调用点 |
| L1-Projection | SnapshotQuery；GUI/CLI实际列表查询，EntityWrite/ServiceApi/AuthResolver唯一性扫描 | 同一快照检索规则单份，匹配谓词保留各自语义，不另设缓存 |
| L2-Commands | 原EntityWrite/EditCommands直接迁入 | 六处CAS、三处预览共用；准备/提交/核验/回滚已有复用保留，移除旧路径副本 |
| L3-UseCases | 原Grant/Git/BrokerHTTP用例直接迁入 | 统一编号入口及实际依赖检查；保留已存在的专用具名阶段，不将搬家称为净删减 |

UI/CLI是输入输出端，adapters是平台/协议端，core仍保留模型及未分离的存储。编号层不要求每个功能都调用全部层；没有新建通用执行引擎或用泛化削弱认证边界。后续同层复用重点：L0其他JSONL配置读取的真实差异、L1字段/当前修订投影、L2普通CRUD与实体writer的重验边界、L3签发和Git的共用意图/结果。仅在实际重复和消费者明确时再实施，不先造公共接口。

首页修复覆盖WM_CREATE中提前ShowWindow、布局强制即时擦除/绘制、75ms轮询时相同状态全页重绘；统一为布局后显示与按变化刷新。保留现有设计。最终代码量、命令/失败和待实机复核项见[同一回执§17](../../log/OPT-04-EXECUTION-RECEIPT.md#17-编号分层共享阶段与首页首次绘制)。

## 9. 全 src 分层与分支执行批

用户确认的本批范围是全部自有产品，而非只给原 core 增设编号目录。基线 `9beee817`，194 个自有实现/资源文件，源码 23,602 行，JSONL 659 行；第三方、测试、工具和构建另计。以下安排覆盖旧 host/ui/core/adapters/resources 和此前局部 pipeline，旧位置不留业务副本。最新范围取代早期固定 gateway 路径；vendor 原地逐文件保全。

| 目录 | 职责与实际链路 |
|---|---|
| L0-Pre | GUI/CLI 进程入口、参数与启动装配；向下调用工作区及功能分支 |
| L1-Core | 公共值类型、grant 判定、UTC、代理状态、HTTP/协议契约、脱敏；不依赖窗口或具体平台执行 |
| L2-Common/Storage | JSONL 读取→快照/字段投影→草稿/普通编辑；仓库、修订、锁/CAS、审计落盘唯一实现 |
| L2-Common/Platform | Windows 转换、应用路径、日志与 PCH；与纯规则明确分开 |
| L2-Common/Presentation | JSONL 界面契约、字段/列表/布局/主题/语言/弹窗共享能力 |
| L2-Common/Resources | RC、图标、打包 JSONL；配置也是自有产品，单列统计 |
| L3_1-Credentials | L4_1_1-Query → L4_1_2-Mutate → L4_1_3-Present；凭证查询、实体写入及页面 |
| L3_2-Permissions | L4_2_1-Resolve → L4_2_2-Authorize → L4_2_3-Present；授权解析、候选/重验/写入及页面 |
| L3_3-Proxy | L4_3_1-Policy → L4_3_2-Request，L4_3_3-Runtime → L4_3_4-Present；请求与异步生命周期是两条明确支线 |
| L3_4-Git | L4_4_1-Plan → L4_4_2-Execute → L4_4_3-Present；计划/确认、实际 Git/SSH 与页面 |
| L3_5-Preferences | L4_5_1-Config → L4_5_2-Present；配置读写及共享表单消费者 |
| L5-Workspace | 首页、主窗口、导航/动作装配和图标；消费功能分支与公共呈现 |

用户随后明确层数可按实际职责增减；以下树是本次代码对应的结果，不是固定六层模板。编号表达职责和阅读顺序；调用图仍区分输入端、领域阶段、执行端、返回呈现，不要求运行时每个请求遍历所有目录。L0/L5 是装配端，L4 的 Present 是输入/结果端；不能把递增数字误作所有 include 的单向规则。领域跨分支依赖只允许实际契约/查询，不让 shared presentation 依赖功能页面；已有混合模型必须如实拆分或在回执列出限制，不以目录搬迁宣称全部纯化。

执行顺序及出口：

1. **全量映射。** 保存 HEAD、dirty、四份用户文稿与全部 vendor 摘要；逐文件确定去向，194 项均映射且无碰撞。保留本地 `.gitconfig`，不读取内容。
2. **迁移与接线。** 精确移动文件，修正实际 include/import、CMake/PCH/RC、脚本和测试调用；更新当前链接，历史字面路径由回执映射解释。禁止广义字符串替换，更不能改 MIME 等业务字面量。
3. **真实分层与同层复用。** 识别模型中纯快照/字段处理与 I/O 的边界；共享下拉选项装配供多生产页面使用，保留默认选择和确认语义。既有具名请求/授权/Git/写入阶段及首页修复继续实际使用。不引入通用 pipeline 框架。
4. **结构与预算。** 重建按实际深度的直接子项索引、目录登记和层依赖检查；统计按新层/分支及功能输出，所有自有代码继续纳入预算，迁移量与净删量分开。
5. **聚焦验证与交付。** 一轮受影响 Debug 构建、必要领域/Node/入口专项、一次同屏双语冒烟；失败保留并有界排查。更新 STATUS、同一 OPT-04 回执 §18 和离线页，保全审阅后按已授权范围正常 Gitea 备份。真实桌面/live 与严格少于一万未达到时明确列出，不以结构完成替代。

本批实施结果：194个原产品文件全部映射迁入，投影/存储分离、共享选项和真实依赖方向已接通；原目标分次完成当前Debug构建，聚焦领域/Node/编辑/双语验证及结构/生成检查通过。源码23,629行、JSONL659行，源码较§17净增27；结构交付不等于一万行达标。实际失败、全部映射及限定备份见[回执§18](../../log/OPT-04-EXECUTION-RECEIPT.md#18-全-src-分层与分支迁移)。

## 10. 文件阶段命名与同类函数合并

用户指出上一批只移目录而保留旧文件名，层级过深且重复函数未充分整理。本批保留层/功能分支目录，把阶段号移入源码文件名：例如L3_1-Credentials/L4_1_2-Mutate/CredEntityWrite.cpp改为L3_1-Credentials/L4_1_2-EntityWrite.cpp；头文件使用同名阶段前缀，扩展名保留实际C++的.cpp/.h。Node阶段直接放代理分支，资源集中L2-Common/assets，不再嵌套gateway/workspace分类目录。不是所有阶段必须设子目录，层数随实际需要调整。

执行顺序：保存基线及用户材料→逐文件精确映射/改名→同步include/import/CMake/PCH/RC/启动包装/检查器/指标→按相同职责审计和合并函数→聚焦构建/相关业务及一次双语冒烟→重建索引/更新STATUS与同一回执§19→授权限定备份。目录数量/最大源码深度和逻辑净删减分别核算；不能用改名宣称减少代码或零重复。

同类函数优先集中在既有共享模块：相同语义的大小写/裁剪归L1 Text，保持不同空白字符集及Unicode差异；多个页面重复的选项填充使用既有UiControls，保留身份映射/默认选择。继续核对writer校验、错误结果和页面生命周期；实际无调用函数才删除，策略不同的相似函数保留并说明。保持确认、CAS、审计、协议和UI设计；不新增通用框架、不以密集排版追行数。


本批结果：196个原文件完成阶段改名与精确引用更新，自有目录32→12；所有非资源源码路径最多4段。L1文本/L2快照/Broker响应和三个页面下拉已真实复用，删除七个无调用函数，产品源码23,629→23,453（净减176），JSONL659不变。Debug构建、领域10/10、Node3/3、一次双语冒烟及结构反例/依赖检查通过；保留策略差异和剩余重复候选，不宣称零重复或达成一万行。最终命令、保全、映射和备份见[回执§19](../../log/OPT-04-EXECUTION-RECEIPT.md#19-文件阶段命名目录收缩与重复函数合并)。

## 11. 四个同级功能、独立文件夹与共享 JSONL 工作区

用户确认凭证、权限、代理、Git 是同级核心功能，共用左栏：当前功能标题、工作区、概览、该文件夹 JSONL；下部四个核心功能按钮及返回。§20最初误做成四功能各自选择文件夹；用户后续明确只有凭证夹由用户选择，另三功能使用项目默认目录，此处以§12为当前规则。切换功能加载其浏览目录，业务来源独立，不自动创建或搬迁真实凭证数据。

本批实施顺序：打包 workspace.jsonl 统一注册→首页/菜单/侧栏共用注册→删除隐藏导航及控件消息桥→文件名选择/过滤/概览统计→每功能文件夹/历史→共享二级字段编辑器和动作注册→真实代理滑块→聚焦构建和现有检查→当前文档/离线页/限定备份。新增声明不执行任意代码；动作调用既有已注册函数，字段与秘密/只读限制继续由原契约约束。

当前已实现四功能共享左栏、概览与 JSONL 列表/详情、二级字段编辑器、26个已存在页面动作的配置创建/派发；代理滑块操作当前所选实例。尚存专用权限/代理/Git工作区及部分专用表单，不宣称已经全部变为通用 JSONL 编辑器。运行代理配置仍为原外部JSON；本批不擅自改变后端消费格式或现有授权/CAS/审计语义。

预算明确排除 JSONL、第三方、测试、工具和构建；当前全部自有产品源码23,563行，较§19净增110；JSONL680行另列，含数据24,243行。共享编辑器从凭证分支迁到L2的部分属于职责提升，不是等量删除。源码严格少于一万仍未完成。结果、失败修复、剩余差异和备份见[回执§20](../../log/OPT-04-EXECUTION-RECEIPT.md#20-四功能独立文件夹与共享-jsonl-工作区)。

## 12. 默认目录、表格与 UI 库方向

用户反馈纠偏：凭证夹外部可选，演示目录不作默认；权限/代理/Git各有项目默认目录，不显示路径导航。三个目录的definition.jsonl从原资源移动，供生产页面字段/动作与通用表格共同读取，避免为了显示列表另造数据。统一load_folder→FolderView→概览/表格/详情，ui-contract声明row_version=1；凭证默认仍为3，原旧envelope拒绝不变。默认定义只读，项目源修改后构建/重启生效；实际代理JSON、授权事件和Git选项尚未全部归一为JSONL编辑。

运行目录位于可执行文件旁workspaces/功能ID，由CMake从assets下各目录复制，不依赖调用cwd；分发需包含workspaces。默认浏览目录与业务凭证上下文分离，不能把定义目录传给授权/代理/Git解析器。路径选择仅作用于凭证；移除权限页遗留隐藏选择器。侧栏按钮接管背景擦除、同位置不移动、未变高亮不刷新；切换只失效内容页，避免反复擦除整个侧栏。

UI库后续优化方向记录为DESIGN：优先评估[RmlUi](https://github.com/mikke89/RmlUi)（MIT，retained DOM、RML/RCSS、Flexbox和数据绑定），符合保留式、声明式布局目标。前次官方元数据查询快照为4,638星；这是2026-11-19的既有查询记录，本批未重复联网核验，不当作稳定质量保证。若明确选择Dear ImGui，候选[ImJSchema](https://github.com/GavinNL/ImJSchema)生成JSON Schema表单；[ImRAD](https://github.com/tpecholt/imrad)可生成布局但需逐项核对编辑器/生成代码许可。[imnodes](https://github.com/Nelarius/imnodes)和[imgui-node-editor](https://github.com/thedmd/imgui-node-editor)是节点画布，不能替代本项目CRUD、布局和持久化层。本轮仅记录，不新增依赖或迁移视觉样式；当前仍是Win32 retained控件加部分JSONL驱动，未完成声明式布局。

本轮源码23,601物理行，较§20净增38；JSONL683行不计预算。字段/动作资源迁入目录不是代码删除。限定检查、失败、实机未验证项与备份见[回执§21](../../log/OPT-04-EXECUTION-RECEIPT.md#21-默认目录jsonl-表格与侧栏重绘修正)。

## 13. 单一内容模板、迁库时机与执行设备文件

2026-11-20用户要求删除与左侧图标下功能名重复的右侧白色标题栏。本批删除该控件与专用绘制/标题更新，不用隐藏控件占位；普通功能内容从顶部开始，凭证仅保留60逻辑像素路径工具栏。首页仅在存在返回历史时为返回按钮保留56像素。滚动/裁剪/焦点揭示使用同一ContentTop计算，不保留原104像素空白。

四核心功能采用同一个右侧模板：工具栏（搜索、筛选及可用动作）→统计→表格→只读详情（窄窗口下移）→二级编辑窗口。凭证、权限、代理、Git的字段、校验、可用动作和运行状态可不同，这些差异应由数据与现有生产函数提供，不构成维护四套页面布局的理由。此处最初的统一模板设计已在§15实施，旧专用一级布局已删除；二级业务工具和后续字段绑定仍单独说明。

迁库建议：先确定这一个模板的数据/动作接口，然后尽早迁移渲染层，无需等现有四套Win32页面与全部像素细节稳定后再重写。若明确选择Dear ImGui，先将一张统一表格/详情/二级编辑模板接通，再替换旧呈现；不新增业务实现。Dear ImGui为immediate mode，JSONL驱动不等于retained/declarative；如果保留式声明布局是硬要求，RmlUi仍比ImGui更贴合。本批没有替换UI库，不引入Web/Electron/WinUI等额外运行栈。

当前默认目录各只有一份definition.jsonl，此文件是字段/动作定义，不能充当全部业务数据。用户已明确进一步方向：**权限按授权使用方的执行设备分文件**，不是凭证所访问的目标设备。一个默认目录内可以有多份JSONL，左侧按数据文件列出；命名使用稳定device ID，展示名来自JSONL，不用机器别名或显示名作身份。不要求任意功能固定只有一份文件，也不为了文件数机械拆分每个字段。

当时确认的实施顺序（授权存储现已在§14实施，统一一级模板现已在§15实施）：

1. 将字段/动作描述与业务数据目录职责分开；权限目录保存每个执行设备的实际授权事件文件，列表展示设备名及其JSONL。空目录显示空状态，不创建演示机器或伪造grant。
2. 共享授权存储模块统一决定事件归属；读取、签发、续期、撤销、CLI、Broker和Node均消费同一份实际事件。不能只在GUI过滤原grants.jsonl，也不能复制一份按机器的缓存文件充当权威数据。
3. 以现有execution_node_id和设备登记建立归属，续期/撤销沿用原grant归属；没有执行设备归属的人工授权需显式保留“未限定执行设备”集合，不凭空绑定本机。保持原签名、事件链、CAS和审计语义，不增加未经要求的迁移/兼容双写。
4. 使用同一个右侧模板接上真实多文件数据，保留选中文件/行及二级编辑动作；旧专用布局在替换后删除。UI库迁移可以复用这一数据与动作接口，不要求重新设计存储。

### 官方项目与实物界面参考

2026-11-20通过GitHub公开API及官方README核对；星数只是查询快照，许可与功能边界按各仓库正文判断。本次没有独立用户评价调查，不用星数冒充在线口碑。

| 项目 | GitHub stars | 适合参考 | 许可/采用边界 |
|---|---:|---|---|
| [Beekeeper Studio](https://github.com/beekeeper-studio/beekeeper-studio) | 23,910 | 左侧集合与紧凑表格、工具栏、选中态；[官方截图](https://user-images.githubusercontent.com/279769/203650152-4a34af1f-8a38-47cf-a273-d34d1c84feeb.png) | 社区代码GPLv3，付费部分商业source-available；不是全仓单一开放许可 |
| [DbGate](https://github.com/dbgate/dbgate) | 7,392 | 数据集合、表格与表单切换；[官方截图目录](https://github.com/dbgate/dbgate/tree/master/img) | GPL-3.0；本批仅视觉参考 |
| [Files](https://github.com/files-community/Files) | 46,712 | Windows风格、导航/工具栏/详情比例；[官网界面](https://files.community) | MIT；实现为WinUI，不借参考图引入完整文件管理器 |
| [ImHex](https://github.com/WerWolv/ImHex) | 55,953 | ImGui实际工具的表格、检查器；[官方截图](https://github.com/user-attachments/assets/902a7c4c-410d-490f-999e-14c856fec027) | GPL-2.0；其多面板复杂度超出本项目需求 |
| [Dear ImGui](https://github.com/ocornut/imgui) / [RmlUi](https://github.com/mikke89/RmlUi) | 77,176 / 4,641 | 前者数据驱动工具；后者retained DOM与声明式布局 | 均MIT；本批未采用新依赖 |

本地build/jsonl-workspace/ui-references/index.html提供三张已下载官方截图和统一模板示意，不入产品或备份；Files的README图片路径返回404，图册只提供官网，不伪造下载成功。实际源码23,594行（较§21减7），JSONL683行不计预算；检查、失败和开放项见[回执§22](../../log/OPT-04-EXECUTION-RECEIPT.md#22-删除重复标题栏与统一布局设计审阅)。

## 14. 执行设备授权目录与仓外 JSONL 适配

用户明确授权实际存储改造。实施沿用原事件模型，不新增凭证版本、兼容后端或双写：L4_2_1统一设备文件映射、目录聚合和完整链校验，L4_2_2复用原签发/撤销/收窄写入阶段，L4_2_3与CLI/Node/Broker消费同一核心。执行设备取原issue.execution_node_id，不取被访问资源的host。目录写锁保证目录入口的跨文件ID唯一性，CAS仍是目标物理文件尾，不能虚构全局尾。

目录布局名为permissions-directory-1：非空执行设备全部UTF-8字节转小写十六进制，存入device-<hex>.jsonl；明确空设备的human事件存unscoped.jsonl，只匹配空设备请求，AI仍须指定非空设备。设备ID上限100字节。元数据definition/ui-contract不参与授权；完整issue/revoke历史、时间、范围、审计及退出码保留。无自动旧grants.jsonl回退、迁移或重新签发。

权限默认存储使用exe旁workspaces/permissions_management，业务凭证上下文独立且仍可选择。共享只读文件契约动态发现实际设备文件，不为设备增加专用布局或演示数据；既有明确契约顺序保留。grant-list提供核心已验证的事件/分区尾快照，apply-ai-plan工具据此计算各设备CAS，不再自行解析授权历史。Node未配置grants时使用credential-folder/permissions；部署共享GUI目录时须显式配置同一绝对路径，Broker同理。

仓外维护AI可直接阅读[字段规范与完整适配指令](../../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md)，其中区分普通凭证v3、ui-contract v1、授权schema1，并要求离线保留原历史和值后核对。当前未触碰仓外真实凭证或部署。本节交付时统一渲染模板尚未实施，现已由§15接续；声明式布局库迁移和源码少于一万行仍未完成。聚焦验证、规模变化和限定备份见[回执§23](../../log/OPT-04-EXECUTION-RECEIPT.md#23-执行设备授权目录与仓外-jsonl-适配)。

## 15. 四核心功能共用一个主页面

按用户“先备份，再清理非标准模板，优先统一外观，字段以后讨论”的要求，先将§14实现正常备份至个人Gitea，核对远端f31c6a65c1635b9fb14436205efe3aedc5084ec8后再改UI。四功能现在全部进入FolderView：功能目录→load_folder→共用概览/统计→JSONL表格/搜索→选中项只读详情→二级编辑或工具。左侧共用工作区、概览、文件列表、四功能高亮及返回；只有凭证管理有外部目录路径栏。

删除权限、代理、Git的三个一级factory及其专用布局、权限一级草稿/上下文缓存、Git重复选项编辑器和主窗专属派发。非凭证功能用相同“工具”入口打开原业务模态；代理工具使用主窗已有的唯一ProxyRuntime，关闭工具不停止服务；权限工具使用明确凭证source和独立授权目录，嵌套窗口从最外层owner取同一会话。管理托盘恢复当前功能，不误切回凭证。已有授权、修订/CAS、审计、协议和Git确认执行逻辑保留。

共用Label沿用父页面背景/文字颜色，消除概览和表格标签的白色条带；工具/更多按钮按既有文字度量分配宽度，只读集合隐藏新增/编辑。清理七项公共文案的重复英文，不改业务字段名、身份或绑定。没有引入第二套renderer、新UI依赖或兼容实现。

边界：本节交付时代理/Git浏览的仍是definition.jsonl，实际可编辑业务配置现由§16接续完成。二级授权/运行/Git工具仍有各自操作内容，完整retained/declarative布局库迁移未实施。本节历史规模为23,733物理行、JSONL685行排除；当前值和验证以STATUS及最新回执为准。原构建、三项聚焦检查、截图核对、失败排查与备份见[回执§24](../../log/OPT-04-EXECUTION-RECEIPT.md#24-四核心功能统一主页面与旧模板删除)。

## 16. Proxy 与 Git 实际配置接入共享 JSONL

按用户“先完成实际配置可编辑JSONL，再讨论字段”的优先级实施。Proxy默认目录保存空白proxy.jsonl，可增加proxy-*.jsonl；每个文件一个稳定代理id。Git默认目录保存空白helpers.jsonl，可增加helpers-*.jsonl；同文件按id保存多条helper配置。两者共用FolderView→动态字段编辑器→业务校验→锁/CAS→追加修订→重载投影。字段默认值提供原生数组/布尔类型，不另写专用配置表单。

Node直接读取相同v3修订JSONL；任务控制和runner复用Node读取器获取当前listen，不各自解析旧JSON。Git共享配置读取/校验位于L4_4_2，工具仅加载选中file/id，预览、确认和应用前复读保存的修订。删除/无效历史不执行，原授权、审计、HTTP及Git确认合同保留。保存配置不会应用Git或启停代理；在运行实例保存后提示手动重启，停止仍按原持有身份执行。

Proxy专用路由编辑器和Git会话字段表单已删除；代理外部编辑入口也复用通用记录窗口。两份字段/动作definition移到assets根并打包为RC资源，业务目录不再混入只读定义表。CMake仅在目标不存在时创建空白默认业务文件，不覆盖保存记录；本机四份旧生成metadata在校验哈希后精确移除，未加长期兼容清理代码。多文件可写契约、动态默认类型和严格修订检查均由既有共享层提供。

原业务字段/路由数组保留，标题和绑定未重设计；无旧JSON回退、迁移双写或导出镜像。仓外维护AI的[格式与离线适配说明](../../manuals/CRED-JSONL-PROXY-GIT.md)已经提供，未自动修改仓外真实文件、Git helper或计划任务。实际验证、保全、规模及限定备份见[回执§25](../../log/OPT-04-EXECUTION-RECEIPT.md#25-proxygit-实际可编辑-jsonl-与生产消费链路)。

## 17. 开发工作区由凭证目录生成

按用户指定的开发目录，Debug入口默认读取examples/creds-demo，在同级examples生成permissions_management、credential_proxy、git_assistant。CMake只注入Debug开发根路径；L0调用L5-WorkspaceSeed统一装配→原凭证加载器校验→按现有引用构造配置→原锁/修订写入器落盘。Release保持可执行文件旁默认目录；不把开发路径写进通用核心。

设备按原devices.id建空授权分区，若来源已有合法授权事件则保留物理顺序按原执行设备归属初始化；绝不凭设备存在而签发grant。Git复用credential_auth_url解析服务引用，生成非global且repo待填写的草稿。Proxy由binding→device/placement→API凭证/service引用构造强制授权route，生成本地随机placeholder，不复制源secret/auth_key。原授权和API策略仍由执行链检查，缺失内容不能推断成已许可。

生成器只创建缺失文件，保留人工编辑和占位密钥；运行目录的实际业务配置不作为模板复制。两个默认空集合保留手动新增用途。四功能共用页面直接浏览上述目录，首页保留；不自动启动服务、安装任务或修改Git。examples三个生成目录显式Git忽略并登记为本机生成材料，原creds-demo不改写。当前实际生成内容及验证见[回执§26](../../log/OPT-04-EXECUTION-RECEIPT.md#26-从凭证示例生成开发工作区)。

## 18. 字段关系设计输入（待共同确认）

用户给定两条组织主线：权限侧为“设备（左栏JSONL）→设备上的应用→身份→对应绑定的权限”；凭证侧为“类型（左栏JSONL）→身份→账号→应用→服务”。这是业务关系及浏览顺序，不能直接推成每级必须单独建文件、重复嵌套对象或固定一对一关系。身份、账号、应用、服务各保留自己的身份引用，名称从被引用记录显示；跨功能共用来源，不复制成另一份权威数据。

当前源码核对：ai-bindings已关联ai_id/device_id/run_id，授权事件已有subject_id/execution_node_id/resource_id；但设备上的应用实体并未由此自动定义。凭证现有identity_id、owner_identity_id、app_id、service_id；apps.jsonl当前kind为account，实际混有账号语义，不能将旧apps直接当作独立应用目录。account_id当前也可能是平台UID，不能直接当跨表稳定主键。先明确概念，再决定字段保留、合并、删除或改名，不新增兼容双写。

用户已确认这里是应用的执行身份（例如工作助手），与服务登录账号区分；凭证夹本轮暂不调整，“类型”问题随凭证夹设计延期。权限按授权使用方的执行设备分JSONL，左栏显示可读设备ID，不能直接显示十六进制存储文件名。右侧共用表格为Application / UseIdentity / Available Credentials / Status，选择条目后复用旁侧或下方详情，新增、编辑及撤销授权使用现有操作和二级窗口。英文文件名与存储键保留；可读中英标题由JSONL配置，不复制权威记录。

“显示历史”未勾选时只显示当前有效条目；勾选时显示全部条目，包括失效、过期、撤销及历史事件。该控件只筛选显示，不写数据、不恢复权限；当前有效性必须复用现有授权及时效判定，不能仅隐藏旧修订。尚无明确应用引用时显示未指定，不从身份名称、ID或旧apps.jsonl账号记录猜测应用。

用户授权的权限页已由子代理实施，主代理复核实际差异、定向验证和页面截图，结果见[回执§28](../../log/OPT-04-EXECUTION-RECEIPT.md#28-权限页设备文件列表与共享投影)，交回用户审阅。实现沿用共享投影、筛选和页面模板，不新增专用渲染器；保留授权判断、事件链、CAS、审计及生成器。生成产物仍以§26为准，以下凭证代理页仅登记已确认设计。

凭证代理页组织方式已获用户确认：左侧按设备，右表为“代理名称 / 使用身份 / 绑定凭证 / 监听地址 / 运行状态”；选中后显示详情，新增/编辑复用共享窗口，启动/停止针对选中代理。同一设备可以有多个代理。此处仅登记下一页设计，不代表已有按设备投影或远程运行状态能力；设备关联及实际状态必须来自明确记录与现有运行时，不能从文件名猜测或将草稿标成可运行。

用户进一步明确左栏是JSONL文件的直接列表，例如taishi-01.jsonl、host-b-01.jsonl、seoul-01.jsonl；每项对应一份文件，点击后直接显示其条目，不增加“设备→文件”嵌套层。权限本轮以可读设备ID加.jsonl展示，稳定文件身份仍对应现有设备分区，不借显示调整改变目录授权协议。

## 19. 权限页稳定刷新与代理页初版

按本轮优先级，先修权限右侧闪烁并完成代理初版。记录行/列字段的增补、标题、聚合粒度和绑定关系留待各页初版完成后共同审阅，不将展示字段写成新的业务字段，也不改凭证夹格式。

每秒复用原读取和投影；共享快照比较覆盖契约、字段顺序、行内容、警告和错误。结果相同时保留现有控件与焦点/滚动；结果变化才更新页面，并以读取完成时的当前选中项恢复位置。授权到期仍通过重新投影反映，不新增撤销缓存或失效框架。

代理沿用FolderView的左列表、表格、只读详情及二级编辑。路由node明确关联设备；右表为Proxy name / UseIdentity / Bound credentials / Listen address / Runtime state。支持空设备及同设备多个代理；身份和凭证显示复用共享ID查找。尚未观察的实例显示未查询；启动/停止调用主窗唯一运行时，只控制选中配置，不因浏览自动执行。

本批代理设备ID.jsonl是分组标签，尚不是物理设备配置文件；实际proxy*.jsonl仍一文件一个代理，避免混淆运行实例身份。编辑、历史、删除/恢复和启停回到原配置文件与原修订，不保存展示字段。多设备路由可使同一实例出现在多个设备视图；这些入口控制同一实例。后续若要改为物理设备文件，需要连同多实例存储/启动合同一起讨论，不能冒称本批已经实现。实际验证和规模见[回执§29](../../log/OPT-04-EXECUTION-RECEIPT.md#29-权限页稳定刷新与凭证代理统一页面)。

## 20. Git 助手设备视图与全局/仓库配置

用户已确认：左侧继续按设备组织JSONL，右侧统一展示该设备的用户全局及单仓库配置；同一设备可包含多个服务的全局配置及多个仓库。共用主模板、文件列表、搜索、只读详情与二级编辑，不新增独立Git页面。表格先展示名称/服务、作用范围、仓库路径、服务地址、绑定凭证；可按全部/用户全局/单仓库筛选。“显示历史”仍表示当前有效条目与全部条目切换，配置历史不得当作当前可执行配置。

GitHub和Gitea作为可修改、删除的JSONL示例；允许尚未绑定凭证的空草稿。GitHub有常用地址，Gitea自建地址待填写；服务名单不写死在渲染代码中。全局指当前用户Git配置的作用域，凭证仍按服务URL匹配，不表示任何网站都用同一凭证。复用global布尔与repo等现有业务字段，不增加另一套scope存储或兼容双写。草稿可保存编辑，执行前仍经过原配置和凭证校验。

浏览设备不意味着已实现远端Git操作。预览/应用/移除沿用选中原配置、修订复核及原确认流程，不自动安装Git helper。设备归属需要显式数据，不能从仓库路径、文件名或本机名称猜测旧记录。由子代理实现、主代理复核后交回截图；本节暂记已确认目标，实际存储、验证与限制以本轮回执为准。

实施结果：GitProjection按device_id投影，缺失归属留在unscoped，不迁移或覆盖已有数据；新设备草稿物理文件为helpers-device-ID.jsonl，左侧设备ID.jsonl是分组标签。五列、范围筛选和全部历史复用FolderView；主表预览/应用/移除委派原二级工具，撤销复用EditCommands的元数据修订引用。允许保存空草稿，执行保持原严格校验；非本机device_id拒绝本地操作。Debug定向构建、16项Git页面、162项工作区、元数据撤销及单次双语smoke通过；实际截图及失败/辅助排查见[回执§30](../../log/OPT-04-EXECUTION-RECEIPT.md#30-git-助手设备视图与统一配置操作)。新功能仍为CODE/SYNTHETIC，不代表真实设备/Git配置验收。

## 21. 凭证管理左侧分类共同设计

用户选择先整理左侧JSONL分类，再讨论右表，并明确按层级、依赖、逻辑顺序和类型编号，类似L0-xx.jsonl、L1_2-xx.jsonl。文件名和左侧顺序应共同呈现真实依赖层次、同层分支及类型，不能只按用途或实体名称平铺，也不能把所有关联强制排成一条链。层数和分支按实际数据关系决定，不预建空层。

本节仍为DESIGN，不据此迁移来源数据。现有Game.jsonl按用途、identities/services按实体、apps实际为账号，分类口径混杂；先核实引用图，给出编号/职责/旧文件对应草案，再共同确认。用户原先给定的身份→账号→应用→服务关系保留，不能据此强制每级一个文件或猜测当前account_id等字段的含义。基础定义在前、引用它们的账号/凭证及组合关系在后；跨功能设备、AI身份、绑定与授权的权威归属需一并明确，不复制成多个事实源。确认后才讨论最终文件清单、右表字段及读取路径替换；不能只改名而断开现有消费者，也不新增旧新兼容双写。

用户随后具体举例并授权优化名称和具体层级：使用区L0-Voucher.jsonl、L1-Service Key.jsonl、L3_1-Account-Service、L3_2-Account-Social、L3_3-Account-Game；身份区L4-Person Identity.jsonl、L5-Device Identity、L6-AI Identity.jsonl；绑定/归属区L6_1-xx.jsonl。由此澄清编号同时表达主要使用顺序、分区与类型分支，不要求所有引用都严格从小编号流向大编号；上一段“基础定义在前”仅是早期草案，不能覆盖用户已给定的使用优先布局。最终英文名采用无空格连字符形式；层号、缺号及分支按真实职责收敛，不照抄示意编号建立空层。下一步先给完整分区清单，区分普通凭证/服务密钥、账号类型、服务目录、人员/设备/AI身份以及绑定/存放关系；同一密钥/身份只保留一份权威记录。凭证与服务密钥是否同一实体的分类、账号里已有秘密的归属等仍需依据具体例子共同确认，不能擅自拆分、复制或丢失。

用户已确认普通凭证与服务密钥按类型分文件：前者密码/SSH等，后者API Key/Token/PAT，账号引用对应凭证。当前供审阅的完整草案为L0_1-Credentials.jsonl、L0_2-ServiceKeys.jsonl；L1_1-ServiceAccounts.jsonl、L1_2-SocialAccounts.jsonl、L1_3-GameAccounts.jsonl；L2-Services.jsonl；L3_1-PersonIdentities.jsonl、L3_2-DeviceIdentities.jsonl、L3_3-AIIdentities.jsonl；L4_1-CredentialPlacements.jsonl、L4_2-ExecutionBindings.jsonl。同层同号表达同一责任区域，保留服务目录，现有归属引用不另造重复表。此清单为草案，不是已确认最终迁移清单；账号现存秘密、应用实体边界、身份字段映射和所有消费者读取路径仍需具体讨论，未改源文件或实现兼容镜像。

## 22. 凭证编号分类与统一目录契约实施

用户确认账号分类收敛为通信、娱乐、生活服务、生产力、基础设施五类；用途保存在category，使用相同账号结构和共享编辑窗口。实际示例改为14份L0–L4编号文件；普通密码、服务密钥、SSH分文件，服务/身份/绑定保持引用。设备改为Host-1、Laptop-1、CloudServer-1、GameConsole-1、EdgeDevice-1并同步引用。此节取代§21未落地的文件清单，字段和多凭证关联仍待共同设计。

用户另确认统一声明文件更名为folder-contract.jsonl；行kind同步folder-contract，v仍为1。file声明实际文件名，identity声明实体，defaults和字段/认证映射复用原字段。业务消费者通过加载的契约查实体、按稳定ID定位原物理文件；读聚合不承担写入。同实体跨文件ID冲突拒绝，墓碑也参与歧义判断，不合并跨文件修订、不保留旧名称镜像或回退。普通自定义分类注册契约即可复用UI；新增业务实体语义仍需对应生产逻辑。

只更新仓内虚构示例；已有工作区业务文件不覆盖。当前实现、验证、失败与备份见[回执§31](../../log/OPT-04-EXECUTION-RECEIPT.md#31-凭证编号分类与-folder-contract-统一声明)。

## 23. 侧栏稳定切换与 L0 两集合收敛

用户进一步确认：账号专用密码直接保存在账号记录，L0只存独立或共享凭证，以及服务密钥。当前示例为13份集合，L0_1-Credentials.jsonl合并普通凭证与SSH类型，L0_2-ServiceKeys.jsonl保留API Key/Token/PAT；kind继续区分具体类型。账号secret由原共享编辑器和掩码处理；需要共享既有凭证时可选credential_id引用，同一密码不在两处维护。本节取代§22的三份L0文件及账号密码强制引用安排，不改变服务密钥、代理、Git的生产协议或已有用户工作区。

侧栏清单与标签实际变化才重建；同页文件切换只更新当前集合，保留侧栏滚动、焦点和页面视口，避免清空清单与重新激活页面造成的跳动/闪烁。实际聚焦验证、产品规模和备份见[回执§32](../../log/OPT-04-EXECUTION-RECEIPT.md#32-侧栏稳定切换与-l0-两集合收敛)。

## 24. 账号字段分组与可重复联系方式

用户确认账号右表区分面向人的内容与机器元数据；可重复字段和记录实例名称从-1开始，联系信息同时包括邮箱和手机号。复用现有主表、只读详情及二级共享编辑器，在folder-contract.jsonl声明列、字段顺序、分组、默认折叠、重复元组和单ID引用。五类账号使用同一实现；username-N/secret-N成组，email-N与phone-N独立增删，秘密模式对后续编号同样生效。稳定ID、修订/CAS、授权及审计不变，L0未增加字段设计。

关联名称和详情跳转使用同一个契约解析器，查找真实文件及稳定记录；Back复用现有历史。功能说明、备注和真实前后关系应作为记录字段及契约声明，本批不增集合描述栏、不自造previous_ids/next_ids或服务设备关系。只更新仓内虚构示例，未自动转换用户现有资料；当前代码、验证、规模及待用户实机审阅项见[回执§33](../../log/OPT-04-EXECUTION-RECEIPT.md#33-账号字段分组重复联系方式与关联跳转)。

## 25. 服务关系与共享字段操作

账号组件交付后，用户继续确认服务页表达真实依赖/产出关系：设备部署服务，账号属于服务。服务主表按名称、功能说明、前置依赖、内网IP、域名、后续关联、备注七列；IPv4/IPv6等在同一详情与编辑器内。部署设备是可重复明确引用，外部托管服务可为空；后续账号由app.service_id反向读取，不新增服务端冗余账号表。

功能说明/备注仍为记录字段。网络重复项保存在服务自身network对象，以契约声明展开，不复制设备地址或覆盖运行端点；内网IP/IPv4/IPv6/域名分别编号增删。查看/复制/秘密显隐/可选字段移除扩展现有共享编辑器；查看关联使用同工具窗只读内容，草稿统一保存后追加修订，取消沿用原确认。真实设备及其他层关系继续共同设计，不据此自动补设。实施、失败、截图和验证边界见[回执§34](../../log/OPT-04-EXECUTION-RECEIPT.md#34-服务真实关系网络字段与共享操作)。

## 26. 设备、管理账号与服务的单源关系

用户确认云厂商是service、云平台账号是app、云主机是device，自建Gitea仍是service、其登录账号仍是app。账号service_id、设备managing_account-N、服务deployment_device-N分别保存各自的一条关系；服务associated_accounts、账号managed_devices、设备deployed_services由契约反向查询，不写第二份关联列表。管理账号与既有owner_identity_id独立，角色分别为managed_by和owned_by，不新增人员功能。编号引用反查复用共享解析器，匹配全部编号、每条目标仅出现一次，保留秘密/删除/歧义限制。

设备与服务复用七列，账号维持原五列并在关联详情增加管理设备。设备六组为基本、前置依赖、网络、后续关联、补充、折叠机器；管理账号与所属人员在前置组明确标注角色。内网IP/IPv4/IPv6/域名仍是各对象自己的network资料，独立编号增删，IPv4/IPv6不加表格列；不继承地址或自动改写原network.endpoints。现有端点用途与可编辑资料分别保留，不声称二者自动同步。L0字段和SSH连接仍暂停。

仓内教学示例补齐云平台→账号→云设备→自建服务→账号、本地设备→自建服务→账号、外部托管服务→账号三条链；只新增第二个Gitea服务和第三个Gitea账号，稳定ID、秘密和其他既有值保留。13集合63条合成记录，不转换仓外资料或覆盖已生成业务工作区。实际验证、失败、截图、产品规模见[回执§35](../../log/OPT-04-EXECUTION-RECEIPT.md#35-设备管理账号与服务的单源关系)。

## 27. 人员与用途身份的直接及子用途关联

用户授权人员/个人与工作用途UI实施，仍使用同一份L3_1-PersonIdentities.jsonl，identity实体不变，由kind person/persona区分。用途上级使用既有owner_id，账号/设备/AI仍各自保存owner_identity_id；不新增同义归属字段、自动传播或权限继承。主表八列为名称、类型、功能说明、上级、直接账号、直接设备、直接AI、备注。六组为基本、归属（上级及只读子用途）、独立编号联系、关联、补充、折叠机器；原auth_key/secret保留并掩码。

详情分开直接对象与各子用途对象，后者标签前缀用途身份名，查看进入真实目标。共享契约references.via可指向同契约直接反向关系，最多经一层中间记录后查询目标，不允许多层或循环，不建递归图引擎/缓存。主表仍只查直接归属，不把子用途对象隐式合计。所有反向字段只读、不保存冗余列表。

教学资料保留demo-player/demo-personal的稳定ID，仅调整显示名和编号联系键，新增Work-Identity-1；主代理审阅批准五条代表性归属变化，其余不批量分派。现13集合64条记录，秘密、运行引用及业务规则保持，不重写已生成业务目录或仓外资料。L0/SSH和AI页新设计均未实施。实际检查、截图、规模及边界见[回执§36](../../log/OPT-04-EXECUTION-RECEIPT.md#36-人员与用途身份的直接及子用途关联)。

## 28. AI 身份层级与应用实例的共享展示

用户授权AI身份及执行配置实施，随后明确以AI应用为主体、使用环境为次级。AI主表七列为名称、功能说明、上级AI、所属身份、直接执行设备、配置状态、备注；六组详情分开归属、直接/下级执行关系及服务账号，默认折叠机器元数据。parent_ai_id与owner_identity_id独立，不产生授权或归属继承。下级查询迭代遍历实际记录，按物理文件/ID去重终止循环，不设静默截断层数；查看上级仍复用原共享导航。

原ExecutionBindings即应用实例唯一来源，主表八列依次为名称、AI应用、使用形式、执行设备、功能说明、前置依赖、后续关联、备注。新ExecutionEnvironments目录保存应用/使用形式/宿主及资料来源；model目录只保存模型标识。应用和形式用原引用field/label_field只读显示，前置摘要引用应用使用配置、后续摘要引用模型，不写冗余关系。模型、AI、账号、服务和原执行策略保留于分组详情。服务来源由service_account_id→app.service_id派生，只有未填账号时才读local_service_id；无效账号不静默回退。共享references.project只跨一条真实引用，秘密/隐藏/删除/歧义检查保留于每一跳。

原两条AI的稳定ID/认证/模型映射及原两条执行绑定保全；新增8条AI、7条不可执行草稿绑定、6条服务、3条空密码账号、19条应用形式目录、6条模型，以及公司/团队2条identity，共15集合115条记录。Work-Identity-1上级改为团队再归公司，负责人独立引用原Person-1；个人用途不改。应用目录覆盖已讨论的常见产品，不安装、不启动、不保证任意模型/服务兼容；未确认来源和文档跳转明确标记，DSH按用户确认的DeepSeek Harness保留未确认形式。WorkspaceSeed不改，临时生成仍仅原2份代理配置/0授权；已生成业务目录不覆盖。

本批沿用共享主表/详情/编辑器和原修订/CAS、掩码、审计，没有品牌分支或独立实例引擎。原AI的model/provider/models_by_device仍是现有运行字段，不进行兼容双写或偷偷改变消费语义。前期smoke后收到用户新增应用优先授权，最终据此重新做一次smoke，两个阶段证据分别记录，不冒称只运行一次。实际命令、失败、截图及规模见[回执§37](../../log/OPT-04-EXECUTION-RECEIPT.md#37-ai-身份层级与应用优先的共享配置界面)。

## 29. 模型与服务入口共同编辑及共享行操作

用户进一步批准单集合模型服务设计：L2_2-ModelServices.jsonl替代本批尚未提交的六模型草案，不保留旧Models集合/兼容路径。每条model-service记录包含模型显示/系列、待核实实际model_id、official/aggregated/self_hosted来源、local/cloud位置、唯一api_base_url、独立documentation_url-N及可选访问账号/部署设备。应用实例仍用现有新库存字段model_id引用组合记录的稳定ID；原2条运行绑定及AI运行映射不改。

主表八列为名称、模型、服务来源、服务入口、功能说明、前置依赖、后续关联、备注；七组详情为基本、模型资料、服务入口、访问/前置、后续、备注、折叠机器。契约url_host_fields只读派生URL主机/端口，summary_fields只汇总已有引用（不接受表达式、嵌套汇总）；前置由可选账号/设备原引用读取，后续实例反向查询绑定，不重复保存列表。通用Services保留提供方/账号归属资料，不重复写API地址或模型；账号所属服务在绑定详情另行标注，不混同组合记录的API入口。

同一共享字段动作支持Copy/Open/View/Reveal及二级草稿内可选行Delete。link_fields声明API和文档URL模式，新增编号文档自动适用，不写品牌或字段名分支。Open复用原network_endpoint_openable/WinHttpCrackUrl HTTP(S)校验，禁止任意scheme、本地文件、userinfo及控制字符；合成测试不调用浏览器或provider。主详情仅只读动作，编辑增删仍统一保存/取消并保留原revision/CAS、秘密审计。编辑即时更新派生值和可用动作，未完成字段输入不逐键提示错误。

当前15集合127条教学记录，其中18条模型服务涵盖批准系列，所有实际模型ID明确待填，不猜版本/能力。官方公开文档确认情况逐条标注；本地/云自建示例使用localhost/example.com，不表示已安装/运行，不声明与示例应用兼容。引用投影补齐父对象hidden对嵌套字段的保护，project空label_field拒绝。实际实现、聚焦验证、截图、完整规模及未备份边界见[回执§38](../../log/OPT-04-EXECUTION-RECEIPT.md#38-模型服务合并目录与共享字段动作)。L0/服务密钥仍在后续设计讨论，本批不实施。

## 30. 服务密钥及单一访问引用路径

用户批准L0_2-ServiceKeys服务密钥实现，复用原credential/secret，不新增第二份秘密存储。七列表格、八组详情及独立管理/文档链接-N完全由folder-contract驱动，秘密/复制/打开/引用查看/草稿可选行删除沿用共享模块。账号已有app_id是密钥所属账号，所属服务与账号身份只读派生；账号owned_keys反向查询，原credential_id明确标注“选用凭证”。平台权限和到期是资料，不添加provider操作或新策略引擎。

新模型库存选择credential_id；访问账号/提供方由密钥归属推导，新draft应用绑定只选择模型服务，删除这7条新示例的独立访问账号/本地服务覆盖。AI服务账号沿同一绑定引用反查；契约through只沿目标契约已有引用继续解析，记录/字段去重终止循环，每跳保留秘密/隐藏/删除/歧义边界，不添加表达式引擎。原credential.service_id被EntityWrite、AuthResolver和WorkspaceSeed消费，仍需保留；不能以界面归一化删除原运行契约。原三条密钥仅加展示name，原两运行绑定及生成工作区不改。

8条密钥教学例包括同账号OpenAI两用途、共享Anthropic、DeepSeek、复用GitHub/Gitea与无账号自建Token，另保留原AI Key。仅5条新DEMO/draft密钥及必要DeepSeek账号/服务，最终15集合134条，临时生成2代理配置/0授权。Git helper配置在另工作区，本夹不隐式跨目录读取，不虚构完整Git反向用途。L0_1独立共享/SSH仍由设计会话讨论，本轮不改。实际验证、保留失败、截图及完整规模见[回执§39](../../log/OPT-04-EXECUTION-RECEIPT.md#39-服务密钥共享界面与单一访问路径)。

## 31. SSH 凭证、系统登录账号与设备地址资料

用户批准四实体SSH示例，复用L0_1独立共享凭证、基础设施账号、Services及Devices，无独立SSH工作区/渲染器。L0_1六列名称/类型/功能/前置/后续/备注，原共享密码暂不重做；新两条工作SSH密钥使用原ssh_key受管文件名，文件不存在，持有设备与远程目标独立，可选口令掩码。公钥/用户指纹仅未验证登记，不实现解析/crypto或inline私钥。原demo-cred-ssh只加展示名，运行字段全保留。

系统登录账号依旧五列，username-1为deploy/admin/operator，service_id选择SSH登录服务，credential_id保持原选用语义，additional_credential-N仅补充资料关联、无自动尝试/回退。目标设备沿服务deployment_device-N只读推导；云平台管理账号与OS账号分开。SSH服务保存protocol ssh、port22、device_address_field明确地址字段，value_fields小型只读投影沿已有引用读取唯一设备的明确字符串地址，无表达式。多设备/缺失/删除/歧义/秘密/隐藏目标不猜测；地址不复制存储、不变成HTTP Open，不同步旧执行endpoints。

新增2密钥/3账号/2服务均draft，EdgeDevice仅增加合成编号内网地址，原端点不动，最终15集合141条。密钥后续账号/服务账号/设备部署服务均由原引用反查。共享编辑、可选行删、文档-N、复制/显隐/审计、取消、修订/CAS沿用原逻辑；不创建/读取真实私钥，不连接或部署，不改变grant/auth/proxy/exit语义，临时生成仍2代理配置/0授权。准确映射、验证和完整规模见[回执§40](../../log/OPT-04-EXECUTION-RECEIPT.md#40-ssh-密钥登录账号与设备服务的共享资料界面)。

## 32. 独立／共享口令与账号／服务引用

用户批准独立共享口令设计，L0_1六列模板与共享详情/二级编辑完全复用，secret单源，新增管理链接-N，口令组与默认折叠SSH资料组分开；无新增产品代码。账号专用密码、恢复/PIN/OTP保持账号内，原共享密码ID/secret/owner/host/username和SSH字段保全，展示名Shared-Password-1及说明/链接/备注补齐。两个维护账号引用原共享密码、内联secret-1空；WiFi服务引用网络口令，归档口令允许无消费者，不增网络/制品管理模块。

账号和服务实际credential_id反查，选用/所属/归属权限分开；无used_by双写、同值合并、外部同步、轮换、密码生成或策略引擎。原运行验证/选择语义不变，通用编辑器仍可能允许用户填入矛盾来源，本轮只保证新教学数据单源，不伪称全局强制互斥。原2代理配置/0授权、生成工作区保全。当前15集合147条，验证、精确变更和开放边界见[回执§41](../../log/OPT-04-EXECUTION-RECEIPT.md#41-独立共享口令与账号服务的实际引用)。

## 33. 权限关联、约束草稿与补充展示资料

用户批准权限页字段与层级关系，保留使用方设备JSONL导航和同一右侧模板。主表六列AI应用实例、使用身份、可用凭证、允许操作、状态、备注；默认仅当前有效issue，显示历史包含所有事件。关联按subject_type/subject_id、execution_node_id、run_id精确匹配全部应用实例，不取第一个、不继承归属权限；draft仅资料关系。模型服务沿现有引用查找，不构成兼容或运行授权。

标签、字段顺序、分组和重复行来自JSONL契约，引用沿共享安全解析与View导航；权限页不显示秘密。主Add/Edit/Revoke仍经可信授权工具预览、确认、重验和追加事件。约束操作/模型逐行草稿复用共享编辑器，取消不改；确认后只更新已有数组，不存编号副本。凭证View可到选定来源目录并Back回原设备分区。

GrantEvent正文仅允许既有note，故补充note-N/documentation_url-N独立保存于权限目录presentation/GrantNotes.jsonl（配套folder-contract.jsonl），id为grant ID。原note只读，资料不参与授权，不保存复制grant状态。首次明确保存才创建，现有revision/CAS写入复用，不新增journal/cache/framework，资料损坏不影响事件校验。正式业务目录未创建示例授权或资料。实绩与保留限制见[回执§42](../../log/OPT-04-EXECUTION-RECEIPT.md#42-权限关联内容与共享展示资料)。

## 34. 主显示表格稳定与字段整体对齐

用户确认晃动位于主表格显示列，而非右侧详情。共享AutoSizeColumns先在内存完成测量和适配，仅更新实际变化的列，更新期间暂停表格重绘；不引入延迟计时、固定宽度或专用页面。复用既有UI测试入口证明L0_2→L0_1→L0_2切换后的重复布局不再展开/压缩各列。

15个集合继续由folder-contract.jsonl声明。统一已有公共字段和分组标签、所属身份、直接下级身份与应用实例术语；凭证位置补齐真实五列及credential/device引用，不新增记录。应用实例既有八列顺序保留，模型列纠正为模型服务关联，前置摘要引用AI身份和应用配置；设备和模型已在独立列展示，不编造下游或保存关系副本。原秘密/隐藏/只读声明和业务运行字段不变。当前实现与限定备份见[回执§43](../../log/OPT-04-EXECUTION-RECEIPT.md#43-主表格列宽稳定字段对齐与补做限定备份)。代理Node引用阶段尚待C++/UI集成，单独冻结，不称为已交付。

## 35. 机器身份与人类展示分离的统一 JSONL 编辑

用户批准进一步统一记录机制，而非继续逐类增加专用字段编辑器。共享FolderModel/Projection维护键、保存必填项、字段可编辑/删除规则和列投影；WorkspaceContract/FieldDialog复用字段类型、分组、复制、引用选择及修订写入。`required_fields`补充少量真实保存约束；`ui.custom_fields/append_columns`支持可选字段增删和列追加；新建草稿以`random_hex_32`生成一次稳定ID，人类昵称独立可修改。固定已有ID、位置语义ID、运行协议均保留。

所属、依赖与使用方仍通过`ui.references`声明真实ID引用、反查与摘要，不建立重复关系存储。标签和分组来自契约，直接引用可按昵称选择并保存ID；`ui.detail_omit_fields`只省略可选派生摘要，减少详情/编辑重复展示。必填/键/只读/隐藏和重复字段组中的保护项不可删除，未声明字段不自动获得秘密处理或业务行为。

15集合统一最小保存元数据、自定义字段与人类标签；14集合启用随机ID，位置集合继续原规则，16个示例数据/密钥文件不改，README补充配置说明。不同运行协议仍有现存语义字段，本轮不声称将任意键名映射成所有业务行为。实际验证、失败和规模见[回执§44](../../log/OPT-04-EXECUTION-RECEIPT.md#44-统一记录字段与契约编辑机制)；配置说明见[示例](../../../examples/creds-demo/README.md#统一记录编辑与契约映射)。

## 36. 单一概览导航与公共主表列

用户要求删除重复Workspace，并确认公共列统一、保留必要专有列。左栏只保留概览和实际JSONL，原文件索引由+2改为+1，返回/选中/滚动继续沿原历史；移除Workspace绘制标题并利用空出的列表高度。四个核心功能共用这些改动。

主表公共语义为名称→功能说明→前置依赖→后续关联→专有列→状态→备注。15凭证集合通过folder-contract配置共同列序及实际引用摘要；账号登录名、内网IP/域名、凭证类型、模型/应用信息等保留。其他三个功能由既有字段契约排序并在内存投影关系摘要，不修改运行配置或授权事件。UI列含义统一，真实存储键与业务契约保持。

原有未声明字段仍可自动成为列；新增可选`ui.append_columns_before`指定插入锚点，本例为state，让状态/备注保持末尾。不声明锚点仍沿现有追加顺序，不引入新编辑器。Proxy/Git复用既有fit_columns适配，宽度变化只在实际需要时应用。当前验证、范围与失败见[回执§45](../../log/OPT-04-EXECUTION-RECEIPT.md#45-移除重复工作区入口与统一主表公共列)。

## 37. 原类型字段与按当前行选择详情分组

用户要求凭证管理主表增加类型／类别，并按类型减少无关详情。主列在后续关联之后复用已有kind/category/usage_form/service_source；凭证位置显示原entity=placement，执行实例使用已有usage_form，不将授权profile当作展示类型。不新增重复type字段，不从昵称猜测设备或应用类型。

可选ui.type_view仅有selector与variants；每项variant仅允许label与引用现有组ID的groups，未知配置键、重复或不存在组拒绝。全部variant所引用组的并集为类型专属组，其余推导为共用组。首个实际配置只有L0_1：password/passphrase选择password组，ssh_key选择materials组；其余集合复用现有布局，不复制十五套schema。原required/secret/readonly/hidden/auth/defaults与业务授权始终保留，类型不能覆盖它们。

共享FolderProjection按当前行生成详情，未知自定义资料、其他类型已存字段均保留；未激活类型的已有组默认折叠，缺失字段不重新落到补充分组。编辑元数据保留全集，FieldDialog先保留完整draft再调整布局，类型切换不清值、不换稳定ID、不写修订。选择类型弹窗使用配置标签但保存英文原值，允许自由输入；输入型切换在失焦后应用。未知／缺失值回退全部组，不按默认值自动迁移。

详情与二级编辑滚动重绘同步已实施，当前集成验证、失败及真实边界由主代理写入[回执§46](../../log/OPT-04-EXECUTION-RECEIPT.md#46-类型驱动详情与滚动重绘)，本节不引用历史PASS代替本轮结果。精确契约片段见[示例说明](../../../examples/creds-demo/README.md#类型与当前记录详情)；代理Node引用五路径继续单独冻结，未据此声称代理UI/配置已完成。

## 38. 四核心功能共享类型主表与契约分组

用户批准将凭证管理的公共主表与类型驱动详情推广至权限、代理和Git。统一列序为名称、功能说明、前置依赖、后续关联、类型／类别、必要专有列、状态、备注；FolderUi不再按功能元数据覆盖列，全部由folder-contract的ui.columns经derive_table_fields推导。共享FolderProjection/FieldDialog继续处理当前行分组、完整草稿、未知值回退和字段操作，不增加独立渲染器。

WorkspaceFolderViewContract保留源契约机器/安全约束与真实defaults，仅在本地未声明ui.columns时补充产品默认展示配置，已有局部声明与标签优先；明确本地columns继续权威。默认资产修改通过读取时回退生效，不重写业务文件、覆盖已生成目录、迁移旧配置或存展示别名副本。

权限以原subject_type复制只读permission_type，ai/human分别选择AI使用关系／人员身份组，共享凭证、动作、设备/run及生命周期；事件写入仍由可信授权流程处理。代理不虚构backend/entity类型，只读汇总实际routes[].mode为路由模式，不为此增加无意义type_view；依赖/使用方按原ID引用声明。Git以原global布尔值选择全局／仓库组，界面类型只读推导，不保存另一份type，不因切换自动清空repo。代理运行、Git预览应用和原授权语义保持。

本轮不修改真实生成工作区、不做live、不恢复兼容实现。此前未完成的代理Node引用五路径继续冻结；本节的展示统一不冒充该运行功能已完成。当前集中构建/聚焦验证由主代理完成，结果见[回执§47](../../log/OPT-04-EXECUTION-RECEIPT.md#47-四核心功能共享类型主表与契约分组)。§46未完成的滚动专项与真实手感仍保留开放，不引用历史PASS替代。

## 39. 昵称与稳定标识列及使用流程核对

用户确认主表为自定义昵称→功能说明→前置依赖→后续关联→类型→必要专有列→状态→唯一标识ID→备注。15个凭证集合及三功能默认契约使用name与既有id；公共表头仍经共享投影读取，专有字段、局部显式契约和安全限制保留。位置记录补充可编辑name，原credential_id继续作为专有引用列；entity仍只读。权限name沿现有展示资料JSONL及修订写入器保存，不改授权事件，历史仍以event_id区分。

本轮另核对AI生成凭证夹、人工填秘密、代理接入、Git配置与ACL隔离的实际入口，不扩展为未经授权的自动部署。完整流程尚未验收，冻结Node引用、旧部署脚本文件名／固定地址及真实隔离验证分别保留。建议以一个可复现流程准备开源开发预览，自动化确定性的配置与校验；不以“所有步骤自动化”作为开源前提。具体代码、聚焦验证和偏差见[回执§48](../../log/OPT-04-EXECUTION-RECEIPT.md#48-昵称与稳定标识列及使用流程核对)。

## 40. 稳定设计归档与按 JSONL 独立控制代理

用户明确要求并行整理已讨论设计，补充CC已有独立VS Code隔离原型与旧4010正在使用；现有未复测记录不能推翻历史部署。稳定设计汇总到[已确认设计入口](../CRED-CONFIRMED-DESIGN.md)，由数据、UI、代理三个设计文档分别解释契约关系、共享编辑与运行边界，STATUS仍唯一维护当前进度。

本轮补齐JSONL listen到新代理控制的链路：GatewayController与脚本CLI均调用L4_3_3-GatewayProcess.ps1。配置路径确定独立实例记录／日志，原进程PID＋创建时间＋Node／配置路径核验归属；编辑listen不自动重启，Status／Stop沿原启动记录，明确重启才用新值。新实例不依赖固定计划任务，不接管已有4010；原CC部署脚本／任务保持。CLI与GUI复用同一生产模块，UI不另写一套业务规则或解析另一个CLI文本。

验证限定为受影响Debug、两个真实无密钥本地Node实例、真实GUI适配器、既有运行／托盘专项和一次双语。provider、真实凭证、ACL／计划任务／客户端home和跨设备部署不在本轮执行。失败、修正和下一步临时key／笔记本安排见[回执§49](../../log/OPT-04-EXECUTION-RECEIPT.md#49-稳定设计归档与按jsonl独立控制代理)。

## 41. JSONL 生命周期策略、开机入口与主表胶囊

用户确认两个独立托盘以及JSONL可配置的端口、开机启动和随主管理器退出。auto_start明确指开机后登录启动，不是打开主管理器自动启动；默认false。stop_on_app_exit默认true；常驻模式由用户改为false。Windows先接用户Startup快捷方式，未来Linux接相应平台适配，共用配置字段与生命周期，不新增服务框架或恢复固定计划任务。主表使用共享DrawToggle，删除替代后的独立停止按钮；listen仍为唯一地址，编辑端口数字通过folder-contract的editor_formats映射。当前实现、真实无密钥本机入口检查和未验收边界见[回执§50](../../log/OPT-04-EXECUTION-RECEIPT.md#50-jsonl生命周期策略开机入口与主表胶囊)。

## 42. 首页初始化与可选隔离阶段

用户确认首页左侧放初始化向导及快速指南。L5仅装配五步：空白／已有凭证夹、凭证填写、授权确认、代理配置、可选隔离。四核心功能及原共享主表保持；向导步骤、双语说明、隔离字段与客户端资料模板由setup-guide.jsonl声明。新凭证夹只复制契约和建立空集合；同级来源工作区复用PrepareWorkspaceFiles，不覆盖已存在文件、不签发授权或自动启用代理。

实际新增L3_6-Isolation分支：共享字段编辑器保存JSONL计划→Windows脚本校验／预览→用户明确APPLY后配置标准账号、目标凭证夹拒绝ACL、独立客户端资料及可选桌面入口。GUI和脚本CLI共用生产阶段；不新增L3_7、第二编辑器或安装框架。已有账号须为非当前、非管理员、非目标所有者；现有资料／同名快捷方式保留，链接路径拒绝。启动器在管理方受保护目录，切换账号后才消费客户端可编辑资料。真实执行与有效隔离未作为本轮合成测试结论。

Gitea只同步源码；目前构建运行后由向导发起所选配置，不声称已交付成品安装器、主程序注册／卸载、Linux或客户端协议转换。准确命令、当前聚焦结果和开放边界见[回执§51](../../log/OPT-04-EXECUTION-RECEIPT.md#51-首页初始化向导与可选隔离模块)。
