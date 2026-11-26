# HTTP-F1：Broker 流式响应脱敏修复计划

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 文件版号：v1 · 状态：产品修复与合成验收完成；HTTP-F2/live 仍开放 · 读者：维护者 / 执行会话 / 审阅者 · 来源：[B1 执行回执](../../log/ARCH-D1-B1-EXECUTION-RECEIPT.md)、[HTTP 差异矩阵](CRED-ARCH-D2-HTTP-FLOW-MATRIX.md)及本文链接源码；项目进度以 [STATUS](../../log/STATUS.md) 为准。

本批是有意改变不安全响应行为的修复，不是继续做纯搬迁。修复 Broker http.request 流帧中的认证值泄露，并整理已知仓库登记问题，使正式验收能恢复运行。F2 的 model/scope、Native/Node 的访问流程、审计持久化策略、并发撤销和 live 部署均另批处理。

基线为 2026-11-17 的实际工作区：HEAD `29b65b2` 加未提交 S0–S7、ARCH-D1-A/B1。B1 两配置 CTest 各 27/28，唯一失败为已有 7 项结构登记错误。此次设计没有运行新产品测试，也没有修复 F1。

## 1. 问题、范围与阅读路线

B1 用 FakeTransport 复现了 bearer 原值、Basic base64(username:secret)、query 百分号编码值的完整块及跨三块回显。六个流式场景的 chunk 解码后仍含认证值；非流式对照已脱敏。汇总 response 没有明文不能证明流安全，base64 帧只是编码。

先读 [AGENTS](../../../AGENTS.md)、[中文入口](../../README.zh-CN.md)、[源码地图](../../../src/INDEX_1.md)、STATUS 和本计划。代码按下列路线阅读：

| 文件 | 本批相关职责 |
|---|---|
| [CredBroker.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp) | RedactHttpSecret、FilterResponseHeaders、HandleHttpRequest 的 head/chunk/end/error 分支 |
| [CredHttpTransport.h](../../../src/pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.h) / [.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.cpp) | 同步回调，false 要求停止；WinHTTP 以 sent=true、truncated=true 返回超限截断 |
| [CredBroker.h](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.h) | BrokerStreamSink 与流式汇总返回契约 |
| [CredCli.cpp](../../../src/pipeline/L0-Pre/L0-Cli.cpp) | 客户端逐帧解码 chunk、识别 end/error；确认不依赖原 transport 块数 |
| [cred_broker_http_tests.cpp](../../../tests/integration/cred_broker_http_tests.cpp) | FakeTransport/FakeSink、原非流式脱敏与 stream 测试、Native 回归 |
| [gateway-response-redactor.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponseRedactor.mjs) | 参考现有字节流处理经验；本批不修改 Node 或要求 C++ 调用 JS |

已知其他风险不假装修完：模型/资源约束 F2、Node 响应限额、所有秘密副本清零、任意编码后的 secret 回显、HTTP 内容语义保持和跨进程隔离，均不由本批结果证明。

## 2. 允许改变的行为与保留的协议

| 项目 | 本批决定 |
|---|---|
| 数据处理位置 | 上游字节进入 Broker 后先脱敏，再 base64 编码成 chunk；禁止先编码再匹配 |
| 匹配表示 | secret 原始字节；basic 另加 base64(username:secret)；query 另加现有 percent_encode_query(secret)。bearer/header 使用原值；secret 为空则无模式。沿用现有非流式保护集合，不任意 URL 解码或解析 SSE/JSON |
| 替换标记 | 使用 Broker 现有 `***`；不扫描新生成的标记，不让替换输出再次参与匹配 |
| 块划分 | chunk 数量和大小可变化；seq 从 0 连续递增；不发空 chunk。消费者应按顺序拼接解码内容 |
| 正常结束 | 仅在 transport 成功、未截断、head 已接受、所有输出成功后发送 end；end 接受后汇总才是 stream_ok/exit 0 |
| 截断 | sent=true 但 truncated=true 也视为失败；丢弃尚未判定尾部，发送 error/response_too_large/exit 13，不发成功 end |
| sink 拒绝或抛错 | 立即标记流不可写，停止输出、丢弃尾部；不再次尝试 error/end；汇总 stream_aborted/exit 13 |
| 传输失败/异常 | 丢弃尾部；sink 仍可写时最多尝试一个 error；保持既有稳定 transport code，错误 message 改用固定安全文本，不转发任意 transport.message |
| 统计 | bytes 和审计 bytes 继续计收到的原始 body 字节（cap 内已接受输入），不计 base64 或替换后长度；失败时可能大于已交付字节，回执明确此含义 |
| 非流式/响应头 | 保留非流式原有映射与替换顺序；复用认证模式收集。头仍按既有允许列表处理，不新增头透传 |
| Native/Node | 不改生产逻辑；其既有回归继续运行 |

`end` 帧保持 `bytes` 与 `truncated` 字段，正常结束时 truncated=false。原来截断却发 end/truncated=true 的路径明确改为 error；这是本批必要的失败处理变更。上游 HTTP 4xx/5xx 若传输完整，仍按现有 start.status 表达，不自动当成本地传输失败。

## 3. 可复用的字节脱敏模块

新增 `src/core/CredStreamRedactor.h/.cpp`，只依赖标准 C++，加入现有 cred_folder_core；不要放入语义无关的 cred_grant_policy，也不新建一个空层次库。为它建立只编译该实现的独立测试目标，证明不依赖 FolderLoad/JSON/WinHTTP；无需新建共享服务接口。

建议接口形状（具名类型在 cred 命名空间内；允许执行者调整私有实现）：

```cpp
class StreamRedactor {
public:
    using Sink = std::function<bool(std::string_view)>;
    explicit StreamRedactor(std::vector<std::string> patterns);
    bool Push(std::string_view bytes, const Sink& sink);
    bool Finish(const Sink& sink);
    void Abort() noexcept;
    // 不可复制；实例仅供单次同步响应使用。
};
```

Sink 的视图仅在本次调用有效；不得保留引用。Push/Finish 返回 false 后进入终止状态，不再回调；重复 Finish/Push-after-close 返回 false，不输出。Abort 可重复调用，丢弃内部尾部。sink 异常应转换为 false 并终止，Broker 的 Write 包装也显式捕获异常。内存分配失败由 Broker 外层局部异常处理转为固定失败，不回显异常 what()。

**匹配定义：按输入字节位置覆盖所有完整匹配区间，合并重叠及相邻区间，每个连续被覆盖区间输出一个 `***`，其余原字节按原序输出。**

这比依次 replaceAll 更明确：例如模式 `aba` 与 `bab`、输入 `abab`，整个区间被覆盖，仅输出一个标记；不能消耗第一个匹配后漏出另一个重叠匹配的尾部。重复/空模式分别去重/忽略。UTF-8 与 NUL 作为字节处理，禁止用 C 字符串终止符判断长度。

没有命中时，正常完成的全部解码 body 必须逐字节相同；有命中可能破坏 SSE/JSON 或压缩内容，保护秘密优先，不宣称内容仍能解析。固定标记自身可能恰好与极短 secret 相同，测试应验证原始匹配区间已替换及已约定的输出，不以“输出永远不含任意 secret 子串”这个不可能的条件判定所有输入。

### 缓冲与计算边界

令 L 为最长模式长度。匹配器最多保留 L-1 个尚未安全输出的输入字节，以及模式/匹配状态；输出 scratch 固定不超过 16 KiB。Push 接到任意大块也增量处理，不能把整个响应或整个大块复制进 pending；base64 只针对有界输出批次。

推荐对每个模式使用 KMP 等增量匹配，记录已匹配的输入区间并合并；收到位置 i 时，只有位置不大于 i-L+1 的字节可以最终输出。保留跨 Push 的“上一输出位置是否已覆盖”状态，避免把同一连续覆盖区间拆成多个标记。区间维护需线性或摊还线性，不能每命中一次就重新涂写 L 个位置；不能对响应每个字节都复制/扫描最长模式。此处模式通常最多两个，优先易审阅的增量算法，无需引入通用多模式匹配依赖。

Broker 设置**去重后模式总字节数上限 64 KiB**，最长模式不超过这个上限。创建编码表示前使用检查过的长度运算，避免巨大输入/整数溢出；超限或初始化失败在调用 transport 前返回已有拒绝形状、code=redaction_unavailable、exit 13、固定中文消息。不截断模式，不退回原始透传。此限制只对本批流式保护初始化生效；不改变凭证存储 schema 或既有非流式容量契约。

正常 EOF 的 Finish 将剩余输入作为完整数据扫描结束，完整匹配继续替换，不构成完整匹配的短前缀可以输出。失败/截断时不得调用 Finish，而是 Abort 丢弃尾部。此前已经输出的字节也必须满足“未来输入不能组成跨边界秘密”的条件，不能寄希望于错误帧撤回输出。

模块输入与缓冲内会持有秘密，限制生命周期、禁止日志并避免无用复制；清空容器不等于可证明清零，本批不宣称解决全部进程内残留问题。

## 4. Broker 接线与流状态

在现有 service/auth 解析与 stream 入口检查之后、transport.Send 之前，为流式请求一次性构建模式集合与脱敏器。模式构造由 Broker 的单一 helper 负责；现有 RedactHttpSecret 复用同一集合、保持原 raw→basic/query 替换次序。不要令非流式路径为复用接口引入新的 64 KiB 拒绝。

所有 `BrokerStreamSink::Write` 经局部 `write_frame` 包装：同步捕获异常；false/异常即置 sink_failed，此后零次写入。start 成功后才接收 body；重复 head、head 前 body、transport 返回成功但没有 head，统一作 http_failed，Abort，最多发一次固定错误帧。不修改 WinHttpTransport 来掩盖无效回调序列。

```text
准备模式/脱敏器
  -> head -> 安全响应头 -> Write(start)
  -> body -> 原始字节计数/限额 -> redactor.Push -> Write(chunk)
  -> Send 返回
       完整成功且 sink 可写 -> redactor.Finish -> Write(end) -> stream_ok
       截断/传输错误/异常 -> redactor.Abort -> 最多一次 Write(error) -> 失败
       任一 Write 失败 -> redactor.Abort -> 不再 Write -> stream_aborted
```

在 Broker chunk callback 也检查累计原始输入不超过 spec.max_response_bytes 的有效上限，使用减法检查溢出。若假 transport 提供超限块，整块拒绝、不交给脱敏器，记录 response_too_large；这不替代 WinHTTP 自身限额。上限为零时沿用 transport 的 4 MiB 默认，不把零解释成无限。

每次成功接受输出 chunk 后再推进 seq；未接受的块不重试。输出为空时不写帧。`body_bytes` 在 cap 内输入交给脱敏器前累计，即便该次 Push 因 sink 失败而终止也不改称 delivered bytes。

终态优先级：已发生 sink 失败 → stream_aborted；其次本地/transport 截断 → response_too_large；其后回调顺序错误或异常 → http_failed；其余 transport 失败使用静态允许列表。允许 code 为当前 WinHTTP 使用的 timeout、http_failed、bad_input、request_too_large、redirect_denied、stream_aborted；未知或空 code 归 http_failed。每个 code 对应固定中文消息，不把 raw error.message、secret、body 或 URL 拼进 error、审计 note 或汇总结果。

初始化失败发生于 stream 发送之前，返回普通 Deny，不伪造 start/error 帧。成功 end 的 Write 返回 true 后，才设置成功汇总并写终态成功审计；end 写失败时汇总及审计按 stream_aborted。失败 error 写失败同样汇总 stream_aborted，不再写第二帧。审计 append 仍沿用既有 best-effort，本批不加入 start audit gate 或重试；只修正“本地已知发送失败却记成功”的分支，不能声称远端应用已经消费完整结果。

## 5. 文件、测试与允许改动

| 文件 | 目的 |
|---|---|
| `src/core/CredStreamRedactor.h/.cpp` | 单一 C++ 字节流匹配状态机；无 HTTP/认证知识 |
| `src/adapters/CredBroker.cpp` | 构造认证表示、流式接线、状态/结束/失败和安全错误映射；非流式仅共用模式来源 |
| `src/adapters/CredBroker.h` | 补充 sink false/异常与流结束契约的中文说明 |
| `tests/core/cred_stream_redactor_tests.cpp` | 新增独立内存测试，不链接整个 core，不使用真实凭证 |
| `tests/integration/cred_broker_http_tests.cpp` | 将 F1 六例转为防泄露回归，增加 sink/transport/截断/异常/限额用例；保留 Native 与非流式测试 |
| `CMakeLists.txt` | 将实现加入 core；测试目标直接编译同一 .cpp 并注册 cred_stream_redactor_tests，不能复制算法 |
| 结构检查、登记、文档与生成页 | 按第 7 节精确恢复登记；不降低未知项、链接和根数量检查 |

Native/Node、grant/access 策略与 BrokerAuth 生产源码不改。F2 不混入本批。原 Stream 测试不再断言 transport 两块必然对应两帧，改为 seq 连续、正确终态和解码拼接结果。

## 6. 验收矩阵

| 测试组 | 必须验证 |
|---|---|
| 原 F1 复现 | bearer/basic/query 的完整块和跨块回显；逐个解码所有 chunk 并拼接检查。非流式对照继续通过，汇总无明文不是唯一断言 |
| 模式与字节 | 空/重复/单字节/包含/重叠/相邻模式；每个切分点、逐字节、多种固定分块；UTF-8、NUL；不命中时原样输出；替换标记不再匹配 |
| 独立正确性依据 | 测试用离线参考：在原始完整输入上枚举全部命中区间并合并，再渲染；与流算法在固定种子的多组输入/分块对比。不能用生产 Finish 生成“期望” |
| 正常尾部 | 匹配恰好到 EOF、短于 L 的普通响应、secret 真前缀 EOF、空响应；尾部输出失败不能发 end 或报 stream_ok |
| 失败尾部 | 完整/部分秘密进入 pending 后 timeout、Send=false、Send 抛异常、truncated；均不 flush 未决尾部，无成功 end |
| sink 失败 | start、普通 chunk、Finish chunk、end、error 各阶段返回 false 和抛异常；首次失败后调用数不增加，transport callback 返回 false，汇总失败 |
| 回调/限额 | head 前 chunk、重复 head、成功却无 head；累计 cap 边界、超限块、sent=true+truncated；拒绝后即便坏假 transport 继续 callback 也不得输出 |
| 错误泄露 | 假 transport code/message 中放哨兵；所有帧、汇总、审计不回显。允许响应头中的原始/basic/query 认证表示仍脱敏 |
| 容量与复杂度 | 64 KiB 模式边界与超限拒绝，初始化失败零外发；大块/重复前缀输入无全量响应缓存。审查 pending/输出内存上界及匹配算法，不以不稳定的秒数阈值证明复杂度 |
| 协议与统计 | seq 连续、无空 chunk、bytes 为 cap 内原始输入量；替换前后长度不同不误计；普通非命中响应完整一致；upstream 4xx/5xx status 保留 |
| 全量 | 既有 28 项保留，新增独立 redactor 测试预计 29 项；Debug/Release 构建/CTest，正式 SkipLive，结构/反例/链接/漂移检查 |

审计测试重用现有临时环境重定向方式，先确认只写合成目录；不为本批测试修改真实审计路径。F2 仍保持“已复现、未修复”，不将其缺口作为已修安全保证。

## 7. 七项结构登记问题的具体处理

不运行这里涉及的部署脚本。保存原始字节和摘要，不输出配置值或认证材料；只阅读必要结构/调用关系。

| 已知问题 | 本批允许且推荐的处理 |
|---|---|
| 根 `.gitconfig` 未登记 | 文件包含 credential/user 配置节；本批只读取了节名、未输出值。按**本机可选配置**精确登记这个文件名，保留原位/原字节，不执行 Git 配置写入，不使其成为必需仓库文件。中文根项表说明可能由显式环境/工具引用，Git 不会仅因它在仓根就自动加载；不声称已经证明全部来源 |
| 三份 Hermes 日志未登记 | 在 docs/log/INDEX_2.md 登记原文件及“其他会话交付、事实以原文为准”的简短职责；不改历史正文、不复制其认证信息到状态板、不将其升级为本批验证事实 |
| scripts/4b-lite 未登记 | 原位保留两份脚本；父索引登记，添加 INDEX_2.md 和目录注册。说明它是其他会话新增的原路径工具，可能依赖 PSScriptRoot，操作账号/凭证，未运行；与 scripts/setup/4b-lite 的已有职责区分，待专门迁移时再处理调用引用 |

这是一条明确的局部设计调整：保留新来的材料并如实登记，避免未经核实移动后破坏外部引用。不是添加通配豁免。检查器仅接受准确的可选 `.gitconfig`，仍将其计入根总数，未出现时不报缺失；报告本机项但不读取内容。任意其他未知根项仍失败，根达到 16 项仍失败；新增目录仍检查清单、层号和链接。

反例至少覆盖：没有可选配置仍通过；有准确 `.gitconfig` 且共 15 项通过；另一个未知名字失败；加到 16 项触发 ROOT_BUDGET。不增加隐藏文件全免规则，不跳过 Hermes 文档或 4b-lite 的链接检查，不修改 live/全局 Git 配置，不自动提交本机配置。

当前 15 项满足少于 16 的用户规则，无需为恢复检查搬走/删除文件。若执行时材料又变化，重新核实，仅处理有明确归属的登记，记录剩余冲突；不要覆盖其他会话新改动。

## 8. 执行待办与完成标准

**R0：保存基线与建立失败证据**

- [x] R0.1 保存实际工作区、HEAD、相关原文件/摘要，确认既有 28 项注册及 7 项结构错误，保留全部未提交工作；复用已有构建证据时标明日期，不冒称重新运行。
- [x] R0.2 将 F1 六例整理进正式 Broker HTTP 测试，先在旧实现验证确实失败；准备可拒绝/抛错 sink 和可控 transport，测试不依赖 build 中一次性探针才能运行。

**R1：匹配模块与 Broker 修复**

- [x] R1.1 实现单一有界增量脱敏模块与独立参考测试，落实重叠区间、Push/Finish/Abort、缓冲及失败终止语义。
- [x] R1.2 在 Broker 收口认证模式来源，加入流式 64 KiB 模式上限与安全长度检查；不改变非流式原有拒绝条件。
- [x] R1.3 接入脱敏后再 base64 的 chunk 输出；实现 head/数据/终态状态、计数、seq 与本地 cap 防线。
- [x] R1.4 落实正常 Finish、失败 Abort、sink 零重试、截断 error、固定错误消息与终态审计；普通响应/认证/授权流程保持。
- [x] R1.5 补齐验收矩阵的错误/边界/回调顺序集成测试，核对所有已交付帧及汇总，而非只检查最后 JSON。

**R2：恢复结构检查**

- [x] R2.1 原位登记 .gitconfig、Hermes 文档和 scripts/4b-lite；只改精确规则与必要索引，不运行脚本或触碰配置内容。
- [x] R2.2 增加可选项/未知项/16 项预算反例，确认原检查范围保留；更新中文根项理由并生成离线页，结构检查恢复通过。

**R3：回归与交付**

- [x] R3.1 聚焦 redactor、Broker HTTP、Native、CLI、Node 和结构反例，确认原泄露用例转为通过，所有失败处理符合新契约。
- [x] R3.2 两配置完整构建/CTest，逐名保留原 28 项并运行新增项；运行原版显式 -SkipLive 验收、仓库无真实凭证检查，不能以诊断副本替代正式成功。
- [x] R3.3 更新本清单、索引、STATUS 和 `docs/log/HTTP-F1-EXECUTION-RECEIPT.md`；明确修复的是哪些认证表示、终态行为变化、F2 尚未修复与未验证边界。
- [x] R3.4 重生成离线页并检查漂移/链接/结构；核对实际差异、根数量和本机材料原字节保留，交回回执。无部署、提交或 live 操作。

任务编号使用 R 前缀，与 HTTP-F1/F2 问题编号区分。13 项均已按实际证据完成，详见 [本批回执](../../log/HTTP-F1-EXECUTION-RECEIPT.md)；先前基线段与 B1 观察保留为历史，不替代本批运行结果。

完成标准：原 F1 六例与新增终态/边界测试通过；Broker 不再把认证表示直接装进流帧；结构检查恢复且正式验收通过。若还有独立失败，如实区分“修复已验证”与“全仓验收未通过”，不勾选未达成项。发生超出本计划的语义冲突时报告证据与最小建议，继续无依赖任务。

## 9. 验证命令与执行会话启动指令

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

文档或源统计更新后先生成离线页，再运行包含结构检查的最终测试；最终仅改文档时补跑受影响检查即可。回滚只恢复本批保存的对应文件，不以 HEAD 覆盖前几批成果。

```text
Work in D:\Projects\cred-ledger.
You are the implementation session for HTTP-F1.
Read AGENTS.md and the scoped reading route, then:
docs/design/engineering/CRED-HTTP-F1-STREAM-REDACTION-PLAN.md

Execute the R0-R3 checklist. This is an intentional security behavior fix,
not a semantics-preserving extraction. Protect the actual uncommitted
S0-S7, ARCH-D1-A/B1 and other-session inputs; do not reset, clean or stash them.
Implement bounded byte-stream redaction before Broker base64 framing,
with the documented pattern set, overlap semantics, initialization limit,
normal EOF, abort, sink failure, truncation and safe error handling.
Keep the stream protocol shape and document intentional chunk/terminal changes.
Retain Native/Node runtime and authorization behavior. Do not fix HTTP-F2 here.

Restore the seven structural registrations exactly as section 7 specifies:
preserve local config/script bytes, register the optional .gitconfig precisely,
retain the root budget and unknown-item checks, and add required indexes.
Do not execute deployment scripts or print configuration/credential values.

Run focused tests, both full configurations and the original explicit SkipLive
acceptance. A diagnostic continuation is not a substitute for official PASS.
Update the checklist, STATUS, indexes, offline guide and one receipt at
docs/log/HTTP-F1-EXECUTION-RECEIPT.md. Record failures, deviations and coverage limits.
Use English code/identifiers and Chinese explanations/authored comments.
No commits, pushes, deployment, real provider calls, live credential changes,
ACL/task/client-home changes or global Git configuration writes.
Resolve routine implementation details autonomously; report material design
conflicts with evidence while continuing independent work.
Return a concise Chinese handoff, keeping HTTP-F2 and live work explicitly open.
```
