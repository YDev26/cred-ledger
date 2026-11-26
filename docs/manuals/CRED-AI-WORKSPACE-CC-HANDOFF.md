# CC 接续任务单：原生 AI 开发空间实机验证

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 文件版号：v1 · 日期：2026-11-25 · 状态：源码实现及合成检查完成，实机与新安装包待验证 · 读者：接续开发的 Claude Code（CC）、Codex 和维护者。来源：[当前状态](../log/STATUS.md)、[桌面规范 §9](../design/engineering/CRED-AI-DESKTOP-PROVISIONING.md#9-原生配置模块与双开关2026-11-25)。本单不把旧机器或旧安装包的 PASS 当作当前结果，也不授予对任意真实账号、ACL、服务或提供方的操作权限。

## 1. 目标与当前交付

用户要求与本地 API 中转一样，在程序内新建、保存和管理开发空间；分别通过两个胶囊控制 VS Code 窗口与 ACL 账号。新用户不必让 AI 写配置、生成内部 ID 或输入 PowerShell 命令。现已实现程序内配置、标准账号与凭据准备、受管登录、窗口启动／正常关闭、状态查询和默认开窗后创建快捷方式。

当前只完成 Debug 构建与合成检查，**尚未执行本版真实账号创建、ACL 应用、登录注销、实际 VS Code 或新版安装器验证**。本单优先于 [旧编译任务单](CRED-INNO-COMPILE-HANDOFF.md) 中 2026-11-24 的 .5 载荷路径；不要复制旧 `build` 或安装器当作新交付。

已知范围：账号 ON 是真实独立 LSA 登录令牌，与管理者共享交互桌面，不是另一个 RDP／控制台桌面。账号 OFF 只处理已核验的受管登录；遇到其他未受管登录应显示未知并拒绝接管。`Prompt` 模式不能使用后台账号胶囊。已应用配置的运行字段及快捷方式选项暂只读；异常退出中的 Apply 可能需要按回执恢复关联。产品约30,131物理行，尚未达到一万行目标。

## 2. 拉取与恢复开发环境

仓库：`http://192.0.2.14:3000/player/cred-ledger`，分支 `main`。需要能访问私人服务器的网络和账号。原开发机仓库为 `D:\Projects\cred-ledger`；此前接续机为 `D:\Projects\DeployTest\cred-ledger`，二者仅是位置示例，不是产品默认路径。

已有检出先确认本地改动；有改动时先保存独立提交或备份，不用 reset/clean 覆盖。工作区干净时执行：

```powershell
git status --short
git fetch origin
git switch main
git pull --ff-only origin main
git rev-parse HEAD
git status --short
```

新机器也可 `git clone http://192.0.2.14:3000/player/cred-ledger.git`。认证使用本机现有凭据机制，不把密码或 token 拼进 URL／命令／文档。若 Git 报目录拥有者不匹配，先核对检出目录的归属；不要添加 `safe.directory=*`。

从仓根阅读 `AGENTS.md → docs/README.zh-CN.md → docs/log/STATUS.md → 本单 → 桌面规范§9`。实现索引为 `src/pipeline/L3_6-Isolation/INDEX_3.md`，数据与CLI规则见 [JSONL 契约参考](CRED-JSONL-CONTRACT-REFERENCE.md)。开始工作时记录本机实际完整 HEAD；最终推送确认信息由发起会话交付，文档不预填尚未存在的 commit SHA。

Git 同步源码、文档、模板和测试；不传输被忽略的 `build`、本地 `.gitconfig`、stash、真实凭证、已安装程序、Windows 账号、SID、ACL或快捷方式。第二台机器必须重新构建，并在当地明确选择工作区；不要直接复制旧机器已应用的 manager 清单或含绝对路径的配置冒充本机部署。

## 3. 本机构建与合成基线

需要 Windows x64、VS2022 C++工具、Windows SDK、CMake和Node。CMake不在PATH时，仓内BAT会通过vswhere查找，不要求复制原机器的VS绝对路径。

```powershell
scripts\build\build.bat Debug
```

若 CMake／CTest 已在PATH，可缩小构建与检查范围：

```powershell
cmake --preset vs2022-x64
cmake --build --preset debug --target CredLedger cred cred_workspace_contract_tests cred_desktop_account_tests cred_workspace_native_tests cred_ui_tests --parallel
ctest --preset debug -R '^(cred_ai_workspace_module|cred_desktop_account_tests|cred_workspace_native|cred_managed_workspace|workspace_runtime_tests|cred_desktop_account_cli_tests|cred_editor_pipeline_tests)$' --output-on-failure
ctest --preset debug -L ui-smoke --output-on-failure
powershell -NoProfile -ExecutionPolicy Bypass -File tests/integration/isolation_plan_tests.ps1
node scripts/dev/generate-guide.mjs --check
node scripts/checks/structure-check.mjs
```

每个阶段检查退出码，失败即停并记录；不能用后一个命令成功覆盖前一个失败。构建输出必须同时含 `build/vs/bin/Debug/CredLedger.exe`、`cred.exe`、`CredWorkspaceHost.exe`。运行主程序不需要管理员身份；只有明确应用系统配置才由程序请求UAC。

本版发起机已有证据：模块16项、账号／引用34项、原生宿主15项、双状态适配9项、旧运行时32项、账号CLI24项、Plan／确认守卫21项、双语1/1和共享导航回归通过。接续机需要记录自己的结果。此前一次错误的合成测试参数触发PowerShell `0xe0434352` 弹窗，已修正；若再现，记录精确命令和事件信息，不归因于用户点击，也不反复重跑无变化命令。

### PowerShell 7 宿主下的模块路径诊断

2026-11-25接续机确认一种环境差异：从PowerShell 7启动原生CTest／Node时，子进程中的Windows PowerShell 5.1可能继承7版的`PSModulePath`并加载不兼容模块。本机首轮表现为运行时返回`runtime_unavailable`（内部缺少`Get-FileHash`），账号helper在`store-0`报`CommandNotFoundException`（缺少`ConvertTo-SecureString`）；相同脚本直接从PowerShell启动时通过。该现象与历史未定根因的helper失败分别记录，不据此追认历史根因。

先检查实际加载模块的路径和版本，不输出凭据或完整环境。若确认同一问题，可在独立验证进程中仅为本次CTest指定系统Windows PowerShell模块目录；不修改用户／系统环境或安装模块。以下示例要求CTest已在PATH，未在PATH时使用vswhere发现的同目录程序：

```powershell
$previousModulePath = $env:PSModulePath
try {
    $env:PSModulePath = Join-Path $env:SystemRoot 'System32\WindowsPowerShell\v1.0\Modules'
    ctest --preset debug -R '^(workspace_runtime_tests|cred_desktop_account_cli_tests)$' --output-on-failure
    if ($LASTEXITCODE -ne 0) { throw 'Focused verification failed' }
} finally {
    $env:PSModulePath = $previousModulePath
}
```

本机采用上述进程级环境后两项分别32／24检查通过；这只说明本机构建与合成入口通过，不代替实际GUI启动、账号／ACL或安装器验收。完整命令、首次失败及后续结果见[接续机回执](../log/STRUCTURE-EXECUTION-RECEIPT.md#2026-11-25-接续机debug构建与合成验收)。

## 4. 实机准备与操作范围

先由用户确认专用测试根、拟创建的标准账号及可改动的测试凭证夹。现有AGENTS限制真实账号／ACL等操作，**本次拉取和源码推送不等于批准CC直接改真实部署**。未得到对应测试范围的授权时，完成构建／合成检查，交付明确的待执行范围；不要自行放宽权限。

使用专用本机测试项目与虚构凭证，和真实项目、已安装用户配置、旧4010部署分开。已有本地中转配置应明确指向该测试凭证夹，路由主体与所选AI身份一致；检查需要Node和VS Code确实存在。编辑器位于另一用户不可访问的个人目录时属于待解决部署前置条件，不要递归放开该用户目录ACL。测试双开关不要求调用真实提供方；提供方闭环需要另外明确允许的凭证、路由和调用范围。

记录测试前账号是否存在、管理者SID、测试根原ACL和预期修改范围。不要在回执输出账号密码、token、真实凭证JSONL或完整环境变量。账号密码由程序生成和保存；用户不需要在终端填密码。第一次新建保留默认“创建账号”和“创建桌面快捷方式”，为测试使用独立账号名称。

## 5. GUI 实测顺序与判据

从 `build/vs/bin/Debug/CredLedger.exe` 的首页“ACL 安全 AI 开发空间”进入。下面每项都记录实际结果，不能用模拟界面或脚本替身代替。

| 步骤 | 操作 | 必须看到的结果 |
|---|---|---|
| 保存 | 新建名称、项目、编辑器、中转、路由、客户端和模型；保存后重开页面 | 配置仍在列表，内部ID自动生成；没有账号／ACL副作用 |
| 预览 | 点击预览系统配置 | 显示实际账号、拟创建引用、凭证夹、资料路径及密码准备方式；错误可返回修改，不直接应用 |
| 取消 | 第一次应用时取消UAC或原生确认 | 不显示已应用；未进入修改阶段的账号／ACL保持原状 |
| 应用 | 重新预览并确认UAC及原生框 | 建立标准账号和Users组归属、账号记录及凭据、ACL与资料；仅实际applied结果显示成功；此时不自动打开VS Code、不提前创建快捷方式 |
| 账号ON | 单独开启ACL账号 | 真实受管登录建立，VS Code保持OFF；管理者会话仍正常 |
| 窗口ON | 开启VS Code | 对应账号／profile窗口打开，正常场景置前，两个胶囊ON；按选项创建快捷方式且重复点击不重复实例 |
| 窗口X | 在VS Code点X | 状态观察后窗口OFF、账号仍ON |
| 保存取消 | 有未保存内容时关闭窗口或关闭账号，在编辑器中取消保存提示 | 窗口与账号按实际状态保持，不能强杀或提前显示OFF |
| 账号OFF | 允许保存并关闭账号 | 受管登录的窗口正常关闭，确认登录释放后账号OFF；Windows账号、ACL、资料和快捷方式保留 |
| 多配置 | 同账号不同项目配置；一项开窗后检查另一项账号状态，再关闭账号 | 共享账号状态一致，确认列出影响范围，全部受管窗口联动；不能波及管理者或其他账号 |
| 重开管理器 | 保持受管会话时关闭／再开CredLedger | 管理器退出不杀会话；返回后根据真实状态观察，未知不能伪装OFF |
| 主机重启 | 保存工作后按用户安排重启，再启动管理器 | 不把过期PID／LUID当存活；准确重新确认状态，不重放Apply或重复创建账号 |
| 隔离 | 在已授权的测试账号中访问专用测试项目和专用受保护凭证夹 | 项目可访问，凭证夹按设计拒绝读取；管理者仍可管理。只验证所选范围，不宣称全盘隔离 |
| 异常对象 | 存在未受管的同账号编辑器／无法核验的会话 | 显示未知并拒绝接管或注销；不得为通过测试强行结束既有进程 |

窗口前台激活受Windows策略影响，记录 `focus_state`，不要仅凭发出请求写“已置前”。共享账号测试若遇到现有 `profile_exists`／`shortcut_exists` 等冲突，应记录阻塞并按真实源码改进，不覆盖旧profile或删除旧快捷方式过关。运行字段更新、删除配置与系统卸载不是同一件事。

## 6. 失败、恢复与交回证据

Apply不是事务。失败时立即保留 `code/stage/created_objects/changed_objects/receipt/acl_backup` 和关联配置ID；先确认已完成到哪一步，再制定恢复方案。不要直接删除账号、重复Apply、批量恢复SDDL或修改manager文件。进程意外退出后成功结果可能尚未关联配置；查计划旁的 `.apply-<id>.json` 回执及受保护管理清单，不手改状态为applied。

接续回执更新 `docs/log/STATUS.md` 与同一 `docs/log/STRUCTURE-EXECUTION-RECEIPT.md`，至少包含：

- 设备标识、Windows／工具版本、完整源码HEAD；本机绝对测试根可保留在本机，仓内使用脱敏相对说明。
- 实际命令、退出码、测试项PASS／FAIL／未运行；真实GUI与合成结果分列。
- 账号对象、受管登录、窗口、ACL、快捷方式、重启恢复分别记录，不以“全部正常”代替。
- 失败错误码、阶段、脱敏截图与日志位置；保留首次失败和修改原因。
- 修改的产品／文档文件、完整产品行数；是否生成新安装器、是否仅提交源码。

修改后先跑受影响专项，更新索引和规范，再生成指南并检查：

```powershell
node scripts/dev/generate-guide.mjs
node scripts/dev/generate-guide.mjs --check
node scripts/checks/structure-check.mjs
git diff --check
```

源码通过当前授权范围的检查后，仅显式暂存审阅文件，提交并正常推送私人Gitea；不提交build、秘密、真实运行配置、本地.gitconfig或账号资料，不force-push。发现远端前进先fetch和保留本地工作，不覆盖。回交commit SHA与远端核对结果。

## 7. 新版安装器接续

本轮源码推送不会更新旧 .5 安装器，也不会把原机器build复制过去。需要打包时，从最终验收的源码重新构建Release并用新的空载荷目录执行CMake install；包含三个EXE及同版脚本。详细编译路线见[更新后的Inno任务单](CRED-INNO-COMPILE-HANDOFF.md#2026-11-25-当前接续原生-ai-开发空间版本)。旧 .5 的文件名／版本不得用来冒充双开关版本；新版本号、Inno元数据、附件名和下载说明应一致更新。

本次用户要求的是源码／文档更新后推送。安装器发布、安装／卸载和真实系统测试按接续时明确的范围执行；先准备可审阅产物，不因旧任务曾授权发布就默认发布新安装器。
