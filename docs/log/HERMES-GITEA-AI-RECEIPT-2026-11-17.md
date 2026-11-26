# 给 Hermes 的回执：CredLedgerAI 专用 Gitea 账号（2026-11-17）

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

> 读者：Hermes。授权人：维护者（项目所有者）。
> 性质：**一次性窄授权**，只用于给 Windows 账号 `CredLedgerAI` 配置 Gitea Git 凭据；
> 不改变 live 数据、ACL、grants 或授权模型。
> 注意：当前工作区有 Codex 的大规模目录重组（约 2500+ 未提交变更）；
> 本回执只新增文档，不要 stage/commit/push 其他变更。

## 0. 先看清权限边界

现有 Hermes 临时授权**不包含**创建 Gitea 用户/token 或修改 Git helper：

- Hermes 是 `ai-hermes` 身份记录 + 维护者 窗口里的操作者，不是 Gitea 管理员；
- `gitea-host-a-push` 是 `player` 的 `write:repository` token，**不是 Gitea 管理员**；
- 现有回执禁止 Hermes 修改 Git helper/ACL/4b 账号；
- Hermes 可以在 维护者 窗口**启动** AI 窗口（`Start-AiSession.ps1`），
  但不能以 `CredLedgerAI` 身份执行命令；
- Token 不能经过聊天/回执/日志转交。

因此本任务拆成三段：**Hermes 编排/记录；Player/人类创建账号/token 并输入 GCM；
CredLedgerAI 窗口执行 Git 验证。** 如果 Hermes 实际拥有 Gitea 管理员权限，
也仍按下面的“人工步骤”执行，并在回执中记明授权来源。

## 1. 背景与决定

Codex 以 `CredLedgerAI` 运行，需要访问 Gitea
`http://192.0.2.14:3000`：

- `player/cred-ledger`
- `player/CloudConnectivity`
- `player/DevelopmentExample`

维护者 决定：**不限制仓、不限制建仓**，给 AI 一个**专用 Gitea 账号**，
不使用人类 `player` 的 `gitea-host-a-push` token。

## 2. 分工

| 任务 | Hermes | Player/人类 | CredLedgerAI 窗口 |
| --- | --- | --- | --- |
| 创建专用 Gitea 账号/密码 | 只有确有管理员权限且 维护者 授权时 | 是（Gitea UI） | 否 |
| 给三个 repo write/建仓权限 | 同上 | 是 | 否 |
| 创建 PAT/记录 scope | 同上 | 是 | 否 |
| 启动 AI 窗口 | 是（维护者 窗口） | 是 | — |
| 配置 AI Git/GCM | 否 | 人类在 AI 窗口输入 token | 是（GCM 弹窗） |
| 运行 `Configure-AiGitea.ps1` | 否（脚本拒绝非 AI 账号） | 否 | 是 |
| `git ls-remote`/push dry-run | 只能收集脱敏输出 | 可观察 | 是 |
| 确认建仓权限 | 否 | 是（Gitea UI） | 否 |
| 写回执 | 是（不含 secret） | 批准 | 否 |
| commit/push 仓库 | 否 | 仅在明确要求时 | 否 |

## 3. 禁止

- 不复用 `gitea-host-a-push` 或 维护者 的 live Git helper；
- 不把 token/密码写进回执、聊天、日志、Git 或命令行；
- 不把 `D:\Backup\creds`、维护者 SSH 私钥复制到 AI；
- 不给 `CredLedgerAI` Windows 管理员；
- 不改 ACL、live grants/credentials、授权逻辑；
- 不 stage/commit/push 当前 Codex 重组的工作区；
- 不把 token 作为聊天交接内容。

## 4. 执行步骤

### A. Gitea 侧（仅 Player/人类，或确有管理员权限的 Hermes）

1. 创建专用账号 `ai-codex`（名称可调整），正常密码，不给站点管理员。
2. 给正常 repo 创建/推送/拉取权限：
   - 三个 repo 作为 collaborator（write）；或
   - 建到自己的命名空间；若要建到 `player` 组织/名下，加入组织并给建仓权限。
3. 创建 PAT：repo 读写 + 建仓所需 scope；记录 token 名称/ID/scope，
   **不记录 token 值**。

### B. AI 窗口（维护者 启动，Token 只在这里输入）

1. 在 维护者 窗口运行：
   ```powershell
   cd D:\Projects\cred-ledger
   .\scripts\setup\4b-lite\Start-AiSession.ps1
   ```
   输入 `EXAMPLE-PC\CredLedgerAI` 密码；不要在聊天/回执记录密码。
2. 在 AI 窗口确认 `whoami` = `desktop-a2qbarj\credledgerai`。
3. 运行：
   ```powershell
   powershell -NoProfile -ExecutionPolicy Bypass -File .\scripts\4b-lite\Configure-AiGitea.ps1
   ```
   Token 只在 GCM 弹窗输入；不写入脚本/仓库/聊天。
4. 如果脚本路径因重组变化，按实际路径；脚本只允许 AI 账号运行。

### C. 验证

在 AI 窗口：

```powershell
git ls-remote http://192.0.2.14:3000/player/cred-ledger.git
git ls-remote http://192.0.2.14:3000/player/CloudConnectivity.git
git ls-remote http://192.0.2.14:3000/player/DevelopmentExample.git
```

在一个 AI 可写的 clone 里：

```powershell
git fetch --dry-run
git push --dry-run origin HEAD
```

建仓权限：维护者 用专用账号在 Gitea UI 创建临时空仓并删除（或确认 New Repository
表单可用）；未实际验证就记 `UNVERIFIED`，不要写 PASS。

最后：

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/4b-lite/Test-AiIsolation.ps1
```

确认 `D:\Backup\creds`、audit、snapshots 仍为 `DENIED`。

## 5. 回执格式

```text
标题：CredLedgerAI Gitea 专用账号接驳
日期/执行人：Hermes
授权来源：维护者 2026-11-17
Gitea 账号：ai-codex（不写 token 值）
Token 名称/ID/scope：...
三个 repo 的 read/fetch/push：PASS/FAIL/SKIP
建仓权限：PASS/UNVERIFIED（临时仓名/是否删除）
AI 窗口 whoami：...
Test-AiIsolation：...
维护者 helper：未改变（记录 baseline/after）
未验证：...
回滚：撤销 token/账号权限、删除 AI GCM 条目
secret: 未包含
```

证据只允许：账号名、Gitea 用户名、host、repo 路径、token 名称/scope、命令文本、
退出码、ref 名称/计数、`Read access OK`、GCM target 名称。禁止 `git credential fill`/
`get` 输出、Authorization header、带 `user:pass@` 的 URL、token 值、截图中的 token。

## 6. 阻塞处理

- Hermes 无 Gitea 管理员权限：停在 Gitea 侧，报告需要 维护者 创建账号/token；
- Hermes 不能进入 `CredLedgerAI` 窗口：只启动/协调，token 由人类在 AI 窗口输入；
- GCM 不可用或 HTTP 被拒：记 `BLOCKED`，不要改用明文 store、不要关闭 TLS/代理；
- 遇到 ACL/账号/权限冲突：停止并报告，不要绕过；
- 不把 token 放到回执/聊天。

## 7. 回滚

- 在 Gitea 禁用/删除专用 token/账号权限；
- 在 `CredLedgerAI` 删除对应 Windows 凭据管理器/GCM 条目；
- 还原 AI 账号先前 `user.name/user.email`（如记录过）；
- 不修改 `D:\Backup\creds`/ACL/grants；
- 不提交当前重组工作区。

## 8. 当前工作区保护

- 分支 `fix/round29-gateway-security-20261115`，HEAD `29b65b2`；
- 约 2,579 行未提交状态、2,554 个文件变更；不要 `git add -A`/commit/push/stash/clean；
- 本回执和 `scripts/4b-lite/Configure-AiGitea.ps1` 保持未跟踪，由 维护者 决定是否纳入重组提交。
