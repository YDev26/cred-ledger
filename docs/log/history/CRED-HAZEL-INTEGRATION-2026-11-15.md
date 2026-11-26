# Hazel P1 + ROUND-29 集成回执（2026-11-15）

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

> 后续状态：本文保留机械集成时 19/19 和审查发现。H1–H5/签发 UI 已修复，M1–M5/LOW 已续做；当前 21 项测试及未覆盖项见 [2026-11-16 交接](CRED-HANDOFF-2026-11-16.md)，不代表 live 已验收。

> 执行：CC ｜ 分支：`integrate/p1-round29-20261115` ｜ 合并基准：P1 `d0c3edb` + WIP `8b6df56`
> 性质：机械集成、构建/合成测试、代码审查；**不做 live 验收，不合并 main**。

## 1. 集成

- 从 `refactor/hazel-p1-20261115` 建 `integrate/p1-round29-20261115`；
- `git merge --no-ff wip/round29-20261115`，保留双方历史；
- 唯一冲突 `docs/README.md`：保留 P1 的 `P0/P1 已做` 设计差距行，加入 WIP 的 UX backlog 行；
- `CredFolderUi.cpp` 自动合并：保留 P1b 的 `ReloadFolder` Repository + WIP 的 `官网 / SSH host 动作…` 文案；
- 合并提交：`102260b`。

## 2. 验证结果

构建目录 `build/vs`（重新 configure，避免旧 18 项缓存）：

| 检查 | 结果 |
| --- | --- |
| Debug 构建 | PASS，无新增 warning |
| CTest | **19/19 PASS**（含 `cred_foundation_tests`） |
| `node tests/opencode_adapter_tests.mjs` | PASS |
| `node tests/opencode_gateway_tests.mjs` | PASS（合成 loopback） |
| `tests/gateway_control_tests.ps1` | PASS |
| `tests/ai_session_tests.ps1` | PASS |
| `tests/fleet_projection_tests.ps1` | PASS |
| `scripts/acceptance.ps1 -SkipLive -SkipBuild -BuildDir build/vs` | PASS（含 GUI 启动、broker 合成、demo folder-check） |
| `scripts/verify-repo-no-live-creds.ps1` | PASS |
| `examples/creds-demo` 工作树 | 干净 |

历史 WIP 回执中的 18/18 是合并前快照；本回执的 19/19 是 P1 `cred_foundation_tests` 加入后的结果。

## 3. 代码审查结论

新增 [ROUND-29 代码审查](CRED-ROUND-29-CODE-REVIEW-2026-11-15.md)。

关键阻断（真实 opencode/direct Gateway 验收前必须由 Codex 修）：

- Node Gateway direct 响应可能回显注入 key（H1）；
- 编码 traversal 可绕过 direct 路径前缀（H2）；
- Gateway 读取非 active 行/未检查 devices（H3）；
- binding 过期检查 fail-open（H4）；
- H5：403 的 `grant_expired`/grant_id 可能来自较旧 expired，掩盖较新 revoked；
- UX-A：签发候选/结果不显示 binding/run/device，用户无法核对签了哪条。

这些不是本次 merge 造成的编译问题；但 WIP 的 opencode/direct 接驳暴露了它们。按计划，发现阻断项后**暂停 P3 Presets**，先交 Codex/Player。

## 4. 未做

- 未做 P3 CMake Presets（因审查阻断项暂停；可另行开始）；
- 未做 CI（仓库无 runner/工作流）、sccache（未安装）；
- 未做真实托盘/计划任务/opencode home/Codex/BeeAPI/原生端点 E2E；
- 未做 live 凭证/grants/ACL/审计文件验收；
- 未合并 main，未合并到 Codex WIP，未覆盖历史回执。

## 5. 交给 Codex

完整清单与顺序说明：[CRED-ROADMAP-REMAINING-2026-11-16](CRED-ROADMAP-REMAINING-2026-11-16.md)。

1. 修 H1–H5，并补 direct secret、encoded path、非 active row、binding expiry、
   拒绝原因优先级回归测试；
2. 处理 M1–M7（Gateway 与 native 的 profile/scope/placement/models/revision 对齐、
   `audit.model` 边界、binding.models 测试、签发对象可见性）；
3. 真实 opencode home/live 身份/binding/grant/CLI 扩展；
4. 真实原生端点 Codex/BeeAPI/外部代理 E2E；
5. 权限签发 UX 与中英文国际化；
6. reconcile WIP 回执的 18/18、未合并状态和本回执。

顺序由 Codex 自行设计；上述分组不是强制先后。维护者 验收项不要改写成 Codex 代码任务。

## 6. 交给 维护者

- 真实桌面/托盘/计划任务启停；
- live 凭证、grants、ACL、审计导出；
- 真实 opencode/Codex/BeeAPI 请求；
- 决定是否在 H1–H4 修复前允许 opencode/direct Gateway 试用（建议不允许）。
