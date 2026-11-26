# Game.jsonl v1（游戏账号）

> 路径：`docs/design/data/CRED-GAME-SCHEMA-v1.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-GAME-SCHEMA-v1.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> live 凭证夹：`D:\Backup\creds`（仓外；不作为仓库示例提交）
> 备份快照：`D:\Backup\creds-snapshots\<date>\` + `SHA256SUMS.txt`
> 旧 `RF.jsonl` 暂留为 legacy tab；验证后归档，不自动迁移。

## 1. 粒度

- **平台账号一行**：Steam/Epic/PSN/Xbox 等；`account_kind=platform`，可用 `owned_games` 列拥有的游戏。
- **游戏账号一行**：原神/碧蓝航线/赛尔号等；`account_kind=game`，`game` 填游戏名，`uid` 填游戏 UID。
- 一个账号的多个修订仍按 `id` 分组，历史保留。

## 2. 平台语义

| 字段 | 含义 |
|---|---|
| `platform` | 运行平台/OS：windows/macos/linux/android/ios/ps5/xbox/switch/web/other |
| `store` | 商店/分发：steam/epic/psn/xbox/nintendo/microsoft/official/bilibili/app_store/google_play/other |
| `service` | 发行/运营：Game Science、HoYoverse、Manjuu、Yongshi、Taomee、Steam、Epic… |
| `launcher` | 启动器：Steam、Epic、HoYoPlay、官方启动器… |
| `account_kind` | platform / game / sso |

不再把 Windows 字符串塞进 `platform`/`service`。

## 3. 字段

### 3.1 核心 11

`v`, `entity=game`, `id`, `rev`, `op`, `state`, `created`, `updated`, `updated_ts`, `origin`, `note`。

- `state`: active / archived / retired / suspended
- `security_state`: normal / locked / banned / lost / unknown
- `id` 自动生成：`game-<service>-<login>`；新行不需要手填。

### 3.2 领域字段

- 身份：`account_kind`, `platform`, `store`, `service`, `game`, `owned_games`, `login`, `login_kind`, `uid`, `region`, `server`, `display_name`, `account_created`, `linked_accounts`
- 秘密：`pw`, `pin`, `pw2`, `key2`, `product_key`, `otp_key`, `recovery_email`, `recovery_phone`
- 安全/OTP：`otp_type`, `otp_issuer`, `otp_account`, `recovery_codes_count`, `security_questions`
- 拥有/平台：`ownership`, `edition`, `dlc`, `launcher`, `anti_cheat`, `subscription`, `expires`, `cross_save`
- 时间/标签：`last_login`, `tags`, `risk`, `purpose`, `note`

不存恢复码原文、安全问题答案、身份证/支付信息。`recovery_email`/`recovery_phone` 是 secret。

### 3.3 表格 / 详情 / 编辑

- 表格（`display_fields`，16）：`id`, `account_kind`, `platform`, `store`, `service`, `game`, `login`, `uid`, `region`, `server`, `display_name`, `state`, `security_state`, `last_login`, `tags`, `note`
- 详情（`detail_fields`）：全部字段，含 secrets；详情面板滚动。
- 编辑（`edit_fields`）：除 `id`/`rev`/`updated_ts`/`created`/`updated`/`origin`/`last_login` 外的字段；表单滚动。
- secret 只在详情/编辑出现，不进表格；`readonly_fields` 不提交。

## 4. 契约

```json
{"v":1,"kind":"ui-contract","file":"Game.jsonl","label":"游戏账号","identity":"game","key_fields":["id"],"account_field":"login","platform_field":"platform","display_fields":["id","account_kind","platform","store","service","game","login","uid","region","server","display_name","state","security_state","last_login","tags","note"],"edit_fields":["account_kind","platform","store","service","game","owned_games","login","login_kind","uid","region","server","display_name","account_created","linked_accounts","pw","pin","pw2","key2","product_key","otp_type","otp_issuer","otp_account","otp_key","recovery_email","recovery_phone","recovery_codes_count","security_questions","ownership","edition","dlc","launcher","anti_cheat","subscription","expires","cross_save","tags","risk","security_state","state","purpose","note"],"detail_fields":["id","account_kind","platform","store","service","game","owned_games","login","login_kind","uid","region","server","display_name","account_created","linked_accounts","pw","pin","pw2","key2","product_key","otp_type","otp_issuer","otp_account","otp_key","recovery_email","recovery_phone","recovery_codes_count","security_questions","ownership","edition","dlc","launcher","anti_cheat","subscription","expires","last_login","cross_save","tags","risk","security_state","state","purpose","note","rev","updated_ts","created","updated","origin"],"secret_fields":["pw","pin","pw2","key2","product_key","otp_key","recovery_email","recovery_phone"],"readonly_fields":["id","last_login","rev","updated_ts","created","updated","origin"],"field_labels":{"id":"ID","account_kind":"账号类型","platform":"运行平台","store":"商店","service":"发行/运营","game":"游戏","owned_games":"已拥有游戏","login":"登录账号","login_kind":"登录类型","uid":"UID/玩家ID","region":"区服区域","server":"服务器/分片","display_name":"昵称","account_created":"注册日期","linked_accounts":"关联账号","pw":"密码","pin":"二级密码/PIN","pw2":"旧密码段2","key2":"旧第二密钥","product_key":"产品密钥","otp_type":"验证器类型","otp_issuer":"验证器发行方","otp_account":"验证器账号","otp_key":"验证器密钥","recovery_email":"恢复邮箱","recovery_phone":"恢复手机","recovery_codes_count":"恢复码数量","security_questions":"安全问题","ownership":"拥有方式","edition":"版本","dlc":"DLC","launcher":"启动器","anti_cheat":"反作弊","subscription":"订阅","expires":"到期","last_login":"最近登录","cross_save":"跨存档","tags":"标签","risk":"风险","security_state":"安全状态","state":"状态","purpose":"用途","note":"备注","rev":"修订","updated_ts":"最后修改","created":"创建日期","updated":"修改日期","origin":"来源"}}
```

## 5. 初始 4 条空壳

| id | account_kind | platform | store | service | game | tags |
|---|---|---|---|---|---|---|
| `game-steam-library` | platform | windows | steam | Game Science / Steam | （空） | Game;PC;Steam;single-player |
| `game-hoyoverse-genshin` | game | windows | official | HoYoverse | 原神 | Game;PC;gacha |
| `game-bilibili-azur-lane` | game | windows | bilibili | Manjuu / Yongshi | 碧蓝航线 | Game;PC;gacha |
| `game-taomee-seer` | game | windows | official | Taomee | 赛尔号 | Game;PC;online |

全部 `login=待填`、`state=active`、`security_state=normal`、secret 空、`note=空壳，待填`。

## 6. RF legacy

- `RF.jsonl` 暂留，作为 legacy tab；不自动迁移。
- 迁移 2 个 RF 账号时：
  - `UserName`→`login`，`User`→`pw`，`User_ID`→`pw2`（secret），`Key2`→`key2`（secret）
  - `World` 密钥状长串→`product_key`（secret），不能进非 secret
  - Windows 字符串→`platform=windows`；真实 `store`/`service` 需确认
  - `Label` `sm`/空白→`tags`
  - `Time` 不覆盖已有 `updated_ts`
- 验证后把 RF 移到 `D:\Backup\creds-snapshots\<date>\legacy-RF.jsonl`，从 live 删除并移除契约行。

## 7. 安全

- live/备份都做 ACL（当前用户/SYSTEM）；live 不在 git 仓。
- secret 不进表格/日志/错误/argv；显示/复制遵循现有 30 秒剪贴板清除。
- 不存恢复码原文、安全问题答案、身份证/支付信息。
