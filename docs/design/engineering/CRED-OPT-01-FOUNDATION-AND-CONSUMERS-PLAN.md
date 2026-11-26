# OPT-01：模块职责、规则复用与人类／AI 使用入口

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 文件版号：v1 · 日期：2026-11-18 · 状态：CODE/SYNTHETIC，O0–O4 的 16 项完成 · 读者：用户 / 设计会话 / Sol 执行会话 · 来源：用户四项目标、现有实现、B2 与 AIDM-S1 回执；项目状态见 [STATUS](../../log/STATUS.md)。

第一批目标：让项目的模块、规则来源和两类使用者都有清晰入口，同时完成一片已确认行为等价的代码整理。Sol 执行本计划；设计会话与用户继续讨论主窗口、托盘和后续体验。这里“发布计划”指仓内交接，不授权 Git 发布或部署。

## 1. 目标、交付和第一批边界

| 用户目标 | 本批可验收交付 | 后续设计仍需回答 |
|---|---|---|
| 架构和模块清晰 | 更新源码地图、真实依赖和模块责任表，分别展示现有结构与目标结构 | Broker 用例拆分、窄数据投影、存储边界 |
| 尽量复用功能 | 合并两份 Native proxy 判定及同义请求限额，两个生产调用点实际复用；保留现有 grant/builder/transport 的复用 | Native/Broker/Node 非同义行为何时对齐 |
| 尽量减少硬编码 | 建立配置来源表，集中本批 Native 默认值/协议限额并保持现有值与校验顺序 | 需要改变哪些兼容默认值、哪些参数值得成为用户配置 |
| 人与 AI 两类使用者 | 人类手册按任务组织；AI 文档按输入、输出、认证和失败行为组织 | 新机器接口、凭证隔离及部署方案 |
| 完整用户说明 | 补齐现有能力的操作、预期结果、失败恢复与边界；纠正旧状态和路径 | 新 UI 确定后补布局、入口及真实截图 |
| 清晰、美观、好用的 UI | 本会话与用户继续设计；Sol 只描述当前可验证行为 | 主窗口信息架构、托盘菜单、视觉规范、关闭/退出语义 |

本批不声称完成所有架构优化。既有 ARCH-D1～D5 继续有效；OPT-01 是当前用户目标下的有限执行切片，不重复 B2/AIDM-S1，也不以新编号掩盖未完成项。

## 2. 并行分工与文件所有权

| 工作流 | 本轮负责内容 | 实际可改范围 |
|---|---|---|
| Sol 执行 | 规则整理、配置梳理、当前接口文档、用户手册与验证 | 第 3、4、6 节文件，测试/CMake、相关索引/STATUS/离线页 |
| 本设计会话 + 用户 | 人类主窗口与托盘的任务流程、信息层级、状态反馈和视觉方案 | 讨论及后续 UI 设计文档；不与 Sol 同时写上述实现/手册/状态文件 |

Sol 不改 `src/ui`、`src/resources` 或主窗口/托盘装配，不替用户决定关闭是否驻留、菜单顺序、颜色和图标。Native socket 文件仅允许第 4 节命名常量替换，不改生命周期。UI 确定后另发执行批，手册当前行为不提前描述为已落地新设计。

共享文档由 Sol 在本轮交付时统一更新。接到新的 UI 结论时保留为设计输入；不要提前把未来入口写进当前用户教程。若有另一执行会话正在写同一文件，先按文件分工顺序处理；不依赖整仓 stash/reset 或覆盖旧副本。

## 3. 架构地图与最小核心

阅读路线：AGENTS → 中文入口 → src/INDEX_1 → STATUS → 本文。再按任务读相关文件，不扫描 live 数据或全量历史文档。

更新 `src/INDEX_1.md` 与 `docs/manuals/CRED-DEV-MANUAL.md` 的架构说明，核心责任只维护一份正文，其他页面链接。根项目数保持少于 16，父索引列直接子项；不为追求层数搬迁全仓、新建 application 空目录或拆一组没有真实消费者的库。

| 职责 | 当前实现定位 | 必须说明的边界 |
|---|---|---|
| 人类展示与交互 | ui + host 装配 | UI 表达意图、展示结果，不重新实现授权判据 |
| 机器协议入口 | host CLI、adapters Native/Broker/Node | 保持各入口身份来源、协议映射和生命周期 |
| 应用编排 | CredConfiguredAccess、CredConfiguredHttp | Native 已提取；Broker/CLI 仍有混合职责，不能画成已经全部分层 |
| 决策规则 | cred_grant_policy、HTTP model/scope policy、service policy | 可测试判定与执行分离；不是所有 core 都纯函数 |
| 存储与秘密使用 | FolderModel/Repository、grants、auth resolver、audit | 仍有文件/Windows 依赖、宽加载和跨文件读取窗口 |
| 传输与公共投影 | core HttpTransport + WinHTTP adapter；fleet-public 工具 | 网络出口由外部通道提供；公开投影不是授权或来源签名 |

目标图与现状图分开。最小产品链说明为：管理数据 → 授权 → 建立请求身份 → 准入 → 受控执行 → 响应/审计 → 后续请求观察撤权。图中明确管理操作和运行时调用的不同权限，不把 AI guide 视为 OS 隔离机制。

## 4. 本批代码整理：只合并已经同义的规则

### 4.1 Proxy 判定单一定义

新增 `src/core/CredConfiguredHttpPolicy.h/.cpp`，声明 `bool valid_configured_http_proxy(const std::string& proxy)`。加入现有 cred_folder_core，不新增库。原 `src/adapters/CredNativeRequest.cpp` 和 `src/core/CredConfiguredHttp.cpp` 中的两份 SafeProxy 调用它；保留调用位置、错误映射和短路条件。

它的含义是“当前 Native 配置 HTTP proxy 的既有语法”，不是 DNS 可解析或代理可达证明，也不是通用 URL validator。

- 空字符串仍允许（显式直连）；非空为单个 `host:port`，host 允许原 ASCII 字母/数字/点/连字符；port 原 1–5 位数字、1–65535；原来允许的前导零仍允许。
- 不扩展 IPv6、SOCKS、URL scheme、认证信息或其他语法；不借提取收紧原来允许的 host 字符组合。
- 配置加载失败仍为原 `http_proxy_required`；请求阶段仍在 builder 判断之后返回原 `policy_denied`。不要将检查提前到授权、秘密解析或 builder 前。
- 先在原两个入口记录正反例与多错误优先级，再提取。避免用新函数生成测试期望。
- Node 和 WinHTTP 的其他 proxy 逻辑仅记录差异，不强行套用此函数。来源相同/名字类似不足以证明契约相同。

### 4.2 Native 同义常量集中

在同一窄头的 `cred::configured_http` 命名空间声明 `inline constexpr`，只集中下表；命名用单位后缀，保留数值与原表达式类型/比较方式。不要建立全项目 Constants.h。

| 常量建议名 | 值 | 原消费者及语义 |
|---|---|---|
| kMaxRequestBodyBytes | size_t 262144 | NativeEndpoint Read 与 ConfiguredHttp body 上限；同一请求的两层检查都保留 |
| kMaxRequestHeaderBytes | size_t 16384 | NativeEndpoint 原头部判断；不改变边界/读取循环 |
| kRequestReadBudgetMs | unsigned long long 5000 | NativeEndpoint 原读取预算 |
| kSocketIoTimeoutMs | unsigned long 3000 | 原 socket 收发等待 |
| kMaxUpstreamTimeoutSeconds | int 15 | ConfiguredHttp 与 service timeout 取 min |
| kMaxUpstreamIdleSeconds | int 5 | ConfiguredHttp 与有效 timeout 取 min |
| kReservedNodePort | int 4010 | Native 配置加载与 Start 中既有拒绝值；这是当前兼容保留规则 |
| kDefaultNativePort | int 4011 | NativeEndpointConfig 原默认值；显式 listen 继续生效 |

Node 默认 4010 与 Native 保留值有跨语言关联，本批记录并核对；不要从 C++ 头在 Node 运行时解析，也不引入中央配置服务。测试中的独立边界预期保留字面值，不全部改成引用产品常量而掩盖变更。

未知 literal、固定 authority=`host-a`、具体 provider 示例和其他超时只梳理，不全仓替换。native config 文件解析不允许端口 0，但直接 Start 的合成用例允许端口 0；保持此差异。127.0.0.1 是现有暴露边界，不为“可配置化”开放远程监听。source 公开标签规则和投影字段属于既有契约，不改 AIDM fixture/manifest。

### 4.3 配置来源表

新增 `docs/design/engineering/CRED-CONFIGURATION-OWNERSHIP.md`，按实际代码记录：名称/用途、类型/单位、默认值、来源优先级、校验点、消费者、是否涉及秘密、变更影响和验证入口。它是派生说明，运行真源仍为实现/配置，不能成为另一份可编辑运行配置。

本批覆盖 folder/grants/audit 路径、authority/epoch、node/run/binding、listen/prefix、placeholder、proxy、models、服务请求/响应上限、timeout、机器标识/审计环境变量、投影 source/time/size 策略。不要要求读取真实值；只从源码、虚构配置与现有测试核对。

每项归入：环境输入、兼容默认、安全/协议约束、测试样例。对不合理默认提出后续建议并说明迁移影响；本批只改第 4.1/4.2 节，实现“规则有归属”而非“所有值都可随意覆盖”。不要增加未定义优先级的 env/CLI/JSON 重叠配置。

## 5. 两类消费者和 AI 接口设计决定

**人类入口**：主窗口管理数据、服务与授权，托盘表达运行状态和常用控制；具体页面/菜单/布局待与用户讨论。手册面向用户任务，不展示内部类名或要求人通过 CLI 才能做 GUI 已支持的操作。

**AI／程序入口**：按消费方式选现有接口，推荐路由只决定用法，不新增权限。管理员 CLI 与 AI 运行接口即使同属 cred.exe，也不得在教程中混成一组可任意调用的工具。

| 消费情景 | 本批确定的入口方向 | 当前限制与记录要求 |
|---|---|---|
| SDK / OpenAI-compatible 客户端 | 本地 HTTP gateway；Node 现有能力较全，Native 是可选 Responses 子集 | 实际能力逐路由列，不默认切换正在运行的服务；placeholder 不是独立 OS 身份 |
| 明确受控工具操作 | 已有 Broker + run 认证 + broker-call，流式按实际入口文档 | 列出已实现操作，不新增通用 shell；HMAC、防重放作用域与重启边界明确 |
| 自动化诊断 | 现有 CLI 中适用 JSON 命令，如 grant-check；参数/JSON/exit 均核对实际实现 | grant-check 结果不是认证令牌，不能凭它绕过真实调用时检查 |
| 管理与维护 | 人类或获准管理工具使用签发/撤销/配置/秘密操作 | 不宣称靠文档分类完成授权隔离，不向 AI 默认暴露管理命令 |
| AIDM/CloudConnectivity 元数据 | fleet-public 文件契约、schema、候选包与校验入口 | 文件接口不是 REST API；签名、AIDM 消费与共同接收仍开放 |

本批不新建 HTTP port、统一 AI daemon、SDK、MCP server、capabilities 探测命令、批量授权 API 或自动重试。以后有具体消费需求再设计；首次先把现有契约说明清楚。保留现有错误 code/JSON/exit，不为了“统一”重写协议。

输出文档 `docs/manuals/CRED-AI-INTEGRATION.md`，中文解释、英文可执行命令和标识，作为机器接入唯一任务入口。每种接口必须有：

1. 用途/适用消费者、当前可用能力与未支持项。
2. 启动前提与配置来源；启动属于人工操作示例，不自动运行真实服务。
3. 认证与授权流程；每请求检查点、数据范围、撤销和 replay 边界。
4. 精确输入/输出、必填与可选字段、成功/拒绝/异常、HTTP 与 CLI exit 的区别。
5. 流式开始/数据/结束/错误及客户端断开；超时不能证明上游未执行，避免自动重试产生副作用。
6. 大小/时间限制、同义规则与不同入口差异；提供至少一个成功与一个拒绝的合成例子。
7. 版本/兼容、对应测试和复现方式、真实性/隔离/live 未验证边界。

不要伪造 OpenAPI 描述命名管道或 CLI。HTTP 文档可用方法/路径/认证/请求响应表；本批不强制另添 OpenAPI 文件形成未验证副本。具体 Broker 协议详细表维护在现有 access 文档，接入入口链接它；同一规则不复制多份全文。

## 6. 人类手册与旧说明修正

主要编辑现有 `docs/manuals/CRED-USER-MANUAL.md`，保留有用内容，移除堆叠增量导致的重复/矛盾。`CRED-ADMIN-MANUAL.md` 承接部署、备份和恢复；PROJECT-OVERVIEW 保留稳定定位；英文 quickstart 是短入口，不复制完整中文正文。

手册完整性按现有功能覆盖，不按页数或截图数量：

| 用户任务 | 必须回答 |
|---|---|
| 初次体验 | 需要什么、从哪里启动、复制虚构数据到练习目录、怎样识别成功与退出 |
| 管理数据 | 打开/切换/关闭、集合/搜索/详情、增改删/恢复/修订；刷新和冲突怎样处理 |
| 使用秘密 | 掩码/显示/复制的实际确认、剪贴板清理、审计及同用户明文边界 |
| 维护服务和设备关系 | credential/service/device/placement 是什么、怎样配置和排错，不要求用户先理解所有 JSONL |
| 授予 AI 有限权限 | 身份/绑定/资源/动作/模型/有效期、签发/续期/撤销、route 预检与真实 allow 的区别 |
| 接入 AI 客户端 | base_url/placeholder 用途、现有配置入口、模型/范围拒绝、客户端验收仍需做什么 |
| 看状态和审计 | 当前主窗口/托盘实际入口、Native/Node 的状态区别、拒绝与故障定位；未核实操作标待人工验证 |
| 运维与恢复 | 用户手册提供决策入口，详细备份/恢复/迁移链接运维手册；不把源码备份当凭证备份 |
| 项目协作 | 公开投影用途、怎样生成/校验合成包、不能把摘要当签名；交付与运行数据分开 |
| 常见失败 | 权限过期/撤销、模型不符、路径/配置错误、审计不可写、端口冲突、上游超时；给检查顺序与下一动作 |

每个关键任务包含：前提 → 实际操作 → 预期结果 → 失败处理 → 适用边界。能在命令行合成验证的执行验证；UI 标签/路径通过源码核对并标明未人工验收，不拿静态检查当桌面可用证明。旧截图按版本标注，不能以生成图片冒充实际 UI。当前未实现的安装器、自动更新、监控告警、remote 功能不得写为可用。

本批必须修正的当前入口：

- 项目总览中过时的分支/推送状态/测试数字改为 STATUS 链接；历史实测保留日期和来源，不伪造本批 PASS。
- “撤销立即生效”改为实际读取边界：后续读取观察撤销即拒绝；已判允许/已发送请求不保证中止。
- Broker HTTP 旧文档中 explicit 空资源与模型提取说明对齐 F2；F1 流式脱敏/终态边界对齐实际实现。
- “AI 绝对读不到秘密”“每次都有可靠审计”等过强描述改为具体接口行为和未完成隔离/审计边界。
- 旧文档中尚未有本地监听器、4011 完整替代 4010、已推送与最新基线等相互冲突内容，分别标为历史设计或更新当前正文。
- 中文入口仍写“本批只调整结构”的旧句改为当前稳定项目介绍；运行进度集中 STATUS。

允许涉及 `CRED-BROKER-v0.md`、`CRED-BROKER-HTTP-RPC.md`、`CRED-NATIVE-ENDPOINT.md`、`CRED-API-GATEWAY.md`、`CRED-CLIENT-MATRIX.md`、`CRED-TARGET-ARCHITECTURE.md` 的当前说明与跳转；不批量重写 docs/log/history。旧冻结设计若需要改变决策，保留原决定并增加当前适用说明，不把迁移目标自动当成已经实现。

## 7. 执行清单：O0–O4，共 16 项

**O0 — 基线和当前契约**

- [x] O0.1 保存实际 HEAD、相关未提交文件/摘要、测试注册与根项到 build/opt-01-work，保护 B2/AIDM-S1、其他工作和本机材料。
- [x] O0.2 核对两份 SafeProxy、Native 字面值调用点及已存在的行为测试；提取前补必要入口特征，记录错误顺序与大小边界。
- [x] O0.3 列出两类消费者、现有接口和手册缺口；核对实际入口，不读取真实安装配置/凭证/审计正文。

**O1 — 规则复用与配置来源**

- [x] O1.1 新建 CredConfiguredHttpPolicy.h/.cpp，合并两份 proxy 检查，保留旧位置、错误码及短路行为；加入原 core 目标。
- [x] O1.2 将第 4.2 节 Native 同义字面值集中为具名常量，所有原消费者接入；值、单位、端口 0 差异及 Node 行为不变。
- [x] O1.3 完成配置来源表及当前模块责任/依赖图，说明已实现/混合职责/未来边界；更新源码地图和实际索引。

**O2 — 人类手册与 AI 接入契约**

- [x] O2.1 建立 CRED-AI-INTEGRATION.md，落实第 5 节接口选择、管理/运行职责、认证/错误/流式/限制及复现入口。
- [x] O2.2 对齐现有 Broker/HTTP/Native/Node 详细说明和客户端能力表，纠正 F1/F2 后的旧规则；历史证据与当前说明分开。
- [x] O2.3 按第 6 节补齐用户手册任务，整理运维/开发/英文短入口和项目总览；当前 UI 与未来设计明确分开。
- [x] O2.4 更新中文入口的人类使用/AI 接入路线，核对全套文档示例与源码/测试一致；用虚构路径与数据，状态只链接 STATUS。

**O3 — 验证和差异审查**

- [x] O3.1 在现有 configured_http 与 broker_http 测试中补 proxy/请求限额必要边界和错误顺序；使用独立预期，避免镜像常量测试，无需为简单常量再建测试目标。
- [x] O3.2 运行合成接口示例/适用 CLI 契约与 Native/socket 回归；命令来源记录为已实跑/测试已覆盖/静态核对/需人工四类，不虚构覆盖。
- [x] O3.3 审查新增规则无 adapters/ui 反向依赖，签名/返回码/授权/审计/重试语义无变更；AIDM 工件与 UI/resource 文件相对基线保全。

**O4 — 完整交付**

- [x] O4.1 更新 STATUS、本清单、索引及唯一 `docs/log/OPT-01-EXECUTION-RECEIPT.md`；生成离线页后执行两配置构建/完整 CTest、原版显式 SkipLive 与无 live 凭证检查。
- [x] O4.2 执行结构/链接/反例/漂移和 diff 检查，验证根少于 16、涉及文件无丢失；最终仅文档变化补跑受影响检查即可。
- [x] O4.3 交回规则改动、手册覆盖表、AI 接口入口、命令/退出码、偏差及剩余 UI/架构事项；不提交、发布、部署或修改真实安装。

执行证据统一见 [OPT-01 回执](../../log/OPT-01-EXECUTION-RECEIPT.md)：O0 对应 §1–2 基线／旧入口，O1 对应 §2–3 提取／配置／责任，O2 对应 §3 双消费者文档，O3 对应 §2–4 特征与合成／保全，O4 对应 §4 命令／完整检查和 §5 边界。Debug／Release 均 33/33，原版 SkipLive 14 PASS／2 live SKIP；第一次 Debug 结构元数据失败及修正保留，UI／live 不转为完成。

## 8. 验证尺度与交付标准

代码检查至少覆盖：空 proxy、合法 host/边界 port、前导零、非法字符/多冒号/scheme/越界；两个消费者保留不同错误映射。body 边界用 B、B+1 字节，精确记录 socket 与直接用例的不同失败输出；沿用既有超时/流式测试，不加入依赖真实等待时长的脆弱断言。

两配置及正式验收按 AGENTS：cmake configure/build、ctest、`acceptance.ps1 -BuildDir build/vs -SkipLive`；显式运行仓库无真实凭证检查。当前历史基线 33 项仅供定位，以开工实际注册为准。Node/PS 投影测试继续保持；本批不能以文档整理为由跳过代码回归。

回执列出：哪些代码真的减少重复、哪些常量有明确归属、配置优先级是否实际核对、哪些用户任务已有操作说明、哪些机器接口可复现、哪些截图/UI 流程仍未人工验收。禁止用“架构已彻底解耦”“硬编码清零”“UI 优化完成”作为本批结论。

执行限于合成夹具、仓内文档与上述代码。不得启动现有真实网关、向 provider 发请求、安装服务/计划任务、修改 live credential/ACL/home/helper。遇到无关基线故障记录并继续独立工作；例行 include、构建、索引修复自主完成；发现需要改变协议或安全行为时单列最小问题，不混入机械提取。

## 9. UI 讨论路线（本会话与用户负责）

先确定“人最常来做哪三件事”，再讨论窗口布局与视觉：

1. 主窗口默认打开什么：凭证管理、AI 使用状态或任务概览；已有用户如何快速回到常用工作。
2. 管理信息怎样分层：凭证/服务/身份/设备/授权哪些是主要导航，哪些作为关联详情。
3. 关键任务怎样闭环：选凭证 → 配服务 → 授权限 → 验证可用 → 看失败原因；不让用户跨多个窗口猜状态。
4. 托盘承载什么：状态、打开、启停、退出；关闭窗口、停止入口和退出进程三者语义分别决定。
5. 视觉与无障碍：字号/密度、明暗与状态色、键盘/焦点、DPI、小屏、确认与撤销、敏感信息展示。

这些是讨论问题，不是已经决定的菜单或页面。采用后形成单独 UI 批；Sol 本轮不实现 UI 原型。

## 10. 给 Sol 的英文启动指令

```text
Work in D:\Projects\cred-ledger.
You are the implementation session for OPT-01.
Read AGENTS.md, docs/README.zh-CN.md, src/INDEX_1.md and docs/log/STATUS.md,
then docs/design/engineering/CRED-OPT-01-FOUNDATION-AND-CONSUMERS-PLAN.md.

Execute O0-O4 (16 tasks). Preserve all actual uncommitted B2/AIDM-S1 inputs.
Consolidate only the two equivalent Native proxy validators and the exact
Native constants listed in section 4. Keep values, ordering, public APIs,
authorization, audit, errors, protocol and lifecycle behavior unchanged.
Document actual module responsibilities and configuration ownership.
Deliver a current human task manual and a distinct AI integration entry,
with verified existing HTTP/Broker/CLI/file contracts and synthetic examples.
Correct stale current-facing claims while preserving historical evidence.

The user and design session are discussing the main window and tray separately.
Do not edit src/ui, resources or UI/host assembly. Native socket edits are
limited to the specified constant substitutions. Do not invent new endpoints,
CLI flags, daemons, protocols, retries or configurable security bypasses.
Do not change Node/Broker behavior or the AIDM candidate package.

Run scoped characterization/regression tests and required full Debug/Release,
official -SkipLive, no-live-credentials and repository checks. Record manual
coverage separately from actual UI/live validation. Update actual-depth indexes,
STATUS and docs/log/OPT-01-EXECUTION-RECEIPT.md; regenerate/check the offline guide.
Use Chinese explanations/comments and English identifiers/execution examples.
Do not commit, push, deploy, contact providers or change live credentials,
services, ACLs, tasks, installed helpers or client homes. Resolve routine
implementation details autonomously; report material semantic conflicts with
evidence and continue independent work. Return a concise Chinese handoff.
```
