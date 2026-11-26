# CredLedger Grants 纯判定器（v1）

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 路径：`docs/design/access/CRED-GRANTS-EVALUATOR.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-GRANTS-EVALUATOR.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> 状态：2026-11-17 ｜ 已实现 + 合成测试 ｜ 只读、无副作用；live 待 维护者
> 设计来源：[CRED-GRANTS-v1.md](CRED-GRANTS-v1.md)
> 写路径：[CRED-GRANTS-WRITER.md](CRED-GRANTS-WRITER.md)（判定器本身仍只读）

## 1. 定位

`cred grant-check` 只回答“这份 grants 文件是否允许这个请求”，不写文件、不执行命令、不读取 credential secret。

已实现：

- 严格解析 `grants.jsonl`；
- issue/revoke 事件链校验；
- 单条 grant 的 subject/run/node/resource/action 完整匹配；
- 时间、authority epoch、closed constraints、A/离线租约；
- 默认拒绝、稳定 deny code、稳定退出码；
- AI `read_secret` 保守默认拒绝。

不在 evaluator 范围 / 后续：

- 写入口、单写者、锁、CAS：已由 [CRED-GRANTS-WRITER.md](CRED-GRANTS-WRITER.md) 实现，不在此判定器内；
- broker v0：已由 [CRED-BROKER-v0.md](CRED-BROKER-v0.md) 实现；mock + HTTPS `git.ls_remote` + B2 HMAC/run 校验；
- 独立 OS 账号、持久 run 状态、真实 revision 查询：未实现；
- 签名（`proof` 只校验形状，不验签）；
- Gitea 分发、签名快照、SQLite。

## 2. grant 文件

`--grants FILE` 由调用方指定；本轮不决定放夹内还是夹外。空文件是合法空规则集，判定时默认拒绝。

issue 示例（虚构 ID）：

```json
{"schema_version":1,"event_id":"ev-1","id":"grant-1","rev":1,"prev_event_id":null,"op":"issue","authority_id":"host-a","authority_epoch":1,"subject_type":"ai","subject_id":"ai-demo","run_id":"run-1","execution_node_id":"seoul-02","resource_type":"credential","resource_id":"cred-demo","actions":["read_metadata"],"constraints":{"online_required":true,"metadata_fields":["host","username"]},"issued_by":{"subject_type":"human","subject_id":"idn-player"},"issued_at":"2026-11-13T00:00:00Z","not_before":"2026-11-13T00:00:00Z","expires_at":"2026-11-14T00:00:00Z","state":"active","reason":"demo"}
```

revoke 是同一 `id` 的 `rev=2, op=revoke` 行：

- `event_id` 新值；
- `prev_event_id` 精确指向 issue 的 `event_id`；
- `state="revoked"`；
- 带 `revoked_at`、`revoked_by`、`revoke_reason`；
- 不可变字段必须与 issue 完全一致。

## 3. 严格 schema

`schema_version=1` 只接受设计文档 §2.2 字段；未知字段、未知 action、未知 constraint、错误类型 → 拒绝。

- `subject_type=human|ai`；AI 必须给 `run_id`。
- `resource_type=credential|device|app|game`。
- `execution_node_id/resource_id` 不允许 `*`。
- `actions` 非空、去重，闭集：
  `read_metadata|read_secret|use_credential|proxy_exec|modify_resource|modify_grant`。
- `constraints` 闭集：
  - `online_required`，默认 true；
  - `offline_ttl_seconds`，默认 0；`online_required=true` 时必须为 0；
  - `metadata_fields`，`read_metadata` 必须提供；
  - `operation_ids`，`proxy_exec`/`use_credential` 必须提供；
  - `models`，可选；请求的 `model` 必须精确匹配；
  - `environment` / `resource_revision` / `artifact_digest`。
- 时间严格 `YYYY-MM-DDTHH:MM:SSZ`；`expires_at` 必须晚于生效时间。
- `proof` 可选，形状 `{alg,key_id,signature}`；**不验签**。

## 4. 判定顺序

1. 校验 request（非法 → `usage`，退出 2）。
2. 找单条 grant 的 static match：
   authority、subject、run、node、resource、action 全部精确。
3. 对每个匹配 grant 依次检查：
   - revoke → `grant_revoked`；
   - 未生效 → `grant_not_yet_valid`；
   - 过期 → `grant_expired`；
   - authority epoch 不匹配 → `authority_epoch_mismatch`；
   - AI `read_secret` → `policy_ai_read_secret`；
   - `modify_grant` 非 human/非可信入口 → `policy_modify_grant`；
   - device/app 上的 `read_secret`/`use_credential` → `resource_action_denied`；
   - metadata/operation/environment/revision/artifact/online/offline 约束。
4. 任一完整匹配的 grant 通过 → allow；拒绝诊断不覆盖合法 allow。所有候选都拒绝时：
   - 以 authority、subject、Run、node、resource 完整匹配（暂不要求 action）寻找当前 grant。这里“当前”指未撤销、时间有效、authority epoch 相同。
   - 有当前 grant，但没有任何当前 grant 允许请求 action → `no_active_grant_for_action`，exit 13；关联其中最新签发的 grant/event。该诊断优先于旧的 revoked/expired action 匹配记录。
   - 有当前 action 匹配 grant 但 policy/operation/model 等约束拒绝 → 优先报告其拒绝；多条当前拒绝选最新 `issued_at`。
   - 没有当前 action 匹配 grant，且不满足上述 wrong-action 诊断条件 → 在 static match 的历史拒绝中选最新 `issued_at`，保留其撤销/时间/epoch 原因。同一签发时间取 store 中后遍历者；不按 deny code 固定优先级排序。
5. 没有 static match，且没有当前 wrong-action 诊断 → `default_deny`。可附最接近的同 authority/subject/resource 记录及 Run/node/action/operation 不匹配说明，但不能据此授权。
6. 多条 grant 不能拼接；必须由同一条 grant 满足所有条件。

## 5. 退出码

| exit | code 组 | 含义 |
|---|---|---|
| 0 | `allow` | 放行 |
| 2 | `usage` | 参数/请求错误 |
| 10 | `grants_unreadable` / `grants_invalid` | 文件不可读 / schema 错误 |
| 11 | `default_deny` | 没有完整匹配的 grant |
| 12 | `grant_revoked` / `grant_expired` / `grant_not_yet_valid` / `authority_epoch_mismatch` | 授权状态/epoch 拒绝 |
| 13 | `constraint_*` / `policy_*` / `resource_action_denied` / `no_active_grant_for_action` | 约束、策略或当前 grant 缺少请求 action |
| 14 | `chain_conflict` | 事件链冲突/分叉/缺前驱 |

## 6. CLI

```powershell
.\cred.exe grant-check --grants .\grants.jsonl `
  --authority-id host-a --authority-epoch 1 `
  --subject-type ai --subject-id ai-demo --run-id run-1 `
  --node seoul-02 --resource-type credential --resource-id cred-demo `
  --action read_metadata --metadata-fields host,username `
  --now 2026-11-13T12:00:00Z
```

输出：

```text
allow grant=grant-1 event=ev-1
```

拒绝示例：

```text
deny code=constraint_metadata_fields exit=13 message=metadata 字段不在白名单
```

`--json`：

```json
{"allow":true,"code":"allow","exit_code":0,"grant_id":"grant-1","event_id":"ev-1","message":"grant matched"}
```

其它参数：

- `--offline`：离线；配合 `--last-online-check`。
- `--operation-id`：`proxy_exec` / `use_credential` 的固定操作 ID。
- `--model`：可选；与 grant `constraints.models` 精确匹配。
- `--environment` / `--resource-revision` / `--artifact-digest`。
- `--trusted-management-entry`：仅对 `modify_grant` 生效。

## 7. AI 与敏感动作

- 默认：AI 不得 `read_secret`；只能 `read_metadata` 或固定 `proxy_exec`。
- 代码保留 `GrantPolicy.allow_ai_read_secret`，首版 CLI 不暴露放行参数。
- `modify_grant` 仅限 human + 可信管理入口。
- `metadata_fields` 只是字段白名单；broker 仍需拒绝真正的 secret 字段。
- 本轮不判断资源是否真实存在；调用方/执行层负责。

## 8. 测试

`tests/cred_grants_tests.cpp` 使用临时目录、虚构 ID、假时钟，覆盖：

- allow / default deny / 文件不可读 / 空文件；
- subject/run/node/resource/action 不匹配；
- revoke、重复 revoke、缺前驱、prev 错误、重复 event/id、issue/revoke 不一致、revoke 时间早于 issue；
- 未知字段/action/constraint、坏 JSON、坏时间、AI 缺 run、过期时间非法；
- 时间窗、authority epoch；
- metadata/operation/environment/revision/artifact；
- 在线/离线（599 秒 allow、600 秒 deny）、时钟回拨；
- AI `read_secret` 默认拒绝/策略放行；
- `modify_grant`；
- device/app 敏感动作；
- 多 grant 不拼接；
- 当前 use-only + 旧 revoked proxy 的 action 诊断、当前 operation 拒绝优先、顺序/签发时间变化与合法 allow 不变；
- reason/note 哨兵不出现在输出。

写路径另见 `tests/cred_grant_write_tests.cpp`；placements/audit 见 [CRED-PLACEMENTS-AUDIT.md](../data/CRED-PLACEMENTS-AUDIT.md)；本轮 Debug 构建及 `ctest --preset debug` 23/23 通过，审计 symlink 子用例 SKIP。合成通过不代表真实请求已验收。
