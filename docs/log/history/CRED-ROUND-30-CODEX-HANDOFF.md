# ROUND-30 给 GPT/Codex 的任务包：签发可用性

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

> 读者：GPT/Codex。目标：把“签发成功但实际 403”的流程问题修掉。
> 本任务包自包含；不需要 维护者 再逐条解释背景。
> **今晚 2 小时完整队列见 [ROUND-31 GPT 任务清单](CRED-ROUND-31-GPT-2H.md)**；
> 本页是 A9/A10/A13 的背景细节，不要只看本页而漏掉 A0–A15。
> 状态口径：[状态板](CRED-STATUS-BOARD-2026-11-16.md)；
> 完整剩余清单：[ROUND-30 清单](CRED-ROUND-30-REMAINING-WORK.md)。

## 0. 代码基线

- 仓库：`D:\Projects\cred-ledger`
- 分支：`fix/round29-gateway-security-20261115`
- 构建/测试：
  ```powershell
  cmake --build --preset debug
  ctest --preset debug
  ```
  当前基线 **23/23**。
- 关键文件：
  - `CredLedger/src/CredPermissionDialog.cpp`（权限主窗口、候选摘要、Issue）
  - `CredLedger/src/CredGrantScopeDialog.cpp`（动作/操作/模型范围编辑器）
  - `CredLedger/src/cred/CredGrantWrite.cpp`（`grant_scope_subset`）
  - `scripts/cred-gateway.mjs`（gateway 调用 `grant-check` 的真实参数）
  - `CredLedger/src/cred/CredGrants.cpp`（`StaticMatch` / `evaluate_grants` 拒绝排序）
  - `tests/cred_ui_tests.cpp`、`tests/cred_grant_write_tests.cpp`、`tests/opencode_gateway_tests.mjs`

## 1. 真实问题（2026-11-16）

用户在主窗口用 `选择允许动作…` 签发了：

```text
grant-ui-abc3...
ai-codex / codex-host-a / host-a-01 / beeapi-shared
actions = use_credential
operations = http.request
```

界面显示签发成功，但 gateway 对 `/cred/codex` 固定执行：

```text
--action proxy_exec --operation-id http.request
```

因此该 grant 实际 403。用户随后重签：

```text
grant-ui-e0b9...
actions = use_credential, proxy_exec
operations = http.request
```

`grant-check` 才 allow。说明“签发成功”和“该 route 可用”是两件事。

另有一个误导：abc3 有效时，`grant-check` 报的是更早的已撤销 grant
`grant-ui-d0bc...` 的 `grant_revoked`，因为 `StaticMatch` 先按 action 过滤，
只有旧 grant 匹配 `proxy_exec`。

## 2. Task 1（优先）：签发前 route 可用性预检

**目的**：用户在范围编辑器里选动作/操作时，能看到“当前 route 需要什么”；
缺少必需项时警告或阻止，不能签出一份立刻 403 的 grant。

要求：

- 范围编辑器（或主窗口 Issue 前）显示当前 route 的必需动作/操作/资源/模型条件；
- `proxy_exec` 等缺项要明确标红/警告，而不是只显示“已保存”；
- 无法确定 route 时，不能假装可用：显示“未验证 route”，并允许用户显式继续或取消；
- 不改变 grant schema，不放松 `grant-check`/gateway 校验；
- 不把 gateway 配置中的敏感内容（path/token/placeholder）显示或写日志；
- 保留现有 `选择允许动作…` 和 Human 入口，不做全量 UI 重设计。

实现建议（供参考，可自行设计）：

- 从 gateway 配置读取 route 的 `subject_id/run_id/node/credential_id` 与固定检查参数，
  仅提取“required_actions/required_operations”；测试使用合成配置，不读 live；
- 或提供一个只读的“route 要求”输入/选择器，避免 UI 直接绑定 live 配置路径；
- 复用 `grant_scope_subset` 做范围校验，不复制授权规则。

验收：

- 合成 UI 测试：route 需要 `proxy_exec + http.request`，只选 `use_credential` 时
  Issue 前出现明确警告/阻止；选 `proxy_exec` 后通过；
- 现有 23/23 保持；新增测试只用临时/合成文件；
- 不写 live grants/credentials/config。

## 3. Task 2（优先）：签发后“该 route 是否可用”结果

**目的**：成功摘要不只显示 grant_id/scope，还显示：

- “可用于 `/cred/codex`”，或
- “不满足 route：缺少 proxy_exec / 操作 / 模型限制”，或
- “未验证 route（没有配置）”。

要求：

- 只做只读判定，不自动签发/撤销；
- 与 Task 1 共用同一套 route 要求解析；
- 结果措辞可本地化（中文默认，`CRED_UI_LANG=en` 走英文词表）；
- 不显示 secret/auth_key/placeholder。

验收：合成 UI 测试覆盖“可用/缺少动作/未验证”三种结果；CTest 23/23。

## 4. Task 3（随后）：`grant-check` 拒绝原因排序

**目的**：没有 active grant 匹配请求动作时，返回可行动的原因，而不是旧 revoked grant。

现状：`StaticMatch` 含 `HasAction`，所以 abc3（active，但无 `proxy_exec`）根本不进入
候选；唯一匹配的是旧 d0bc（revoked），最终报 `grant_revoked`。

要求：

- 区分“静态主体/run/node/resource 匹配但没有 active grant 允许该动作”与
  “匹配的 active grant 都过期/撤销”；
- 新拒绝码/消息要稳定、可测试，例如 `action_not_allowed` 或
  `no_active_grant_for_action`（具体命名由 Codex 定，但要写文档）；
- 不能改变合法请求的 allow 结果；
- 增加 evaluator 测试：active-but-wrong-action + old-revoked-correct-action 场景，
  期望不再把旧 revoked 当成当前问题。

## 5. Task 4（后续候选，不在本批强制）

等用户开始 UX 阶段再做：

> 状态（2026-11-17）：ROUND-31 已实现 A11、A12、A15、A14/T6 代码/合成；
> 仅英文长文案、屏幕阅读器、多屏实机等仍待 维护者。以下保留为历史任务背景。

- 权限历史分组（有效 / 已撤销 / 已过期）；
- 未限制模型时显示“允许所有模型”；
- 统一 AI/人工签发表单，减少入口选错；
- 完整动态 DPI（T6）；
- 英文长文案/屏幕阅读器/多屏实机打磨。

## 6. 边界（必须遵守）

- 不读/写/打印 live secret、token、auth_key、placeholder；
- 不修改 `D:\Backup\creds` 下的 live grants/credentials/ACL；
- 不绕过 `grant-check`、gateway、审计或秘密掩码；
- 不改 grant schema/CLI 语义，除非先写设计并获用户确认；
- 不合并 main、不改写历史；AI 账号无 push 权限时由 Player/CC 推送；
- 所有新增测试用合成/临时数据；合成通过不等于 live 验收；
- S1（BeeAPI key 轮换）、S2（D4 残留清理）、Gate A–G 是 维护者 操作，不要代做。

## 7. 交付格式

每个 Task 提交时写一份简短回执（可追加到本文件或新 receipt）：

- 改了哪些文件；
- 新增/修改的测试及结果（CTest 23/23 + 新增用例）；
- 未做/未验证项；
- 是否需要 维护者 实机验证。

## 8. 验收命令

```powershell
cmake --build --preset debug
ctest --preset debug
```

若动 gateway 参数或 Node 测试，再运行：

```powershell
ctest --preset debug -R opencode
node tests/opencode_gateway_tests.mjs
```

（Node 测试以 CTest 注册为准；不连接公网、不使用真实 key。）
