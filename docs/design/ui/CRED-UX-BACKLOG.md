# UX 优化 backlog（项目稳定后）

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 路径：`docs/design/ui/CRED-UX-BACKLOG.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-UX-BACKLOG.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> 状态：UX-A–I 已完成代码与合成验证；ROUND-31 A9–A15（route 预检/结果、历史分组、
> 模型空态、拒绝排序、动态 DPI、AI/Human 导航）也已完成代码/合成；真实视觉、键盘、
> 鼠标、多屏/DPI 与可访问性待 维护者。逐项见 [ROUND-31 回执](../../log/history/CRED-ROUND-31-GPT-RECEIPT.md)。
> 来源：维护者 在 2026-11-15 试用权限签发时的反馈；详细工作单见
> `_briefs/凭证管理器/ROUND-29-补充-权限签发人类友好-给CodexGPT.md`。
> UX-A–F（签发对象、选择、拒绝详情、模型、有效期）见 [安全修复回执](../../log/history/CRED-ROUND-29-GATEWAY-SECURITY-RECEIPT.md)；UX-G 新手说明见 [UX-G 回执](../../log/history/CRED-ROUND-29-UX-G-RECEIPT.md)。UX-H 统一样式与 UX-I 国际化已完成代码/合成；真实视觉、键盘、多屏与可访问性待 维护者；本页不把合成通过当作实机验收。

## 1. 新手贴士：动作 / 操作 / 资源 / 模型（代码/合成完成）

很多新手会把“代理执行 / HTTP 请求”当成要手填的固定文字。应在 UI 里直接解释：

| 概念 | 示例 | 说明 |
| --- | --- | --- |
| 资源 Resource | `beeapi-shared` | 对哪个 credential / device / app / game |
| 动作 Action | `proxy_exec`（代理执行） | 允许 AI 做什么；由 CredLedger 代执行 |
| 操作 Operation | `http.request`（HTTP 请求） | 具体的协议操作；不是 URL/协议输入框 |
| 模型 Model | `gpt-6-sol` | 可选的模型白名单 |

当前交付：

- 权限主窗口首次打开显示可收起的四层概念说明，F1 可重新展开并定位；收起状态仅本次进程记住，重启后恢复显示，不写用户配置。
- 候选与选中 grant 显示自然语言摘要，并保留 binding/run/device/operation/model/expiry 等原有精确范围；grant 列表条目提供说明 tooltip。
- 人工签发表单随主体/资源/动作/操作/模型选择更新只读草案摘要；无效操作/模型输入显示检查提示，草案不是有效授权。
- 人工签发与模型表单提供说明按钮/F1 和字段 tooltip；关闭帮助保留输入与原校验消息。
- 本项不更改既有签发确认/校验；错误字段反馈沿用 UX-D/F 等现有实现，不声称完成 UX-H 的统一样式/可访问性。tooltip 的鼠标体验、真实按键、多屏/DPI 与布局由 维护者 验收。

## 2. 模型选择（已完成合成验证）

- 当前：绑定/grant 上限生成勾选列表，有限模型不可清空放宽；支持全选/全不选、允许范围内自定义追加和高级文本 fallback。
- 已交付：
  - 从 binding/grant 允许范围生成**默认勾选列表**；
  - 全选/全不选；
  - 自定义模型追加（校验）；
  - 有限名单不能清空解除；
  - 保留文本输入作为 fallback。

## 3. 有效期选项（已完成合成验证）

- 当前：完整预设与自定义小时/天，永久二次确认并记入既有事件 reason；AI 不超过绑定上限。人工永久采用既有时间字段支持的 3000 年上限，UI 明示。
- 已交付：
  - 15 分钟、1/4/8/12 小时；
  - 1/3/7/14/30/90 天、1 年；
  - 永久/不过期（显式选项，二次确认 + 审计 + 警告）；
  - 自定义小时/天（有上限/校验）；
  - 续期/收窄仍受 binding 到期上限约束；
  - 显示本地时间 + 偏移。

## 4. 其它人类友好项

- 表单字段分组/默认值/空状态；
- UX-H：撤销/停止/删除路由使用统一危险样式，保留文字标识；高对比度模式使用系统按钮颜色。警告确认默认取消，既有显式确认不减少。
- UX-H：统一模态 Tab/Esc/Enter，owner-draw 按钮不会因默认按钮导航丢失样式；长表单键盘焦点自动滚入可视区，关闭工具恢复启动控件焦点。
- UX-H：沿用逻辑单位与基础 DPI；合成验证 300px 高窗口中的长表单导航，不代表真实桌面、多屏、高对比度与屏幕阅读器已验收。完整动态 DPI 已由 ROUND-31 A14/T6 实现代码/合成验证（见 [动态 DPI 计划](CRED-DYNAMIC-DPI-PLAN.md)）；真实多屏/非客户区/辅助技术仍待 维护者。
- UX-I：`CRED_UI_LANG=en`（或 `en-US`）选择英文；536 条固定词汇接入主窗口、记录维护、权限、Gateway、审计、网络等 UI。默认中文，不写偏好文件；用户数据、目录标签、固定 ID 和核心诊断保持原值。独立英文进程回归与英文入门文档已交付，实机验收归 维护者。
- 错误/日志入口不暴露原始异常。

### 4.1 签发对象可见性与拒绝原因（2026-11-16）

真实案例：用户以为签了 Codex 的 24h grant，实际签成 `codex-host-b/host-b-01` +
`mock.status/mock.echo`；gateway 需要 `codex-host-a/host-a-01/http.request`。同时 403
报 `grant_expired` 引用了前一日的旧 grant，而不是当时被撤销的 grant。

要求：

- 候选显示 binding_id、ai_id、run_id、device_id、resource、operation、models；
- 签发确认/成功结果显示 grant id、binding/run/device、operations、models、本地+UTC
  到期、绑定到期上限；
- 签发后明确选中刚签的 grant，并保留可查看摘要；
- 默认/上次选择明确，不静默选第一个绑定；绑定与 gateway route 不一致要能看出来；
- 拒绝原因指出不匹配字段（run/device/operation/model/expiry），不要只给
  `grant_expired`；拒绝原因应来自当前最相关的签发。

### 4.2 未限制模型的绑定时模型选择为空（2026-11-16）

真实案例：`bind-codex-host-a-01` 的 `models` 为空，表示“未限制”。签发 UI 的模型
勾选列表按 binding/grant 允许范围生成，因此列表为空；用户看到“没有可选项”，误以为
不能选择模型，只能手填高级文本。

要求：

- 未限制时明确显示“未限制/允许所有模型”，不要只显示空列表；
- 可提供建议模型（如当前 route/service 已知模型）或“添加自定义模型”输入；
- 空名单仍表示 unrestricted；有限名单不可清空放宽；
- 候选/确认摘要说明模型是“未限制”还是具体列表；
- ROUND-31 A12 已实现空态提示与自定义追加（仅代码/合成验证）；不改变 grant schema/模型语义，真实布局待 维护者。

另：`人工主体签发` 生成的是 human subject grant（本次实际生成
`grant-human-ui-...` / `idn-player`），不是 `ai-codex` 的绑定授权；UI 需更明确地区分
“AI 绑定签发”和“人工主体签发”，避免用户选错入口。

### 4.3 权限记录按有效/历史分组（2026-11-16）

现状：权限列表把所有 grants 混在一起，未过期、已撤销、已过期交错；用户难以看出
“现在哪些还有效”，也容易把旧 host-b/旧 human grant 当成当前授权。

要求：

- 默认视图只显示“未撤销、已生效且未过期”的 grant；待生效单独分组；
- 历史/已撤销/已过期放入独立筛选或独立历史视图，不删除审计事件；
- 显示有效/即将过期/已撤销/已过期状态计数；
- 保留 Grant ID/Run/Device/绑定摘要，方便核对；
- 不改变 grant schema、撤销语义或审计记录。
- ROUND-31 A11 已实现有效/历史/待生效/全部筛选与计数、稳定 ID 映射（代码/合成）；真实历史数据与布局待 维护者。

### 4.4 “动作/操作/放行权限”说明（2026-11-16）

- “允许动作”是单选项，当前只有 3 个 GUI 选项：查看资料、使用凭证、代理执行
  （`read_metadata` / `use_credential` / `proxy_exec`）；`read_secret` /
  `modify_resource` 不由该窗口开放。
- `http.request`（HTTP 请求）是 **操作 Operation**，不是动作；Codex 需要
  `proxy_exec` + `http.request`。
- “人类主体签发”创建 `subject_type=human`、`subject_id=idn-player` 的 grant，
  不是 `ai-codex` 绑定授权；Codex 必须走 `待签发权限` 的 AI 候选。
- 后台/未来可提供多选动作，但当前不改变授权语义；先明确区分三层。
- 2026-11-16 已实现 AI 签发前的 `编辑权限范围(Scope)`：动作/操作/模型可勾选收窄到候选子集。主窗口现有显式 `选择允许动作…` 按钮，选中候选后启用；选择结果显示在候选摘要并用于 `签发`。
- 2026-11-17 ROUND-31 A15 已实现“新建授权…”统一选择主体导航；AI 与 Human 仍使用各自独立的 planner/校验/写入，Human 直达入口保留。真实签发、键盘与辅助技术待 维护者。

### 4.5 签发操作流程与可用性（2026-11-16 试用反馈）

真实过程：主窗口新入口可用，但用户先签出 `grant-ui-abc3...`，只勾了
`use_credential + http.request`；Codex gateway 固定要求 `proxy_exec + http.request`，
因此该 grant 会 403。随后重新签出 `grant-ui-e0b9...`（`use_credential,proxy_exec` +
`http.request`）并撤销 abc3，`grant-check` 才 allow。

2026-11-17 状态：A9/A10 route 预检与结果、A13 拒绝原因排序已实现代码/合成验证。
A9 是**人工填写 route 元数据**，不是自动读取真实 gateway route；未填时只警告并允许继续，
不代表真实 route 已验证。A13 新拒绝码为 `no_active_grant_for_action`（exit 13）。
以下保留原始需求，真实 route 一致性与 403 文案仍待 维护者。

要求：

- **必选动作提示**：范围编辑器应结合当前 route 标出必需动作/操作（例如
  `/cred/codex` 需要 `proxy_exec + http.request`），取消勾选必需项时提示
  “此范围无法用于该 route”；没有 route 上下文时至少说明动作/操作的用途。
- **签发前预检**：点 `签发` 前检查所选范围是否满足已知 gateway route；不满足时明确
  提示，避免签出一份立刻 403 的 grant。
- **拒绝原因可读**：没有 active grant 匹配动作、但存在旧 revoked grant 时，
  `grant-check` 应优先说明“没有可用授权允许该动作/操作”，不要把旧 revoked grant
  的 `grant_revoked` 当成当前授权问题（本次 abc3 有效时曾报更早的 d0bc 已撤销）。
- **签发后分级**：成功摘要除 grant_id/scope 外，显示“可用于 /cred/codex”或
  “不满足该 route 要求”，不要只显示“已保存”。
- **流程收尾**：本次先签错、再签对、再撤销错误 grant；说明“签发成功”不等于
  “该 route 可用”。A15 已交付统一主体导航与共享摘要，route 状态进入确认摘要；
  清理操作可作为后续增强。合成测试不能替代 维护者 实机验收。

### 4.6 Codex 扩展版本与权限项（2026-11-23，待办）

AI 窗口的 Codex 权限菜单项数随扩展版本变化，用户决定先用旧版、以后再更新：

| 版本 | 权限菜单 | 内置模型目录 |
|---|---|---|
| `openai.chatgpt 26.1111.21308` | 3 项（含 Approve for me） | 无 `gpt-6.2-sol` |
| `openai.chatgpt 26.1117.41037` | 2 项（guardian 被收起） | 有 `gpt-6.2-sol` / `gpt-6.2-astra` |

当前停在 26.1111；26.1117 保存在
`D:\Tools\AiExtensions-disabled\openai.chatgpt-26.1117.41037-win32-x64`，不删除。
以后用户明确要求更新时再验证：

1. 旧版是否按配置默认发送 `model = "gpt-6.2-sol"`（看网关审计 `model`）；
2. 26.1117 下显式加 `[features] guardian_approval = true` 能否恢复第三项；
3. Marketplace 是否出现同时满足 3 项 + 6.2 的新版本。

切换方式：两版目录互换并用 `code --extensions-dir ... --list-extensions` 确认解析结果；
`.codex` 由合并写入器维护，只改 `model`/`model_provider`/provider 表/`[windows].sandbox`，
不得整文件覆盖（否则会丢 `[projects.*]` 信任与 `model_reasoning_effort`）。

## 5. 边界

- 不改变 grant schema/存储格式；
- 不把“永久”默认用于 AI 读取秘密/修改资源；
- 不绕过秘密掩码/剪贴板/审计；
- 实现时仍需 demo/合成测试，不写 live。

## 6. 相关

- [ROUND-30 剩余清单](../../log/history/CRED-ROUND-30-REMAINING-WORK.md)
- [GPT/Codex 签发可用性任务包](../../log/history/CRED-ROUND-30-CODEX-HANDOFF.md)
- [ROUND-29 回执](../../log/history/CRED-ROUND-29-RECEIPT.md)
- [ROUND-29 UI 计划](../../log/history/CRED-ROUND-29-PLAN.md)
- [用户手册](../../manuals/CRED-USER-MANUAL.md)
- [三通道白名单](../access/CRED-EXFIL-WHITELIST.md)
