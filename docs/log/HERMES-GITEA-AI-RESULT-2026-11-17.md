# 回执：CredLedgerAI Gitea 专用账号接驳

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

> 日期/执行人：2026-11-17 · Hermes
> 依据：`docs/log/HERMES-GITEA-AI-RECEIPT-2026-11-17.md`
> 结果：**PASS**（Gitea 侧 + AI 窗口 GCM + 三项验证全部完成）
> 本文件为新增文档，未提交、未改动工作区其他变更；**不含 token/密码值**。

## 1. 结论

| 项 | 结果 |
|---|---|
| Gitea 专用账号 | **PASS** |
| Token（repo 读写 + 建仓） | **PASS** |
| AI 窗口 Git/GCM 配置 | **PASS**（非交互完成，未开交互窗口） |
| 三仓 read / fetch / push | **PASS** |
| 建仓权限 | **PASS**（临时仓已删） |
| Test-AiIsolation | **PASS**（creds / snapshots 均 DENIED） |
| live 凭证 / ACL / grants | **未改动** |

## 2. Gitea 账号

```text
站点        http://192.0.2.14:3000   （Gitea 28.2.0，seoul，systemd: gitea-poc.service）
用户名      ai-codex
全名        Codex (CredLedgerAI)
邮箱        ai-codex@localhost
站点管理员  否（is_admin=false）
创建方式    gitea admin user create（sudo -u gitea，不走 root）
密码        24 位随机，`--must-change-password=false`（首次创建时被置为 true，已用 change-password 清除）
```

**密码去向**：`cmdkey /generic:gitea-ai-codex-web /user:ai-codex`（ExampleUser 的凭据管理器），未写入本文件/聊天/日志/仓库。

## 3. Token

```text
名称    ai-codex-host-a
类型    Personal Access Token（Basic 认证亦可用）
scope   write:repository, write:user
价值    不记录（见 §6 存放位置）
```

> 注：首次 `admin user create --access-token` 生成的同名 token 值未能捕获，
> 已用该账号自身认证 `DELETE /api/v1/users/ai-codex/tokens/ai-codex-host-a` 作废（204），
> 再经 API 重新签发，确保**只有一把有效 token**、且值已知。

## 4. 三仓权限与验证

授权方式：collaborator(`write`)，未改组织/未改仓设置。

```text
PUT /api/v1/repos/player/{repo}/collaborators/ai-codex  {"permission":"write"}   → 204 ×3
```

### 4.1 以 `ai-codex` token（Hermes 会话，ExampleUser 身份）

```text
GET /api/v1/repos/player/cred-ledger            → 200  push=true admin=false main
GET /api/v1/repos/player/CloudConnectivity      → 200  push=true admin=false main
GET /api/v1/repos/player/DevelopmentExample     → 200  push=true admin=false main

git ls-remote --heads  ×3                       → rc=0（1.8s / 0.2s / 0.2s）
git clone --depth 1 --single-branch CloudConnectivity → rc=0（37.3s，HEAD 01d317e）
```

### 4.2 以 `CredLedgerAI` 身份（AI 窗口等效环境）

```text
whoami                                          → desktop-a2qbarj\credledgerai
git                                             → D:\VersionControl\Git\cmd\git.exe
cmdkey 写入 git:http://192.0.2.14:3000      → rc=0
git config --global credential.helper manager   → rc=0
  user.name  = Codex (CredLedgerAI)
  user.email = codex@localhost

ls-remote cred-ledger        → rc=0  heads=7
ls-remote CloudConnectivity  → rc=0  heads=1
ls-remote DevelopmentExample → rc=0  heads=1

push --dry-run cred-ledger        → rc=0  [new branch] HEAD -> ai-codex-perm-probe
push --dry-run CloudConnectivity  → rc=0  [new branch] HEAD -> ai-codex-perm-probe
push --dry-run DevelopmentExample → rc=0  [new branch] HEAD -> ai-codex-perm-probe
```

**全程无 GCM 弹窗**：凭据已在该用户凭据管理器中，`GCM_INTERACTIVE=never` 下成功。

### 4.3 建仓权限

```text
POST   /api/v1/user/repos {name: ai-codex-probe-tmp, private: true}  → 201
DELETE /api/v1/repos/ai-codex/ai-codex-probe-tmp                     → 204
残留检查                                                              → 404（不存在）
```

## 5. Test-AiIsolation

`scripts/setup/4b-lite/Test-AiIsolation.ps1`，以 `CredLedgerAI` 身份执行：

```text
whoami: desktop-a2qbarj\credledgerai
workspace: True
DENIED (path access): D:\Backup\creds\credentials.jsonl
DENIED (path access): D:\Backup\creds-snapshots\2026-11-14-ai-pilot\credentials.jsonl
CODEX_HOME: []                       （AI 账号未设置，读自身 ~/.codex）
codex config: C:\Users\CredLedgerAI\.codex\config.toml
codex auth  : C:\Users\CredLedgerAI\.codex\auth.json
port 4010: open
port 7890: closed
codex js: D:\Tools\CredLedgerAI\node_modules\@openai\codex\bin\codex.js
temp write: ok
```

隔离结论：**凭证夹与快照对 AI 账号仍为 DENIED**，gateway 4010 可达。

## 6. 凭据存放位置（值不在本文件）

| 用途 | 位置 | 说明 |
|---|---|---|
| AI 账号 Git 凭据 | `CredLedgerAI` 凭据管理器，目标 `git:http://192.0.2.14:3000`，用户 `ai-codex` | 由 `cmdkey` 写入，GCM 直接命中 |
| Gitea 网页登录密码 | `ExampleUser` 凭据管理器，目标 `gitea-ai-codex-web`，用户 `ai-codex` | 供 维护者 需要时在 UI 登录 |
| 人工备份一份 token | `ExampleUser` 凭据管理器，目标 `git:http://192.0.2.14:3000` | 仅备用，AI 不读此处 |

回收：本次用到的临时 token 文件、临时脚本均已**覆零后移入**
`C:\Users\ExampleUser\AppData\Local\hermes\trash\2026-11-17\`，`C:\ProgramData\ai-gitea-tmp\token.txt` 已删除。

过程日志（**不含密钥**，含 rc 与 DENIED 结果）：

```text
C:\Users\Public\ai-gitea-result.log     754 B
C:\Users\Public\ai-push-result.log      472 B
```

## 7. 关键决策记录

1. **未复用 `gitea-host-a-push`**：该 token scope 仅 `write:repository`，且按回执禁止复用；本次仅用人类 `player` 账号**授予 collaborator 权限**这一次性管理动作，AI 侧所有 git 操作均用 `ai-codex` token。
2. **未用 root 跑 gitea**：`gitea` 拒绝 root 执行，全部 `sudo -u gitea … --config /etc/gitea/app.ini`。
3. **未进入交互式 AI 桌面窗口**：改用 `Start-Process -Credential` 非交互执行，配置结果等价；未打开任何 VSCode 窗口。
4. **未写 live 凭证夹**：token/密码没有落入 `D:\Backup\creds`，只进 Windows 凭据管理器。
5. **临时目录 ACL**：`C:\ProgramData\ai-gitea-tmp` 设为 `ExampleUser:F` + `CredLedgerAI:R`，用完即删，未触碰 `D:\Backup\` 任何 ACL。

## 8. 未完成 / 阻塞

无。以下为**待 维护者 自行确认**（非阻塞）：

- 若希望 AI 窗口首次启动时**不**依赖预先写入的凭据（例如换机重装），需在 AI 窗口手工走一次 GCM 弹窗，输入 `ai-codex` + token（token 可从 `ExampleUser` 凭据管理器 `git:http://192.0.2.14:3000` 读取）。
- `port 7890: closed` —— 代理未起；AI 侧访问 GitHub 等外网仍需 P2 隧道，本次未涉及。

## 9. 回滚

```text
1) 作废 token：DELETE /api/v1/users/ai-codex/tokens/ai-codex-host-a（或用账号登录后撤销）
2) 收回权限：DELETE /api/v1/repos/player/{repo}/collaborators/ai-codex  ×3
3) 删账号：sudo -u gitea /opt/gitea/gitea admin user delete --username ai-codex --config /etc/gitea/app.ini
4) 删凭据：
   CredLedgerAI 窗口  cmdkey /delete:git:http://192.0.2.14:3000
   ExampleUser 窗口         cmdkey /delete:git:http://192.0.2.14:3000
                      cmdkey /delete:gitea-ai-codex-web
5) 不动 D:\Backup\creds / ACL / grants（本次未改）
```
