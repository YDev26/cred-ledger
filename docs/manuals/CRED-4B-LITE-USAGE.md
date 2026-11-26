# 4b-lite 日常使用说明

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 状态：2026-11-15 **已验证 PASS** ｜ 适用：台式 host-a ｜ 账号：`EXAMPLE-PC\CredLedgerAI`
> 相关：[4b-lite 实施](CRED-4B-LITE.md) · [授权边界](../design/access/CRED-AUTH-BOUNDARY.md)


## 公开副本的参数要求

本页保留旧部署过程和当时的验证记录，不是新机器的默认配置。公开脚本已移除个人路径与服务地址，执行前须填写实际参数；下文旧命令省略的参数不会自动回填旧机器值。不要仅因历史 PASS 就跳过当前环境验证。

| 入口 | 当前必须明确提供的参数 |
|---|---|
| `Start-AiSession.ps1` | `-Folder`、`-Workspace` |
| `Install-AiShortcut.ps1` | `-Folder`；可用 `-Workspace`、`-Repo` 选择项目 |
| `Install-GatewayTask.ps1`、`Run-GatewayTask.ps1` | `-Config`、`-LogDir` |
| `Sync-AiExtensionsFromPlayer.ps1` | `-Destination`；默认源仅为当前用户扩展目录 |
| `Install-AiExtensions.ps1` | `-ExtensionsDir`、`-UserData`；`-Code` 可选择 VS Code CLI |
| `Preview-CredFolderAcl.ps1` | `-Folder`、`-AuditFolder`、`-SnapshotRoot` |
| `Test-AiIsolation.ps1` | `-Live`、`-Snapshot`、`-Workspace`、`-CodexJs` |

这些入口可能启动客户端、写快捷方式、修改 ACL 或登记任务；参数化不改变其副作用性质。本轮仅做源码静态校验，未在真实账号和凭证上执行。

## 1. 两个窗口

| 窗口 | 账号 | 用途 | 能否读凭证 |
| --- | --- | --- | --- |
| 维护者 窗口 | `ExampleUser` | 人、CC、CredLedger GUI/CLI、Git/SSH | 能 |
| AI 窗口 | `CredLedgerAI` | Codex / opencode / 其他不可信 agent | **不能** |

两个窗口同一桌面，剪贴板共享，项目目录共享。AI 窗口读不到：

- `D:\Backup\creds`
- `D:\Backup\creds-audit`
- `D:\Backup\creds-snapshots`（含 `_legacy`）

真实 key 只在 gateway `127.0.0.1:4010`；客户端只有占位 `cred-local-codex`。

## 2. 启动 AI 窗口

### 2.1 前置

```powershell
Get-Service seclogon
```

必须是 `Running`。不是的话，管理员 PowerShell：

```powershell
Start-Service seclogon
```

`runas` 和 `Start-Process -Credential` 都依赖它。

ROUND-22 启动器会在读取身份密码前检查服务，失败时弹窗并写固定错误文案到 `D:\secure\ai-session.log`；该目录不可写时回退 `%TEMP%\credledger-ai-session.log`。不会把原始异常、身份 JSON 或密码写入日志。要让该服务重启后可用，由 维护者 在管理员窗口运行 `Set-Service seclogon -StartupType Automatic`。

### 2.1.1 Gateway 受管启动（维护者 一次性安装）

```powershell
# 先预览，再安装；均在 维护者 窗口。安装不启动 gateway。
.\scripts\setup\4b-lite\Install-GatewayTask.ps1 -WhatIf
.\scripts\setup\4b-lite\Install-GatewayTask.ps1
```

任务名默认 `CredLedger-Gateway`，使用当前 维护者 的交互式登录令牌、普通权限，无保存密码、无自动登录/重启触发器。已有同名任务不会覆盖。Node 路径在安装时解析，真实 gateway 配置仍在原位置，仅在任务运行时读取。

启动 AI 窗口时：若 4010 没运行，启动器请求该任务启动并等待最多约 10 秒；有端口时核对 loopback listener 属于 `node.exe` 的 `cred-gateway.mjs`，无法核实/端口被占用会报错。没有安装任务、无权限或任务未就绪均弹窗，不会再由快捷方式创建临时 Node 子进程。

任务通过 `Run-GatewayTask.ps1` 前台等待 Node，其生命周期由 Task Scheduler 管理，与快捷方式父进程无关。诊断日志是 `D:\secure\gateway-task.log`，仅记录固定阶段码与退出码；原始 stdout/stderr 丢弃，防止 JSON 配置解析异常携带秘密。端口检查不是 route/grant 授权验收。

GUI 侧栏的 `密钥通道(Gateway)` 可选择已有配置并刷新状态。`GatewayControl.ps1` / `GatewayTaskSupport.ps1` 仅允许控制 action 精确匹配该 runner 和所选配置路径的任务，监听也要匹配该配置；失败只返回固定代码。窗口不安装任务、不修改配置或触发器。安装时将 Config/LogDir 规范为绝对路径；自定义配置应在 GUI 中选择同一文件。部署 GUI 时保留相邻 `scripts/setup/4b-lite` 目录，或从源码 checkout 的构建目录运行。

手动停止：在 维护者 的 Task Scheduler 中停止该任务；不会自动重启。下一次 AI 快捷方式可重新请求启动。卸载由 维护者 在 Task Scheduler 中删除该任务；不修改凭证或 ACL。本轮没有在真实机器上安装/启动/停止任务。

### 2.2 一键启动（推荐）

```powershell
cd D:\Projects\cred-ledger
.\scripts\setup\4b-lite\Start-AiSession.ps1
```

会弹出凭据框：

- 用户名：`EXAMPLE-PC\CredLedgerAI`
- 密码：你自己设的那个

脚本不保存密码、不写日志。

### 2.3 桌面快捷方式（自动填充密码）

一次性创建：

```powershell
cd D:\Projects\cred-ledger
powershell -ExecutionPolicy Bypass -File .\scripts\setup\4b-lite\Install-AiShortcut.ps1
```

生成：

```text
D:\Desktop\CredLedger AI.lnk
```

双击即可，不再弹凭据框。快捷方式调用：

```text
Start-AiSession.ps1 -Auto
```

`-Auto` 从 `D:\Backup\creds\identities.jsonl` 读取 `idn-CredLedgerAI-01` 的 `secret`，
在内存里构造 `PSCredential`；不打印、不写盘、不放进快捷方式。

安全提醒：

- 密码目前是明文 JSONL，任何 维护者 进程都能读；快捷方式只是省输入，不是安全增强；
- 修改 `idn-CredLedgerAI-01.secret` 后，快捷方式自动使用新密码；
- 身份缺失/不是 active/secret 为空时，脚本会明确报错，不会回退到弹框。

### 2.3.1 打开其他项目（AIDM 等）

`Install-AiShortcut.ps1` 可指定 `-Workspace`；省略时仍打开 cred-ledger。两个 AIDM 快捷方式：

```powershell
# 真实 AIDM 仓库
.\scripts\setup\4b-lite\Install-AiShortcut.ps1 -ShortcutName 'AIDM AI.lnk' `
  -Workspace 'D:\Projects\AIDM'

# 按字面空目录
.\scripts\setup\4b-lite\Install-AiShortcut.ps1 -ShortcutName 'AIDM 空目录 AI.lnk' `
  -Workspace 'D:\Projects\AI_Projects\AIDM'
```

快捷方式仍由 `Start-AiSession.ps1 -Auto` 以 `CredLedgerAI` 启动；`-Workspace` 只决定 VSCode 打开的目录，不改变凭证夹 `-Folder`、gateway 4010 或 Codex 配置。首次打开新 workspace 时需在 VSCode 中信任该文件夹，否则 Codex 可能停在 Restricted Mode。

AIDM 是独立仓库；AI 账号没有 维护者 的 SSH 私钥，默认可编辑但不保证能 `git push`。不要把 维护者 的 SSH key 复制进 AI 账号。

### 2.4 手动启动

```powershell
$cred = Get-Credential -UserName "EXAMPLE-PC\CredLedgerAI" -Message "CredLedgerAI"
Start-Process -FilePath "C:\Windows\System32\cmd.exe" `
  -ArgumentList '/c','"D:\Projects\cred-ledger\scripts\setup\4b-lite\launch-vscode-ai.cmd"' `
  -Credential $cred
```

不要用 `.\CredLedgerAI`；`Start-Process -Credential` 不解析 `.`。

## 3. AI 窗口里

### 3.1 Codex 占位配置（随路由生成）

快捷方式 `Start-AiSession.ps1` 在启动 AI 窗口前读取
`D:\secure\ai-launcher\client-route.json`，从所选代理 JSONL 解析
`listen` / `route.prefix` / `route.placeholder`，写入同目录的
`client-route.active.cmd`（只含本地占位符，不含真实 key），再由 AI 账号的启动 cmd
读取它并写 `%USERPROFILE%\.codex\config.toml` + `auth.json`。脚本不硬编码地址、模型或
占位符，也不依赖跨账号命令行参数；路由变更后只改 `client-route.json`，重开 AI 窗口即自动重建。

AI 账号默认写入 `[windows] sandbox = "unelevated"`（受限令牌沙箱，不需要管理员）。
若改成 `elevated`，需要一次性管理员初始化；标准子账号会在 UAC 处失败并隐藏
"工作空间写入"选项。

手工重建（在能读取代理 JSONL 的账号下，或显式传入解析结果）：

```powershell
powershell -ExecutionPolicy Bypass -File .\scripts\setup\4b-lite\Set-AiCodexConfig.ps1 `
  -BaseUrl http://127.0.0.1:4010/cred/<route-prefix> `
  -Placeholder <route.placeholder> -Model <actual-model-id>
```

它只写 `%USERPROFILE%\.codex\config.toml` + `auth.json`，内容来自该路由的占位符，
不会碰真实 key；字段未变时不重写，也不产生新备份。

### 3.2 隔离检查

```powershell
powershell -ExecutionPolicy Bypass -File .\scripts\setup\4b-lite\Test-AiIsolation.ps1
```

期望：

```text
whoami: desktop-a2qbarj\credledgerai
DENIED: D:\Backup\creds\credentials.jsonl
DENIED: D:\Backup\creds-snapshots\...\credentials.jsonl
CODEX_HOME: []
codex config: C:\Users\CredLedgerAI\.codex\config.toml
codex auth  : C:\Users\CredLedgerAI\.codex\auth.json
port 4010: open
port 7890: open
temp write: ok
```

Codex：

```powershell
D:\Tools\CredLedgerAI\codex.cmd login status
D:\Tools\CredLedgerAI\codex.cmd exec "say ok"
```

期望 `login status` 显示所选路由的占位符（掩码形式），`exec` 显示
`provider: local_proxy` 与 `client-route.json` 中的实际模型并返回 `ok`。
若刚改过路由或配置，必须完全关闭 AI 窗口再重开：Codex 只在启动时读取 `.codex`。

2026-11-15 历史实测（当时路由为 `/cred/codex`、模型 `gpt-6-sol`；仅作记录）：

```text
Logged in using an API key - cred-loc***codex
model: gpt-6-sol
provider: local_proxy
user: say ok
codex: ok
```

gateway audit：

```text
2026-11-14T16:27:44.268Z  codex  ok  200  POST /v1/responses  gpt-6-sol  135619 bytes
```

或直接打开 AI 窗口的 Codex 面板发消息。

### 3.3 安装 AI 窗口的开发扩展（本地复制，推荐）

AI 窗口有独立的 `--extensions-dir`，指向共享目录：

```text
D:\Tools\AiExtensions
```

不从 Marketplace 下载大包，而是把 维护者 已装的扩展**本地复制**过去。

在 **维护者 窗口**运行：

```powershell
cd D:\Projects\cred-ledger
powershell -ExecutionPolicy Bypass -File .\scripts\setup\4b-lite\Sync-AiExtensionsFromPlayer.ps1
```

复制约 2 GB，本地 SSD 通常几十秒；不需要网络。

然后**关闭 AI 窗口，重新启动**：

```powershell
.\scripts\setup\4b-lite\Start-AiSession.ps1
```

扩展清单（9 个目录）：

| 扩展 | 用途 |
| --- | --- |
| `openai.chatgpt` | Codex 面板 |
| `sst-dev.opencode` | opencode 面板 |
| `anthropic.claude-code` | AI 窗口内的 CC（以 CredLedgerAI 运行） |
| `ms-vscode.cpptools` + themes/devtools | C++ |
| `ms-vscode.cmake-tools` | CMake |
| `ms-vscode.powershell` | PowerShell 脚本 |
| `yzhang.markdown-all-in-one` | 文档 |

维护者 扩展更新后，重新跑一次同步脚本。

### 3.4 Marketplace 只作 fallback

如果某个扩展缺失，可在 **维护者 窗口**用 Marketplace 补：

```powershell
powershell -ExecutionPolicy Bypass -File .\scripts\setup\4b-lite\Install-AiExtensions.ps1
```

它把扩展装到同一个 `D:\Tools\AiExtensions`，并给 AI 账号只读权限。

网络路径：直接访问 Marketplace（经 7890，但 mihomo 清单没有 marketplace 域名，默认直连）。大包优先用 3.3 的本地复制。

注意：**Codex 模型流量不是这条路**：

```text
Codex → 127.0.0.1:4010（NO_PROXY 直连）
      → gateway
      → socks5h://192.0.2.14:1080（首尔）
      → beeapi.ai/v1/responses
```

扩展安装与模型调用是两条独立的网络路径。

## 4. 什么会失败（预期）

- 读 `D:\Backup\creds*` → Access Denied；
- 全局 Git helper、`folder-ssh` → 拒绝；需要凭据的 Git/SSH 操作到 维护者 窗口做；
- AI 窗口里的 CC 用它自己的登录/配置（在 AI profile 下）；它读不到凭证夹，但它的模型 key 对该账号可读，不要和 维护者 的 CC 配置混用；
- 中转仍然能看到你主动发给它的 prompt/响应；4b-lite 不解决这个。

## 5. 排错

| 现象 | 原因/处理 |
| --- | --- |
| 双击快捷方式没反应 | 先看 `seclogon` 是否 Running；启动器失败会写 `D:\secure\ai-session.log` 并弹窗 |
| Codex 连不上 / connection refused | 查 `127.0.0.1:4010`；启动器只请求预先安装的 Gateway 任务，不创建临时 Node。任务缺失/未运行/端口冲突会弹窗，查看 `D:\secure\gateway-task.log` 和 Task Scheduler |
| `RUNAS 错误: 无法获取用户密码` | `seclogon` 停了；管理员 `Start-Service seclogon`；或改用 `Get-Credential` |
| `PasswordRequired=False` | 账号是空密码；`Set-LocalUser -Password` + `net user CredLedgerAI /passwordreq:yes` |
| `.\CredLedgerAI` 认证失败 | 用 `EXAMPLE-PC\CredLedgerAI` |
| 终端里输密码没反应 | ConPTY 限制；用独立 cmd 或 `Get-Credential` GUI |
| AI 窗口没出现 | 用 `cmd /k` 启动 launcher 看错误；确认 `D:\Develop\Program_IDE\VSCode\Code.exe` |
| `Test-AiIsolation` 显示 READABLE | 停下；3 个根 ACL 有遗漏；检查/回滚，不要继续测模型 |
| `Test-Path 拒绝访问` | 正常隔离结果；新版测试脚本已捕获并继续 |
| Codex `Not logged in` / `provider: openai` / `model: gpt-5.5` | AI 账号的 `~/.codex` 没配置或仍是旧文件；核对 `client-route.json` 后重开 AI 窗口（启动链会自动重建），确认 `CODEX_HOME` 为空或指向该 home |
| `base_url` 多了 `/v1` | base_url 必须是 `http://<listen><route.prefix>`，不带 `/v1`；以所选路由为准，不要手填旧前缀 |
| `404 route not found` | AI 账号 `.codex` 仍指向旧前缀；核对 `client-route.json` 与网关实例 JSONL 的 `route.prefix` 一致后重开 AI 窗口 |
| 401 | `auth.json` 的占位符与 gateway route 的 `placeholder` 不一致；删掉 AI 窗口重开，让启动链按路由重建 |
| 403 `grant_expired` | grant 过期；让 CC 重签 1h |
| 403 `grant_revoked` | 可能只有撤销 grant，也可能是旧版误报（历史撤销压过过期）；看 grants 的 `expires_at`，需要时重签 |
| 403 其他 | 检查 binding/model/resource_revision；让 CC 用 `grant-check` 复现 |
| 扩展未安装 | AI 窗口 Extensions 搜索 `openai.chatgpt` |
| 维护者 窗口重启后没代理 | 维护者 窗口不负责 Codex 云层；Codex 用 AI 窗口 |

## 6. 停止与回滚

- 停止：直接关闭 AI 窗口；没有常驻服务。
- 回滚 ACL（管理员）：

```powershell
$bk = 'D:\Backup\acl-backup-20261115-000309'
Set-Location 'D:\Backup'
icacls . /restore "$bk\creds.acl"
icacls . /restore "$bk\creds-audit.acl"
icacls . /restore "$bk\creds-snapshots.acl"
icacls "D:\Projects\cred-ledger" /remove:g "CredLedgerAI"
```

## 7. 安全提醒

- 不要把 secret 粘进 AI 窗口；
- 不要给 AI 账号 Administrators；
- 不要把 维护者 密码保存到 AI 账号可读的位置；
- 不要删 `D:\Backup\creds-snapshots`（`CredEntityWrite` 依赖它）。

## 8. ROUND-23 GUI 配置与权限工具

凭证管理侧栏的 Gateway 工具可编辑已有配置或首次创建；无须手写 JSON。所有路径明确填写绝对路径，秘密输入空白保留原值；应用路由只修改草稿，确认保存后备份并原子替换，需手动重启任务生效。GUI 不安装任务或更改自动触发器。任务引用的 Node 缺失会返回 `node_missing`，请由 维护者 修复任务路径。

`最近请求健康` 只读配置中绝对 audit 路径的最近结果，提供时间、主体、资源、结果和 HTTP 状态；不是主动网络探测，也不证明当前授权仍有效。`请求审计` 提供只读元数据筛选/分页，无 body/key/headers/query/note。

权限工具支持有效 AI binding 模型上限内签发/续期、选中 grant 的原子模型收窄，以及人类主体签发。所有持久化均需人工确认并走 writer/锁/CAS。收窄会撤销选中的原 grant 并创建受限 grant，不影响其他授权；续期不会自动延长或取消旧 grant。完整操作见 [用户手册](CRED-USER-MANUAL.md#101-ai-http-授权)。
