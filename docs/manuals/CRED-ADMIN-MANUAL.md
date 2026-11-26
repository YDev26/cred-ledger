# CredLedger 运维说明书

> 当前实现核对：2026-11-26。本文面向安装、备份、恢复和故障交接；命令是操作模板，不代表本轮已执行真实环境操作。当前验证见 [STATUS](../log/STATUS.md)，历史机器记录不作为其他机器的授权或验收结论。

日常操作见[用户手册](CRED-USER-MANUAL.md)，字段及命令参数见[统一契约参考](CRED-JSONL-CONTRACT-REFERENCE.md)，运行配置来源见[配置归属](../design/engineering/CRED-CONFIGURATION-OWNERSHIP.md)。

## 1. 运维范围与备份清单

| 对象 | 当前位置／用途 | 维护要求 |
|---|---|---|
| 程序载荷 | 同一发行包的 `CredLedger.exe`、`cred.exe`、`CredWorkspaceHost.exe`，以及 runtime、模板和许可证 | 保持三个 EXE 与配套脚本同一构建来源；记录来源、版本和摘要，不混搭旧文件 |
| 个人工作区 | 用户选择的外层目录，通常含 `creds` 与 `RunWorkspaces` | 整体备份；凭证契约、所有集合与修订、授权分区、Proxy／Git 配置、开发空间配置与计划一并保留 |
| 外部引用的秘密材料 | 例如凭证目录 `keys/` 或记录指向的仓外密钥文件 | 按实际引用另行登记和备份；不要只复制 JSONL 后认为私钥已包含 |
| 审计与诊断 | 平台审计目录的 `audit.jsonl`、轮转文件、`cred.log.jsonl`，以及 Proxy 配置显式指定的 audit 路径 | 与工作数据分开记录真实位置，保留恢复点前后的时间线 |
| 用户设置 | `%LOCALAPPDATA%/CredLedger` 中的 `user_config.jsonl`、`onboarding.jsonl` | 记录实际运行账号；测试或显式配置可能使用其他目录 |
| 受保护启动资料 | 用户设置目录下 `isolated-launchers`，或实际配置的启动器根目录 | 包含管理清单、会话与部署资料，纳入受保护备份；恢复不代表已匹配新机器或可直接启动 |
| 平台输入 | `~/.config/cred/machine`、`~/.config/cred/audit-dir`，及部署使用的环境变量 | 记录来源和含义；跨机器重新确认，不能盲目复制机器身份 |
| Git 实际设置 | 用户全局／仓库配置中的 helper、SSH 等设置 | 记录 URL、scope、仓库和程序绝对路径；工作区 JSONL 不等于这些设置的备份 |

程序旁 `templates` 是创建和演示来源，不是个人工作数据。已有直接包含 `folder-contract.jsonl` 的凭证目录也可使用，配套目录以实际工作区配置为准。集合按当前契约枚举，不能假定仍叫 `credentials.jsonl`、`services.jsonl` 或 `apps.jsonl`。

`CRED_KEYS_DIR` 当前仍可指定外部密钥目录；审计目录按 `CRED_AUDIT_DIR` → 非空 `~/.config/cred/audit-dir` → 密钥目录解析。它们不恢复已删除的旧值库功能。机器名来源与各配置相对路径规则见[配置归属](../design/engineering/CRED-CONFIGURATION-OWNERSHIP.md)。真实数据、备份和运行配置不得放入公开源码、截图或聊天附件。

## 2. 安装、升级与验证

使用同一发行包升级全部载荷，具体安装和便携流程见 [Windows 分发](CRED-WINDOWS-DISTRIBUTION.md)。当前支持 Windows 10/11 x64；便携或安装包需要可用的随包 Node，未捆绑时需要 PATH 中的 Node 20+。没有自动更新器；程序安装本身不签发授权、不应用账号／ACL，也不安装 Git helper。

1. 记录旧程序来源、三个 EXE 摘要、数据／审计／启动器路径、Git URL 和 scope。
2. 关闭相关写入端并完成第4节备份。管理窗口关闭后中转或开发空间可能继续运行，须单独核对并正常停止涉及此次升级的进程；不要杀掉无关会话。
3. 在独立程序目录验证新载荷和虚构示例，检查完整文件、依赖与启动。不在程序运行时覆盖 EXE 或脚本。
4. 用同源新载荷切换；若安装路径变化，重新预览 Git helper、SSH、登录启动与开发空间中保存的绝对路径。
5. 对恢复／升级后的数据做只读检查，再按已授权范围恢复写入与运行。数据格式转换单独规划，安装不自动升级旧契约。

源码验收使用已选配置；以下只适用于开发环境，命令会创建合成夹具并启动测试进程，不是生产健康检查：

```powershell
ctest --preset release --output-on-failure
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/acceptance.ps1 -BuildDir build/vs -Configuration Release -SkipBuild -SkipLive
```

`acceptance.ps1` 默认构建配置是 Debug；`-SkipBuild` 不跳过产物和测试检查，`-SkipLive` 才跳过历史真实凭证／设备断言。它仍会写测试输出、生成计划并启动／收尾自己创建的 GUI 和 Broker。跨设备、真实 provider、安装／升级／卸载及账号／ACL 验证必须按目标版本记录，历史 PASS 不自动延续。

## 3. 只读健康检查

先填入本次实际安装路径、凭证目录和唯一权威授权目录。以下示例不读秘密值、不写正式数据，也不启动网络请求：

```powershell
$Cred = 'C:\path\to\CredLedger\cred.exe'
$Credentials = 'C:\path\to\workspace\creds'
$Grants = 'C:\path\to\workspace\RunWorkspaces\permissions_management'
& $Cred --help
& $Cred folder-check --folder $Credentials --strict --json
& $Cred grant-list --grants $Grants --json
```

每条命令都记录 `$LASTEXITCODE`；不要只看 stdout。`folder-check --strict` 将警告也视为失败，但不验证密码有效性、备份完整性、网络认证或 ACL。`grant-list` 验证整个权威目录及事件链，输出可能含敏感身份、原因和路径，只在本机核对，不原样贴入公开回执。`list --folder DIR --file FILE --json` 必须从实际契约选择文件；其脱敏投影不能作为完整恢复源。

Node 的 `config.grants`、Broker 的 `--grants` 和 GUI 权限目录须核对到同一来源；Node 缺省使用凭证夹下 `permissions`，不会自动等同 `RunWorkspaces/permissions_management`。`placement-check --folder DIR --credential ID --machine DEVICE --json` 只核对该层设备可用性，不代表 grant、Git、SSH 或真实服务已经通过。

## 4. 停写备份

升级、迁移、批量修改、契约变更、授权和 Git 配置调整前备份。普通记录 writer 已有文件锁和修订 CAS，授权 writer 还有目录协调锁；它们不能提供整个工作区、审计和启动器之间的跨文件快照事务，也不能阻止外部编辑器绕过协议。因此应停止所有相关写入者后复制，保留完整历史，不只导出当前有效行。

按第1节列出实际源路径及受保护的备份目标。确认无 junction／symlink 将复制引向未批准范围，目标位于所有源目录之外。下面只演示一个已确认源目录的复制；对工作区、独立审计、用户设置、外部密钥和另设启动器根目录分别执行，给每个来源不同标签：

```powershell
$ErrorActionPreference = 'Stop'
$Source = (Resolve-Path -LiteralPath 'C:\path\to\workspace').Path
$BackupRoot = (Resolve-Path -LiteralPath 'C:\path\to\protected-backups').Path
if (-not (Test-Path -LiteralPath $Source -PathType Container) -or -not (Test-Path -LiteralPath $BackupRoot -PathType Container)) { throw 'Source and backup root must be directories' }
if ($BackupRoot -eq $Source -or $BackupRoot.StartsWith($Source.TrimEnd('\') + '\', [StringComparison]::OrdinalIgnoreCase)) { throw 'Backup target is inside source' }
$items = @((Get-Item -LiteralPath $Source -Force)) + @(Get-ChildItem -LiteralPath $Source -Recurse -Force)
if ($items | Where-Object { $_.Attributes -band [IO.FileAttributes]::ReparsePoint }) { throw 'Review reparse points before copying' }
$Snapshot = Join-Path $BackupRoot ('workspace-' + (Get-Date -Format 'yyyyMMdd-HHmmss-fff'))
if ((Test-Path -LiteralPath $Snapshot) -or (Test-Path -LiteralPath ($Snapshot + '.manifest.csv'))) { throw 'Snapshot or manifest already exists' }
Copy-Item -LiteralPath $Source -Destination $Snapshot -Recurse -Force
Get-ChildItem -LiteralPath $Snapshot -File -Recurse -Force | ForEach-Object {
    [pscustomobject]@{
        RelativePath = $_.FullName.Substring($Snapshot.Length + 1)
        Length = $_.Length
        SHA256 = (Get-FileHash -LiteralPath $_.FullName -Algorithm SHA256).Hash
    }
} | Export-Csv -LiteralPath ($Snapshot + '.manifest.csv') -NoTypeInformation -Encoding UTF8
```

备份根目录须已具备合适访问权限。上述模板只复制内容并生成副本摘要，不保存完整 NTFS 安全语义，也未自动比较源与副本。继续核对停写后的源文件清单、字节数和 SHA-256 与副本一致，单独记录源／目标对应关系、时间、程序版本、已排除内容及负责人；保留至少一份独立失效域副本并定期做恢复演练。备份含旧秘密及启动资料，保护级别不能低于原数据。

### ACL 核对

`Copy-Item` 不等于 NTFS ACL 备份。目标账号即使同名，跨机器 SID 也可能不同；按目标机器的实际主体重建并验证允许／拒绝范围，不盲拷安全描述符，不删除并重建密钥目录来碰运气。

仓内提供以下只读检查，必须显式传目标路径，避免使用脚本的历史默认路径：

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/verify-keys-acl.ps1 -KeysPath 'C:\path\to\workspace\creds\keys' -Json
```

此脚本只检查指定目录的 DACL：继承关闭、ACE 主体均在当前用户／Administrators／SYSTEM 白名单内；它不要求恰好三条 ACE，不验证每个子文件、实际读权限或隔离账号拒读，也不修复 ACL。跨账号保护还须按[桌面配置规范](../design/engineering/CRED-AI-DESKTOP-PROVISIONING.md)核对真实主体和目录范围。

## 5. 恢复与回滚

1. 停止故障目录写入，记录错误和最近操作；保留现场副本，不覆盖唯一副本或通过删锁文件强行解锁。
2. 选定完整且摘要一致的备份，恢复到新的 staging 目录；保留故障数据和备份原件。
3. 恢复工作区、外部密钥、审计和必要设置，核对相互引用的绝对／相对路径。跨机器重新核对 SID、机器别名、安装位置、账号和启动器清单；旧运行状态不能当作新机器已部署。
4. 对 staging 运行第3节检查，另核对文件数量、历史修订、grant 分区、密钥引用和 ACL。只有涉及相应运行功能时，才进行获授权的真实账号／服务测试。
5. 在所有写入者仍停止时切换到已核对目录，记录切换时间和退回路径；不要手工拼接两套修订历史或覆盖恢复点之后的审计增量。
6. 重新预览 Git 设置、登录启动和开发空间计划；明确应用后再启动相应运行端。恢复复制不等于这些系统设置已经生效。

单记录恢复通过已有历史／恢复入口产生新修订，可能重新启用记录或旧秘密，应先核对影响。授权撤销不能用恢复旧文件来撤销：回退可能复活已撤销／已过期的权限，必须按[授权目录规范](CRED-JSONL-PERMISSIONS-DIRECTORY-1.md)核对完整事件链、authority／epoch和时间约束。秘密在服务方已吊销时，恢复本地旧值不会使其重新有效。

## 6. Git、SSH 与受控运行

Git helper 支持选定 HTTP(S) URL，配置键按来源 origin 生成，不固定到某个 Gitea 地址。先预览，再对已确认目标显式应用；以下路径、ID 和 URL 都是占位示例：

```powershell
& $Cred folder-git-config --folder $Credentials --key 'credential-id' --url 'https://git.example.com' --scope repo --repo 'C:\path\to\repository'
# 确认上面的预览后，在同一命令末尾加 --apply；只有明确替换冲突配置时才加 --force。
& $Cred folder-git-config --folder $Credentials --url 'https://git.example.com' --scope repo --repo 'C:\path\to\repository' --remove
# 确认移除预览后，在同一命令末尾加 --apply。
```

全局 scope 使用 `--scope global`；移除必须给出 URL，不需要凭证仍存在。移除会删除该目标配置，不自动恢复原值。helper 的可用操作受 Git 协议、账号权限和 token scope 共同约束，不应把可用于 push 的 token 称为只能 push。实际认证另行核对，禁止手工调用 helper 的 `get` 来查看密码。

SSH 可用 `folder-ssh --folder DIR --key ID --print key|host|user` 获取核对信息；`--print key` 是路径而非私钥正文，省略 `--print` 也只输出密钥路径，不启动 SSH。手工 SSH 或 Git SSH 操作另有网络及认证副作用。设备放置、路径限制和授权拒绝应调查原因，不能修改机器别名来绕过。

Node 中转、Broker 和可选开发空间分别有运行与权限边界。保存 Proxy 配置不自动重启；关闭管理窗口不保证所有实例停止。Broker 的 `auth_key` 是 HMAC 认证材料，不是 provider key；HMAC 与重放检查不替代 OS 隔离。旧值库／根目录命令和专用 auth-key 轮换命令已删除，当前参数以 `cred --help` 为准。历史临时写入授权只适用于当时约定，不构成当前通用操作许可。

## 7. 审计、故障与交接

平台 `audit.jsonl` 超过 1 MiB 时尝试轮转到 `.1`，旧 `.1` 可被替换；诊断日志 `cred.log.jsonl` 和 Proxy 自定义 audit 有各自职责。保留实际使用的审计与轮转文件，不能靠单个当前文件追溯全部历史。事件字段按调用方不同；不要向 note、错误或回执传入秘密。GUI 显示／复制的部分审计是尽力写入，界面成功不证明审计落盘；普通 CRUD 的修订记录也不等于每次都有独立审计事件。

| 故障 | 处置 |
|---|---|
| 坏 JSONL、契约或修订冲突 | 停写并保留原件；在副本重载、比较最新修订和候选，不删除历史或放宽断言 |
| grant 锁／链冲突 | 核对实际写入者、目标分区尾事件和全目录唯一性；锁文件存在不等于锁仍被持有 |
| 审计缺失 | 核对解析后的路径、账号权限、磁盘空间和轮转；合成复现不能替代真实事件证据 |
| helper／启动器失效 | 核对实际账号、安装路径、URL scope、配置版本及清单；重新预览后再应用 |
| 秘密泄露 | 按泄露范围在服务方吊销／轮换，保留时间线；删除本地行不等于吊销，备份中也可能有旧值 |
| 启动或网络失败 | 用虚构数据区分程序与数据问题，再核对依赖、路由和授权；不靠关闭认证验证功能 |

交接至少记录日期／执行人、程序来源及摘要、数据和审计路径、快照编号、配置／Git scope、实际命令和退出码、未验证项、切换／退回方法。账号和路径等内部信息走受保护渠道。历史部署见对应回执；当前是否通过只以同版本、同机器、同范围的证据判定。
