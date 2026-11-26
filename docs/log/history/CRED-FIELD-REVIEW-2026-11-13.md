# 凭证夹字段必要性审查（2026-11-13）

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

> 范围：当前工作副本 `creds/` 的 7 个契约文件和对应 JSONL。
> 本文只记录字段名、用途、出现次数和契约规则；**不记录任何字段值**。
> 本轮结论只用于评审、`note` 接入和 RF 字段调整，不删除/裁剪任何现有字段。

## 1. 结论摘要

- 7 个契约文件：`RF.jsonl`、`identities.jsonl`、`devices.jsonl`、`apps.jsonl`、`accounts.jsonl`、`index.jsonl`、`presence.jsonl`。
- 契约层真正必需的是：文件身份、key、显示字段、秘密字段和修订字段；其余是展示/适配元数据。
- `note` 不是新造字段：`docs/CRED-SCHEMA-v2.md` 已把它定义为可选、单行、≤2000 字符；旧 CLI/entity/credential/presence 解析器已认识 `note`。
- `note` 已存在于 5 个文件的数据里（身份/设备/应用/凭证/存在），但从来没有进入任何 `display_fields`，所以新凭证夹 GUI 一直看不到。
- 本轮把 `note` 加到全部 7 个契约的 `display_fields` 末尾；不 backfill、不迁移、不改 secret。
- RF 的 `Home2` 已按 维护者 要求重命名为 `Key2`，仍保留为 secret；实际 `RF.jsonl` 已做带备份的键名重写。
- RF 新增三个普通可选字段：`purpose`（作用）、`write_source`（写入来源）、`permission`（权限）。旧行没有值，编辑后才写入。
- 其余字段保留。可能冗余的字段列在第 5 节，作为后续独立迁移/裁剪的输入。

## 2. 契约字段必要性

| 契约字段 | 必要性 | 说明 |
|---|---|---|
| `v` / `kind` | 必需 | 契约版本与类型；当前固定 `1` / `ui-contract`。 |
| `file` | 必需 | 直接子 `.jsonl` 文件名；不允许路径分隔符/`..`。 |
| `label` | 必需 | 人类可读标签；tab 仍以实际文件名为主。 |
| `identity` | 必需 | 逻辑身份标签；不是行内的 `entity`。 |
| `key_fields` | 必需 | 追加修订的分组 key；每行必须非空。 |
| `display_fields` | 必需 | 表格、详情、搜索、历史、新增/编辑表单的唯一字段来源。 |
| `secret_fields` | 必需 | `display_fields` 子集；控制掩码/显示/复制。 |
| `account_field` | 可选 | 某些文件要求非空（RF 用）。 |
| `platform_field` | 可选 | 某些文件要求非空（RF 用）。 |
| `time_field` | 可选 | 数字 epoch 按运行机器本地时间展示（标 UTC±偏移）；存储仍 UTC。 |
| `rev_field` / `updated_ts_field` / `op_field` / `state_field` | 可选 | 默认 `rev` / `updated_ts` / `op` / `state`。 |
| `auth` 对象 | 预留 | `host_field` / `username_field` / `secret_field` / `ssh_key_field`；本版不调用。 |

关键点：新 GUI 不读取行内“未列入 `display_fields`”的字段作为界面列；这些字段仍保留在 JSONL 和历史/原始文本中，但不会出现在表格、详情、搜索或编辑表单里。新增/编辑只提交 `display_fields` 里的字段（编辑时未知字段会从当前对象原样保留）。

## 3. 逐文件字段

统计口径：当前工作副本的物理 JSONL 行；`note` 为行内字段出现次数。只列字段名，不列值。

### 3.1 `RF.jsonl`

| 项目 | 内容 |
|---|---|
| key | `UserName` + `platform` |
| 显示字段（本轮） | `UserName`, `User`, `User_ID`, `Label`, `World`, `Key2`, `platform`, `purpose`, `write_source`, `permission`, `Time`, `note` |
| 秘密字段 | `User`, `User_ID`, `Key2` |
| `note` | 数据中 0/5；本轮加入 `display_fields` |
| `Home2` | 已重命名为 `Key2`；5/5 行原值保留，文件已备份后重写 |
| 新增字段 | `purpose` / `write_source` / `permission` 暂无数据，编辑后写入 |
| 其他行字段 | `rev`, `op`, `state`, `updated_ts`（仅部分行） |
| 缺口 | 无 `v`/`entity`/`id`/`created`/`updated`/`origin`；属于 legacy 文件，已被 `.gitignore` 排除 |

结论：RF 的既有域字段保留；`Home2` 已改名为 `Key2`（仍为 secret）；`Label`/`World` 语义仍需 维护者 确认。RF 不必为 `note` 或新字段做迁移。

### 3.2 `identities.jsonl`

- key：`id`；行数 6；secret：无。
- 已显示：`id`, `kind`, `label`, `domain`, `owner_id`, `status`, `rev`, `updated_ts`。
- 数据中另有：`display`, `aliases`, `created`, `updated`, `origin`, `state`, `op`, `v`, `entity`, `note`。
- `note`：6/6 行已有；本轮加入 `display_fields`。

### 3.3 `devices.jsonl`

- key：`id`；行数 5；secret：无。
- 已显示：`id`, `os`, `role`, `trust_zone`, `owner_id`, `status`, `value_store`, `rev`, `updated_ts`。
- 数据中另有：`label`, `allowed_identity_ids`, `aliases`, `address`, `policy`, `created`, `updated`, `origin`, `state`, `op`, `v`, `entity`, `note`。
- `note`：5/5 行已有。
- 观察：`label` 是设备的人类可读名，但当前不在 `display_fields`；是否补显示留待后续确认。

### 3.4 `apps.jsonl`

- key：`id`；行数 3；secret：无。
- 已显示：`id`, `label`, `category`, `account_model`, `totp_supported`, `status`, `rev`, `updated_ts`。
- 数据中另有：`domains`, `url`, `created`, `updated`, `origin`, `state`, `op`, `v`, `entity`, `note`。
- `note`：3/3 行已有。

### 3.5 `accounts.jsonl`

- key：`id`；行数 8；secret：无。
- 已显示：`id`, `identity_id`, `app_id`, `username`, `host`, `target_device_id`, `purpose`, `status`, `rev`, `updated_ts`。
- 数据中另有：`domain`, `created`, `updated`, `origin`, `state`, `op`, `v`, `entity`。
- `note`：0/8；本轮加入 `display_fields`，有值后再显示列。
- 文档中的 `display_name` / `tenant` 当前数据未使用。

### 3.6 `index.jsonl`

- key：`id`；行数 11；secret：无。
- 已显示：`id`, `kind`, `account`, `host`, `expires`, `state`, `rev`, `updated_ts`。
- 数据中另有：`account_id`, `identity_id`, `app_id`, `username`, `scope`, `perm`, `env`, `revoke`, `value_kind`, `sensitivity`, `recovery`, `created`, `updated`, `origin`, `op`, `v`, `note`。
- `note`：11/11 行已有；schema 示例也使用 `note`，但旧 schema 表格未单列；解析器已接受。
- 观察：`expires` 当前全为 null，按现有“全空列隐藏”规则不会显示。

### 3.7 `presence.jsonl`

- key：`id` + `device_id`；行数 10；secret：无。
- 已显示：`id`, `machine`, `device_id`, `state`, `store`, `rev`, `updated_ts`。
- 数据中另有：`store_kind`, `stores`, `credential_rev`, `updated`, `note`。
- `note`：10/10 行已有。
- 观察：`presence` 使用较轻的 envelope，按设计没有 `entity`/`op`/`created`/`origin`。

## 4. 公共 envelope

| 字段 | 作用 | 现状 |
|---|---|---|
| `v` | 行 schema 版本 | 实体/凭证为 2；RF 旧行缺失。 |
| `entity` | 行实体类型 | 四个实体文件有；凭证/presence 按设计没有。 |
| `id` | 稳定记录 id | 实体/凭证/presence 必需；RF 无。 |
| `rev` | 修订号 | 追加修订必需；RF 部分行缺失时按 1。 |
| `op` | `create/update/archive/restore/delete` | 追加操作；presence 当前以 state 为主。 |
| `state` | 域状态（active/archived/...） | 与 `op` 有交集，但承载不同语义。 |
| `created` / `updated` | 日期 | 人类可读；RF 无。 |
| `updated_ts` | 合并用 RFC3339 时间 | 推荐所有新行写。 |
| `origin` | 来源（manual/migrated-v1/bootstrap） | 低使用率，但保留审计价值。 |
| `note` | 可选的自由文本备注 | 已有 canonical 定义；不得放凭证值。 |

## 5. 可能冗余 / 待定（仅报告，不裁剪）

| 项目 | 观察 | 本轮建议 |
|---|---|---|
| `account` vs `account_id` | 前者是展示字符串，后者是引用；新行两者都写。 | 保留；后续可考虑只显示一个。 |
| `identity_id` / `app_id` | 从 account 反规范化到 credential，需保持一致。 | 保留；便于独立检索。 |
| `machine` vs `device_id`（presence） | 语义重叠，代码要求一致。 | 保留；复合 key 依赖。 |
| `store` vs `stores[]` | 单主副本与多副本并存。 | 保留；多机/多副本需要。 |
| `state` vs `status` | 不同文件使用不同状态字段名。 | 保留；统一枚举是独立迁移。 |
| `updated` vs `updated_ts` | 日期与时间戳重复。 | 保留；前者便于人读。 |
| `v` vs `record_type` | RF 迁移时 `record_type` 与契约 identity 有重叠。 | 保留；行级自描述有用。 |
| `backup` / `display_name` / `tenant` / `hardware` | 代码或文档提到，当前数据未用或极少用。 | 不删；仅标记为可选。 |
| `expires` | 11 条凭证全为 null。 | 保留；过期提醒需要。 |
| RF `Label` / `World` / `Key2` | `Label`/`World` 语义待确认；`Key2` 由 `Home2` 改名，仍为 secret。 | 保留；`Key2` 已改名。 |
| RF `purpose` / `write_source` / `permission` | 本轮新增的补充字段；旧行暂无值。 | 保留，编辑后写入。 |

## 6. `note` 字段定义

- JSON 键：`note`（ASCII），不是 `备注`/`注释` 中文键。
- 类型：字符串；可选；建议单行、≤2000 字符（沿用 `CRED-SCHEMA-v2.md`）。
- 不是 key，不参与分组；不是 secret，不掩码；不会被禁止字段规则拦截。
- 不得写入凭证值、token、密码、恢复码等；它只是记录级备注。
- 加入 `display_fields` 后自动获得：表格列、详情行、搜索匹配、历史列、新增/编辑输入框。
- 没有值的行保持合法；全部行都没有 note 时，列按现有规则隐藏。
- 本轮不做 backfill，不运行 `folder-migrate`：该命令会改写 envelope 并把 key 改为 `id`，不是补 note 的工具。

## 6.1 RF 本轮字段调整

| 中文含义 | JSON 键 | 类型/状态 | 说明 |
|---|---|---|---|
| 第二密钥 | `Key2` | secret；由 `Home2` 改名 | 旧值保留；契约和实际数据均已改名。 |
| 作用 | `purpose` | 普通可选字符串 | 记录该条目的用途/角色。 |
| 写入来源 | `write_source` | 普通可选字符串 | 记录该值是手工写入、导入还是脚本写入；不得放值本身。 |
| 权限 | `permission` | 普通可选字符串 | 记录权限范围/级别；不得放 token/密码。 |

`note` 仍是独立的通用备注字段；这四个字段都不参与 key，不改变 RF 分组。

## 7. 后续建议

1. 需要中文表头时，给契约增加 `field_labels`（如 `{"note":"备注"}`），不要改 JSON 键。
2. 需要显示更多已有字段时，逐项确认后再加入 `display_fields`，例如 `aliases`、`devices.label`、`accounts.domain`、`index.account_id`。
3. 若确认某字段冗余，另开“字段裁剪/迁移”任务，先做 dry-run + 备份，再改历史行。
4. `note` 的长度/换行校验目前是文档规则；如需强制，在新增/编辑与迁移层统一加校验。
