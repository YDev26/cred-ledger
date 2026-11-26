# CredLedger 目录与文件结构优化提案

> 路径：`docs/design/engineering/CRED-REPOSITORY-STRUCTURE-PROPOSAL.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-REPOSITORY-STRUCTURE-PROPOSAL.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

日期：2026-11-17。状态：结构方向已采纳，本批已实施；验收边界见执行回执。核对代码基线：`29b65b2`。

> 执行交接更新：用户已接受适配方向与十项例外建议，要求独立会话实施。本文保留结构设计依据；本批具体选择、阶段、待办与验证以[执行计划](CRED-STRUCTURE-EXECUTION-PLAN.md)为准。迁移结果见执行回执。

> 扩展参考：[可借鉴设计清单](CRED-DESIGN-REFERENCE-CATALOG.md)完整列出参考注册表的 49 项思想、16 项补充机制和七个待比较选择。本文的目标树是其中一种组合，具体取舍由用户判断。

**本轮先确定根目录，再确定下一层的职责和阅读路线。推荐目标为根目录 14 项：10 项普通入口与容器，4 项点号开头的工具配置。** 文档正文与注释使用中文，文件名、路径、标识符与执行指令使用英文。

本轮交付的是可审阅的结构设计。以下目标路径均为规划；实际文件仍在原位置。文中的现状链接指向可打开的现有文件，目标目录树与迁移表中的路径用代码标识，避免把尚未创建的文件写成有效链接。

**设计依据与现状**

参考 DevelopmentExample 的 [架构思想注册表](../../../../DevelopmentExample/docs/spec/10-architecture-ideas-registry.md)：A-06/A-09 的根目录与认知负担、A-07 的入口职责、A-10/A-11 的逐层索引、A-17 的唯一可编辑源、A-25 的语言分工。这里按 CredLedger 的 C++/Windows 工程情况取舍，不整套复制其模板、档位或内部台账。参考链接依赖两个仓库在同一父目录的当前布局。

本次盘点时：

| 位置 | 当前结构 | 对首次理解的影响 |
|---|---|---|
| 根目录 | 共 15 项；点号开头 4 项，其余 11 项 | 已低于 16；新增 `AGENTS.md` 前需要重新安排，避免直接增长到 16 |
| `CredLedger/` | `src/`、`resources/`、`vendor/` | 产品名没有直接说明它是源码容器，多一层才能看出职责 |
| `CredLedger/src/` | 69 个直接文件，另有 `cred/` | UI、入口、控制器、公共控件并列，功能归属需要逐文件辨认 |
| `docs/` | 84 个直接文件，另有 `images/`；含首版技术提案 | 手册、模型、计划、回执、旧版本混排，历史状态容易被当成当前状态 |
| `scripts/` | 网关运行实现、客户端配置、验收、迁移、开发辅助混排 | 文件扩展名相同，实际承担的产品职责不同 |
| 根 `cmake/` | 一个 `CredFoundation.cmake` | 可以随构建辅助一起下沉，减少根层独立概念 |

数字是本次盘点快照，后续以实际目录为准。根项计数包含 `.git/`、`.vscode/`、忽略的 `build/` 等实际直接子项；点号命名仅用于说明分组，不假定操作系统一定隐藏这些项目。

**一、根目录：推荐 14 项**

```text
cred-ledger/
├─ README.md                 英文展示与人类访问入口
├─ AGENTS.md                 英文执行契约与开发入口
├─ CMakeLists.txt            CMake 项目入口
├─ CMakePresets.json         共享构建、测试配置
├─ src/                     产品源码、资源、内置依赖
├─ tests/                   测试与专用测试数据
├─ docs/                    中文说明、设计与状态记录
├─ examples/                可体验的虚构示例
├─ scripts/                 构建、检查、配置、迁移工具
├─ build/                   本机生成物，不入库
├─ .git/                    Git 元数据
├─ .vscode/                 共享编辑器配置
├─ .gitattributes           文本、编码与换行约定
└─ .gitignore               生成物与本机数据排除规则
```

数量变化：当前 15 项，`CredLedger/` 改为 `src/` 不改变数量；根 `cmake/` 和 `build.bat` 归入 `scripts/build/` 减少 2 项；新增 `AGENTS.md` 增加 1 项，得到 14 项。未生成 `build/` 的新克隆通常为 13 项，具体仍按本机实际计数。

| 根项 | 为什么需要在根 | 进入后首先看什么 |
|---|---|---|
| `README.md` | 仓库平台默认展示入口，回答项目用途并引导中文说明 | 中文 `docs/README.zh-CN.md` |
| `AGENTS.md` | 编码工具约定的执行入口，集中构建命令、工作边界和交付要求 | 同一份中文说明，再按任务选域 |
| `CMakeLists.txt` | `cmake -S .` 的标准构建锚点 | 项目声明、目标装配；复杂辅助下沉 |
| `CMakePresets.json` | IDE、开发者与自动化发现共享预设的标准位置 | `vs2022-x64`、`debug`、`release` |
| `src/` | 直接回答“产品实现在哪里”，所有随产品运行的自有实现有统一归属 | `src/INDEX_1.md` |
| `tests/` | 直接回答“如何证明行为正确”，与产品实现分开查找 | `tests/INDEX_1.md` |
| `docs/` | 承载解释与依据，使根入口保持短而清楚 | `docs/README.zh-CN.md` 与 `docs/INDEX_1.md` |
| `examples/` | 提供能直接体验的虚构数据，首次使用不必先理解测试夹具 | `examples/INDEX_1.md` |
| `scripts/` | 工程和运维工具有可发现的统一入口 | `scripts/INDEX_1.md` |
| `build/` | 保留现有构建输出路径，便于清理与定位程序；与源码分开 | 需要运行或排障时才看对应配置目录 |
| `.git/` | Git 自己管理的仓库元数据 | 通过 Git 命令操作 |
| `.vscode/` | VS Code 按固定目录发现调试与任务配置 | `tasks.json`、`launch.json` |
| `.gitattributes` | Git 按固定位置应用文本属性 | 修改编码、换行约定时查看 |
| `.gitignore` | Git 按根规则排除生成物与本机文件 | 新增生成路径时核对 |

这里保留 `scripts/`，便于延续现有使用习惯；构建辅助归入 `scripts/build/`，根 CMake 仍可按显式路径加载模块。`resources/` 与 `vendor/` 归属于产品源码，因此留在 `src/` 内，无需再占两个根项。

“少于 16”按最多 15 项理解。14 项留下一个增长位置；将来增加 `LICENSE` 会到 15，再增加 `.github/` 等入口时需要重新评估整体布局。工具自动生成的 `.vs/`、`CMakeUserPresets.json` 也会占用实际根项，应识别并配置其位置或重新安排，不能靠忽略文件把计数隐藏掉。源码结构提案本身不修改用户本机配置，也不选择许可证。

**二、下一层：每个容器只回答本层的问题**

下面给出目标的直接子项。索引正文使用中文；每个索引负责本层清单、职责和下一跳，完整下层清单由下层维护。根入口不重复全仓树。

**`src/`：产品由哪些部分构成**

```text
src/
├─ INDEX_1.md       源码地图、入口与模块阅读顺序
├─ host/            程序启动、装配与生命周期
├─ ui/              Windows 界面、交互、布局与显示
├─ core/            凭证夹、授权、签发等共享业务实现
├─ adapters/        HTTP、管道、Windows、Git 与网关接入实现
├─ legacy/          仍需兼容的旧版本实现
├─ resources/       RC、图标和资源标识
└─ vendor/          随源码保存的第三方依赖
```

| 子项 | 现有代码的主要来源 | 边界与阅读重点 |
|---|---|---|
| `host/` | `main.cpp`、应用装配、CLI 入口部分 | 先了解“怎样启动与装配”；`AppWindow` 的消息/窗口部分按职责留在 UI |
| `ui/` | `CredFolderUi`、各 Dialog/Controller、`Ui*`、托盘界面 | 界面组织与交互；后续可按 workspace/access/shared 分组，本轮不展开每个控件 |
| `core/` | `cred/` 中的模型、grants、签发、编辑等业务 | 先列现有能力及其依赖；纯策略、用例、存储的进一步分离留给后续内部架构设计 |
| `adapters/` | native endpoint、broker 接入、HTTP transport、Git/平台代码，以及运行中的 Node 网关 | 按接入方式查找；Node/Python 也可能是产品实现，扩展名不决定它属于辅助脚本 |
| `legacy/` | 现 `cred_legacy` 目标涉及的旧模型/值库代码，以及保留的旧 CLI 实现 | 维护旧行为时阅读；当前 CLI 的新功能不会因文件名叫 CLI 就整体变成 legacy |
| `resources/` | 现有 `.rc`、`.ico`、`.svg`、`resource.h` | 参与产品构建的资源；手册截图放 `docs/images/` |
| `vendor/` | 当前六个依赖目录 | 索引标明“实际使用/历史保留/待核实”；不能仅凭目录存在就声称参与构建 |

当前一些文件同时包含入口、业务和 I/O，尤其 `CredCli.cpp`、`CredBroker.cpp`、`CredFolderModel.cpp`。它们的最终归属需要逐文件确认，拆分前每个文件只保留一个实际位置，不复制到多个目录。本层分类也不意味着立即新建同名 CMake 库；目录迁移和行为重构分别审阅。

**`docs/`：先了解项目，再按任务阅读**

```text
docs/
├─ README.zh-CN.md   中文项目说明：用途、边界、使用/开发路线
├─ INDEX_1.md        文档目录地图，各域只有一份清单
├─ manuals/         使用、运维、开发手册
├─ design/          当前设计、数据契约与明确标记的提案
├─ log/             当前状态入口及带日期的历史记录
└─ images/          文档截图与插图
```

| 子项 | 主要承接内容 | 维护规则 |
|---|---|---|
| `README.zh-CN.md` | 当前项目总览与根 README 中稳定的项目说明 | 中文说明为源；根英文 README 只提供展示与跳转，避免两处分别维护同一结论 |
| `INDEX_1.md` | 当前 `docs/README.md` 的导航职责 | 只列直接子项并解释选域，不继续展开几十份专题 |
| `manuals/` | 用户、运维、开发手册及英文 quick start | `INDEX_2.md` 先按“使用/部署/开发”分流；翻译注明对应中文源 |
| `design/` | 数据模型、授权边界、UI 设计、目标架构及本提案 | `INDEX_2.md` 按 data/access/ui/engineering 等主题逐步组织；每篇标明已采纳、提案或被替代 |
| `log/` | 状态板、交接、ROUND 计划和回执 | 稳定入口 `STATUS.md` 维护当前状态；历史按原日期/轮次保留，入口指向最新相关记录 |
| `images/` | 现有手册图片 | 索引记录用途、引用者和虚构数据来源；不混入程序图标 |

中文项目说明直接放 `docs/README.zh-CN.md`，比参考项目的 `docs/i18n/README.zh-CN.md` 少一层。当前只需要一份中文项目源和英文展示入口，暂不引入独立 `i18n/` 容器；未来翻译规模变化时再评估。

`README.zh-CN.md` 负责“我该走哪条路线”；`INDEX_1.md` 负责“这一层有哪些内容”；正文负责解释具体设计。任务路线可以直接跳到已明确的目标入口，逐层索引负责浏览发现，两者无需强制使用相同跳转深度。完整列表只维护一处。

**`tests/`：按被验证对象组织**

| 直接子项 | 负责什么 | 现有材料示例 |
|---|---|---|
| `INDEX_1.md` | 测试地图、命令、前置条件与覆盖范围 | 将现有 CTest 目标关联到行为，而非只列数量 |
| `core/` | 模型、授权、签发、编辑等核心行为 | grants、grant writer、edit commands 测试 |
| `integration/` | CLI、broker、native、Node、脚本之间的协作 | broker HTTP/auth、gateway、adapter、session 测试 |
| `ui/` | 隐藏窗口、DPI、locale、交互回归 | `cred_ui_tests`、`ui_dpi_tests`、现有 ROUND UI 测试 |
| `fixtures/` | 测试专用假实现、输入与共享辅助 | `fake_git.cpp`、synthetic ledger、loopback transport |
| `legacy/` | 旧接口与旧数据行为的兼容验证 | 对应旧 ledger/值库与 Python CLI 的测试 |

目录按职责归类，不先改 ROUND 文件名；其中混合的用例在后续维护时逐步按功能拆分。测试不能因移到 `core/` 就被视为无 I/O，索引仍应如实标出临时文件、外部程序与平台依赖。

**`scripts/`：按操作目的找工具**

| 直接子项 | 负责什么 | 现有材料示例 |
|---|---|---|
| `INDEX_1.md` | 工具入口、作用与运行条件 | 区分只读检查、写入配置、修改数据等实际行为 |
| `build/` | 人类构建包装与构建辅助 | 根 `build.bat`、`cmake/CredFoundation.cmake`；模块可置于 `build/cmake/` |
| `checks/` | 仓库检查、合成验收与实机验收入口 | `verify-*`、`acceptance.ps1`、`player-acceptance.ps1` |
| `setup/` | 客户端配置、隔离环境配置、启动包装 | `configure-*`、`write-opencode-config.ps1`、`4b-lite/`、`run-gateway.ps1` |
| `migrate/` | 显式的数据修正与版本迁移工具 | `migrate-*`、`unify-fields.mjs`、`complete-account-fields.mjs` |
| `dev/` | 开发期辅助 | 图标生成、demo 生成、Git hooks 与安装器 |

运行组件 `cred-gateway.mjs`、model policy、response redactor 计划归入 `src/adapters/` 的同一网关子目录；启动包装可留 `scripts/setup/`。`cred.py` 等旧产品实现归入 `src/legacy/`，其安装包装与实现通过明确路径关联。`apply-ai-plan.mjs` 等业务执行脚本需检查调用链后决定具体归属，不因名字中有 script 就自动归入辅助。

**`examples/`、`build/` 与工具目录**

| 目录 | 下一层设计 | 阅读方式 |
|---|---|---|
| `examples/` | `INDEX_1.md`、`creds-demo/`、`opencode-draft.json` | 保留已有 demo 路径；先读索引选择体验，再读 demo 说明；单个配置样例暂不额外包一层目录 |
| `build/` | 沿用当前 `vs/` 等生成目录，历史本机产物不视为源码结构 | 通过 CMake Presets 与开发手册定位；不要求给生成目录维护索引 |
| `.vscode/` | 保留现有 tasks/launch/settings 等配置 | 只按任务核对工作目录、源码路径和程序路径，不额外新增解释文档 |
| `.git/` | 由 Git 管理 | 不展开人工目录方案，也不纳入文档索引树 |

索引按实际层级命名：根下一层使用 `INDEX_1.md`，再下一层使用 `INDEX_2.md`。有选择、解释需求的目录才建立索引；生成目录、Git 内部和第三方库内部沿用其工具约定。现有 `examples/creds-demo/README.md` 可继续作为面向体验者的说明，不为形式一致重复建立相同内容。

**三、阅读路线：每次只带走完成任务所需的上下文**

以下为迁移后的目标路线；迁移前仍使用现有 [文档导航](../../README.md)。

| 人与任务 | 推荐路线 | 到哪里可以停止 |
|---|---|---|
| 第一次了解项目 | 根 `README.md` → `docs/README.zh-CN.md` | 能说清用途、边界、源码/文档/验证入口即可 |
| 中文读者直接了解项目 | `docs/README.zh-CN.md` | 无需先读英文执行契约 |
| 先体验功能 | 中文项目说明 → `examples/INDEX_1.md` → demo 说明 | 能启动虚构示例并完成目标操作 |
| 日常使用与部署 | 中文项目说明 → `docs/manuals/INDEX_2.md` → 对应手册 | 查到具体操作和限制 |
| 首次开发 | `AGENTS.md` → 中文项目说明 → `src/INDEX_1.md` → 目标模块 | 了解该模块入口、职责、关联测试 |
| 修改授权功能 | 开发入口 → `docs/design/INDEX_2.md` 的 access 域 → `src/core/` / 对应 adapter → 相关测试 | 覆盖该变更的约束、调用者与验证范围 |
| 查看进度或接手 | 中文项目说明 → `docs/log/INDEX_2.md` → `STATUS.md` → 必要交接 | 识别当前完成项、待办和证据，不通读全部 ROUND |
| 构建或排错 | `AGENTS.md` 的命令 → `CMakePresets.json` → 必要时 `scripts/build/` / 开发手册 | 找到当前配置的输入、输出和错误来源 |

执行契约用英文写清动作；中文说明解释理由。代码注释解释不变量、边界与取舍，命令和符号保持英文原样；不要求每段中英重复。语言分工不改变已确认的决策与提案之间的区别。

**四、从现有结构迁移的次序与检查点**

| 顺序 | 结构调整 | 需要同时核对的引用 |
|---|---|---|
| 1 | 建立短 `AGENTS.md`、中英文入口分工和各域导航 | 根计数：先下沉构建辅助，再新增根入口；暂不填充空目录 |
| 2 | 根 `cmake/`、`build.bat` → `scripts/build/` | CMake include、批处理自身工作目录、README 命令；包装统一调用已有 Presets，核对旧输出路径兼容 |
| 3 | `docs/` 按 manuals/design/log 归属迁移 | 文档相对链接、图片路径、中文源/展示副本关系；保留历史内容与时间，不自动把旧设计升级为现行规则 |
| 4 | `CredLedger/` → `src/` 并按职责归类 | CMake source/include/PCH/RC 路径、VS Code 配置、生成脚本、安装/打包引用 |
| 5 | 区分脚本中的产品实现与操作包装；测试归类 | Node 相对 import、`$PSScriptRoot`、`%~dp0`、CLI/helper 路径、测试夹具与脚本互调 |
| 6 | 更新导航并验证实际路径 | 全部链接与脚本入口、Debug/Release 构建和相关回归、目标计数 |

这些路径依赖已在源码中发现：`run-gateway.ps1` 从同目录找网关；`player-acceptance.ps1` 假定父目录为仓根；`cred-git-helper.cmd` 固定引用 `build/bin/Debug`；Git hook 安装器设置 `scripts/git-hooks`，hook 内还匹配旧 vendor 路径。迁移必须逐项适配；已安装 helper、hook、计划任务中的仓外引用需要单列迁移说明，不能仅凭仓内编译通过就宣称完成。

目标根保持 14 项，不把长期兼容包装重新放回根凑成第二套入口。需要过渡时记录其具体位置与退出条件。当前目录搬迁只在设计中列出，尚未执行。

结构验收以实际可用性为准：根实际直接子项少于 16；每个新增容器都有可解释的职责与现有内容；同一实现不复制到两个目录；当前文档与历史记录能区分；入口和索引链接可打开；原构建、示例、验收与客户端配置路径可追踪。代码内部服务如何拆分，将在结构方案之后继续设计。

**与首版提案的关系**

[首版技术提案](CRED-ARCHITECTURE-OPTIMIZATION-PROPOSAL.md)保留原始英文分析，作为后续内部模块讨论的背景。本轮以本文为目录结构提案入口；它不代表用户已经采纳所有目标路径。将结构设计单列，是为了让本轮阅读停留在根目录与下一层，同时保留首版依据；后续由维护架构的开发者随结构决策更新本文。

## 本批实施补充

已按执行计划建立 docs/templates（决策、模块契约、验收回执空壳与虚构短实例）、docs/guide（Markdown 来源、外置模板、生成页面与摘要 manifest）。原目标树保留为设计依据；实际清单由各层 INDEX 维护。已接受原则与 N-01～N-10 的调整/暂缓记录保留于参考清单；实施事实见单一回执，项目当前状态见 STATUS。
