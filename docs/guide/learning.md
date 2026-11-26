# 学习与分层审阅路线

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 文件版号：v2 · 状态：当前阅读源 · 读者：人 / AI · 来源：[开发手册](../manuals/CRED-DEV-MANUAL.md)、[统一契约参考](../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)、[源码地图](../../src/INDEX_1.md)、[设计思想参考清单](../design/engineering/CRED-DESIGN-REFERENCE-CATALOG.md)。本文负责教学和审阅方法；接口定义仍由专用契约维护，验证状态仍以 [STATUS](../log/STATUS.md) 为准。

## 0. 正式审阅前：先看全貌，再理解与讨论

接续进度（2026-11-26）：双语README已补早期测试提示，用户选择Apache-2.0并指定独立本地候选位置；说明见[发行准备](../manuals/CRED-RELEASE-PREPARATION.md)。新增窗口类型防护后产品为221份、31,047行；原崩溃的OPT-02专项221项及双语冒烟通过，默认90秒完整UI套件仍超时，不能写作完整验收通过。历史分层认可和下述集中修复统计保留原批次口径，最新结果以[STATUS](../log/STATUS.md)和[接续回执](../log/STRUCTURE-EXECUTION-RECEIPT.md#2026-11-26-接续崩溃修复与独立仓库准备)为准。

2026-11-26，用户已基本认可全部代码层及19份资源，首轮分层讲解完成。按用户要求进入集中修复，当前31,044行／221份产品代码；修复前30,751行的认可记录保留，本轮修复另列供复核。当前结果见[集中修复07](#集中修复07审阅问题修复与验证)。钥匙托盘图标右下角与钥匙齿形协调列为后续优化，本轮未改图形。真实环境、最终发布及独立仓库仍分别处理。

### 当前阅读位置

| 文档 | 本轮状态 | 下一步 |
|---|---|---|
| [AGENTS.md](../../AGENTS.md) | 用户确认基本完成 | 变更相关约定时复核 |
| [英文README](../../README.md) | 用户确认基本完成 | 保留发布语境、双语入口与产品图示 |
| [中文README](../README.zh-CN.md) | 用户确认基本完成 | 保持精简开发导航 |
| [已确认设计阅读入口](../design/CRED-CONFIRMED-DESIGN.md) | 用户基本认可，本轮进入下一份 | 后续变化按影响复核 |
| 本轮其余核心文档与4份配套说明 | 用户确认文档阶段大致审完 | 随代码发现回查，不要求逐篇重复确认 |
| [L0入口层](../../src/pipeline/L0-Pre/INDEX_3.md) | 用户基本认可：4文件、1,355行 | 以后改动时按来源摘要复核 |
| [L5工作区装配层](../../src/pipeline/L5-Workspace/INDEX_3.md) | 用户基本认可：8文件、1,597行；已知待复现项保留 | [上一批讲义](#层级审阅02l5工作区装配层) |
| [L1核心规则层](../../src/pipeline/L1-Core/INDEX_3.md) | 用户基本认可：16文件、1,069行 | [上一批讲义](#层级审阅03l1核心规则层) |
| [L2共享能力层](../../src/pipeline/L2-Common/INDEX_3.md) | 用户基本认可：70文件、7,682行；已知问题保留 | [上一批讲义](#层级审阅04l2共享能力层) |
| L3与L4功能层 | 用户基本认可：123文件、19,048行；F-01至F-14等问题保留 | [上一批讲义与问题表](#层级审阅05l3与l4功能层) |
| 产品资源与默认配置 | 用户基本认可：19份；钥匙齿形列为后续优化 | [资源讲义与完整入口](#集中审阅06产品资源与默认配置) |
| 集中修复与验证 | 已修复事项、验证结果及剩余边界 | [当前批次](#集中修复07审阅问题修复与验证) |

入口结论的版本见[入口回执](../log/STRUCTURE-EXECUTION-RECEIPT.md#2026-11-26-入口文档基本完成与下一份设计审阅)，设计入口及目录契约的当前摘要见[目录契约审阅回执](../log/STRUCTURE-EXECUTION-RECEIPT.md#2026-11-26-设计入口基本认可与目录契约审阅)。文档标题中的“已确认”指其历史设计来源，不自动构成本轮认可。

### 文档批量整理清单

本批按三个并行小组核对核心文档，另补齐公开使用说明。**原核心16份：4份此前基本认可，12份本批整理；另更新4份配套文档。用户随后确认本轮20份主要文档大致审完，文档阶段收尾。** 以下16行是本批修改清单，加上未在本批重改的4份入口，共同构成本轮20份范围；并非仓库所有Markdown。这里不把全仓历史记录、索引、专项设计都算作新的必读文档。

下表列出16份本次正文变更，合计2,645物理行、54,092汉字及10,975英文词／标识符。行数含示例和空行；汉字逐字、英文及代码标识符按连续字符段计，均不是token。先读配套用户说明和下面的共性问题，再按兴趣展开契约，可避免重复通读相同规则。

| 分组 | 文档 | 行数 | 本次整理重点 |
|---|---|---:|---|
| 数据与配置 | [目录契约](../design/data/CRED-FOLDER-CONTRACT-DESIGN.md) | 204 | 15集合、必填、稳定ID、引用及消费者边界 |
| 数据与配置 | [统一接口参考](../manuals/CRED-JSONL-CONTRACT-REFERENCE.md) | 162 | 输入输出、当前路径、dry run副作用和入口差异 |
| 数据与配置 | [权限目录](../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) | 165 | 十列表格、应用关联、事件分区与展示资料 |
| 数据与配置 | [配置归属](../design/engineering/CRED-CONFIGURATION-OWNERSHIP.md) | 51 | 当前默认值、实际来源、写入职责与历史隔离 |
| 接口与执行 | [Broker协议](../design/access/CRED-BROKER-v0.md) | 237 | 请求白名单、认证、退出码、重放及审计 |
| 接口与执行 | [HTTP RPC](../design/access/CRED-BROKER-HTTP-RPC.md) | 428 | 请求限制、流式协议、脚本参数及历史示例 |
| 接口与执行 | [机器接入](../manuals/CRED-AI-INTEGRATION.md) | 107 | Node／Broker／CLI选择、模型引用和副作用 |
| 接口与执行 | [中转与Git](../manuals/CRED-JSONL-PROXY-GIT.md) | 147 | 引导、实例启停、URL／scope和路径解析 |
| 架构与交付 | [开发手册](../manuals/CRED-DEV-MANUAL.md) | 145 | 当前模块、构建入口、保留命令与验证范围 |
| 架构与交付 | [共享工作区](../design/ui/CRED-JSONL-WORKSPACE-DESIGN.md) | 140 | 四功能共享UI与开发空间的职责区别 |
| 架构与交付 | [开发空间配置](../design/engineering/CRED-AI-DESKTOP-PROVISIONING.md) | 277 | 原生Plan／Apply、账号与窗口、三EXE交付 |
| 架构与交付 | [Windows分发](../manuals/CRED-WINDOWS-DISTRIBUTION.md) | 86 | GitHub发布语境、完整载荷和未验收项 |
| 使用与维护 | [项目总览](../manuals/CRED-PROJECT-OVERVIEW.md) | 52 | 产品用途、实际能力和图示入口 |
| 使用与维护 | [中文用户手册](../manuals/CRED-USER-MANUAL.md) | 241 | 按任务组织，清理多轮追加的旧设置与重复说明 |
| 使用与维护 | [英文快速开始](../manuals/CRED-USER-QUICKSTART.en.md) | 62 | 安装、演示、记录、权限、中转及Git的短流程 |
| 使用与维护 | [运维手册](../manuals/CRED-ADMIN-MANUAL.md) | 141 | 同源三EXE、完整备份、恢复、ACL与故障交接 |

建议集中复核分两种深度：先浏览产品总览、用户流程和下列问题，约30–60分钟；完整阅读16份正文并讨论契约，可暂按4–8小时安排。两者都是未实测的计划范围，不把前者当作全部协议细节已审。若只检查本批变化，可先用文档差异视图，再展开关联条目。

**仍需跟进的实现／发行事项，不是待补写正文：**

1. Node支持的模型服务引用与C++保存校验未完全对等；authority默认转换、JSON／网络目标检查、响应限制也有入口差异。协议文档已分别注明，不能宣称两者具有完全相同保证。
2. 普通记录和grant都有写入保护，但授权目录聚合不是跨文件原子快照；个人设置比较后替换仍有竞态窗口。审计也不是所有路径都保证成功。
3. Broker流式调用在开始前普通拒绝JSON的映射、超时覆盖范围仍有限制，已写入接入说明。
4. 正式发布前统一CPack与Inno版本来源，验证最终安装／升级／卸载载荷。历史包成功不代表当前待发布包已验收。
5. 当前账号／ACL、真实客户端及提供方、多屏与滚动等实机验证继续在STATUS跟踪；本文不把旧机器记录当作当前通过。

上述差异继续保留在实现／发行待办中，不因文档阶段结束而消失。现在从L0入口沿调用链阅读产品代码。测试、工具和构建继续由编码助手核查，不重新列为必要人工逐文件审阅项。独立发布仓库从共同确认的快照建立，不要求重复审核开发提交历史。

### 分层审阅清单与当前工作量

当前只有CredLedger这一个项目。2026-11-26按manifest的自有代码清单重读磁盘，总共221份代码；L0＋L5＋L1＋L2＋L3/L4全部221份已获用户基本认可，不再有等待首轮讲解的代码层；已登记问题仍待处理。当前19份JSONL／图形资源集中核对，不与代码重复计数。测试、工具、构建和vendor不混入下面的代码数量。下表是产品总量，不是把已认可层重新算成待审。

| 建议顺序 | 层级大组 | 代码文件 | 物理行 | 汉字 | 英文词／标识符 | 集中审阅重点 |
|---|---|---:|---:|---:|---:|---|
| 1 | L0 入口 | 4 | 1,355 | 2,502 | 5,207 | GUI生命周期、CLI参数与分派、凭据协议输出 |
| 2 | L5 工作区装配 | 8 | 1,597 | 2,062 | 11,505 | 窗口、导航、首次向导、事件和后台任务收尾 |
| 3 | L1 核心规则 | 16 | 1,069 | 3,750 | 3,540 | 授权判定、时间、模型与脱敏的纯规则 |
| 4 | L2 共享能力 | 70 | 7,682 | 16,105 | 40,523 | 数据读取、修订／锁、公共编辑器、平台与资源寿命 |
| 5 | L3功能与内部L4阶段 | 123 | 19,048 | 31,694 | 92,932 | 六个功能的输入、业务流程、实际写入及运行边界 |
| 合计 | 自有产品代码 | 221 | 30,751 | 56,113 | 153,707 | L0＋L5＋L1基本认可；余193份、26,730行 |

L4是L3功能内部的阶段编号，不单独形成另一套重复审阅。L3分区为：凭证18份／4,336行；权限30份／4,129行；中转44份／6,742行；Git 14份／1,399行；偏好4份／169行；开发空间13份／2,273行。它们属于同一层的六个章节，不要求逐文件回复“下一份”；较大层可分段讲解而沿用同一批问题清单。

每批先给该层职责图、全部文件及调用关系，然后集中解释正常流程、失败分支和关键不变量，最后汇总“已核对／需修复／需用户判断／未验证”。助手仍逐文件核对防止漏项，用户集中看整层结论；按层认可覆盖实际讲解和记录的范围，不用一张概览代替未读代码。跨层调用先解释接口，进入对应层时再详读实现，已讲内容不重复。

第一轮概览与重点讨论暂估：L0约45–90分钟，L5约45–90分钟，L1约45–90分钟，L2约2–4小时，L3/L4约4–8小时，总约8–16.5小时。这是按层理解与重点讨论的未实测安排，不代表30,751行已被人工逐行审计；详细问题追查、修改和复核另计，随第一批实测校准。

### 已基本认可：L0入口层

| 文件 | 行数 | 在本批解释什么 |
|---|---:|---|
| [L0-Gui.cpp](../../src/pipeline/L0-Pre/L0-Gui.cpp) | 73 | 启动参数、DPI／COM、日志、普通／仅代理模式及退出 |
| [L0-Cli.cpp](../../src/pipeline/L0-Pre/L0-Cli.cpp) | 1,083 | 命令行解析、命令分派、调用共享用例、结果和副作用 |
| [L0-AuthCli.h](../../src/pipeline/L0-Pre/L0-AuthCli.h) | 39 | Git／SSH适配输入输出及调用约定 |
| [L0-AuthCli.cpp](../../src/pipeline/L0-Pre/L0-AuthCli.cpp) | 160 | 协议读取、凭证夹／placement检查和受控凭据输出 |

```text
GUI：参数 → DPI／COM／日志 → L5 RunApplication → 后台任务与资源收尾
CLI：Unicode参数 → Options → 命令分派 → L3／L2共享用例 → 结果／退出码
Git／SSH helper：协议输入 → 加载与位置检查 → 凭证解析 → 规定的stdout
```

重点合并为四个问题：入口是否重复业务规则；GUI／CLI参数失败是否清楚；stdout含秘密时是否保持协议边界；保存／dry run／查询的副作用是否准确区分。用户在此批次后表示基本没问题，按范围记为基本认可。此前只有范围盘点、部分预读及L0-Gui讲义，不能倒写成助手已完成L0所有分支测试或人工逐行审计。

### 层级审阅02：L5工作区装配层

**上一批：8份文件、1,597物理行、2,062汉字、11,505英文词／标识符；用户已基本认可，已记录的待复现项保留。** 本层把入口交来的参数、窗口、页面和任务组织成可使用的程序。它调用领域功能，不在这里重新定义授权、凭证或Git协议。下面按一组完整流程阅读，不需要逐文件回复“下一份”。

#### 本层文件及职责

| 文件 | 行数 | 读它需要理解的内容 |
|---|---:|---|
| [L5-AppWindow.h](../../src/pipeline/L5-Workspace/L5-AppWindow.h) | 23 | 创建窗口和运行消息循环的外部接口；Context与Options从L0传入 |
| [L5-AppWindow.cpp](../../src/pipeline/L5-Workspace/L5-AppWindow.cpp) | 880 | 会话、导航、共享页面、后台目录读取、中转状态与应用退出的装配 |
| [L5-WelcomeUi.h](../../src/pipeline/L5-Workspace/L5-WelcomeUi.h) | 14 | 创建首页和计算首页最小内容高度 |
| [L5-WelcomeUi.cpp](../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp) | 337 | 首页测量／绘制、原生按钮、键盘和辅助阅读；向宿主发命令 |
| [L5-InitializationGuide.h](../../src/pipeline/L5-Workspace/L5-InitializationGuide.h) | 22 | 向导返回的值结果与完成记录接口 |
| [L5-InitializationGuide.cpp](../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp) | 149 | 创建／已有／演示／跳过的唯一向导及完成状态读写 |
| [L5-WorkspaceSeed.h](../../src/pipeline/L5-Workspace/L5-WorkspaceSeed.h) | 23 | 工作区创建、演示副本和配套资料生成接口 |
| [L5-WorkspaceSeed.cpp](../../src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp) | 149 | 模板校验、缺失文件创建，以及调用权限／中转／Git的派生逻辑 |

#### 1. 从启动到窗口可用

```text
L0 wWinMain
  → RunApplication：补齐设置路径，处理显式工作区
  → CreateAppWindow：注册窗口类，创建尚未显示的主窗口
  → AppProc / WM_CREATE：创建AppState、读偏好、创建导航与首页
  → 首次布局完成后显示窗口
  → GetMessage循环：加速键 → Tab导航 → 普通窗口事件
  → WM_CLOSE决定隐藏或退出 → WM_DESTROY／WM_NCDESTROY清理
  → 返回L0，等待后台读取结束并关闭日志／COM
```

`HWND`是Windows窗口句柄；`AppProc`是接收窗口事件的函数，`WM_CREATE`等是事件编号。创建窗口与进入消息循环不是一回事：前者建立界面对象，后者持续接收点击、键盘、重绘及定时器消息。

普通无路径启动先显示首页，不自动绑定源码示例。显式提供工作区时，`RunApplication`可能先补齐其功能资料，所以“启动”不能一概称为完全不写文件。`proxy_only`隐藏管理窗口，仍保留宿主处理运行状态。`GetMessage`返回0代表退出，-1是错误；本层区分这两种返回，不把错误当成功。

#### 2. 谁保存当前状态

`AppState`由主窗口创建和释放，继承共享`WorkspaceSession`；功能页仅借用会话。需要区分以下字段：

| 状态 | 意义 | 为什么不能混用 |
|---|---|---|
| `active` | 当前页面槽 | 四个核心功能共用槽1，不是四个独立主页面 |
| `feature` | 当前语义功能 | 凭证、Git、中转、权限各用自己的目录和工具 |
| `folder` | 当前共享表格的资料目录 | 可能是Git或中转配置，不能当作真实凭证来源 |
| `folders[1]` | 选定的凭证来源 | 专用工具需要明确使用这份来源 |
| `pages`／`focus`／`positions` | 页面、焦点和滚动缓存 | 句柄可能失效，恢复焦点前检查窗口和父子关系 |
| `runtime` | 中转实例及观察状态 | 切换页面或删除配置不直接等于停止实例 |

四核心功能共用`FolderView`，由`AdapterFor`连接对应展示和动作。偏好页和开发空间各有独立页面；开发空间的来源变化时销毁旧页重新创建，避免沿用上一工作区的控制对象。

#### 3. 导航和目录切换

点击入口后先判断是否允许离开：主窗口不能在模态工具仍打开时切换；当前页面可以拒绝离开；秘密剪贴板清理失败时允许用户取消。目标目录加载成功后先创建候选页，再替换旧页，降低加载失败丢失当前视图的风险。

`Navigate`保存实际的页面／功能／集合上下文，返回键从这份历史取目标；重复点击当前页不会无条件追加历史。`RefreshNavigation`只在标签或选择变化时更新列表，能保留的滚动位置继续保留。视口大小和DPI变化由`LayoutApp`重新计算，先布局再显示，避免首页闪现错误尺寸。

“切换工作区”的初次读取由`OpenFolder`放到后台，线程拥有路径副本，不持有窗口指针。75毫秒定时器负责检查结果；只有可交互且没有模态工具时才交给`PollFolder`应用。取消意味着丢弃结果，不强行终止正在进行的文件读取；L0最终退出仍等待全局读取线程结束。

#### 4. 唯一向导和实际文件写入

`ShowInitializationGuide`返回`GuideResult`，里面是选择结果和路径，不代表整个工作区已经成功打开。创建分支会调用`CreateCredentialFolder`写入空集合；宿主随后验证并生成配套资料、打开目标功能，最后才记录完成状态。

| 分支 | 文件与状态结果 |
|---|---|
| 创建 | 从模板建空白凭证集合，生成配套目录；成功打开后记录`completed` |
| 已有 | 验证所选目录，保留已有文件，补缺失配套资料；成功后记录`existing_selected` |
| 演示 | 复制已验证的虚构集合与契约，保留已有演示改动；个人向导仍未完成 |
| 跳过 | 明确记录`skipped`，之后不自动弹整套向导 |
| 关闭／取消／失败 | 保留未完成语义，记录失败或待完成原因；不写成成功 |

只有`completed`、`existing_selected`、`skipped`是完成终态。`onboarding.jsonl`缺失、超限、内容损坏或未知状态时视为未完成；状态写失败会显示警告。这里的“完成”是向导状态，不等于真实凭证可用或远端服务通过验收。

`WorkspaceSeed`负责创建空集合、复制演示和补齐功能模板，具体授权分区／Git／中转派生分别调用L3模块。它不会因有设备就新签发权限，不自动应用Git或启动中转；初始化可能复制来源中已有的授权历史，不能误称所有权限文件都为空。

#### 5. 首页显示与实际运行分开

首页`Measure`计算文字换行和控件位置，绘制与布局复用该结果；按钮仍是原生控件，具备键盘焦点和可访问名称。点击首页功能只向主窗口发命令，不直接读凭证或执行代理。

中转标题用于导航，胶囊发出启停请求。已有选中实例时控制该实例；未选中时只在恰好一个有效配置的情况下自动选择，多配置转列表。首页不根据“用户点了启动”就立刻显示成功，而是接收宿主提供的running／pending观察值。未知／处理中禁用重复点击。

`SyncRuntime`同步中转与两种托盘：管理盾牌代表管理器驻留，钥匙代表中转运行。关闭管理窗口先处理离开检查、剪贴板与读取结果，再按每个实例的退出策略停止或保留。保留的代理仍需要隐藏宿主轮询；没有管理托盘、无需保留代理且读取槽空闲后才销毁窗口。账号／编辑器属于开发空间的另一条生命周期，不能按中转规则一并推定结束。

#### 6. 本层需要保留的边界与待复现项

1. **创建不是多文件事务。** 已有文件通常保留，单文件使用所属写入能力；但中途失败可能留下新建集合或配套文件，不能承诺“失败完全无改动”。尤其凭证集合部分创建后，重新创建可能因目录不再满足新建条件而被拒绝，需先检查现场。
2. **并非全部磁盘操作都在后台。** 初次选夹有后台读取，但`ApplyGuide`会重读并准备文件，`Navigate`也有同步读取，向导创建同样在UI线程。慢磁盘或大型目录可能影响响应；本轮没有做延迟或大目录测量。
3. **失败时内存状态也要复核。** `ApplyGuide`先更新workspace_root、permissions_directory及相关folders，之后才调用`SetWorkspaceFolder`／`Navigate`；后续创建或离开检查若失败，没有统一恢复这批字段的分支。当前只能说明存在状态不一致的源码路径，尚未做故障注入复现；不能把“候选页创建失败保留旧页面”扩大为全部会话状态回滚。该项留在L5待复现清单，不以本次讲解宣称修复。

现有测试材料覆盖唯一向导终态、取消、演示隔离、已有资料保留、导航、代理实例选择及布局等；本次仅阅读相应用例并核对接口，没有重编或重跑产品测试，不沿用历史PASS充作本次验证。读取／页面所有权等共享实现已沿接口查阅，完整L2业务细节留待其所属层。代码保持原样；文档及生成页检查另行记录。

本批集中理解三个结论：L5怎样区分页面、功能和资料来源；一个用户动作如何从按钮到领域用例；失败与关闭时哪些状态被保留。用户随后基本认可并进入L1，认可并不清除本节的待复现项。

### 层级审阅03：L1核心规则层

**上一批：16份文件、1,069物理行、3,750汉字、3,540英文词／标识符；用户已基本认可。** L1把输入变成规则判断、状态或值对象。它不创建窗口、不读凭证目录、不查询当前系统时间，也不真正发送网络请求。`HttpTransport`只是发送接口，具体网络实现位于L3。

#### 本层文件及职责

| 文件 | 行数 | 本批阅读重点 |
|---|---:|---|
| [L1-GrantTypes.h](../../src/pipeline/L1-Core/L1-GrantTypes.h) | 146 | 授权事件、重放结果、请求、约束及默认拒绝的类型 |
| [L1-GrantEvaluation.h](../../src/pipeline/L1-Core/L1-GrantEvaluation.h) | 17 | 只接收已加载快照、显式请求和策略的判定接口 |
| [L1-GrantEvaluation.cpp](../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp) | 342 | 请求校验、身份匹配、时间／撤销、动作和约束、诊断选择 |
| [L1-GrantVocabulary.h](../../src/pipeline/L1-Core/L1-GrantVocabulary.h) | 16 | 可识别动作及资源词表；加词不等于实现执行器 |
| [L1-Utc.h](../../src/pipeline/L1-Core/L1-Utc.h) | 12 | 严格UTC解析的输入输出契约 |
| [L1-Utc.cpp](../../src/pipeline/L1-Core/L1-Utc.cpp) | 63 | 固定格式、日历／闰年校验、失败不改输出 |
| [L1-ModelPolicy.h](../../src/pipeline/L1-Core/L1-ModelPolicy.h) | 17 | 模型ID的字节格式，区别于模型授权 |
| [L1-ProxyState.h](../../src/pipeline/L1-Core/L1-ProxyState.h) | 28 | 命令、观测、所有权及运行状态类型 |
| [L1-ProxyState.cpp](../../src/pipeline/L1-Core/L1-ProxyState.cpp) | 54 | 启停前置条件、未知状态、停止意图及新启动回滚 |
| [L1-StreamRedactor.h](../../src/pipeline/L1-Core/L1-StreamRedactor.h) | 38 | 同一响应的Push／Finish／Abort生命周期 |
| [L1-StreamRedactor.cpp](../../src/pipeline/L1-Core/L1-StreamRedactor.cpp) | 66 | 跨块字节匹配、重叠合并、下游失败后停止输出 |
| [L1-Events.h](../../src/pipeline/L1-Core/L1-Events.h) | 62 | 资料失效通知、合并发布、UI线程派发 |
| [L1-Result.h](../../src/pipeline/L1-Core/L1-Result.h) | 92 | 成功值或错误；取值前检查，不自动脱敏 |
| [L1-Text.h](../../src/pipeline/L1-Core/L1-Text.h) | 35 | 字节小写、控制字符和裁边，不替代专用协议解析 |
| [L1-GitTypes.h](../../src/pipeline/L1-Core/L1-GitTypes.h) | 21 | Git选项与预览值，不执行命令 |
| [L1-HttpTransport.h](../../src/pipeline/L1-Core/L1-HttpTransport.h) | 60 | 发送规格、同步回调和错误契约，限制由实际适配器落实 |

#### 1. 授权是“同一份授权完整满足”

```text
外层认证身份、加载并验证授权事件链
  → GrantStore + GrantRequest + GrantPolicy
  → 拒绝不可用快照 → 校验请求
  → 匹配主体／Run／设备／资源／动作
  → 检查撤销／有效期／authority代次
  → 检查默认策略、字段／操作／模型／修订约束
  → 一份完整可用grant即allow，否则返回拒绝码
外层仍需执行前复验 → 实际执行／审计
```

`GrantEvent`是一条issue或revoke事件；`Grant`把一份签发及其可选撤销组合起来；`GrantStore`是解析后的集合。事件是否合法、历史链是否一致由加载器负责，本层依赖`store.ok`及已经解析的时间。把`ok`手工设为true不构成安全认证。

匹配需要同一授权域、主体类型／ID、设备和凭证资源。事件指定了Run时也必须相同；AI请求必须带Run和执行设备。当前词表的资源类型只有`credential`。`authority_epoch`必须精确相等，不是越大权限越多；改变域代次要由可信外层传入当前值，不能让客户端自行挑旧值。

生效时刻包含下界，到期时刻不包含上界：`not_before <= now < expires_at`。例如到期时间是10:00:00，恰好10:00:00就拒绝。存在撤销事件就拒绝该grant，不等待所谓未来撤销时间。另一份独立有效授权仍可允许请求；不会把A授权允许的字段与B授权允许的字段拼起来完成一个请求。

| 约束／策略 | 实际规则 |
|---|---|
| `read_metadata` | 请求字段及授权字段白名单均须非空，请求的每个字段都在同一授权内 |
| `use_credential`／`proxy_exec` | 必须提供在允许列表中的具体operation；动作名不等于可执行任意命令 |
| 模型 | 内存约束非空时，请求模型必须精确匹配；不支持通配符 |
| 资源修订 | 授权绑定了修订时，请求须提供相同修订；真实修订由执行入口核对 |
| AI读秘密 | 默认拒绝；策略类型虽能表达放行，普通CLI未提供随意打开该项的参数 |
| 修改授权 | 需要human主体与可信管理入口标志；标志本身不是Windows身份认证 |

**两种“空模型”要分开：** L1内存中的空向量表示无模型限制；合法JSON省略或null可以解析成它，但显式`models: []`会被事件解析器拒绝。模型ID格式检查也是独立能力，`evaluate_grants`不会自动调用`valid_model_id`校验所有入口；调用方仍须履行自己的请求契约。

#### 2. 拒绝原因不能掩盖真正的当前状态

没有完整匹配时默认拒绝。不可用store返回加载／链错误；非法请求返回usage；过期、未生效、撤销和域代次不符有独立诊断。多份授权中只要一份完整可用就允许，不因为另一份过期授权而阻挡它。

都不能允许时，诊断优先考虑当前匹配但范围不符的授权，再按签发时间选择；时间相同可能受遍历顺序影响。结构里的旧`priority`字段不参与当前排序。`no_active_grant_for_action`说明同一主体／设备／资源等已有当前授权但缺少这次动作；它不会跨身份借用别人的授权。诊断中附带一个grant ID也不代表请求被允许，调用方必须检查`allow`与结果码。

#### 3. 时间与模型格式只做各自的事

UTC解析仅接受`YYYY-MM-DDTHH:MM:SSZ`，大写T／Z，秒精度；检查月份、月天数、闰年，拒绝闰秒、偏移和小数秒。1970年前拒绝，上界沿Windows CRT的实际支持范围；函数失败时保持输出参数原值，调用者不能忽略返回值继续使用旧时间。

模型ID接受1–160字节的可见ASCII，排除`?`、`=`、`&`、`*`。它不查模型是否存在、是否在线或是否已获授权。`Text`中的ASCII小写和依赖C locale的字节小写也不同，不应因函数名字相似就混用；裁边默认只移除空格、Tab、CR和LF。

#### 4. 中转状态：观察、意图、所有权是三件事

`known/running`表示观察结果；`owned`表示本程序可管理；`stop_requested`表示希望停止。状态机返回下一条命令，实际创建／终止进程由L3执行。

- busy时不并发发命令；未知或已经运行时不能再次Start。
- 没有owned不产生Stop；未知时先Status，确认后再安排Stop。
- 观察失败不会把原先running值改成false；界面必须结合known显示未知，不能当成已停止。
- 回滚只选择本轮新启动、owned且运行中的实例，不清理旁边的外部进程。
- 当前实现接纳调用方给出的managed观察；这不是在L1重新认证PID或进程归属，实际核对留在L3适配器。

#### 5. 分块脱敏：秘密拆成两块也不能漏出

假设要遮盖`TOKEN`，上游分两次送来`TO`和`KEN`。若每块独立替换就找不到完整秘密；因此同一响应必须使用同一实例，并暂存最长模式所需的尾部。确认不会被后续字节组成秘密的部分才输出，命中的重叠或相邻区间合并成`***`。

正常结束使用Finish输出确定的剩余内容；失败使用Abort丢弃未发出的尾部。sink返回false或抛异常会关闭实例，后续Push／Finish不能继续发送。回调收到的string_view只在调用期间有效，接收方如需保留必须复制。

这不是通用“自动找出所有秘密”的能力：模式列表由外层提供，编码变体、HTTP解释和未知秘密也由外层处理。Abort清空逻辑内容，不保证标准容器已释放或擦除全部历史内存；已经发出去的内容也不能收回。

#### 6. 其余共享类型与事件

`Result<T>`用有没有成功值判断ok，不用错误字符串是否为空判断。Release构建的assert可能不生效，调用方仍须先检查再解引用；它既不捕获所有异常，也不自动净化错误消息中的秘密。

`ChangeBus`只表达“资料／审计可能过期”：Publish递增代次，UI线程Dispatch触发重读，多次发布可以合并。它不搬运记录或秘密，不是审计存储、授权系统或保证每条送达的任务队列。回调异常被吞掉且该代次已记为见过，不会自动重试这次刷新。

Git预览类型只保存目标和计划，不能把helper_command拼进任意shell而不校验。HTTP接口只规定规格和回调：认证头可能含秘密，不能整份写日志；响应4xx／5xx可以是已正常完成的HTTP传输，不等于传输层失败。超时、响应上限和取消是否真正执行，要在具体适配器层再核对。

#### 本层结论与验证范围

源码读取未发现需要本轮立即改写的L1规则；重点是外层必须正确建立身份、加载事件链、验证输入与处理结果。当前保留的限制包括诊断同时间候选受遍历顺序影响、通知回调异常无重试、字节脱敏依赖给定模式及内存不保证擦除；不把这些写成更强的保证。

已对照权限事件契约及Broker／ProxyRuntime／模型格式／脱敏的调用位置，并阅读现有授权、时间边界、独立脱敏参考及状态机用例。没有本轮产品修改、构建或测试执行；历史测试不当作本轮PASS。用户随后基本认可L1并进入下方L2共享能力，同批按数据、平台、UI三段组织。

### 层级审阅04：L2共享能力层

**上一批：70份代码、7,682物理行、16,105汉字、40,523英文词／标识符；用户已基本认可，以下问题仍未修复。** 主代理和三个子代理按互不重叠的文件范围阅读全文、核对声明／实现／调用及现有测试来源。测试、工具仍由助手核查，不需要人工另开逐文件队列。本次阅读发现需要修复的问题，集中列在本节末尾；源码未修改，不能把讲义完成理解成实现已通过。

| 部分 | 文件 | 物理行 | 负责什么 |
|---|---:|---:|---|
| L2_1 数据 | 21 | 3,296 | JSONL、目录契约、快照／字段投影、草稿、修订写入和审计 |
| L2_2 平台 | 12 | 1,004 | 编码、路径、环境、进程、剪贴板、日志及基础输入 |
| L2_3 公共UI | 35 | 3,359 | 共用控件、字段编辑、模态窗口、DPI、引用、页面与后台读取 |
| 资源代码 | 2 | 23 | RC资源映射和图标编号，已包含在70份内 |

#### A. 数据：原始记录怎样成为可编辑的页面

```text
JSONL原始字节 → JsonlReader逐行解析 → FolderModel加载契约与历史
  → FolderLoad拥有快照 → 查询／字段／关系投影 → 页面显示
  → 完整草稿 → 转换与验证 → 领域保存回调
  → writer加锁、重读、比较修订 → 追加新修订 → 刷新通知
```

读取成功不表示数据已授权，也不保证所有文件来自同一原子时刻。`JsonlReader.Next`表示读到了一行，仍须检查该行JSON是否有效；`FolderRepository`只是一次性读取门面，不提供数据库事务或永久缓存。`FolderLoad`拥有完整JSON，可能含明文秘密；指向其中记录的指针不能超过该快照的寿命。

目录契约声明实体、键、字段及保护规则；`FolderProjection`、`SnapshotQuery`把快照转成列表、搜索、详情和引用。显示昵称、掩码、格式化时间是投影，不能把整页显示字符串直接写回JSON。修改须定位原集合与稳定ID；多集合聚合的只读视图不能代替原始写入目标。

写入端先取得目标锁，再读当前版本并比较预期修订。锁只协调遵守同一协议的写入者，不能阻止任意外部编辑器。新增、修改、删除和恢复使用不同语义：删除追加墓碑，恢复追加选定历史内容的新版本，旧秘密仍可能留在历史中。不能把恢复当成服务方密钥吊销。

`EditorDraft`负责字段类型转换，保留未改的秘密占位与旧字段；转换成功还要经领域校验。`EditCommands`的撤销只跟踪有限的元数据修订引用，不复制一套旧秘密，撤销也以新修订实现。GUI草稿、普通记录修订、权限不可变事件是三种不同对象。

审计写入与审计浏览分开。浏览每个文件尾部最多4MiB，保留最多20,000条匹配，再分页；不是整份日志的完整检索证明。导出只包含当前页固定元数据，有源文件及别名保护和目标快照比较；不能导出正文、认证头等原始请求资料。诊断日志、授权事件和请求审计也不互相替代。

#### B. 平台：系统操作怎样收住边界

`AppContext`保存路径输入，构造不意味着文件已建立。平台负责UTF-8／Windows宽字符转换、路径解析、环境变量、子进程和剪贴板，具体业务仍决定是否允许使用。

- `config_path`解决相对路径归属，不证明最终ACL或整条路径没有重解析点；末级属性检查也不能自动保护所有父目录。
- `ChildEnvironment`拥有子进程环境块，继承并覆盖指定变量，不更改父进程；继承环境不是干净环境或安全沙箱。
- `ScopedSecretWipe`借用字符串并清理当前内容，不会清理所有复制、历史容量或系统缓冲。
- `CliSupport`处理基础整数与JSON对象，不等于业务schema，也不是JSONL读取器。
- 日志按字段规则过滤、轮转和记录耗时，但不能自动识别普通文本里的一切秘密；互斥主要覆盖当前进程，日志失败处理也不同于业务审计。
- 当前进程采集经`cmd /c`、合并stdout／stderr，没有总超时或输出容量上限；它不是天然安全的参数数组执行接口，下面已有实际发现。
- 秘密剪贴板通过序号避免清理后来复制的内容；系统历史／云同步标记只是尽力请求，现有检查与清理间隙仍需修复或验证。

两份PCH只是构建加速头，不增加运行能力；RC把图标及声明文件编号连接到资源加载器。权限定义读取随包文件，其余已登记资源从RCDATA加载，因此程序文件与模板必须同源配套。

#### C. 公共UI：一套字段编辑器如何服务多个功能

`WorkspaceContract`严格解析展示契约、双语字段和已登记命令；未知动作不能靠改JSON就变成可执行程序。它与凭证目录契约职责不同：前者定义控件，后者定义数据集合及保护。两者合并时秘密／只读／必填限制应保留或加严。

`WorkspaceFields`创建控件、把类型转换为候选值，解析已加载快照中的稳定引用。引用会去重、处理循环并排除受限字段，不自动扫描其他工作区。昵称只用于显示，实际关联保留file／id。打开链接与复制都是显式动作，普通页面显示不代表已经请求网络。

`FieldDialog`拥有完整草稿和字段数组，模态窗口借用它们。字段类型／分组变化、编号项添加、删除和引用选择先改草稿；保存时先转换、检查必填，再调用领域保存回调。保存失败保留窗口与草稿。没有保存回调时返回的只是候选，不能宣称落盘成功。只读界面限制不代替writer授权。

`RunModal`、`ToolLayer`和`PageLayer`分别负责模态循环、原owner启用状态与页面替换。嵌套编辑可以在原窗口内部显示；退出时恢复仍有效的控件和焦点，`WM_QUIT`必须转给外层，不能吞掉程序退出。保存／放弃／取消必须保留不同结果。

`ReadTask`只允许有限后台只读任务，线程拥有路径／参数和共享邮箱，不持有即将销毁的窗口状态。取消只禁止显示结果；底层读取可能仍在运行。全局最多4个worker，进程最终退出等待它们归还名额。涉及保存的动作没有因此自动变成异步事务。

控件布局、主题和DPI度量尽量共享；逻辑单位与实际像素必须明确转换。字体／图标有共享和独立所有权区别。列表保留稳定来源身份，过滤或排序后不能拿可见行号当业务记录ID。双语标签同时呈现，但文字语言不影响业务契约。

#### 本轮发现：修复项与待验证项分开

| 编号 | 问题与影响 | 本轮证据／状态 |
|---|---|---|
| L2-01 | Git路径只对空格等做引用，普通路径中的`&`会被`cmd /c`解释成命令分隔符；影响预览／配置调用的参数完整性 | 已用真实临时目录的路径和纯`echo`复现：未加引号exit1、参数截断；加引号exit0。没有调用Git、网络或真实配置。需修复，不能只改文档 |
| L2-02 | `collect_folder_entity`聚合多集合时合并secret但未合并后续集合的hidden规则，默认CLI列表可能输出本应隐藏字段 | 控制流已确认；新反例尚未执行。应保留每行来源策略或采用不会放宽的合并规则 |
| L2-03 | 网络链接／网络窗口只检查`network`等父字段，未按子路径过滤嵌套secret／hidden端点 | 控制流已确认；可用虚构URL与嵌套声明复现，当前未执行。需覆盖细粒度保护，不能把父字段可见当作所有子字段都可见 |
| L2-04 | 集合行读取结束未检查`in.bad()`，中途I/O失败可能被当作正常结束；通用修订`max_rev+1`缺少整数上限防护 | 两个代码缺口已定位；实际I/O故障及INT_MAX边界待专门验证 |
| L2-05 | 多文件选择跳过取路径失败项，只要有一项成功就返回成功，可能静默漏掉审计源 | 条件分支已确认，COM部分失败尚未注入；应整次失败或明确报告缺项 |
| L2-06 | 秘密剪贴板在打开前检查序号，检查与清理之间可能有新复制 | 源码间隙已确认，竞争时序未复现；应在持有剪贴板期间重新核对 |
| L2-07 | 标签绘制缺少自身DPI作用域；外部字体替换未清旧字体角色，后续刷新可能恢复旧字体 | 源码路径已定位，非系统DPI及生产字体替换触发尚未复现 |

定位入口：[命令采集](../../src/pipeline/L2-Common/L2_2-Platform.cpp)、[Git命令构造](../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)、[实体聚合](../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)、[网络投影](../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)、[集合读取与修订](../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)、[多文件选择](../../src/pipeline/L2-Common/L2_3-UiFilePicker.cpp)、[标签控件](../../src/pipeline/L2-Common/L2_3-UiControls.cpp)、[字体角色](../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)。

另外保留已知限制：通用JSON对象读取没有统一容量上限；UTF-8转宽字符的零结尾接口会截断嵌入NUL；部分FlushFileBuffers结果未检查；目录快照和导出比较并非跨任意外部写入者的事务。`FolderAudit.h`仍有已删除轮换动作的旧注释，后续修订时一并清理。

本层不能给出“没有问题”的结论。上表描述的是本次审阅发现，不代表均已动态复现；除了L2-01的无害命令解析实验，本轮没有运行产品测试或改动产品。现有测试源覆盖读取、字段保护、修订／撤销、审计导出、布局、DPI和草稿等，但没有证据说明它们覆盖上述全部反例。测试执行与修复回归仍由助手处理，不增加用户的测试代码阅读负担。

L2的核心判断是：共享层是否在复用时保留每条数据原本的保护、版本和所有权。用户随后基本认可本批并进入L3/L4；上述问题并未因此修复。当前讲义见下方最后一个功能层大组。

#### 本批全部文件索引

下面索引覆盖全部70份，供定位而非要求再次逐个回复。行数含空行和注释；两个资源代码文件已计入，不把其余JSONL／图形资源重算为代码。

**L2_1（21份，3296行）**

| 文件 | 行数 |
|---|---:|
| [L2_1-AuditView.cpp](../../src/pipeline/L2-Common/L2_1-AuditView.cpp) | 177 |
| [L2_1-AuditView.h](../../src/pipeline/L2-Common/L2_1-AuditView.h) | 42 |
| [L2_1-EditCommands.cpp](../../src/pipeline/L2-Common/L2_1-EditCommands.cpp) | 93 |
| [L2_1-EditCommands.h](../../src/pipeline/L2-Common/L2_1-EditCommands.h) | 33 |
| [L2_1-EditorDraft.cpp](../../src/pipeline/L2-Common/L2_1-EditorDraft.cpp) | 51 |
| [L2_1-EditorDraft.h](../../src/pipeline/L2-Common/L2_1-EditorDraft.h) | 41 |
| [L2_1-FolderAudit.cpp](../../src/pipeline/L2-Common/L2_1-FolderAudit.cpp) | 69 |
| [L2_1-FolderAudit.h](../../src/pipeline/L2-Common/L2_1-FolderAudit.h) | 44 |
| [L2_1-FolderModel.cpp](../../src/pipeline/L2-Common/L2_1-FolderModel.cpp) | 1021 |
| [L2_1-FolderModel.h](../../src/pipeline/L2-Common/L2_1-FolderModel.h) | 259 |
| [L2_1-FolderProjection.cpp](../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp) | 639 |
| [L2_1-FolderRepository.cpp](../../src/pipeline/L2-Common/L2_1-FolderRepository.cpp) | 28 |
| [L2_1-FolderRepository.h](../../src/pipeline/L2-Common/L2_1-FolderRepository.h) | 26 |
| [L2_1-FolderSupport.cpp](../../src/pipeline/L2-Common/L2_1-FolderSupport.cpp) | 186 |
| [L2_1-FolderSupport.h](../../src/pipeline/L2-Common/L2_1-FolderSupport.h) | 43 |
| [L2_1-JsonlReader.cpp](../../src/pipeline/L2-Common/L2_1-JsonlReader.cpp) | 26 |
| [L2_1-JsonlReader.h](../../src/pipeline/L2-Common/L2_1-JsonlReader.h) | 30 |
| [L2_1-NetworkView.cpp](../../src/pipeline/L2-Common/L2_1-NetworkView.cpp) | 322 |
| [L2_1-NetworkView.h](../../src/pipeline/L2-Common/L2_1-NetworkView.h) | 70 |
| [L2_1-SnapshotQuery.cpp](../../src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp) | 60 |
| [L2_1-SnapshotQuery.h](../../src/pipeline/L2-Common/L2_1-SnapshotQuery.h) | 36 |

**L2_2（12份，1004行）**

| 文件 | 行数 |
|---|---:|
| [L2_2-AppContext.cpp](../../src/pipeline/L2-Common/L2_2-AppContext.cpp) | 27 |
| [L2_2-AppContext.h](../../src/pipeline/L2-Common/L2_2-AppContext.h) | 26 |
| [L2_2-ChildEnvironment.h](../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h) | 49 |
| [L2_2-CliSupport.cpp](../../src/pipeline/L2-Common/L2_2-CliSupport.cpp) | 55 |
| [L2_2-CliSupport.h](../../src/pipeline/L2-Common/L2_2-CliSupport.h) | 42 |
| [L2_2-Log.cpp](../../src/pipeline/L2-Common/L2_2-Log.cpp) | 258 |
| [L2_2-Log.h](../../src/pipeline/L2-Common/L2_2-Log.h) | 60 |
| [L2_2-Platform.cpp](../../src/pipeline/L2-Common/L2_2-Platform.cpp) | 286 |
| [L2_2-Platform.h](../../src/pipeline/L2-Common/L2_2-Platform.h) | 66 |
| [L2_2-SecretWipe.h](../../src/pipeline/L2-Common/L2_2-SecretWipe.h) | 16 |
| [L2_2-pch_core.h](../../src/pipeline/L2-Common/L2_2-pch_core.h) | 59 |
| [L2_2-pch_ui.h](../../src/pipeline/L2-Common/L2_2-pch_ui.h) | 60 |

**L2_3（35份，3359行）**

| 文件 | 行数 |
|---|---:|
| [L2_3-AppActions.cpp](../../src/pipeline/L2-Common/L2_3-AppActions.cpp) | 51 |
| [L2_3-AppActions.h](../../src/pipeline/L2-Common/L2_3-AppActions.h) | 20 |
| [L2_3-AppCommands.h](../../src/pipeline/L2-Common/L2_3-AppCommands.h) | 14 |
| [L2_3-AppIcon.cpp](../../src/pipeline/L2-Common/L2_3-AppIcon.cpp) | 36 |
| [L2_3-AppIcon.h](../../src/pipeline/L2-Common/L2_3-AppIcon.h) | 13 |
| [L2_3-AuditDialog.cpp](../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp) | 142 |
| [L2_3-AuditDialog.h](../../src/pipeline/L2-Common/L2_3-AuditDialog.h) | 9 |
| [L2_3-FieldDialog.cpp](../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp) | 728 |
| [L2_3-FieldDialog.h](../../src/pipeline/L2-Common/L2_3-FieldDialog.h) | 29 |
| [L2_3-FolderDialogs.h](../../src/pipeline/L2-Common/L2_3-FolderDialogs.h) | 44 |
| [L2_3-FolderPicker.cpp](../../src/pipeline/L2-Common/L2_3-FolderPicker.cpp) | 89 |
| [L2_3-FolderPicker.h](../../src/pipeline/L2-Common/L2_3-FolderPicker.h) | 17 |
| [L2_3-UiControls.cpp](../../src/pipeline/L2-Common/L2_3-UiControls.cpp) | 328 |
| [L2_3-UiControls.h](../../src/pipeline/L2-Common/L2_3-UiControls.h) | 72 |
| [L2_3-UiDialogSupport.h](../../src/pipeline/L2-Common/L2_3-UiDialogSupport.h) | 34 |
| [L2_3-UiDpi.cpp](../../src/pipeline/L2-Common/L2_3-UiDpi.cpp) | 130 |
| [L2_3-UiFilePicker.cpp](../../src/pipeline/L2-Common/L2_3-UiFilePicker.cpp) | 47 |
| [L2_3-UiFilePicker.h](../../src/pipeline/L2-Common/L2_3-UiFilePicker.h) | 10 |
| [L2_3-UiLayers.h](../../src/pipeline/L2-Common/L2_3-UiLayers.h) | 57 |
| [L2_3-UiLocale.cpp](../../src/pipeline/L2-Common/L2_3-UiLocale.cpp) | 53 |
| [L2_3-UiLocale.h](../../src/pipeline/L2-Common/L2_3-UiLocale.h) | 16 |
| [L2_3-UiModal.cpp](../../src/pipeline/L2-Common/L2_3-UiModal.cpp) | 227 |
| [L2_3-UiModal.h](../../src/pipeline/L2-Common/L2_3-UiModal.h) | 27 |
| [L2_3-UiReadTask.h](../../src/pipeline/L2-Common/L2_3-UiReadTask.h) | 107 |
| [L2_3-UiTheme.cpp](../../src/pipeline/L2-Common/L2_3-UiTheme.cpp) | 250 |
| [L2_3-UiTheme.h](../../src/pipeline/L2-Common/L2_3-UiTheme.h) | 81 |
| [L2_3-UserPreferences.h](../../src/pipeline/L2-Common/L2_3-UserPreferences.h) | 8 |
| [L2_3-WorkspaceAdapter.h](../../src/pipeline/L2-Common/L2_3-WorkspaceAdapter.h) | 29 |
| [L2_3-WorkspaceContract.cpp](../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp) | 134 |
| [L2_3-WorkspaceContract.h](../../src/pipeline/L2-Common/L2_3-WorkspaceContract.h) | 52 |
| [L2_3-WorkspaceFields.cpp](../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp) | 272 |
| [L2_3-WorkspaceFields.h](../../src/pipeline/L2-Common/L2_3-WorkspaceFields.h) | 62 |
| [L2_3-WorkspaceSession.h](../../src/pipeline/L2-Common/L2_3-WorkspaceSession.h) | 51 |
| [L2_3-WorkspaceUi.cpp](../../src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp) | 83 |
| [L2_3-WorkspaceUi.h](../../src/pipeline/L2-Common/L2_3-WorkspaceUi.h) | 37 |

**资源代码（2份，23行）**

| 文件 | 行数 |
|---|---:|
| [CredLedger.rc](../../src/pipeline/L2-Common/assets/CredLedger.rc) | 17 |
| [resource.h](../../src/pipeline/L2-Common/assets/resource.h) | 6 |

### 0.1 先用两张图建立全貌

![CredLedger 项目概览：凭证、权限、代理、Git，以及示例请求路径](../images/credledger-overview.svg)

第一张图先回答“做什么、怎么连起来”：上方四块是同级功能，并非顺序执行的四个阶段；下方箭头才是一次请求的方向。GUI／CLI复用生产模块，契约驱动列表、详情与编辑，但各功能仍有专用业务校验。修订、CAS（比较预期版本后再写入）与审计按各模块契约实现，不表示所有入口共享相同保证。

请求图选择启用 `enforce_auth` 的 Node `direct` 路由：客户端使用占位令牌，网关按配置校验身份、binding（绑定主体／设备／run的使用上下文）与grant（授权事件），再准备真实凭证并发送到目标服务。真实凭证会用于上游认证，不能据图宣称“秘密永不离开本机”。`enforce_auth=false` 的兼容路由不执行同等完整授权检查；`proxy` 模式使用上游占位令牌继续转发，Broker则是独立的已认证命令入口。审计追加也有配置与失败边界，具体见[四条真实流程](#2-四条真实流程)和[统一契约](../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)。

![CredLedger 审阅地图：产品规模、工时假设、阅读路线与人机分工](../images/credledger-review-map.svg)

第二张图回答“要看多少、从哪里开始、谁来检查”：它是2026-11-25的规划快照，详细数字与假设见下表。先理解并讨论，范围确认后才正式逐文件审阅；测试、工具、构建由AI负责检查。图中L3／L2／L1表示沿具体操作展开依赖，不是要求按层号机械通读。

两图均为本项目原创可编辑SVG，README与HTML引用同一份源；PNG供博客及不支持SVG的平台使用。取用：[项目SVG](../images/credledger-overview.svg)／[项目PNG](../images/credledger-overview.png)、[审阅SVG](../images/credledger-review-map.svg)／[审阅PNG](../images/credledger-review-map.png)。概览表达借鉴[Infisical](https://github.com/Infisical/infisical)、[authentik](https://github.com/goauthentik/authentik)的“价值说明→产品展示”，以及[OAuth2 Proxy](https://github.com/oauth2-proxy/oauth2-proxy)的简化架构入口；研究与适配依据见[插图说明](../images/README.md)。这些展示方法有助于阅读，但尚未做读者理解速度或简历效果测量。

### 0.2 到底要审什么

**人工与AI分工（2026-11-25用户决定）：** 测试、工具和构建不属于本轮必要人工审阅项，由AI负责代码检查、自动验证和结果记录。人工聚焦产品实现、设计逻辑、契约与面向用户的说明；测试／工具文件数保留为项目背景，不计入必要人工工作量。关联测试可以作为解释依据链接，但不要求人工逐项读测试矩阵、夹具或脚本，也不因某脚本涉及系统操作而自动重新纳入人工清单。


审阅目标是确认最终代码与交付内容是否能被理解、行为与契约一致，并能作为独立仓库的起点。核心不是背诵目录，也不是审一遍旧提交历史。后续独立仓库从共同确认的快照建立；目前没有新建仓库或公开发布。

主逻辑先理解五条关系：

1. **程序启动与装配：** L0 解释启动参数，L5创建窗口和运行消息循环；具体功能调用共享能力，不在入口再实现一套规则。
2. **资料读取与编辑：** 目录契约决定集合／字段 → JSONL加载为快照 → UI／CLI给出候选 → 验证／比较预期修订 → 追加事件或修订 → 刷新结果。展示标签不是业务授权。
3. **授权与代理请求：** 入口建立可信身份上下文 → 检查主体／run／设备／凭证／动作／时间及模型 → 准备秘密和最终发送 → 流式输出／脱敏／审计。运行中的进程不表示任意请求都获准。
4. **外部副作用：** Git、代理启停、配置脚本先说明目标与预览，实际应用有明确入口；保存配置与执行系统操作分开。
5. **验证与交付：** 测试用例解释哪些错误必须被拒绝，工具检查链接／分层／漂移，分发材料能独立构建和理解。测试通过、摘要一致和人工认可是不同结论。

主要人工重点：身份与权限不能被绕过；秘密不进入错误／日志；修订、撤销、锁与失败恢复真实可靠；UI／后台任务资源寿命正确；程序与配置／部署副作用清楚；注释、契约和实际实现一致。桌面隔离已从早期暂缓范围演进为原生配置与双状态控制；旧helper失败在后续合成回归中未复现，不据此声称旧根因已定位。当前真实账号／ACL／客户端验收仍按STATUS单独跟踪。

### 0.3 工作量基线与当前增量

下面保留2026-11-25的初始审阅规划基线，不是当前源码规模。2026-11-26按当前清单重核，自有产品为**221份代码文件、30,751物理行**，打包JSONL为954行；完整逐文件当前数量及摘要见HTML产品清单。新增原生开发空间与复用调整已计入，原212份／28,342行及125–270小时仅用于理解最初计划，后续安排需随实际审阅深度校准。物理行含注释和空行；汉字逐字计，英文词／代码标识符按连续标识符计，不等同token或阅读难度。

| 材料／模块 | 文件 | 物理行 | 汉字 | 英文词／标识符 | 人工重点 |
|---|---:|---:|---:|---:|---|
| L0-Pre | 4 | 1,348 | 2,502 | 5,139 | GUI／CLI入口、参数和启动／退出顺序 |
| L1-Core | 16 | 1,069 | 3,750 | 3,540 | 默认拒绝、时间、动作／模型约束和纯规则 |
| L2-Common | 67 | 7,134 | 15,032 | 37,549 | JSONL快照、字段投影、锁／修订、公共UI与资源 |
| L3_1-Credentials | 18 | 4,408 | 4,293 | 18,911 | 引用解析、编辑候选、提交／回滚与秘密 |
| L3_2-Permissions | 30 | 4,125 | 6,458 | 20,682 | 候选／确认后重验、授权事件与分区CAS |
| L3_3-Proxy | 44 | 6,542 | 12,498 | 27,194 | 身份／授权、最终发送、流式脱敏、进程所有权 |
| L3_4-Git | 14 | 1,331 | 3,933 | 5,131 | URL／scope、预览／应用、SSH路径与外部副作用 |
| L3_5-Preferences | 4 | 165 | 391 | 1,565 | 设置快照、保存冲突与草稿保留 |
| L3_6-Isolation | 7 | 575 | 1,519 | 4,901 | V2保留实现；目前不阻塞，正式发布前核对范围 |
| L5-Workspace | 8 | 1,645 | 2,000 | 12,087 | 窗口装配、导航、消息循环与异步结果 |
| 测试（AI负责） | 57 | 14,349 | 17,893 | 102,773 | 项目背景；不列为必要人工审阅 |
| 工具与构建（AI负责） | 52 | 5,265 | 10,076 | 25,852 | 项目背景；不列为必要人工审阅 |
| 首轮参考文档 | 16 | 2,653 | 47,818 | 13,363 | 当前设计／契约与行为一致，读者能找到入口 |
| 声明数据与图形文本 | 16 | 910 | 9,827 | 17,177 | 15份JSONL及1份SVG：声明、默认值、敏感字段和图形源 |
| 二进制图形 | 2 | 0 | 0 | 0 | 2份ICO：来源、打包及实际呈现；无源码行数 |

上述原始基线当时为212份代码文件和18份数据／图形资源，测试57份、工具／构建52份；当前完整产品清单为240份，包含221份代码及19份资源。测试与工具后来也有增补，旧表只保留初始背景，不作为当前总量。它们仍由编码助手检查，不列入必要人工审阅；首轮16份文档也不等于全部docs。历史回执、旧方案、全仓索引和第三方原码按问题查阅；人工阅读教学内容而不重复逐行审生成器。上游依赖核对来源、许可、版本及使用边界，不声称其全部实现已审计。

首轮文档范围（先浏览背景，再按问题深入）：

[README.md](../../README.md)、[AGENTS.md](../../AGENTS.md)、[README.zh-CN.md](../README.zh-CN.md)、[CRED-CONFIRMED-DESIGN.md](../design/CRED-CONFIRMED-DESIGN.md)、[CRED-DEV-MANUAL.md](../manuals/CRED-DEV-MANUAL.md)、[CRED-JSONL-CONTRACT-REFERENCE.md](../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)、[CRED-FOLDER-CONTRACT-DESIGN.md](../design/data/CRED-FOLDER-CONTRACT-DESIGN.md)、[CRED-JSONL-PERMISSIONS-DIRECTORY-1.md](../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md)、[CRED-JSONL-PROXY-GIT.md](../manuals/CRED-JSONL-PROXY-GIT.md)、[CRED-CONFIGURATION-OWNERSHIP.md](../design/engineering/CRED-CONFIGURATION-OWNERSHIP.md)、[CRED-JSONL-WORKSPACE-DESIGN.md](../design/ui/CRED-JSONL-WORKSPACE-DESIGN.md)、[CRED-BROKER-v0.md](../design/access/CRED-BROKER-v0.md)、[CRED-BROKER-HTTP-RPC.md](../design/access/CRED-BROKER-HTTP-RPC.md)、[CRED-AI-INTEGRATION.md](../manuals/CRED-AI-INTEGRATION.md)、[CRED-WINDOWS-DISTRIBUTION.md](../manuals/CRED-WINDOWS-DISTRIBUTION.md)、[CRED-AI-DESKTOP-PROVISIONING.md](../design/engineering/CRED-AI-DESKTOP-PROVISIONING.md)

### 0.4 预计人工投入：规划估算，不是工期承诺

假设由一位熟悉C++／Win32／Node的审阅者，在代码已有注释和AI讲解辅助下阅读。速度是人为规划假设，尚无本项目实测校准；不按AI生成速度推算人工理解速度。计量指专注人工小时，不含排队、机器编译等待、会议间隔及真实跨设备／provider验收。

| 工作 | 初步人工小时 | 估算口径 |
|---|---:|---|
| 总览、范围与方法讨论 | 2–4 | 建立全貌并提出问题，文档审阅中继续按需补充 |
| 16份参考文档 | 3–6 | 约500–900物理行／小时，先浏览后聚焦；长段契约可能更慢 |
| 产品代码212份 | 95–190 | 约150–300物理行／小时，包含注释、追调用与解释；安全／并发热点从慢端计 |
| 数据资源、依赖来源与交付核对 | 4–8 | 数据契约／图标抽查及许可／版本／配置边界 |
| 问题修复后的复核余量 | 上述小计再加20%–30% | 只是假设，发现大改动需单独重估 |

移除测试、工具和构建的必要人工时间后，原基线人工审阅粗估约 **125–270人工小时**。这是最初详细审阅的量级，当前源码增补后尚未重新实测校准，不应作现行工期承诺；若还需学习语言和Windows机制，可能更久。分几轮讲解浏览可以较快，但不能据此声称完成同等深度的审阅。记录实际用时和阅读深度，再校准后续安排。

### 0.5 理解与讨论结束后，才正式开始

正式开始前共同确认四件事：本轮产品／V2范围；五条主要逻辑和安全／副作用边界；逐文件与抽查材料各是什么；工作量与每次阅读粒度是否合适。未决问题要么讨论解决，要么明确由用户决定留到哪一阶段，不能由AI把“未提问”推定为同意。

用户已明确开始，先读文档中的项目背景、当前设计和契约，再从L0-Gui进入代码，沿真实调用链展开。现在文档按批集中修订、集中列出变化与问题；代码仍按真实调用链讲解，不要求用户重复审旧提交历史。本轮20份主要文档已获用户大致审完的确认，进入代码阶段准备。本节不新增构建门槛、部署审批或自动工具限制。

### 层级审阅05：L3与L4功能层

**上一批：123份代码、19,048物理行、31,694汉字、92,932英文词／标识符；用户已基本认可，问题仍待修复。** 这是最后一个代码大组。L3表示功能分支，L4表示分支内部的阶段，不重复计数。主代理全文读取Git、偏好和开发空间31份；三个子代理分别全文读取凭证18份、权限30份、中转44份，并核对相关调用和测试源码。以下先解释流程，再列问题和完整文件入口；不要求逐文件回复。

| 功能分支 | 文件 | 物理行 | 这次要理解的重点 |
|---|---:|---:|---|
| 凭证与共享业务界面 | 18 | 4,336 | 显示投影如何回到真实记录；编辑、删除、恢复和秘密副本 |
| 权限 | 30 | 4,129 | 身份／绑定产生候选，确认后签发，运行时重新判断 |
| 本地中转与Broker | 44 | 6,742 | 两种请求入口的认证、转发、流式结果，以及进程寿命 |
| Git | 14 | 1,399 | 保存配置、预览计划、应用Git与提供凭据的区别 |
| 用户偏好 | 4 | 169 | 默认值、损坏文件处理、并发保存 |
| 开发空间 | 13 | 2,273 | 配置、计划、系统应用、账号会话和编辑器窗口 |

概览和重点讨论暂估4–8小时；这是未实测的安排，修复和逐行深审另计。测试、工具、构建仍由助手验证，不加入必要人工逐文件审阅队列。

#### 1. 先分清三种事情

```text
资料线：读JSONL → 快照／投影 → 编辑草稿 → 校验、重读、比较版本 → 追加修订
权限线：身份＋绑定＋设备＋资源 → 授权候选 → 确认签发 → 请求时再次授权
执行线：保存配置 → 预览／确认 → 启动或应用 → 观察结果 → 明确停止／清理
```

资料可读不等于调用已获授权；保存配置不等于已对系统生效；进程已创建不等于窗口已出现或服务健康。这三条区别贯穿六个分支。当前源码也存在边界不一致，见后面的发现表，不能只凭讲义里的理想顺序认定实现可靠。

#### 2. 凭证：一张共享列表，写回各自来源

从[FolderUi](../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)看窗口和数据寿命，再读[FolderController](../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)的命令分派。界面持有快照，后台刷新只捕获路径与投影回调；新快照回到UI线程后按文件和逻辑键恢复选择，读取失败保留旧视图。行号只是显示位置，不能当稳定身份。

Proxy／Git表格按设备聚合，屏幕行是投影。修改必须解析到真实文件、记录和修订，重新加载后比较；不能直接把展示对象追加回JSONL。[RecordDialog](../../src/pipeline/L3_1-Credentials/L4_1_3-RecordDialog.cpp)把内容交给共享字段编辑器，普通编辑使用通用追加接口；[EntityWrite](../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)则是CLI等入口使用的专用upsert流程，包含预览、锁、备份、重读、写后核验与回滚尝试。两条路径不能互相借用对方的保证。

[FolderValidation](../../src/pipeline/L3_1-Credentials/L4_1_1-FolderValidation.cpp)检查部分引用、ID、绑定和API关系，不是完整schema或连通性验收。[AuthResolver](../../src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.cpp)寻找唯一当前记录并提取认证资料，返回的是秘密副本；它不替代Broker、Git或HTTP调用方的授权。

历史恢复应该追加一个符合该集合规则的新版本，不是擦除历史。原文窗口、复制和网络资料窗口均可能持有敏感内容；显示掩码和局部字符串清零不等于历史加密或完整内存擦除。网络窗口只展示资料、明确打开URL，不执行实时网络探测。

#### 3. 权限：候选、授权事件与本次请求

阅读顺序是[AiBindings](../../src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp) → [GrantUseCase](../../src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp) → [Grants](../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)和[GrantWrite](../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)。绑定描述可申请的上限；规划器结合身份、设备、placement和资源生成候选。候选只是待确认内容，不能直接用于访问秘密。

用户确认签发时重新规划，检查选定范围仍被覆盖，再由writer检查事件链和预期尾事件。CAS是“当前版本仍等于我读取的版本才写”，主要防止覆盖并发修改，不是跨所有文件的数据库事务。授权目录按设备分区，聚合时仍需拒绝跨文件重复ID和错分区。

运行时还会检查主体、设备、run、资源修订、动作、操作、模型和有效时间。签发成功不保证未来请求必然成功：授权可撤销，身份和资源也可变化。权限展示投影与真正授权判定分开；按钮可点击或表格有一行不是授权证据。

HTTP快捷入口只修改绑定，不签发grant；授权仍走单独确认流程。尤其需要核对scope与resource_ids是否共同表达用户选定范围。当前该处及规划器与运行时的限制不一致，见下表；不要把“选择一个凭证”讲成已经在所有入口收窄到一个凭证。

#### 4. 中转：分别读请求流程和进程寿命

**Node请求流程**：[Gateway](../../src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs)启动时回放配置，按路径段选最长匹配路由，核对虚拟密钥，接收正文和提取模型，再由[GatewayAuthorization](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)对启用授权的路由检查身份、绑定、placement及grant。随后准备上游认证、发送、流式脱敏、处理背压并写审计。背压是下游暂时接不动时暂停上游读取，避免无界积压。

`direct`由本机中转持有真实密钥；`proxy`转交另一持钥桥接端，秘密归属不同。`enforce_auth=false`保留兼容路径，不能宣称所有路由都有完整run授权。目录引用在异步收完正文后复查部分非秘密事实，但不形成跨文件原子快照。

**Broker请求流程**：[BrokerAuth](../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)核对顶层字段、HMAC、时间、身份、设备、唯一绑定、run和防重放，再进入HTTP资源／模型上限、grant、凭证／服务／placement／修订检查，最后按实际发送形式复核并调用WinHTTP。Node虚拟密钥不是Broker签名；两者的默认值、JSON解析、私网判断、响应限制和错误顺序目前不完全等价。

[BrokerHttpUseCase](../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)的正常HTTP结果带上游状态码，上游4xx/5xx仍可能表示交换已完成。流式协议需要`start → chunk → end`；中途失败不能伪造成功终态，sink失败后也不继续补帧。Broker防重放记录仅存进程内，同步管道被流式请求占用时不会同时处理下一个请求。

**进程寿命**：编辑保存经过候选校验与快照比较，不自动热更新已运行Node。[ProxyRuntime](../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)由会话持有，页面只借用实例，关页面不等于停止中转。[GatewayController](../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp)观察的是控制脚本；[GatewayProcess](../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayProcess.ps1)还须核对PID、创建时间、Node路径和命令行，端口占用本身不能证明进程归属。停止使用原实例记录，退出按各实例的stop_on_app_exit处理；未知状态不冒充已停，控制脚本超时也不证明Node已停。托盘图标只反映观察结果，不证明provider健康或授权有效。

#### 5. Git：草稿、计划、外部修改分开

[GitHelperUi](../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)保存的是JSONL配置；[GitUseCase](../../src/pipeline/L3_4-Git/L4_4_1-GitUseCase.cpp)和[GitConfig](../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)再根据真实来源、设备、仓库、凭证、placement和host生成计划。应用前重新构建计划，已有不同helper需要明确覆盖。实际配置先清除目标键，再写空helper及本项目helper；多条Git命令不是原子事务，中途失败可能留下部分修改。移除helper不删除业务凭证。

[GitCredential](../../src/pipeline/L3_4-Git/L4_4_2-GitCredential.cpp)消费调用方已校验的binding，`get`核对host并输出Git协议；`store/erase`不反写凭证夹。当前handler没有独立检查请求protocol，host规范化同时剥离`:80`和`:443`；这些只能描述为现有边界，不能宣称它完成了精确协议／端口隔离。协议输入容量和输出换行也需要后续专项校验。

[SshKey](../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)限制受管keys目录的直接子文件、拒绝保留名和reparse路径，读取前检查大小；并不自动设置目录ACL，也不执行SSH连接。大小检查到实际读取之间仍有文件变化窗口。

#### 6. 偏好：损坏时保留文件，保存时比较原内容

[UserConfig](../../src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp)只接纳两项已知设置，要求完整有效对象。默认值来自打包资源；用户文件损坏时保留原文件，当前会话回退默认值，不自动覆盖。保存验证两个值，比较原字节，写入并flush临时文件，重比后替换。比较与替换之间仍有竞态窗口，不能称为操作系统提供的原子CAS。界面恢复默认先改变会话值，后续保存可能把这两个会话值一起持久化。

#### 7. 开发空间：先准备系统，再管理会话与窗口

[WorkspaceModule](../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)把配置、计划和运行观察分开存放。计划绑定选中ID和rev，编辑使预览失效；Apply需要管理员提升及原生确认，不自动登录账号或打开编辑器。[DesktopAccount](../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)验证账号、设备、身份映射，写入时锁住目标、重载并比较修订。补齐多份引用按固定顺序加锁，但逐文件写入不是整体事务。

[IsolationApply](../../src/pipeline/L3_6-Isolation/L4_6_2-IsolationApply.ps1)依次核对路径／所有者／账号，保存回执和ACL备份，再准备账号、限制ACL、资料目录与启动器。失败可能留下已完成步骤，回执记录部分结果，没有自动完整回滚。删除配置也不等于撤销这些系统变更。

运行阶段有两种兼容路径：[WorkspaceRuntime](../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1)保留旧观察协议，[ManagedWorkspace](../../src/pipeline/L3_6-Isolation/L4_6_3-ManagedWorkspace.ps1)与[WorkspaceHost](../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)提供受管登录会话。原生host持有Windows登录令牌，子进程继承同一登录身份；这是LSA登录会话，不是另一个WTS桌面。管道核对管理者SID，窗口操作结合账号SID、登录SID、LUID及进程创建时间识别目标。

两个胶囊分别表达账号和编辑器窗口状态：关窗口只请求WM_CLOSE并保留保存提示；注销请求关闭同登录会话的窗口，等待其他进程和令牌释放，再观察登录会话是否消失。不能把“关闭编辑器”直接标成“账号已注销”。[WorkspaceController](../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)超时或窗口销毁只停止观察，不强杀子进程；unknown需要保留。首次窗口启动成功后才按选项创建快捷方式。

本轮没有登录真实账号、修改ACL或启动真实客户端。这些代码已存在，但当前机器的账号隔离和完整安装链仍待实机验收。

#### 本轮发现与后续修复清单

以下保留修复前源码和调用链确认的缺口；**审阅当时均未动态复现或修复，后续处理见集中修复07**。上一层L2-01纯echo复现是另一批证据，不借给本表。相关测试源只用于判断现有覆盖，历史通过结果不替代本轮验证。

| 编号 | 位置与问题 | 影响及验证重点 |
|---|---|---|
| F-01 | [HistoryDialog:92](../../src/pipeline/L3_1-Credentials/L4_1_3-HistoryDialog.cpp)无条件append_restore | 对仍有效的Proxy/Git配置恢复旧版本，会写出违反严格回放规则的restore；需覆盖有效记录的历史恢复 |
| F-02 | [FolderController:34](../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)跳过Proxy/Git只读检查，删除／恢复解析来源后未补查 | 自定义真实源为只读时仍可能写入；要区分投影只读与真实源只读 |
| F-03 | [FolderUi:208](../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)清理前取消计时并清空sequence | 剪贴板被占用、清理失败后丢失追踪，取消离开再重试也不再清理；需占用夹具 |
| F-04 | [EntityWrite:167](../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)备份名仅秒／PID／标签且允许覆盖 | 同进程同秒重复同类写入可覆盖较早备份；需独立唯一名和重复操作用例 |
| F-05 | [AiBindings:190](../../src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp)身份设备／能力列表为空才不限制 | 缺失、坏类型或无有效项可产生过宽候选，与运行时显式限制不一致；不等于已绕过运行认证 |
| F-06 | [GrantUseCase:58](../../src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp)重复授权判断未检查not_before | 未来才生效的授权被视作当前重复，阻止现在签发 |
| F-07 | [Grants:25](../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)分区播种先验证再另开文件读取 | 第二次读取缺打开、完整性和相同快照检查；源变化可异常，空／截断内容可能成为种子 |
| F-08 | [AiHttpDialog:238](../../src/pipeline/L3_2-Permissions/L4_2_3-AiHttpDialog.cpp)相关快捷写入只增resource_ids、不改placed scope；[GatewayAuthorization:68](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)仅explicit执行列表限制 | 规划器／Node仍可能扩到其他placement，Broker却限制非空列表；有grant时Node可能超出binding所列资源上限，需统一并做跨入口反例 |
| F-09 | [Gateway:104](../../src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs)认证前用未校验Host构造URL，异步handler外层无catch | 畸形Host可产生未处理拒绝；默认Node下可能退出，实际进程影响待复现 |
| F-10 | [Broker:297](../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)依次读stdout／stderr重用会清零的truncated | stdout截断、stderr短时可错误报告未截断 |
| F-11 | [BrokerCli:256](../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.cpp)流式入口仅识别type帧 | 前置普通拒绝JSON或非流请求普通成功被报未知流帧，需保留真实结果语义 |
| F-12 | [GatewayResponse:25](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponse.mjs)未执行累计响应上限；[GatewayAuthorization:111](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)同步grant子进程无timeout | 大响应缺预算限制；子进程挂起可阻塞整个Node事件循环 |
| F-13 | [GatewayPreparation:47](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayPreparation.mjs)bearer缺scheme时默认值不同于C++ | Node发送裸secret，C++默认Bearer；需统一契约和测试，尚未验证供应商表现 |
| F-14 | [GitConfig:165](../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)把所有非零查询退出当无配置；应用忽略首次清理错误，移除忽略Git退出码 | 查询失败可掩盖删除失败，误报移除成功；应用只检查目标值存在，不能证明旧链已清除 |

另有三组待验证并发边界：EntityWrite部分跨集合依赖只在加锁前检查，预期写后rev也可能在锁前过时；偏好保存的比较到替换有窗口；开发空间删除已应用配置时用确认前缓存的账号／窗口状态，确认后不重新观察。它们尚无故障注入或实机复现，不与已执行测试混写。

L5的状态回滚问题、L2的保护聚合、网络子字段、命令引用、读取完整性和UI问题继续保留。用户基本认可的是讲义批次，不代表这些缺口已解决。用户随后基本认可本批，不再有新的代码层需要排队；当前先集中核对下方资源，再处理已登记问题、必要回归和实机／发布检查，最后从共同确认的快照建立独立发布仓库，保留开发历史而不要求重复审核全部提交历史。

#### 本批全部文件索引

以下覆盖123份文件，行数包含空行和注释。索引用于按问题定位，不要求逐文件回复；19份产品资源仍按manifest单列，不因本次代码阅读自动通过。


**L3_1-Credentials（18份，4,336行）**

| 文件 | 行数 |
|---|---:|
| [L4_1_1-AuthResolver.cpp](../../src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.cpp) | 160 |
| [L4_1_1-AuthResolver.h](../../src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.h) | 59 |
| [L4_1_1-FolderValidation.cpp](../../src/pipeline/L3_1-Credentials/L4_1_1-FolderValidation.cpp) | 336 |
| [L4_1_1-FolderValidation.h](../../src/pipeline/L3_1-Credentials/L4_1_1-FolderValidation.h) | 32 |
| [L4_1_2-EntityWrite.cpp](../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp) | 924 |
| [L4_1_2-EntityWrite.h](../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.h) | 116 |
| [L4_1_3-FolderCommands.h](../../src/pipeline/L3_1-Credentials/L4_1_3-FolderCommands.h) | 42 |
| [L4_1_3-FolderController.cpp](../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp) | 381 |
| [L4_1_3-FolderLayout.cpp](../../src/pipeline/L3_1-Credentials/L4_1_3-FolderLayout.cpp) | 57 |
| [L4_1_3-FolderLayout.h](../../src/pipeline/L3_1-Credentials/L4_1_3-FolderLayout.h) | 25 |
| [L4_1_3-FolderUi.cpp](../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp) | 1250 |
| [L4_1_3-FolderUi.h](../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.h) | 42 |
| [L4_1_3-FolderViewLayout.cpp](../../src/pipeline/L3_1-Credentials/L4_1_3-FolderViewLayout.cpp) | 86 |
| [L4_1_3-FolderViewState.h](../../src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h) | 127 |
| [L4_1_3-HistoryDialog.cpp](../../src/pipeline/L3_1-Credentials/L4_1_3-HistoryDialog.cpp) | 135 |
| [L4_1_3-NetworkDialog.cpp](../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp) | 380 |
| [L4_1_3-RawDialog.cpp](../../src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp) | 143 |
| [L4_1_3-RecordDialog.cpp](../../src/pipeline/L3_1-Credentials/L4_1_3-RecordDialog.cpp) | 41 |

**L3_2-Permissions（30份，4,129行）**

| 文件 | 行数 |
|---|---:|
| [L4_2_1-AiBindings.cpp](../../src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp) | 362 |
| [L4_2_1-AiBindings.h](../../src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.h) | 44 |
| [L4_2_1-Grants.cpp](../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp) | 692 |
| [L4_2_1-Grants.h](../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.h) | 34 |
| [L4_2_1-Placements.cpp](../../src/pipeline/L3_2-Permissions/L4_2_1-Placements.cpp) | 30 |
| [L4_2_1-Placements.h](../../src/pipeline/L3_2-Permissions/L4_2_1-Placements.h) | 26 |
| [L4_2_1-RouteReadiness.cpp](../../src/pipeline/L3_2-Permissions/L4_2_1-RouteReadiness.cpp) | 42 |
| [L4_2_1-RouteReadiness.h](../../src/pipeline/L3_2-Permissions/L4_2_1-RouteReadiness.h) | 22 |
| [L4_2_2-GrantUseCase.cpp](../../src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp) | 93 |
| [L4_2_2-GrantUseCase.h](../../src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.h) | 43 |
| [L4_2_2-GrantWrite.cpp](../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp) | 504 |
| [L4_2_2-GrantWrite.h](../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.h) | 79 |
| [L4_2_2-HumanGrant.cpp](../../src/pipeline/L3_2-Permissions/L4_2_2-HumanGrant.cpp) | 57 |
| [L4_2_2-HumanGrant.h](../../src/pipeline/L3_2-Permissions/L4_2_2-HumanGrant.h) | 13 |
| [L4_2_3-AiHttpDialog.cpp](../../src/pipeline/L3_2-Permissions/L4_2_3-AiHttpDialog.cpp) | 257 |
| [L4_2_3-GrantScopeDialog.cpp](../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp) | 232 |
| [L4_2_3-GrantScopeDialog.h](../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.h) | 18 |
| [L4_2_3-IssuanceNavigation.cpp](../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp) | 56 |
| [L4_2_3-IssuanceNavigation.h](../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.h) | 10 |
| [L4_2_3-PermissionDialog.cpp](../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp) | 753 |
| [L4_2_3-PermissionDialog.h](../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.h) | 17 |
| [L4_2_3-PermissionDuration.h](../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDuration.h) | 57 |
| [L4_2_3-PermissionForms.cpp](../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp) | 282 |
| [L4_2_3-PermissionForms.h](../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.h) | 21 |
| [L4_2_3-PermissionHelp.cpp](../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp) | 88 |
| [L4_2_3-PermissionHelp.h](../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h) | 29 |
| [L4_2_3-PermissionProjection.cpp](../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp) | 171 |
| [L4_2_3-PermissionProjection.h](../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.h) | 19 |
| [L4_2_3-RouteRequirementDialog.cpp](../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp) | 67 |
| [L4_2_3-RouteRequirementDialog.h](../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.h) | 11 |

**L3_3-Proxy（44份，6,742行）**

| 文件 | 行数 |
|---|---:|
| [L4_3_1-GatewayConfig.cpp](../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp) | 233 |
| [L4_3_1-GatewayConfig.h](../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.h) | 50 |
| [L4_3_1-HttpAccessPolicy.cpp](../../src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp) | 164 |
| [L4_3_1-HttpAccessPolicy.h](../../src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.h) | 42 |
| [L4_3_1-HttpTransportPolicy.h](../../src/pipeline/L3_3-Proxy/L4_3_1-HttpTransportPolicy.h) | 20 |
| [L4_3_1-ServiceApi.cpp](../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp) | 838 |
| [L4_3_1-ServiceApi.h](../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.h) | 105 |
| [L4_3_2-Broker.cpp](../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp) | 755 |
| [L4_3_2-Broker.h](../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.h) | 53 |
| [L4_3_2-BrokerAuth.cpp](../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp) | 630 |
| [L4_3_2-BrokerAuth.h](../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.h) | 74 |
| [L4_3_2-BrokerCli.cpp](../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.cpp) | 474 |
| [L4_3_2-BrokerCli.h](../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.h) | 15 |
| [L4_3_2-BrokerHttpUseCase.cpp](../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp) | 433 |
| [L4_3_2-BrokerHttpUseCase.h](../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.h) | 33 |
| [L4_3_2-BrokerProtocol.h](../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerProtocol.h) | 63 |
| [L4_3_2-BrokerStream.h](../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerStream.h) | 15 |
| [L4_3_2-Gateway.mjs](../../src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs) | 242 |
| [L4_3_2-GatewayAuthorization.mjs](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs) | 159 |
| [L4_3_2-GatewayConfig.mjs](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayConfig.mjs) | 75 |
| [L4_3_2-GatewayModelPolicy.mjs](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayModelPolicy.mjs) | 5 |
| [L4_3_2-GatewayPreparation.mjs](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayPreparation.mjs) | 66 |
| [L4_3_2-GatewayReferences.mjs](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayReferences.mjs) | 38 |
| [L4_3_2-GatewayRequest.mjs](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs) | 85 |
| [L4_3_2-GatewayResponse.mjs](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponse.mjs) | 43 |
| [L4_3_2-GatewayResponseRedactor.mjs](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponseRedactor.mjs) | 22 |
| [L4_3_2-GatewaySnapshot.mjs](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs) | 85 |
| [L4_3_2-GatewayTransport.mjs](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayTransport.mjs) | 42 |
| [L4_3_2-WinHttpTransport.cpp](../../src/pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.cpp) | 276 |
| [L4_3_2-WinHttpTransport.h](../../src/pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.h) | 19 |
| [L4_3_3-GatewayController.cpp](../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp) | 84 |
| [L4_3_3-GatewayController.h](../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h) | 43 |
| [L4_3_3-GatewayProcess.ps1](../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayProcess.ps1) | 148 |
| [L4_3_3-ProxyRuntime.cpp](../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp) | 116 |
| [L4_3_3-ProxyRuntime.h](../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h) | 62 |
| [L4_3_4-AiAccessTray.cpp](../../src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.cpp) | 32 |
| [L4_3_4-AiAccessTray.h](../../src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.h) | 34 |
| [L4_3_4-GatewayDialog.cpp](../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp) | 288 |
| [L4_3_4-GatewayDialog.h](../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.h) | 18 |
| [L4_3_4-GatewayEditor.cpp](../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp) | 209 |
| [L4_3_4-GatewayEditor.h](../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.h) | 21 |
| [L4_3_4-ProxyProjection.cpp](../../src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.cpp) | 99 |
| [L4_3_4-ProxyProjection.h](../../src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.h) | 16 |
| [L4_3_4-ServiceApiDialog.cpp](../../src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp) | 418 |

**L3_4-Git（14份，1,399行）**

| 文件 | 行数 |
|---|---:|
| [L4_4_1-GitUseCase.cpp](../../src/pipeline/L3_4-Git/L4_4_1-GitUseCase.cpp) | 30 |
| [L4_4_1-GitUseCase.h](../../src/pipeline/L3_4-Git/L4_4_1-GitUseCase.h) | 25 |
| [L4_4_1-HostPolicy.cpp](../../src/pipeline/L3_4-Git/L4_4_1-HostPolicy.cpp) | 80 |
| [L4_4_1-HostPolicy.h](../../src/pipeline/L3_4-Git/L4_4_1-HostPolicy.h) | 21 |
| [L4_4_2-GitConfig.cpp](../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp) | 369 |
| [L4_4_2-GitConfig.h](../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.h) | 46 |
| [L4_4_2-GitCredential.cpp](../../src/pipeline/L3_4-Git/L4_4_2-GitCredential.cpp) | 137 |
| [L4_4_2-GitCredential.h](../../src/pipeline/L3_4-Git/L4_4_2-GitCredential.h) | 51 |
| [L4_4_2-SshKey.cpp](../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp) | 339 |
| [L4_4_2-SshKey.h](../../src/pipeline/L3_4-Git/L4_4_2-SshKey.h) | 65 |
| [L4_4_3-GitHelperUi.cpp](../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp) | 130 |
| [L4_4_3-GitHelperUi.h](../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.h) | 13 |
| [L4_4_3-GitProjection.cpp](../../src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp) | 82 |
| [L4_4_3-GitProjection.h](../../src/pipeline/L3_4-Git/L4_4_3-GitProjection.h) | 11 |

**L3_5-Preferences（4份，169行）**

| 文件 | 行数 |
|---|---:|
| [L4_5_1-UserConfig.cpp](../../src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp) | 58 |
| [L4_5_1-UserConfig.h](../../src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.h) | 11 |
| [L4_5_2-UserSettingsPage.cpp](../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp) | 91 |
| [L4_5_2-UserSettingsPage.h](../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.h) | 9 |

**L3_6-Isolation（13份，2,273行）**

| 文件 | 行数 |
|---|---:|
| [L4_6_1-DesktopAccount.cpp](../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp) | 205 |
| [L4_6_1-DesktopAccount.h](../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.h) | 20 |
| [L4_6_1-IsolationSetup.cpp](../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp) | 192 |
| [L4_6_1-IsolationSetup.h](../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.h) | 17 |
| [L4_6_1-WorkspaceController.cpp](../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp) | 132 |
| [L4_6_1-WorkspaceController.h](../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h) | 34 |
| [L4_6_1-WorkspaceModule.cpp](../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp) | 521 |
| [L4_6_2-DesktopRuntime.ps1](../../src/pipeline/L3_6-Isolation/L4_6_2-DesktopRuntime.ps1) | 67 |
| [L4_6_2-IsolationApply.ps1](../../src/pipeline/L3_6-Isolation/L4_6_2-IsolationApply.ps1) | 285 |
| [L4_6_3-IsolatedClient.ps1](../../src/pipeline/L3_6-Isolation/L4_6_3-IsolatedClient.ps1) | 65 |
| [L4_6_3-ManagedWorkspace.ps1](../../src/pipeline/L3_6-Isolation/L4_6_3-ManagedWorkspace.ps1) | 93 |
| [L4_6_3-WorkspaceHost.cpp](../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp) | 394 |
| [L4_6_3-WorkspaceRuntime.ps1](../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1) | 248 |


### 集中审阅06：产品资源与默认配置

**代码分层阅读已基本认可：221份、30,751行。当前集中核对19份产品资源：16份JSONL、1份SVG和2份ICO。** 其中JSONL共954物理行、951条非空记录；加上SVG共961文本行，二进制图标不按代码行计数。此处的“资源”是随程序使用的文案、字段声明、初始配置和图标，不是授权里的`resource_id`。

这是代码之后的配套检查，没有新增L6。主代理检查了全部JSONL的解析、ID、双语字段，阅读文案及关键消费者，核对默认值、图标结构与外观。下面按用途集中讨论，不需要逐条确认765条界面文本。建议先看默认值和四组差异，约30–60分钟；逐句润色所有双语文案可另留2–4小时。两者均为未实测估算。

| 分组 | 文件数 | 文本行 | 主要问题 |
|---|---:|---:|---|
| 导航和字段／动作声明 | 7 | 149 | 显示什么、哪些字段可编辑、按钮交给谁处理 |
| 空白配置、契约、偏好与Git模板 | 7 | 13 | 初始数据是否为空、默认值是否明确、有没有自动执行 |
| 初始化及客户端模板 | 1 | 26 | 引导是否对应当前GUI；模板如何替换为用户配置 |
| 双语界面文本 | 1 | 766 | 765条文本是否完整，提示有没有夸大能力 |
| 图形资源 | 3 | 7＋二进制 | 管理盾牌与中转钥匙是否易于区分 |

#### 1. 资源怎样进入程序

```text
打包JSONL → 资源加载器 → 字段、按钮、默认值或固定文案 → 已审过的业务模块
随包空白配置 → 创建用户工作区时复制／生成 → 用户目录中的修订和配置
客户端模板 → 核对计划并明确应用 → 替换占位符 → 独立客户端资料
```

[workspace.jsonl](../../src/pipeline/L2-Common/assets/workspace.jsonl)注册四个核心功能以及偏好、开发空间入口。`page`和`command`连接既有窗口分派；`core/home`控制导航用途，不代表该功能已启动或已经授权。

[字段与动作声明](../../src/pipeline/L2-Common/assets/INDEX_4.md)告诉共享界面“字段叫什么、放在哪一组、用什么编辑控件”。`read_only`、`sensitive`和界面分组不能代替业务层验证。按钮声明也不是脚本：例如`git.apply`仍必须进入Git用例，不能因资源里有这个名字就直接修改系统。

资源有两种来源：部分通过RC嵌入EXE，部分以工作区模板随包提供。[WorkspaceResource](../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)维护读取映射；已在L2审过的RC和resource.h只作为这里的连接依据，不重复增加文件数量。源码资源检查不证明最终安装器一定带齐文件，最终包仍需另行验收。

#### 2. 先确认默认值，而不是把模板当运行状态

| 内容 | 当前值／行为 | 阅读时要区分 |
|---|---|---|
| 中转监听 | `127.0.0.1:4011` | 这是新配置默认；端口被占用时不能据此认领其他进程 |
| 中转生命周期 | `auto_start:false`、`stop_on_app_exit:true` | 默认不随登录启动；明确保存与启停仍分开 |
| 空白中转 | `routes:[]`，`proxy.jsonl`没有记录 | 空模板不会提供可用路由或自动连接provider |
| 空白Git | `global:false`，`helpers.jsonl`没有记录 | 默认单仓库；保存记录不安装helper |
| Git快捷模板 | GitHub与Gitea两项，均`global:true`；GitHub为公开域名，Gitea地址留空 | 这是显式选择的全局草稿，与普通新建默认不同；仍须选凭证和确认应用 |
| 用户偏好 | 导航宽度240，允许180–360；权限说明默认展开 | 逻辑像素不是物理像素；恢复会话默认不自动覆盖文件 |
| 授权模板 | 只有声明和展示资料，没有预签发grant | 声明为只读不等于无法用专门的签发／撤销工具操作事件 |
| 开发空间入口 | 旧独立表单`create_account:false`、`desktop_shortcut:false`；原生配置模块新建均为true | 两个入口的默认值目前不同；不能写成全程序统一默认 |

中转契约把整个`routes`标记为秘密，字段声明还标记`placeholder`与`upstream_placeholder`。身份的`auth_key`也标记敏感。它们控制界面处理，文件仍是明文JSONL；历史、原文和复制路径必须结合前几层的问题一起核对。

`setup-guide.jsonl`里的`@PROFILE@`、`@TOKEN@`、`@BASE_URL@`和`@MODEL@`是待替换占位符。Codex、Claude Code、OpenCode模板分别写入对应环境变量和配置格式；其中token用于接入中转，不能将模板文件当作真实凭证文件。检查模板没有执行安装、启动客户端或发送请求，也没有证明各客户端最新版本兼容。

#### 3. 双语文本与图标

`ui_text.jsonl`包含765个唯一ID，各项都有非空中英文。当前[UiLocale](../../src/pipeline/L2-Common/L2_3-UiLocale.cpp)把固定文本合成为双语显示；`CRED_UI_LANG`仅提供检测标志，不能把它描述为切换后完全隐藏另一种语言。

扫描产品源码字面量后，653个完整界面ID均可在目录中找到；另核对12个拼接生成的开发空间状态ID。扫描最初命中的6个JSON路径和1个ID前缀已排除，不作为缺失翻译。未直接命中的旧条目不自动判为可删除：还需检查动态引用、备用入口和测试。此检查只证明键和值存在，不证明所有尺寸、换行和操作时机都正确。

管理入口使用盾牌图标，中转入口使用钥匙图标，便于区分两个托盘对象。ICO目录和每帧边界检查通过：盾牌含16、20、24、32、40、48、64、128、256尺寸，钥匙含16、20、24、32、48尺寸。已将实际ICO解码成预览检查外观，SVG也与盾牌造型对应；没有重绘或修改图标。不同DPI／主题下的真实托盘观感仍需UI验收。

![管理程序盾牌图标](../../src/pipeline/L2-Common/assets/CredLedger.ico)

![本地中转钥匙图标](../../src/pipeline/L2-Common/assets/CredLedgerProxy.ico)

#### 4. 本轮发现：先记清差异，再集中修正

| 编号 | 发现及位置 | 影响／当前状态 |
|---|---|---|
| R-01 | [setup-guide第5行](../../src/pipeline/L2-Common/assets/setup-guide.jsonl)及[ui_text的开发空间计划帮助](../../src/pipeline/L2-Common/assets/ui_text.jsonl)仍要求在终端输入APPLY，并把首次密码写成终端输入 | 当前GUI经WorkspaceController传入GuiConfirmed，提权后显示原生确认；CLI才保留输入APPLY。新建账号的GUI路径还可生成密码。文案应分别说明两条路径，不能让用户等待不存在的终端提示 |
| R-02 | [权限概念说明](../../src/pipeline/L2-Common/assets/ui_text.jsonl)第494行把设备、应用、游戏列为可授权资源 | 当前[L1词表](../../src/pipeline/L1-Core/L1-GrantVocabulary.h)只支持credential，且PermissionHelp实际使用该条文本。应说明设备／主体／应用是关联维度，不能宣称已支持额外资源类型 |
| R-03 | [中转托盘标题](../../src/pipeline/L2-Common/assets/ui_text.jsonl)第41行英文为`CredLedger ? Local API Relay` | 真实托盘消费者使用该键；问号不是设计中的分隔符。属于展示错误，待修正 |
| R-04 | [历史任务错误提示](../../src/pipeline/L2-Common/assets/ui_text.jsonl)第543行要求由`维护者`安装任务，部分提示仍按旧计划任务叙述 | 个人称呼不适合发布；GatewayController仍保留该错误映射，但当前进程脚本不产生这个任务错误码。应核对兼容入口后统一提示，不能仅因为搜索未命中就删除全部旧文案 |

以上保留资源审阅当时的静态核对结果；后续修正文案及验证见集中修复07。关于HTTP快捷操作“保存后收窄”、剪贴板“到期自动清除”的提示，分别关联上一批F-08、F-03及L2-06，不能只改文字就算修复实际行为。旧资源的存在不证明旧功能仍被使用；同样，能解析、双语完整也不意味着内容正确。

#### 5. 这批讨论以后做什么

代码层的阅读结论已记录，当前19份资源还在本批讨论中。接下来集中处理L5、L2、F与R编号的问题，优先验证授权／敏感数据／历史损坏和失败判据，再做相应回归。依赖许可、最终安装包、真实账号／ACL／客户端与provider另作交付验收；测试和构建实现不转为你的逐文件阅读负担。

独立GitHub仓库仍从共同认可并完成必要修复的快照建立，开发历史保留在原仓库；新仓库不要求重新审核旧提交历史。资源审阅不等于发布批准，本轮没有提交、推送或创建独立仓库。

#### 全部19份资源入口

表中行数包括空行。两份空白JSONL各占1物理行但没有数据记录；UI文本766行含765条记录。下表不包括已经计入L2代码的RC和resource.h，也不扩大为仓库中所有示例、文档图片或第三方文件。

| 文件 | 行数／记录 | 用途 |
|---|---:|---|
| [CredLedger.ico](../../src/pipeline/L2-Common/assets/CredLedger.ico) | 二进制 | 管理程序／窗口／托盘盾牌图标 |
| [CredLedger.svg](../../src/pipeline/L2-Common/assets/CredLedger.svg) | 7行 | 盾牌图标的矢量来源 |
| [CredLedgerProxy.ico](../../src/pipeline/L2-Common/assets/CredLedgerProxy.ico) | 二进制 | 独立中转托盘钥匙图标 |
| [ai_workspace.jsonl](../../src/pipeline/L2-Common/assets/ai_workspace.jsonl) | 2行／2条 | 开发空间导航标题及摘要字段 |
| [credential_management.jsonl](../../src/pipeline/L2-Common/assets/credential_management.jsonl) | 9行／9条 | 凭证字段与动作声明 |
| [credential_proxy.jsonl](../../src/pipeline/L2-Common/assets/credential_proxy.jsonl) | 48行／48条 | 中转字段、动作及敏感标记 |
| [credential_proxy/folder-contract.jsonl](../../src/pipeline/L2-Common/assets/credential_proxy/folder-contract.jsonl) | 2行／2条 | 中转配置的严格修订、布局及默认值 |
| [credential_proxy/proxy.jsonl](../../src/pipeline/L2-Common/assets/credential_proxy/proxy.jsonl) | 1行／0条 | 空白中转数据文件 |
| [git_assistant.jsonl](../../src/pipeline/L2-Common/assets/git_assistant.jsonl) | 23行／23条 | Git字段及预览／应用／移除动作 |
| [git_assistant/folder-contract.jsonl](../../src/pipeline/L2-Common/assets/git_assistant/folder-contract.jsonl) | 2行／2条 | Git配置的严格修订、布局及默认值 |
| [git_assistant/helpers.jsonl](../../src/pipeline/L2-Common/assets/git_assistant/helpers.jsonl) | 1行／0条 | 空白Git配置数据文件 |
| [git_templates.jsonl](../../src/pipeline/L2-Common/assets/git_templates.jsonl) | 2行／2条 | GitHub／Gitea全局草稿模板 |
| [permissions_management/definition.jsonl](../../src/pipeline/L2-Common/assets/permissions_management/definition.jsonl) | 54行／54条 | 权限字段、动作及展示声明 |
| [permissions_management/folder-contract.jsonl](../../src/pipeline/L2-Common/assets/permissions_management/folder-contract.jsonl) | 3行／3条 | 权限只读投影、事件分区及展示编辑规则 |
| [setup-guide.jsonl](../../src/pipeline/L2-Common/assets/setup-guide.jsonl) | 26行／26条 | 初始化步骤、隔离字段与三个客户端模板 |
| [ui_text.jsonl](../../src/pipeline/L2-Common/assets/ui_text.jsonl) | 766行／765条 | 765条固定双语界面文本 |
| [user_config.jsonl](../../src/pipeline/L2-Common/assets/user_config.jsonl) | 2行／2条 | 两项偏好的打包默认值 |
| [user_settings.jsonl](../../src/pipeline/L2-Common/assets/user_settings.jsonl) | 7行／7条 | 偏好编辑字段、范围与动作 |
| [workspace.jsonl](../../src/pipeline/L2-Common/assets/workspace.jsonl) | 6行／6条 | 四核心功能及偏好／开发空间注册 |


### 集中修复07：审阅问题修复与验证

用户已基本认可19份资源，至此首轮分层讲解覆盖原221份代码及19份资源。按本轮要求，**钥匙托盘图标右下角与钥匙齿形的协调**记录为后续视觉优化，本轮不修改ICO或SVG。前几节保留发现问题时的证据和源码基线；当前处理状态以本节为准。

这一阶段由三个既有子代理与主代理按文件分工修复，主代理统一编译和验证。目标是修复已登记的失败路径，保留原有授权、确认和历史规则；不是重新开始逐文件人工阅读。

#### 已处理的范围

| 审阅编号 | 改动后的行为 | 验证方式与边界 |
|---|---|---|
| L5状态回滚 | 先准备最终功能页，导航成功后才释放旧页；失败恢复会话值、页面与历史 | 专项覆盖拒绝离开、创建失败、损坏目标、导航拒绝和一次成功提交；磁盘初始化仍可能保留部分已生成文件 |
| L2-01、F-14 | Git使用直接argv；Git自身执行的helper另用POSIX单引号。只把规定退出码当作键不存在，失败不会冒充移除成功，写后核对完整目标链 | core测试及真实本地Git/sh合成调用覆盖包含空格、&、%、$、!和单引号的路径；不连接远端，不操作用户Git配置 |
| L2-02、L2-03 | 聚合保留隐藏规则；网络窗口、摘要和链接先过滤嵌套秘密／隐藏字段 | 虚构字段与URL回归；掩码仍不是文件加密 |
| L2-04 | 拒绝读取中断、不合法／越界修订和递增溢出 | 故障流及整数边界回归；仍不提供任意外部编辑器间的事务 |
| L2-05 | 多文件选择任一项取路径失败就整次失败，保留旧选择 | 已编译并检查失败分支；未注入真实Shell COM的部分失败 |
| L2-06、F-03 | 打开剪贴板后重验序号；被占用时保留待清理状态并重试；新复制内容不误删 | 隐藏窗口持锁、真实计时器重试和替换内容反例；测试只写虚构内容，不读取用户原剪贴板 |
| L2-07 | 标签绘制使用自己的DPI；设置自有字体后清掉旧字体角色 | 外部HFONT保持及跨DPI上下文渲染比较 |
| F-01、F-02 | 历史恢复使用专门入口与当前rev：有效记录追加update，删除记录追加restore；检查真实来源只读限制 | 普通restore语义保留，严格链与过期rev、只读来源分别测试 |
| F-04 | 用原子创建的独立目录分配备份，不覆盖较早备份 | 连续写入验证备份路径与旧内容保全 |
| F-05、F-06 | 身份设备／能力上限必须有效；重复授权判断考虑not_before | 坏类型、空值、坏项、未来生效及到期边界回归 |
| F-07 | 同一次读取完成授权事件验证及播种原行保留，全部源有效后才开始写目标 | 缺失、损坏、占用的源及原行／撤销链保全；仍非跨文件事务 |
| F-08 | C++与Node的placed范围取位置集合和非空resource_ids的交集；坏限制不被快捷保存过滤掉 | C++规划／快捷保存与Node反例；不新增授权动作或资源类型 |
| F-09至F-13 | 畸形Host拒绝当前请求；保留截断标志；流式入口接纳前置普通响应；Node执行响应预算、grant超时及Bearer缺省值 | Broker与Node合成测试，包括回环假上游；不代表真实提供方验收 |
| R-01至R-04 | 区分GUI原生确认和CLI输入APPLY；权限说明只列支持的credential资源；修正托盘英文分隔符，清理私人称呼及旧任务措辞 | 资源解析、键／双语字段及UI验证；没有改变图标形状 |

#### 本轮验证结果

- Debug核心与UI目标构建通过，14项核心／Broker／Node定向CTest全部通过。
- 剪贴板、字体／DPI、向导失败回滚三个专项通过；同屏双语UI冒烟通过。
- 本地Git/sh实际调用验证通过，全部使用虚构数据和隔离的用户配置，无远端连接。
- 本轮不把源码检查等同于动态验证：Shell COM部分失败注入、实际多屏、真实账号／ACL／客户端和最终Release包仍未验收。

当前自有产品仍221份代码，物理行数为31,044；本轮修改29份代码及2份JSONL资源。此前获基本认可的是修复前30,751行基线，本轮修复另列供复核。一万行目标仍未达，不通过省略注释或移动文件缩小计数。

修复前登记的静态问题不再被写成“从未出现”；旧讲义记录保留，当前实现和本轮证据另行记载。函数索引、源码摘要和HTML按最终保存的内容更新，历史复用审阅基线不重盖。

#### 剩余工作按性质区分

1. **后续视觉优化 VIS-01：**调整钥匙托盘图标右下角轮廓，使其更贴合钥匙齿形；以后同时检查小尺寸和深浅色背景。当前仅登记。
2. **仍需专门验证的实现边界：**EntityWrite跨集合依赖并发、偏好比较到替换的时间窗口、开发空间删除时缓存状态，以及Git协议／端口匹配范围。它们没有因本轮修复自动变成已解决。
3. **交付检查：**依赖许可／版本、最终Release安装与升级／卸载、真实账号／ACL／客户端和提供方。旧安装包不会因源码修复自动更新；尚未重新打包或发布。
4. **独立仓库：**从共同认可并完成必要验证的快照建立；保留原开发历史，不要求再次人工逐条审核提交历史。本段所属集中修复批次未创建仓库或推送；后续本地候选准备见本页接续进度和发行准备说明。

人工下一步可以直接看修复结果和剩余边界，不必阅读测试、构建脚本或重复阅读所有源码。正式交付前，需要把实际安装／运行结果与本轮合成验证分开记录。



## 1. 先回答三个问题

| 问题 | 学习目标 | 下一跳 |
|---|---|---|
| 这个程序管理什么？ | 四核心功能共用 JSONL 工作区与共享编辑界面；可选 Windows 隔离属于独立副作用路径 | [中文背景](../README.zh-CN.md)、[用户手册](../manuals/CRED-USER-MANUAL.md) |
| 一次操作怎样走到实际写入或网络？ | 区分展示、计划、授权判定、确认后的执行和结果投影 | 下文四条流程，再读[开发手册 §4](../manuals/CRED-DEV-MANUAL.md#4-模块职责与编辑入口) |
| 我们怎样逐文件确认它？ | 先定契约和快照，再逐个解释职责、调用者、不变量和证据 | 本文审阅顺序，以及[离线页的完整文件清单](index.html#review-files) |

阅读时把“设计意图”“当前实现”“测试证据”“人工确认”分开。目录名不会自动保证分层，文件摘要不会证明行为正确，历史 PASS 也不能替代当前检查。发现矛盾先定位到规范与代码，再明确修复或保留原因。

## 2. 四条真实流程

### 凭证：字段怎样变成修订

```text
选定凭证夹 → 目录契约 / JSONL → 快照与字段投影
GUI 编辑 / CLI 候选 → 预览与验证 → 明确 apply → writer / revision / CAS → 结果与刷新
```

从 [RecordDialog](../../src/pipeline/L3_1-Credentials/L4_1_3-RecordDialog.cpp) 的输入进入 [EntityWrite](../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)，再定位 [FolderModel](../../src/pipeline/L2-Common/L2_1-FolderModel.cpp) 的读取和修订写入。CLI 经 [L0-Cli](../../src/pipeline/L0-Pre/L0-Cli.cpp) 进入共享业务能力，具体命令是否预览、apply、如何退出，以[统一契约参考](../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)为准。

这里值得吸收的思想是“声明式资料与确定性执行分开”：增加字段可扩展资料和界面，但不会自动增加授权能力、HTTP endpoint 或 Broker operation。UI 的 readonly / secret 标签也不是业务授权。人工要检查未知字段保留、失败时草稿和原文件保留，以及过期 revision 被拒绝；不要只看成功保存。

### 权限：确认后为什么还要重验

```text
主体 / run / 设备 / 凭证 / 动作 / 时间约束
→ 关系解析与候选 → 用户确认 → 重读重验 → 目标分区锁 / CAS → grant 事件
使用时 → 纯策略判定 → allow 或明确拒绝
```

按 [Grants](../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp) → [GrantUseCase](../../src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp) → [GrantWrite](../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp) 阅读，纯判定另看 [GrantEvaluation](../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp)。[设备授权规范](../manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md)负责事件格式和分区语义。

预览与确认之间数据可能改变，因此“用户确认过”不等于“旧候选仍可写入”。把纯判定放在 L1、文件和锁放在实际 I/O 模块，能独立验证默认拒绝、到期、撤销与范围。代价是阅读一次操作需要跨模块；清楚的调用链与测试映射比机械增加层数更有价值。

### 代理：请求处理与进程寿命是两条线

```text
请求线：Node Gateway → request → authorization → preparation → transport / response → 审计与脱敏
运行线：GUI 运行命令 → ProxyRuntime → GatewayController → Node 进程 → 观测状态 / 托盘
Broker：已认证命令入口 → 私有 HTTP 用例 → 最终发送检查 → WinHTTP / 审计
```

先从 [Proxy 分支索引](../../src/pipeline/L3_3-Proxy/INDEX_3.md)选择请求线或运行线，再看 [GatewayRequest](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs)、[GatewayAuthorization](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)、[ProxyRuntime](../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)。Broker 的[认证入口](../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)与[HTTP 用例](../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)有自己的协议边界；它不是第二套可选 Native gateway 后端。

请求授权与进程“正在运行”是不同事实，托盘亮起不能证明任意请求被允许。C++ 和 Node 的实现差异必须逐项核对，不能凭相同字段名假定完全一致。例如模型服务引用及专用保存校验的差异已列入[统一契约参考](../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)。人工检查身份、grant、模型范围、最终发送、流式脱敏和审计失败路径；本教程不要求发送真实 provider 请求。

### Git：保存、预览和应用分开

```text
JSONL 配置 / 明确参数 → 凭证与 URL 解析 → host / scope 计划 → 预览与确认
→ GitConfig / SSH 实际执行 → 结果
```

从 [GitHelperUi](../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp) → [GitUseCase](../../src/pipeline/L3_4-Git/L4_4_1-GitUseCase.cpp) → [GitConfig](../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)阅读；[Proxy／Git 手册](../manuals/CRED-JSONL-PROXY-GIT.md)维护配置与命令约定。

保存 JSONL 不等于安装 helper，删除配置不等于卸载 helper。URL 专属配置和显式应用让副作用可见，也要求迁移设备后重新预览。审查时关注精确 host / scope、仓库路径、秘密不回显、移除不依赖凭证仍存在；教学练习使用合成目录，不修改真实 Git 配置。

## 3. 把参考思想变成审阅问题

参考项目提供的是可选择、可验证的方法；CredLedger 的适配和决定见[思想清单](../design/engineering/CRED-DESIGN-REFERENCE-CATALOG.md)，详细架构仍由[开发手册](../manuals/CRED-DEV-MANUAL.md)维护。

| 思想及价值 | 本项目落点 | 逐文件要问什么 |
|---|---|---|
| 单一可编辑权威，页面只做表达 | Markdown → 模板 / 生成器 → HTML / manifest | 这个结论由哪里维护？页面是否过期？同一状态是否被写成两份？ |
| 薄入口，共享确定性用例 | GUI / CLI 复用业务模块，规则与具体 I/O 分工 | 入口是否复制业务判据？同一操作从不同入口是否产生相同语义？ |
| 按实际职责分层和阶段，优先复用 | L0 入口、L1 规则、L2 共享能力、L3 功能、L5 装配 | 拆分是否减少重复和耦合？还是只增加文件与来回跳转？ |
| 审阅友好，减少人的检索负担 | 调用链、完整文件清单、不变量和测试映射 | 是否能解释文件为何存在、输入输出和失败副作用，而不依赖旧聊天？ |
| 反例和可复现证据 | 拒绝 / CAS / 脱敏 / 路径 / 漂移检查 | 如果故意破坏关键约束，测试会因正确原因失败吗？ |
| 开发历史与确认后的发布快照分工 | 共同审阅后建立独立仓库、独立提交历史 | 最终快照是否覆盖已确认文件与修复？是否仍依赖未交付的本机材料？ |

同一种手法有代价：抽象和索引需要维护，生成器可能自证循环，快照不能替代代码审查。采用时用真实问题证明收益；不为照搬参考仓增加空层、工具副本或额外审批。

## 4. 按层组织、逐文件核对的审阅方式

**当前文档阶段大致完成，代码部分从L0开始。** 层号说明代码职责，不规定教材必须自下而上阅读。先从用户可见的启动／操作建立全貌，再按真实调用链解释依赖。这个顺序是在本项目开发和讲解中形成的经验，随共同审阅发现继续完善并同步本页与生成HTML；不把最初的L1先行建议当作永久流程。经验依据见[EXP-13](../design/engineering/CRED-DESIGN-EXPERIENCE.md#exp-13从入口沿真实调用链组织共同审阅)。


用户已要求先完成新维护者注释再共同审阅。现在可以先读各代码文件开头的职责／流程，再沿类型与接口契约、关键分支原因阅读；测试与辅助脚本也注明了合成范围、默认行为及副作用。注释与生成清单不替代人工确认，先前讲解记录不作为旧摘要已通过的凭据。


当前版本范围：桌面账号／ACL及客户端启动已有原生开发空间实现，包括配置、预览／应用和窗口／账号双状态控制，不能继续按早期“V2暂缓”描述为未实施。当前代码、旧部署与新版本实机验证分别看待；正式发布前仍需核对真实账号、目录拒读和客户端使用，详见[桌面配置当前流程](../design/engineering/CRED-AI-DESKTOP-PROVISIONING.md)。


用户已选择按层集中审阅，当前按第0节的5个大组推进。助手核对本层全部文件并维护清单，交付整层的流程、发现和问题汇总；不再等用户逐文件确认后才继续。自动清单负责防漏，不替人作结论；当前没有任何代码文件因清单生成成功而被标为“人工已审”。

| 阶段 | 范围与顺序 | 重点 |
|---|---|---|
| 0 · 文档与基线 | 16份核心文档＋4份配套说明已大致审完 | 发现具体问题时回查；不重开整套文档队列 |
| 1 · L0整体 | GUI、CLI、AuthCli头文件及实现全部4份 | 启动／退出、参数、命令路由、协议与副作用 |
| 2 · L5整体 | 工作区装配全部8份 | 窗口、导航、向导与消息循环；依赖暂按接口解释 |
| 3 · L1整体 | 核心类型与规则全部16份 | 先明确领域不变量，便于随后判断适配层是否遵守 |
| 4 · L2整体 | 共享能力全部70份，按数据／平台／UI分段展示 | 输入输出、修订／锁、秘密、资源所有权与失败恢复 |
| 5 · L3/L4整体 | 六功能全部123份，按同层六章组织 | 具体用户流程、跨层调用、授权、配置和外部执行 |
| AI并行验证（不占必要人工清单） | tests、scripts、CMake、Presets及生成工具 | AI核查并记录实际结果；人工可按需查看结果，不要求审实现 |

每个文件的底层核对仍覆盖：为什么存在 → 谁调用 / 它调用谁 → 输入与输出 → 必须保持的不变量 → 成功和失败会产生什么副作用 → 用哪些验证反驳错误实现。向用户按层合并讲解这些结果，头文件和实现成对处理；共享模块首次详读，后续只说明相关契约。每批一次汇总确认，未解决问题明确保留，不把同层全部文件自动涂成通过。

发现问题先记入[同一执行回执](../log/STRUCTURE-EXECUTION-RECEIPT.md)，包含文件、当前摘要、发现、处置及验证；不要边讲解边悄悄改变审阅基线。按约定修复后列出变化文件及受影响调用方，再共同确认。人工结论以用户实际确认和记录为准，不从自动测试推断。

### 文档审阅01：README.md，公开首页要让谁看懂什么

**状态：2026-11-26用户确认三份入口文档基本完成，本轮转入设计审阅。** [打开当前README](../../README.md)。最初基线46物理行及摘要记录在[执行回执](../log/STRUCTURE-EXECUTION-RECEIPT.md#2026-11-25-正式文档审阅01readme)；随后按用户要求改为完整英文展示页，加入五张原生UI截图及轮播演示。下面逐段表保留对原始46行的审阅依据，不是新版本行号。这一份是未来GitHub访问者首先看到的介绍，负责回答用途、核心能力、开始方法、后续阅读和当前边界。完整字段和行为规则交给中文入口及专用契约。

**用户明确的分工：** 英文README面向人类展示，应该充分使用图片、真实演示和清楚的价值说明，不为节省AI token压缩内容，也不要求AI日常读取；中文README面向开发者与AI，精简维护阅读路线和必要背景，细节链接专用正文。二者的取舍按各自读者判断，不能用同一套篇幅标准。

2026-11-26入口文档调整：参考ai-project-scaffolding-skills的三份入口分工，英文README保留产品截图、演示与上手方法，先讲凭证／权限／连接场景；中文README只保留开发背景、任务导航和必要边界；AGENTS集中维护工作约定。具体AI客户端与开发空间能力仍如实说明，但不把一般产品介绍和开发说明反复写成AI协作宣言。下表是最初版本的审阅记录，不代表新版行号或人工已通过。

| 原文段落 | 新读者应理解什么 | 本轮审阅意见 |
|---|---|---|
| 原第3行：开发版下载 | 旧首页使用私人Gitea地址 | 已移出公开README；发布版安装说明直接面向GitHub Releases，内部版本记录归STATUS／分发回执 |
| 第5–14行：定位、四功能与图 | 管理凭证、签发／检查权限、代理请求、配置Git；四功能并列。JSONL是逐行JSON记录，契约声明字段；稳定ID用于程序关联，昵称供人识别 | 描述与当前设计一致；建议先说明凭证使用场景，再解释文件格式和技术栈 |
| 第16–20行：共享实现与执行边界 | GUI和CLI复用模块；保存配置与启停代理、应用Git、签发权限是不同操作 | 保留边界；可用截图、动图或演示展开实际操作，按展示效果组织，不以AI token为删减理由 |
| 第22–35行：阅读入口与构建 | 中文说明解释项目；AGENTS约束AI执行；源码开发需要工具链，安装包用户另有使用入口 | 应明确区分安装使用与源码构建；构建／测试命令由AI验证，不要求人工审工具实现 |
| 第37–42行：向导和桌面账号 | 向导创建／选择工作区；独立账号与ACL改变系统环境 | 统一英文表达；ACL已有实现和首页接线，V2是本轮范围暂缓，不能写成从未实现。待已有部署机器核对差异与实机证据后，再定展示状态 |
| 第44–46行：示例与安全边界 | 示例是虚构数据；练习使用副本；掩码不等于加密，合成检查不能替代真实部署验收 | 事实边界应保留，用短句解释，不把它包装成加密保险库 |

把术语放回场景：凭证管理回答“密钥属于哪个服务”，权限管理回答“谁在什么范围内可以使用”，代理回答“客户端怎样提交请求”，Git助手回答“哪些Git／SSH设置需要明确应用”。GUI是图形界面，CLI是命令行；共用生产模块表示共用实际业务代码，不是GUI必须启动命令行程序。`folder-contract.jsonl`描述可编辑的集合与字段，增加字段不会自动产生新授权或网络操作。

建议首页顺序为：**一句用途 → 能力与图片／演示 → 安装使用／源码构建两个入口 → 深入文档 → 当前能力边界**。一句用途的中文讨论稿为：“CredLedger在Windows上管理本地凭证和使用权限，并为AI客户端与Git工作流提供明确的调用与配置入口。”其中AI完整授权取决于路由配置；ACL的旧机器部署、当前源码集成及跨设备验证应分别表述。这是待讨论的表达，不是用户已确认的新定位。

本轮后续已修正英文混排、安装／源码条件和ACL状态表达，补充真实UI截图、演示步骤及图解。2026-11-26用户明确当前是在发布前审核，公开README已移除私人下载链接和内部版本播报，安装说明面向GitHub Releases；未确定公开仓库地址时不编造URL，没有发行附件时引导源码构建。用户要求核对已有部署机器，接续范围见[桌面配置接续说明](../design/engineering/CRED-AI-DESKTOP-PROVISIONING.md#8-已有部署机器的接续说明2026-11-25)。入口基本完成的结论来自用户本次反馈，不能从改写、推送或自动检查推导其他文件通过。

### 文档审阅02：设计入口，先核对原则再读契约

[打开本轮基本认可的修订版](../design/CRED-CONFIRMED-DESIGN.md)。2026-11-26已按当前源码更新产品定位、原生开发空间和运行边界，删除旧阶段安排；最初51行版本及摘要保留在回执中。用户随后表示“基本可以，下一份”，对应58行修订版。该反馈只记录设计入口的基本认可，不扩展为所有关联设计已逐项审核。

| 阅读段落 | 要理解的设计 | 本轮讨论重点 |
|---|---|---|
| 产品与使用方式 | 凭证、权限、本地中转、Git四项同级能力 | 已改为使用者任务与多种入口，编码客户端属于具体场景 |
| 详细设计与契约 | 数据、共享工作区、中转、开发空间和配置归属各有规范 | 入口负责导航；精确字段、操作与当前验证分别去对应正文／STATUS |
| 分层与流水线 | 入口、规则、共享能力、功能阶段、窗口装配 | 层级表达职责，不能把所有操作强行套进同一条流水线 |
| CLI与界面的共享执行能力 | 不同入口复用业务模块 | GUI不必启动CLI；仍要保留协议、权限和副作用差异 |
| 简化与迭代尺度 | 用真实需求减少重复，按改动选择验证 | 不为压行删除必要行为；测试／工具／构建实现不回到必要人工清单 |

预读发现的旧定位、待补中转启停和隔离状态已按用户要求更新。关联的工作区、数据、中转、桌面和配置归属文档同步核对；当前规范与历史实现分开，不能再以旧端口、模态入口或阶段计划指导新版本。文档修正不等于增加功能或完成实机验收；设计入口已获基本认可，关联文档按阅读顺序继续讨论。

设计入口讨论完成后，优先读[目录契约与实体关系](../design/data/CRED-FOLDER-CONTRACT-DESIGN.md)，理解记录如何关联、字段如何驱动界面；再按真实流程读[统一契约参考](../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)、权限／接入规范，最后进入L0代码。构建与测试命令由编码助手执行，人工聚焦设计和产品行为。

### 文档审阅03：目录契约，先读懂资料如何组织

[打开目录契约原文](../design/data/CRED-FOLDER-CONTRACT-DESIGN.md)。下文保留此前分两段讲解的学习材料；当时版本202物理行、约3,887汉字及950个英文词／标识符，25–40分钟是未实测的阅读假设。当前全文已纳入批量修订，篇幅见上方清单，不再等待完成此段才处理下一份。

本次先区分五个概念：

| 概念 | 在本项目中的含义 | 例子 |
|---|---|---|
| 凭证目录 | 一份契约与多份业务JSONL组成的数据目录 | 个人工作区的`creds` |
| 集合 | 按用途分组的物理文件 | `L1_4-ProductivityAccounts.jsonl` |
| 实体 | 程序理解的对象类型，可跨多个集合 | 五类账号集合都属于`app` |
| 记录ID | 对象的稳定键，引用存它 | `example-account-1` |
| 昵称 | 人阅读和修改的名称，不承担关联键职责 | `Inference-Account-1` |

十五集合可先按用途归成五组：2份凭证、5份账号、3份服务／运行配置（服务、应用定义、模型服务）、3份身份（人、设备、助手）、2份关系（凭证位置、应用实例）。集合数不是实体类型数；文件名前的L0–L4表示资料分组和浏览次序，与源码分层L0–L5不是同一套约束，更不限制引用必须单向。

**单源关系的核心是分清不同秘密和同一秘密的复用。** 账号自己的登录密码留在账号记录；独立或多处复用的材料放在凭证记录；提供方API密钥也作为凭证，`app_id`指向其所属账号。账号的`credential_id`表示选用某份共享凭证，不是拥有的全部密钥。已有密钥通过`app_id`反查即可，不再维护另一份可写的拥有列表。账号密码与API密钥通常是不同秘密，可以同时存在；同一秘密则不要为每种展示关系复制一遍。当前程序不会自动检测或清理用户填入的重复秘密。

例如教学账号`example-account-1`有自己的登录密码，教学API密钥`example-key-1`用`app_id`引用该账号，并保留运行时需要的`service_id`。修改账号昵称不改变密钥的引用；不能只因服务可从账号推导，就删除仍有消费者的`service_id`。

这一段核对了十五集合的分组、账号自有密码／共享凭证／API密钥的职责，以及稳定ID、昵称和反向查询。用户基本认可后，继续下面的字段、引用与修订；教学数据不等于已授权或可启动的部署配置，权限判断另有契约。

### 文档审阅03续：字段声明、引用与修订

这次读同一份目录契约的第3–6节，不另换文件。先把`folder-contract.jsonl`看成“这组资料怎样读、怎样编辑”的声明，业务记录则是实际内容；声明界面规则不等于创造新的业务能力或运行授权。

| 声明组 | 决定什么 | 要保留的区别 |
|---|---|---|
| `file`／`identity`／`key_fields` | 文件对应哪种实体、用什么键识别 | 文件名、实体类型和ID是三件事 |
| `defaults`／`required_fields` | 新草稿默认值及保存必填 | 默认不回填旧记录；`false`和`0`不算缺失 |
| `secret_fields`／`hidden_fields`／`readonly_fields` | 掩码、显示与编辑限制 | 掩码不加密；界面保护不代替运行授权 |
| `field_labels`／`ui.columns`／`ui.groups` | 标签、列与分组 | 改标签不改变字段键或含义 |
| `ui.references`／`summary_fields` | 引用跳转和只读汇总 | 存目标ID，显示名称从目标记录解析，不复制反向列表 |
| `repeatable`／`custom_fields`／`type_view` | 编号项、自定义字段和按类型显示 | 仍须遵守必填、秘密、隐藏与只读约束 |

例如账号的`username-1`与`secret-1`是一组登录资料，新增第二组用`username-2`／`secret-2`。声明`secret-*`时，星号匹配从1开始的正整数编号；它不是任意字符串通配规则。普通自定义字段可保留string／number／boolean／object／array／null类型，但不能覆盖系统或受保护字段。新增应当保密的字段需要先登记秘密声明，否则会按普通资料展示。

引用的方向必须按实体解释。例如`model-service.model_id`是服务端要求的实际模型名称，而`ai-binding.model_id`存的是模型服务记录ID。同名键不代表同一种值。修改模型服务昵称不改引用ID；界面出现的关联名称和`summary_fields`也不成为另一份可写数据。

**修订保护针对的是保存时的数据状态。** 假设打开记录时读到`rev=3`，另一位维护者先保存成`rev=4`，你持有的旧草稿不应直接覆盖当前记录；保存端按该操作的修订／冲突规则重新校验，冲突时保留草稿，再重读处理。成功保存追加新修订，不重写旧行或重置成`rev=1`。普通凭证的已删除／单记录历史、权限事件链和Git历史过滤各有规则，不能仅凭一个“历史”按钮推定实现相同。严格配置集合的`strict_revisions`也不是所有记录默认开启的开关。

第5节的教学链可以这样读：应用实例的`model_id`→模型服务记录的`credential_id`→API密钥的`app_id`→所属账号的`service_id`→服务；身份归属、设备部署和凭证位置是另外几条关系。示例使用`draft`、`DEMO-ONLY`和占位模型值，没有grant事件或运行路由，不能把“资料能连起来”理解为“可以请求服务”。第6节再区分契约可配置部分与运行端仍固定消费的键：即使账号能推导服务，当前`credential.service_id`仍有消费者，不能仅为数据整洁而删除。

本段的复核重点是字段声明的能力边界、同名字段的不同语义，以及冲突时保护新版本的规则。它与[统一契约参考](../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)已一起完成本批整理，等待集中复核，不再作为逐篇推进的等待点。

### 预读示例：L0-Gui.cpp，从启动到退出

[打开源码](../../src/pipeline/L0-Pre/L0-Gui.cpp)。当前73物理行；行号可能随注释变化，阅读以函数和调用名定位。它准备GUI运行条件，再把控制交给主窗口，在结束后释放启动层资源。

```text
Windows 运行库 → wWinMain
  → DPI ／ COM 初始化 → 读取参数 → AppContext ／ WorkspaceOptions
  → 可选 --startup 当前配置检查
  → RunApplication → 创建窗口 ／ 消息循环 → 返回退出结果
  → 等待后台读取完成 → 关闭日志 ／ COM → 返回退出码
```

**文件顶部。** 三行注释是阅读地图。随后 #include 声明本文件要使用的接口：AppWindow提供主窗口入口，GatewayConfig提供代理启动策略，UiReadTask提供读取任务收尾，AppContext／Log／Platform提供上下文、日志和编码／路径工具。objbase.h对应Windows COM，shellapi.h对应命令行解析，cwchar提供宽字符比较。包含头文件是编译期的声明引入，不代表启动时逐个运行这些模块；尚未用到的实现此刻不展开。

**StartupArgument。** 匿名namespace让辅助函数只在当前.cpp可见。它接收宽字符选项名（如L"--folder"）；flag=false表示取后面的值，true表示只问开关是否存在。CommandLineToArgvW解析Windows命令行；argv[0]是程序自身，所以循环从1开始。wcscmp返回0表示完整名称匹配；普通选项取后一个参数，开关用路径L"1"作非空标志；第一次匹配后break。LocalFree与参数数组分配配对。没有找到或解析失败时返回空path，不创建目录。

例如没有参数时，各值为空，采用普通GUI路径；--proxy-only只设置启动模式，不会把字符串"1"作为真实目录访问。当前每次查询都重新解析整条命令行，只支持独立选项名和后续值，不支持--name=value，也不主动阻止下一个开关被当作值。后续仍须验证真正使用的配置。这是现有边界，本轮讲解不改变解析器。

**wWinMain 函数头。** 这是Windows GUI程序经运行库进入的函数。int是最终退出码，WINAPI是调用约定。instance标识当前程序模块，供窗口／资源使用；show是建议显示方式。两个未命名参数未使用，本实现自行通过GetCommandLineW读取Unicode命令行。L前缀表示宽字符串，便于Windows接口处理中文路径，与普通UTF-8字符串有区别。

**初始化。** EnablePerMonitorDpi先于窗口／字体创建；CoInitializeEx使用单线程单元模式初始化COM，供系统对话框等调用使用。返回结果保存在com，只有SUCCEEDED时才在末尾配对反初始化；当前代码未在此因COM失败立即退出。AppContext保存--folder和--proxy-config，构造本身不读取凭证。InitLog尝试打开运行日志，其返回false不会在这里阻止启动。

**启动选项。** --workspace非空时转绝对路径并作词法整理，不等于检查存在或访问权限。--proxy-only为真时关闭首次向导和选夹，普通模式允许相应流程；入口只传意图，具体显示／加载留给宿主实现。

**--startup 提前退出。** 这个开关用于已有登录启动入口。配置读取失败、生命周期策略无效或auto_start=false时，关闭日志、配对释放COM并返回0。这里的0表示“当前无需启动”，不证明代理已运行。重新检查当前配置能避免旧快捷方式覆盖用户已经关闭的自动启动设置；普通手动启动不经过这段判断。

**RunApplication 与计时。** 花括号形成局部作用域；ScopedLogTimer构造记起点，离开作用域析构记耗时和结果。RunApplication接收模块句柄、显示方式、上下文和选项，在L5准备工作区、创建窗口并运行消息循环；通常在事件循环结束后才返回。startup.Result按返回码记录ok／failed；计时覆盖整个RunApplication调用，不能解释成首屏显示耗时。

**正常退出。** 先Drain等待已登记后台读取返回，再关闭日志，再在COM初始化成功时CoUninitialize，最后返回主窗口退出码。Drain可能等待磁盘I/O；取消页面结果不等于终止线程。这里是正常返回路径，wWinMain没有最外层try/catch，不能据末尾清理语句保证任何异常都能走到收尾。

**本次审阅关注。** 入口保持薄，启动选项与业务执行分开，登录启动尊重当前配置，正常收尾次序明确。轻量参数语法、缺少集中异常处理、未检查部分初始化返回值是要结合调用场景理解的现有边界，本轮没有修复或宣称无问题。源码未修改，讲解已开始不等于用户确认通过。

**下一跳。** 先打开[L5-AppWindow.h](../../src/pipeline/L5-Workspace/L5-AppWindow.h)看RunApplication声明，再读[L5-AppWindow.cpp](../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)的对应实现；先理解窗口创建／显示和消息循环，不一次通读大型文件。选定用户操作后，再沿L3→L2／L1展开。

### 补充材料：L1-GrantTypes.h（遇到授权调用时阅读）

[打开实际文件](../../src/pipeline/L1-Core/L1-GrantTypes.h)。这份头文件只定义授权各阶段共用的值类型，不读 JSONL、不校验事件链、不认证身份，也不执行获准操作。它让加载器、纯判定器和入口使用同一套数据语言，避免分别定义一份字段。

| 顺序 / 类型 | 要表达什么 | 审阅时保留的边界 |
|---|---|---|
| GrantConstraints | 允许的 metadata 字段、操作、模型和可选资源修订约束 | 这些是限制条件；空集合的具体含义由对应 action 的判定规则决定，不能统一当作任意允许 |
| GrantEvent | 一次 issue 或 revoke 事件：权威、主体、run、设备、凭证、动作、有效期与操作者 | event_id 是事件标识，id 是授权标识，rev 是授权事件修订；不能与 credential 的资源修订混为一谈 |
| Grant | 一条 issue 及其可选 revoke 的重放结果 | has_revoke 默认 false；事件是否合法、怎样重放由加载器负责，不由这个结构体保证 |
| GrantStore | 已加载的授权集合、事件数量、尾事件 ID 和错误 | ok 默认 false，未成功加载不能被当作“空授权库已验证”；tail_event_id 用于相应文件／分区的事件链与 CAS，不是跨目录事务 |
| GrantRequest | 这次请求的主体／run／设备、资源、动作、约束输入和显式 now | 这是调用方提供的数据，字段存在不代表身份可信；调用入口负责认证、可信时间和资源修订来源 |
| GrantPolicy | 可信调用方提供的策略开关 | allow_ai_read_secret 默认 false；当前 CLI 不提供放开它的参数 |
| GrantDecision | allow、原因码、退出码和命中的授权／事件 | allow 默认 false，exit_code 默认11；拒绝同样可能携带候选授权 ID，不能以 ID 非空判断允许 |

例如，一次“AI 用指定凭证执行 http.request”的请求，会把主体、run、设备和凭证 ID 放入 GrantRequest，action 为 use_credential 或 proxy_exec（按实际入口），operation_id 为 http.request，并传入当前模型与时间。判定器必须进一步验证存在完整匹配的有效授权和对应限制；仅把这些字符串填进结构体不会获得权限。

本文件三个关键默认是 GrantStore.ok=false、GrantPolicy.allow_ai_read_secret=false、GrantDecision.allow=false。默认值只能帮助调用方保守起步，不能代替完整验证。trusted_management_entry 也是可信调用方作出的声明：Broker 强制为 false，纯判定函数无法凭一个 bool 自证它来自可信人工入口；管理 CLI 的显式参数只用于其本地判定上下文，不能当作远程身份认证。

时间字符串旁的 *_epoch 是加载时计算的 UTC 秒，用于判定比较；不要由不可信请求任意构造“已验证”的 GrantStore。message 的“不含秘密”是调用约定，并非 std::string 自动脱敏。字段保持字符串是为了复用现有协议，代价是拼写和组合合法性必须由解析器／判定器检查；不在这轮讲解中悄悄改为 enum 或更换 schema。

可选验证依据（无需人工审测试实现）：[纯策略默认值和拒绝测试](../../tests/core/cred_grant_policy_tests.cpp)、[事件解析／重放](../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)、[判定实现](../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp)和[Broker 的可信请求构造](../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)。这里只准备讲解，不自动登记人工通过；本次该文件只补注释，运行语义保持。下一份先读 GrantEvaluation.h 的函数契约，再沿 GrantEvaluation.cpp 看实际拒绝顺序。

### AI验证与可选证据入口

下表供AI验证和人工按需查证，不是必要人工阅读清单，也不是本轮通过声明。源码与测试详情可从[统一契约参考 §6](../manuals/CRED-JSONL-CONTRACT-REFERENCE.md#6-源码测试与维护)和[测试索引](../../tests/INDEX_1.md)继续进入。

| 关键期望 | 已有用例 / 命令入口 | 应关注的失败路径 |
|---|---|---|
| 凭证写入不丢未知字段、过期 revision 不覆盖 | [entity write](../../tests/core/cred_entity_write_tests.cpp)、[placement write](../../tests/core/cred_placement_write_tests.cpp) | 冲突、锁忙、准备 / 提交失败 |
| grant 默认拒绝，签发写入与纯判定一致 | [grant policy](../../tests/core/cred_grant_policy_tests.cpp)、[grant write](../../tests/core/cred_grant_write_tests.cpp)、[CLI 契约](../../tests/integration/cred_grant_cli_contract_tests.mjs) | 到期、撤销、越界、CAS、秘密不回显 |
| Broker 在认证和最终发送边界拒绝不合法请求 | [Broker auth](../../tests/integration/cred_broker_auth_tests.cpp)、[Broker HTTP](../../tests/integration/cred_broker_http_tests.cpp)、[Broker CLI 流](../../tests/integration/cred_broker_cli_tests.cpp) | 签名 / 重放 / 权限 / 传输失败、缺少终态 |
| Git 预览不改环境，应用范围准确 | [Git tests](../../tests/integration/cred_git_tests.cpp) | host 不匹配、参数无效、移除路径 |
| 文档生成有来源，检查只读且能抓漂移 | [structure checks](../../tests/integration/structure_checks_tests.mjs) | 源码 / 资源 / 来源变更、损坏链接、过期生成物 |

执行定向测试前按实际变更选择并构建相应目标。CMake、Node 和工具链可用性以当前环境为准；不能把“存在测试文件”当作“本轮测试通过”，也不因纯教学文档变化机械重跑产品全量矩阵。

## 5. 审阅后再建立独立历史

用户已明确：优化完成后一起逐文件审阅，修正并确认最终快照，再以该快照建立独立仓库和独立提交历史，之后准备 GitHub 发布、博客与简历展示。新仓库不继承开发期间的旧提交，发布前无需逐条回读旧提交历史；旧仓库保留追溯。

这减少的是旧历史带来的审查负担，最终代码、依赖、许可证、交付文件和本机配置边界仍需确认。当前教程和生成清单只为这次审阅做准备，不创建仓库、不重写历史、不发布。首次提交的输入必须是双方确认后的实际快照，后续修复继续保留正常提交记录。
