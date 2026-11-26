# ROUND-22 回执 · 资源、权限工具、Gateway 控制与 UI 模块化

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

> 日期：2026-11-15 ｜ 执行：CodexGPT ｜ 测试：虚构 demo / 合成数据

结果：**PARTIAL**（本次阶段通过；ROUND-22 整张工作单未全部完成）。

完成项：

- UI 盘点表、职责层级、文字线框与分阶段计划。主 UI 只承载凭证管理；Git Helper、Gateway、权限管理为附属工具。
- AI 启动器：seclogon 失败可见弹窗/日志，检查早于身份密码读取；全部异常使用固定脱敏错误文案，不输出原始身份/配置/异常。日志目录不可写时回退 TEMP。
- Gateway 启动交付：预装的交互式 维护者 计划任务、前台 Node runner、最长约 10 秒等待、loopback 监听进程核对；任务缺失/超时/冲突明确失败。任务安装不启动进程、不保存密码、不覆盖现有任务；没有实际安装/启动/停止任何 live 任务。
- 详情官网/资源：使用明确存储的 `url` / network URL；尊重秘密与隐藏契约、拒绝非 HTTP(S)/无效/带用户信息 URL、去重；多个资源让用户选择。
- 编辑秘密：每个秘密字段有确认粘贴按钮，确认后才读剪贴板，继续掩码，保存才追加修订；取消/空/不可读/过长不会替换旧输入。补齐 Tab、Esc、Enter。
- Service API：校验错误与成功内联显示，保留输入；验证 OpenAI 预设；Tab/Esc/Enter。
- 权限管理附属窗口：客户端/服务/凭证/可读动作/模型限制/到期/状态；72 小时到期提醒与每分钟状态更新。现有绑定规划签发，期限不超过绑定；禁止重复有效权限。人工续期生成相同权限的新 grant，保留旧 grant；逐 grant 确认撤销；查看签发/撤销事件元数据。
- 权限写入复用专用 writer、锁与尾事件 CAS。签发确认后重查绑定/资源，变更则拒绝；续期严格匹配当前规划，不扩大动作/模型/资源限制；不签发 AI 读取秘密或修改资源。缺配置/文件损坏/冲突有可读反馈。
- HTTP 凭证关联整合进权限窗口；原绑定“更多”动作进入该工具。仍通过 append_update 保存，关联后引导人工签发 grant。
- Gateway 附属窗口：选择已有配置、路由字段投影、异步任务状态、启动/确认停止、端口冲突与失败提示、自动触发状态、日志诊断入口。只控制 action 精确匹配 runner/配置的任务，监听匹配 Node 脚本及所选配置。状态适配器只返回固定代码/布尔/数字；不显示 placeholder、上游认证或原始日志。
- Folder 命令与敏感动作拆入 Controller，控件布局拆入 ViewLayout，私有状态接口 ViewState；公开 API 不变。
- 用户手册、开发手册、4b-lite 使用说明与 UI 设计同步更新。

未完成项：

- Gateway 无 JSON 路由编辑、首次配置向导、真实 route/grant 健康探测、托盘联动。当前只选择已有 JSON 并显示元数据/控制受管任务，不写配置。
- 权限模型限制编辑、通用人工主体签发、完整请求审计查看器；当前展示所有已存在 grants，从有效 AI 绑定签发使用类权限，审计限所选 grant 事件元数据。
- 全部旧对话框的视觉、多屏/DPI/键盘统一，以及更细的视图组件提取。
- P1/P2：opencode、审计查看器、原生 AI 端点、TOTP、加密/服务化/同步等，仅在计划中列明。

UI 盘点/设计稿路径：

```text
D:\Projects\cred-ledger\docs\CRED-ROUND-22-UI-PLAN.md
```

代码重构范围：

原 `CredFolderDialogs.cpp` 拆为 `CredRecordDialog.cpp`、`CredHistoryDialog.cpp`、`CredRawDialog.cpp`、`CredNetworkDialog.cpp`、`CredAiHttpDialog.cpp`、`CredServiceApiDialog.cpp`；`UiDialogSupport.h` 复用公共导入。公开函数仍在 `CredFolderDialogs.h`，各窗口的状态/消息处理仍局部持有。CMake 显式列出六个实现；没有 legacy 清理。功能与拆分分别构建/测试，尚未 Git 提交（按 4b-lite 边界由 维护者 执行）。

`CredFolderUi.cpp` 从约 1500 行降到约 1100 行；`CredFolderController.cpp` 约 370 行，`CredFolderViewLayout.cpp` 约 50 行，`CredFolderViewState.h` 为私有接口。`cred::ui::folder` 内部命名空间分离协作模块。新增权限/Gateway 各自独立实现，不并入旧巨型 dialog 文件。

测试与构建：

- `cmake -S . -B build/vs -G "Visual Studio 17 2022" -A x64` 成功；该目录在当前 checkout 原先不存在。
- `cmake --build build/vs --config Debug --parallel 4` 成功。
- `ctest --test-dir build/vs -C Debug --output-on-failure --timeout 45`：18/18 PASS（功能阶段与模块拆分后分别验证）。
- `powershell -NoProfile -ExecutionPolicy Bypass -File tests/ai_session_tests.ps1`：PASS。模拟服务停止、任务缺失、启动失败、成功启动、已运行、端口冲突；全部 4b-lite PowerShell 脚本解析通过。
- `powershell -NoProfile -ExecutionPolicy Bypass -File tests/gateway_control_tests.ps1`：PASS。模拟任务缺失/action 不匹配、受管启动/停止、端口冲突、配置解析错误脱敏；另验证监听必须匹配所选配置路径。不访问真实任务/端口。
- UI regression：虚构 clipboard 确认/取消、掩码、资源按钮、空集合、API 内联错误与预设、编辑器秘密粘贴按钮，以及原有网络/导航/布局/掩码测试。
- 新增权限 UI 回归：取消签发、签发、防重复、取消续期、新 grant 续期、仅撤销选中项、模拟并发写入 CAS 拒绝、损坏 grants 禁止写入；使用复制的 demo 临时目录。Gateway UI 使用虚构配置，验证路由投影、不显示秘密、拒绝非 loopback 配置、验证前禁用任务控制。
- 本机 demo 渲染材料：忽略目录 `build/round22-editor.bmp`、`build/round22-resources.bmp`、`build/round22-permissions.bmp`、`build/round22-gateway.bmp`；已检查编辑器底栏、掩码/粘贴，以及两项附属工具布局。
- `git diff --check` 通过。

风险/未决：

- 没有读取/修改 live `D:\Backup\creds`，没有改 ACL、真实 gateway 配置、真实 grants 或 4b-lite 隔离。
- 当前只读检查 seclogon 为 Running；没有设置 Automatic。任务安装/故障弹窗的真实桌面验收仍需 维护者；模拟测试不代替真实验收。
- 启动器的监听核对确认预期 Node 脚本进程，不代表 route/grant 请求可用。任务日志仅固定状态/退出码；完整配置诊断由 维护者 执行。
- 计划任务使用 维护者 交互式令牌，维护者 注销时不可用；此原型并非服务化 4b。
- UI 的签发人字段是审计标识，不是 Windows 身份认证，也不是额外隔离边界；应核对其与机构配置一致。当前规划器未输出模型约束时明确显示“未限制”，不推断为某个模型。
- Gateway 真实任务启动/停止、父进程退出存活、真实浏览器动作均未验收。代码和模拟测试通过不代替 维护者 的部署验收；没有运行真实任务控制适配器读取 live 配置。
- 功能与重构按阶段验证，但尚未拆成 Git 提交；最终 Git 提交/推送由 维护者 执行。

secret：未包含。

## 维护者 验收（2026-11-15）

- `build/vs` Debug 重新构建成功；CTest **18/18 PASS**；
- `tests/ai_session_tests.ps1`、`tests/gateway_control_tests.ps1` 均 PASS；
- 代码已提交并推送：`b70fb45 Implement ROUND-22 permission, gateway, and UI modules`；
- 已安装 `CredLedger-Gateway` 计划任务（维护者 交互式令牌，不保存密码，不自动触发）；
- 用 `Start-AiSession.ps1 -Auto` 实测：任务启动 gateway，`127.0.0.1:4010` 由 `node.exe ... cred-gateway.mjs --config D:\secure\cred-gateway.json` 监听；
- `codex exec "say ok"` 成功；audit `2026-11-15T06:55:17Z` codex 200（136684 bytes）；
- 任务日志：`D:\secure\gateway-task.log`；停止当前手动 gateway 后，任务路径可用；
- 仍为 PARTIAL：Gateway 配置编辑/向导/真实健康探测/托盘、权限模型编辑/通用人工签发/完整审计、旧窗口视觉/DPI、P1/P2 未做；
- 计划任务依赖 维护者 交互式登录，注销后不可用，不是 4b 服务化。
