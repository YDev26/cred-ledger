# CredLedger 唯一状态板（2026-11-16）

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

> 这是截至 2026-11-17 的历史快照，不再更新；当前唯一口径见 [STATUS](../STATUS.md)。
> 合成/构建通过不等于真实桌面/live 验收。
> ROUND-31 更新：2026-11-17；A9–A15 代码与合成验证完成，app/service 设计交付；真实桌面/live 仍未验收。

## 状态图例

| 状态 | 含义 |
| --- | --- |
| `DONE` | 代码完成，构建/合成测试通过 |
| `CODE/SYNTHETIC` | 代码与合成验证完成，但真实桌面/live 未验收 |
| `DESIGN` | 设计/调查已交付；不代表相关代码已实施 |
| `NOT STARTED` | 已解锁，尚未开工 |
| `BLOCKED` | 缺 runner、工具或外部条件 |
| `DEFERRED` | 用户明确延后 |
| `PLAYER` | 只能 维护者 实机/live 验收 |

## 代码/功能

| ID | 项目 | 状态 | 证据 | Owner | 下一步 |
| --- | --- | --- | --- | --- | --- |
| P0 | PCH + `/MP` + 构建基准 | `DONE` | `332fb76`；干净构建约 14.5s | CC | — |
| P1a | Result / JSONL 日志 / Repository / AppContext | `DONE` | `40b1824`；CTest 19/19 当时 | CC | — |
| P1b | AppContext + Repository 接 UI | `DONE` | `d0c3edb` | CC | — |
| INT | P1 + ROUND-29 集成 | `DONE` | 合并 `102260b`；CTest 19/19 当时 | CC | — |
| H1 | direct 响应 key 跨 chunk 脱敏 | `CODE/SYNTHETIC` | 修复分支；合成用例 | Codex/Player | 维护者 live 验证 |
| H2 | encoded traversal / query | `CODE/SYNTHETIC` | 合成用例 | Codex/Player | 维护者 live 验证 |
| H3 | active 行 + devices fail-closed | `CODE/SYNTHETIC` | 合成用例 | Codex/Player | 维护者 live 验证 |
| H4 | binding expiry fail-closed | `CODE/SYNTHETIC` | 合成用例 | Codex/Player | 维护者 live 验证 |
| H5 | 403 拒绝原因/最相关 grant | `CODE/SYNTHETIC` | `CredGrants.cpp` + 测试 | Codex/Player | 维护者 错误场景验证 |
| M1 | Gateway profile/scope/placement/models | `CODE/SYNTHETIC` | 修复回执 | Codex/Player | 维护者 live 验证 |
| M2 | live credential revision | `CODE/SYNTHETIC` | 修复回执 | Codex/Player | 真实轮换场景 |
| M3 | audit.model 边界 | `CODE/SYNTHETIC` | 修复回执 | Codex | — |
| M4 | binding.models 加固/兼容 | `CODE/SYNTHETIC` | 修复回执 | Codex/Player | 维护者 旧数据核对 |
| M5 | opencode direct/secret 测试入 CTest | `DONE` | CTest 23/23 含 Node 测试 | Codex | — |
| UX-A–F | 签发对象、模型、有效期、拒绝详情 | `CODE/SYNTHETIC` | 权限 UI 修复回执 | Codex/Player | 维护者 真实签发 |
| UX-G | 权限说明、摘要、F1/新手引导 | `CODE/SYNTHETIC` | `8649f36`；UX-G 回执 | Codex/Player | 真实桌面/tooltip 后测 |
| UX-H | 危险动作、键盘/焦点 | `CODE/SYNTHETIC` | `4dfb00a` | Codex/Player | 真实桌面/DPI 后测 |
| UX-I | 中英文 UI 与文档 | `CODE/SYNTHETIC` | `0a778e8` | Codex/Player | 真实英文布局后测 |
| L1 | 审计导出源保护 | `CODE/SYNTHETIC` | 核心/路径/hardlink PASS；symlink SKIP | Codex/Player | 有权限环境补 symlink |
| L2 | 审计时间戳兼容 | `DONE` | 合成 PASS | Codex | — |
| L3 | source basename 措辞对齐 | `DONE` | 文档/UI 对齐 | Codex | — |
| L4 | SSH host 校验 | `CODE/SYNTHETIC` | 合成 PASS | Codex/Player | 真实复制体验 |
| L5 | 文件选择器 >16 提示 | `CODE/SYNTHETIC` | 代码/构建 PASS | Codex/Player | 原生选择器实机 |
| L6 | opencode 替换 ACL 保留 | `CODE/SYNTHETIC` | Windows 合成 DACL PASS | Codex/Player | 真实 home/ACL |
| D1 | 文档 reconcile | `DONE` | 交接/回执/roadmap | CC/Codex | — |
| D2 | `bool+string&` 迁移边界 | `DONE` | 设计差距 §4.3 | CC/Codex | — |
| A1 | native Repository/Result/Log | `CODE/SYNTHETIC` | `01b6b0f` | Codex/Player | 真实端点 E2E |
| P2-1 | Layer/面板 | `CODE/SYNTHETIC` | `5a2647e` | Codex/Player | 真实桌面 |
| P2-2 | 事件总线 | `CODE/SYNTHETIC` | `5a2647e` | Codex/Player | 真实多进程写入 |
| P2-3 | 命令/undo | `CODE/SYNTHETIC` | `19207bc` | Codex/Player | 真实编辑/外部改动 |
| P2-4 | 后台 IO | `CODE/SYNTHETIC` | `5a2647e` | Codex/Player | 真实大目录 |
| P2-5 | Profiler/计时日志 | `CODE/SYNTHETIC` | `01b6b0f` | Codex/Player | 真实性能观察 |
| P3-1 | CMake Presets | `DONE` | `38306ad`；Debug 23/23、Release 构建 | CC | — |
| P3-2 | CI | `BLOCKED` | 无 Windows Gitea runner | CC/Player | 先准备 runner |
| P3-3 | sccache/ccache | `BLOCKED` | 未安装；PCH 已降构建时间 | CC | 如需要再安装/基准 |
| T6 | 完整动态 DPI | `CODE/SYNTHETIC` | A14 [实现/刷新矩阵与合成证据](../../design/ui/CRED-DYNAMIC-DPI-PLAN.md)；PMv2、每窗口字体/控件度量、原地刷新与双向滚动 | Codex/Player | 维护者 多屏/首次副屏/真实中英文渲染验收 |
| T1 | 完整 4b OS 隔离 | `DEFERRED` | roadmap | 后定 | 需威胁模型/设计 |
| T2 | OTP | `DEFERRED` | roadmap | 后定 | 需 schema/UX |
| T3 | 加密 / Value Store | `DEFERRED` | roadmap | 后定 | 需架构设计 |
| T4 | 多机同步 | `DEFERRED` | roadmap | 后定 | 需协议/冲突设计 |
| T5 | SSH/云执行 | `DEFERRED` | roadmap | 后定 | 需安全边界/执行器 |

## ROUND-31 今晚代码/设计任务

本节 A9–A15 对应 ROUND-31；不与旧 A1 native 架构条目混用。逐项证据见 [GPT 回执](CRED-ROUND-31-GPT-RECEIPT.md)。

| ID | 项目 | 状态 | 证据/下一步 |
| --- | --- | --- | --- |
| A9 | 签发前 route 范围预检 | `CODE/SYNTHETIC` | 人工元数据入口、scope/Issue 缺项阻止；未填 route 要求时仅警告/继续，不代表真实 route 已验证；Debug + CTest 23/23；真实 route 一致性待 维护者 |
| A10 | 签发后 route 结果 | `CODE/SYNTHETIC` | 可用于范围/缺项/未验证三态；未验证仅作确认提示，不代表在线 allow；维护者 待验 |
| A11 | 权限历史分组 | `CODE/SYNTHETIC` | 默认有效，历史/待生效/全部与计数；ID 映射、撤销/续期/CAS 及到期摘要回归；Debug + CTest 23/23；实机待 维护者 |
| A12 | 未限制模型空态 | `CODE/SYNTHETIC` | 明确允许所有模型、支持手动收窄，有限名单不可清空；Debug + CTest 23/23；布局待 维护者 |
| A13 | 拒绝原因排序 | `CODE/SYNTHETIC` | 当前 action/operation 拒绝优先；`no_active_grant_for_action` exit 13；Debug + CTest 23/23；维护者 真实 403 待验 |
| A14 | 完整动态 DPI | `CODE/SYNTHETIC` | [实现与验收矩阵](../../design/ui/CRED-DYNAMIC-DPI-PLAN.md)；96–240 DPI 往返/字体/滚动/状态/工具动作回归；真实多屏仍归 维护者 |
| A15 | Human UI 整合 | `CODE/SYNTHETIC` | [统一导航与独立校验流程](../../design/ui/CRED-HUMAN-AI-ISSUANCE-DESIGN.md) 已实现；保留 Human 直达、共享摘要、独立重验/CAS；成功与冲突合成测试，真实签发待 维护者 |
| DESIGN | app/service 授权模型 | `DESIGN` | [三方案对比](../../design/access/CRED-APP-SERVICE-GRANT-MODEL.md) 已交付；用户已采纳方案 1（AI credential-only），方案 3 待具体用例；不新增 JSONL；无代码/授权语义变更 |

## 维护者 实机/live Gate（A0–A8，状态不变）

| Gate | 项目 | 状态 | 备注 |
| --- | --- | --- | --- |
| 0 | 维护者 预检 + CTest | `PLAYER` | 预检脚本 14 PASS；CTest 23/23 |
| A | live CLI acceptance | `PLAYER` | 未运行 live 模式 |
| B | AI 账号隔离 | `PLAYER` | 需在 AI 窗口运行 |
| C | 真实 Codex | `PLAYER` | 未发真实请求 |
| D | 托盘/计划任务 | `PLAYER` | 未做真实桌面操作 |
| E | opencode home/live | `PLAYER` | 未写 live home/未发请求 |
| F | 原生端点 E2E | `PLAYER` | 未做真实 E2E |
| G | 审计/ACL/多屏 DPI | `PLAYER` | 未验收 |

维护者 验收包已生成，但**不代表验收完成**：

- [维护者 验收包](CRED-PLAYER-ACCEPTANCE-2026-11-16.md)
- `scripts/player-acceptance.ps1`（默认只读预检）

## 还差什么（一句话）

- **安全卫生**：BeeAPI 真实 key 未轮换；D4 残留 Windows 凭据/SSH key/冲突 remote 未清理。
- **本轮已授权代码项**：A9–A15 已实现并完成合成验证；没有将 维护者 专属验收代签。
- **本轮代码完成待实机**：route 范围预检/结果、历史分组、模型空态、拒绝诊断、动态 DPI 与 AI/Human 导航；Debug + CTest 23/23 不代表 live 可用。
- **设计已决定/待实施**：app/service 采用方案 1（AI credential-only）；方案 3 待具体用例；
  不新增 JSONL，当前授权语义保留，本轮无新模型实现。
- **条件阻塞**：P3-2 CI（无 runner）、P3-3 sccache（未安装）。
- **用户延后的大功能**：T1–T5、proof/签名、加密、多机同步。
- **只能 维护者 做**：Gate A–G 全部真实桌面/live 验收。

完整功能/优先级/分工清单见 [ROUND-30 剩余清单](CRED-ROUND-30-REMAINING-WORK.md)；
复杂签发可用性任务已拆成 [GPT/Codex 任务包](CRED-ROUND-30-CODEX-HANDOFF.md)；
今晚 2 小时 GPT 队列见 [ROUND-31 清单](CRED-ROUND-31-GPT-2H.md)。
状态板仍只记录“是否完成”，不把合成 PASS 当作 live 可用。

## 当前基线

- 分支：`fix/round29-gateway-security-20261115`
- 最新提交：以 `git log -1` 为准；A9–A13 `2fd248b`、`b9117df`、`3543c53`、`ff428fa`、`23fc5f9`；设计 `6c5492d`；A14/A15 `8c753d4`，逐项文件见 [执行回执](CRED-ROUND-31-GPT-RECEIPT.md)
- 当前环境 Debug 构建 PASS；`ctest --preset debug --timeout 45`：**23/23 PASS，23.47 秒**（2026-11-17，临时/合成数据）
- 审计 symlink 子用例：**SKIP**（Windows 权限）
- live：**未验收**
