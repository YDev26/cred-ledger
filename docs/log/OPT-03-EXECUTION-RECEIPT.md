# OPT-03A/B 执行回执

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

> 日期：2026-11-19 · 范围：v3 P0–P4（20 项），仅 OPT-03A/B · 状态：P0–P4 全部 20 项完成，已限定开发备份；待独立设计复核。唯一当前状态见 [STATUS](STATUS.md)，任务依据见 [v3 计划](../design/engineering/CRED-OPT-03-ARCHITECTURE-AND-NATIVE-PLAN.md)。开发备份不是发布或正式验收。

## 1. 交付与范围

Native 唯一完整同步编排从 src/core/CredConfiguredHttp.cpp 移到 `src/application/CredConfiguredHttpUseCase.cpp`（已删除），旧 cpp 移除。`src/application/CredConfiguredHttpUseCase.h`（已删除） 显式借用 folder/UTC/grant 三个必需同步回调，没有成功默认值。旧头/API（当时的 `src/core/CredConfiguredHttp.h`，现归 `src/application/CredConfiguredHttpUseCase.h`（已删除）） 与 ID/audit 两字段保持；adapter 兼容入口（当时的 `src/adapters/CredConfiguredHttp.cpp`，现由 `src/adapters/CredNativeRequest.cpp`（已删除） 直接装配） 只装配原生产 Repository、UTC 和 grants 实现。Native wrapper、transport、B1 判据、授权、audit、协议、revision/CAS、退出码、UI/资源均未改。

按原读取点使用环境，不预读/缓存/锁/重试，不统一 Broker/Node。阶段 0–7 由局部中文注释标识，正文除入口/环境替换及注释外与开工实际文件一致。秘密与头的 RAII 作用域未移动；Native 原脱敏未替换为 Broker F1。旧入口和新用例只有各一份定义，仍编入 cred_folder_core，没有新增应用库或通用管线。

开发事实唯一正文是[开发手册 §4](../manuals/CRED-DEV-MANUAL.md#4-模块职责与编辑入口)：分别列实际 include 图、CMake 链接图与运行调用图；管理/请求/生命周期三条源码路线、数据敏感性和模块契约卡。准确记录 R67/R8 展示 JSONL、个人偏好、共享主列表/详情与二级编辑和保留的专用逻辑。源码/检查/测试/log 索引按实际深度登记，根项仍为 15。

## 2. 实际基线与保全

开工 HEAD：`271a769b8813187284943cf6a7c1355b163cb0e0`；分支：`fix/round29-gateway-security-20261115`，upstream 为同名 origin 分支。基线与未提交文件摘要分开记录，不能把 dirty 输入说成该 commit 内容。

实际 dirty 输入：engineering/INDEX_3.md、guide/index.html、guide/manifest.json、OPT-02-EXECUTION-RECEIPT.md、STATUS.md；未跟踪 .gitconfig、CRED-DESIGN-EXPERIENCE.md、OPT-03 v3 任务书。2710 个相关 tracked/指定设计文件的原字节保存于 build/opt-03/baseline，HEAD、dirty、根项和逐文件 SHA-256 保存在 baseline.json。没有以 HEAD 覆盖前批输入，没有 reset/clean/stash。

OPT-02 回执 §21.6/§22 与无关经验库保持开工原字节；engineering 索引的经验库登记行保留工作区，限定备份时排除该行。.gitconfig 只计根项，不读、不暂存；build/本机配置不入库。共享 STATUS/guide 以实际 dirty 文件继续编辑，不覆盖已有内容。保全结果与明确备份清单在收尾节补记。

## 3. 二十项证据对照

| 任务 | 实际完成与证据 |
|---|---|
| P0.1 | 阅读 OPT-02 §21/§22；保存实际 HEAD/dirty/2710 文件字节摘要、root=15、原 CTest 注册 |
| P0.2 | rg 核对唯一旧定义、Native wrapper 与文件测试调用；确认旧签名与两回调未改；Native/socket 实际在 cred_broker_http_tests |
| P0.3 | 产品提取前 Debug 构建成功，Native/B1/B2/HTTP 四项 4/4；保存 78 组状态/head/chunk/audit 特征，原用例 948 断言零失败 |
| P0.4 | STATUS 登记进行中，再按最终证据收尾；原 OPT-02 回执未改，保留其开放问题 |
| P1.1 | 开发手册 §4 三类图及当前/目标/过渡边界；混合 cred_folder_core 事实明确 |
| P1.2 | 管理/请求/生命周期三路线直接链接源码；Native/Broker/Node 分别核对，F1/F2 修复前差异仅作历史 |
| P1.3 | 数据读写/敏感性地图和接口契约卡；字段引用接口，区别人类操作/机器接入/开发事实 |
| P1.4 | application 与直接父索引/结构登记；暂缓 Broker/平台/存储/Node/UI 演进，root 未增加 |
| P2.1 | 新 application 实现/环境头、旧 adapter 薄装配，旧 core cpp 移除，API/类型不变 |
| P2.2 | folder、UTC、grant 原点调用；复用 B1，内存次数和相对顺序断言，无预读/缓存 |
| P2.3 | 阶段与接口中文短注释；ID try 外、finish 二次审计异常、started/sink、清零作用域保留 |
| P2.4 | CMake 只替换实现路径；旧 Native wrapper 原字节不变，生产和测试用同一应用正文 |
| P3.1 | MemoryProbe 直接构造 FolderLoad/GrantStore，固定 UTC，FakeTransport，无 folder/grant 文件加载器或日志初始化；允许/拒绝/加载失败/计数顺序 |
| P3.2 | 环境缺失/异常、ID/审计异常、start/terminal false/throw、head/chunk/tail false/throw、截断/超限/尾部、两入口结果/wire/审计一致性和撤权下一次观察；最终 configured HTTP 1353 断言零失败 |
| P3.3 | 独立边界检查 + 最终 26 个临时合成案例：合法环境/日志/清零通过，反向 include/直接 I/O/平台调用/重复实现/旧实现/构建及注册删减拒绝 |
| P3.4 | 受影响 Debug 七目标成功；产品四项通过，检查器误报修正后仅补边界两项 2/2；提交复核补齐 Foundation include 注册覆盖后同专项 2/2；GUI 唯一双语 ui-smoke 1/1；未跑无关矩阵/全量/SkipLive |
| P4.1 | 最终源码对照唯一事实地图；不改 UI 或配置来源规则；源码/检查/测试/log 索引更新 |
| P4.2 | 本回执、STATUS、任务单证据与复选框按实际结果登记；失败、偏差及未验证边界保留 |
| P4.3 | 离线生成、结构/链接/反例/漂移/空白与保全审计结果在 §6 补记 |
| P4.4 | 人工复核路线见 §7；已授权限定个人 Gitea 正常开发备份结果在 §8 补记，不执行 OPT-03C |

## 4. 旧新行为与可重现证据

本机证据目录 build/opt-03（不入库）：run.cjs 为本次 runner；commands.json 逐命令记录实参、退出码、耗时，对应同名 .log 保留原始 stdout/stderr。CMake 不在当前 PATH，runner 仅在子进程 PATH 前置 VS2022 bundled CMake，不改系统/用户配置：

`D:/Develop/Program_IDE/VisualStudio/2022/Community/Common7/IDE/CommonExtensions/Microsoft/CMake/CMake/bin`

提取前先只增加不泄露正文的 trace 输出，再构建/运行旧实现。78 组旧入口特征包含 status/code/started、head/chunk/Send 计数、审计 note/bytes/http_status 和相对顺序，提取前后逐字相等。其规范串 SHA-256：`7868a563412ad08c88164b0303b669370102a44dcc760ea36c7f421426cecac4`；本地 equivalence.json 同时记录 normalizedImplementationEqual=true（只准入口名、必需环境参数、三个读取替换和注释变化）。哈希是变更比对，不是签名/真实性证明。

| 合成场景 | 精确观察 |
|---|---|
| 允许 | id → folder → clock → grants → audit:upstream_started → send → head → chunk → chunk → audit:ok；每种环境读取各一次；200/ok/started=true |
| 原跨块回显 | 输出 echo:[redacted]:end；响应头只含固定 Content-Type；审计统计原始 38 bytes，不反射上游 header/错误文本 |
| route/auth/body/model | 404/route_missing、401/placeholder_required、400/body_invalid、403/route_model；无 folder/clock/grants/Send |
| ID false/异常 | false=503/random_unavailable，零加载/审计/Send；异常仍在 try 外传播 |
| identity/binding 拒绝 | 已读 folder 一次，clock/grants 不执行；403/identity_denied 或 binding_denied |
| scope/resource 拒绝 | folder/clock 各一次、grants 不执行；403/placement_denied 或 resource_denied |
| grant 拒绝 | folder/clock/grants 各一次，无 Send，403/grant_denied；没有 grant 成功元数据 |
| 环境失败 | folder Result 错误 → 503/folder_unavailable；回调异常/空函数在原 try 内 → 500/internal_error，经 finish |
| start false | start 与 terminal 两次审计，503/audit_unavailable，不 Send |
| terminal false | 已 started 不覆盖既有结果；terminal 抛出继续原 catch/finish，必要时第三次审计；持续抛出仍可传播 |
| head/sinks | started 在 head sink 前；head/chunk false → 502/upstream_failed，throw → 500/internal_error；尾部 false → 502/client_closed |
| 截断/超限/无 head | 502/upstream_failed；失败不 flush pending，原始字节限额/尾部保留；正常 EOF 才发未决短尾 |
| 撤权读取窗口 | start callback 之后改内存 grant，本次仍按已读决定允许；下一请求重读后拒绝；不是线性撤权或原子快照 |
| Broker F1/F2 | 当前四项聚焦包含既有 Broker/Native/socket：F2 original 0=allow/sends=1，1=binding_model_denied/sends=0，2=binding_resource_invalid/sends=0；110 个 F2 契约场景通过。F1 流终态/脱敏既有回归保留，本批无更改 |

旧生产入口仍跑文件/回环 socket 合成集成；新增 MemoryProbe 的完整应用调用不依赖临时凭证文件。两入口等价比较使用相同业务数据，对比结果、原 body、URL/headers、输出/分块和审计元数据；不比较随机 request-ID 或真实时钟耗时，不宣称穷举所有环境/时序。

## 5. 实际命令与失败

下表为 runner 保存的实际实参（可用 node build/opt-03/run.cjs 加唯一日志名、可执行文件和同组参数重现）。先构建成功才运行测试二进制。

| 日志名 | 命令 | exit | 秒 |
|---|---|---:|---:|
| baseline-configure | cmake --preset vs2022-x64 | 0 | 0.538 |
| baseline-build | cmake --build --preset debug --target cred_configured_http_tests cred_configured_access_tests cred_http_access_policy_tests cred_broker_http_tests --parallel | 0 | 4.929 |
| baseline-tests | ctest --preset debug -V -R '^(cred_configured_http_tests\|cred_configured_access_tests\|cred_http_access_policy_tests\|cred_broker_http_tests)$' | 0 | 6.610 |
| baseline-registration | ctest --preset debug --show-only=json-v1 | 0 | 0.031 |
| final-configure | cmake --preset vs2022-x64 | 0 | 0.487 |
| final-build | cmake --build --preset debug --target cred_configured_http_tests cred_configured_access_tests cred_http_access_policy_tests cred_broker_http_tests CredLedger cred cred_ui_tests --parallel | 0 | 12.557 |
| final-focused | ctest --preset debug -V -R '^(cred_configured_http_tests\|cred_configured_access_tests\|cred_http_access_policy_tests\|cred_broker_http_tests\|native_application_boundaries\|native_application_boundary_tests)$' | 8 | 6.985 |
| corrected-boundaries | ctest --preset debug -V -R '^native_application_boundar(ies\|y_tests)$' | 0 | 1.307 |
| included-registration-boundaries | ctest --preset debug -V -R '^native_application_boundar(ies\|y_tests) ctest --preset debug -L ui-smoke --output-on-failure | 0 | 0.853 |

首次 final-focused 为 **4/6，通过四项产品行为；两项新增检查失败**，原因是本批检查器把 Wipe/WipeHeaders 析构名和 GrantStore 回调返回类型误判为平台调用。保留原 exit=8/log；限定一次源码定位/修正后，只跑受影响两项，2/2 通过（含 24 合成案例）。没有重跑四项产品测试或循环跑绿，也没有以这次专项替代历史正式验收。提交范围复核发现原 Foundation 目标/测试来自 scripts/build/cmake/CredFoundation.cmake，而初版窄清单只提取根 CMake；实际 CTest 注册并未丢失。为补足源码非删减规则，加入该被包含文件的清单/读取与删除反例；只运行两项受影响边界检查，exit=0（1.427s），最终 26 案例通过。没有重建或重跑产品/UI。最终 configured HTTP 1353 checks/0 failures；HTTP access policy 2211 checks/0 failures；B1、Broker/Native/socket 均通过。GUI 重链接后唯一一次 ui-smoke=1/1。

执行偏差：初次本地 build/opt-03 写入受沙箱 EPERM 阻止，后续经工具审核正常写入；apply_patch 创建新目录/写新文件被拒后改用已授权本仓写入。一次 PowerShell stdin 默认编码及 JS 模板反斜线处理导致新注释/尚未运行的检查器草稿损坏，已在构建/检查前修正为显式 UTF-8/raw 写入，未把损坏稿作为成功证据。只读导航曾用错若干推测文件名（Get-Content/rg 报不存在），随后由 rg --files 找实际路径，手册链接按真实文件核对。没有产品语义冲突或因此扩大任务。

未执行完整 Debug/Release、语言/DPI/尺寸矩阵或正式 acceptance -SkipLive：本批计划 §9/§10 与最新 AGENTS 明确聚焦策略，产品请求/共享 HTTP 风险已有对应专项。旧 OPT-02 正式 SkipLive 失败保持历史失败，不能被本批冒烟覆盖。

## 6. 仓库检查与保全结果

回执最终补记组 handoff-guide/structure/drift/preservation/diff 均 exit=0，耗时分别 0.107s / 0.185s / 0.108s / 1.514s / 0.052s；不涉及产品重跑。最终提交范围复核时 guide/structure/drift/preservation/diff 分别 exit=0（0.110s / 0.186s / 0.109s / 1.496s / 0.051s）；同组 prebackup 检查也保留在 commands.json。离线生成 exit=0（0.114s）后运行原全仓 structure，exit=0（0.191s，0 errors / 59 notes）；原结构反例 exit=0（0.780s）、guide --check exit=0（0.110s）、verify-repo-no-live-creds.ps1 exit=0（0.342s）、git diff --check exit=0（0.055s）。命令及原始输出保存在 guide-final、structure-final、structure-negatives、guide-drift、no-live-creds、diff-final 对应日志。

轻量检查命令：node scripts/dev/generate-guide.mjs；node scripts/checks/structure-check.mjs；node tests/integration/structure_checks_tests.mjs；node scripts/dev/generate-guide.mjs --check；powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/verify-repo-no-live-creds.ps1；git -c safe.directory=D:/Projects/cred-ledger diff --check。结构扫描范围、固定 root 预算和未知项规则未缩小。

保全首次脚本 exit=1（1.302s）：开工原字节保存范围是相关 src/tests/docs/scripts，本地审计却把未纳入该保存范围的 15 个既有 examples 文件误列新增；未发生实际新增或改写。保留 preservation-first-failed.json 与 preservation-final.log，限定一次修正：以未改变的开工 HEAD 逐文件比较原 examples（仅归一 CRLF），另存实际字节摘要；不把补存字节冒称开工已保存。修正后 node build/opt-03/preservation.cjs exit=0（1.580s）：2710 个保存基线无备份损坏，16 个对应文件在明确范围内改变，仅旧 core cpp 为有意移除，8 个本批新增，范围外零改写/未知新增；15 个示例与 HEAD 一致。OPT-02 原回执、经验库和所有 UI/资源/Native wrapper 原字节不变；root 仍 15。

实际注册 ctest --preset debug --show-only=json-v1 exit=0（0.032s）：开工 34 个测试全部保留，新增两个窄边界测试，当前 36 个；没有执行未受影响的全套。开工 v3 任务书（未提交输入）SHA-256：`85789121022006e3ec3bb1d4152a9435ebd07d5eba0f46426dc2533891d13acf`。任务书勾选后摘要自然改变，开工字节仍保存在基线。

## 7. 人工复核与开放边界

建议按[开发手册 §4](../manuals/CRED-DEV-MANUAL.md#4-模块职责与编辑入口)三张图 → `src/application/CredConfiguredHttpUseCase.h`（已删除） → `src/adapters/CredNativeRequest.cpp`（已删除） → `src/application/CredConfiguredHttpUseCase.cpp`（已删除）阶段 0–7 → `tests/integration/cred_configured_http_tests.cpp`（已删除） → `tests/integration/native_application_boundaries_tests.mjs`（已删除）审阅。旧 API 不向 application 反向 include，Native wrapper 原字节保留，构建来源仍是混合 cred_folder_core。

精确过渡例外：ScopedLogTimer 元数据/steady_clock 与 windows.h 仅 SecureZeroMemory；没有声称无副作用纯函数、跨平台或独立库。FolderLoad 仍是含秘密的宽对象，原秘密/请求头 RAII 不等于所有字符串副本均清零。检查器是窄词法/登记规则，未解析宏、别名或完整 C++ 调用/链接图；行为覆盖来自实际合成执行，不能由源码检查代替。

继续开放：OPT-02 R8.6 用户原始残影未复现、历史 abort/焦点、正式验收历史失败、真实桌面/多屏/live。并发跨文件一致性、线性撤权、可靠审计送达、持久 replay、OS 隔离、真实 provider/凭证/服务/task/ACL/helper/home，以及跨仓接收/部署均未验证。生产 wrapper 合成通过不代表这些边界已完成。未实施 OPT-03C、Broker/Node 统一、存储窄投影或运行管理重构；等待设计复核后另行设计后续。

## 8. 授权限定开发备份

已确认 origin 为 http://192.0.2.14:3000/player/cred-ledger.git，同名工作分支/upstream；暂存区开工为空。按本批任务 §9 的明确授权，审阅后只备份本批实现/测试/文档与任务书/必要索引，正常 commit/push，不 fetch/pull/force/merge/部署，不改变全局或本地 Git 配置。备份前 git ls-remote origin refs/heads/fix/round29-gateway-security-20261115 exit=0（1.698s），远端仍为开工 HEAD 271a769b8813187284943cf6a7c1355b163cb0e0。已审阅 scope.json 的 25 个明确路径（git 识别实现迁移为 rename 后 stat 显示 24 文件），使用 git add --pathspec-from-file=build/opt-03/backup-pathspec.nul --pathspec-file-nul（exit=0，0.126s），工程索引以 scoped blob/update-index --cacheinfo 仅暂存本批任务行（exit=0，0.032s）。未使用 add -A；暂存区与 scope 精确相等；cached --check（0.117s）、stat（0.033s）、完整 diff（0.035s）均 exit=0。经验库行原字节保留工作区，未纳入提交；OPT-02 历史回执、本机 .gitconfig 与 build 均排除。

实施提交 **b56dd5d6f3d2f765d72c7b8ebe97c45039de5ccf**，分支 **fix/round29-gateway-security-20261115**。命令级作者沿用 Codex (CredLedgerAI) <codex@localhost>；只通过本次进程环境向正常 hook 传入 safe.directory，未写全局或本地配置，未使用 --no-verify。实际结果：

| 日志 | 命令 | exit | 秒 |
|---|---|---:|---:|
| backup-commit | git -c safe.directory=D:/Projects/cred-ledger -c 'user.name=Codex (CredLedgerAI)' -c user.email=codex@localhost commit -m 'refactor: extract Native application use case and document architecture' | 0 | 0.707 |
| backup-push | git -c safe.directory=D:/Projects/cred-ledger push origin HEAD:refs/heads/fix/round29-gateway-security-20261115 | 0 | 1.199 |
| backup-remote | git -c safe.directory=D:/Projects/cred-ledger ls-remote origin refs/heads/fix/round29-gateway-security-20261115 | 0 | 0.681 |

远端 hash 与实施提交一致。此段回执、P4.4 清单和 STATUS 的最终补记另做限定文档提交，最终 hash 在会话摘要报告，避免回执自身引用循环；补记仅跑受影响轻量检查，不重复产品回归。没有 fetch/pull/merge、部署、provider、实际凭证/配置、服务/ACL/task/helper/home 变更。备份成功不代表正式全量/发布/live 验收。 | 0 | 1.427 |
| final-ui-smoke | ctest --preset debug -L ui-smoke --output-on-failure | 0 | 0.853 |

首次 final-focused 为 **4/6，通过四项产品行为；两项新增检查失败**，原因是本批检查器把 Wipe/WipeHeaders 析构名和 GrantStore 回调返回类型误判为平台调用。保留原 exit=8/log；限定一次源码定位/修正后，只跑受影响两项，2/2 通过（含 24 合成案例）。没有重跑四项产品测试或循环跑绿，也没有以这次专项替代历史正式验收。最终 configured HTTP 1353 checks/0 failures；HTTP access policy 2211 checks/0 failures；B1、Broker/Native/socket 均通过。GUI 重链接后唯一一次 ui-smoke=1/1。

执行偏差：初次本地 build/opt-03 写入受沙箱 EPERM 阻止，后续经工具审核正常写入；apply_patch 创建新目录/写新文件被拒后改用已授权本仓写入。一次 PowerShell stdin 默认编码及 JS 模板反斜线处理导致新注释/尚未运行的检查器草稿损坏，已在构建/检查前修正为显式 UTF-8/raw 写入，未把损坏稿作为成功证据。只读导航曾用错若干推测文件名（Get-Content/rg 报不存在），随后由 rg --files 找实际路径，手册链接按真实文件核对。没有产品语义冲突或因此扩大任务。

未执行完整 Debug/Release、语言/DPI/尺寸矩阵或正式 acceptance -SkipLive：本批计划 §9/§10 与最新 AGENTS 明确聚焦策略，产品请求/共享 HTTP 风险已有对应专项。旧 OPT-02 正式 SkipLive 失败保持历史失败，不能被本批冒烟覆盖。

## 6. 仓库检查与保全结果

离线生成 exit=0（0.114s）后运行原全仓 structure，exit=0（0.191s，0 errors / 59 notes）；原结构反例 exit=0（0.780s）、guide --check exit=0（0.110s）、verify-repo-no-live-creds.ps1 exit=0（0.342s）、git diff --check exit=0（0.055s）。命令及原始输出保存在 guide-final、structure-final、structure-negatives、guide-drift、no-live-creds、diff-final 对应日志。

轻量检查命令：node scripts/dev/generate-guide.mjs；node scripts/checks/structure-check.mjs；node tests/integration/structure_checks_tests.mjs；node scripts/dev/generate-guide.mjs --check；powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/verify-repo-no-live-creds.ps1；git -c safe.directory=D:/Projects/cred-ledger diff --check。结构扫描范围、固定 root 预算和未知项规则未缩小。

保全首次脚本 exit=1（1.302s）：开工原字节保存范围是相关 src/tests/docs/scripts，本地审计却把未纳入该保存范围的 15 个既有 examples 文件误列新增；未发生实际新增或改写。保留 preservation-first-failed.json/log，限定一次修正：以未改变的开工 HEAD 逐文件比较原 examples（仅归一 CRLF），另存实际字节摘要；不把补存字节冒称开工已保存。修正后 node build/opt-03/preservation.cjs exit=0（1.580s）：2710 个保存基线无备份损坏，16 个对应文件在明确范围内改变，仅旧 core cpp 为有意移除，8 个本批新增，范围外零改写/未知新增；15 个示例与 HEAD 一致。OPT-02 原回执、经验库和所有 UI/资源/Native wrapper 原字节不变；root 仍 15。

实际注册 ctest --preset debug --show-only=json-v1 exit=0（0.032s）：开工 34 个测试全部保留，新增两个窄边界测试，当前 36 个；没有执行未受影响的全套。开工 v3 任务书（未提交输入）SHA-256：`85789121022006e3ec3bb1d4152a9435ebd07d5eba0f46426dc2533891d13acf`。任务书勾选后摘要自然改变，开工字节仍保存在基线。

## 7. 人工复核与开放边界

建议按[开发手册 §4](../manuals/CRED-DEV-MANUAL.md#4-模块职责与编辑入口)三张图 → `src/application/CredConfiguredHttpUseCase.h`（已删除） → `src/adapters/CredNativeRequest.cpp`（已删除） → `src/application/CredConfiguredHttpUseCase.cpp`（已删除）阶段 0–7 → `tests/integration/cred_configured_http_tests.cpp`（已删除） → `tests/integration/native_application_boundaries_tests.mjs`（已删除）审阅。旧 API 不向 application 反向 include，Native wrapper 原字节保留，构建来源仍是混合 cred_folder_core。

精确过渡例外：ScopedLogTimer 元数据/steady_clock 与 windows.h 仅 SecureZeroMemory；没有声称无副作用纯函数、跨平台或独立库。FolderLoad 仍是含秘密的宽对象，原秘密/请求头 RAII 不等于所有字符串副本均清零。检查器是窄词法/登记规则，未解析宏、别名或完整 C++ 调用/链接图；行为覆盖来自实际合成执行，不能由源码检查代替。

继续开放：OPT-02 R8.6 用户原始残影未复现、历史 abort/焦点、正式验收历史失败、真实桌面/多屏/live。并发跨文件一致性、线性撤权、可靠审计送达、持久 replay、OS 隔离、真实 provider/凭证/服务/task/ACL/helper/home，以及跨仓接收/部署均未验证。生产 wrapper 合成通过不代表这些边界已完成。未实施 OPT-03C、Broker/Node 统一、存储窄投影或运行管理重构；等待设计复核后另行设计后续。

## 8. 授权限定开发备份

已确认 origin 为 http://192.0.2.14:3000/player/cred-ledger.git，同名工作分支/upstream；暂存区开工为空。按本批任务 §9 的明确授权，审阅后只备份本批实现/测试/文档与任务书/必要索引，正常 commit/push，不 fetch/pull/force/merge/部署，不改变全局或本地 Git 配置。备份前 git ls-remote origin refs/heads/fix/round29-gateway-security-20261115 exit=0（1.698s），远端仍为开工 HEAD 271a769b8813187284943cf6a7c1355b163cb0e0。实际提交/远端核对结果待执行后补记；备份状态与聚焦验收状态分别记录。
> OPT-04 删除批说明：文中标为“已删除”的源码路径是历史设计/实施事实；当前替代路径和删除影响见 [回执 §12](OPT-04-EXECUTION-RECEIPT.md#12-授权删除与单后端收缩)。
