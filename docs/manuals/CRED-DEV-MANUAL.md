# CredLedger 开发说明书

> 更新：2026-11-26。本文是当前构建、源码定位与验证入口；详细数据和接口行为由链接的专用契约维护。实际测试结果见 [STATUS](../log/STATUS.md)，历史批次见[执行回执](../log/STRUCTURE-EXECUTION-RECEIPT.md)。文档更新不代表产品、实机或人工审阅通过。

## 1. 接手与工作范围

先读 [AGENTS](../../AGENTS.md) → [中文项目入口](../README.zh-CN.md) → STATUS 最新条目 → 任务对应契约、实现和调用方。不要按早期 R8、R67 或 ROUND 记录恢复已删除的 Ledger、Value Store、Python、v2/envelope 迁移、Native HTTP 后端或旧配置目录。

当前产品包含凭证管理、权限管理、本地 API 中转、Git 配置，以及可选的原生开发空间。Windows GUI 使用 C++17 / Win32；中转保留 Node 后端；Broker 是单独的认证命令入口。四项核心功能共享列表、详情和编辑能力，开发空间有独立账号／窗口状态及系统准备流程。

说明与新增解释性注释使用中文，标识符、路径和协议键保持英文。先解释模块职责、输入输出、所有权、失败及副作用，再说明非直观判断。注释不能把掩码、路径检查、摘要或合成测试描述成更强的安全保证。第三方及派生阅读页不手工批量改写。

## 2. 构建与运行

需要 Windows 10/11、Visual Studio 2022 C++ 工具、Windows SDK、CMake 3.21+。Node 20+ 用于中转和相关仓库检查；Git 配置需要可用的 Git。CMake 拒绝非 MSVC，当前 GUI 不支持 Linux / MinGW。

仓库根目录执行：

```powershell
cmake --preset vs2022-x64
cmake --build --preset debug --parallel
.\build\vs\bin\Debug\CredLedger.exe
.\build\vs\bin\Debug\cred.exe --help
```

`debug`、`release` 均为 build/test preset，生成目录固定为 `build/vs`；输出在 `build/vs/bin/<Configuration>`。快捷入口 `scripts/build/build.bat [Debug|Release|run] [run]` 默认 Debug，从脚本位置定位仓库，并在 PATH 缺少 CMake 时查找 VS 附带版本；不依赖某台机器的 VS 安装盘符。

若需 Ninja，在配置好 MSVC / SDK 的开发环境使用独立目录，不覆盖 VS 缓存：

```powershell
cmake -S . -B build/ninja -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake --build build/ninja --parallel
ctest --test-dir build/ninja --output-on-failure
```

Ninja 输出在 `build/ninja/bin`。通用验收脚本按多配置目录寻找 `bin/<Configuration>`，不能直接假定它适用于这个单配置目录。历史 `build/native`、SDK 缓存及开发者工具绝对路径均非 clone 前置条件。

### 构建目标与分发依赖

| 目标 | 职责 |
|---|---|
| `CredLedger` → `cred_ui` → `cred_folder_core` | GUI 入口、共享呈现与产品功能 |
| `cred` → `cred_folder_core` | CLI 解析及功能适配 |
| `cred_folder_core` → `cred_grant_policy` | 存储、平台和功能实现；后者是更窄的授权／时间规则 |
| `CredWorkspaceHost` | 开发空间的受管登录与窗口宿主；安装包必须包含 |
| `cred_legacy` | 为兼容构建名称保留的空 INTERFACE 目标，无旧台账实现 |
| Node gateway | `src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs` 及同目录阶段 |

目录层次不等于链接隔离。C++ 使用静态 CRT（Debug `/MTd`、Release `/MT`），系统依赖包括 Win32/Common Controls、WinHTTP 和 BCrypt。nlohmann/json、WIL、SOCKS 依赖保存在 [src/vendor](../../src/vendor/INDEX_2.md) 所属上游目录；JSONL、图标和中英文文案由 [CredLedger.rc](../../src/pipeline/L2-Common/assets/CredLedger.rc) 与分发模板装配，不能按旧 RCDATA 201–207 清单漏掉新增资源。

## 3. 当前源码与配置地图

| 工作 | 实现与契约入口 | 主要边界 |
|---|---|---|
| 入口与窗口装配 | [源码地图](../../src/INDEX_1.md)、[AppWindow](../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)、[L0-Cli](../../src/pipeline/L0-Pre/L0-Cli.cpp) | L0 解析入口，L5 组装窗口和上下文；不复制领域判据 |
| 数据、字段与修订 | [统一契约](CRED-JSONL-CONTRACT-REFERENCE.md)、[目录契约](../design/data/CRED-FOLDER-CONTRACT-DESIGN.md)、[L3_1](../../src/pipeline/L3_1-Credentials/INDEX_3.md) | 读取快照 → 草稿 → 领域校验 → 锁内重读／修订检查 → 写入；不是跨文件事务 |
| 权限与设备分区 | [权限目录](CRED-JSONL-PERMISSIONS-DIRECTORY-1.md)、[L3_2](../../src/pipeline/L3_2-Permissions/INDEX_3.md) | 独立 `permissions_management`，按执行设备分区；签发、续期、撤销走专用 writer |
| 本地中转与 Git | [配置手册](CRED-JSONL-PROXY-GIT.md)、[L3_3](../../src/pipeline/L3_3-Proxy/INDEX_3.md)、[L3_4](../../src/pipeline/L3_4-Git/INDEX_3.md) | JSONL 保存与实际启停／应用分开；源文件身份不能被设备投影替换 |
| Broker / HTTP | [机器接入](CRED-AI-INTEGRATION.md)、[Broker 契约](../design/access/CRED-BROKER-v0.md) | HMAC/run/replay、授权、请求构建和最终发送检查各有独立职责 |
| 用户偏好 | [配置归属](../design/engineering/CRED-CONFIGURATION-OWNERSHIP.md)、[UserConfig](../../src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp) | 两项完整偏好：导航宽度与权限说明开关；不保存业务路径或密码 |
| 原生开发空间 | [桌面配置 §9](../design/engineering/CRED-AI-DESKTOP-PROVISIONING.md#9-原生配置模块与双开关2026-11-25)、[L3_6](../../src/pipeline/L3_6-Isolation/INDEX_3.md) | 草稿／Plan／Apply、账号登录和窗口独立；GUI 原生确认不要求输入 APPLY |
| 公共呈现与字段编辑 | [共享工作区](../design/ui/CRED-JSONL-WORKSPACE-DESIGN.md)、[L2](../../src/pipeline/L2-Common/INDEX_3.md) | 共享控件、类型分组和布局；领域投影通过 WorkspaceAdapter 接入 |

生产代码位于 `src/pipeline`：L0 入口、L1 规则、L2 共享能力、L3 功能分支及文件名中的 L4 阶段、L5 装配。第三方保留原目录，不为层号增加空模块。当前规模和未完成复用设计以 STATUS 和[设计讨论](../design/engineering/CRED-REUSE-DESIGN-DISCUSSION.md)为准；历史 23,453 行等批次数字不代表现有产品。一万行目标统计全部自有产品代码，不能排除 UI、宿主或注释来达标。

### 工作区、模板与个人偏好

正常启动先显示首页。初始化向导创建或选取凭证工作区：外层目录包含 `creds` 和 `RunWorkspaces`；配套权限、中转、Git、开发空间配置由各自目录管理。示例体验使用独立可编辑副本，不能把程序旁 `templates` 当个人数据目录，也不能在其中写真实凭证。显式 `--folder` 可选择外层工作区或已有凭证目录，`--workspace` 指定配套配置根；具体解释见配置归属。

`folder-contract.jsonl` 管集合、主键、字段和展示；界面定义与 `workspace.jsonl` 管呈现、导航和已登记动作。二者不授予授权。展示限制与来源契约合并时保持更严格的秘密、隐藏及只读约束。WorkspaceContract 严格检查重复成员、ID、字段键与动作登记，限制为 1 MiB、4096 非空行、64 KiB 单行；该上限不代表所有产品接口的统一容量。

UserConfig 通过 Windows 已知目录定位个人文件。保存验证完整两项快照，写同目录独占临时文件、Flush 后重比原字节，再替换；最终比较到替换仍有并发窗口，不是原子 CAS。过大或不可读文件不强制修复。测试通过 WorkspaceOptions 注入临时配置与选择器。

## 4. 模块职责与编辑入口

普通记录使用共享字段编辑器；服务接口、中转、权限及 Git 保留所属领域编排。原对象／数组按原类型校验，自定义字段只增加数据，不自动新增后端参数。秘密掩码未改时保留旧值；主键、协议元数据、必填及只读约束不能借自定义字段绕过。

普通文件与 grant writer 的锁／修订检查分别生效，不提供跨文件原子快照。当前授权目录不再以凭证夹内单个 `grants.jsonl` 作为默认；旧资料迁移遵循专用权限目录手册，不自动回退或重发授权。`ai-plan` 只生成草案，不能把输出当 live grant。

GUI 直接调用共享模块，必要的 Node、PowerShell、Git、宿主及 CLI 适配仍有进程边界，不能概括为“GUI 从不启动 CLI”。开发空间用同版 CLI 读取受控账号／准备引用；中转按配置执行授权检查。Git 预览不写配置，应用或移除需要明确动作；当前不限定为某个私人 Gitea URL。

秘密操作、Raw 查看、历史恢复与普通字段复制的行为不同，详见[用户手册](CRED-USER-MANUAL.md)及[运维手册](CRED-ADMIN-MANUAL.md)。Raw 可包含完整明文历史；界面掩码不是文件加密，best-effort 审计不是审计失败即拒绝。剪贴板按序列清理只能避免覆盖后来的内容，不能控制第三方剪贴板历史。测试与截图使用虚构数据。

Broker 流收到 `end` 才完成；终态前断管返回失败，已输出正文不会撤回，不自动重放有副作用请求。HTTP 模型从已签名正文提取，最终请求仍受模型／范围、body、方法、媒体类型及 header 检查；这些要求见 [HTTP-F2 契约](../design/engineering/CRED-HTTP-F2-MODEL-SCOPE-PLAN.md)。不因单个 helper 的容量或一次测试推导整个入口的能力。重放状态为进程内状态，不是持久防重放服务。

开发空间 Apply 不自动登录账号或打开窗口；窗口关闭不注销账号，账号注销不删除账号对象、ACL 或资料。共享桌面上的受管登录不是独立 RDP 桌面。真实账号、ACL 拒读、保存取消和跨机闭环需独立实测。

## 5. 按变更范围验证

日常界面修改构建受影响 Debug 目标，再跑一次中英同屏冒烟：

```powershell
cmake --build --preset debug --target CredLedger cred_ui_tests cred_workspace_contract_tests --parallel
ctest --preset debug -L ui-smoke --output-on-failure
```

行为变化追加相关现有专项。完整列表由 CMake 和[测试地图](../../tests/INDEX_1.md)维护，不手工固定总数；可先用 `ctest --preset debug -N` 查看已配置测试。配置未发现 Node 时相关测试不会注册，不能把较少测试数当完整覆盖。

| 领域 | 代表性现有测试 |
|---|---|
| GUI／契约 | `cred_ui_tests`、`cred_workspace_contract_tests` |
| 文件与授权 | `cred_folder_validation_tests`、`cred_entity_write_tests`、`cred_grants_tests`、`cred_grant_write_tests` |
| Git／SSH／Broker | `cred_git_tests`、`cred_ssh_tests`、`cred_broker_tests`、`cred_broker_cli_tests`、`cred_broker_http_tests` |
| 开发空间 | `cred_desktop_account_tests`、`cred_desktop_account_cli_tests`、`cred_ai_workspace_module`、`cred_workspace_native`（执行目标为 `cred_workspace_native_tests`） |

阶段收尾或相应风险要求时执行完整 Release 构建及合成验收：

```powershell
cmake --build --preset release --parallel
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/acceptance.ps1 -BuildDir build/vs -Configuration Release -SkipBuild -SkipLive
```

验收脚本默认配置为 Debug，会在未指定 `-SkipLive` 时读取其 `CredFolder`（历史默认 `D:\Backup\creds`）。常规开发明确使用 `-SkipLive`，不复制机器默认路径作为测试授权。`-SkipBuild` 只用于已有对应构建；脚本运行 CTest，并在 `build/acceptance-<时间>` 创建合成夹具、启动测试 Broker／GUI、收集结果，结束时收尾自身进程。它不等于真实账号、provider、安装／升级／卸载验收。

2026-11-26 01:30 CST 记录的 Release SkipLive 58/58 是该源码与环境的历史结果，见 STATUS；不是后续修改自动通过的保证。失败记录应保留，先限定调查范围，再决定重跑，不以专项 PASS 替代失败全量。

文档检查由本批维护者统一运行；共享指南源变更通常需生成并检查阅读页：

```powershell
node scripts/dev/generate-guide.mjs
node scripts/dev/generate-guide.mjs --check
node scripts/checks/structure-check.mjs
git diff --check
```

功能地图或复用工具变更另按 AGENTS 运行对应检查。导航检查只验证链接／清单，不能冒充契约或业务验证。只有本批文档修改时，无需重复产品构建与全套实机测试。

## 6. 截图、打包与交付

`examples/creds-demo` 当前契约登记十五个集合；不要沿用早期九集合或固定记录数量。示例只能用于合成验证，截图使用副本。现有产品图与 GIF 是带日期的历史原生 UI 渲染；方法、局部处理和实际来源见[图片说明](../images/README.md)，不称为当前实时桌面或 provider 演示。

[Windows 分发](CRED-WINDOWS-DISTRIBUTION.md)维护三 EXE、Node、许可证和模板载荷。公开用户从已发布 GitHub Releases 取对应附件；私人 Gitea 和本机 `.8` 是开发证据，不能据本机编译成功宣称已公开发布。安装编译不执行安装器，更新源代码后旧包不会自动更新。

提交、推送、发布及真实系统变更仅按用户授权范围执行。保留用户未提交修改；不包含 build、凭证、真实日志、私钥、个人配置或秘密截图。代码规模、修订、测试、人工确认与发行状态分别记录。

## 7. 历史实现记录的读法

本手册已将早期阶段播报收敛为当前操作说明，原始命令、计数和失败继续保留在既有回执，不改写历史结论：

- [OPT-02 回执](../log/OPT-02-EXECUTION-RECEIPT.md)：R8 配置界面、早期页面缓存与 R67 备份等阶段背景。
- [OPT-04 回执](../log/OPT-04-EXECUTION-RECEIPT.md)：删除旧后端、目录迁移、阶段命名、共享主表及开源替换；其中旧 JSON 代理与程序旁 workspaces 描述不代表当前格式。
- [结构执行回执](../log/STRUCTURE-EXECUTION-RECEIPT.md)：后续原生开发空间、布局修复、复用及 Release 合成验收。
- [HTTP-F2 回执](../log/HTTP-F2-EXECUTION-RECEIPT.md)：已签名正文及模型／范围检查的变更证据。

开放设计问题查[复用讨论](../design/engineering/CRED-REUSE-DESIGN-DISCUSSION.md)；实机待验收查 STATUS。已实现、待改进、历史通过和人工已审是不同状态。
