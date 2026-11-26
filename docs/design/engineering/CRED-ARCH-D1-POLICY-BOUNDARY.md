# ARCH-D1：纯策略与应用服务边界

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 文件版号：v1 · 状态：设计已交付，首批 A 代码/合成验证完成，B 保持设计 · 读者：项目维护者 / 执行会话 / 审阅者 · 来源：[结构执行计划](CRED-STRUCTURE-EXECUTION-PLAN.md)、[参考清单](CRED-DESIGN-REFERENCE-CATALOG.md)与下列实际源码；项目进度以 [STATUS](../../log/STATUS.md) 为准。

本设计基于 2026-11-17 的工作区：HEAD `29b65b2`，S0–S7 迁移尚未提交。HEAD 不包含全部设计输入，执行者必须以开工时的实际文件为基线，保留未提交内容。

建议先把已有 grant 判定提取成可以独立编译、独立测试的模块，再设计完整访问用例。首批保留函数名、类型、数据格式、错误和调用顺序；新增一个小型构建目标，不增加根目录项目，也不批量移动已有源码。

阅读路线：先看职责与依赖，再看接口和行为契约；执行者接着读任务清单与验收矩阵。应用服务部分说明后续方向，不自动纳入首批实现。

## 1. 当前依赖与真正需要拆开的地方

| 位置 | 已有职责 | 本轮判断 |
|---|---|---|
| [CredGrants.h](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.h) | 数据类型、文件加载、JSON 编解码和判定声明 | 一个头同时引入 filesystem 与 JSON；“纯判定器：只读 grants.jsonl”的注释混淆了纯函数和只读 I/O |
| [CredGrants.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp) | schema 校验、事件链重放、文件读取、判定和诊断选择 | `evaluate_grants` 已经只依据参数判定；需要分离依赖，无需发明第二个判定器 |
| [CredFolderSupport.cpp](../../../src/pipeline/L2-Common/L2_1-FolderSupport.cpp) | Windows 文件写入、获取当前时间、UTC 字符串解析 | 判定器只需要 UTC 解析；直接链接整个实现会把文件 I/O 一起带进来 |
| [CMakeLists.txt](../../../CMakeLists.txt) | `cred_folder_core` 包含策略、存储、broker、HTTP 和平台实现 | 目录分类尚未形成可单独验证的策略构建边界 |
| [CredCli.cpp](../../../src/pipeline/L0-Pre/L0-Cli.cpp) | `grant-check` 组装请求并输出判定 | 继续调用已有 API，不增加中转服务 |
| `src/adapters/CredNativeRequest.cpp`（已删除） | 身份、binding、placement、grant、服务规则、秘密、审计、HTTP | grant allow 只是其中一步，不代表可以立刻发送请求 |
| [CredBroker.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp) | 解析、run 认证、grant、操作执行、审计和响应 | 和 Native 共享判定函数，但认证来源、检查顺序和失败映射不同 |
| [cred-gateway.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs) | Node 接入及访问流程；通过 CLI `grant-check` 取得 grant 判定 | 已有判定复用，不能笼统说三端各有一个 grant 判定器；流程和其他策略仍存在多处实现 |

当前主要调用关系（箭头表示调用或依赖，非完整安全流程）：

```text
Node gateway -> CLI grant-check -----------+
Native request ---------------------------+-> load_grants / evaluate_grants
Broker request ---------------------------+       |
                                                  +-> CredGrants.cpp
                                                       JSON + 文件读取 + 事件链 + 判定
                                                            |
                                                            +-> CredFolderSupport.cpp
                                                                 UTC 解析 + 时钟 + 文件写入
GUI -> cred_ui -> cred_folder_core
CLI -> cred_legacy -> cred_folder_core
```

`CredFolderRepository` 目前是一次性读取包装，不提供跨文件原子快照。`GrantStore.ok` 表示 grant 文件解析与事件链加载成功，不表示调用者已认证，也不表示其他资源数据一致。

## 2. 首批文件结构与存在理由

首批编号为 **ARCH-D1-A**。保持 `src/core` 的位置，用文件职责和构建依赖划边界；后续出现稳定的多个模块时再讨论子目录，避免刚完成结构迁移又搬一次全仓。

| 文件 / 目标 | 处理方式与职责 |
|---|---|
| `src/core/CredGrantTypes.h` | 新增；承接现有 `GrantConstraints`、`GrantEvent`、`Grant`、`GrantStore`、`GrantRequest`、`GrantPolicy`、`GrantDecision`，字段、顺序、默认值和命名保留；仅标准库类型 |
| `src/core/CredGrantEvaluation.h/.cpp` | 新增；声明与实现原 `evaluate_grants`，拥有请求检查、匹配、策略限制、约束和诊断选择 |
| `src/core/CredGrantVocabulary.h` | 新增内部共用头；统一事件解析和请求校验共用的合法 action/resource 集合，放在内部命名空间；不复制两份枚举规则，也不引入注册系统 |
| `src/core/CredUtc.h/.cpp` | 新增；仅承接原 `parse_utc_rfc3339` 及其必要私有辅助函数；不读取系统时间 |
| `src/core/CredGrants.h/.cpp` | 保留；头包含新类型与判定头以兼容旧 include，继续声明加载和 JSON 编解码；实现保留文件读取、schema 与事件链重放 |
| `src/core/CredFolderSupport.h/.cpp` | 保留；头包含 `CredUtc.h` 兼容旧 include；移除已迁出的解析定义，文件写入和当前时间函数留在原处 |
| `cred_grant_policy` | 新增 STATIC 目标，只编译 `CredGrantEvaluation.cpp` 与 `CredUtc.cpp`；不链接 `cred_folder_core`，不继承其 PCH、vendor include 或 Windows 系统库 |
| `cred_folder_core` | 保留原目标；通过 `PUBLIC` 链接 `cred_grant_policy`，维持现有调用者的链接接口；从原文件移走的函数只有一个生产定义 |
| `tests/core/cred_grant_policy_tests.cpp` | 新增；只链接 `cred_grant_policy`，使用内存数据和显式时间；注册 `cred_grant_policy_tests` |
| `tests/core/cred_grants_tests.cpp` | 保留既有文件与测试名；继续覆盖 JSON、文件、事件链和判定的组合契约，并补充必要特征用例 |

不预建 `AccessService`、`IGrantRepository`、`Clock` 接口或空目录。当前纯函数直接接收数据和时间即可；接口的价值由真实调用和替换需求证明。

预计构建依赖：

```text
cred_ui / cred_legacy / 既有集成测试
                    |
                    v
             cred_folder_core    文件/JSON/事件链/适配器仍在这里
                    |
                    v
             cred_grant_policy <- cred_grant_policy_tests
             类型 + 判定 + UTC 解析
```

`CredUtc.cpp` 首批保留现有 MSVC CRT `_mkgmtime64` 行为。这里的“纯”指无 I/O、无内部取时和状态副作用，不宣称已经跨平台；替换日期算法会扩大兼容风险，留到有需求时另做。

## 3. 接口与所有权契约

首批公共函数签名保持不变：

```cpp
GrantDecision evaluate_grants(const GrantStore& store,
                              const GrantRequest& request,
                              const GrantPolicy& policy);
bool parse_utc_rfc3339(const std::string& text, int64_t& epoch);
```

`CredGrants.h` 继续提供 `load_grants`、`parse_grant_event` 和 `grant_event_json`。现有 Native、Broker、CLI、writer、UI 无需改用新 include；新增纯策略测试使用窄头。旧类型整体迁出，避免因“净化类型”再次转换、丢字段或改变默认值。

- 输入按 const 引用借用，调用期间不得被其他线程修改；函数不保存引用，不维护缓存，不读文件、不获取当前时间、不写日志、不执行命令。
- 输出按值返回 `GrantDecision`；保持 `allow/code/exit_code/grant_id/event_id/message` 六项。首批保留 `exit_code` 这个历史耦合，暂不改成新 Result 或错误枚举。
- `request.now` 和 `last_online_check` 仍为原字符串格式。解析规则继续严格要求 `YYYY-MM-DDTHH:MM:SSZ`，不顺手接受时区偏移、毫秒或闰秒。
- 生产输入仍来自原加载器；测试可以构造明确有效的内存 store。判定器不重复做完整 schema/事件链检查，也不把 `ok=true` 当成外部请求的可信证明。
- 类型保留 reason/note 等旧字段，但不增加 secret、原始 JSON 或凭证快照。现有诊断不回显任意请求值的性质要保留；加载错误仍沿既有路径传递，不以此声称所有自由文本已经统一脱敏。
- `GrantDecision.allow` 仅说明 grant 条件满足；它不是已认证身份、已完成审计或可以跨请求重用的执行许可。

共用辅助函数按实际消费者分配：`HasAction` 仅在判定模块使用；`kActions`、`kResourceTypes` 是编解码与请求校验共用的词表；其余 JSON 字段集合、`SameImmutable`、`BuildGrants` 留在加载模块。执行时再次核对引用，避免遗漏或引入反向依赖。

## 4. 必须保持的行为

| 契约 | 必须验证的细节 |
|---|---|
| 错误优先级 | `store.ok=false` 在请求校验前返回；chain_conflict 为 14，其他加载失败为 10；无效请求为 usage/2 |
| 单 grant 完整授权 | 任一完整匹配的可用 grant 可以放行；不能拼接多个 grant 的字段、动作或范围获得权限 |
| 身份与静态匹配 | authority、subject、node、resource 和有值的 run_id 按原规则匹配；诊断候选扩大范围不能扩大授权范围 |
| 时间与撤销 | `now == not_before` 可生效；`now == expires_at` 已过期；已加载 revoke 即拒绝，不新增按 revoked_at 未来生效的解释；epoch 不匹配仍拒绝 |
| 离线租约 | 缺租约、时钟回拨、`now-last_online == ttl` 的边界和错误码保持 |
| 策略与范围 | AI read_secret 默认拒绝、modify_grant 的人工可信入口要求、资源动作矩阵、metadata/operation/model/environment/revision/digest 限制保留 |
| 诊断选择 | 当前匹配候选优先，再按签发时间；相同时间的 `>=` 后者覆盖行为保留。不要启用现有 Denial.priority 字段来重新排序 |
| 遍历顺序 | 加载器按 grant ID 排序，首个可用 grant 的 ID/event ID 可观察；判定器按传入 vector 顺序遍历，不额外排序或声称任意重排结果恒等 |
| 当前动作缺失 | 保留 `no_active_grant_for_action` 与 exit 13，以及当前 operation 错配优于历史撤销诊断的已有行为 |
| 协议兼容 | Native 仍把 grant 拒绝映射为自己的 403/grant_denied；Broker 与 CLI 保留自身字段、消息和退出码，暂不统一映射 |

加载器的 schema、proof 处理、物理尾事件、重复事件和不可变字段校验不重写。写入的 revision、CAS、锁、备份、审计顺序和 JSONL 字节格式不在此批修改。

## 5. 应用服务的目标职责与后续入口

这是 **ARCH-D1-B 的设计边界**，具体接口实现要结合 ARCH-D2 的入口差异矩阵及 ARCH-D3 的一致性/审计语义继续细化。首批 A 完成不能把整项 ARCH-D1 标成代码完成。

后续细化（2026-11-17）：[ARCH-D2 差异矩阵](CRED-ARCH-D2-HTTP-FLOW-MATRIX.md)、[B1 配置路由访问检查](CRED-ARCH-D1-B1-CONFIGURED-ACCESS-PLAN.md)及 F1/F2 已交回；下一执行批为 [B2／D2 完整配置 HTTP 用例](CRED-ARCH-D1-B2-HTTP-APPLICATION-PLAN.md)，包含 D3 必要兼容契约，保留审计/读取顺序。本文 A 批清单保留为历史执行依据，不重跑、不改成后续批清单。

| 责任 | 应由谁承担 | 输入与输出约束 |
|---|---|---|
| 接入解析与身份来源 | Native/Broker/CLI 接入层 | 区分来自配置的 route 身份、验证过的 run 身份、诊断请求；外部 JSON 不能选择可信模式或设置管理入口可信标志 |
| 访问用例编排 | 后续 `AccessService` | 接收已归一化的访问意图与受信上下文；组织身份/binding/placement/grant/service 决策，保留入口差异的明确含义 |
| 纯策略 | grant 判定及未来有证据可抽取的规则 | 消费窄数据与显式时间，返回决定和诊断；不获取秘密、不写审计 |
| 读取与一致性 | 后续窄读取端口及 JSONL 实现 | 提供用例真正需要的投影与版本；不能把当前多次读文件命名为原子快照 |
| 秘密使用 | 后续受限秘密访问端口 | 限定在执行请求的作用域，减少 raw JSON/secret 扩散；现有 FolderLoad 可能已携带秘密，改函数名不能消除这一事实 |
| 审计与外部执行 | 审计端口、现有 HttpTransport 等 | 编排者明确失败是否阻止外发；复用已有 transport 替身，不另造一套同义接口 |
| 装配与展示 | host、UI | host 负责实现选择和生命周期，UI 负责说明/交互；不通过消息广播决定授权结果 |

后续 API 应表达 `AccessRequest + TrustedAccessContext -> AccessOutcome`。这三个名字仅表达职责，暂不生成代码壳。可信上下文应携带由入口确定的身份来源、显式时间和关联 ID；普通请求携带 operation、credential、model 和有界载荷。输出不能带回秘密或整份 FolderLoad。

先选 `http.request` 梳理共享流程，再决定哪些步骤可合并。Native 的 placeholder 与 Broker 的 run 认证不等价；Native 在外发前要求 start audit 可写，而 Broker 的部分审计忽略写入失败。统一这些语义属于显式行为变更，不能包装成普通函数提取。并发撤销生效点、跨文件版本一致性和 terminal 审计失败交给 ARCH-D3。

## 6. 首批执行清单

以下由执行会话按实际证据更新；设计交付与代码/合成验证分别记录，未勾选项仍待完成。进度结论写回唯一状态板，具体命令和偏差记录在执行时创建的 `docs/log/ARCH-D1-EXECUTION-RECEIPT.md`，并登记到该层索引。

**A0：基线与特征证据**

- [x] A0.1 读 AGENTS、中文入口、本设计和相关源码；记录真实 HEAD、局部未提交变化以及涉及文件的摘要；保存本批修改前内容到 build 下的独立目录，禁止 reset/clean/stash 覆盖其他工作。
- [x] A0.2 确认 Debug/Release 的既有 25 项测试注册情况与当前运行结果；历史 25/25 仅作参考。若存在无关环境失败，记录并继续独立工作，不能假报全量通过。
- [x] A0.3 在旧实现上先补足下表中缺失的关键特征断言并运行，尤其多候选排序、错误优先级和六字段结果；预期来自现有行为与契约，不使用被重构实现动态生成期望。

**A1：数据与确定性依赖**

- [x] A1.1 提取类型与共享词表；保留旧 include 的可用性、类型布局与默认值，新增头显式 include 所需标准头，不靠 PCH 补齐。
- [x] A1.2 原样提取 UTC 解析与私有辅助函数；保留旧 include 和唯一符号定义，不迁移当前时钟和文件写入函数。
- [x] A1.3 提取 evaluate_grants 及相关纯辅助函数；加载/JSON/重放仍留在 CredGrants.cpp，保持函数分支、诊断顺序和返回内容。

**A2：构建边界与测试**

- [x] A2.1 新增 cred_grant_policy 并接入原 cred_folder_core；保留原库、可执行目标、CTest 名称。配置 UTF-8/C++17 和必要编译选项，不复用 core PCH。
- [x] A2.2 新增只链接策略目标的内存测试及 CTest 项；构造和验证数据均不调用加载器、不写文件、不读取当前时间。
- [x] A2.3 审查策略编译单元的直接/间接 include 和链接输入，确认无 JSON、filesystem I/O、Windows/WinHTTP、其余 core 实现及 adapters/ui、日志或系统取时依赖；本模块自身的 core 头和 MSVC CRT 日期转换为允许依赖。独立测试可链接仅是部分证据，不能代替该审查。
- [x] A2.4 运行策略、既有 grants、grant write、broker、HTTP、auth、bindings 与 foundation 相关回归；修复因提取导致的错误，记录实际结果。

**A3：整体交付**

- [x] A3.1 构建 Debug/Release 并跑两套完整 CTest，原 25 项加新策略测试预计 26 项；核对 Node 与结构测试确实注册，不能只按总数判断。
- [x] A3.2 运行显式 -SkipLive 合成验收；保留实际 PASS/SKIP/FAIL、退出码和子用例跳过原因，不为维持历史数字修改验收。
- [x] A3.3 更新 src/core 与 tests/core 导航、源码地图的实际依赖、新执行回执和 STATUS；生成离线页，执行结构、链接与漂移检查。
- [x] A3.4 复核源码差异、根项目数、唯一函数定义及生产调用点；报告完成项、未验证项和任何行为差异。无差异如实记录，不凑设计问题；不提交、部署或修改 live 状态。

本批允许修改的产品范围是上述六个新增源码文件、CredGrants、CredFolderSupport、CMake 与相关测试；文档和生成页同步更新。若发现必须改 Native/Broker/Node 的控制流才能完成，则先说明具体依赖冲突，把该变化留给对应设计任务；继续完成不依赖它的工作。

出现回退需要时，仅恢复本批保存的文件版本和构建接线，保护 S0–S7 与其他未提交修改。不要把仓库 HEAD 当成本批开始状态。

## 7. 验收矩阵与命令

| 验证层 | 输入与关键断言 |
|---|---|
| 纯策略内存测试 | 固定 store/request/policy；正常允许、空 store、加载错误与 usage 优先级、身份错配、撤销/过期/未生效/epoch、离线边界、动作/范围/模型、人工管理与 AI secret 策略、不拼接 grant；关键候选断言全部六个输出字段 |
| 候选和顺序特征 | 多个允许项选择第一项；当前拒绝优于历史拒绝；同一 issued 时间按原遍历平局规则；wrong action 与 operation 错配诊断；加载后 ID 排序结果与手工 vector 顺序分别验证 |
| UTC 特征 | 1970 起点、闰日与非法日期、秒边界、偏移/小数/闰秒拒绝、实际 CRT 上限附近及失败后的输出值行为；以旧实现为准，不借测试扩大日期范围 |
| 加载/写入集成 | 既有 grants/grant_write 用例继续验证 schema、事件链、重放排序、tail_event_id、写入兼容和诊断不泄露哨兵值 |
| 入口兼容 | CLI grant-check 的 JSON 六字段与退出码、Native/Broker 拒绝映射、Node 调用链保持；检查已有集成覆盖，缺失处用临时虚构数据补必要断言 |
| 构建与仓库 | 策略测试独立链接；两配置完整回归、合成验收、结构/链接/生成页无漂移；不以测试通过推导 live 或并发一致性结论 |

```powershell
cmake --preset vs2022-x64
cmake --build --preset debug --parallel
ctest --preset debug --output-on-failure
cmake --build --preset release --parallel
ctest --preset release --output-on-failure
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/acceptance.ps1 -BuildDir build/vs -SkipLive
node scripts/dev/generate-guide.mjs
node scripts/checks/structure-check.mjs
node scripts/dev/generate-guide.mjs --check
```

在更新 STATUS/导航后，应先生成离线页，再运行包含结构检查的最终 CTest；上列构建命令也可用于更新文档前的中间验证。最终通过必须对应交付文件，不反复重跑无变化的耗时测试。

## 8. 相对原提案的调整与设计依据

沿用 DevelopmentExample 的 A-19（核心判据复用）、A-23（单元可审）、H-02（在真实替换点设接口）、H-05（用构建边界分离职责）；具体裁剪仍遵守已接受的 N-01～N-10。首批一个窄库即可证明边界，不照搬参考项目层数。

只需关注以下调整，无需重新选择整份已接受方案：

- 原提案倾向先提取领域库和首个 HTTP 应用流程；本次把它拆成 A、B 两步。授权判定边界已经明确，HTTP 编排仍有认证/审计差异，分开更容易确认行为保持。
- 暂留 GrantStore 加载状态、GrantDecision.exit_code 和原类型字段。立即追求完全无传输痕迹的领域模型，会增加兼容转换和审阅成本，暂未带来实际收益。
- 暂留 MSVC CRT 时间转换，明确平台限制；不把纯策略提取扩展成跨平台日期库改造。

文档体验沿用 EXP-01/EXP-02：默认承接已接受原则，只突出新差异；设计、待办、运行证据分清。首批交接不要求重读整套参考库，也不把旧 PASS 或目标架构写成已实现事实。

## 9. 给执行会话的英文启动指令

```text
Work in D:\Projects\cred-ledger.
Implement ARCH-D1-A only, using
docs/design/engineering/CRED-ARCH-D1-POLICY-BOUNDARY.md.
Read AGENTS.md and the scoped reading route first.

The structure migration and design documents are uncommitted inputs.
Capture the actual working-tree baseline; preserve all unrelated work.
Retain existing targets and APIs, and add the narrow cred_grant_policy target
and its standalone tests as specified. Preserve authorization, diagnostics,
ordering, time parsing, storage, audit, protocol and exit-code behavior.
Do not implement ARCH-D1-B, merge ingress flows, or change Node runtime logic.

Execute A0-A3, updating checkboxes only against actual evidence.
Keep one receipt at docs/log/ARCH-D1-EXECUTION-RECEIPT.md and update its index.
Use docs/log/STATUS.md as the only current project status source.
Record DESIGN separately from implementation and synthetic verification.
Use English code/identifiers and Chinese explanations/authored comments.
Regenerate the offline guide after source-document changes.

Use synthetic fixtures and explicit -SkipLive acceptance. Do not commit,
push, deploy, call real providers, or alter live credentials, ACLs, tasks,
installed helpers or client homes. Do not reset or clean user changes.
Resolve routine implementation details autonomously. If preserving behavior
requires a material design change, report the smallest conflict with evidence
and a recommendation while continuing independent work.
Return a concise Chinese handoff with results, deviations and unverified areas.
```

> OPT-04 删除批说明：文中标为“已删除”的源码路径是历史设计/实施事实；当前替代路径和删除影响见 [回执 §12](../../log/OPT-04-EXECUTION-RECEIPT.md#12-授权删除与单后端收缩)。
