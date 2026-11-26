# src/pipeline/L5-Workspace 导航

L5-AppWindow装配功能/会话及独立 AI 开发空间一级页面，L5-WelcomeUi为首页；创建/布局后首次显示，事实不变不重复重绘。

四核心功能全部路由同一个FolderView；语义feature、目录、文件历史与共用page句柄分开，二级工具调用原业务实现。当前结果见[回执§24](../../../docs/log/OPT-04-EXECUTION-RECEIPT.md#24-四核心功能统一主页面与旧模板删除)。

命名/复用规则见[计划§10](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md#10-文件阶段命名与同类函数合并)，验证、保留差异和映射见[回执§19](../../../docs/log/OPT-04-EXECUTION-RECEIPT.md#19-文件阶段命名目录收缩与重复函数合并)。

| 直接子项 | 职责 / 下一跳 |
|---|---|
| [L5-AppWindow.cpp](L5-AppWindow.cpp) | 工作区装配、功能页返回导航、无返回按钮及顶部占位的首页、首次向导、唯一中转配置启停与开发空间路由 |
| [L5-AppWindow.h](L5-AppWindow.h) | L5 |
| [L5-InitializationGuide.cpp](L5-InitializationGuide.cpp) | 首次核心操作触发的唯一向导：创建／选择已有／演示／跳过；JSONL状态及说明 |
| [L5-InitializationGuide.h](L5-InitializationGuide.h) | 统一向导结果与JSONL完成状态、未完成说明读写入口 |
| [L5-WorkspaceSeed.cpp](L5-WorkspaceSeed.cpp) | 校验来源、创建目录／模板，编排权限／Git／中转领域派生；保留现有文件 |
| [L5-WorkspaceSeed.h](L5-WorkspaceSeed.h) | 工作区初始化入口 |
| [L5-WelcomeUi.cpp](L5-WelcomeUi.cpp) | 同屏双语自适应首页、宽屏左列有界伸展与布局后整体重绘、独立字体与可点击编号卡片、唯一初始化向导、五个整行原生键盘入口与悬停反馈、独立中转启停及修订／恢复说明 |
| [L5-WelcomeUi.h](L5-WelcomeUi.h) | L5 |

当前四功能独立文件夹/共享导航与编辑实现见[计划§11](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md#11-四个同级功能独立文件夹与共享-jsonl-工作区)与[回执§20](../../../docs/log/OPT-04-EXECUTION-RECEIPT.md#20-四功能独立文件夹与共享-jsonl-工作区)。
