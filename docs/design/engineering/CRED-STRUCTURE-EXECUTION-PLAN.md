# CredLedger 结构优化执行计划与待办

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

## 2026-11-25 本轮优化与共同审阅顺序

> 人工分工更新（2026-11-25）：测试、工具与构建交给AI检查和自动验证，不列为必要人工阅读项；人工总览、工时估算及后续清单按该范围调整。测试链接只作为可选依据，不要求人工逐项审查；旧文更广的人工安排以此为准。


> 正式审阅前置顺序（2026-11-25，用户补充）：先提供整体范围、重点、内部主逻辑、文件数／行数／文字量及工时估算；先理解与讨论，问题解决或明确安排并由用户确认后，才从文档背景到L0代码入口正式审阅。现有逐文件讲解为预读，不能当作正式开始。具体总览只维护在[学习页第0节](../../guide/learning.md#0-正式审阅前先看全貌再理解与讨论)，并同步HTML。


> 共同审阅路线更新（2026-11-25）：按用户确认，从L0-Gui启动入口→L5宿主→一次实际操作及其L3／L2／L1依赖展开，再读CLI入口和剩余清单；不再先通读L1。顺序本身作为教学经验持续更新，具体路线与讲义见[学习页](../../guide/learning.md)，同步生成HTML。


> 本轮顺序补充（2026-11-25，用户确认）：先全面改善自有代码中的新维护者注释，再继续共同逐文件审阅。注释须准确说明职责、输入输出、关键逻辑、失败／副作用和边界；本轮不以改功能实现代替注释。此前第一份文件的讲解不是人工确认；注释改变后的文件摘要重新生成。V2桌面隔离仍为正式发布前的非阻塞待办。


当前用户要求在既有成果上继续优化，并明确要求多个子代理并行处理。本节补充本轮任务顺序；下方第一批 S0–S7、旧架构队列及旧会话安排是历史输入，不据此重做已完成迁移或恢复已删除实现。

1. 从 Gitea 同步当前开发基线，保留本地未提交工作。
2. 研究 `DevelopmentExample` 中适用的架构思想、设计原则与工程方法，结合当前实现改进代码、文档与 HTML 教程；范围不局限于目录或排版。按[参考清单的当前吸收表](CRED-DESIGN-REFERENCE-CATALOG.md#已有落点与本轮吸收重点)核对已有能力与实际缺口，选择有具体用途的改动，避免重复建设。
3. 先完成本轮优化及相应验证，再与用户逐文件阅读、解释、审阅和修正。优化阶段准备审阅地图：文件职责、入口／出口、不变量、依赖及相关测试。正式共同审阅的结果不能由子代理审计或自动检查替代。
4. 共同审阅并修正完成后，以确认的代码快照建立新仓库，从独立提交历史起步。人工发布审查围绕最终代码与交付内容展开，无须逐条审查旧开发提交历史。保留当前开发仓和历史证据；本轮不提前建仓或改写现有历史。
5. 再准备并发布 GitHub 项目，用于博客及简历展示。公开内容需能独立理解和构建，许可、依赖和验证边界可查；独立历史不意味着免于最终代码审查。

因此，旧文 N-10“尚无独立仓需求、暂缓”的前提被本轮用户决定替代，时间点仍是共同审阅之后。N-09 代码模板快照和参考仓专属暂存目录没有因此成为必做项。

子代理按互不重叠的文件职责推进；共享索引、STATUS、执行回执和派生指南由明确的负责人整合。无需为已授权的常规优化重复增加确认步骤。产品改动遵循当前 [AGENTS](../../../AGENTS.md)、[源码地图](../../../src/INDEX_1.md)与[现行契约参考](../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)；验证强度按实际影响选择，实际命令和未验证事项只写入既有状态与回执。

> 路径：`docs/design/engineering/CRED-STRUCTURE-EXECUTION-PLAN.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：S0–S7 已实施；实际验收边界见执行回执 · 来源：迁移前 `docs/CRED-STRUCTURE-EXECUTION-PLAN.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> 路径：`docs/CRED-STRUCTURE-EXECUTION-PLAN.md` · 文件版号：v1 · 读者：人 / 执行 AI · 作用：第一批结构优化的范围、顺序、验收与交接 · 状态：计划为原始授权输入；S0–S7 本批已实施，历史措辞保留追溯。

日期：2026-11-17。设计核对基线：`29b65b2`。用户接受 N-01～N-10 的建议，要求本会话继续设计，另开 GPT-6.1-solo 会话执行。本文是该执行任务的中文依据；英文启动指令见末节。开始时重新核对实际 HEAD 和工作区，不假定基线永远不变。

**分工与本批目标**

本会话负责设计目标、边界与重大取舍；执行会话负责读码核实、路径迁移、必要的兼容修复、验证和结果记录。执行者可以自主解决范围内的路径、索引、构建和测试问题，不需要每一步回到本会话确认。只有发现必须改变既定结构方向、业务语义或外部部署时，提供最小问题说明与建议，继续推进不依赖该问题的任务。

**第一批交付：让人和 AI 能快速理解项目，并保持现有程序行为。** 包括根目录与下一层、双语入口、分域文档、源码/工具/测试归类、轻量模板、结构检查和离线教学/审阅页。对已采纳思想采用本项目适配方案；不要求在这一批实现所有运行时架构优化。

**执行前只需读这四份材料**

1. 本文：具体做什么、做到哪里。
2. [目录结构方案](CRED-REPOSITORY-STRUCTURE-PROPOSAL.md)：目标树与职责。
3. [参考清单](CRED-DESIGN-REFERENCE-CATALOG.md)的 N-01～N-10 与 EXP-01：已接受的例外和按例外审阅。
4. [当前状态板](../../log/history/CRED-STATUS-BOARD-2026-11-16.md)：既有验证边界，随后按任务读取开发手册/代码。

完整 DevelopmentExample 与首版英文技术提案仅按需查阅。不得把参考仓的脚手架、审批流程或历史阈值自动变成本项目要求。

**本批使用的确定方案**

| 事项 | 本批安排 |
|---|---|
| 根目录 | 按目录方案的 14 项目标组织，实际直接子项少于 16；包含点号项和本机生成项。多出的本机文件先记录原因，不为达标删除用户材料 |
| 中文入口 | `docs/README.zh-CN.md`；根 `README.md` 为英文展示，`AGENTS.md` 为英文执行契约 |
| 源码与依赖 | `src/{host,ui,core,adapters,legacy,resources,vendor}`；依赖本批留 `src/vendor/` |
| 工具 | `scripts/{build,checks,setup,migrate,dev}`；运行网关实现放 `src/adapters/gateway/` |
| 文档 | 先按 manuals/design/log/images 分域；再增加有实际内容的 `docs/templates/`、`docs/guide/`，不增加根项 |
| 索引 | 本层清单逐层维护，按深度命名；任务路线允许直达；生成目录、第三方内部不强加自有索引 |
| 记录 | 本文复选框只跟踪这批任务；迁移映射放执行回执；全项目状态仍由唯一状态板负责，不复制成多份状态台账 |
| 模板与表达 | 中文模板“空壳＋虚构实例”；离线页由 Markdown 源生成，校验来源；先做小而完整的阅读路径 |
| 流程 | N-01～N-08 按调整后的方式采用；N-09 代码模板快照、N-10 独立发布仓/专属暂存布局暂缓 |
| 历史 | 保留原决定、证据、回执；当前正文可修订。历史原话和命令不全仓替换；历史页面有旧路径说明及迁移映射 |

**明确留给后续设计的事项**

共享 `AccessService`、纯策略库拆分、审计失败策略统一、跨文件一致性协议、授权缓存、原生并发/取消、Node 功能替代与独立服务进程不在第一批实施范围。目录归类可以标识这些未来边界，但不借搬家改变 grant、credential、revision、CAS、审计、HTTP 状态、CLI 退出码或认证语义。

不部署，不发真实 provider 请求，不修改 live 凭证、ACL、计划任务、真实客户端 home 或仓外 Git helper 配置。现有安装路径受迁移影响时列出人工迁移步骤；需要仓内兼容包装时可以保留无业务逻辑的薄壳并注明用途，不在根重新引入长期入口。

**工作区交接注意**

写计划时工作区已有本会话生成但未提交的设计文件：`CRED-ARCHITECTURE-OPTIMIZATION-PROPOSAL.md`、`CRED-REPOSITORY-STRUCTURE-PROPOSAL.md`、`CRED-DESIGN-REFERENCE-CATALOG.md`，以及改动的 `docs/README.md`；本计划也在工作区中。它们是输入，不是应清理的无关文件。若使用独立 checkout/worktree，需先明确转交这些文件，不能只 checkout `29b65b2`。

读取 Git 遇到已知 ownership 检查时，可以使用仅本次命令生效的 `git -c safe.directory=<已核对的本仓绝对路径> ...`；不扩大全局信任范围。版本控制写入遵循执行会话环境权限；不为了开工重置或清理已有改动。

**阶段与待办**

按 S0 → S1 → S2 → S3 → S4 → S5 → S6 → S7 执行。阶段完成并不需要逐阶段再问用户，满足出口后继续下一阶段。推荐按阶段保持可审阅的变更批次；只有获得相应权限时才提交，本文不要求 push、merge 或发布。

| 阶段 | 产物 | 完成判据 |
|---|---|---|
| S0 基线与映射 | 实际状态、文件归属表、验证基线 | 每类材料有去向；既有失败和环境缺失可识别 |
| S1 根与构建 | 14 项目标的根布局、统一预设入口 | 配置/构建正常，包装不依赖调用者工作目录 |
| S2 文档与语言 | 中文说明、英文契约/展示、分域索引 | 首次了解/开发/验收/进度路线贯通 |
| S3 源码归类 | 源码、资源与 vendor 新位置 | 原目标能构建，业务逻辑无混入变更 |
| S4 工具与测试 | 按职责归类、路径兼容和部署迁移说明 | 相关测试与 synthetic acceptance 不因搬迁失效 |
| S5 模板与检查 | 文档模板、结构检查及反例 | 正常结构通过；故意破坏得到对应错误 |
| S6 教学与审阅 | 可离线打开的生成页与漂移校验 | 中文全貌、模块/数据流、经验和例外入口可用 |
| S7 整体验收 | 最终回执、当前状态更新、后续设计输入 | 两配置验证、路径/链接/内容盘点有真实结果 |

**S0 — 基线与迁移映射**

- [x] S0.1 记录实际 HEAD、分支、modified/untracked 文件、根直接子项与工具版本；保留现有改动。
- [x] S0.2 核对 CMake 实际目标和第三方使用情况；登记每个待迁移自有文件的 `旧路径 → 新路径 → 调用者/引用 → 验证`。第三方和生成物可按目录登记，不逐个展开。
- [x] S0.3 查找 CMake/PCH/RC、`.vscode`、相对 include/import、`$PSScriptRoot`、`%~dp0`、helper、hook、文档图片与执行脚本路径依赖。
- [x] S0.4 用现有 preset 建立 Debug/Release 基线；记录测试名称、缺失工具、失败/跳过，不能把历史 23/23 当作本轮结果。
- [x] S0.5 创建一份中文执行回执 `docs/log/STRUCTURE-EXECUTION-RECEIPT.md`，保存映射、命令/退出码和偏差；后续持续更新同一份，不每步新建总结文件。

混合职责文件按当前主要入口放置，并在地图注明未拆分；例如 `CredCli.cpp` 可暂入 `src/host/`，`CredBroker.cpp` 暂入 adapter，`CredFolderModel.cpp` 暂入 core。本批不为达到“纯层”强行拆函数。新增缺失目录只在放入实际材料时创建。

**S1 — 根目录与构建入口**

- [x] S1.1 将 `cmake/CredFoundation.cmake` 移至 `scripts/build/cmake/`，调整根 CMake 的 include。
- [x] S1.2 将根 `build.bat` 移至 `scripts/build/`，修复仓根定位，调用已有 presets；保留 Debug/Release/run 参数含义。需统一到 `build/vs` 的路径变化在回执注明。
- [x] S1.3 核对 `.vscode/tasks.json`、`launch.json` 等，统一构建/调试的实际配置与 exe 路径，不覆盖无关用户设置。
- [x] S1.4 建立英文 `AGENTS.md`：当前范围、构建/测试命令、最小阅读路线、源与生成物边界、交付要求；不复制整套设计正文。
- [x] S1.5 配置并构建一个配置，验证路径无误；根计数随批次记录，完整目标在源码迁移后达成。

**S2 — 双语入口与文档分域**

- [x] S2.1 从现有项目总览、README、当前手册提取稳定项目说明，建立中文 `docs/README.zh-CN.md`；根 README 改为简洁英文展示并链接中文源。
- [x] S2.2 将现有文档按 manuals/design/log 迁移，保留图片位置；按需要再分主题，避免把原有几十份平铺文件原样堆入单一新目录。
- [x] S2.3 将旧 `docs/README.md` 的导航职责迁入 `docs/INDEX_1.md`；保留短跳转兼容入口可以接受，但不维护第二份完整清单。
- [x] S2.4 建立各实际域的 `INDEX_<depth>.md`，说明职责、内容与下一跳；迁移后更新索引层号，任务直达链接可以保留。
- [x] S2.5 当前状态入口收口到 `docs/log/STATUS.md`；原日期状态板保留为历史快照或明确的来源，不同时维护两份当前状态。
- [x] S2.6 设计记录标状态、读者、作用、来源和单文件版号；历史正文只加必要定位说明，不重写历史事实。第三方 README、历史英文分析不批量翻译。
- [x] S2.7 将本计划、结构方案、参考清单、首版技术分析归入 `docs/design/engineering/`；修复内部与跨仓参考路径。计划文件名保持不变，未来入口为 `docs/design/engineering/CRED-STRUCTURE-EXECUTION-PLAN.md`。
- [x] S2.8 更新结构方案以反映 `docs/templates/` 和 `docs/guide/` 的实有内容；把已接受的原则、调整项和实施状态区分清楚。

迁移文档时更新正常导航引用，历史原话中的路径保留原样并由迁移表解释。不要为通过链接检查而制造同名空文件。跨仓 DevelopmentExample 链接属于可选参考：独立 clone 缺邻居仓时报告该类引用，不把它当成本项目运行依赖，也不联网抓取全文。

**S3 — 产品源码、资源与依赖归类**

- [x] S3.1 按映射移入 `src/host`、`ui`、`core`、`adapters`、`legacy`、`resources`、`vendor`；保留文件名及第三方目录原内容，未使用依赖只标记、不顺手删除。
- [x] S3.2 修复 CMake source/include/PCH、RC 资源及局部 include 路径；保留 `cred_ui`、`cred_folder_core`、`cred_legacy` 和现有可执行目标，暂不拆新领域库。
- [x] S3.3 建立 `src/INDEX_1.md` 和必要模块索引，记录入口、主要依赖、关键不变量、关联测试以及混合职责待办。
- [x] S3.4 检查 diff 将纯移动与路径修复分开审阅，确认没有改变授权、审计、锁/CAS 或网络处理逻辑；构建并跑相关回归。

**S4 — 运行脚本、工具与测试归类**

- [x] S4.1 将 Node 网关与其 model policy/redactor 放到 `src/adapters/gateway/`；旧产品 Python 实现归 `src/legacy/`。先确认 import/安装引用再移动，不能因扩展名误分。
- [x] S4.2 配置/启动包装归 setup，验收/检查归 checks，数据迁移归 migrate，图标/demo/hook 辅助归 dev；业务执行脚本按调用链归类。
- [x] S4.3 修复网关启动包装、Node 相对 import、PowerShell/BAT 仓根计算；支持从非仓根工作目录调用原本可这样调用的工具。
- [x] S4.4 测试按 core/integration/ui/fixtures/legacy 分组，更新 CMake、夹具和资源路径，保留测试名和期望；测试辅助仍可共享。
- [x] S4.5 核对 hook 安装路径、vendor 排除、helper exe 路径及计划任务引用。保留必要仓内薄兼容壳，如原 `scripts/git-hooks/pre-commit` 转发到新实现，避免已有配置直接失效；不改机器上的安装状态。
- [x] S4.6 生成一张仓外调用迁移表：旧入口、兼容方式/新入口、需要操作者执行的动作。未验证 live 的兼容性明确标注。
- [x] S4.7 更新 scripts/tests/examples 索引，保留 `examples/creds-demo/`；只在临时副本练习写入，执行显式 `-SkipLive` 的合成验收。

**S5 — 轻量模板、结构检查与反例**

- [x] S5.1 在 `docs/templates/` 放决策记录、模块契约、验收回执的中文空壳与短实例；实例使用虚构数据，可按需要成对文件或内联短样例。
- [x] S5.2 将 EXP-01 按例外审阅经验保留可引用；本批只形成一份权威正文，经验索引链接它即可。
- [x] S5.3 增加结构/文档检查入口于 `scripts/checks/`：根预算、已登记目录与索引、层号、有效本地链接、来源/状态标识、生成物是否过期。采用用户已定规则，不偷偷加入全文行数/思想产出配额。
- [x] S5.4 检查器定义源码树/本机生成物/可选外部参考/历史字面路径各自口径；额外本机根项报告事实，不自动删除；检查模式不改文件。
- [x] S5.5 在临时虚构目录添加有意义的反例：超出根预算、登记缺失、链接损坏、层号错误、生成页过期；断言非零退出码和对应原因，避免因另一个错误而假通过。
- [x] S5.6 将检查接入 CTest 或已有验收入口并标明依赖。检查失败时修正真实原因，不通过缩小扫描范围来隐藏问题。

**S6 — 离线教学与审阅入口**

- [x] S6.1 在 `docs/guide/` 做轻量离线 HTML 入口，内容来自中文说明、源码地图、已确认设计与状态；本批可用一页多区块：全貌、模块/数据流、经验、当前例外。
- [x] S6.2 生成工具位于 `scripts/dev/`，模板外置；生成器只负责编排/渲染，源文档继续是唯一权威，不新建第二份待办或决策正文。
- [x] S6.3 记录页面依赖的源文件、生成器和模板摘要；`--check` 只检查漂移。必要的源码统计从实际文件生成；历史 PASS 不转成当前 PASS。
- [x] S6.4 离线打开后能沿链接理解项目和定位待处理事项；只呈现真实未决例外，无例外时如实显示。处理代码块、中文、相对链接与 HTML 转义，不要求通用 Markdown 引擎。
- [x] S6.5 无需联网资源即可阅读；支持普通浏览器打开及一个简单 Windows 入口。新增测试仅覆盖生成正确性、离线依赖/路径和漂移等必要行为，不为静态样式写镜像测试。

**S7 — 整体回归与交付**

- [x] S7.1 重新配置 Debug/Release，执行两种构建与完整已配置 CTest；检查 Node 用例是否实际注册并运行，缺失时明确不完整。
- [x] S7.2 跑结构/链接/生成物检查、合成 acceptance 与仓库无 live 凭据检查；命令失败与跳过必须记录，不合并成“全绿”。
- [x] S7.3 对照迁移表，检查文件未丢失/重复实现、当前引用已修复、历史引用有解释、旧根目录不存在有效剩余源码。缓存/用户文件单列，不批量清理。
- [x] S7.4 确认实际根项少于 16；中文说明能给出根项存在理由，使用/开发/验证/进度路线能走通；实际桌面或离线浏览未检查则标明。
- [x] S7.5 更新执行回执和唯一状态板：完成项、实际命令/退出码、构建配置、代码基线、未验证范围、兼容路径与剩余设计问题。
- [x] S7.6 向设计会话交回摘要：本批结果、相对方案的必要偏差、最多几项需要设计判断的问题及建议；无重大偏差就写无，不凑例外。

**验证命令与执行口径**

以下是现有 presets 的命令。迁移后仍保留这些接口：

```powershell
cmake --preset vs2022-x64
cmake --build --preset debug --parallel
ctest --preset debug --output-on-failure
cmake --build --preset release --parallel
ctest --preset release --output-on-failure
```

合成验收在迁移前为 `scripts/acceptance.ps1`，迁移后计划为 `scripts/checks/acceptance.ps1`；参数先核对脚本接口，保留 `-BuildDir build/vs -SkipLive`。不要把默认带本机路径的 维护者 预检当作本次合成回归。涉及 live 的脚本只检查源码和文档路径，不启动真实外部操作。

检查新增文件使用 UTF-8；C++ 代码和符号英文、解释性注释中文。BAT 编码按实际 cmd 行为验证，需要 ASCII 薄壳时将中文解释放旁边文档，不为形式一致破坏执行。不要批量翻译第三方或历史原文。

若基线已有失败或环境缺失：记录具体命令、错误与影响；继续独立可完成任务。因迁移引入的失败由执行者修复。只有无法验证的部分标为未完成，不把整批无条件判完成，也不为了不相关基线故障重写业务。

**设计后续队列：本会话负责继续细化**

2026-11-18 当前执行切片：[OPT-01 模块与双消费者入口](CRED-OPT-01-FOUNDATION-AND-CONSUMERS-PLAN.md)。B2 与 AIDM-S1 已交回后，先整理已确认同义规则、配置来源和人类/AI 文档；用户与设计会话并行讨论主窗口/托盘，不重跑已完成批次，也不替代下列未完成架构专题。

2026-11-17 协作补充：优先交付独立 [AIDM-S1 投影批](CRED-AIDM-S1-PROJECTION-PLAN.md)，回应生产投影、模板和跨仓证据需求；不依赖 ARCH-D1-B2 全部完成，不替代下列架构队列。不同批次保留各自清单与回执，项目进度统一写 STATUS。

2026-11-17 编号澄清：本节原 D1–D5 统一使用 ARCH-D1～ARCH-D5，避免与 STATUS 中既有 D1/D2 功能条目混淆。历史回执里的原编号保留；ARCH-D1 的具体接口、拆分边界与首批待办见[纯策略与应用服务边界](CRED-ARCH-D1-POLICY-BOUNDARY.md)。

| 后续项 | 设计交付应回答 | 执行启动条件 |
|---|---|---|
| ARCH-D1 纯策略与应用服务 | 当前依赖图、接口、不变量，哪些代码先提取，旧 API 如何兼容 | A/B1 已交回；下一批按 [B2／D2 计划](CRED-ARCH-D1-B2-HTTP-APPLICATION-PLAN.md)，提取完整配置 HTTP 用例；窄投影仍待后续 |
| ARCH-D2 共享 HTTP 访问流程 | Native/Broker/Node 认证差异、决策上下文、错误映射和 parity 用例 | 差异矩阵与 F1/F2 已交回；B2 共享传输抽象并保留入口差异，完整流程统一另行细化 |
| ARCH-D3 审计与一致性 | start/terminal 失败语义、并发撤销生效点、跨进程协调、部分失败 | B2 已给出必要兼容契约；跨入口策略统一与一致性协议尚未实施，不作为整个 B2 的前置工程 |
| ARCH-D4 性能与生命周期 | 基线、并发上限、取消、停止时限、索引/缓存失效 | 前述正确性边界与测量已建立 |
| ARCH-D5 交付与网关演进 | Native/Node 能力矩阵、路由迁移、manifest、真实客户端验收 | 有真实需求与单独部署安排；不自动启用暂缓的独立仓/模板快照 |

**可复制到新会话的英文启动指令**

```text
Work in D:\Projects\cred-ledger.
You are the implementation session for the approved structure optimization.
Read docs/CRED-STRUCTURE-EXECUTION-PLAN.md first. If it has already moved,
find CRED-STRUCTURE-EXECUTION-PLAN.md under docs/design/engineering/.
Follow its scoped reading route and execute S0-S7 in order.

The user accepted exceptions N-01 through N-10 and the adapted design direction.
Complete the repository structure, bilingual entry points, navigation, templates,
checks, and offline guide work. Keep runtime authorization and data semantics unchanged.
The design documents currently in the working tree are inputs; preserve them even
if they are untracked. Recheck the actual HEAD and local changes before editing.

Use English for code, identifiers, paths, and AGENTS execution instructions;
use Chinese for explanations, authored comments, progress, and delivery reports.
Do not import DevelopmentExample's entire workflow or add approval gates.
Proceed through routine implementation and repair steps without asking again.
If a material design conflict appears, report the smallest decision with evidence
and a recommendation, while continuing independent work.

Update the plan checkboxes and one execution receipt with actual commands,
exit codes, deviations, and unverified items. Preserve existing unrelated work.
Do not deploy, change live credentials/ACLs/tasks/client homes, or issue real
provider requests. Use synthetic data and explicit SkipLive acceptance only.
Return a concise Chinese handoff suitable for the separate design session.
```

**设计经验 EXP-02：按工作性质分会话，靠明确交接保持连续性**

设计会话保存目的、理由和跨模块约束；执行会话集中处理代码、验证和事实反馈。好处是两类上下文更聚焦，设计者也能独立检查实现偏差；代价是方案可能过时、交接可能丢失，因此以基线、待办、验收与偏差回执连接。两个会话看到同一工作区时，不同时修改同一批文件：执行期间设计会话以只读讨论为主，需要改计划时明确通知并避免与搬迁重叠。

这种分工适合本次跨目录、跨文档和构建的持续任务；小修复通常单会话更省事。使用不同会话或模型不自动保证质量，实际代码与验证结果仍是判断依据。本次只准备交接，没有启动另一个会话，也没有完成运行时验证。

## 本批执行交回

S0–S7 按序实施，复选框只表示本批任务完成；真实桌面/live、旧 Python/Pillow 工具与机器上的已安装引用仍按回执标记未验证。代码 HEAD 保持 29b65b2，未提交/push/部署。最终事实、命令与失败修复见[唯一执行回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)，项目状态见[STATUS](../../log/STATUS.md)。原始输入字节保存在 build/structure-work/original；未提交设计文件均已保留在本域，旧导航另有冻结历史输入。
