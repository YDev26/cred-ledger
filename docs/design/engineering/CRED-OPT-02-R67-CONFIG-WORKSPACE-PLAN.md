# OPT-02 R6/R7：配置对象驱动的统一凭证夹工作区

> 文件版号：v1 · 日期：2026-11-19 · 状态：CODE/SYNTHETIC，C0–C5 的 20 项已执行；个人 Gitea 开发检查点已核实，稳定性开放，交回设计复核；取代尚未发送的 R6 单独交接稿 · 读者：用户 / Sol 执行会话 / 设计复核会话 · 来源：用户确认四功能共用凭证夹工作区、认可“配置对象 → 字段契约 → 专用操作”，并明确新增需求纳入即将发送的同一任务书；当前事实以 [STATUS](../../log/STATUS.md) 为准。

## 1. 本轮范围与顺序

**当前交接更新：** C0–C5 已交回，见同一回执 §19。用户指出视觉退化、设置页滚动残影与主详情/二级编辑不一致；当前 R8 已实施并聚焦验证；用户后续明确私人 Gitea 快速迭代只做一次同屏双语 UI 冒烟，矩阵/全量改为手动工具，见回执 §21.6；原始残影尚未复现，R8.6 保持开放，证据见同一回执 §21。下文 §1–§8 是 R67 实施依据与历史交接，尤其“普通编辑在右侧”已被最新二级编辑约定替代，不能再次照旧执行整批。

用户明确原 R6 尚未转交。因此本轮一次交接，同时完成原 R6 的必要收尾和新增 R7 配置/工作区迁移；不再等待一个尚未发出的批次。本文是唯一当前交接入口，旧 [OPT-02 计划 §14](CRED-OPT-02-WORKSPACE-AND-TRAYS-PLAN.md#14-下一份唯一任务单r6-可读性与稳定性收尾2026-11-19)作为缺口、诊断和备份约束的参考，旧 “Execute only section 14” 指令失效。

核心原则：**以配置对象为入口，以字段契约生成界面，以专用操作完成业务。** 产品设计正文见[统一工作区 §3.1 / §3.2](../ui/CRED-UNIFIED-WORKSPACE-DECISION.md)。本轮要让四个功能真实使用共享路径上下文、导航及契约呈现，不以新增几份未被程序消费的 JSONL 作为完成。

顺序：保全与有界稳定性调查 → JSONL 契约及用户配置 → 公共工作区/呈现逻辑 → 四功能接入 → 最终布局与聚焦验证 → 文档和个人 Gitea 备份。原 R6 缩字/裁剪修正在最终新布局上完成，避免两次重排。若发现可定位的生产生命周期缺陷，先修再迁移相关代码；若既有间歇问题在预算内未定位，保留开放证据并完成可独立推进的工作，不无限重跑。

不执行 OPT-03 Native 用例拆分，不新增插件系统、脚本执行器或通用工作流引擎；保留现有 API、目标、注册测试及授权、CAS、审计、HTTP、Git 和退出码语义。允许按本计划更改 UI 导航及个人偏好持久化，其行为变化须明确记录。

## 2. 文件位置与数据归属

所有新增项目文件都在已有根项内，根目录仍少于 16 项。下列文件在执行时创建；本设计阶段不提前制造未接入运行时的配置。

| 位置 | 内容 | 维护/写入方式 |
|---|---|---|
| `src/resources/workspace/credential_management.jsonl` | 凭证集合入口、常用列/动作与现有 FileContract 的映射声明 | 项目维护的功能描述，不复制凭证记录 |
| `src/resources/workspace/permissions_management.jsonl` | 主体、绑定、grant 的显示字段、筛选、只读属性和授权动作标识 | 项目维护的功能描述，不保存实际 grant |
| `src/resources/workspace/credential_proxy.jsonl` | 配置/路由字段、状态投影及保存/启停动作标识 | 项目维护的功能描述，不复制实际代理配置 |
| `src/resources/workspace/git_assistant.jsonl` | 仓库、scope、凭证引用、预览/应用/移除动作的描述 | 项目维护的功能描述，不保存机器 Git 配置 |
| `src/resources/workspace/user_settings.jsonl` | 两项用户偏好的字段类型、范围和双语标签 | 用户设置界面的字段契约，与默认值分开 |
| `src/resources/workspace/user_config.jsonl` | 用户偏好的完整默认值模板 | 入库，只读来源，运行时不覆盖它 |
| `src/resources/workspace/INDEX_3.md` | 上述直接子项与本层说明 | 同步 `src/resources/INDEX_2.md`，不增加根项 |
| `%LOCALAPPDATA%\CredLedger\user_config.jsonl` | 当前用户实际偏好 | 应用专属目录；仅用户明确保存时创建/更新 |

这满足“项目中有对应功能 JSONL 与 user config JSONL，且在凭证夹之外”的要求；项目模板和实际用户副本分别管理。开发/测试通过显式注入的临时配置路径运行，不写真实用户配置目录，也不把用户副本放进 Git。具体系统目录通过 Windows 已知目录 API 获取，不硬编码用户账户路径；解析失败报告原因，不回退到 cwd 或凭证夹。

运行时不依赖源码 checkout 或启动 cwd：将静态功能描述与默认模板通过现有 Windows RC/RCDATA 机制随产品构建打包，生产与 UI 测试目标使用相同来源。资源缺失或版本不支持明确显示配置错误，不悄悄启用另一份 C++ 字段清单。测试允许从内存字节/虚构文件注入解析器；不新增面向普通用户的任意资源覆盖入口。

JSONL 本轮的职责是展示契约和个人偏好。凭证夹 `ui-contract.jsonl` 与记录修订、代理 JSON、Git 原配置、grant/audit 保留各自权威来源，禁止双写镜像。本轮不将这些业务文件整体转换为 JSONL 新格式。

## 3. 功能契约最小格式

UTF-8，每个非空行一个 JSON 对象；版本 `v: 1`，每份一个 `kind: "object"` 头，其后为 `field` / `action`。`id` 在本文件唯一；`key` 是数据投影字段名，不能当作文件路径或任意函数名执行。

示意（字段名称与投影绑定属于本轮实现契约）：

```jsonl
{"v":1,"kind":"object","id":"credential_proxy","label":{"zh-CN":"凭证代理","en-US":"Credential Proxy"},"adapter":"credential_proxy"}
{"v":1,"kind":"field","id":"proxy.config_path","key":"config_path","label":{"zh-CN":"配置文件","en-US":"Configuration file"},"type":"path","access":"read_only","view":["details"],"required":true,"sensitive":false}
{"v":1,"kind":"action","id":"proxy.start","label":{"zh-CN":"启动","en-US":"Start"},"command":"proxy.start"}
```

- `label` 两种语言必需且同时显示；`description` 可选，存在时也是同屏双语。迁移到契约的文案/字段清单以契约为唯一正文，其他消费者通过共享读取入口复用，不维护 C++/JSONL 双份手工副本；无关旧词汇表不做全量重写。
- `field.type` 本轮支持 `string`、`path`、`boolean`、`integer`、`enum`、`string_list`；`access` 为 `read_only` 或 `editable`；`view` 为 `list` / `details` / `editor` 的非空子集。允许有界 `min`/`max`、枚举选项、显示顺序和分组，不支持脚本表达式。复杂路由/授权步骤仍由专用编辑器承接。
- JSONL 与输入加载器校验版本、行格式、重复键/ID、必需值、类型、选项、字段/动作引用。空行可忽略；错误给出文件/行号与原因。设明确大小上限（每文件 1 MiB、最多 4096 个非空行、单行最多 64 KiB），拒绝越界；文档及解析器同口径。未知契约成员或动作不能静默执行或改为另一个动作。
- `adapter` / `command` 映射到编译期显式登记的现有处理器；契约只能选择已支持能力，不能增加权限或发出任意 shell/进程请求。按钮是否可用和最终命令校验由业务事实决定，不能信任 JSONL 的只读标记作为安全控制。
- 敏感字段默认掩码，不进入用户偏好、历史导航或诊断。凭证夹 FileContract 的敏感/只读标记只能被合并得更严格，不能由应用展示契约解除；授权记录只能经原专用 writer 操作。

契约解析与中间模型不依赖 HWND；呈现层消费已验证契约。复用现有 FileContract、UiLocale、WorkspaceUi 与字体/控件能力，避免创建另一套业务 schema 校验器。解析器只负责 UI/偏好结构，业务有效性仍由原服务校验。

## 4. 用户配置最小闭环

本轮只加入两个真实生效的偏好，避免先造大量没有消费者的设置：

```jsonl
{"v":1,"key":"workspace.navigation_width","value":240}
{"v":1,"key":"permissions.show_concepts","value":true}
```

`workspace.navigation_width` 使用 96 DPI 逻辑像素，范围 180–360；窗口过窄时临时重排/限制显示宽度，不把缩窗结果自动写回用户设置。`permissions.show_concepts` 控制权限页初始说明展开状态；页面 F1/展开/收起仍只改变本次会话显示，用户设置页明确保存才改变下次默认，修正文案使两种行为可区分。

用户设置作为同一工作区的辅助配置对象在右侧编辑，不提升为第五个核心业务功能；不因编辑偏好要求存在真实凭证数据。其字段契约固定使用 `user_settings.jsonl` 并登记索引，避免混淆凭证业务与全局偏好。

加载优先级：打包默认模板 → 验证成功的用户已保存值 → 本次未保存草稿/交互状态；草稿不会因退出自动保存。用户文件不存在时使用默认值，不在启动时自动落盘。非法 JSONL、重复 key、未知版本/key 或越界值保留原文件并显示错误，提供明确“使用默认值（本次）”/“修复配置”路径，不静默覆盖损坏文件。

保存仅写两项受支持偏好，拒绝秘密、运行状态、自动启动指令及业务路径。采用同目录临时文件与可靠替换；替换失败原文件保持，草稿可重试。读取后发生外部变化时检测并报告冲突，不能无条件覆盖；并发保证范围据实现说明，不把普通摘要比较称为完整原子 CAS。无需追加修订链，用户设置是小型快照；业务修订语义不受影响。

本轮不保存最近凭证夹、关联 Git/代理路径、密钥或启动状态。关联仍为会话内明确选择，避免凭启动用户配置自动打开真实数据或服务。

## 5. 公共模块与迁移界面

建议在现有域内形成以下职责；可结合现有文件做小幅命名调整，但不能只改名称而保留两份实现：

| 模块 | 建议位置 | 责任与边界 |
|---|---|---|
| 契约模型/解析 | `src/ui/WorkspaceContract.h/.cpp` | 不依赖 HWND 的 UI 契约，校验 JSONL 与动作登记引用 |
| 用户偏好存储 | `src/ui/UserConfig.h/.cpp` | 独立偏好模型、默认值合并、显式路径注入和保存；不加载凭证或执行命令 |
| 工作区会话 | 现有 `WorkspaceUi.*` 或 `WorkspaceSession.*` | 当前夹身份、左侧对象选择、返回历史和草稿协调；运行实例仍由 ProxyRuntime 持有 |
| 契约呈现 | `src/ui/WorkspaceFields.h/.cpp` 或扩展现有 WorkspaceUi | 共享列表/详情/基础字段编辑、同屏双语测量、错误反馈；专用编辑器保留 |
| 功能适配 | 现有 Folder/Permission/Gateway/Git 控制器 | 把真实数据投影为契约字段，调用原业务用例，报告变更路径与刷新范围 |

文件都仍编入现有 `cred_ui`，不为本轮额外拆库；字段契约与业务模型依赖方向为 UI → core/adapters，禁止 core 反向依赖 UI 契约。系统配置目录定位属于宿主装配/现有平台适配，存储测试显式注入临时路径。

四个首页功能入口继续存在，但全部进入同一凭证夹工作区壳并选中对应左侧分组。已打开有效夹直接复用；未打开时选择并校验，取消不改页面/历史。无需反复打开同一个路径。右侧依选择显示集合/配置/授权列表与详情，普通编辑在右侧，复杂聚焦步骤仍二级，三级只读。

| 功能迁移 | 必须实际复用 | 保留的业务路径 |
|---|---|---|
| 凭证管理 | FileContract 到共享字段模型的投影、左侧集合、表头/详情/普通元数据草稿 | append/Edit/删除墓碑/恢复、敏感字段限制与既有 CAS |
| 权限管理 | 同一当前夹、主体/绑定/grant 列表和字段呈现、筛选/详情 | 签发/续期/撤销、确认、重验、CAS、审计及聚焦表单 |
| 凭证代理 | 当前夹对应的明确配置/路由投影、通用基础字段和反馈 | validate/save/backup、Native/Node 差异、ProxyRuntime 启停与托盘 |
| Git 助手 | 当前夹作为凭证来源、仓库/scope/凭证选择和草稿 | BuildGitHelperPlan / ApplyGitHelper / RemoveGitHelper，预览与应用分开 |

先以用户设置验证解析/呈现/保存闭环，再接 Git 与代理的基础字段，最后映射凭证和授权的专用数据；整轮交付必须覆盖四功能，不能只交第一个示范后称迁移完成。允许保留专用表格和复杂编辑，但每项说明哪些字段/逻辑已复用及哪些专用原因；移除已被替代的重复字段清单和草稿实现。

Git 现有代码含固定 host 与优选 key ID，本批分类记录为业务/兼容约束；不得把可信 host 规则直接外移成任意可改的个人偏好以减少硬编码。相关安全规则改变需要具体兼容设计，不与 UI 描述迁移混写。

跨夹切换、返回和缓存以夹身份及对象 ID 定位；对同一路径外部更新重验选择，拒绝使用过期行指针。打开旧代理实例须核对配置中 folder/grants 的真实来源，缺少关联时明确展示并由用户选择；不得静默改写配置路径来匹配当前夹。切夹/返回不启停任何实例，不应用 Git。无可用夹时，托盘停止/状态能力保持可用。

## 6. 统一待办（20 项）

### C0：基线与失败证据

- [x] C0.1 记录 HEAD、dirty/staged、受影响文件摘要、测试注册、根项；保留本设计及其他未提交交付，核对最新 OPT-02 回执 §17，不用 HEAD 覆盖工作区。
- [x] C0.2 沿原 R6.5/R6.6 分开有界诊断 abort/焦点（预先最多 3 次相关进程调查），保全日志/二进制/PDB；可证明的错误最小修复并回归，未定位问题明确保留，不阻止独立的配置/布局工作。
- [x] C0.3 建立旧调用者、字段来源和迁移表；核对核心业务语义基线与当前可读性问题，更新执行约定以匹配聚焦验证和已授权备份。

### C1：JSONL 与用户偏好

- [x] C1.1 创建 §2 功能契约、用户配置默认模板及用户设置字段契约，登记准确深度索引；静态资源随产品与 UI 测试构建打包，不依赖 cwd/源码目录。
- [x] C1.2 实现有界解析、类型/版本/重复项/动作登记校验和 FileContract 只读/敏感约束合并；契约不执行代码，不替代业务校验。
- [x] C1.3 实现用户偏好默认值、显式编辑保存、冲突/损坏/写失败处理；实际文件与项目模板分开。所有测试使用注入临时目录，无真实 home 写入。
- [x] C1.4 将“用户设置”右侧编辑完整接入；两个偏好实际生效并保持同屏双语及默认 OFF/托盘规则。

### C2：公共工作区与四功能迁移

- [x] C2.1 提取真实共用会话、对象选择、字段呈现、草稿和定向刷新；AppWindow 装配，ProxyRuntime 保持独立；同一逻辑只有一个实现来源。
- [x] C2.2 首页四入口接同一个左选右显工作区，明确当前路径；复用已打开夹，取消/切夹/返回正确处理历史与草稿。
- [x] C2.3 接入 Git 和代理基础字段及专用命令，保留原存储、认证、运行生命周期及应用确认；不重复保存配置镜像。
- [x] C2.4 接入凭证和权限投影，普通编辑走公共机制，专用授权/秘密操作保留；两夹上下文、失效选择和刷新不串用。
- [x] C2.5 移除被替代的重复字段/标签/草稿实现，列明保留专用组件及理由；更新 CMake 和实际源码索引，保持原目标/API/测试名。

### C3：双语与可读性收尾

- [x] C3.1 在新布局完成原 R6.2–R6.4：主文字 14、辅助文字 12 逻辑像素，放大/重排控件；权限完整英文可达，禁止缩到 8 或靠 tooltip 隐藏正文。
- [x] C3.2 验证四功能、用户设置、代表性二级编辑的 96/144/240 DPI、窄/宽布局、焦点/键盘/返回，交付合成预览及尺寸；完整表头/说明与用户长路径有可达阅读方式。

### C4：按影响验证

- [x] C4.1 契约/偏好单元或窄集成测试：坏行、版本、重复项、越界、缺翻译、未知命令、敏感/只读不降级、用户文件损坏/写失败/外部冲突、默认模板未被改写、任意 cwd 资源可用。
- [x] C4.2 UI 与直接业务调用方回归：用户设置闭环、四入口左选右显、两夹隔离、草稿取消/返回、导航不外发/不启停/不安装、原授权/修订/CAS及代理/Git 调用语义。
- [x] C4.3 Debug 构建受影响目标并跑相关测试集（UI 两项、新契约/偏好测试及实际受影响的直接调用方），记录理由/退出码；一次最终聚焦验收，不机械重复两配置全量和 SkipLive。若实际改动已越过 UI/配置边界，按具体风险增加对应验证并说明，保留所有历史失败。

### C5：交付与备份

- [x] C5.1 更新本清单、STATUS、用户/开发手册、配置来源、UI 决策及索引；在同一 OPT-02 执行回执追加本批章节，完成生成页、结构/链接/漂移与保全检查。
- [x] C5.2 按原 R6.9 的授权核实个人 Gitea remote/工作分支，审阅明确暂存范围，整理必要既有交付依赖并正常 commit/push；排除真实配置/秘密/build/.gitconfig，不强推/合并/部署，不假报备份成功。
- [x] C5.3 按原 R6.10 交回中文回执：配置/代码迁移映射、证据/未定位问题、实际备份 hash/分支/结果；可分开发检查点与交付提交。回执 hash 自引用用轻量追加提交与最终会话摘要解决；不自动开始 OPT-03。

## 7. 完成判据与验证边界

完成必须同时满足：项目内描述/默认 JSONL 真实被打包读取；右侧用户设置可编辑并独立保存；四个功能进入同一夹工作区并有真实公共逻辑消费者；JSONL 编辑不会绕过业务命令；双语关键说明完整可读；旧行为边界有针对性回归；当前状态和备份事实可追溯。仅创建文件、仅改外观、仅拆代码而未接入都不算完成。

本批不承诺消除尚无因果证据的间歇错误。若调查预算内无法定位，交付可以明确为“新功能/聚焦证据完成，稳定性仍开放”，不能勾成整批稳定或正式验收通过。真实桌面、Explorer、多屏和 live 继续单列，合成截图不能替代真人操作。生产运行用户设置的读写能力需要实现，但本轮工具验证不得操作真实用户目录、真实凭据、已安装 helper/任务或 provider。

## 8. 给 Sol 的唯一英文交接

```text
The previous R6-only task sheet was never forwarded. This is its replacement,
not a parallel task and not an instruction to wait for R6 to finish elsewhere.

Implement C0-C5 (20 tasks) in:
docs/design/engineering/CRED-OPT-02-R67-CONFIG-WORKSPACE-PLAN.md

Read AGENTS.md, the Chinese entry, source map, STATUS, the unified-workspace
decision, and OPT-02-EXECUTION-RECEIPT.md sections 13-17. Preserve the actual
dirty baseline and all earlier work and failure evidence.

Deliver the four feature JSONL contracts and user_config.jsonl default
template under src/resources/workspace, outside credential folders. Package
these resources with the executable. Keep mutable user preferences in the
application-specific user configuration directory; tests must inject a
temporary path and must not touch the real user profile.

Implement one folder-context workspace with left-side object selection and
right-side contract-driven display/editing. Connect Credential Management,
Permissions Management, Credential Proxy, and Git Assistant to it. Reuse
existing domain operations and storage formats; JSONL describes presentation
and preferences, not executable business logic. Preserve authorization,
CAS, audit, Git apply semantics, proxy lifetime and explicit start/stop.

Include R6 readability fixes in the final layout and bounded investigation
of the existing test abort/focus failures. Retain readable bilingual text;
do not shrink it to fit. Use affected Debug targets and focused regressions,
not repeated full Debug/Release or formal SkipLive runs without new risk.

Update AGENTS guidance, this checklist, STATUS, the same OPT-02 receipt,
affected manuals/indexes and the offline guide. Then perform the authorized
normal commit/push backup to the verified personal Gitea working branch,
with reviewed explicit staging scope. No force push, merge, deployment,
live credentials, installed helper/task changes, or provider calls.

Return a concise Chinese receipt, unresolved issues and backup results.
Do not start OPT-03.
```

实施证据见[同一回执 §19](../../log/OPT-02-EXECUTION-RECEIPT.md#19-r67-配置工作区交付2026-11-19)。调查项勾选表示预算与记录已执行，原 abort/焦点根因未关闭；开发检查点 `9c2cb42a61b571ff3e5a176b77f16df0b13d2f1f` 已正常推送并用远端引用核实，交付补记提交见最终会话回执。

## 9. R8 视觉保留、主界面复用与滚动重绘修正

2026-11-19 用户反馈后的唯一 R8 任务单；本批实施及聚焦证据见[同一回执 §21](../../log/OPT-02-EXECUTION-RECEIPT.md#21-r8-视觉复用与二级编辑交付)。R8.6 的原始残影未复现，不能勾为关闭。保留 R67 的 JSONL/用户配置/公共模块成果，不回退整批，不开始 OPT-03。原任务书要求右侧普通编辑，执行据此落地；最新要求明确改为二级编辑，此处是设计修正，不把全部差异归为执行者擅改。

### 9.1 目标与依据

1. **保留视觉设计。** 参考 `docs/images/collection.png`、`overview.png` 和 R67 baseline/original 中对应实现，恢复深色品牌侧栏、盾牌/品牌、导航分组/选中强调、背景与卡片、留白、标题和工具栏层级。旧截图是视觉参考，不恢复旧单语、旧窗口关系或旧业务逻辑。将既有 theme/绘制能力用于共享壳，避免每页重新复制画法。
2. **统一列表与详情。** 主内容区复用凭证管理的集合呈现：上方工具栏/记录列表，详情根据宽度在右侧或下方；一级详情只读，编辑按钮进入二级表单。用户设置也走同一结构，取消整页巨型按钮与直接表单堆叠。搜索/筛选、列表选择和业务动作允许留在一级，但不会隐式保存草稿。
3. **修正滚动残影。** 用户报告设置页面上下移动卡片残影。先区分滚动、导航宽度保存导致重排、窗口缩放与 DPI 的触发；审查父子裁剪、背景擦除、旧/新矩形失效区、滚动区域和子控件移动。不能仅凭“迁移复制”认定根因，也不能只用一次完整重绘后的截图证明修复。

配置职责保持：JSONL 决定字段/顺序/标签/显示视图和已登记动作；共享主题与布局代码决定颜色、卡片、字体、间距和响应式规则。无需把像素坐标、绘图脚本或每个样式值塞进功能 JSONL。业务处理器继续决定权限与副作用。

### 9.2 五类对象的主界面映射

| 对象 | 主列表 | 选中项详情 | 二级编辑/专用动作 |
|---|---|---|---|
| 凭证集合 | 当前有效记录 | 字段、修订和已授权的秘密查看入口 | 新增/编辑恢复二级，保留原 writer、CAS 与失败留稿 |
| 用户设置 | user_config 的每个 key 一行；名称、当前值、来源 | 双语说明、类型、范围、默认值与当前值 | 编辑所选偏好；按完整快照校验/保存且保留其他 key，取消不写文件 |
| 代理配置 | 明确选中的配置及其路由对象 | 来源、关联夹、字段及实际运行状态 | 全局/路由编辑二级；启停仍独立明确操作 |
| Git 配置 | 当前明确选择的仓库/scope 配置对象；只有一个对象也呈一行 | 凭证引用、来源、配置摘要及预览 | 编辑选项二级；预览、应用/移除仍调用原用例 |
| 权限对象 | 主体/绑定/grant 的适用列表 | 范围、有效期、状态与说明 | 签发/续期/范围等二级；撤销仍按原确认/重验链 |

列表反映真实对象或现有配置投影，不为凑行数新增持久化仓库列表、复制代理配置或把 JSONL 的 schema 行当作业务记录。系统选项与布尔值对用户显示中英文语义，存储键/值保持英文类型。原显示/复制秘密行为保留既有限制，不因只读详情扩大秘密展示。

二级编辑共用契约字段生成及草稿逻辑；移除 `UiModal::RunModal` 中把凭证记录编辑强制嵌入一级页面的 `primary_record` 特例。二级内部多步骤继续复用同一工具窗口，不能因此恢复三级可编辑弹窗。保存失败/冲突留在编辑器，成功只刷新所属对象并恢复有效选择与滚动；取消不写配置或业务数据。返回/切夹不穿越二级模态，不消耗取消的历史。

### 9.3 待办（10 项）

- [x] R8.1 保存当前 HEAD/dirty 与 R67 原始证据；列原视觉参考与同尺寸当前预览，标明真实桌面/合成来源。复用回执“16 类窗口”的盘点，补每项职责、主壳/列表/详情/编辑/业务处理器实际复用及剩余重复代码；核实计数，不把 16 直接当成应删除数。
- [x] R8.2 恢复共享壳的品牌/深色导航/分组/卡片/留白与工具栏层级，保留中英文同屏、可读字号、Back、当前夹路径和 JSONL 驱动。依据旧视觉迁移现有组件，不整体替换旧代码来回滚新能力。
- [x] R8.3 从凭证管理现有列表/详情布局抽取可复用主面板，五类对象共用；宽窗右详情、窄窗下详情。声明合理最小内容尺寸与滚动归属，避免所有页面一律依赖超宽虚拟画布。
- [x] R8.4 用户设置接入列表/只读详情/二级编辑，保留原偏好快照、损坏文件恢复、冲突检查和保存失败语义；恢复默认/修复作为紧凑明确操作，来源与反馈清晰，避免用巨型动作卡片占满页面。
- [x] R8.5 凭证记录编辑恢复二级；代理/Git/权限基础配置同步遵守主列表/详情/二级编辑。保留专用业务步骤与原 API；契约视图/标签变更只维护一个来源，不复制五套表单/详情实现。
- [ ] R8.6 有界复现设置上下滚动残影并记录触发步骤及前后帧；定位后修复实际无效区域/裁剪/背景/移动次序。覆盖滚动往返、thumb drag、宽度变化、缩放和页面返回；不采用长 sleep、持续全窗口重绘或关闭原 DPI/滚动行为掩盖问题。
- [x] R8.7 用合成夹和临时用户配置验证选择→详情→二级编辑→保存/取消/失败/冲突，确认二级真实 parent/root 与模态约束；保留敏感/只读、授权/CAS、导航不启停/不应用 Git。替换“必须嵌入一级编辑”的旧断言，保留其保存/取消数据不变的行为覆盖。
- [x] R8.8 Debug 构建受影响目标并执行 UI 两项、workspace contract/偏好与实际触及的直接调用方测试；新增必要滚动重绘回归，验证正常消息驱动的多帧结果，不仅 PrintWindow 强制全绘结果。96/144/240 DPI、窄/宽预览与实机边界分别列；未实机复现残影不得称其已验证关闭。不无因重复双配置全量/SkipLive。
- [x] R8.9 更新本节、STATUS、同一回执、相关手册/决策及索引/生成页；列“已复用、仍专用及理由、仍待处理”。旧 abort/焦点调查保持开放；此次新失败按具体证据诊断，不以缩字、删断言或重跑到绿收口。
- [x] R8.10 按已授权个人 Gitea 备份约定审阅明确范围并正常 commit/push，保留无关未提交设计，报告 hash/分支/结果；不强推、合并、部署、操作真实凭据/home/已安装 helper/task 或 provider。交回设计复核，不自动启动 OPT-03。

### 9.4 给 Sol 的英文交接

```text
Execute only section 9, R8.1-R8.10, of:
docs/design/engineering/CRED-OPT-02-R67-CONFIG-WORKSPACE-PLAN.md

Read OPT-02-EXECUTION-RECEIPT.md sections 19-20 and the latest unified-workspace
decision. Preserve the completed JSONL contracts, user preferences, shared
logic, prior evidence and unrelated uncommitted work. Do not rerun C0-C5.

The user requested a logic/configuration migration while retaining the original
credential-management visual design. Restore its branded dark navigation,
cards, spacing and visual hierarchy through shared components.
Use the same primary list plus selected-item read-only details for credential,
permission, proxy, Git and user-settings objects. Details belong beside the
list on wide layouts and below it on narrow layouts. Editing belongs in a
secondary window, including ordinary credential and preference editing.
This explicitly supersedes the earlier inline-editing requirement.

Reproduce and fix the reported settings scrolling/reflow ghosting. Establish
the cause; do not assume copying caused it. Validate normal repaint sequences,
not only forced full-render screenshots. Keep bilingual text readable.
Audit remaining non-reusing views by responsibility; a window count is not
proof that domain-specific operations can be deleted. Retain authorization,
CAS, audit, secret handling, proxy lifecycle and Git apply semantics.

Use affected Debug builds and focused tests, update the same receipt/STATUS
and relevant docs, then perform reviewed scoped personal Gitea commit/push
backup. No deployment, force push, merge, live changes or provider calls.
Return a concise Chinese receipt with evidence and remaining limitations.
Do not start OPT-03.
```
