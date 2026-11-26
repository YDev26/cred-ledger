# 未决复用项的分支与生命周期深审

> 文件版号：v2 · 状态：保留R01实施前静态深审基线 · 来源：三份深审矩阵、完整初审快照及冻结源码摘要；由generate-reuse-deep-review.py汇总。当前替换另见实施回执。

原未决66对候选＋216个函数，共282条，均有具体矩阵。记录完成不表示运行行为已全部验证。

结论：统一设计需选择23条、保留领域分支172条、可共享明确片段87条。

其中0条仍列具体验证要求；另有11个分片设计问题，可能同属一项产品取舍，不按问题条数逐个打断用户。共享的是明确片段，不能把整函数或整领域流程都替换。

[全量初审](CRED-REUSE-COMPLETE-REVIEW.md) · [统一接口提案](CRED-REUSE-UNIFIED-DESIGN.md) · [统一工作组](CRED-REUSE-UNIFIED-WORKLIST.json) · [集中用户设计](CRED-REUSE-DESIGN-DISCUSSION.md) · [完整深审JSON](../../guide/reuse-deep-review.json)

## 1. 每条未决项的处理

| 原项 | 结论 | 理由／拟共享边界 | 矩阵 |
|---|---|---|---|
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：30<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：72 | 保留领域分支 | 需求窗允许全空清元数据，半填非法；不授予访问；偏好页按契约分派编辑/保存/修复；选择只刷新详情。寿命差异：栈State；只写accepted/draft，Host可处理dirty；new State；NCDESTROY delete，借用WorkspaceSession。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV15, events/EV17 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：18<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：103 | 保留领域分支 | 主体导航仅写Ai/Human枚举，未选禁用继续；Git窗创建后PostMessage启动动作；每执行阶段重读完整配置再预览/确认写Git。寿命差异：栈State；取消保留None，无文件副作用；栈State；无异步任务所有者，close不卸载helper。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV12, events/EV16 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：18<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：592 | 保留领域分支 | 主体导航仅写Ai/Human枚举，未选禁用继续；权限窗60s只重算列表有效性；签发/续期/撤销各有确认与CAS用例。寿命差异：栈State；取消保留None，无文件副作用；栈State；NCDESTROY关timer，不撤销授权。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV12, events/EV13 |
| [cred::ui::&lt;anonymous-namespace&gt;::WelcomeButtonProc](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：279<br>[cred::ui::&lt;anonymous-namespace&gt;::WelcomeProc](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：293 | 保留领域分支 | WelcomeButtonProc处理相邻兄弟按钮Tab、Return转BM_CLICK及移除subclass；WelcomeProc创建/删除WelcomeState、画背景和转发父命令。两者是子控件与owner协议，DefSubclassProc与DefWindowProc不能互换。<br>方案：保持现有两层；若抽公共键盘hook只提供目标选择回调，不接管owner状态。<br>余证据：[] | events/EV26 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：103<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：75 | 保留领域分支 | Git窗创建后PostMessage启动动作；每执行阶段重读完整配置再预览/确认写Git；初始化向导按progress分创建/既有/体验/跳过，最后才创建目录。寿命差异：栈State；无异步任务所有者，close不卸载helper；栈State；返回结构化GuideResult，不用单一保存成功值。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV16, events/EV18 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：18<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：72 | 保留领域分支 | 主体导航仅写Ai/Human枚举，未选禁用继续；偏好页按契约分派编辑/保存/修复；选择只刷新详情。寿命差异：栈State；取消保留None，无文件副作用；new State；NCDESTROY delete，借用WorkspaceSession。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV12, events/EV17 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：103<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：72 | 保留领域分支 | Git窗创建后PostMessage启动动作；每执行阶段重读完整配置再预览/确认写Git；偏好页按契约分派编辑/保存/修复；选择只刷新详情。寿命差异：栈State；无异步任务所有者，close不卸载helper；new State；NCDESTROY delete，借用WorkspaceSession。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV16, events/EV17 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：157<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：421 | 保留领域分支 | 范围窗只把子集校验后的动作/操作/模型写回父draft；开发空间页轮询Plan/Apply及账号/窗口，Apply中拒绝离开。寿命差异：栈State；取消不accepted、不写grant；heap State；销毁仅释放观察，不能杀应用中的外部工作。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV11, events/EV24 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：592<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：75 | 保留领域分支 | 权限窗60s只重算列表有效性；签发/续期/撤销各有确认与CAS用例；初始化向导按progress分创建/既有/体验/跳过，最后才创建目录。寿命差异：栈State；NCDESTROY关timer，不撤销授权；栈State；返回结构化GuideResult，不用单一保存成功值。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV13, events/EV18 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：174<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：30 | 保留领域分支 | 表单区分model_only选择与human签发；submit无错才accepted；需求窗允许全空清元数据，半填非法；不授予访问。寿命差异：栈State；父传load及同步submit，保存失败不关窗；栈State；只写accepted/draft，Host可处理dirty。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV14, events/EV15 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：85<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：174 | 保留领域分支 | 审计窗75ms合并pending并异步读；Export仅当前脱敏页；表单区分model_only选择与human签发；submit无错才accepted。寿命差异：栈State；先退订/Cancel再返回，不join；栈State；父传load及同步submit，保存失败不关窗。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV08, events/EV14 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：85<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：18 | 保留领域分支 | 审计窗75ms合并pending并异步读；Export仅当前脱敏页；主体导航仅写Ai/Human枚举，未选禁用继续。寿命差异：栈State；先退订/Cancel再返回，不join；栈State；取消保留None，无文件副作用。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV08, events/EV12 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：157<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：592 | 保留领域分支 | 范围窗只把子集校验后的动作/操作/模型写回父draft；权限窗60s只重算列表有效性；签发/续期/撤销各有确认与CAS用例。寿命差异：栈State；取消不accepted、不写grant；栈State；NCDESTROY关timer，不撤销授权。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV11, events/EV13 |
| [cred::ui::&lt;anonymous-namespace&gt;::FieldTabProc](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：265<br>[cred::ui::&lt;anonymous-namespace&gt;::FieldProc](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：428 | 保留领域分支 | FieldTabProc只消费VK_TAB并根据字段/分组顺序滚动和转焦点；FieldProc持有JSON草稿、读写控件、提交、确认关闭。共用state并不意味着同一入口，子类和owner销毁不同。<br>方案：保留控制器；可只抽纯Tab目标或滚动目标计算，保存路径仍在FieldProc。<br>余证据：[] | events/EV07 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：30<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：103 | 保留领域分支 | 需求窗允许全空清元数据，半填非法；不授予访问；Git窗创建后PostMessage启动动作；每执行阶段重读完整配置再预览/确认写Git。寿命差异：栈State；只写accepted/draft，Host可处理dirty；栈State；无异步任务所有者，close不卸载helper。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV15, events/EV16 |
| [cred::load_service_api](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：325<br>[cred::ui::&lt;anonymous-namespace&gt;::BuildServiceApi](../../../src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp)：133 | 保留领域分支 | BuildServiceApi从控件组装JSON并检查方法/正整数；load_service_api解析当前service/唯一HTTPS endpoint、auth/路径/header与私网/预算策略。前者的成功必须接后者验证，不能互换成单函数。<br>方案：保留输入adapter→生产parser；控件转换仅共用ReadContractFieldValue。<br>余证据：[] | events/EV19 |
| [cred::parse_service_api](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：538<br>[cred::ui::&lt;anonymous-namespace&gt;::BuildServiceApi](../../../src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp)：133 | 保留领域分支 | parse_service_api包装候选service为临时FolderLoad后委托load_service_api；BuildServiceApi组装候选api。两个阶段已在ServiceApiProc串接，前者没有HWND，后者不能代替生产安全校验。<br>方案：保留现有组装与解析分层；不创建第二个UI validator。<br>余证据：[] | events/EV19 |
| [cred::ui::ShowFieldDialog](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：699<br>[cred::ui::ShowNetworkDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp)：365 | 可共享明确片段 | ShowFieldDialog返回保存成功bool且拥有draft/source快照，ShowNetworkDialog只构造只读网络State。两者类注册、监视器边界、嵌套owner/消息循环已实际共用RunModal，剩余位置计算可用显式ModalOptions描述。<br>方案：只整合模态geometry/options；保持不同State拥有者、返回值、初始焦点和callback。<br>余证据：[] | events/EV07, events/EV20 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：174<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：75 | 保留领域分支 | 表单区分model_only选择与human签发；submit无错才accepted；初始化向导按progress分创建/既有/体验/跳过，最后才创建目录。寿命差异：栈State；父传load及同步submit，保存失败不关窗；栈State；返回结构化GuideResult，不用单一保存成功值。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV14, events/EV18 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：592<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：174 | 保留领域分支 | 权限窗60s只重算列表有效性；签发/续期/撤销各有确认与CAS用例；表单区分model_only选择与human签发；submit无错才accepted。寿命差异：栈State；NCDESTROY关timer，不撤销授权；栈State；父传load及同步submit，保存失败不关窗。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV13, events/EV14 |
| [cred::&lt;anonymous-namespace&gt;::WriteGrantEvent](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：262<br>[cred::narrow_grant_models](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：440 | 保留领域分支 | WriteGrantEvent在同一锁/CAS下追加单issue/revoke；narrow_grant_models在同一锁下构造revoke+replacement issue并保留expiry/not_before，最后一次Finish。调用两次单事件writer会改变原子性，两者已共用ReadRaw/BuildCandidate/ValidateCandidate/Finish。<br>方案：不合并交易；若抽事务context只持锁和原字节，双事件验证/commit边界仍显式。<br>余证据：[] | events/EV21 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：157<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：174 | 保留领域分支 | 范围窗只把子集校验后的动作/操作/模型写回父draft；表单区分model_only选择与human签发；submit无错才accepted。寿命差异：栈State；取消不accepted、不写grant；栈State；父传load及同步submit，保存失败不关窗。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV11, events/EV14 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：592<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：239 | 保留领域分支 | 权限窗60s只重算列表有效性；签发/续期/撤销各有确认与CAS用例；代理窗100ms显示运行观察；编辑只标pending_restart，启停另行分派。寿命差异：栈State；NCDESTROY关timer，不撤销授权；栈State借用runtime；Busy拒绝close，不delete会话。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV13, events/EV23 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：592<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：72 | 保留领域分支 | 权限窗60s只重算列表有效性；签发/续期/撤销各有确认与CAS用例；偏好页按契约分派编辑/保存/修复；选择只刷新详情。寿命差异：栈State；NCDESTROY关timer，不撤销授权；new State；NCDESTROY delete，借用WorkspaceSession。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV13, events/EV17 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：103<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：421 | 保留领域分支 | Git窗创建后PostMessage启动动作；每执行阶段重读完整配置再预览/确认写Git；开发空间页轮询Plan/Apply及账号/窗口，Apply中拒绝离开。寿命差异：栈State；无异步任务所有者，close不卸载helper；heap State；销毁仅释放观察，不能杀应用中的外部工作。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV16, events/EV24 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：85<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：30 | 保留领域分支 | 审计窗75ms合并pending并异步读；Export仅当前脱敏页；需求窗允许全空清元数据，半填非法；不授予访问。寿命差异：栈State；先退订/Cancel再返回，不join；栈State；只写accepted/draft，Host可处理dirty。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV08, events/EV15 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：72<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：75 | 保留领域分支 | 偏好页按契约分派编辑/保存/修复；选择只刷新详情；初始化向导按progress分创建/既有/体验/跳过，最后才创建目录。寿命差异：new State；NCDESTROY delete，借用WorkspaceSession；栈State；返回结构化GuideResult，不用单一保存成功值。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV17, events/EV18 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：421<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：75 | 保留领域分支 | 开发空间页轮询Plan/Apply及账号/窗口，Apply中拒绝离开；初始化向导按progress分创建/既有/体验/跳过，最后才创建目录。寿命差异：heap State；销毁仅释放观察，不能杀应用中的外部工作；栈State；返回结构化GuideResult，不用单一保存成功值。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV24, events/EV18 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：30<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：75 | 保留领域分支 | 需求窗允许全空清元数据，半填非法；不授予访问；初始化向导按progress分创建/既有/体验/跳过，最后才创建目录。寿命差异：栈State；只写accepted/draft，Host可处理dirty；栈State；返回结构化GuideResult，不用单一保存成功值。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV15, events/EV18 |
| [cred::ui::&lt;anonymous-namespace&gt;::HistoryProc](../../../src/pipeline/L3_1-Credentials/L4_1_3-HistoryDialog.cpp)：25<br>[cred::ui::&lt;anonymous-namespace&gt;::AiHttpProc](../../../src/pipeline/L3_2-Permissions/L4_2_3-AiHttpDialog.cpp)：101 | 保留领域分支 | HistoryProc的确认执行append_restore，操作历史索引并通知重载；AiHttpProc的确认经两层警告后只提交绑定凭证选择。相同RecordList/按钮不能抹平版本写入与绑定更新的差异。<br>方案：继续共享列表和模态壳，业务提交回调保持独立。<br>余证据：[] | events/EV09, events/EV28 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：18<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：174 | 保留领域分支 | 主体导航仅写Ai/Human枚举，未选禁用继续；表单区分model_only选择与human签发；submit无错才accepted。寿命差异：栈State；取消保留None，无文件副作用；栈State；父传load及同步submit，保存失败不关窗。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV12, events/EV14 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：18<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：239 | 保留领域分支 | 主体导航仅写Ai/Human枚举，未选禁用继续；代理窗100ms显示运行观察；编辑只标pending_restart，启停另行分派。寿命差异：栈State；取消保留None，无文件副作用；栈State借用runtime；Busy拒绝close，不delete会话。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV12, events/EV23 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：18<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：421 | 保留领域分支 | 主体导航仅写Ai/Human枚举，未选禁用继续；开发空间页轮询Plan/Apply及账号/窗口，Apply中拒绝离开。寿命差异：栈State；取消保留None，无文件副作用；heap State；销毁仅释放观察，不能杀应用中的外部工作。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV12, events/EV24 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：239<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：75 | 保留领域分支 | 代理窗100ms显示运行观察；编辑只标pending_restart，启停另行分派；初始化向导按progress分创建/既有/体验/跳过，最后才创建目录。寿命差异：栈State借用runtime；Busy拒绝close，不delete会话；栈State；返回结构化GuideResult，不用单一保存成功值。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV23, events/EV18 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：30<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：421 | 保留领域分支 | 需求窗允许全空清元数据，半填非法；不授予访问；开发空间页轮询Plan/Apply及账号/窗口，Apply中拒绝离开。寿命差异：栈State；只写accepted/draft，Host可处理dirty；heap State；销毁仅释放观察，不能杀应用中的外部工作。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV15, events/EV24 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：157<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：18 | 保留领域分支 | 范围窗只把子集校验后的动作/操作/模型写回父draft；主体导航仅写Ai/Human枚举，未选禁用继续。寿命差异：栈State；取消不accepted、不写grant；栈State；取消保留None，无文件副作用。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV11, events/EV12 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：85<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：421 | 保留领域分支 | 审计窗75ms合并pending并异步读；Export仅当前脱敏页；开发空间页轮询Plan/Apply及账号/窗口，Apply中拒绝离开。寿命差异：栈State；先退订/Cancel再返回，不join；heap State；销毁仅释放观察，不能杀应用中的外部工作。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV08, events/EV24 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：592<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：421 | 保留领域分支 | 权限窗60s只重算列表有效性；签发/续期/撤销各有确认与CAS用例；开发空间页轮询Plan/Apply及账号/窗口，Apply中拒绝离开。寿命差异：栈State；NCDESTROY关timer，不撤销授权；heap State；销毁仅释放观察，不能杀应用中的外部工作。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV13, events/EV24 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：157<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：103 | 保留领域分支 | 范围窗只把子集校验后的动作/操作/模型写回父draft；Git窗创建后PostMessage启动动作；每执行阶段重读完整配置再预览/确认写Git。寿命差异：栈State；取消不accepted、不写grant；栈State；无异步任务所有者，close不卸载helper。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV11, events/EV16 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：157<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：239 | 保留领域分支 | 范围窗只把子集校验后的动作/操作/模型写回父draft；代理窗100ms显示运行观察；编辑只标pending_restart，启停另行分派。寿命差异：栈State；取消不accepted、不写grant；栈State借用runtime；Busy拒绝close，不delete会话。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV11, events/EV23 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：30<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：239 | 保留领域分支 | 需求窗允许全空清元数据，半填非法；不授予访问；代理窗100ms显示运行观察；编辑只标pending_restart，启停另行分派。寿命差异：栈State；只写accepted/draft，Host可处理dirty；栈State借用runtime；Busy拒绝close，不delete会话。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV15, events/EV23 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：85<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：157 | 保留领域分支 | 审计窗75ms合并pending并异步读；Export仅当前脱敏页；范围窗只把子集校验后的动作/操作/模型写回父draft。寿命差异：栈State；先退订/Cancel再返回，不join；栈State；取消不accepted、不写grant。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV08, events/EV11 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：239<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：103 | 保留领域分支 | 代理窗100ms显示运行观察；编辑只标pending_restart，启停另行分派；Git窗创建后PostMessage启动动作；每执行阶段重读完整配置再预览/确认写Git。寿命差异：栈State借用runtime；Busy拒绝close，不delete会话；栈State；无异步任务所有者，close不卸载helper。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV23, events/EV16 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：85<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：103 | 保留领域分支 | 审计窗75ms合并pending并异步读；Export仅当前脱敏页；Git窗创建后PostMessage启动动作；每执行阶段重读完整配置再预览/确认写Git。寿命差异：栈State；先退订/Cancel再返回，不join；栈State；无异步任务所有者，close不卸载helper。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV08, events/EV16 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：157<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：30 | 保留领域分支 | 范围窗只把子集校验后的动作/操作/模型写回父draft；需求窗允许全空清元数据，半填非法；不授予访问。寿命差异：栈State；取消不accepted、不写grant；栈State；只写accepted/draft，Host可处理dirty。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV11, events/EV15 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：18<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：75 | 保留领域分支 | 主体导航仅写Ai/Human枚举，未选禁用继续；初始化向导按progress分创建/既有/体验/跳过，最后才创建目录。寿命差异：栈State；取消保留None，无文件副作用；栈State；返回结构化GuideResult，不用单一保存成功值。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV12, events/EV18 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：174<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：421 | 保留领域分支 | 表单区分model_only选择与human签发；submit无错才accepted；开发空间页轮询Plan/Apply及账号/窗口，Apply中拒绝离开。寿命差异：栈State；父传load及同步submit，保存失败不关窗；heap State；销毁仅释放观察，不能杀应用中的外部工作。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV14, events/EV24 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：85<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：75 | 保留领域分支 | 审计窗75ms合并pending并异步读；Export仅当前脱敏页；初始化向导按progress分创建/既有/体验/跳过，最后才创建目录。寿命差异：栈State；先退订/Cancel再返回，不join；栈State；返回结构化GuideResult，不用单一保存成功值。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV08, events/EV18 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：174<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：72 | 保留领域分支 | 表单区分model_only选择与human签发；submit无错才accepted；偏好页按契约分派编辑/保存/修复；选择只刷新详情。寿命差异：栈State；父传load及同步submit，保存失败不关窗；new State；NCDESTROY delete，借用WorkspaceSession。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV14, events/EV17 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：85<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：239 | 保留领域分支 | 审计窗75ms合并pending并异步读；Export仅当前脱敏页；代理窗100ms显示运行观察；编辑只标pending_restart，启停另行分派。寿命差异：栈State；先退订/Cancel再返回，不join；栈State借用runtime；Busy拒绝close，不delete会话。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV08, events/EV23 |
| [cred::ui::folder::CommandServiceApi](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：262<br>[cred::ui::&lt;anonymous-namespace&gt;::ServiceApiProc](../../../src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp)：217 | 保留领域分支 | CommandServiceApi是外层选择/readonly检查和UpsertService预期rev/backup的写入adapter；ServiceApiProc是内层表单、预设与生产parser调用。同步callback把两者已连接，不是两个可替换实现。<br>方案：保留外层CAS写入与内层输入转换；不要让UI控件直接跳过UpsertService。<br>余证据：[] | events/EV19 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：85<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：592 | 保留领域分支 | 审计窗75ms合并pending并异步读；Export仅当前脱敏页；权限窗60s只重算列表有效性；签发/续期/撤销各有确认与CAS用例。寿命差异：栈State；先退订/Cancel再返回，不join；栈State；NCDESTROY关timer，不撤销授权。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV08, events/EV13 |
| [cred::parse_service_api](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：538<br>[cred::ui::&lt;anonymous-namespace&gt;::ServiceApiProc](../../../src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp)：217 | 保留领域分支 | parse_service_api不显示窗口，只对候选调用load_service_api；ServiceApiProc先BuildServiceApi，再parse，Validate按钮不保存，Save才调用callback。解析是该Proc下游依赖。<br>方案：保持生产parser唯一来源，不能把整个事件循环换成parser。<br>余证据：[] | events/EV19 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：18<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：30 | 保留领域分支 | 主体导航仅写Ai/Human枚举，未选禁用继续；需求窗允许全空清元数据，半填非法；不授予访问。寿命差异：栈State；取消保留None，无文件副作用；栈State；只写accepted/draft，Host可处理dirty。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV12, events/EV15 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：157<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：75 | 保留领域分支 | 范围窗只把子集校验后的动作/操作/模型写回父draft；初始化向导按progress分创建/既有/体验/跳过，最后才创建目录。寿命差异：栈State；取消不accepted、不写grant；栈State；返回结构化GuideResult，不用单一保存成功值。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV11, events/EV18 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：239<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：421 | 保留领域分支 | 代理窗100ms显示运行观察；编辑只标pending_restart，启停另行分派；开发空间页轮询Plan/Apply及账号/窗口，Apply中拒绝离开。寿命差异：栈State借用runtime；Busy拒绝close，不delete会话；heap State；销毁仅释放观察，不能杀应用中的外部工作。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV23, events/EV24 |
| [cred::ui::&lt;anonymous-namespace&gt;::BuildServiceApi](../../../src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp)：133<br>[cred::ui::&lt;anonymous-namespace&gt;::ServiceApiProc](../../../src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp)：217 | 保留领域分支 | BuildServiceApi是ServiceApiProc中Validate和Save共同调用的输入函数；Proc还负责控件生命周期、Preset和取消，两者已经是调用复用而非重实现。<br>方案：不把下游调用再计新增优化，继续使Validate与Save共用Build→parse链。<br>余证据：[] | events/EV19 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：174<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：239 | 保留领域分支 | 表单区分model_only选择与human签发；submit无错才accepted；代理窗100ms显示运行观察；编辑只标pending_restart，启停另行分派。寿命差异：栈State；父传load及同步submit，保存失败不关窗；栈State借用runtime；Busy拒绝close，不delete会话。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV14, events/EV23 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：592<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：30 | 保留领域分支 | 权限窗60s只重算列表有效性；签发/续期/撤销各有确认与CAS用例；需求窗允许全空清元数据，半填非法；不授予访问。寿命差异：栈State；NCDESTROY关timer，不撤销授权；栈State；只写accepted/draft，Host可处理dirty。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV13, events/EV15 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：72<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：421 | 保留领域分支 | 偏好页按契约分派编辑/保存/修复；选择只刷新详情；开发空间页轮询Plan/Apply及账号/窗口，Apply中拒绝离开。寿命差异：new State；NCDESTROY delete，借用WorkspaceSession；heap State；销毁仅释放观察，不能杀应用中的外部工作。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV17, events/EV24 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：174<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：103 | 保留领域分支 | 表单区分model_only选择与human签发；submit无错才accepted；Git窗创建后PostMessage启动动作；每执行阶段重读完整配置再预览/确认写Git。寿命差异：栈State；父传load及同步submit，保存失败不关窗；栈State；无异步任务所有者，close不卸载helper。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV14, events/EV16 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：85<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：72 | 保留领域分支 | 审计窗75ms合并pending并异步读；Export仅当前脱敏页；偏好页按契约分派编辑/保存/修复；选择只刷新详情。寿命差异：栈State；先退订/Cancel再返回，不join；new State；NCDESTROY delete，借用WorkspaceSession。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV08, events/EV17 |
| [cred::load_service_api](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：325<br>[cred::ui::&lt;anonymous-namespace&gt;::ServiceApiProc](../../../src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp)：217 | 保留领域分支 | load_service_api完成唯一endpoint/HTTPS/auth/私网/预算策略；ServiceApiProc额外处理选择、默认值和显式提交。当前Proc已调用parse→load，无需复制或合并生产策略进窗口。<br>方案：保留前端控件与无HWND生产策略边界；验证无网络请求。<br>余证据：[] | events/EV19 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：239<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：72 | 保留领域分支 | 代理窗100ms显示运行观察；编辑只标pending_restart，启停另行分派；偏好页按契约分派编辑/保存/修复；选择只刷新详情。寿命差异：栈State借用runtime；Busy拒绝close，不delete会话；new State；NCDESTROY delete，借用WorkspaceSession。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV23, events/EV17 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：592<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：103 | 保留领域分支 | 权限窗60s只重算列表有效性；签发/续期/撤销各有确认与CAS用例；Git窗创建后PostMessage启动动作；每执行阶段重读完整配置再预览/确认写Git。寿命差异：栈State；NCDESTROY关timer，不撤销授权；栈State；无异步任务所有者，close不卸载helper。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV13, events/EV16 |
| [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：157<br>[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：72 | 保留领域分支 | 范围窗只把子集校验后的动作/操作/模型写回父draft；偏好页按契约分派编辑/保存/修复；选择只刷新详情。寿命差异：栈State；取消不accepted、不写grant；new State；NCDESTROY delete，借用WorkspaceSession。仅共有L2控件/模态/主题，不支持整段互换。<br>方案：保留两端领域事件控制器；从已共用RunModal/ContractActions/RecordList继续消除纯壳重复，若采用声明式事件表，需显式保留上述提交与销毁策略。<br>余证据：[] | events/EV11, events/EV17 |
| [cred::ChangeBus::Dispatch](../../../src/pipeline/L1-Core/L1-Events.h)：38 | 保留领域分支 | 代际值先记seen、回调在锁外执行且异常吞掉；这是刷新合并总线，不具备事务提交或可靠重试语义。<br>方案：保留当前UI刷新用途；若要业务事件队列需另定义确认/重试协议。<br>余证据：[] | events/EV01 |
| [cred::ui::AppFeatures](../../../src/pipeline/L2-Common/L2_3-AppActions.cpp)：12 | 可共享明确片段 | 唯一静态解析表同时验证id/page/command和六项数量，供导航/菜单使用；已经是共同来源，不应再复制另一张动作表。<br>方案：继续让页面工厂/菜单只引用此表；不把缓存失败降为部分注册。<br>余证据：[] | events/EV02 |
| [cred::ui::&lt;anonymous-namespace&gt;::StepError](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：334 | 可共享明确片段 | 先执行当前步骤validate，再按StepContains和required检查null/空白；最后一步可重验先前步骤。逻辑对所有guided字段可复用。<br>方案：继续通过FieldDialogGuide注入领域validator，别把required检查当领域有效性。<br>余证据：[] | events/EV07 |
| [cred::ui::&lt;anonymous-namespace&gt;::ShowStep](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：354 | 可共享明确片段 | 只切步骤/scroll/groups和焦点，未写业务；返回/前进均经ReadDraft保存可读草稿。<br>方案：保持纯UI步骤切换，step-specific说明和高级分组用数据提供。<br>余证据：[] | events/EV07 |
| [cred::ui::controls::&lt;anonymous-namespace&gt;::LabelProc](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：91 | 保留领域分支 | WM_PAINT/PRINTCLIENT的HDC拥有关系和父颜色查询明确；这是STATIC子类不是按钮owner-draw。<br>方案：复用theme文本测量，保留BeginPaint/EndPaint与DefSubclassProc协议。<br>余证据：[] | events/EV03 |
| [cred::ui::RunModal](../../../src/pipeline/L2-Common/L2_3-UiModal.cpp)：136 | 统一设计需选择 | 类注册、monitor clamp、嵌入面板、消息泵和WM_QUIT转发已统一；当前hard-coded editor registry仍决定Host草稿按钮，需选择显式options迁移方式。<br>方案：可用ModalOptions显式传save/cancel/geometry，或保留稳定注册表；两种都必须保留ToolLayer owner/focus恢复。<br>余证据：[] | events/EV04 |
| [cred::ui::&lt;anonymous-namespace&gt;::ModalStyleProc](../../../src/pipeline/L2-Common/L2_3-UiModal.cpp)：43 | 可共享明确片段 | Host模式resolving屏蔽同步save重入，Dialog模式由FieldProc自行决定dirty；关闭后scroll仍在RunModal栈上。<br>方案：继续单一host样式/几何；对外提供明确草稿owner，不建立默认万能保存。<br>余证据：[] | events/EV04 |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-UiModal.cpp)：54 | 保留领域分支 | lambda同步发送宿主save并以IsWindow判是否离开；scroll由尚未返回的RunModal栈拥有，resolving防止再次提示。不是可延后执行的异步任务。<br>方案：保持同步保存回调，不能持久保存该引用闭包。<br>余证据：[] | events/EV04 |
| [cred::ui::ReadWorkers::End](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：24 | 可共享明确片段 | End在mutex中只减少全局活动计数并唤醒Drain；成功启动/线程失败路径成对。当前四种Result&lt;T&gt;移动性质已由独立探针证明。<br>方案：把计数票据RAII作为未来异常安全改进；普通关闭不Drain，避免UI阻塞。<br>余证据：[] | events/EV05 |
| [cred::ui::ReadTask::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：60 | 统一设计需选择 | read()异常转换为Err，但交付emplace/End在catch外。MSVC探针证明当前四种Result&lt;T&gt;不抛移动，因此不能判当前生产故障；泛型未来支持throwing T仍需选约束或RAII票据。<br>方案：在不改变四种现有任务取消语义前提下，选择静态nothrow约束或覆盖worker完整作用域的RAII End。<br>余证据：[] | events/EV05 |
| [cred::ui::ReadTask::Cancel](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：84 | 可共享明确片段 | Cancel只置cancelled/reset result；worker继续运行并设置done，Take最终释放UI槽。它已是四种只读任务的共同取消语义。<br>方案：保持取消观察与终止进程分离；不令Cancel立即Busy=false。<br>余证据：[] | events/EV05 |
| [cred::ui::DispatchContractAction](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：33 | 可共享明确片段 | 只在control绑定与contract白名单command双重匹配后同步调用execute；找到返回true，无匹配false。<br>方案：动作参数表可共用；确认、写入、失败反馈由领域callback保留。<br>余证据：[] | events/EV06 |
| [cred::ui::ResolveWorkspaceDraft](../../../src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp)：57 | 可共享明确片段 | dirty=false直接允许；Yes返回save真实结果，No显式discard，Cancel拒绝。无默认自动保存/授权。<br>方案：继续用单一离开确认原语；调用者负责实际dirty定义和save同步语义。<br>余证据：[] | events/EV04 |
| [cred::ui::folder::DetailHostProc](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：310 | 可共享明确片段 | 除自身分组展开之外，其余命令同步转父页；自身只处理26/78步长滚动、布局/颜色，借用FolderViewState。<br>方案：可提取纯滚动目标计算并显式传步长；不迁移父页业务或delete State。<br>余证据：[] | events/EV27 |
| [cred::ui::folder::FolderProc](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：866 | 保留领域分支 | 刷新受ToolLayer/owner enabled/Busy门控，销毁先清clipboard/退订/Cancel，再解绑ImageList与delete State；命令以稳定key重载。<br>方案：保留领域adapter和可见性规则；只抽明确资源owner，禁止自动把所有窗口都join worker。<br>余证据：[] | events/EV27 |
| [cred::ui::&lt;anonymous-namespace&gt;::NetworkProc](../../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp)：164 | 保留领域分支 | 网络窗口在同一快照筛选/展开，复制/打开分别通过工具；无writer和后台寿命。<br>方案：复用布局控件与安全网络动作，不替换成RawProc以致显示/操作边界变化。<br>余证据：[] | events/EV20 |
| [cred::ui::&lt;anonymous-namespace&gt;::RawProc](../../../src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp)：24 | 保留领域分支 | 只读原文但State可能包含secret，销毁需要SecureZeroMemory自有宽串；普通窗口没有该义务。<br>方案：可共享借用清零scope，但取消/clear条件仍由sensitive字段定义。<br>余证据：[] | events/EV10 |
| [cred::ui::&lt;anonymous-namespace&gt;::Accept](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：115 | 保留领域分支 | model_only只验证模型子集；human还验证目录对象/期限/永久确认，submit返回无错才accepted和Destroy。<br>方案：保持人类表单与AI绑定/模型选择的领域政策，只有字段转换与callback结果协议共享。<br>余证据：[] | events/EV14 |
| [cred::ui::ProxyRuntime::StartSelected](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：58 | 保留领域分支 | 无确认known状态先排Status与start_requested，Busy不再派发；此方法控制一份选中代理，不是通用启动进程。<br>方案：保留L1纯状态规则；可复用显式意图队列原语而不合并开发空间状态。<br>余证据：[] | events/EV22 |
| [cred::ui::ProxyRuntime::ConfigureStartup](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：77 | 保留领域分支 | 只选择实例并置startup_requested，真正写登录配置由Tick等其它任务空闲后执行。<br>方案：保持请求与执行解耦，不能直接用Start或同步脚本替换此函数。<br>余证据：[] | events/EV22 |
| [cred::ui::ProxyRuntime::Tick](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：83 | 保留领域分支 | 先Take/Poll三类观察，再序列化startup/close/start/周期命令，停止意图只作用owned；顺序决定不遗留刚启动实例。<br>方案：设计共享调度器前固定该状态表，禁止把UI可见性作为轮询前提。<br>余证据：[] | events/EV22 |
| [cred::ui::SaveGatewayWorkspaceRecord](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：123 | 保留领域分支 | validate→持锁CAS save成功才标正在运行实例pending_restart；保存不是立即重启。<br>方案：复用现有config writer，保留one_proxy_per_file与延迟重启副作用。<br>余证据：[] | events/EV23 |
| [cred::ui::&lt;anonymous-namespace&gt;::BeginDevelopment](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：106 | 保留领域分支 | 选manifest和非reparse检查失败构造unknown，成功才Begin；不等待，3秒计时从请求结果刷新。<br>方案：共用路径查询和WorkspaceController；不要与代理Begin互换终止策略。<br>余证据：[] | events/EV24 |
| [cred::ui::&lt;anonymous-namespace&gt;::DevelopmentProc](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：121 | 保留领域分支 | 旧工具关闭可以退出观察；只有非setup且空闲才周期Status，Start/Close受已确认能力门控。<br>方案：保留为轻量adapter或统一到既有WorkspaceModule前先设计兼容入口，不共用代理Busy禁止关闭。<br>余证据：[] | events/EV24 |
| [cred::ui::&lt;anonymous-namespace&gt;::OperationDone](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：334 | 保留领域分支 | 异步结果先按operation_id判选中对象；Plan记rev，Apply成功才SaveRow收据，账号成功后才可接WindowStart。<br>方案：保持收据写入与运行观察分离；可复用状态结果格式但不省略对象身份和Apply再定位。<br>余证据：[] | events/EV24 |
| [cred::ui::&lt;anonymous-namespace&gt;::OpenFeatureTool](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：344 | 保留领域分支 | CanLeave/clipboard/Apply门控通过后按feature选择真实来源；Git要求当前row，Proxy保留runtime，Permission用显式凭证源。<br>方案：用adapter承接后续领域工具工厂，但所需上下文并非同一个文件或句柄。<br>余证据：[] | events/EV25 |
| [cred::ui::&lt;anonymous-namespace&gt;::ApplyGuide](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：490 | 保留领域分支 | 先load凭证和PrepareWorkspaceFiles成功才更新路径及导航；实际目录来源优先级和demo状态有业务含义。<br>方案：可以共享路径计划结构，保留失败前不切工作区与RunWorkspaces初始化顺序。<br>余证据：[] | events/EV25 |
| [cred::ui::&lt;anonymous-namespace&gt;::RunGuide](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：512 | 保留领域分支 | 检查CanLeave/Busy后记录pending；skip/demo/existing/create分别产生不同RecordGuide结果；ApplyGuide失败不记完成。<br>方案：保持结构化GuideResult；公共模态bool不得替代教学完成状态。<br>余证据：[] | events/EV25 |
| [cred::ui::&lt;anonymous-namespace&gt;::AppProc](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：549 | 保留领域分支 | 拥有AppState/借用属性和最终Quit；服务计时器在模态期间继续Tick，导航/读结果只在可交互时执行，关闭可能只隐藏。<br>方案：保留唯一主事件控制器；共享的是AppFeatures/RunModal/ReadTask，不复制第二个主窗口壳。<br>余证据：[] | events/EV25 |
| [cred::ui::&lt;anonymous-namespace&gt;::SyncRuntime](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：99 | 保留领域分支 | 先处理可交互notice与托盘恢复，托盘失败只回滚newly_started；无管理窗口且无RetainHost/读任务才Destroy。<br>方案：可共享事实到呈现的适配，不能把running=false当立即终止宿主。<br>余证据：[] | events/EV25 |
| [cred::ui::ShowInitializationGuide](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：139 | 可共享明确片段 | 包装合法existing来源与choose回调，借用RunModal，返回GuideResult而不是是否弹出窗口。<br>方案：只抽可配置模态定位；保留模板拒绝、creds/RunWorkspaces关系和返回结构。<br>余证据：[] | events/EV18 |
| [main](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：1032 | 保留领域分支 | CLI负责Windows argv转换、帮助/版本和静态命令路由，不持有GUI消息生命周期；共享编码/命令实现即可。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD01 |
| [&lt;anonymous-namespace&gt;::parse_options](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：133 | 保留领域分支 | repo重复保序，普通values末值覆盖，--name=沿后接值规则；不存在可以无行为变化替换的通用空值parser。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD01 |
| [&lt;anonymous-namespace&gt;::read_secret_source](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：570 | 统一设计需选择 | secret读取有去BOM/尾CRLF、凭证夹外路径和64KiB限制，不能直接套配置reader；统一有界读取须保持这些预处理和清零责任。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD02 |
| [&lt;anonymous-namespace&gt;::command_ai_plan](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：820 | 保留领域分支 | ai-plan仅写候选JSONL，先参数校验、后计划、再原子文件写；不能与issue/apply合并成同一提交。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD01 |
| [wWinMain](../../../src/pipeline/L0-Pre/L0-Gui.cpp)：41 | 保留领域分支 | GUI退出必须worker Drain先于日志与COM释放；CLI没有这套依赖，保留入口装配顺序。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD01 |
| [cred::&lt;anonymous-namespace&gt;::CheckConstraints](../../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp)：152 | 可共享明确片段 | 各action的metadata/operation/model/revision约束可继续复用L1集合判断，Denial类别/次序必须由正式授权层决定。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD03 |
| [cred::&lt;anonymous-namespace&gt;::ValidateRequest](../../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp)：55 | 保留领域分支 | ValidateRequest定义正式执行请求的必需身份和可信UTC；UI缺字段提示不是此接口的替代。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD03 |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：159 | 可共享明确片段 | 该lambda仅比较volume/index文件身份，可提取纯值相等谓词；保护源的双检查/句柄固定必须留save流程。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD04 |
| [cred::EditCommands::Remember](../../../src/pipeline/L2-Common/L2_1-EditCommands.cpp)：33 | 保留领域分支 | Remember只记白名单元数据字段及前后rev，不留secret值；不能用完整通用撤销快照替换。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD05 |
| [cred::EditCommands::UndoLast](../../../src/pipeline/L2-Common/L2_1-EditCommands.cpp)：49 | 保留领域分支 | UndoLast锁内校验新契约/当前rev/唯一历史rev，仅恢复白名单字段；追加成功才pop并重基相邻命令。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD05 |
| [cred::&lt;anonymous-namespace&gt;::load_contracts](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：409 | 统一设计需选择 | 已使用JsonlReader；契约读取在Next结束后未检查in.bad，而load_grants会检查。统一读取器若补读失败拒绝将改变当前行为，应单列IO错误政策，不能伪称等价替换。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD06 |
| [cred::&lt;anonymous-namespace&gt;::max_rev_for_key](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：664 | 统一设计需选择 | max_rev扫描是writer锁内CAS前置，确实缺失可视空、坏对象不可跳，但Next结束后也未检查in.bad；抽取前需决定完整读取失败如何上报，不能把部分前缀当可靠最大rev。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD06 |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：153 | 可共享明确片段 | 重复元组排序的后缀提取可共享小原语，仍按长度/值/base顺序；不能变为全键词法排序。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD07 |
| [cred::&lt;anonymous-namespace&gt;::local_offset_label](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：490 | 保留领域分支 | 本函数读取OS当前时区并结合tm_isdst出显示标签，不是严格时间解析或历史时区规则引擎。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD08 |
| [cred::resource_links](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：119 | 可共享明确片段 | 链接去重、safe host事实可共享；secret/hidden过滤与明确SSH copy_only能力不能消失。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD08 |
| [cred::&lt;anonymous-namespace&gt;::SafeSshHost](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：21 | 可共享明确片段 | DNS/IP字面值校验可独立共享给SSH展示，拒绝option和host:port且允许末点；不能直接用HTTP URL校验器替代。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD08 |
| [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-AppActions.cpp)：13 | 保留领域分支 | 静态AppFeatures已集中功能元数据，校验六项/唯一id-page-command后缓存；再建注册表只会制造重复来源。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD10 |
| [cred::ui::&lt;anonymous-namespace&gt;::ExportPage](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：62 | 保留领域分支 | ExportPage的同步确认/页面快照/源保护保存已经分层，文件选择器可复用但整个导出不应并入普通Save。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD04 |
| [cred::ui::&lt;anonymous-namespace&gt;::AddCustomField](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：117 | 可共享明确片段 | 自定义字段对话可用MakeEditableField减少投影初始化重复，key声明/保护与实际JSON类型验证保持回调。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD09 |
| [cred::ui::&lt;anonymous-namespace&gt;::ReadDraft](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：309 | 可共享明确片段 | ReadContractFieldValue已是共享转换，后续可拆无HWND草稿合并器；必须保留guide只当前步/折叠高级值和enum未选移除。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD09 |
| [cred::ui::&lt;anonymous-namespace&gt;::ValidGuide](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：370 | 保留领域分支 | ValidGuide校验每一步引用存在且步内不重复，允许同字段出现在不同步骤；通用集合唯一判定不能扩大拒绝范围。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD09 |
| [cred::ui::&lt;anonymous-namespace&gt;::BuildFields](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：384 | 统一设计需选择 | BuildFields有统一控件工厂但混有操作能力/引用/生成器/删除政策；下一层应拆描述数据与绑定，不直接将所有按钮同质化。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD09 |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：596 | 可共享明确片段 | 最小空编号查询可作为repeatable字段族的纯函数复用，添加整组字段和重建控件仍由FieldProc拥有。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD09 |
| [cred::ui::&lt;anonymous-namespace&gt;::RefreshGroups](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：72 | 可共享明确片段 | RefreshGroups可共享组描述→header绑定，guide step/advanced与普通type_view分组不同，collapsed状态不能重置。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD07 |
| [cred::ui::PageLayer::Replace](../../../src/pipeline/L2-Common/L2_3-UiLayers.h)：15 | 保留领域分支 | PageLayer::Replace已经集中当前句柄置换；preserve隐藏与destroy释放的含义不同，不能统一销毁。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD10 |
| [cred::ui::WorkspaceFolderViewContract](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：104 | 可共享明确片段 | fallback并集合并readonly/hidden/secret可共用明确合并器，只有缺columns时启用默认这一条件保留。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD10 |
| [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：108 | 保留领域分支 | 缓存打包默认FolderLoad是WorkspaceFolderViewContract私有首用策略，不应和动态用户重载共享缓存。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD10 |
| [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：25 | 可共享明确片段 | 逐object键集合的严格JSON重复成员拒绝器可共享，但必须保留parser回调的嵌套push/pop与现有异常。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD10 |
| [cred::ui::WorkspaceResource](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：86 | 可共享明确片段 | 文件/RCDATA可以共用有限字节结果接口；permission文件双重size检查和其余RCDATA错误码/模块寿命不能省略。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD10 |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：149 | 统一设计需选择 | 引用图需统一可达/安全label事实模型才进一步共享；through/via/project/inverse/recursive不同边界不能折成一个id查询。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD10 |
| [cred::resolve_auth](../../../src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.cpp)：33 | 可共享明确片段 | resolve_auth已复用find_unique_row；secret resolver可复用同一扫描但保留缺映射/SSH许可/host用户名必需规则。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD02 |
| [cred::resolve_credential_secret](../../../src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.cpp)：98 | 可共享明确片段 | 当前手写唯一扫描可迁移find_unique_row，仍保留credential_not_found/inactive、allow_empty_secret与结果rev/service属性。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD02 |
| [cred::&lt;anonymous-namespace&gt;::BackupFile](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：167 | 保留领域分支 | sibling历史快照与写前CAS备份生命周期不同；目录创建/copy失败会阻止实体写，不能当尽力日志轮转。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD05 |
| [cred::ui::folder::ReadDetailValue](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：112 | 可共享明确片段 | 普通字段直接field_raw；ssh_key_content走受管路径和文件读取，应共享字段读取策略但不取消special验证。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD11 |
| [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1222 | 可共享明确片段 | 此lambda只按contract.file匹配索引，可使用已有collection定位原语；必须保持请求字符串与实际物理集合一致。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD11 |
| [cred::ui::folder::AutoSizeColumns](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：150 | 可共享明确片段 | 可以抽纯列宽分配计算；FileFieldValue安全展示、测量截断、minimum/maximum、最后列余量及只变化重绘保留。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD11 |
| [cred::ui::folder::UpdateActionButtons](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：385 | 统一设计需选择 | 按钮能力可移入领域adapter数据，但permission/proxy/git对readonly和current不同，运行pending/owned不等于普通编辑权限。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD11 |
| [cred::ui::folder::ShowDetail](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：440 | 可共享明确片段 | 详情值viewmodel可复用，secret可用性/SSH读取/引用/web按钮语义及选行归顶由详情owner管理。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD11 |
| [cred::ui::folder::PopulateTable](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：514 | 统一设计需选择 | 将权限有效与Git当前/scope谓词移出共享主表可解耦；必须保留所有非0非1scope与obj.value类型异常。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD11 |
| [cred::ui::folder::RebuildDetail](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：578 | 可共享明确片段 | 详情控件创建可以复用字段描述builder；secret/network/reference/web按钮规则和DestroyDetail后句柄所有权留宿主。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD11 |
| [cred::ui::folder::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：63 | 保留领域分支 | towlower明确宽字符locale转换，不能为了统一helper换成ASCII大小写规则。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD11 |
| [cred::ui::folder::CollectionIndices](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：647 | 可共享明确片段 | collection顺序/去重可复用查询原语；只有credential_management排序，其他工作区需按请求顺序。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD11 |
| [cred::ui::folder::ActivateCollection](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：672 | 保留领域分支 | ActivateCollection负责overview与明细生命周期、派生字段及父窗同步通知；它是宿主编排而不是通用集合查找。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD11 |
| [cred::ui::folder::CreateControls](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：722 | 可共享明确片段 | 底层RecordList/Button/Label已共用，可继续数据驱动工具栏，但领域专有控件可见性不能由统一布尔吞掉。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD11 |
| [cred::ui::folder::PollReload](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：821 | 保留领域分支 | 异步结果失败保留旧view，quiet不变不重建；换load后重新查key避免旧pointer，是刷新所有权边界而非普通reload包装。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD11 |
| [cred::ui::&lt;anonymous-namespace&gt;::NetworkCopy](../../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp)：116 | 可共享明确片段 | 可复用clipboard writer和选中/可见值收集；网络复制不是secret倒计时清理，也不启动外部工具。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD08 |
| [cred::ui::&lt;anonymous-namespace&gt;::NetworkPopulate](../../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp)：85 | 可共享明确片段 | query+kind+field纯过滤及RecordList已有复用，投影identity必须保留原endpoints索引而非过滤后行号。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD08 |
| [cred::&lt;anonymous-namespace&gt;::BuildGrants](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：414 | 保留领域分支 | grant事件需要一issue至多一revoke、不可变字段和prev/time链一致，不能用普通maxrev选择替代。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD06 |
| [cred::load_grants](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：548 | 可共享明确片段 | 文件字节/JSONL词法已可共享，单grant文件必须对坏行、IO和BuildGrants失败保持不同错误及物理tail。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD06 |
| [cred::grant_files](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：622 | 保留领域分支 | 设备分区canonical十六进制文件名和拒绝非regular属于授权存储契约，不可用任意*.jsonl枚举替代。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD06 |
| [cred::load_grant_directory](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：660 | 保留领域分支 | 目录聚合检查跨分区重复与归属，故意不产生全局tail；必须让writer锁目标设备分区。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD06 |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：113 | 可共享明确片段 | 编号字段收集可复用数组转换；候选随后必须通过grant_scope_subset与routeScope Missing检查。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD12 |
| [cred::ui::&lt;anonymous-namespace&gt;::ApplyScope](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：127 | 保留领域分支 | ApplyScope成功才写draft/accepted和关窗，失败不更新；这是可编辑上限收窄而不是正式签发。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD12 |
| [cred::ui::&lt;anonymous-namespace&gt;::AddChoices](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：55 | 可共享明确片段 | available/selected驱动checkbox列表为可共用UI原语，选择行身份和调用方范围政策不在工厂内。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD12 |
| [cred::ui::&lt;anonymous-namespace&gt;::EditConstraintRows](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：97 | 可共享明确片段 | 数组到编号字段/返回数组可共用草稿适配器，临时contract清key仅因未持久化，最终范围仍在领域验证。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD12 |
| [cred::ui::&lt;anonymous-namespace&gt;::RenewalPlan](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：140 | 保留领域分支 | RenewalPlan以permission_within和binding一致为续期上限，revoke禁止；不是一般ID查找。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD13 |
| [cred::ui::&lt;anonymous-namespace&gt;::Buttons](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：167 | 统一设计需选择 | Buttons适合使用领域能力viewmodel，必须保留writable/candidate索引/revoke/时效条件，不能由控件selected统一判定。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD13 |
| [cred::ui::&lt;anonymous-namespace&gt;::Replan](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：184 | 保留领域分支 | Replan先丢旧scope并按新authority/issuer/partition重建候选，保留选中意图但不保留旧授权上限。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD13 |
| [cred::ui::&lt;anonymous-namespace&gt;::RenderGrants](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：223 | 可共享明确片段 | 投影计数/安全文字可分层共用，但revoked/expired/pending优先顺序、分区filter和选中最新issued留权限域。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD13 |
| [cred::ui::&lt;anonymous-namespace&gt;::Reload](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：279 | 保留领域分支 | Reload分别读资料、grant目录与各分区tail，不可把store和来源可信性折成一个cached ok。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD13 |
| [cred::ui::&lt;anonymous-namespace&gt;::Report](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：322 | 可共享明确片段 | 成功结果报告与刷新广播可以提取壳；actual applied、selected grant和两个目录广播依然是权限用例语义。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD13 |
| [cred::ui::&lt;anonymous-namespace&gt;::ChooseScope](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：350 | 保留领域分支 | ChooseScope只有候选key匹配才重用旧scoped_event，取消不改；不能通用保留上次表单值。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD13 |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：434 | 保留领域分支 | human回调在确认后再次加载资料/时间调用issue_human_permission，重复和validation分别反馈，不能直接append事件。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD13 |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：492 | 可共享明确片段 | model子集谓词可使用共享集合包含，有限计划不可把空模型当无限；差异留领域错误。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD13 |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：538 | 保留领域分支 | HTTP关联只CAS更新正确binding文件成功后广播，仍要求后续签发；与签发授权不能合并。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD13 |
| [cred::ui::permission_duration::Expiry](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDuration.h)：35 | 可共享明确片段 | 可拆纯DurationChoice计算器，15项索引/8位数字/cap与permanent确认语义保留；FormatUtc既有共享不再计一次。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD14 |
| [cred::ui::&lt;anonymous-namespace&gt;::UpdatePreview](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：77 | 保留领域分支 | 预览draft故意不代表已通过完整校验/签发，输入缺失只更新提示，不能复用成提交函数。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD14 |
| [cred::ui::EditPermissionPresentation](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：139 | 可共享明确片段 | 独立presentation元数据采用普通FieldDialog/writer已共用；可抽缺失声明初始化，不触碰grant事件。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD15 |
| [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：158 | 保留领域分支 | 保存callback重验grant存在，再创建独立目录和CAS元数据；不能把grant确认时状态或旧store当永久有效。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD15 |
| [cred::ui::PermissionState](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：29 | 保留领域分支 | PermissionState只有展示用四态，revoke优先于过期；不能代替正式allow包含身份/epoch/constraint。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD13 |
| [cred::gateway_route_choices](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：63 | 统一设计需选择 | static route candidates与Node/Broker规则有多处事实相同，可共享关系事实和测试向量；候选成功不授权，scope/model/read时序应先统一协议。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD16 |
| [cred::decode_service_http_body](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：280 | 可共享明确片段 | 同一body解码器已被模型检查和请求构造消费，解码预算/非法padding规则可继续集中；错误类别保留。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD17 |
| [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：291 | 保留领域分支 | 清理保存的四环境值及本次password顺序绑定RunGitLsRemote，不能移动到共享普通字符串析构改变父环境。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD18 |
| [cred::&lt;anonymous-namespace&gt;::ParseAuthClaims](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：110 | 可共享明确片段 | 严格字段类型读取可抽原语，auth五字段白名单/version/time/nonce/proof政策仍属于签名协议。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD18 |
| [cred::&lt;anonymous-namespace&gt;::FindBinding](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：201 | 保留领域分支 | FindBinding完整筛选run/resource/state/device/time/operation/profile后要求唯一，返回最后具体失败原因；不能直接用UI候选表替换。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD18 |
| [cred::hmac_sha256_hex](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：301 | 可共享明确片段 | BCrypt资源释放可以共用owner，算法HMAC标志/长度上限/hex输出和签验共用入口保留；不可替换成普通hash。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD18 |
| [cred::&lt;anonymous-namespace&gt;::HandleHttpStream](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：129 | 保留领域分支 | stream状态需要head接受→有界raw chunks→redactor Finish→end接受，所有失败Abort；缓冲模式不能替代已发送状态机。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD19 |
| [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：165 | 保留领域分支 | on_chunk依赖外层head_accepted/stopped/redactor/sink状态并计原始字节；属于同一流事务，不能成为不带上下文的通用字节回调。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD19 |
| [cred::&lt;anonymous-namespace&gt;::execute_buffered_http](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：214 | 保留领域分支 | 缓冲collect依赖transport spec上限、整段脱敏后返回；与流式的错误帧和sink寿命不同，只有过滤/audit可共用。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD19 |
| [cred::&lt;anonymous-namespace&gt;::UrlPathForAudit](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：89 | 保留领域分支 | UrlPathForAudit只截query用于日志；现有输入是已构建URL，不是通用安全解析器，不能拿来判断允许请求路径。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD19 |
| [&lt;anonymous&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs)：104 | 统一设计需选择 | Node入口是阶段装配：路由/placeholder→body→重查reference→授权→secret准备→连接；统一跨语言需显式协议矩阵，不能照搬Broker。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD20 |
| [authorizeRoute](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)：116 | 保留领域分支 | 正式Node gate有route model→identity→binding→CLI grant顺序和具体audit，仅条件满足才能prepareUpstream。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD20 |
| [bindingAllows](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)：24 | 统一设计需选择 | Node binding含model重复/词法、scope/placement明确检查；Broker候选诊断不同，需先统一哪些为协议一致条件。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD20 |
| [identityAllows](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)：63 | 可共享明确片段 | identity设备/capability事实与候选层重复，可共享只读事实投影；每请求现读及错误码仍由正式gate负责。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD20 |
| [grantCheck](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)：82 | 统一设计需选择 | grantCheck当前只以parsed.allow===true决定成功，没有独立校验process.status；是否追加exit-code一致性属于行为决策不能暗改。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD20 |
| [prepareUpstream](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayPreparation.mjs)：6 | 保留领域分支 | direct取secret并校验endpoint/path，proxy只桥接placeholder；不能为了共用构造把两模式secret所有权合并。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD20 |
| [resolveReferenceRoute](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayReferences.mjs)：14 | 统一设计需选择 | reference facts反复比较非secret版本/模型/端点，能共享不可变事实结构；跨文件原子快照是否增加需设计而非删重。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD20 |
| [authOk](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs)：51 | 保留领域分支 | authOk是路由占位串精确比较，明确不是AI身份认证；不能将其复用替代authorizeRoute。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD21 |
| [&lt;anonymous&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs)：62 | 可共享明确片段 | 有界流收集可以抽回调拥有chunks的helper，但超限413/destroy与end/error只settle一次由Promise保证。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD21 |
| [parseModel](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs)：76 | 统一设计需选择 | Node坏JSON返回缺失空串，重复键后值；C++模型证据更严格。统一前须选择坏输入语义，不能直接换parser。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD21 |
| [snapshotFor](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs)：11 | 保留领域分支 | snapshotFor以文件stamp缓存，坏行标invalid而保留解析行供宽松查询；并非C++授权事件链的可信store。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD06 |
| [collections](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs)：38 | 可共享明确片段 | 契约wildcard匹配事实可共享测试与纯函数，显式文件/模式冲突和Node路径安全检查仍保留。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD06 |
| [load](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs)：65 | 保留领域分支 | load跨集合同id含墓碑也拒绝，strict才要求全文件valid，异常null；不能用首个active记录替代。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD06 |
| [cred::&lt;anonymous-namespace&gt;::QueryRawHeaders](../../../src/pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.cpp)：66 | 可共享明确片段 | 两次WinHTTP查询有上界和明确false可抽WinAPI查询壳，原header还要Parse/Filter，不能直接转发。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD22 |
| [cred::ui::ExplainGateway](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp)：28 | 可共享明确片段 | 状态码→本地化说明可作为集中字典，共同unknown文案不是状态事实，不能改变运行开关判断。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD16 |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：110 | 保留领域分支 | 只在换choice/新建时替换references并重置模型，未列字段留base；generic save不能盲目覆盖配置。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD16 |
| [cred::ui::&lt;anonymous-namespace&gt;::Guided](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：74 | 可共享明确片段 | guide结构和控件已经共用，剩余可抽Field/Step构造；稳定choice、routes单条前提和save回调仍属于中转。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD16 |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp)：228 | 可共享明确片段 | 可统一最小字段投影工厂，但auth fallback空、headers array与嵌套绑定必须参数显式而非猜默认。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD16 |
| [cred::&lt;anonymous-namespace&gt;::consume_line](../../../src/pipeline/L3_4-Git/L4_4_2-GitCredential.cpp)：25 | 保留领域分支 | Git credential操作行和key=value协议有独特保序/重复/空行政策，通用option parser不能替代。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD23 |
| [cred::resolve_managed_key_path](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：153 | 保留领域分支 | 安全key名、keys目录、regular/reparse和canonical directchild组成完整边界；一个path_exists_without_reparse不足。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD23 |
| [cred::resolve_ssh_identity](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：264 | 可共享明确片段 | 已有resolve_managed_key_path被复用；SshIdentity装配可保持薄层，machine故意不判，由外层placement负责。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD23 |
| [cred::ensure_managed_keys_dir](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：300 | 保留领域分支 | ensure_keys只创建/校验目录且继承权限，没有设置DACL；不能当隔离账号权限准备成功。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD23 |
| [cred::&lt;anonymous-namespace&gt;::is_reserved_dos_name](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：60 | 可共享明确片段 | DOS保留设备名判定是可复用纯Windows文件名原语，扩到其他路径前应保留stem/dot/大小写规则。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD23 |
| [cred::ui::&lt;anonymous-namespace&gt;::SameConfig](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：24 | 可共享明确片段 | SameConfig已用于三个Git阶段，保持每次LoadOptions后与reviewed JSON精确比较；不必重新造snapshot框架。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD23 |
| [cred::ui::&lt;anonymous-namespace&gt;::Dependencies](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：52 | 保留领域分支 | 三个依赖回调各自先SameConfig再build/apply/remove，实际执行不同且捕获仅同步有效；保留显式命令意图。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD23 |
| [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp)：18 | 可共享明确片段 | 通用编辑adapter壳可共用create/edit+writer/remember回调，但Git设备锁、实际source文件和current限制保留。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD23 |
| [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp)：29 | 保留领域分支 | writer成功后且非create才Remember，顺序决定撤销历史正确；不能把Remember挪到通用预校验。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD23 |
| [cred::ui::&lt;anonymous-namespace&gt;::DetailsText](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：21 | 可共享明确片段 | 偏好详情可共用字段摘要viewmodel，current/session default来源文字和width单位不同仍由偏好域提供。<br>方案：将矩阵共同部分作为候选接口，保留separate列；先补明确输入/错误真值表和现有消费者测试，再迁移，当前不改产品。<br>余证据：[] | data/DD24 |
| [cred::ui::&lt;anonymous-namespace&gt;::SettingsActions](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：60 | 保留领域分支 | defaults仅改session，edit才CAS持久化，repair先明确确认；不能统一成所有按钮都save。<br>方案：保持该领域分支和现有共享入口；以后修改须按矩阵边界验收。<br>余证据：[] | data/DD24 |
| [cred::StreamRedactor::Emit](../../../src/pipeline/L1-Core/L1-StreamRedactor.cpp)：25 | 保留领域分支 | Emit的false/异常使redactor终止并丢尾；Node write=false是回压，需要等待，不可同接口映射。<br>方案：保留C++ Sink布尔协议，共用失败测试向量。<br>余证据：[] | runtime/DR01 |
| [cred::StreamRedactor::Push](../../../src/pipeline/L1-Core/L1-StreamRedactor.cpp)：39 | 保留领域分支 | Push维护KMP前缀与覆盖区间，Node使用最长模式扫描且替换标记不同；两者不能逐函数等价替换。<br>方案：分别保留实现，以跨块/重叠/终止契约共同反例约束。<br>余证据：[] | runtime/DR01 |
| [cred::run_command_capture](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：158 | 统一设计需选择 | 完整过程证明它是无超时cmd合并流捕获，部分WinAPI错误不单独回传；改造成通用强错误进程API会改变现有Git行为。<br>方案：U08先选择保留适配包装或定义新ProcessResult后逐消费者迁移。<br>余证据：[] | runtime/DR02 |
| [cred::ui::controls::DrawToggle](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：127 | 可共享明确片段 | track/thumb几何和GDI恢复可分离，on/disabled/focus的布局与按钮业务状态不需统一。<br>方案：在同绘图层提取局部圆角/选择对象owner，保留DrawToggle入口。<br>余证据：[] | runtime/DR03 |
| [cred::ui::controls::PasteSecretFromClipboard](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：257 | 保留领域分支 | 仅可用密码edit、确认、有界NUL文本、清undo与临时擦除共同构成秘密粘贴语义，不能替换成普通clipboard读取。<br>方案：仅考虑提取有界Unicode读取；确认和密码控件操作仍在本入口。<br>余证据：[] | runtime/DR04 |
| [cred::ui::theme::UpdateDpi](../../../src/pipeline/L2-Common/L2_3-UiDpi.cpp)：105 | 可共享明确片段 | UpdateDpi已是各主/模态/页面的共同更新流程，顺序确保Combo宽在布局后恢复。<br>方案：复用现有UpdateDpi，不再重写另一套DPI循环。<br>余证据：[] | runtime/DR05 |
| [cred::ui::theme::&lt;anonymous-namespace&gt;::RefreshControl](../../../src/pipeline/L2-Common/L2_3-UiDpi.cpp)：29 | 可共享明确片段 | 不同控件类使用不同消息，但原始有理尺寸Metric.Scale可在当前模块继续共用。<br>方案：保留控件分派，抽出重复度量访问而不改变保存/恢复时点。<br>余证据：[] | runtime/DR05 |
| [cred::ui::theme::&lt;anonymous-namespace&gt;::RefreshOwned](../../../src/pipeline/L2-Common/L2_3-UiDpi.cpp)：73 | 保留领域分支 | 仅tooltip继承owner DPI，模态有独立WM_DPICHANGED；扩大到所有owned窗口会双缩放。<br>方案：保持这一窄枚举过滤，调用现有RefreshControl。<br>余证据：[] | runtime/DR05 |
| [cred::ui::locale::&lt;anonymous-namespace&gt;::Catalog](../../../src/pipeline/L2-Common/L2_3-UiLocale.cpp)：16 | 保留领域分支 | Catalog的静态初始化与返回引用生命周期明确；它不是动态配置加载器。<br>方案：共用底层严格JSON读取即可，保留目录级缓存和唯一性诊断。<br>余证据：[] | runtime/DR06 |
| [cred::ui::locale::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-UiLocale.cpp)：17 | 保留领域分支 | lambda是Catalog唯一静态初始化，不是重复加载函数，移除会破坏一次性缓存语义。<br>方案：作为owner内部实现保留，不记新的待合并函数。<br>余证据：[] | runtime/DR06 |
| [cred::ui::theme::DrawButton](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：214 | 可共享明确片段 | 颜色policy与GDI绘制分离可行，但high-contrast/primary/sidebar/danger分支必须显式保留。<br>方案：U10可抽局部Card/焦点描边和资源owner，不合并领域按钮态。<br>余证据：[] | runtime/DR03 |
| [cred::ui::folder::LayoutDetailChildren](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：240 | 可共享明确片段 | 轴范围计算可共享；SetScrollInfo后再取宽度和ChildLayout批量Apply不能重排。<br>方案：U06提取纯滚动范围/行geometry，保留detail重入标记及组折叠。<br>余证据：[] | runtime/DR07 |
| [cred::ui::folder::LayoutFolder](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderViewLayout.cpp)：27 | 统一设计需选择 | 各workspace工具项数量和history/scope政策嵌入布局，抽声明式区域能减少重复但需要确定领域布局描述接口。<br>方案：U06选择以adapter提供区域描述，或先只共享按钮行几何。<br>余证据：[] | runtime/DR07 |
| [createResponseHandler](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponse.mjs)：6 | 保留领域分支 | createResponseHandler工厂只捕获单请求上下文并返回回调，内部函数与owner不是重复两份。<br>方案：保留创建/响应处理边界，跨语言只共用状态测试。<br>余证据：[] | runtime/DR01 |
| [onUpstreamResponse](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponse.mjs)：7 | 保留领域分支 | 回压监听与EOF冲刷、destroy后不能end、成功审计在响应完成后，不能套C++ Sink false规则。<br>方案：保留Node异步处理；可以提取write/drain的小型Node helper。<br>余证据：[] | runtime/DR01 |
| [openUpstream](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayTransport.mjs)：9 | 保留领域分支 | 此函数只建立http/https或SOCKS连接并移交request，timeout/写body/error由Gateway入口负责。<br>方案：维持连接阶段和请求阶段两种owner，拒绝通用自动重试。<br>余证据：[] | runtime/DR01 |
| [cred::ui::ProxyRuntime::Summary](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：111 | 可共享明确片段 | Summary纯格式化优先unknown再busy，实例数由runtime决定，可供各视图直接复用。<br>方案：继续调用已有Summary；共享显示片段不重新派生owned/运行事实。<br>余证据：[] | runtime/DR08 |
| [cred::ui::AiAccessTray::Notify](../../../src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.cpp)：18 | 可共享明确片段 | Notify只有两种固定托盘模式的payload差异，shell调用已允许注入，没持有运行态。<br>方案：如需新增托盘，只参数化id/icon/message/文案的构造，不建业务继承树。<br>余证据：[] | runtime/DR08 |
| [cred::ui::&lt;anonymous-namespace&gt;::PaintModule](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：110 | 统一设计需选择 | 列表和detail可共用呈现，但账号与窗口是独立事实；通用runtime-view模型需显式两轴状态。<br>方案：U05明确配置状态与观察状态分离的展示模型，再复用公共列表和字段。<br>余证据：[] | runtime/DR08 |
| [Start-ManagedWorkspaceAccount](../../../src/pipeline/L3_6-Isolation/L4_6_3-ManagedWorkspace.ps1)：30 | 保留领域分支 | 凭据读取与SecureString转换后跨账号启动Host，Dispose只释放观测句柄；超时不能杀持登录令牌宿主。<br>方案：保留受管账号Start流程；PS I/O壳可与RT01协调但不能统一终止策略。<br>余证据：[] | runtime/DR09 |
| [&lt;anonymous-namespace&gt;::SameBinary](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：100 | 保留领域分支 | SameBinary先路径不区分大小写相等再逐字节比文件，目的是确认同实现，不是通用签名或可信文件判断。<br>方案：保留准确现行路径/内容规则，可只抽比较文件字节原语。<br>余证据：[] | runtime/DR09 |
| [&lt;anonymous-namespace&gt;::StartWindow](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：212 | 统一设计需选择 | 父进程环境短暂改写再restore不是线程局部操作；改显式环境块会改变并发可见性，需独立设计。<br>方案：RT03设计ChildEnvironment并测试继承/缺失/空值后再替换；账号和logon校验保留。<br>余证据：[] | runtime/DR09 |
| [&lt;anonymous-namespace&gt;::GrantQuery](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：257 | 可共享明确片段 | 局部descriptor/ACL/SID释放可共用owner，但调用者授予的进程/令牌权利集合不同。<br>方案：使用合适LocalFree owner，接口仍显式传rights，不扩大为统一全权ACL。<br>余证据：[] | runtime/DR09 |
| [&lt;anonymous-namespace&gt;::Host](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：271 | 保留领域分支 | Host负责安全pipe服务、逐次SID/profile/进程复验和6操作状态机；Broker的HMAC/run授权不能替代本登录身份。<br>方案：只抽pipe读写/Result/资源owner；保留CloseWindows确认和账号释放算法。<br>余证据：[] | runtime/DR09 |
| [&lt;anonymous-namespace&gt;::Client](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：359 | 保留领域分支 | Client的缺pipe分支必须检查旧LUID已释放；成功pipe还验证server SID/binary后才能信任结果。<br>方案：共用传输框架不能去掉身份检查或把ERROR_FILE_NOT_FOUND一律映射OFF。<br>余证据：[] | runtime/DR09 |
| [Install-WorkspaceRuntime](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1)：33 | 可共享明确片段 | 只增hash版本安装可分离，trusted ACL先验证、禁止覆盖和staging rename是现行前置/写入顺序。<br>方案：U08可共用版本文件安装原语，保留仅Start调用及ACL政策在上层。<br>余证据：[] | runtime/DR09 |
| [Read-WorkspaceContext](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1)：52 | 可共享明确片段 | Read仅构造Context并校验现存代码hash，没有安装；metadata加载和code版本事实可独立复用。<br>方案：抽只读Context事实，不让Status隐式写runtime或修复ACL。<br>余证据：[] | runtime/DR09 |
| [cred::ui::&lt;anonymous-namespace&gt;::LayoutApp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：130 | 可共享明确片段 | 两轴范围/clamp/viewport可抽纯geometry，实际page move、clip、两pass和重画依主窗顺序保留。<br>方案：U06以AxisLayout值对象计算，Win32副作用集中原主窗。<br>余证据：[] | runtime/DR07 |
| [cred::ui::&lt;anonymous-namespace&gt;::ScrollApp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：194 | 可共享明确片段 | ScrollApp仅把Win32请求转候选position，clamp在LayoutApp；可与其他scroll hosts共享请求算术。<br>方案：抽ScrollRequestToPosition时保留Px(32)、nTrackPos与页长参数。<br>余证据：[] | runtime/DR07 |
| [cred::ui::&lt;anonymous-namespace&gt;::RevealFocus](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：204 | 可共享明确片段 | RevealFocus先限定当前page子控件，再由导航宽/top计算dx/dy；越界算术可重用。<br>方案：抽ViewportScrollDelta，检查目标身份和调用LayoutApp仍归主窗。<br>余证据：[] | runtime/DR07 |
| [cred::ui::&lt;anonymous-namespace&gt;::WorkArea](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：479 | 保留领域分支 | WorkArea使用primary默认且忽略GetMonitorInfo失败，不能直接换成nearest+fallback布局helper。<br>方案：与其它monitor helper合并前先固定返回失败/默认monitor策略。<br>余证据：[] | runtime/DR07 |
| [cred::ui::&lt;anonymous-namespace&gt;::AccessibleStatus](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：149 | 可共享明确片段 | 状态文字变更检测、tooltip和MSAA共用安全格式化可以抽，文本buffer寿命保留WelcomeState。<br>方案：U05共享状态描述值，tooltip/COM仅由当前控件更新。<br>余证据：[] | runtime/DR03 |
| [cred::ui::&lt;anonymous-namespace&gt;::FeatureIcon](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：165 | 可共享明确片段 | kind图元选择与笔刷保存恢复可隔离，绘制不访问业务状态。<br>方案：U10只抽重复图元与GDI owner；原各feature图标形状保留。<br>余证据：[] | runtime/DR03 |
| [cred::ui::&lt;anonymous-namespace&gt;::PaintWelcome](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：187 | 保留领域分支 | 首页Paint仅绘制Measure结果和步骤/说明，无运行或配置动作，是特定页面的组合。<br>方案：保留组合，继续复用DrawCopy/Measure/字体等底层。<br>余证据：[] | runtime/DR03 |
| [cred::ui::&lt;anonymous-namespace&gt;::DrawWelcomeItem](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：219 | 可共享明确片段 | ODT类型和ID选择业务外观，图形资源/双语块/焦点绘制可复用，不能用普通button一覆盖。<br>方案：U10提取局部公共绘制片段，保留ID到语义外观映射。<br>余证据：[] | runtime/DR03 |
| [cred::ui::&lt;anonymous-namespace&gt;::Navigate](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：244 | 保留领域分支 | 完整Navigate同时处理目录验证、离开确认、页重建、history、source绑定与focus，非纯page切换。<br>方案：共用PageLayer现有owner，领域目录选择/确认分派保留。<br>余证据：[] | runtime/DR10 |
| [cred::prepare_desktop_references](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：141 | 可共享明确片段 | inspect与锁后inspect重复是有意复验；可共享唯一实体查找和required预检，不应删第二次检查。<br>方案：U03/U05提取只读解析结果，保留排序持锁、targets一致、部分created返回。<br>余证据：[] | runtime/DR11 |
| [cred::ui::&lt;anonymous-namespace&gt;::RefreshNavigation](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：363 | 可共享明确片段 | label/selection差异更新可共享，overview偏移与路径优先级是主窗领域规则。<br>方案：U05抽列表差异渲染，保留same_files决定top恢复。<br>余证据：[] | runtime/DR10 |
| [cred::ui::&lt;anonymous-namespace&gt;::RenderStatus](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：123 | 保留领域分支 | runtime实例和legacy单controller状态来源不同，Stop与Start门槛不同，不能压成一个布尔状态。<br>方案：共用只读行/状态渲染入口，不改变held ownership与pending_restart说明。<br>余证据：[] | runtime/DR08 |
| [cred::ui::&lt;anonymous-namespace&gt;::Defaults](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：207 | 保留领域分支 | Defaults只构造新草稿，唯一候选才自动赋值、缺引用新ID且路线AI覆盖是创建政策。<br>方案：继续共用候选查询，默认值政策保留领域；不回填旧记录。<br>余证据：[] | runtime/DR12 |
| [cred::&lt;anonymous-namespace&gt;::resolve](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：51 | 可共享明确片段 | 全夹id唯一、mappings和活动引用是可复用查询事实，read_secret分支与store冲突仍领域特定。<br>方案：U05复用唯一定位，但不要跨load返回借用row。<br>余证据：[] | runtime/DR11 |
| [cred::ui::&lt;anonymous-namespace&gt;::ProxyActions](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：203 | 保留领域分支 | 每动作有不同busy/确认/写入/观察门槛，返回同步闭包已有ContractActionBinding，不是可合并业务函数。<br>方案：只共享action binding构造壳；保存后pending_restart不自动启停。<br>余证据：[] | runtime/DR08 |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：150 | 可共享明确片段 | 属于prepare的inspect，锁前锁后同一规则复用已存在；公共唯一查找可下沉。<br>方案：与36同一查询结果类型，保留每次清空和targets重算，不能缓存allow。<br>余证据：[] | runtime/DR11 |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：261 | 保留领域分支 | 回调先路径/必填/只读复验再用指定账号覆盖绑定，最终SaveRow CAS；不能用UI控件readonly取代保存检查。<br>方案：共享字段验证片段；before复制与references借用保持同步对话寿命。<br>余证据：[] | runtime/DR12 |
| [cred::ui::folder::ToggleShow](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：306 | 保留领域分支 | 普通导航、SSH秘密揭示和布尔掩码三个分支具有不同审计和清理，不能用统一OpenField直接替换。<br>方案：仅复用安全取值/路径跳转底层。<br>余证据：[] | runtime/DR04, runtime/DR13 |
| [cred::ui::ShowDevelopmentWorkspace](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：176 | 可共享明确片段 | 受限manifest扫描与ShowIsolationSetup fallback可拆，筛选普通目录/非reparse/大小/同源是整体政策。<br>方案：抽只读manifest候选查询供多个页面；打开窗口及configure返回流程保留。<br>余证据：[] | runtime/DR12 |
| [cred::ui::&lt;anonymous-namespace&gt;::EnsureStore](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：64 | 可共享明确片段 | EnsureStore的CREATE_NEW小原语可复用，现存contract不覆盖/不修复与reload验证保留。<br>方案：U03复用缺失文件创建，错误映射在工作区域，不虚构整体事务。<br>余证据：[] | runtime/DR12 |
| [cred::ui::folder::CommandResource](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：218 | 可共享明确片段 | 多链接菜单选择、copy_only与ShellExecute已有清楚分支，可共用选择结果UI壳。<br>方案：U05共用Choice到动作包装，SSH只复制主机不执行shell。<br>余证据：[] | runtime/DR13 |
| [cred::&lt;anonymous-namespace&gt;::mappings](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：18 | 可共享明确片段 | 四映射名称的平面/唯一/保留/secret分类校验可共享类型事实，密码必须secret是桌面域约束。<br>方案：U02抽字段分类结果，桌面映射schema和具体失败继续由mappings决定。<br>余证据：[] | runtime/DR11 |
| [cred::ui::folder::CommandUndo](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：124 | 保留领域分支 | undo先显示字段清单并确认，真正修改交给锁内UndoLast，Git定位键含历史revision。<br>方案：保留Undo领域用例，确认UI可复用但不能旧行覆盖或撤销秘密。<br>余证据：[] | runtime/DR13 |
| [cred::ui::&lt;anonymous-namespace&gt;::EnsureCoreWorkspace](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：534 | 保留领域分支 | EnsureCoreWorkspace影响onboarding完成标记和首次创建，demo直接允许，与单纯目录校验不同。<br>方案：可共享只读ready判据，但RunGuide/ApplyGuide/RecordGuide顺序仍主窗拥有。<br>余证据：[] | runtime/DR10 |
| [cred::ui::&lt;anonymous-namespace&gt;::Pick](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：65 | 可共享明确片段 | 已有/新建目录路径选择的纯候选检测可以共用，取消note和旧current不写完成标记。<br>方案：U07抽选择/验证结果值，保留选择模式与说明。<br>余证据：[] | runtime/DR10 |
| [cred::ui::OnboardingNeedsGuide](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：120 | 保留领域分支 | 这是最多4096字节单行onboarding状态格式，不是普通JSON配置读取；未知内容必须返回需guide。<br>方案：保留严格完成判据，使用通用有界读取也不能放宽schema。<br>余证据：[] | runtime/DR10 |
| [cred::ui::&lt;anonymous-namespace&gt;::Delete](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：381 | 保留领域分支 | 删除applied配置须双状态确认关闭/注销；append墓碑不卸载真实账户或runtime。<br>方案：保留领域删除门槛，共用writer仅处理修订。<br>余证据：[] | runtime/DR12 |
| [cred::ui::&lt;anonymous-namespace&gt;::Control](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：155 | 保留领域分支 | runtime Stop基于已持实例不依赖当前valid，legacy Begin需valid和busy；两者同名操作不代表同一前置条件。<br>方案：保持两模式适配，公共timer/feedback壳可单独抽。<br>余证据：[] | runtime/DR08 |
| [cred::ui::&lt;anonymous-namespace&gt;::SaveRow](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：243 | 可共享明确片段 | reload/expected rev与共享append是清楚CAS边界，可重复使用统一配置save原语，但实体字段固定属于工作区。<br>方案：在完整错误矩阵后复用writer包装，不把saving当Apply。<br>余证据：[] | runtime/DR12 |
| [cred::ui::&lt;anonymous-namespace&gt;::Back](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：329 | 保留领域分支 | Back成功Navigate后才pop history，失败保留历史；提前CanLeave防重复确认。<br>方案：共用NavigationEntry值对象即可，不能把Back映射为无条件Navigate。<br>余证据：[] | runtime/DR10 |
| [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：47 | 可共享明确片段 | legacy确认回调只创建setup计划，统一文件writer已调用；绝对path校验和固定error可包装。<br>方案：共享计划写入口时保留id、路径和catch错误，不偷偷执行系统Apply。<br>余证据：[] | runtime/DR12 |
| [cred::ui::folder::CommandNetwork](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：201 | 保留领域分支 | 只读network展示仍禁止secret网络字段并要求has_network_info，不是普通url打开。<br>方案：复用ShowNetworkDialog保留字段权限检查。<br>余证据：[] | runtime/DR13 |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：224 | 保留领域分支 | 该lambda是ProxyActions的health分支，只读历史审计，不能证明当前授权有效。<br>方案：保留历史标签/unknown反馈，不用健康摘要替代grantCheck。<br>余证据：[] | runtime/DR08 |
| [cred::ui::&lt;anonymous-namespace&gt;::Choices](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：54 | 可共享明确片段 | Choices为模式到label列表的纯映射后更新ListBox，可共享列表填充而保留初始选中0和Select副作用。<br>方案：U05使用已有list填充/差异更新，但创建与普通选择项仍领域声明。<br>余证据：[] | runtime/DR10 |
| [cred::ui::&lt;anonymous-namespace&gt;::OpenCollection](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：317 | 保留领域分支 | OpenCollection只切换集合，保留同页面视口/焦点；成功Select之后才更新history，不同于新页面Navigate。<br>方案：保留导航专用方法，复用history entry构造。<br>余证据：[] | runtime/DR10 |
| [cred::ui::&lt;anonymous-namespace&gt;::PollFolder](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：464 | 保留领域分支 | Poll只在ReadTask完成后拿owned结果并Apply；失败恢复workspace_directory，不能把Take到empty当成功。<br>方案：保持主线程应用结果及选项回滚，后台只读层已有共用。<br>余证据：[] | runtime/DR10 |
| [cred::ui::folder::CommandAiHttpAccess](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：248 | 保留领域分支 | 限定可编辑ai-binding并发送稳定id的同步请求；不直接创建grant。<br>方案：保留领域限制，SendMessage对象不能存到异步消费者。<br>余证据：[] | runtime/DR13 |
| [cred::ui::&lt;anonymous-namespace&gt;::ProjectionSelection::~ProjectionSelection](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：51 | 统一设计需选择 | 析构会重建列表和滚动，有真实UI副作用；可设计通用selection guard，但必须确保同步范围且同名匹配政策。<br>方案：U05决定显式Restore调用或窄同步guard；不能把此guard跨页面销毁。<br>余证据：[] | runtime/DR14 |
| [cred::ui::&lt;anonymous-namespace&gt;::ShowTrayMenu](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：90 | 可共享明确片段 | 菜单建立/选取/销毁/延后WM_COMMAND流程两模式相同，条目内容与启用条件不同。<br>方案：可复用PopupMenu已有壳，保留菜单动作延迟至释放之后。<br>余证据：[] | runtime/DR10 |
| [cred::ui::&lt;anonymous-namespace&gt;::OpenFolder](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：452 | 保留领域分支 | worker只按值捕获credentials，界面标题在UI线程更新；ReadTask控制并发与取消，和外部进程控制不同。<br>方案：继续复用ReadTask，不引入窗口指针给worker。<br>余证据：[] | runtime/DR10 |
| [cred::ui::&lt;anonymous-namespace&gt;::ProjectionSelection::ProjectionSelection](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：48 | 统一设计需选择 | 构造与析构必须成对理解，它保存name/top而非稳定row key；泛化选择恢复接口应先明确key政策。<br>方案：与64同组决定selection guard接口，保留现在object_name最后匹配。<br>余证据：[] | runtime/DR14 |
| [cred::ui::folder::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：82 | 保留领域分支 | 这是CommandAdd同步writer适配，优先注入writer否则append_create，不是缺少公共保存实现。<br>方案：保留窄callback边界，不让公共层依赖HWND或把它放后台。<br>余证据：[] | runtime/DR13 |
| [cred::ui::folder::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：67 | 保留领域分支 | context.resolve对投影行重读file/id/rev/updated_ts，捕获state只在同步adapter调用内有效。<br>方案：继续复用ResolveCurrentRecord；任何异步化先改为owned选择快照。<br>余证据：[] | runtime/DR13 |
| [cred::ui::folder::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：113 | 保留领域分支 | 空lambda是submit_editor_draft的无附加校验占位，字段验证已在RecordDialog；它不是复制业务代码。<br>方案：保留或用既有默认参数简化，不新增空validator框架。<br>余证据：[] | runtime/DR13 |
| [cred::plan_ai_grants](../../../src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp)：117 | 保留领域分支 | 计划warnings逐绑定继续，结果仅draft grant；运行授权需可信now/请求且策略更严格，不能用plan结果放行。<br>方案：仅profile事实表/集合子集共用，保留规划、签发与每请求三阶段。<br>余证据：[] | runtime/DR15 |
| [cred::build_service_http_request](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：587 | 保留领域分支 | 它构造已受policy限制的请求值而不发送；方法/path/header/body/query先验证再注密，不能套宽松URL拼装。<br>方案：共享编码/词法原语，另列stream:null类型异常边界，不在复用中偷改错误。<br>余证据：[] | runtime/DR15 |
| [createAuthorizationStages](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)：10 | 保留领域分支 | 工厂返回每请求授权函数；identity/binding/placement/CLI grant次序、enforce_auth兼容分支与Broker可信来源不同。<br>方案：共同测试向量与事实解析可复用，正式授权入口保留。<br>余证据：[] | runtime/DR15 |
| [cred::ui::&lt;anonymous-namespace&gt;::ResolveReferences](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：125 | 统一设计需选择 | 所有relation分支已展开：via/through/BFS/array/project各有去重和原子空结果政策；通用图引擎需要保留明确策略。<br>方案：U05先设计只读RelationResolver策略接口和失败矩阵，保留secret/hidden标签保护。<br>余证据：[] | runtime/DR16 |
| [cred::evaluate_grants](../../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp)：201 | 保留领域分支 | 任一有效grant可allow而denial按当前/最近排序；近似诊断跨action不跨主体，仅诊断不可授权。<br>方案：保留最终授权算法，复用CheckConstraints/子集原语；不和计划/预览合并。<br>余证据：[] | runtime/DR15 |

## 2. 分支、失败与所有权矩阵

### events/EV01 ChangeBus代际分发

对应：[cred::ChangeBus::Dispatch](../../../src/pipeline/L1-Core/L1-Events.h)：38

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| Dispatch入场 | mutex下listeners弱引用及两个generation原子计数 | 删除过期弱引用，复制监听快照 | 锁只包容器复制；回调在锁外 | callback异常逐次吞掉 | 共享弱订阅与代际变化通知 | 不能把业务成功当通知已交付 |
| 每个监听器/种类 | listener.seen与当前generation | 先更新seen后callback | 回调中退订以use_count==1中止下一种类 | 异常不会回退seen，因此不是可靠重试队列 | 缓存刷新可重用当前总线 | 有写入确认/事务重试语义的事件不能替换为此总线 |

证据：[src/pipeline/L1-Core/L1-Events.h](../../../src/pipeline/L1-Core/L1-Events.h)：38 已展开完整函数体；cred::ChangeBus::Dispatch：ChangeBus代际分发；[src/pipeline/L2-Common/L2_3-AuditDialog.cpp](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：118 订阅Audit只设置pending；WM_DESTROY先退订；[src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：921 订阅Folder只置invalidated，真正读发生在UI计时器

### events/EV02 工作区功能注册表

对应：[cred::ui::AppFeatures](../../../src/pipeline/L2-Common/L2_3-AppActions.cpp)：12

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| 第一次AppFeatures | WorkspaceResource(workspace)逐行JSON | 解析id/page/command/core/home/collections并验证三组唯一键 | 函数static缓存所有结果 | 类型/范围/重复/数量非6抛异常 | FeatureForPage/Command与CreateAppActions共用同一表 | 解析表不是业务按钮执行或动态插件注册 |
| AppProc创建 | AppFeatures及LoadUserConfig | 构建菜单和页面 | 配置错误在WM_CREATE被catch并返回-1 | 不生成半有效功能表 | 共用目录入口 | 不得把配置解析失败降级成猜测功能 |

证据：[src/pipeline/L2-Common/L2_3-AppActions.cpp](../../../src/pipeline/L2-Common/L2_3-AppActions.cpp)：12 已展开完整函数体；cred::ui::AppFeatures：工作区功能注册表

### events/EV03 标签绘制子类

对应：[cred::ui::controls::&lt;anonymous-namespace&gt;::LabelProc](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：91

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| WM_PAINT/PRINTCLIENT | 当前font、样式、高度、父窗口颜色画刷 | 擦背景并按单行省略/多行换行绘字 | BeginPaint只在WM_PAINT成对EndPaint | 缺父画刷回退SurfaceBrush | theme文字和颜色底层已共用 | 不能统一为owner-draw按钮的点击状态绘制 |
| WM_NCDESTROY | 子类ID | RemoveWindowSubclass | 仅拆子类不delete父State | 其余消息DefSubclassProc | 可共用纯文本测量/画刷调用 | 不能拿窗口Proc替代子控件subclass协议 |

证据：[src/pipeline/L2-Common/L2_3-UiControls.cpp](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：91 已展开完整函数体；cred::ui::controls::&lt;anonymous-namespace&gt;::LabelProc：标签绘制子类

### events/EV04 共享模态宿主与草稿委派

对应：[cred::ui::&lt;anonymous-namespace&gt;::ModalStyleProc](../../../src/pipeline/L2-Common/L2_3-UiModal.cpp)：43；[cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-UiModal.cpp)：54；[cred::ui::RunModal](../../../src/pipeline/L2-Common/L2_3-UiModal.cpp)：136；[cred::ui::ResolveWorkspaceDraft](../../../src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp)：57

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| RunModal创建 | owner、class、proc、几何、dialog_messages、draft_owner | 注册类/监视器钳制/创建弹窗或嵌入子层/安装ModalStyleProc | ModalScroll在RunModal栈；ToolLayer在UI线程控制owner与焦点 | 注册/创建失败false；返回true仅运行过窗而非保存成功 | 类注册/消息泵/位置钳制/主题为现有公共层 | 业务State拥有者及save成功由调用方决定 |
| Host草稿关闭 | EN_CHANGE/CBN/LBN/LVN通知dirty；已登记class的save/cancel | resolving防重入，调用ResolveWorkspaceDraft，再SendMessage同步save | Dialog草稿owner禁用此路径，防双提示 | save后IsWindow还在即保存失败/拒绝离开 | 共享Yes=实际save结果、No=discard、Cancel=stay | 通知dirty不等于FieldDialog比较JSON草稿；不能互相强替 |
| WM_SIZE/DPICHANGED/滚动 | 逻辑内容尺寸、当前页scroll与嵌入panel | 两次有界布局；水平垂直滚动位置与焦点可见性 | resizing防显示滚动条造成同步重入 | 保留不支持滚动时的消息转发 | 滚动钳制和焦点可见性可共用 | 单行步长32px/轮72px与字段页28/84并不相同 |
| 消息泵退出与层收尾 | GetMessage结果、dialog存活、hidden child集合 | layer.Close、去嵌入属性、恢复子窗、重新投递WM_QUIT | ToolLayer析构仅重新启用原本启用的owner并恢复有效焦点 | WM_QUIT必须传外层；GetMessage错误不造业务成功 | 该协议应继续单一宿主实现 | 不可把循环退出解释为业务提交或自动终止工作任务 |

证据：[src/pipeline/L2-Common/L2_3-UiModal.cpp](../../../src/pipeline/L2-Common/L2_3-UiModal.cpp)：43 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::ModalStyleProc：共享模态宿主与草稿委派；[src/pipeline/L2-Common/L2_3-UiModal.cpp](../../../src/pipeline/L2-Common/L2_3-UiModal.cpp)：54 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;：共享模态宿主与草稿委派；[src/pipeline/L2-Common/L2_3-UiModal.cpp](../../../src/pipeline/L2-Common/L2_3-UiModal.cpp)：136 已展开完整函数体；cred::ui::RunModal：共享模态宿主与草稿委派；[src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp)：57 已展开完整函数体；cred::ui::ResolveWorkspaceDraft：共享模态宿主与草稿委派；[src/pipeline/L2-Common/L2_3-UiLayers.h](../../../src/pipeline/L2-Common/L2_3-UiLayers.h)：33 ToolLayer保存owner/focus/enabled，析构Close后恢复原启用态；PageLayer候选创建成功才替换旧页

### events/EV05 后台读取槽的交付与取消

对应：[cred::ui::ReadTask::Cancel](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：84；[cred::ui::ReadWorkers::End](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：24；[cred::ui::ReadTask::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：60

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| Start/worker读取 | 按值拥有read闭包、shared Mailbox、ReadWorkers计数 | Begin限制4；catch read异常为Err；写result/done后End | 线程detach，不捕获HWND/State；每槽Busy直到Take | 线程创建失败归还End；read异常被转换；result move/emplace在该catch外 | 文件读取可复用同一邮箱槽 | 不能把Cancel解释为终止线程或自动使Busy=false |
| Cancel/Take | 共享邮箱mutex | cancelled=true并reset result；done后Take释放UI槽 | worker仍持有mailbox可安全结束；Drain仅最终进程退出 | 取消后无成功结果；完成前仍Busy | 丢弃异步结果的生命周期公共层已成立 | 进程Start/Stop与文件读取取消不能统一为同一个取消策略 |
| 泛型异常边界 | 当前T=FolderLoad/FolderReadSnapshot/ProxyObservation/RequestAuditPage | 结果移动可能影响计数归还 | End无RAII，当前类型无自定义throwing move | 父代理MSVC探针已证明当前四种Result&lt;T&gt;为nothrow move；throwing T反例证明泛型不保证，不能扩展为任意T结论 | 可用nothrow约束或RAII worker票据独立设计 | 当前生产四种T移动路径无抛异常证据；未来扩展需nothrow约束或RAII End票据，不称当前崩溃 |

证据：[src/pipeline/L2-Common/L2_3-UiReadTask.h](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：84 已展开完整函数体；cred::ui::ReadTask::Cancel：后台读取槽的交付与取消；[src/pipeline/L2-Common/L2_3-UiReadTask.h](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：24 已展开完整函数体；cred::ui::ReadWorkers::End：后台读取槽的交付与取消；[src/pipeline/L2-Common/L2_3-UiReadTask.h](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：60 已展开完整函数体；cred::ui::ReadTask::&lt;lambda&gt;：后台读取槽的交付与取消；[src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：801 ReloadFolder闭包仅复制路径/source/project；PollReload失败保持旧视图；[src/pipeline/L2-Common/L2_3-AuditDialog.cpp](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：26 Refresh复制paths/filters/page；关闭只Cancel；[src/pipeline/L5-Workspace/L5-AppWindow.cpp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：454 OpenFolder复制credentials；PollFolder只在主UI计时器允许交互时收回；[tests/integration/reuse_move_traits_probe.cpp](../../../tests/integration/reuse_move_traits_probe.cpp)：6 父代理MSVC仅编译static_assert已通过：四个现有Result&lt;T&gt;为nothrow move，throwing-move T为反例；不证明全部并发异常安全

### events/EV06 契约动作分派

对应：[cred::ui::DispatchContractAction](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：33

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| DispatchContractAction | control匹配binding、contract.actions白名单command | 只执行首个非空execute且command已登记的回调 | 同步借用binding/State；不保存回调 | 找不到或空execute返回false；异常交调用层 | 现有公共分派为所有工具复用 | 是否确认/写入/何时关窗留callback，不能由dispatcher默认完成 |

证据：[src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：33 已展开完整函数体；cred::ui::DispatchContractAction：契约动作分派

### events/EV07 字段编辑器、分步导航与自身草稿

对应：[cred::ui::&lt;anonymous-namespace&gt;::FieldProc](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：428；[cred::ui::&lt;anonymous-namespace&gt;::ShowStep](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：354；[cred::ui::&lt;anonymous-namespace&gt;::FieldTabProc](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：265；[cred::ui::&lt;anonymous-namespace&gt;::StepError](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：334；[cred::ui::ShowFieldDialog](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：699

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| ShowFieldDialog/WM_CREATE | 字段描述、current快照、layout/source与可选guide | 复制draft/initial/source，创建控件和自定义tab子类 | FieldDialogState在ShowFieldDialog栈；子窗只借用 | 无效guide或只读guide拒绝；RunModal失败false | 单一字段控件/转换/布局已共用 | 布尔返回state.success而非RunModal是否运行 |
| StepError/ShowStep/Next/Back | 步骤field集合与required、candidate JSON | step.validate先于required；Next读草稿后单步校验，最终重验0..current；Back保存可读值并回退 | 返回/前进不写业务；ShowStep重置scroll并重建分组/焦点 | 步错误留本窗；之前步失败切回该步；校验不吞异常 | 共享分步壳和类型转换 | 不同领域step.validate、默认选项、最终save不得合并 |
| 类型切换/引用/重复字段 | ReadDraft、旧draft、type_view与references | 重排groups不清隐含值；显式选稳定ID；新增/移除字段先校验许可 | building抑制控件更新重入；source快照在模态期拥有 | 坏转换不提交；只读/必填限制不可绕过 | 字段匹配与引用查询继续单一实现 | 链接打开、秘密显示/复制带各自审计副作用，不能合成普通SetText |
| 保存/关闭 | ReadDraft结果、required、save_callback、confirm_dirty_close | 校验成功且callback无错才写result/success并Destroy；关闭比较initial | ModalDraftOwner::Dialog避免宿主重复确认；嵌套reference查看同ToolLayer | callback有错仅反馈不关；非最后步关闭专用放弃确认 | 可复用现有草稿所有者协议 | 关闭确认语义不同于Host按通知dirty；只读页不产生保存 |
| Tab/滚动 | 可见enabled字段/按钮、分组row_top、当前scroll | Tab按领域顺序导航并滚入视口；轮84/行28；DPI缩放位置 | FieldTabProc是控件子类，FieldProc是owner，销毁分别拆除 | 不可将DefSubclassProc协议当DefWindowProc | 可抽纯粹滚动目标计算 | Tab特殊组顺序与详情宿主26/78步长不相等 |

证据：[src/pipeline/L2-Common/L2_3-FieldDialog.cpp](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：428 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::FieldProc：字段编辑器、分步导航与自身草稿；[src/pipeline/L2-Common/L2_3-FieldDialog.cpp](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：354 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::ShowStep：字段编辑器、分步导航与自身草稿；[src/pipeline/L2-Common/L2_3-FieldDialog.cpp](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：265 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::FieldTabProc：字段编辑器、分步导航与自身草稿；[src/pipeline/L2-Common/L2_3-FieldDialog.cpp](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：334 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::StepError：字段编辑器、分步导航与自身草稿；[src/pipeline/L2-Common/L2_3-FieldDialog.cpp](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：699 已展开完整函数体；cred::ui::ShowFieldDialog：字段编辑器、分步导航与自身草稿；[src/pipeline/L2-Common/L2_3-FieldDialog.cpp](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：309 ReadDraft跳过非当前步骤/折叠advanced和readonly；未选enum删字段，不猜首选；[src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：74 Guided组装领域步骤后调用共享ShowFieldDialog；[src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：261 Edit调用ShowFieldDialog，save lambda由领域控制CAS和应用后只读

### events/EV08 审计窗口读取/筛选/退出

对应：[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：85

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| 创建/75ms计时器 | Audit事件订阅、paths/filters/page | 订阅只置pending；Refresh复制输入到ReadTask；Poll回收 | State在ShowRequestAuditDialog栈，后台不借用State | 繁忙合并pending；旧筛选结果被丢弃后重读 | 共享ReadTask/RecordList/RunModal | 不应把审计页计时器等同权限页60秒内存过期筛选 |
| 导出/关闭 | 已显示rendered页与导出目标快照 | 确认后save_request_audit_export保护源；关闭KillTimer、退订、Cancel | 取消只丢结果不join；导出仅元数据 | 导出不覆盖源及别名；错误留页 | 导出前确认/失败保留可抽用例协议 | 不可从尚在读的任务或未经清洗原始JSON导出 |

证据：[src/pipeline/L2-Common/L2_3-AuditDialog.cpp](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：85 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::Proc：审计窗口读取/筛选/退出

### events/EV09 历史还原窗口

对应：[cred::ui::&lt;anonymous-namespace&gt;::HistoryProc](../../../src/pipeline/L3_1-Credentials/L4_1_3-HistoryDialog.cpp)：25

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| 创建/选中 | file.all_rows及key；SelectedRecord返回原历史索引 | FileFieldValue构造历史表 | State栈借用file、期间父窗模态不可替换快照 | 无有效选择不写 | 现有RecordList与RunModal已共享 | 历史选择语义不等同当前快照列表 |
| Restore/close | 原始row/contract/folder | 明确确认→append_restore→PostMessage父reload→Destroy | 非自有State不delete；只清GWLP_USERDATA | append失败显示错误且保留选中窗 | 共享底层revision writer | 不可替换为AI binding保存或直接改旧JSONL |

证据：[src/pipeline/L3_1-Credentials/L4_1_3-HistoryDialog.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-HistoryDialog.cpp)：25 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::HistoryProc：历史还原窗口

### events/EV10 敏感原文只读窗口

对应：[cred::ui::&lt;anonymous-namespace&gt;::RawProc](../../../src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp)：24

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| 创建/尺寸 | State.text及sensitive/warning | 只读Edit显示明文；布局不改数据 | State栈拥有text，HWND借用 | 说明明确只清本地副本 | 可共享只读文字控件布局 | 显示明文不是普通metadata列表 |
| 任意确认键/close/destroy | 敏感标记和text实际size | Destroy后仅sensitive分支SecureZeroMemory自有text | 先清文字再解除指针；不delete栈State | 不保证系统/控件全部副本已清 | 可以复用明确owner清零scope | 不能用普通读窗Close替换以致遗漏擦除 |

证据：[src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp)：24 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::RawProc：敏感原文只读窗口

### events/EV11 授权范围草稿窗口

对应：[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：157

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| 创建/变化 | draft/ceiling/route、动作和操作选项 | checkbox和模型输入只改控件/预览文字 | 指针借用父state，模态同步 | 非法模型提示但不写事件 | 字段控件/列表读取可共享 | 动作/操作/模型三种子集不等于简单字符串相等 |
| ApplyScope/close | 当前勾选集合+模型 | 复制draft→grant_scope_subset→route scope→写回draft/accepted→Destroy | 更新只是父草稿，未签发磁盘grant | 有限models清空是放宽须拒绝；失败留窗 | 已有公共scope检验可复用 | 不能替代PermissionForms提交writer或RouteRequirement无授权元数据 |

证据：[src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：157 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::Proc：授权范围草稿窗口；[src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：128 ApplyScope先校验ceiling/route再写*draft；Close仅Destroy不改accepted

### events/EV12 授权主体导航窗口

对应：[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：18

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| 创建/选择 | 两个subject类型 | 默认未选禁用Continue；选0/1才启用 | State栈，只有确认才设置enum | 非法index拒绝，不沿用前选择 | 可共享显式selection控件 | 不是授予权限、保存配置或执行Git |
| IDOK/Cancel | 当前index | 确认写subject并Destroy；取消不改None | 调用者NewAuthorization随后清AI旧草稿 | 不默认猜主体 | 现有RunModal覆盖窗口壳 | 整个Proc不能替代有写入副作用的表单 |

证据：[src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：18 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::Proc：授权主体导航窗口

### events/EV13 权限主工具窗

对应：[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：592

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| 创建/60s计时器 | 绑定/授权存储、筛选和选中CAS快照 | Reload一次；计时器仅RenderGrants/Buttons不重读 | State栈；timer仅可交互且非DPI更新运行 | 选中过期移出组只提示，保留审阅快照 | 共用ContractActions与RecordList | 不能套审计页pending-read或runtime启动轮询 |
| 选择/范围/签发 | Candidate/Binding稳定关联、authority/epoch/issuer | 切候选清scope；Issue确认后revalidate_ai_permission→issue_reviewed_permission | 同步回调只借用state；不删除原授权历史 | expiry必须有效且续期延长；CAS/重验失败留窗 | 现有GrantUseCase共用确认后写入链 | 人类授权与AI绑定重验不同，不能合并成一键save |
| 缩限/撤销/补充资料 | 明确授权ID和模型上限 | 缩限确认后旧撤销+新签发；备注只写presentation；撤销追加事件 | 模型编辑cancel无写；完成Report刷新 | 有限模型不能清空扩大；原grant不可原地覆盖 | 低层锁/事件验证/追加已共用 | UI计时器、备注保存、grant写入三路分开 |
| WM_CLOSE/NCDESTROY | 借用state | Destroy；KillTimer与清GWLP | State和tips由调用栈收尾 | 不自动发revoke/stop | 主题默认来自RunModal | 关闭权限窗不能代表撤销权限 |

证据：[src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：592 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::Proc：权限主工具窗；[src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：367 IssueGrant确认之后才重验绑定和分区CAS；HumanGrant重新载入当前目录；[src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：477 NarrowModels保留过期时间并单独调用narrow_grant_models，不借用普通save

### events/EV14 人类授权与模型表单

对应：[cred::ui::&lt;anonymous-namespace&gt;::Accept](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：115；[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：174

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| 创建/列表与文字联动 | model_only、ceiling或人/设备/资源目录 | 同步checkbox/text时用syncing抑制重入；预览不写grant | State栈；load指针仅模态期有效 | 不能用未选首项代替显式有效目录对象 | 已有ContractField与duration公共模块 | 模式不同只共享字段/标签壳，不共用授权规则 |
| Accept | Tokens模型、选中合法索引、Expiry | model_only校验ceiling；human设置scope/time并validate_human_grant；submit无错后accepted | submit可能writer且借用父上下文 | 重复/越界/过期/提交错都留输入；permanent另确认 | 成功callback才关闭为可重用协议 | human不能套AI绑定，模型选择不等同写事件 |
| 关闭 | close/cancel | 仅Destroy | 没有文件写入的默认关闭 | 宿主可负责已登记dirty确认 | 可复用RunModal | 保存和取消返回必须看accepted，不看窗运行成功 |

证据：[src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：115 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::Accept：人类授权与模型表单；[src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：174 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::Proc：人类授权与模型表单

### events/EV15 路由需求元数据窗口

对应：[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：30

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| 创建/应用 | prefix/subject/run/node/credential/models | 从控件构造RouteRequirement；全空可清需求，非空须完整valid_route_requirement | 只提交State.draft和accepted | 半填拒绝提示；不读secret或token | 标量输入可共享控件 | 需求metadata不是实际授权通过 |
| 关闭 | state栈 | Cancel/Close仅Destroy | 无后台/计时器/自有对象删除 | 不自动保存旧draft | 共享ModalDraftOwner Host确认 | 不能复用模型scope审批的提交规则 |

证据：[src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：30 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::Proc：路由需求元数据窗口

### events/EV16 Git预览应用工具窗

对应：[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：103

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| 创建/初始action | file/id及action参数 | Read重载配置；PostMessage初始动作等待创建完成 | State栈；依赖回调只同步借用row | 不存在/远端设备报错，不展示secret | 共享ContractActions与RunModal | 初始Preview/Apply/Remove仍走显式确认用例 |
| 预览/安装/卸载 | 当前配置完整row、device、URL及现有helper | 预览Build；安装确认/冲突确认→install；卸载可清folder/key按URL | 每个build/apply/remove回调SameConfig重新读取 | 配置变化git_config_changed，不沿用旧审阅 | GitUseCase已被UI/CLI共用 | preview只读与external git write不能压成任意execute |
| close | close/cancel | Destroy清GWLP | 无自有后台worker；State栈收尾 | 取消用例不写配置 | 窗口定位/主题已共有 | 不可附加代理Stop或workspace注销 |

证据：[src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：103 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::Proc：Git预览应用工具窗；[src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：56 Dependencies每个实际阶段重查SameConfig；Install/Uninstall确认由GitUseCase调用

### events/EV17 偏好子页面

对应：[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：72

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| WM_CREATE | WorkspaceSession指针 | new State；创建列表和契约动作 | 这是页面自有heap State，非模态栈借用 | 解析/保存由UserConfig流程负责 | 可复用CreateWorkspacePage主题 | 和Route/Permission栈State不可用相同delete清理 |
| 选择/动作/NCDESTROY | 选中偏好key与session | 显示详情；分派SettingsActions；最终delete State清GWLP | 无轮询也不持有最终session | 配置保存冲突由回调返回 | 已有通用字段编辑器 | 不能把关页当所有偏好保存成功 |

证据：[src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：72 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::Proc：偏好子页面

### events/EV18 首次配置向导

对应：[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：75；[cred::ui::ShowInitializationGuide](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：139

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| Show/创建/选择 | 明确folder/choose回调与valid个人来源 | State栈；创建/选择/体验/跳过四路结果分开 | RunModal结束才返回GuideResult | 模板路径不能当个人目录；未选不猜 | 共享RunModal与picker | 入口导航不同于普通记录编辑，不直接授予账号权限 |
| Action/creation | progress/workspace/current | 步骤受progress钳制；最后CanCreateWorkspace+CreateCredentialFolder；既有目录路径与demo不同 | 不会在中间步骤写结果完成状态 | 创建失败重置progress并保留错误，不报告completed | 创建底层可复用已有seed流程 | 不可把选择既有目录/跳过/体验当完成创建 |
| close/ApplyGuide | result仅feature有效才应用 | Close返回默认；父级ApplyGuide准备RunWorkspaces后设置来源 | 向导自身不切主app会话 | Apply失败保持未完成记录 | 明确结果类型可共享导航协议 | 不能用bool accepted丢失demo/skipped/existing区分 |

证据：[src/pipeline/L5-Workspace/L5-InitializationGuide.cpp](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：75 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::Proc：首次配置向导；[src/pipeline/L5-Workspace/L5-InitializationGuide.cpp](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：139 已展开完整函数体；cred::ui::ShowInitializationGuide：首次配置向导

### events/EV19 ServiceAPI语法策略与输入编辑

对应：[cred::load_service_api](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：325；[cred::parse_service_api](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：538；[cred::ui::&lt;anonymous-namespace&gt;::ServiceApiProc](../../../src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp)：217；[cred::ui::&lt;anonymous-namespace&gt;::BuildServiceApi](../../../src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp)：133；[cred::ui::folder::CommandServiceApi](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：262

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| BuildServiceApi | endpoint索引与ContractField控件 | 只组api JSON，要求正整数/方法/路径，默认private=false | 临时api失败可能部分构造，调用者不能当成功 | 转换/必填错返回false+error | 字段类型转换已共享 | 不是完整URL/认证/headers策略验证器 |
| load/parse_service_api | service active、唯一endpoint、HTTPS host/path及auth | load输出策略，限制methods/path/headers，预算钳到1MiB/16MiB/300s；parse包装临时单行folder | 返回policy拥有值；load不写磁盘且不请求网络 | 缺服务/endpoint/私网/非法认证各保留code；部分value类型错误可能抛 | parse已委托load，UI不应再建第二套安全validator | policy解析与控件组装上下游，不应直接相互替换 |
| ServiceApiProc Validate/Save | candidate=service副本+api | 两者共用parse_service_api；Validate只提示；Save callback无错才result/success/Destroy | State借用current；CommandServiceApi复制当前row与预期rev | UpsertService失败留窗；cancel不写 | 校验可直接复用已有parser | 固定安全默认与原有效配置编辑的差异需显式保留 |
| 创建/close | 旧api或安全默认与HTTPS endpoints | 应用Preset不写；无endpoint禁Save/Preset；Close只Destroy | RunModal Host可处理dirty；不自动发网络 | 不吞领域校验错误 | 模态壳/字段控件共有 | 不能把参数变化当保存或API连通成功 |

证据：[src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：325 已展开完整函数体；cred::load_service_api：ServiceAPI语法策略与输入编辑；[src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：538 已展开完整函数体；cred::parse_service_api：ServiceAPI语法策略与输入编辑；[src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp)：217 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::ServiceApiProc：ServiceAPI语法策略与输入编辑；[src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp)：133 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::BuildServiceApi：ServiceAPI语法策略与输入编辑；[src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：262 已展开完整函数体；cred::ui::folder::CommandServiceApi：ServiceAPI语法策略与输入编辑；[src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：262 CommandServiceApi把expected_rev及backup传UpsertService；编辑成功后按file/key重载

### events/EV20 网络只读概览工具

对应：[cred::ui::&lt;anonymous-namespace&gt;::NetworkProc](../../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp)：164；[cred::ui::ShowNetworkDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp)：365

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| Show/创建/筛选 | row的network_endpoints/overview快照 | 建立Hostname/domains/list/filter；NetworkPopulate不写来源 | State在ShowNetworkDialog栈；非所有者不能释放row外对象 | invalid selection只禁用动作 | RecordList/RunModal/picker共有 | endpoint字段及搜索语义不是历史修订 |
| 复制/打开/关闭 | 所选endpoint与安全URL | 复制经clipboard工具；Open经NetworkOpen；展开只布局 | 关闭仅清GWLP，非secret buffer清零窗口 | URL动作必须保留SafeSshHost/web检查 | 复制写剪贴板属于明确动作 | 不可换为raw文本显示以致忽略允许的open/metadata |

证据：[src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp)：164 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::NetworkProc：网络只读概览工具；[src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp)：365 已展开完整函数体；cred::ui::ShowNetworkDialog：网络只读概览工具

### events/EV21 单事件与双事件授权交易

对应：[cred::&lt;anonymous-namespace&gt;::WriteGrantEvent](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：262；[cred::narrow_grant_models](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：440

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| WriteGrantEvent | grants路径、options tail CAS、issue或revoke | 锁→读原字节/store→CAS→construct one event→candidate重载和事件验证→Finish | 锁包完整读校验提交；temporary candidate不代表正式写入 | 缺失revoke拒绝；重复/已撤销冲突；schema和usage保留码 | ReadRaw/BuildCandidate/ValidateCandidate/Finish已共有 | 单事件语义不等于模型收窄双事件交易 |
| narrow_grant_models | 模型非空/范围、旧授权和新的两个ID | 目录WritePartition或单file锁；检查有效/AI敏感action；revoke+issue构造后一次Finish | 旧过期和未来not_before保留；双事件不可拆两次commit | 不把清空扩大、不延续高权限AI grant；检查替代ID | 可以共享事务资源壳，但事件验证和准备仍领域 | 不可以调用两次WriteGrantEvent导致半完成；错误及CAS范围不改 |

证据：[src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：262 已展开完整函数体；cred::&lt;anonymous-namespace&gt;::WriteGrantEvent：单事件与双事件授权交易；[src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：440 已展开完整函数体；cred::narrow_grant_models：单事件与双事件授权交易

### events/EV22 代理运行意图与串行轮询

对应：[cred::ui::ProxyRuntime::Tick](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：83；[cred::ui::ProxyRuntime::StartSelected](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：58；[cred::ui::ProxyRuntime::ConfigureStartup](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：77

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| StartSelected | Selected实例known/running/busy/start_requested | 未知先Status再标start_requested；known才Start | 按配置独立实例；不等同全部代理启动 | 无实例config_required，worker_busy不猜stopped | 纯ProxyState与controller已分层 | 和Workspace账号ON/窗口ON双状态不能互换 |
| ConfigureStartup/Tick | startup_requested/close/start/stop意图和三任务Busy | 先收观察、再序列化startup→close→start→周期command | 关闭中等待已派发启动完成，再停止owned实例 | 未知状态启动失败给notice；不对外部未owned代理停机 | 可抽显式队列状态原语 | 新公共层必须保存当前派发顺序和不自动无限重试 |

证据：[src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：83 已展开完整函数体；cred::ui::ProxyRuntime::Tick：代理运行意图与串行轮询；[src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：58 已展开完整函数体；cred::ui::ProxyRuntime::StartSelected：代理运行意图与串行轮询；[src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：77 已展开完整函数体；cred::ui::ProxyRuntime::ConfigureStartup：代理运行意图与串行轮询；[src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：43 Begin先proxy_command_allowed，状态已begin；失败reject；成功仅标dispatched不假定运行；[src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp)：45 Gateway析构/20秒超时可Terminate控制脚本；Workspace控制器仅解除观察且Apply不限时

### events/EV23 代理工具窗与配置保存

对应：[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：239；[cred::ui::SaveGatewayWorkspaceRecord](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：123

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| GatewayProc创建/100ms轮询 | runtime是否提供、controller Busy | runtime模式RenderStatus，独立模式Poll；contract action通用分派 | State栈借用runtime/controller，NCDESTROY仅KillTimer/clear | Busy时拒绝普通Close和编辑；不delete会话runtime | 共享RunModal和ContractActions | 权限窗时间过滤与此实际运行状态轮询不同 |
| 配置保存 | id、validate_gateway_config、原行CAS | save_config_record成功后仅标running实例pending_restart | 保存与启停分开；不会自动重启 | 失败返回error，调用者保留草稿 | 已共享持锁配置writer | 不能用普通bool save遗漏pending_restart、one_proxy_per_file |

证据：[src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：239 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::Proc：代理工具窗与配置保存；[src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：123 已展开完整函数体；cred::ui::SaveGatewayWorkspaceRecord：代理工具窗与配置保存

### events/EV24 开发空间旧工具与原生页面

对应：[cred::ui::&lt;anonymous-namespace&gt;::BeginDevelopment](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：106；[cred::ui::&lt;anonymous-namespace&gt;::DevelopmentProc](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：121；[cred::ui::&lt;anonymous-namespace&gt;::OperationDone](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：334；[cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：421

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| DevelopmentProc/BeginDevelopment | 选中manifest、setup、controller result | setup启动Plan后允许Apply；runtime根据能力Start/Close；轮询完成后3秒再读 | 旧工具State栈，关闭只KillTimer；不等脚本 | manifest不存在/重解析设置unknown；busy禁止第二工作 | Controller已有统一入口 | 和代理Busy阻止关窗不同：此工具关闭可以解除观察 |
| ModuleProc/OperationDone | selected/operation_id/plan_id/plan_rev、双状态 | 结果选择漂移丢弃非Apply；Apply回定位原对象；Plan成功记rev；Apply成功SaveRow收据 | 页面State heap自有，WM_DESTROY delete；Apply运行时kWorkspaceLeave拒绝离开 | 异常/非0/错code不能标applied；保存收据失败保留issue | 共用Result解释/字段控件可复用 | Plan/Apply/Account/Window是不同副作用和确认边界，不能合成start/stop |
| 账号→窗口及结束 | 账号signed_in、manifest合法、start_window_after_account | 仅AccountStart成功后再发WindowStart；AccountStop前列受影响窗口确认 | 页面销毁不杀外部工作；controller析构只CloseHandle | 未确认能力或manifest拒绝，unknown不当OFF | 可以共享显式意图序列器概念 | 不能套ProxyRuntime自动StopOnExit；system Apply不可被超时Terminate |

证据：[src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：106 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::BeginDevelopment：开发空间旧工具与原生页面；[src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：121 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::DevelopmentProc：开发空间旧工具与原生页面；[src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：334 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::OperationDone：开发空间旧工具与原生页面；[src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：421 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::Proc：开发空间旧工具与原生页面

### events/EV25 主应用会话装配及入口

对应：[cred::ui::&lt;anonymous-namespace&gt;::AppProc](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：549；[cred::ui::&lt;anonymous-namespace&gt;::ApplyGuide](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：490；[cred::ui::&lt;anonymous-namespace&gt;::RunGuide](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：512；[cred::ui::&lt;anonymous-namespace&gt;::SyncRuntime](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：99；[cred::ui::&lt;anonymous-namespace&gt;::OpenFeatureTool](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：344

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| 创建/首次向导 | AppFeatures/UserConfig/启动来源 | new AppState、注册对外借用props、菜单/页面/75mstimer；ApplyGuide先准备目录再切来源 | 配置异常delete并WM_CREATE=-1；最终NCDESTROY去props/delete | 失败保留来源/未完成；demo/existing/skip不同 | 目录准备和功能描述已有单一来源 | 不能以初始化成功代表账号/ACL/provider验收 |
| 导航/引用/粘贴/动作 | CanLeave:owner启用、ToolLayer深度、页面kWorkspaceLeave及剪贴板清理 | 同步复制跨窗request，限定reference可跨到已选凭证源；OpenTool按领域ID调用 | PostMessage只传值命令，含指针request用SendMessage同步借用 | 不允许跳到未授权来源；编辑运行时拒绝离开 | 可共享边界request/adapter | 主窗是长期会话所有者，不可替换普通modal Proc |
| 计时器/SyncRuntime | runtime、folder_read、托盘/management_open | 即使owner禁用也Tick runtime；仅可交互时Dispatch/PollFolder；notice推迟导航 | 无UI时仍RetainHost；托盘失败回滚新启动而不停止先前实例 | failed async保留旧视图；未知不是stopped | 共有观察结果与通知队列概念 | 页面轮询频率和宿主存活条件不共用单窗销毁策略 |
| WM_CLOSE/DESTROY/NCDESTROY | 页面离开检查、clipboard、stop_on_exit配置 | CloseManagement先取消观察/请求按策略关代理并隐藏；SyncRuntime决定真Destroy；Destroy发Quit；NCDESTROY delete | WM_CLOSE不必立即进程退出；要等待自有worker最终Drain | 拒绝离开/清剪贴板失败不收尾；不能强杀外部 | 宿主生命周期可独立显式接口 | 不把所有子窗Close都映成PostQuitMessage或注销账号 |

证据：[src/pipeline/L5-Workspace/L5-AppWindow.cpp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：549 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::AppProc：主应用会话装配及入口；[src/pipeline/L5-Workspace/L5-AppWindow.cpp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：490 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::ApplyGuide：主应用会话装配及入口；[src/pipeline/L5-Workspace/L5-AppWindow.cpp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：512 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::RunGuide：主应用会话装配及入口；[src/pipeline/L5-Workspace/L5-AppWindow.cpp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：99 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::SyncRuntime：主应用会话装配及入口；[src/pipeline/L5-Workspace/L5-AppWindow.cpp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：344 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::OpenFeatureTool：主应用会话装配及入口；[src/pipeline/L5-Workspace/L5-AppWindow.cpp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：314 CanLeave同时检查ToolLayer和kWorkspaceLeave，防系统Apply中导航；[src/pipeline/L5-Workspace/L5-AppWindow.cpp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：442 CloseManagement先Cancel读槽再runtime.CloseManagement，只隐藏；SyncRuntime判断是否终止宿主

### events/EV26 首页自绘与控件子类

对应：[cred::ui::&lt;anonymous-namespace&gt;::WelcomeProc](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：293；[cred::ui::&lt;anonymous-namespace&gt;::WelcomeButtonProc](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：279

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| WelcomeProc创建/refresh | AppFeature描述/运行事实 | new WelcomeState；按钮分派；事实变更才更新toggle文本、可用和失效区域 | 页面State heap；NCDESTROY delete | pending禁重复点击；点击不假定启停成功 | 主题/feature表/按钮绘制已共有 | WelcomeButtonProc是子类，不拥有WelcomeState |
| 按钮Tab/Return/页面命令 | 兄弟按钮ID、Shift、enabled/visible | 局部相邻Tab和Return BM_CLICK；页面PostMessage父命令 | 子类NCDESTROY只RemoveWindowSubclass；parentproc负责状态 | 禁用不能激活；不同消息返回DefSubclass/DefWindow | 仅通用可访问键盘hook可独立抽取 | 不能把控件子类和owner Proc整函数合并 |

证据：[src/pipeline/L5-Workspace/L5-WelcomeUi.cpp](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：293 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::WelcomeProc：首页自绘与控件子类；[src/pipeline/L5-Workspace/L5-WelcomeUi.cpp](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：279 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::WelcomeButtonProc：首页自绘与控件子类

### events/EV27 共享FolderView及详情宿主

对应：[cred::ui::folder::DetailHostProc](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：310；[cred::ui::folder::FolderProc](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：866

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| FolderProc创建/后台刷新 | 自有FolderViewState、adapter/source、事件订阅 | CreateControls；订阅仅置invalidated；75ms取read结果，3号计时器quiet reload | reload闭包拥有路径和project，不持有State/窗口 | 失败保留旧load；相同snapshot避免重建 | 后台ReadTask/RecordList/WorkspaceAdapter已共用 | 主表不能重建一套授权/Git/代理领域读写 |
| 详情滚动和命令转发 | detail_scroll、内容范围、展开分组 | DetailHostProc只布局/scroll/转发WM_COMMAND给父；父分派复制/显示/打开 | 详情宿主借用FolderViewState，不拥有其销毁 | 只处理几何；不能把转发当业务验证 | 可共享纯scroll目标计算 | 详情步26/78与字段编辑28/84以及Modal32/72须参数化 |
| 业务动作/close | Stable record/key、selected row、Busy、readonly | 编辑/删除/历史走领域命令；Git/Proxy转主窗显式消息；修改完成按file/key重载 | WM_DESTROY先ClearClipboard、KillTimer、退订、Cancel，再分离/销毁imageList并delete State | 异步Busy屏蔽部分变更；不能将旧索引用于新snapshot | 可以提取显式资源owner与取消顺序 | 不要把此自有heap状态清理套到栈借用模态State |

证据：[src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：310 已展开完整函数体；cred::ui::folder::DetailHostProc：共享FolderView及详情宿主；[src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：866 已展开完整函数体；cred::ui::folder::FolderProc：共享FolderView及详情宿主；[src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：801 后台闭包不捕获State；PollReload在UI线程接收并按稳定key恢复

### events/EV28 AI HTTP绑定选择器

对应：[cred::ui::&lt;anonymous-namespace&gt;::AiHttpProc](../../../src/pipeline/L3_2-Permissions/L4_2_3-AiHttpDialog.cpp)：101

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| 创建/选择 | active credential候选、api_configured与narrow_warning | 建立metadata列表；保存按钮无候选禁用 | State模态栈，指向load中行仅在同步Show调用期 | 初始preferred只决定显式候选选择，不等同权限授予 | 列表/标签/控件层可复用 | 绑定选择与授权签发/历史还原不是同操作 |
| Save/Cancel | 当前有效row索引 | 先确认无API/范围收窄提示，再save_callback(credentialId)，无错才success/Destroy | callback可能append_update且重载父load，选中credential复制为string后不再用行指针 | 回调有错保留窗口；cancel不写 | 同步成功callback关闭协议可共用 | 实际增加http.request关联不代表已签发grant，不能抽成自动授权 |

证据：[src/pipeline/L3_2-Permissions/L4_2_3-AiHttpDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-AiHttpDialog.cpp)：101 已展开完整函数体；cred::ui::&lt;anonymous-namespace&gt;::AiHttpProc：AI HTTP绑定选择器；[src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：533 HttpBinding回调使用AddAiHttpPermission和append_update；未调用issue_grant

### data/DD01 进程入口、选项与计划导出

对应：[main](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：1032；[&lt;anonymous-namespace&gt;::parse_options](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：133；[&lt;anonymous-namespace&gt;::command_ai_plan](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：820；[wWinMain](../../../src/pipeline/L0-Pre/L0-Gui.cpp)：41

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| CLI空参数/help/version | 宽字符argv转UTF8；不执行shell文本 | 仅控制台文字；空参数exit1/help0/version0 | CommandLineToArgvW成功后LocalFree | argv失败落空参数；未知命令exit1 | 编码转换已有Platform | 不能复用GUI启动顺序或自动执行计划 |
| CLI长选项 | --终止、--name=value、已知flag、repo多次保序 | Options的values/flags/repos/positional | 结果值对象由main同步借用 | --name=继续后值分支；不强行作为空串 | 可复用既有Options值对象 | 重复repo与普通键覆盖语义不同 |
| ai-plan | 显式folder、authority、时间及plan_ai_grants结果 | 仅将planned_grants写出目标JSONL，再输出摘要 | 计划结果在命令作用域拥有；write_text_atomic完成才报告 | 参数错误2；计划/写失败1 | 计划入口及原子文本writer已经共用 | 导出计划不是签发/应用授权 |
| GUI启动/退出 | DPI→STA COM→路径上下文→startup policy | 日志初始化、窗口装配；退出Drain→ShutdownLog→CoUninitialize | COM成功才配对卸载；worker先于日志结束 | 禁用auto_start立即正常退出 | 路径/日志原语已有共用 | UI消息循环和CLI分派不能合成单入口 |

证据：[src/pipeline/L0-Pre/L0-Cli.cpp](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：1032 已完整读取 main；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L0-Pre/L0-Cli.cpp](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：133 已完整读取 &lt;anonymous-namespace&gt;::parse_options；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L0-Pre/L0-Cli.cpp](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：820 已完整读取 &lt;anonymous-namespace&gt;::command_ai_plan；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L0-Pre/L0-Gui.cpp](../../../src/pipeline/L0-Pre/L0-Gui.cpp)：41 已完整读取 wWinMain；下列矩阵包含其实际触发/状态分支。

### data/DD02 秘密输入及凭证解析

对应：[&lt;anonymous-namespace&gt;::read_secret_source](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：570；[cred::resolve_auth](../../../src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.cpp)：33；[cred::resolve_credential_secret](../../../src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.cpp)：98

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| secret-file或stdin | 要求且仅一个来源；文件不能位于凭证夹内 | 拥有secret字符串，去BOM/尾CRLF并限制64KiB | 调用者负责秘密清零；不在诊断打印原值 | 空、内嵌换行/NUL、过长拒绝；非法内容分支清空 | 字节读取与来源策略可分层 | 不能和普通配置读取共享默认去BOM/尾行规则 |
| resolve_auth | 按映射的host/username和secret或ssh字段；唯一当前记录 | 成功构造AuthBinding值对象 | 快照内row指针只同步借用 | 缺映射/歧义/非active/缺字段分别诊断 | 唯一扫描可用find_unique_row | auth允许SSH而secret解析要求secret_field |
| resolve_credential_secret | 同key或单key字段匹配、active、allow_empty_secret | 返回rev/id/kind/service_id与secret | 复制secret到结果，后续Broker作用域清零 | 多命中拒绝，空secret可按参数容许 | 唯一定位原语可共享 | 允许空secret给auth=none，不等于允许未授权读取 |

证据：[src/pipeline/L0-Pre/L0-Cli.cpp](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：570 已完整读取 &lt;anonymous-namespace&gt;::read_secret_source；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.cpp)：33 已完整读取 cred::resolve_auth；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.cpp)：98 已完整读取 cred::resolve_credential_secret；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：374 Execute解析凭证后立即建立引用清零器，再验证资源/请求。

### data/DD03 正式授权请求与约束

对应：[cred::&lt;anonymous-namespace&gt;::CheckConstraints](../../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp)：152；[cred::&lt;anonymous-namespace&gt;::ValidateRequest](../../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp)：55

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| 请求合法性 | authority/subject/run/node/resource/action/可信now | 仅输出解析时间和固定usage原因 | 纯值函数，无窗口/文件写 | AI必须run/node；node长度100；禁通配符和重复metadata字段 | 词法/集合查询原语 | 请求完整性不与UI候选就绪混同 |
| 约束判定 | event.constraints与request具体action | Denial保留grant/event及级别 | 每个候选独立，不缓存allow | read_metadata须非空子集；proxy/use须operation；模型有限时不能缺；rev须相等 | 子集表达式可共享 | 不同action的必需字段与优先级保留 |
| evaluate调用顺序 | store→ValidateRequest→身份/时效/epoch→policy→constraints | 返回第一个可用allow，否则选当前优先/较新诊断 | 仅正式执行判定消费；不会改变grant库 | 坏store不视为空库；过期/撤销优先级不削弱 | 现有L1纯判定为共用入口 | 不能用GUI展示状态替换正式授权 |

证据：[src/pipeline/L1-Core/L1-GrantEvaluation.cpp](../../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp)：152 已完整读取 cred::&lt;anonymous-namespace&gt;::CheckConstraints；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L1-Core/L1-GrantEvaluation.cpp](../../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp)：55 已完整读取 cred::&lt;anonymous-namespace&gt;::ValidateRequest；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L1-Core/L1-GrantEvaluation.cpp](../../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp)：201 evaluate_grants完整读取，确认时效/epoch检查在CheckConstraints前。

### data/DD04 审计导出与文件身份

对应：[cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：159；[cred::ui::&lt;anonymous-namespace&gt;::ExportPage](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：62

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| 选择导出 | 非busy且有有效非空页面；PickDataFile | 仅经用户确认后调用save_request_audit_export | 页面渲染快照被同步借用 | 用户取消无写入；目标不可读/过大拒绝 | 文件选择器/快照原语可复用 | 只导当前脱敏页面，不读取完整原审计 |
| 源保护与目标CAS | 源句柄锁住替换；volume/index三元文件身份 | 持目标写锁重读原字节；备份后原子写 | SourceHandles析构逐个CloseHandle | 身份不可确认视保护；别名/硬链接拒绝；目标变化冲突 | 文件身份比较可提取为值谓词 | 不能只比较规范路径或只检查一次 |

证据：[src/pipeline/L2-Common/L2_1-AuditView.cpp](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：159 已完整读取 cred::&lt;lambda&gt;；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L2-Common/L2_3-AuditDialog.cpp](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：62 已完整读取 cred::ui::&lt;anonymous-namespace&gt;::ExportPage；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L2-Common/L2_1-AuditView.cpp](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：130 读save_request_audit_export全体，确认双重protected_target与目标锁内字节比较。

### data/DD05 元数据撤销与备份

对应：[cred::EditCommands::Remember](../../../src/pipeline/L2-Common/L2_1-EditCommands.cpp)：33；[cred::EditCommands::UndoLast](../../../src/pipeline/L2-Common/L2_1-EditCommands.cpp)：49；[cred::&lt;anonymous-namespace&gt;::BackupFile](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：167

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| Remember成功编辑 | 仅name/note/tags/category且非secret/read_only/key等 | 记录前后revision与字段名，最多20项 | 记录不含秘密值；history拥有UndoEntry | 不安全key不入history | 领域无关有限history容器可复用 | 安全字段白名单和rev关联留领域 |
| UndoLast | 目标锁→重载→比较契约字段→最新rev→唯一历史rev | 以最新对象为底仅恢复记录字段；append后pop/rebase | 锁覆盖校验和追加；指针指向持有的load | 任何失败不pop；秘密和安全字段不回退 | 复用writer与唯一查找 | 不能直接写整份旧快照/通用回滚 |
| BackupFile启用 | source存在且enabled，时间/PID/tag命名 | 创建sibling快照目录并copy_file | 独立文件副本非业务事务 | 目录/copy失败阻止调用者；不改原文件 | 备份名和文件复制可共用 | 不能替代单文件写前CAS备份规则 |

证据：[src/pipeline/L2-Common/L2_1-EditCommands.cpp](../../../src/pipeline/L2-Common/L2_1-EditCommands.cpp)：33 已完整读取 cred::EditCommands::Remember；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L2-Common/L2_1-EditCommands.cpp](../../../src/pipeline/L2-Common/L2_1-EditCommands.cpp)：49 已完整读取 cred::EditCommands::UndoLast；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：167 已完整读取 cred::&lt;anonymous-namespace&gt;::BackupFile；下列矩阵包含其实际触发/状态分支。

### data/DD06 JSONL消费政策与授权事件聚合

对应：[cred::&lt;anonymous-namespace&gt;::load_contracts](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：409；[cred::&lt;anonymous-namespace&gt;::max_rev_for_key](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：664；[cred::&lt;anonymous-namespace&gt;::BuildGrants](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：414；[cred::load_grants](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：548；[cred::grant_files](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：622；[cred::load_grant_directory](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：660；[snapshotFor](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs)：11；[collections](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs)：38；[load](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs)：65

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| 普通契约/最大rev扫描 | JsonlReader统一BOM/行号；契约去重或逐行key | 契约vector或max_rev/found输出 | 调用者持锁时扫描writer目标 | 契约缺失/空/重复；max_rev非对象拒绝，文件确缺失视空 | 共同读行器已经复用 | 普通契约和writer扫描错误映射不同；不能用坏行跳过替换 |
| 授权单文件 | 普通文件→JSONWhitespace→ParseEvent→BuildGrants | 事件count和物理尾event_id | 临时事件引用在BuildGrants内复制成值 | 未知/坏结构、重复ID、多issue/revoke、prev/immutable/time不符拒绝 | parse_event与链聚合已有独立入口 | 事件链不等于普通最高rev投影 |
| 授权目录 | 只普通*.jsonl，canonical设备分区名 | 每分区载入，跨文件grant/event去重与归属校验 | 目录没有伪造全局物理尾 | 非法分区/软链/重复跨文件失败 | 枚举低层可共享 | CAS必须目标分区尾而不是聚合目录尾 |
| Node快照/collections/load | lstat/realpath、inode/size/纳秒stamp、契约wildcard | Map缓存并按rev最高保留row；strict需全snapshot valid | 缓存按文件；不提供全目录原子事务 | 跨集合同id含删除/停用也拒绝；load异常null | 可统一跨语言测试向量 | Node宽松历史投影与C++严格事件解析不能同函数替代 |

证据：[src/pipeline/L2-Common/L2_1-FolderModel.cpp](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：409 已完整读取 cred::&lt;anonymous-namespace&gt;::load_contracts；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L2-Common/L2_1-FolderModel.cpp](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：664 已完整读取 cred::&lt;anonymous-namespace&gt;::max_rev_for_key；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：414 已完整读取 cred::&lt;anonymous-namespace&gt;::BuildGrants；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：548 已完整读取 cred::load_grants；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：622 已完整读取 cred::grant_files；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：660 已完整读取 cred::load_grant_directory；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs)：11 已完整读取 snapshotFor；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs)：38 已完整读取 collections；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs)：65 已完整读取 load；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L2-Common/L2_1-JsonlReader.cpp](../../../src/pipeline/L2-Common/L2_1-JsonlReader.cpp)：7 Next完整读取，坏JSON为discarded，消费者另行决定失败；本身不校验业务schema。；[src/pipeline/L2-Common/L2_1-FolderModel.cpp](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：841 append_revision_unlocked先扫描max_rev，update/delete要求当前rev；restore政策不同。

### data/DD07 字段分组、编号与折叠

对应：[cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：153；[cred::ui::&lt;anonymous-namespace&gt;::RefreshGroups](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：72

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| type_view分组 | selector当前值→variant有效groups | 记录used避免inactive字段从unlisted重现 | 只生成显示分组，不改JSON | 不存在的inactive字段省略；必填/已有值仍保留 | 分组生成已有folder_field_groups | 类型变更不是删除旧字段 |
| repeatable排序 | 匹配base-*后取后缀，按后缀长度/值/base排序 | 只重排entry.fields对应位置 | lambda借用repeat和当前members同步sort | 必须保留自然编号与元组相邻 | 编号解析原语可共享 | 不能词法全串排序导致10在2前 |
| RefreshGroups | guide步骤字段或通用groups；保留collapsed map | 销毁重建header控件 | 父窗拥有HWND；不持久化collapsed | 新group采用默认折叠，旧group保持 | 可共用组数据和控件builder | guide步骤/advanced与普通type_view策略不同 |

证据：[src/pipeline/L2-Common/L2_1-FolderProjection.cpp](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：153 已完整读取 cred::&lt;lambda&gt;；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L2-Common/L2_3-FieldDialog.cpp](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：72 已完整读取 cred::ui::&lt;anonymous-namespace&gt;::RefreshGroups；下列矩阵包含其实际触发/状态分支。

### data/DD08 时间显示与网络资源

对应：[cred::&lt;anonymous-namespace&gt;::local_offset_label](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：490；[cred::resource_links](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：119；[cred::&lt;anonymous-namespace&gt;::SafeSshHost](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：21；[cred::ui::&lt;anonymous-namespace&gt;::NetworkCopy](../../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp)：116；[cred::ui::&lt;anonymous-namespace&gt;::NetworkPopulate](../../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp)：85

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| 时区标签 | Windows当前TZI与传入tm_isdst；非Win strftime %z | 显示UTC±HH:MM或local | 纯返回值但读取OS时区 | 查询无效回local | 格式化前缀小原语可复用 | 不是严格RFC3339解析；不能当历史时区数据库 |
| 资源链接 | 非secret且非hidden字段→记录网络端点 | 去重可打开HTTP(S)链接；明确SSH服务才copy_only host | 快照同步读，不探测网络 | host必须合法DNS/IP，拒绝option/port；不从22端口猜SSH | 链接展示/去重可复用 | 可打开URL与可复制SSH host是不同能力 |
| NetworkPopulate/Copy | 过滤类型/字段/query，保留原identity索引 | render选中值；复制一条/可见全部进系统剪贴板 | HWND和endpoints由对话框持有 | 无选中/剪贴板失败反馈；不启动SSH | 已有RecordList与clipboard_writer | 复制展示值不等于secret复制生命周期 |

证据：[src/pipeline/L2-Common/L2_1-FolderProjection.cpp](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：490 已完整读取 cred::&lt;anonymous-namespace&gt;::local_offset_label；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L2-Common/L2_1-NetworkView.cpp](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：119 已完整读取 cred::resource_links；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L2-Common/L2_1-NetworkView.cpp](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：21 已完整读取 cred::&lt;anonymous-namespace&gt;::SafeSshHost；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp)：116 已完整读取 cred::ui::&lt;anonymous-namespace&gt;::NetworkCopy；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp)：85 已完整读取 cred::ui::&lt;anonymous-namespace&gt;::NetworkPopulate；下列矩阵包含其实际触发/状态分支。

### data/DD09 通用字段草稿编辑

对应：[cred::ui::&lt;anonymous-namespace&gt;::AddCustomField](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：117；[cred::ui::&lt;anonymous-namespace&gt;::ReadDraft](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：309；[cred::ui::&lt;anonymous-namespace&gt;::ValidGuide](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：370；[cred::ui::&lt;anonymous-namespace&gt;::BuildFields](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：384；[cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：596

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| 添加自定义字段 | 先ReadDraft，再验证key非声明/重复/保护和value类型 | 仅更新内存draft和fields，重建控件 | 嵌套ShowFieldDialog同步；外窗state借用 | 类型解析失败留窗，取消不更新 | MakeEditableField/类型转换可共用 | key政策和允许删除保留在领域 |
| 读取/保存草稿 | 遍历当前步可见edits、跳advanced折叠、enum未选移除 | ReadContractFieldValue后set_folder_field；save_callback成功才result | result按值；字段控件与state由当前模态持有 | 转换/必填/步骤失败不保存不关闭 | 转换器和ShowFieldDialog已有共享 | 隐藏高级值不以空值覆盖，read_only/skipped不能写 |
| BuildFields/编号添加 | 读layout operations/required/reference/sensitive | 重建各控件向量；repeatable找最小未占编号 | 先销毁旧HWND，building屏蔽重入；不改磁盘 | 保护字段不创建删除键；无候选禁用view | 控件工厂和编号查找可提取 | 按钮能力不是最终授权；保存仍重验 |

证据：[src/pipeline/L2-Common/L2_3-FieldDialog.cpp](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：117 已完整读取 cred::ui::&lt;anonymous-namespace&gt;::AddCustomField；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L2-Common/L2_3-FieldDialog.cpp](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：309 已完整读取 cred::ui::&lt;anonymous-namespace&gt;::ReadDraft；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L2-Common/L2_3-FieldDialog.cpp](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：370 已完整读取 cred::ui::&lt;anonymous-namespace&gt;::ValidGuide；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L2-Common/L2_3-FieldDialog.cpp](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：384 已完整读取 cred::ui::&lt;anonymous-namespace&gt;::BuildFields；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L2-Common/L2_3-FieldDialog.cpp](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：596 已完整读取 cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L2-Common/L2_3-FieldDialog.cpp](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：428 完整展开FieldProc：删除/添加/返回/保存/关闭分支确认仅save_callback空错后success并DestroyWindow。

### data/DD10 工作区元数据与引用图

对应：[cred::ui::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-AppActions.cpp)：13；[cred::ui::PageLayer::Replace](../../../src/pipeline/L2-Common/L2_3-UiLayers.h)：15；[cred::ui::WorkspaceFolderViewContract](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：104；[cred::ui::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：108；[cred::ui::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：25；[cred::ui::WorkspaceResource](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：86；[cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：149

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| AppFeatures初始化 | WorkspaceResource→严格JSON→唯一id/page/command | 静态六项缓存；每项Contract确认 | 函数静态只首用加载 | 数量/范围/重复失败抛invalid_workspace_feature | 统一元数据表已存在 | 不能复制成另一个独立功能注册表 |
| WorkspaceFolderViewContract | 本地columns存在则保留，否则加载打包fallback | 拷贝源contract，合并ui/labels并并集限制 | 缓存FolderLoad值，不借用释放临时体 | 缺fallback失败；原限制只加强 | 合并集合原语可共享 | 默认展示不回填业务值 |
| 严格JSON/资源 | 对象层key集合拒绝重复；permission文件与RCDATA两来源 | 返回原字节或解析对象；size限制 | RCDATA由模块拥有，不单独free；文件流RAII | 资源缺失/过大/未知id不同错误 | 统一bounded bytes/duplicate-key parser可设计 | 不能丢行号/schema与各来源错误 |
| 引用图解析 | 正/反向、via、through、project、recursive；active/visited防环 | 输出稳定file/id+安全label，重复实体拒绝 | 同步读取传入source，所有结果值拥有 | secret/hidden字段被拒；某项解析失败清空该组 | 图遍历去重和安全标签可共用 | 引用可达不等于授权可执行 |
| PageLayer Replace | candidate空/相同/新窗；preserve、show控制 | 先换current句柄再隐藏或destroy旧窗 | 窗口由父层管理；不在工具内释放业务state | null false、same true；不创建窗口 | 简单page生命周期已集中 | 不把hide与destroy合并 |

证据：[src/pipeline/L2-Common/L2_3-AppActions.cpp](../../../src/pipeline/L2-Common/L2_3-AppActions.cpp)：13 已完整读取 cred::ui::&lt;lambda&gt;；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L2-Common/L2_3-UiLayers.h](../../../src/pipeline/L2-Common/L2_3-UiLayers.h)：15 已完整读取 cred::ui::PageLayer::Replace；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：104 已完整读取 cred::ui::WorkspaceFolderViewContract；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：108 已完整读取 cred::ui::&lt;lambda&gt;；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：25 已完整读取 cred::ui::&lt;lambda&gt;；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：86 已完整读取 cred::ui::WorkspaceResource；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：149 已完整读取 cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;；下列矩阵包含其实际触发/状态分支。

### data/DD11 通用主表与领域行为边界

对应：[cred::ui::folder::ReadDetailValue](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：112；[cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1222；[cred::ui::folder::AutoSizeColumns](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：150；[cred::ui::folder::UpdateActionButtons](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：385；[cred::ui::folder::ShowDetail](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：440；[cred::ui::folder::PopulateTable](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：514；[cred::ui::folder::RebuildDetail](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：578；[cred::ui::folder::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：63；[cred::ui::folder::CollectionIndices](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：647；[cred::ui::folder::ActivateCollection](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：672；[cred::ui::folder::CreateControls](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：722；[cred::ui::folder::PollReload](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：821

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| ReadDetail/ShowDetail | active collection/current row及可见字段/分组 | 显示普通值或掩码；选中新行重置scroll | 不显示原secret；SSH读取专用path验证 | 无file/错index直接返回；不可读secret禁按钮 | 字段值/引用展示已有公共能力 | 秘密可用性、网络/引用/web动作各自判定 |
| PopulateTable | query_folder_rows→权限有效/Git当前scope→安全搜索 | 保留实际row identity，空结果清控件 | populating_table屏蔽选中重入 | scope0不筛、1global、其它非0 nonglobal；obj.value类型异常不吞 | 可把领域谓词放adapter | 不能用统一active规则丢历史/删除语义 |
| Activate/Rebuild/Create | 选定collection后derive字段再rebuild列表/详情 | HWND随父持有；字段数组按数量重置 | 切换先DestroyDetail；只首用注册class | 越界tab归overview，无activefile退出 | 公共控件工厂/布局可以共用 | overview控件/领域工具可见性不同 |
| PollReload | read任务Take结果、adapter.present、snapshot比较 | 失败保旧view；变化才换load并恢复filter/key | 回调结束后值归主UI，后台不捕获HWND | quiet unchanged不重建；无恢复collection回overview | 加载/投影结果消息管道共用 | 不能在worker里销毁当前view或复用旧row指针 |
| AutoSize/Lower/collection select | 读取安全格式化文字/字体/visible_rows | 计算最终宽度后批量redraw；自然保序collection | 宽度不变不重绘；临时font借用 | 非法row跳过；minimum/maximum与fit严格保留 | 测量/按键查找可共用 | towlower是宽字符locale，不替换为ASCII |

证据：[src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：112 已完整读取 cred::ui::folder::ReadDetailValue；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1222 已完整读取 cred::ui::&lt;lambda&gt;；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：150 已完整读取 cred::ui::folder::AutoSizeColumns；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：385 已完整读取 cred::ui::folder::UpdateActionButtons；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：440 已完整读取 cred::ui::folder::ShowDetail；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：514 已完整读取 cred::ui::folder::PopulateTable；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：578 已完整读取 cred::ui::folder::RebuildDetail；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：63 已完整读取 cred::ui::folder::&lt;lambda&gt;；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：647 已完整读取 cred::ui::folder::CollectionIndices；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：672 已完整读取 cred::ui::folder::ActivateCollection；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：722 已完整读取 cred::ui::folder::CreateControls；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：821 已完整读取 cred::ui::folder::PollReload；下列矩阵包含其实际触发/状态分支。

### data/DD12 授权范围草稿

对应：[cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：113；[cred::ui::&lt;anonymous-namespace&gt;::ApplyScope](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：127；[cred::ui::&lt;anonymous-namespace&gt;::AddChoices](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：55；[cred::ui::&lt;anonymous-namespace&gt;::EditConstraintRows](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：97

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| 列表建立 | available值、selected值 | checkbox初始状态 | 列表控件拥有UI；只复制字符串 | 选择集合为空仍显示可选项 | 通用checkbox list可复用 | 选择不签发权限 |
| 编辑列表/回调 | 当前action、操作/模型数组转编号field | 候选GrantEvent局部值；通过才更新UI数组 | 嵌套模态同步，candidate/state借用 | grant_scope_subset后check_route_scope；Missing拒绝 | repeatable数组转换可提取 | 必须保持操作/模型不扩权和原受限ceiling |
| ApplyScope | 从控件collect到candidate | 只成功后写state.draft/accepted并销毁窗 | 最终签发另一步重验 | 任何范围错误留窗，不能partial update | 范围纯判定已有shared core | 不能以控件被勾选替代正式授权 |

证据：[src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：113 已完整读取 cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：127 已完整读取 cred::ui::&lt;anonymous-namespace&gt;::ApplyScope；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：55 已完整读取 cred::ui::&lt;anonymous-namespace&gt;::AddChoices；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：97 已完整读取 cred::ui::&lt;anonymous-namespace&gt;::EditConstraintRows；下列矩阵包含其实际触发/状态分支。

### data/DD13 授权工具页计划、报告与领域编辑

对应：[cred::ui::&lt;anonymous-namespace&gt;::RenewalPlan](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：140；[cred::ui::&lt;anonymous-namespace&gt;::Buttons](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：167；[cred::ui::&lt;anonymous-namespace&gt;::Replan](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：184；[cred::ui::&lt;anonymous-namespace&gt;::RenderGrants](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：223；[cred::ui::&lt;anonymous-namespace&gt;::Reload](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：279；[cred::ui::&lt;anonymous-namespace&gt;::Report](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：322；[cred::ui::&lt;anonymous-namespace&gt;::ChooseScope](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：350；[cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：434；[cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：492；[cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：538；[cred::ui::PermissionState](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：29

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| Reload/Replan | 重载资料+授权各分区尾；清旧scope/candidates | 填候选/有效列表及writable，保留选中grant/同binding候选 | state拥有所有快照，row引用不跨Reload | bad store/readonly binding阻断写；目录没有总tail | 候选查找/渲染可复用 | UI writable不替代目标分区CAS |
| Grant state/render/buttons | revoked优先→expired→pending→active；分区及filter | 显示count/rows，选中旧ID否则最新issued | rendering阻断回调；行identity为store索引 | 只可用候选启issue；revoke不能已revoke | PermissionState/RecordList已有共享 | 预计许可/按钮启用不是正式allow |
| scope/model/human提交 | 候选scope复制、models子集或human draft | 经确认后调用issue_human_permission/原writer | 回调同步借state，提交后Reload使旧pointer失效 | 确认取消/duplicate/validation/conflict分别保留 | 确认摘要和结果报告可共用 | human与AI scope/route绑定不同 |
| HTTP能力关联 | AddAiHttpPermission只改binding指定能力 | 唯一实体同file时append_update，成功广播 | current是旧快照copy用于CAS | contract missing/写失败不广播 | 已有append_update | 不是在UI直接发grant；仍需下一步签发 |

证据：[src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：140 已完整读取 cred::ui::&lt;anonymous-namespace&gt;::RenewalPlan；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：167 已完整读取 cred::ui::&lt;anonymous-namespace&gt;::Buttons；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：184 已完整读取 cred::ui::&lt;anonymous-namespace&gt;::Replan；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：223 已完整读取 cred::ui::&lt;anonymous-namespace&gt;::RenderGrants；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：279 已完整读取 cred::ui::&lt;anonymous-namespace&gt;::Reload；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：322 已完整读取 cred::ui::&lt;anonymous-namespace&gt;::Report；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：350 已完整读取 cred::ui::&lt;anonymous-namespace&gt;::ChooseScope；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：434 已完整读取 cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：492 已完整读取 cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：538 已完整读取 cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：29 已完整读取 cred::ui::PermissionState；下列矩阵包含其实际触发/状态分支。

### data/DD14 期限与预览

对应：[cred::ui::permission_duration::Expiry](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDuration.h)：35；[cred::ui::&lt;anonymous-namespace&gt;::UpdatePreview](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：77

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| Expiry | 15个索引、now/cap、8位数字自定义 | permanent只表示cap，非无上限 | 纯输出引用，仅true后使用 | 未知索引/空/负/非数字拒绝；expiry必须&gt;now | 可把时长选择计算与HWND读取分层 | 不可把cap或永久确认移除 |
| UpdatePreview | 合法subject/node/resource选择，token格式 | 只设置预览文字，不填完整可签发event | syncing/model_only跳过重入 | 缺字段/坏token仅显示未签发提示 | 格式化摘要可共用 | 预览不是最终类型/范围/时间验证 |

证据：[src/pipeline/L3_2-Permissions/L4_2_3-PermissionDuration.h](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDuration.h)：35 已完整读取 cred::ui::permission_duration::Expiry；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：77 已完整读取 cred::ui::&lt;anonymous-namespace&gt;::UpdatePreview；下列矩阵包含其实际触发/状态分支。

### data/DD15 授权附加展示资料

对应：[cred::ui::EditPermissionPresentation](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：139；[cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：158

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| 开始编辑 | 固定grant_id、独立presentation目录与contract | 加载已有附加行或默认草稿 | 模态拥有current可选值 | 无definition/grant_id/坏目录退出 | 共用字段编辑器与普通writer | 展示资料不是grant事件 |
| 保存 | 再load_grants确认原grant仍存在→create目录/声明 | 只append_create/update GrantNotes元数据 | 同步callback；current为CAS预期 | grant不可用/目录失败/外部修改不保存 | 缺失声明初始化可设计共用 | 不能把notes写到授权事件链或改变约束 |

证据：[src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：139 已完整读取 cred::ui::EditPermissionPresentation；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：158 已完整读取 cred::ui::&lt;lambda&gt;；下列矩阵包含其实际触发/状态分支。

### data/DD16 中转候选、引导与诊断

对应：[cred::gateway_route_choices](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：63；[cred::ui::ExplainGateway](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp)：28；[cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：110；[cred::ui::&lt;anonymous-namespace&gt;::Guided](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：74；[cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp)：228

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| gateway_route_choices | active唯一binding/identity/device/credential/service/model；scope/model/time | 仅生成稳定choice键和非秘密references | 传入FolderLoad同步只读 | 不匹配过滤；model-id占位/多绑定不猜 | 关系查询事实可共享 | 静态选择就绪不等于运行授权或秘密访问 |
| Guided及保存callback | 昵称→选择→确认，高级字段来自draft | copy base，白名单覆盖改变项，换choice才重置allowed_models/references | choices/base借用在同步ShowFieldDialog期间有效 | 缺choice返回错误；save失败留窗，取消无写 | MakeEditableField/ShowFieldDialog已共享 | 不把未列字段/秘密占位/多路由复杂编辑丢掉 |
| ServiceApi field builder | type/label/options/style和auth默认值 | shared Create/SetContractFieldValue；fallback供模式切换 | state.fields保存控件绑定 | auth字段默认空、headers默认array不能混用 | 字段创建已公共，可减少重复投影构造 | 嵌套api路径/认证模型策略留服务域 |
| ExplainGateway | 有限状态码/未知fallback | 只返回本地化诊断 | 无运行控制副作用 | unknown文本不能冒充stopped | 诊断字典可集中 | 不能只凭文字断言服务已停/权限已授予 |

证据：[src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：63 已完整读取 cred::gateway_route_choices；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp)：28 已完整读取 cred::ui::ExplainGateway；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：110 已完整读取 cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：74 已完整读取 cred::ui::&lt;anonymous-namespace&gt;::Guided；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp)：228 已完整读取 cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;；下列矩阵包含其实际触发/状态分支。

### data/DD17 HTTP body解码与容量

对应：[cred::decode_service_http_body](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：280

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| body/body_b64 | 只能一种；允许null；必须正确类型 | 原文或base64解码body | 拥有结果字节，供后续模型/请求检查 | bad_input与request_too_large分开；空输入合法 | decode_service_http_body已被inspect/build两路径共用 | 不能用JSON字符串化替代原字节 |
| base64预算 | 先编码长度mod4/字母/padding→估算解码长度 | 只进行一次解码 | groups*3有安全边界；解码结果按上限 | 非法padding拒绝；超限前不分配大decoded | 可共用base64低层函数 | 不同协议是否允许空和错误码不统一 |

证据：[src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：280 已完整读取 cred::decode_service_http_body；下列矩阵包含其实际触发/状态分支。

### data/DD18 Broker认证及本机秘密寿命

对应：[cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：291；[cred::&lt;anonymous-namespace&gt;::ParseAuthClaims](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：110；[cred::&lt;anonymous-namespace&gt;::FindBinding](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：201；[cred::hmac_sha256_hex](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：301

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| ParseAuthClaims | auth明确object，仅5字段，整数version/time，nonce/audience/proof | 写claims，失败给固定auth错误 | claims普通值；证明输入不作日志 | 溢出catch、version1、timestamp&gt;0、nonce合法、proof64hex | 严格字段读取词法可以共用 | 密码学声明拒绝未知字段不能换宽松json getter |
| verify调用顺序 | claims→audience/time→subject/run/node→key/HMAC→身份→binding→重放锁 | 只在最终互斥区记录seen/run | key引用清零，expected/supplied固定32byte；同锁查询+插入 | 坏proof不可进入seen；匹配多binding歧义失败 | 现有hmac_sha256_hex已供sign/verify共享 | 不与普通登录状态/候选筛选合并 |
| FindBinding | 同subject候选按run/resource/state/device/expiry/operation/profile | 输出唯一快照row指针 | 仅load活着时有效 | 多匹配auth_ambiguous；无匹配保留最后诊断 | 唯一筛选可共享遍历原语 | 返回顺序相关诊断和scope政策需保持 |
| HMAC/环境cleanup | BCrypt算法/对象/hash状态；Git saved env | HMAC只out_hex成功才填；cleanup恢复原环境并擦本次password | Hash/algorithm都释放；cleanup作用域绑定这次Git操作 | 所有BCrypt失败固定错误；非Win明确不支持 | 可共用正确traits的资源owner | 环境恢复与秘密擦除顺序不能通用hash替代 |

证据：[src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：291 已完整读取 cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：110 已完整读取 cred::&lt;anonymous-namespace&gt;::ParseAuthClaims；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：201 已完整读取 cred::&lt;anonymous-namespace&gt;::FindBinding；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：301 已完整读取 cred::hmac_sha256_hex；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：451 完整读取verify_broker_auth直到重放临界区，确认认证结果和状态写入先后。；[src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：246 RunGitLsRemote中读取cleanup调用及保存的环境值归属。

### data/DD19 Broker HTTP流与缓冲终态

对应：[cred::&lt;anonymous-namespace&gt;::HandleHttpStream](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：129；[cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：165；[cred::&lt;anonymous-namespace&gt;::execute_buffered_http](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：214；[cred::&lt;anonymous-namespace&gt;::UrlPathForAudit](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：89

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| Execute入口 | 已认证授权context→resolve secret→service/placement/rev→build→wire gate | 只通过后调用transport | secret由栈引用清零器管理，transport借用 | 任何resource/build/wire拒绝都不发送 | 共同环境和前置校验已复用 | 不能把streamSink选择提前绕过wire检查 |
| 流响应 | 必须先head accepted；chunk累积原始字节，redactor跨块 | start/chunk(seq)/end或error；成功须Finish和end被接受 | transport同步回调借localstate，所有失败Abort | 重复head/先chunk/超限/异常/sink失败不成功；sink坏不再写error | 终态状态机可抽取设计 | 不可用缓冲整体替换抹掉跨块秘密/已发header错误语义 |
| 缓冲响应 | transport budget由spec控制，collect全body | 成功后脱敏/headers过滤并一次broker_success | body/response_body为不同值，后者返回 | send失败和truncated不同denial；HTTP非2xx仍有效响应 | HTTP audit字段/过滤可共享 | 缓冲回调本身无cap，依赖transport执行spec预算 |
| UrlPathForAudit | 从已构建URL截路径到问号前 | 仅审计路径不含query | 值返回，不修改请求 | 无scheme/slash返回根；不充当URL验证器 | 审计URL投影可独立helper | 不能将其视为安全URL解析或授权路径 |

证据：[src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：129 已完整读取 cred::&lt;anonymous-namespace&gt;::HandleHttpStream；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：165 已完整读取 cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：214 已完整读取 cred::&lt;anonymous-namespace&gt;::execute_buffered_http；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：89 已完整读取 cred::&lt;anonymous-namespace&gt;::UrlPathForAudit；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：374 Execute完整读取，确认stream/buffer共用资源/wire gate与stack secret owner。

### data/DD20 Node入口与认证/预备阶段

对应：[&lt;anonymous&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs)：104；[authorizeRoute](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)：116；[bindingAllows](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)：24；[identityAllows](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)：63；[grantCheck](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)：82；[prepareUpstream](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayPreparation.mjs)：6；[resolveReferenceRoute](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayReferences.mjs)：14

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| 请求入口 | safe target→route→placeholder→reference/service→method→bounded body/model | 失败发送固定HTTP状态，不开启upstream | req/res生命周期独立；异步读body前后重查reference事实 | route/model/reference变化拒绝，不自动改model/credential | 阶段接口已分开 | placeholder只是本地路由钥匙，不替代identity/binding/grant |
| authorizeRoute | allowed_models→identity→binding→grant_check | grant拒绝记audit后403；成功bool | 同步gate在prepare secret前 | 缺设备/身份/模型/scope等分别错误 | 共同策略反例可跨语言共享 | 不把UI静态ready当allow |
| binding/identity | 固定route identities, binding expiry/profile/operation/resource/placement | 返回只读binding或错误码 | 每次读取当前快照，无授权缓存 | models坏类型/重复拒绝；explicit与placed分开 | 事实查询与纯集合检查可复用 | Broker FindBinding的候选搜索/诊断顺序不同 |
| grantCheck | spawnSync固定CLI数组，json stdout | 返回parsed.allow===true及诊断元数据 | 本次进程同步结束，凭证未上命令行 | missing exe/spawn/badjson拒绝；当前没有单独以status判allow | CLI响应封装可共享 | 是否要求退出码与allow一致属于单独行为政策 |
| prepareUpstream | proxy只传upstream_placeholder；direct验证endpoint/path后取secret | 只白名单content-type/accept；配置决定认证注入 | secret仅direct分支存在；返回prepared后才建连接 | 缺endpoint/secret/未知auth拒绝；不透传原Authorization/Cookie | HTTP构造事实可共享 | proxy不允许为消除分支而读取本地secret |
| reference重查 | catalog/model/HTTPS无userinfo/query/hash/credential/service完整 | facts是非secret版本/端点/模型快照 | 异步前后及授权后重读；不保证跨文件原子性 | profile不支持/版本变化立即拒绝 | 事实签名可共用 | 不能把缺失catalog fallback成普通路由 |

证据：[src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs)：104 已完整读取 &lt;anonymous&gt;；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)：116 已完整读取 authorizeRoute；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)：24 已完整读取 bindingAllows；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)：63 已完整读取 identityAllows；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)：82 已完整读取 grantCheck；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_3-Proxy/L4_3_2-GatewayPreparation.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayPreparation.mjs)：6 已完整读取 prepareUpstream；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_3-Proxy/L4_3_2-GatewayReferences.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayReferences.mjs)：14 已完整读取 resolveReferenceRoute；下列矩阵包含其实际触发/状态分支。

### data/DD21 Node输入流与模型证据

对应：[authOk](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs)：51；[&lt;anonymous&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs)：62；[parseModel](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs)：76

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| authOk | Bearer或x-api-key精确等于路由placeholder | bool，不改路由 | 无server secret读取 | 不匹配401，由调用者决定 | 请求头取值可共用 | 不能叫作完整认证 |
| readBody data/end/error | 累计Buffer到maxBytes | 超限reject并destroy req，end resolve concat | Promise拥有chunks；不逐块暴露部分body | 413与读取error分开；超限后不继续push | 有界byte reader模式可共享 | Node事件与C++完整input对象不直接替换 |
| parseModel | JSON.parse UTF8，model存在则validModelId | 有效string/缺失空串/非法null三态 | body只读 | 坏JSON返回空串且duplicate key沿JSON.parse末值 | 共享模型词法和共同测试 | C++模型证据区分Opaque/Missing且拒绝重复，统一是行为决策 |

证据：[src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs)：51 已完整读取 authOk；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs)：62 已完整读取 &lt;anonymous&gt;；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs)：76 已完整读取 parseModel；下列矩阵包含其实际触发/状态分支。

### data/DD22 WinHTTP响应头

对应：[cred::&lt;anonymous-namespace&gt;::QueryRawHeaders](../../../src/pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.cpp)：66

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| QueryRawHeaders | 先查所需宽字节，要求INSUFFICIENT_BUFFER且有限size | 第二次填buffer并转换UTF8 | vector自动释放；request句柄借用 | 过大/失败false，不返回半截header | 可共用WinAPI两次查询固定模式 | 不要把原header直接转发，Parse/Filter仍单独 |
| 传输调用 | Send执行后查询状态/header | raw交给ParseResponseHeaders | WinHTTP request由Send持有 | 查询失败按传输错误返回 | 网络handle owner可共享 | 不同平台header对象不合并为raw格式 |

证据：[src/pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.cpp)：66 已完整读取 cred::&lt;anonymous-namespace&gt;::QueryRawHeaders；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.cpp)：88 Send的request句柄和响应处理调用点。

### data/DD23 Git协议、SSH路径与配置确认

对应：[cred::&lt;anonymous-namespace&gt;::consume_line](../../../src/pipeline/L3_4-Git/L4_4_2-GitCredential.cpp)：25；[cred::resolve_managed_key_path](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：153；[cred::resolve_ssh_identity](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：264；[cred::ensure_managed_keys_dir](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：300；[cred::&lt;anonymous-namespace&gt;::is_reserved_dos_name](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：60；[cred::ui::&lt;anonymous-namespace&gt;::SameConfig](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：24；[cred::ui::&lt;anonymous-namespace&gt;::Dependencies](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：52；[cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp)：18；[cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp)：29

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| Git credential逐行 | operation行或key=value，第一个等号拆分 | 只赋request值；重复key覆盖 | 调用者按空行结束，结果作用域拥有 | 不支持operation固定错误且不回显值 | 行split可共享 | 不按通用CLI选项/INI默认解析 |
| 受管SSH路径 | 安全name→keys目录→存在/软链/reparse/regular→canonical directchild | 成功后才输出canonical keypath或SshIdentity | 文件查验只读，不能消除后续TOCTOU | 每步失败清输出；DOS设备名和尾点/空格拒绝 | 平台查询/路径事实可共用 | 不能用单个非reparse谓词替代完整边界 |
| ensure_keys | 要求有效folder，可新建单层keys再验证 | 只创建目录，无DACL收紧 | 目录结果值由调用者拥有 | 错误不宣称隔离成功 | 目录创建低层已有std::filesystem | 不等于真实账号ACL配置 |
| Git确认到执行 | 每次build/apply/remove前LoadOptions并current==reviewed | 三注入回调仍分别执行预览/应用/移除 | Dependencies借state/row仅本次同步用例 | 变更先git_config_changed，调用不执行 | 共享SameConfig已复用 | 不可把review缓存替代每次重读 |
| Git WorkspaceAdapter编辑 | create选template/source和device锁；edit resolve current | ShowRecordDialog→context.writer→成功后remember | before/file是局部值，callback同步；current必须有效 | old/deleted/noncurrent拒绝；无writer固定错 | 相同adapter编辑骨架可共用 | 新建的file选择/设备默认与更新CAS保持领域 |

证据：[src/pipeline/L3_4-Git/L4_4_2-GitCredential.cpp](../../../src/pipeline/L3_4-Git/L4_4_2-GitCredential.cpp)：25 已完整读取 cred::&lt;anonymous-namespace&gt;::consume_line；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：153 已完整读取 cred::resolve_managed_key_path；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：264 已完整读取 cred::resolve_ssh_identity；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：300 已完整读取 cred::ensure_managed_keys_dir；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：60 已完整读取 cred::&lt;anonymous-namespace&gt;::is_reserved_dos_name；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：24 已完整读取 cred::ui::&lt;anonymous-namespace&gt;::SameConfig；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：52 已完整读取 cred::ui::&lt;anonymous-namespace&gt;::Dependencies；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp](../../../src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp)：18 已完整读取 cred::ui::&lt;lambda&gt;；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp](../../../src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp)：29 已完整读取 cred::ui::&lt;lambda&gt;；下列矩阵包含其实际触发/状态分支。

### data/DD24 偏好展示和会话默认值

对应：[cred::ui::&lt;anonymous-namespace&gt;::DetailsText](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：21；[cred::ui::&lt;anonymous-namespace&gt;::SettingsActions](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：60

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| DetailsText | 选中field、当前session preferences、打包defaults | 只输出当前/默认/范围/来源 | session由宿主持有，默认加载返回值 | 不是读磁盘实时状态；不写配置 | 摘要viewmodel可共用 | 当前会话默认不代表已保存文件 |
| settings动作 | edit进入现有FieldDialog；defaults只改session；repair先确认 | edit SaveUserConfig成功才更新session/通知，defaults无磁盘写 | expected快照绑定此编辑回调 | 外部文件变更仍CAS拒绝；repair不是强制覆盖 | 现有FieldDialog与SaveUserConfig | 不能把defaults按钮抽成通用persist配置 |

证据：[src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：21 已完整读取 cred::ui::&lt;anonymous-namespace&gt;::DetailsText；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：60 已完整读取 cred::ui::&lt;anonymous-namespace&gt;::SettingsActions；下列矩阵包含其实际触发/状态分支。；[src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：41 EditPreference复制expected后调用SaveUserConfig，成功才刷新通知。

### runtime/DR01 跨块脱敏与响应终态

对应：[cred::StreamRedactor::Emit](../../../src/pipeline/L1-Core/L1-StreamRedactor.cpp)：25；[cred::StreamRedactor::Push](../../../src/pipeline/L1-Core/L1-StreamRedactor.cpp)：39；[createResponseHandler](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponse.mjs)：6；[onUpstreamResponse](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponse.mjs)：7；[openUpstream](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayTransport.mjs)：9

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| C++ Push正常输入 | closed/received/patterns/prefix/covered | 累计pending、合并重叠覆盖、DrainOne至output | 每请求单独拥有redactor；最长模式尾部跨调用保留 | 溢出Abort后抛length_error；sink拒绝或抛出立即Abort并返回false | 可共用反例：跨块命中、重叠、空模式、失败尾部不得发送 | C++输出***并合并覆盖区间，Node输出[redacted]且最长优先，不能按同名直接替换 |
| Node响应data/end | upstream status、认证编码模式、原字节计数 | writeHead、await drain、最终redact flush、res.end、成功审计 | 每响应闭包拥有pending；回压监听在drain/close/error清理 | 循环异常destroy上下游；建连及request error由Gateway入口负责 | 可共享响应状态/失败向量 | write返回false是回压，不等同C++ Sink false；成功审计与连接失败审计归不同回调 |
| SOCKS或直接传输创建 | route.proxy、URL协议、timeout | 可建SocksProxyAgent；创建http/https request | 连接阶段临时error监听至secureConnect；返回request后入口拥有timeout/error处理 | 非HTTPS SOCKS/非法代理抛错；连接拒绝在外层变502或destroy | 网络对象创建可隔离为传输适配器 | 直接HTTP允许，SOCKS要求HTTPS；不能统一宣称全部HTTPS |

证据：[src/pipeline/L1-Core/L1-StreamRedactor.cpp](../../../src/pipeline/L1-Core/L1-StreamRedactor.cpp)：25 Emit空输出成功；异常/拒绝关闭整个redactor。；[src/pipeline/L1-Core/L1-StreamRedactor.cpp](../../../src/pipeline/L1-Core/L1-StreamRedactor.cpp)：39 逐字节KMP前缀状态和覆盖区间；最后调用Emit而非Finish。；[src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponse.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponse.mjs)：6 工厂捕获路由/credential等并返回响应回调，不自身发送请求。；[src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponse.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponse.mjs)：7 res.write(false)等待drain，正常EOF后才final flush/end。；[src/pipeline/L3_3-Proxy/L4_3_2-GatewayTransport.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayTransport.mjs)：9 SOCKS握手监听移交给Gateway入口。；[src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs)：192 创建响应闭包后await openUpstream；入口随后注册timeout/error、写body并end。；[src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：147 C++ emit返回sink.Write接受结果，失败不是Node回压。；[src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponseRedactor.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponseRedactor.mjs)：8 Node longest-first Buffer模式与C++覆盖区间算法/标记不同。

### runtime/DR02 同步cmd捕获与专用进程控制

对应：[cred::run_command_capture](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：158

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| 调用run_command_capture | shell command、父stdin | 创建可继承写管道，CreateProcessW cmd.exe /c，持续读合并stdout/stderr | 父及时关写端；读完再无限等待；释放process/thread/read | CreatePipe/CreateProcess失败false；SetHandleInformation与读取/exit-query错误不形成独立失败状态 | 句柄owner可用WIL；原输出契约可封装 | 无超时、合并流、cmd语法、继承stdin不同于工作区控制和桌面JSON CLI |
| Git配置读写调用 | 构造好的Git shell命令 | 返回文本和exit_code给Git层解释 | 不得把caller的域内exit code映射放进平台helper | 部分读取失败可能仍返回true；这是现行行为边界，不应悄悄加强 | 可建立明确结果状态后另批迁移 | 不直接用异步GatewayController替换此同步API |

证据：[src/pipeline/L2-Common/L2_2-Platform.cpp](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：158 完整创建/读管道/等待/释放流程，忽略部分WinAPI失败的现行行为已明确。；[src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：152 Git调用者同时依赖布尔创建结果和exit_code。

### runtime/DR03 绘制资源与可访问标签

对应：[cred::ui::controls::DrawToggle](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：127；[cred::ui::theme::DrawButton](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：214；[cred::ui::&lt;anonymous-namespace&gt;::AccessibleStatus](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：149；[cred::ui::&lt;anonymous-namespace&gt;::FeatureIcon](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：165；[cred::ui::&lt;anonymous-namespace&gt;::PaintWelcome](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：187；[cred::ui::&lt;anonymous-namespace&gt;::DrawWelcomeItem](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：219

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| DrawToggle/DrawButton | DRAWITEMSTRUCT的类型、disabled/pressed/focus、窗口属性 | 选GDI对象绘制；恢复原brush/pen后删除自有资源 | 只借用HDC，stock对象不删除；局部自有pen/brush必须配对恢复 | 非button返回false；未把GDI失败作为领域错误 | 可共用圆角/焦点/资源owner等小原语 | toggle滑块几何不同于primary/sidebar/danger与high-contrast按钮政策 |
| 首页绘制 | Measure布局、Text/Features/Steps、控制ID | 纯绘制背景、流程、feature icon、两种语言块 | Borrow HDC；FeatureIcon保存并恢复pen/brush | 静态绘制不启动业务；文字/资源失败交既有调用方 | 可共享DrawCopy/字体测量/图元 | 首页视觉选择不与普通按钮皮肤合并成业务switch |
| AccessibleStatus状态变化 | running/pending及原缓存text | 更新tooltip和MSAA name | 文本由WelcomeState持有，tooltip借其buffer；IAccPropServices Release | 无state返回；COM创建失败不改业务状态 | 状态到文案可共用纯格式器 | MSAA与tooltip维护非纯绘制，不能放进任意Paint回调 |

证据：[src/pipeline/L2-Common/L2_3-UiControls.cpp](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：127 创建track/拇指brush，恢复后释放，on决定几何。；[src/pipeline/L2-Common/L2_3-UiTheme.cpp](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：214 高对比模式/危险/侧栏属于不同颜色规则。；[src/pipeline/L5-Workspace/L5-WelcomeUi.cpp](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：149 状态文本不变不重建tooltip，COM服务仅用于可访问名称。；[src/pipeline/L5-Workspace/L5-WelcomeUi.cpp](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：165 kind仅挑选图元，恢复stock NULL_BRUSH。；[src/pipeline/L5-Workspace/L5-WelcomeUi.cpp](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：187 Measure/DrawCopy调用完成首页纯绘制，无配置写入。；[src/pipeline/L5-Workspace/L5-WelcomeUi.cpp](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：219 ODT_STATIC和BUTTON各分支，不同ID使用各自几何，最后画焦点。

### runtime/DR04 剪贴板粘贴与显式秘密展示

对应：[cred::ui::controls::PasteSecretFromClipboard](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：257；[cred::ui::folder::ToggleShow](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：306

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| PasteSecretFromClipboard | 可用ES_PASSWORD edit、用户确认、CF_UNICODETEXT有界缓冲 | SetText、EM_SETPASSWORDCHAR、清undo并擦除局部wstring | 剪贴板GlobalLock/Unlock与CloseClipboard配对；真实edit持有已粘贴秘密 | 空/无终止符/&gt;1MiB/不可读均提示且不写edit | 可复用有界Unicode读取原语 | 确认/密码编辑/undo清理与普通clipboard_write不是一件事 |
| ToggleShow字段 | 当前非墓碑行、IsSecretDetailField、可读资源/关联 | 普通字段导航；SSH独立窗口并audit/zero；普通secret切换掩码 | 同步UI，SSH临时raw在展示返回后擦除；普通raw复制生命周期不同 | 缺行/空值早退；SSH读失败审计error并提示 | 可共享安全取值/复制底层 | 显示、导航、复制与签发不是一个操作，不能合并确认语义 |

证据：[src/pipeline/L2-Common/L2_3-UiControls.cpp](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：257 读取1MiB内有NUL非空Unicode文本，确认后写edit。；[src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：306 network/link/reference分支与SSH审计独立；不调用通用粘贴。；[src/pipeline/L2-Common/L2_3-FieldDialog.cpp](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：585 Paste按钮按对应edit调用，保存仍由草稿提交流程负责。

### runtime/DR05 DPI更新与控件度量寿命

对应：[cred::ui::theme::UpdateDpi](../../../src/pipeline/L2-Common/L2_3-UiDpi.cpp)：105；[cred::ui::theme::&lt;anonymous-namespace&gt;::RefreshControl](../../../src/pipeline/L2-Common/L2_3-UiDpi.cpp)：29；[cred::ui::theme::&lt;anonymous-namespace&gt;::RefreshOwned](../../../src/pipeline/L2-Common/L2_3-UiDpi.cpp)：73

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| WM_DPICHANGED | 48..768有效dpi、root更新标记、建议rect | 先置标记/dpi→refresh控件→通知→owned tooltip→font/布局→建议位置→结束宽度→重画 | 同步枚举；Metrics通过window property与subclass保存，WM_NCDESTROY释放 | 无window/越界/reentry早退；OS调用失败保持现有行为 | 现有UpdateDpi已统一跨页面流程 | 不能把模态独立dpi当作owned tooltip一起强改 |
| RefreshControl类分派 | ListView列宽、ComboDrop/itemHeight、EditMargins、Tooltip宽 | 按原有理尺寸缩放，保留last区分用户改动 | DpiScope每控件；Combo宽等最终布局后FinishControl才应用 | 未知类只刷新字体 | 纯Metric.Scale可共享 | 各控件消息不同；当前值与初始有理值不能只做百分比累乘 |
| RefreshOwned | owner HWND与枚举窗口类 | 仅owner对应的tooltip更新CredWindowDpi和控制度量 | 别的模态窗自行收WM_DPICHANGED | 不匹配则无副作用 | 共用RefreshControl | 不把所有owned窗口统一缩放 |

证据：[src/pipeline/L2-Common/L2_3-UiDpi.cpp](../../../src/pipeline/L2-Common/L2_3-UiDpi.cpp)：105 完整顺序与两段Combo宽恢复已展开。；[src/pipeline/L2-Common/L2_3-UiDpi.cpp](../../../src/pipeline/L2-Common/L2_3-UiDpi.cpp)：29 按控件类保存原始有理度量。；[src/pipeline/L2-Common/L2_3-UiDpi.cpp](../../../src/pipeline/L2-Common/L2_3-UiDpi.cpp)：73 仅Tooltip分支进入RefreshControl。；[src/pipeline/L2-Common/L2_3-UiDpi.cpp](../../../src/pipeline/L2-Common/L2_3-UiDpi.cpp)：20 Cleanup在WM_NCDESTROY删除Metrics。；[src/pipeline/L2-Common/L2_3-UiDpi.cpp](../../../src/pipeline/L2-Common/L2_3-UiDpi.cpp)：59 FinishControl布局完成后应用Combo dropped width。

### runtime/DR06 本地化目录加载与缓存

对应：[cred::ui::locale::&lt;anonymous-namespace&gt;::Catalog](../../../src/pipeline/L2-Common/L2_3-UiLocale.cpp)：16；[cred::ui::locale::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-UiLocale.cpp)：17

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| Catalog第一次调用 | WorkspaceResource(ui_text)、严格ParseWorkspaceJson、id/中英label | 构造map并合成显示文本 | 函数静态const目录持有全部wstring；lambda只是其一次性初始化 | 空字段/重复id/空目录抛异常；不提供容错空目录 | 可以共用JSONL读取但目录验证保留 | lambda与Catalog是包裹/被包裹关系，不是两份独立实现 |
| 后续Catalog调用 | 已初始化静态对象 | 不重新读资源 | 返回const借用引用，直到进程静态销毁 | 首次初始化异常可使后续调用重试，不能提前缓存失败空值 | 现有缓存就是复用 | 不可与动态配置热加载合并寿命 |

证据：[src/pipeline/L2-Common/L2_3-UiLocale.cpp](../../../src/pipeline/L2-Common/L2_3-UiLocale.cpp)：16 首次静态初始化，随后借用const目录。；[src/pipeline/L2-Common/L2_3-UiLocale.cpp](../../../src/pipeline/L2-Common/L2_3-UiLocale.cpp)：17 展开owner后确认其只有这份静态构造算法。

### runtime/DR07 详情/页面/主窗滚动几何

对应：[cred::ui::folder::LayoutDetailChildren](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：240；[cred::ui::folder::LayoutFolder](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderViewLayout.cpp)：27；[cred::ui::&lt;anonymous-namespace&gt;::LayoutApp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：130；[cred::ui::&lt;anonymous-namespace&gt;::ScrollApp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：194；[cred::ui::&lt;anonymous-namespace&gt;::RevealFocus](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：204；[cred::ui::&lt;anonymous-namespace&gt;::WorkArea](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：479

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| 详情重排 | group collapsed、字段/资源高度、viewport | 先算内容和clamp→SetScrollInfo→重取宽度→ChildLayout放置/隐藏→Apply | detail_laying_out重入标记；控件归原页面持有 | 无state/host/fields或重入直接返回 | 可提取轴范围/钳制算术与声明式尺寸 | 不能搬用主窗两轴/page clip逻辑或忽略SetScrollInfo改变宽度 |
| LayoutFolder | workspace/collection、contract/工具项、响应宽高 | 域专用toolbar/table/detail尺寸；调用LayoutDetailChildren | 同步borrow FolderViewState | 无统一异常屏蔽；当前type错误不能默默吞掉 | 可共享Workspace几何及小按钮行布局 | Git三动作、权限history、代理start等含不同语义与控件存在性 |
| LayoutApp及ScrollApp | activepage/sidebar/demo提示/position与Win32 scroll request | 两pass重算可用rect、axis clamp、clip region、page move、sidebar/重绘 | laying_out防同步重入；SetWindowRgn成功转移region给系统 | 未知scroll请求仅重排；失效window的后果不扩展处理 | 可以抽纯AxisLayout/请求→候选位置映射 | 滚动无效内容边界、主页/普通页minimum、clip/repaint顺序保留 |
| RevealFocus | 当前page子孙focus实际屏幕rect | 超出viewport才加scroll并LayoutApp | 临时RECT，不持有focus | 无state/非子控件早退 | 可共享算出越界dx/dy纯函数 | sidebar和ContentTop有主窗特定语义；非所有焦点都应自动滚动 |
| WorkArea | MonitorFromWindow默认primary | 返回monitor工作区 | 值对象 | GetMonitorInfo失败当前返回零初始化rcWork | 可复用现有monitor定位接口但需保留失败/默认monitor | 不能与nearest-monitor且有fallback的模态定位直接互换 |

证据：[src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：240 SetScrollInfo后再读宽度是防中间帧要求。；[src/pipeline/L3_1-Credentials/L4_1_3-FolderViewLayout.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderViewLayout.cpp)：27 active_collection概览与Git/permission/proxy分别有实际控件布局。；[src/pipeline/L5-Workspace/L5-AppWindow.cpp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：130 完整两pass scrollbar→move/clip→repaint→navigation流程。；[src/pipeline/L5-Workspace/L5-AppWindow.cpp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：194 只更新候选position，实际clamp委托LayoutApp。；[src/pipeline/L5-Workspace/L5-AppWindow.cpp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：204 viewport留导航栏与top，滚动由LayoutApp统一钳制。；[src/pipeline/L5-Workspace/L5-AppWindow.cpp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：479 primary fallback和失败值不同于其他定位。

### runtime/DR08 代理观察、动作与开发空间状态渲染

对应：[cred::ui::ProxyRuntime::Summary](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：111；[cred::ui::AiAccessTray::Notify](../../../src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.cpp)：18；[cred::ui::&lt;anonymous-namespace&gt;::PaintModule](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：110；[cred::ui::&lt;anonymous-namespace&gt;::RenderStatus](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：123；[cred::ui::&lt;anonymous-namespace&gt;::ProxyActions](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：203；[cred::ui::&lt;anonymous-namespace&gt;::Control](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：155；[cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：224

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| 代理Summary/RenderStatus | known/busy/running/owned/started_here/pending_restart以及选定实例 | 只更新状态文本与buttons；支持runtime与legacy controller两源 | 读取借用runtime，回调内不保存跨刷新行指针 | unknown保留最后状态但不可当已确认ON/OFF | 可共用格式化/按钮绑定壳 | 启动需valid，停止用held owned身份，不因磁盘配置变化阻止Stop |
| Control/ProxyActions | busy/valid、用户Stop确认、编辑结果 | 调StartSelected/StopSelected或Begin；设置timer/禁用控件；编辑只标pending_restart | lambda同步捕获state/HWND，须在页面寿命内调用 | 用户取消不执行；legacy busy早退，runtime只让Start依赖valid | 公共动作绑定/反馈已有入口 | 不能把编辑保存直接重启；health只审计历史不是授权证明 |
| PaintModule | 配置current_rows、selected、controller busy、manifest和双状态 | 复用RenderRecordList，设置字段和window/account操作可用性 | row只在当前渲染borrow；配置状态和运行状态分别拥有 | 未知/manifest不匹配禁用；渲染不执行应用 | 可共享表格/状态标签纯呈现 | 账号登录和窗口开关两个不同状态机，不合并成ProxyState |
| Tray Notify | management模式、operation/owner/icon | Shell_NotifyIcon或注入test_shell | HWND是回调目标，图标借用共享资源 | 返回shell是否成功，无进程启停 | 可共享固定NOTIFYICONDATA构造 | 两个uID/message/文案是显式模式，不需要业务泛型 |

证据：[src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：111 Unknown先于Busy，随后RunningCount。；[src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.cpp)：18 只发托盘通知，不执行代理或账号动作。；[src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：110 完整渲染及能力按钮条件已展开。；[src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：123 runtime实例归属和legacy快照分支独立。；[src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：203 动作回调由DispatchContractAction同步触发，health为历史。；[src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：155 Stop不依赖磁盘valid而Start依赖；legacy另有Busy/SetTimer。；[src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：224 只读最新审计1行，没有allow能力。

### runtime/DR09 受管账号宿主与客户端身份/释放

对应：[Start-ManagedWorkspaceAccount](../../../src/pipeline/L3_6-Isolation/L4_6_3-ManagedWorkspace.ps1)：30；[&lt;anonymous-namespace&gt;::SameBinary](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：100；[&lt;anonymous-namespace&gt;::StartWindow](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：212；[&lt;anonymous-namespace&gt;::GrantQuery](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：257；[&lt;anonymous-namespace&gt;::Host](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：271；[&lt;anonymous-namespace&gt;::Client](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：359；[Install-WorkspaceRuntime](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1)：33；[Read-WorkspaceContext](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1)：52

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| 管理侧Start-ManagedWorkspaceAccount | metadata record、Read密码、Context runtime | 转SecureString/PSCredential后以指定账号启动Host，最多60次Status轮询 | finally Dispose进程观测对象和SecureString，不终止运行宿主 | 密码不可读/子退出/6秒未确认分别抛错 | PS进程/JSON I/O可抽原语 | 登录凭据与Host窗口启动分层，不能用普通cmd启动替换 |
| Host启动 | Manager SID/account与当前ProcessIdentity | 仅给owner进程查询/同步和token查询权；创建本地first-instance安全管道 | Host拥有pipe及workspaces；descriptor/ACL/SID局部释放 | SID不符、ACL/管道失败中止 | 身份事实查询/owner资源可单独共享 | 不能把管理者凭SID映射成被管用户，不能授terminate/duplicate_token |
| Host请求循环 | AuthenticatedRequest、每次Manager、owner tuple、tracked PID creation | 各operation分支StartWindow/Focus/CloseWindows；Close为WM_CLOSE并等待；构造双状态回执 | workspaces按profile维护；每请求Refresh、每发关闭前再核验 | 异常回固定code+unknown；未确认窗口/未清空进程不伪报关闭成功 | 可以共享消息/读写/Result构造和PID事实 | 账号结束需所有同logon进程退出，窗口关闭不等账号注销 |
| Client调用 | manager owner与server PID/SID/binary | Connect、验证server、RememberLogon、send/receive；logon_releasing等待Host再查LSA | Client只query/synchronize不拥有目标进程生命周期 | 缺pipe只有确认无其他logon/旧LUID已消失才能signed_out；busy不可等同OFF | 同一进程身份查询可共享 | server缺失/owner不符/旧logon未释放不可接受为普通transport failure |
| StartWindow环境与子进程 | launch SID/account/profile/editor/project/environment | 逐键保存父环境、设置→CreateProcess→restore→核验same logon | try/catch均restore；process/thread局部Handle释放，进程仍运行 | 创建/identity不符抛代码，环境失败还原已改项 | 句柄owner与显式ChildEnvironment可设计 | 父环境短暂更改→显式env块是并发行为改变，不是无条件同义提取 |
| 运行时代码装配 | 读取manifest/profile、account与current SID、代码文件hash | ready则校验逐文件hash；缺runtime仅在Start时staging复制再rename | 新目录按版本，不覆盖历史安装；hash对象Dispose | 不可信ACL/已存在目标/文件不匹配失败；不重写ACL | 可共享hash和只增文件安装步骤 | 可读配置并非允许自动安装；Status不能触发安装 |

证据：[src/pipeline/L3_6-Isolation/L4_6_3-ManagedWorkspace.ps1](../../../src/pipeline/L3_6-Isolation/L4_6_3-ManagedWorkspace.ps1)：30 Read密码→启动→60x100ms状态→finally仅Dispose，不Terminate。；[src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：100 路径大小写相等短路，否则逐字节equal；它不是签名/信任验证。；[src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：212 全部环境恢复和创建后token核对。；[src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：257 rights由Host两个调用点严格传查询权。；[src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：271 完整6动作、owner/track/close/logon判断已读。；[src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：359 缺pipe与释放等待完整分支已读。；[src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1)：33 ACL验证后只创建新版本目录，不覆盖。；[src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1)：52 Read只构造/验证Context，没有安装副作用。；[src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：66 TokenIdentity、SameLogon、Owned、CloseWindows构成实际身份与PID复用边界。；[src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：176 CloseWindows只发WM_CLOSE并复核创建时间，不Terminate。

### runtime/DR10 工作区导航与异步选夹

对应：[cred::ui::&lt;anonymous-namespace&gt;::Navigate](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：244；[cred::ui::&lt;anonymous-namespace&gt;::RefreshNavigation](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：363；[cred::ui::&lt;anonymous-namespace&gt;::EnsureCoreWorkspace](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：534；[cred::ui::&lt;anonymous-namespace&gt;::Pick](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：65；[cred::ui::OnboardingNeedsGuide](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：120；[cred::ui::&lt;anonymous-namespace&gt;::Back](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：329；[cred::ui::&lt;anonymous-namespace&gt;::Choices](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：54；[cred::ui::&lt;anonymous-namespace&gt;::OpenCollection](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：317；[cred::ui::&lt;anonymous-namespace&gt;::PollFolder](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：464；[cred::ui::&lt;anonymous-namespace&gt;::ShowTrayMenu](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：90；[cred::ui::&lt;anonymous-namespace&gt;::OpenFolder](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：452

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| Navigate/Back/OpenCollection | feature/index/history/currentfolder、CanLeave/approved | 验证/选择源→离开确认→建页或reuse→Replace→history→投影→layout/focus | 页由PageLayer持有；source变化销毁旧development页；回退成功才pop | invalid/busy/ToolLayer或用户取消早退；加载失败不完成导航 | 路径选择与通用page owner已有复用 | Navigate/Back/OpenCollection对history和approved含义不同，不能合成一个goto |
| RefreshNavigation | 当前feature/object、集合文件和现有list/text/top | 只在labels/selection变化重建列表，恢复同来源top，更新button属性和path | vector替换后保存新navigation_files；文本由list复制 | 没有业务写入；依赖feature合法，由导航调用方保证 | 可共享最小差异list更新 | 核心overview偏移与路径来源优先级留装配层 |
| OpenFolder/PollFolder | 只拥有credentials路径的闭包、ReadTask mailbox | Start只调Repository.Load；Take后ApplyGuide，失败恢复workspace_directory | 后台不捕获HWND/state；UI线程Poll拿结果；关闭仅Cancel | 启动失败提示；load失败显示；ApplyGuide失败回滚选项 | 共用ReadTask已有正确寿命 | 不能把此任务与可终止外部进程任务合并 |
| EnsureCoreWorkspace/Pick/Choices/OnboardingNeedsGuide | demo/onboarding状态/selected folder | 未完成展示guide；必要时创建workspace；成功后RecordGuide；Choices依mode填项 | 同步guide拥有State；完成标记单独写 | 取消/模板/坏json/大于4096/未知状态都不能标完成 | 可共享检测纯函数和路径选择 | 选择已有/新建/体验/跳过有不同副作用与完成含义 |
| ShowTrayMenu | 两托盘模式、runtime摘要 | CreatePopupMenu→Track→Destroy→WM_NULL→延后WM_COMMAND | 菜单只活在调用栈；业务command延后处理 | window disabled早退；菜单取消command0不发动作 | 菜单壳可共享 | 不在菜单绘制时执行启停 |

证据：[src/pipeline/L5-Workspace/L5-AppWindow.cpp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：244 所有导航确认、folder切换、页面替换、history与focus顺序。；[src/pipeline/L5-Workspace/L5-AppWindow.cpp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：363 比较labels及file身份，避免每轮重建。；[src/pipeline/L5-Workspace/L5-AppWindow.cpp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：534 demo早退，未完成guide，创建/Apply成功才RecordGuide。；[src/pipeline/L5-Workspace/L5-InitializationGuide.cpp](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：65 已有验证与新建可创建目录分支不同。；[src/pipeline/L5-Workspace/L5-InitializationGuide.cpp](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：120 单行严格schema/终态判断，损坏统一需guide。；[src/pipeline/L5-Workspace/L5-AppWindow.cpp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：329 Back先CanLeave且成功后pop。；[src/pipeline/L5-Workspace/L5-InitializationGuide.cpp](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：54 新建步骤和四选项是两模式，不操作业务。；[src/pipeline/L5-Workspace/L5-AppWindow.cpp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：317 同一集合无需重排，history仅有变化才push。；[src/pipeline/L5-Workspace/L5-AppWindow.cpp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：464 Take在UI线程消费结果；Apply失败回滚选项。；[src/pipeline/L5-Workspace/L5-AppWindow.cpp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：90 Track返回command后先释放menu，延后post。；[src/pipeline/L5-Workspace/L5-AppWindow.cpp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：452 worker按值路径加载，没有view捕获。；[src/pipeline/L2-Common/L2_3-UiReadTask.h](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：54 ReadTask Start按值捕获read/mailbox、Cancel丢结果、Take完成后释放。

### runtime/DR11 账号元数据与引用预备事务

对应：[cred::prepare_desktop_references](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：141；[cred::&lt;anonymous-namespace&gt;::resolve](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：51；[cred::&lt;lambda&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：150；[cred::&lt;anonymous-namespace&gt;::mappings](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：18

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| mappings/resolve只读解析 | app/id契约、四映射、全夹id唯一、活动引用 | 返回metadata；read_secret显式才加password | row/file借用本次FolderLoad，禁止跨reload | 映射保留字段/secret分类/重复ID/删除/设备AI失配返回固定failure | 唯一定位、字段分类可用已有低层 | metadata验证和操作系统账号认证不能合并 |
| prepare引用计划 | device/AI合法且不同、所需实体集合 | inspect清空结果后判断复用/待创建；计划不写 | 拟创建value副本；重复函数lambda绑定本次load/result | 歧义/只读/错实体/缺必填均失败 | 可共享扫描事实和模板required验证 | 不恢复墓碑、不隐式授权，按实体政策仍领域独有 |
| prepare apply | 锁前targets/按文件名排序锁 | 锁后load/inspect一致才逐个append，累积created后audit | 所有锁活到函数结束；多文件不是整体原子事务 | 中途失败返回实际created而不伪报全回滚；audit错误不撤销 | 锁/append已有共享，可提取计划比较 | 不能用万能save掩盖部分成功；创建引用不等价签发grant |

证据：[src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：141 plan/apply分离，锁后重验以及created部分结果。；[src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：51 全部分支含store_secret/read_secret政策已读。；[src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：150 lambda owner为prepare_desktop_references，每次inspect主动清空重算。；[src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：18 仅密码映射可secret，四字段不可重名/只读/保留元数据。；[src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：90 execute锁前resolve后按文件持锁，再load/resolve/revision/map一致性核验。；[src/pipeline/L0-Pre/L0-Cli.cpp](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：561 CLI是显式prepare入口，不由UI绘制触发。

### runtime/DR12 工作区配置草稿与初始化

对应：[cred::ui::&lt;anonymous-namespace&gt;::Defaults](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：207；[cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：261；[cred::ui::ShowDevelopmentWorkspace](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：176；[cred::ui::&lt;anonymous-namespace&gt;::EnsureStore](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：64；[cred::ui::&lt;anonymous-namespace&gt;::Delete](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：381；[cred::ui::&lt;anonymous-namespace&gt;::SaveRow](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：243；[cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：47

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| Defaults新草稿 | 活动device/AI/账号集合、代理唯一候选、LOCALAPPDATA | 只构造draft/new ids，不写磁盘 | 局部FolderLoad，生成candidate只用于编辑 | 多候选留空；缺device/AI生成metadata id | 可共享查询，默认策略有领域所有者 | 不能将新草稿默认回填已有记录，不能从首个候选猜选 |
| Edit保存回调/SaveRow | before复制、fields限制、references、当前rev | 绝对path/必填/已应用只读→账号引用覆盖→EnsureStore→reload→CAS append | ShowFieldDialog同步期间借用捕获；保存后清planready和runtime观察 | 验证错误返回文字保留草稿；latest rev不符workspace_changed | 共用FieldDialog/writer；字段提取可共享 | 保存≠Apply，applied只读及设备账号绑定必须重验 |
| EnsureStore/legacy setup存计划 | 目标目录和已有contract | 仅缺失时CREATE_NEW写contract/data；legacy写独立setup plan | 文件Handle使用后关闭；不覆盖已有用户文件 | 创建写失败与reload契约失败分别报错；legacycatch固定write_failed | 创建缺失文本原语可共用 | 若改为事务/修复已有半文件属行为改进；当前不回滚部分创建 |
| Delete配置 | row/applied/controller/windows/account状态 | 确认后append tombstone并清selected/plan重新load | 只删配置记录不清理OS账号或profile | 应用配置未确认stopped/signed_out则阻止 | 共享append_delete | 删除配置不能等于卸载账号/ACL |

证据：[src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：207 逐候选政策和新ID生成，不写真实账号。；[src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：261 所属Edit在同步dialog生效；只读逐字段比较。；[src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：176 扫描时逐条校验目录/manifest大小和同源关系，无候选转到ShowIsolationSetup，有候选打开同步模态。；[src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：64 CREATE_NEW与现存contract载入，不自动覆盖。；[src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：381 applied+任何未关闭/注销状态阻止删除。；[src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：243 reload+latest revision匹配后走共享append。；[src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：47 legacy setup保存独立id=isolation计划，不执行Apply。；[src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：253 Edit先复制before，ShowFieldDialog成功后重置plan观察状态。

### runtime/DR13 记录动作与同步回调寿命

对应：[cred::ui::folder::ToggleShow](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：306；[cred::ui::folder::CommandResource](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：218；[cred::ui::folder::CommandUndo](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：124；[cred::ui::folder::CommandNetwork](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：201；[cred::ui::folder::CommandAiHttpAccess](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：248；[cred::ui::folder::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：82；[cred::ui::folder::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：67；[cred::ui::folder::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：113

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| 通用新增/编辑 | ActiveFile/SelectedCurrent与adapter | 先domain adapter；否则只读阻止→ShowRecordDialog→writer/commands→Reload | 同步UI捕获state，行/contract复制进dialog周期；不能转后台保留裸指针 | 取消不提交；失败原草稿留窗；投影写前ResolveCurrentRecord重读源 | 同步编辑上下文已共用 | 微lambda不是独立业务实现，不能为统计少函数消灭边界 |
| 显式显示/网络/资源/权限导航 | 非墓碑行、secret标记、稳定reference | SSH复制/展示audit或ShellExecute/同步SendMessage到根 | WorkspacePermissionRequest/ReferenceRequest栈值仅同步消息有效 | 缺行/限制/菜单取消早退；外部打开失败仅提示 | 可共享安全选择器/链接渲染 | 只读网络导航不等于秘密揭示或授权写入 |
| Undo确认 | 当前commands.Last与reload busy | 确认后UndoLast，成功Reload以Git/history特有key定位 | UndoLast内部持锁/CAS，不借用旧snapshot写 | 无历史/忙返回，撤销失败显示domain error | 确认壳可共用 | 不能把Undo实现为旧行覆盖，不能撤销secret/权限字段 |

证据：[src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：306 完整显式reveal与普通导航分支。；[src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：218 资源多选、copy_only、ShellExecute分别处理。；[src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：124 真正Undo委托commands，展示只做确认与结果。；[src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：201 secret network禁止显示，非普通open全放行。；[src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：248 先只读检查再限定ai-binding，同步发稳定ID。；[src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：82 CommandAdd的同步保存lambda，writer优先否则append_create。；[src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：67 DispatchWorkspaceEdit同步context.resolve，不可保留state到后台。；[src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：113 CommandEdit的空validator是submit_editor_draft协议占位，不是缺失业务验证。；[src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：44 ResolveCurrentRecord对投影row的file/id/rev/updated_ts重读核对。；[src/pipeline/L2-Common/L2_1-EditCommands.cpp](../../../src/pipeline/L2-Common/L2_1-EditCommands.cpp)：33 Remember/UndoLast只登记允许撤销的字段，写入仍走领域用例。

### runtime/DR14 投影选中项恢复的局部守卫

对应：[cred::ui::&lt;anonymous-namespace&gt;::ProjectionSelection::~ProjectionSelection](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：51；[cred::ui::&lt;anonymous-namespace&gt;::ProjectionSelection::ProjectionSelection](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：48

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| ProjectionSelection构造 | 列表selected item/top与state.rows | 保存object_name | 只borrow HWND/State，作用于同步load函数作用域 | 无selection保留空name | 可共享列表恢复数据结构 | 同名多行仍按现有最后匹配政策，不把object_name换成新ID |
| 离开同步作用域析构 | 更新后的rows/runtime/top | 重建RenderRecordList；runtime有行时恢复selection/top | 构造对象不拥有list/window，只保证同步借用；析构会触Win32 | empty或nonruntime无需滚动；不是异常吞噬器 | 可抽无业务过滤的selection-preserver | 不能让析构跨window销毁或异步函数返回 |

证据：[src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：51 析构重建UI并保留按object_name选中/旧top，有真实副作用。；[src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：48 只缓存同步调用前选择，不复制runtime所有权。

### runtime/DR15 计划、请求构造与正式授权的阶段区别

对应：[cred::plan_ai_grants](../../../src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp)：117；[cred::build_service_http_request](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：587；[createAuthorizationStages](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)：10；[cred::evaluate_grants](../../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp)：201

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| plan_ai_grants | 目录实体/active binding/profile/scope/model/资源rev | 生成draft grants与warnings，不写授权 | 本次聚合快照所有权在plan函数；返回owned JSON | 单binding错误warning后继续，输入/缺契约全局失败 | profile能力/字节词法可共享 | 计划内空allowed_devices/capabilities视不约束，不能替代运行时明示授权 |
| build_service_http_request | policy及input、秘密材料 | 白名单/相对路径/headers/body/query校验→最后注入auth→owned request | 返回request副本由调用方发送；保持body原字节 | 固定code; stream:null在前置允许后value&lt;bool&gt;仍可能抛类型错，单列现行边界 | 可共享纯词法/编码和bearer/header构造 | 它不执行网络/授权，不能用Node URL接受范围直接替换 |
| Node authorize | route.enforce_auth、active identity/binding、now、CLI grant | route模型→identity→binding/placement→grant；拒绝写HTTP，grant拒绝审计 | 工厂借查询/输出回调，每请求重查，不缓存allow | 不启用enforce_auth走既定兼容分支；grantCheck读取parsed.allow而非直接检测status | 共用跨语言测试向量/解析事实 | Node配置身份与Broker HMAC不一样；CLI检查不能从按钮可用性替代 |
| evaluate_grants | 已验证store/request/policy及trusted now | 顺序检验static/revoke/time/epoch/policy/constraints；任一grant可allow，否则排序诊断 | 纯值计算，无I/O写入 | usage2/load失败/default11/denial12/13各类；诊断近似候选不能授权 | scope/model子集原语已有共享 | 计划、预览和最终授权返回类型/信任来源不同，禁止合成万能CanExecute |

证据：[src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp)：117 完整scope/resource/profile/model校验及生成draft；不写grant。；[src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：587 完整输入到最终request及auth注入时点。；[src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)：10 Node工厂返回同步authorize，placement与grant子命令分层；enforce_auth兼容路径。；[src/pipeline/L1-Core/L1-GrantEvaluation.cpp](../../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp)：201 allow早返回与denial选择顺序完整展开。；[src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs)：184 授权与prepare成功后才创建上游。；[src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：773 input.value(stream,false)在null时会按JSON库类型错误抛出，不能默改false。

### runtime/DR16 只读引用图遍历与保密标签

对应：[cred::ui::&lt;anonymous-namespace&gt;::ResolveReferences](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：125

| 触发／分支 | 读取 | 写入／副作用 | 生命周期 | 失败 | 可共享 | 必须保留 |
|---|---|---|---|---|---|---|
| via/recursive/through | 当前contract/row与完整source、active visits | 构造目标列表，via最多一层；recursive BFS按file/id去重；through按file/id/field防环 | 只持本次FolderLoad对象指针；返回owned target含稳定身份 | 缺中间关系/循环跳过；不加载外部路径 | 可抽图遍历框架/visited记录 | relation含领域schema语义，不能把via/through当普通继承 |
| direct/inverse/wildcard/array/project/fallback | Restricted、字段匹配、目标实体唯一与墓碑 | 安全标签与物理来源；数组/通配要求全部可解析否则返回空 | 临时direct/scalar/fallback副本仅递归调用中存在 | 受限字段返回空；数组坏类型/缺目标整个分支失败 | 共用已存在field/unique_row查询 | 不允许部分返回改变当前all-or-nothing；project标签保护与inverse字段权限必须保留 |

证据：[src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：125 完整via/recursive/through/project/inverse/wildcard/array/fallback所有分支已读。；[src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：19 Restricted把secret/hidden分开取规则，并禁止受限标签和关联字段。

## 3. 单列的静态行为差异

以下是代码中可定位的差异，不等于完成故障注入或运行复现；不把改变错误处理伪装成等价复用。

- **runtime/DRF01** [src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：773 — stream字段前置检查仅拒非null非boolean，但后面input.value("stream",false)遇显式null仍可抛类型异常；复用不得悄悄改为false。需独立决定兼容/修错，不声称本批已修。
- **runtime/DRF02** [src/pipeline/L2-Common/L2_2-Platform.cpp](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：158 — 同步捕获忽略SetHandleInformation以及ReadFile/GetExitCodeProcess的细分失败；true不代表完整输出或exit query成功。不应包装成已可靠无损采集。
- **runtime/DRF03** [src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)：82 — grantCheck检查result.error并解析stdout，以parsed.allow===true判定；与placementAllows还检查result.status===0的策略不同，若统一CLI helper需保留或单独修订。

## 4. 待集中归并的设计选择

### events/E-D01

模态宿主是否把hard-coded editor save/cancel登记改为显式ModalOptions？现有行为矩阵已清楚，这属于接口形状选择而不是权限批准。

- 保留有限class登记；只减少调用方几何重复
- 由调用方明确传draft_owner/save/cancel和几何，保留现有RunModal唯一实现

### events/E-D02

只读任务槽未来允许throwing-move结果类型，还是以编译期约束限制当前noexcept类型？

- 加nothrow move约束并维持现有四种T
- 引入RAII worker票据确保交付异常仍End，并制定异常结果丢弃语义

### data/DQ-DATA-01

有限文件读取应如何按数据类型表达策略，既集中容量检查又保留secret预处理与资源错误？

- 小型read_bytes结果＋调用方独立预处理/错误映射
- 按数据类别构造不可变读取策略，明确容量与BOM/尾行规则

### data/DQ-DATA-02

公共字段/主表是否改为领域提供能力与可见性viewmodel，再由统一宿主渲染？

- 只提取现有纯谓词，保持现有宿主分支
- 扩展WorkspaceAdapter输出字段/动作能力，宿主不解释业务标记

### data/DQ-DATA-03

C++/Node模型、binding与结果成功条件的现有差异，是否先形成统一协议真值表后逐入口迁移？

- 维持现行差异并共用反例，明确各入口能力
- 选定严格统一输入/退出码语义，按行为变更迁移而不是等价重构

### data/DQ-DATA-04

普通契约和writer最大修订扫描的IO错误应如何与严格授权读取统一上报？两处当前没有结束后的in.bad检查，需单列失败政策。

- 先定义read-failed结果并拒绝部分文件，再统一调用者错误映射
- 先保留旧接口适配层，新增显式完整读取结果，分批迁移调用方

### runtime/DRQ01

是否保留同步cmd兼容包装并另建有明确错误/超时语义的新进程API？

- 保留旧API，只抽资源owner
- 新建ProcessResult/策略型API，逐Git消费者迁移

### runtime/DRQ02

共享页面布局/状态展示应由领域adapter声明区域与两轴运行状态，还是只复用小几何函数？

- 先只提取纯几何与现有表格
- 定义有限布局/状态描述，仍由领域维护业务条件

### runtime/DRQ03

子进程环境应继续兼容现有短暂父环境更改，还是单列并发改进为显式环境块？

- 保留现行行为仅抽restore owner
- 显式ChildEnvironment，单独验证缺失/空值/继承

### runtime/DRQ04

列表选择恢复应保留局部析构guard，还是改成显式恢复且先定义稳定身份？

- 窄同步guard并保留object_name规则
- 显式Restore接口，并另批讨论稳定key迁移

### runtime/DRQ05

关联解析是否值得统一为策略型只读图引擎？

- 保留现递归，提取重复唯一查询/匹配
- 显式RelationResolver策略，先建立各分支失败真值表

## 5. 方法与局限

**events**：展开全部57个源函数完整分支，并沿关键实际调用者/共同宿主核对同步回调、State所有者、取消/保存/销毁、权限和任务顺序。66对窗口候选逐对引用具体两端事件矩阵；不把窗口过程相似等同业务可互换。

- 本报告为静态代码与实际调用关系深审，不宣称完成Win32实机像素/故障注入验收。
- 未修改产品代码、未运行UI、真实账号/ACL/provider或构建。
- 父代理独立MSVC探针证明当前四种Result<T>移动无抛异常；此性质不证明所有内存不足路径或未来T的任意异常安全。常规未来回归放在proposal，不假列未决。

**data**：逐项阅读109个完整函数体；匿名回调展开所属函数。对JSONL、授权、HTTP和字段编辑进一步读取实际writer/调用方/共享转换器，按触发、输入、写入、生命周期、失败及可共享边界列矩阵。本次为静态设计深审，不声称运行时验证或形式化证明。

- 未执行产品、provider请求、真实账号/ACL或UI；已有测试存在不作为本次运行成功。
- 动态调度、Win32窗口消息和外部文件竞争不能靠静态代码证明没有缺陷；这里只据已读分支确定复用边界。
- shared-core表示限定片段具备设计复用条件，不表示已实现，也不自动批准把整段业务流程合并。

**runtime**：完整阅读76个分配函数体；lambda同时展开owner；按关键调用链补读Host身份/CloseWindows、Node上游入口和授权、Broker流sink、DesktopAccount execute、ReadTask与FolderController同步适配。矩阵描述当前真实分支及可共享部分，不做产品替换。

- 静态深审确认的是可共享边界与不能直接替换的分支差异，不是OS时序、像素或所有输入的运行等价证明。
- 没有运行真实账号、ACL、网络provider、UI或产品测试；未来实现时仍需按矩阵执行合成回归。
- 未修改产品或旧审阅；设计选择等待父代理合并后集中讨论，未声称用户批准。
