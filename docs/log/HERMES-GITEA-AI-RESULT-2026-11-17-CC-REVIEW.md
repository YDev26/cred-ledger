# CC 复核：Hermes Gitea 结果与 GCM 修正（2026-11-17）

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

> 复核对象：`docs/log/HERMES-GITEA-AI-RESULT-2026-11-17.md`
> 复核人：CC（Claude Code）
> 结论：Hermes 的技术结果 **PASS**；发现并修复了一个 ExampleUser GCM 副作用。
> 本文件不含 token/密码；未提交工作区其他变更。

## 1. 复核通过项

- `ai-codex` 专用 Gitea 账号（非站点管理员）；
- token（`write:repository, write:user`）；
- 三个 repo 的 collaborator write、read/fetch/push dry-run；
- 临时建仓/删除；
- `Test-AiIsolation.ps1`：creds/snapshots 仍 DENIED；
- dry-run 探针分支 `ai-codex-perm-probe` 未实际创建；
- 临时 token 文件已零化，日志无 token 值，`C:\ProgramData\ai-gitea-tmp` 已清理。

## 2. 发现并修复：ExampleUser GCM 目标被覆盖

Hermes 在 ExampleUser 的 Windows 凭据管理器写入了
`git:http://192.0.2.14:3000`，用户为 `ai-codex`；这会覆盖原本的 `player`
GCM 身份。人类 Git 仍走 URL 专用 `cred.exe` helper，所以普通 Git 未中断，
但其他依赖 GCM 的工具可能以 AI 身份访问 Gitea。

修正：

- 用 live `gitea-host-a-push` 恢复 ExampleUser 的
  `git:http://192.0.2.14:3000` 为 `player`；
- 通过 Windows Credential Manager API 写入，token 仅内存传递；
- 验证 `cmdkey` 显示 `User: player`；
- 验证强制走 GCM 的 `git ls-remote` rc=0；
- AI 的 token 仍只在 `CredLedgerAI` 凭据管理器（按其回执）。

修复脚本（未跟踪）：
`scripts/4b-lite/Restore-PlayerGiteaCredential.ps1`

## 3. 残留/待确认

- ExampleUser 仍有 `gitea-ai-codex-web` 网页登录密码目标；如不需要 UI 登录可删除。
- AI token scope 含 `write:user`；按“不限制仓/建仓”的决定保留；若以后收紧可重签 token。
- ExampleUser 的 GCM 目标已恢复；AI 侧 GCM 目标无法从 ExampleUser 会话直接检查，
  需 Codex/AI 窗口确认 `git ls-remote` 仍成功（Hermes 结果已记录 PASS）。
- `C:\Users\Public\ai-gitea-result.log` 与 `ai-push-result.log` 仅含 rc/ref/长度，
  无 token；保留作证据。
- 当前工作区约 2500+ 个 Codex 重组变更未提交；本复核未 stage/commit/push。

## 4. 当前可用性

- Codex/CredLedgerAI：按 Hermes 回执，可用 `ai-codex` token 访问/推送三个 repo，
  可建仓（自己的命名空间）。
- 人类 ExampleUser：Gitea Git 走 `cred.exe` helper + `player` token；GCM 目标已恢复。
- live 凭证/ACL/grants 未改；`D:\Backup\creds` 对 AI 仍 DENIED。

secret: 未包含。
