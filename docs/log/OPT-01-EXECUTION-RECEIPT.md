# OPT-01 执行回执

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

> 2026-11-18（Asia/Shanghai） · O0–O4 · 当前总状态见 [STATUS](STATUS.md)，清单见[执行计划](../design/engineering/CRED-OPT-01-FOUNDATION-AND-CONSUMERS-PLAN.md)。本回执只记录本批，历史 PASS 不作当前结果。

## 1. 基线与保全

开工 HEAD 为 `4754176dbe442eff9c7bcaa097db87528e0a6cb5`，分支 `fix/round29-gateway-security-20261115`；开工时间 UTC 2026-11-18T11:39:47.540Z（上海 19:39:47）。B2/AIDM-S1 已在该基线，另有实际未提交结构计划／工程索引／STATUS／结构回执／离线页、OPT-01 设计和可选本机 .gitconfig。未 reset、clean、stash 或用 HEAD 覆盖旧输入。

`build/opt-01-work/baseline.json` 保存 466 个自有文件 SHA-256，original 保存原字节；status-before.txt、index-before.patch、两配置注册日志保存实际状态。原暂存区为空。根项 15（包括 .gitconfig），不读取该本机配置内容，未删除用户材料。原 CTest 注册两配置均 33 项。

范围审查见本地 scope-audit.json：UI/resources/host、Node/Broker、AIDM fixture 与生产器／校验器、前批回执及结构输入未改；原文件无丢失。Native socket 只作 6 处指定常量替换，逆替换后逐字节规范化比较相等；没有改变循环、等待、连接、Stop 或启动规则。Native config header 只有 include／默认端口替换。

## 2. 代码与旧入口证据

新增 core/CredConfiguredHttpPolicy.h/.cpp，仍编入 cred_folder_core，未新增目标／改名／移除 API。两份 SafeProxy 原函数正文逐字等价，抽出正文与旧函数一致。loader 与 execute_configured_http 在原位置调用 valid_configured_http_proxy，分别保留 http_proxy_required 与 policy_denied。builder 的 `!built.ok || !validator` 短路保持。指定 8 常量保留值、类型、单位及比较位置；Node 4010 的关联仅记录、不改实现。新窄规则无 adapter/UI/Windows include。

先只修改两个现有测试，在旧产品构建并实际运行，再提取重跑。old-characterization-build、old-characterization、old-configured-direct、old-broker-direct 均 exit=0；后续 focused-build、focused-tests 与两个 new direct 均 exit=0。两份 old/new direct 日志分别完全相同，configured_http 从原 735 增至本批 948 checks / 0 failures；Broker HTTP 原 F1/F2/B2 及新增 socket 用例全部通过。

| 特征 | 提取前后实际观察 |
|---|---|
| proxy 14 例／两入口 | 空、1/65535、前导零、`.-` host 仍允许；0/65536/6位端口、空 host/port、无冒号、scheme、多冒号、下划线、空白拒绝；配置 http_proxy_required，用例 403/policy_denied |
| 多错误优先 | route → placeholder → body → 既有身份／服务／builder → proxy，保持现有断言；保留 config 4010 优先于坏 proxy |
| 直接 body 262144 / 262145 B | 200/ok / 413/request_too_large（service cap 放宽但不改变产品） |
| socket body 262144 / 262145 B | 200/ok / 400/request_invalid；B+1 用 Content-Length 宣告即可在读取层拒绝 |
| socket 头分隔符偏移 16384 / 16385 B | 200/ok / 400/request_invalid；不是把全部 wire 头字节算成新的上限 |
| 端口／超时 | loader 0 拒绝 listen_invalid；直接 Start(0) 成功；4010 Start 拒绝 config_invalid；已有假传输验证 service 120 → Native 15/5 |

没有为了规则统一改怪 host 兼容语法、端口 0 差异、Native/Node/Broker 错误、授权或审计。没有加入缓存、锁、异步、重试、额外配置或端点。

## 3. 文档与覆盖分类

[模块责任](../manuals/CRED-DEV-MANUAL.md#4-模块职责与编辑入口)作为唯一正文，源码地图链接它，现状与目标分开；[配置来源表](../design/engineering/CRED-CONFIGURATION-OWNERSHIP.md)覆盖路径、身份、route、placeholder、proxy、模型、caps、timeout、环境变量、投影 source/time/size。新增[AI 接入](../manuals/CRED-AI-INTEGRATION.md)，人类手册按任务提供前提／操作／预期／失败／边界。未设计或修改 UI。

| 任务／契约 | 本批实际证据分类 | 未验证边界 |
|---|---|---|
| 打开／切换／关闭、搜索、详情、增改删／恢复 | 手册现有步骤保留，UI 标签／调用源码静态核对；两配置 UI 自动回归另列 | 未在真实桌面点击，无新截图／像素验收 |
| 显示／复制秘密 | 静态核对 Show 无确认／不自动隐藏，Copy 确认／30 s 序列号清理；GUI audit best effort | 第三方剪贴板、真实秘密／同用户隔离未验 |
| 服务／设备／placement、AI 授予／续期／撤销／route 预检 | 当前手册步骤＋B1/B2/F2、grant、UI 合成回归 | 元数据预检不是运行 allow；真实授权、ACL 和跨文件原子性未验 |
| Node／Native 客户端 | HTTP 输入／输出／失败／流式由现有合成测试覆盖；Native B/B+1 实跑；启动命令与 UI 标签静态核对 | 未启动现有真实网关、改 client home 或发 provider 请求 |
| Broker／认证／流 | 现有 Broker fake transport、fake Git、HMAC/replay、F1/F2 回归；手册 pipe/sign 命令静态核对 | 本批未以教程命令启动独立业务 broker；无跨进程／重启持久 replay 或远端送达证明 |
| list / folder-check / grant-check | CLI 示例实际运行；folder-check errors=0/warnings=0；grant CLI 合成四例实际运行，成功0、模型拒绝13、空grant11、usage2 | 不是运行入口认证，不作真实数据诊断 |
| fleet-public 文件 | 正式 PS 生成＋artifact 验证成功0；错误摘要1/integrity_mismatch；全套 Node/PS 正反例列在全量结果 | 未改候选包，签名／信任根／消费接受／部署仍开放 |
| 状态／审计／备份恢复／托盘 | 源码／手册核对；修正过强审计、撤权和当前安装表述 | 未修改任务／服务或实际备份恢复，托盘／桌面人工未验 |

合成生成的 fleet.json SHA-256 为 `7dc6c7c370f60b5dcfd0ff95a5de3e824f869e38f8cf9f01016d99defd29e9fa`，候选版本 `credledger-aidm-s1-candidate/v1`、wire schema `credledger/fleet-public/v0` 均保持。摘要／字段 allowlist 不作来源认证。人类／AI 路线分开；管理员命令不是 AI 默认权限。

当前页的旧 23/23、已推送、当前 provider 健康和“撤销立即生效”已改为状态板／实际读取边界；原始日期记录和 docs/log/history 不批量改写。HTTP 文档 explicit 空资源与 F2 模型证据、wire gate，F1 chunk／EOF／abort／sink／truncation 均对齐现有实现。Native 无 keep-alive，未宣称完整替代 Node。

## 4. 实际命令与退出码

每条命令、开始后的耗时、退出码与 stdout/stderr 保存于 build/opt-01-work/commands.json 和同名日志。CMake 不在默认 PATH 时只给本次进程加入 VS bundled CMake，未改用户／系统环境。原版 acceptance 保持显式 -SkipLive。

本批 configure、Debug／Release build 均 exit=0；Debug 最终 33/33（38.43 s），Release 33/33（36.22 s）。首次 Debug 32/33、exit=8，唯一失败为新配置来源文档缺少规定版号／状态／来源，补齐后通过，没有降低检查范围。正式 SkipLive exit=0、14 PASS／2 live SKIP（live placement／SSH），包含合成 broker 实际 pipe 成功／拒绝／撤销和 GUI 启动烟测，不是桌面操作验收。无真实凭证检查 exit=0。两配置都保留 audit symlink 子用例因 Windows 权限不足 SKIP；未改权限去消除跳过。全量包含本批实际运行的 fleet Node 310 checks／212 次负例 CLI、正式 PS 投影正反例，以及 F1/F2／Node/Broker 回归。

| 实际命令（仓根执行） | exit／证据 |
|---|---|
| `cmake --preset vs2022-x64` | 0；configure.log |
| `cmake --build --preset debug --parallel` | 0；debug-build.log |
| `ctest --preset debug --output-on-failure` | 首次8；修正后0、33/33；debug-ctest.log / debug-ctest-final.log |
| `cmake --build --preset release --parallel` | 0；release-build.log |
| `ctest --preset release --output-on-failure` | 0、33/33；release-ctest.log |
| `powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/acceptance.ps1 -BuildDir build/vs -SkipLive` | 0、14 PASS / 2 live SKIP；official-skip-live.log |
| `powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/verify-repo-no-live-creds.ps1` | 0；no-live-credentials.log |
| `cmake --build --preset debug --parallel --target cred_configured_http_tests cred_broker_http_tests` | 提取前后0；old-characterization-build / focused-build |
| `ctest --preset debug -R "cred_(configured_http\|broker_http)_tests" --output-on-failure` | 提取前后0、2/2；old-characterization / focused-tests |
| 两个测试 EXE 直接执行 | 提取前后均0，stdout完全相等；old/new-configured/broker-direct.log |
| AI 接入 §4 的 list／folder-check／grant CLI 脚本 | 0；cli-list / cli-folder-check / cli-contract |
| AI 接入 §5 的正式 PS 生成／artifact 校验 | 0；projection-generate / projection-allow；错误摘要预期1，projection-deny |
| `node scripts/dev/generate-guide.mjs` | 0；guide-final.log，先生成再运行最终仓库检查 |
| `node scripts/checks/structure-check.mjs` | 0；structure-final.log，根15，无缩小扫描／预算／未知项检查 |
| `node tests/integration/structure_checks_tests.mjs` | 0；negative-final.log，含未知根项／目录、预算、链接与生成器反例 |
| `ctest --preset debug -R repository_structure --output-on-failure` 与 release 同命令 | 均0、2/2；最终仅文档修改，补跑受影响检查 |
| `node scripts/dev/generate-guide.mjs --check` | 0；guide-check-final.log，只检查漂移 |
| `git -c safe.directory=D:/Projects/cred-ledger diff --check` | 0；diff-final.log（换行提示不是错误） |
| `node build/opt-01-work/audit.cjs` | 0；scope-final.log / scope-audit.json，原466份保全与允许变化逐项审查，新文件另列摘要 |

逐条原始参数和退出码见本地 commands.json；这些 build 证据是本机生成物，不混入生产源或候选包。只读定位时出现的不存在路径／错误 JSON 载入探查已用真实路径／JSON.parse 修正，未作为验证 PASS；没有运行替代验收脚本。

## 5. 偏差与剩余

本批无产品语义变更或新增安全例外。额外纠正开发手册内部“普通写入无锁”与现有 FolderWriteSession／rev 校验的自相矛盾；未更改实际写入机制。旧供应商教程保留为有日期的历史示例，当前复现全部使用 synthetic fixture。

审计 symlink 子用例因 Windows 权限不足跳过。UI/托盘设计、完整 ARCH-D1-B／D2/D3、跨文件一致性、持久防重放、完整 OS 隔离、签名／信任根、消费者接收、真实桌面／SDK／provider 均未因 OPT-01 完成。未 commit/push/deploy、读取真实配置／凭证／审计体、改变服务／ACL／任务／helper／真实 client home。

## 6. 独立复核补录（2026-11-18）

本次复核直接运行现有 Debug 测试产物：`build/vs/bin/Debug/cred_configured_http_tests.exe` 为 948 checks、0 failures；`build/vs/bin/Debug/cred_broker_http_tests.exe` 为 all passed。两项 exit=0，包含本批代理规则与 socket 边界。未重新构建或重跑全量 CTest／正式验收；Debug/Release 各 33/33 和 SkipLive 结果为核对本批原始日志所得。

对照 `verifyBytes`／`verifyFile` 修正 AI 接入手册 §5：默认 structure 模式仅检查结构和本地源秘密扫描，不验证投影与源数据相等；artifact 追加摘要／策略校验，两者均不证明来源真实性。只改文档，未扩展校验器能力。UI 实现和实机/live 仍未开始。
