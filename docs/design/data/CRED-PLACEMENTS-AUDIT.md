# CredLedger placements 消费 + 本地 audit

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 路径：`docs/design/data/CRED-PLACEMENTS-AUDIT.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-PLACEMENTS-AUDIT.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> 状态：2026-11-13 ｜ 已实现 + 测试
> 上游设计：[CRED-GRANTS-v1.md](../access/CRED-GRANTS-v1.md) §7 第 3 步
> 当前状态/下一步：[CRED-HANDOFF-2026-11-14.md](../../log/history/CRED-HANDOFF-2026-11-14.md)

## 1. placement 消费

`placements.jsonl` 现在被 folder 提取器消费：

- `cred folder-git-credential`
- `cred folder-ssh`
- `cred folder-git-config`

没有 `placements.jsonl` 的旧夹保持兼容：`not_enforced`，放行。

有 placements 文件时：

| 情况 | 结果 |
|---|---|
| `usable_on` 包含当前机器，state != missing | allow `placement_usable` |
| `device_id == 当前机器` 且 `state=present` | allow（兼容旧行） |
| 当前机器在 `backup_only` | deny `backup_only` |
| 当前机器命中但 `state=missing` | deny `placement_missing` |
| 凭证有别的机器 placement | deny `not_on_machine` |
| 凭证没有任何 placement | deny `no_placement` |

机器来自 `--machine`；没给时用 `current_machine()`。机器名不做通配/前缀匹配。

### 1.1 只读查询

```powershell
.\cred.exe placement-check --folder D:\Backup\creds `
  --credential gitea-host-a-push --machine host-a
```

输出：

```text
allow code=placement_usable placement=gitea-host-a-push@host-a
deny code=placement_missing machine=host-c message=placement 标记为 missing
```

退出码：0 allow/not_enforced，11 deny，2 参数错误，10 凭证夹加载失败。

### 1.2 live 缺口（只记录，不修改）

- `gh-ydev26-pat` 没有 placement：任何机器 `no_placement`。
- `gh-player404-pat` 只有 `host-c` 的 `state=missing`：host-c 被拒绝。
- 这些是 v3 placements 数据缺口；需要人工补 placement 后再使用。

### 1.2 写入

`cred placement-upsert` 是 v3 常规写入路径：

```powershell
.\cred.exe placement-upsert --folder D:\Backup\creds `
  --credential-id deepseek-host-a --device-id host-a-01 `
  --store "~/.env" --store-kind env-file --origin hermes-authorized --json
```

- 默认 dry-run；`--apply` 才写；
- 已有同 credential/device 默认 skip；`--update` 更新；
- device/usable_on/backup_only 会 canonical 化；
- `--verify-store` 只在本机文件 store 上检查；
- append-only、锁、凭证夹外备份、写后校验、`placement_write` audit。

## 2. audit

新增本地审计入口，写：

```text
D:\Backup\creds-audit\audit.jsonl
```

解析顺序：

1. `CRED_AUDIT_DIR`
2. `~/.config/cred/audit-dir` 一行配置
3. 回退 `cred_keys_dir()`（旧机器兼容）

新行字段：

```json
{"ts":"2026-11-13T11:17:20Z","device":"host-a","credential_id":"gitea-host-a-push","action":"extract","caller":"git-helper","result":"ok"}
```

- `action`：`extract|exec|gui_reveal|credential_write|service_write|placement_write|ai_auth_key_write`。
- `caller`：`git-helper|ssh-helper|gui-show|gui-copy|cred-cli`。
- `result`：`ok|denied|error|missing`。
- `ai_id`：AI auth_key 轮换等 AI 身份写入时出现；不把 AI id 塞进 `credential_id`。
- `note`：固定短语；去 CR/LF/NUL，截断 200；不写 secret。
- 超过 1MB rotate 到 `.1`。
- 审计失败不阻断提取/显示/复制。

旧 `CredAudit` 行可能仍带 `source` 字段；新 folder audit 行用 `caller`，两者可共存。

### 2.1 CLI

- `folder-git-credential` 仅对 get 记 `extract/git-helper`；store/erase 不记。
- `folder-ssh` 记 `extract/ssh-helper`。
- `folder-git-config` 不记（不取 secret）。

### 2.2 GUI

- 显示 secret / 私钥内容 → `gui_reveal/gui-show`。
- 复制 secret 到剪贴板 → `gui_reveal/gui-copy`。
- `placement-upsert` → `placement_write/hermes-cli`，不写 secret/auth_key。
- 读取失败可记 `error`；用户取消不记。
- GUI 不因 placement 拒绝显示/复制；它是人工主脑入口。

## 3. 代码位置

- [CredPlacements.h](../../../src/pipeline/L3_2-Permissions/L4_2_1-Placements.h) / [CredPlacements.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_1-Placements.cpp)
- [CredFolderAudit.h](../../../src/pipeline/L2-Common/L2_1-FolderAudit.h) / [CredFolderAudit.cpp](../../../src/pipeline/L2-Common/L2_1-FolderAudit.cpp)
- `cred_keys_dir()` 在 [CredPlatform.h](../../../src/pipeline/L2-Common/L2_2-Platform.h)
- 提取器接入 [CredAuthCli.cpp](../../../src/pipeline/L0-Pre/L0-AuthCli.cpp)
- Git helper 接入 [CredGitConfig.cpp](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)
- CLI audit / placement-check 在 [CredCli.cpp](../../../src/pipeline/L0-Pre/L0-Cli.cpp)
- GUI audit 在 [CredFolderUi.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)

## 4. 测试

- `cred_placements_tests`：usable_on、device+present、backup_only、missing、别的机器、无 placement、空 placements、任一可用行。
- `cred_folder_audit_tests`：`CRED_AUDIT_DIR` 临时目录、env/config/fallback 优先级、字段、note 清洗。
- `cred_auth_cli_tests`：有 placement 的 key 通过，未放置的 key 被拒；无 placements 的旧夹仍通过。
- 全量 `ctest` 以当前输出为准（当前 23/23，2026-11-17）。

## 5. 未实现

- 不修改 live placements。
- 不做真实 broker/OS 隔离；同用户 broker v0 见 [CRED-BROKER-v0.md](../access/CRED-BROKER-v0.md)。
- 不做跨机 audit 汇总、签名/防篡改。
- 不做 audit 查看 CLI/GUI（当前直接读 JSONL）。
