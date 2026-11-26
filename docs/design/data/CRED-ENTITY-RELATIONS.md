# 实体关系：所有权链与服务/应用/凭证引用链

> 路径：`docs/design/data/CRED-ENTITY-RELATIONS.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-ENTITY-RELATIONS.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> 更新：2026-11-14 ｜ 适用于 v3 folder
> 目的：固定 person → account → service → domain/device 的所有权链，以及 service/app/credential/placement 的引用链。
> 相关：[数据模型 v3](CRED-DATA-MODEL-v3.md) · [实体内联密码字段](CRED-ENTITY-SECRETS.md) · [用户说明书](../../manuals/CRED-USER-MANUAL.md)

## 1. 两条链不要混

### 1.1 所有权/权限链（人是根）

```text
identities（人 / persona）
  ├─ apps（应用账号）             owner_identity_id
  ├─ devices（设备 / 域）          owner_identity_id
  └─ credentials（凭证）           owner_identity_id / identity_id
```

- 管理/权限所有者始终是人（person/persona）；
- `apps`、`devices`、`credentials` 都可以用 `owner_identity_id` 指向 `identities.id`；
- `credentials.identity_id` 表示这条凭证以哪个身份活动；
- 人不是服务的子对象，服务也不拥有人的账号。

### 1.2 引用/目录链（服务是定义）

```text
services（服务目录：GitHub、Gitea、SSH、Steam、微信...）
  ↑ service_id
apps（应用账号：404Player@GitHub、我的微信、Steam 小号...）
  ↑ app_id（可选）
credentials（API token / SSH / 机器凭证）
  ↓ placements
devices（具体机器 / 云主机 / 域）
```

- `services` 是服务定义/目录，不是人的上级；
- `apps.service_id → services.id`；
- `credentials.service_id → services.id`（服务级凭证）；
- `credentials.app_id → apps.id`（可选，账号专属凭证）；
- `placements.credential_id → credentials.id`，`placements.device_id → devices.id`；
- 具体域/端点放 `services.network`、`devices.network`，不另造“域”主键。

## 2. 字段矩阵

| 文件 | 所有权字段 | 引用字段 | 秘密/认证字段 | 说明 |
| --- | --- | --- | --- | --- |
| `identities.jsonl` | — | `owner_id`（persona → person） | `secret`、`auth_key` | 人或 persona |
| `services.jsonl` | 可选 `owner_identity_id` | — | **无 secret** | 服务定义/目录 |
| `apps.jsonl` | `owner_identity_id` | `service_id` | `secret`、`auth_key` | 应用账号；category=life/work/study/social/... |
| `devices.jsonl` | `owner_identity_id` | — | `secret`、`fingerprint` | 设备/域 |
| `credentials.jsonl` | `owner_identity_id`、`identity_id` | `service_id`、可选 `app_id` | `secret`、`ssh_key` | API token/SSH/机器凭证 |
| `placements.jsonl` | — | `credential_id`、`device_id` | `secret`、`auth_key`（协议可选） | 凭证 ↔ 设备 |
| `ai-identities.jsonl` | `owner_identity_id` | — | `secret`、`auth_key` | AI 身份/权限 Key |
| `ai-bindings.jsonl` | — | `ai_id`、`device_id`、`resource_ids[]` | `secret`、`auth_key`（协议可选） | AI ↔ 机器 |
| `Game.jsonl` | `owner_identity_id`（可选） | `service_id`（可选） | `secret`、pin/otp/... | 游戏账号 |

- `apps` / Game 共享账号字段：`account_id`、`email`、`phone`、`recovery_email`、`recovery_phone`、`recovery_codes`、`pin`、`otp_key`、`auth_key`；email/phone/recovery 全部按 secret 掩码。详见 [账号字段模型](CRED-ACCOUNT-SCHEMA.md)。
- `services` 是唯一不带 secret 的目录型集合；
- `apps` 是账号，必须有 `owner_identity_id` 和 `service_id`；
- `credentials` 不再用 `app_id` 表示服务；旧字段迁移到 `service_id`；
- `credentials.app_id` 只用于账号专属 token。

## 3. `app-github-01` 示例

```text
services.svc-github
  name: GitHub
  kind: code-host
  network.domains: [github.com]

apps.app-github-01
  owner_identity_id: idn-player
  service_id: svc-github
  kind: account
  category: work
  name: 404Player
  username: <登录账号，可空>
  secret: <掩码>
  auth_key: <可选>
```

- `app-github-01` 是 404Player 的应用账号；
- `svc-github` 是服务定义；
- `app-github` 旧 ID 只作为 `svc-github.aliases` 保留，不再作为服务主键。

## 4. 校验规则

`folder-check` 应检查：

1. `apps.service_id` 存在于 `services.id`；
2. `apps.owner_identity_id` 存在于 `identities` / `ai-identities`；
3. `credentials.service_id` 存在于 `services.id`；
4. `credentials.app_id`（非空）存在于 `apps.id`；
5. `credentials.owner_identity_id` / `identity_id` 存在；
6. `placements.credential_id` / `device_id` 存在；
7. `ai-bindings.resource_ids`（非空）存在于 `credentials.id`；
8. `services` 不声明 secret；
9. `secrets` 字段必须在对应契约的 `secret_fields` 中，否则会被当作普通字段显示。

## 5. UI

- tab：`身份`、`应用`、`服务`、`设备`、`凭证`、`位置`、`Game`、`AI 身份`、`AI 绑定`；
- 应用账号表格显示 owner、service、category、name 等非秘密字段；
- secret/auth_key 只在新增/编辑和详情中出现，masked + Show/Copy；
- 表格不显示 secret 列；
- 服务的 `network` 与设备的 `network` 都可查看/复制 endpoint。

## 6. 迁移

1. 完整备份凭证夹；使用 `scripts/migrate-services-apps.mjs --folder <dir>`（默认 dry-run，`--apply` 写入）；
2. `apps.jsonl` 中 `app-github` / `app-gitea` / `app-ssh` 的服务行移到 `services.jsonl`，ID 改 `svc-*`，旧 ID 放 `aliases`；
3. `apps.jsonl` 只保留应用账号行（如 `app-github-01`），补 `owner_identity_id`、`service_id`、`kind=account`、`category`；
4. `credentials.jsonl` 的 `app_id` → `service_id`，值映射 `app-*` → `svc-*`；`meta.app_id` → `meta.service_id`；
5. 更新 `ui-contract.jsonl`：新增 services；apps 改为账号契约；credentials 标签加 service_id/app_id；
6. `folder-check` + GUI 只读核对；
7. 不打印 secret，不把 live 契约/数据提交到 git。

## 7. 安全边界

- `services` 是目录，不是密码文档；
- `apps`/`identities`/`ai-identities`/`placements`/`ai-bindings`/`devices`/`credentials`/`Game` 的 secret/auth_key 是认证材料；
- 字段存在不等于认证已实现；broker/run 校验、防重放、4b OS 隔离仍是下一阶段。
