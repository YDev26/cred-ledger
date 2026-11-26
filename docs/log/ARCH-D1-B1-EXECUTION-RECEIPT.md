# ARCH-D1-B1 执行回执

> 日期：2026-11-17 · 范围：[B0–B3 计划](../design/engineering/CRED-ARCH-D1-B1-CONFIGURED-ACCESS-PLAN.md) · 当前状态以 [STATUS](STATUS.md) 为准。

B1 只提取 Native 配置路由准入，并正式注册 CLI 契约测试。B 的完整服务编排、Broker/Node 接入、ARCH-D2 统一、ARCH-D3 一致性均未完成。本批不修改 HTTP-F1/F2 对应 Broker 语义。

## B0 基线与保全

HEAD 29b65b2fd005086e31a68d8ae6fbdc1532a48a7a，分支 fix/round29-gateway-security-20261115。保存在 build/arch-d1-b1-work 的 baseline.json、status-before.txt 和 original/：427 个自有文件的字节副本及 SHA256，包含实际 S0–S7、ARCH-D1-A 与本次 B1/D2 设计输入；不以 HEAD 覆盖。vendor 未修改，缓存保留。

实际根 15 项，包含 .gitconfig；docs/log 三份 HERMES-GITEA-AI-*2026-11-17*.md 与 scripts/4b-lite 也在本批前已存在。这与计划交接说明一致，文件来源未另行确证；本批只保留，不读取其中可能的认证内容，不修改它们或扩大结构豁免。基线结构检查已报告 7 错：UNREGISTERED_ROOT、docs/log 的三项 INDEX_INVENTORY、scripts/4b-lite 的父索引、目录登记和缺索引。开工基线 Debug 构建 exit=0；26 项注册，CTest 25/26（exit=8），唯一失败 repository_structure_check；其余产品、Node 和结构反例通过。日志 baseline-configure.log、baseline-debug-build.log、baseline-debug-tests.log、baseline-tests.json。该失败不归因于 B1，也不宣称开工全绿。

环境沿用 VS2022/MSVC 14.44.35207、Windows SDK 10.0.26100.0、CMake 3.31.6-msvc6、Node v24.16.0；仅为构建进程补入 VS 的 CMake bin，未改系统配置。

## 提取与兼容证据

新增 CredConfiguredAccess.h/.cpp：ConfiguredAccessContext、ConfiguredAccessDecision、ConfiguredAccessDependencies 与 check_configured_access。只借用同次 FolderLoad 和已校验 model，不缓存、不保存引用、不返回秘密/行指针。时钟在 identity/binding/profile 后同步调用，grants 在资源关系检查后同步加载；未到达时零调用，正常路径各一次。回调缺失或异常向外传播，不吞掉、不重试。内部 GrantDecision 仅在实际判定后填充，外层仍映射为 grant_denied。

Native 原位置装配配置上下文和 now_iso8601_utc/load_grants 回调；审计 IDs 仍在放行后填入。逐段对比证实：前段 route/placeholder/body/model/FolderLoad 与原 finish 不变；后段 grant 审计 IDs、service/secret、start audit、transport、跨块脱敏、finish/catch 与基线字节相同。准入分支只做字段映射、拒绝返回及回调替换；Row/Has/Text 原样迁移，Text 在配置加载处保留。证据 extraction-audit.txt 与 audit.mjs。

新实现仅加入 cred_folder_core，复用现有 placement/grant；没有新 core → adapters/ui include，也不向 cred_grant_policy 反向链接。placement 既有平台依赖仍在；FolderLoad 可能带秘密，本模块不是新的纯策略库或无秘密投影。

提取前先补 Native 入口特征，固定 identity+坏 grants、profile+坏 expiry、model+坏 placement、placement+坏 resource、resource+坏 grants 的优先级，断言 status/code/started、零外发、拒绝审计不新增 grant IDs、哨兵不泄露；成功路径一次外发与两条审计的 grant/event/model。旧实现最终 1/1 PASS（old-native-final-build/tests.log），提取后同一断言继续通过。初次断言曾误用短串“e1”搜索整条审计，命中随机 request_id，改为按 JSON 字段检查后通过；产品未变。

新增内存服务测试覆盖多错误优先级、精确 ID 不规范化 alias、profile、expiry==now、models 缺省/空/非法/重复、explicit/placed/placement/resource、grant store/撤销/model/revision、六字段原决定、每次取时/重新读 grants、同步异常与返回值所有权。新增 CLI Node 测试每配置只运行 CTest 显式传入的目标 cred.exe，独占 mkdtemp、固定时间、5s 调用超时及 finally 清理；四种完整 JSON/退出码/哨兵检查来自 A 批契约，空 ID 继续省略。

## HTTP-F1：observed

一次性程序 http-probe.cpp 使用 FakeTransport 与虚构夹具，不执行真实网络。代码和固定辅助源码保留在 build/arch-d1-b1-work，结果 http-probe-results.json；build-probe.cmd、http-probe-final-build.log 和 http-probe.log 记录运行（最终 exit=0）。首次独立探针链接缺 user32 导致 LNK2019，补齐与现有测试相同的库后运行；未改产品目标。

前置条件：active AI/device、合法未过期 binding、有效 grant、正常 placement/revision、service 允许 POST chat/completions；run 请求用虚构 HMAC key 签名，时间固定 2026-11-13T12:00:00Z。假上游分别回显实际 bearer key、Basic 的 base64(username:secret)、带特殊字符的 query 编码值；已核对 transport 请求中的注入值与回显表示一致。

| 哨兵表示 | 单完整块 | 跨三块 | 非流式对照 |
|---|---|---|---|
| bearer 原值 | stream_ok / 1 次外发 / 1 chunk；解码仍含哨兵 | stream_ok / 1 次外发 / 3 chunks；拼接解码仍含哨兵 | allow；body 不含原表示 |
| Basic 编码 | 同上，仍含编码值 | 同上，仍含编码值 | allow；body 不含编码值 |
| query 百分号编码 | 同上，仍含编码值 | 同上，仍含编码值 | allow；body 不含编码值 |

6 个流式场景均 allow=true，结束帧 end，全部 chunk 可解码且拼接后与假上游 echo 完全相同。base64 帧没有保护这些认证表示。这是合成运行观察，非仅源码推断；未把泄露设为长期 CTest 成功标准，也未用汇总 response 无明文来代替逐帧检查。

## HTTP-F2：observed

独立 fresh BrokerAuthState、虚构 HMAC/run、相同合法 AI/device/placement/service/revision；input 是 POST JSON body，model=allowed-model。三例认证成功后的 runs 均为 1，grant 合法，分别改动下列约束，未改其他前置条件。

| 场景 | 实际响应 | transport 次数 | 实际观察 |
|---|---|---|---|
| grant.models=[allowed-model]，binding 未设 models | allow=false / constraint_model / exit 13 | 0 | body 中模型允许仍被拒绝；未外发 |
| grant 不限 models，binding.models=[other-model] | allow=true / allow / exit 0 | 1 | body 原样外发，binding 的另一模型限制未阻止 |
| grant 不限 models，binding scope=explicit 且 resource_ids=[] | allow=true / allow / exit 0 | 1 | 空显式资源列表未阻止本次 credential 请求 |

不能将以上概括成所有 model/scope 均可绕过。非 JSON、GET /models、body_b64、重复 JSON key、不同认证/错误分支不在这些探针覆盖内。建议先设计 F1 的有界跨块脱敏及结束/失败/sink 拒绝尾部语义，再明确 F2 通用 HTTP 模型提取与 scope 契约；修复另批实施，不以本批兼容保留为永久安全要求。

## 当前验证记录

所有日志在 build/arch-d1-b1-work。B0–B3 的 14 项执行记录已完成；全仓验证仍因开工已有结构问题失败，不报告 28/28 或正式验收通过。

| 命令/阶段 | 实际结果 | 日志 |
|---|---|---|
| cmake --preset vs2022-x64 | exit=0 | final-configure.log |
| cmake --build --preset debug --parallel | exit=0 | final-debug-build.log |
| ctest --preset debug --output-on-failure | exit=8；27/28，30.62s，唯一失败 repository_structure_check | final-debug-tests.log |
| cmake --build --preset release --parallel | exit=0 | final-release-build.log |
| ctest --preset release --output-on-failure | exit=8；27/28，23.48s，同一结构失败 | final-release-tests.log |
| ctest --preset debug/release --show-only=json-v1（分别执行） | 均 exit=0；原 26 项逐名保留，新增 configured_access 与 CLI 共 28 项；CLI 指向相应配置的 cred.exe | final-debug/release-registration.log |
| 聚焦 CTest：configured_access、Native/Broker HTTP、grant policy/grants、CLI、两个 Node | exit=0；7/7 | focused-tests.log |
| powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/acceptance.ps1 -BuildDir build/vs -SkipLive | exit=1；2 PASS / 1 FAIL / 0 SKIP，CTest stderr 在 PowerShell Stop 下触发原 catch，line 140 提前结束；余项未执行 | acceptance.log、acceptance-report.txt 副本 |
| build 内 acceptance-continue-diagnostic.ps1 -BuildDir build/vs -SkipLive | exit=1；13 PASS / 1 FAIL / 2 live SKIP；唯一 FAIL 仍为 CTest exit=8 | acceptance-continued.log、acceptance-continued-report.txt |
| cl /c /Y- /showIncludes（新头与实现分别编译） | exit=0；显式 include 足够，无 Windows/NativeEndpoint/adapters 或 PCH 头 | standalone-includes.log |
| node build/arch-d1-b1-work/audit.mjs | exit=0；原分支与前后半段核对通过 | extraction-audit.txt |
| node scripts/dev/generate-guide.mjs；node scripts/dev/generate-guide.mjs --check | 均 exit=0；最终离线页已同步 | final-doc-checks.json |
| node scripts/checks/structure-check.mjs | exit=1；7 错与基线逐项一致，无新增内部链接/登记错误 | final-structure.json、final-structure.log |
| powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/verify-repo-no-live-creds.ps1 | exit=0 | hygiene.log |
| git -c safe.directory=… diff --check | exit=0；仅既有 LF/CRLF 提示 | diff-check.log |
| node build/arch-d1-b1-work/preservation-audit.mjs | exit=0；427 份均保留，413 字节一致、14 份授权更新，新增 5 份；根 15 项 | preservation-audit.json、scoped-diff.patch |

正式验收脚本未修改。诊断副本仅在执行同一完整 CTest 时把 ErrorActionPreference 临时设为 Continue，随后恢复，让原脚本自己的 exit/status 判断记为 FAIL 后继续；没有过滤测试、改退出码或绕过 start audit。副本仍显式 SkipLive 并返回 1。其余 13 PASS 包括构建、写入工具、broker 就绪/成功/拒绝/撤销/审计、demo ai-plan/check/list 与 GUI 启动；live placement/ssh 各跳过。诊断数据在 build/acceptance-20261117-163100；原验收另有自己的临时目录，不接触真实文件夹。

完整 CTest 保留审计 symlink 子用例 SKIP：Windows 缺少符号链接权限；未改权限消除跳过。其余受影响及原有测试均通过。Python 当前无解释器，legacy Python/Pillow 未运行。最终只改状态/回执/清单与派生离线页，产品无变化，因此只补跑结构/链接/漂移与保全检查，不重复无变化的全套产品测试。

## 最终差异与偏差

新增两份服务文件、一份内存测试、一份正式 CLI 测试和本回执。仅一份 Native 生产实现、CMake、相关测试/索引/状态/两份 B1/D2 设计与生成页发生变化；B1/D2 保留原英文交接与设计正文，仅补执行状态、复选框和运行观察入口。原 A 批类型/策略/UTC、其他 core、Broker、Node、UI、host、结构计划及 A 批历史回执全部字节一致。HEAD 未变，未 reset/clean/stash 或暂存。

未观察到 Native 产品行为偏差；局部断言的短串误命中已校正，诊断编译补库不影响产品。全仓与正式验收未通过是已知结构问题的当前真实结果。结构失败、诊断续跑和 HTTP-F1/F2 的安全缺口均单独记录，不转化成 B1 需要静默修复的新规则。B1 完成不代表 B、ARCH-D2 或 ARCH-D3 完成。

## 未验证边界

不宣称跨文件快照、并发撤销线性化、OS 身份隔离、真实桌面/多屏/live 或 provider 验收。入口 clock/load 回调异常由服务单测验证向外传播；原 Native catch/finish 通过源码差异核对保持，未新增生产注入接口强行模拟系统时钟/加载器抛错。审计 symlink 子用例因权限跳过，Python 工具未运行。未提交、推送、部署；未改真实凭证、ACL、计划任务、已安装 helper 或客户端 home。
