# app/service 授权模型对比（设计稿）

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 路径：`docs/design/access/CRED-APP-SERVICE-GRANT-MODEL.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-APP-SERVICE-GRANT-MODEL.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

日期：2026-11-17；ROUND-31。**仅设计，无 schema/evaluator/broker/adapter 行为变更。**

## 决策记录（2026-11-17）

- 近期采用**方案 1（AI credential-only）**；方案 2 不启动；方案 3（精确 app/service 约束）
  记录为后续候选，需具体用例再立项。
- **不新增 JSONL**：`credentials.jsonl` 作为 AI/系统执行密钥（apikey/token/pat/sshkey/password 等），
  `apps.jsonl` 作为人类应用账号。两者都可能包含 secret；文件分类**不是安全边界**，
  AI 能否使用仍由 grant/evaluator/broker/ACL 决定。
- 这与 v3 数据模型的既有决定一致：不按 category 拆 `credentials.jsonl`
  （见 [CRED-DATA-MODEL-v3](../data/CRED-DATA-MODEL-v3.md)）。AI planner、broker、gateway/native
  和 placements 目前都固定读取 `credentials.jsonl`；另起一个“AI 凭据”文件会让这些路径
  出现两个真相源和重复 ID 风险，收益不足。
- 未来若 AI 接管账号管理，再评审 `managed_by`/所有权字段或版本化拆分/迁移；
  现在不新增第三个文件，不迁移现有数据。
- 本轮没有实现方案 1 的筛选 UI，也没有改任何授权语义。若后续只是“找凭证困难”，
  优先做只读筛选视图（`kind/category/service_id`、有 placement/binding 的 credential），
  不改写授权/执行路径。

## 问题与当前代码事实

“让 AI 使用一个 app/service 账号”需要区分两件事：通过关联 credential 执行获准操作，以及把 app/service 对象中的秘密直接交给 AI。两者不能由同一入口默认等同。

- AI planner `CredAiBindings.cpp` 当前产出的 grant 固定 `resource_type=credential`。credential 可关联 `app_id/service_id`，但关联关系本身不授予该对象权限。
- `CredGrants.cpp` 的资源 closed set 已有 `credential/device/app/game`，**service 尚不在其中**。所以“新增 app 类型”不是准确描述；需要新增的是 app 的 AI 执行/秘密访问语义，以及 service 类型及其全部实现。
- `CredHumanGrant.cpp` 和 Human 表单已有 app 元数据授权入口；人工 `use_credential/proxy_exec` 仍限定 credential/game。现有 app metadata 不意味着 AI 可以提取 app 的 token/auth_key。
- Gateway 与 native 路径仍按具体 credential、subject、binding、Run、node、operation、model、有效期、placement 和实时 revision 检查。解析器接受某种资源并不证明 broker/执行器能处理它。

以上基于仓库源码；未查看 live 数据或真实配置。

## 三种方案

| 方面 | 1. AI Credential-only（维持现状） | 2. App/service 一等执行资源 | 3. Credential + app/service 约束 |
| --- | --- | --- | --- |
| 能做什么 | 对一个明确 credential 授权，再由 service 配置描述请求 | 对一个账号或服务授权，由执行器选择/解析其凭证 | 仍授权一个 credential，但只有其当前关联匹配指定 app/service 时有效 |
| 不能做什么 | 不因账号关联自动访问其他 credential 或 app/service 自身秘密 | 未定义动作矩阵/凭证选择前不能安全执行；类型本身不能授权“全部秘密” | 不自动覆盖同账号其他 credential；不因 service 切换继承授权 |
| 用户选择 | 先选账号/服务作为元数据筛选，再明确选 credential | 账号/服务是授权对象，必须显式确定使用哪个凭证及动作 | 显示 credential 与关联约束，确认二者都必须匹配 |
| 主要威胁变化 | 无新增授权语义；仍有用户选错 credential 的体验问题 | 新增间接权限扩张、凭证选择歧义、对象自身秘密泄漏、跨租户与 confused deputy 风险 | 新增关联漂移、空值/别名误匹配、修改关联后误继承权限风险 |
| schema | 无变更 | service closed set、app/service 动作矩阵、凭证选择/版本规则；有明确版本策略 | constraints 加强类型化的精确 `app_id/service_id` 条件；不能静默忽略未知字段 |
| evaluator | 无变更 | 必须解析资源和动作可执行性；区分 metadata/use/secret；fail-closed | 现有 subject/action 范围外，再 AND 当前关联；不存在/多义/不符即拒绝 |
| planner | 当前每 credential 计划；UI 可改筛选，不能扩大 grant | 需从账号/服务安全解析到一组获准 credential，固定范围或绑定快照 | 从当前目录生成精确关系，不接受客户端随意声称关系 |
| broker/Gateway/native | 继续每请求验证当前 credential 和绑定 | 各执行路径都要实现同一解析/授权规则；不能仅让 CLI parser 接受新类型 | 读取可信当前 credential/catalog；关联核对通过后仍走既有请求检查 |
| 审计 | 当前 credential/grant/request 关联不变 | 记录 requested resource 和实际 resolved credential 的元数据标识；禁记秘密/原始对象 | 记录 constraint ID 和实际匹配 ID；保留 credential/grant/request 关联 |
| 迁移成本 | 低，无数据迁移 | 高，新增契约、跨入口兼容/拒绝矩阵、回滚与用户重新确认 | 中，旧 grant 缺约束保持旧语义；新严格约束不能由旧二进制忽略 |
| 测试范围 | 筛选不越权、选中值正确、现有安全回归 | 全类型/动作矩阵、秘密隔离、多 credential 歧义、删除/轮换/映射变更、各入口 parity | 关联匹配/缺失/改变/同名跨租户、并发 revision、旧版本拒绝未知约束 |

## 需要先定义的边界

### 操作与秘密

优先保持 proxy/use 与 read_secret 分离。对 app/service 的“使用”不应默认返回对象自身的 `secret/token/auth_key`，更不能返回用于 AI 身份认证的 key。显示账号元数据也只能投影获准字段；未知嵌套值不自动透传。

一个 service 可能只是端点模板，也可能代表多个账号/租户，不能仅凭 `service_id` 授予该服务下全部 credential。账号映射多个 credential 时应拒绝歧义或要求显式选择，不能按首行或“最新一个”猜测。

### 方案 3 的精确规则（若未来采用）

1. 保留 `resource_type=credential` 和明确 `resource_id`。可选 app/service 条件仅作额外限制；同时存在时按 AND。
2. 关系只能由可信当前目录解析，不能信任请求中的自报 app/service 字段。缺失、停用、删除、多义或关联不符均 fail-closed。
3. ID 精确匹配，不把名称、domain、host、alias 当授权主键；不引入通配符或服务层级继承。
4. credential revision/placement、grant 时间/epoch、binding/run/node/action/operation/model 全部保留。关系变化不续期、不恢复撤销 grant。
5. 新增约束应版本化或明确要求新 reader；旧 evaluator 当前拒绝未知约束，此 fail-closed 行为必须保留。不能把约束只写入 note/reason 后声称受保护。
6. 迁移以显式新签发为主，不批量重写旧 grants；回滚到旧版本时，新约束 grant 应拒绝，不能退化为无约束 allow。

## 建议与决策点

**已采纳方案 1（AI credential-only）。** 可以先设计“按 app/service 选账号 → 列出关联 credential → 明确选择并确认 route 要求”的 UI，解决找凭证困难，同时保留当前授权边界。本轮没有实施这个新筛选入口。

若确有“同一 credential 仅在某账号/服务关系内可用”的需求，再单独立项方案 3。方案 2 需要产品先确认账号与服务的粒度、多个 credential 的选择、执行动作和秘密边界，再开 schema/执行器项目；今晚不实施。

需用户后续决定：是否先做方案 1 的账号筛选 UI；是否有必须由方案 3/2 才能满足的具体用例。批准设计方向不等于批准迁移 live 数据或发真实请求。

## 验证与交接

- 本文件设计对照源码，不新增测试、不改行为。对应代码批次 Debug + `ctest --preset debug` 23/23；不作为方案 2/3 已实现的证据。
- 若立项实现，先用临时目录建立完整正反例与跨入口 parity，再由 维护者 验证真实账号/客户端。A0–A8 仍是 维护者 Gate。
- 相关：[ROUND-31 回执](../../log/history/CRED-ROUND-31-GPT-RECEIPT.md)、[状态板](../../log/history/CRED-STATUS-BOARD-2026-11-16.md)、[grant schema](CRED-GRANTS-v1.md)。
