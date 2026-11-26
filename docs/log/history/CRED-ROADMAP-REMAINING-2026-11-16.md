# 剩余完善清单（2026-11-16）

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

> 读者：CodexGPT、维护者、CC、Hermes ｜ 状态：完整盘点，不代表已实现
> 完成/未完成口径以 [唯一状态板](CRED-STATUS-BOARD-2026-11-16.md) 为准。
> 顺序由 Codex 自行设计。H1–H5/UX-A 已在修复分支完成代码与合成验证；
> M1–M5/LOW 已续做代码与合成验证；真实 direct/opencode、绑定兼容、ACL 和桌面操作仍待 维护者 验收。

## 0. 当前基线

2026-11-16 续做收口：UX-G/H/I、A1、D2、P2-1～5 已完成本页限定范围的代码/合成验证，CTest **23/23**，SkipLive acceptance 与仓库凭证扫描 PASS。提交及文件清单见 [持续回执](CRED-ROUND-29-CONTINUE-RECEIPT.md)。P3-1 CMake Presets 已完成；P3-2/P3-3 与 维护者 实机/live 仍按下文；T1–T5 延后，T6 已由 ROUND-31 A14 完成代码/合成（真实多屏待 维护者）。

已完成：

- P0：PCH + `/MP`，构建基准；
- P1a/P1b：`Result<T>`、JSONL 日志、只读 `CredFolderRepository`、`AppContext`
  进 `AppState`、CLI/UI 接 Repository；
- 集成：`integrate/p1-round29-20261115` 合并 P1 + ROUND-29 WIP，CTest **19/19**；
- 合成验证：opencode adapter/gateway、Gateway 控制、AI session、fleet projection、
  `acceptance.ps1 -SkipLive`、无 live 凭证扫描；
- 历史 4h Codex grant 在 2026-11-15 曾 `grant-check` allow；该记录不是当前有效性证据，后续真实授权由 维护者 核对；
- AIDM workspace 快捷方式支持（两个桌面快捷方式）。

H1–H5 + 本次工作单 UX-A 已完成代码和合成验证（见 §1.1、§1.2）；
详见 [修复回执](CRED-ROUND-29-GATEWAY-SECURITY-RECEIPT.md)。这不代表已部署或 live 验收完成。

本批续做见 [M1–M5/LOW 回执](CRED-ROUND-29-FOLLOWUP-RECEIPT.md)，安装 Node 的当前环境 CTest **23/23**。
审计 symlink 子用例因账号权限 SKIP；文件选择器超限提示只完成代码/构建，真实系统选择器交互留给 维护者。

## 1. 代码/功能待完善

### 1.1 Gateway / 授权 / 安全

| ID | 事项 | 状态 | 归属 | 依赖/备注 |
| --- | --- | --- | --- | --- |
| H1 | direct 响应注入 key 跨 chunk 脱敏（bearer/header/query/basic/错误响应） | 合成 PASS | Codex | direct 四种认证 × 三种状态 + 响应头/尾缀 |
| H2 | 拒绝 encoded dot/slash/backslash、未允许 query | 合成 PASS | Codex | URL 规范化前检查；客户端 query 全拒绝 |
| H3 | identity/service/credential/binding fail-closed + devices 检查 | 合成 PASS | Codex | active 最新行 + device 存在检查 |
| H4 | binding `expires_at` 缺失/非法/过期 fail-closed | 合成 PASS | Codex | UTC 秒与日历有效性检查 |
| H5 | 403 拒绝原因/grant_id 报当前最相关 grant | 合成 PASS | Codex | 最新匹配 issuance；合法 grant 的 allow 不变 |
| M1 | Gateway 的 profile/scope/placement/binding models 与 native 对齐 | 合成 PASS | Codex | placement 复用 core CLI；每请求重新检查 |
| M2 | `route.resource_revision` 不得覆盖 live credential revision | 合成 PASS | Codex | grant-check 只传当前凭证 rev；轮换旧 grant 拒绝 |
| M3 | `audit.model` 先限制长度/字符再写审计 | 合成 PASS | Codex | 请求端先校验，核心 writer 再过滤；1–160 个安全 ASCII 标识字符 |
| M4 | binding.models 加固的测试与 live 兼容 | 合成 PASS / live 待验 | Codex/Player | Node/native/planner 正反例已覆盖；旧数据由 维护者 核对 |
| M5 | opencode gateway 测试覆盖 direct/secret 并接入 CTest/acceptance | PASS | Codex | Node Gateway/adapter 进入 CTest，当前环境 21/21 |
| L1 | 审计导出源文件保护移入核心 API，测 symlink/hardlink | 核心/路径/hardlink PASS | Codex/Player | symlink 子测试保留但当前账号无创建权限，显式 SKIP |
| L2 | 审计时间戳兼容数字偏移/小写 `z` | 合成 PASS | Codex | 按 UTC 毫秒排序并本地显示；非法偏移继续拒绝 |
| L3 | 审计展示 source basename 与回执措辞一致 | 已对齐 | Codex | basename 仅文件选择摘要显示，不进入导出 |
| L4 | SSH host 校验前导 `-`、bracket/port | 合成 PASS | Codex | DNS label/IPv6 校验；拒绝 host:port，仅复制不执行 |
| L5 | `UiFilePicker` 选择 >16 文件给出提示 | 代码/构建 PASS | Codex/Player | 超限明确提示并保留原选择；系统选择器实机待验 |
| L6 | `configure-opencode` 替换保留 ACL；备份权限 | Windows 合成 PASS / live 待验 | Codex/Player | 写前赋 DACL，原子替换与备份保留权限；真实 home 待 维护者 |
| A1 | native endpoint 是否迁移到 Repository/Result/Log | 已实施/合成 PASS | Codex/Player | 每请求 Repository/Result 读取 + 固定元数据耗时；保留 native result 和审计语义，真实 E2E 仍待 维护者 |

### 1.2 权限签发 UI（人类友好）

| ID | 事项 | 状态 | 备注 |
| --- | --- | --- | --- |
| UX-A | 候选/确认/结果显示 binding/run/device/resource/operation/models/grant id/expiry | 合成 PASS | 候选/确认/结果完整范围与本地 UTC 偏移 |
| UX-B | 签发后选中新 grant，可查看/复制摘要 | 合成 PASS | 选中新 grant；只读摘要支持键盘复制 |
| UX-C | 默认/上次选择明确，不静默选第一个 binding | 合成 PASS | 默认未选；显式选择与刷新后范围摘要 |
| UX-D | 拒绝原因指出不匹配字段，不只给 `grant_expired` | 合成 PASS | Gateway fields + 最新 grant/event ID |
| UX-E | 有效期 15m、1/4/8/12h、1/3/7/14/30/90d、1y、永久、自定义 | 合成 PASS | 永久二次确认，现有 reason 留痕；AI 受绑定上限约束 |
| UX-F | 模型默认勾选、全选/全不选、自定义追加、受限/未限制、文本 fallback | 合成 PASS | 有限范围不可清空放宽或追加范围外模型 |
| UX-G | 动作/操作/资源/模型四层说明、摘要、tooltip、新手提示 | 代码/合成 PASS；实机待验 | 可收起说明、F1、候选/授权/人工草案摘要及 tooltip；收起仅进程内记忆，见 [UX-G 回执](CRED-ROUND-29-UX-G-RECEIPT.md) |
| UX-H | 危险动作统一样式/确认、键盘/DPI、长表单滚动/焦点 | 代码/合成 PASS；实机待验 | 危险按钮、确认默认取消、Tab/Enter/Esc、长表单焦点与返回恢复；完整动态 DPI 已由 ROUND-31 A14/T6 代码/合成实现，真实多屏待 维护者 |
| UX-I | 中英文国际化 | 代码/合成 PASS；实机待验 | `CRED_UI_LANG=en`，536 条固定 UI 词汇覆盖各窗口；中英入门文档；用户数据、ID、目录标签和核心诊断保持原值 |

> ROUND-31 A9–A15（route 预检/结果、历史分组、模型空态、拒绝排序、动态 DPI、
> AI/Human 导航）已完成代码/合成验证，逐项见
> [ROUND-31 回执](CRED-ROUND-31-GPT-RECEIPT.md)；状态以
> [状态板](CRED-STATUS-BOARD-2026-11-16.md) 为准，真实桌面/live 仍归 维护者。

### 1.3 工程化 / 架构

| ID | 事项 | 状态 | 归属 | 备注 |
| --- | --- | --- | --- | --- |
| P3-1 | CMake Presets | 已完成 | CC | `CMakePresets.json`：vs2022-x64/debug/release；Debug 23/23、Release 构建 PASS |
| P3-2 | CI | 延后 | CC/Player | 仓库无 Gitea runner；需 Windows/VS 环境 |
| P3-3 | sccache/ccache | 延后 | CC | 未安装；PCH 已把干净构建降到约 14.5s |
| P2-1 | Layer/面板 | 代码/合成 PASS | Codex | PageLayer 原子替换保留失败旧页；ToolLayer 统一 owner/focus/嵌套生命周期 |
| P2-2 | 事件总线 | 代码/合成 PASS | Codex | Folder/Audit 失效 generation 通知；锁内只发布，UI 线程分发；不携带正文 |
| P2-3 | 命令/undo | 代码/合成 PASS | Codex | 普通编辑命令；更多菜单撤销 name/note/tags/category 元数据；20 条会话引用，追加新 rev、CAS/契约重验，不还原秘密/权限 |
| P2-4 | 后台 IO | 代码/合成 PASS | Codex | 目录打开/刷新、审计读取后台运行；槽位限并发、取消/销毁丢弃晚到结果；写入仍同步 CAS |
| P2-5 | Profiler | 代码/合成 PASS | Codex | ScopedLogTimer 接启动/Repository 加载/普通行追加/native 请求；固定元数据，沿用 1 MiB 日志轮转 |
| D1 | 文档 reconcile：18/18 vs 19/19、WIP 未合并状态、旧 handoff | 已对齐 | CC/Codex | 新交接解释历史 18/19 与当前 21 项；历史快照加后续链接 |
| D2 | `bool+string&` 批量迁移边界 | 已记录 | CC/Codex | 保留现有写入/网络兼容接口；新服务返回 Result，不批量重写；见设计差距 §4.3 |

### 1.4 产品/长期

| ID | 事项 | 状态 | 备注 |
| --- | --- | --- | --- |
| T1 | 完整 4b OS 隔离 | 延后 | 用户明确暂不急 |
| T2 | OTP | 延后 | ROUND-29 P2 列表 |
| T3 | 加密 / Value Store | 延后 | 数据模型 §Phase 4 |
| T4 | 多机同步 | 延后 | 跨机队列白名单已准备 |
| T5 | SSH/云执行 | 延后 | 当前只有 Git/HTTP/mock |
| T6 | 完整动态 DPI | 代码/合成完成；真实多屏待 维护者 | ROUND-31 A14 已实现 PMv2/每窗口 DPI/原地重排与小屏滚动，见 [动态 DPI 计划](../../design/ui/CRED-DYNAMIC-DPI-PLAN.md)；真实多屏/非客户区/辅助技术待 维护者 |

## 2. 维护者 验收（不是 Codex 代码任务）

可执行步骤与预检：[维护者 验收包](CRED-PLAYER-ACCEPTANCE-2026-11-16.md)。


- 真实托盘：启用、关闭到托盘、双击恢复、右键启停、退出；
- 真实计划任务/端口冲突；
- opencode 真实 home 写入、live 身份/binding/grant、CLI/扩展请求；
- 原生端点真实 Codex/BeeAPI/外部代理 E2E；
- live 凭证、grants、ACL、审计导出；
- 真实桌面/多屏/DPI。

## 3. 本轮不静默遗漏的边界

- 这份清单是“已知项全集”，不是承诺全部本轮完成；
- Codex 可自行拆分/排序/合并任务，但不应把未列项当作已完成；
- 维护者 验收项不要改写成 Codex 代码任务；
- 任何修复都不得写 live secret，不得绕过秘密掩码/审计/ACL；
- H1–H5/UX-A 修完前，不把 direct/opencode Gateway 当作可用的真实接驳。
