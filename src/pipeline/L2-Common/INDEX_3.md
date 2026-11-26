# src/pipeline/L2-Common 导航

L2_1为存储/快照/字段投影与草稿，L2_2为平台/日志/路径，L2_3为界面契约/控件/布局；assets为打包资源。编号表达能力分组，不要求所有功能遍历。

命名/复用规则见[计划§10](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md#10-文件阶段命名与同类函数合并)，验证、保留差异和映射见[回执§19](../../../docs/log/OPT-04-EXECUTION-RECEIPT.md#19-文件阶段命名目录收缩与重复函数合并)。

| 直接子项 | 职责 / 下一跳 |
|---|---|
| [L2_2-ChildEnvironment.h](L2_2-ChildEnvironment.h) | 独立Unicode子进程环境块，保留继承变量、大小写无关覆盖、定向清理；不修改父环境 |
| [L2_2-SecretWipe.h](L2_2-SecretWipe.h) | 借用字符串的清理责任声明；业务用例无需包含整套平台接口 |
| [L2_2-CliSupport.h](L2_2-CliSupport.h) | 已解析 CLI 输入及共享整数／JSON 文件读取接口；不解析或分派命令 |
| [L2_2-CliSupport.cpp](L2_2-CliSupport.cpp) | 保留调用方范围、诊断与默认值的读取实现，供 CLI 与 Broker 适配复用 |
| [assets/](assets/INDEX_4.md) | RC、图标、JSONL字段/动作/默认偏好与双语文本，随产品打包，不执行配置脚本。 |
| [L2_1-AuditView.cpp](L2_1-AuditView.cpp) | L2_1 |
| [L2_1-AuditView.h](L2_1-AuditView.h) | L2_1 |
| [L2_1-EditCommands.cpp](L2_1-EditCommands.cpp) | L2_1 |
| [L2_1-EditCommands.h](L2_1-EditCommands.h) | L2_1 |
| [L2_1-EditorDraft.cpp](L2_1-EditorDraft.cpp) | L2_1 |
| [L2_1-EditorDraft.h](L2_1-EditorDraft.h) | L2_1 |
| [L2_1-FolderAudit.cpp](L2_1-FolderAudit.cpp) | L2_1 |
| [L2_1-FolderAudit.h](L2_1-FolderAudit.h) | L2_1 |
| [L2_1-FolderModel.cpp](L2_1-FolderModel.cpp) | L2_1 |
| [L2_1-FolderModel.h](L2_1-FolderModel.h) | 目录模型、严格顶层字符串读取、字面字段/子路径匹配、修订writer及配置主表持锁保存接口 |
| [L2_1-FolderProjection.cpp](L2_1-FolderProjection.cpp) | 共享字段匹配及独立secret/hidden/readonly策略、字段顺序和类型投影 |
| [L2_1-FolderRepository.cpp](L2_1-FolderRepository.cpp) | L2_1 |
| [L2_1-FolderRepository.h](L2_1-FolderRepository.h) | L2_1 |
| [L2_1-FolderSupport.cpp](L2_1-FolderSupport.cpp) | L2_1 |
| [L2_1-FolderSupport.h](L2_1-FolderSupport.h) | L2_1 |
| [L2_1-JsonlReader.cpp](L2_1-JsonlReader.cpp) | L2_1 |
| [L2_1-JsonlReader.h](L2_1-JsonlReader.h) | L2_1 |
| [L2_1-NetworkView.cpp](L2_1-NetworkView.cpp) | L2_1 |
| [L2_1-NetworkView.h](L2_1-NetworkView.h) | L2_1 |
| [L2_1-SnapshotQuery.cpp](L2_1-SnapshotQuery.cpp) | L2_1 |
| [L2_1-SnapshotQuery.h](L2_1-SnapshotQuery.h) | L2_1 |
| [L2_2-AppContext.cpp](L2_2-AppContext.cpp) | L2_2 |
| [L2_2-AppContext.h](L2_2-AppContext.h) | L2_2 |
| [L2_2-Log.cpp](L2_2-Log.cpp) | L2_2 |
| [L2_2-Log.h](L2_2-Log.h) | L2_2 |
| [L2_2-pch_core.h](L2_2-pch_core.h) | L2_2 |
| [L2_2-pch_ui.h](L2_2-pch_ui.h) | L2_2 |
| [L2_2-Platform.cpp](L2_2-Platform.cpp) | L2_2 |
| [L2_2-Platform.h](L2_2-Platform.h) | L2_2 |
| [L2_3-AppActions.cpp](L2_3-AppActions.cpp) | L2_3 |
| [L2_3-AppActions.h](L2_3-AppActions.h) | L2_3 |
| [L2_3-AppCommands.h](L2_3-AppCommands.h) | L2_3 |
| [L2_3-AppIcon.cpp](L2_3-AppIcon.cpp) | L2_3 |
| [L2_3-AppIcon.h](L2_3-AppIcon.h) | L2_3 |
| [L2_3-AuditDialog.cpp](L2_3-AuditDialog.cpp) | L2_3 |
| [L2_3-AuditDialog.h](L2_3-AuditDialog.h) | L2_3 |
| [L2_3-FolderDialogs.h](L2_3-FolderDialogs.h) | L2_3 |
| [L2_3-FieldDialog.cpp](L2_3-FieldDialog.cpp) | 字段驱动的共享二级窗口，可选步骤／高级折叠／单一草稿 |
| [L2_3-FieldDialog.h](L2_3-FieldDialog.h) | 字段编辑、值生成及可选步骤说明／校验回调 |
| [L2_3-FolderPicker.cpp](L2_3-FolderPicker.cpp) | L2_3 |
| [L2_3-FolderPicker.h](L2_3-FolderPicker.h) | L2_3 |
| [L2_3-UiControls.cpp](L2_3-UiControls.cpp) | L2_3 |
| [L2_3-UiControls.h](L2_3-UiControls.h) | 共享控件、保留平移像素的批量布局、无预擦除补绘及固定控件损伤恢复 |
| [L2_3-UiDialogSupport.h](L2_3-UiDialogSupport.h) | 二级窗口公共依赖、编码适配及可读列表摘要 |
| [L2_3-UiDpi.cpp](L2_3-UiDpi.cpp) | L2_3 |
| [L2_3-UiFilePicker.cpp](L2_3-UiFilePicker.cpp) | L2_3 |
| [L2_3-UiFilePicker.h](L2_3-UiFilePicker.h) | L2_3 |
| [L2_3-UiLayers.h](L2_3-UiLayers.h) | L2_3 |
| [L2_3-UiLocale.cpp](L2_3-UiLocale.cpp) | L2_3 |
| [L2_3-UiLocale.h](L2_3-UiLocale.h) | L2_3 |
| [L2_3-UiModal.cpp](L2_3-UiModal.cpp) | L2_3 |
| [L2_3-UiModal.h](L2_3-UiModal.h) | 二级窗口生命周期、整页滚动及明确草稿关闭归属 |
| [L2_3-UiReadTask.h](L2_3-UiReadTask.h) | L2_3 |
| [L2_3-UiTheme.cpp](L2_3-UiTheme.cpp) | L2_3 |
| [L2_3-UiTheme.h](L2_3-UiTheme.h) | L2_3 |
| [L2_3-UserPreferences.h](L2_3-UserPreferences.h) | L2_3 |
| [L2_3-WorkspaceContract.cpp](L2_3-WorkspaceContract.cpp) | L2_3 |
| [L2_3-WorkspaceContract.h](L2_3-WorkspaceContract.h) | L2_3 |
| [L2_3-WorkspaceFields.cpp](L2_3-WorkspaceFields.cpp) | L2_3 |
| [L2_3-WorkspaceFields.h](L2_3-WorkspaceFields.h) | L2_3 |
| [L2_3-WorkspaceSession.h](L2_3-WorkspaceSession.h) | L2_3 |
| [L2_3-WorkspaceAdapter.h](L2_3-WorkspaceAdapter.h) | 共享主表的领域投影／编辑／运行展示注入接口；区分后台与UI回调 |
| [L2_3-WorkspaceUi.cpp](L2_3-WorkspaceUi.cpp) | L2_3 |
| [L2_3-WorkspaceUi.h](L2_3-WorkspaceUi.h) | L2_3 |

当前四功能独立文件夹/共享导航与编辑实现见[计划§11](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md#11-四个同级功能独立文件夹与共享-jsonl-工作区)与[回执§20](../../../docs/log/OPT-04-EXECUTION-RECEIPT.md#20-四功能独立文件夹与共享-jsonl-工作区)。

目录加载入口为folder-contract.jsonl（kind:folder-contract）；实体聚合只读，find_entity_file为变更操作定位唯一原物理文件。
