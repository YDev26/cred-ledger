# 凭据路由审计（2026-11-13）

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

> 范围：台式 `host-a` 上 `D:\Projects\AI_Projects\ClaudeCode_projects` 下的仓库。
> 只记录 remote、helper 和凭据来源；**不含任何 token/密码/私钥内容**。
> 本轮只读验证，不写 git/ssh 配置。

## 1. 全局与系统配置

| 位置 | 配置 | 说明 |
|---|---|---|
| `D:/VersionControl/Git/etc/gitconfig` | `credential.helper=manager` | Git Credential Manager |
| `C:/Users/ExampleUser/.gitconfig` | `credential.http://192.0.2.14:3000.provider=generic` | Gitea 用 generic provider |
| 全局 `credential.helper` | 无 | 仅系统级 manager |

Windows 凭据管理器现存相关目标（`cmdkey /list`，只列目标名/用户名）：

- `git:http://192.0.2.14:3000` — user `player`；对应 `gitea-host-a-gcm`
- `git:http://refresh_token.192.0.2.14:3000` — user `OAUTH_USER`
- `git:https://github.com` — user `PlayerYonyar`
- `git:https://example-user-1@example.invalid` — user `PlayerYonyar`
- `GitHub for Visual Studio - https://example-user-1@example.invalid/` — user `PlayerYonyar`

## 2. 仓库路由

| 仓库 | remote | 当前凭据路径 | 备注 |
|---|---|---|---|
| `cred-ledger` | **无** | 本地 commit 不需要凭据 | 加 Gitea remote 后才会走 GCM |
| `DevelopmentExample` | `http://192.0.2.14:3000/player/DevelopmentExample.git` | GCM `git:http://192.0.2.14:3000` | 实测 `git ls-remote` 成功 |
| `PublicPreflight` | `http://192.0.2.14:3000/player/PublicPreflight.git` | 同上 | 未单独跑网络 |
| `RepoDurability` | `http://192.0.2.14:3000/player/RepoDurability.git` | 同上 | 未单独跑网络 |
| `AIDM` | `example-user-2@example.invalid:PlayerYonyar/AIDM.git` | `~/.ssh/id_ed25519`（PlayerYonyar@github） | **D4 冲突**；只报告 |
| `spec-kit` | `https://github.com/github/spec-kit.git` | GCM `git:https://github.com`（PlayerYonyar） | **D4 冲突**；只报告 |
| `CloudConnectivity` | `ssh://player@192.0.2.20/D:/git/CloudConnectivity.git` | 默认 identities（`~/.ssh/id_ed25519` 等） | 未使用 `id_ed25519_jiguang`；暂不改 |
| `wechat_send` | `ssh://player@192.0.2.20/D:/git/wechat_send.git` | 同上 | 同上 |

这些仓库都没有本地 `credential.helper` / `http.*.extraheader` / `core.sshCommand` 覆盖。

## 3. 已测 / 未测

已测：

- `cred.exe folder-git-credential --folder D:\Backup\creds --file index.jsonl --key gitea-host-a-push` 能取出 Gitea token（CLI 层，值不回显）。
- 用**隔离配置**让 git 临时调用 folder helper：
  ```bash
  GIT_CONFIG_NOSYSTEM=1 GIT_CONFIG_GLOBAL=/dev/null \
  git -C DevelopmentExample \
    -c credential.helper= \
    -c 'credential.helper=!D:/.../cred.exe folder-git-credential --folder D:/Backup/creds --file index.jsonl --key gitea-host-a-push' \
    ls-remote --heads http://192.0.2.14:3000/player/DevelopmentExample.git
  ```
  结果：exit 0，返回 `refs/heads/main`；证明 folder helper 可作为 Gitea 凭据源，且不依赖 GCM。
- 非白名单 host（`example.com`）：exit 0、stdout/stderr 均 0 字节（静默）。
- `folder-ssh` 对 `ssh-seoul` / `ssh-host-c` / `ssh-host-b` 均返回 `keys/` 下路径。

未测：

- 实际 `git push`（只做了 `ls-remote` 读操作）。
- `PublicPreflight` / `RepoDurability` 的网络访问（配置与 DevelopmentExample 相同）。
- `AIDM` / `spec-kit` 的 GitHub 网络访问（D4，只报告）。
- aurora 两个仓的 SSH 握手；当前默认 key 不是 `id_ed25519_jiguang`。

## 4. 结论

- 本仓 `cred-ledger` 目前**没有 remote**；本地 commit 不使用任何凭据。将来若添加 Gitea remote，默认会走 **GCM**（`gitea-host-a-gcm`/player），除非显式配置 folder helper。
- 三个 Gitea 仓当前都用同一份 GCM token；GCM 路径已验证可用。
- folder helper 已通过隔离的 `git ls-remote` 验证；如果要把 Gitea 切到凭证夹，需要显式给目标仓写 `credential.helper`（本轮未写）。
- `AIDM` / `spec-kit` 的 GitHub 凭据与 D4 冲突；按 维护者 决定只报告，不清理。
- aurora 两个仓默认 key 与凭证夹的 `id_ed25519_jiguang` 不一致；等 Gitea 处理完再决定是否加 `Host` 块。

## 5. 配置 Gitea folder helper（单仓 / 全局）

CLI：

```bat
:: 单仓（dry-run，默认不写）
cred.exe folder-git-config --folder D:\Backup\creds --key gitea-host-a-push ^
  --scope repo --repo D:\Projects\DevelopmentExample

:: 单仓写入
cred.exe folder-git-config --folder D:\Backup\creds --key gitea-host-a-push ^
  --scope repo --repo D:\...\DevelopmentExample --apply

:: 全局（影响所有仓的 Gitea URL）
cred.exe folder-git-config --folder D:\Backup\creds --key gitea-host-a-push ^
  --scope global --apply

:: 移除（单仓/全局各自执行）
cred.exe folder-git-config --scope repo --repo D:\...\DevelopmentExample --remove --apply
cred.exe folder-git-config --scope global --remove --apply
```

GUI：菜单栏 `Git helper`（与 `文件(File)` 同级）→ 选仓库路径、凭证夹路径 →
`加载 key` → 选 scope/key → `预览` → `安装` / `移除`。

写入内容（只影响 Gitea URL）：

```text
credential.http://192.0.2.14:3000.helper =        # 重置该 URL 的默认 helper
credential.http://192.0.2.14:3000.helper = !<cred.exe> folder-git-credential --folder D:/Backup/creds --file index.jsonl --key gitea-host-a-push
```

- 不回退 GCM；folder helper 失败即报错。
- 删除这两项后，Gitea URL 自动回到系统 GCM。
- `--force` 仅在已有不同 URL helper 时需要。
