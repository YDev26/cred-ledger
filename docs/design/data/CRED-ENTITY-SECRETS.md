# 实体内联密码/认证字段

> 历史解释保留。当前使用 `folder-contract.jsonl`，不存在旧名称自动回退；字段命名、账号专用／独立凭证的区分以[目录设计](CRED-FOLDER-CONTRACT-DESIGN.md)为准，调用及扩展见[统一契约参考](../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)。不要据下文旧路径直接操作真实凭证。

> 路径：`docs/design/data/CRED-ENTITY-SECRETS.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-ENTITY-SECRETS.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> 更新：2026-11-14 ｜ 适用于 v3 folder / `ui-contract.jsonl`
> 目的：说明为什么每个集合都应有密码/认证字段，以及和 `credentials.jsonl` 的分工。
> 相关：[数据模型 v3](CRED-DATA-MODEL-v3.md) · [用户说明书](../../manuals/CRED-USER-MANUAL.md) · [Folder Manager](CRED-FOLDER-MANAGER-v1.md)

## 1. 结论

一个 JSONL 如果由这个密码管理器管理，就应该能承载认证材料；但 **服务目录是例外**：

- 密码/协议集合（credentials、placements、Game、apps、identities、ai-identities、ai-bindings、devices）声明 `secret`；
- 身份/协议类集合再声明 `auth_key`；
- apps/Game 的 `email`、`phone`、`recovery_email`、`recovery_phone`、`recovery_codes`、`pin`、`otp_key` 也按 secret 掩码；
- `services.jsonl` 是服务目录，不含 secret；
- 字段默认可为空，但必须存在；
- 新增/编辑可见，详情 masked + Show/Copy；
- 表格不显示 secret/auth_key 列，因为理论上都会有密码，表格保持干净。

`secret_fields` 是契约驱动的通用机制，不是 credentials / Game 的专属能力。之前 apps / devices / identities / AI 身份找不到密码字段，是因为这些契约的 `secret_fields` 是空数组，不是程序不支持。

## 2. 当前字段矩阵

| 集合 | `secret` | 额外字段 | 标签 |
| --- | --- | --- | --- |
| `credentials.jsonl` | 有 | `ssh_key` 等 | 密码/令牌；SSH 密钥 |
| `placements.jsonl` | 有 | `auth_key` | 协议密码/令牌；协议认证 Key |
| `Game.jsonl` | 有 | `pin`、`otp_key`、`product_key`、`recovery_*`、`auth_key`、`email`、`phone` | 账号密码 + 联系方式/恢复 |
| `services.jsonl` | **无** | — | 服务目录，不是密码文档 |
| `apps.jsonl` | 有 | `auth_key`、`email`、`phone`、`recovery_*`、`pin`、`otp_key` | 应用账号密码 + 联系方式/恢复 |
| `identities.jsonl` | 有 | `auth_key`、`email`、`phone` | 密码/令牌；自定义认证 Key；联系 |
| `ai-identities.jsonl` | 有 | `auth_key`、`email` | AI 身份密码/令牌；身份/权限 Key；联系 |
| `ai-bindings.jsonl` | 有 | `auth_key` | 绑定密码/令牌；绑定认证 Key |
| `devices.jsonl` | 有 | `fingerprint` | 设备密码/令牌；指纹/认证标识 |

### 为什么 placements / ai-bindings 也有

它们不是普通元数据，而是**两方协议/策略**：

- placement：凭证 ↔ 设备；
- ai-binding：AI ↔ 设备/资源。

协议要识别双方身份，就需要密码/认证 Key；至少字段存在可以防呆，后续可接入协议认证。字段默认可为空，不强制填值。

### 关于 app 与 service

app 是 Game 同类的**应用账号**，不是 API 服务本身：

- `apps.owner_identity_id` 指向人；
- `apps.service_id` 指向 `services.jsonl`；
- `apps.category` 为 life/work/study/social/finance/other；
- 需要 `secret` / `auth_key`；
- 不需要 `api_key`；
- 真正的 API key 放在 `credentials.jsonl`，通过 `service_id`（服务级）或 `app_id`（账号级）关联。

### 关于 services

`services.jsonl` 是服务目录（GitHub、Gitea、SSH、Steam、微信…），只存服务定义/域名/端点，**不存账号密码**。它不是“密码文档”，所以没有 `secret`。

### 关于 device fingerprint

这里的 `fingerprint` 是**用户填写的认证指纹/口令**，默认按秘密处理并掩码；它不是 `hardware.fingerprint_sha256` 那种硬件哈希，也不应写入原始 SMBIOS UUID、MAC、磁盘序列号或 MachineGuid。

## 3. 与 credentials 的分工

| 场景 | 放哪里 |
| --- | --- |
| 手动在 app/device/identity/AI/关系页查看/复制密码 | 实体内联 `secret` / `auth_key` / `fingerprint` |
| Git/Gitea/SSH 提取器、placements、grants/broker（credential secret）、AI bindings 使用 | `credentials.jsonl` |
| broker run 认证 | `ai-identities.jsonl` 的 `auth_key`（B2 HMAC） |
| API key、多个主机/多个账号共用、需要轮换/过期/审计的凭证 | `credentials.jsonl` |
| 游戏账号密码 | `Game.jsonl` 的 `secret` |

实体内联秘密是**手动/协议材料**，当前不会被以下路径自动读取：

- `folder-git-credential` / `folder-ssh` / Git helper；
- placements 执行逻辑；
- grants / broker；
- AI bindings / `ai-plan`。

如果同一条密码既要手动看、又要提取器/AI 使用，建议只放 `credentials.jsonl` 并通过 `app_id` / `identity_id` / placement 关联，避免两份值漂移。

## 4. UI 行为

- **新增/编辑**：字段会出现，secret 字段使用密码输入框；已有值显示 `••••••`，不改就保留旧值。
- **详情**：字段有值后显示 `••••••`，并提供 `显示(Show)` / `复制(Copy)`。
- **表格**：不显示 secret/auth_key 列；列表只显示非秘密字段，避免密码列占满表格。
- **搜索**：跳过 secret 字段，避免通过搜索泄露。
- **审计**：Show/Copy 仍走 `gui_reveal`；当前审计事件把行 `id` 写在 `credential_id` 字段里，非 credential 行也会这样记录。

## 5. 安全边界

- 字段存在**不等于认证已实现**。
- B2 broker 已用 `ai-identities.auth_key` 做 HMAC、binding/run/device/operation 校验和进程内防重放；`git.ls_remote` 强制认证。
- 但 broker 仍是同用户、`auth_key` 仍是明文 JSONL；能读 key 的同用户 AI 仍可绕过。真正的边界需要 4b 独立 OS 账号/ACL 和持久 run 状态。
- 实体内联秘密仍是**明文 JSONL**；掩码只是 UI 显示。
- 不自动同步、不自动去重；append-only 历史会保留旧值。
- 不要在 `note` 里写密码。
- 不要把 live 契约或含值的 JSONL 提交到代码仓。

## 6. 契约示例

```json
{
  "file": "apps.jsonl",
  "secret_fields": ["secret"],
  "field_labels": {
    "secret": "PWD"
  }
}
```

```json
{
  "file": "devices.jsonl",
  "secret_fields": ["secret", "fingerprint"],
  "field_labels": {
    "secret": "PWD",
    "fingerprint": "FP"
  }
}
```

```json
{
  "file": "identities.jsonl",
  "secret_fields": ["secret", "auth_key"],
  "field_labels": {
    "secret": "PWD",
    "auth_key": "KEY"
  }
}
```

```json
{
  "file": "placements.jsonl",
  "secret_fields": ["secret", "auth_key"],
  "field_labels": {
    "secret": "PWD",
    "auth_key": "KEY"
  }
}
```

实际契约还必须保留原有的 `key_fields`、`hidden_fields`、`readonly_fields` 等；以上只展示新增部分。示例标签用短占位，实际标签以上面的字段矩阵为准。
