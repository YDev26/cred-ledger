# ARCH-D1-B2／D2：HTTP 应用用例与必要审计契约

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 文件版号：v1 · 状态：H0–H3 的 14 项已完成，代码与合成验证通过；实机/live 未验收 · 读者：维护者 / 执行会话 / 审阅者 · 来源：[B1](CRED-ARCH-D1-B1-CONFIGURED-ACCESS-PLAN.md)、[HTTP 差异矩阵](CRED-ARCH-D2-HTTP-FLOW-MATRIX.md)、[F2 回执](../../log/HTTP-F2-EXECUTION-RECEIPT.md)及当前源码；项目进度只在 [STATUS](../../log/STATUS.md)。

本批继续应用服务与共享 HTTP 主线：把 Native 的完整同步请求用例从网络适配器移到明确的应用边界，复用 B1 准入服务；把现有 HTTP 传输抽象放到 core，供应用用例与 Broker 共同依赖。先固定影响拆分的审计、响应阶段和读取规则，不等待整个 ARCH-D3 实现。

交付之后，Native 网络入口负责配置装配和 socket，应用用例负责一次请求从检查到结束的编排。Broker 仍使用自身身份与流程，Node 仍使用原路径。共用传输契约不等于三端用例已统一；窄数据投影、Broker 用例接入和跨进程一致性分别保留为后续片段。

## 1. 本次取舍与阅读路线

默认承接已接受的目录、双语和小步提取原则。只突出三项调整：

- 不把整个 D3 前置为阻塞项。本批确定兼容边界并使审计失败可确定性测试；审计失败策略的跨入口统一仍需独立行为变更。
- 不同时提取 Native/Broker 全流程。二者身份、model/scope、脱敏、终态及错误映射不同；先得到一个生产使用的应用用例，再以差异矩阵决定第二个消费者。
- 暂不把 FolderLoad 改成无秘密投影。行选择、字段类型和读取顺序仍是现有契约；不能靠复制部分 JSON 宣称完成秘密隔离或一致快照。

先读 AGENTS、中文入口、源码地图和 STATUS，再读本文。实现只需定位以下文件，不必重跑 S0–S7、A、B1、F1/F2：

| 当前文件 | 核对目的 |
|---|---|
| `src/adapters/CredNativeRequest.cpp`（已删除） | 完整用例、finish、随机 ID、审计、脱敏和实际执行顺序 |
| `src/adapters/CredNativeEndpoint.h`（已删除）、`src/adapters/CredNativeEndpoint.cpp`（已删除） | 保持公共 API、socket 输出及生命周期 |
| `src/core/CredConfiguredAccess.h`（已删除）、`src/core/CredConfiguredAccess.cpp`（已删除） | 复用 B1；不复制身份、placement 和 grant 检查 |
| [CredHttpTransport.h](../../../src/pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.h) | 抽象与 WinHTTP 实现声明目前放在同一头中 |
| [CredFolderRepository.h](../../../src/pipeline/L2-Common/L2_1-FolderRepository.h)、[CredFolderAudit.h](../../../src/pipeline/L2-Common/L2_1-FolderAudit.h) | 一次性加载与 bool 审计结果；不是事务或持久性证明 |
| [cred_broker_http_tests.cpp](../../../tests/integration/cred_broker_http_tests.cpp) | 既有 Native/socket、F1/F2 回归与 FakeTransport |

当前源码观察：Native 在调用 head sink **之前**设置 started；Broker 的 Audit 忽略 append 返回值；Node appendAudit 捕获并忽略异常。这里是源码证据，新增阶段测试由执行会话完成。

## 2. 文件结构与职责

不增加根项，不建空 application 目录，不增加新库层级。以下是执行目标，设计交付时这些新源码尚不存在。

| 路径 | 本批职责 |
|---|---|
| `src/core/CredHttpTransport.h` | 从旧头原样承接 HttpRequestSpec、HttpResponseHead、HttpTransportError、两个 sink 别名及 HttpTransport；只含标准头 |
| `src/adapters/CredHttpTransport.h` | 保留旧 include 入口，包含 core 传输头，保留 WinHttpTransport 声明；不复制类型定义 |
| `src/core/CredConfiguredHttp.h/.cpp` | 新增同步 `execute_configured_http`；承接 Native 用例并复用 check_configured_access、service builder 和原秘密解析 |
| `src/adapters/CredNativeRequest.cpp` | 保留配置加载；native_responses 变为配置投影、依赖装配、调用与结果映射的薄包装 |
| `src/adapters/CredNativeEndpoint.h` | 保持 NativeEndpointConfig、NativeRequestResult 和函数签名；无需改成新类型别名 |
| `tests/integration/cred_configured_http_tests.cpp` | 新增无 socket、虚构文件、可控审计/ID、FakeTransport 的应用用例测试 |
| `tests/integration/cred_broker_http_tests.cpp` | 保留已有 Native 和 Broker 集成回归，补原入口特征证据 |
| `CMakeLists.txt`、实际层级索引、源码地图 | 新 cpp 加入原 cred_folder_core；新增 cred_configured_http_tests；原测试名与目标保留 |

core 用例不 include adapters/ui/host 头，不引用 BrokerAuth、NativeEndpoint、WinHttpTransport。WinHTTP 实现、默认 transport 选择和 socket 留在适配器。秘密清零仍可能使用 Windows API，现阶段不是纯策略模块或跨平台库；不将它加入 cred_grant_policy。

## 3. 应用接口、装配与所有权

接口使用 `cred` 命名空间。下列名称是执行目标；具体 include、局部命名可自主调整，字段含义和边界保持。

```cpp
struct ConfiguredHttpConfig {
    std::filesystem::path folder, grants;
    std::string authority = "host-a";
    std::string prefix, subject, binding, run, node, service, credential;
    std::string placeholder, proxy;
    int epoch = 1;
    std::vector<std::string> models;
};

struct ConfiguredHttpResult {
    int status = 500;
    std::string code = "internal_error";
    bool started = false;
};

struct ConfiguredHttpDependencies {
    std::function<bool(std::string&)> create_request_id;
    std::function<bool(const FolderAuditEvent&)> append_audit;
};

ConfiguredHttpResult execute_configured_http(
    const ConfiguredHttpConfig& config,
    const std::string& target,
    const std::string& authorization,
    const std::string& body,
    const ConfiguredHttpDependencies& dependencies,
    HttpTransport& transport,
    const HttpHeadSink& head_sink,
    const HttpChunkSink& chunk_sink);
```

配置仅由 Native 入口逐字段投影，保留字段默认值；端口不进入应用服务，审计路径只由装配回调捕获。target/authorization/body 是原请求原值，不能由调用者传入自称已授权的标志。placeholder 仍是本机准入信息，不能写日志或作为结果返回。

生产装配规则：

- create_request_id 调用原 broker_random_hex(16, ...)，丢弃内部错误文本，保留 random_unavailable/503；把该依赖留在适配器，不将 BrokerAuth 引进 core。
- append_audit 同步调用原 append_folder_audit_to(cfg.audit, cfg.node, event, ignored)，返回原 bool；不额外打印错误、重试或异步排队。回调仅借用 event，不保存引用。测试替身可以复制事件用于断言。
- 两个回调必需，不提供“空依赖即成功”默认值。生产装配保证存在；普通失败用 false 表示。异常位置沿用旧代码：随机 ID 在原 try 外，start/finish 保持原 try/catch 布局；本批不设计新的全局异常恢复语义。
- grant 时钟/读取仍由应用用例在旧位置装配 B1 回调，不增加读取、重试、缓存或提前取时；folder 仍由现有 repository 加载。审计的 steady_clock 与授权 UTC 时钟保持各自用途。
- 传输沿用现有 HttpTransport，不另建同义 ITransport。所有调用同步，输入、依赖、sink 活到函数返回；不存入成员、不启动后台任务。
- 输出只有 status/code/started，不返回 raw JSON、凭证、request spec 或 FolderLoad。原秘密和头部清零守卫的作用域必须覆盖原全部路径；并不声称其他中间字符串都已清零。

应用服务仍含 Native Responses 的协议规则，名称限定为 configured_http。不要命名为已统一的 UniversalAccessService。请求检查之所以一起进入应用用例，是为了保留早期拒绝的审计与 finish 顺序；socket framing、Host、HTTP method 和 Content-Length 校验仍在 NativeEndpoint。

## 4. ARCH-D3 必要契约

### 4.1 审计与响应阶段

本批选择**保持现有 Native 行为并明确其含义**；没有批准把 Broker/Node 改成 Native 的审计策略。

| 场景 | 本批必须保持的 Native 行为 |
|---|---|
| 请求 ID 生成失败 | 503/random_unavailable，started=false；不加载 folder、不审计、不发送 |
| 外发前拒绝 | 原 status/code 进入 finish；尝试一次 terminal 审计；审计 false 且未 started 时覆盖为 503/audit_unavailable |
| start 审计 false | 不调用 transport；走 finish(503, audit_unavailable)，因此仍会尝试 terminal 审计；不能把两次尝试压成一次 |
| start 审计 true | 表示追加函数报告成功，允许进入 Send；不代表 fsync、上游收到请求或请求一定执行 |
| head sink 调用 | 只有合法首个 head 才进入；在调用 sink 前设置 started=true；sink false/throw 时也不能声称未开始响应 |
| terminal 审计 false 且 started=false | 返回 503/audit_unavailable，即使此前 Send 已经调用；不自动重试 HTTP |
| terminal 审计 false 且 started=true | 保留旧 status/code；已经进入响应输出阶段，不能追加第二份 JSON 错误或改写状态头 |
| transport false/截断/缺 head | 原 502/upstream_failed；原 catch、尾部丢弃及 started 值保留 |
| 成功后的 pending 尾部输出 false | 原 502/client_closed；不重新发送、不把局部已输出内容当可撤销 |

`started` 是现有“已尝试交付合法响应头”的本地标记，不是用户收到、网络确认或 provider 完成的证明。audit.bytes 是已接受进入处理的原始响应字节，不是脱敏后字节，也不是客户端实际接收字节。审计 started 事件名称保留兼容，但它发生在 Send 之前。

Broker F1 的 end 帧被本地 sink 接受，也不证明远端消费成功。Broker/Node 的 best-effort 审计及覆盖缺口记录为后续 D3 行为设计事项；本批不能因抽出共同 HttpTransport 就统一它们。

### 4.2 读取、撤权与部分失败

本批保证每次请求按旧位置读取 folder、在 B1 到达 grant 段时重新读取 grants，不复用前次允许结果。它们是不同时间的读取，不能称为原子快照。

- 若本次 load_grants 已读到有效 revoke，原 evaluator 拒绝。下一次请求必须重新加载；若读取失败，沿用现有失败路径，不能退回上次允许值。
- 若 grant 已判允许，随后才发生 revoke，本次请求没有额外重验或中途撤销机制，可能继续发送。下一次有效读取才能观察该 revoke。本批不引入新的“发送前再读一次”保证；再读仍不能消除检查与发送之间的竞争。
- 传输开始之后，撤权不能追回已发字节，也不能保证上游尚未执行。超时/断流同样不能证明 provider 没有产生副作用；用例不自动重试。
- folder 与 grants、不同 folder 文件可能来自不同修订时刻；resource_revision 限制只校验实际载入值，不证明跨文件一致性。
- Broker 的 run HMAC/replay 消耗顺序保持，F2 拒绝之后不回滚已消耗状态；本批不新增 Broker 重验、不把 Native 配置上下文冒充 run 认证。

要实现更强保证，需要另行设计所有读写者共同参与的版本/锁协议、允许执行的边界及中断语义。不能持有存储写锁贯穿网络请求，也不能仅在一个读取函数上加锁就声称跨进程线性化。

## 5. 精确提取路线与 D2 共享边界

保持 Native 原函数的完整顺序：日志/审计初值 → 随机 ID → steady_clock 起点及 finish → route/placeholder/body/model → folder → B1 → grant 审计字段 → service → secret → builder/proxy → spec → start audit → Send/脱敏 → finish。

先完成传输头拆分，再将用例原样提取，最后将两处外部依赖替换成同步回调。保留 try/catch 和清零守卫位置；禁止顺带改变脱敏算法、大小上限、超时、Content-Type、proxy 规则或错误优先级。配置加载还用到的短 helper 可留局部副本，不为几个函数增加通用工具层。

| 可共享部分 | 本批处理 | 下一片条件 |
|---|---|---|
| grant 判定、service builder | 已共享，继续调用 | 不复制第二套 evaluator |
| HttpTransport 与请求/响应类型 | 移至 core，旧 adapter 头转引；Native 用例直接依赖 core 头，Broker 沿旧 include 使用同一类型 | 实现仍为 WinHTTP/FakeTransport |
| configured route 完整用例 | 本批新增并接入 Native | 第二个消费者必须满足该配置身份契约 |
| Broker 已认证 run 上下文 | 留原路径 | 另设计 authenticated-run 用例，不能用 caller-selected mode 切换信任 |
| 响应脱敏与终态 | 保留 Native 与 F1 各自行为 | 单独对比表示、替换文本、限额和失败后 sink 语义，再决定共用 |
| 审计失败策略 | 生产保持原差异，Native 可注入验证 | 若统一，明确 Broker/Node 兼容变更与部署影响 |

## 6. 验收矩阵

新测试采用独占临时目录和虚构秘密，不调用 provider；阶段控制使用同步回调/假传输，不用 sleep 猜测竞争窗口。

| 验证 | 必须观察的结果 |
|---|---|
| 原入口兼容 | 同一夹具下 status/code/started、外发次数、spec、输出字节、事件顺序及 grant/event 字段保持；request_id/duration 等非确定值按格式与关联关系验证 |
| ID 和早期失败 | ID false 零副作用；route+错误认证保留 route 优先；body/身份等拒绝零 Send；terminal false 覆盖拒绝结果 |
| 审计开始失败 | 第一次 append false，记录随后 terminal 尝试；即使第二次 true，Send 仍为零；固定短语和字段不包含哨兵 |
| 审计结束失败 | start true、terminal false；分别覆盖 Send 无 head、成功 head/body、head sink false；断言 started 与最终结果，不按“是否发过头”自行重定义 |
| sink/transport 失败 | head/chunk false、head/chunk/Send 抛错、truncated、缺 head、尾部拒绝；以原调用行为为期望，保留 Native catch/finish 与 Broker F1 回归 |
| 撤权读取边界 | 第一次请求已通过 grant 后，在 start audit 回调追加有效 revoke；首次仍走既定 Send，下一次 grant_denied 且零新增 Send；不用真实并发写入竞争来声称线性化 |
| 原允许结果不缓存 | 成功请求后把 grants 改为损坏/不可读，下一次拒绝；恢复有效 revoke 后仍拒绝；不使用旧允许值 |
| 秘密与输出 | 原跨块哨兵脱敏、失败丢弃 pending、固定错误、audit 无 secret/body/auth；不把所有副本内存清零列为已验证 |
| 接线与构建 | core 新头不 include adapter/Windows；应用实现不 include adapter；旧 include 用户可构建；只有一套 HttpTransport 类型定义；纯 grant 库仍独立 |
| 全仓 | F1/F2、Native/socket、Node、CLI 原回归保留；两配置完整 CTest、正式 SkipLive、结构/链接/反例/离线漂移 |

故障注入不改变生产默认依赖。测试应使用独立预期值/事件序列，不能只比较“旧包装器调用新函数”与“直接调用新函数”后宣称行为保持。提取前先在原入口补特征证据；提取后再测可注入阶段。

## 7. 执行清单：H0–H3，共 14 项

复选框只记录实际完成；项目结论写 STATUS。新批次回执在执行时创建为 `docs/log/ARCH-D1-B2-EXECUTION-RECEIPT.md`，登记到本层日志索引，不提前生成空回执。

**H0 — 基线与旧行为证据**

- [x] H0.1 保存实际未提交工作区相关文件、摘要、HEAD 与测试注册到 build 下独立批次目录；保留 S0–S7/A/B1/F1/F2 与其他工作，记录真实根项。
- [x] H0.2 在旧 Native 入口补关键特征断言并运行；记录拒绝优先级、start 失败无外发、head sink false/throw 的 started、现有输出及审计字段。
- [x] H0.3 核对传输头全部消费者、原 30 项测试是否仍注册及基线结果；历史 PASS 不作本批运行证据。

**H1 — 应用用例与共享传输契约**

- [x] H1.1 拆分 core 传输契约与 adapter WinHTTP 声明，保留旧 include 与所有类型/签名/默认值，核对无重复定义。
- [x] H1.2 新建 ConfiguredHttpConfig/Result/Dependencies 及 execute_configured_http；按第 5 节提取并复用 B1，保留检查/副作用/异常顺序。
- [x] H1.3 Native 包装器逐字段投影、装配随机 ID/审计回调、映射原结果；保持原公共 API、socket、配置加载、端口及生命周期。
- [x] H1.4 CMake 接入原 cred_folder_core；检查新增 core 代码没有 adapter 依赖、纯 grant 库不反向依赖；不重排 Broker/Node 流程。

**H2 — 契约与回归**

- [x] H2.1 新增 cred_configured_http_tests 并注册，覆盖审计阶段失败、请求 ID、sink/transport 失败、事件顺序、秘密哨兵与输出结果。
- [x] H2.2 用确定性回调完成撤权后读取、损坏文件拒绝与不缓存断言；明确哪些属于合成时序，不能推广为多进程并发保证。
- [x] H2.3 运行新用例、原配置准入、HTTP/Broker/auth、grant、CLI、Node 聚焦回归；核对 F1/F2 生产控制流未受影响。

**H3 — 交付与证据**

- [x] H3.1 更新实际索引、源码地图、STATUS、本计划复选框和唯一 B2 回执；先生成离线页，再跑最终含结构检查的 CTest。证据：pre-full-guide/structure.log；最终仅文档变更后重新生成并检查漂移。
- [x] H3.2 两配置构建与完整 CTest，逐名确认原测试保留；若基线为 30 项且只新增本测试，预计 31 项，以实际注册为准。实测各 31/31，原 30 名完整保留；final-evidence.json 核对 CLI 两配置路径。
- [x] H3.3 运行原版显式 SkipLive、仓库无真实凭证检查、结构/链接/反例/漂移检查；记录命令、退出码、跳过与偏差，不用诊断续跑替代正式验收。正式验收 14 PASS / 2 live SKIP，exit=0；命令与限制见 B2 回执。
- [x] H3.4 复核相关文件无丢失、差异范围与根项少于 16；交回结果及剩余 D1-B/D2/D3/D4/D5，不提交或部署。445 份基线均保留，431 份字节未变；根仍 15 项，HEAD/索引未变，详见 preservation-audit.json。

```powershell
cmake --preset vs2022-x64
cmake --build --preset debug --parallel
ctest --preset debug --output-on-failure
cmake --build --preset release --parallel
ctest --preset release --output-on-failure
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/acceptance.ps1 -BuildDir build/vs -SkipLive
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/verify-repo-no-live-creds.ps1
node scripts/dev/generate-guide.mjs
node scripts/checks/structure-check.mjs
node scripts/dev/generate-guide.mjs --check
```

文档变更后生成页要先于最终测试；上列命令可用于中间验证。例行 include、构建或夹具修复自主处理。若发现原实现安全缺陷，记录最小反例并单列修复，不把不安全行为包装成永久兼容要求；继续不依赖该问题的工作。回滚只恢复本批保存的文件与接线，不 reset/clean/stash 全仓。

## 8. 后续顺序与 ARCH-D5 的位置

| 后续交付 | 先回答的问题 | 与本批关系 |
|---|---|---|
| B3／D2 第二片 | Broker 独立已认证上下文、哪些编排阶段确实同义、哪些映射留入口 | B2 回执后依据真实依赖细化；不要求先做完 D3 |
| D1-B 窄读取投影 | 最少字段、行选择/非法类型语义、版本来源与秘密可见范围 | 本批保留宽加载，后续单列迁移 |
| D3 剩余 | Broker/Node 审计失败策略、读取版本协调、撤权边界和部分失败恢复 | 本批只确定最小兼容契约，没有事务/锁协议实施 |
| D4 | 性能基线、并发上限、取消、停止时限及缓存失效 | 不为抽取用例增加缓存或异步任务 |
| D5 | Native/Node 能力差距、每条路由迁移条件、发布清单与回退、真实客户端验收 | 可以先盘点；真实迁移需要明确目标行为和单独部署安排 |

D5 初步能力证据：Native 配置加载只接受一条 direct/enforce_auth 路由，应用请求限定 Responses、bearer 服务认证；Node 有多路由及 direct/proxy 分支，并支持更多认证表示。因此暂不建议把 Native 设为 Node 的完整替代品。后续逐路由记录“当前入口/所需能力/目标入口/缺口/合成证据/实机证据/回退方法”，不自动改客户端配置。此处是设计起点，不是已完成的全面能力审计。

## 9. 给执行会话的英文指令

```text
Work in D:\Projects\cred-ledger.
You are the implementation session for ARCH-D1-B2 / ARCH-D2.
Read AGENTS.md, docs/README.zh-CN.md, src/INDEX_1.md and docs/log/STATUS.md,
then docs/design/engineering/CRED-ARCH-D1-B2-HTTP-APPLICATION-PLAN.md.

Execute H0-H3 (14 tasks) only. Preserve the actual uncommitted working tree,
including structure, A/B1, F1/F2 and unrelated user work.
Extract the Native synchronous HTTP use case into execute_configured_http.
Reuse check_configured_access. Move the existing transport interface/types
to core while preserving the adapter include and WinHTTP implementation.
Keep Native public APIs, ordering, audit failure behavior, started semantics,
secret lifetime, redaction, protocol mappings and read timing unchanged.
Inject only the specified synchronous request-ID and audit callbacks.
Do not unify Broker/Node behavior, add caches, locks, retries or async work,
or claim atomic snapshots, linearized revocation or remote delivery.

Capture old-entry characterization evidence before extraction. Add the
specified deterministic audit and revocation timing tests, retain all F1/F2
regressions, and run Debug/Release CTest and official -SkipLive acceptance.
Update checklist evidence, STATUS, actual-depth indexes and the single
docs/log/ARCH-D1-B2-EXECUTION-RECEIPT.md. Regenerate and check the offline guide.
Report actual commands, exit codes, deviations and unverified boundaries.
Use Chinese explanations/comments and English identifiers/execution text.
Do not commit, push, deploy, contact providers or alter live credentials,
ACLs, scheduled tasks, installed helpers or real client homes.
Resolve routine details autonomously; report material semantic conflicts
with evidence while continuing independent work. Return a concise Chinese receipt.
```

本批逐项运行结果见 [B2 执行回执](../../log/ARCH-D1-B2-EXECUTION-RECEIPT.md)；历史观察与当前测试分别记录，不把合成时序推广为跨进程保证。

> OPT-04 删除批说明：文中标为“已删除”的源码路径是历史设计/实施事实；当前替代路径和删除影响见 [回执 §12](../../log/OPT-04-EXECUTION-RECEIPT.md#12-授权删除与单后端收缩)。
