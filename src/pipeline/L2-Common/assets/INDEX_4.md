# src/pipeline/L2-Common/assets 导航

RC、图标、JSONL字段／动作／默认偏好与双语文本，随产品打包。资源声明不直接执行配置脚本；初始化及隔离模块会消费其中的默认值和模板。

当前19份非代码资源的用途、默认值、静态检查和未修正文案见[资源集中审阅](../../../../docs/guide/learning.md#集中审阅06产品资源与默认配置)；后续修正见[集中修复](../../../../docs/guide/learning.md#集中修复07审阅问题修复与验证)。钥匙托盘图标右下角齿形协调已登记，尚未改图标。RC和resource.h已计入L2代码，不重复计数。

命名/复用规则见[计划§10](../../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md#10-文件阶段命名与同类函数合并)，验证、保留差异和映射见[回执§19](../../../../docs/log/OPT-04-EXECUTION-RECEIPT.md#19-文件阶段命名目录收缩与重复函数合并)。

| 直接子项 | 职责 / 下一跳 |
|---|---|
| [credential_management.jsonl](credential_management.jsonl) | 凭证字段与动作声明 |
| [ai_workspace.jsonl](ai_workspace.jsonl) | AI 开发空间一级导航标题及列表字段声明 |
| [credential_proxy.jsonl](credential_proxy.jsonl) | 打包的代理字段/动作元数据，与实际配置目录分离 |
| [credential_proxy](credential_proxy/INDEX_5.md) | 代理默认 JSONL 工作区 |
| [CredLedger.ico](CredLedger.ico) | 透明盾牌多尺寸程序／窗口／管理托盘图标 |
| [CredLedger.rc](CredLedger.rc) | 打包资源 |
| [CredLedger.svg](CredLedger.svg) | 透明盾牌矢量源，与程序图标及首页造型对应 |
| [CredLedgerProxy.ico](CredLedgerProxy.ico) | 独立中转托盘钥匙图标 |
| [git_assistant](git_assistant/INDEX_5.md) | Git 默认 JSONL 工作区 |
| [git_assistant.jsonl](git_assistant.jsonl) | 打包的 Git 字段/动作元数据，与实际配置目录分离 |
| [git_templates.jsonl](git_templates.jsonl) | GitHub/Gitea 可编辑全局草稿模板 |
| [permissions_management](permissions_management/INDEX_5.md) | 权限默认 JSONL 工作区 |
| [resource.h](resource.h) | 打包资源 |
| [setup-guide.jsonl](setup-guide.jsonl) | 初始化步骤、隔离字段和Codex／Claude Code／OpenCode资料模板 |
| [ui_text.jsonl](ui_text.jsonl) | 765条固定双语界面文本 |
| [user_config.jsonl](user_config.jsonl) | 两项偏好的打包默认值 |
| [user_settings.jsonl](user_settings.jsonl) | 偏好编辑字段、范围与动作 |
| [workspace.jsonl](workspace.jsonl) | 四个同级核心功能及偏好入口；首页/侧栏/菜单共用的注册配置 |

当前四功能独立文件夹/共享导航与编辑实现见[计划§11](../../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md#11-四个同级功能独立文件夹与共享-jsonl-工作区)与[回执§20](../../../../docs/log/OPT-04-EXECUTION-RECEIPT.md#20-四功能独立文件夹与共享-jsonl-工作区)。
