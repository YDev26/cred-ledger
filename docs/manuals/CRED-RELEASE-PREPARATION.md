# 独立发行仓库准备

当前进度（2026-11-26）：公开叙述已完成本轮个人信息示例化，完整依赖许可和统一 `.9` 版本已接入，新安装EXE及便携ZIP已生成。60项注册测试已分适用执行环境取得通过结果，运行差异和历史失败保留在[最新回执](../log/STRUCTURE-EXECUTION-RECEIPT.md#2026-11-26-早期测试候选9与公开整理)。提交、远端仓库、发行附件上传仍等待本人审阅；这不表示已经公开发布、签名或完成实机安装验收。下文清单保留具体边界与整理方法，当前结果以最新回执为准。

> 更新：2026-11-26。本文记录本地候选仓库的边界与公开前待办；执行结果以 [STATUS](../log/STATUS.md)、[执行回执](../log/STRUCTURE-EXECUTION-RECEIPT.md)及本轮导出报告为准。建立本地仓库不表示已经公开发布或完成发行验收。

## 本轮范围

用户指定的本地候选仓库为 `D:\Projects\PublicPreflight\assets\ToBeReleased\cred-ledger`，来源是当前工作文件，包括已跟踪文件的修改和本轮新增源码、测试、文档。开发仓库及其历史保留；候选仓库不复制原 `.git`、历史或远端设置，也不执行提交、推送、创建远端仓库或发布附件。

目标父目录原用于已签署、冻结和认可的仓库；本次依用户明确指定放置待整理候选，不将它登记为父目录索引中的已认可仓库。目录位置不表示已完成冻结或公开审核，远端所有者与仓库名称仍待指定。

候选文件以 Git 的已跟踪与未忽略新增文件清单为基础，再经过根目录白名单筛选。保留 `src`、`tests`、`scripts`、`docs`、`examples` 及必要的根部构建文件、说明、索引与 Git 属性／忽略规则；排除 `build`、`.vscode`、本机配置和真实凭证。不能只导出 HEAD：当前工作树新增的产品头文件和测试也是源码依赖。

导出清单、摘要和扫描报告放在开发工作区的 `release-preparation` 目录，不作为产品文件。具体本机位置见执行回执。报告应记录来源提交、工作树状态、导出文件及 SHA-256、排除项和扫描范围；发现项用文件路径和类别定位，不输出秘密值。文件清单或摘要一致只证明导出范围和字节，不证明功能正确或无敏感信息。

## 公开内容待整理

当前源文件包含内部历史资料，初次本地复制不自动将其转换为公开内容。只在候选副本整理公开版本，保留开发仓库的原始证据；删除或改写资料后同步修复索引、链接及派生指南。

已定位的范围如下，正式公开前仍需对最终候选重新扫描：

| 范围 | 核对与处理 |
|---|---|
| `docs/log`、`docs/log/history` | 历史回执含私人代码托管地址、机器路径和内部运行记录；选择公开保留内容并去除个人信息 |
| `docs/manuals/CRED-WINDOWS-DISTRIBUTION.md`、`CRED-INNO-COMPILE-HANDOFF.md`、`CRED-AI-WORKSPACE-CC-HANDOFF.md`、`CRED-4B-LITE-USAGE.md`、`CRED-TASKS-LINUX.md` | 分离公共使用说明与本机部署记录，核对下载及接续入口 |
| `docs/design/access`、`docs/design/data`、`docs/design/engineering` | 旧设计含机器示例与内部地址；逐项判断是否仍需保留，不把历史设想当当前行为 |
| `scripts/4b-lite/Configure-AiGitea.ps1`、`scripts/4b-lite/Restore-PlayerGiteaCredential.ps1`、`scripts/setup/4b-lite/launch-vscode-ai.cmd` | 机器专用配置及默认路径需要改为公开参数、示例或从公开范围移除，并核对调用方 |
| `tests/core/cred_network_view_tests.cpp`、`tests/integration/cred_auth_cli_tests.cpp`、`cred_git_tests.cpp`、`cred_ssh_tests.cpp` | 核实绝对路径属于合成测试字符串，必要时替换为通用夹具；不能简单删除断言 |
| `docs/guide/index.html` 及其他派生阅读页 | 源文档整理后重新生成，避免旧正文继续携带内部信息 |

仓内凭证布局检查 `scripts/checks/verify-repo-no-live-creds.ps1` 只识别既定目录与文件名，不是内容级秘密扫描。演示资料须继续使用虚构值；对最终候选检查文本、二进制附件、图片、忽略文件边界与全部将提交的文件。

## 发行待办与现有证据

| 项目 | 当前边界与下一步 |
|---|---|
| 项目许可 | 用户已选择 Apache-2.0；开发仓库将许可正文保存为 `docs/LICENSE-2.0.txt`，导出时复制为候选仓库根部 `LICENSE`。最终清单应核对两者字节一致，第三方代码继续保留各自许可 |
| 第三方声明 | 已添加 `docs/licenses` 的 nlohmann 3.12.0完整MIT许可、WIL原厂许可与ThirdPartyNotices及当前载荷总说明；CMake随包安装。Node要求同分发LICENSE；SOCKS依赖保留各包原始许可。最终载荷仍须验证文件齐全及摘要 |
| Node 运行时 | CMake 仅在显式提供 Node 与同一分发的 LICENSE 时捆绑；未捆绑时目标机器需要 Node 20+。不能由源码可构建推断安装包已带齐运行时 |
| 版本一致性 | 已统一到 `scripts/build/version.json`：`0.0.0-dev.20261126.9`／Windows `0.0.0.9`。CLI、三个EXE资源、CPack、Inno和随包版本清单共用它；最终二进制与包仍须实际核验。尚无公开标签或远端发布 |
| 当前验证 | 历史 `.8` 的 Release 合成验收只适用于当时源码；后续修改不会自动继承通过结果。当前完整 UI 故障的修复和验证以最新回执为准，不用专项通过覆盖未通过的完整套件 |
| 候选包验证 | 在最终候选源码上完成对应 Release 构建、`-SkipLive` 合成验收、全新载荷组装与摘要核对；真实账号／ACL／provider、安装升级卸载和签名状态分别记录 |
| 对外说明 | README 保留早期测试阶段提示：稳定性、可靠性和面向人的交互仍需优化，不推荐生产部署；个人体验建议让 AI 协助操作 |

构建与合成验收命令见[开发手册](CRED-DEV-MANUAL.md)，载荷、Node、安装器与 ZIP 流程见 [Windows 分发](CRED-WINDOWS-DISTRIBUTION.md)。这些是现有发行工作的整理项，不改变本轮已授权的本地仓库准备范围；尚未选择公开仓库地址，也未宣称存在公开发行附件。
