# Windows 分发与可移植路径

> 核对：2026-11-26。本文区分公开发行、当前打包流程和内部历史证据。编译成功、载荷摘要一致、安装实测及发布上传是独立结果，不能互相替代。

## 公开发行入口

公开用户从 GitHub 仓库的 Releases 获取 Windows x64 安装器或便携 ZIP，按对应版本说明与校验值核对附件。尚无发行附件时，按[英文 README](../../README.md)从源码构建；不把私人 Gitea 或本机路径作为公开下载入口，也不虚构公开仓库地址。

当前统一版本为 `0.0.0-dev.20261126.9`，处于早期测试；新包的构建、验证和是否公开分别记录。旧 `.8` 的本机生成与合成验证不能代替新包验收。实时进度见 [STATUS](../log/STATUS.md)，每个包的路径、版本、摘要与验证范围见[打包记录](CRED-INNO-COMPILE-HANDOFF.md)。

## 安装与数据边界

安装器采用 per-user 最低权限，默认目录为 `%LOCALAPPDATA%\Programs\CredLedger`。它复制已审查的产品载荷，创建开始菜单入口，并默认勾选主程序桌面快捷方式，用户可取消。安装完成不自动启动主程序、中转或账号登录；不静默应用 ACL、安装 Git helper 或签发授权。当前没有自动更新系统。

正常运行先显示首页。首次核心功能使用进入统一设置向导，可新建、打开、体验或跳过；成功状态写入个人设置目录的 `onboarding.jsonl`。个人工作区保存 `creds` 和 `RunWorkspaces`，演示是独立可编辑副本。模板位于安装目录的 `templates`，不能作为个人工作数据打开。具体路径归属见[配置说明](../design/engineering/CRED-CONFIGURATION-OWNERSHIP.md)。

卸载默认保留安装目录外的用户凭证和工作区。升级代码只尝试清理与新模板摘要一致的旧 `workspaces` / `examples` 文件，保留修改过的内容，并只移除空目录；这不是用户数据迁移工具。不要把旧版安装／卸载结果当作新安装器已验收。

开发空间是安装后的可选操作：原生页面保存配置、Plan 预览、UAC 与原生确认后 Apply，随后分别开启 ACL 账号和 VS Code 窗口。开发空间快捷方式与安装器的主程序快捷方式是两项设置，前者在首次成功打开编辑器后创建。详见[桌面配置 §9](../design/engineering/CRED-AI-DESKTOP-PROVISIONING.md#9-原生配置模块与双开关2026-11-25)。

## 构建与打包

需要 VS2022 C++ 工具、Windows SDK、CMake 3.21+；安装器另需可访问的 Inno Setup 6 编译器。源码构建见[开发手册](CRED-DEV-MANUAL.md)。打包前使用本轮 Release 产物和新的暂存目录，不沿用来源不明的旧载荷。

```powershell
cmake --preset vs2022-x64
cmake --build --preset release --target CredLedger cred CredWorkspaceHost --parallel
cmake --install build/vs --config Release --prefix build/portable-review
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/build/build-installer.ps1 -PayloadDir build/portable-review -ReferenceBinDir build/vs/bin/Release -OutputDir build/packages
cpack --config build/vs/CPackConfig.cmake -C Release -B build/packages
```

`cmake --install` 和 CPack 组装文件，不执行安装器。`build-installer.ps1` 只编译 setup EXE；没有安装或 dry-run 模式。它核对必需文件；提供 `-ReferenceBinDir` 时逐一比较 **CredLedger.exe、cred.exe、CredWorkspaceHost.exe** 的 SHA256。脚本还要求三个EXE的ProductVersion与统一版本相同，并核对项目、nlohmann、WIL、SOCKS依赖的许可文件及随包Node许可。它不会验证全部载荷来源，也不会自动检查公开上传或签名；应另核对脚本、模板、依赖和 ZIP 完整内容。

编译器按 PATH、当前账号和系统 Inno 安装位置查找；也可显式指定：

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/build/build-installer.ps1 -PayloadDir build/portable-review -ReferenceBinDir build/vs/bin/Release -Compiler "$env:LOCALAPPDATA/Programs/Inno Setup 6/ISCC.exe" -OutputDir build/packages
```

编译器不可访问时应换用有权执行该工具的账号或提供有效路径，不修改其他用户目录 ACL。输出目录不能位于载荷目录内部。包装失败可以留下部分输出，不提供自动回滚；结果以实际退出码和产物为准。

### 载荷、版本与 Node

当前载荷包括三个 EXE、`templates/credential-folder.jsonl`、`templates/workspaces`、可选 `templates/demo`、`runtime/pipeline` 中的 Node／PowerShell 阶段，以及 `runtime/vendor` 的 SOCKS 依赖和许可证；另带项目 `LICENSE`、`THIRD-PARTY-NOTICES.md`、`licenses/` 中的 nlohmann/WIL 完整许可与声明，和 `release-info.json` 版本清单。不得把个人配置、账号密码、真实凭证、审计或客户端 home 放入载荷。

版本统一由 `scripts/build/version.json` 定义：当前 `version=0.0.0-dev.20261126.9`、`windowsVersion=0.0.0.9`、`channel=early-testing`。CMake读取它生成三个EXE的Windows版本资源、CLI `--version`、CPack文件名和随包 `release-info.json`；安装器包装读取同一文件并向Inno传入版本。构建包装在版本清单或必需许可缺失、版本与源码定义不同的情况下拒绝编译，不用改文件名掩盖旧载荷。版本不会自动递增；下一次发行须显式修改这份JSON后重新配置、构建和验证。

需要携带 Node 时，在配置阶段显式提供同一官方分发中的 EXE 和 LICENSE；两个文件都必须存在，CMake 不下载 Node：

```powershell
cmake --preset vs2022-x64 -DCRED_BUNDLED_NODE=C:/staging/node/node.exe -DCRED_NODE_LICENSE=C:/staging/node/LICENSE
```

其目标为 `runtime/node.exe` 与 `runtime/LICENSE.node.txt`，后者保留同一Node分发内的完整许可及所捆绑第三方声明。未捆绑时，目标机器需要 PATH 中的 Node 20+；运行时代码优先寻找随包 Node，再使用 PATH。教学文件默认包含，可用 `-DCRED_PACKAGE_EXAMPLES=OFF` 关闭。最终用户不需要 VS、CMake 或源码目录。

## 路径与跨设备使用

```powershell
.\CredLedger.exe --folder .\creds
```

显式命令行相对路径按调用者工作目录解析。Proxy、Git 及隔离计划中的相对路径按其所属 JSONL 父目录解析；当前原生开发空间编辑器要求项目、编辑器和中转配置使用绝对路径。执行时解析路径，不能为了迁移破坏原字段和修订链。

新生成的中转／Git 引用尽可能相对保存，跨盘不能相对表示时保留绝对路径。搬移后须核对现有绝对路径、设备 ID、账号和运行依赖；文件复制不等于创建 Windows 账号、SID、ACL 或快捷方式。`cred` 留空时使用产品旁的 CLI，命令行运行中转时按对应入口提供同版 CLI 路径。

`--folder` 可指定外层工作区或已有凭证目录，`--workspace` 保留显式配套配置根选项。代理专用启动不弹工作区选择器。Git helper 和快捷方式包含本机执行路径，迁移设备后重新生成；路径配置不能替代授权身份或运行校验。

## 内部历史包与验证

以下全部为**对应日期的内部开发记录**，不是当前公开发行入口。测试数量和摘要只适用于记录的源码、载荷和环境。

| 日期（CST） | 包与证据 | 当时的验证边界 |
|---|---|---|
| 2026-11-26 01:30 | `.8`，`build/prerelease-20261126-8/packages`；[打包记录](CRED-INNO-COMPILE-HANDOFF.md) | Release SkipLive 58/58；154文件和 ZIP 同源核对。未签名、未执行安装器、未上传；真实账号／ACL／provider 未验 |
| 2026-11-26 00:58 | `.7`，`build/prerelease-20261126-7/packages`；[对应记录](CRED-INNO-COMPILE-HANDOFF.md#2026-11-26-0058-cst-当前本机7测试包) | Release SkipLive 57/57；154文件含三个EXE与 Node 24.16.0。未签名、未执行、未上传 |
| 2026-11-25 19:20 | `.6`；[对应记录](CRED-INNO-COMPILE-HANDOFF.md#2026-11-25-1920-cst-本机预发布测试包) | 原生开发空间候选包，当时43/47；不是全套通过 |
| 2026-11-23 | `.5`；[私人版本页](http://192.0.2.14:3000/player/cred-ledger/releases/tag/v0.0.0-dev.20261123.5) | 早于当前原生开发空间；151文件、两个EXE及 Node 24.16.0，不满足当前三EXE载荷要求 |

`.5`历史附件完整下载为25,682,067字节，SHA256为 `9E73EC85B8A14D51034151FCDB1CD519DD1BACF8755AD218FF27F9F571F4E8CD`。本机与私人附件当时核对一致，不能据此判断用户当前安装版本。更早安装／卸载、桌面入口与保留数据的结果见[OPT-04回执§54](../log/OPT-04-EXECUTION-RECEIPT.md#54-windows可移植路径审查与分发基础)及后续结构回执；当前包仍需独立执行相应验证。

## 尚需验证的范围

按实际发布目标验证安装、升级、卸载、运行中的独立中转、重启恢复、跨设备与签名。开发空间还需真实 UAC、标准账号登录、ACL 拒读、窗口保存取消和客户端闭环；[CC实机任务单](CRED-AI-WORKSPACE-CC-HANDOFF.md)提供步骤，不授予对任意账号或目录的操作权限。

`scripts/setup/4b-lite` 与其中旧4010、账号、盘符、任务参数仅供历史部署追溯，不作为新机器默认入口。权限主体默认值也必须按真实配置核对，不自动用主机名替换。Linux GUI／安装适配、自动更新等不属于当前 Windows 包的已验证能力。
