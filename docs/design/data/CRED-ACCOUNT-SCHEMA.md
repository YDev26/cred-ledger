# 账号字段模型：apps / Game / identities

> 路径：`docs/design/data/CRED-ACCOUNT-SCHEMA.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-ACCOUNT-SCHEMA.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> 更新：2026-11-14 ｜ 适用于 v3 folder
> 目的：定义“账号”不只是 username + secret，还包括联系方式、恢复、归属、服务、生命周期。
> 相关：[实体关系](CRED-ENTITY-RELATIONS.md) · [实体内联密码](CRED-ENTITY-SECRETS.md) · [数据模型 v3](CRED-DATA-MODEL-v3.md)

## 1. 账号的职责

一个账号至少回答：

```text
谁拥有（owner_identity_id）
在哪个服务（service_id）
是什么账号（name / username / account_id）
怎么联系/登录（email / phone）
怎么认证（secret / auth_key / pin / otp_key）
怎么恢复（recovery_email / recovery_phone / recovery_codes）
现在什么状态（state / registered_at / last_used_at / expires）
网络入口（network）
```

Game 账号与 apps 账号是同一类“账号”，只是 Game 多了游戏平台/启动器/区服等字段。

## 2. 共享账号字段

| 类别 | 字段 | 说明 |
| --- | --- | --- |
| 归属 | `owner_identity_id` | 指向 identities / ai-identities 的所有者 |
| 服务 | `service_id` | 指向 services |
| 分类 | `category` | apps: life/work/study/social/finance/other；Game: game |
| 标识 | `name`, `username`, `account_id` | 显示名、登录名、平台 UID |
| 联系 | `email`, `phone` | **secret 掩码** |
| 认证 | `secret`, `auth_key`, `pin`, `otp_key` | secret；auth_key 用于协议 |
| 恢复 | `recovery_email`, `recovery_phone`, `recovery_codes` | **secret 掩码** |
| 生命周期 | `state`, `registered_at`, `last_used_at`, `expires`, `tags` | 可选 |
| 记录时间 | `created`, `created_ts`, `updated_ts` | `created`/`updated` 本地日历日期；`created_ts`/`updated_ts` UTC |
| 网络 | `network` | 域名/端点；具体域不另造主键 |

### Game 额外字段

`service`（旧显示文本）、`platform`、`launcher`、`region`、`product_key`。

### Apps 额外字段

`kind=account`；`service` 只作为服务引用，不重复域名。

## 3. 其它实体的必要字段

| 实体 | 必要补充 |
| --- | --- |
| identities | `handle`, `url`；`email`, `phone`（secret） |
| services | `url`, `auth_model`, `totp_supported`；域名仍用 `network` |
| devices | `login_user`, `hostname`；`secret`/`fingerprint` 已有 |
| ai-identities | `account_id`, `email`（secret）, `api_base_url` |
| credentials | `service_id`（服务级）、`app_id`（账号级，可选）；`ssh_key` 是 key 引用，不是私钥内容 |
| placements / ai-bindings | 引用与协议 secret/auth_key 已有；不强制填值 |

## 4. 表格与掩码

- `email`、`phone`、`recovery_*`、`pin`、`otp_key`、`recovery_codes`、`secret`、`auth_key` 均按 secret 处理；
- 表格不显示 secret 列；
- 新增/编辑可见，详情 masked + Show/Copy；
- 搜索跳过 secret；
- `account_id`、`username`、`name`、`service_id`、`category`、`network` 等非 secret 字段可显示/搜索。

### 时间

- `updated_ts` / `created_ts` / `expires` / `registered_at` 等绝对时间存 UTC；
- GUI 按运行机器本地时区显示，并标 `(UTC±HH:MM)`；
- `created` / `updated` 是本地日历日期，不换算；
- Raw、编辑、复制、搜索、排序仍用 UTC 原值；
- 旅行/跨时区时存储不变，只改变显示偏移。

## 5. 与其它表的关系

```text
services ← apps.service_id / Game.service_id
identities ← apps.owner_identity_id / Game.owner_identity_id
apps ← credentials.app_id（可选）
services ← credentials.service_id
credentials → placements → devices
```

## 6. 迁移/补全

`scripts/complete-account-fields.mjs`：

- 默认 dry-run；
- `--apply` 更新 `ui-contract.jsonl`、`services.jsonl`、`Game.jsonl`；
- 追加 Game owner/service_id 更新和 game service 目录行；
- 不打印/不伪造 secret 值；
- 执行前必须完整备份凭证夹。

## 7. 当前状态

- live 契约/Game 链接已完成 `--apply`（2026-11-14）；services=7，apps=2，Game owner/service 4/4；
- live `folder-check`：0 errors / 8 warnings；
- 旧记录没有 `created_ts` 的保持为空，新建记录写入；
- `app-github-01.username`、email/phone 等实际值由用户填写；
- `auth_key`/协议 secret 的实际值与 broker/run 验证仍是后续工作。
