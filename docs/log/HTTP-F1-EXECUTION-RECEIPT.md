# HTTP-F1 执行回执

> 日期：2026-11-17 · 范围：[R0–R3 修复计划](../design/engineering/CRED-HTTP-F1-STREAM-REDACTION-PLAN.md) · 当前事实以 [STATUS](STATUS.md) 为准。

本批修复 Broker 响应流的认证值泄露及已知七项精确登记。HTTP-F2、Native/Node 生产逻辑和授权规则未改；R0–R3 的 13 项均已完成；本回执记录当前合成验证，非 live 安全审计。

基线保存到 build/http-f1-work：433 份自有文件的原始字节及 SHA256、HEAD/branch、根清单与完整 Git 状态。HEAD 29b65b2，原未提交 S0–S7/ARCH-D1-A/B1 和其他会话输入均保留；原 28 项注册与 7 项结构错误已当前重查。前批两配置 27/28 属于 2026-11-17 的 B1 证据，本批不冒称重跑了该基线完整测试。

正式加入 F1 bearer/basic/query 完整及跨块六例，旧 Broker 在每例解码拼接断言失败（old-regression-tests.log，CTest exit=8，6 failure），非流式对照通过。修复后独立 redactor 与扩展 Broker HTTP 测试均通过，日志 focused-tests.log。

实现为独立标准 C++ KMP 增量匹配，覆盖所有完整命中区间、合并重叠及相邻区间，每段替换为 ***；字节/NUL/UTF-8 不做语义解析。每个模式独立前缀状态，命中区间尾部合并/头部淘汰各摊还一次，不按命中长度重涂。跨输入保留至多 L-1 未决字节，处理当前字节时瞬时 L；输出 scratch 至多 16384 字节，不复制整个输入块或响应。模式总量受流式去重后 65536 字节上限约束，构造编码前检查加法/乘法长度；空模式忽略、重复去重。

独立测试使用原完整输入离线枚举命中并渲染的参考，覆盖全部切点、逐字节/固定分块、600 组固定种子输入、重叠/相邻/包含/空/单字节/短前缀、NUL/UTF-8、超大单块及重复前缀；sink 返回 false/异常、Finish/Abort/关闭后调用均验证。独立目标直接编译同一实现，不链接 core/PCH/vendor/Windows。

Broker 对流先初始化再外发，所有 Write 捕获异常且首次失败后零次继续；start 接受后才收 body，脱敏后才 base64。正常 Finish/end 均成功才 stream_ok；失败 Abort，不 flush 未决尾部。sink 失败优先 stream_aborted；其次限额/截断 response_too_large；回调乱序/异常 http_failed；其余 transport code 经静态允许表配固定中文消息，未知/空 code 归 http_failed，不反射 transport.message。end 拒绝也记失败审计；错误帧拒绝不重试。审计仍 best-effort，没有加入 start gate。

协议仍为 start/chunk/end/error，seq 连续、无空 chunk；块数/大小可变。truncated 成功 end 改为 error；终态写失败汇总不再假报成功。bytes 继续是 cap 内收到并交给 redactor 的原始 body 数，包含 sink 失败当次接受输入、不含整块拒绝超限量；不等于脱敏/base64/远端消费字节。既有审计省略 bytes=0 的字段保留。

容量特征修正：Basic username=u 时 raw 长 28084 加编码 37448 合计 65532 可用，28085 加编码 37452 合计 65537 被拒绝；初测边界误差已校正。bearer 的 65536/65537 边界分别成功/初始化拒绝且零外发，非流式超限凭证仍沿原规则。超大 query 先被既有 URL 4096 上限 bad_input 拒绝，不能经正常入口覆盖其 64 KiB 初始化极值；保留该顺序，不放宽 builder、不以此假报边界成功。小 query 编码防泄露六例中已覆盖。生产 builder 仍按原流程先组装请求；本批的安全长度检查保护新增模式生成，不宣称解决 builder 自身任意大凭证分配。

结构恢复按第 7 节精确执行：可选 .gitconfig 只按准确文件名登记、仍计入预算并报告本机项，不读内容、不要求存在；三份 Hermes 文档只登记不改正文；scripts/4b-lite 两脚本原位字节保留，新增本层索引和目录注册，与 setup/4b-lite 区分。没有运行脚本或写 Git 配置。反例保留未知项/目录/链接检查，并验证无可选项、准确文件共 15 项、未知近似项及 16 项预算。

## 当前命令与结果

环境：Windows、VS2022 / MSVC 14.44.35207、SDK 10.0.26100.0、CMake 3.31.6-msvc6、Node v24.16.0。CMake 仅为当前构建进程补 PATH，未改系统配置。所有本批日志位于 build/http-f1-work，运行记录 verification-results.json。

| 命令/阶段 | 实际结果 | 日志 |
|---|---|---|
| ctest --preset debug --show-only=json-v1（开工） | exit=0；既有 28 项 | baseline-tests.json |
| node scripts/checks/structure-check.mjs（开工） | exit=1；原 7 项结构登记错误 | baseline-structure.log |
| 旧 Broker 新六例：构建；ctest --preset debug -R ^cred_broker_http_tests$ --output-on-failure | 构建 exit=0，CTest exit=8；6 failure，全为响应解码后未脱敏 | old-regression-build/tests.log |
| 脱敏/Broker HTTP/Native/CLI/Node/结构反例聚焦 | exit=0；6/6，6.19s | focused-build/tests.log |
| cmake --preset vs2022-x64 | exit=0 | final-configure.log |
| cmake --build --preset debug --parallel；ctest --preset debug --output-on-failure | 均 exit=0；29/29，32.47s | final-debug-build/tests.log |
| cmake --build --preset release --parallel；ctest --preset release --output-on-failure | 均 exit=0；29/29，24.56s | final-release-build/tests.log |
| ctest --preset debug/release --show-only=json-v1（分别执行） | 均 exit=0；原 28 项逐名保留 + cred_stream_redactor_tests；CLI 指向对应配置目标 | final-debug/release-registration.log |
| powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/acceptance.ps1 -BuildDir build/vs -SkipLive | 原版 exit=0；14 PASS / 2 live SKIP / 0 FAIL，含 CTest 29/29 | acceptance.log、acceptance-report.txt 副本 |
| powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/verify-repo-no-live-creds.ps1 | exit=0 | hygiene.log |
| cl /c /Y- /showIncludes（脱敏实现独立编译） | exit=0；自身头与标准库，无 JSON/Windows/core PCH | standalone-includes.log |
| node build/http-f1-work/scope-audit.mjs | exit=0；请求准入、非流式响应、Git 与 Broker auth/authorization 段保持原块 | scope-audit.txt |
| node scripts/dev/generate-guide.mjs；node scripts/dev/generate-guide.mjs --check | 均 exit=0；最终页和清单一致 | final-doc-checks.json |
| node scripts/checks/structure-check.mjs；node tests/integration/structure_checks_tests.mjs | 均 exit=0；0 errors，原反例及精确可选项/预算验证通过 | final-structure.log、final-structure-tests.log |
| git -c safe.directory=… diff --check | exit=0；仅既有 LF/CRLF 提示 | final-diff-check.log |
| node build/http-f1-work/preservation-audit.mjs | exit=0；433 份基线全部保留，416 字节相同、17 份授权更新；新增 5 份，根仍 15 项 | preservation-audit.json、scoped-diff.patch |

正式验收使用 build/acceptance-20261117-191836 的虚构数据与 demo 副本。14 PASS 包括构建、写入工具、CTest、broker 就绪/成功/拒绝/撤销/审计、demo ai-plan/check/list 与 GUI 进程启动。live placement 与 live ssh 因显式 SkipLive 跳过，未读取其真实凭证。没有使用诊断续跑替代正式验收。GUI 启动不代表真实桌面/交互验收。

两配置完整测试包含 Native 兼容、CLI 契约、Node gateway/adapter、grant policy/configured access 和结构反例。审计 symlink 子用例仍 SKIP（Windows 缺少符号链接权限），路径/hardlink 其余测试通过；未为消除跳过改权限。Python 当前无解释器，legacy Python/Pillow 未运行。

## 失败修正、差异与覆盖限制

初次新增构建曾因脚本拼接带入中间 BOM 产生 C2143/C4430，移除后通过；集成夹具的一次 CRLF 文本替换未生效，补齐后通过。初次运行的旧固定 chunk 断言已按计划改为 seq/拼接/终态契约。失败尾部断言原误要求完整秘密已被匹配并安全输出的 *** 也必须为空，已纠正为只丢弃未决尾部；零审计 bytes 仍按旧格式省略。Basic 长度预期、query 的前置 URL 拒绝按实际既有 builder 核实后修正测试，未放宽授权或服务规则。相关中间日志 first-build/tests、extended-build/tests、limits-tests 保留，产品无隐瞒的兼容更改。

确认所有 sink 阶段（start、普通 chunk、Finish chunk、end、error）的 false 与异常均进入失败，首次失败后零额外 Write；即使假 transport 无视 false 继续回调也不输出。正常 upstream 503 仍保留 start.status，只有本地失败改变终态。假 transport 的未知 code、含哨兵 message 以及异常 what 均不进入帧、汇总或终态审计。cap 的整块拒绝与 transport sent=true/truncated=true 都发 response_too_large/error，不发 end。

容量与复杂度由实现边界和参考对照证明，不以脆弱计时门槛判定。没有注入真实内存分配失败；初始化 catch 的 bad_alloc 路径由代码审查覆盖，容量拒绝/回调异常已运行，不将其等同实际内存耗尽测试。超大 query 在 builder 先拒绝的边界如前述；本批没有放宽 URL 或新增生产注入端口。

Native/Node、BrokerAuth、grant/configured access、WinHttpTransport、CLI 生产文件，以及 S0–S7/A/B1 原设计/回执均相对本批字节一致。Broker 非流式仅复用模式收集，保留 raw→basic/query 次序及原映射/容量拒绝条件；认证/授权和请求构造位置保持。仅流式认证值替换、分块、严格终态及错误文本是本批有意安全行为变化。未 reset/clean/stash、暂存、提交、推送或部署，HEAD 不变。

HTTP-F2 model/scope 已复现仍未修复。任意编码/压缩/内容语义保持、所有秘密副本清零、跨文件一致性/并发撤销、OS 隔离、真实 provider/客户端 home/桌面/live 仍开放；没有真实凭证、ACL、任务、安装 helper 或全局 Git 配置操作。最终仅文档补结果并重新生成阅读页，故只重跑受影响的结构/链接/漂移、反例、范围与保全检查，不重复无变化产品回归。
