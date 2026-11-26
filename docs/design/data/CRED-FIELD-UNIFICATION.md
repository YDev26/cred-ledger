# 凭证夹字段统一报告（2026-11-13）

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 路径：`docs/design/data/CRED-FIELD-UNIFICATION.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-FIELD-UNIFICATION.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> 只列字段名/结构，不含任何值。RF 已由 维护者 删除，不再出现在 live。

## 1. 当前字段数（live）

| 文件 | 字段数 | 说明 |
|---|---:|---|
| Game.jsonl | 51 | 游戏账号；含 core 11 + 大量可选元数据 |
| identities.jsonl | 17 | 实体 |
| devices.jsonl | 21 | 实体 |
| apps.jsonl | 17 | 实体 |
| accounts.jsonl | 18 | 实体 |
| index.jsonl | 26 | 凭证元数据 |
| presence.jsonl | 18 | 设备×凭证 |

core 11：`v, entity, id, rev, op, state, created, updated, updated_ts, origin, note`。

## 2. 统一目标：25 个扁平字段 + `meta`

| # | 字段 | 作用 | secret |
|---|---|---|---|
| 1 | `id` | 稳定句柄 | 否 |
| 2 | `entity` | identity/device/app/account/credential/game/presence | 否 |
| 3 | `kind` | token/pat/sshkey/password/game-account… | 否 |
| 4 | `name` | 显示名；原 `label`/`display`/`display_name` | 否 |
| 5 | `service` | 发行/运营/游戏名；原 `game`/`app`/`service` | 否 |
| 6 | `host` | 目标主机/URL；游戏可空 | 否 |
| 7 | `username` | 登录名；原 `login`/`UserName`/`username` | 否 |
| 8 | `secret` | 主秘密（密码/token/key） | **是** |
| 9 | `state` | active/archived/retired/suspended | 否 |
| 10 | `tags` | 自由标签；原 `domain/category/role/purpose` 等可并入 | 否 |
| 11 | `note` | 备注 | 否 |
| 12 | `expires` | 到期 | 否 |
| 13 | `last_used_at` | 最近使用/登录；原 `last_login` | 否 |
| 14 | `rev` | 修订 | 否 |
| 15 | `op` | create/update/archive/restore/delete | 否 |
| 16 | `created` | 记录创建日期 | 否 |
| 17 | `updated_ts` | 最后修改 RFC3339（自动） | 否 |
| 18 | `origin` | manual/imported/scripted/bootstrap/migrated-v1 | 否 |
| 19 | `platform` | 运行平台/OS | 否 |
| 20 | `launcher` | 启动器 | 否 |
| 21 | `pin` | 二级密码/PIN | **是** |
| 22 | `otp_key` | TOTP/HOTP seed | **是** |
| 23 | `product_key` | 产品/激活密钥 | **是** |
| 24 | `recovery_email` | 恢复邮箱 | **是** |
| 25 | `recovery_phone` | 恢复手机 | **是** |

`meta`：一个自由对象，放不进核心字段的可选信息；不占表格列，AI/raw 可读。

## 3. Game 51 → 25 + meta

### 保留/改名

| 旧字段 | 新字段 |
|---|---|
| `login` | `username` |
| `display_name` | `name` |
| `game` | `service` |
| `last_login` | `last_used_at` |
| `pw` | `secret` |
| `platform` | `platform` |
| `launcher` | `launcher` |
| `pin` | `pin` |
| `otp_key` | `otp_key` |
| `product_key` | `product_key` |
| `recovery_email` | `recovery_email` |
| `recovery_phone` | `recovery_phone` |
| core 11 | 不变（`updated` 不再写） |

### 放入 `meta`

`store`、`account_kind`、`owned_games`、`uid`、`region`、`server`、`account_created`、`linked_accounts`、`login_kind`、`otp_type`、`otp_issuer`、`otp_account`、`recovery_codes_count`、`security_questions`、`ownership`、`edition`、`dlc`、`anti_cheat`、`subscription`、`cross_save`、`risk`、`security_state`、`purpose`、`id` 之外的旧辅助字段。

### 删除（RF legacy 已不需要）

`pw2`、`key2`、`updated`。

> 结果：51 → 25 个扁平字段 + `meta` 中约 20 个可选键。表格只显示非空、非 secret、非技术字段；Game 实际列数会远小于 51。

## 4. 其他文件映射建议

### identities（17 → 核心 + meta）

- 保留/改名：`id`、`entity=identity`、`kind`、`name`（`label`/`display`）、`state`、`note`、core。
- `domain`/`aliases`/`owner_id` → `tags` 或 `meta`。
- `created/updated/updated_ts/rev/op/origin` 保留 core；`updated` 停写。

### devices（21 → 核心 + meta）

- 保留：`id`、`entity=device`、`name`（`label`）、`platform`（`os`）、`state`、`note`、core。
- `role`/`trust_zone`/`owner_id`/`allowed_identity_ids`/`aliases`/`address`/`value_store`/`policy`/`hardware` → `tags`/`meta`。

### apps（17 → 核心 + meta）

- 保留：`id`、`entity=app`、`name`（`label`）、`kind`（`category`）、`state`、`note`、core。
- `domains`/`url`/`account_model`/`totp_supported` → `tags`/`meta`。

### accounts（18 → 核心 + meta）

- 保留：`id`、`entity=account`、`host`、`username`、`state`、`note`、core。
- `identity_id`/`app_id`/`target_device_id`/`purpose`/`domain`/`display_name` → `tags`/`meta`（`display_name`→`name`）。

### index（26 → 核心 + meta）

- 保留：`id`、`entity=credential`、`kind`、`host`、`username`、`state`、`expires`、`note`、core。
- `account`/`account_id`/`identity_id`/`app_id`/`scope`/`perm`/`env`/`revoke`/`value_kind`/`sensitivity`/`recovery` → `meta`。
- `updated` 停写；`expires` 保留。

### presence（18 → 核心 + meta）

- 保留：`id`、`entity=presence`、`state`、`note`、core。
- `machine`/`device_id`/`store`/`store_kind`/`stores`/`credential_rev`/`presence_state` → `meta`。
- 若提取器需要设备绑定，在 `auth` 中映射 `meta.device_id` 或保留 `host`。

## 5. 契约（最小）

契约只保留：

- `file`, `label`, `identity`
- `key_fields`
- `secret_fields`（扁平 25 中的 secret 名）
- `readonly_fields`
- `field_labels`
- `auth`（host/username/secret/ssh_key 字段映射）
- 可选 rev/updated/op/state 字段覆盖

删除：`display_fields`、`edit_fields`、`detail_fields`、`account_field`、`platform_field`、`time_field`。

GUI 字段从 JSONL 首次出现顺序推导；表格隐藏空字段、secret、`v/entity/op/origin`。

## 6. 迁移与风险

- 迁移前 live 快照 + SHA256SUMS；Game 5 行含真实 secret，必须逐行校验存在/长度，不输出值。
- 重命名/删除字段：`login→username`、`display_name→name`、`game→service`、`last_login→last_used_at`、`pw→secret`；`pw2/key2/updated` 删除。
- 其余可选字段进 `meta`，保留原 JSON 类型（数组/对象不转字符串）。
- 其他六个文件按第 4 节映射；`updated` 停写。
- 迁移后更新契约、docs、Game 空壳；RF 已删除，不恢复。
- 先报告/评审，再对 live apply；迁移失败整文件回滚。
