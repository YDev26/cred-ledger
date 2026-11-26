# 凭证台账 Schema v2

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 路径：`docs/design/data/CRED-SCHEMA-v2.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-SCHEMA-v2.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> 状态：**Phase 1 已实现**（2026-11-12）；本文件为 v2 规范。
> 本文件只定义字段与校验，不含任何凭证值。
> 上级设计：[CRED-DESIGN-v2.md](CRED-DESIGN-v2.md)

---

## 1. 范围与版本策略

### 1.1 文件清单

| 文件 | 作用 | 版本 |
|---|---|---|
| `creds/manifest.json` | 代际与文件清单 | 对象，`generation: 2` |
| `creds/identities.jsonl` | person / persona / service | `v: 2` |
| `creds/devices.jsonl` | 设备台账 | `v: 2` |
| `creds/apps.jsonl` | app 注册表 | `v: 2` |
| `creds/accounts.jsonl` | 账号绑定 | `v: 2` |
| `creds/index.jsonl` | credential 元数据 | `v: 2`，append 修订 |
| `creds/presence.jsonl` | 每机存在记录 | `v: 2`，append 修订 |

> 不再有 `history/index-history.jsonl`；历史就在各文件的修订行里。

### 1.2 版本与兼容规则（已定：现在硬升 v2）

1. **所有台账文件 `v: 2`**；不保留 additive v1 双语义。
2. 旧 `cred.exe` / `cred.py` 会拒绝 `v: 2`；迁移后必须使用新 binary。
3. 旧 binary 的失败方式：明确提示“需要升级到支持 schema v2 的版本”，不静默失败。
4. **值库** `~/.keys` Phase 1–3 仍 `v: 1`；Phase 4 加密门再升。
5. `kind` 仍保持七种；新语义放 `value_kind`，不新增 `kind` 枚举。
6. 新工具遇到 v1 台账时提示先运行 `cred migrate-v2 --apply`。

---

## 2. 新实体公共信封

`identities.jsonl` / `devices.jsonl` / `apps.jsonl` / `accounts.jsonl` 每行：

| 字段 | 类型 | 必填 | 规则 |
|---|---|---|---|
| `v` | int | 是 | `2` |
| `entity` | string | 是 | `identity` / `device` / `app` / `account`，必须与文件一致 |
| `id` | string | 是 | `^[a-z0-9][a-z0-9._-]*$`，≤64 |
| `rev` | int | 是 | 从 1 开始；每次修订 +1 |
| `op` | string | 是 | `create` / `update` / `archive` / `restore` |
| `state` | string | 是 | 实体状态枚举，见各表 |
| `created` | date | 是 | `YYYY-MM-DD`，不可变 |
| `updated` | date | 是 | `YYYY-MM-DD` |
| `updated_ts` | string | 是 | RFC3339 UTC，如 `2026-11-12T09:30:00Z`，用于合并 |
| `origin` | string | 否 | `manual` / `migrated-v1` / `bootstrap` |
| `note` | string | 否 | 单行，≤2000 字符 |

### ID 约定

- 设备：稳定机器名，`host-a` / `host-b` / `host-c` / `seoul` / `aliyun-gz`。
- 身份：`idn-`，如 `idn-player`、`idn-work`。
- App：`app-`，如 `app-github`。
- 账号：`acct-`，如 `acct-github-work`。
- 现有 credential id 不改名。

---

## 3. `identities.jsonl`

### 3.1 字段

| 字段 | 类型 | 必填 | 规则 |
|---|---|---|---|
| `kind` | string | 是 | `person` / `persona` / `service` |
| `label` | string | 是 | 人类可读名称 |
| `display` | string | 否 | 显示名 |
| `domain` | string | 是 | `personal` / `work` / `life` / `game` / `infra` / `public` / `other` |
| `owner_id` | string \| null | 是 | person 为 `null`；persona/service 指向 person/persona |
| `aliases` | string[] | 否 | 原账号字符串、数字 id、旧名；不含密 |
| `status` | string | 是 | `active` / `retired` / `archived` |

### 3.2 校验

- `kind=person` ⇒ `owner_id=null`。
- `kind=persona|service` ⇒ `owner_id` 必须存在且为 person/persona；链不得成环。
- `aliases` 可含大写/空格；`id` 不行。
- 归档身份不得再被新增 account 引用（warning）。

### 3.3 示例

```json
{"v":2,"entity":"identity","id":"idn-player","kind":"person","label":"维护者","display":"维护者","domain":"personal","owner_id":null,"aliases":[],"status":"active","created":"2026-11-11","updated":"2026-11-12","updated_ts":"2026-11-12T09:00:00Z","rev":1,"op":"create","origin":"migrated-v1","note":"根身份"}
{"v":2,"entity":"identity","id":"idn-work","kind":"persona","label":"工作","display":"YDev26","domain":"work","owner_id":"idn-player","aliases":["YDev26"],"status":"active","created":"2026-11-11","updated":"2026-11-12","updated_ts":"2026-11-12T09:00:00Z","rev":1,"op":"create","origin":"migrated-v1","note":"工作域发布身份"}
```

---

## 4. `devices.jsonl`

### 4.1 字段

| 字段 | 类型 | 必填 | 规则 |
|---|---|---|---|
| `label` | string | 是 | 人类可读设备名 |
| `os` | string | 是 | `windows` / `linux` / `macos` / `other` |
| `role` | string | 是 | `dev` / `publish` / `backup` / `server` / `linux-prior` / `retired` / `other` |
| `trust_zone` | string | 是 | `personal` / `work` / `public` / `infra` |
| `owner_id` | string | 是 | 必须是 person |
| `allowed_identity_ids` | string[] | 是 | 可为空；引用 identities |
| `aliases` | string[] | 否 | hostname、旧机器名、tailnet 名 |
| `address` | string \| null | 否 | 展示用地址；不含凭证 |
| `value_store` | object | 是 | `{kind, path, encryption}` |
| `policy` | object | 否 | 例如 `github_credentials: deny`、`publishing: none` |
| `hardware` | object | 否 | 可选指纹：`fingerprint_sha256` / `source` / `collected_at` / `confidence`；**非权威** |
| `status` | string | 是 | `active` / `retired` / `archived` |

### 4.2 校验

- `device.id` 必须是稳定机器名；`presence.machine` / `device_id` 必须能找到对应设备（过渡期 warning）。
- `owner_id` 必须是 person。
- `allowed_identity_ids` 必须存在；归档身份 warning。
- `value_store.path` 只是路径/指针，绝不存值；reader 不创建/校验该路径。
- `policy.github_credentials=deny` 是元数据；代码里的 D4 守卫仍是最终权威。
- `hardware` 可选，缺失合法；**只用于展示/审计/硬件复用提示**，不作主键、不用于鉴权/D4/关联查询。
- `hardware.fingerprint_sha256` 格式 `sha256:[0-9a-f]{64}`；**禁止存原始 SMBIOS UUID、MAC、磁盘序列号、MachineGuid**。
- `hardware.source`：`windows-smbios-uuid` / `linux-dmi-product-uuid` / `composite` / `unknown`；`confidence`：`high` / `medium` / `low`。
- 同一指纹出现在多个设备、或设备换 id：`doctor` 只报 `hardware-fingerprint-reuse` / `hardware-fingerprint-mismatch` warning；不自动合并/改名。

### 4.3 示例

```json
{"v":2,"entity":"device","id":"host-a","label":"台式","os":"windows","role":"dev","trust_zone":"personal","owner_id":"idn-player","allowed_identity_ids":["idn-personal","idn-gitea-player"],"aliases":["host-a"],"address":null,"value_store":{"kind":"keys-file","path":"~/.keys/host-a.json","encryption":"none"},"policy":{"github_credentials":"deny","publishing":"none"},"hardware":{"fingerprint_sha256":"sha256:<64 hex>","source":"windows-smbios-uuid","collected_at":"2026-11-12","confidence":"high"},"status":"active","created":"2026-11-11","updated":"2026-11-12","updated_ts":"2026-11-12T09:00:00Z","rev":1,"op":"create","origin":"migrated-v1","note":"D4：永不持有 GitHub 凭证"}
```

---

## 5. `apps.jsonl`

### 5.1 字段

| 字段 | 类型 | 必填 | 规则 |
|---|---|---|---|
| `label` | string | 是 | 产品名 |
| `category` | string | 是 | `code-host` / `cloud` / `social` / `game` / `mail` / `ai` / `infra` / `finance` / `other` |
| `domains` | string[] | 否 | **仅展示/搜索**，不是 helper 白名单 |
| `url` | string | 否 | 登录/管理 URL；不得内嵌凭证 |
| `account_model` | string | 是 | `single` / `multi` / `org` |
| `totp_supported` | bool | 否 | app 是否支持 TOTP |
| `status` | string | 是 | `active` / `retired` / `archived` |

### 5.2 关键约束

`domains[]` **不得**成为 D11 helper 白名单的数据源。白名单继续硬编码：

- `github.com`
- `192.0.2.14:3000`

### 5.3 示例

```json
{"v":2,"entity":"app","id":"app-github","label":"GitHub","category":"code-host","domains":["github.com","gist.github.com"],"url":"https://github.com","account_model":"multi","totp_supported":true,"status":"active","created":"2026-11-11","updated":"2026-11-12","updated_ts":"2026-11-12T09:00:00Z","rev":1,"op":"create","origin":"migrated-v1","note":"工作/生活账号共用 app，身份在 account 层区分"}
```

---

## 6. `accounts.jsonl`

### 6.1 字段

| 字段 | 类型 | 必填 | 规则 |
|---|---|---|---|
| `identity_id` | string | 是 | 引用 identity |
| `app_id` | string | 是 | 引用 app |
| `username` | string | 是 | 登录名；元数据，不是密码 |
| `display_name` | string | 否 | 人类标签 |
| `host` | string \| null | 否 | 主机/租户/实例 |
| `tenant` | string \| null | 否 | 组织/工作区 |
| `target_device_id` | string \| null | 否 | SSH/基础设施登录目标 |
| `purpose` | string | 否 | 例如 `work publish`、`backup` |
| `domain` | string | 是 | 同 identity 的 domain 枚举 |
| `status` | string | 是 | `active` / `disabled` / `retired` / `archived` |

### 6.2 校验

- `identity_id` / `app_id` 必须存在。
- `target_device_id` 若存在必须引用 device。
- 活跃账号 `(app_id, host, username)` 唯一；重复报 error。
- 不得在本文件写密码、OTP seed、恢复码。

### 6.3 示例

```json
{"v":2,"entity":"account","id":"acct-github-work","identity_id":"idn-work","app_id":"app-github","username":"YDev26","display_name":"YDev26 GitHub","host":"github.com","tenant":null,"target_device_id":null,"purpose":"work publish","domain":"work","status":"active","created":"2026-11-11","updated":"2026-11-12","updated_ts":"2026-11-12T09:00:00Z","rev":1,"op":"create","origin":"migrated-v1","note":"工作账号；PAT 与 SSH key 都是该登录的 credential"}
```

---

## 7. `index.jsonl`（credential）新增字段

保留全部现有字段与必填规则；新增以下**可选**字段：

| 字段 | 类型 | 规则 |
|---|---|---|
| `account_id` | string \| null | 引用 account；新行必填，迁移行可空 |
| `identity_id` | string \| null | 展示用；必须与 account 一致 |
| `app_id` | string \| null | 展示用；必须与 account 一致 |
| `value_kind` | string | `password` / `token` / `pat` / `sshkey` / `otp` / `recovery` / `cert` / `env` / `config` / `phrase` |
| `sensitivity` | string | `low` / `medium` / `high` / `irreplaceable`，默认 `medium` |
| `recovery` | string | `resettable` / `not-resettable` / `unknown`，默认 `unknown` |
| `state` | string | `active` / `archived` / `compromised`，默认 `active` |
| `rev` | int | 默认 1 |
| `updated` | date | 最近元数据修改日期 |
| `updated_ts` | string | RFC3339 UTC |
| `op` | string | `create` / `update` / `archive` / `restore` |
| `origin` | string | `manual` / `migrated-v1` / `bootstrap` |

### 7.1 字段规则

- `kind` 仍只能是：`token` / `pat` / `sshkey` / `password` / `env` / `config` / `phrase`。
- OTP seed 用 `kind:"password"` + `value_kind:"otp"`；恢复码用 `kind:"password"` + `value_kind:"recovery"`；证书用 `kind:"sshkey"` + `value_kind:"cert"`。
- `account` 保留为展示字符串；新行同时写 `account` 和 `account_id`。
- 每行 `v:2`；编辑通过 append 新修订行，读取取最高 `(rev, updated_ts)`。

### 7.2 示例

```json
{"v":2,"id":"gh-ydev26-pat","kind":"pat","account":"YDev26","account_id":"acct-github-work","identity_id":"idn-work","app_id":"app-github","host":"github.com","scope":"repo:ai-project-scaffolding-skills","perm":"contents:write","username":null,"created":"2026-11-11","expires":"2027-02-09","revoke":"GitHub → Settings → Developer settings → Personal access tokens → Revoke","note":"工作域发布用","value_kind":"pat","sensitivity":"high","recovery":"resettable","state":"active","rev":2,"updated":"2026-11-12","updated_ts":"2026-11-12T09:00:00Z","op":"update","origin":"migrated-v1"}
```

---

## 8. `presence.jsonl` 新增字段

保留现有字段与“最后一行生效”；新增**可选**字段：

| 字段 | 类型 | 规则 |
|---|---|---|
| `device_id` | string | 新行必填；必须等于 `machine`，且引用 device |
| `store_kind` | string | `keys-file` / `external-file` / `wincred` / `pointer` / `none` |
| `stores` | object[] | 多副本：`{kind, path, state, note}`；`store` 仍是主指针 |
| `credential_rev` | int | 对应 credential 的 rev，用于 stale 检查 |
| `updated_ts` | string | RFC3339 UTC |
| `rev` | int | 该 `(id, device)` 的修订号 |

### 8.1 约束

- `state` 仍只能是 `present` / `removed`。
- 每行 `v:2`；`device_id` 必填且等于 `machine`。
- 不得在 `store` / `stores[].path` / `note` 中写值。
- 迁移时把现有 10 条 presence 写成 v2 规范行（`rev:1`，`device_id = machine`）；之后编辑只 append。

### 8.2 示例

```json
{"v":2,"id":"gitea-host-a-push","machine":"host-a","device_id":"host-a","state":"present","store":"~/.config/gitea/token.txt","store_kind":"external-file","stores":[{"kind":"external-file","path":"~/.config/gitea/token.txt","state":"present"},{"kind":"keys-file","path":"~/.keys/host-a.json#gitea-host-a-push","state":"present"}],"credential_rev":2,"updated":"2026-11-12","updated_ts":"2026-11-12T09:00:00Z","rev":3,"note":"外部 600 文件 + 本机值库"}
```

---

## 9. `creds/manifest.json`

```json
{"generation":2,"created":"2026-11-12","updated":"2026-11-12","row_schema":{"index":2,"presence":2,"entities":2},"files":{"identities":"identities.jsonl","devices":"devices.jsonl","apps":"apps.jsonl","accounts":"accounts.jsonl","credentials":"index.jsonl","presence":"presence.jsonl"},"min_tool":"0.4.0","notes":"schema v2: all ledger files use v=2 and append revisions; old binaries must upgrade"}
```

- manifest 缺失或台账仍是 `v:1` 时，新工具提示先运行 `cred migrate-v2 --apply`，不进入双读写 legacy 模式。
- manifest 不是安全边界，只是代际声明。

---

## 10. 校验规则汇总

### 10.1 结构

1. 公共信封字段齐全；`entity` 与文件一致；`v=2`。
2. `id` slug、≤64；每个 id 有且只有一个“当前修订”（最高 `rev`）。
3. `rev >= 1`；`op` / `state` 枚举精确匹配。
4. 日期严格 `YYYY-MM-DD`；`updated_ts` 为 RFC3339 UTC。
5. 单行、UTF-8 无 BOM、LF、无 NUL。

### 10.2 引用完整性

- account → identity / app / target_device。
- credential → account（若存在）。
- presence → credential / device。
- device → owner（person）/ allowed identities。
- identity → owner（person/persona，无环）。
- 归档实体被引用：warning。

### 10.3 修订与唯一性

- 每个 id 只有一个当前修订：按 `(rev, updated_ts, 行号)` 取最大。
- 同 id 的多行是合法修订，不再报 `duplicate-id`。
- 同 `(id, rev, updated_ts)` 不同内容：`revision-conflict` error。
- 活跃 account `(app_id, host, username)` 唯一。
- `(credential id, device_id)` 在 presence 中同样按最高 `rev` 生效。

### 10.4 禁止字段（递归）

`value`、`secret`、`password`、`token`、`ciphertext`、`private_key`、`credential`、`blob`、`passphrase`、`otp_secret`、`totp_secret`、`seed`、`mnemonic`、`recovery_code`。

- `value_kind` 允许；它是类型标签。
- 命中即 error，消息里不回显命中内容。

### 10.5 内容扫描

复用 pre-commit 规则：私钥块、`ghp_`、`github_pat_`、`AKIA`、`xox*`、`sk-ant-`、`AIza`、URL userinfo、`password=`。

- 只报规则名 + file:line。
- 不打印命中文本。

### 10.6 D4 / 设备

D4 限制的是**台式持有/服务 GitHub 凭证**，不是“台账不能记录 GitHub 账号”：

- error：`host-a` 的 presence 指向 GitHub credential；
- error：`host-a` 的值库存在 GitHub credential 的值；
- error：`host-a` 上 `set` / `exec` / `git-credential` 服务 GitHub host；
- error：`host-a` 上有 GitHub remote（沿用现有 doctor 检查）；
- 允许：`acct-github-work` 等账号元数据存在于台账（它们描述账号，不代表台式持有值）。

`devices.policy.github_credentials=deny` 是纵深防御；代码硬守卫是最终权威。
本机机器名不在 `devices.jsonl`：`device-unregistered` warning；不自动建行。

### 10.7 修订

- 同 `(id, rev, updated_ts)` 不同内容：`revision-conflict` error。
- `credential_rev` 小于 credential 当前 rev：`stale-presence` warning。
- 归档引用：warning。

---

## 11. 编辑与合并语义

| 文件 | 写法 | 读取 |
|---|---|---|
| identities/devices/apps/accounts | 每次修改 append 新行，`rev+1` | 按 id 取最大 `(rev, updated_ts, 行号)` |
| `index.jsonl` | 每次修改 append 新行，`rev+1` | 按 id 取最大 `(rev, updated_ts, 行号)` |
| `presence.jsonl` | 每次修改 append 新行，`rev+1` | 按 `(id, device)` 取最大 `(rev, updated_ts, 行号)` |
| 值库 | 本机原子重写 | 按 credential id |

### 11.1 冲突处理

- 不静默选边；`doctor` 报 `revision-conflict`，GUI 显示 banner。
- 解决方式：写一条 `rev = max(rev)+1` 的修订行。
- 不使用全局计数器，避免无谓冲突。

### 11.2 写入流程

1. 读取当前修订，确定 `rev+1` 与 `updated_ts`。
2. 以 `std::ios::app` 追加一行，flush/fsync（Windows 用 `FlushFileBuffers`）。
3. 写入失败时，文件尾部可能留下半行；读取器跳过无法解析的尾行并报 warning，不阻塞其他记录。
4. 不原地修改、不生成额外 history 文件。

### 11.3 归档

- 实体：append `op: archive` + `state: archived`（`rev+1`）。
- credential：append `op: archive` + `state: archived`（`rev+1`）。
- presence：append `state: removed`（`rev+1`）。
- 不物理删除。

### 11.4 Compaction（Phase 2 之后）

- 把同一 id 的多行压成一行“当前修订”，`rev` 继续递增。
- compaction 是一次受控重写：temp + replace，保留备份，必须人工确认。
- compaction 不改变读取结果，只是缩小文件。

---

## 12. 迁移映射（v1 → v2）

### 12.1 身份（6 条）

| id | kind | owner | aliases | 说明 |
|---|---|---|---|---|
| `idn-player` | person | null | — | 本人 |
| `idn-personal` | persona | `idn-player` | `PlayerYonyar` | 个人域 |
| `idn-work` | persona | `idn-player` | `YDev26` | 工作域 |
| `idn-anonymous` | persona | `idn-player` | `404Player` (canonical), `player404` | 匿名/生活 |
| `idn-gitea-player` | service | `idn-player` | `player` | Gitea 服务登录 |
| `idn-ubuntu` | service | `idn-player` | `ubuntu` | Seoul 登录 |

### 12.2 设备（5 条）

`host-a`、`host-b`、`host-c`、`seoul`、`aliyun-gz`。字段见 §4 与设计文档 §5.4。

### 12.3 App（3 条）

`app-github`、`app-gitea`、`app-ssh`。

### 12.4 Account（8 条）

| account | identity | app | username | host / target |
|---|---|---|---|---|
| `acct-gitea-player` | `idn-gitea-player` | `app-gitea` | `player` | `192.0.2.14:3000` |
| `acct-github-personal` | `idn-personal` | `app-github` | `PlayerYonyar` | `github.com` |
| `acct-github-work` | `idn-work` | `app-github` | `YDev26` | `github.com` |
| `acct-github-anonymous` | `idn-anonymous` | `app-github` | `404Player` | `github.com` |
| `acct-ssh-seoul-ubuntu` | `idn-ubuntu` | `app-ssh` | `ubuntu` | target `seoul` |
| `acct-ssh-host-c-player` | `idn-player` | `app-ssh` | `player` | target `host-c` |
| `acct-ssh-host-b-player` | `idn-player` | `app-ssh` | `player` | target `host-b` |
| `acct-ssh-aliyun-gz-unknown` | `idn-player` | `app-ssh` | `unknown` | target `aliyun-gz` |

> SSH key 与 PAT 若属于同一登录，共用同一个 account；它们是不同的 credential 行。这是“一个 account = 一个登录绑定”的直接结果。
> Phase 0 计划中的 `acct-github-personal-ssh` / `acct-github-work-ssh` 是示意名；按上述规则，PAT 与 SSH key 共用 `acct-github-personal` / `acct-github-work`。

### 12.5 Credential → Account（11 条）

| credential | account |
|---|---|
| `gitea-host-a-push` | `acct-gitea-player` |
| `gitea-host-a-gcm` | `acct-gitea-player` |
| `gitea-host-a-oauth-refresh` | `acct-gitea-player` |
| `gh-ydev26-pat` | `acct-github-work` |
| `gh-player404-pat` | `acct-github-anonymous` |
| `ssh-github-playeryonyar` | `acct-github-personal` |
| `ssh-github-ydev26` | `acct-github-work` |
| `ssh-seoul` | `acct-ssh-seoul-ubuntu` |
| `ssh-host-c` | `acct-ssh-host-c-player` |
| `ssh-host-b` | `acct-ssh-host-b-player` |
| `aliyun-pem` | `acct-ssh-aliyun-gz-unknown` |

### 12.6 Presence（10 条）

迁移时把现有 10 条 presence 写成 `v:2` 规范行（`rev:1`）：

- `device_id := machine`；
- `store_kind`：含 `wincredmgr:` → `wincred`；`keys:` → `keys-file`；`-` → `none`；其余路径 → `external-file`；
- `credential_rev` 写当前 credential 的 rev（迁移后为 1）。

### 12.7 迁移命令（设计）

```text
cred migrate-v2 --dry-run
cred migrate-v2 --apply
cred migrate-v2 --report <path>
```

- `--dry-run` 只打印计划、行数、映射表，不写文件。
- `--apply` 写新实体文件、把所有台账重写为 `v:2` 规范行、创建 manifest；不碰值库。
- `--report` 只写元数据报告，不含值。
- 幂等：重复 apply 不产生重复行（已有 v2 规范行时跳过）。
- 迁移前先在 `host-a` 构建支持 v2 的新 binary；迁移后 host-b/host-c 拉取并重编。

---

## 13. 版本切换与回滚

### 13.1 旧 binary

- 旧 `cred.exe` / `cred.py` 看到 `v:2` 会拒绝；必须打印明确提示：“需要升级到支持 schema v2 的版本”。
- 不静默失败、不回退读 v1、不写坏文件。
- 旧 binary 不读值库，因此台账切换不影响 `~/.keys`。

### 13.2 新 binary 遇到 v1

- 不进入双读写 legacy 模式。
- 提示先运行 `cred migrate-v2 --apply`；迁移前不提供编辑。
- `doctor` 报 `schema-v1-detected`，并给出迁移命令。

### 13.3 切换顺序

1. 在 `host-a` 构建支持 v2 的新 binary；
2. 备份 `creds/` 到 `hermes/trash/<date>/creds-v1/`；
3. `cred migrate-v2 --dry-run` 检查映射；
4. `cred migrate-v2 --apply`；
5. 用新 binary 跑 `doctor`/测试；
6. review 并提交；
7. host-b/host-c 拉取后重编，再使用。

### 13.4 回滚

- 迁移单独 commit：`git revert <migration-commit>`。
- 删除新实体文件；恢复 v1 台账。
- 旧版本重新构建后即可使用。
- `~/.keys` 与所有值未动，无需值回滚。

---

## 14. 示例校验

- 本文所有 JSON 示例均为单行、UTF-8、无值。
- Phase 1 实现后，用 `nlohmann/json` 解析示例并跑 schema 测试。
- 示例中的用户名/主机是元数据，不是秘密。
