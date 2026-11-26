# src/pipeline/L3_4-Git 导航

L4_4_1计划/确认用例→L4_4_2 Git/SSH实际执行→L4_4_3页面；GUI/CLI共用同一执行逻辑。

一级浏览复用FolderView；GitHelperUi保留二级预览/应用/移除工具，旧一级factory、布局及重复选项编辑器已删除。

命名/复用规则见[计划§10](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md#10-文件阶段命名与同类函数合并)，验证、保留差异和映射见[回执§19](../../../docs/log/OPT-04-EXECUTION-RECEIPT.md#19-文件阶段命名目录收缩与重复函数合并)。

| 直接子项 | 职责 / 下一跳 |
|---|---|
| [L4_4_1-GitUseCase.cpp](L4_4_1-GitUseCase.cpp) | L4_4_1 |
| [L4_4_1-GitUseCase.h](L4_4_1-GitUseCase.h) | L4_4_1 |
| [L4_4_1-HostPolicy.cpp](L4_4_1-HostPolicy.cpp) | L4_4_1 |
| [L4_4_1-HostPolicy.h](L4_4_1-HostPolicy.h) | L4_4_1 |
| [L4_4_2-GitConfig.cpp](L4_4_2-GitConfig.cpp) | L4_4_2 |
| [L4_4_2-GitConfig.h](L4_4_2-GitConfig.h) | L4_4_2 |
| [L4_4_2-GitCredential.cpp](L4_4_2-GitCredential.cpp) | L4_4_2 |
| [L4_4_2-GitCredential.h](L4_4_2-GitCredential.h) | L4_4_2 |
| [L4_4_2-SshKey.cpp](L4_4_2-SshKey.cpp) | L4_4_2 |
| [L4_4_2-SshKey.h](L4_4_2-SshKey.h) | L4_4_2 |
| [L4_4_3-GitHelperUi.cpp](L4_4_3-GitHelperUi.cpp) | L4_4_3 |
| [L4_4_3-GitProjection.cpp](L4_4_3-GitProjection.cpp) | 设备分组、范围与历史投影 |
| [L4_4_3-GitProjection.h](L4_4_3-GitProjection.h) | 共享页面投影入口 |
| [L4_4_3-GitHelperUi.h](L4_4_3-GitHelperUi.h) | L4_4_3 |
