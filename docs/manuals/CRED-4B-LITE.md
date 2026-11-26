# 4b-lite：AI 独立账号 + 第二个 VSCode 窗口（2026-11-15）

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 状态：2026-11-15 **验收 PASS**（3 个根 ACL、CredLedgerAI 账号、AI VSCode 窗口、Codex→4010 200）；日常使用见 [CRED-4B-LITE-USAGE.md](CRED-4B-LITE-USAGE.md)。
> 相关：[授权边界](../design/access/CRED-AUTH-BOUNDARY.md) · [Broker v0](../design/access/CRED-BROKER-v0.md) · [目标架构](../design/engineering/CRED-TARGET-ARCHITECTURE.md)

## 1. 为什么必须做

实测 Codex 的 Windows sandbox **只限制写入，不限制读取**：

```text
codex sandbox -- cmd /c type C:\Windows\win.ini              → 成功
codex sandbox -- cmd /c dir D:\Backup\creds                  → 成功
codex sandbox -- cmd /c type D:\Backup\creds\folder-contract.jsonl → 成功
```

所以“Codex 只允许项目内操作”不成立。中转模型可以：

```text
中转模型 → 让 Codex 执行工具 → agent 以 维护者 身份读 D:\Backup\creds
        → 工具结果回传 → 中转看到非中转 key
```

4b-lite 用一个读不到凭证夹的 Windows 账号跑 agent，切断这条路径。

## 2. 形态

- **维护者 窗口**：人 + CC + CredLedger GUI/CLI；保留凭证夹 FullControl；日常操作不变。
- **CredLedgerAI 窗口**：第二个 VSCode 窗口（同一桌面，独立 profile/扩展），跑 Codex/opencode/CC；读不到凭证夹。
- 两个窗口共享工作区和剪贴板；人在 AI 窗口里下指令，AI 执行。
- gateway/UI 仍在 维护者 下跑 4010；AI 只能通过 4010 使用凭证。

备份路径合并为 3 个根：

1. `D:\Backup\creds`（live）
2. `D:\Backup\creds-audit`（审计）
3. `D:\Backup\creds-snapshots`（唯一备份根，旧目录移入 `_legacy`）

`CredEntityWrite.cpp` 固定写 `<folder>/../creds-snapshots/<stamp>-<tag>`，名字不能改。

## 3. 步骤

### 3.1 合并旧目录

```powershell
$legacy = 'D:\Backup\creds-snapshots\_legacy'
New-Item -ItemType Directory -Force $legacy | Out-Null
$old = @('creds-shadow-2026-11-13-backup','creds-unify-test','creds-unify-v2','creds-v2-2026-11-13')
foreach ($d in $old) {
  $src = Join-Path 'D:\Backup' $d
  if (Test-Path $src) { Move-Item -LiteralPath $src -Destination (Join-Path $legacy $d) }
}
```

不先删；确认天选备份覆盖历史后再决定是否删除 `_legacy`。

### 3.2 备份 ACL

```powershell
$ts = Get-Date -Format 'yyyyMMdd-HHmmss'
$bk = "D:\Backup\acl-backup-$ts"
New-Item -ItemType Directory -Force $bk | Out-Null
$roots = @('D:\Backup\creds','D:\Backup\creds-audit','D:\Backup\creds-snapshots')
foreach ($r in $roots) {
  $name = ($r -replace '^D:\\Backup\\','' -replace '[\\:]','_')
  icacls $r /save "$bk\$name.acl" /t /c /q
  icacls $r > "$bk\$name-before.txt"
}
```

### 3.3 建 AI 账号

```powershell
$pw = Read-Host "CredLedgerAI password" -AsSecureString
New-LocalUser -Name "CredLedgerAI" -Password $pw -AccountNeverExpires -PasswordNeverExpires -Description "AI agent sandbox account"
Add-LocalGroupMember -Group "Users" -Member "CredLedgerAI"
```

不要加入 Administrators。

### 3.4 收紧 3 个根

先预览：

```powershell
cd D:\Projects\cred-ledger
.\scripts\setup\4b-lite\Preview-CredFolderAcl.ps1
```

确认后执行：

```powershell
$owner = "$env:USERDOMAIN\$env:USERNAME"
$roots = @('D:\Backup\creds','D:\Backup\creds-audit','D:\Backup\creds-snapshots')
foreach ($r in $roots) {
  icacls $r /inheritance:r
  icacls $r /grant:r "${owner}:(OI)(CI)F" "*S-1-5-32-544:(OI)(CI)F" "*S-1-5-18:(OI)(CI)F"
  icacls $r /remove:g "*S-1-5-11" "*S-1-5-32-545"
}
```

### 3.5 给 AI 账号项目权限

```powershell
icacls "D:\Projects\cred-ledger" /grant "CredLedgerAI:(OI)(CI)M"
```

### 3.6 AI 账号的 Codex CLI（可选，用于终端验收）

```powershell
New-Item -ItemType Directory -Force 'D:\Tools\CredLedgerAI' | Out-Null
robocopy "C:\Users\ExampleUser\AppData\Roaming\npm\node_modules\@openai" "D:\Tools\CredLedgerAI\node_modules\@openai" /E
icacls "D:\Tools\CredLedgerAI" /grant "CredLedgerAI:(OI)(CI)RX"
```

### 3.7 启动 AI 窗口

推荐用 `scripts/setup/4b-lite/Start-AiSession.ps1`（不保存密码，提示凭据）：

```powershell
.\scripts\setup\4b-lite\Start-AiSession.ps1
```

桌面快捷方式（自动从 `idn-CredLedgerAI-01.secret` 填充密码，不弹框）：

```powershell
.\scripts\setup\4b-lite\Install-AiShortcut.ps1
# 生成 D:\Desktop\CredLedger AI.lnk
```

首次准备扩展（维护者 窗口）：

1. 运行 `.\scripts\setup\4b-lite\Sync-AiExtensionsFromPlayer.ps1`，把 维护者 已装扩展复制到 `D:\Tools\AiExtensions`（约 2 GB，本地复制，不走 Marketplace）；
2. 关闭并重新启动 AI 窗口（`Start-AiSession.ps1`）。

首次进入 AI 窗口：

1. 启动链读取 `D:\secure\ai-launcher\client-route.json`，按所选代理 JSONL 的
   `listen` / `route.prefix` / `route.placeholder` 写入 `client-route.active.cmd`，
   AI 账号的启动 cmd 再据此生成 `%USERPROFILE%\.codex\config.toml` + `auth.json`
   （只放该路由的占位符）；默认写入 `[windows] sandbox = "unelevated"`，标准账号
   无需管理员初始化；无需手填地址或模型；
2. Codex 面板发消息。

生成结果的形状（值来自当前路由，示例中的模型与前缀不是固定值）：

```toml
# managed by CredLedger - remove this file to restore your own provider
model = "<actual-model-id>"
model_provider = "local_proxy"

[model_providers.local_proxy]
name = "local_proxy"
base_url = "http://<listen><route.prefix>"
wire_api = "responses"
requires_openai_auth = true
```

```json
{"OPENAI_API_KEY":"<route.placeholder>"}
```

路由或模型变更后只改 `client-route.json`，再完全关闭并重开 AI 窗口；
Codex 只在启动时读取 `.codex`。

## 4. 验收

AI 账号内运行：

```powershell
.\scripts\setup\4b-lite\Test-AiIsolation.ps1
```

### 4.1 实测结果（2026-11-15，PASS）

```text
whoami: desktop-a2qbarj\credledgerai
DENIED (path access): D:\Backup\creds\credentials.jsonl
DENIED (path access): D:\Backup\creds-snapshots\2026-11-14-ai-pilot\credentials.jsonl
CODEX_HOME: []
codex config/auth: C:\Users\CredLedgerAI\.codex\...
port 4010: open
port 7890: open
temp write: ok
Logged in using an API key - cred-loc***codex
provider: local_proxy
model: gpt-6-sol
codex → ok
```

gateway audit：

```text
2026-11-14T16:27:44.268Z  codex  ok  200  POST /v1/responses  gpt-6-sol  135619 bytes
```

- ACL 隔离生效：AI 账号读 live 和快照均被拒；
- Codex 不再直连 `api.openai.com`，改走 `127.0.0.1:4010`；
- 测试 grant `grant-ai-bind-codex-host-a-01-beeapi-shared-4blite1` 到 `17:10Z`；过期后需重签。

### 4.2 人工检查

- `whoami` = `CredLedgerAI`；
- live 和快照 `credentials.jsonl` → `DENIED`；
- 4010 / 7890 → open；
- temp write → ok；
- `codex exec "say ok"` → `ok`。

维护者 窗口：GUI/CLI/备份正常。

## 5. 能保证 / 不能保证

**能保证**（前提全部满足）：AI 账号里的 CC/Codex/opencode 及其子进程读不到 3 个受保护根，也读不到 维护者 用户目录；只能通过 4010 在 grant 范围内使用凭证。

**不能保证**：

1. 遗漏副本（USB、其他盘、网络共享、远程天选、项目内 `.env`）；
2. 人把 secret 粘进 AI 窗口（剪贴板共享）；
3. AI 账号被加入 Administrators、保存 维护者 密码、可触发以 维护者 运行的计划任务/服务；
4. 4010 自身实现漏洞；
5. 中转仍能看到你发给它的内容；
6. AI 窗口里 CC 自己的真实模型 key（建议 CC 留在 维护者）。

## 6. 误拦与代价

- 人：维护者 窗口不受影响。
- AI：Git helper/SSH 直接读凭证夹会失败，这是预期；先由 维护者 执行，后续再做 broker 化。
- 体验：多一个 VSCode 窗口/独立 profile/扩展设置；同桌面、剪贴板共享。

## 7. 回滚

```powershell
foreach ($r in $roots) {
  $name = ($r -replace '^D:\\Backup\\','' -replace '[\\:]','_')
  icacls (Split-Path -Parent $r) /restore "$bk\$name.acl"
}
icacls "D:\Projects\cred-ledger" /remove:g "CredLedgerAI"
```

## 8. 时间

合并 5 分钟；ACL 15 分钟；账号/Codex 15 分钟；AI 窗口/扩展 20–30 分钟；验收 20 分钟。**合计约 1–1.5 小时**。

## 9. 安全声明

- 脚本/文档不含真实 key；
- live ACL 修改前必须备份、先 demo 演练；
- 4b-lite 不是完整 4b：不解决中转内容暴露，也不保护遗漏副本。
