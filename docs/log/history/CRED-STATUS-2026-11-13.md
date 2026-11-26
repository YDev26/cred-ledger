# CredLedger 状态与下一步（2026-11-13）

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

> 历史状态快照。最新 UI、构建与文档基线见 [2026-11-14 交接](CRED-HANDOFF-2026-11-14.md)。本文中的13项测试、数据数量与 push 结论只对原记录时点负责，未在本轮复验 live。

> 用途：集中记录“自采用 GPT 多机/多 AI 授权方案后”完成项、未完成项、自动化验收覆盖、必须人工的事项和下一步建议。
> 本文只描述状态，不改 live 数据。

## 1. 当前状态

| 项 | 状态 |
|---|---|
| live 凭证夹 | `D:\Backup\creds` 已是 v3 |
| 旧夹归档 | `D:\Backup\creds-v2-2026-11-13` |
| 当前行数 | credentials 13、placements 13、identities 4、apps 3、devices 6、Game 当前 4、ai 4、ai-bindings 6 |
| audit | `D:\Backup\creds-audit\audit.jsonl` |
| 旧 audit 副本 | `C:\Users\ExampleUser\.keys\audit.jsonl`（保留，不删除） |
| grants | live 还没有 `grants.jsonl`；`ai-plan` = bindings 6 / grants 30 |
| 测试 | Debug/Release `ctest` 13/13 |
| broker | 同用户 v0，命名管道 + mock 操作；**不是安全边界** |
| 自动化验收 | `scripts\acceptance.ps1` 已跑通，全部 PASS（含 folder-check/list --folder） |
| git | 已推 origin/main（含 ROUND-09 修复、设备 id 统一、UI network P0、手册） |

自动化验收命令：

```powershell
.\scripts\acceptance.ps1 -CredFolder D:\Backup\creds
.\scripts\acceptance.ps1 -SkipLive
.\scripts\acceptance.ps1 -Configuration Release
```

报告：`build\acceptance-report.txt`

## 2. 自 GPT 方案后已完成

### 2.1 设计文档

- [CRED-DATA-MODEL-v3.md](../../design/data/CRED-DATA-MODEL-v3.md)：consumer-first、placements A、设备/网络字段
- [CRED-GRANTS-v1.md](../../design/access/CRED-GRANTS-v1.md)：grant 契约、事件链、authority epoch、约束、默认拒绝
- [CRED-GPT-RECEIPT-2026-11-13.md](CRED-GPT-RECEIPT-2026-11-13.md)
- [CRED-V3-MIGRATION-2026-11-13.md](CRED-V3-MIGRATION-2026-11-13.md)
- [CRED-GRANTS-EVALUATOR.md](../../design/access/CRED-GRANTS-EVALUATOR.md)
- [CRED-GRANTS-WRITER.md](../../design/access/CRED-GRANTS-WRITER.md)
- [CRED-PLACEMENTS-AUDIT.md](../../design/data/CRED-PLACEMENTS-AUDIT.md)
- [CRED-BROKER-v0.md](../../design/access/CRED-BROKER-v0.md)

### 2.2 v3 数据

- 生成 `credentials.jsonl`、`placements.jsonl`、`ai-identities.jsonl`
- live 已切换为 v3；旧夹完整归档
- `index/accounts/presence` 合并；旧文件不在 live 直接层
- `index.jsonl` ↔ `credentials.jsonl` 双读兼容
- service 身份移除，persona 保留，owner 映射完成
- `Game.jsonl` 原样保留

### 2.3 Grants

- 纯判定器 `cred grant-check`
- 事件链校验、严格 schema、时间窗、authority epoch
- closed actions/constraints、默认拒绝、稳定退出码
- AI `read_secret` 保守默认拒绝
- 单写入口 `grant-issue` / `grant-revoke`
- 跨进程锁 + `expected_event_id` CAS
- 坏文件/链冲突拒绝；候选临时文件校验 + 原子替换
- `proof` 只校验形状，不验签

### 2.4 Placements + audit

- `folder-git-credential` / `folder-ssh` / `folder-git-config` 消费 placements
- `cred placement-check` 只读查询
- 无 placements 的旧夹兼容放行
- audit 字段 `ts/device/credential_id/action/caller/result/note`
- CLI 提取、GUI 显示/复制均接入 audit
- audit 路径可配置：`CRED_AUDIT_DIR` > `~/.config/cred/audit-dir` > `cred_keys_dir()`
- 本机 audit 已迁到 `D:\Backup\creds-audit\audit.jsonl`

### 2.5 Broker v0

- 命名管道 `\\.\pipe\CredLedgerBroker`
- `run_id` 参与 grant 匹配
- 只支持 `proxy_exec` + `mock.status` / `mock.echo`
- allow/deny 写 `exec/broker` audit
- 不返回 credential secret
- 明确不是安全边界：同用户 AI 可绕过

### 2.6 自动化/备份

- `scripts\acceptance.ps1`
- Debug/Release 13/13
- git 备份：`642dd89`、`ae0aa72`、`6c4f6d6`、`7b7f3a4`、ROUND-09 修复提交 + 设备/UI 提交
- 已推 origin/main

### 2.7 AI × 机器管理

- `ai-identities.jsonl`：4 条（Hermes / Claude Code / Codex / Ollama）
- `ai-bindings.jsonl`：6 条 AI×机器绑定
- profile：full / manage / use_only / read_only；full 不含 modify_resource
- `models_by_device` 已落地；`model` 保留摘要
- `cred ai-plan` 生成草案 grants，不写 live grants（6/30）
- 现有 GUI 直接多两个 tab，无自定义 UI
- 详见 [CRED-AI-MACHINE-MODEL.md](../../design/access/CRED-AI-MACHINE-MODEL.md)

### 2.8 网络端点

- 设备 id 统一 `<name>-NN`：host-a-01/host-b-01/host-c-01/aliyun-gz-01/seoul-01/seoul-02；旧 id 在 aliases
- `Game` / `apps` / `devices` 共用 `network.endpoints[]`
- `devices.network` 摘要保留；endpoints 是明细/权威
- live 已种子：seoul-02（5）、seoul-01（3）、host-b-01（1）、host-c-01（1）、GitHub（3）、Gitea（1）
- `seoul-01` 已知公网 `192.0.2.24`（Hermes ROUND-08），待补进 live endpoint
- Game 官网/商店/区服待 Hermes 填
- 详见 [CRED-NETWORK-MODEL.md](../../design/data/CRED-NETWORK-MODEL.md)
- UI P0 已实现：`网络(Network)` 对话框 + 逐项/全部复制
- P1 点击跳转/主 endpoint 列仍待做：[CRED-UI-NETWORK-BACKLOG.md](../../design/ui/CRED-UI-NETWORK-BACKLOG.md)

### 2.9 手册

- [用户说明书](../../manuals/CRED-USER-MANUAL.md)
- [运维说明书](../../manuals/CRED-ADMIN-MANUAL.md)
- [开发说明书](../../manuals/CRED-DEV-MANUAL.md)
- [Hermes 操作手册](../../manuals/CRED-HERMES-MANUAL.md)

### 2.10 UI 设计 demo

- 数据：`examples/creds-demo/`（全部虚构，不含真实凭证）
- 说明：[CRED-UI-DEMO.md](../../manuals/CRED-UI-DEMO.md)
- 生成：`node scripts/make-demo-creds.mjs`
- 可用于给 GPT/设计师做 UI 评审

## 3. 未完成清单

### 3.1 安全隔离（4b）

- 独立 Windows 账号
- ACL / 受保护 IPC
- broker 服务安装/自启
- run 注册表、run 认证、防重放
- 同机 AI 的文件访问隔离

### 3.2 真实执行

- 真实部署/烧录/SSH/云 API 代理
- broker 只做 mock，不能执行真实操作
- broker 未检查资源存在性、placement、resource revision
- 没有真实 grants，也没有 `grants.jsonl`

### 3.3 信任/分发

- `proof` 验签
- 签名快照/信任锚
- Gitea 分发 grants
- SQLite/触发器迁移

### 3.4 数据/运维

- `gh-ydev26-pat` 已有 host-b placement，但主脑值为空；卡在极光代理/GCM
- `gh-player404-pat` 已归档；placement 已归档
- `gitea-host-c-store` / `gitea-host-b-dev` 已补
- `expires` 13 条全部 `null` + `meta.rotation`（6 sshkey not-applicable，7 token/pat permanent）
- `seoul-01` 公网 `192.0.2.24` 已知；OS/实例/provider 仍缺
- 跨机 audit 汇总
- 第二主脑天选 host-c：4b 后执行
- 备份恢复演练/ACL 收紧
- grants 文件位置未定
- AI `read_secret` 长期政策未定

### 3.5 代码缺口（ROUND-09）

- C1 `cred list --folder`：**已修**
- C2 `folder-check` 引用校验：**已加**
- C5 acceptance GUI 启动重试：**已加**
- C6 `models_by_device`：**已加**
- C3 `meta` 与顶层重复：暂时只 warning
- C4 Linux 跨平台：未做（当前 MSVC/Win32）

### 3.6 UX/授权管理

- grants GUI/authoring
- audit 查看 GUI/CLI
- 真实 AI/run 身份管理界面

## 4. 自动化验收覆盖 vs 必须人工

### 4.1 已自动化

`scripts\acceptance.ps1` 覆盖：

- Debug/Release 构建
- `ctest` 13/13
- live placement 抽查
- live SSH `ssh-seoul` + audit
- broker `mock.status` / 非法 operation / `read_secret` 拒绝 / `mock.echo` / revoked
- broker audit
- `ai-plan` 计数
- `folder-check` 引用检查
- `list --folder` 13 条
- GUI 启动冒烟

### 4.2 只能人工/需要你决定

**已拍板：**

- AI 权限用 `ai-bindings.jsonl`；full 不含 `modify_resource`，另设 manage。
- 凭证夹保持一个主夹 `D:\Backup\creds`。
- 第二主脑：天选 `host-c`，**等 4b 后**再做。
- `expires` 逐条填（Hermes/用户提供真实日期）。
- 新 JSONL 用现有 GUI tab，不做自定义 UI。

**仍需你拍板/提供：**

1. 是否做 4b OS 隔离（需要两个 Windows 账号/管理员权限）
2. `D:\Backup\creds` ACL 是否现在收紧
3. 非 host-a 机器的实际账号/密码/placement；`gh-ydev26-pat`、`gh-player404-pat` 缺口
4. `expires` 的真实日期
5. 10+ AI 的完整清单/provider/model/operation_ids
6. 是否允许 Hermes/CC 使用 manage profile（modify_resource）

**只能人工/真实世界：**

- 真实 Gitea push
- 真实 SSH/云 API/部署/烧录
- 凭证值是否正确、是否需要轮换
- GUI 视觉/交互是否好用（自动化只做启动冒烟）
- 真实 AI 的信任边界和 run 身份

## 5. 下一步建议

建议顺序：

1. **保持自动化验收**：每次改动后跑 `scripts\acceptance.ps1`。
2. **你只处理决策项**：上面仍需要的 1–6 条；不需要你手工跑测试。
3. **Hermes 回执**：真实 Gitea/SSH/云测试 + placements/accounts/expires/10+ AI 清单补齐。
4. **审 `ai-plan` 草案**：确认 profile/scope/operation_ids 后，再做 `grant-apply`。
5. **若提供两个 Windows 账号/管理员权限** → 做 4b：broker 独立账号 + ACL + 服务。
6. **第二主脑**：4b 后再复制到天选 host-c，并做恢复演练。
7. **最后**：签名/信任锚、Gitea 分发、跨机 audit 汇总、SQLite。

推荐优先级：

- 安全价值最高：4b OS 隔离
- 使用价值最高：真实固定代理操作 + placement 补齐
- 可延后：签名/Gitea/SQLite

## 6. 关键路径

| 项 | 路径 |
|---|---|
| live 凭证夹 | `D:\Backup\creds` |
| 旧夹 | `D:\Backup\creds-v2-2026-11-13` |
| audit | `D:\Backup\creds-audit\audit.jsonl` |
| audit 配置 | `C:\Users\ExampleUser\.config\cred\audit-dir` |
| 旧 audit | `C:\Users\ExampleUser\.keys\audit.jsonl` |
| 验收脚本 | `scripts\acceptance.ps1` |
| 验收报告 | `build\acceptance-report.txt` |
| AI 身份/绑定 | `D:\Backup\creds\ai-identities.jsonl` / `ai-bindings.jsonl` |
| AI 草案 | `cred ai-plan --folder D:\Backup\creds --out build\ai-plan.jsonl` |
| 第二主脑方案 | `docs\CRED-SECOND-MASTER.md` |
| GUI | `build\bin\Debug\CredLedger.exe` |
| CLI | `build\bin\Debug\cred.exe` |

## 7. 风险声明

- 当前 broker 不是安全边界；同用户 AI 仍可绕过直接读文件。
- 当前没有签名/防重放/独立 OS 账号。
- `placements` 数据不完整时，提取器会拒绝未登记机器。
- `grants.jsonl` 还没有真实签发，真实 AI 授权尚未启用。
- 本文是状态记录，不替代运行手册；具体命令见各专题文档。
