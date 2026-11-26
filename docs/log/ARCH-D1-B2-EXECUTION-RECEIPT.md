# ARCH-D1-B2／D2 执行回执

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

> 日期：2026-11-17 · 范围：[H0–H3，14 项](../design/engineering/CRED-ARCH-D1-B2-HTTP-APPLICATION-PLAN.md) · 当前项目状态以 [STATUS](STATUS.md) 为准。

H0–H3 的 14 项完成。Native 同步 HTTP 用例已提取，两配置各 31/31，原版显式 SkipLive 14 PASS / 2 live SKIP；以下均为本批实际运行证据。B2 完成不表示全部 D1-B、D2 或 D3 完成。

## 基线与原入口证据

build/arch-d1-b2-work 保存实际 445 份自有文件字节/SHA256、HEAD 18bbcb8b9ebb05b778080d8f0e93830aba52fbbc、分支、完整状态及原索引 patch；根 15 项。保留未提交 AIDM-S1 计划、结构计划/索引/STATUS/结构回执/离线页输入及本机 .gitconfig。没有 reset、clean、stash、stage、commit 或 push。

原 Debug 当前 30/30，34.01s；两配置逐名注册与开工结构 0 errors 已保存。提取前补充旧 native_responses 的 16 例并实际构建/运行，exit=0，详见 old-characterization-build-2.log、old-characterization-tests.log、old-characterization-direct.log。原有 Native/socket、多错误优先级与 F1/F2 全保留；不是新包装与新函数互相比较代替旧行为证据。

| 原入口场景 | 实测 status/code/started | Send |
|---|---|---|
| 正常跨块脱敏 | 200/ok/true，echo:[redacted]:end | 1 |
| route + 错误认证 | 404/route_missing/false | 0 |
| placeholder / body 拒绝 | 401/placeholder_required/false；400/body_invalid/false | 0 |
| start 审计不可写 | 503/audit_unavailable/false | 0 |
| head sink false / throw | 502/upstream_failed/true；500/internal_error/true | 各 1 |
| chunk sink false / throw | 502/upstream_failed/true；500/internal_error/true | 各 1 |
| Send 抛错 / 无 head | 500/internal_error/false；502/upstream_failed/false | 各 1 |
| truncated / 尾部拒绝 | 502/upstream_failed/true；502/client_closed/true；pending 不继续输出 | 各 1 |
| terminal false、Send 无 head | 503/audit_unavailable/false | 1 |
| terminal false、成功 head | 200/ok/true | 1 |
| terminal false、head sink false | 502/upstream_failed/true | 1 |

旧入口证据通过实际合成文件控制审计不可写，未改 ACL；terminal 失败由 FakeTransport/head callback 在同步阶段把本测试审计文件替换为目录。审计字段、两事件关联 ID（32 位小写 hex）、grant/event、spec/输出字节与事件顺序均有固定断言。start false 的两次审计尝试由提取后注入测试单独观察，旧文件不可写只能证明无外发，不能假报观察到了文件中不存在的失败记录。

## 实现与同步契约

HttpRequestSpec/Head/Error、两 sink 与 HttpTransport 原定义移至 core/CredHttpTransport.h；旧 adapter 头转引并保留 WinHttpTransport 声明，实现未改。Native 公共头、配置加载、socket、默认 transport 和生命周期不改。execute_configured_http 加入原 cred_folder_core，复用 check_configured_access；不加入纯 grant 库，core 不 include adapter/host/ui。

Native 包装逐字段投影配置，仅装配 broker_random_hex(16) 与 append_folder_audit_to 的必需同步回调，并映射 status/code/started。原日志、ID、steady_clock、finish、route/body/model、folder/B1、service、secret、builder/proxy、start/Send/脱敏/finish 次序及 catch/清零作用域保留。源码审计将整段旧用例仅做指定名字/两依赖替换、去注释/空白后，与新实现精确比较；配置加载及传输定义同样比较，不以测试替代代码范围核对。

新增无 socket 测试直接调用应用用例：ID false 零审计/零 Send；ID 抛错仍在原 try 外；start false 后 terminal 第二次尝试；terminal false 前后 started 差别；start/terminal 异常沿旧 catch/finish 布局；head/chunk/尾部/Send 异常和 false、截断/缺 head、字节上限/原始 body/spec/事件序列均验证。没有为空回调新增成功默认值；callback 缺失/抛错不承诺全局恢复。

撤权测试在 start 审计同步回调写有效 revoke：该请求已授权，仍 Send 一次，下一请求 grant_denied 且不新增 Send。成功后损坏 grants 或将测试 grants 路径换成目录，下一请求拒绝；恢复有效 revoke 仍拒绝。binding/folder 改动也在下一请求重新读取，start 阶段更改不影响已载入本次值；没有 sleep 猜竞争、缓存、锁、再读或自动重试。folder 与 grants 是不同时间读取，不能宣称原子快照、线性化撤权、远端交付或追回字节。

## 本批命令与验证结果

所有日志、逐条命令及退出码保存于 build/arch-d1-b2-work/commands.json 和同名 .log。运行器仅为当前进程补入 VS2022 bundled CMake 路径，不修改系统 PATH 或全局 Git 配置。下列命令从仓根执行，除下文已记录的中间失败外均 exit=0。

| 实际命令 | 本批结果 / 日志 |
|---|---|
| `cmake --preset vs2022-x64` | 配置成功，final-configure.log |
| `cmake --build --preset debug --parallel` | 构建成功，final-debug-build.log |
| `ctest --preset debug --output-on-failure` | 31/31，34.26s，final-debug-tests.log |
| `cmake --build --preset release --parallel` | 构建成功，final-release-build.log |
| `ctest --preset release --output-on-failure` | 31/31，26.60s，final-release-tests.log |
| `ctest --preset debug --show-only=json-v1`、`ctest --preset release --show-only=json-v1` | 各 31 项；原 30 名全部保留，仅新增 cred_configured_http_tests；grant CLI 分别指向 Debug/Release/cred.exe |
| `powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/acceptance.ps1 -BuildDir build/vs -SkipLive` | 原版脚本 exit=0，14 PASS / 2 live SKIP，内含当前 Debug CTest 31/31；未使用诊断续跑 |
| `powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/verify-repo-no-live-creds.ps1` | PASS，未打印凭证值 |
| `build/vs/bin/Debug/cred_configured_http_tests.exe` | 735 checks，0 failures，configured-direct.log |
| `build/vs/bin/Debug/cred_broker_http_tests.exe` | 提取后 16 行观察与提取前逐行一致，post-characterization-direct.log |
| `node build/arch-d1-b2-work/final-evidence.cjs` | 注册、CLI 路径、16 例输出、14/2 汇总及 AIDM-S1 状态段保全均通过，final-evidence.json |
| `node scripts/dev/generate-guide.mjs` | 全量测试前生成；最终仅文档更新后再生成 |
| `node scripts/checks/structure-check.mjs` | 全量前及最终文档检查均 0 errors；根预算/未知项检查未缩小范围 |
| `node tests/integration/structure_checks_tests.mjs` | 最终结构反例检查通过 |
| `node scripts/dev/generate-guide.mjs --check` | 最终只读漂移检查通过 |
| `git -c safe.directory=D:/Projects/cred-ledger diff --check` | 通过，无空白错误 |
| `node build/arch-d1-b2-work/audit.cjs` | 445 份基线无丢失；431 份字节未变，仅 14 份本批允许文件改变，新增 5 份；根仍 15 项，HEAD/索引未变 |

聚焦构建：`cmake --build --preset debug --target cred_configured_http_tests cred_broker_http_tests cred_configured_access_tests cred_grants_tests cred_broker_auth_tests cred_broker_tests --parallel`，exit=0。聚焦运行：`ctest --preset debug -R "^(cred_configured_http_tests|cred_configured_access_tests|cred_broker_http_tests|cred_broker_auth_tests|cred_broker_tests|cred_grants_tests|cred_grant_policy_tests|cred_http_access_policy_tests|cred_stream_redactor_tests|cred_grant_cli_contract_tests|opencode_gateway_tests|opencode_adapter_tests)$" --output-on-failure`，12/12，8.45s，exit=0；涵盖 F1/F2、B1、HTTP/Broker/auth、grant/CLI 及 Node。

共享 transport 头单独以 MSVC `/Y- /showIncludes` 编译通过（transport-header-includes.log）；禁用预编译头后 include 清单无 Windows、adapter 或 nlohmann，避免 PCH 掩盖依赖。原 WinHttpTransport.cpp、Native 公共头/socket、Broker、Node、B1、grant evaluator 及 F1/F2 产品文件相对本批基线字节未变。

本批正式验收夹具是 build/acceptance-20261117-211448，原报告 build/acceptance-report.txt 已复制至本批目录 acceptance-report.txt；详细 CTest 输出保存于 acceptance-last-test.log。两项 live SKIP 为 placement/ssh；CTest 虽然 31/31，其中 audit symlink 子夹具因 Windows symlink 权限不足明确 SKIP，不记为该分支已验证。未运行额外 Python/Pillow 工具；真实 WinHTTP/provider、实机桌面和 live 部署不在本批合成验收结论内。

清单证据对应：H0 见 baseline.json、旧入口日志及原注册；H1 见源码与完整用例规范化等价核对；H2 见 735 条断言、12/12 和逐行特征比对；H3 见上述两配置/正式验收/文档检查与 preservation-audit.json。产品全量运行前已生成离线页；全量通过后的变更仅为清单、STATUS、回执及其生成页，因此只补跑受影响文档/结构/保全检查，没有重复无变化的产品回归。

## 中间失败与限制

首次旧特征插入脚本匹配了带空格函数名，而实际定义无空格，导致声明缺失编译失败；修正定位后在产品提取前运行通过。提取脚本曾因 JavaScript 插值 CMake 变量报 ReferenceError，并受 CRLF 影响漏替换 include/start append，检查后补齐再构建；没有以残缺产物作通过证据。新增测试宏包裹模板逗号触发编译错误，补括号后通过，未放宽产品/测试预期。中间日志保留于 first-extraction-build.log 等。

保留 Native 原脱敏算法和 try/catch，不把它说成与 F1 同义。应用仍含 Windows 秘密清零、宽 FolderLoad 和现有 repository/平台间接依赖，并非跨平台纯策略模块。只证明原守卫作用域未变，不证明全部秘密字符串副本清零。Broker/Node 审计差异、D1-B 窄投影、B3 已认证用例、D3 跨入口失败/一致性、D4 生命周期与 D5 客户端能力/部署验收继续开放。无真实 provider、live/桌面/ACL/任务/home/helper 操作。
