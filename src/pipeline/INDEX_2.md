# src/pipeline 导航

跨层功能与公共入口见[功能／规范／复用对照](../../docs/design/engineering/CRED-FUNCTION-REUSE-MAP.md)，新增文件必须登记所属功能组并运行`node scripts/checks/function-map-check.mjs`。

目录表示层和功能分支，文件名前缀表示阶段；同阶段相关函数放在内聚模块内，不再逐阶段嵌套目录。层数按实际需要增减。

命名/复用规则见[计划§10](../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md#10-文件阶段命名与同类函数合并)，验证、保留差异和映射见[回执§19](../../docs/log/OPT-04-EXECUTION-RECEIPT.md#19-文件阶段命名目录收缩与重复函数合并)。

| 直接子项 | 职责 / 下一跳 |
|---|---|
| [L0-Pre/](L0-Pre/INDEX_3.md) | L0-Gui为GUI启动，L0-Cli/L0-AuthCli为机器入口；调用工作区与用例，不复制规则。 |
| [L1-Core/](L1-Core/INDEX_3.md) | L1文件集中公共类型、状态判定、字节文本、授权判定、UTC及协议契约；无窗口/具体I/O。 |
| [L2-Common/](L2-Common/INDEX_3.md) | L2_1为存储/快照/字段投影与草稿，L2_2为平台/日志/路径，L2_3为界面契约/控件/布局；assets为打包资源。编号表达能力分组，不要求所有功能遍历。 |
| [L3_1-Credentials/](L3_1-Credentials/INDEX_3.md) | L4_1_1查询/解析→L4_1_2实体变更→L4_1_3页面输入与结果。共享文件投影及修订/CAS仍调用L2。 |
| [L3_2-Permissions/](L3_2-Permissions/INDEX_3.md) | L4_2_1授权关系解析→L4_2_2候选/确认后重验/写入→L4_2_3页面；纯判定调用L1。 |
| [L3_3-Proxy/](L3_3-Proxy/INDEX_3.md) | L4_3_1策略→L4_3_2认证/授权/准备/传输/响应；L4_3_3异步运行→L4_3_4呈现为另一支线。Gateway开头为Node模块，WinHttpTransport为Broker具体传输。 |
| [L3_4-Git/](L3_4-Git/INDEX_3.md) | L4_4_1计划/确认用例→L4_4_2 Git/SSH实际执行→L4_4_3页面；GUI/CLI共用同一执行逻辑。 |
| [L3_5-Preferences/](L3_5-Preferences/INDEX_3.md) | L4_5_1配置解析/冲突保存→L4_5_2设置页；共用字段编辑器及偏好快照。 |
| [L3_6-Isolation/](L3_6-Isolation/INDEX_3.md) | 可选隔离计划、Windows显式应用与独立客户端入口；首页仍为四核心功能。 |
| [L5-Workspace/](L5-Workspace/INDEX_3.md) | L5-AppWindow装配功能/会话，L5-WelcomeUi为首页；创建/布局后首次显示，事实不变不重复重绘。 |

当前四功能独立文件夹/共享导航与编辑实现见[计划§11](../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md#11-四个同级功能独立文件夹与共享-jsonl-工作区)与[回执§20](../../docs/log/OPT-04-EXECUTION-RECEIPT.md#20-四功能独立文件夹与共享-jsonl-工作区)。
