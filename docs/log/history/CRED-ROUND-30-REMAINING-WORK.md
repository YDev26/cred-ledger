# CredLedger 剩余功能清单（2026-11-16）

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

> 读者：维护者。用途：一次看清“还差什么、各自有什么用、哪些急、谁来做”。
> 状态口径以 [唯一状态板](CRED-STATUS-BOARD-2026-11-16.md) 为准；
> 本页不把合成测试通过写成 live 通过。复杂 UI/判定器任务已拆成
> [给 GPT/Codex 的任务包](CRED-ROUND-30-CODEX-HANDOFF.md)。

## 0. 一句话结论

核心功能已经基本齐，当前主要不是“缺很多新功能”，而是：

1. **真实桌面/live 还没验收**（维护者 Gate A–G）；
2. **签发可用性与 UI 改进已完成代码/合成验证**（ROUND-31 A9–A15），真实 route/签发/多屏体验待 维护者；
3. **长期安全/多机功能仍延后**（T1–T5、proof/签名、加密、多机同步）。

下面的分类只表示影响，不替你排顺序；每项都可单独勾选。

---

## S. 安全卫生/运维（不是功能，但应尽快处理）

| 编号 | 事项 | 作用 | 现状 | 归属 |
| --- | --- | --- | --- | --- |
| S1 | BeeAPI 真实 key 轮换 | 该 key 曾在聊天与 `~/.codex/auth.json` 明文出现；清文件不等于轮换，key 仍有效 | 未轮换 | 维护者（BeeAPI 控制台 + 台账/极光配置） |
| S2 | D4 残留清理 | 清理 3 个 Windows 凭据、2 个 SSH key、AIDM/spec-kit 冲突 remote，缩小凭据暴露面 | 未处理；需单独确认后 trash | 维护者 |
| S3 | AI 账号密码/启动器 | 当前 AI 账号密码仍在台账中明文；快捷方式只是便利，不是安全增强 | 已知限制 | 维护者 决策 |

---

## A. 直接影响日常使用

| 编号 | 功能/事项 | 作用（解决什么问题） | 现状 | 建议归属 |
| --- | --- | --- | --- | --- |
| A0 | 维护者 Gate 0：预检签名 | 确认 维护者 机器、构建、Node、任务、ACL 基线干净；否则后续 live PASS/FAIL 没意义 | 预检 14 PASS，但 Gate 0 未签名 | 维护者 |
| A1 | 维护者 Gate A：live CLI acceptance | 用真实 `D:\Backup\creds` 验证 placement、SSH、审计、broker allow/deny/revoke | 只读预检通过，live 未跑 | 维护者 |
| A2 | 维护者 Gate B：AI 账号隔离 | 确认 `CredLedgerAI` 读不到 live 凭证、网关/代理状态符合预期 | 未跑 | 维护者 |
| A3 | 维护者 Gate C：真实 Codex 请求 | 验证 Codex → 4010 gateway → bridge → 上游完整链路 | 未跑；当前 grant 已 `grant-check` allow | 维护者 |
| A4 | 维护者 Gate D：托盘/计划任务 | 验证启用、关闭到托盘、双击恢复、右键启停、端口冲突 | 未跑 | 维护者 |
| A5 | 维护者 Gate E：opencode home/live | 验证真实 home 写入、身份/binding/grant、CLI/扩展请求 | 未跑 | 维护者 |
| A6 | 维护者 Gate F：原生端点 E2E | 验证真实 Codex/BeeAPI/外部代理端点，不只合成 | 未跑 | 维护者 |
| A7 | 维护者 Gate G：审计/ACL/多屏 DPI | 验证审计导出保护、真实 ACL、多屏/高 DPI 布局 | 未跑 | 维护者 |
| A8 | 修复 Gate A–G 暴露的问题 | 把真实环境差异变成最小修复，避免“合成全绿但实机不可用” | 未知 | CC/Codex 按问题分 |
| A9 | 签发可用性预检 | 人工 route 要求结合范围检查；缺少 `proxy_exec` 等必需项时阻止 | CODE/SYNTHETIC；真实 route 一致性待验 | Codex/Player |
| A10 | 签发后可用性结果 | 范围可用/缺项/未验证三态；不代表在线 allow | CODE/SYNTHETIC；真实签发待验 | Codex/Player |
| A11 | 权限历史分组 | 默认有效 grant；撤销/过期进历史，另有待生效/全部与计数 | CODE/SYNTHETIC；真实历史数据待验 | Codex/Player |
| A12 | 未限制模型空列表 | 明确“允许所有模型”，有限范围不可清空放宽 | CODE/SYNTHETIC；真实布局待验 | Codex/Player |
| A13 | `grant-check` 拒绝原因排序 | 当前动作/操作拒绝优先，避免误指旧 revoked grant | CODE/SYNTHETIC；真实 403 待验 | Codex/Player |
| A14 | T6 完整动态 DPI | PMv2、每窗口字体/度量原地刷新与小屏滚动 | CODE/SYNTHETIC；真实多屏待验 | Codex/Player |
| A15 | 人工主体签发入口整合 | 统一选择主体导航/摘要，Human 直达入口和独立校验保留 | CODE/SYNTHETIC；真实签发与辅助技术待验 | Codex/Player |

---

## B. 代码/合成已完成，只差真实验收

这些不是新功能；代码和 CTest 已过，但真实桌面、live 凭证或真实客户端仍需 维护者 验证。

| 组 | 已做的功能 | 作用 | 还差什么 |
| --- | --- | --- | --- |
| Gateway 安全 H1–H5 | direct key 跨 chunk 脱敏、encoded traversal/query 拒绝、active 行/devices fail-closed、binding 到期 fail-closed、403 最相关 grant | 防止 key 泄露、路径绕过、过期/错误授权被放行、错误提示误导 | 维护者 真实错误场景 |
| Gateway 对齐 M1–M4 | profile/scope/placement/models、live credential revision、audit.model 边界、binding.models 兼容 | 让 gateway 与 native/planner 规则一致，轮换后旧 grant 不误放行 | 真实轮换、旧 binding 数据核对 |
| M2 live credential rotation | 验证 `route.resource_revision` 不覆盖 live credential rev；轮换后旧 grant 必须拒绝 | 防止授权绑定错误版本 | 维护者 + Codex 真实轮换场景 |
| 审计/ACL L1–L6 | 审计源保护、时间戳兼容、SSH host 校验、文件选择器 >16 提示、opencode 替换保留 ACL | 防止导出被替换、格式兼容、拒绝危险 host、避免静默失败、保护 home 文件权限 | symlink 子项受 Windows 权限限制；真实 home/选择器待 维护者 |
| 原生/UI 架构 A1、P2-1–5 | native Repository/Result/Log、Layer、事件总线、undo、后台 IO、Profiler | 降低阻塞、支持撤销、真实大目录/多进程写入更稳 | 真实端点 E2E、真实大目录/编辑/多进程 |
| 权限签发 UX-A–I | 完整范围摘要、签发后选中新 grant、有效期/模型选择、拒绝详情、四层说明、危险动作/键盘、中英文 UI | 让签发可核对、少填错、可用键盘操作 | 真实桌面/tooltip/DPI/英文长文案/屏幕阅读器 |
| 4b-lite | AI 账号 ACL + 启动器隔离 | 让 AI 日常不能直接读 live 凭证 | Gate B 实机确认 |

---

## C. 工程化/测试：可做可不做

| 编号 | 事项 | 作用 | 判断 |
| --- | --- | --- | --- |
| C1 | P3-2 CI | 自动构建/测试，防止回归 | 无 Windows Gitea runner；单人开发不急 |
| C2 | P3-3 sccache/ccache | 缩短构建 | PCH 已把干净构建降到约 14.5s；不需要 |
| C3 | L1 symlink 子测试 | 补审计源保护的符号链接边界 | 当前 Windows 账号无创建权限；有环境再补 |
| C4 | 真实 opencode home/ACL/原生端点 E2E | 验证已写功能 | 属于 维护者 Gate E/F/G，不是新功能 |
| C5 | 原生 endpoint v0 加固 | 当前单线程、`Connection: close`、无 keep-alive/并行/GET models/分块/压缩；多客户端或长推理需加固 | 单客户端可用，先不做 |
| C6 | broker 生产加固 | 单命名管道会阻塞流式；非流式 >512 KiB 需转流；DNS rebinding 残余风险 | 单人单客户端可用 |
| C7 | 退役 Node gateway / native parity | 把 4010 原型迁到 native endpoint，减少双实现 | 架构清理，不阻塞 live |
| C8 | Node gateway HTTP CONNECT proxy | 当前 `route.proxy` 只支持 SOCKS5 | 只有代理路径变化才需要 |
| C9 | UX 提示跨进程记忆 | “本次不再显示”在重启后仍出现 | 纯 polish；当前文案明确“本次” |
| C10 | UX-I 残余中英文 | 动态错误详情、部分表头/长句仍是中文 | 默认中文用户不受影响 |
| C11 | undo/redo 语义 | 当前无 redo，不还原秘密/权限；外部进程写入需手动刷新 | 有意的安全边界，需产品决定 |
| C12 | L5 原生文件选择器 >16 实机 | 验证真实系统选择器提示“最多 16 个” | 代码已防护，低影响 |
| C13 | 旧 C3/C4 遗留 | `meta` 重复字段仅警告；Linux 客户端未做 | 低优先级/范围外 |

---

## D. 明确延后/需要产品决策（现在不建议开工）

| 编号 | 事项 | 作用 | 为什么现在不做 |
| --- | --- | --- | --- |
| D1 | T1 完整 4b OS 隔离 | 独立账号/服务/受保护 IPC，防止同机 AI 进程直接读凭证 | 当前 4b-lite + ACL 满足现有用法；完整方案需威胁模型/服务设计 |
| D2 | T3 加密 / Value Store | 静态加密秘密值 | 架构量大；当前接受本机明文+ACL，先靠全盘加密/物理控制 |
| D3 | T2 OTP | 一次性密码/恢复码 | 需求未到，涉及 schema/UX |
| D4 | T4 多机同步 | 跨机授权/队列/冲突合并 | 需协议设计；当前单机 |
| D5 | T5 SSH/云执行 | 让 AI 执行远程部署/云操作 | 当前只有 Git/HTTP/mock；安全边界未定 |
| D6 | proof/签名持久化、持久 run 注册、受保护 IPC | 跨机验真、重启不丢 run、同机进程隔离 | 只在“多机/不信任本机进程”威胁下需要 |
| D7 | app/service 资源授权模型 | 决定 AI 能否直接拿 app/service 账号 | 已定：近期方案 1（credential-only）；方案 3（精确 app/service 约束）待具体用例；不新增 JSONL；AI 账号管理以后再评审 |
| D8 | 手机/浏览器 autofill/多人共享 | 扩展使用场景 | 威胁模型触发点，当前不做 |
| D9 | Claude Code VSCode 接 gateway | 让 Claude Code 也走占位 key/gateway | 当前主力是 Codex/opencode，无验收要求 |
| D10 | direct route 是否强制 grant | `/cred/deepseek` 等直连 route 当前不检查 grant | 安全策略决定，不是代码缺陷 |
| D11 | AI `read_secret` 政策 | 是否允许高信任 AI 读秘密 | 当前默认拒绝；改它会改变授权模型 |
| D12 | SQLite/service 迁移 | 记录量大/锁竞争/性能触发时再迁 | 当前 JSONL 规模不需要 |
| D13 | 开放决策 P2 | app 域名白名单、SSH 建模、散落 `.env`/token 归集 | 可维持默认，等具体需求 |
| D14 | 审计完整取证 | 当前 allow/deny 关联是 best-effort，不是完整取证 | 单机个人使用足够；合规/追责再设计 |

---

### D-备注：当前安全边界（决定 T1/T3 是否急）

- 同一 Windows 用户进程仍可读明文值库；4b-lite 只隔离 AI 账号，不隔离同用户其他进程。
- broker 对同用户不是安全边界；`ai-identities.auth_key` 是同用户可读明文（不进日志/响应）。
- grant `proof` 只校验形状，不持久化/验签；跨机无法验真，旧 grants 可回滚。
- 审计是 best-effort allow/deny 关联，不是完整取证。
- 当前接受这些风险的前提：单机、单人、本机可信、秘密值有全盘加密/物理控制。

若未来要多人共享、跨机、手机/云或存不可重建机密，T1/T3/D6 需要重新评估，不再是“可延后”。

## E. 建议的两次决策（不锁顺序）

### E1. 日常稳定前

最小集建议：A0–A8 仍为 维护者 实机/live 验收；A9/A10 已完成代码/合成
（真实 route 一致性与 403 文案待 维护者）；S1/S2 属于安全卫生，建议在任何
live 验收前后尽快单独处理。如果验收发现问题，A8 优先修复；修完再重跑对应 Gate。

### E2. 开始与 GPT 讨论优化/简化/人类体验

A11–A15 已完成代码/合成；后续把 B 组真实体验问题、真实多屏/英文/辅助技术，
以及“统一签发 UI/减少概念/减少手填”作为 UX 阶段输入。复杂 UI 设计交给 GPT/Codex，
CC 只做小 wiring、测试和文档。

---

## F. 明确不是“功能缺失”的项

- 当前 `grant-check` 对最新 `grant-ui-e0b9...` 返回 allow；Codex 可用。
- `人工主体签发` 仍可用但当前用不到；不删除，等 UX 阶段统一。
- 历史 4blite/ host-b / human grants 是审计记录，不是当前有效授权；需要历史分组来降噪。
- 合成 CTest 23/23 只证明代码路径，不证明真实桌面/live 已验收。

## 相关

- [状态板](CRED-STATUS-BOARD-2026-11-16.md)
- [剩余清单（旧）](CRED-ROADMAP-REMAINING-2026-11-16.md)
- [UX backlog](../../design/ui/CRED-UX-BACKLOG.md)
- [维护者 验收包](CRED-PLAYER-ACCEPTANCE-2026-11-16.md)
- [GPT/Codex 任务包](CRED-ROUND-30-CODEX-HANDOFF.md)
- [今晚 GPT 2 小时清单](CRED-ROUND-31-GPT-2H.md)
