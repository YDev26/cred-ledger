# 迁移前文档导航输入快照

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

> 文件版号：v1 · 状态：冻结历史输入，不再维护清单 · 读者：审阅者 · 来源：本批开工前已修改但未提交的 docs/README.md；仅重定位可点击链接。当前导航见 [INDEX](../../INDEX_1.md)，当前状态见 [STATUS](../STATUS.md)。

# CredLedger 文档导航

> 更新：2026-11-16。当前代码入口见 [最新交接](CRED-HANDOFF-2026-11-16.md)：P1/ROUND-29 集成、Gateway/签发 UI、P2 与 P3-1 Presets；安装 Node 的当前环境 CTest 23/23。历史部署、数量与测试结果只对其记录日期负责，合成验证不代表 live 验收。

## 从这里开始

| 读者 / 任务 | 文档 |
| --- | --- |
| 一页看清项目能做什么、现状与限制 | [项目总览](../../manuals/CRED-PROJECT-OVERVIEW.md) |
| 日常使用、学习全部界面操作 | [用户说明书](../../manuals/CRED-USER-MANUAL.md) · [English quick start](../../manuals/CRED-USER-QUICKSTART.en.md) |
| 接手项目、确认完成项和缺口 | [唯一状态板](CRED-STATUS-BOARD-2026-11-16.md) · [2026-11-16 交接](CRED-HANDOFF-2026-11-16.md) |
| 部署、备份、恢复、配置、排障 | [运维说明书](../../manuals/CRED-ADMIN-MANUAL.md) |
| 构建、模块职责、实现语义、测试 | [开发说明书](../../manuals/CRED-DEV-MANUAL.md) |
| 界面视觉与模块复用 | [原生 UI 设计](../../design/ui/CRED-UI-DESIGN.md) |
| ROUND-22 盘点、职责层级、线框和阶段计划 | [UI 盘点与实施计划](CRED-ROUND-22-UI-PLAN.md) |
| ROUND-22 已交付项、测试及剩余工作 | [阶段回执（PARTIAL）](CRED-ROUND-22-RECEIPT.md) |
| ROUND-23 剩余 UI 与权限/Gateway 收口 | [ROUND-23 UI 计划与完成记录](CRED-ROUND-23-UI-PLAN.md) |
| ROUND-23 完成项、合成验证与 维护者 验收边界 | [ROUND-23 回执](CRED-ROUND-23-RECEIPT.md) |
| 虚构数据和设计演示 | [UI demo](../../manuals/CRED-UI-DEMO.md)、[示例目录说明](../../../examples/creds-demo/README.md) |

## 数据与业务专题

| 主题 | 文档 |
| --- | --- |
| v3 数据模型 | [数据模型 v3](../../design/data/CRED-DATA-MODEL-v3.md) |
| 所有权链与服务/应用/凭证引用 | [实体关系](../../design/data/CRED-ENTITY-RELATIONS.md) |
| 账号字段（联系方式/恢复/归属） | [账号字段模型](../../design/data/CRED-ACCOUNT-SCHEMA.md) |
| 实体内联密码字段（services 除外） | [实体内联密码字段](../../design/data/CRED-ENTITY-SECRETS.md) |
| 凭证夹 / 契约 | [Folder Manager](../../design/data/CRED-FOLDER-MANAGER-v1.md)（早期设计，当前操作看用户手册） |
| v3 迁移 | [迁移运行单](CRED-V3-MIGRATION-2026-11-13.md) |
| 设备、网络 | [网络模型](../../design/data/CRED-NETWORK-MODEL.md)、[网络 UI backlog](../../design/ui/CRED-UI-NETWORK-BACKLOG.md) |
| placement | [Placements / audit](../../design/data/CRED-PLACEMENTS-AUDIT.md) |
| 游戏域、字段 | [Game schema](../../design/data/CRED-GAME-SCHEMA-v1.md)、[字段统一](../../design/data/CRED-FIELD-UNIFICATION.md) |
| AI 管理 | [AI × 机器模型](../../design/access/CRED-AI-MACHINE-MODEL.md) |

## 授权与代理专题

| 主题 | 文档 |
| --- | --- |
| grants / broker / 4b 是什么、影响与效果 | [授权边界说明](../../design/access/CRED-AUTH-BOUNDARY.md) |
| 4b-lite：AI 独立账号隔离（实施 + 日常使用） | [实施](../../manuals/CRED-4B-LITE.md) · [使用](../../manuals/CRED-4B-LITE-USAGE.md) |
| 待 维护者 决定的事项 | [待决定](../../design/access/CRED-OPEN-DECISIONS.md) |
| 三通道白名单（Git/公开投影/跨机队列）与最小投影 | [白名单](../../design/access/CRED-EXFIL-WHITELIST.md) |
| 编译性能与 Hazel 式设计差距（P0–P2、P3-1 已做；CI/cache 延后） | [设计差距](../../design/engineering/CRED-DESIGN-GAPS.md) |
| 新手贴士与权限 UI 人类友好 backlog（稳定后） | [UX backlog](../../design/ui/CRED-UX-BACKLOG.md) |
| P1 + ROUND-29 集成、合成验收与代码审查 | [集成回执](CRED-HAZEL-INTEGRATION-2026-11-15.md) · [代码审查](CRED-ROUND-29-CODE-REVIEW-2026-11-15.md) |
| ROUND-29 Gateway H1–H5 与签发 UI 修复（合成验收） | [安全修复回执](CRED-ROUND-29-GATEWAY-SECURITY-RECEIPT.md) |
| 完整清单续做：M1–M5 / LOW / 文档对齐 | [续做回执](CRED-ROUND-29-FOLLOWUP-RECEIPT.md) |
| 唯一状态板：完成/合成/未开始/阻塞/Player | [状态板](CRED-STATUS-BOARD-2026-11-16.md) |
| ROUND-31 A9–A15 逐项回执 | [ROUND-31 回执](CRED-ROUND-31-GPT-RECEIPT.md) |
| AI credential-only、app/service 三方案与存储决定 | [app/service 授权模型](../../design/access/CRED-APP-SERVICE-GRANT-MODEL.md) |
| AI/Human 统一签发导航设计 | [签发导航设计](../../design/ui/CRED-HUMAN-AI-ISSUANCE-DESIGN.md) |
| 动态 DPI/小屏布局实现与验收矩阵 | [动态 DPI 计划](../../design/ui/CRED-DYNAMIC-DPI-PLAN.md) |
| 全部已知未完成项（Codex 自行排序） | [剩余清单](CRED-ROADMAP-REMAINING-2026-11-16.md) |
| 维护者 实机/live 验收步骤与预检 | [维护者 验收包](CRED-PLAYER-ACCEPTANCE-2026-11-16.md) |
| grants/broker 下一阶段资源模型与 A/B/C/D | [Grants/Broker 下一阶段](../../design/access/CRED-GRANTS-BROKER-NEXT.md) |
| grants 设计 | [Grants v1](../../design/access/CRED-GRANTS-v1.md) |
| 授权判定 | [Evaluator](../../design/access/CRED-GRANTS-EVALUATOR.md) |
| 签发 / 撤销 / CAS | [Writer](../../design/access/CRED-GRANTS-WRITER.md) |
| 同用户 broker（mock + Git 只读 + B2 认证） | [Broker v0](../../design/access/CRED-BROKER-v0.md) |
| 通用 HTTP RPC：AI 用 API 但不读 key（GLM/OpenAI-compatible 教程） | [HTTP RPC](../../design/access/CRED-BROKER-HTTP-RPC.md) |
| 服务 API 调用方式：service.api、GUI 配置、adapter 边界 | [服务 API 配置](../../design/access/CRED-SERVICE-API-CONFIG.md) |
| API 网关 / Codex 占位 key / broker 代理 | [API 网关](../../design/access/CRED-API-GATEWAY.md) |
| 目标架构：一个 UI、两个职责、外部出口 | [目标架构](../../design/engineering/CRED-TARGET-ARCHITECTURE.md) |
| 架构优化第一步：根目录、下一层职责与阅读路线（待采纳） | [目录结构提案](../../design/engineering/CRED-REPOSITORY-STRUCTURE-PROPOSAL.md) |
| 结构优化执行入口：S0–S7 待办、验收、设计/执行会话交接 | [执行计划与待办](../../design/engineering/CRED-STRUCTURE-EXECUTION-PLAN.md) |
| DevelopmentExample 借鉴：10 项例外建议已接受，附完整清单与审阅经验 | [设计参考与例外表](../../design/engineering/CRED-DESIGN-REFERENCE-CATALOG.md) |
| 后续内部模块设计参考：共享访问服务与分阶段迁移（首版英文分析，待采纳） | [技术提案](../../design/engineering/CRED-ARCHITECTURE-OPTIMIZATION-PROPOSAL.md) |
| 客户端接驳状态（Codex/opencode/VSCode） | [客户端矩阵](../../design/access/CRED-CLIENT-MATRIX.md) |
| Hermes 临时写 key 回执（credentials/service/placement upsert） | [Hermes 回执](CRED-HERMES-RECEIPT-2026-11-14.md) |
| ROUND-09～12 回执状态与待决项 | [ROUND-09～12 状态](CRED-ROUNDS-09-12-STATUS.md) |
| ROUND-13 天选备份、Tavily /search、keys ACL | [ROUND-13 执行记录](CRED-ROUND-13-2026-11-14.md) |
| ROUND-14 AI HTTP pilot（DashScope timeout，未通过） | [ROUND-14 pilot 记录](CRED-ROUND-14-AI-PILOT-2026-11-14.md) |
| ROUND-15 service.api 落地（DeepSeek）与 broker 无代理边界 | [ROUND-15 记录](CRED-ROUND-15-SERVICE-API-2026-11-14.md) |
| 第二主脑待实施方案 | [Second master](../../design/access/CRED-SECOND-MASTER.md) |
| 外部协作历史操作 | [Hermes manual](../../manuals/CRED-HERMES-MANUAL.md)（核对路径、旧计数和当前授权后使用） |

这些专题包含设计目标和历史状态。存在 schema / 命令不代表独立 OS 账号、服务、验签、可信 run 或真实代理已部署；以最新交接的能力边界为准。

## 历史与 legacy

- [2026-11-13 状态](CRED-STATUS-2026-11-13.md)：当时的数据、机器、push 和 13 项测试记录；不代表最新 UI / 文档基线。
- [2026-11-12 交接](CRED-HANDOFF-2026-11-12.md)：旧 v2 / 本机值库 / 七标签页历史。
- [旧 GUI IA](../../design/ui/CRED-GUI-IA-v2.md)、[旧整合回执](../../design/data/cred-ui-integration-receipt.md)：不要按其中已删除的 WindowProcedure / Head_y1 模式开发。
- [字段统一](../../design/data/CRED-FIELD-UNIFICATION.md)、[Game schema](../../design/data/CRED-GAME-SCHEMA-v1.md)、[GPT 回执](CRED-GPT-RECEIPT-2026-11-13.md)：记录当时字段/设计，可能早于 services/apps 与时间规则，引用前对照本页当前文档。
- [Schema v2](../../design/data/CRED-SCHEMA-v2.md)、[值库 v2](../../design/data/CRED-VALUE-STORE-v2.md)、[威胁模型 v2](../../design/access/CRED-THREAT-MODEL-v2.md)：用于维护 legacy，不覆盖当前 folder 直接含秘密的事实。
- [Linux 任务](../../manuals/CRED-TASKS-LINUX.md)：旧 CLI / bootstrap 任务，不是当前 GUI 的 Linux 支持声明。

## 维护文档的规则

功能变化时同步用户流程、运维 / 恢复语义、开发入口、测试记录和最新交接。测试结果标明日期、配置、代码基线、虚构 / live 范围；未测写未测。截图只用 demo，源代码 Git 不包含真实数据或秘密。
