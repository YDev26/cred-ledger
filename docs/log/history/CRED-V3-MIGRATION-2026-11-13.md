# CredLedger v3 迁移运行单（2026-11-13）

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

> 状态：迁移器已实现并通过测试；2026-11-13 live 已切换为 v3。
> 旧夹归档：`D:\Backup\creds-v2-2026-11-13`；快照哈希：`D:\Backup\creds-snapshots\2026-11-13-v3\SHA256SUMS.txt`。
> 原则：旧夹只读；新夹先写到 staging；验证通过后再改目录名。任何输出都不含 secret。

## 1. 产物

新夹直接文件：

```text
Game.jsonl             原样复制（保留历史/游戏字段）
apps.jsonl             当前行 + category
identities.jsonl       仅 person/persona；service 身份移除
ai-identities.jsonl    空注册表（可后续追加）
devices.jsonl          当前行 + 顶层 provider/region/instance_id/aliases/owner_identity_id/policy
credentials.jsonl      index + account 合并
placements.jsonl       presence 合并（不含 secret）
ui-contract.jsonl      v3 契约顺序
keys/                  受管密钥目录（原样复制）
```

旧 `index.jsonl` / `accounts.jsonl` / `presence.jsonl` 不进入新夹；旧夹完整保留，作为历史与回滚源。

## 2. 迁移映射

- `index.jsonl` 每条当前凭证 → `credentials.jsonl` 一行：
  - 保留 `id/kind/host/username/secret/ssh_key/state/note/expires`；
  - 从 `meta` 提升 `account_id/app_id/identity_id/env/scope`；
  - `host/username` 为空时从 account 补，非空值不覆盖；
  - `identity_id` 的 service 身份映射到 owner；
  - 新增 `owner_identity_id`、`category`；
  - `meta` 原样保留。
- 没有凭证的 account → `credentials` 的 `state=registered` 占位行（`kind=account`）。
- `presence.jsonl` 每条当前记录 → `placements.jsonl`：
  - `id=<credential_id>@<device_id>`；
  - `state=present|missing`，`usable_on` / `backup_only`、`store`、`stores`。
- `identities` 只保留 person/persona；`idn-gitea-player`、`idn-ubuntu` 丢弃，owner 引用改为 `idn-player`。
- `apps` 增加 `category`；`devices.meta.allowed_identity_ids` 中的 service id 改为 owner id。
- `Game.jsonl` 字节级复制。

新夹每行压成一条 `rev=1, op=create, v=3` 的当前记录；完整历史保留在旧夹。

## 3. 迁移前快照

只生成哈希清单，不把内容写到终端：

```powershell
$src = 'D:\Backup\creds'
$snap = 'D:\Backup\creds-snapshots\2026-11-13-v3'
New-Item -ItemType Directory -Force $snap | Out-Null
Get-ChildItem $src -File | Copy-Item -Destination $snap
Get-ChildItem $src -File | Get-FileHash -Algorithm SHA256 |
  Select-Object Path,Hash | Format-Table -AutoSize
```

`keys/` 目录也要单独备份；可先把整个 `creds` 复制到快照目录。
audit 现在在 `D:\Backup\creds-audit`（`audit.jsonl`），也应纳入备份/快照清单。

## 4. 预演

```powershell
.\build\bin\Debug\cred.exe folder-migrate-v3 `
  --folder D:\Backup\creds `
  --out D:\Backup\creds-v3-staging
```

2026-11-13 的实际预演结果：

```text
credentials=11 placements=10 identities=4 apps=3 devices=6 Game=4 ai-identities=0
```

dry-run 不创建输出目录。

## 5. 写入 staging

```powershell
.\build\bin\Debug\cred.exe folder-migrate-v3 `
  --folder D:\Backup\creds `
  --out D:\Backup\creds-v3-staging `
  --apply
```

输出目录必须不存在或为空；源夹不会被修改。

## 6. staging 验收

1. 用 `CredLedger.exe` 打开 `D:\Backup\creds-v3-staging`。
2. tab 顺序：`凭证` / `位置` / `游戏账号` / `应用` / `身份` / `AI 身份` / `设备`。
3. 当前行计数与预演一致。
4. 2 条带 secret 的凭证：长度/哈希与旧夹一致，但终端/GUI/报告不显示值。
5. `ssh_key` 仍为 `id_ed25519_*`；`keys/` 内容一致。
6. 所有 `account_id` 能在 `credentials` 中找到。
7. 没有 service 身份；persona 的 `owner_identity_id` 正确。
8. SSH：
   ```powershell
   .\cred.exe folder-ssh --folder D:\Backup\creds-v3-staging --key ssh-seoul --print host
   .\cred.exe folder-ssh --folder D:\Backup\creds-v3-staging --key ssh-host-c --print host
   .\cred.exe folder-ssh --folder D:\Backup\creds-v3-staging --key ssh-host-b --print host
   ```
   D4：host-a 上的 `github.com` 仍应被拒绝。
9. Gitea helper 预演：
   ```powershell
   .\cred.exe folder-git-config --folder D:\Backup\creds-v3-staging --key gitea-host-a-push --scope repo --repo .
   ```
   预览命令应包含 `--file credentials.jsonl`。

## 7. 切换（2026-11-13 已完成）

关闭 GUI 和占用凭证夹的进程后：

```powershell
Rename-Item D:\Backup\creds D:\Backup\creds-v2-2026-11-13
Rename-Item D:\Backup\creds-v3-staging D:\Backup\creds
```

旧 git helper 里可能仍写 `--file index.jsonl`；解析器会回退到 `credentials.jsonl`，所以切换后仍可用。验证 fetch 后，如需要可重新安装 helper：

```powershell
.\cred.exe folder-git-config --folder D:\Backup\creds --key gitea-host-a-push `
  --scope repo --repo . --apply --force
```

## 8. 回滚

关闭 GUI，交换目录名：

```powershell
Rename-Item D:\Backup\creds D:\Backup\creds-v3-2026-11-13
Rename-Item D:\Backup\creds-v2-2026-11-13 D:\Backup\creds
```

旧夹未修改，回滚后 GUI/提取器恢复原状。

## 9. 实际结果（2026-11-13）

- `D:\Backup\creds` 已切换为 v3；`D:\Backup\creds-v2-2026-11-13` 保留旧夹。
- 当前行：credentials=11、placements=10、identities=4、apps=3、devices=6、Game=4、ai-identities=0。
- `identities` 中 service 身份为 0；persona 保留 `idn-personal/idn-work/idn-anonymous`。
- 2 条 secret 的 SHA256 与旧夹对应行一致（仅比对哈希，不输出值）。
- `folder-ssh` 对 `ssh-seoul/ssh-host-c/ssh-host-b` 均能解析 host 与 keys 路径。
- `folder-git-credential` 在默认、`--file index.jsonl`、`--file credentials.jsonl` 三种选择下均退出 0（值未显示）。
- 现有 Gitea helper 未改动；切换后 `git fetch --dry-run origin` 退出 0。
- `ctest` Debug/Release 均为 5/5。

## 10. 不包含

- grants 判定器、broker、audit、单写锁、SQLite、加密；
- 外部 `~/.ssh` / `~/.keys` 值的迁移；
- 自动 push。
