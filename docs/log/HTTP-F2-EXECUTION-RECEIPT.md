# HTTP-F2 执行回执

> 日期：2026-11-17 · 范围：[M0–M3](../design/engineering/CRED-HTTP-F2-MODEL-SCOPE-PLAN.md) · 当前事实以 [STATUS](STATUS.md) 为准。

M0–M3 的 12 项已按本批证据完成。Debug/Release 各 30/30，原版显式 SkipLive 验收通过；这是合成验收，不代签真实桌面/live。

基线保存于 build/http-f2-work：439 份文件原字节与 SHA256、HEAD/branch、完整 Git 状态与根清单；根 15 项，HEAD 29b65b2。开工结构 0 errors，原 29 项 CTest 注册保存于 baseline-tests.json。保护已有 S0–S7、ARCH-D1-A/B1、HTTP-F1 和其他会话材料；不以 HEAD 恢复任何文件。

旧 Broker 正式三例：允许模型被 constraint_model 拒绝、零外发；binding 不允许的模型与 explicit 空列表各返回 allow、外发一次。旧 CTest exit=8，12 项目标断言失败，old-regression-tests.log。初次夹具误将 grants 放在被扫描 folder 内导致 folder_unavailable，移到兄弟路径后才记录上述有效复现；早期夹具失败不算复现证据。

实现：共用有界 body/body_b64 helper，保持 builder 原 method/path/header/body 顺序和 null/base64 接受规则；SAX 对原始 JSON 检查全部层级重复键、UTF-8 和 128 深度；只在约定 JSON 路径产生 Known 模型。Broker 从认证 ID 在同次 FolderLoad 唯一定位 binding，范围/模型上限收紧后调用原 grant evaluator。通过 decision 的 grant/event ID 定位所选 grant，任一模型有限时在 builder 后检查 wire 形式。派生 input 只补合法 Known 请求缺失的 Content-Type；原签名与 body 字节不变，service builder 仍可拒绝。

后段既有 placement/revision 保留，仍用同次 FolderLoad；提前 placement 使用 canonical device，grant 请求仍保留原节点字段。没有重认证、重读 folder、合并 grant 或接入 Native/Node。F1 streaming 函数及 redactor 保留。

初轮聚焦通过：两项目标，4.52s，exit=0；原三例转为 allow / binding_model_denied / binding_resource_invalid，外发 1/0/0。扩展签名篡改、replay、多 grant/ID、wire 认证注入、未知接口、scope/placement、设备别名和流式前置拒绝；最终策略 2211 检查，Broker 110 个契约场景加原三例与既有 F1/Native 全通过。

兼容变化：有限模型只支持四个已定 POST 相对路径及约定 JSON/header/query 形式；Missing/Opaque 需要完整不限模型授权；explicit 空资源和 malformed scope/models 不再放行；query auth 或未知认证 header 不能用于有限模型授权。preflight 错误优先于坏 grants，仍消耗 replay。不限模型路径及 Git/mock/Native/Node 原行为保留。

边界：原 HMAC 消息限 1 MiB，helper 的 body/base64 极值在内存测试，正常认证入口会更早拒绝巨大签名原文；未扩大认证容量。没有真实 bad_alloc 注入，异常屏蔽分支不等于实际内存耗尽测试。synthetic 无效 UTF-8 通过 body_b64 送入，避免原签名 JSON 无法编码该字节。HTTP-F2 不证明 provider 实际模型、任意协议/编码/压缩、并发撤销/快照、OS 隔离或 live 安全；ARCH-D2/D3 未完成。

中间修正：初次扩展预期误写 auth_invalid（实际原 code 为 auth_proof_invalid），多 grant 诊断由原 evaluator 选 constraint_operation/g2/e2，节点不匹配 default_deny 的原 exit=11；均按原契约修正期望，没有改 evaluator。PowerShell 原生管道默认编码曾把新增中文转为问号，已启用 UTF-8 并逐项修复后重新编译/测试；日志保留。未改真实凭证/ACL/任务/home/helper/全局 Git 配置，未执行部署工具，未提交或推送。

## 当前命令与运行结果

环境为 Windows / VS2022 / MSVC / SDK 及上一批同一 bundled CMake 3.31.6-msvc6、Node v24.16.0；仅为当前子进程补 CMake PATH。逐条命令、退出码、耗时保存于 build/http-f2-work/verification-results.json；未引用前批 PASS 作为本批运行结果。

| 命令/阶段 | 结果 | 本批日志 |
|---|---|---|
| 开工 ctest --preset debug --show-only=json-v1；结构检查 | exit=0；原 29 项；结构 0 errors，根 15 项 | baseline-tests.json；开工终端记录 |
| 旧 Broker 构建；新增原三例 CTest | 构建 exit=0；CTest exit=8；三种目标行为复现，12 个相关断言失败 | old-regression-build/tests.log |
| cmake --preset vs2022-x64 | exit=0 | final-configure.log |
| 聚焦构建与 CTest（策略、Broker HTTP/认证/Git/mock、grant、配置准入、F1、CLI、Node） | exit=0；11/11，8.01s | focused-build/tests.log |
| cmake --build --preset debug --parallel；ctest --preset debug --output-on-failure | 均 exit=0；30/30，35.34s | final-debug-build/tests.log |
| cmake --build --preset release --parallel；ctest --preset release --output-on-failure | 均 exit=0；30/30，26.87s | final-release-build/tests.log |
| ctest --preset debug/release --show-only=json-v1（分别） | 均 exit=0；原 29 项逐名保留 + cred_http_access_policy_tests；CLI 路径各指向对应配置 | final-debug/release-registration.log、registration-audit.json |
| powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/acceptance.ps1 -BuildDir build/vs -SkipLive | 原版 exit=0，14 PASS / 2 live SKIP / 0 FAIL，含 30/30 CTest | acceptance.log、acceptance-report.txt |
| powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/verify-repo-no-live-creds.ps1 | exit=0 | hygiene.log |
| 策略与 Broker 测试直接运行 | 均 exit=0；2211 checks / 0 failures；110 契约场景 + 原三例及既有回归 | policy-direct.log、broker-direct.log |
| node scripts/dev/generate-guide.mjs；node scripts/checks/structure-check.mjs；node scripts/dev/generate-guide.mjs --check | 先生成，最终结构/链接/漂移 exit=0 | final-doc-checks.json 及对应日志 |
| node tests/integration/structure_checks_tests.mjs | exit=0；原未知项/根预算/可选 config 等反例保留 | final-structure-tests.log |
| git -c safe.directory=… diff --check；node build/http-f2-work/preservation-audit.cjs | 均 exit=0；原 HEAD/根项不变，439 份全部保留；421 份字节不变、18 份授权更新、4 份新增 | final-diff-check.log、preservation-audit.json、scoped-diff.patch |

正式验收使用 build/acceptance-20261117-200534 的合成副本；没有诊断续跑替代官方 PASS。14 PASS 包括构建、工具写入、CTest、broker ready/mock/拒绝/撤销/审计、demo 与 GUI 进程启动；live placement/ssh 因显式 SkipLive 跳过。GUI 启动不等于真实桌面交互通过。审计 symlink 子用例继续因 Windows 权限 SKIP，未为消除跳过改 ACL；详细输出保存 full-detailed-tests.log。Python/Pillow 仍无可用解释器，本批未运行，不能宣称全语言/实机全覆盖。

scope 审计对照保存的实际 Broker 原字节区块：F1 模式/流处理、原 transport/非流式与 Git handler、原准入/run 认证及 Git/mock 分支一致；BrokerAuth、grant evaluator、ConfiguredAccess、Native/Node、redactor、CLI、结构扫描/注册器、原计划和回执、本机配置、其他会话文档及脚本均保持本批基线字节。原 439 份均有去向，根 15 项未删减；没有缩小扫描范围或豁免未知项。只有计划内 HTTP preflight/wire、共用 body helper、测试/CMake、索引/手册/状态/本回执/离线页发生本批变化。

保留限制：binding_context_invalid 的同快照防御分支未人为制造认证成功后的快照不一致；已实际覆盖身份/run/device/过期/inactive/歧义的原认证拒绝和候选不回退。真实内存分配异常仅由固定 catch 路径审查，非故障注入。1 MiB helper/base64、padding/字符与 size_t 最大值、128/129 深度通过内存测试；正常认证入口的更早签名容量限制保持且有合成验证。最终仅文档补结果后重新生成离线页并运行受影响检查，不重复无变化产品回归。
