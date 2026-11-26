# CredLedger Grants v1（授权模型设计）

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 路径：`docs/design/access/CRED-GRANTS-v1.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-GRANTS-v1.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> 状态：2026-11-14 ｜ 类型：设计 + 判定器 + 单写入口 + placements/audit + broker v0/B2
> 判定器：[CRED-GRANTS-EVALUATOR.md](CRED-GRANTS-EVALUATOR.md)；
> 写入口/锁/CAS：[CRED-GRANTS-WRITER.md](CRED-GRANTS-WRITER.md)；
> placements/audit：[CRED-PLACEMENTS-AUDIT.md](../data/CRED-PLACEMENTS-AUDIT.md)；
> broker v0（同用户 / mock + Git 只读 / B2 认证）：[CRED-BROKER-v0.md](CRED-BROKER-v0.md)；
> 当前状态/下一步：[CRED-HANDOFF-2026-11-14.md](../../log/history/CRED-HANDOFF-2026-11-14.md)、[Grants/Broker 下一阶段](CRED-GRANTS-BROKER-NEXT.md)；
> 独立 OS 账号/签名仍未实现。
> 概念解释、不做的影响、做了的效果：[授权边界说明](CRED-AUTH-BOUNDARY.md)。
> 来源：GPT 的多机/多 AI 授权回执，按 CredLedger 现有决策裁剪。
> 已定：host-a 是主脑、持全量值；本轮不加密；两机发布是流程约束；placements 独立。

## 1. 定位

- **identity** 回答“是谁”；**account** 回答“在某平台以谁活动”；**credential** 回答“怎么证明/访问”；**grant** 回答“允许做什么”。
- grants 是独立授权集合：`grants.jsonl`，**不塞进 credentials**。
- AI 身份（`ai-identities.jsonl`）只声明能力/上限；**grant 才是授权**。
- 当前实现有纯判定器（`grant-check`）、单写入口（`grant-issue`/`grant-revoke`，锁 + CAS）、placements 消费、本地 audit 和同用户 broker v0（命名管道 + mock + HTTPS `git.ls_remote` + B2 HMAC/run/防重放）；独立 OS 账号/签名快照仍未实现。
- 当前 `ai-plan` 生成的 grant 全部 `resource_type=credential`；`services` 是目录，`apps` 是应用账号。AI `auth_key` 已用于 B2 run 认证；app/service 三种授权方案见 [app/service 授权模型对比](CRED-APP-SERVICE-GRANT-MODEL.md)（用户已采纳 credential-only；方案 3 待具体用例；不新增 JSONL）。

## 2. grant 记录契约

### 2.1 主键与事件链

- 逻辑主键：`id`（稳定、不透明，不从 subject/resource/run 拼接）；
- 事件主键：`event_id`（每行唯一）；
- `rev=1, op=issue`；撤销 `rev=2, op=revoke`，`prev_event_id` 指向 issue 事件；
- 撤销不原位修改；调整权限/续期 = 撤销旧 grant + 签发新 `id`；
- `expired` 是计算状态；持久 `state` 只有 `active|revoked`；
- 分叉、缺前驱、同 ID 不同内容 → 隔离并拒绝，不按行序/时间选赢家。

### 2.2 字段

| 字段 | 类型 | 必填 | 规则 |
|---|---|---|---|
| `schema_version` | int | 是 | 首版 1 |
| `event_id` | string | 是 | 事件唯一 |
| `id` | string | 是 | grant 稳定 ID |
| `rev` | int | 是 | 1=issue, 2=revoke |
| `prev_event_id` | string/null | 是 | issue=null；revoke 精确引用 |
| `op` | string | 是 | `issue|revoke` |
| `authority_id` | string | 是 | 主脑逻辑 ID |
| `authority_epoch` | int | 是 | 恢复/切换时递增；节点拒绝旧 epoch |
| `subject_type` | string | 是 | `human|ai` |
| `subject_id` | string | 是 | 精确身份 ID |
| `run_id` | string/null | 条件 | AI 必填；人可 null |
| `execution_node_id` | string | 是 | 精确节点，无通配 |
| `resource_type` | string | 是 | `credential|device|app|game` |
| `resource_id` | string | 是 | 精确资源 ID |
| `actions` | array | 是 | 闭集，见 §2.3 |
| `constraints` | object | 是 | 闭集，默认 `{}` |
| `issued_by` | object | 是 | `{subject_type, subject_id}` |
| `issued_at` | string | 是 | UTC RFC3339 |
| `not_before` | string | 否 | 缺省=issued_at |
| `expires_at` | string | 是 | 必须晚于生效时间；AI 禁止无限期 |
| `state` | string | 是 | `active|revoked` |
| `reason` | string | 是 | 禁秘密 |
| `note` | string | 否 | 禁秘密 |
| `revoked_at` | string | revoke 是 | UTC |
| `revoked_by` | object | revoke 是 | 同 issued_by |
| `revoke_reason` | string | revoke 是 | 撤销说明 |
| `proof` | object | 同步时是 | `{alg,key_id,signature}`；首版未实现，跨 Gitea/节点前必须补 |

### 2.3 actions 闭集

`read_metadata | read_secret | use_credential | proxy_exec | modify_resource | modify_grant`

- 资源类型再限制动作：device 不因 `read_secret` 获得凭证；credential 不因 `modify_grant` 获得签发权；
- `modify_grant` 首版仅人经可信管理入口；AI 一律 deny。

### 2.4 constraints 闭集

| 键 | 类型 | 语义 |
|---|---|---|
| `online_required` | bool | 默认 true；要求主脑/在线服务即时判定 |
| `offline_ttl_seconds` | int | 默认 0；仅 `online_required=false` 时允许 |
| `metadata_fields` | array | `read_metadata` 必填；字段白名单，无秘密字段 |
| `operation_ids` | array | `proxy_exec`/`use_credential` 必填；固定操作 ID |
| `models` | array | 可选；请求的 `model` 必须精确匹配；空=不限制；网关 HTTP 授权用 |
| `environment` | string | 目标环境（test/prod 等） |
| `resource_revision` | string | 要求资源版本精确匹配 |
| `artifact_digest` | string | 部署/烧录绑定产物摘要 |

- 首版禁止 `resource_id="*"`、前缀/标签通配；UI 可按标签选资源，但签发时展开为精确 grant。
- 未知 action/constraint/字段 → 拒绝。

## 3. CredLedger 适配

- `placements.jsonl` 独立：`usable_on[]`/`backup_only[]`；grant 引用 placement/device，不把设备数组塞 credentials。
- 旧 `accounts` 迁移到 credentials；当前**应用账号**在 `apps.jsonl`，credentials 用 `service_id`/可选 `app_id` 关联；不要把旧 accounts 语义套到 apps。
- Game 秘密留在 Game 域，但进入同一脱敏/提取/授权规则；`resource_type=game`。
- `ai-identities` 只声明能力/上限，不授予权限；run 记录在执行层。
- `cred` 的其它数据仍有多个写入口；grants 已收口到 `grant-issue`/`grant-revoke` + 跨进程锁 + CAS。
- Gitea 只同步裁剪元数据/授权，不同步秘密；签名快照/信任锚后续。

## 4. 授权判定（首版）

- 默认拒绝；
- 单条 grant 必须完整匹配 subject/run/node/resource/action/constraints；不能拼接多条不完整 grant；
- 全局禁用、主体停用、撤销、过期、冲突优先拒绝；
- 时间：`issued_at <= now < expires_at`；`not_before` 限制生效；
- `online_required` 时必须在线判定；不能用最近一次 Git fetch 冒充；
- `metadata_fields` 只允许白名单；`operation_ids` 只允许已实现固定操作；
- `modify_grant` 仅人经可信入口。

**AI 默认策略（长期未定，纯判定器先按保守默认）**：

- 已实现：AI 不得 `read_secret`；只允许 `read_metadata` / 固定 `proxy_exec`；
- 代码保留 `GrantPolicy.allow_ai_read_secret` 开关，首版 CLI 不暴露；
- 备选：高信任 AI 可 `read_secret`，需 维护者 后续拍板。

## 5. 执行边界

| 操作 | 目标 |
|---|---|
| 固件烧录/硬件配置/部署 | 固定 proxy_exec；摘要/环境/目标约束 |
| Git/SSH/云 API 认证 | 受控 helper/agent；不暴露通用 SSH agent 任意签名 |
| OTP seed/刷新令牌/管理员长期凭证 | AI 不得 read_secret；代理使用 |
| 必须读秘密的工具 | 短期、最小权限注入固定子进程；工具本身不可被 AI 任意修改 |
| 人查看秘密 | 独立 GUI/CLI 入口；不自动进入 AI 对话/剪贴板/日志 |

当前实现：GUI/CLI 同用户；已有同用户 broker v0（命名管道 + mock + HTTPS `git.ls_remote` + B2 HMAC/run/防重放），但没有独立 OS 账号/ACL，能读 `auth_key` 的同机 AI 仍可绕过。目标：独立 OS 账号/受保护 IPC/持久 run 状态。

## 6. 与 JSONL 的关系

- `grants.jsonl` append-only；事件链校验；
- 单写者 + 跨进程排他锁 + `expected_event_id` CAS；
- 尾部残缺/分叉/缺前驱 → 拒绝新授权，保留上一明确有效状态；不能当空规则放行；
- 导入先验证完整链、ID 唯一、签名、epoch；
- **SQLite/服务迁移触发条件**：多写入口无法可靠锁、跨文件事务、性能阈值、多节点同时写、撤销延迟要求、全局额度/互斥资源。不要仅因记录数迁移。

## 7. 最小实施顺序

1. 纯判定器：解析 grant、引用、版本链、时间、约束、deny 原因、稳定退出码；无副作用；**已实现**；
2. 单写入口/锁/CAS/损坏拒绝；**已实现**；
3. placements + audit action/caller/result；**已实现**；
4. broker + run 身份 + 两个不同信任 OS 账号；**4a 同用户 broker、B2 run 认证/防重放已实现，4b OS 隔离未实现**；
5. mock 部署/烧录/撤销/离线验收；
6. 最后才考虑签名快照、Gitea 分发、SQLite。

## 8. 验收（改编 GPT）

- 部署：可信 AI 在节点 alpha 执行固定 app 操作；proxy 成功，输出不含假秘密；
- 烧录：beta 获得板卡 grant + 正确摘要；observed 更新、desired 不变；
- 撤销：revoke 后再次请求 deny；旧 grant 重放不得恢复；
- 离线：599 秒 allow、600 秒 deny；网络失败/时钟回拨不能延长；
- 重连：先换快照版本，再处理排队请求；撤销不得补执行；
- 主脑恢复：epoch 提升，旧 epoch grant 拒绝；旧主脑不能继续签发；
- 负例：伪造 subject/run/node、越权 metadata、未知 action/constraint、签名/epoch 错、并发撤销、损坏行、秘密泄漏。
- 全部用临时目录、虚构 ID、假时钟、mock 执行器；不碰真实秘密。

## 9. 未决

- AI 是否允许 `read_secret`（保守默认 vs 高信任例外）；
- `grants.jsonl` 放夹内还是夹外；
- 是否引入独立 OS 账号/broker 隔离同机 AI；
- 离线租约上限/撤销延迟；
- 签名快照/信任锚是否近期实施；
- Game 秘密是否改为 credentials 引用。
