# src/pipeline/L3_1-Credentials 导航

L4_1_1查询/解析→L4_1_2实体变更→L4_1_3页面输入与结果。共享文件投影及修订/CAS仍调用L2。

FolderView承载四核心功能的统一一级概览/表格/详情，SetFolderWorkspace接收L2 WorkspaceAdapter；三领域自行提供投影／编辑，L5装配，主表不直接调用其实现。普通凭证编辑仍用原二级窗口。凭证左侧按真实编号文件名排序，集合与实体关联来自folder-contract.jsonl。

命名/复用规则见[计划§10](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md#10-文件阶段命名与同类函数合并)，验证、保留差异和映射见[回执§19](../../../docs/log/OPT-04-EXECUTION-RECEIPT.md#19-文件阶段命名目录收缩与重复函数合并)。

| 直接子项 | 职责 / 下一跳 |
|---|---|
| [L4_1_1-AuthResolver.cpp](L4_1_1-AuthResolver.cpp) | L4_1_1 |
| [L4_1_1-AuthResolver.h](L4_1_1-AuthResolver.h) | L4_1_1 |
| [L4_1_1-FolderValidation.cpp](L4_1_1-FolderValidation.cpp) | L4_1_1 |
| [L4_1_1-FolderValidation.h](L4_1_1-FolderValidation.h) | L4_1_1 |
| [L4_1_2-EntityWrite.cpp](L4_1_2-EntityWrite.cpp) | L4_1_2 |
| [L4_1_2-EntityWrite.h](L4_1_2-EntityWrite.h) | L4_1_2 |
| [L4_1_3-FolderCommands.h](L4_1_3-FolderCommands.h) | L4_1_3 |
| [L4_1_3-FolderController.cpp](L4_1_3-FolderController.cpp) | L4_1_3 |
| [L4_1_3-FolderLayout.cpp](L4_1_3-FolderLayout.cpp) | L4_1_3 |
| [L4_1_3-FolderLayout.h](L4_1_3-FolderLayout.h) | L4_1_3 |
| [L4_1_3-FolderUi.cpp](L4_1_3-FolderUi.cpp) | L4_1_3 |
| [L4_1_3-FolderUi.h](L4_1_3-FolderUi.h) | L4_1_3 |
| [L4_1_3-FolderViewLayout.cpp](L4_1_3-FolderViewLayout.cpp) | L4_1_3 |
| [L4_1_3-FolderViewState.h](L4_1_3-FolderViewState.h) | L4_1_3 |
| [L4_1_3-HistoryDialog.cpp](L4_1_3-HistoryDialog.cpp) | L4_1_3 |
| [L4_1_3-NetworkDialog.cpp](L4_1_3-NetworkDialog.cpp) | L4_1_3 |
| [L4_1_3-RawDialog.cpp](L4_1_3-RawDialog.cpp) | L4_1_3 |
| [L4_1_3-RecordDialog.cpp](L4_1_3-RecordDialog.cpp) | L4_1_3 |
