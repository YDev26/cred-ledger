# ROUND-29 持续完善回执

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

日期：2026-11-16；起点：`8649f36`（UX-G），更早 维护者 已推送 `4368d35`。
用户授权在无需其输入时继续完成剩余 Codex 项目；P3 Presets 留 CC，真实桌面/live 验收留 维护者。

## UX-H

- 共享危险按钮样式接入权限撤销、Gateway/原生停止、配置路由删除；高对比度按钮采用系统颜色，始终保留动作文字。
- 统一 UI 警告确认默认选择取消，不减少已有确认或二次确认，不改变授权 evaluator。
- 模态框声明主操作 ID；修正 owner-draw 在默认按钮切换时退回原生样式的问题。
- 模态关闭恢复原启动控件焦点，并保留进入前 owner 的启用状态；长表单继续使用现有逻辑单位滚动容器。
- 新增 `tests/ui_support_tests.cpp`：通过实际模态消息循环投递 Tab/Enter/Esc，验证 300px 高窗口的焦点滚入、只触发主操作、不触发危险动作、退出恢复焦点和危险样式。原授权取消/确认/CAS 等测试继续通过。
- Debug 构建及 `cred_ui_tests` PASS。真实鼠标、系统对比度、多屏/DPI、屏幕阅读器仍待 维护者；完整动态 DPI 仍属 T6。

后续批次在本文继续记录；不将尚未实现项目标为完成。

## A1 / D2 / P2-5

- native 请求通过 Repository/Result 每次加载当前目录；HTTP 返回/原鉴权与审计仍使用原语义。没有移动或弱化每请求检查。
- D2 明确保留旧 bool/string writer、transport 和配置兼容接口，新服务用 Result，按职责渐进迁移，不批量重写。
- 增加 `ScopedLogTimer` 并接入应用窗口启动/运行、Repository 加载、普通行追加、native 请求；只记录限定元数据与单调时钟毫秒，沿用现有日志清洗/轮转，析构不抛异常。
- Debug 构建与 foundation/native 合成测试 PASS；真实 endpoint E2E 仍待 维护者。

## UX-I

- 进程启动语言：`CRED_UI_LANG=en` / `en-US` / `English`；默认/未知值回落中文，不新增用户配置写入。
- `UiLocaleCatalog.inc` 收录 536 条固定 UI 文字；显式包裹固定字面文本，覆盖 shell、工具、记录编辑、权限、Gateway、审计、网络和确认/状态信息。不会对任意用户内容做字符串替换；目录自带标签、用户内容、ID、核心诊断与 Windows 系统对话框保持原来源语言。
- 帮助摘要保持操作 ID，英文映射 action/resource/operation 文案；中文版现有控件 ID 与确认流程不变。
- 新增独立 `cred_ui_locale_tests`（英文环境），检查全目录非空英文、ID 不变、英文授权摘要与实际 shell action。中文 UI 回归继续通过；CTest 从 21 项变为 22 项。
- 增加英文用户入门文档并与中文手册互链。真实英文布局、长文案及屏幕阅读器仍待 维护者。

## P2-1 / P2-2 / P2-4

- `PageLayer` 在创建新页成功后才释放旧页；创建失败保留原页。`ToolLayer` 接入全部 `RunModal` 工具，统一嵌套层、owner 启用状态和焦点恢复。
- `ChangeBus` 仅发布 Folder/Audit 两种失效信号，不携带路径、记录或秘密。原子 generation 合并突发通知；成功普通行/审计追加后发布，持写锁时不执行订阅者。UI 显式分发、弱引用订阅释放、回调异常隔离。它不替代权威审计，也不观察其他进程的文件写入；外部写入仍需手动刷新。
- 目录打开/刷新、审计筛选/分页改用独立读任务；工作线程只持有复制的输入和 mailbox，不持有 HWND/view 指针。每槽一个 worker，取消后仍占槽直到 worker 结束；关闭页面只取消，不 join；最终进程退出 drain，避免日志/core 析构竞态。
- 保留旧目录快照直到读取成功；读取失败显示状态并保留旧页。模态工具期间延后应用目录结果，刷新时暂停记录写按钮；所有写入仍由既有锁/CAS 串行保护。审计读取时禁用导出，连续筛选丢弃旧结果再应用最新条件。
- `p2_ui_tests.cpp` 覆盖突发事件/退订/异常、取消/重复任务/晚到结果、页面创建失败、嵌套 owner 状态、真实合成 writer→视图刷新、失败保留和销毁中读取。既有审计测试改为有截止时间的消息泵等待，避免假定同步返回。
- Debug 构建及中文/英文 UI 回归 2/2 PASS；所有测试只使用仓库示例副本/临时目录。真实大目录响应、多屏/桌面操作仍待 维护者。

## P2-3

- 普通记录 Edit 接入 `EditCommands`（Result 服务）；成功写入才记录会话撤销，最多 20 条，关闭/切换工作区即释放。历史只持目录/集合/key/revision/字段名引用，不缓存旧 JSON 或秘密。
- 更多菜单新增“撤销元数据编辑”，列出集合、记录及字段并确认；取消不写。支持 `name/note/tags/category` 且必须不属于 secret/readonly/key/envelope；混合编辑也只撤销这些元数据，保留最新 secret/state/授权配置。
- 执行时持原 writer lock，重新加载 Repository/契约，检查 read-only、secret policy、key/envelope 映射、当前 expected revision 和唯一历史来源；追加 update 新 rev，不删除历史、不回退 rev。连续本地撤销仅对直接前继命令重定 revision；外部改写/轮换/删除会拒绝覆盖。
- grants/授权签发撤销、秘密复制/显示、外部网络、增加/删除/恢复不进入此撤销历史；不提供 redo。支持范围明确写入中英文手册，不将凭证复活或权限恢复包装成普通 Undo。
- 新增 `cred_edit_commands_tests`：追加/连续撤销、缺失/null、秘密保留、并发冲突、失败不入栈、只读/grants、契约变秘密、20 条上限、既有独占文件写锁和成功/失败事件通知。UI 合成测试验证取消/确认/刷新与保留快照。CTest 共 23 项。
- 补充全进程最多 4 个读 worker，销毁/取消页面不提前释放执行中的预算；最终退出等待已启动读取完成。原生 MessageBox 禁用当前页面时也延后 shell 换页，避免销毁仍在执行确认回调的页面。

## 本批最终验证

- Debug 构建 PASS；CTest **23/23 PASS**（包含中文/英文 UI、编辑命令、native、Node Gateway/adapter 等）。
- `acceptance.ps1 -SkipBuild -SkipLive -BuildDir build/vs` PASS，合成 broker 允许/拒绝/吊销/审计、示例夹校验及 GUI startup smoke 通过；不等于真实桌面验收。
- `verify-repo-no-live-creds.ps1 -Repo .` PASS；`git diff --check` PASS。
- 审计 symlink fixture 仍因 Windows 权限 SKIP；没有修改 ACL。验收脚本首次因 PATH 缺 CTest 停止，仅在命令进程 PATH 中加入 VS 自带 CMake 后重跑通过（脚本用进程级 ExecutionPolicy Bypass），没有持久修改系统配置。
- 未 push、未修改 credential helper/实际 ACL、未改 live 凭证/grants/config/audit、未合并 main。P3 留 CC/Player，真实托盘/任务/home/客户端 E2E/live/多屏/DPI 仍归 维护者；T1–T6 保留 roadmap 的延后状态。

## 本地提交清单

远端起点仍为 维护者 已推送的 `4368d35`。以下均为本地提交，由 Player/CC 负责后续推送：

| Commit | 交付 |
| --- | --- |
| `8649f36` | UX-G 四层权限说明/草案摘要/帮助（此前已单独回执） |
| `4dfb00a` | UX-H 危险动作与模态键盘/焦点 |
| `01b6b0f` | A1 native Repository、D2 兼容边界、P2-5 耗时日志 |
| `0a778e8` | UX-I 固定 UI 英文词汇与中英文说明 |
| `5a2647e` | P2-1/2/4 页面与工具层、失效事件、后台目录/审计读取 |
| `19207bc` | P2-3 元数据编辑命令/追加撤销、后台并发与原生确认换页保护 |

本回执收口提交仅补文档，不修改已验证代码。最终代码基线为 `19207bc`。

## 改动文件（远端基线至最终代码基线）

可复核命令：`git diff --name-only 4368d35 19207bc`。

```text
CMakeLists.txt
CredLedger/src/AiAccessTray.cpp
CredLedger/src/AppActions.cpp
CredLedger/src/AppWindow.cpp
CredLedger/src/CredAiHttpDialog.cpp
CredLedger/src/CredAuditDialog.cpp
CredLedger/src/CredFolderCommands.h
CredLedger/src/CredFolderController.cpp
CredLedger/src/CredFolderLayout.cpp
CredLedger/src/CredFolderPicker.cpp
CredLedger/src/CredFolderUi.cpp
CredLedger/src/CredFolderViewState.h
CredLedger/src/CredGatewayDialog.cpp
CredLedger/src/CredGatewayEditor.cpp
CredLedger/src/CredHistoryDialog.cpp
CredLedger/src/CredNetworkDialog.cpp
CredLedger/src/CredPermissionDialog.cpp
CredLedger/src/CredPermissionDuration.h
CredLedger/src/CredPermissionForms.cpp
CredLedger/src/CredPermissionHelp.cpp
CredLedger/src/CredPermissionHelp.h
CredLedger/src/CredRawDialog.cpp
CredLedger/src/CredRecordDialog.cpp
CredLedger/src/CredServiceApiDialog.cpp
CredLedger/src/GatewayController.cpp
CredLedger/src/GitHelperUi.cpp
CredLedger/src/UiControls.cpp
CredLedger/src/UiControls.h
CredLedger/src/UiFilePicker.cpp
CredLedger/src/UiLayers.h
CredLedger/src/UiLocale.cpp
CredLedger/src/UiLocale.h
CredLedger/src/UiLocaleCatalog.inc
CredLedger/src/UiModal.cpp
CredLedger/src/UiReadTask.h
CredLedger/src/UiTheme.cpp
CredLedger/src/UiTheme.h
CredLedger/src/WelcomeUi.cpp
CredLedger/src/cred/CredEditCommands.cpp
CredLedger/src/cred/CredEditCommands.h
CredLedger/src/cred/CredEvents.h
CredLedger/src/cred/CredFolderAudit.cpp
CredLedger/src/cred/CredFolderModel.cpp
CredLedger/src/cred/CredFolderRepository.cpp
CredLedger/src/cred/CredLog.cpp
CredLedger/src/cred/CredLog.h
CredLedger/src/cred/CredNativeRequest.cpp
CredLedger/src/main.cpp
docs/CRED-DESIGN-GAPS.md
docs/CRED-ROADMAP-REMAINING-2026-11-16.md
docs/CRED-ROUND-29-CONTINUE-RECEIPT.md
docs/CRED-ROUND-29-UX-G-RECEIPT.md
docs/CRED-USER-MANUAL.md
docs/CRED-USER-QUICKSTART.en.md
docs/CRED-UX-BACKLOG.md
tests/UiTestWait.h
tests/cred_edit_commands_tests.cpp
tests/cred_foundation_tests.cpp
tests/cred_ui_tests.cpp
tests/p2_ui_tests.cpp
tests/round23_tests.cpp
tests/round29_tests.cpp
tests/ui_support_tests.cpp
```

## CC 补记（2026-11-16）

- Codex 的 5 个本地提交已由 Player/CC 推送：`4dfb00a`、`01b6b0f`、`0a778e8`、`5a2647e`、`19207bc`、`794afa0`；远程 HEAD 与本地一致。
- 复核：Debug 构建 PASS、CTest **23/23**、`acceptance.ps1 -SkipLive` PASS、`verify-repo-no-live-creds.ps1` PASS；审计 symlink 子用例仍 SKIP。
- P3-1 CMake Presets 已完成：`vs2022-x64` / `debug` / `release`；Debug 23/23、Release 构建 PASS。P3-2 CI 无 runner、P3-3 sccache 未安装，继续延后。
- Codex 范围内清单已收口；真实桌面/托盘/任务、opencode home/live、Codex/BeeAPI/native E2E、live 凭证/ACL/审计仍待 维护者，T1–T6 保持延后。

## 维护者 验收包（CC 补记）

- 新增 `docs/CRED-PLAYER-ACCEPTANCE-2026-11-16.md` 与 `scripts/player-acceptance.ps1`。
- 默认只做只读预检：账号/分支/二进制/seclogon/gateway task/4010 listener/live 路径 ACL 元数据/桌面快捷方式；不读 secret、不启动 AI、不发模型请求。
- `-RunLiveAcceptance` 仅在 维护者 显式选择时调用 `acceptance.ps1` live 模式。
- 本批不执行 Gate A–G；真实托盘/任务、opencode home、Codex/BeeAPI/native E2E、live ACL/审计仍待 维护者。
