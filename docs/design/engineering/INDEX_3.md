# docs/design/engineering 导航

> 文件版号：v1 · 状态：当前导航 · 读者：人 / AI · 来源：本目录实际文件；职责依据为结构执行计划。

结构计划、参考清单、架构提案与差距；执行计划仅跟踪本批，项目状态只在 STATUS。

| 直接子项 | 内容 / 下一跳 |
|---|---|
| [CRED-FUNCTION-REUSE-MAP.md](CRED-FUNCTION-REUSE-MAP.md) | 41功能组→规范→实现／公共入口→复用边界→测试；全产品文件覆盖与具体解耦债务 |
| [CRED-FUNCTION-AUDIT.md](CRED-FUNCTION-AUDIT.md) | 全源码逐函数索引、已实施复用及剩余相同函数体候选的逐组决定 |
| [CRED-FUNCTION-SIMILARITY.md](CRED-FUNCTION-SIMILARITY.md) | 按职责展开具体函数、可复用部分、必要差异、规范和验收；区分未分组范围 |
| [CRED-REUSE-CANDIDATES.md](CRED-REUSE-CANDIDATES.md) | 全量粗筛的全部候选对与规则零命中函数；不是语义结论 |
| [CRED-REUSE-REPLACEMENT-PLAN.md](CRED-REUSE-REPLACEMENT-PLAN.md) | 全量粗筛→专项核对→交叉设计，具体替换方案与待审范围 |
| [CRED-REUSE-IMPLEMENTATION.json](CRED-REUSE-IMPLEMENTATION.json) | 按方案ID记录实施状态、实际验证和当前源码摘要，关联冻结审阅基线 |
| [CRED-REUSE-DESIGN-DISCUSSION.md](CRED-REUSE-DESIGN-DISCUSSION.md) | 积累暂保留的相似实现、设计障碍与备选方向，后续集中请用户讨论 |
| [CRED-REUSE-COMPLETE-REVIEW.md](CRED-REUSE-COMPLETE-REVIEW.md) | 全部当前候选及零命中职责初审，区分覆盖完整与语义未决，再统一安排优化 |
| [CRED-REUSE-UNIFIED-WORKLIST.json](CRED-REUSE-UNIFIED-WORKLIST.json) | 34个分片方向无重漏归并为10组，记录深审顺序、旧方案依赖与暂不实施原因 |
| [CRED-REUSE-DEEP-REVIEW.md](CRED-REUSE-DEEP-REVIEW.md) | 282条未决项的分支、错误、生命周期矩阵与集中设计边界 |
| [CRED-REUSE-UNIFIED-DESIGN.md](CRED-REUSE-UNIFIED-DESIGN.md) | 深审后归并的五组接口提案、推荐范围与需讨论的行为取舍 |
| [CRED-REUSE-EXECUTION-SPEC.md](CRED-REUSE-EXECUTION-SPEC.md) | 定稿的五组接口、消费者迁移和8阶段实施顺序；未来验证要求与已执行结果分开 |
| [CRED-REUSE-DELIVERY-ORDER.json](CRED-REUSE-DELIVERY-ORDER.json) | 10工作组到8阶段的范围、依赖、等价/修正边界与退出条件 |
| [CRED-REUSE-SPEC-DATA.json](CRED-REUSE-SPEC-DATA.json) | I/O与协议成功判定的定稿签名、错误映射和迁移向量 |
| [CRED-REUSE-SPEC-UI.json](CRED-REUSE-SPEC-UI.json) | 契约呈现、模态选项和稳定引用的定稿接口与迁移边界 |
| [CRED-REUSE-SPEC-RUNTIME.json](CRED-REUSE-SPEC-RUNTIME.json) | 任务、句柄、脚本I/O与环境的定稿边界 |
| [CRED-REUSE-DEEP-EVENTS.json](CRED-REUSE-DEEP-EVENTS.json) | 消息过程、模态宿主和任务取消的深审证据 |
| [CRED-REUSE-DEEP-DATA.json](CRED-REUSE-DEEP-DATA.json) | 数据、字段、授权/协议路径的深审证据 |
| [CRED-REUSE-DEEP-RUNTIME.json](CRED-REUSE-DEEP-RUNTIME.json) | 进程、绘图、身份与编排生命周期的深审证据 |
| [CRED-REUSE-COMPLETE-FOUNDATION.json](CRED-REUSE-COMPLETE-FOUNDATION.json) | 全量分工中的基础分片逐对/逐函数初审证据 |
| [CRED-REUSE-COMPLETE-PRESENTATION.json](CRED-REUSE-COMPLETE-PRESENTATION.json) | 全量分工中的呈现分片逐对/逐函数初审证据 |
| [CRED-REUSE-COMPLETE-RUNTIME.json](CRED-REUSE-COMPLETE-RUNTIME.json) | 全量分工中的运行分片逐对/逐函数初审证据 |
| [CRED-REUSE-FOUNDATION-REVIEW.json](CRED-REUSE-FOUNDATION-REVIEW.json) | 基础／存储／安全原语独立核对及设计、交叉意见 |
| [CRED-REUSE-UI-REVIEW.json](CRED-REUSE-UI-REVIEW.json) | UI／字段／投影独立核对及设计、交叉意见 |
| [CRED-REUSE-RUNTIME-REVIEW.json](CRED-REUSE-RUNTIME-REVIEW.json) | 运行／授权／隔离独立核对及设计、交叉意见 |
| [CRED-AI-DESKTOP-PROVISIONING.md](CRED-AI-DESKTOP-PROVISIONING.md) | JSONL 账号来源、默认预览／明确应用、标准账号／ACL／客户端桌面入口与跨机边界 |
| [CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md](CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md) | T0–T5 全部 24 项实施与聚焦验证；真实请求/编辑/授权/Git 阶段及生命周期模型，交付见独立回执 |
| [CRED-OPT-02-R67-CONFIG-WORKSPACE-PLAN.md](CRED-OPT-02-R67-CONFIG-WORKSPACE-PLAN.md) | R8：恢复共享视觉、五类主列表/只读详情、二级编辑与聚焦证据；原始残影未复现，R8.6 仍开放 |
| [CRED-DESIGN-EXPERIENCE.md](CRED-DESIGN-EXPERIENCE.md) | 持续经验库：理由、代价、判据与证据；含 DevelopmentExample 交接候选映射 |
| [CRED-OPT-03-ARCHITECTURE-AND-NATIVE-PLAN.md](CRED-OPT-03-ARCHITECTURE-AND-NATIVE-PLAN.md) | v3：OPT-03A/B 事实地图与 Native 显式环境；20 项证据见独立执行回执，OPT-03C 未执行 |
| [CRED-OPT-02-WORKSPACE-AND-TRAYS-PLAN.md](CRED-OPT-02-WORKSPACE-AND-TRAYS-PLAN.md) | OPT-02：统一工作区、二级编辑、代理状态与双托盘；U0–U5 的 24 项实施／合成证据及实机边界 |
| [CRED-CONFIGURATION-OWNERSHIP.md](CRED-CONFIGURATION-OWNERSHIP.md) | 实际来源优先级、默认／约束、消费者与验证 |
| [CRED-OPT-01-FOUNDATION-AND-CONSUMERS-PLAN.md](CRED-OPT-01-FOUNDATION-AND-CONSUMERS-PLAN.md) | OPT-01：模块职责、同义规则复用、配置来源、人类手册与 AI 接入设计；16 项执行证据，UI 独立讨论 |
| [CRED-AIDM-S1-PROJECTION-PLAN.md](CRED-AIDM-S1-PROJECTION-PLAN.md) | AIDM-S1：版本对账、投影契约/校验、共享合成包与 P0–P4 的 18 项清单与执行证据 |
| [CRED-ARCH-D1-B1-CONFIGURED-ACCESS-PLAN.md](CRED-ARCH-D1-B1-CONFIGURED-ACCESS-PLAN.md) | B1：Native 配置路由访问检查接口、14 项待办与执行指令 |
| [CRED-ARCH-D1-B2-HTTP-APPLICATION-PLAN.md](CRED-ARCH-D1-B2-HTTP-APPLICATION-PLAN.md) | B2／D2：完整配置 HTTP 用例、共享传输契约、D3 必要规则与 H0–H3 的 14 项执行证据 |
| [CRED-ARCH-D1-POLICY-BOUNDARY.md](CRED-ARCH-D1-POLICY-BOUNDARY.md) | ARCH-D1：现有依赖、纯策略接口、应用服务职责与首批 A0–A3 执行清单 |
| [CRED-ARCH-D2-HTTP-FLOW-MATRIX.md](CRED-ARCH-D2-HTTP-FLOW-MATRIX.md) | 三入口能力、信任来源、检查顺序、错误/审计差异与待核实问题 |
| [CRED-ARCHITECTURE-OPTIMIZATION-PROPOSAL.md](CRED-ARCHITECTURE-OPTIMIZATION-PROPOSAL.md) | CRED-ARCHITECTURE-OPTIMIZATION-PROPOSAL.md |
| [CRED-DESIGN-GAPS.md](CRED-DESIGN-GAPS.md) | CRED-DESIGN-GAPS.md |
| [CRED-DESIGN-REFERENCE-CATALOG.md](CRED-DESIGN-REFERENCE-CATALOG.md) | 参考思想、适配例外与已有落点；2026-11-25 明确共同审阅后建立独立历史的新仓库 |
| [CRED-HTTP-F1-STREAM-REDACTION-PLAN.md](CRED-HTTP-F1-STREAM-REDACTION-PLAN.md) | F1 修复：有界跨块脱敏、流终态与失败契约、结构登记恢复、13 项待办 |
| [CRED-HTTP-F2-MODEL-SCOPE-PLAN.md](CRED-HTTP-F2-MODEL-SCOPE-PLAN.md) | F2：可信模型提取、binding 范围、最终发送校验与 M0–M3 的 12 项证据清单 |
| [CRED-REPOSITORY-STRUCTURE-PROPOSAL.md](CRED-REPOSITORY-STRUCTURE-PROPOSAL.md) | CRED-REPOSITORY-STRUCTURE-PROPOSAL.md |
| [CRED-STRUCTURE-EXECUTION-PLAN.md](CRED-STRUCTURE-EXECUTION-PLAN.md) | 当前优化→逐文件共同审阅→独立历史新仓→GitHub 的顺序；S0–S7 原批次保留追溯 |
| [CRED-TARGET-ARCHITECTURE.md](CRED-TARGET-ARCHITECTURE.md) | CRED-TARGET-ARCHITECTURE.md |
