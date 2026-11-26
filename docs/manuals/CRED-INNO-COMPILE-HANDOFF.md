# ClaudeCode任务单：编译Windows安装包

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

## 2026-11-26 01:30 CST 当前本机.8修复包

`.8`修复普通导航还原最大化，以及共享滚动预擦除导致的闪白。Release正式SkipLive验收退出0、CTest58/58；新增窗口检查、179项滚动检查及34帧零差异通过，实际连续滚动与安装仍由用户复测。

- 安装器：`build/prerelease-20261126-8/packages/CredLedger-0.0.0-dev.20261126.8-windows-x64-setup.exe`，25,837,494字节，SHA256 `4831D105D3F27796997927D25EAE42075B74A20B8B9DF3A8304E78011E6A362D`。
- 便携ZIP：同目录`CredLedger-0.0.0-dev.20261126.8-windows-x64-portable.zip`，36,890,819字节，SHA256 `43EE529512FEFFD3EB6588A8C6E876F29700F74E734649EAF2FAD88074FB6789`。
- 154个载荷／ZIP文件逐一校验，三个同版EXE、Node24.16.0与许可证齐全。Inno引擎6.7.4编译，未签名、未执行、未上传，旧.7保留。详情见[本轮回执](../log/STRUCTURE-EXECUTION-RECEIPT.md#2026-11-26-点击还原与滚动闪白修复)。

## 2026-11-26 00:58 CST 当前本机.7测试包

版本`0.0.0-dev.20261126.7`已从当前Release新暂存，以Inno Setup引擎6.7.4编译，退出0。正式Release SkipLive验收退出0，CTest57/57及Broker／CLI／GUI启动检查通过；符号链接夹具、真实安装／升级／卸载、账号／ACL与provider不在通过声明内。

- 安装器：`build/prerelease-20261126-7/packages/CredLedger-0.0.0-dev.20261126.7-windows-x64-setup.exe`，25,841,901字节，SHA256 `750EA9ACDA3488490F10CFBB4146EDE25BBDACFB24FF8930E4F8010E183F779F`。
- 便携包：同目录`CredLedger-0.0.0-dev.20261126.7-windows-x64-portable.zip`，36,890,808字节，SHA256 `0112581213C65F0D22CE8959C017D2D975BEE0E7B1BBD2455EE73C368D9D237E`。
- 154个载荷与ZIP文件逐一校验，三个EXE对应同版Release，含Node24.16.0及许可证，示例严格校验0错误／0警告。清单、原始失败及最终验收见[本轮回执](../log/STRUCTURE-EXECUTION-RECEIPT.md#2026-11-26-release验收与7本机打包)。

安装器未签名、未执行、未上传；线上仍为旧.5。后续各日期章节保留当时证据，其中“当前”只适用于该历史日期，不能代替本节。

## 2026-11-25 19:20 CST 本机预发布测试包

已从`cc03051f01a01f043332f594ae7bfc7798b54542`及本轮未提交的首页键盘修复构建Release。Inno定义升为`0.0.0.6`，显示／文件版本为`0.0.0-dev.20261125.6`；本机Inno Setup 6.7.4编译exit0，未签名，未上传或安装。

- 安装器：`build/prerelease-20261125-6/packages/CredLedger-0.0.0-dev.20261125.6-windows-x64-setup.exe`，25,800,188字节，SHA256 `CF5E44A8F4BFA57855DC3751426A1C36DC8389A977C047FA162FD884400129AA`。
- 便携包：同目录`CredLedger-0.0.0-dev.20261125.6-windows-x64-portable.zip`，38,151,034字节，SHA256 `69A07F11220BFAA056B79785A152CADB5FE60E64AE74A79D10F9630F7C384CA8`。
- 干净载荷：`build/prerelease-20261125-6/clean-payload`，154文件；三个EXE与当前Release逐一同摘要，五个隔离脚本与源码逐一同摘要，Node24.16.0及同版LICENSE齐全。ZIP的154个文件逐一校验通过；demo严格校验0错误／0警告。

这是供用户实测的候选包，**尚未达到全套验收通过**：最后Release CTest为43／47，正式`-SkipLive`验收exit1、停在CTest阶段。剩余`cred_ui_tests`发生Unicode转换异常，`cred_workspace_contract_tests`与`cred_editor_pipeline_tests`失败于导航宽度偏好，`cred_tests`失败于临时Git初始化。AI开发空间专项、同屏双语、键盘专项与受限访问解除后的合成本机代理生命周期通过。完整首次失败、诊断及限制见[本轮回执](../log/STRUCTURE-EXECUTION-RECEIPT.md#2026-11-25-预发布测试包6构建与验收)。不能把本地候选包称为已发布、已安装或全套通过。

打包包装现已强制要求宿主及五个隔离脚本，`-ReferenceBinDir`同时核对三个EXE；缺宿主与旧宿主反例均被拒绝。AI工作区定义嵌入GUI资源，业务契约在首次保存配置时创建，不要求虚构的`templates/workspaces/ai_workspace`目录。下节和以下旧版本状态保留为当时的记录。

## 2026-11-25 当前接续：原生 AI 开发空间版本

当前接续入口为[CC实机任务单](CRED-AI-WORKSPACE-CC-HANDOFF.md)，先按 `AGENTS → 中文入口 → STATUS → 任务单` 拉取源码、构建并验证。本文件下方 .5 载荷、摘要和命令均属于历史首页版本，不能用于本次双开关产品。Git不会传输build；接续机必须自行生成新载荷。发起机仅完成当前Debug／合成检查，未生成本版Release或安装包。

当用户安排打包时，记录最终源码HEAD与工具版本，先按任务单完成相关检查，再用全新目录生成载荷：

```powershell
cmake --preset vs2022-x64
cmake --build --preset release --target CredLedger cred cred_workspace_native_tests cred_workspace_contract_tests cred_desktop_account_tests cred_ui_tests --parallel
ctest --preset release -R '^(cred_ai_workspace_module|cred_desktop_account_tests|cred_workspace_native|cred_managed_workspace|workspace_runtime_tests|cred_desktop_account_cli_tests)$' --output-on-failure
ctest --preset release -L ui-smoke --output-on-failure
cmake --install build/vs --config Release --prefix build/ai-workspace-release/payload
```

每条命令失败即停；`build/ai-workspace-release/payload` 必须是本次新建或经审阅的空目标，不能混入旧产物。CMake不在PATH时按[开发手册](CRED-DEV-MANUAL.md)使用VS工具或BAT发现路径。需要捆绑Node时，配置 `CRED_BUNDLED_NODE` 与同一分发的 `CRED_NODE_LICENSE` 后重新配置／暂存；没有捆绑时说明目标机需要Node，不假报包含运行时。

必须核对 `CredLedger.exe`、`cred.exe`、**`CredWorkspaceHost.exe`** 三个文件在载荷与本次 `build/vs/bin/Release` 的SHA256分别一致，并检查 `runtime/pipeline/L3_6-Isolation` 包含 `WorkspaceRuntime/ManagedWorkspace/IsolationApply/DesktopRuntime/IsolatedClient` 的对应 `L4_6_*` 文件。当前build-installer包装已同时核对三个EXE并要求这五个脚本，不能漏包。

当前 `scripts/build/CredLedger.iss` 已标记 `0.0.0.6`／`20261125.6`。后续新版本打包前同步AppVersion、AppVerName、OutputBaseFilename，并使用独立的新输出目录；提交仍需用户授权。由有权限访问ISCC的账号执行：

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/build/build-installer.ps1 -PayloadDir build/ai-workspace-release/payload -ReferenceBinDir build/vs/bin/Release -Compiler "$env:LOCALAPPDATA/Programs/Inno Setup 6/ISCC.exe" -OutputDir build/packages/ai-workspace
```

不要改其他用户目录ACL来获取编译器。编译只生成安装器，不等于安装／升级／卸载验证。产物回执包含版本、源码HEAD、ISCC版本、三个EXE及安装器的大小／SHA256、Node与许可证情况、退出码和未验证项。附件上传、下载链接切换需明确发布安排，并在完整下载核验后更新；本次源码推送不代表新安装器已发布。

以下2026-11-24及更早章节保留为历史证据。

## 2026-11-24 本机 .5 编译与私人Gitea发布完成

原机器提交了源码，build载荷不会随Git pull传输。按用户授权，在当前机器从产品提交f39721768291cdadad3e54d7730b3db9df93fac1（本地基线6e7e5f30dd9500b5bfdc8b5ad3ff37217f46b036）做必要的局部Release重建；产品及打包源码与已提交版本一致。没有修改产品代码、测试或编译包装，没有复用旧.4二进制。

| 当前实际检查 | 结果 |
|---|---|
| Release配置、CredLedger／cred及聚焦UI目标构建 | exit0；证据build/deployment-test/homepage5-local-configure.log及homepage5-local-build.log |
| Release同屏双语smoke | exit0，1/1；homepage5-local-bilingual.log |
| Release首页专项 | exit0，88项；半屏6帧正常重绘与完整重画逐像素差异均0，未创建偏好文件；homepage5-local-homepage.stdout.log／stderr.log |
| 全新暂存 | exit0，build/release-homepage-local-20261124/payload共151文件；homepage5-local-stage.log |
| Inno编译 | exit0，15.266秒；编译器C:/Users/ExampleUser/AppData/Local/Programs/Inno Setup 6/ISCC.exe，横幅为Inno Setup 6；文件版号0.0.0.0，未冒称原机器6.7.4；homepage5-local-installer.log |
| 安装器 | D:/Projects/DeployTest/cred-ledger/build/packages/homepage-5-local/CredLedger-0.0.0-dev.20261123.5-windows-x64-setup.exe；25,682,067字节；NotSigned |
| 安装器SHA256 | 9E73EC85B8A14D51034151FCDB1CD519DD1BACF8755AD218FF27F9F571F4E8CD |
| 私人Gitea | [.5版本](http://192.0.2.14:3000/player/cred-ledger/releases/tag/v0.0.0-dev.20261123.5)，标签指向f39721768291cdadad3e54d7730b3db9df93fac1；private=true、prerelease=true、draft=false |
| 上传核验 | EXE与SHA256SUMS.txt均完整下载后核对大小及SHA256；普通发布下载链接HEAD通过；旧.4／.3／.2及初版保留附件并明确标为被.5替代 |

暂存GUI为2,934,784字节、SHA256 408253DD484FD1CE1E45FB745D474327DBA1CFA4D125D5D8860EB35421C8ABC2；CLI为1,548,800字节、SHA256 DA34029454C020C2855743DBFB1695CFC6FB3CB7AD5A4DA361834025F7AEA387，分别与本轮构建完全一致。与原机器工具链生成的摘要分别记录，不混称同一载荷。捆绑官方Node24.16.0及同分发LICENSE；ZIP的官方SHA256为edaca9bd58ec8e92037dac4e877d52f6b8f430b81c18b57e264b4e2fb111cd56，node.exe为B3094D0B49F9AD602262A9921551737BB97637C05DD357A06AE98188D7290AA3，许可证为8EFDACDC1CFA3460AEB7FE98E3C54337B971D5DA70E6EEE292B73B981ACB220C。没有修改系统Node。

原始编译清单见build/packages/homepage-5-local/manifest.json，发布与完整下载核验回执见同目录gitea-release-receipt.json；上传进度及保留日志在build/deployment-test/homepage5-release-progress.json与homepage5-upload-retry.log。仅复用Git现有凭据于内存认证，未输出或落盘秘密；首次生成的上传helper语法检查失败，修正并通过语法检查后才执行网络写入，原日志保留。README、中英文入口及分发手册只在附件完整核验后切换.5。

完整产品208件26,875物理行，产品JSONL15件903行另列；实际根14项，一万行目标未达。没有运行setup或卸载程序，没有修改已安装目录、真实凭证／工作区、ACL、账号、计划任务、客户端home、Git helper或provider。真实卸载／安装由用户完成；合成首页及重绘检查不替代所有显示环境的真实连续拖动验收。产品专项通过后未重复全量矩阵。下方历史交接和原机器摘要保留追溯。


## 当前交接：最新首页修复版 .5（2026-11-24）

用户要求更新安装包并推送私人Gitea；随后明确由有权访问Inno的CC处理编译，要求提供完整路径。本节优先于下方历史任务，不使用旧round12载荷。Codex已完成本轮Release构建和全新暂存，安装器尚未编译；不得把旧.4或旧同名安装器当作本轮结果。

本轮首页源码已推送私人Gitea main：`f39721768291cdadad3e54d7730b3db9df93fac1`，远端完整hash已核对一致。编译.5后发布标签应指向该源码提交（后续仅交接文档提交不改变载荷）。源码页面：`http://192.0.2.14:3000/player/cred-ledger/commit/f39721768291cdadad3e54d7730b3db9df93fac1`。

| 项目 | 本轮完整路径／结果 |
|---|---|
| 仓库 | `D:\Projects\cred-ledger` |
| 本交接单 | `D:\Projects\cred-ledger\docs\manuals\CRED-INNO-COMPILE-HANDOFF.md` |
| 最新Release载荷 | `D:\Projects\cred-ledger\build\release-homepage-20261123\payload` |
| 二进制核对来源 | `D:\Projects\cred-ledger\build\vs\bin\Release` |
| 编译包装 | `D:\Projects\cred-ledger\scripts\build\build-installer.ps1` |
| Inno定义 | `D:\Projects\cred-ledger\scripts\build\CredLedger.iss` |
| 有权限账号的编译器 | `C:\Users\ExampleUser\AppData\Local\Programs\Inno Setup 6\ISCC.exe` |
| 新安装器输出目录 | `D:\Projects\cred-ledger\build\packages\homepage-20261123-5` |
| 预期新EXE | `D:\Projects\cred-ledger\build\packages\homepage-20261123-5\CredLedger-0.0.0-dev.20261123.5-windows-x64-setup.exe` |
| 构建及检查日志 | `D:\Projects\cred-ledger\build\release-homepage-20261123` |

载荷包含原生自适应首页、左列有界纵向伸展、五项整行点击／悬停／键盘反馈、独立中转胶囊、透明盾牌图标、半屏裁剪重绘，以及首页移除返回按钮和顶部占位。安装器版号已改为0.0.0.5，输出文件名明确为.5，不覆盖旧包。用户自己执行真实安装／卸载；本任务只编译、核验和上传安装器，不运行setup、不修改安装目录或账号权限。

当前实际验证：`cmake --build --preset release --target CredLedger cred cred_ui_tests cred_workspace_contract_tests --parallel 4` exit0；Release单次同屏双语smoke1/1（0.99秒）通过；Release首页专项88项通过，半屏6帧正常重绘与完整重画差异均0，未写偏好文件。没有执行全量Debug／Release或DPI矩阵。`cmake --install build/vs --config Release --prefix build/release-homepage-20261123/payload` exit0，这只是仓内暂存，不是本机安装。

暂存与构建输出逐文件SHA256相同：

| 文件 | 字节数 | SHA256 |
|---|---:|---|
| CredLedger.exe | 2,933,248 | `CC72697ECB098B20199024B2F459EE5ABE2659968BD2B48C26D69194055741E9` |
| cred.exe | 1,548,800 | `0A5447C4C3621F450853B6AEF8139F0742F7B7F094AD56B1350D2CBDF8721E19` |

载荷已捆绑官方Node v24.16.0的node.exe与同一分发LICENSE。原始ZIP及官方SHASUMS256.txt在本轮build目录，下载摘要核验通过；没有改变系统已安装Node。不要覆盖载荷中的runtime/node.exe或漏掉runtime/LICENSE.node.txt。当前账号对原ISCC路径仍不可访问，另下载到build的innosetup-compiler-6.3.1.tgz仅作候选工具完整性检查，没有解压执行或安装；按用户安排由CC使用其有权限访问的现有ISCC编译。

完整载荷151件的路径／字节数／SHA256清单为`D:\Projects\cred-ledger\build\release-homepage-20261123\payload-manifest.json`，未包含本地keys、账号配置或lock。载荷实际CredLedger.exe的9个图标资源已与透明ICO逐字节核对，alpha／AND mask均通过；证据在同目录icon/embedded-verification.json。无需再运行产品全量测试。

先核对以上摘要，若后续会话重新构建导致ReferenceBinDir变化，应停止并核实，不能把新旧产物混编。不要重建整个工作树或提交其他会话的Codex配置改动。本地.gitconfig不读取、不入库，build作为载荷证据不进Git源码。

### 跨机器执行：本机从已提交源码生成载荷（2026-11-24补充）

用户进一步明确交接目的：由有权限访问Inno的机器完成安装包，不应因另一台机器的绝对路径不存在而停止整个任务。上方路径与摘要描述原机器已经准备好的载荷；源码已提交，不代表被Git忽略的build目录会随pull传输。若原载荷不可访问，可在当前机器从已提交的本轮源码重新构建、全新暂存并编译，保持源码、暂存二进制与安装器一致。

两条路线分别记录：取得原载荷时按上方原始摘要核对；本机重建时核对源码包含`f39721768291cdadad3e54d7730b3db9df93fac1`，只构建所需Release产品和本轮首页专项，不跑全量配置矩阵，不混入旧.4二进制。新生成的GUI／CLI逐文件核对当前构建与全新载荷，记录本机实际摘要及源提交；不同工具链生成的摘要不得冒称与上方原机器二进制相同。

当前执行机仓库为`D:\Projects\DeployTest\cred-ledger`，可用编译器为`C:\Users\ExampleUser\AppData\Local\Programs\Inno Setup 6\ISCC.exe`；本机路线载荷和输出分别使用`build/release-homepage-local-20261124/payload`与`build/packages/homepage-5-local`。Node仍须为已核验的官方24.16.0及同分发LICENSE，不复用旧22版载荷或改动系统Node。包装时使用当前Release目录作为`-ReferenceBinDir`，新载荷必须通过摘要一致检查。实际构建、专项、编译及产物信息只在执行完成后回填STATUS与同一结构回执。

“不要重建整个工作树”的原约束用于防止在仅打包原载荷时误用带无关修改的输出；此补充明确允许跨机器从已提交源码做必要的局部Release重建。安装／卸载仍由用户亲自进行，代理只编译和核验安装器，不执行setup或修改用户已有工作区。

可直接执行：

```powershell
Set-Location -LiteralPath 'D:\Projects\cred-ledger'
powershell -NoProfile -ExecutionPolicy Bypass -File 'D:\Projects\cred-ledger\scripts\build\build-installer.ps1' -PayloadDir 'D:\Projects\cred-ledger\build\release-homepage-20261123\payload' -ReferenceBinDir 'D:\Projects\cred-ledger\build\vs\bin\Release' -Compiler 'C:\Users\ExampleUser\AppData\Local\Programs\Inno Setup 6\ISCC.exe' -OutputDir 'D:\Projects\cred-ledger\build\packages\homepage-20261123-5'
if ($LASTEXITCODE -ne 0) { throw "Installer compilation failed: $LASTEXITCODE" }
Get-Item -LiteralPath 'D:\Projects\cred-ledger\build\packages\homepage-20261123-5\CredLedger-0.0.0-dev.20261123.5-windows-x64-setup.exe' | Select-Object FullName, Length, LastWriteTime
Get-FileHash -Algorithm SHA256 -LiteralPath 'D:\Projects\cred-ledger\build\packages\homepage-20261123-5\CredLedger-0.0.0-dev.20261123.5-windows-x64-setup.exe'
```

发布交接：用户已授权更新私人Gitea。编译成功后，为.5创建版本化附件，不覆盖.4；上传新EXE、SHA256SUMS.txt和本轮说明，标签必须指向本轮首页源码提交。私人服务器为`http://192.0.2.14:3000/player/cred-ledger`。复用有权限账号的现有认证，不把token写进命令、文件或回执。上传后完整下载并比对字节数／SHA256，再修改README、中文入口和Windows分发手册的当前下载链接。没有上传／核验前不要把当前.4下载入口改成不存在的.5。Codex本轮HTTP API只读请求返回403、Git credential fill未取得凭据，不能把源码push等同附件发布。

回填`docs/log/STATUS.md`及同一`docs/log/STRUCTURE-EXECUTION-RECEIPT.md`：实际ISCC版本、命令和退出码、安装器字节数／SHA256、是否捆绑Node、发布URL／标签提交及下载核验结果。再生成离线指南并只读检查漂移。下方为历史任务原文，保留追溯。

## 历史交接：2026-11-22

> 本任务已于2026-11-22完成编译；命令与旧前置条件保留作交接记录。实际产物和SHA256见[OPT-04回执§54](../log/OPT-04-EXECUTION-RECEIPT.md#54-windows可移植路径审查与分发基础)。该安装包使用此前Release输入，不包含后续AI桌面配置源码改动；安装／卸载仍未实测。

任务：使用用户已经安装的Inno Setup编译CredLedger安装EXE，交付产物完整路径、SHA256和真实编译结果。当前只授权编译安装包；安装／卸载实测另行安排。优先复用已准备好的Release分发目录，不跑全量构建或测试矩阵。

## 完整路径

| 项目 | 路径 |
|---|---|
| 本任务单 | D:\Projects\cred-ledger\docs\manuals\CRED-INNO-COMPILE-HANDOFF.md |
| 项目根目录 | D:\Projects\cred-ledger |
| 编译包装 | D:\Projects\cred-ledger\scripts\build\build-installer.ps1 |
| Inno定义 | D:\Projects\cred-ledger\scripts\build\CredLedger.iss |
| 用户提供的ISCC | C:\Users\ExampleUser\AppData\Local\Programs\Inno Setup 6\ISCC.exe |
| 用户留档的Inno安装包 | C:\Users\ExampleUser\Downloads\innosetup-6.7.4.exe |
| 已准备Release分发目录 | D:\Projects\cred-ledger\build\round12-portable\final |
| 安装包输出目录 | D:\Projects\cred-ledger\build\packages |
| 预期安装EXE | D:\Projects\cred-ledger\build\packages\CredLedger-0.0.0-dev-windows-x64-setup.exe |
| 分发说明 | D:\Projects\cred-ledger\docs\manuals\CRED-WINDOWS-DISTRIBUTION.md |
| 当前状态 | D:\Projects\cred-ledger\docs\log\STATUS.md |
| 更新的同一回执 | D:\Projects\cred-ledger\docs\log\OPT-04-EXECUTION-RECEIPT.md（§54） |

上述本机绝对路径用于这次交接和工具调用，不应写成产品默认配置。

## 已知事实

- 用户报告Inno Setup6.7.4已按per-user安装到ExampleUser账号，并完成下载包两端SHA256核对；本任务不需要重新安装编译器。
- Codex运行身份为CredLedgerAI，对上述用户编译器目录被Windows拒绝访问。因此尚未调用ISCC，不能把包装脚本语法通过写成安装器编译通过。请在有权访问该编译器的账号下执行，不更改用户目录ACL。
- 安装定义、包装脚本已经存在；包装语法和编译器不可访问时exit2已验证。最新已备份开发基线为41061338a4cea01d7c104b0c52b4acbddd55e070，分支fix/round29-gateway-security-20261115。
- 仓库有其他未提交成果，包括未完成Node引用管线及授权／校验改动。保留它们，不执行reset、clean、切换覆盖或把它们一并提交。
- 本机Release分发目录已经存在。代理启停、仓外搬移运行和JSONL工作区有定向检查证据；本任务不需要重跑这些测试。安装EXE本身尚未生成。
- 当前分发目录未捆绑Node，代理仍要求目标设备PATH中有Node>=20。不要自行下载Node或声称安装包已经包含Node。

## 执行顺序

1. 阅读项目AGENTS.md、STATUS及分发说明；确认当前账号可读取ISCC，并记录实际编译器版本。若不可访问，报告当前身份和不可访问路径，不修改权限或重装软件。
2. 核对Release分发目录包含CredLedger.exe、cred.exe、templates、workspaces和runtime，确认没有本机真实凭证、keys、已生成业务配置或日志混入。仅编译既有分发目录；如发现缺失或来源无法确认，先记录具体问题，不直接从带未完成改动的工作树重建整个包。
3. 使用以下完整路径命令编译。允许修复仅与编译直接相关的ISS／包装脚本问题；保留per-user、默认不开代理／自启、不自动运行程序、桌面快捷方式默认不选等约定。

```powershell
Set-Location -LiteralPath 'D:\Projects\cred-ledger'

powershell -NoProfile -ExecutionPolicy Bypass -File 'D:\Projects\cred-ledger\scripts\build\build-installer.ps1' -PayloadDir 'D:\Projects\cred-ledger\build\round12-portable\final' -Compiler 'C:\Users\ExampleUser\AppData\Local\Programs\Inno Setup 6\ISCC.exe' -OutputDir 'D:\Projects\cred-ledger\build\packages'

if ($LASTEXITCODE -ne 0) { throw "Installer compilation failed: $LASTEXITCODE" }

Get-Item -LiteralPath 'D:\Projects\cred-ledger\build\packages\CredLedger-0.0.0-dev-windows-x64-setup.exe' | Select-Object FullName, Length, LastWriteTime
Get-FileHash -Algorithm SHA256 -LiteralPath 'D:\Projects\cred-ledger\build\packages\CredLedger-0.0.0-dev-windows-x64-setup.exe'
```

4. 记录完整编译命令、退出码、警告／修复、实际产物大小与SHA256。确认产物本次生成，不能以历史同名文件代替成功。本轮不执行生成的setup EXE，包括静默安装或卸载；不操作旧4010、真实密钥、ACL、客户端home、登录启动项或安装Git helper。
5. 更新STATUS和OPT-04同一回执§54，区分“安装包编译成功”与“安装／升级／卸载未实测”。若修改Markdown来源，生成离线指南并检查漂移；保持新增文件的直接父索引。无需添加产品测试或重复全量回归。

## 返回给用户

- 编译器版本、编译退出码和修改文件清单。
- 安装EXE完整路径、字节数、SHA256；失败则给出固定错误与具体阻塞项。
- 是否捆绑Node、是否签名，均按实际结果填写；不要将未签名产物称为已签名。
- 回执路径，以及仍未执行的安装／卸载验收。

本任务单不增加提交／推送／发布授权；需要同步仓库时按用户已有明确授权及项目限定范围执行，安装产物保留在build，不提交EXE或本机配置。
