# ROUND-29 完整清单续做回执

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

日期：2026-11-16；执行：CodexGPT；分支：`fix/round29-gateway-security-20261115`。
工作来源：修复工作单 §2 更新要求结合完整 roadmap 继续；H1–H5/UX-A 上一批回执保留。

本批推进 **M1–M5、L1–L6 的代码部分及 D1 文档对齐**。维护者 验收、暂停/延后项、架构待决策项不标为完成。

代码提交：`0491a5c`（M1–M5）、`93150b2`（审计/网络/选择器）、`b14ccd6`（adapter DACL）。

## 交付与限制

| ID | 结果 | 说明 |
| --- | --- | --- |
| M1 | 合成 PASS | Node 检查 profile 为 full/manage/use_only、scope 为 explicit/placed；explicit 必须列出资源，placed 必须有生效 placement。每请求调用既有 `cred placement-check --json`，复用 C++ 最新行/device alias/backup_only/missing 判定，不另建 placement 规则。声明 placements 时 explicit 同样受其限制。CLI/契约不可读或超时拒绝。binding.models 在 Node/native/planner 中检查有效非重复字符串，有限集合要求请求模型属于其中。 |
| M2 | 合成 PASS | grant-check 只使用本次凭证行的正整数 rev；route.resource_revision 不再覆盖。旧 pin + 新凭证/旧 grant 拒绝，新 grant 匹配当前版本可成功。 |
| M3 | 合成 PASS | Node/native 在写 audit.model 前检查标识；1–160 个可打印 ASCII，不含空白、控制字符或 `?=&*`。保留常见 `/ : . _ -`。native 与 planner 共享 `CredModelPolicy.h`，Node 对应相同规则；核心审计 writer 再过滤一次非法 model，不写入原始非法值。 |
| M4 | 合成 PASS；live 待 维护者 | native/Node/planner 覆盖缺失/空集合、有限模型、非数组、数字成员、空字符串、通配符、重复、控制字符、超长名称和范围外模型。旧数据不自动清理或迁移；维护者 核对实际绑定后再部署。 |
| M5 | PASS | Gateway/direct/secret 与 adapter 测试注册进 CTest；通过 `$<TARGET_FILE:cred>` 使用所选构建目录/Debug 或 Release CLI。`acceptance.ps1` 调用 CTest 时一并执行。安装 Node 的当前环境共 21 项；未安装 Node 时 CMake 明确警告并不注册两项，不能将该环境视为完整 Gateway 验收。 |
| L1 | 核心/直接路径/hardlink PASS；symlink 子用例受限 | 核心导出 API 强制传入审计源，持有源句柄防替换，用卷序号+文件 ID 拒绝直接/路径别名/hardlink/symlink 覆盖；缺失源失败关闭。保留 CAS/锁/备份/原子写。当前 Windows 账号无 symlink 创建权限，该子用例显式 SKIP；保留测试供具备权限的环境运行。 |
| L2 | 合成 PASS | 审计读取兼容 `Z`/`z`、秒/小数秒、`+HH:MM`/`-HH:MM`，统一按 UTC 毫秒排序；UI 使用解析后的秒显示本地时间，导出保留原时间字符串。非法偏移/小数仍计为 malformed。 |
| L3 | 文档已对齐 | UI 仅在文件选择摘要显示 source basename，帮助区分轮转文件；完整源目录不进入表格/筛选/导出，basename 也不进入导出。修正历史回执过宽的“源路径不进入展示”措辞。 |
| L4 | 合成 PASS | SSH host 拒绝前导 `-`、非法 DNS label、host:port、畸形 bracket/IPv6；允许普通 DNS/IPv4、合法裸/带括号 IPv6。端口沿用单独 port 字段，只复制 host，不执行命令。 |
| L5 | 构建 PASS；原生选择器交互待 维护者 | 多选超过 16 个文件明确提示且保留原选择，不再静默失败；未为低影响系统文件选择器增加模拟测试。 |
| L6 | Windows 合成 DACL PASS；真实 home 待 维护者 | Windows helper 在创建临时文件时赋予 DACL，写入前即受保护；已有目标用 File.Replace 原子替换并备份，保留原 DACL 规则与继承保护；新文件仅当前用户/SYSTEM/Administrators，禁用广泛继承。配置内容通过 stdin，不经过命令行或日志。POSIX 分支的备份/新文件在创建时 owner-only；本环境未运行 POSIX 测试。 |
| D1 | 已对齐 | 新交接入口解释历史 18/18、集成 19/19、本批 21/21；历史结果保留日期/语义，增加到当前回执的链接，更新 roadmap 和 UX backlog，未把代码合成验证写成部署/live 验收。 |

## 测试

- Debug 构建：`cmake --build build/vs --config Debug --parallel 4`。
- 合成总验收：`powershell -NoProfile -ExecutionPolicy Bypass -File scripts/acceptance.ps1 -SkipLive -SkipBuild -BuildDir build/vs`；CMake/CTest 使用 VS 2022 自带 bin 放到该子进程 PATH。
- CTest 现有 19 项 + Node Gateway/adapter 两项，当前环境 **21/21 PASS**；其中审计 symlink fixture 因权限不可用显式 SKIP。
- `node tests/opencode_gateway_tests.mjs`：H1–H4 + M1–M3 direct/回显/错误/路径/状态/到期/placement/revision/model 边界 PASS；保留原 proxy 成功路径。
- `node tests/opencode_adapter_tests.mjs`：预览/确认/CAS/设置保留/备份/锁冲突、Windows 目标和备份 DACL 规则/继承保护 PASS。
- `cred_broker_http_tests`、`cred_ai_bindings_tests`、`cred_folder_audit_tests`：native/planner/model 审计边界 PASS。
- `cred_ui_tests`：核心审计导出禁止源路径/别名/hardlink、取消/写冲突/失败保留原文、时间戳合并排序 PASS。
- `cred_network_view_tests`：SSH host 正/反例 PASS。
- `scripts/verify-repo-no-live-creds.ps1 -Repo .`：PASS。

合成验收报告：`build/acceptance-report.txt`；本批测试数据：`build/acceptance-20261116-013443`。live placement/SSH 明确 SKIP。

新增 M1–M3 测试在修复前复现 profile/scope/models/placement 放行、旧版本覆盖、非法 model 入审计；修复后通过。ACL 合成测试检查实际访问规则及继承保护；Windows 的 SDDL 自动继承标记可能规范化，不将该标记变化误判为权限变化。

## 后续清单保持可见

- UX-G/H/I（新手说明/统一危险动作与可访问性/国际化）仍按原工作单暂停本轮扩展；本批不重做已完成 UX-A–F。
- P3 Presets 继续暂停；CI、cache 继续延后；P2 Layer/事件总线/undo/后台 IO/profiler 未实施。
- A1 native 迁移 Repository/Result/Log、D2 批量迁移边界仍待决策。本批保留 native 审计路径与授权语义，没有架构重写。
- T1–T6 继续延后；真实托盘/计划任务、opencode home、live 身份/binding/grant、Codex/BeeAPI/代理 E2E、ACL 与多屏/DPI 仍归 维护者。
- 本批不接触 live 凭证/配置/grants/bindings/audit，不改实际 ACL/代理；ACL 测试仅临时合成文件。未改 ledger schema，未合并 main/WIP。
- 开始时已有 `scripts/4b-lite/Start-AiSession.ps1` 未提交修改，保持原样，不纳入本批提交。
- 后续更新（2026-11-17）：UX-G/H/I、P2-1–P2-5、ROUND-31 A9–A15 已完成代码/合成验证，
  T6 动态 DPI 也已实现代码/合成；本页历史结论不更新，现状以
  [唯一状态板](CRED-STATUS-BOARD-2026-11-16.md) 为准。

上一批 push 因 Git helper 缺少 ui-contract 失败；本批最终推送结果以交付消息和 Git 输出为准，不通过读取 live key 或改 helper 绕过认证。

## 推送补记（2026-11-16，CC/Player）

- `fix/round29-gateway-security-20261115` 已由 维护者 身份推送到 origin；本机 `git ls-remote` 与 `git push --dry-run` 均通过。
- Codex/AI 账号的 helper 报 `缺少 ui-contract.jsonl` 是 4b-lite ACL 的预期隔离，不通过修改 ACL/helper 绕过；推送由 维护者 侧完成。
- 本批额外提交 `f881259` 修复 `Start-AiSession.ps1` 的 `$PSScriptRoot` 参数默认值和 `cmd /c` 引号，AIDM 快捷方式已恢复。
- symlink fixture 仍因 Windows 权限 SKIP；真实托盘/任务、opencode home/live、Codex/BeeAPI/原生端点 E2E 仍待 维护者。
