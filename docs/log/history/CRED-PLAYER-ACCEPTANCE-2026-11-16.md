# 维护者 验收包（2026-11-16）

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

> 读者：维护者 ｜ 执行：只在 维护者 窗口/真实桌面执行
> CC/Codex 的合成测试不能替代本页；本页不代表已通过。
> 不打印、复制或截图任何 secret/key/token/auth_key。

## 0. 前置

在 维护者 窗口、仓库根目录执行：

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/player-acceptance.ps1
```

预检应无 FAIL；`worktree` WARN 只表示有未提交文件。再确认：

```powershell
cd D:\Projects\cred-ledger
ctest --preset debug
```

期望 **23/23**。若预检 FAIL，先不要进入 Gate A–G，记录输出和 `D:\secure\ai-session.log`。

## Gate A：live CLI acceptance

**目的**：用 live 凭证夹验证 placement、SSH、审计、demo/live 分流。

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/acceptance.ps1 `
  -SkipBuild -BuildDir build/vs
```

这是 **live 模式**（不加 `-SkipLive`），会读取 `D:\Backup\creds`。期望：

- `ctest 23/23 PASS`；
- live placement / live ssh 为 PASS，不是 SKIP；
- broker allow/deny/revoke/audit PASS；
- GUI startup PASS。

证据：`build/acceptance-report.txt`、本次 `build/acceptance-*/audit/audit.jsonl`。失败时保留报告，不改 ACL 绕过。

## Gate B：AI 账号隔离

**在 AI VSCode 窗口**（`CredLedgerAI`）运行：

```powershell
cd D:\Projects\cred-ledger
powershell -ExecutionPolicy Bypass -File scripts\4b-lite\Test-AiIsolation.ps1
```

期望：

- `whoami` = `desktop-a2qbarj\credledgerai`；
- live credentials / snapshots：`DENIED`；
- 127.0.0.1:4010 和 7890 状态符合当前 gateway/代理；
- `%USERPROFILE%\.codex\config.toml` / `auth.json` 存在（AI 账号自己的占位配置）。

若 AI 能读 live 凭证夹，**立即停止**，记录 ACL；不要继续 Gate C/E/F。

## Gate C：真实 Codex 请求

在 AI VSCode 里（Codex 扩展或 Codex CLI）：

```powershell
codex exec "say ok"
```

期望：

- 返回 200/正常文本；
- `D:\Backup\creds-audit\gateway-audit.jsonl` 出现对应请求，状态 200；
- Codex 配置/auth 只有占位 `cred-local-codex`，没有真实 key；
- 失败时记录 audit 的 code/status、gateway 日志；若是 grant/模型/路径错误，不要改 helper 或 ACL 绕过。

## Gate D：托盘 / 计划任务

在 CredLedger GUI → **AI Access**：

1. 启用托盘，关闭主窗口 → 应隐藏而不是退出；
2. 双击托盘 → 恢复；
3. 右键 → 开始/停止/状态/退出；
4. 启动受管任务，制造 4010 端口冲突，确认不会误杀外部进程；
5. 退出 AI Access，确认进程/任务状态符合预期。

证据：托盘截图（不含 secret）、任务状态、`D:\secure\gateway-task.log` 末尾固定码。
若图标创建失败、任务无法验证或端口被外部占用，按固定错误码记录，不强行停止外部进程。

## Gate E：opencode 真实 home/live

1. 生成预览（不要直接改 live home）：

```powershell
node scripts\configure-opencode.mjs --target D:\secure\opencode-preview\opencode.json
```

2. 核对 placeholder、provider、`/cred/opencode/v1`；确认后按脚本要求使用
   `--apply --expected <sha256或absent> --confirm`。
3. 使用 live 身份/binding/grant 和真实 opencode CLI/扩展发请求。
4. 检查 provider 配置只有 placeholder，真实 key 不在 home/日志/上下文；
5. 检查 gateway audit 与 route/model/grant 拒绝路径。

失败时不要覆盖已有 config；保留 backup 并记录错误码。真实 home ACL/备份权限由 维护者 验收。

## Gate F：原生端点 E2E

按 [原生端点设计](../../design/access/CRED-NATIVE-ENDPOINT.md)：

1. 使用独立的原生配置（监听 4011，禁止 4010）；
2. 启动原生端点，确认 4011 只绑定 127.0.0.1；
3. 让 Codex 使用对应 baseURL，执行一次最小真实请求；
4. 检查 identity/binding/run/device/grant/model/revision/service.api 拒绝路径；
5. 检查响应 key 回显脱敏、审计、停止/重启。

若没有可用的 live 配置，标 **SKIP**，不要用假配置冒充 PASS。

## Gate G：审计 / ACL / 多屏 DPI

- 审计窗口筛选 client/resource/service/model/result，分页/合并排序；
- 导出当前页，确认不能覆盖源审计文件；备份/锁/CAS/原子替换；
- 确认导出不含 body/header/query/secret/raw JSON；
- 用 `scripts\verify-keys-acl.ps1` 检查凭证根 ACL；
- 多屏/DPI：主屏、副屏、不同缩放，检查窗口/表格/详情/模态焦点/长表单滚动；
- 审计 symlink fixture 当前因 Windows 账号权限 SKIP；如有权限，补跑并记录。

## 证据与停止条件

证据目录建议：

```text
build/player-acceptance-<timestamp>/
```

保存：命令输出、audit 的固定字段、任务状态、截图（不含 secret）、失败退出码。

立即停止：

- 任何 secret/key/token 出现在屏幕、日志、截图、配置或 AI 上下文；
- AI 账号能读 live 凭证夹/快照；
- gateway 端口被不可验证进程占用且无法安全确认；
- ACL/任务状态被意外修改。

## 结果表

| Gate | 结果（PASS/FAIL/SKIP） | 证据 | 备注 |
| --- | --- | --- | --- |
| 0 预检/CTest |  |  |  |
| A live CLI |  |  |  |
| B AI 隔离 |  |  |  |
| C Codex |  |  |  |
| D 托盘/任务 |  |  |  |
| E opencode |  |  |  |
| F 原生端点 |  |  |  |
| G 审计/ACL/DPI |  |  |  |

维护者 签字/日期：__________

## 边界

- 本页只给步骤；CC 未执行 live 验收。
- 不改 credential helper/ACL 绕过隔离；不把 维护者 SSH key 复制给 AI 账号。
- 合成测试 23/23 只是前置，不是 live PASS。
