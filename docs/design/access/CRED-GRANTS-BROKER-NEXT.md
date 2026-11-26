# Grants / Broker 下一阶段：现状、缺口与 A/B/C/D 路线

> 路径：`docs/design/access/CRED-GRANTS-BROKER-NEXT.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-GRANTS-BROKER-NEXT.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> 更新：2026-11-14 ｜ 当前代码基线：`93e9582`
> 目的：在开始真实 grants/broker 前，固定资源模型、身份/run 认证、签发工作流和安全边界。
> 相关：[Grants v1](CRED-GRANTS-v1.md) · [Evaluator](CRED-GRANTS-EVALUATOR.md) · [Writer](CRED-GRANTS-WRITER.md) · [Broker v0](CRED-BROKER-v0.md) · [授权边界](CRED-AUTH-BOUNDARY.md) · [实体关系](../data/CRED-ENTITY-RELATIONS.md)

## 1. 现在已经有的

- `grant-check`：严格 schema、事件链、时间窗、authority epoch、动作/约束闭集、默认拒绝、稳定退出码。
- `grant-issue` / `grant-revoke`：单写入口、`<grants>.lock`、CAS、候选校验、原子替换。
- `ai-plan`：只读生成草案 grants；当前全部 `resource_type=credential`。
- placements / audit：机器可用性与本地审计。
- broker v0：命名管道 + `mock.status` / `mock.echo` / HTTPS `git.ls_remote`；B2 HMAC/run/防重放；不返回 secret。
- tests：evaluator/writer/broker/ai-plan 均有回归；当前全量 18 项。

## 2. 还不能算真实授权的部分

| 缺口 | 现状 | 影响 |
| --- | --- | --- |
| 资源模型 | grants 只认 `credential|device|app|game`；services 是目录；apps 是账号 | [三方案对比](CRED-APP-SERVICE-GRANT-MODEL.md) 已交付；用户已采纳 credential-only，方案 3 待具体用例；不新增 JSONL |
| AI 身份认证 | B2 已用 `ai-identities.auth_key` HMAC 校验；key 仍是同用户可读明文 | 可防无 key 的随意冒充；防不了能读 key 的同用户进程 |
| run 生命周期 | 进程内 run 注册/TTL/防重放已实现；无持久化/跨实例撤销 | 重启或多 broker 会重置；4b 再做持久状态 |
| IPC/OS 隔离 | 命名管道默认 DACL；同用户可绕过 | broker 不是安全边界 |
| grants 位置/签发 | live 已注册只读 `grants.jsonl` tab（当前为空）；`ai-plan` 已收紧；有 `apply-ai-plan.mjs` 草案 diff | 尚未签发 live grants；C++ 单事务 apply 仍未做 |
| proof/签名 | `proof` 只校验形状，writer 不持久化签名 | 跨机无法验真，旧 grants 可回滚 |
| 真实操作 | broker 支持 HTTPS `git.ls_remote` 和通用 `http.request`；其他仍为 mock | 不能执行 SSH/云/部署；真实网络未测 |
| 审计 | allow/deny + request/run/grant/event 关联；best-effort | 不能作为完整取证 |
| 4b | 独立账号/ACL/服务/受保护 IPC 未做 | 不能防止同机 AI 直接读文件 |

## 3. 先拍板的模型

### 3.1 资源粒度

推荐：

- **grant 主要针对 `credential`**；broker 的唯一 secret 来源是 `credentials.jsonl`。
- `services` 是目录，不是 grant 资源；
- `apps` 是应用账号；AI 若需要某应用账号的 token，创建 `credentials` 行并通过 `service_id`/`app_id` 关联，再授权 credential；
- `device`/`game` 保留为操作/元数据资源；
- 是否需要新增 `service` resource_type，或改成 `resource_kind` + `resource_subtype`，需要在 Phase A 前定。

需要明确：

- app `secret`/`auth_key` 是否允许 grant（推荐不允许 broker 直接读；只读 credentials）；
- 一条 credential grant 是否隐含其 `service_id`/`app_id` 约束；
- `proxy_exec` 的资源类型限制（当前未限制）。

### 3.2 AI 身份/run（B2 已实现）

- 用 `ai-identities.auth_key` 做 HMAC-SHA256 请求签名；
- 签名覆盖 `version/timestamp/nonce/audience` 和请求正文；
- 校验 active AI 身份、`allowed_devices`、`capabilities=proxy_exec`；
- 校验 active、未过期、`ai_id/device_id/run_id` 匹配的 binding，且 `operation_ids` 含该操作；
- 进程内 run 注册 + TTL；nonce/request_id 防重放；
- key 不进日志/响应/audit；
- 同用户 broker 仍不是安全边界：能读 `auth_key` 的进程可以自己签。

### 3.3 grants 文件与签发

- 位置：已决定统一放 `D:\Backup\creds\grants.jsonl`，在 `ui-contract.jsonl` 注册为只读 tab；
- `apply-ai-plan.mjs`：从 `ai-plan` 草案生成 diff，签发/撤销，幂等；默认 dry-run，`--apply` 才写；
- `grant-issue`/`grant-revoke` 仍是唯一写路径；GUI 不写 grants；
- 禁止直接手改 live grants；
- proof 是否本轮持久化/验签，需要决定。

## 4. A/B/C/D 路线

> 当前进度（2026-11-14）：Phase A 已完成——live `grants.jsonl` 只读 tab 已注册（空文件）；`ai-plan` 已收紧；`scripts/apply-ai-plan.mjs` 已可 dry-run/apply，demo 副本上验证幂等。Phase B1 已加入 broker `--folder` 和 `git.ls_remote` 只读操作。Phase B2 已加入 `ai-identities.auth_key` HMAC、binding/run/device/operation/resource_ids 校验、进程内 TTL/防重放和 `broker-sign`。Phase C1 已加入通用 `http.request`：service.api endpoint/auth 策略、WinHTTP HTTPS-only、非流式 + 流式 frame；AI 不读 key。真实网络和 live grants 仍未执行，4b 未实现。

### Phase A：语义与签发基础（无新安全边界）

1. 固定资源 × 动作矩阵；更新 evaluator/parser/closed sets。
2. `ai-plan` 强制 `allowed_devices`/`capabilities`。
3. 签发/编译时校验 subject/device/credential/placement/revision。
4. 修复 placement alias/archived 处理；`resource_revision` 绑定 credential rev。
5. 增加 `grant-apply`：幂等 diff、撤销过期/移除绑定。
6. 决定 grants 位置；决定 proof 是否持久化。
7. 扩展 audit 关联 `grant_id/event_id/run_id/request_id`。
8. 文档与测试。

**退出：** `ai-plan → grant-apply` 可重复、幂等、无 live 写入需人工确认。

### Phase B：真实 broker 操作（同用户，仍可绕过）

1. 固定 operation registry（严格输入、目标 allowlist、超时/限额）。
2. 先做低风险固定操作（Git/SSH 查询或固定子命令），禁止通用 shell。
3. 运行时复核 resource/placement/revision/credential 状态。
4. secret 只在执行路径内使用，不返回、不记日志。
5. request_id 幂等；审计 start/finish/error。
6. fake target + 漂移测试。

**退出：** 只有有效 grant 能执行；资源/placement/revision 漂移拒绝；secret 不泄露。

### Phase C：4b OS 隔离（真正的边界）

1. `CredLedgerSvc` / `CredLedgerAI` 两个账号；ACL 只给 Svc + owner。
2. broker 服务/自启；受保护命名管道；`PIPE_REJECT_REMOTE_CLIENTS`；peer identity。
3. run 注册/认证/防重放；TTL/撤销。
4. `auth_key` 或更强 token/OS token 认证。
5. audit 成为边界路径；失败策略明确。

**退出：** AI 账号读不到 creds/keys/grants；未认证/重放拒绝；撤销立即生效。

### Phase D：密码学信任

- grant/revoke 签名与验签；key rotation/trust anchor；
- 签名快照/单调 checkpoint，拒绝回滚；
- Gitea 分发裁剪元数据/授权，不分发 secret；
- 跨机 audit 汇总与验证。

## 5. 需要所有者拍板

1. 资源模型：只授权 credential，还是也给 app/service 授权？
2. `grants.jsonl` 放夹内（需契约）还是夹外？
3. **已定（B2）**：AI 认证根用 `ai-identities.auth_key` HMAC；4b 后再叠加 OS token/ACL。
4. **已定（B2）**：run 首次认证时注册，TTL = min(binding expiry, now + run_ttl)；过期换新 run_id；状态暂存进程内。
5. 是否必须在真实操作前完成 4b？—— 当前答案：不强制；但同用户 broker 不是安全边界，敏感无人值守仍应等 4b。
6. **已定**：首个真实 operation 是只读 HTTPS `git.ls_remote`；禁止通用 shell、push、SSH、云/部署。
7. proof/签名是否在跨机使用前必须？
8. audit 失败是否阻断 broker？
9. archived/retired 设备与 placement 是否可用？
10. grant 续期/变更的 ID 策略（revoke + new ID vs revisioned compiler）。
11. service 是否永远只是目录，不做 grant 资源？

## 6. 测试与验收

- 保持 evaluator/writer/broker/ai-plan 现有单测；新增资源矩阵、allowed_devices、alias、archived、revision 漂移测试。
- writer：多进程 CAS/锁、损坏尾行、直接替换文件。
- broker：allow/deny/revoke/expiry/replay/timeout、secret sentinel 不泄露。
- 4b：不同账号 pipe DACL、AI 账号无法读文件、回滚拒绝。
- 每个阶段退出条件独立验收；CTest 是权威数量，文档不再写死 9/9、10/10。

## 7. 当前不做

- 不签发 live `grants.jsonl`；
- 不实现真实 broker 操作；
- 不做 4b/ACL；
- 不填 live `auth_key` 值；
- 不改凭证值。
