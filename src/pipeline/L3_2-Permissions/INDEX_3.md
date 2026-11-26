# src/pipeline/L3_2-Permissions 导航

L4_2_1授权关系解析→L4_2_2候选/确认后重验/写入→L4_2_3页面；纯判定调用L1。

一级浏览复用FolderView，PermissionDialog仅为二级授权工具；旧一级factory、布局和页面缓存已删除。

授权目录按使用方执行设备保存实际事件，文件归属、聚合校验和目标文件 CAS 共用 Grants/GrantWrite；仓外适配见[目录契约](../../../docs/manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md)。

命名/复用规则见[计划§10](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md#10-文件阶段命名与同类函数合并)，验证、保留差异和映射见[回执§19](../../../docs/log/OPT-04-EXECUTION-RECEIPT.md#19-文件阶段命名目录收缩与重复函数合并)。

| 直接子项 | 职责 / 下一跳 |
|---|---|
| [L4_2_1-AiBindings.cpp](L4_2_1-AiBindings.cpp) | L4_2_1 |
| [L4_2_1-AiBindings.h](L4_2_1-AiBindings.h) | L4_2_1 |
| [L4_2_1-Grants.cpp](L4_2_1-Grants.cpp) | L4_2_1 |
| [L4_2_1-Grants.h](L4_2_1-Grants.h) | L4_2_1 |
| [L4_2_1-Placements.cpp](L4_2_1-Placements.cpp) | L4_2_1 |
| [L4_2_1-Placements.h](L4_2_1-Placements.h) | L4_2_1 |
| [L4_2_1-RouteReadiness.cpp](L4_2_1-RouteReadiness.cpp) | L4_2_1 |
| [L4_2_1-RouteReadiness.h](L4_2_1-RouteReadiness.h) | L4_2_1 |
| [L4_2_2-GrantUseCase.cpp](L4_2_2-GrantUseCase.cpp) | L4_2_2 |
| [L4_2_2-GrantUseCase.h](L4_2_2-GrantUseCase.h) | L4_2_2 |
| [L4_2_2-GrantWrite.cpp](L4_2_2-GrantWrite.cpp) | L4_2_2 |
| [L4_2_2-GrantWrite.h](L4_2_2-GrantWrite.h) | L4_2_2 |
| [L4_2_2-HumanGrant.cpp](L4_2_2-HumanGrant.cpp) | L4_2_2 |
| [L4_2_2-HumanGrant.h](L4_2_2-HumanGrant.h) | L4_2_2 |
| [L4_2_3-AiHttpDialog.cpp](L4_2_3-AiHttpDialog.cpp) | L4_2_3 |
| [L4_2_3-GrantScopeDialog.cpp](L4_2_3-GrantScopeDialog.cpp) | L4_2_3 |
| [L4_2_3-GrantScopeDialog.h](L4_2_3-GrantScopeDialog.h) | L4_2_3 |
| [L4_2_3-IssuanceNavigation.cpp](L4_2_3-IssuanceNavigation.cpp) | L4_2_3 |
| [L4_2_3-IssuanceNavigation.h](L4_2_3-IssuanceNavigation.h) | L4_2_3 |
| [L4_2_3-PermissionDialog.cpp](L4_2_3-PermissionDialog.cpp) | L4_2_3 |
| [L4_2_3-PermissionDialog.h](L4_2_3-PermissionDialog.h) | L4_2_3 |
| [L4_2_3-PermissionProjection.cpp](L4_2_3-PermissionProjection.cpp) | 共享工作区授权事件展示投影 |
| [L4_2_3-PermissionProjection.h](L4_2_3-PermissionProjection.h) | 生命周期状态与投影入口 |
| [L4_2_3-PermissionDuration.h](L4_2_3-PermissionDuration.h) | L4_2_3 |
| [L4_2_3-PermissionForms.cpp](L4_2_3-PermissionForms.cpp) | L4_2_3 |
| [L4_2_3-PermissionForms.h](L4_2_3-PermissionForms.h) | L4_2_3 |
| [L4_2_3-PermissionHelp.cpp](L4_2_3-PermissionHelp.cpp) | L4_2_3 |
| [L4_2_3-PermissionHelp.h](L4_2_3-PermissionHelp.h) | L4_2_3 |
| [L4_2_3-RouteRequirementDialog.cpp](L4_2_3-RouteRequirementDialog.cpp) | L4_2_3 |
| [L4_2_3-RouteRequirementDialog.h](L4_2_3-RouteRequirementDialog.h) | L4_2_3 |

权限内容字段/分组来自assets/permissions_management契约；PermissionProjection按精确执行元组投影全部应用关联，并复用普通JSONL writer保存非权威presentation资料；GrantScopeDialog复用FieldDialog编辑原数组草稿。真实引用导航与后台来源快照使用共享FolderView和工作区路由，边界见[回执§42](../../../docs/log/OPT-04-EXECUTION-RECEIPT.md#42-权限关联内容与共享展示资料)。
