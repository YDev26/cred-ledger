# OPT-02 执行回执

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

> 2026-11-18 · 实施会话 · 执行范围：[U0–U5 的 24 项](../design/engineering/CRED-OPT-02-WORKSPACE-AND-TRAYS-PLAN.md)。当前结论见 [STATUS](STATUS.md)，真实桌面/Explorer/live 另验。

## 1. 基线与保全

HEAD `4754176dbe442eff9c7bcaa097db87528e0a6cb5`，分支 `fix/round29-gateway-security-20261115`，开工索引无 staged 项。HEAD 不代表未提交内容。开工 467 个自有文件的 SHA-256、原字节和 dirty 状态分别保存于本机 `build/opt-02-work/baseline.json`、`original/`、`status-before.txt`。最终对比开工 467 个文件无缺失、原字节备份全部匹配；45 个旧文件在本批授权范围内改变，新增 9 个交付文件，另有离线页生成物。core/adapters/host/legacy、setup 脚本、examples 与 core/integration tests 的开工摘要未变。`preservation-delivery.json` 分别保存本批当前文件摘要，不能用 HEAD 代替 dirty 输入快照。基线 manifest SHA-256 为 `b6cd3561dbf21e1660a82f938fc5e0ea32ee037661771b551b31803310608fe9`。根目录 15 项，含点项/build，小于 16；可选本机 .gitconfig 未读内容。未 reset/clean/stash、提交、推送或部署。

旧 UI 两项注册测试本批实际运行 2/2 PASS，exit=0、17.417s；开工 Debug 注册 33 项。原日志为 `old-ui.log`、`baseline-registration.log`。之前 OPT-01 和设计会话输入保留，不用 HEAD 覆盖它们。

## 2. 调用链与层级迁移表

| 入口与调用链 | 本批结果 |
|---|---|
| AppWindow → WelcomeUi / CredFolderUi | 首页/凭证页缓存，菜单回到原页，保留筛选/选择/滚动；打开新对象沿用 picker |
| AppWindow / 首页 / folder AppActions → GitHelperUi | Git 主任务成为一级页，原 BuildGitHelperPlan / ApplyGitHelper / RemoveGitHelper 保留；保存会话选项不安装 helper |
| AppWindow / 首页 / folder / 钥匙 → CredGatewayDialog | 凭证代理一级页，明确 Native/Managed Node、配置、路由/授权摘要、实例状态；旧 ShowGatewayDialog/ShowAiAccessDialog API 保留 |
| folder → CredRecordDialog / CredServiceApiDialog | 二级表单；兼容原返回 API，新保存回调承接原 append/Edit/UpsertService，失败保留原表单及输入 |
| proxy → CredGatewayEditor | 二级配置编辑；保存/放弃/取消；原 validate/save/backup/CAS；保存不重启，标记待手动重启 |
| folder/proxy → CredPermissionDialog | 二级权限任务；原签发、续期、撤销、模型收窄、确认重验与 writer |
| permissions → CredIssuanceNavigation / CredPermissionForms（Human、Models） | 同一二级工具内步骤；Human 提交回调保留原确认→重验→重复检查→writer 次序，CAS 失败留在步骤 |
| permissions → CredAiHttpDialog / CredGrantScopeDialog / CredRouteRequirementDialog | 工具内部编辑；HTTP binding 保存失败保留选择；范围/route 更新原草稿，无新增 schema |
| scope → route、forms → PermissionHelp | 工具内部步骤/只读说明，不增加顶层编辑窗口 |
| folder → CredHistoryDialog / CredNetworkDialog / CredRawDialog | 二级只读，历史恢复仍由原入口执行；Raw JSONL 原本只读，本批未杜撰高级写入功能 |
| permissions/proxy → CredAuditDialog / grant audit / Health | 二级或内部只读，原固定投影/分页/导出/源文件保护保持 |
| PickCredentialFolder / PickFolder / PickDataFile / IFileOpenDialog | Windows 系统选择器例外，保留原实现 |
| secret paste / permanent / save / grant / Git 确认 | 保留既有确认；字段错误就地反馈；必要只读/确认最多三级 |

层级用实际 GA_ROOT/parent 验证，不用逻辑栈深冒充顶层数。旧业务断言保留；UiTestFind 仅找本测试线程的顶层/内部步骤。共享 WorkspaceField 已由 Git 页和 GatewayEditor 使用。

## 3. 状态、关闭与兼容矩阵

| 情况 | 当前行为 |
|---|---|
| 普通冷启动 | 不探测默认真实配置，OFF、无钥匙；首次 ON 引导显式选择 |
| 显式 --native-config | 原参数保留，转入同一 ProxyRuntime 异步启动和汇总 |
| 选择已运行受管 Node | 原 GatewayController 先核实，接管但不停止或额外启动 |
| 多 Native/Node | backend+规范路径去重，切配置不丢旧运行；首页 OFF/钥匙 Stop 停 owned 集合；页内 Stop 停 selected |
| 启停/重复点击 | 后台邮箱/原 Node 检查进程，忙时去重；工作槽不足显式 worker_busy，保留最后运行状态，用户可重试；不提前报 ON/OFF |
| 未知/部分停止失败 | 保留最后确认状态、距确认时间和错误，继续 Status；失败停止不自动反复 Stop，不杀外部进程 |
| 管理关闭/返回 | 草稿和剪贴板处理后隐藏管理，移除盾牌，服务/钥匙保留 |
| 管理显式驻留 | 会话盾牌，独立 ID/callback/menu，可与钥匙并存，不写安装/偏好 |
| 停止并退出代理 | 集合确认停止才移钥匙；打开的管理仍在；无管理/驻留/运行或待确认/待完成操作才释放宿主 |
| 意外停止 | 状态同步、移除钥匙并显示管理/代理提示；隐藏或模态禁用仍轮询；模态内保留当前页和通知，恢复可交互后再导航 |
| Shell Add 失败 | 显示错误窗口，尝试停止本次新启动；旧实例/回滚失败不伪报 OFF；Explorer 按当前状态重建 |
| 业务兼容 | 本批未改 core、Native/Broker/Node 网络实现或 installed task；授权/HTTP/audit/revision/CAS/CLI 不变 |

钥匙为纯 Node 超采样代码来源，透明背景/白主体/绿轮廓，含 16/20/24/32/48 像素；原盾牌字节保留。配置保存后运行实例标记“待手动重启”，接管 Node 不宣称核实其内存配置。外部文件变动不自动推断生效，需显式刷新/停止重启。ON 仅表示本地状态。

## 4. 本批验证

本批最终产品代码验证已完成，原注册保持 33 项；新增 OPT-02 合成断言 91 条。最后 focused UI 为 2/2 PASS；新增覆盖 async 闸门、去重、接管、多实例、未知重查、部分失败、Shell/Explorer 模拟、关闭/重新打开、晚到回调、草稿三选择、就地保存失败、实际 Human CAS 冲突及内部步骤焦点。原 F1/F2/B2/AIDM/Git 注册不删减。

| 最终产品验证 | exit | 结果 / 用时 |
|---|---|---|
| cmake --preset vs2022-x64 | 0 | 本批 configure，0.5s 生成阶段 |
| cmake --build --preset debug --parallel | 0 | build-debug-delivery，2.473s |
| ctest --preset debug --output-on-failure | 0 | 33/33，48.882s |
| cmake --build --preset release --parallel | 0 | build-release-delivery，2.773s |
| ctest --preset release --output-on-failure | 0 | 33/33，44.193s |
| powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/acceptance.ps1 -BuildDir build/vs -SkipLive | 0 | 原版 14 PASS / 2 live SKIP，52.489s；包含第三次 Debug 33/33 |
| powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/verify-repo-no-live-creds.ps1 | 0 | 无真实凭证目录，0.255s |

完整 CTest 保留 F1/F2、B2、AIDM、Git 与结构检查，不用本批 UI 数量替代全项目注册数。UI 内原 audit symlink 子用例因 Windows 权限 SKIP；不能把 33/33 解释为该子场景通过。最终文档检查见 §7。

真实 Native 合成证据：随机 loopback 端口启动后，关闭管理仍接受本机连接；不支持的 GET 实际收到本地 HTTP 400，未到 provider。异步 Stop 后验证最后宿主释放。不能据此声称真实客户端/授权/provider 通过。

钥匙 ICO SHA-256：`b92ee12407d3b97d4df86e46011d5d17a76192312c5f6fb0065cbb98a05f16e0`；生成源为 `scripts/dev/generate-proxy-icon.cjs`，原盾牌摘要不变。

可复现预览：`build/opt-02-work/workspace-home.bmp` 来自 UI 测试的 WM_PRINT 离屏绘制，不是实机桌面截图。中英文、96–240 DPI、焦点和滚动的合成检查与真人验收分列。

## 5. 失败、修正与偏差

- 初编译因不同类型 auto 合并声明、重复字段名和 CRLF 替换未命中失败；按编译输出修复，未恢复 HEAD。
- 旧断言的“销毁 folder/三个首页按钮/混合托盘菜单和复选框”属于有意 UI 变化，改断言而保留业务验证。
- child panel 不触发顶层 CBT 激活，测试改为本线程查找和显示后的定时驱动；一次 WH_CALLWNDPROC 试验导致 F1 失败，撤回该驱动方式，F1 回归保留。
- 新测试发现内部步骤隐藏前未保存焦点、高 DPI 固定按钮超界，修复捕获时机和按钮宽度。
- Shell 失败测试原先注入太迟，改在启动前注入；测试辅助宿主遗留 WM_QUIT，清理该辅助宿主自己的 quit 后继续回归。
- Human CAS 原先在表单关闭后报告，本批把原提交链放回表单，失败保留输入。旧“取消最终确认”测试需再显式取消该步骤。过程中一次 UI timeout，随后构建遇到测试 EXE 占用；等 timeout 自行结束后重建，未终止用户进程。
- build-debug-15 失败后有一条 focused 命令继续运行旧二进制，只作诊断，不计交付 PASS。最终以完整构建后的全量命令为准。
- 回执脚本曾因 Markdown 反引号生成失败，导致结构检查报 6 条缺回执链接；补齐回执和生成页后重查，不缩小扫描。

- 最后复核新增五实例／四工作槽饱和用例，首次 focused-review exit=8 暴露已停止 owned 实例的重复 Status 抢占恢复查询。改为只轮询运行／未知 owned 或当前 selected，槽满明确 worker_busy，失败 Stop 不自动重试；恢复 Status 后由用户重试。focused-review2 两项通过，再跑两配置和正式验收。
- 模态禁用时意外停止通知及钥匙双击原会触发页面切换；统一 Navigate 门禁，状态同步继续，通知延后至可交互。Shell Add 失败立即显示错误并回滚，但模态内不导航。新增回归后全量验证通过。
- 未改变已确认用户行为或底层业务协议；路径去重采用 weakly_canonical 与逐字符小写，不宣称覆盖所有 Windows 非 ASCII 大小写／重解析点别名。

## 6. 未验收边界

真实桌面鼠标/屏幕阅读器、明暗任务栏/折叠区辨识、实际 Explorer 重启、真实多屏及非客户区 DPI、已安装 Node 任务/ACL/权限、真实客户 home、第三方剪贴板、provider、在途长请求停止耗时仍需人工验收。Shell/Node 注入不验证安装任务，本批没有部署或改实际凭证/配置。停止不等于撤销上游请求；轮询不是健康保证，没有原子快照、线性撤权或可靠远端送达承诺。

## 7. 命令流水

本机 `build/opt-02-work/commands.json` 保存实际 exe/args/exit/seconds，各 name 有同名原日志。CMake 不在初始 PATH，运行器仅为子进程添加 VS bundled CMake 路径，不改系统 PATH/安装配置。

本表保留最终通过前的所有失败／诊断命令；focused-ui-12 是旧二进制诊断，不计交付通过。最终产品结果以 delivery 命令为准。结构正例、负例、guide --check、文件保全和 diff --check 均 exit=0；负例按预期拒绝未知根项、16 项预算、未登记目录、坏链接、错误深度、陈旧生成页与缺 metadata，未缩小扫描。

| 日志 name | 实际命令（English） | exit | 秒 |
|---|---|---|---|
| baseline-registration | `ctest --preset debug --show-only=json-v1` | 0 | 0.031 |
| old-ui | `ctest --preset debug -R 'cred_ui(_locale)?_tests' --output-on-failure` | 0 | 17.417 |
| configure | `cmake --preset vs2022-x64` | 0 | 0.531 |
| build-debug-1 | `cmake --build --preset debug --parallel` | 1 | 2.218 |
| build-debug-2 | `cmake --build --preset debug --parallel` | 0 | 3.577 |
| build-debug-3 | `cmake --build --preset debug --parallel` | 0 | 5.724 |
| build-debug-4 | `cmake --build --preset debug --parallel` | 0 | 2.176 |
| focused-ui-1 | `ctest --preset debug -R cred_ui --output-on-failure --timeout 60` | 8 | 1.104 |
| build-debug-5 | `cmake --build --preset debug --parallel` | 0 | 2.49 |
| focused-ui-2 | `ctest --preset debug -R cred_ui --output-on-failure --timeout 60` | 8 | 4.223 |
| build-debug-6 | `cmake --build --preset debug --parallel` | 0 | 2.552 |
| focused-ui-3 | `ctest --preset debug -R cred_ui_tests --output-on-failure --timeout 60` | 8 | 3.545 |
| build-debug-7 | `cmake --build --preset debug --parallel` | 0 | 2.255 |
| focused-ui-4 | `ctest --preset debug -R cred_ui_tests --output-on-failure --timeout 60` | 8 | 3.7 |
| build-debug-8 | `cmake --build --preset debug --parallel` | 0 | 1.66 |
| focused-ui-5 | `ctest --preset debug -R cred_ui_tests --output-on-failure --timeout 60` | 8 | 3.647 |
| build-debug-9 | `cmake --build --preset debug --parallel` | 0 | 2.851 |
| focused-ui-6 | `ctest --preset debug -R cred_ui_tests --output-on-failure --timeout 60` | 8 | 3.581 |
| build-debug-10 | `cmake --build --preset debug --parallel` | 0 | 1.1 |
| focused-ui-7 | `ctest --preset debug -R cred_ui_tests --output-on-failure --timeout 60` | 8 | 3.563 |
| build-debug-11 | `cmake --build --preset debug --parallel` | 0 | 3.42 |
| focused-ui-8 | `ctest --preset debug -R cred_ui_tests --output-on-failure --timeout 60` | 0 | 20.577 |
| build-debug-12 | `cmake --build --preset debug --parallel` | 0 | 3.785 |
| focused-ui-9 | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 8 | 6.131 |
| build-debug-13 | `cmake --build --preset debug --parallel` | 0 | 2.077 |
| focused-ui-10 | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 8 | 8.267 |
| build-debug-14 | `cmake --build --preset debug --parallel` | 0 | 3.394 |
| focused-ui-11 | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 0 | 26.781 |
| build-debug-15 | `cmake --build --preset debug --parallel` | 1 | 1.121 |
| focused-ui-12 | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 0 | 26.551 |
| build-debug-16 | `cmake --build --preset debug --parallel` | 0 | 2.001 |
| focused-ui-13 | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 8 | 4.751 |
| build-debug-17 | `cmake --build --preset debug --parallel` | 0 | 1.17 |
| focused-ui-14 | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 0 | 27.07 |
| build-debug-18 | `cmake --build --preset debug --parallel` | 0 | 2.472 |
| focused-ui-15 | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 8 | 5.377 |
| build-debug-19 | `cmake --build --preset debug --parallel` | 0 | 2.221 |
| focused-ui-16 | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 8 | 5.379 |
| build-debug-20 | `cmake --build --preset debug --parallel` | 0 | 1.493 |
| focused-ui-17 | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 0 | 27.075 |
| build-debug-21 | `cmake --build --preset debug --parallel` | 0 | 2.721 |
| focused-ui-18 | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 0 | 26.946 |
| build-debug-22 | `cmake --build --preset debug --parallel` | 0 | 3.362 |
| build-debug-23 | `cmake --build --preset debug --parallel` | 1 | 3.352 |
| focused-ui-19 | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 8 | 90.699 |
| build-debug-24 | `cmake --build --preset debug --parallel` | 0 | 2.693 |
| focused-ui-21 | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 0 | 26.916 |
| guide-before-final | `node scripts/dev/generate-guide.mjs` | 0 | 0.072 |
| structure-first | `node scripts/checks/structure-check.mjs` | 1 | 0.178 |
| guide-before-final-2 | `node scripts/dev/generate-guide.mjs` | 0 | 0.071 |
| structure-second | `node scripts/checks/structure-check.mjs` | 0 | 0.18 |
| build-debug-final | `cmake --build --preset debug --parallel` | 0 | 2.714 |
| ctest-debug-final | `ctest --preset debug --output-on-failure` | 0 | 48.116 |
| build-release-final | `cmake --build --preset release --parallel` | 0 | 5.841 |
| ctest-release-final | `ctest --preset release --output-on-failure` | 0 | 43.89 |
| acceptance-final | `powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/acceptance.ps1 -BuildDir build/vs -SkipLive` | 0 | 51.57 |
| no-live-final | `powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/verify-repo-no-live-creds.ps1` | 0 | 0.267 |
| structure-negative-final | `node tests/integration/structure_checks_tests.mjs` | 0 | 0.763 |
| guide-check-final | `node scripts/dev/generate-guide.mjs --check` | 0 | 0.074 |
| build-debug-review | `cmake --build --preset debug --parallel` | 0 | 2.497 |
| focused-review | `ctest --preset debug -R ui --output-on-failure` | 8 | 6.315 |
| build-debug-review2 | `cmake --build --preset debug --parallel` | 0 | 2.512 |
| focused-review2 | `ctest --preset debug -R ui --output-on-failure` | 0 | 26.606 |
| guide-before-review-final | `node scripts/dev/generate-guide.mjs` | 0 | 0.069 |
| build-debug-delivery | `cmake --build --preset debug --parallel` | 0 | 2.473 |
| ctest-debug-delivery | `ctest --preset debug --output-on-failure` | 0 | 48.882 |
| build-release-delivery | `cmake --build --preset release --parallel` | 0 | 2.773 |
| ctest-release-delivery | `ctest --preset release --output-on-failure` | 0 | 44.193 |
| preservation-delivery | `node build/opt-02-work/audit.cjs` | 0 | 0.252 |
| acceptance-delivery | `powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/acceptance.ps1 -BuildDir build/vs -SkipLive` | 0 | 52.489 |
| no-live-delivery | `powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/verify-repo-no-live-creds.ps1` | 0 | 0.255 |
| icon-reproduce | `node scripts/dev/generate-proxy-icon.cjs` | 0 | 0.041 |
| guide-delivery | `node scripts/dev/generate-guide.mjs` | 0 | 0.068 |
| structure-delivery | `node scripts/checks/structure-check.mjs` | 0 | 0.173 |
| structure-negative-delivery | `node tests/integration/structure_checks_tests.mjs` | 0 | 0.77 |
| guide-check-delivery | `node scripts/dev/generate-guide.mjs --check` | 0 | 0.07 |
| preservation-docs | `node build/opt-02-work/audit.cjs` | 0 | 0.223 |
| diff-check-delivery | `git -c safe.directory=D:/Projects/cred-ledger diff --check` | 0 | 0.074 |

填入命令流水后仅文档发生变化；再次生成离线页，并复跑结构正例／反例、漂移、no-live 与 diff 检查，实际追加结果：guide-closeout、structure-closeout、negative-closeout、guide-check-closeout、no-live-closeout、diff-check-closeout、preservation-closeout 全部 exit=0（依次 0.070 / 0.174 / 0.765 / 0.070 / 0.248 / 0.060 / 0.230s）。产品代码未变，不重复耗时产品回归。

## 8. 24 项证据映射

| 项目 | 实际证据 |
|---|---|
| U0.1 | §1；baseline.json / git-baseline.json / preservation-delivery.json |
| U0.2 | §2 完整窗口／调用者／目标层级表，系统选择器例外 |
| U0.3 | §3 状态与关闭矩阵、显式 Native／受管 Node 兼容 |
| U0.4 | old-ui.log 原入口两项实际 PASS，§5 有意变更及保留业务回归 |
| U1.1 | ProxyRuntime、AppWindow；隐藏／模态持续轮询与独立后端所有权 |
| U1.2 | TestState / TestWorkerLimit：去重、多实例、未知、部分失败、晚到和饱和 |
| U1.3 | AiAccessTray / TestTray；独立 ID／callback／menu，新增可复现 ICO |
| U1.4 | TestHost：关闭继续真实本地服务、最后宿主释放；Shell／Explorer 模拟 |
| U2.1 | WelcomeUi；TestHost 独立标题／开关焦点，中英文首页回归 |
| U2.2 | AppWindow 四页缓存／PageLayer；原 folder 上下文及失败候选保留 |
| U2.3 | Git 一级页／会话草稿三选；原临时仓库、隔离配置回归保留 |
| U2.4 | 代理一级页，控制对象、路由／授权摘要与状态；原高级接口保留 |
| U3.1 | RunModal 内部步骤；GA_ROOT、焦点／取消、实际 Human CAS 回归 |
| U3.2 | WorkspaceField 被 Git 和 GatewayEditor 实际使用，反馈与草稿交互共享 |
| U3.3 | TestHost Git 草稿三选／恢复，Record CAS 与 Human CAS 保留输入；配置保存不重启 |
| U3.4 | §2 入口清点；记录／服务／HTTP／Human 保存失败就地反馈，未隐藏入口 |
| U4.1 | 91 条 OPT-02 合成断言；状态、所有权、菜单、重复关闭和晚到回调 |
| U4.2 | 原 F1/F2/B2/AIDM/Git/UI 全量回归；草稿／敏感字段／CAS |
| U4.3 | 中英文 UI、TestWindowDpi 96–240 DPI、焦点／小屏滚动、WM_PRINT 预览；真人另验 |
| U4.4 | §4 最终 Debug/Release 33/33、原版 SkipLive；§7 仓库／反例检查 |
| U5.1 | 用户手册／英文 quickstart；AI 文档仅 GUI 定位；关闭／托盘／失败恢复 |
| U5.2 | 开发职责、src/ui/resources/tests/scripts 实际深度索引；新增根项 0 |
| U5.3 | 本计划 24 项复选框、唯一 STATUS、本单独回执 |
| U5.4 | 离线生成／漂移、保全审计及最后仓库检查；无提交／推送／部署 |

## 9. 独立设计复核（2026-11-18）

结论：主要交付存在，需完成计划 §10 的 R1–R3 后再收尾，不能以全量绿色代替未覆盖行为。原实施会话结果保留；本次没有修改产品代码或测试目标。

| 问题 | 证据与影响 |
|---|---|
| R1 / P2：相对 Native 配置路径回归 | `ProxyRuntime.cpp` Select 拒绝非绝对路径；host 原样传递参数，WM_APP+92 忽略选择返回值。独立探针对同一个合成文件输出 `existing_loader=1 code=configured new_runtime_select=0 code=config_required`；原 loader 可加载，新路径被拒绝，正常冷启动不再启动且没有原来的错误对话框。配置内 folder/cred/grants/audit 仍为绝对路径。 |
| R2 / P2：配置失效后页面停止无效 | `CredGatewayDialog.cpp` 对 owned/running 实例启用 Stop，Control 却被 state.valid 拦住。独立探针以假 Native 运行状态和缺失合成配置创建真实代理页，自动确认停止，输出 `invalid_config_stop_button_enabled=1 stop_calls=0 still_running=1`。托盘/首页 StopAll 是临时绕行，不能代替修复页面动作。 |
| R3 / P3：首页用途说明偏差 | WelcomeUi 的 7003 标签为“本地代理 · 配置与运行状态”，未保留已确认的权限范围/不提供真实密钥说明；源码静态核对，非视觉实机结论。 |

本次实际复跑 `ctest --preset debug -R 'cred_ui(_locale)?_tests' --output-on-failure --timeout 90`：沙箱首次 exit=1（无法写 LastTest 日志），工具批准后相同命令 exit=0，两项 2/2 PASS，27.91s。仅核对原 delivery 日志的 Debug/Release 33/33、SkipLive 14 PASS/2 SKIP，没有重新构建全项目或运行全量验收。

独立探针源及编译命令保存于本机 `build/opt-02-review/relative-config.cpp` 与 `compile.cmd`，链接现有 Debug 库；使用虚构配置与注入的假后端，不启动监听器、不发 provider 请求。命令 `cmd /c build\opt-02-review\compile.cmd` 最终 exit=0，含义是两个缺陷均复现，不能记为产品 PASS。首次编译遗漏 /utf-8 导致解析失败，修正后编译产物写入受沙箱限制；批准后完成，未改产品源以使探针通过。

复核前结构检查及 guide --check 均 exit=0。补修计划/状态同步后，`node scripts/dev/generate-guide.mjs` 沙箱 exit=1（EPERM），工具批准重试 exit=0；`node scripts/checks/structure-check.mjs` exit=0（0 errors、59 historical/external notes），`node scripts/dev/generate-guide.mjs --check` exit=0。产品修复与桌面/live 仍未完成。

## 10. R1–R3 返工结果

| 修复 | 实现与证据 |
|---|---|
| R1 | `ProxyRuntime::Select` 解析相对路径为稳定绝对身份；WM_APP+92 检查选择失败，不再启动旧 selected；相对/绝对去重和工作目录变化合成通过。 |
| R2 | `Control` 仅对 Start 要求有效配置；Stop 复用 owned instance。删除／损坏配置下 Stop 成功、失败保留 ON／错误，三场景合成通过。 |
| R3 | 首页 7003 使用已确认中英文说明；`CardLayout` 以实际字体测量，覆盖 96/120/144/192/240 DPI 与小视口。 |

返工后的最终命令：Debug build exit=0（0.621s）；Debug CTest exit=0（33/33，50.364s）；Release build exit=0（4.346s）；Release CTest exit=0（33/33，46.046s）；官方 `acceptance.ps1 -BuildDir build/vs -SkipLive` exit=0（14 PASS / 2 live SKIP，54.894s）；`verify-repo-no-live-creds.ps1` exit=0（0.270s）。Focused UI 为 2/2 PASS；OPT-02 138 条断言。

## 11. R1–R3 回归与保全

| 检查 | 结果 |
|---|---|
| `node scripts/dev/generate-guide.mjs`（full 前） | exit=0 |
| `node scripts/dev/generate-guide.mjs --check`、structure、negative structure | exit=0 |
| 最终 rework baseline | 478 文件；无缺失；本次范围外检测到并行 OPT-03 文档／索引输入，单列保留；其他 scope 外摘要无变化；根 15 项；无 staged 项 |
| 真实边界 | 桌面／Explorer／安装任务／ACL／client home／provider／live 仍未验收；symlink 子用例仍因 Windows 权限 SKIP |

返工前复现命令 `cmd /c build\opt-02-review\compile.cmd` exit=0（2.537s），实际输出 `existing_loader=1 code=configured new_runtime_select=0 code=config_required` 和 `invalid_config_stop_button_enabled=1 stop_calls=0 still_running=1`。此 exit=0 仅证明旧缺陷复现，不是产品通过。返工开工 HEAD 与前批相同；另存 478 个实际 dirty 文件的 SHA-256 及原字节于 `build/opt-02-rework/baseline.json` / `original/`，没有以 HEAD 覆盖前批结果。

失败记录：首次 focused-ui exit=8，跨盘 `relative()` 得到空路径，改为在合成目录工作目录下用相对文件名，随后恢复 cwd；测试最初使用错误 Refresh 控件号，已修正为 13207。DPI 测试最初在滚动前采样屏幕坐标，改为滚动后测量；高 DPI 时控件宽于视口，验证完整文本可横向滚动至尾部，不要求整段同时放进视口。一轮旧测试出现 Workspace full-height 断言失败，加入 bounds 诊断后未在 focused 或两配置全量重现，不据此声称环境竞态已根治。文档生成脚本首次 SyntaxError，未修改文档；改用逐行定位后完成。新增回执链接的 en dash 锚点拼写导致 structure-rework2 exit=1，按现有 headingId 修正，不修改检查规则。

原独立探针未修改源码或缺陷预期，修复后重链接输出 `existing_loader=1 code=configured new_runtime_select=1 code=stopped`、`invalid_config_stop_button_enabled=1 stop_calls=1 still_running=0`。其 exit=1（2.713s）来自旧的“缺陷应存在”返回条件，只作修复前后诊断；正式 PASS 来自上述新增回归与全量测试。

返工实际命令流水（原字节日志为 `build/opt-02-rework/<name>.log`，详细记录为 `commands.json`）：

| name | 实际命令 | exit | 秒 |
|---|---|---|---|
| reproduce-before | `cmd /c build\opt-02-review\compile.cmd` | 0 | 2.537 |
| build-debug-focused | `cmake --build --preset debug --parallel` | 0 | 4.863 |
| focused-ui | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 8 | 1.042 |
| build-debug-focused2 | `cmake --build --preset debug --parallel` | 0 | 2.468 |
| focused-ui2 | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 8 | 0.746 |
| build-debug-focused3 | `cmake --build --preset debug --parallel` | 0 | 2.97 |
| focused-ui3 | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 8 | 6.069 |
| build-debug-focused4 | `cmake --build --preset debug --parallel` | 0 | 2.369 |
| focused-ui4 | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 8 | 7.249 |
| build-debug-focused5 | `cmake --build --preset debug --parallel` | 0 | 2.732 |
| focused-ui5 | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 0 | 28.432 |
| build-debug-r123 | `cmake --build --preset debug --parallel` | 0 | 0.621 |
| guide-before-full | `node scripts/dev/generate-guide.mjs` | 0 | 0.075 |
| ctest-debug-r123 | `ctest --preset debug --output-on-failure` | 0 | 50.364 |
| build-release-r123 | `cmake --build --preset release --parallel` | 0 | 4.346 |
| ctest-release-r123 | `ctest --preset release --output-on-failure` | 0 | 46.046 |
| acceptance-r123 | `powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/acceptance.ps1 -BuildDir build/vs -SkipLive` | 0 | 54.894 |
| no-live-r123 | `powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/verify-repo-no-live-creds.ps1` | 0 | 0.27 |
| preservation | `node build/opt-02-rework/audit.cjs` | 0 | 0.207 |
| guide-rework | `node scripts/dev/generate-guide.mjs` | 0 | 0.072 |
| structure-rework | `node scripts/checks/structure-check.mjs` | 0 | 0.146 |
| negative-rework | `node tests/integration/structure_checks_tests.mjs` | 0 | 0.806 |
| guide-check-rework | `node scripts/dev/generate-guide.mjs --check` | 0 | 0.072 |
| diff-rework | `git -c safe.directory=D:/Projects/cred-ledger diff --check` | 0 | 0.066 |
| preservation-rework | `node build/opt-02-rework/audit.cjs` | 0 | 0.201 |
| guide-rework2 | `node scripts/dev/generate-guide.mjs` | 0 | 0.074 |
| structure-rework2 | `node scripts/checks/structure-check.mjs` | 1 | 0.138 |
| reproduce-after-diagnostic | `cmd /c build\opt-02-review\compile.cmd` | 1 | 2.713 |

最终文档收尾按 `node scripts/dev/generate-guide.mjs` → `node scripts/checks/structure-check.mjs` → `node tests/integration/structure_checks_tests.mjs` → `node scripts/dev/generate-guide.mjs --check` 验证，另检查 no-live、diff 和 478 文件保全。产品未再变更，不重复耗时全量回归。

最终收尾：guide-closeout、structure-closeout、negative-closeout、guide-check-closeout、no-live-closeout、diff-closeout 全部 exit=0。preservation-closeout 首次 exit=1，检测到并行更新 `docs/design/engineering/INDEX_3.md` 新增 OPT-03 设计登记，以及新文件 `CRED-OPT-03-ARCHITECTURE-AND-NATIVE-PLAN.md`；本会话未写入或回滚两者。按实际 SHA-256 单列于 `build/opt-02-rework/concurrent-inputs.json`，继续保留；不是本批产品范围扩张或删除保全检查。基线 manifest SHA-256 为 `8225ce5bc448f2c0198d551c15231be06786dada8dca28d9094df964fd8d2f84`；当前文件摘要另存 preservation.json。

按并行输入单列后，guide-last / structure-last / negative-last / guide-check-last / no-live-last / diff-last / preservation-last 均 exit=0（0.073 / 0.137 / 0.804 / 0.070 / 0.259 / 0.061 / 0.192s）。没有提交、推送、部署、真实 provider 调用或安装配置修改。

## 12. R1–R3 独立复核与 R4 交接（2026-11-18）

静态复核确认：相对路径转换为稳定绝对路径、显式选择失败不启动旧对象、页面 Stop 不受磁盘配置有效性限制、首页确认的中英文说明恢复并测量布局。新增测试覆盖这些行为；原补修 Debug/Release 33/33 及诊断探针输出已核对日志，本次未重新构建或重跑全量。

独立执行 `ctest --preset debug -R 'cred_ui(_locale)?_tests' --output-on-failure --timeout 90`：沙箱首次 exit=1，原因是 LastTest 日志不可写，未运行测试。批准后实际运行：cred_ui_tests 在输出 `OPT-02 synthetic state/workspace assertions: 138` 后失败于 `Top-level window must handle WM_DPICHANGED`；locale 测试通过，1/2，执行工具报告 exit=1，用时 9.78s。首次失败完整 CTest 日志在下一次运行前复制保存在 `build/opt-02-review/review-r123-dpi-failure.log`。

为判断是否稳定复现，只追加一次相同命令，exit=0、2/2 PASS、28.11s。重跑通过不覆盖首次失败，也不能证明已修复。当前证据为一次失败、一次通过；原因未确认。断言位于 `tests/ui/ui_dpi_tests.cpp` 的 Change，需增加窗口/阶段诊断区分产品、测试次序和系统事件。既有回执的 Workspace bounds 间歇失败是排查线索，不是已证明同根。

本次确认 R1–R3 的特定修复成立，但 OPT-02 整批仍待 R4 稳定性排查。唯一新任务见 OPT-02 计划 §11；OPT-03 为未下发设计，不自动接续执行。按用户要求采用串行“设计任务 → Sol 执行 → 设计复核”。本次未改产品源或测试；真实桌面/live 仍未验收。文档变更前 structure 与 guide --check 均 exit=0，原锚点错误已解决。

文档收尾：guide 生成沙箱首次 exit=1（EPERM），工具批准重试 exit=0；structure exit=0（0 errors、59 historical/external notes），guide --check exit=0。以上仅文档检查，不抵消本次 DPI 失败。

## 13. R4：DPI 测试就绪次序诊断与最小修复

本批 HEAD 为 4754176dbe442eff9c7bcaa097db87528e0a6cb5；未提交输入另存 build/opt-02-r45/baseline.json（476 文件 SHA-256）及 original/ 原字节，没有用 HEAD 恢复文件。§12 首次失败日志复制为 independent-failure.log，原一次通过记录保留。R1–R3 和 OPT-03 设计保留，不执行 OPT-03。

Change 新增失败诊断：阶段、类名、HWND 有效性、parent/root/owner、窗口/调用线程、before/target/after DPI、DpiUpdating、WM_DPICHANGED/内部 DpiChanged/WM_SIZE/销毁序列。不输出配置体或秘密。预先限定 3 次仅诊断 UI 均 2/2、exit=0；没有重现原随机失败，不把该结果视作修复。

确定性探针在 WM_CREATE 内 DispatchMessage 驱动 timer：旧 FindUiWindow 能枚举构造中的 HWND，但 RunModal 尚未安装 ModalStyleProc。当时实际输出 `R4 construction probe: visible=0 before=96 after=96 target=192`；显示完成后同一目标的 DPI 断言通过。r4-construction-probe exit=0 是旧错误次序/就绪后正确的特征探针完成，不代表旧实现无缺陷；CTest 成功日志只含 2/2，以上探针 stdout 是会话当时观察。

最小修复 tests/ui/UiTestFind.h：仅匹配自身 WS_VISIBLE 的目标，避开 WM_CREATE 未装配完成工具和隐藏缓存页。不改生产 DPI，不放宽断言/忽略缩放/加重试/长 sleep。回归强制同一构造重入，要求早期找不到、后期就绪并完成原完整 DPI 检查。修复后预定 3 次聚焦 UI 均 2/2、exit=0（29.743/29.890/29.080s），每次日志单列保存。

定性：已证明并修复测试目标就绪/顺序错误，可产生原相同断言。原随机样本没有窗口诊断，不能事后证明其每一窗口/OS 消息细节完全相同；旧 Workspace bounds 失败仍仅为线索，没有宣称同根。有限采样不证明永不间歇，也不等于真实多屏验收。

## 14. R5：首页、返回历史和权限一级页

修改前 home-zh-before.bmp / home-en-before.bmp 保留。源码/合成观察确认：胶囊曾被 Busy/Unknown 禁用，旧 kProxyToggle 直接 StartSelected/StopAll；固定 410 卡片和 960 内容最小宽度挤压英文、要求横向滚动。此与 R4 分别归因。

当前首页宽窗双栏、窄窗堆叠，中英文按实际字体测量 Hero、完整用途说明和状态说明。600/1100 逻辑宽与 96/120/144/192/240 DPI 均覆盖，主要入口无需横向滚动；极小视口保留 360 逻辑宽兜底，复杂权限表单保留双向滚动。标题栏固定，滚动内容裁剪，页面对象继续缓存。

标题/胶囊均走 IDM_GATEWAY 导航，不启停；OFF/ON 来自原 runtime 聚合事实。未配置、OFF、ON、启动/停止 Busy、Unknown 可导航，过渡/未知就近说明。胶囊 MSAA 名称/tooltip 为“打开凭证代理，当前状态 …”，不声称 toggle；oleacc 链接仅用于 Windows 可访问名称。代理页/托盘显式启停、生命周期保留。

Back 使用会话历史，成功后登记，当前页不重复入栈；每页焦点/滚动及权限夹/绑定元数据保存。取消不弹历史，模态不可越过。Enter 通过主窗口 IDOK 激活有焦点的首页代理按钮/Back；Space/Tab 保留标准规则。当前隐藏管理页再次打开会恢复显示。非首页无历史回首页，首页无历史隐藏 Back。

权限管理成为第五类一级页；主导航、凭证夹侧栏、绑定动作和代理页进入同一页面，显式传入夹/绑定。未选夹为空态及选择入口，无默认目录读取；切夹重新加载、清除旧编辑对象，仅恢复该夹仍有效筛选/选择。草案只在会话，导航“保存”不隐式签发，须使用正式签发/续期/关联或取消/放弃；放弃恢复机构/签发人/时长基线。Human/范围等聚焦编辑仍二级，兼容 ShowPermissionDialog 保留。writer/授权/独立重验/确认/CAS/撤销/审计逻辑保留。写入通知携带路径，只刷新匹配缓存凭证页/代理摘要，不向当前无关页发 folder reload。

新增合成回归覆盖两入口 BM_CLICK/Tab/Enter/Space、MSAA 名称与状态/启停计数；逐页返回/重复/取消/焦点滚动；两份合成夹隔离/切换/返回/空态；双语侧栏；一级权限的二级 Human 编辑阻止主返回；临时夹真实 writer 撤销后刷新匹配页。原签发/续期/CAS、R1/R2、Native loopback、双托盘测试保留。

### 预览复跑

均为合成 HWND/GDI 离屏绘制，按 Z 顺序和矩形裁剪合成，不是桌面截图/人工验收。build/opt-02-r45 下 home-<zh|en>-<600|1100>-<96|120|144|192|240>[-bottom].bmp 是固定外窗逻辑宽×760 的顶部/底部视图；client 像素见 previews.json。permissions-<zh|en>-after.bmp 为合成夹权限页，permissions-<zh|en>-empty.bmp 为空态，含本地化标题/Back。

```powershell
$env:CRED_UI_PREVIEW_DIR = "$PWD/build/opt-02-r45"
ctest --preset debug -R cred_ui --output-on-failure --timeout 90
```

该变量只控制输出，布局/导航断言在不设置时仍执行。中文/英文分别运行；手动合成预览可设置 CRED_UI_LANG=zh-CN / en-US 并启动 build/vs/bin/Debug/CredLedger.exe --folder 指向 build 下示例副本。不用真实 client home 或凭证目录。

## 15. R4/R5 最终验证与保全

最终结果见下方追加记录；各阶段命令以本次实际结果为准，不借历史 PASS。完整命令/exit/秒数及日志保存在 build/opt-02-r45/commands.json 和同名 .log。
全量 Debug 首次 exit=8（32/33，383.811s）：UI 停在合成 Paste secret 的单按钮剪贴板错误提示，用户也观察到该弹窗。本次保存窗口类别/提示及命令日志，未读取剪贴板内容。尝试关闭指定合成警告无效后，仅终止确认路径的本批 cred_ui_tests PID 36600（355.74s），让 CTest 记录失败并完成其余 32 项；未终止服务或其他进程，未继续 Release/验收。为旧粘贴测试增加单按钮错误处理和序列诊断，失败不当 PASS，也不改产品剪贴板语义。

剪贴板诊断版 focused UI exit=0（2/2，38.884s），首次失败的外部剪贴板不可用来源未确认，不宣称产品剪贴板缺陷已修复。新增空剪贴板确定性反例，验证单按钮错误被测试驱动关闭、返回失败且原值不变；给两个现有 UI CTest 添加 90s 超时，保留全部原断言，不改产品剪贴板代码。

剪贴板负例最初两次均 90s 超时（clipboard-negative-ui / clipboard-warning-ui，exit=8），说明仅按同标题提示框发送 WM_COMMAND 不能可靠完成该错误分支。保存两次失败；改为准确识别本测试固定警告文案并调用其实际 OK 按钮 BM_CLICK，另有测试专用 timer 兜底，只关闭本线程的已知合成警告。独立 --paste-probe 先验证取消/空文本拒绝/正常掩码粘贴全链，exit=0（0.611s），不吞掉错误，产品代码未改。该试验定位了测试驱动错误提示的处理问题，未证明首次系统剪贴板不可用的来源。

clipboard-button-ui：中文通过，但英文失败于另一个原有断言 `DPI refresh must preserve draft and focus`，exit=8（34.352s）。没有放宽断言或认定同根；已加预先焦点建立断言，以及失败时 round/目标 DPI/期望与实际焦点/active/foreground/窗口有效性诊断。单次诊断运行 dpi-focus-diagnostic-ui exit=0（6.241s），该通过不构成此新焦点问题已修复的证据；作为剩余未确认稳定性边界单列，R4 不以未再出现冒充全部关闭。

### 小窗口尺寸断言的确定性修正

ctest-debug-final-2 exit=8（32/33，28.581s），实测页面 bottom=812、客户区 bottom=434。固定 520×500 窗口再次确定性产生 content_bottom=812 / client_bottom=424 / old_full_height=0：页面保留最小 960×760 内容，视口裁剪与滚动承载多余区域，旧“页面底边等于客户区”断言与现有滚动契约冲突。改为精确核验内容尺寸、滚动偏移及裁剪区恰好填满标题栏以下客户区；覆盖小窗、双向滚动、恢复原尺寸，不放宽生产 DPI 断言。workspace-viewport-ui exit=0，2/2，38.677s，启用预览时 OPT-02 268 条断言。

### 全量结果与用户报告的运行库弹窗

双语语义追加前，Debug/Release 构建 exit=0；全量 CTest 各 33/33，60.036 / 53.276s。原版显式 SkipLive 实际 exit=1（146.019s）：中文 UI 32.44s 通过，英文 UI 运行库 abort 弹窗后 90.02s timeout，其余测试完成，32/33；脚本在原行 140 退出，未完成后续 broker/GUI/live-SKIP 计数。不得记为官方 PASS 或借用前批 14 PASS/2 SKIP。用户提供弹窗显示 Debug cred_ui_tests.exe 的 abort()，不是产品 exe；现场进程在 CTest 超时后已退出，未停止服务。日志为 acceptance-final.log、acceptance-final-LastTest.log、acceptance-final-report.txt 及 build/acceptance-20261119-000547/ctest.log。未获得原 abort 调用栈，原因开放，不宣称与 DPI 焦点同根。

仅测试程序增加 fatal_phase、terminate 异常类型/消息、SIGABRT 栈地址日志，以及 CRT 报告写 stderr。--abort-probe 实际 exit=134（0.242s），没有交互弹窗；单次英文定向诊断 exit=0（5.753s），不能证明原 abort 已修复。首次诊断构建因插入锚点换行未匹配失败，修正函数位置后构建通过。

## 16. 同屏中英双语追加与当前交付

用户澄清“双语”是同一页面中文在前/英文在后，并明确所有界面本轮统一；原按 CRED_UI_LANG 切换单语的解释不再适用。UiLocale::Text/Get 保持接口，固定文字返回中英组合，Get 存储稳定；English 只保留兼容检测。546 条词汇表项核验中英文均保留，另补 10 条缺失翻译；静态审查所有 Get 固定中文字面量（含相邻字符串）无未登记项，详见 bilingual-catalog-audit.json。这不证明每条错误路径已桌面触发。

首页 Hero/用途说明上下两行，短入口“凭证代理 / Credential Proxy”“返回 / Back”；共享按钮/静态标签按实际宽高分行，长说明换行。权限帮助/动作摘要取消单语分支，Route/Git 旧英文独占标签补中文。目录值、ID、路径及协议不翻译；系统文件选择器/系统按钮不强制改语言。新预览在 build/opt-02-r45/bilingual/，旧预览保留，仍为 synthetic HWND/GDI，不是实际桌面。

用户要求降低验证成本：此追加只构建 UI 目标、运行受影响 UI 两项/单项；不重复两配置全量和官方验收。此前全量结果仅对应双语追加前源码，最终源码的 Release/全量/官方验收没有重新验证。产品无 provider 调用、部署或真实配置写入，OPT-03 未执行。

追加失败全部保留：bilingual-ui 的预览父目录未建立及旧 Cancel 单语预期；bilingual-fixture-ui 中文 timeout 来自旧合成确认框标题匹配、英文通过；更新驱动为当前双语标题；bilingual-dialog-hooks-ui 命中旧“默认只中文”断言；bilingual-chinese-ui/summary-ui 的 route 前缀由原单语变成组合，更新为明确双语前缀并保留 route/CAS/授权语义断言。无删测试、无自动重试，无全量循环。

R4.1–R4.3 的原就绪问题已具确定性证据/修正；R4.4 保持未关闭，因为另有焦点间歇及 abort 原因未确认。R5 页面/导航/上下文实现交付，但 R5.4/R5.8 的最终统一验收仍欠官方 PASS；不能以页面代码完成标为全批完成。建议设计复核本批 UI 后，以新增崩溃诊断捕获后续单次失败，定位前不继续 OPT-03。

### 实际命令记录与最终聚焦结果

bilingual-route-ui：Debug 2/2、exit=0、42.724s；同屏双语追加后当前产品/测试源码的聚焦结果。启用预览输出时 268 条 OPT-02 断言（含输出工件检查），未启用时 245 条；不把工件断言算成额外业务覆盖。前述原稳定性问题仍开放。新文字绘制可在旧紧凑表单中缩小字号，两行控件/复杂表格仍有真实桌面可读性与长目录值验证边界，不宣称全屏幕无裁剪。

命令使用进程级 VS bundled CMake PATH，不写全局 PATH；以下名称对应 build/opt-02-r45/<name>.log。所有失败保留。

| name | command | exit | seconds |
|---|---|---|---|
| r4-diagnostic-build | `cmake --build --preset debug --parallel` | 0 | 3.564 |
| r4-diagnostic-1 | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 0 | 29.377 |
| r4-diagnostic-2 | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 0 | 30.107 |
| r4-diagnostic-3 | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 0 | 30.081 |
| r4-construction-build | `cmake --build --preset debug --parallel` | 1 | 1.937 |
| r4-construction-build2 | `cmake --build --preset debug --parallel` | 0 | 2.381 |
| r4-construction-probe | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 0 | 31.236 |
| r4-readiness-build | `cmake --build --preset debug --parallel` | 0 | 3.149 |
| r4-fixed-1 | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 0 | 29.743 |
| r4-fixed-2 | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 0 | 29.89 |
| r4-fixed-3 | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 0 | 29.08 |
| r5-first-build | `cmake --build --preset debug --parallel` | 1 | 3.608 |
| r5-second-build | `cmake --build --preset debug --parallel` | 1 | 2.785 |
| r5-initial-ui | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 8 | 0.029 |
| r5-third-build | `cmake --build --preset debug --parallel` | 1 | 2.853 |
| r5-accessibility-build | `cmake --build --preset debug --parallel` | 0 | 2.068 |
| r5-layout-ui | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 8 | 7.579 |
| r5-navigation-build | `cmake --build --preset debug --parallel` | 1 | 1.715 |
| r5-navigation-build-2 | `cmake --build --preset debug --parallel` | 1 | 1.273 |
| r5-navigation-build-3 | `cmake --build --preset debug --parallel` | 0 | 2.395 |
| r5-navigation-ui-3 | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 8 | 7.045 |
| r5-fixture-build | `cmake --build --preset debug --parallel` | 0 | 2.377 |
| r5-fixture-ui | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 8 | 7.021 |
| r5-seeded-build | `cmake --build --preset debug --parallel` | 0 | 2.575 |
| r5-seeded-ui | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 0 | 30.55 |
| r5-preview-build | `cmake --build --preset debug --parallel` | 0 | 3.627 |
| r5-preview-ui | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 0 | 32.514 |
| r5-keyboard-build | `cmake --build --preset debug --parallel` | 1 | 3.05 |
| r5-com-build | `cmake --build --preset debug --parallel` | 0 | 2.762 |
| r5-com-ui | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 8 | 9.657 |
| r5-enter-build | `cmake --build --preset debug --parallel` | 0 | 3.434 |
| r5-enter-ui | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 0 | 32.176 |
| r5-refresh-build | `cmake --build --preset debug --parallel` | 0 | 2.979 |
| r5-refresh-ui | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 0 | 42.264 |
| r5-final-focused-build | `cmake --build --preset debug --parallel` | 0 | 3.415 |
| r5-final-focused-ui | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 0 | 33.504 |
| r5-bilingual-build | `cmake --build --preset debug --parallel` | 0 | 3.076 |
| r5-bilingual-ui | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 0 | 36.573 |
| r5-route-build | `cmake --build --preset debug --parallel` | 0 | 2.659 |
| r5-route-ui | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 0 | 38.859 |
| guide-before-full | `node scripts/dev/generate-guide.mjs` | 0 | 0.072 |
| configure-final | `cmake --preset vs2022-x64` | 0 | 0.47 |
| build-debug-final | `cmake --build --preset debug --parallel` | 0 | 0.645 |
| ctest-debug-final | `ctest --preset debug --output-on-failure` | 8 | 383.811 |
| clipboard-diagnostic-build | `cmake --build --preset debug --parallel` | 0 | 2.784 |
| clipboard-diagnostic-ui | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 0 | 38.884 |
| clipboard-negative-build | `cmake --build --preset debug --parallel` | 0 | 2.891 |
| clipboard-negative-ui | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 8 | 96.141 |
| clipboard-warning-build | `cmake --build --preset debug --parallel` | 0 | 3.693 |
| clipboard-warning-ui | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 8 | 96.487 |
| clipboard-isolated-build | `cmake --build --preset debug --parallel` | 0 | 2.439 |
| clipboard-isolated | `powershell -NoProfile -Command $p=Start-Process -FilePath 'build/vs/bin/Debug/cred_ui_tests.exe' -ArgumentList '--paste-probe' -PassThru -WindowStyle Hidden -RedirectStandardOutput 'build/opt-02-r45/paste-probe-stdout.log' -RedirectStandardError 'build/opt-02-r45/paste-probe-stderr.log'; if(-not $p.WaitForExit(15000)){Stop-Process -Id $p.Id; exit 124}; exit $p.ExitCode` | 0 | 0.611 |
| clipboard-button-ui | `ctest --preset debug -R cred_ui --output-on-failure --timeout 90` | 8 | 34.352 |
| dpi-focus-diagnostic-build | `cmake --build --preset debug --parallel` | 0 | 1.965 |
| dpi-focus-diagnostic-ui | `ctest --preset debug -R cred_ui_locale --output-on-failure --timeout 90` | 0 | 6.241 |
| guide-before-full-2 | `node scripts/dev/generate-guide.mjs` | 0 | 0.07 |
| build-debug-final-2 | `cmake --build --preset debug --parallel` | 0 | 0.586 |
| ctest-debug-final-2 | `ctest --preset debug --output-on-failure` | 8 | 28.581 |
| workspace-viewport-build | `cmake --build --preset debug --parallel` | 0 | 3.144 |
| workspace-viewport-ui | `ctest --preset debug -R cred_ui --output-on-failure -V` | 0 | 38.677 |
| guide-before-full-3 | `node scripts/dev/generate-guide.mjs` | 0 | 0.071 |
| build-debug-final-3 | `cmake --build --preset debug --parallel` | 0 | 0.581 |
| ctest-debug-final-3 | `ctest --preset debug --output-on-failure` | 0 | 60.036 |
| build-release-final | `cmake --build --preset release --parallel` | 0 | 5.459 |
| preservation-observed | `node build/opt-02-r45/audit.cjs` | 0 | 0.13 |
| ctest-release-final | `ctest --preset release --output-on-failure` | 0 | 53.276 |
| acceptance-final | `powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/acceptance.ps1 -BuildDir build/vs -SkipLive` | 1 | 146.019 |
| fatal-diagnostics-build | `cmake --build --preset debug --target cred_ui_tests --parallel` | 1 | 1.215 |
| fatal-diagnostics-build-2 | `cmake --build --preset debug --target cred_ui_tests --parallel` | 0 | 2.379 |
| fatal-abort-probe | `build/vs/bin/Debug/cred_ui_tests.exe --abort-probe` | 134 | 0.242 |
| fatal-diagnostic-english-once | `ctest --preset debug -R ^cred_ui_locale_tests$ --output-on-failure -V` | 0 | 5.753 |
| bilingual-build | `cmake --build --preset debug --target cred_ui_tests CredLedger --parallel` | 0 | 6.054 |
| bilingual-label-build | `cmake --build --preset debug --target cred_ui_tests CredLedger --parallel` | 0 | 1.904 |
| bilingual-ui | `ctest --preset debug -R cred_ui --output-on-failure -V` | 8 | 8.822 |
| bilingual-fixture-build | `cmake --build --preset debug --target cred_ui_tests --parallel` | 0 | 2.656 |
| bilingual-fixture-ui | `ctest --preset debug -R cred_ui --output-on-failure -V` | 8 | 97.994 |
| bilingual-dialog-hooks-build | `cmake --build --preset debug --target cred_ui_tests --parallel` | 0 | 2.94 |
| bilingual-dialog-hooks-ui | `ctest --preset debug -R cred_ui --output-on-failure -V` | 8 | 27.223 |
| bilingual-round23-build | `cmake --build --preset debug --target cred_ui_tests --parallel` | 0 | 2.479 |
| bilingual-chinese-ui | `ctest --preset debug -R ^cred_ui_tests$ --output-on-failure -V` | 8 | 23.88 |
| bilingual-summary-build | `cmake --build --preset debug --target cred_ui_tests CredLedger --parallel` | 0 | 3.457 |
| bilingual-summary-ui | `ctest --preset debug -R cred_ui --output-on-failure -V` | 8 | 33.545 |
| bilingual-route-build | `cmake --build --preset debug --target cred_ui_tests CredLedger --parallel` | 0 | 3.477 |
| bilingual-route-ui | `ctest --preset debug -R cred_ui --output-on-failure -V` | 0 | 42.724 |

### 保全与检查收尾

基线 manifest SHA-256 为 e6cff282b9fae4707209311cb574d91c070a25ee4daa9f0c15a39ca66f8ca672；HEAD 4754176dbe442eff9c7bcaa097db87528e0a6cb5 保持不变，476 基线文件无缺失、根 15 项、staged 为空。保全首次发现其他会话新增 CRED-DESIGN-EXPERIENCE.md 及其 INDEX_3 登记，按实际摘要单列；final 再次检测到该经验文档更新，未写入/回滚，保留前次与当前 concurrent-inputs 摘要，不扩大本批产品范围。

no-live-final exit=0（0.319s）；preservation-final exit=1（0.132s）是上述并行设计文档摘要变化，非删除/HEAD 覆盖。当前摘要及本批各文件摘要以 preservation.json 为准。最终文档生成与检查按下一段实际记录。

最终轻量检查均 exit=0：preservation-final-2（0.126s）、diff-final（0.107s）、guide-closeout（0.071s）、structure-closeout（0.139s，0 errors / 59 historical notes）、negative-closeout（0.784s）、guide-check-closeout（0.071s）。文档追加后只重新生成/检查相关文档，不再重跑产品。执行流水最终以 commands.json 为完整机器记录。

当前同屏预览：build/opt-02-r45/bilingual/home-zh-after.png（1424×901 client，96 DPI）、home-zh-600-96.png / -bottom.png（窄窗上下部）、permissions-zh-after.png（1184×841 client，96 DPI，合成夹）及对应 BMP；zh/en 文件名现在只代表旧环境测试来源，两者都显示中英文。可复现：设置 CRED_UI_PREVIEW_DIR 到 build 下目录，再运行 ctest --preset debug -R cred_ui --output-on-failure -V。预览 manifest 位于 bilingual/previews.json。无需设置 CRED_UI_LANG 来切换文字。

保全收尾：43 个基线文件发生变化（含本批 42 个范围文件和单列的工程索引并行输入）；缺失 0、未解释变化 0、HEAD 不变、无 staged，根 15。现有 B2/AIDM/F1/F2/OPT-01/R1–R3 与 OPT-03 设计不回滚。没有提交/推送/部署、provider 调用、凭证/服务/ACL/任务/安装配置/client home 修改。

## 17. R4/R5 及同屏双语独立设计复核（2026-11-19）

结论：同屏双语、首页导航与权限一级页已有实现和聚焦证据，不能再作为“尚未开始翻译”重复下发；整批尚不具备稳定性关闭结论。下一单为原计划 §14 的 R6，可读性修正与有界稳定性诊断，OPT-03 不自动启动。

本次只做源码、日志与现有合成预览复核，未重新构建、运行产品测试或执行实机/live。核对 `bilingual-route-ui.log` 的两项 PASS 与 `acceptance-final.log` 的 CTest 失败；前者是执行会话历史结果，不冒充本次运行。用只读 SHA-256 对比 preservation.json 登记的 29 个已改变源码/测试/构建文件，全部与交付摘要相符；该检查不覆盖所有仓库文件或证明二进制构建来源。

| 发现 | 证据与判断 | 后续 |
|---|---|---|
| P2：双语控件过度缩字 | UiTheme.cpp 的 Text 循环最低使用 8 逻辑像素；permissions-zh-after.png 多个按钮及标签明显过小。与用户接受扩大控件以保证可读性的目标不符 | R6.2/R6.4：保持字体角色，增大/重排控件 |
| P2：权限概念英文正文不可完整阅读 | PermissionConcepts 拼接整段双语；Layout 为 Concepts 固定 126 逻辑像素；1184×841、96 DPI 合成预览只显示英文 Resource 开头，后续内容被裁掉 | R6.3：完整内容测量、重排或明确滚动，并验证末句可达 |
| 未定位：DPI 焦点与 abort | 回执 §15 及失败日志；新增诊断后单次通过不等于修复，abort 来源是测试进程，不能据此认定产品同样崩溃 | R6.5/R6.6：分开有界调查，未定位则保留开放 |

复核预览为 `build/opt-02-r45/bilingual/home-zh-600-96.png` 与 `permissions-zh-after.png`，仅 GDI 合成观察，不是实际桌面。UiLocale 的固定词条同屏组合已存在，词汇覆盖不能替代布局与理解验收。WM_CREATE 就绪筛选与回归源码已核对；原随机样本根因关联的证据限制按 §13 保留。

用户最新约定已纳入 R6：日常按影响验证，不重复无变化全量；完成后正常 commit/push 至确认的个人 Gitea 工作分支。本次设计复核未提交/推送，也未修改产品源或测试。下一批即使仅有诊断增量也可明确标注后备份；备份成功与验收完成分别记录。

本次文档验证：`node scripts/dev/generate-guide.mjs` 首次 exit=1（沙箱 EPERM），同命令获工具批准后 exit=0；`node scripts/checks/structure-check.mjs` exit=0（0 errors / 59 historical/external notes），`node scripts/dev/generate-guide.mjs --check` exit=0，`git -c safe.directory=D:/Projects/cred-ledger diff --check -- docs` exit=0。根目录实际 15 项，含既有本机 .gitconfig，内容未读取。本次没有重跑全量产品测试。

## 18. 待发送任务书修订（2026-11-19，设计记录）

用户明确原 R6 尚未转交，要求把功能/用户配置 JSONL 与公共逻辑迁移并入即将发送的同一任务。设计会话已整理 [R6/R7 合并任务书](../design/engineering/CRED-OPT-02-R67-CONFIG-WORKSPACE-PLAN.md) C0–C5 共 20 项，替换 §17 指向的 R6-only 交接，不再等待一个尚未发送的批次。项目内静态描述/默认模板、运行用户副本、四功能实际接入、原 R6 收尾、聚焦验证及备份均明确归属与顺序。

这只是任务书交付，尚未创建产品 JSONL、迁移代码、运行新产品测试或执行 commit/push；§13–§17 原结果与失败保持。实现完成后由 Sol 在本回执继续追加证据，不新增第二份状态板。

本次实际文档检查：guide 生成首次 exit=1（沙箱 EPERM），同命令获工具批准后 exit=0；structure exit=0（0 errors / 59 historical/external notes），guide --check exit=0。新计划严格 UTF-8、20 项未勾选、行尾空白 0；根项 15，既有 .gitconfig 保留且未读取。未运行产品构建或全量测试。

## 19. R67 配置工作区交付（2026-11-19）

执行 [C0–C5 任务书](../design/engineering/CRED-OPT-02-R67-CONFIG-WORKSPACE-PLAN.md)。基础 HEAD 为 `4754176dbe442eff9c7bcaa097db87528e0a6cb5`，工作分支 `fix/round29-gateway-security-20261115`，与 dirty 文件摘要分开记录。`build/opt-02-r67/baseline.json` 保存 2714 个实际文件摘要，`original/` 保存原字节，`before-cred_ui_tests.exe/.pdb` 保存调查身份。staged 基线为空、根项 15，`.gitconfig` 仅计数不读取；没有 reset/clean/stash。保全检查零缺失，vendor、core/adapters 与既有业务回归源均未由本批改写。

### 19.1 配置、代码与实际消费者

| 来源 | 真实消费者 / 替代实现 | 保留专用业务 |
|---|---|---|
| credential_management.jsonl + FileContract | 表头/详情/普通编辑字段投影；原记录编辑器在主工作区右侧承载；集合按文件名恢复 | append/Edit/墓碑/恢复、秘密操作、原 CAS writer；其余动态字段仍由 FileContract 声明 |
| permissions_management.jsonl | 共享契约列表字段/顺序/表头/登记动作，当前夹、历史和草稿 | 签发/续期/撤销、确认/重验、CAS/审计；主体/绑定候选及范围表单保留业务天花板 |
| credential_proxy.jsonl | 状态详情和 route 表格、全局与 route 基础控件/顺序/标签；删除 14 项 C++ route keys/labels 清单 | 原 validate/save/backup、Native/Node 差异、ProxyRuntime/托盘；不随切夹改写配置 |
| git_assistant.jsonl | 基础字段/顺序/标签/登记动作，共享夹及 WorkspaceDraft；移除 saved_repo/folder/key/global 平行草稿 | Build/Apply/RemoveGitHelper、scope 与确认；固定可信 host/优选 key 未外移成个人偏好 |
| user_settings.jsonl + user_config.jsonl | 同一右侧编辑器；导航宽度及新权限页说明两项真实生效 | 仅偏好，不存业务路径、秘密、启动或运行状态 |
| WorkspaceSession / WorkspaceFields | 公共夹、左侧对象、返回、焦点/滚动、列表/详情/基础控件、动作及草稿；旧 CreateWorkspaceFields 已移除 | AppWindow 只装配；运行实例由 ProxyRuntime 独立持有 |

资源通过 RC/RCDATA 201–206 打入产品及两类 UI 测试，任意 cwd 验证通过。严格 v1：1 MiB/文件、4096 非空行、64 KiB/行；拒绝坏 JSON、重复成员/ID/key、未知成员/类型/命令/引用、缺失翻译及非法范围。契约不执行脚本，不替代业务校验；敏感/只读标记只能收紧 FileContract。顺序、视图与描述进入共享模型和实际消费者，不保留另一份 C++ 显示清单。

偏好采用两 key 完整快照；默认模板只读，缺文件启动不落盘。坏文件保留并显示错误，可选本次默认或明确修复。保存使用同目录 CREATE_NEW 临时文件、FlushFileBuffers、再次比较原字节及 ReplaceFile/MoveFileEx；失败保留文件和草稿。**最终比较与替换之间仍有并发窗口，不是原子 CAS**。过大/不可读文件安全拒绝强行修复。测试全用注入的临时路径，不读写实际用户配置。

首页四入口共用有效夹，未打开先显式选择/校验，取消不改页/历史。切夹先协调缓存草稿，重建凭证视图、更新 Git 来源，权限筛选/选择按夹恢复并重验。返回用夹身份及对象文件名，不保存行指针。顶部长路径可横向阅读；窄窗临时限宽、不回写偏好。代理页明确显示配置 folder/grants 来源与关联状态，不自动改写路径；导航不启停、不应用 Git。无夹时托盘既有状态/停止能力保留。胶囊显示实际“已关闭 / OFF”“已开启 / ON”，只导航。

主文字/动作保持 14、辅助 12 逻辑像素，删除缩至 8 的循环，扩大、重排和滚动代替缩字。权限说明 240 高并带滚动，英文末段可达；F1 只影响当前页，默认偏好另行保存。

按用户“JSONL editor”提示清点：主凭证视图外原有 **16 类**窗口（不含首页、托盘、系统 picker、新设置），为 3 功能页与 13 编辑/查看。13 类包括记录、历史、原始/秘密文本、网络、HTTP 关联、服务 API、代理配置、审计、概念说明、签发主体导航、Human/模型表单、grant scope、route requirement。数量不等于可直接删除的业务组件；本批统一四功能壳及公共呈现，专用授权步骤保留。进一步查看器合并不自动扩大本批。实际 src/ui 的 .cpp/.h 行数基线 8963 → 9255（+292，含新解析/存储/公共模块），不冒称总行数下降。

### 19.2 有界诊断与验证结果

调查预算预声明于 `build/opt-02-r67/diagnostic-budget.json`，最多三次，已用完：

1. 保存的旧英文样本 exit=0，8.361s，未复现 abort；不证明修复。
2. 新合成 `--abort-probe` exit=134，0.251s；模块名/基址/RVA 完整，无交互弹窗等待。
3. `--focus-probe` exit=1，0.807s；首页不符合旧测试的全工作区宽度前提，提前失败，**未到达焦点场景**。这是探针前提偏差，不是生产根因证据；未追加调查重试。

原间歇 abort/焦点根因仍开放，§13–§18 失败及正式 SkipLive exit=1 保留。调查项勾选只表示预算/证据完成，不代表稳定性已关闭。

迁移失败均保留：首轮编译的声明/括号/枚举、测试 BOM/头顺序及局部重名错误已修。一次 PowerShell 在构建失败后仍跑旧二进制，其失败仅为旧二进制观察；后续 runner 严格成功才运行。UI 确定性失败分别是旧 52 标题栏断言、扩大页面的虚拟高度、兼容权限/代理弹窗旧高度覆盖、新布尔控件仍被旧测试当文本输入。每项均先修具体原因再回归。新增二级预览先 45s timeout：回调抛异常被平台拦截，改立即非零失败后确定为测试使用错误 DPI 作用域；改用目标窗口 DpiScope 后通过，不据此关闭历史焦点问题。

最终受影响 Debug 构建 exit=0。一次最终八项聚焦 CTest **8/8，50.569s，exit=0**：UI 两项、契约偏好、edit commands、grant writer、Git、Native configured HTTP、Broker HTTP。补充右侧记录编辑覆盖后仅重编新测试并补跑，**152 检查，4.081s，exit=0**，取消编辑原 JSONL 字节不变。注册总数 34，仅枚举未全跑。保留原 API/目标/测试名。按 C4.3 未重跑无变化 Release、全量或正式 SkipLive，不以历史 PASS 代替当前结果。

中文/英文环境分别输出四功能、设置的 96/144/240 DPI × 520/1440 逻辑宽度及 route 编辑器预览，`build/opt-02-r67/previews-zh`、`previews-en` 各 33 BMP；部分另转 PNG供复核，`final-previews` 为最终运行补充。外窗受屏幕工作区约束、内容支持双向滚动。两个旧语言环境均同屏中英。复现：设 `CRED_UI_LANG=en-US`（中文环境删除该变量）及 build 内绝对 `CRED_UI_PREVIEW_DIR`，运行 `ctest --preset debug -R cred_workspace_contract_tests --output-on-failure`。UI 两项可另输出首页。以上为 PrintWindow/GDI 合成，不能替代真人桌面、多屏或 Explorer 验收。

### 19.3 实际命令、仓库检查和备份

完整命令、退出码和耗时见下表（来自本批 commands.json；预期 abort=134）。后续仓库检查与已授权 Gitea 备份在本节追加。真实 provider/live、实际用户配置/客户端 home、安装 task/helper 和多屏仍未验证；未开始 OPT-03。

| 名称 | 命令 | exit | 秒 |
|---|---|---|---|
| diagnostic-1-old-english | `build/opt-02-r67/before-cred_ui_tests.exe --locale-en` | 0 | 8.361 |
| build-first | `cmake --build --preset debug --target cred_ui_tests CredLedger --parallel` | 1 | 2.619 |
| build-second | `cmake --build --preset debug --target cred_ui_tests CredLedger --parallel` | 1 | 1.114 |
| build-third | `cmake --build --preset debug --target cred_ui_tests CredLedger --parallel` | 0 | 6.428 |
| build-integrated | `cmake --build --preset debug --target cred_ui_tests CredLedger --parallel` | 1 | 3.824 |
| build-test-host | `cmake --build --preset debug --target cred_ui_tests CredLedger --parallel` | 1 | 2.022 |
| build-ready | `cmake --build --preset debug --target cred_ui_tests CredLedger --parallel` | 0 | 4.39 |
| diagnostic-2-abort | `build/vs/bin/Debug/cred_ui_tests.exe --abort-probe` | 134 | 0.251 |
| build-contract-tests | `cmake --build --preset debug --target cred_ui_tests CredLedger cred_workspace_contract_tests --parallel` | 1 | 6.81 |
| build-contract-ready | `cmake --build --preset debug --target cred_workspace_contract_tests --parallel` | 0 | 2.825 |
| contract-first | `ctest --preset debug -R ^cred_workspace_contract_tests$ --output-on-failure` | 0 | 3.215 |
| ui-integration-first | `ctest --preset debug -R ^cred_ui --output-on-failure --timeout 90` | 8 | 2.567 |
| build-layout-bounds | `cmake --build --preset debug --target cred_ui_tests CredLedger cred_workspace_contract_tests --parallel` | 0 | 5.828 |
| ui-layout-bounds | `ctest --preset debug -R ^cred_ui --output-on-failure --timeout 90` | 8 | 24.251 |
| build-permission-content | `cmake --build --preset debug --target cred_ui_tests CredLedger cred_workspace_contract_tests --parallel` | 0 | 5.798 |
| ui-permission-content | `ctest --preset debug -R ^cred_ui_tests$ --output-on-failure --timeout 90` | 8 | 19.288 |
| build-route-combo | `cmake --build --preset debug --target cred_ui_tests CredLedger cred_workspace_contract_tests --parallel` | 1 | 1.494 |
| ui-route-combo | `ctest --preset debug -R ^cred_ui_tests$ --output-on-failure --timeout 90` | 8 | 19.246 |
| build-shared-navigation | `cmake --build --preset debug --target cred_ui_tests CredLedger cred_workspace_contract_tests --parallel` | 0 | 7.428 |
| ui-shared-navigation | `ctest --preset debug -R ^cred_ui_tests$ --output-on-failure --timeout 90` | 8 | 21.303 |
| build-compat-content | `cmake --build --preset debug --target cred_ui_tests CredLedger cred_workspace_contract_tests --parallel` | 0 | 4.031 |
| ui-compat-content | `ctest --preset debug -R ^cred_ui_tests$ --output-on-failure --timeout 90` | 0 | 33.374 |
| build-preview | `cmake --build --preset debug --target cred_ui_tests CredLedger cred_workspace_contract_tests --parallel` | 0 | 7.399 |
| contract-preview-zh | `ctest --preset debug -R ^cred_workspace_contract_tests$ --output-on-failure` | 8 | 45.048 |
| build-preview-diagnostic | `cmake --build --preset debug --target cred_workspace_contract_tests --parallel` | 0 | 2.613 |
| contract-preview-diagnostic | `ctest --preset debug -R ^cred_workspace_contract_tests$ --output-on-failure` | 8 | 3.763 |
| build-preview-scope | `cmake --build --preset debug --target cred_workspace_contract_tests --parallel` | 0 | 2.295 |
| contract-preview-scope | `ctest --preset debug -R ^cred_workspace_contract_tests$ --output-on-failure` | 0 | 3.915 |
| build-final-affected | `cmake --build --preset debug --target cred_ui_tests CredLedger cred_workspace_contract_tests cred_edit_commands_tests cred_grant_write_tests cred_git_tests cred_configured_http_tests cred_broker_http_tests --parallel` | 0 | 7.957 |
| diagnostic-3-isolated-focus | `build/vs/bin/Debug/cred_ui_tests.exe --focus-probe` | 1 | 0.807 |
| contract-preview-en | `ctest --preset debug -R ^cred_workspace_contract_tests$ --output-on-failure -V` | 0 | 4.191 |
| final-focused | `ctest --preset debug -R ^(cred_ui_tests|cred_ui_locale_tests|cred_workspace_contract_tests|cred_edit_commands_tests|cred_grant_write_tests|cred_git_tests|cred_configured_http_tests|cred_broker_http_tests)$ --output-on-failure --timeout 90` | 0 | 50.569 |
| build-embedded-coverage | `cmake --build --preset debug --target cred_workspace_contract_tests --parallel` | 1 | 1.171 |
| build-embedded-ready | `cmake --build --preset debug --target cred_workspace_contract_tests --parallel` | 0 | 2.508 |
| contract-embedded-final | `ctest --preset debug -R ^cred_workspace_contract_tests$ --output-on-failure -V` | 0 | 4.081 |
| registered-tests | `ctest --preset debug -N` | 0 | 0.03 |
| guide-final | `node scripts/dev/generate-guide.mjs` | 0 | 0.073 |
| structure-final | `node scripts/checks/structure-check.mjs` | 0 | 0.150 |
| guide-drift-final | `node scripts/dev/generate-guide.mjs --check` | 0 | 0.073 |
| no-live-final | `powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/verify-repo-no-live-creds.ps1` | 0 | 0.290 |
| structure-regressions | `ctest --preset debug -R ^(repository_structure_check\|repository_structure_tests)$ --output-on-failure` | 0 | 0.935 |

仓库结构/链接、离线页漂移、无真实凭据与结构反例回归均通过；实际根项 15，未知项与固定预算规则未放宽。日志、保存二进制和合成预览留在 build，不进入备份。

备份范围按实际依赖整理为一个开发检查点：除本批 R67，还包含尚未提交的 OPT-01 公共 Native 判定/常量及其测试、已交付 OPT-02 工作区/托盘/双语/R1–R5 和必要文档。上述依赖在本批基线中已存在，本批未重写 core/adapters；不能将整个 commit 冒称 R67 单独增量。保留全部历史失败，备份成功不改变正式验收状态。

本机 `.gitconfig`、build、真实配置/凭据不暂存。其他会话的 `CRED-DESIGN-EXPERIENCE.md` 和 `CRED-OPT-03-ARCHITECTURE-AND-NATIVE-PLAN.md` 及工程索引对应两行保留在工作区但排除提交；索引仅暂存其余已确认交付行，以免备份出现悬空链接，工作区索引原字节保留。明确文件清单、文件摘要及最终保全结果记录于 `build/opt-02-r67/backup-scope.json` 和 `preservation-final.json`。不读取本机 .gitconfig 内容，不写全局 Git 配置，不执行 OPT-03。

### 19.4 备份实绩与设计复核交接

开发检查点 **`9c2cb42a61b571ff3e5a176b77f16df0b13d2f1f`** 已正常提交并推送至个人 Gitea `http://192.0.2.14:3000/player/cred-ledger.git` 的 **`fix/round29-gateway-security-20261115`** 分支；`git ls-remote --heads origin refs/heads/fix/round29-gateway-security-20261115` 返回同一完整 hash。没有 fetch/pull、强推、合并或部署。备份包含审阅后的 117 个文件；开发检查点清单 SHA-256 为 `3e95aadcdc34276b46ec934b36c51ba665fff5aa13ff76379064b197929516df`。此摘要只用于本地范围核对，不是签名或真实性证明。

首次 `git commit -m "Deliver OPT-02 R67 JSONL workspaces with prior OPT-01/02 dependencies"` exit=128：当前账户没有 Git 作者身份，未创建提交。核对最近两个已有提交均使用 `Codex (CredLedgerAI) <codex@localhost>`，随后用命令级 `-c user.name="Codex (CredLedgerAI)" -c user.email=codex@localhost` 重试，exit=0，1.164s；现有 pre-commit 正常通过，未使用 --no-verify，也未修改 Git 配置。child hook 仅获命令环境中的本仓库 safe.directory。

正常 push 命令为 `git -c safe.directory=D:/Projects/cred-ledger push origin HEAD:refs/heads/fix/round29-gateway-security-20261115`，exit=0，2.835s；远端 hash 核对 exit=0，0.574s。暂存按 `git add --pathspec-from-file=build/opt-02-r67/backup-pathspec.nul --pathspec-file-nul` 精确执行，再用 scoped index blob 保留两行其他会话登记于本地；不是 git add -A。staged 范围复核及 `git diff --cached --check` 均 exit=0。

开发检查点前的收尾实绩：guide 生成 exit=0（0.084s）、structure exit=0（0.148s）、guide --check exit=0（0.072s）、保全/清单 exit=0（0.677s）、diff --check exit=0（0.075s）。2714 个基线文件零缺失、范围外零改写、根项 15。对应日志名为 guide-backup、structure-backup、guide-drift-backup、preservation-backup、diff-backup。

本节、任务清单、STATUS 与重新生成的离线页作为轻量交付补记另行正常提交/推送，最终 hash 在会话摘要报告，避免回执自身 hash 循环。不因文档补记重跑无变化产品回归。

补记文档检查：guide-handoff exit=0（0.071s）、structure-handoff exit=0（0.142s）、guide-drift-handoff exit=0（0.073s）、diff-handoff exit=0（0.045s）；仅 Markdown 与生成页变化。最终提交前再核对漂移及暂存范围，实际命令保留在 commands.json。

交回结论：C0–C5 的 20 项已执行，四功能共同壳、JSONL 契约/设置闭环、聚焦合成证据及个人备份可审阅；**不等于稳定性/正式验收完成**。原 abort/DPI 焦点根因未定，正式 SkipLive 的旧失败继续开放；尚无真实桌面、Explorer、多屏、实际用户偏好目录、live provider 或安装环境验证。未开始 OPT-03，未把专用授权/秘密/适配器行为泛化为可配置脚本。

## 20. R67 设计复核与用户视觉反馈（2026-11-19）

已阅读 §19，核对 `build/opt-02-r67/final-focused.log` 的 8/8 历史结果；本次未重跑产品测试。当前本地 HEAD `fc3ab6e` 是交付补记，前一提交为 `9c2cb42`；远端备份采用 §19.4 执行记录，本次未重新访问远端。既有未提交工程索引、经验库、OPT-03 设计与本机 .gitconfig 保留。

视觉对照使用 `docs/images/collection.png` 与 R67 的 `previews-zh/workspace-p1-dpi96-w1440.png`、`workspace-p5-dpi96-w1440.bmp`。旧图/新图内容分别为集合和概览，不能作同场景逐像素比较，但可明确看到品牌深色侧栏与导航视觉变化。当前 CredFolderLayout.cpp 在 CredSharedWorkspace 模式不再绘制旧侧栏，AppWindow 新列表承接导航；用户要求恢复原视觉，逻辑/数据驱动继续保留。

用户设置源码使用固定两字段表单和三个横向大按钮，契约只声明 details/editor，尚未使用主列表/选中详情。UiModal::RunModal 的 primary_record 特例把记录编辑嵌入一级页，与用户最新“编辑是二级窗口”的要求不符；此前任务书确曾要求右侧普通编辑，现由设计会话修正，不声称全部是执行偏差。

设置卡片上下移动残影是用户实际操作报告，本次静态预览未独立复现。AppWindow::LayoutApp/ScrollApp 的页面移动、裁剪和 UserSettingsPage 的子控件布局是调查入口，不是已确认根因。不能据代码猜测“复制导致”，也不能以 PrintWindow 完整绘制通过关闭动态残影。

下一唯一任务为 [R67 计划 §9 R8](../design/engineering/CRED-OPT-02-R67-CONFIG-WORKSPACE-PLAN.md#9-r8-视觉保留主界面复用与滚动重绘修正)，10 项：复用审计、视觉恢复、列表/只读详情与二级编辑、残影复现修复、聚焦验证和备份。R67 的 16 类窗口统计保留为执行会话盘点，后续按职责核实可复用部分，不以数量直接推断可删除业务。原 abort/焦点原因、正式验收和 live 边界保持开放；本次仅设计文档变更，R8 尚未执行。

本次文档检查：guide 生成首次 exit=1（沙箱 EPERM），获工具批准后同命令 exit=0；structure 首次 exit=1，原因是新增 R8 标题与四处锚点空格口径不一致，修正标题后 exit=0（0 errors / 59 notes）。guide --check、docs diff --check 均 exit=0；根项仍 15，既有本机 .gitconfig 保留且未读。本次未运行产品测试、提交或推送。

## 21. R8 视觉复用与二级编辑交付

仅执行 R67 计划 §9 R8.1–R8.10，没有重跑 C0–C5 或开始 OPT-03。基础 HEAD 为 fc3ab6ebdaa403eb1c98745955fe0707626b5c43，分支 fix/round29-gateway-security-20261115；2732 个开工文件 SHA-256 与原字节保存在 build/opt-02-r8/baseline.json、original/，staged 基线为空。HEAD 与 dirty 文件身份分别记录。根项 15，.gitconfig 仅计数、不读内容；其他会话的经验库、OPT-03 文档及索引登记保留。不 reset/clean/stash，不部署或触及真实凭据、配置、home、helper/task、服务或 provider。

### 21.1 实施结果与复用边界

恢复深色品牌侧栏、盾牌/CredLedger、工作区分组、选中强调、卡片与留白；全部沿用主题主/辅助字号。导航长英文在窄栏内折行，普通工具栏按宽度重排。JSONL 决定字段顺序、标签、视图与登记动作，主题/布局负责几何与绘制，业务 handler 继续掌握副作用。

五类页面共同调用 WorkspaceUi::PrimaryPanel：可用内容宽度达到 860 逻辑像素时详情在右，否则在下。凭证表复用其几何并保留专用秘密详情；其余页共用 LayoutPrimaryPanel/PaintPrimaryPanel。AppWindow 持有内容视口滚动，列表/详情各有内部滚动。最小内容宽度为凭证 620、其余 360；最小高度分别为凭证 700、权限 780、代理窄 940/宽 760、设置 680、Git 560。外窗受显示器工作区约束，520 宽下可横向/纵向滚动，不使用所有页 1060 的超宽画布。

| 对象 | 一级列表/只读详情 | 二级与保存行为 |
|---|---|---|
| 凭证 | 当前有效记录；原字段/修订/秘密限制 | 移除 primary_record 内嵌特例，普通编辑恢复顶层二级；原 writer/CAS/失败留稿不变 |
| 用户设置 | 每个 key 一行；当前值/来源/默认/类型/范围 | 按契约 key 定位所选字段，完整两 key 快照校验保存；其他值保留，取消不写文件；显式修复仍走原存储 API |
| 代理 | 明确配置及路由的安全投影；来源、关联夹和实际状态 | 原全局/route 编辑与校验保留，未增加配置副本或隐式启停；仅修改显示投影 |
| Git | 明确选中仓库或全局 scope 对象，无仓库不虚构列表行 | 原过程承载二级选项；保存仅更新会话，预览/应用/移除仍调用原用例，主夹来源只读 |
| 权限 | grant 列表显示主体/资源/范围/有效期与关联详情 | 基础/签发/续期选项二级，主体与绑定候选保留专用业务列表；不新增普通 JSON grant writer，原确认/重验/CAS/审计保留 |

一级只读不扩大秘密展示；共享 DisplayValue 遮掩 sensitive，布尔值呈“是 / Yes”“否 / No”，存储仍为英文键与布尔类型。二级 modal 的 root 是自身，根主窗禁用；后续多步骤在同一工具窗口内部，未恢复三级可编辑弹窗。保存成功刷新所属对象；取消不穿越模态或消耗 Back 历史。Git/权限仍有专用业务表单坐标和业务候选投影，这是剩余专用代码，不宣称所有表单均已归一。

沿用 §19 的 16 类计数口径：排除首页/托盘/系统 picker/新设置，包含原通用记录编辑；3 个功能页 + 13 个查看/编辑类。Human 与模型模式共用同一个 PermissionForm 类，并非两类。本批新增偏好编辑器不回写为历史计数，也不把 16 当应删除数。

| 原 16 类入口 | 实际职责与复用 | 仍专用的理由/重复 |
|---|---|---|
| CredPermissionDialog | 共享主壳/面板、JSONL 列/动作、WorkspaceDraft；二级复用原过程 | 授权候选、续期/撤销重验和确认，不可通用字段写回；业务布局保留 |
| CredGatewayDialog | 共享主壳/面板、JSONL 列/详情/动作 | Native/Node 来源、运行实例和生命周期独立 |
| GitHelperUi | 共享主壳/面板、JSONL 字段/详情、会话草稿；二级同过程 | scope、Build/Apply/RemoveGitHelper 专用，表单布局保留 |
| CredGatewayEditor | 公共契约字段/草稿与工具窗口 | 全局/路由序列化、原校验与保存/backup 专用 |
| CredAuditDialog | 公共主题/只读工具窗口 | 审计读取、筛选/分页/脱敏，不是普通业务记录编辑 |
| CredAiHttpDialog | 公共契约标签与二级工具窗口/草稿 | HTTP binding 的校验和关联用例专用 |
| CredPermissionHelp | 公共主题/工具窗口 | 只读双语说明与滚动，不需要可写主列表 |
| CredIssuanceNavigation | 同一二级工具内主体导航 | Human/AI 分流，不等于 grant 直接写入 |
| CredPermissionForms | 公共契约标签/二级草稿；Human/模型同一类 | 模型子集、独立重验/CAS/确认专用 |
| CredHistoryDialog | 公共主题/只读列表窗口 | 修订/墓碑/恢复命令需原校验，不是当前有效记录列表 |
| CredGrantScopeDialog | 公共主题/二级草稿 | 动作/操作/资源/模型天花板及子集校验专用 |
| CredNetworkDialog | 公共主题/工具窗口 | 网络检查/安全代理参数，不作为用户偏好通用保存 |
| CredServiceApiDialog | 公共契约标签/二级草稿 | 服务 API 资源校验/存储和秘密约束专用 |
| CredRouteRequirementDialog | 公共主题/二级草稿 | 只作路由元数据预检，不代表实时授权 |
| CredRecordDialog | FileContract + 共享常用字段标签、二级草稿/模态 | 动态 FileContract、秘密和原 CAS writer 专用 |
| CredRawDialog | 公共主题/只读工具窗口 | 原始/秘密文本及复制约束；不扩大常规详情权限 |

### 21.2 原始残影调查与本批确定性修正

开工前已声明旧版调查最多 3 个进程，全部保留；历史 abort/焦点本批调查预算为 0。旧 before-cred_workspace_contract_tests.exe 驱动实际 WM_PAINT 后 BitBlt 抓帧，再与明确失效的参考帧比较，未用 PrintWindow 证明动态修复。前两次分别受页面初始尺寸恢复/无有效滚动限制，不作为有效滚动结论。第三次 before-final-frames 在同一 740×600 外窗下确认旧视口 707×505、scroll 0→279→0、thumb=100，覆盖导航宽度、缩放、144 DPI 与返回；11 帧 changed_pixels 均 0，未生成偏好文件。因此用户原始卡片残影没有复现、根因未建立，**R8.6 保持未完成**。

迁移后的严格回归发现独立的新问题，保留失败而非重跑到绿：

1. 初次正常帧与参考相差 647 像素。520 像素集中 x235–239/y0–103，是侧栏随缩放变窄后旧标题区边界未失效。AppWindow 按实际侧栏宽度变化，使旧/新侧栏与标题背景区域失效。
2. 另 127 像素差异位于详情文字。审阅发现列表 WM_NOTIFY 未筛 code，绘制等通知也会重写详情；设置/代理现仅响应 LVN_ITEMCHANGED，布局后对主面板子控件标记失效，不在绘制通知中修改详情。未单独隔离这 127 像素的全部因果，不能以源码审阅替代动态根因证明。
3. 原导航偏好探针把 240 改 320，但窄窗限宽后实际不变，不能声称覆盖真实宽度变化。改为 180 后，抓帧发现 460 像素差异集中 x18–179/y66–94：仅使边界条失效不足以重绘因宽度改变而折行的品牌说明。修正为旧/新侧栏并集（含文字），保留内容视口定向失效，没有持续全窗重画、长 sleep 或关闭 DPI/滚动。

两次针对新失败的抓帧诊断日志为 repaint-regression-diagnostic、repaint-selection-diagnostic；非验收模式 exit=0 仅表示采样完成，必须看 changed_pixels。没有追加旧版调查或历史 abort/focus 重试。最终严格序列 11 帧零差异，实际设置视口 707×522、scroll 0→262→0、thumb=100；DPI 后 150，返回上下文不变。以上只关闭本批可确定触发的问题，不推定已覆盖用户实际操作残影。

### 21.3 聚焦验证、预览及失败保留

新增 workspace_repaint_tests.cpp 接入既有 cred_workspace_contract_tests，不改目标/测试名；正常序列比较首绘、两次往返、thumb、真实导航宽度、缩放、DPI 和返回。UI 合成增加五页并排/上下几何、偏好二级 root/模态、Back 历史保护、两个 key 保存、取消/无效/冲突/锁定替换失败留稿、Git 会话保存/取消不应用，以及记录二级取消原 JSONL 不变。原 UI 用例继续覆盖记录 CAS 失败留稿、授权/秘密和业务动作。

本批失败全部保留于 commands.json 和日志：早期探针缺 GDI 头/类型，迁移的枚举初始化、局部变量与 locale/navigation 头声明编译失败已逐项修正；一次 PowerShell 的 node -e 引号解析失败未执行改写/构建，改原样 here-string。设置长帮助在宽窗已可完整显示，断言改为“内容全部容纳或可滚动”。原测试强制记录编辑嵌入一级的断言替换为真实 owner/root/禁用主窗及取消不写数据。五页几何探针首次未选择凭证集合，详情尚未按需创建；补明确选择合成记录后验证。

新 DPI 焦点失败确定为 Git/权限布局先隐藏所有子控件再显示，导致当前焦点丢失；改为只改变确实变化的 visibility，原焦点断言保留。动态 DPI 测试先进入凭证页再验证其 620×700 最小内容，不能把首页也视为原 1060×780。960 宽的旧上下布局断言与新的内容宽阈值不符，改用 740 窄窗并保留实际不重叠检查。英文用例原来要求各页内 Home 按钮，改为断言共享双语 Back、主列表/详情及原 DPI 行为；未删相应导航覆盖。

受影响 Debug 产品/测试构建成功。六项最终聚焦第一次 5/6（42.734s，exit=8），仅英文旧页内 Home 断言失败；修正该测试后英文单项通过（8.068s，exit=0）。其他五项本轮已通过，不引用历史 PASS。最终标题预览再补足窄窗 52 高，随后仅补跑直接受影响 UI 两项及双语 workspace 预览，实绩为 UI 两项 2/2（40.555s，exit=0），双语 workspace 各 248 检查/11 帧零差异（6.246s、5.499s，均 exit=0），各 61 张 BMP；命令见 §21.4。edit commands、Git、grant writer 无后续产品变更，不机械重复。没有运行全量 Debug/Release 或正式 SkipLive，旧正式 exit=1 继续开放。

预览位于 build/opt-02-r8/previews-zh、previews-en：五页 96/144/240 DPI × 520/1440 逻辑宽，route、偏好和 Git 二级各 3 DPI，以及 11 组正常/参考帧。静态页面/二级预览使用 PrintWindow，动态序列单独用正常 BitBlt；两类来源不可混称真实桌面。外窗受当前工作区约束，二级支持双向滚动，Git 预览保存按钮需滚动到底部。

复现英文：设置 CRED_UI_LANG=en-US 与绝对 CRED_UI_PREVIEW_DIR 后运行 build/vs/bin/Debug/cred_workspace_contract_tests.exe；中文使用 zh-CN。单独正常抓帧可加 --r8-repaint-probe，诊断模式不以 exit=0 证明零差异。旧视觉参考 docs/images/collection.png、overview.png；R67 原始实现/预览保留。before-final 与新 repaint 帧均采用 740×600 外窗，客户区因水平滚动条变化为 505/522 高，不能作全图逐像素视觉等价结论；宽窗 credential/settings 同尺寸合成预览供设计审阅。

仍未验证：用户原始卡片残影、历史间歇 abort/焦点根因、真实桌面/Explorer/多屏/首次副屏、实际用户偏好目录、已安装服务/task/helper、live/provider；Windows symlink 权限子用例仍 SKIP。保留 F1/F2、B2、AIDM 等成果，core/adapters/协议/授权数据未改，未联系 provider。回执返回设计复核，不自动开始 OPT-03。

最终审阅补齐代理配置/路由的有效选择与滚动恢复：按真实对象名重载，不随刷新切回第一行；合成验证当前配置+单路由共 2 行、选中详情及权限刷新后保持路由。受影响构建 exit=0，中文 UI 补跑 exit=0（32.312s）。源码统计变化后首次 guide --check 如实报 stale（exit=1），随后先重新生成再检查。结构反例脚本首次误写 structure_check_tests.mjs（exit=1），改用 CMake 注册的 structure_checks_tests.mjs 后通过；不更改检查范围。

### 21.4 本批实际命令与仓库检查

完整本机日志位于 build/opt-02-r8/commands.json；下表记录本批已执行命令（失败保留，两种预览环境见 §21.3；后续轻量交付检查补于 §21.5）。

| 名称 | 实际命令 | exit | 秒 |
|---|---|---|---|
| build-before-probe | `cmake --build --preset debug --target cred_workspace_contract_tests --parallel` | 1 | 7.618 |
| build-before-probe-ready | `cmake --build --preset debug --target cred_workspace_contract_tests --parallel` | 1 | 0.958 |
| build-before-probe-includes | `cmake --build --preset debug --target cred_workspace_contract_tests --parallel` | 0 | 3.413 |
| repaint-before | `build/vs/bin/Debug/cred_workspace_contract_tests.exe --r8-repaint-probe` | 0 | 1.519 |
| build-before-probe-size | `cmake --build --preset debug --target cred_workspace_contract_tests --parallel` | 0 | 2.096 |
| repaint-before-scroll | `build/vs/bin/Debug/cred_workspace_contract_tests.exe --r8-repaint-probe` | 0 | 1.004 |
| build-before-probe-final | `cmake --build --preset debug --target cred_workspace_contract_tests --parallel` | 0 | 2.061 |
| repaint-before-final | `build/vs/bin/Debug/cred_workspace_contract_tests.exe --r8-repaint-probe` | 0 | 0.982 |
| build-r8-primary | `cmake --build --preset debug --target cred_ui_tests CredLedger cred_workspace_contract_tests --parallel` | 1 | 1.681 |
| build-r8-primary-ready | `cmake --build --preset debug --target cred_ui_tests CredLedger cred_workspace_contract_tests --parallel` | 1 | 3.774 |
| build-r8-test-extents | `cmake --build --preset debug --target cred_ui_tests CredLedger cred_workspace_contract_tests --parallel` | 0 | 8.48 |
| contract-r8-first | `ctest --preset debug -R "^cred_workspace_contract_tests$" --output-on-failure` | 8 | 2.792 |
| build-r8-help-check | `cmake --build --preset debug --target cred_workspace_contract_tests --parallel` | 0 | 2.446 |
| contract-r8-layout | `ctest --preset debug -R "^cred_workspace_contract_tests$" --output-on-failure` | 8 | 5.02 |
| build-r8-responsive | `cmake --build --preset debug --target cred_ui_tests CredLedger cred_workspace_contract_tests --parallel` | 0 | 5.857 |
| contract-r8-secondary | `ctest --preset debug -R "^cred_workspace_contract_tests$" --output-on-failure` | 0 | 5.987 |
| ui-r8-first | `ctest --preset debug -R "^cred_ui_tests$" --output-on-failure --timeout 90` | 8 | 7.863 |
| build-r8-focus-fix | `cmake --build --preset debug --target cred_ui_tests CredLedger cred_workspace_contract_tests --parallel` | 0 | 6.201 |
| ui-r8-focus-fix | `ctest --preset debug -R "^cred_ui_tests$" --output-on-failure --timeout 90` | 8 | 15.904 |
| build-r8-dpi-scope | `cmake --build --preset debug --target cred_ui_tests CredLedger cred_workspace_contract_tests --parallel` | 0 | 4.912 |
| ui-r8-dpi-scope | `ctest --preset debug -R "^cred_ui_tests$" --output-on-failure --timeout 90` | 8 | 33.961 |
| build-r8-modal-regressions | `cmake --build --preset debug --target cred_ui_tests CredLedger cred_workspace_contract_tests --parallel` | 1 | 6.267 |
| build-r8-modal-ready | `cmake --build --preset debug --target cred_ui_tests CredLedger cred_workspace_contract_tests --parallel` | 0 | 3.505 |
| contract-r8-modal-ready | `ctest --preset debug -R "^cred_workspace_contract_tests$" --output-on-failure --timeout 60` | 8 | 3.286 |
| build-r8-selected-record | `cmake --build --preset debug --target cred_workspace_contract_tests --parallel` | 0 | 2.83 |
| contract-r8-selected-record | `ctest --preset debug -R "^cred_workspace_contract_tests$" --output-on-failure --timeout 60` | 8 | 5.813 |
| repaint-regression-diagnostic | `build/vs/bin/Debug/cred_workspace_contract_tests.exe --r8-repaint-probe` | 0 | 0.691 |
| build-r8-repaint-regions | `cmake --build --preset debug --target cred_ui_tests CredLedger cred_workspace_contract_tests --parallel` | 0 | 3.597 |
| contract-r8-repaint-regions | `ctest --preset debug -R "^cred_workspace_contract_tests$" --output-on-failure --timeout 60` | 8 | 5.931 |
| build-r8-notify-selection | `cmake --build --preset debug --target cred_ui_tests CredLedger cred_workspace_contract_tests --parallel` | 0 | 4.839 |
| contract-r8-notify-selection | `ctest --preset debug -R "^cred_workspace_contract_tests$" --output-on-failure --timeout 60` | 8 | 5.894 |
| repaint-selection-diagnostic | `build/vs/bin/Debug/cred_workspace_contract_tests.exe --r8-repaint-probe` | 0 | 0.581 |
| build-r8-sidebar-wrap | `cmake --build --preset debug --target cred_ui_tests CredLedger cred_workspace_contract_tests --parallel` | 0 | 3.58 |
| contract-r8-sidebar-wrap | `ctest --preset debug -R "^cred_workspace_contract_tests$" --output-on-failure --timeout 60` | 0 | 5.915 |
| ui-r8-responsive | `ctest --preset debug -R "^cred_ui_tests$" --output-on-failure --timeout 90` | 0 | 33.904 |
| build-r8-focused-final | `cmake --build --preset debug --target cred_ui_tests CredLedger cred_workspace_contract_tests cred_edit_commands_tests cred_grant_write_tests cred_git_tests --parallel` | 0 | 9.645 |
| focused-r8-final | `ctest --preset debug -R "^(cred_ui_tests\|cred_ui_locale_tests\|cred_workspace_contract_tests\|cred_edit_commands_tests\|cred_grant_write_tests\|cred_git_tests)$" --output-on-failure --timeout 90` | 8 | 42.734 |
| build-r8-locale-contract | `cmake --build --preset debug --target cred_ui_tests --parallel` | 1 | 1.187 |
| build-r8-locale-ready | `cmake --build --preset debug --target cred_ui_tests --parallel` | 0 | 2.737 |
| locale-r8-corrected | `ctest --preset debug -R "^cred_ui_locale_tests$" --output-on-failure --timeout 90` | 0 | 8.068 |
| previews-r8-zh | `build/vs/bin/Debug/cred_workspace_contract_tests.exe ` | 0 | 6.096 |
| previews-r8-en | `build/vs/bin/Debug/cred_workspace_contract_tests.exe ` | 0 | 5.921 |
| build-r8-preview-final | `cmake --build --preset debug --target cred_ui_tests CredLedger cred_workspace_contract_tests --parallel` | 0 | 4.997 |
| ui-r8-header-final | `ctest --preset debug -R "^cred_ui(_locale)?_tests$" --output-on-failure --timeout 90` | 0 | 40.555 |
| previews-r8-final-zh | `build/vs/bin/Debug/cred_workspace_contract_tests.exe ` | 0 | 6.246 |
| previews-r8-final-en | `build/vs/bin/Debug/cred_workspace_contract_tests.exe ` | 0 | 5.499 |
| guide-r8-delivery | `node scripts/dev/generate-guide.mjs` | 0 | 0.116 |
| structure-r8-delivery | `node scripts/checks/structure-check.mjs` | 0 | 0.246 |
| structure-tests-r8-delivery | `node tests/integration/structure_check_tests.mjs` | 1 | 0.036 |
| build-r8-projection-selection | `cmake --build --preset debug --target cred_ui_tests CredLedger cred_workspace_contract_tests --parallel` | 0 | 5.601 |
| structure-tests-r8-correct-path | `node tests/integration/structure_checks_tests.mjs` | 0 | 0.835 |
| guide-drift-r8-delivery | `node scripts/dev/generate-guide.mjs --check` | 1 | 0.127 |
| ui-r8-projection-selection | `ctest --preset debug -R "^cred_ui_tests$" --output-on-failure --timeout 90` | 0 | 32.312 |
| guide-r8-current-source | `node scripts/dev/generate-guide.mjs` | 0 | 0.117 |
| structure-r8-current-source | `node scripts/checks/structure-check.mjs` | 0 | 0.239 |
| guide-drift-r8-current-source | `node scripts/dev/generate-guide.mjs --check` | 0 | 0.115 |
| no-live-r8-current-source | `powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/verify-repo-no-live-creds.ps1` | 0 | 0.303 |
| preservation-r8-current-source | `node build/opt-02-r8/preservation.cjs` | 0 | 1.331 |
| diff-r8-current-source | `git -c safe.directory=D:/Projects/cred-ledger diff --check` | 0 | 0.059 |

### 21.5 保全与授权备份

本批开工 2732 个文件零缺失、原字节备份零不匹配；33 个基线文件在明确范围内改变，新增 workspace_repaint_tests.cpp；范围外零改写、根项仍 15。scope.json、backup-scope.json 和 preservation-final.json 保留精确路径/摘要。无关经验库、OPT-03 文档原字节未变；.gitconfig 未读、不暂存，build 不入库。

范围审阅为 34 个明确交付文件，使用 git add --pathspec-from-file=build/opt-02-r8/backup-pathspec.nul --pathspec-file-nul（exit=0），不是 add -A。工程索引仅暂存本批对应条目，两个其他会话登记行以 scoped blob 留在工作区；原索引未被覆盖。暂存 paths/check/stat 均 exit=0，无本机配置/真实凭据/构建输出。

远端 http://192.0.2.14:3000/player/cred-ledger.git 的同名分支开工为 fc3ab6e，备份前只读核对一致。命令级作者身份沿用既有 Codex (CredLedgerAI) <codex@localhost>，不修改全局/本地 Git 配置；child hook 仅接收本仓库 safe.directory 的命令环境，原 pre-commit 正常运行，没有 --no-verify。

实施提交 **33901314fafd6bd07720fc19970e3d2a7a13bbea**，分支 **fix/round29-gateway-security-20261115**：正常 commit exit=0（0.750s）、push origin HEAD:refs/heads/fix/round29-gateway-security-20261115 exit=0（1.202s）、ls-remote 核对 exit=0（0.652s），远端 hash 一致。没有 force push、merge、fetch/pull、部署、服务/task/ACL/helper/home 或 provider 操作。备份成功不代表正式验收完成。

仓库检查：首次 structure 0 errors / 59 notes；结构反例使用正确路径后 exit=0（0.835s），无真实凭据检查 exit=0（0.303s），最终源码 guide 生成/structure/guide --check/保全/diff 均 exit=0；最终备份前同组轻量检查分别 0.116s / 0.235s / 0.114s / 1.317s / 0.065s。源统计变化后先重新生成再检查，未缩小扫描范围或固定预算/未知项检查。

本节、清单、STATUS 与离线页作为仅文档交付补记另行正常备份，最终 hash 在会话摘要报告，避免回执自身 hash 循环；不重复无变化产品回归。R8.1–R8.5、R8.7–R8.10 有交付证据，**R8.6 原始用户残影仍开放**。旧 abort/焦点、正式 SkipLive 历史失败与真实桌面/live 边界不因本批通过而关闭。交回设计审阅，不自动启动 OPT-03。

### 21.6 用户收敛验证成本：私人开发的一次双语冒烟

本批收尾时用户明确：原项目曾独立发布，现在仅为私人 Gitea，离发布尚远；快速迭代不应重复双语言和多尺寸测试。该最新要求覆盖早先任务书默认矩阵节奏，前述已执行证据保留，不再追加矩阵/全量或预设发布 gate。

保留现有目标和测试名，将 cred_ui_locale_tests 的命令改为 --bilingual-smoke，并标记 ui-smoke。一次进程检查词汇表和同屏中英文首页/入口、共享 Back、权限标题及设置列表；跳过旧两语言路径重复的 DPI、尺寸与业务全套。原 --locale-en、完整 cred_ui_tests 与 workspace 矩阵保留，供以后明确需要时手动运行。日常纯 UI 的命令为：

```powershell
cmake --build --preset debug --target CredLedger cred_ui_tests --parallel
ctest --preset debug -L ui-smoke --output-on-failure
```

AGENTS 与开发手册同步说明当前私人开发定位；保存、授权或 Git 行为实际变化时才加相应专项。备份是开发备份，不等于发布。

同时完成已发现窄标题的分行修正：共享导航文字绘制增加颜色参数，主标题复用相同中/英文分行与标准 14/12 逻辑像素；52 高分配中文 20、英文剩余行高。初次冒烟构建因缺设置页声明 exit=1，补头文件后受影响构建 exit=0（4.032s），**唯一一次双语冒烟 1/1、exit=0、0.892s**。本次未重跑语言/尺寸/DPI 矩阵；§21.3 的 61 张/语言预览和完整 UI 证据对应该微调前的实施状态，不冒称是此最新标题的再次矩阵验证。窄窗最终实际绘制与实机边界留待明确需要时检查。

本次精确范围在原 34 文件外增加 AGENTS.md（总范围 35）；其他未提交设计和本地配置继续保留。仅补跑生成页/结构/保全等轻量仓库检查，并按原授权做限定范围开发备份；未因私人仓库的旧发布历史要求全量验收。

## 22. R8 交回复核与 OPT-03 接续（2026-11-19）

用户询问进入 OPT-03 以优化逻辑和复用。设计会话阅读 §21、当前 STATUS/AGENTS，核对 `bilingual-r8-fast-smoke.log` 的单次 1/1 历史结果和本地 HEAD `271a769`。本次未重新运行 UI、矩阵或实机检查，未访问备份远端；不把原始残影未复现和历史 abort/焦点写成已修复。

当前 Native 的 execute_configured_http 仍在 core 内直接调用 CredFolderRepository、UTC 与 grants 加载，原 create_request_id 仍位于 try 外；OPT-03 的显式依赖/单流程提取具有实际落点。已更新 [OPT-03 v3](../design/engineering/CRED-OPT-03-ARCHITECTURE-AND-NATIVE-PLAN.md)：接受 R8 实际基线与未提交设计，A 记录含 JSONL/共享 UI 的架构事实，B 只提取 Native 应用流程；保留读取/授权/审计/流式顺序，GUI 不再改版。

接续判断：R8 已交回；开放 UI 问题与该 Native 范围没有已证明的阻塞关系，允许串行进入 OPT-03，不以循环 UI 测试作为先决条件。它们继续由 OPT-02 跟踪，发现实际共享依赖时再按证据处理。测试改为受影响 Debug 请求/权限边界回归及 GUI 重链接后一次 ui-smoke，删除旧默认双配置全量/SkipLive要求；个人 Gitea 正常开发备份沿用授权。

本次只更新任务书/导航/状态，不实现 OPT-03、不提交或推送。下一交接为 OPT-03 P0–P4 共 20 项，回执由执行时另建并登记；不自动扩大为 Broker/Node 或 UI 全仓重构。

文档检查：guide 生成首次 exit=1（沙箱 EPERM），工具批准后同命令 exit=0；structure exit=0（0 errors / 59 notes），guide --check 和 docs diff --check 均 exit=0。根项 15，既有 .gitconfig 保留且未读取。此处仅文档验证，不代表 OPT-03 产品回归已运行。
