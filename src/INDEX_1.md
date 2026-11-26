# src 导航

全部自有产品位于pipeline；vendor保持上游原貌。

按功能查找公共入口、规范、复用边界及测试，使用[功能与复用对照清单](../docs/design/engineering/CRED-FUNCTION-REUSE-MAP.md)。本索引只负责实际目录导航，不把已登记文件视为已完成架构审计。

每个源函数、声明和匿名回调见[逐函数审阅入口](../docs/design/engineering/CRED-FUNCTION-AUDIT.md)及[可搜索清单](../docs/guide/function-index.html)。

职责近似、公共实现与必要差异见[函数相似性清单](../docs/design/engineering/CRED-FUNCTION-SIMILARITY.md)；结构检索未命中不代表没有复用空间。

完整Markdown版为仓根[Index_1-All.md](../Index_1-All.md)，不是只含链接的入口页。

命名/复用规则见[计划§10](../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md#10-文件阶段命名与同类函数合并)，验证、保留差异和映射见[回执§19](../docs/log/OPT-04-EXECUTION-RECEIPT.md#19-文件阶段命名目录收缩与重复函数合并)。

| 直接子项 | 职责 / 下一跳 |
|---|---|
| [pipeline/](pipeline/INDEX_2.md) | 目录表示层和功能分支，文件名前缀表示阶段；同阶段相关函数放在内聚模块内，不再逐阶段嵌套目录。层数按实际需要增减。 |
| [vendor/](vendor/INDEX_2.md) | 第三方依赖；内部沿用上游结构。 |

当前四功能独立文件夹/共享导航与编辑实现见[计划§11](../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md#11-四个同级功能独立文件夹与共享-jsonl-工作区)与[回执§20](../docs/log/OPT-04-EXECUTION-RECEIPT.md#20-四功能独立文件夹与共享-jsonl-工作区)。
