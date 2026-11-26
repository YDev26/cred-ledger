# ROUND-31 今晚 GPT 2 小时任务清单（A 全部 + app/service 设计）

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

> 读者：GPT/Codex + 维护者。仓库：
> `d:\Projects\cred-ledger`
> 状态口径：[状态板](CRED-STATUS-BOARD-2026-11-16.md)。
> 完整剩余清单：[ROUND-30 剩余清单](CRED-ROUND-30-REMAINING-WORK.md)。
> 本页把 A 组 A0–A15 全部列出，不合并、不省略；其中 A0–A8 是 维护者 实机/live，
> GPT 不能代跑，只能协助脚本/日志/修复。

## 0. 复制给 Codex 的开场白（英文）

```text
You are the GPT/Codex executor for the CredLedger project. Repository:
d:\Projects\cred-ledger

Read first:
1) docs\CRED-ROUND-31-GPT-2H.md — tonight's ~2-hour task list
2) docs\CRED-ROUND-30-CODEX-HANDOFF.md — issuance-usability background and constraints
3) docs\CRED-STATUS-BOARD-2026-11-16.md — the single source of truth for status

Tonight's goal: finish the A-group items that can be done in code/design (A9–A15),
and produce a design comparison for the app/service authorization model (design only,
no semantic changes). A0–A8 are 维护者 live/desktop acceptance gates: do not run them
on the user's behalf and do not mark them complete. Do not perform S1/S2 either
(BeeAPI key rotation, D4 cleanup). sccache is out of scope tonight (side effects,
low payoff).

Before starting, discuss and confirm the order and scope with me. For every item,
report which files changed, test results (Debug build + `ctest --preset debug`,
expected 23/23), anything unfinished, and whether 维护者 live verification is needed.
Do not read, write, or print live secrets/tokens/auth_keys; do not modify
D:\Backup\creds; do not weaken gateway/grant-check; do not merge main.
```

## 1. 范围与事实（先对齐，避免误报完成）

- **A0–A8：维护者 实机/live 验收**。GPT 不能运行真实桌面、真实凭证、Codex 客户端、
  ACL/任务计划；GPT 只能写检查脚本、分析日志、在 维护者 报告失败后修代码。
- **A9–A15：GPT 可做的代码/设计任务**。
- **app/service 授权模型：今晚只出设计对比，不改 grant/evaluator/broker 语义**。
- **S1/S2：维护者 操作**（BeeAPI key 轮换、D4 残留清理），GPT 不代做。
- **sccache：今晚不做**；不是零副作用，见第 6 节。
- 合成测试通过 ≠ live 验收通过；任何 Gate 结果只由 维护者 的真实执行决定。

## 2. A 组完整清单（A0–A15）

### 2.1 A0–A8：维护者 实机/live（GPT 只协助）

| 编号 | 项目 | 作用 | 怎么验收 | GPT 能做什么 |
| --- | --- | --- | --- | --- |
| A0 | Gate 0 预检签名 | 确认机器、构建、Node、任务计划、ACL 基线干净；否则后续 live 结果无意义 | 维护者 账号运行 `scripts/player-acceptance.ps1`，无 FAIL；`ctest --preset debug` 23/23；记录时间/HEAD | 修检查脚本、解释输出；不能代签 |
| A1 | Gate A live CLI acceptance | 用 live `D:\Backup\creds` 验证 placement、SSH、审计、broker allow/deny/revoke，以及 demo/live 分流 | `scripts/acceptance.ps1 -SkipBuild -BuildDir build/vs`（不加 `-SkipLive`）；live placement/ssh 为 PASS；broker/GUI 启动 PASS | 读报告、定位失败、修代码；不读/打印 secret |
| A2 | Gate B AI 账号隔离 | 证明 `CredLedgerAI` 读不到 live 凭证/快照/审计 | 在 AI VSCode 窗口跑 `scripts\4b-lite\Test-AiIsolation.ps1`；`whoami=credledgerai`；live roots DENIED | 修隔离脚本/ACL 代码；不能绕过 ACL |
| A3 | Gate C 真实 Codex 请求 | 证明 Codex → 4010 gateway → grant/model → 上游可用 | AI 窗口 `codex exec "say ok"`；返回正常；audit/grant 可关联 | 读 gateway/audit 日志、定位，不打印 key |
| A4 | Gate D 托盘/计划任务 | 验证关闭到托盘、双击恢复、右键启停、任务启动/停止、端口冲突 | 真实桌面操作 + 任务计划；无崩溃/端口残留 | 修托盘/任务代码；不能代操作桌面 |
| A5 | Gate E opencode home/live | 验证 adapter、真实 home 写入、live 身份/binding/grant、CLI/扩展请求 | 配置 opencode；发真实请求；home/ACL 符合预期 | 修 adapter/配置代码；不写 live home |
| A6 | Gate F 原生端点 E2E | 验证 native 4011 Responses 端点接真实 Codex/BeeAPI/代理 | 真实 baseURL/凭证/代理请求；200/正常响应；审计关联 | 修 native endpoint；不代发真实请求 |
| A7 | Gate G 审计/ACL/多屏 DPI | 验证审计导出保护、真实 ACL、多屏/高 DPI 布局 | 审计导出/替换测试；ACL 检查；多屏拖窗 | 修 UI/ACL 代码；不能代验桌面 |
| A8 | 修复 Gate 失败 | 把真实环境差异变成最小修复，避免“合成全绿、实机不可用” | 每个失败项有复现、修复、回归；重跑对应 Gate | 等 维护者 报告后修代码/测试 |

### 2.2 A9–A15：GPT 代码/设计任务

| 编号 | 任务 | 作用 | 验收标准 | 关键文件/边界 |
| --- | --- | --- | --- | --- |
| A9 | 签发前 route 可用性预检 | 选动作/操作时结合当前 route 标出必需项；缺 `proxy_exec` 等时警告/阻止，避免签出立刻 403 的 grant | 合成 route 需要 `proxy_exec + http.request`；只选 `use_credential` 时 Issue 前明确警告/阻止；选 `proxy_exec` 后通过；CTest 23/23 | `CredPermissionDialog.cpp`、`CredGrantScopeDialog.cpp`、`cred/CredGrantWrite.cpp`；不改 schema/不放宽校验 |
| A10 | 签发后可用性结果 | 成功摘要显示“可用于 `/cred/codex`”或“缺少什么/未验证 route”，不只“已保存” | 可用/缺项/未验证三态合成测试；不显示 secret/placeholder | 与 A9 共用 route 要求；成功摘要只读 |
| A11 | 权限历史分组 | 默认只看有效 grant，撤销/过期进历史视图并显示计数，避免旧 host-b/human grant 混淆 | 默认 active；历史筛选/计数；Grant ID/Run/Device 保留；撤销/续期仍工作；不改 schema/审计 | `CredPermissionDialog.cpp`；列表/筛选/选择逻辑 |
| A12 | 未限制模型空态 | binding/grant 未限制模型时显示“允许所有模型”，不要只给空列表 | 空列表显示 unrestricted；可加建议模型；有限名单不可清空放宽；测试 | `CredGrantScopeDialog.cpp`、模型表单；不改模型语义 |
| A13 | `grant-check` 拒绝原因排序 | 没有 active grant 匹配动作时，明确说“没有可用授权允许该动作/操作”，不要指向旧 revoked grant | 新拒绝码/消息；active-but-wrong-action + old-revoked-correct-action 测试不再误报 revoked；合法 allow 不变 | `cred/CredGrants.cpp`、evaluator 测试；改动要小而可测 |
| A14 | T6 完整动态 DPI | 高 DPI/多屏下控件不裁切、不重叠 | 先给最小修复方案；合成布局测试 + 维护者 多屏验收；2h 内做不完要明确交接 | `theme::`/`Layout` 相关代码；不做全 UI 重设计 |
| A15 | Human UI 整合 | 统一 AI/人工签发入口，减少选错；Human 入口当前保留 | 先给统一流程设计；是否合并由用户拍板；若实现，保留 issuer/writer 语义与测试 | `CredPermissionDialog.cpp`、`CredPermissionForms.cpp`；不删除 Human 入口除非用户明确同意 |

## 3. 2 小时时间盒（GPT 可和你再调整）

| 时间 | 任务 | 说明 |
| --- | --- | --- |
| 0:00–0:35 | A9 + A10 | 同一套 route 要求模型，先打通预检和结果 |
| 0:35–0:50 | A13 | 判定器 + 测试，改动小但要有新拒绝码 |
| 0:50–1:05 | A12 | 模型空态/建议模型 |
| 1:05–1:35 | A11 | 历史分组 + 计数 + 筛选 |
| 1:35–1:50 | app/service 设计对比 | 只出设计，不改语义 |
| 1:50–2:00 | A15 设计 / A14 现状调查 | 做不完就交接，不算 DONE |

> A0–A8 不计入 GPT 2 小时；是 维护者 并行任务。若 GPT 提前完成 A9–A13，再继续 A11/A14/A15。

## 4. app/service 授权模型：今晚只出设计对比

目标：回答“AI 能否直接拿 app/service 账号，而不只是 credential”。

GPT 产出：`docs/CRED-APP-SERVICE-GRANT-MODEL.md`（或本页追加一节），至少对比：

1. **Credential-only（现状）**：grant 只指向 credential；app/service 通过 credential 的
   `service_id`/`app_id` 关联。改动最小，推荐先维持。
2. **App/service 作为一等 grant 资源**：新增 `resource_type=app|service`；需要改
   schema/closed sets、evaluator、planner、broker、UI、审计。风险：AI 可能直接获取
   app/service 自身的 token/auth_key；需要新的秘密边界。
3. **混合/约束模型**：grant 仍指向 credential，但附带 `app_id/service_id` 约束；
   改动中等，需明确匹配规则和迁移。

每个方案写清：能做什么/不能做什么、威胁变化、schema/evaluator/broker/UI 影响、
迁移成本、测试面、建议。**今晚不改代码**，等用户拍板。

## 5. 维护者 并行清单（GPT 不代跑）

- A0 Gate 0 预检；
- A1–A7 Gate A–G；
- A8 汇总失败并交给 GPT/CC 修；
- S1 BeeAPI 真实 key 轮换（清除文件 ≠ 轮换；key 仍有效）；
- S2 D4 残留清理（3 个 Windows 凭据、2 个 SSH key、AIDM/spec-kit 冲突 remote）。

维护者 执行时不要打印/截图 secret；失败保留报告，不改 ACL 绕过。

## 6. sccache 说明与决定

- PCH = 预编译头；`/MP` = 多进程编译。项目已用两者，干净构建约 **14.5 秒**。
- sccache/ccache 缓存编译产物，适合编译很慢、频繁全量重建的大项目；这里收益很小。
- 不是零副作用：多一个外部工具/缓存目录、缓存失效/污染风险、CI 与本地环境差异、
  调试复杂度、缓存清理策略；对 14.5 秒构建性价比低。
- 决定：**今晚不做**。以后若要试，只做本地可选实验：先测 before/after，不写入
  默认构建/CI，不改用户机器前置条件。

## 7. 边界（GPT 必须遵守）

- 不读/写/打印 live secret、token、auth_key、placeholder；
- 不修改 `D:\Backup\creds` 下 grants/credentials/bindings/ACL；
- 不绕过 `grant-check`、gateway、审计或秘密掩码；
- 不改 grant schema/CLI 语义（app/service 设计也不改）；
- 不合并 main、不改写历史；AI 账号无 push 权限时由 Player/CC 推送；
- 所有测试用合成/临时数据；合成通过不等于 live 验收。

## 8. 交付格式

每项提交时写：

- 改了哪些文件；
- 新增/修改测试及结果（Debug 构建 + `ctest --preset debug`，期望 23/23）；
- 未完成/未验证项；
- 是否需要 维护者 实机验证。

## 相关

- [ROUND-30 剩余清单](CRED-ROUND-30-REMAINING-WORK.md)
- [GPT/Codex 签发任务包](CRED-ROUND-30-CODEX-HANDOFF.md)
- [状态板](CRED-STATUS-BOARD-2026-11-16.md)
- [维护者 验收包](CRED-PLAYER-ACCEPTANCE-2026-11-16.md)
