# ROUND-29 Gateway 安全修复与签发 UI 回执

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

> 本页保留首批修复结果（19/19 + 单独 Node 测试）。M1–M5/LOW 后续已推进，当前 21 项测试和限制见 [续做回执](CRED-ROUND-29-FOLLOWUP-RECEIPT.md)；下文“仍未覆盖”指首批交付时状态。

日期：2026-11-16；执行：CodexGPT。

工作单：`_briefs/凭证管理器/ROUND-29-修复-Gateway安全验收-给CodexGPT.md`。
分支：`fix/round29-gateway-security-20261115`。保留集成基线及现有文档提交，未合并 main/WIP、未改写历史。

结果：**H1–H5 + UX-A 代码及合成验收 PASS；真实客户端/桌面验收待 维护者。**
本回执补充历史 ROUND-29 回执，不把历史 18/18 改写为本次结果。

## 交付

| 项目 | 修复与验证 |
| --- | --- |
| H1 | direct 响应按字节流跨 chunk 替换注入值，保留结尾；覆盖原值、URL/form 编码、Basic 编码及允许返回的 Content-Type；上游错误日志使用固定文本。bearer/header/query/basic × HTTP 200/400/500 合成回显均脱敏。 |
| H2 | 在 URL 规范化前检查原始 request target；拒绝 dot 段、编码 dot/slash/backslash、二次编码、非法百分号、客户端 query/fragment。客户端 query 全部拒绝；Gateway 自己的 query 认证注入保留。 |
| H3 | identity/service/credential/binding/device 读取最新行后要求 active，排除 deleted/delete；校验设备目录存在且有效。 |
| H4 | binding.expires_at 必须为有效 UTC 秒时间，缺失/类型错误/日期溢出/过期均拒绝。 |
| H5 | 在完整匹配的拒绝候选中取最新 issued_at；返回相应 grant_id，撤销返回 revoke event_id。旧 expired 不再覆盖新 revoked；多个 expired 取最新；精确到期拒绝。仍存在任意合法 grant 时继续 allow。 |
| UX-A | 候选显示 binding_id/ai_id/run_id/device_id/resource/operations/models，不默认选第一项。明确选择后显示摘要，刷新保留该候选仍存在时的选择。确认和成功结果显示新 grant ID、完整对象范围、到期本地时间及 UTC 偏移、绑定上限；新增 Grant/Run/Device 列并选中新 grant。摘要只读，可键盘复制。 |
| 有效期 | 15m、1/4/8/12h、1/3/7/14/30/90d、365d、永久、自定义小时/天；所有 AI 请求受绑定上限约束。永久需独立第二次确认，请求记录在既有授权事件 reason 中。 |
| 模型 | 从绑定/现有 grant 上限生成勾选列表，全选/全不选、自定义追加、受限/未限制状态与高级文本同步；有限上限不能通过清空或追加范围外模型放宽。 |
| 拒绝详情 | Gateway 返回安全字段名 fields 与 grant/event ID；run/device/operation/model/expiry 不匹配可辨认。错误响应不返回 secret 或 CLI 错误原文。 |

永久沿用现有必填 expires_at，不引入无限期 schema：AI 等于当前绑定上限；人工签发使用 CRT 支持的 3000 年时间上限，并在选项/二次确认说明、reason 留痕。普通有效期默认 1 天，自定义值必须为正整数，超出上限时截到上限。

## 失败 → 修复 → 通过

- 修复前运行新增 direct 合成用例：12 组认证/状态回显泄漏，编码路径/query、非 active 行/缺失 device、缺失/非法到期检查失败。修复后全部通过；原有合法 proxy/direct 继续成功。
- H5 修复前 grant 测试有 4 处失败（拒绝码、grant ID、revoke event ID、最新 expired ID）；修复后通过，另验证合法旧 grant 仍能 allow。
- UX-A 新测试修复前失败于 `Candidate must require explicit selection before issuing`；修复后通过候选、确认、结果字段、控件时长计算、自定义值校验、模型选择/追加、永久二次确认取消不写入/确认后留痕、新 grant 选中。保留原有取消、续期、撤销、模型收窄、CAS 冲突测试。
- direct 测试专用 preload 把 `https://synthetic.invalid` 的请求传给 loopback 假上游；生产 Gateway 不导入测试 preload，不增加忽略证书/TLS 开关，不连接公网。
- 合成回显按单字节切分；额外验证每个切分位置、重叠模式、UTF-8 边界、短尾缀；响应正文/响应头/审计/进程日志均检查无注入值残留。

## 运行结果

| 命令 | 结果 |
| --- | --- |
| `cmake --build build/vs --config Debug --parallel 4` | PASS |
| `ctest --test-dir build/vs -C Debug --output-on-failure --timeout 45` | **19/19 PASS** |
| `node tests/opencode_gateway_tests.mjs` | PASS（proxy + direct 安全用例 + 拒绝字段） |
| `node tests/opencode_adapter_tests.mjs` | PASS |
| `powershell -NoProfile -ExecutionPolicy Bypass -File tests/gateway_control_tests.ps1` | PASS |
| `powershell -NoProfile -ExecutionPolicy Bypass -File tests/ai_session_tests.ps1` | PASS |
| `powershell -NoProfile -ExecutionPolicy Bypass -File tests/fleet_projection_tests.ps1` | PASS |
| `powershell -NoProfile -ExecutionPolicy Bypass -File scripts/acceptance.ps1 -SkipLive -SkipBuild -BuildDir build/vs` | PASS，内含 CTest 19/19、broker、demo、GUI startup；live 明确 SKIP |
| `powershell -NoProfile -ExecutionPolicy Bypass -File scripts/verify-repo-no-live-creds.ps1 -Repo .` | PASS |

构建/CTest 使用 VS 2022 自带 CMake bin。acceptance 首次因环境 PATH 无 ctest 中止；在子进程 PATH 加入该目录后完整通过。报告：`build/acceptance-report.txt`，合成目录：`build/acceptance-20261116-011304`。

提交：`3acf75c`（H1–H5）、`82ebff1`（签发 UI 与测试）；文档由随后回执提交记录。

推送状态：已执行 `git push -u origin fix/round29-gateway-security-20261115`，但当前 Git 凭证 helper 报“缺少 ui-contract.jsonl”，随后因无法取得用户名失败。本地提交完整，尚未推送；没有修改认证配置或读取 live 凭证来绕过该问题。认证环境恢复后可重试同一命令。

## 仍未覆盖与边界

- M1–M5 follow-up 未作为本轮验收完成：profile/scope/placement/binding models、route.resource_revision、audit.model 边界仍需独立处理。M5 的 direct/secret 测试部分已实现，接入 CTest/acceptance 的部分待做，目前需单独运行 Node 命令。
- 测试没有验证真实 TLS/代理出口、真实客户端 SDK、live 身份/绑定/grants、opencode home、托盘/计划任务或桌面多 DPI；由 维护者 验收。
- 未读写 live key/config/grant/binding/audit，未改 ACL/代理，未改 audit/grant/binding schema；未实现 P3 Presets 或其他 UX/i18n backlog。
- H1 是注入值及所列编码的精确替换，不宣称覆盖任意可逆变换、字符逐个 JSON 转义或其他隐写形式。
- 修复分支通过合成测试不等于已部署；真实 direct/opencode 可用性仍待 维护者 验收，尤其需要另行处理 M1/M2 授权一致性事项。
