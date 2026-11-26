# ARCH-D1-A 执行回执

> 日期：2026-11-17 · 范围：[ARCH-D1 设计](../design/engineering/CRED-ARCH-D1-POLICY-BOUNDARY.md) 的 A0–A3 · 当前进度以 [STATUS](STATUS.md) 为准。

本回执只记录 A 批的实际实施与合成验证。B 应用服务仍为设计，Native/Broker/Node 的运行逻辑没有改动。先前 S0–S7 的未提交迁移与设计文档作为输入保留，不以 HEAD 覆盖。

## 基线与保全

HEAD：29b65b2fd005086e31a68d8ae6fbdc1532a48a7a；分支：fix/round29-gateway-security-20261115。开工时根实际 14 项。独立保存 411 个自有源码、资源、文档、工具与配置文件的原始字节、SHA256 和完整 Git 状态，位于本机 build/arch-d1-work/original、baseline.json、status-before.txt；该目录不入库。vendor 与 Python 缓存未修改，未执行 reset/clean/stash。

Windows / VS2022 MSVC 14.44.35207 / SDK 10.0.26100.0；CMake 3.31.6-msvc6，Node v24.16.0。CMake 不在原 PATH，每次构建仅为当前进程补入 VS 自带 CMake 的 bin；不修改系统配置。

## 已实施与行为证据

新增 CredGrantTypes、CredGrantEvaluation、CredGrantVocabulary、CredUtc，共六个生产文件。原七个 struct 的字段、顺序、默认值，evaluate_grants、纯辅助函数、UTC 解析与词表内容均逐段比较原始副本；判定和 UTC 函数体完全一致。CredGrants.cpp 的其余加载/JSON/schema/重放实现、CredFolderSupport.cpp 的其余文件/时钟实现保持原样。旧头继续提供原 API；原生产调用点保持。

新增 STATIC cred_grant_policy，仅编译两份实现；cred_folder_core PUBLIC 链接它，原目标与测试名称保留。新增 cred_grant_policy_tests 只链接窄库，使用内存与显式时间，不读取文件、系统时钟或加载器。原 cred_grants_tests 补充物理行顺序与 ID 排序/尾事件/相同时间拒绝的组合契约。

固定期望的特征断言先在旧实现上运行，再迁移到窄库：六字段结果、加载错误优先、usage、首个可用 vector 项、当前候选/同时间后者优先、撤销/到期/生效/epoch、身份、动作/operation、范围、模型、管理入口、AI secret、离线及 UTC 均有覆盖。

UTC 初始特征测试对 CRT 上界的预期不正确，曾失败（CTest exit=8）；随后核对旧解析器与已安装 UCRT 源码并修正测试期望，未改生产算法。此 MSVC CRT 接受到 3001-01-19T21:59:59Z（32536850399），下一秒拒绝，失败保留输出值。完整探查在 utc-probe.log；旧实现最终特征测试 2/2 PASS，exit=0。

## 依赖审查

使用 cl /c /Y- /std:c++17 /utf-8 /MTd /showIncludes，分别独立编译两份实现和四份单头翻译单元，均 exit=0。仅提供仓库 src、MSVC include、UCRT include 路径；实际传递 include 不含 JSON、filesystem、Windows/WinHTTP、adapters/ui、日志或 core PCH。dumpbin /symbols 的未定义符号为标准库/CRT、安全 cookie 与内部 UTC 解析；没有文件/取时/平台 API。唯一词表由加载器与判定器共享。

生成的策略库和独立测试 vcxproj 不引用 folder_core、vendor 或 PCH。策略库无显式平台链接项；独立测试的链接输入只有窄库加 MSVC/CMake 的标准运行库与默认系统库清单。默认清单含 kernel32/user32 等，是工具链通用设置，不来自 folder_core 传递依赖；不能据此宣称最终 Windows 可执行文件没有系统运行时导入。原 UTC 对 MSVC CRT 的依赖保留，不宣称跨平台。

逐段审查、独立编译/include 与对象符号证据在 build/arch-d1-work/dependency-audit.txt、*-includes.log、*-symbols.log；本机 audit.mjs 可复查。

## 命令与结果

本批 A0–A3 的 14 项任务均已有实际证据。所有日志位于 build/arch-d1-work；下表不引用旧结构批 PASS 代替当前运行。完整产品构建/测试通过后，最终只修改回执、状态与清单并重生成离线页，因此只重跑受影响的结构/漂移检查，不重复无变化的产品测试。

| 命令/阶段 | 结果 | 日志 |
|---|---|---|
| cmake --preset vs2022-x64（开工基线） | exit=0 | baseline-configure.log |
| cmake --build --preset debug --parallel；ctest --preset debug --output-on-failure（基线） | 均 exit=0；25/25 | baseline-debug-build.log、baseline-debug-tests.log |
| cmake --build --preset release --parallel；ctest --preset release --output-on-failure（基线） | 均 exit=0；25/25 | baseline-release-build.log、baseline-release-tests.log |
| 旧实现特征测试：构建 grants/policy；ctest --preset debug -R ^(cred_grants_tests|cred_grant_policy_tests)$ --output-on-failure | 最终均 exit=0；2/2 | characterize-final-build.log、characterize-final-tests.log |
| 提取后重新 configure、聚焦构建/CTest | 均 exit=0；2/2 | extract-configure.log、extract-build.log、extract-tests.log |
| node build/arch-d1-work/audit.mjs | exit=0 | dependency-audit.txt 与 include/symbol 日志 |
| cmake --preset vs2022-x64（提取后完整验证） | exit=0 | final-configure.log |
| cmake --build --preset debug --parallel；ctest --preset debug --output-on-failure | 均 exit=0；26/26，30.03s | final-debug-build.log、final-debug-tests.log |
| cmake --build --preset release --parallel；ctest --preset release --output-on-failure | 均 exit=0；26/26，22.74s | final-release-build.log、final-release-tests.log |
| ctest --preset debug/release --show-only=json-v1（分别执行） | 均 exit=0；按名称逐一对比：原 25 项保留 + 1 项策略 | final-debug-registration.log、final-release-registration.log |
| node build/arch-d1-work/cli-contract.mjs | 最终 exit=0；两配置共 8 项，哨兵无泄露 | cli-contract-results.json |
| powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/acceptance.ps1 -BuildDir build/vs -SkipLive | exit=0；14 PASS / 2 SKIP / 0 FAIL；其中 CTest 26/26 | acceptance.log、acceptance-report.txt 副本 |
| node scripts/dev/generate-guide.mjs | exit=0；重新生成离线页/清单 | final-doc-checks.log |
| node scripts/checks/structure-check.mjs；node scripts/dev/generate-guide.mjs --check | 均 exit=0；内部结构/链接有效，无漂移 | final-doc-checks.log |
| powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/verify-repo-no-live-creds.ps1 | exit=0 | final-hygiene.log |
| git -c safe.directory=… diff --check | exit=0；仅既有换行提示 | final-hygiene.log |
| node build/arch-d1-work/preservation-audit.mjs | exit=0；根 14 项；差异全部在授权范围 | preservation-audit.json、scoped-diff.patch |

两套完整 CTest 都包含 cred_grant_policy_tests、cred_grants_tests、cred_grant_write_tests、cred_broker_tests、cred_broker_http_tests、cred_broker_auth_tests、cred_ai_bindings_tests、cred_foundation_tests；Native 的 grant_denied/403 兼容断言在 cred_broker_http_tests 中继续通过。opencode_gateway_tests、opencode_adapter_tests、repository_structure_check、repository_structure_tests 也按名称核对注册且通过，不只根据总数判断。

CLI 临时脚本用固定时间、虚构 grant 与两个配置的当前 cred.exe，逐项 deepEqual 校验允许/模型拒绝的完整六字段、空 ID 省略的默认拒绝、usage 退出码，并确认诊断不回显哨兵。该脚本仅留在 build 作为执行证据，未新增 CTest 项。首次脚本把 usage 消息文字误写为另一种表述，assert exit=1；按原始副本中的“now 必须是 RFC3339 UTC”校正测试期望后 8 项通过，未改 CLI 或产品行为。

合成验收使用 build/acceptance-20261117-150442 的副本；14 PASS 包括构建、写入工具、CTest、broker 就绪/成功/拒绝/撤销/审计、demo ai-plan/check/list 与 GUI 进程启动。live placement、live ssh 因显式 -SkipLive 跳过，未读取对应真实凭证。GUI 启动不代表人工桌面验收。审计 symlink 子用例因 Windows 缺少符号链接权限 SKIP（其余路径/hardlink 继续通过）；没有修改权限以消除跳过。

## 最终差异与偏差

411 份基线文件均仍存在：397 份字节一致，14 份仅在授权范围变化，新增 6 份生产文件、1 份测试和本回执，共 8 份。全部 adapters、host、UI、其他设计文档及工具相对本批基线字节一致；原设计文档只更新状态、任务说明与 14 个复选框，保留原正文和英文交接。HEAD 不变。新增/修改文件另查尾随空白（覆盖 Git 尚未跟踪的新文件），无问题。

已核对 evaluate_grants 与 parse_utc_rfc3339 各仅一处生产定义，其余为声明/调用。未观察到产品行为差异；偏差仅为旧 CRT 边界和 CLI 文本特征期望校正、工具链默认系统库清单的如实说明。没有把 ARCH-D1 全体或 B 标成实现完成。

根仍 14 项；build 内保留原生成物和本批证据，scripts/tests 的 Python 缓存保留。结构检查的外部参考与历史字面路径提示是原有已解释材料，不计内部失效链接。未新增根项、目录、服务接口或入口合并。

## 未验证与边界

未提交、推送、部署、请求真实 provider，未修改真实凭证、ACL、计划任务、Git helper 或客户端 home。真实桌面、多屏、live 与并发一致性未验收；B 的认证/审计/编排差异留给后续设计。Python 当前不在 PATH，未运行 legacy Python/Pillow 工具。
