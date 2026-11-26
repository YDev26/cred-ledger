# 全量复用粗筛候选

> 文件版号：v1 · 状态：自动粗筛，非语义审核结论 · 来源：当前逐函数索引，由scripts/dev/generate-reuse-candidates.py生成。

当前1587个定义／匿名块全部参加1,258,491次两两比较，产生1196对粗筛候选，涉及781个函数；另外806个规则未命中，仍保留完整名单。没有每函数前三个截断；声明不计入。

候选中1017对不属于同一个旧职责组。名称、共同调用、完全相同函数体、带佐证结构相似、仅结构高度近似分别记证据；一对可以多次命中，通道计数不可相加。名称相同和分数高都不等于可替换。

跨语言及PowerShell使用名称／调用启发式；C++和JS结构比较在同语言内进行（C++头文件与实现同池）。匿名块也比较，微小函数可通过同名／完全相同函数体进入；不声称识别了动态、宏生成或编译器隐式函数。

[完整JSON与每函数命中表](../../guide/reuse-candidates.json) · [已有职责对照](CRED-FUNCTION-SIMILARITY.md) · [核对及替换设计](CRED-REUSE-REPLACEMENT-PLAN.md)

## 候选对

| 候选ID | 函数A | 函数B | 命中依据 | 旧职责组 |
|---|---|---|---|---|
| P-d8a73dfe24e80c5d | [cred::ui::&lt;anonymous-namespace&gt;::Require](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：34 | [&lt;anonymous-namespace&gt;::Require](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：30 | exact_body, same_name, shape_supported；shape=1.0 | 无 |
| P-76e8ec6890604625 | [cred::&lt;anonymous-namespace&gt;::HasAction](../../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp)：19 | [cred::&lt;anonymous-namespace&gt;::HasAction](../../../src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp)：47 | same_name, name_words, shape_supported；shape=0.8224 | 无 |
| P-8c0dfef91d7554e8 | [cred::cred_keys_dir](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：133 | [cred::cred_audit_dir](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：150 | name_words, call_pattern, shape_supported；shape=0.7519 | 无 |
| P-7856c6311cb2e151 | [cred::&lt;anonymous-namespace&gt;::ReadString](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：316 | [cred::&lt;anonymous-namespace&gt;::ReadStringArray](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：350 | name_words, call_pattern, shape_supported；shape=0.7015 | 无 |
| P-b3b059da670e389a | [cred::ui::&lt;anonymous-namespace&gt;::ShowTextDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp)：100 | [cred::ui::ShowAiAccessDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：283 | name_words, call_pattern, shape_supported；shape=0.6601 | 无 |
| P-1d4e505695a88479 | [cred::ui::&lt;anonymous-namespace&gt;::Contains](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：52 | [cred::&lt;anonymous-namespace&gt;::Contains](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：44 | same_name, shape_supported；shape=1.0 | 无 |
| P-1d7c0e5a0035ac52 | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：302 | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：265 | exact_body, shape_supported；shape=1.0 | 无 |
| P-55f63dd0599da539 | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-EditCommands.cpp)：68 | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-EditCommands.cpp)：70 | exact_body, shape_only_weak；shape=1.0 | 无 |
| P-6a21ff6b73241240 | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：186 | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：265 | exact_body, shape_supported；shape=1.0 | 无 |
| P-99ddad5b8b9891a1 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：192 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：218 | exact_body, shape_supported；shape=1.0 | 无 |
| P-c54589cbf0f353bc | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：601 | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp)：21 | exact_body, shape_supported；shape=1.0 | 无 |
| P-d84b59787146490b | [cred::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：476 | [cred::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：615 | exact_body, shape_supported；shape=1.0 | 无 |
| P-e5396d80486c9ff1 | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：186 | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：302 | exact_body, shape_supported；shape=1.0 | 无 |
| P-ff5f87444fa73e61 | [cred::ui::&lt;anonymous-namespace&gt;::Selection](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：124 | [cred::ui::&lt;anonymous-namespace&gt;::Selected](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：76 | exact_body, shape_supported；shape=1.0 | 无 |
| P-dff5429ce3e2a2c6 | [cred::Result::operator*](../../../src/pipeline/L1-Core/L1-Result.h)：43 | [cred::Result::value](../../../src/pipeline/L1-Core/L1-Result.h)：61 | exact_body, shape_supported；shape=0.9818 | 无 |
| P-2570f2dd733d6154 | [cred::ui::WorkspaceFieldFor](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：99 | [cred::ui::WorkspaceActionFor](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：120 | name_words, shape_supported；shape=0.9808 | 无 |
| P-fd11019ef6998013 | [cred::Result::operator*](../../../src/pipeline/L1-Core/L1-Result.h)：39 | [cred::Result::value](../../../src/pipeline/L1-Core/L1-Result.h)：57 | exact_body, shape_supported；shape=0.9767 | 无 |
| P-65facddd16cc4ec2 | [cred::Result::operator-&gt;](../../../src/pipeline/L1-Core/L1-Result.h)：48 | [cred::Result::operator-&gt;](../../../src/pipeline/L1-Core/L1-Result.h)：52 | exact_body, shape_supported；shape=0.9545 | 无 |
| P-9d9b22c4551f56b8 | [cred::Result::operator*](../../../src/pipeline/L1-Core/L1-Result.h)：35 | [cred::Result::operator*](../../../src/pipeline/L1-Core/L1-Result.h)：39 | exact_body, shape_supported；shape=0.9524 | 无 |
| P-a955789bbd9f8755 | [cred::ui::&lt;anonymous-namespace&gt;::BindingIndexForId](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：151 | [cred::ui::&lt;anonymous-namespace&gt;::CandidateIndexForBinding](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：156 | name_words, shape_supported；shape=0.9362 | 无 |
| P-84b91b72a7a5c656 | [cred::Result::operator*](../../../src/pipeline/L1-Core/L1-Result.h)：35 | [cred::Result::value](../../../src/pipeline/L1-Core/L1-Result.h)：57 | exact_body, shape_supported；shape=0.9268 | 无 |
| P-b8a80717e1ac22c2 | [cred::handle_broker_request](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：744 | [cred::handle_broker_request_stream](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：751 | name_words, shape_supported；shape=0.9091 | 无 |
| P-bc4479604d75f9b5 | [cred::ui::folder::SelectedCurrentIndex](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：144 | [cred::ui::&lt;anonymous-namespace&gt;::NetworkSelectedIndex](../../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp)：57 | name_words, shape_supported；shape=0.898 | 无 |
| P-7c77ccdad919245d | [cred::ui::CreateContractActions](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：30 | [cred::ui::CreateContractFields](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：97 | name_words, shape_supported；shape=0.8951 | 无 |
| P-9536379f22b5beea | [cred::ui::FeatureForPage](../../../src/pipeline/L2-Common/L2_3-AppActions.cpp)：32 | [cred::ui::FeatureForCommand](../../../src/pipeline/L2-Common/L2_3-AppActions.cpp)：36 | name_words, shape_supported；shape=0.8354 | 无 |
| P-d8fc579f88f7cd6e | [cred::read_machine_alias](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：77 | [cred::read_audit_directory](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：139 | call_pattern, shape_supported；shape=0.7818 | 无 |
| P-477442d9a52f7607 | [cred::executable_directory](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：120 | [cred::ui::WorkspaceTemplateFolder](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：75 | call_pattern, shape_supported；shape=0.7712 | 无 |
| P-8e3fef0a970bc8e8 | [cred::ui::ShowGatewayDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：278 | [cred::ui::&lt;anonymous-namespace&gt;::ShowSetupReview](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：168 | call_pattern, shape_supported；shape=0.7634 | 无 |
| P-95b150f3a61508cf | [cred::&lt;anonymous-namespace&gt;::ValidateIssueCandidate](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：202 | [cred::&lt;anonymous-namespace&gt;::ValidateRevokeCandidate](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：214 | name_words, shape_supported；shape=0.7614 | 无 |
| P-834591febfc2dc4c | [cred::ui::&lt;anonymous-namespace&gt;::ShowTextDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp)：100 | [cred::ui::ShowGitHelperDialog](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：126 | call_pattern, shape_supported；shape=0.7606 | 无 |
| P-1ade9921e6438bd6 | [cred::LogWrite](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：219 | [cred::LogWrite](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：228 | name_words, shape_supported；shape=0.7568 | 无 |
| P-48372a2d2ce3387c | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：92 | [cred::ui::&lt;anonymous-namespace&gt;::LayoutDevelopment](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：115 | call_pattern, shape_supported；shape=0.75 | 无 |
| P-3442aa578c5c372d | [cred::ui::folder::IsSecretDetailField](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：88 | [cred::ui::folder::DetailFieldLabel](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：93 | name_words, shape_supported；shape=0.7083 | 无 |
| P-86acd9295cca327f | [cred::ui::CreateAppWindow](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：838 | [cred::ui::CreateAppWindow](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：840 | name_words, shape_supported；shape=0.6857 | 无 |
| P-f67ff7f92e86037c | [cred::ui::ShowRequestAuditDialog](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：137 | [cred::ui::ShowGitHelperDialog](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：126 | call_pattern, shape_supported；shape=0.6851 | 无 |
| P-17911cf6462d9940 | [cred::ui::ShowRequestAuditDialog](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：137 | [cred::ui::&lt;anonymous-namespace&gt;::ShowSetupReview](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：168 | call_pattern, shape_supported；shape=0.6782 | 无 |
| P-5d74b2c019b3dda1 | [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.cpp)：38 | [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp)：45 | call_pattern, shape_supported；shape=0.668 | 无 |
| P-ed690cd082b55b88 | [cred::ui::ShowHistory](../../../src/pipeline/L3_1-Credentials/L4_1_3-HistoryDialog.cpp)：128 | [cred::ui::&lt;anonymous-namespace&gt;::ShowTextDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp)：100 | call_pattern, shape_supported；shape=0.6645 | 无 |
| P-ee17db8c887fd1a4 | [cred::ui::ShowRequestAuditDialog](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：137 | [cred::ui::&lt;anonymous-namespace&gt;::ShowTextDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp)：100 | call_pattern, shape_supported；shape=0.6623 | 无 |
| P-9e0a156d3e1c7191 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：10 | [cred::ui::&lt;anonymous-namespace&gt;::LayoutDevelopment](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：115 | call_pattern, shape_supported；shape=0.6601 | 无 |
| P-2d71f6d5f73645fe | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：10 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：23 | same_name, call_pattern；shape=0.6573 | 无 |
| P-7e716d996999c1bf | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：19 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：92 | same_name, call_pattern；shape=0.6534 | 无 |
| P-6ffbb786dfc2e39b | [cred::&lt;anonymous-namespace&gt;::ReadString](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：63 | [cred::&lt;anonymous-namespace&gt;::ReadStringArray](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：112 | name_words, call_pattern；shape=0.6184 | 无 |
| P-a2c9233df344753a | [cred::&lt;anonymous-namespace&gt;::ReadString](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：63 | [cred::&lt;anonymous-namespace&gt;::ReadStringArray](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：350 | name_words, call_pattern；shape=0.6125 | 无 |
| P-701159ac9c6e4a6e | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：10 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：92 | same_name, call_pattern；shape=0.6014 | 无 |
| P-c57369ad350f6193 | [cred::&lt;anonymous-namespace&gt;::string_array](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：67 | [cred::&lt;anonymous-namespace&gt;::ReadStringArray](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：112 | name_words, call_pattern；shape=0.6008 | 无 |
| P-ddb31199b5b9eea9 | [cred::ui::ShowGatewayDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：278 | [cred::ui::ShowAiAccessDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：283 | name_words, call_pattern；shape=0.5915 | 无 |
| P-cb00875a3168ebc3 | [cred::ui::&lt;anonymous-namespace&gt;::ShowTextDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp)：100 | [cred::ui::ShowGatewayDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：278 | name_words, call_pattern；shape=0.5755 | 无 |
| P-9571c8e7fadcaf4b | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：10 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：19 | same_name, call_pattern；shape=0.567 | 无 |
| P-c325d442fc5e5c67 | [&lt;anonymous-namespace&gt;::command_service_upsert](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：722 | [&lt;anonymous-namespace&gt;::command_placement_upsert](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：758 | name_words, call_pattern；shape=0.5594 | 无 |
| P-138b011be7e1c5c0 | [cred::ui::ShowNetworkDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp)：365 | [cred::ui::ShowAiAccessDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：283 | name_words, call_pattern；shape=0.5337 | 无 |
| P-178c735975668d74 | [&lt;anonymous-namespace&gt;::command_credential_upsert](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：665 | [&lt;anonymous-namespace&gt;::command_service_upsert](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：722 | name_words, call_pattern；shape=0.533 | 无 |
| P-fcdf49351173a03f | [cred::&lt;anonymous-namespace&gt;::string_array](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：67 | [cred::&lt;anonymous-namespace&gt;::ReadStringArray](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：350 | name_words, call_pattern；shape=0.5288 | 无 |
| P-2a60456ed9751f88 | [cred::&lt;anonymous-namespace&gt;::ReadStringArray](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：112 | [cred::&lt;anonymous-namespace&gt;::ReadString](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：316 | name_words, call_pattern；shape=0.5155 | 无 |
| P-546b28038d3d26b5 | [&lt;anonymous-namespace&gt;::command_credential_upsert](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：665 | [&lt;anonymous-namespace&gt;::command_placement_upsert](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：758 | name_words, call_pattern；shape=0.5113 | 无 |
| P-c9bcb2f19fc391c8 | [cred::&lt;anonymous-namespace&gt;::ParseHttpsUrl](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：47 | [cred::&lt;anonymous-namespace&gt;::ParseHttpsRemote](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：71 | name_words, call_pattern；shape=0.5084 | 无 |
| P-c50725bddd794c98 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：23 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：92 | same_name, call_pattern；shape=0.5029 | 无 |
| P-a1a4e510997d06e8 | [&lt;anonymous-namespace&gt;::command_grant_issue](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：384 | [&lt;anonymous-namespace&gt;::command_grant_revoke](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：418 | name_words, call_pattern；shape=0.4912 | 无 |
| P-391da25fc1890015 | [cred::ui::ShowNetworkDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp)：365 | [cred::ui::&lt;anonymous-namespace&gt;::ShowTextDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp)：100 | name_words, call_pattern；shape=0.4776 | 无 |
| P-4f2e76ea631eea42 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：75 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：36 | same_name, call_pattern；shape=0.4674 | 无 |
| P-25766198a63cbed2 | [cred::ui::CreateFolderView](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1133 | [cred::ui::CreateDevelopmentView](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：507 | name_words, call_pattern；shape=0.4656 | 无 |
| P-890bf623d4ad5ab3 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：157 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：18 | same_name_weak, call_pattern；shape=0.4551 | 无 |
| P-f5b8b7e0ae1d3d52 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：75 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：182 | same_name, call_pattern；shape=0.4426 | 无 |
| P-788a91a62fbe10ab | [cred::ui::ShowNetworkDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp)：365 | [cred::ui::ShowGatewayDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：278 | name_words, call_pattern；shape=0.4217 | 无 |
| P-b27c8202f4495636 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：23 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：36 | same_name, call_pattern；shape=0.4106 | 无 |
| P-a1faefc30e5d0780 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：157 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：30 | same_name_weak, call_pattern；shape=0.3862 | 无 |
| P-ca3a62708d6b73b2 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：18 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：30 | same_name_weak, call_pattern；shape=0.3742 | 无 |
| P-dc50e5fde0808704 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：75 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：72 | same_name, call_pattern；shape=0.3597 | 无 |
| P-42e305dd928ba230 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：72 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：182 | same_name, call_pattern；shape=0.3402 | 无 |
| P-00127869de179974 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：19 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：36 | same_name, call_pattern | 无 |
| P-0a6917a6587da1f6 | [cred::ui::CurrentFolderRow](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1205 | [cred::ui::CurrentFolderCollection](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1212 | name_words, call_pattern | 无 |
| P-0f340c555a72b3e5 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：19 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：23 | same_name, call_pattern | 无 |
| P-11cd092161a18207 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：72 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：23 | same_name, call_pattern | 无 |
| P-17def2b8f2ae50ed | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：552 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：182 | same_name, call_pattern | 无 |
| P-1fa06abed390c0c9 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：19 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：182 | same_name, call_pattern | 无 |
| P-20714b8e945a3800 | [cred::append_restore](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1076 | [cred::append_history_restore](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1084 | name_words, call_pattern | 无 |
| P-2211a68c793cf910 | [cred::AppContext::AppContext](../../../src/pipeline/L2-Common/L2_2-AppContext.cpp)：13 | [cred::AppContext::AppContext](../../../src/pipeline/L2-Common/L2_2-AppContext.h)：17 | same_name, name_words | 无 |
| P-29fd1c97cdde23bd | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：75 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：23 | same_name, call_pattern | 无 |
| P-2e0fdb23218f3692 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：23 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：392 | same_name, call_pattern | 无 |
| P-40597fb484f320f7 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：72 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：36 | same_name, call_pattern | 无 |
| P-4601bcdc6b0fa8b5 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：182 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：392 | same_name, call_pattern | 无 |
| P-5d870c04cc54dbe6 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：75 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：392 | same_name, call_pattern | 无 |
| P-5e9a8d819807f27f | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：182 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：92 | same_name, call_pattern | 无 |
| P-5fcc73e52280ecf0 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：75 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：10 | same_name, call_pattern | 无 |
| P-7023ee397366a9c5 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：10 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：182 | same_name, call_pattern | 无 |
| P-74cfbd53e9c9f590 | [cred::ui::theme::DpiScope::DpiScope](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：101 | [cred::ui::theme::DpiScope::DpiScope](../../../src/pipeline/L2-Common/L2_3-UiTheme.h)：35 | same_name, name_words | 无 |
| P-7c0c16e1add8eafe | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：10 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：36 | same_name, call_pattern | 无 |
| P-81cba22a49bec492 | [cred::ui::ProxyRuntime::CloseManagement](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：72 | [cred::ui::&lt;anonymous-namespace&gt;::CloseManagement](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：452 | same_name, name_words | 无 |
| P-83cb0769b98f00d2 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：10 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：392 | same_name, call_pattern | 无 |
| P-88c69eb34a61e386 | [cred::ui::CreateFolderView](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1133 | [cred::ui::CreateWelcomeView](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：333 | name_words, call_pattern | 无 |
| P-8cbf5f233292ed46 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：72 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：392 | same_name, call_pattern | 无 |
| P-8ed1323ec24ee61a | [cred::StreamRedactor::StreamRedactor](../../../src/pipeline/L1-Core/L1-StreamRedactor.cpp)：10 | [cred::StreamRedactor::StreamRedactor](../../../src/pipeline/L1-Core/L1-StreamRedactor.h)：20 | same_name, name_words | 无 |
| P-9d47569e6f394a60 | [cred::ScopedLogTimer::ScopedLogTimer](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：233 | [cred::ScopedLogTimer::ScopedLogTimer](../../../src/pipeline/L2-Common/L2_2-Log.h)：48 | same_name, name_words | 无 |
| P-a70702dc610e4988 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：19 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：392 | same_name, call_pattern | 无 |
| P-b7dfede65f25b619 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：72 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：10 | same_name, call_pattern | 无 |
| P-bbc0159cf7c522fd | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：153 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：92 | same_name, call_pattern | 无 |
| P-c6280ff7355dfe53 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：72 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：19 | same_name, call_pattern | 无 |
| P-d0baa13ad3d4378d | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：552 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：92 | same_name, call_pattern | 无 |
| P-d306900e62c1ba45 | [cred::ui::controls::DangerButton](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：140 | [cred::ui::theme::DangerButton](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：210 | same_name, name_words | 无 |
| P-e40d83c74c4873b9 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：75 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：19 | same_name, call_pattern | 无 |
| P-e7bb618976e36826 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：75 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：92 | same_name, call_pattern | 无 |
| P-ed20ae9ccfce6bd4 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：72 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：92 | same_name, call_pattern | 无 |
| P-f25e2d2681af9f05 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：92 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：392 | same_name, call_pattern | 无 |
| P-f9c8aebb14546d68 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：23 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：182 | same_name, call_pattern | 无 |
| P-011cf0eb3139f21b | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：186 | [cred::pipeline::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-JsonlReader.cpp)：19 | shape_only_weak；shape=1.0 | 无 |
| P-0eb4298734c13260 | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：849 | [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：71 | shape_only_weak；shape=1.0 | 无 |
| P-2293b5f88fa6edb5 | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：45 | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：302 | shape_only_weak；shape=1.0 | 无 |
| P-240c60be54a3af8f | [cred::&lt;lambda&gt;](../../../src/pipeline/L1-Core/L1-Text.h)：11 | [cred::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：615 | shape_supported；shape=1.0 | 无 |
| P-365aadfa3eeb25c9 | [cred::&lt;lambda&gt;](../../../src/pipeline/L1-Core/L1-Text.h)：11 | [cred::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：476 | shape_supported；shape=1.0 | 无 |
| P-49ac13995a658383 | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：186 | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：52 | shape_only_weak；shape=1.0 | 无 |
| P-542ddea05fb32d3b | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：302 | [cred::pipeline::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-JsonlReader.cpp)：19 | shape_only_weak；shape=1.0 | 无 |
| P-54d0b75a3f2f5951 | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：265 | [cred::pipeline::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-JsonlReader.cpp)：19 | shape_only_weak；shape=1.0 | 无 |
| P-5663151c35637906 | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：52 | [cred::pipeline::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-JsonlReader.cpp)：19 | shape_only_weak；shape=1.0 | 无 |
| P-707f7e57bd14884d | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：105 | [cred::ui::folder::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：910 | shape_only_weak；shape=1.0 | 无 |
| P-74bea69444695884 | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：45 | [cred::pipeline::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-JsonlReader.cpp)：19 | shape_supported；shape=1.0 | 无 |
| P-756db4f67db17038 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：20 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：44 | shape_only_weak；shape=1.0 | 无 |
| P-a195b36b137486a6 | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：45 | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：265 | shape_only_weak；shape=1.0 | 无 |
| P-a1a0b04ae4f08467 | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：52 | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：265 | shape_only_weak；shape=1.0 | 无 |
| P-ad8905def78729b1 | [cred::&lt;anonymous-namespace&gt;::HasAction](../../../src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp)：47 | [cred::&lt;anonymous-namespace&gt;::Contains](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：44 | shape_only_weak；shape=1.0 | 无 |
| P-afc1be0c49529916 | [cred::AppContext::audit_dir](../../../src/pipeline/L2-Common/L2_2-AppContext.cpp)：18 | [cred::AppContext::log_path](../../../src/pipeline/L2-Common/L2_2-AppContext.cpp)：23 | shape_only_weak；shape=1.0 | 无 |
| P-b11700a5799f2a19 | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：45 | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：52 | shape_only_weak；shape=1.0 | 无 |
| P-b77a3418913a0c96 | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：302 | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：52 | shape_only_weak；shape=1.0 | 无 |
| P-dff441a2cd74729b | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：45 | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：186 | shape_only_weak；shape=1.0 | 无 |
| P-e136765e281a93fe | [cred::is_required_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：76 | [cred::ui::&lt;anonymous-namespace&gt;::StepContains](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：98 | shape_only_weak；shape=1.0 | 无 |
| P-e786a92dc35184e1 | [cred::&lt;anonymous-namespace&gt;::HasAction](../../../src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp)：47 | [cred::ui::&lt;anonymous-namespace&gt;::Contains](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：52 | shape_only_weak；shape=1.0 | 无 |
| P-47ecad79f201c0ca | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-EditCommands.cpp)：68 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：558 | shape_only_weak；shape=0.9677 | 无 |
| P-7f97509f7f6c9164 | [cred::&lt;anonymous-namespace&gt;::Invalid](../../../src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp)：22 | [cred::&lt;anonymous-namespace&gt;::Denied](../../../src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp)：67 | shape_only_weak；shape=0.9677 | 无 |
| P-d7b45350c367fb51 | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-EditCommands.cpp)：70 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：558 | shape_only_weak；shape=0.9677 | 无 |
| P-98cdcce4f380bd13 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：201 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：214 | shape_supported；shape=0.9643 | 无 |
| P-afb2e0879fc99ef5 | [cred::find_folder_file](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：591 | [cred::&lt;anonymous-namespace&gt;::FindGrant](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：178 | shape_supported；shape=0.9608 | 无 |
| P-ada49a03e2d38c60 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：55 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：59 | shape_supported；shape=0.9593 | 无 |
| P-27bcb64812a21beb | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：72 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：89 | shape_supported；shape=0.9545 | 无 |
| P-22f4c9afca5370c0 | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：608 | [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：161 | shape_only_weak；shape=0.9524 | 无 |
| P-4a5a43b86bce2e21 | [cred::is_secret_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：60 | [cred::&lt;anonymous-namespace&gt;::any_current_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：223 | shape_supported；shape=0.9385 | 无 |
| P-cf55aec13b7484e0 | [cred::&lt;anonymous-namespace&gt;::is_hidden_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：183 | [cred::&lt;anonymous-namespace&gt;::any_current_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：223 | shape_supported；shape=0.9385 | 无 |
| P-85a36448f8ddc7d2 | [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-AppIcon.cpp)：25 | [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-AppIcon.cpp)：26 | shape_supported；shape=0.9355 | 无 |
| P-3e826dd793960706 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：20 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：218 | shape_only_weak；shape=0.9302 | 无 |
| P-598ffa4f4155a01f | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：44 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：192 | shape_supported；shape=0.9302 | 无 |
| P-ad7c7ad312c00ae1 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：20 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：192 | shape_only_weak；shape=0.9302 | 无 |
| P-d29a419674a63ac0 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：44 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：218 | shape_supported；shape=0.9302 | 无 |
| P-e4eca7242057ca5d | [cred::&lt;anonymous-namespace&gt;::all_digits](../../../src/pipeline/L1-Core/L1-Utc.cpp)：11 | [cred::&lt;anonymous-namespace&gt;::IsToken](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：27 | shape_only_weak；shape=0.9273 | 无 |
| P-40c6e10344c47209 | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：849 | [cred::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：702 | shape_only_weak；shape=0.9231 | 无 |
| P-49f870a3c0dbe71f | [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：71 | [cred::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：702 | shape_only_weak；shape=0.9231 | 无 |
| P-0be6a959214de6ea | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：73 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：89 | shape_supported；shape=0.9213 | 无 |
| P-8230926e17f2cca4 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：72 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：73 | shape_supported；shape=0.9213 | 无 |
| P-9fa3eaf5fe4562b9 | [cred::&lt;anonymous-namespace&gt;::ValidPlacementState](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：152 | [cred::&lt;anonymous-namespace&gt;::OperationRequiresAuth](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：51 | shape_only_weak；shape=0.92 | 无 |
| P-90e64d47759dc662 | [cred::&lt;anonymous-namespace&gt;::is_hidden_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：183 | [cred::has_folder_entity](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：607 | shape_supported；shape=0.9194 | 无 |
| P-dd41b33f34cb2074 | [cred::is_secret_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：60 | [cred::has_folder_entity](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：607 | shape_supported；shape=0.9194 | 无 |
| P-3720af9cfea391a6 | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-EditCommands.cpp)：57 | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-EditCommands.cpp)：65 | shape_only_weak；shape=0.9091 | 无 |
| P-99ef0a53e161bf70 | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-EditCommands.cpp)：57 | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：608 | shape_only_weak；shape=0.9091 | 无 |
| P-d344cbee6768e4e9 | [cred::&lt;anonymous-namespace&gt;::any_current_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：223 | [cred::has_folder_entity](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：607 | shape_supported；shape=0.9091 | 无 |
| P-9e1b5afe30771120 | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-EditCommands.cpp)：65 | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：608 | shape_only_weak；shape=0.9048 | 无 |
| P-25eb2cf3fbbc25fe | [cred::&lt;anonymous-namespace&gt;::IsReservedKey](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：88 | [cred::ui::&lt;anonymous-namespace&gt;::Terminal](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：21 | shape_only_weak；shape=0.9032 | 无 |
| P-622bd19079f1eeac | [cred::&lt;anonymous-namespace&gt;::ProfileAllowsProxyExec](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：55 | [cred::ui::&lt;anonymous-namespace&gt;::Terminal](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：21 | shape_only_weak；shape=0.9032 | 无 |
| P-83c4a3858ebce7f3 | [cred::&lt;anonymous-namespace&gt;::ProfileAllowsProxyExec](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：55 | [cred::&lt;anonymous-namespace&gt;::is_known_operation](../../../src/pipeline/L3_4-Git/L4_4_2-GitCredential.cpp)：14 | shape_only_weak；shape=0.9032 | 无 |
| P-993d2a4427f161c9 | [cred::&lt;anonymous-namespace&gt;::IsReservedKey](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：88 | [cred::&lt;anonymous-namespace&gt;::is_known_operation](../../../src/pipeline/L3_4-Git/L4_4_2-GitCredential.cpp)：14 | shape_only_weak；shape=0.9032 | 无 |
| P-ab73106dab405df9 | [cred::&lt;anonymous-namespace&gt;::is_known_operation](../../../src/pipeline/L3_4-Git/L4_4_2-GitCredential.cpp)：14 | [cred::ui::&lt;anonymous-namespace&gt;::Terminal](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：21 | shape_only_weak；shape=0.9032 | 无 |
| P-f339aca037cc1f5d | [cred::&lt;anonymous-namespace&gt;::IsReservedKey](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：88 | [cred::&lt;anonymous-namespace&gt;::ProfileAllowsProxyExec](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：55 | shape_only_weak；shape=0.9032 | 无 |
| P-08279b6390145269 | [cred::ui::theme::Px](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：111 | [cred::ui::theme::Logical](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：112 | shape_supported；shape=0.9 | 无 |
| P-a549301c483441a6 | [cred::&lt;anonymous-namespace&gt;::ValidId](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：94 | [cred::&lt;anonymous-namespace&gt;::IsQueryKey](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：35 | shape_supported；shape=0.8824 | 无 |
| P-4b9fe43a530033a5 | [cred::&lt;anonymous-namespace&gt;::IsToken](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：27 | [cred::&lt;anonymous-namespace&gt;::IsValidNonce](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：95 | shape_supported；shape=0.8741 | 无 |
| P-3900e9058288f8f1 | [cred::ui::controls::SetText](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：177 | [cred::ui::&lt;anonymous-namespace&gt;::NetworkSetStatus](../../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp)：53 | shape_supported；shape=0.871 | 无 |
| P-dd95b1815d27ccc2 | [cred::Result::operator-&gt;](../../../src/pipeline/L1-Core/L1-Result.h)：52 | [cred::Result::value](../../../src/pipeline/L1-Core/L1-Result.h)：57 | shape_supported；shape=0.8636 | 无 |
| P-5d8282a3f352ceba | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：36 | [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：50 | shape_supported；shape=0.8627 | 无 |
| P-56a825db9bd5e383 | [cred::json_string](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：32 | [cred::json_true](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：37 | shape_supported；shape=0.8553 | 无 |
| P-1dcde2b1cadca463 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：55 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：63 | shape_supported；shape=0.8475 | 无 |
| P-4dc29841ada1469b | [cred::Result::operator*](../../../src/pipeline/L1-Core/L1-Result.h)：39 | [cred::Result::operator-&gt;](../../../src/pipeline/L1-Core/L1-Result.h)：52 | shape_supported；shape=0.8444 | 无 |
| P-4c664b086200c55b | [cred::&lt;anonymous-namespace&gt;::ValidPlacementId](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：141 | [cred::&lt;anonymous-namespace&gt;::IsQueryKey](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：35 | shape_supported；shape=0.8409 | 无 |
| P-b8da381cffb2cbc9 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：59 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：63 | shape_supported；shape=0.8376 | 无 |
| P-022723aa5428cb03 | [cred::ui::ProxyInstance::Busy](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h)：21 | [cred::ui::ProxyRuntime::RetainHost](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h)：51 | shape_supported；shape=0.8302 | 无 |
| P-22465d1de5875fab | [cred::Result::operator*](../../../src/pipeline/L1-Core/L1-Result.h)：35 | [cred::Result::operator-&gt;](../../../src/pipeline/L1-Core/L1-Result.h)：48 | shape_supported；shape=0.8293 | 无 |
| P-c83797d3cec369e5 | [cred::&lt;anonymous-namespace&gt;::IsQueryKey](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：35 | [cred::&lt;anonymous-namespace&gt;::IsValidNonce](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：95 | shape_supported；shape=0.8228 | 无 |
| P-212c7fd8c4a1d81b | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：633 | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：62 | shape_supported；shape=0.8214 | 无 |
| P-d364ddbe81ab19cb | [cred::&lt;anonymous-namespace&gt;::OperationRequiresAuth](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：51 | [cred::&lt;anonymous-namespace&gt;::is_known_operation](../../../src/pipeline/L3_4-Git/L4_4_2-GitCredential.cpp)：14 | shape_supported；shape=0.8214 | 无 |
| P-a7ca23b81db6d364 | [cred::ui::&lt;anonymous-namespace&gt;::T](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：41 | [cred::ui::&lt;anonymous-namespace&gt;::Text](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：50 | shape_supported；shape=0.8182 | 无 |
| P-2485d8b3b52d3cbd | [cred::&lt;anonymous-namespace&gt;::KnownKind](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：122 | [cred::&lt;anonymous-namespace&gt;::KnownCategory](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：129 | shape_supported；shape=0.8154 | 无 |
| P-5681c0fdf60140c9 | [cred::Result::operator-&gt;](../../../src/pipeline/L1-Core/L1-Result.h)：48 | [cred::Result::value](../../../src/pipeline/L1-Core/L1-Result.h)：57 | shape_supported；shape=0.8095 | 无 |
| P-8e860339a97aa147 | [cred::is_secret_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：60 | [cred::is_public_label_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：65 | shape_supported；shape=0.8092 | 无 |
| P-72072daeec4f8c83 | [cred::capture_command](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：195 | [cred::ui::&lt;anonymous-namespace&gt;::W](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：42 | shape_supported；shape=0.8 | 无 |
| P-a384e4c0d8b1a7f7 | [cred::ShutdownLog](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：159 | [cred::LogEnabled](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：166 | shape_supported；shape=0.7941 | 无 |
| P-9732404677e1aff4 | [cred::is_public_label_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：65 | [cred::&lt;anonymous-namespace&gt;::is_hidden_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：183 | shape_supported；shape=0.7939 | 无 |
| P-f43f7f329891093b | [cred::Result::value_or](../../../src/pipeline/L1-Core/L1-Result.h)：70 | [cred::Result::value_or](../../../src/pipeline/L1-Core/L1-Result.h)：73 | shape_supported；shape=0.7931 | 无 |
| P-20423d59533c9033 | [cred::&lt;anonymous-namespace&gt;::ValidId](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：94 | [cred::&lt;anonymous-namespace&gt;::IsValidNonce](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：95 | shape_supported；shape=0.7927 | 无 |
| P-523e82477cdc95cf | [cred::Result::operator*](../../../src/pipeline/L1-Core/L1-Result.h)：35 | [cred::Result::operator*](../../../src/pipeline/L1-Core/L1-Result.h)：43 | shape_supported；shape=0.7917 | 无 |
| P-ba32f6bd84bb830a | [cred::Result::operator*](../../../src/pipeline/L1-Core/L1-Result.h)：39 | [cred::Result::operator-&gt;](../../../src/pipeline/L1-Core/L1-Result.h)：48 | shape_supported；shape=0.7907 | 无 |
| P-c65ed257791e1ff2 | [cred::Result::operator*](../../../src/pipeline/L1-Core/L1-Result.h)：35 | [cred::Result::operator-&gt;](../../../src/pipeline/L1-Core/L1-Result.h)：52 | shape_supported；shape=0.7907 | 无 |
| P-c22db39ea7cf54aa | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp)：21 | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：39 | shape_supported；shape=0.7857 | 无 |
| P-d4a04af06ea6e767 | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：601 | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：39 | shape_supported；shape=0.7857 | 无 |
| P-1e05639b0e0ab6c7 | [cred::&lt;anonymous-namespace&gt;::IsToken](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：27 | [cred::&lt;anonymous-namespace&gt;::IsQueryKey](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：35 | shape_supported；shape=0.766 | 无 |
| P-abf89f5c195f3a19 | [cred::Result::operator*](../../../src/pipeline/L1-Core/L1-Result.h)：35 | [cred::Result::value](../../../src/pipeline/L1-Core/L1-Result.h)：61 | shape_supported；shape=0.766 | 无 |
| P-c64a112d183152fe | [cred::&lt;anonymous-namespace&gt;::HasAction](../../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp)：19 | [cred::has_folder_entity](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：607 | shape_supported；shape=0.7652 | 无 |
| P-093ffca235e984bb | [cred::&lt;anonymous-namespace&gt;::ValidPlacementId](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：141 | [cred::&lt;anonymous-namespace&gt;::IsValidNonce](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：95 | shape_supported；shape=0.7647 | 无 |
| P-174fbd8874774bd3 | [cred::is_public_label_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：65 | [cred::&lt;anonymous-namespace&gt;::any_current_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：223 | shape_supported；shape=0.7626 | 无 |
| P-0771037747769b92 | [&lt;anonymous-namespace&gt;::command_folder_git_credential](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：898 | [&lt;anonymous-namespace&gt;::command_folder_ssh](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：920 | shape_supported；shape=0.7625 | 无 |
| P-6f043f2b565ea134 | [cred::Result::operator*](../../../src/pipeline/L1-Core/L1-Result.h)：39 | [cred::Result::operator*](../../../src/pipeline/L1-Core/L1-Result.h)：43 | shape_supported；shape=0.76 | 无 |
| P-19fefd7c797c50ef | [cred::ui::controls::Button](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：134 | [cred::ui::controls::DangerButton](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：140 | shape_supported；shape=0.7551 | 无 |
| P-3d5ce3ab82f5f5ab | [cred::&lt;anonymous-namespace&gt;::Quote](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：101 | [cred::ui::&lt;anonymous-namespace&gt;::W](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：42 | shape_supported；shape=0.7547 | 无 |
| P-6c5b7c0aa26b2ee3 | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：265 | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：32 | shape_supported；shape=0.75 | 无 |
| P-9a7ffafe84ce4031 | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：302 | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：32 | shape_supported；shape=0.75 | 无 |
| P-cae86b79681d39a2 | [cred::pipeline::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-JsonlReader.cpp)：19 | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：32 | shape_supported；shape=0.75 | 无 |
| P-cb52ccfae5c4fb16 | [cred::Result::value](../../../src/pipeline/L1-Core/L1-Result.h)：57 | [cred::Result::value](../../../src/pipeline/L1-Core/L1-Result.h)：61 | shape_supported；shape=0.75 | 无 |
| P-d5ccc19a29dc22cd | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：186 | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：32 | shape_supported；shape=0.75 | 无 |
| P-f7cf9eb21a869e8b | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：45 | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：32 | shape_supported；shape=0.75 | 无 |
| P-89f616e86f9df61c | [cred::ui::controls::Label](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：129 | [cred::ui::controls::Button](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：134 | shape_supported；shape=0.7368 | 无 |
| P-198c3dd31f87d703 | [cred::Result::operator*](../../../src/pipeline/L1-Core/L1-Result.h)：39 | [cred::Result::value](../../../src/pipeline/L1-Core/L1-Result.h)：61 | shape_supported；shape=0.7347 | 无 |
| P-6d37a5208398d462 | [cred::&lt;anonymous-namespace&gt;::ValidId](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：94 | [cred::&lt;anonymous-namespace&gt;::IsToken](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：27 | shape_supported；shape=0.7347 | 无 |
| P-f468ec3546d4a71e | [cred::Result::operator*](../../../src/pipeline/L1-Core/L1-Result.h)：43 | [cred::Result::value](../../../src/pipeline/L1-Core/L1-Result.h)：57 | shape_supported；shape=0.7347 | 无 |
| P-c4b05c3f7ab64a10 | [cred::ui::theme::&lt;anonymous-namespace&gt;::Cleanup](../../../src/pipeline/L2-Common/L2_3-UiDpi.cpp)：19 | [cred::ui::folder::CollectionListProc](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：713 | shape_supported；shape=0.7333 | 无 |
| P-962e3575e0148a7d | [cred::ui::controls::Button](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：134 | [cred::ui::controls::RecordList](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：225 | shape_supported；shape=0.7321 | 无 |
| P-6dcefeeaae158f14 | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：39 | [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：89 | shape_supported；shape=0.7302 | 无 |
| P-7e8ec6b1aee82e64 | [cred::&lt;anonymous-namespace&gt;::ReadString](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：63 | [cred::&lt;anonymous-namespace&gt;::ReadInt](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：85 | shape_supported；shape=0.7278 | 无 |
| P-d61202ed14f5ac88 | [&lt;anonymous-namespace&gt;::write_folder_audit](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：451 | [cred::ui::AuditFileReveal](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：215 | shape_supported；shape=0.7262 | 无 |
| P-96b0b1b07235d715 | [cred::capture_command](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：195 | [cred::&lt;anonymous-namespace&gt;::Quote](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：101 | shape_supported；shape=0.717 | 无 |
| P-a8b8fa33f4ecaf5d | [cred::&lt;anonymous-namespace&gt;::audit_http](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：26 | [cred::broker_audit_event](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerProtocol.h)：41 | shape_supported；shape=0.7158 | 无 |
| P-19102ce2dc7debc1 | [cred::ui::same_file_reference](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：18 | [&lt;anonymous-namespace&gt;::SameLogon](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：73 | shape_supported；shape=0.7143 | 无 |
| P-47b23675deeaa369 | [cred::capture_command](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：195 | [cred::ui::dialog::W](../../../src/pipeline/L2-Common/L2_3-UiDialogSupport.h)：18 | shape_supported；shape=0.7059 | 无 |
| P-94dab311c89dfdd4 | [cred::&lt;anonymous-namespace&gt;::ValidPlacementId](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：141 | [cred::&lt;anonymous-namespace&gt;::IsToken](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：27 | shape_supported；shape=0.7059 | 无 |
| P-c8b10db6bc6bd975 | [cred::capture_command](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：195 | [cred::ui::folder::W](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h)：95 | shape_supported；shape=0.7059 | 无 |
| P-87bdee402708e4d0 | [&lt;anonymous-namespace&gt;::is_known_flag](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：119 | [cred::&lt;anonymous-namespace&gt;::KnownKind](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：122 | shape_supported；shape=0.7044 | 无 |
| P-daf56d6088c8920d | [cred::ui::dialog::JoinValues](../../../src/pipeline/L2-Common/L2_3-UiDialogSupport.h)：20 | [cred::ui::PermissionActionsText](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：46 | shape_supported；shape=0.7042 | 无 |
| P-e6a52545448f50bc | [&lt;anonymous-namespace&gt;::is_known_flag](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：119 | [cred::&lt;anonymous-namespace&gt;::KnownCategory](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：129 | shape_supported；shape=0.6928 | 无 |
| P-da6b620973102fdc | [cred::proxy_command_name](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：6 | [cred::LogLevelName](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：134 | shape_supported；shape=0.6923 | 无 |
| P-68692ab35269376e | [cred::&lt;anonymous-namespace&gt;::ReadInt](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：85 | [cred::&lt;anonymous-namespace&gt;::ReadString](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：316 | shape_supported；shape=0.6916 | 无 |
| P-8b5585cbc244b4af | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：62 | [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：89 | shape_supported；shape=0.6909 | 无 |
| P-77c5bc2cf363b04c | [cred::ui::CreateAppWindow](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：840 | [cred::ui::RunApplication](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：888 | shape_supported；shape=0.6905 | 无 |
| P-c38bf994a969457f | [cred::&lt;anonymous-namespace&gt;::ReloadPlacement](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：310 | [cred::&lt;anonymous-namespace&gt;::ReloadCredential](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：367 | shape_supported；shape=0.6806 | 无 |
| P-37a43f777fd46130 | [cred::AppContext::log_path](../../../src/pipeline/L2-Common/L2_2-AppContext.cpp)：23 | [cred::ui::&lt;anonymous-namespace&gt;::OnboardingPath](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：495 | shape_supported；shape=0.68 | 无 |
| P-4fd82ceb76f07fcc | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：39 | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：62 | shape_supported；shape=0.6786 | 无 |
| P-533964f69017b4ec | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：633 | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp)：21 | shape_supported；shape=0.6786 | 无 |
| P-fd711d293a5c412b | [cred::Result::value](../../../src/pipeline/L1-Core/L1-Result.h)：61 | [cred::Result::value_or](../../../src/pipeline/L1-Core/L1-Result.h)：73 | shape_supported；shape=0.678 | 无 |
| P-54b0515f49d10ca2 | [cred::&lt;anonymous-namespace&gt;::file_is_direct_child](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：463 | [cred::rotate_file_backup](../../../src/pipeline/L2-Common/L2_1-FolderSupport.cpp)：52 | shape_supported；shape=0.6716 | 无 |
| P-e087367ee126df48 | [cred::is_required_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：76 | [cred::&lt;anonymous-namespace&gt;::any_current_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：223 | shape_supported；shape=0.671 | 无 |
| P-1b1ded38a4a10974 | [cred::ui::folder::W](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h)：95 | [cred::&lt;anonymous-namespace&gt;::Quote](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：101 | shape_supported；shape=0.6667 | 无 |
| P-2abd9073d78bc825 | [cred::Result::operator*](../../../src/pipeline/L1-Core/L1-Result.h)：43 | [cred::Result::value_or](../../../src/pipeline/L1-Core/L1-Result.h)：73 | shape_supported；shape=0.6667 | 无 |
| P-3da5e8255029044a | [cred::Ok](../../../src/pipeline/L1-Core/L1-Result.h)：83 | [cred::Err](../../../src/pipeline/L1-Core/L1-Result.h)：88 | shape_supported；shape=0.6667 | 无 |
| P-808779c30c784f65 | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp)：21 | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：62 | shape_supported；shape=0.6667 | 无 |
| P-d2a65f9da721020c | [cred::is_secret_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：60 | [cred::is_required_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：76 | shape_supported；shape=0.6667 | 无 |
| P-d5b07d7091c0c727 | [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：601 | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：62 | shape_supported；shape=0.6667 | 无 |
| P-eb9b3fe02926e166 | [cred::Result::operator-&gt;](../../../src/pipeline/L1-Core/L1-Result.h)：48 | [cred::Result::value](../../../src/pipeline/L1-Core/L1-Result.h)：61 | shape_supported；shape=0.6667 | 无 |
| P-f449e3ff3c7e380a | [cred::is_public_label_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：65 | [cred::&lt;anonymous-namespace&gt;::omitted_detail_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：212 | shape_supported；shape=0.6667 | 无 |
| P-f7db0c5a545df427 | [cred::ui::dialog::W](../../../src/pipeline/L2-Common/L2_3-UiDialogSupport.h)：18 | [cred::&lt;anonymous-namespace&gt;::Quote](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：101 | shape_supported；shape=0.6667 | 无 |
| P-f301c5ad1812b3c5 | [cred::&lt;anonymous-namespace&gt;::ReadRaw](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：117 | [cred::read_managed_key_text](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：229 | shape_supported；shape=0.6634 | 无 |
| P-eb1004e4648a0aaa | [cred::is_public_label_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：65 | [cred::ui::&lt;anonymous-namespace&gt;::Restricted](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：20 | shape_supported；shape=0.6622 | 无 |
| P-fb014eba65deb0be | [cred::is_public_label_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：65 | [cred::ui::&lt;anonymous-namespace&gt;::Restricted](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：43 | shape_supported；shape=0.6622 | 无 |
| P-a422c8b4084b7bc4 | [cred::ui::ShowHistory](../../../src/pipeline/L3_1-Credentials/L4_1_3-HistoryDialog.cpp)：128 | [cred::ui::ShowAiAccessDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：283 | call_pattern；shape=0.6458 | 无 |
| P-10d91d9e85e227ea | [cred::ui::EditRouteRequirement](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：62 | [cred::ui::ShowGatewayDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：278 | call_pattern；shape=0.6442 | 无 |
| P-fedc034b137fec7f | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：202 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：208 | call_pattern；shape=0.6438 | 无 |
| P-002f9070e5e7ebe5 | [cred::ui::ShowRequestAuditDialog](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：137 | [cred::ui::ShowHistory](../../../src/pipeline/L3_1-Credentials/L4_1_3-HistoryDialog.cpp)：128 | call_pattern；shape=0.6415 | 无 |
| P-67d7140a0a8d1780 | [cred::ui::ShowGatewayDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：278 | [cred::ui::ShowGitHelperDialog](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：126 | call_pattern；shape=0.6412 | 无 |
| P-f2537d506845ff64 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：19 | [cred::ui::&lt;anonymous-namespace&gt;::LayoutDevelopment](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：115 | call_pattern；shape=0.636 | 无 |
| P-d7328c386b343957 | [cred::ui::&lt;anonymous-namespace&gt;::Selected](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：127 | [cred::ui::&lt;anonymous-namespace&gt;::Selected](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：70 | same_name；shape=0.6335 | 无 |
| P-4d60e550d0e0da68 | [cred::ui::&lt;anonymous-namespace&gt;::ShowTextDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp)：100 | [cred::ui::ShowCredentialProxyDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：272 | call_pattern；shape=0.6316 | 无 |
| P-8b0a25491e7380ce | [cred::folder_field_value](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：89 | [cred::erase_folder_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：100 | name_words；shape=0.6303 | 无 |
| P-845cda1226769da0 | [cred::set_folder_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：95 | [cred::erase_folder_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：100 | name_words；shape=0.6262 | 无 |
| P-bd650d2c6a407b59 | [cred::&lt;anonymous-namespace&gt;::optional_string](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：90 | [cred::&lt;anonymous-namespace&gt;::ReadRunId](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：337 | call_pattern；shape=0.6169 | 无 |
| P-5be0ee1e1adb8a0b | [cred::ui::EditRouteRequirement](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：62 | [cred::ui::&lt;anonymous-namespace&gt;::ShowSetupReview](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：168 | call_pattern；shape=0.6081 | 无 |
| P-ce647686f98e4b8c | [cred::ui::ShowRequestAuditDialog](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：137 | [cred::ui::ShowGatewayDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：278 | call_pattern；shape=0.6078 | 无 |
| P-082d3e7fc08aa81b | [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：482 | [cred::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：702 | exact_body；shape=0.6071 | 无 |
| P-1d899bee30942979 | [cred::ui::ShowCredentialProxyDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：272 | [cred::ui::ShowAiAccessDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：283 | call_pattern；shape=0.6065 | 无 |
| P-344c93764b8e8610 | [cred::ui::ShowCredentialProxyDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：272 | [cred::ui::ShowGitHelperDialog](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：126 | call_pattern；shape=0.6042 | 无 |
| P-557c3598aa6de1f9 | [cred::ui::ShowRequestAuditDialog](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：137 | [cred::ui::ShowCredentialProxyDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：272 | call_pattern；shape=0.6019 | 无 |
| P-e4c8d245cc336b9b | [cred::&lt;anonymous-namespace&gt;::ends_with_jsonl](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：51 | [cred::&lt;anonymous-namespace&gt;::ends_with](../../../src/pipeline/L3_4-Git/L4_4_1-HostPolicy.cpp)：12 | name_words；shape=0.6 | 无 |
| P-7f3db5e2c09a6036 | [cred::ui::ShowGitHelperDialog](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：126 | [cred::ui::&lt;anonymous-namespace&gt;::ShowSetupReview](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：168 | call_pattern；shape=0.5896 | 无 |
| P-0d9fe9436df35e20 | [cred::begin_proxy_command](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：16 | [cred::proxy_command_dispatched](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：35 | name_words；shape=0.587 | 无 |
| P-a0d9c66afb288a65 | [cred::&lt;anonymous-namespace&gt;::StringLimits](../../../src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp)：66 | [cred::&lt;anonymous-namespace&gt;::ReadStringArray](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：112 | call_pattern；shape=0.5864 | 无 |
| P-0b582ba7d4f8c6b9 | [cred::ui::folder::CommandDelete](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：140 | [cred::ui::folder::CommandRestore](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：170 | call_pattern；shape=0.5851 | 无 |
| P-aa65117297206a35 | [cred::ui::EditGrantScope](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：219 | [cred::ui::ShowAiAccessDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：283 | call_pattern；shape=0.5732 | 无 |
| P-9dfda45cd79bd03e | [cred::ui::ShowRequestAuditDialog](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：137 | [cred::ui::ShowAiAccessDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：283 | call_pattern；shape=0.5723 | 无 |
| P-92ce8027e8b459ec | [cred::ui::ChooseIssuanceSubject](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：51 | [cred::ui::ShowGitHelperDialog](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：126 | call_pattern；shape=0.5714 | 无 |
| P-b384c6f73dfe5189 | [cred::&lt;anonymous-namespace&gt;::optional_string](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：90 | [cred::&lt;anonymous-namespace&gt;::ReadStringArray](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：350 | call_pattern；shape=0.5673 | 无 |
| P-f92b79a55198a9fd | [cred::validate_git_helper_draft](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：52 | [cred::validate_git_helper_config](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：67 | name_words；shape=0.5663 | 无 |
| P-fb12ed98651ac558 | [cred::ui::ShowRequestAuditDialog](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：137 | [cred::ui::ShowPermissionConcepts](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：67 | call_pattern；shape=0.5627 | 无 |
| P-190fe030ae2d3bdb | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：92 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：53 | same_name；shape=0.5597 | 无 |
| P-00c171cbbd47d501 | [cred::ui::ShowHistory](../../../src/pipeline/L3_1-Credentials/L4_1_3-HistoryDialog.cpp)：128 | [cred::ui::ShowGitHelperDialog](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：126 | call_pattern；shape=0.5589 | 无 |
| P-ac2714863ad33b26 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：53 | [cred::ui::&lt;anonymous-namespace&gt;::LayoutDevelopment](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：115 | call_pattern；shape=0.5545 | 无 |
| P-acba0d4e561ff465 | [cred::ui::ShowHistory](../../../src/pipeline/L3_1-Credentials/L4_1_3-HistoryDialog.cpp)：128 | [cred::ui::&lt;anonymous-namespace&gt;::ShowSetupReview](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：168 | call_pattern；shape=0.5522 | 无 |
| P-60ba0c6550ada472 | [cred::ui::ChooseIssuanceSubject](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：51 | [cred::ui::EditRouteRequirement](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：62 | call_pattern；shape=0.552 | 无 |
| P-efe6aa0e17ebf95d | [cred::ui::ContractViewFields](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：27 | [cred::ui::ContractViewCells](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：29 | name_words；shape=0.5498 | 无 |
| P-f7d6fc0684527547 | [cred::ui::EditGrantScope](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：219 | [cred::ui::&lt;anonymous-namespace&gt;::ShowSetupReview](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：168 | call_pattern；shape=0.5485 | 无 |
| P-b2a25ea9e126866f | [cred::&lt;anonymous-namespace&gt;::key_value](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：477 | [cred::field_raw](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：361 | call_pattern；shape=0.5473 | 无 |
| P-3151f50b3bc61fb4 | [cred::ui::EditGrantScope](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：219 | [cred::ui::ShowCredentialProxyDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：272 | call_pattern；shape=0.5455 | 无 |
| P-c4828e8a420b121f | [cred::ui::&lt;anonymous-namespace&gt;::ShowTextDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp)：100 | [cred::ui::EditGrantScope](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：219 | call_pattern；shape=0.5397 | 无 |
| P-c9c05d9402b1bebc | [cred::ui::SelectFolderCollection](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1218 | [cred::ui::SelectFolderRecord](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1232 | name_words；shape=0.5393 | 无 |
| P-12b68a36d9192bee | [cred::ui::ChooseIssuanceSubject](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：51 | [cred::ui::ShowCredentialProxyDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：272 | call_pattern；shape=0.5358 | 无 |
| P-cf07c55bdc4bbe95 | [cred::ui::&lt;anonymous-namespace&gt;::ShowTextDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp)：100 | [cred::ui::&lt;anonymous-namespace&gt;::ShowSetupReview](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：168 | call_pattern；shape=0.5352 | 无 |
| P-58b6e79361356083 | [cred::reject_proxy_command](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：30 | [cred::proxy_command_dispatched](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：35 | name_words；shape=0.5333 | 无 |
| P-98ad779e45d914bc | [cred::ui::controls::ReadText](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：181 | [cred::ui::theme::MeasureText](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：163 | call_pattern；shape=0.5333 | 无 |
| P-cbc9c7d9023d96df | [cred::ui::EditGrantScope](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：219 | [cred::ui::ShowGatewayDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：278 | call_pattern；shape=0.5324 | 无 |
| P-341451d85d28b8c9 | [cred::is_secret_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：60 | [cred::ui::folder::IsSecretDetailField](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：88 | name_words；shape=0.5321 | 无 |
| P-eb72c6a1f1153ba8 | [cred::ui::ShowAiAccessDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：283 | [cred::ui::ShowGitHelperDialog](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：126 | call_pattern；shape=0.531 | 无 |
| P-44b913738a36261e | [cred::ui::ChooseIssuanceSubject](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：51 | [cred::ui::&lt;anonymous-namespace&gt;::ShowSetupReview](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：168 | call_pattern；shape=0.5306 | 无 |
| P-61c3d13fc5a3fd79 | [cred::ui::ShowPermissionConcepts](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：67 | [cred::ui::ShowAiAccessDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：283 | call_pattern；shape=0.5303 | 无 |
| P-605f6c7f2c37b932 | [cred::ui::ChooseIssuanceSubject](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：51 | [cred::ui::ShowPermissionConcepts](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：67 | call_pattern；shape=0.5297 | 无 |
| P-36ef6a9627efe91b | [cred::ui::ShowHistory](../../../src/pipeline/L3_1-Credentials/L4_1_3-HistoryDialog.cpp)：128 | [cred::ui::ShowGatewayDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：278 | call_pattern；shape=0.5292 | 无 |
| P-57f698287751d4d8 | [cred::run_folder_git_credential](../../../src/pipeline/L0-Pre/L0-AuthCli.cpp)：48 | [cred::run_folder_ssh_identity](../../../src/pipeline/L0-Pre/L0-AuthCli.cpp)：100 | call_pattern；shape=0.5277 | 无 |
| P-a99c94fd0dfa334a | [cred::ui::EditRouteRequirement](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：62 | [cred::ui::ShowGitHelperDialog](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：126 | call_pattern；shape=0.5275 | 无 |
| P-e285498cd51fa43e | [cred::ui::ChooseIssuanceSubject](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：51 | [cred::ui::&lt;anonymous-namespace&gt;::Show](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：262 | call_pattern；shape=0.5255 | 无 |
| P-ac77f832aabd6f21 | [cred::ui::&lt;anonymous-namespace&gt;::Show](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：262 | [cred::ui::ShowGitHelperDialog](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：126 | call_pattern；shape=0.5252 | 无 |
| P-6185297c732981fc | [cred::ui::ShowAiAccessDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：283 | [cred::ui::&lt;anonymous-namespace&gt;::ShowSetupReview](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：168 | call_pattern；shape=0.5241 | 无 |
| P-43efb084f324376f | [cred::ui::&lt;anonymous-namespace&gt;::LayoutDevelopment](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：115 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：36 | call_pattern；shape=0.5211 | 无 |
| P-de9011e7600d3aaa | [&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：240 | [cred::trim_text](../../../src/pipeline/L1-Core/L1-Text.h)：30 | call_pattern；shape=0.52 | 无 |
| P-82d336886c38b737 | [cred::ui::FileFieldReferences](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：204 | [cred::ui::OpenFileField](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：268 | name_words；shape=0.5195 | 无 |
| P-76682781d945abae | [cred::ui::EditRouteRequirement](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：62 | [cred::ui::ShowCredentialProxyDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：272 | call_pattern；shape=0.5188 | 无 |
| P-1e83fe9716794581 | [cred::ui::ShowRequestAuditDialog](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：137 | [cred::ui::EditRouteRequirement](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：62 | call_pattern；shape=0.517 | 无 |
| P-8608093335c446fb | [cred::ui::ChooseIssuanceSubject](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：51 | [cred::ui::ShowAiAccessDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：283 | call_pattern；shape=0.5169 | 无 |
| P-0f45f23675442329 | [cred::&lt;anonymous-namespace&gt;::optional_string](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：90 | [cred::&lt;anonymous-namespace&gt;::ReadString](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：316 | call_pattern；shape=0.5154 | 无 |
| P-d009bcf7569252e4 | [cred::validate_required_fields](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：81 | [cred::&lt;anonymous-namespace&gt;::ReadStringArray](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：350 | call_pattern；shape=0.5137 | 无 |
| P-f83cb648724ba514 | [&lt;anonymous-namespace&gt;::write_folder_audit](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：451 | [cred::&lt;anonymous-namespace&gt;::AuditWrite](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：353 | name_words；shape=0.5137 | 无 |
| P-0db636f12e534a7f | [cred::append_line](../../../src/pipeline/L2-Common/L2_1-FolderSupport.cpp)：73 | [cred::write_text_atomic](../../../src/pipeline/L2-Common/L2_1-FolderSupport.cpp)：113 | call_pattern；shape=0.5127 | 无 |
| P-f699216d99fc7f76 | [cred::ui::ShowPermissionConcepts](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：67 | [cred::ui::ShowGitHelperDialog](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：126 | call_pattern；shape=0.5124 | 无 |
| P-724ea80b19488f9f | [cred::ui::ShowHistory](../../../src/pipeline/L3_1-Credentials/L4_1_3-HistoryDialog.cpp)：128 | [cred::ui::EditGrantScope](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：219 | call_pattern；shape=0.5122 | 无 |
| P-b309c49ea7378990 | [&lt;anonymous-namespace&gt;::OtherLogonProcesses](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：121 | [&lt;anonymous-namespace&gt;::Processes](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：147 | call_pattern；shape=0.5103 | 无 |
| P-a3d69b3456562386 | [cred::&lt;anonymous-namespace&gt;::any_current_value](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：216 | [cred::&lt;anonymous-namespace&gt;::any_current_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：223 | name_words；shape=0.5082 | 无 |
| P-30091c1b9493a565 | [cred::ui::&lt;anonymous-namespace&gt;::Show](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：262 | [cred::ui::ShowAiAccessDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：283 | call_pattern；shape=0.5067 | 无 |
| P-e2cb0167efd597d2 | [cred::ui::&lt;anonymous-namespace&gt;::ShowTextDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp)：100 | [cred::ui::EditRouteRequirement](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：62 | call_pattern；shape=0.5052 | 无 |
| P-09d950442cba5601 | [cred::&lt;anonymous-namespace&gt;::omitted_detail_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：212 | [cred::ui::folder::IsSecretDetailField](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：88 | name_words；shape=0.5042 | 无 |
| P-a925775e12c88e75 | [cred::ui::&lt;anonymous-namespace&gt;::Show](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：262 | [cred::ui::ShowGatewayDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：278 | call_pattern；shape=0.5 | 无 |
| P-f33e4ea052455617 | [cred::ui::ShowRequestAuditDialog](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：137 | [cred::ui::EditGrantScope](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：219 | call_pattern；shape=0.5 | 无 |
| P-8090eaa806d96676 | [cred::&lt;anonymous-namespace&gt;::string_array](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：67 | [cred::&lt;anonymous-namespace&gt;::StringLimits](../../../src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp)：66 | call_pattern；shape=0.4988 | 无 |
| P-cff6cea4f9e802cc | [cred::ui::&lt;anonymous-namespace&gt;::ShowTextDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp)：100 | [cred::ui::&lt;anonymous-namespace&gt;::Show](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：262 | call_pattern；shape=0.4966 | 无 |
| P-03ff5ac2d2d84961 | [cred::ui::ShowPermissionConcepts](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：67 | [cred::ui::&lt;anonymous-namespace&gt;::ShowSetupReview](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：168 | call_pattern；shape=0.4959 | 无 |
| P-c6c4411ef6fa6a07 | [cred::ui::&lt;anonymous-namespace&gt;::Show](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：262 | [cred::ui::EditRouteRequirement](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：62 | call_pattern；shape=0.4947 | 无 |
| P-d0053ea5a1222179 | [cred::&lt;anonymous-namespace&gt;::OpenLocked](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：104 | [cred::&lt;anonymous-namespace&gt;::MaybeRotateLocked](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：120 | call_pattern；shape=0.4932 | 无 |
| P-173ad4023a1279b2 | [cred::&lt;anonymous-namespace&gt;::ParseIssuer](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：146 | [cred::&lt;anonymous-namespace&gt;::ParseConstraints](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：179 | call_pattern；shape=0.4925 | 无 |
| P-94b6324aa4e30e77 | [cred::ui::&lt;anonymous-namespace&gt;::Show](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：262 | [cred::ui::ShowPermissionConcepts](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：67 | call_pattern；shape=0.4921 | 无 |
| P-afb8e2b3f24c3a3f | [cred::ui::ShowHistory](../../../src/pipeline/L3_1-Credentials/L4_1_3-HistoryDialog.cpp)：128 | [cred::ui::ShowCredentialProxyDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：272 | call_pattern；shape=0.4921 | 无 |
| P-4195bf8e31bf3a58 | [cred::ui::ContractViewFields](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：27 | [cred::ui::ContractViewColumns](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：28 | name_words；shape=0.4914 | 无 |
| P-dc3133b8c5aadf29 | [cred::folder_field_value](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：89 | [cred::set_folder_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：95 | name_words；shape=0.4914 | 无 |
| P-f1aa706a84bc3f0e | [cred::ui::ShowPermissionConcepts](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：67 | [cred::ui::ShowCredentialProxyDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：272 | call_pattern；shape=0.4885 | 无 |
| P-3da89d813940fa4a | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：19 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：53 | same_name；shape=0.4884 | 无 |
| P-4037b2e8ce950c7c | [cred::validate_required_fields](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：81 | [cred::&lt;anonymous-namespace&gt;::ReadString](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：63 | call_pattern；shape=0.4853 | 无 |
| P-d44730db84ad3c1c | [cred::ui::CreateWorkspacePage](../../../src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp)：77 | [cred::ui::CreateWelcomeView](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：333 | call_pattern；shape=0.4846 | 无 |
| P-c954f03d0a999bb8 | [cred::ui::ShowNetworkDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp)：365 | [cred::ui::EditGrantScope](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：219 | call_pattern；shape=0.48 | 无 |
| P-fccd3479fcdd1251 | [&lt;anonymous-namespace&gt;::command_placement_check](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：466 | [&lt;anonymous-namespace&gt;::command_folder_check](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：862 | name_words；shape=0.4799 | 无 |
| P-38a27a3b8b6ba6d9 | [cred::field_is_web_link](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：344 | [cred::field_web_url](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：350 | name_words；shape=0.4773 | 无 |
| P-6693474ad5422b3a | [cred::proxy_command_allowed](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：10 | [cred::reject_proxy_command](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：30 | name_words；shape=0.4769 | 无 |
| P-a47c60a254d35786 | [cred::ui::EditGrantScope](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：219 | [cred::ui::ShowGitHelperDialog](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：126 | call_pattern；shape=0.4749 | 无 |
| P-fcb0f93f513b2131 | [cred::ui::ContractViewFields](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：27 | [cred::ui::CreateContractFields](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：97 | name_words；shape=0.4734 | 无 |
| P-0e6de35fa2f7ee22 | [cred::&lt;anonymous-namespace&gt;::optional_string](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：90 | [cred::&lt;anonymous-namespace&gt;::ReadString](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：63 | call_pattern；shape=0.4706 | 无 |
| P-1cb76e6379414a57 | [cred::ui::ShowRequestAuditDialog](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：137 | [cred::ui::ShowNetworkDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp)：365 | call_pattern；shape=0.4706 | 无 |
| P-3f00b7c41b1e6dda | [cred::web_url_authority](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：340 | [cred::field_web_url](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：350 | name_words；shape=0.4648 | 无 |
| P-8bc02ea84e23f7b1 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：10 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：53 | same_name；shape=0.462 | 无 |
| P-bd205e695e9e7730 | [cred::ui::ShowHistory](../../../src/pipeline/L3_1-Credentials/L4_1_3-HistoryDialog.cpp)：128 | [cred::ui::ShowNetworkDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp)：365 | call_pattern；shape=0.4598 | 无 |
| P-52b01f876db4fdc5 | [cred::ui::ShowCredentialProxyDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：272 | [cred::ui::&lt;anonymous-namespace&gt;::ShowSetupReview](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：168 | call_pattern；shape=0.4583 | 无 |
| P-1037625158506a9c | [cred::ui::ShowPermissionConcepts](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：67 | [cred::ui::ShowGatewayDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：278 | call_pattern；shape=0.4576 | 无 |
| P-ac8112ca6648ded4 | [cred::ui::ContractViewColumns](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：28 | [cred::ui::ContractViewCells](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：29 | name_words；shape=0.4545 | 无 |
| P-07ebd40fd6601f62 | [cred::ui::ShowCredentialProxyDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：272 | [cred::ui::ShowGatewayDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：278 | call_pattern；shape=0.4539 | 无 |
| P-afd8f02457cead38 | [cred::inspect_audit_export_target](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：121 | [cred::read_managed_key_text](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：229 | call_pattern；shape=0.4513 | 无 |
| P-e3a386c2247d77d7 | [cred::ui::&lt;anonymous-namespace&gt;::Show](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：262 | [cred::ui::ShowCredentialProxyDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：272 | call_pattern；shape=0.4497 | 无 |
| P-7d766ced212062bf | [cred::&lt;anonymous-namespace&gt;::optional_string](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：90 | [cred::validate_required_fields](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：81 | call_pattern；shape=0.4493 | 无 |
| P-24c6c43cdcb9a8f5 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：103 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：72 | same_name_weak；shape=0.4469 | 无 |
| P-cdefc1df291b2a09 | [cred::ui::&lt;anonymous-namespace&gt;::Show](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：262 | [cred::ui::&lt;anonymous-namespace&gt;::ShowSetupReview](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：168 | call_pattern；shape=0.446 | 无 |
| P-2bf303697bc441e4 | [cred::proxy_command_allowed](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：10 | [cred::proxy_command_dispatched](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：35 | name_words；shape=0.4444 | 无 |
| P-05e2ba06573a4327 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：18 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：103 | same_name_weak；shape=0.4383 | 无 |
| P-b8ce99fb74e96774 | [cred::ui::CreateAppActions](../../../src/pipeline/L2-Common/L2_3-AppActions.cpp)：40 | [cred::ui::CreateContractActions](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：30 | name_words；shape=0.4379 | 无 |
| P-1a5c3708db922484 | [cred::ui::ShowPermissionConcepts](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：67 | [cred::ui::EditRouteRequirement](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：62 | call_pattern；shape=0.4372 | 无 |
| P-e8e3697046ff3dce | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：23 | [cred::ui::&lt;anonymous-namespace&gt;::LayoutDevelopment](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：115 | call_pattern；shape=0.4326 | 无 |
| P-0643b7c022e07c40 | [cred::erase_folder_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：100 | [cred::folder_field_reference](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：106 | name_words；shape=0.4301 | 无 |
| P-47d8ef96649bb346 | [cred::ui::EditRouteRequirement](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：62 | [cred::ui::ShowAiAccessDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：283 | call_pattern；shape=0.4271 | 无 |
| P-da9886cedb6743fe | [cred::ui::ChooseIssuanceSubject](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：51 | [cred::ui::ShowGatewayDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：278 | call_pattern；shape=0.4268 | 无 |
| P-19351e021fdb585b | [cred::ui::ShowHistory](../../../src/pipeline/L3_1-Credentials/L4_1_3-HistoryDialog.cpp)：128 | [cred::ui::EditRouteRequirement](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：62 | call_pattern；shape=0.4238 | 无 |
| P-1017469afd0079f1 | [cred::folder_field_value](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：89 | [cred::folder_field_reference](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：106 | name_words；shape=0.4216 | 无 |
| P-90204ae066505180 | [cred::&lt;anonymous-namespace&gt;::ValidateCandidate](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：185 | [cred::&lt;anonymous-namespace&gt;::ValidateRevokeCandidate](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：214 | name_words；shape=0.4211 | 无 |
| P-5391df4477c8aae7 | [cred::&lt;anonymous-namespace&gt;::StringLimits](../../../src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp)：66 | [cred::&lt;anonymous-namespace&gt;::ReadStringArray](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：350 | call_pattern；shape=0.4132 | 无 |
| P-12bbbbd5b7cd2714 | [cred::&lt;anonymous-namespace&gt;::ValidateCandidate](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：185 | [cred::&lt;anonymous-namespace&gt;::ValidateIssueCandidate](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：202 | name_words；shape=0.4108 | 无 |
| P-3747a7cc252a354e | [cred::&lt;anonymous-namespace&gt;::WriteTextFileW](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：168 | [cred::&lt;anonymous-namespace&gt;::ReadTextFileW](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：180 | name_words；shape=0.4078 | 无 |
| P-a76d77f7ae6519fb | [cred::detail::scan_max_revision](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：715 | [cred::&lt;anonymous-namespace&gt;::LoadGrantStream](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：584 | call_pattern；shape=0.4044 | 无 |
| P-744b05195b65844a | [cred::ui::FolderCollections](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1174 | [cred::ui::SetFolderCollections](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1247 | name_words；shape=0.4023 | 无 |
| P-6123c1b10cbea6fe | [cred::proxy_command_allowed](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：10 | [cred::next_proxy_command](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：38 | name_words；shape=0.4 | 无 |
| P-f21592b251a0d3e2 | [cred::is_public_label_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：65 | [cred::ui::FileFieldLabel](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：120 | name_words；shape=0.4 | 无 |
| P-fee6d510a172a44a | [cred::folder_field_reference](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：106 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：114 | call_pattern；shape=0.4 | 无 |
| P-00d16d65db1a3f6a | [cred::append_create_unlocked](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：869 | [cred::&lt;anonymous-namespace&gt;::append_revision_unlocked](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：923 | name_words；shape=0.3921 | 无 |
| P-3dae260868f1eb5a | [cred::ui::&lt;anonymous-namespace&gt;::CandidateIndexForBinding](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：156 | [cred::ui::&lt;anonymous-namespace&gt;::SelectCandidateForBinding](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：161 | name_words；shape=0.391 | 无 |
| P-4a656a62b8e8c57a | [cred::ui::ShowRequestAuditDialog](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：137 | [cred::ui::ChooseIssuanceSubject](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：51 | call_pattern；shape=0.391 | 无 |
| P-098b41621657aa24 | [cred::permission_already_granted](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp)：55 | [cred::ui::&lt;anonymous-namespace&gt;::AlreadyGranted](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：147 | name_words；shape=0.3902 | 无 |
| P-5cd5408416213507 | [cred::ui::ShowHistory](../../../src/pipeline/L3_1-Credentials/L4_1_3-HistoryDialog.cpp)：128 | [cred::ui::&lt;anonymous-namespace&gt;::Show](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：262 | call_pattern；shape=0.3844 | 无 |
| P-275b141645b88a1e | [cred::ui::ShowNetworkDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp)：365 | [cred::ui::&lt;anonymous-namespace&gt;::Show](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：262 | call_pattern；shape=0.383 | 无 |
| P-e5907f606d3b5723 | [cred::ui::ShowRequestAuditDialog](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：137 | [cred::ui::&lt;anonymous-namespace&gt;::Show](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：262 | call_pattern；shape=0.3813 | 无 |
| P-ee1986fe953769c4 | [cred::ui::folder::CommandEdit](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：90 | [cred::ui::folder::CommandServiceApi](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：264 | call_pattern；shape=0.3784 | 无 |
| P-8b2c42b7c28ae77e | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：230 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：72 | same_name_weak；shape=0.3777 | 无 |
| P-f372243a976df74b | [cred::read_audit_directory](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：139 | [cred::&lt;anonymous-namespace&gt;::ReadExistingValues](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：175 | call_pattern；shape=0.3746 | 无 |
| P-9c92493fe8fdd174 | [cred::ui::ShowHistory](../../../src/pipeline/L3_1-Credentials/L4_1_3-HistoryDialog.cpp)：128 | [cred::ui::ChooseIssuanceSubject](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：51 | call_pattern；shape=0.3723 | 无 |
| P-1c14c0461edfa88c | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：18 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：72 | same_name_weak；shape=0.372 | 无 |
| P-a2544ef67090c527 | [cred::ui::ShowNetworkDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp)：365 | [cred::ui::ShowPermissionDialog](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：740 | name_words；shape=0.3719 | 无 |
| P-11ce3ec603d175de | [cred::&lt;anonymous-namespace&gt;::string_array](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：67 | [cred::field_strings](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：580 | call_pattern；shape=0.3708 | 无 |
| P-7af73a3c5e61befd | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：18 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：230 | same_name_weak；shape=0.3663 | 无 |
| P-215ceea0895f6d44 | [cred::validate_required_fields](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：81 | [cred::field_raw](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：361 | call_pattern；shape=0.3622 | 无 |
| P-5ab9ac39328d738c | [cred::ui::EditGrantScope](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：219 | [cred::ui::EditRouteRequirement](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：62 | call_pattern；shape=0.3618 | 无 |
| P-233cf86c44caa6af | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：72 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：153 | same_name；shape=0.3586 | 无 |
| P-8c760dc7b022db7c | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：157 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：103 | same_name_weak；shape=0.3569 | 无 |
| P-8ddebf040614f016 | [cred::ui::&lt;anonymous-namespace&gt;::ShowTextDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp)：100 | [cred::ui::ShowPermissionConcepts](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：67 | call_pattern；shape=0.3566 | 无 |
| P-ff92339a6b3269ff | [cred::json_string](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：32 | [cred::field_strings](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：580 | call_pattern；shape=0.3565 | 无 |
| P-10abec08b43e2c1f | [cred::&lt;anonymous-namespace&gt;::load_file_rows](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：661 | [cred::load_folder_file](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：785 | name_words；shape=0.3545 | 无 |
| P-69230eecf2698895 | [cred::ui::theme::MeasureText](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：156 | [cred::ui::theme::MeasureText](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：163 | name_words；shape=0.3535 | 无 |
| P-0024c7cf43580f16 | [cred::ui::EditGrantScope](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：219 | [cred::ui::ChooseIssuanceSubject](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：51 | call_pattern；shape=0.3478 | 无 |
| P-3862d0173bde71a0 | [cred::ui::&lt;anonymous-namespace&gt;::IssuanceSummary](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：104 | [cred::ui::&lt;anonymous-namespace&gt;::SelectedSummary](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：132 | call_pattern；shape=0.3478 | 无 |
| P-3aa03e076085b1fb | [cred::&lt;anonymous-namespace&gt;::ActiveRow](../../../src/pipeline/L3_2-Permissions/L4_2_2-HumanGrant.cpp)：11 | [cred::&lt;anonymous-namespace&gt;::ServiceIsCodeHost](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：141 | call_pattern；shape=0.3464 | 无 |
| P-f94c2c91d2db32d9 | [cred::UpsertCredential](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：393 | [cred::UpsertPlacement](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：708 | call_pattern；shape=0.3431 | 无 |
| P-f738d8a684fc7515 | [cred::check_placement](../../../src/pipeline/L3_2-Permissions/L4_2_1-Placements.cpp)：7 | [cred::find_ai_auth_key](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：406 | call_pattern；shape=0.3411 | 无 |
| P-04d3b557b1002688 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：157 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：230 | same_name_weak；shape=0.3392 | 无 |
| P-741baaa039a7528c | [cred::ui::CurrentCredentialFolder](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1163 | [cred::ui::CurrentFolderRow](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1205 | name_words；shape=0.3299 | 无 |
| P-054591b2dc36e12a | [cred::&lt;anonymous-namespace&gt;::ReadRunId](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：337 | [cred::&lt;anonymous-namespace&gt;::ReadStringArray](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：350 | call_pattern；shape=0.3233 | 无 |
| P-8a157ecc6d94dc29 | [cred::ui::&lt;anonymous-namespace&gt;::ShowTextDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp)：100 | [cred::ui::ChooseIssuanceSubject](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：51 | call_pattern；shape=0.3218 | 无 |
| P-7a1ca5c8e988c9a6 | [cred::field_strings](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：580 | [cred::&lt;anonymous-namespace&gt;::StringLimits](../../../src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp)：66 | call_pattern；shape=0.3145 | 无 |
| P-fac65698d6b4bdff | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：157 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：72 | same_name_weak；shape=0.3143 | 无 |
| P-70f172faeeb40368 | [cred::ui::controls::LayoutButtons](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：81 | [cred::ui::LayoutContractFields](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：101 | call_pattern；shape=0.314 | 无 |
| P-cced35ac3cc8d0c7 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：157 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：75 | same_name_weak；shape=0.3135 | 无 |
| P-147d28c930c5c3fa | [cred::ui::controls::SelectedRecord](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：233 | [cred::ui::controls::SelectRecord](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：241 | call_pattern；shape=0.3 | 无 |
| P-79c81effc1d2d3c4 | [cred::ui::FolderCollectionLabel](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1180 | [cred::ui::SelectFolderCollection](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1218 | name_words；shape=0.2975 | 无 |
| P-9d3c0cd21b702460 | [cred::find_entity_file](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：629 | [cred::find_auth_file](../../../src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.cpp)：20 | name_words；shape=0.2966 | 无 |
| P-de8ce1526a82fea7 | [cred::&lt;anonymous-namespace&gt;::key_value](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：477 | [cred::validate_git_helper_draft](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：52 | call_pattern；shape=0.2965 | 无 |
| P-1302ce863f024925 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：153 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：182 | same_name；shape=0.2949 | 无 |
| P-0187b30e895aa5c4 | [cred::ui::folder::DispatchWorkspaceEdit](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：61 | [cred::ui::folder::CommandServiceApi](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：264 | call_pattern；shape=0.288 | 无 |
| P-003945f5bdfd3f06 | [cred::ui::&lt;anonymous-namespace&gt;::WriteOptions](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：313 | [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.cpp)：23 | call_pattern；shape=0.2879 | 无 |
| P-a10c3af7b090a2db | [cred::CliOptions::value](../../../src/pipeline/L2-Common/L2_2-CliSupport.h)：24 | [cred::ui::&lt;anonymous-namespace&gt;::Value](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：20 | same_name；shape=0.2857 | 无 |
| P-4d1df35669953236 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：230 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：75 | same_name_weak；shape=0.2845 | 无 |
| P-6fe02ae197e59c85 | [cred::&lt;anonymous-namespace&gt;::LoadGrantStream](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：584 | [cred::load_grant_directory](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：678 | name_words；shape=0.2844 | 无 |
| P-fb06dfc2207f00d3 | [cred::folder_reference_label](../../../src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp)：27 | [cred::ui::FolderCollectionLabel](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1180 | name_words；shape=0.2749 | 无 |
| P-19103d5aeff27b4c | [cred::ui::ShowHistory](../../../src/pipeline/L3_1-Credentials/L4_1_3-HistoryDialog.cpp)：128 | [cred::ui::ShowPermissionConcepts](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：67 | call_pattern；shape=0.2657 | 无 |
| P-1c411d333789632d | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：594 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：174 | same_name_weak；shape=0.2635 | 无 |
| P-5458427bd6f7c33c | [cred::inspect_audit_export_target](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：121 | [cred::&lt;anonymous-namespace&gt;::ReadRaw](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：117 | call_pattern；shape=0.2548 | 无 |
| P-fce68630131ef914 | [cred::network_primary_endpoint](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：265 | [cred::network_endpoint_openable](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：311 | name_words；shape=0.2536 | 无 |
| P-01b46133eb748865 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：552 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：392 | same_name；shape=0.2526 | 无 |
| P-1822cae3b3c78c4d | [cred::ui::theme::&lt;anonymous-namespace&gt;::ButtonProc](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：60 | [cred::ui::&lt;anonymous-namespace&gt;::WelcomeButtonProc](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：276 | name_words；shape=0.246 | 无 |
| P-4e0b4227b8f82e55 | [&lt;anonymous-namespace&gt;::command_grant_issue](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：384 | [cred::issue_grant](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：351 | name_words；shape=0.2437 | 无 |
| P-8c25663898a6c83b | [cred::&lt;anonymous-namespace&gt;::PrepareEntityWrite](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：232 | [cred::&lt;anonymous-namespace&gt;::CommitEntityWrite](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：265 | name_words；shape=0.2434 | 无 |
| P-b4d7ab66d1fd1c4d | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：85 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：75 | same_name_weak；shape=0.2415 | 无 |
| P-75e6fa99c060b4d5 | [cred::ui::LayoutPrimaryPanel](../../../src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp)：17 | [cred::ui::PaintPrimaryPanel](../../../src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp)：24 | name_words；shape=0.2363 | 无 |
| P-57575e9343ddce1c | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：75 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：153 | same_name；shape=0.211 | 无 |
| P-38e6456b36c85e4f | [cred::network_overview](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：123 | [cred::ui::&lt;anonymous-namespace&gt;::Simple](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：54 | call_pattern；shape=0.1974 | 无 |
| P-e49866e1bc54fc2e | [cred::ui::&lt;anonymous-namespace&gt;::Refresh](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：25 | [&lt;anonymous-namespace&gt;::Refresh](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：182 | same_name；shape=0.1961 | 无 |
| P-a67af309dfe79121 | [cred::ui::folder::CommandServiceApi](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：264 | [cred::ui::&lt;anonymous-namespace&gt;::BuildServiceApi](../../../src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp)：133 | name_words；shape=0.1897 | 无 |
| P-d2d9cb64acd93be2 | [&lt;anonymous-namespace&gt;::command_list_folder](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：189 | [&lt;anonymous-namespace&gt;::command_grant_list](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：261 | name_words；shape=0.1826 | 无 |
| P-45b7725b21ad1f41 | [cred::ui::&lt;anonymous-namespace&gt;::Refresh](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：25 | [cred::ui::folder::ReloadFolder](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：791 | call_pattern；shape=0.1734 | 无 |
| P-53ac0139271a498c | [cred::broker_cli_serve](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.cpp)：46 | [cred::broker_cli_sign](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.cpp)：376 | name_words；shape=0.1677 | 无 |
| P-52da035cb4166f12 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：594 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：421 | same_name_weak；shape=0.166 | 无 |
| P-0027623020af4172 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：30 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：72 | same_name_weak | 无 |
| P-00406b6f75e796ec | [cred::ui::&lt;anonymous-namespace&gt;::Operation](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：61 | [cred::ui::WorkspaceController::Operation](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h)：24 | same_name | 无 |
| P-00e6d6f3a7d4ebaa | [cred::is_public_label_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：65 | [cred::field_label](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：123 | name_words | 无 |
| P-0136332ce86c46f2 | [cred::ui::controls::Button](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：134 | [cred::ui::theme::Button](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：195 | same_name | 无 |
| P-0170035eed5a6059 | [cred::StreamRedactor::operator=](../../../src/pipeline/L1-Core/L1-StreamRedactor.h)：21 | [cred::ui::ReadWorkers::Lease::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：29 | same_name_weak | 无 |
| P-0174fbe29e789929 | [&lt;anonymous-namespace&gt;::command_folder_check](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：862 | [&lt;anonymous-namespace&gt;::command_folder_ssh](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：920 | name_words | 无 |
| P-02e1d14aaf95ef09 | [cred::ChildEnvironment::operator=](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：41 | [cred::ScopedSecretWipe::operator=](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：14 | same_name_weak | 无 |
| P-032b711f1a22f440 | [cred::ui::theme::DpiScope::operator=](../../../src/pipeline/L2-Common/L2_3-UiTheme.h)：36 | [cred::ui::PermissionTooltips::operator=](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h)：24 | same_name_weak | 无 |
| P-03a513d92daa8a68 | [cred::ScopedLogTimer::operator=](../../../src/pipeline/L2-Common/L2_2-Log.h)：49 | [cred::ScopedSecretWipe::operator=](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：12 | same_name_weak | 无 |
| P-0628796cba88eaa4 | [cred::ui::ReadTask::Busy](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：68 | [cred::ui::GatewayController::Busy](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h)：34 | same_name | 无 |
| P-078c18b7e399a59c | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：53 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：36 | same_name | 无 |
| P-07c60f5dfcf34792 | [cred::ScopedSecretWipe::~ScopedSecretWipe](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：159 | [cred::ScopedSecretWipe::ScopedSecretWipe](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：13 | name_words | 无 |
| P-090f6a293632b657 | [cred::Result::Result](../../../src/pipeline/L1-Core/L1-Result.h)：29 | [&lt;anonymous-namespace&gt;::Result](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：115 | same_name | 无 |
| P-09610afeac07091a | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：392 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：36 | same_name | 无 |
| P-098660ebfac1828a | [cred::&lt;anonymous-namespace&gt;::GrantFileLock::operator=](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：40 | [cred::ui::GatewayController::operator=](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h)：28 | same_name_weak | 无 |
| P-0a720a2e2ea6fabd | [cred::ScopedLogTimer::~ScopedLogTimer](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：237 | [cred::ScopedLogTimer::ScopedLogTimer](../../../src/pipeline/L2-Common/L2_2-Log.h)：48 | name_words | 无 |
| P-0b12095a07c2583e | [cred::ui::ReadTask::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：65 | [cred::ui::theme::DpiScope::operator=](../../../src/pipeline/L2-Common/L2_3-UiTheme.h)：36 | same_name_weak | 无 |
| P-0b3816baffaaf9bf | [cred::FolderWriteSession::FolderWriteSession](../../../src/pipeline/L2-Common/L2_1-FolderModel.h)：214 | [cred::FolderWriteSession::FolderWriteSession](../../../src/pipeline/L2-Common/L2_1-FolderModel.h)：216 | name_words | 无 |
| P-0b6813e033eb785c | [cred::ui::&lt;anonymous-namespace&gt;::Poll](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：42 | [cred::ui::WorkspaceController::Poll](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)：90 | same_name | 无 |
| P-0ba3b7d38cb0f9c3 | [&lt;anonymous-namespace&gt;::command_list_folder](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：189 | [&lt;anonymous-namespace&gt;::command_folder_keys](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：939 | name_words | 无 |
| P-0bfdef1070875370 | [Write-IsolationResult](../../../src/pipeline/L3_6-Isolation/L4_6_2-IsolationApply.ps1)：10 | [Save-Receipt](../../../src/pipeline/L3_6-Isolation/L4_6_2-IsolationApply.ps1)：170 | call_pattern | 无 |
| P-0c490c620d4620e6 | [cred::folder_field_value](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：89 | [cred::folder_field_groups](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：135 | name_words | 无 |
| P-0c5068c8a71df034 | [cred::ScopedLogTimer::operator=](../../../src/pipeline/L2-Common/L2_2-Log.h)：49 | [cred::ui::ReadWorkers::Lease::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：27 | same_name_weak | 无 |
| P-0c71926c0a6063d8 | [cred::ui::theme::Text](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：184 | [cred::ui::&lt;anonymous-namespace&gt;::Text](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：50 | same_name_weak | 无 |
| P-0d0aa0f0db05c5d6 | [cred::ui::&lt;anonymous-namespace&gt;::Poll](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：42 | [cred::ui::GatewayController::Poll](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp)：75 | same_name | 无 |
| P-0d2d89361abb9e77 | [&lt;anonymous-namespace&gt;::command_grant_list](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：261 | [&lt;anonymous-namespace&gt;::command_grant_check](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：310 | name_words | 无 |
| P-0d3f4253a94561a9 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：72 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：552 | same_name | 无 |
| P-0ec347d4824ed079 | [cred::validate_git_helper_draft](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：52 | [cred::save_git_helper_draft](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：61 | name_words | 无 |
| P-0ed2a0d14f6ae7a2 | [cred::ui::controls::ReadText](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：181 | [cred::&lt;anonymous-namespace&gt;::ReadTextFileW](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：180 | name_words | 无 |
| P-0ed49e6dcd23592d | [cred::ui::locale::Text](../../../src/pipeline/L2-Common/L2_3-UiLocale.cpp)：46 | [cred::ui::&lt;anonymous-namespace&gt;::Text](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：50 | same_name_weak | 无 |
| P-0ed4ef8a363a9a3f | [cred::ui::ReadWorkers::Lease::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：29 | [cred::ui::WorkspaceController::operator=](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h)：18 | same_name_weak | 无 |
| P-102c6d82fa6d61e7 | [cred::ui::ParseWorkspaceJson](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：23 | [Write-WorkspaceJson](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1)：75 | name_words | 无 |
| P-1044406652cace72 | [cred::Result::value](../../../src/pipeline/L1-Core/L1-Result.h)：61 | [cred::ui::&lt;anonymous-namespace&gt;::Value](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：20 | same_name | 无 |
| P-105c75663be05132 | [cred::ui::controls::RecordList](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：225 | [cred::ui::controls::RenderRecordList](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：256 | name_words | 无 |
| P-10a4240c4b598f74 | [cred::ui::controls::Label](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：129 | [cred::ui::&lt;anonymous-namespace&gt;::Label](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：37 | same_name | 无 |
| P-1125b0601055bbd5 | [cred::ui::&lt;anonymous-namespace&gt;::RefreshDevelopment](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：80 | [cred::ui::RefreshDevelopmentView](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：517 | name_words | 无 |
| P-1130e344d556edc7 | [&lt;anonymous-namespace&gt;::write_folder_audit](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：451 | [cred::append_folder_audit](../../../src/pipeline/L2-Common/L2_1-FolderAudit.cpp)：33 | name_words | 无 |
| P-119fe9d617832d08 | [cred::ui::PermissionTooltips::operator=](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h)：24 | [cred::ui::GatewayController::operator=](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h)：28 | same_name_weak | 无 |
| P-123227e6b1c56bf4 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：75 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：53 | same_name | 无 |
| P-130df525df7dc54b | [cred::ui::SetFolderCollections](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1247 | [cred::ui::&lt;anonymous-namespace&gt;::SetWorkspaceFolder](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：437 | name_words | 无 |
| P-16256112ac10e89f | [cred::StreamRedactor::operator=](../../../src/pipeline/L1-Core/L1-StreamRedactor.h)：21 | [cred::ui::WorkspaceController::operator=](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h)：18 | same_name_weak | 无 |
| P-163fd44475b78e7f | [cred::folder_field_reference](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：106 | [cred::folder_reference_label](../../../src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp)：27 | name_words | 无 |
| P-17188af263993f14 | [cred::ui::PageLayer::Layout](../../../src/pipeline/L2-Common/L2_3-UiLayers.h)：23 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：36 | same_name | 无 |
| P-175b4b0fd65faf0f | [cred::&lt;anonymous-namespace&gt;::RunGitLsRemote](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：214 | [cred::&lt;anonymous-namespace&gt;::HandleGitLsRemote](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：370 | name_words | 无 |
| P-176987f5ccad408b | [cred::detail::read_stream_bytes](../../../src/pipeline/L2-Common/L2_1-FolderSupport.cpp)：20 | [cred::read_file_bytes](../../../src/pipeline/L2-Common/L2_1-FolderSupport.cpp)：36 | name_words | 无 |
| P-17a066670e168d78 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：103 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：75 | same_name_weak | 无 |
| P-17a9a340c9488527 | [cred::&lt;anonymous-namespace&gt;::RollbackEntityWrite](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：252 | [cred::&lt;anonymous-namespace&gt;::CommitEntityWrite](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：265 | name_words | 无 |
| P-17b2beb6b3f7b73f | [New-ManagedWorkspaceFailure](../../../src/pipeline/L3_6-Isolation/L4_6_3-ManagedWorkspace.ps1)：10 | [New-ManagedWorkspaceShortcut](../../../src/pipeline/L3_6-Isolation/L4_6_3-ManagedWorkspace.ps1)：50 | name_words | 无 |
| P-183da612c8b1af41 | [cred::ui::FileFieldLabel](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：120 | [cred::ui::CopyFileField](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：220 | name_words | 无 |
| P-18a53acb92c5a81c | [cred::FolderWriteSession::operator=](../../../src/pipeline/L2-Common/L2_1-FolderModel.h)：217 | [cred::ScopedLogTimer::operator=](../../../src/pipeline/L2-Common/L2_2-Log.h)：49 | same_name_weak | 无 |
| P-18f06af52a227ef2 | [cred::ui::PickCredentialFolder](../../../src/pipeline/L2-Common/L2_3-FolderPicker.cpp)：82 | [cred::ui::CreateCredentialFolder](../../../src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp)：58 | name_words | 无 |
| P-19937e79466f15b8 | [cred::read_file_bytes](../../../src/pipeline/L2-Common/L2_1-FolderSupport.cpp)：36 | [cred::&lt;anonymous-namespace&gt;::ReadTextFileW](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：180 | name_words | 无 |
| P-19ba53a6535afe50 | [cred::ui::&lt;anonymous-namespace&gt;::CreateWorkspaceFolder](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：422 | [cred::ui::CreateDemoFolder](../../../src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp)：82 | name_words | 无 |
| P-19bb958bd0f387b8 | [cred::broker_cli_call](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.cpp)：317 | [cred::broker_cli_sign](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.cpp)：376 | name_words | 无 |
| P-1a6e7cf7168bb1b5 | [cred::load_git_helper_config](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：76 | [cred::GitHelperConfigKey](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：207 | name_words | 无 |
| P-1a9fba2252d3e011 | [cred::&lt;anonymous-namespace&gt;::machine_or_current](../../../src/pipeline/L0-Pre/L0-AuthCli.cpp)：26 | [cred::current_machine](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：86 | name_words | 无 |
| P-1adb3ea05350d31c | [cred::&lt;anonymous-namespace&gt;::Latest::operator()](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：59 | [cred::ChildEnvironment::Less::operator()](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：11 | same_name | 无 |
| P-1af777b78774c102 | [cred::ui::ReadTask::Busy](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：68 | [cred::ui::ProxyRuntime::Busy](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：110 | same_name | 无 |
| P-1c453becd7cc649c | [cred::ScopedSecretWipe::operator=](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：12 | [cred::ui::ReadWorkers::Lease::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：27 | same_name_weak | 无 |
| P-1ddd4c7296546d3b | [&lt;anonymous-namespace&gt;::command_grant_list](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：261 | [&lt;anonymous-namespace&gt;::command_grant_issue](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：384 | name_words | 无 |
| P-1deb4a97db1b1fa1 | [cred::ui::CurrentCredentialFolder](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1163 | [cred::ui::CreateCredentialFolder](../../../src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp)：58 | name_words | 无 |
| P-1df6bd81daad69ff | [cred::proxy_command_name](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：6 | [cred::begin_proxy_command](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：16 | name_words | 无 |
| P-1e782aa9e9a2f47d | [cred::ui::ToolLayer::Current](../../../src/pipeline/L2-Common/L2_3-UiLayers.h)：55 | [cred::ui::locale::Current](../../../src/pipeline/L2-Common/L2_3-UiLocale.cpp)：44 | same_name | 无 |
| P-1ea82089a3057de6 | [cred::ChildEnvironment::operator=](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：39 | [cred::ui::theme::DpiScope::operator=](../../../src/pipeline/L2-Common/L2_3-UiTheme.h)：36 | same_name_weak | 无 |
| P-1ecf11607b203782 | [cred::ui::WorkspaceCanStart](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)：21 | [Start-WorkspaceEditor](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1)：204 | name_words | 无 |
| P-1f141a5c084e47c0 | [cred::ui::CreateFolderView](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1133 | [cred::ui::&lt;anonymous-namespace&gt;::CreateWorkspaceFolder](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：422 | name_words | 无 |
| P-1ffac738e13909bb | [cred::find_folder_file](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：591 | [cred::find_auth_file](../../../src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.cpp)：20 | name_words | 无 |
| P-20039261550f2536 | [cred::&lt;anonymous-namespace&gt;::GrantFileLock::GrantFileLock](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：35 | [cred::&lt;anonymous-namespace&gt;::GrantFileLock::~GrantFileLock](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：36 | name_words | 无 |
| P-2012bac8f9de2682 | [&lt;anonymous-namespace&gt;::command_placement_check](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：466 | [&lt;anonymous-namespace&gt;::command_placement_upsert](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：758 | name_words | 无 |
| P-205c898b63334ba6 | [cred::&lt;anonymous-namespace&gt;::PercentEncode](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：187 | [cred::percent_encode_query](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：320 | name_words | 无 |
| P-20a3a6181bc46a66 | [cred::ui::controls::AddRow](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：207 | [cred::ui::controls::SelectedRecord](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：233 | call_pattern | 无 |
| P-2120943c483c70d6 | [cred::ChildEnvironment::operator=](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：41 | [cred::ui::ReadWorkers::Lease::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：29 | same_name_weak | 无 |
| P-232161d01f66d03c | [cred::ui::LoadUserConfig](../../../src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp)：34 | [cred::ui::SaveUserConfig](../../../src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp)：40 | name_words | 无 |
| P-23563972b3cdbe6c | [cred::StreamRedactor::operator=](../../../src/pipeline/L1-Core/L1-StreamRedactor.h)：21 | [cred::FolderWriteSession::operator=](../../../src/pipeline/L2-Common/L2_1-FolderModel.h)：217 | same_name_weak | 无 |
| P-235c10d3739ca9cc | [cred::detail::read_folder_contracts](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：412 | [cred::detail::read_folder_rows](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：539 | name_words | 无 |
| P-236b99f871ece15e | [cred::ui::&lt;anonymous-namespace&gt;::ScrollFieldDialog](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：252 | [cred::ui::ShowFieldDialog](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：699 | name_words | 无 |
| P-238053973996149f | [cred::same_folder_snapshot](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：20 | [createFolderSnapshot](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs)：9 | name_words | 无 |
| P-23daa3a485122de3 | [cred::ui::PrimaryPanel](../../../src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp)：12 | [cred::ui::PaintPrimaryPanel](../../../src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp)：24 | name_words | 无 |
| P-2485bf5261c4e371 | [cred::CredFolderRepository::Load](../../../src/pipeline/L2-Common/L2_1-FolderRepository.cpp)：13 | [cred::ui::&lt;anonymous-namespace&gt;::Load](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：60 | same_name | 无 |
| P-24d6c8941ce9e9ca | [cred::field_strings](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：580 | [cred::validate_git_helper_draft](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：52 | call_pattern | 无 |
| P-252d69f630ae9698 | [&lt;anonymous-namespace&gt;::command_grant_issue](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：384 | [cred::ui::&lt;anonymous-namespace&gt;::IssueGrant](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：367 | name_words | 无 |
| P-253661392db617e2 | [cred::json_string](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：32 | [cred::&lt;anonymous-namespace&gt;::GetPort](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：46 | call_pattern | 无 |
| P-259ff61ceaa07319 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：157 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：421 | same_name_weak | 无 |
| P-260093c3bfb4c4e3 | [cred::ui::CurrentFolderCollection](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1212 | [cred::ui::SelectFolderRecord](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1232 | call_pattern | 无 |
| P-2695764a8437ad87 | [cred::ui::CreateWorkspacePage](../../../src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp)：77 | [cred::ui::CanCreateWorkspace](../../../src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp)：44 | name_words | 无 |
| P-26c60c224d534bed | [cred::ui::ReadWorkers::Lease::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：27 | [cred::ui::theme::DpiScope::operator=](../../../src/pipeline/L2-Common/L2_3-UiTheme.h)：36 | same_name_weak | 无 |
| P-2701cfc384126cfa | [cred::capture_command](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：195 | [cred::run_command_capture](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：211 | name_words | 无 |
| P-2705de9e5598b75d | [cred::resolve_gateway_paths](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：190 | [resolveGatewayPaths](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayConfig.mjs)：11 | name_words | 无 |
| P-273b4c42a42f3ec0 | [cred::ChildEnvironment::operator=](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：39 | [cred::ui::ReadTask::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：65 | same_name_weak | 无 |
| P-27c847b10a52c5cd | [cred::ui::&lt;anonymous-namespace&gt;::ModelStatusText](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：51 | [cred::ui::&lt;anonymous-namespace&gt;::StatusText](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：100 | name_words | 无 |
| P-27e2aabbc2554457 | [cred::ui::CurrentFolderCollection](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1212 | [cred::ui::SelectFolderCollection](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1218 | name_words | 无 |
| P-28299c108397c9e2 | [cred::ui::ShowFieldDialog](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：699 | [cred::ui::ShowGatewayDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：278 | name_words | 无 |
| P-28923c597359d59b | [cred::&lt;anonymous-namespace&gt;::Text](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：20 | [cred::ui::locale::Text](../../../src/pipeline/L2-Common/L2_3-UiLocale.cpp)：46 | same_name_weak | 无 |
| P-28e6cd5dc5a452c0 | [cred::ui::&lt;anonymous-namespace&gt;::ShowTextDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp)：100 | [cred::ui::ShowRawText](../../../src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp)：117 | name_words | 无 |
| P-293729acd3caad98 | [cred::&lt;anonymous-namespace&gt;::RunGitLsRemote](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：214 | [cred::&lt;anonymous-namespace&gt;::RunGit](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：112 | name_words | 无 |
| P-298f92899053b751 | [cred::read_machine_alias](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：77 | [cred::&lt;anonymous-namespace&gt;::ReadExistingValues](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：175 | call_pattern | 无 |
| P-2a14dc5d9a54a603 | [Invoke-ManagedWorkspaceOperation](../../../src/pipeline/L3_6-Isolation/L4_6_3-ManagedWorkspace.ps1)：64 | [Invoke-WorkspaceOperation](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1)：171 | name_words | 无 |
| P-2a30fdbf9d5ab14c | [cred::Result::value](../../../src/pipeline/L1-Core/L1-Result.h)：57 | [cred::CliOptions::value](../../../src/pipeline/L2-Common/L2_2-CliSupport.h)：24 | same_name | 无 |
| P-2b40af5ff05f2148 | [&lt;anonymous-namespace&gt;::write_folder_audit](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：451 | [cred::FolderWriteSession::FolderWriteSession](../../../src/pipeline/L2-Common/L2_1-FolderModel.h)：214 | name_words | 无 |
| P-2bbd38c51c8590e2 | [cred::validate_required_fields](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：81 | [cred::&lt;anonymous-namespace&gt;::ReadString](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：316 | call_pattern | 无 |
| P-2c5a4b157b6f8d10 | [cred::ui::&lt;anonymous-namespace&gt;::String](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：36 | [cred::&lt;anonymous-namespace&gt;::ModelSax::string](../../../src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp)：45 | same_name_weak | 无 |
| P-2cacb3fa2373b6a3 | [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.cpp)：23 | [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.cpp)：38 | call_pattern | 无 |
| P-2cdf3df6c9449fba | [cred::ui::PaintNavigationLabel](../../../src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp)：28 | [cred::ui::PaintWorkspaceNavigation](../../../src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp)：50 | name_words | 无 |
| P-2e3b79e27a3873c9 | [&lt;anonymous-namespace&gt;::command_placement_check](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：466 | [cred::check_placement](../../../src/pipeline/L3_2-Permissions/L4_2_1-Placements.cpp)：7 | name_words | 无 |
| P-2e497fd34e381477 | [cred::validate_git_helper_config](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：67 | [cred::load_git_helper_config](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：76 | name_words | 无 |
| P-2eea1e20468318c1 | [cred::ui::SetFolderWorkspace](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1186 | [cred::ui::&lt;anonymous-namespace&gt;::SetWorkspaceFolder](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：437 | name_words | 无 |
| P-2f4abe996736cfc5 | [cred::Result::Result](../../../src/pipeline/L1-Core/L1-Result.h)：28 | [cred::ScopedLogTimer::Result](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：256 | same_name | 无 |
| P-30aa761e047d538d | [cred::ui::ReadTask::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：65 | [cred::&lt;anonymous-namespace&gt;::GrantFileLock::operator=](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：40 | same_name_weak | 无 |
| P-30f27e8e4af531d4 | [cred::folder_audit_path](../../../src/pipeline/L2-Common/L2_1-FolderAudit.cpp)：29 | [cred::append_folder_audit_to](../../../src/pipeline/L2-Common/L2_1-FolderAudit.cpp)：37 | name_words | 无 |
| P-316c298b1e1e7817 | [&lt;anonymous-namespace&gt;::command_folder_check](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：862 | [cred::check_folder_references](../../../src/pipeline/L3_1-Credentials/L4_1_1-FolderValidation.cpp)：56 | name_words | 无 |
| P-31c02f9f8ddf6c4b | [cred::ui::ShowGatewayDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：278 | [cred::ui::ShowGatewayEditor](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：206 | name_words | 无 |
| P-321a6811f016c019 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：153 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：53 | same_name | 无 |
| P-32d376015afbb63f | [cred::&lt;anonymous-namespace&gt;::LogWriteVector](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：174 | [cred::LogWrite](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：219 | name_words | 无 |
| P-32f69d5b23818521 | [cred::ChildEnvironment::operator=](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：39 | [cred::ScopedSecretWipe::operator=](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：12 | same_name_weak | 无 |
| P-330551293b97b310 | [cred::FolderWriteSession::~FolderWriteSession](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：977 | [cred::FolderWriteSession::FolderWriteSession](../../../src/pipeline/L2-Common/L2_1-FolderModel.h)：216 | name_words | 无 |
| P-33775dd9050f5e72 | [cred::ScopedSecretWipe::operator=](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：12 | [cred::ui::theme::DpiScope::operator=](../../../src/pipeline/L2-Common/L2_3-UiTheme.h)：36 | same_name_weak | 无 |
| P-346b7fe8801c08a7 | [cred::ui::&lt;anonymous-namespace&gt;::LayoutAiHttpDialog](../../../src/pipeline/L3_2-Permissions/L4_2_3-AiHttpDialog.cpp)：80 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：92 | call_pattern | 无 |
| P-35964623ccf32c0d | [cred::ScopedSecretWipe::operator=](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：12 | [cred::ui::WorkspaceController::operator=](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h)：18 | same_name_weak | 无 |
| P-3621883980bee949 | [cred::ui::ToolLayer::ToolLayer](../../../src/pipeline/L2-Common/L2_3-UiLayers.h)：34 | [cred::ui::ToolLayer::ToolLayer](../../../src/pipeline/L2-Common/L2_3-UiLayers.h)：38 | name_words | 无 |
| P-36f6900f6b1cfb0d | [cred::AppContext::audit_dir](../../../src/pipeline/L2-Common/L2_2-AppContext.cpp)：18 | [cred::cred_audit_dir](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：150 | name_words | 无 |
| P-37ab5124599e3779 | [cred::ui::folder::CommandServiceApi](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：264 | [cred::ui::&lt;anonymous-namespace&gt;::ServiceApiProc](../../../src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp)：217 | name_words | 无 |
| P-37acef03152031b6 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：85 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：18 | same_name_weak | 无 |
| P-38560377d770864e | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：153 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：23 | same_name | 无 |
| P-3858f15aae27ac0d | [cred::ui::&lt;anonymous-namespace&gt;::Poll](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：42 | [cred::ui::&lt;anonymous-namespace&gt;::Poll](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：169 | same_name | 无 |
| P-385d868dea92f3ed | [cred::should_clear_clipboard](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：216 | [cred::ui::folder::ClipboardClearSeconds](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：19 | name_words | 无 |
| P-38c2485122fb9e0d | [cred::ui::CreateAppActions](../../../src/pipeline/L2-Common/L2_3-AppActions.cpp)：40 | [cred::ui::CreateAppWindow](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：813 | name_words | 无 |
| P-38e2b0527fb7e44b | [cred::ui::controls::ReadText](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：181 | [cred::read_managed_key_text](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：229 | name_words | 无 |
| P-3a10fb8a285449ba | [cred::clipboard_sequence](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：288 | [cred::clipboard_clear_if_sequence](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：292 | name_words | 无 |
| P-3a498e44058486fc | [cred::ui::CreateAppWindow](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：813 | [cred::ui::CreateAppWindow](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：840 | name_words | 无 |
| P-3ae3d5eb06e14630 | [cred::has_folder_entity](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：607 | [cred::collect_folder_entity](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：613 | name_words | 无 |
| P-3b6da7346f71ccb4 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：23 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：53 | same_name | 无 |
| P-3c0232890273828d | [cred::clipboard_clear_if_sequence](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：292 | [cred::ui::&lt;anonymous-namespace&gt;::ConfirmClipboardClear](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：224 | name_words | 无 |
| P-3c4beda000f268c6 | [cred::ChildEnvironment::operator=](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：39 | [cred::ui::GatewayController::operator=](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h)：28 | same_name_weak | 无 |
| P-3d19c517ba1ae9a4 | [&lt;anonymous-namespace&gt;::command_grant_check](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：310 | [&lt;anonymous-namespace&gt;::command_grant_issue](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：384 | name_words | 无 |
| P-3d5ded837e6c0965 | [cred::ui::&lt;anonymous-namespace&gt;::WelcomeButtonProc](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：276 | [cred::ui::&lt;anonymous-namespace&gt;::WelcomeProc](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：290 | name_words | 无 |
| P-3de3ceac73805431 | [cred::StreamRedactor::operator=](../../../src/pipeline/L1-Core/L1-StreamRedactor.h)：21 | [cred::ui::ReadTask::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：65 | same_name_weak | 无 |
| P-3e2705cfc6088904 | [cred::ScopedLogTimer::operator=](../../../src/pipeline/L2-Common/L2_2-Log.h)：49 | [cred::ui::WorkspaceController::operator=](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h)：18 | same_name_weak | 无 |
| P-3e5e396d4207d519 | [createFolderSnapshot](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs)：9 | [cred::ui::&lt;anonymous-namespace&gt;::CreateWorkspaceFolder](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：422 | name_words | 无 |
| P-3eed5e2b31e1e2e1 | [cred::ui::CanCreateCredentialFolder](../../../src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp)：26 | [cred::ui::CreateCredentialFolder](../../../src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp)：58 | name_words | 无 |
| P-3f54ecaa592b260f | [cred::ScopedSecretWipe::operator=](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：14 | [cred::ui::ReadWorkers::Lease::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：29 | same_name_weak | 无 |
| P-3f5a3fa06ce051da | [cred::ui::GatewayController::Poll](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp)：75 | [cred::ui::&lt;anonymous-namespace&gt;::Poll](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：169 | same_name | 无 |
| P-3fb38b93c333aab8 | [cred::proxy_command_name](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：6 | [cred::proxy_command_dispatched](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：35 | name_words | 无 |
| P-3fd172a6c6af1ad0 | [cred::load_service_api](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：325 | [cred::ui::&lt;anonymous-namespace&gt;::BuildServiceApi](../../../src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp)：133 | name_words | 无 |
| P-4005c97c658093d2 | [cred::FolderWriteSession::operator=](../../../src/pipeline/L2-Common/L2_1-FolderModel.h)：217 | [cred::ui::WorkspaceController::operator=](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h)：18 | same_name_weak | 无 |
| P-41878e2b7fddc7d3 | [cred::parse_service_api](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：538 | [cred::ui::&lt;anonymous-namespace&gt;::BuildServiceApi](../../../src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp)：133 | name_words | 无 |
| P-424737f42a6044bc | [cred::ui::GatewayController::Busy](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h)：34 | [cred::ui::ProxyRuntime::Busy](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：110 | same_name | 无 |
| P-42b5fca552210440 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：174 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：75 | same_name_weak | 无 |
| P-43a5b0e6772d99f6 | [cred::set_folder_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：95 | [cred::ui::SetFolderWorkspace](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1186 | name_words | 无 |
| P-43b239670d710e9a | [cred::valid_route_requirement](../../../src/pipeline/L3_2-Permissions/L4_2_1-RouteReadiness.cpp)：14 | [cred::ui::EditRouteRequirement](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：62 | name_words | 无 |
| P-43c7ef534b5f6a21 | [cred::&lt;anonymous-namespace&gt;::omitted_detail_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：212 | [cred::ui::folder::DetailFieldLabel](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：93 | name_words | 无 |
| P-43ca48ae79f86132 | [cred::ui::ReadWorkers::Lease::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：27 | [cred::ui::WorkspaceController::operator=](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h)：18 | same_name_weak | 无 |
| P-4452c7e1afd42a59 | [cred::append_delete](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1061 | [cred::append_history_restore](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1084 | call_pattern | 无 |
| P-45086b30fe467d7b | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：594 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：103 | same_name_weak | 无 |
| P-4543a1d53a934019 | [Get-WorkspaceAccountSid](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1)：16 | [Get-WorkspaceAccountResult](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1)：135 | name_words | 无 |
| P-454f21fe21734f69 | [&lt;anonymous-namespace&gt;::Owned](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：141 | [&lt;anonymous-namespace&gt;::CloseWindows](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：170 | call_pattern | 无 |
| P-456532a0d780622a | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：182 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：53 | same_name | 无 |
| P-4598b5c97ebe3d91 | [cred::StreamRedactor::Finish](../../../src/pipeline/L1-Core/L1-StreamRedactor.cpp)：60 | [cred::&lt;anonymous-namespace&gt;::Finish](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：229 | same_name | 无 |
| P-45cfec95f4ba9b78 | [cred::&lt;anonymous-namespace&gt;::LogWriteVector](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：174 | [cred::LogWrite](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：228 | name_words | 无 |
| P-45fb598f5f4c6713 | [cred::ui::PickCredentialFolder](../../../src/pipeline/L2-Common/L2_3-FolderPicker.cpp)：82 | [cred::ui::CurrentCredentialFolder](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1163 | name_words | 无 |
| P-4601e160a56068df | [cred::grant_models_subset](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：396 | [cred::ui::EditGrantModels](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：267 | name_words | 无 |
| P-4664923c16bae716 | [cred::&lt;anonymous-namespace&gt;::ReadStringArray](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：112 | [cred::&lt;anonymous-namespace&gt;::ReadRunId](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：337 | call_pattern | 无 |
| P-47db1a6979e279b7 | [cred::Result::value](../../../src/pipeline/L1-Core/L1-Result.h)：57 | [cred::ui::&lt;anonymous-namespace&gt;::Value](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：20 | same_name | 无 |
| P-4861e4fe85027303 | [cred::&lt;anonymous-namespace&gt;::GrantFileLock::operator=](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：40 | [cred::ui::PermissionTooltips::operator=](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h)：24 | same_name_weak | 无 |
| P-49b135128c8381b2 | [cred::&lt;anonymous-namespace&gt;::Add](../../../src/pipeline/L3_1-Credentials/L4_1_1-FolderValidation.cpp)：16 | [cred::ui::PermissionTooltips::Add](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：72 | same_name | 无 |
| P-4a0c8bcaf351cf79 | [cred::ui::ReadTask::Start](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：70 | [cred::&lt;anonymous-namespace&gt;::ModelSax::Start](../../../src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp)：48 | same_name | 无 |
| P-4a32c335ac819df8 | [cred::ui::CreateContractFields](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：97 | [cred::ui::LayoutContractFields](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：101 | name_words | 无 |
| P-4a966ea06619d658 | [cred::broker_cli_serve](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.cpp)：46 | [cred::broker_cli_call](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.cpp)：317 | name_words | 无 |
| P-4aa6576c2c102db8 | [cred::read_request_audit](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：107 | [cred::export_request_audit](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：110 | name_words | 无 |
| P-4b5ec7e079e4d70b | [cred::ui::WorkspaceTemplateFolder](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：75 | [cred::ui::IsWorkspaceTemplate](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：81 | name_words | 无 |
| P-4b7129a49d13856c | [cred::ui::AiAccessTray::~AiAccessTray](../../../src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.cpp)：16 | [cred::ui::AiAccessTray::AiAccessTray](../../../src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.h)：21 | name_words | 无 |
| P-4be7cd0b6dcd930d | [cred::ui::&lt;anonymous-namespace&gt;::WriteOptions](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：313 | [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp)：45 | call_pattern | 无 |
| P-4bf970d2d45c32b8 | [cred::ScopedSecretWipe::operator=](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：12 | [cred::ui::GatewayController::operator=](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h)：28 | same_name_weak | 无 |
| P-4c6d6e84f716b114 | [cred::folder_field_reference](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：106 | [cred::folder_field_groups](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：135 | name_words | 无 |
| P-4ca9f6f3a638de5b | [cred::ui::GatewayController::operator=](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h)：28 | [cred::ui::WorkspaceController::operator=](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h)：18 | same_name_weak | 无 |
| P-4d89e2932ad364af | [cred::ui::FolderCollections](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1174 | [cred::ui::SelectFolderCollection](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1218 | call_pattern | 无 |
| P-4da2da2f77e633f2 | [cred::folder_field_value](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：89 | [cred::folder_field_removable](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：257 | name_words | 无 |
| P-4db11ae3ff69bb3e | [cred::&lt;anonymous-namespace&gt;::WriteGrantEvent](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：262 | [cred::narrow_grant_models](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：440 | call_pattern | 无 |
| P-4ddac2d2864544f4 | [cred::gateway_config_files](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：115 | [cred::validate_gateway_config](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：135 | name_words | 无 |
| P-4e66ffe0c3ff857d | [cred::ui::GatewayController::Busy](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h)：34 | [cred::ui::WorkspaceController::Busy](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h)：23 | same_name | 无 |
| P-4efbdf2185431331 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：594 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：75 | same_name_weak | 无 |
| P-4fb846a19a531e5d | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：10 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：153 | same_name | 无 |
| P-4fd030a4144d22c2 | [cred::ui::&lt;anonymous-namespace&gt;::LayoutAiHttpDialog](../../../src/pipeline/L3_2-Permissions/L4_2_3-AiHttpDialog.cpp)：80 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：392 | call_pattern | 无 |
| P-5022d69cb8d80c4e | [cred::ui::PaintWorkspaceNavigation](../../../src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp)：50 | [cred::ui::PaintWorkspace](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderLayout.cpp)：29 | name_words | 无 |
| P-50404ef446b4c76c | [cred::&lt;anonymous-namespace&gt;::PreviewEntityWrite](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：85 | [cred::&lt;anonymous-namespace&gt;::PrepareEntityWrite](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：232 | name_words | 无 |
| P-510d467b019470db | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：552 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：19 | same_name | 无 |
| P-517c203b5259387a | [cred::ui::CreateAppWindow](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：813 | [cred::ui::CreateAppWindow](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：838 | name_words | 无 |
| P-51a5742272f627e6 | [cred::ui::ShowIsolationSetup](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：24 | [cred::ui::&lt;anonymous-namespace&gt;::OwnerFields](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：292 | call_pattern | 无 |
| P-52140ff7da6df0bc | [cred::broker_auth_message](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：288 | [cred::verify_broker_auth](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：447 | name_words | 无 |
| P-52ed63b50f913779 | [cred::ui::ProxyInstance::Busy](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h)：21 | [cred::ui::WorkspaceController::Busy](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h)：23 | same_name | 无 |
| P-53e02e084f031666 | [cred::ScopedSecretWipe::operator=](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：14 | [cred::&lt;anonymous-namespace&gt;::GrantFileLock::operator=](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：40 | same_name_weak | 无 |
| P-5435935f30ccec53 | [cred::proxy_command_allowed](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：10 | [cred::begin_proxy_command](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：16 | name_words | 无 |
| P-54dc6e4699e5095b | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：157 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：174 | same_name_weak | 无 |
| P-55876582292acf73 | [cred::ui::ShowNetworkDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp)：365 | [cred::ui::ShowPermissionConcepts](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：67 | call_pattern | 无 |
| P-55edecedcffc478f | [&lt;anonymous-namespace&gt;::command_grant_check](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：310 | [&lt;anonymous-namespace&gt;::command_grant_revoke](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：418 | name_words | 无 |
| P-5687fd98a7b4ef50 | [cred::ui::WorkspaceCanClose](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)：25 | [Request-WorkspaceClose](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1)：159 | name_words | 无 |
| P-56de14df19ccf98a | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：552 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：153 | same_name | 无 |
| P-56e1106d9db84ac2 | [cred::ScopedSecretWipe::~ScopedSecretWipe](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：159 | [cred::ScopedSecretWipe::ScopedSecretWipe](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：9 | name_words | 无 |
| P-571234dc0cc7cb2b | [cred::ui::ReadTask::Busy](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：68 | [cred::ui::ProxyInstance::Busy](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h)：21 | same_name | 无 |
| P-573bae72216965c6 | [cred::ui::CopyFileField](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：220 | [cred::ui::OpenFileField](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：268 | name_words | 无 |
| P-57b649d155c176d4 | [cred::ui::FileFieldReferences](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：204 | [cred::ui::FileFieldValue](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：236 | name_words | 无 |
| P-57faf6091f171aa6 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：594 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：230 | same_name_weak | 无 |
| P-58a6ddbdc5d1a3cc | [&lt;anonymous-namespace&gt;::command_folder_check](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：862 | [&lt;anonymous-namespace&gt;::command_folder_keys](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：939 | name_words | 无 |
| P-593d817abc5280fb | [cred::ui::ReadTask::ReadTask](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：63 | [cred::ui::ReadTask::ReadTask](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：64 | name_words | 无 |
| P-59bf07f74bb9ad8c | [cred::ui::CreateDevelopmentView](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：507 | [cred::ui::RefreshDevelopmentView](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：517 | name_words | 无 |
| P-59e1d5e8f287d139 | [cred::ui::WorkspaceCanStart](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)：21 | [cred::ui::CanCreateWorkspace](../../../src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp)：44 | name_words | 无 |
| P-5b6416c662778b28 | [&lt;anonymous-namespace&gt;::command_grant_revoke](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：418 | [cred::revoke_grant](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：370 | name_words | 无 |
| P-5cfeaaadf8d17fc3 | [cred::ui::folder::ClipboardClearSeconds](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：19 | [cred::ui::folder::ClearClipboard](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：208 | name_words | 无 |
| P-5d1f03f99f172c8a | [cred::should_clear_clipboard](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：216 | [cred::ui::&lt;anonymous-namespace&gt;::ConfirmClipboardClear](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：224 | name_words | 无 |
| P-5d3ebde3cb0ff0a7 | [cred::ui::ProxyRuntime::Select](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：23 | [cred::ui::&lt;anonymous-namespace&gt;::Select](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：42 | same_name | 无 |
| P-5d607c275596d386 | [cred::seed_text_file](../../../src/pipeline/L2-Common/L2_1-FolderSupport.cpp)：67 | [cred::&lt;anonymous-namespace&gt;::ReadTextFileW](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：180 | name_words | 无 |
| P-5da7fdd03cd0cf43 | [cred::ui::ShowPermissionDialog](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：740 | [cred::ui::ShowAiAccessDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：283 | name_words | 无 |
| P-5de6b583dc091601 | [cred::ScopedLogTimer::ScopedLogTimer](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：233 | [cred::ScopedLogTimer::~ScopedLogTimer](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：237 | name_words | 无 |
| P-5e24bdedf5dc6353 | [cred::ui::SetModalContentHeight](../../../src/pipeline/L2-Common/L2_3-UiModal.cpp)：134 | [cred::ui::theme::DpiScope::DpiScope](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：101 | call_pattern | 无 |
| P-5f01ce3fbbd7218b | [cred::ui::theme::Font](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：123 | [cred::ui::&lt;anonymous-namespace&gt;::Font](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：28 | same_name | 无 |
| P-5f03777711888b6c | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：75 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：552 | same_name | 无 |
| P-5f867db3947de392 | [cred::web_url_authority](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：340 | [cred::auth_url_origin](../../../src/pipeline/L3_4-Git/L4_4_1-HostPolicy.cpp)：36 | call_pattern | 无 |
| P-5fcf13b46e1504e0 | [cred::ui::folder::ClearClipboard](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：208 | [cred::ui::&lt;anonymous-namespace&gt;::ConfirmClipboardClear](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：224 | name_words | 无 |
| P-5fd4c46a72e8e818 | [cred::ScopedSecretWipe::operator=](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：12 | [cred::ui::PermissionTooltips::operator=](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h)：24 | same_name_weak | 无 |
| P-600b46dd44697b31 | [cred::set_folder_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：95 | [cred::folder_field_reference](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：106 | name_words | 无 |
| P-60e7e4fa27301a79 | [cred::&lt;anonymous-namespace&gt;::GrantFileLock::~GrantFileLock](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：36 | [cred::&lt;anonymous-namespace&gt;::GrantFileLock::GrantFileLock](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：39 | name_words | 无 |
| P-61e0b838e8b187bd | [cred::load_gateway_config](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：122 | [cred::save_gateway_config](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：199 | name_words | 无 |
| P-61f3f58e292862d5 | [cred::ui::CreateAppActions](../../../src/pipeline/L2-Common/L2_3-AppActions.cpp)：40 | [cred::ui::CreateAppWindow](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：838 | name_words | 无 |
| P-624d297cbde89b32 | [createFolderSnapshot](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs)：9 | [cred::ui::CreateDemoFolder](../../../src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp)：82 | name_words | 无 |
| P-62984e4449276c8a | [cred::gateway_config_files](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：115 | [cred::save_gateway_config](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：199 | name_words | 无 |
| P-62a06adae9f2dd7f | [cred::read_request_audits](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：63 | [cred::read_request_audit](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：107 | name_words | 无 |
| P-632e777d718f622d | [cred::ui::ShowRecordDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-RecordDialog.cpp)：12 | [cred::ui::ShowPermissionDialog](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：740 | name_words | 无 |
| P-633096514e64a642 | [cred::ui::PageLayer::Layout](../../../src/pipeline/L2-Common/L2_3-UiLayers.h)：23 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：552 | same_name | 无 |
| P-6331ad4010ebeb93 | [cred::ui::PermissionTooltips::PermissionTooltips](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h)：22 | [cred::ui::PermissionTooltips::PermissionTooltips](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h)：23 | name_words | 无 |
| P-6485fabbd4a5c41f | [cred::ui::WorkspaceLabel::Text](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：21 | [cred::ui::&lt;anonymous-namespace&gt;::Text](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：50 | same_name_weak | 无 |
| P-65d08ddf358c04fa | [cred::&lt;anonymous-namespace&gt;::GrantFileLock::operator=](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：40 | [cred::ui::WorkspaceController::operator=](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h)：18 | same_name_weak | 无 |
| P-661b69ee7d34389d | [cred::parse_grant_event](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：490 | [cred::grant_event_json](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：496 | name_words | 无 |
| P-6631430778d0f4eb | [cred::validate_git_helper_config](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：67 | [cred::GitHelperConfigKey](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：207 | name_words | 无 |
| P-67104c3fc84a72d3 | [cred::ui::folder::ClipboardClearSeconds](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：19 | [cred::ui::&lt;anonymous-namespace&gt;::ConfirmClipboardClear](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：224 | name_words | 无 |
| P-6710a2616401d714 | [cred::inspect_http_model](../../../src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp)：73 | [cred::&lt;anonymous-namespace&gt;::inspect_authenticated_http](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：522 | name_words | 无 |
| P-673593bb30a23fdf | [cred::ui::controls::LayoutButtons](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：81 | [cred::ui::&lt;anonymous-namespace&gt;::Height](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：51 | call_pattern | 无 |
| P-6800c2f42d5d4ded | [cred::field_label](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：123 | [cred::ui::FileFieldLabel](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：120 | name_words | 无 |
| P-6806aa63c1672ced | [cred::&lt;anonymous-namespace&gt;::SelectWriteFile](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：53 | [cred::&lt;anonymous-namespace&gt;::WriteTextFileW](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：168 | name_words | 无 |
| P-6867e425b930e44c | [cred::ui::FileFieldValue](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：236 | [cred::ui::OpenFileField](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：268 | name_words | 无 |
| P-687bad58c19cf2ec | [cred::clipboard_clear_if_sequence](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：292 | [cred::ui::folder::ClipboardClearSeconds](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：19 | name_words | 无 |
| P-68a26049ab8696ae | [cred::ui::ProxyRuntime::Selected](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：34 | [cred::ui::&lt;anonymous-namespace&gt;::Selected](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：70 | same_name | 无 |
| P-694f714b521da462 | [cred::ui::&lt;anonymous-namespace&gt;::Selected](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：76 | [cred::ui::ProxyRuntime::Selected](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：34 | same_name | 无 |
| P-6a28500005de5c6e | [cred::ui::&lt;anonymous-namespace&gt;::CreateWorkspaceFolder](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：422 | [cred::ui::&lt;anonymous-namespace&gt;::SetWorkspaceFolder](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：437 | name_words | 无 |
| P-6b01fd98833ec6e3 | [cred::ScopedSecretWipe::~ScopedSecretWipe](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：159 | [cred::ScopedSecretWipe::ScopedSecretWipe](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：11 | name_words | 无 |
| P-6b0918938a44138e | [cred::&lt;anonymous-namespace&gt;::optional_string](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：90 | [cred::&lt;anonymous-namespace&gt;::ReadStringArray](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：112 | call_pattern | 无 |
| P-6c018a3bcadcabc5 | [cred::json_string](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：32 | [cred::validate_git_helper_draft](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：52 | call_pattern | 无 |
| P-6c5c4f0a8e85cc31 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：72 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：75 | same_name_weak | 无 |
| P-6ce9b7a197241737 | [Invoke-ManagedWorkspaceNative](../../../src/pipeline/L3_6-Isolation/L4_6_3-ManagedWorkspace.ps1)：13 | [Invoke-ManagedWorkspaceOperation](../../../src/pipeline/L3_6-Isolation/L4_6_3-ManagedWorkspace.ps1)：64 | name_words | 无 |
| P-6d167ecb37599d23 | [cred::ui::theme::&lt;anonymous-namespace&gt;::Resources::Resources](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：16 | [cred::ui::&lt;anonymous-namespace&gt;::Resources](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：111 | same_name | 无 |
| P-6d32d9737957b6f8 | [cred::folder_record_fields](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：110 | [cred::ui::SelectFolderRecord](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1232 | name_words | 无 |
| P-6d73874906c1d743 | [cred::folder_field_reference](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：106 | [cred::folder_field_removable](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：257 | name_words | 无 |
| P-6d8744a8ed1ae38c | [cred::ui::&lt;anonymous-namespace&gt;::Refresh](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：25 | [cred::ui::&lt;anonymous-namespace&gt;::Refresh](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：32 | same_name | 无 |
| P-6da4be9b6954b461 | [&lt;anonymous-namespace&gt;::command_grant_revoke](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：418 | [cred::ui::&lt;anonymous-namespace&gt;::RevokeGrant](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：518 | name_words | 无 |
| P-6e8a01691d502fb8 | [cred::auth_url_origin](../../../src/pipeline/L3_4-Git/L4_4_1-HostPolicy.cpp)：36 | [cred::credential_auth_url](../../../src/pipeline/L3_4-Git/L4_4_1-HostPolicy.cpp)：49 | name_words | 无 |
| P-6edaff0d46bfa918 | [cred::FolderWriteSession::operator=](../../../src/pipeline/L2-Common/L2_1-FolderModel.h)：217 | [cred::&lt;anonymous-namespace&gt;::GrantFileLock::operator=](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：40 | same_name_weak | 无 |
| P-701e8bc67024808a | [cred::&lt;anonymous-namespace&gt;::ParseEvent](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：223 | [cred::parse_grant_event](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：490 | name_words | 无 |
| P-7067a1127fbb48df | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：421 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：75 | same_name_weak | 无 |
| P-711f7fddcec2bbda | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：30 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：75 | same_name_weak | 无 |
| P-7151bac8313dbea0 | [cred::ScopedSecretWipe::ScopedSecretWipe](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：9 | [cred::ScopedSecretWipe::ScopedSecretWipe](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：11 | name_words | 无 |
| P-7187a2684fc434b9 | [cred::detail::read_folder_rows](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：539 | [cred::query_folder_rows](../../../src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp)：34 | name_words | 无 |
| P-71cc1d4e635db76d | [cred::ui::ShowPermissionDialog](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：740 | [cred::ui::ShowPermissionConcepts](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：67 | name_words | 无 |
| P-71fe4cbceb1f1535 | [&lt;anonymous-namespace&gt;::command_placement_upsert](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：758 | [cred::UpsertPlacement](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：708 | name_words | 无 |
| P-72295ac0a6d9d845 | [cred::FolderWriteSession::operator=](../../../src/pipeline/L2-Common/L2_1-FolderModel.h)：217 | [cred::ChildEnvironment::operator=](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：39 | same_name_weak | 无 |
| P-7265f9fcaa299854 | [cred::validate_gateway_config](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：135 | [loadGatewayConfig](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayConfig.mjs)：28 | name_words | 无 |
| P-734fa432305295ce | [cred::ScopedSecretWipe::operator=](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：14 | [cred::ui::PermissionTooltips::operator=](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h)：24 | same_name_weak | 无 |
| P-73a15bc5dc58a56d | [cred::narrow_grant_models](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：440 | [cred::ui::EditGrantModels](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：267 | name_words | 无 |
| P-73bfa333e6a94118 | [cred::ScopedSecretWipe::operator=](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：14 | [cred::ui::ReadWorkers::Lease::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：27 | same_name_weak | 无 |
| P-74b737c859f13a74 | [cred::ui::ProxyRuntime::Busy](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：110 | [cred::ui::WorkspaceController::Busy](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h)：23 | same_name | 无 |
| P-74bb22102aa4de3d | [cred::ui::RunApplication](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：844 | [cred::ui::RunApplication](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：888 | name_words | 无 |
| P-74cfd831f1b890e2 | [cred::FolderWriteSession::operator=](../../../src/pipeline/L2-Common/L2_1-FolderModel.h)：217 | [cred::ui::ReadWorkers::Lease::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：29 | same_name_weak | 无 |
| P-7564e376ade755c5 | [cred::export_request_audit](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：110 | [cred::save_request_audit_export](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：130 | name_words | 无 |
| P-75f57f1f4d003a5d | [cred::StreamRedactor::operator=](../../../src/pipeline/L1-Core/L1-StreamRedactor.h)：21 | [cred::ui::ReadWorkers::Lease::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：27 | same_name_weak | 无 |
| P-7640b4dea4562f61 | [cred::ui::&lt;anonymous-namespace&gt;::ModelsFromText](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：58 | [cred::ui::&lt;anonymous-namespace&gt;::ModelsFromChecks](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：70 | name_words | 无 |
| P-767c9c8ad0cd9d70 | [cred::ui::WorkspaceController::Begin](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)：35 | [cred::ui::&lt;anonymous-namespace&gt;::Begin](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：318 | same_name | 无 |
| P-77b11135e9a4be35 | [cred::ui::ReadWorkers::Lease::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：27 | [cred::ui::PermissionTooltips::operator=](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h)：24 | same_name_weak | 无 |
| P-77ed97eee75bec3f | [cred::ui::PermissionTooltips::operator=](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h)：24 | [cred::ui::WorkspaceController::operator=](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h)：18 | same_name_weak | 无 |
| P-7807ad5c67d7d3ec | [cred::ChildEnvironment::operator=](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：41 | [cred::ScopedLogTimer::operator=](../../../src/pipeline/L2-Common/L2_2-Log.h)：49 | same_name_weak | 无 |
| P-78457105d6428433 | [cred::ui::&lt;anonymous-namespace&gt;::Selected](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：127 | [cred::ui::&lt;anonymous-namespace&gt;::Selected](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：76 | same_name | 无 |
| P-78cd0ef502de348d | [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.cpp)：23 | [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp)：45 | call_pattern | 无 |
| P-79700c42cc3f4e55 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：18 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：174 | same_name_weak | 无 |
| P-7972a5023c45e827 | [cred::ui::ProxyRuntime::Begin](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：43 | [cred::ui::WorkspaceController::Begin](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)：35 | same_name | 无 |
| P-799acf63496897b1 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：153 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：392 | same_name | 无 |
| P-79c37b069255523f | [cred::ScopedLogTimer::operator=](../../../src/pipeline/L2-Common/L2_2-Log.h)：49 | [cred::ui::ReadWorkers::Lease::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：29 | same_name_weak | 无 |
| P-7a750b54ed657f40 | [cred::append_create_unlocked](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：869 | [cred::append_create](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1013 | name_words | 无 |
| P-7ae91429a4b327be | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：18 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：421 | same_name_weak | 无 |
| P-7c3dd23f147530b0 | [&lt;anonymous-namespace&gt;::command_grant_check](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：310 | [&lt;anonymous-namespace&gt;::command_folder_check](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：862 | name_words | 无 |
| P-7ca5f28cab8ef33c | [cred::WinHttpTransport::Send](../../../src/pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.cpp)：88 | [&lt;anonymous-namespace&gt;::Send](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：227 | same_name | 无 |
| P-7ce92b875da815e0 | [cred::ui::WorkspaceFieldFor](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：99 | [cred::ui::MergeWorkspaceField](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：122 | name_words | 无 |
| P-7d03d4440d2887bc | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：552 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：36 | same_name | 无 |
| P-7dfc3702f8e74877 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：153 | [cred::ui::&lt;anonymous-namespace&gt;::LayoutServiceApiDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp)：172 | call_pattern | 无 |
| P-7e54eb5e91deebf2 | [cred::&lt;anonymous-namespace&gt;::validate_http_resource](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：282 | [cred::&lt;anonymous-namespace&gt;::validate_http_send](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：344 | name_words | 无 |
| P-7f11f556cb22dbf7 | [cred::append_update](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1029 | [cred::append_history_restore](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1084 | call_pattern | 无 |
| P-7f568b0720067b03 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：53 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：392 | same_name | 无 |
| P-7f67bc67f42cd9f8 | [cred::proxy_command_name](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：6 | [cred::next_proxy_command](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：38 | name_words | 无 |
| P-7f8b45e3428c01af | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：85 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：594 | same_name_weak | 无 |
| P-80c8b49240dcd243 | [cred::ui::controls::SelectRecord](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：241 | [cred::ui::SelectFolderRecord](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1232 | name_words | 无 |
| P-81c8a65e096a1bd6 | [cred::FolderWriteSession::operator=](../../../src/pipeline/L2-Common/L2_1-FolderModel.h)：217 | [cred::ui::GatewayController::operator=](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h)：28 | same_name_weak | 无 |
| P-81f1e4077606d087 | [cred::grant_models_subset](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：396 | [cred::narrow_grant_models](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：440 | name_words | 无 |
| P-833d40e58069b2da | [cred::ui::WorkspaceTemplateFolder](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：75 | [cred::ui::SetFolderWorkspace](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1186 | name_words | 无 |
| P-8377ce7b0414d777 | [cred::rotate_file_backup](../../../src/pipeline/L2-Common/L2_1-FolderSupport.cpp)：52 | [cred::&lt;anonymous-namespace&gt;::BackupFile](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：174 | name_words | 无 |
| P-83e4f29c703015a7 | [cred::network_overview](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：123 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：114 | call_pattern | 无 |
| P-84c49b25ab6888cd | [cred::ui::ReadWorkers::Lease::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：29 | [cred::ui::GatewayController::operator=](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h)：28 | same_name_weak | 无 |
| P-86774ff5137ca71e | [cred::ui::&lt;anonymous-namespace&gt;::HumanGrant](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：428 | [cred::ui::CreateHumanGrant](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：271 | name_words | 无 |
| P-86fa45290d965f5b | [cred::&lt;anonymous-namespace&gt;::HostAllowed](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：108 | [cred::&lt;anonymous-namespace&gt;::ServiceIsCodeHost](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：141 | call_pattern | 无 |
| P-87b4899847cd5269 | [cred::ui::CreateFolderView](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1133 | [createFolderSnapshot](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs)：9 | name_words | 无 |
| P-8801f6ce5b109c61 | [cred::ChildEnvironment::operator=](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：41 | [cred::ui::PermissionTooltips::operator=](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h)：24 | same_name_weak | 无 |
| P-885f9f4706a86677 | [cred::set_folder_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：95 | [cred::folder_field_groups](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：135 | name_words | 无 |
| P-886ca983f44114ad | [cred::ui::PageLayer::Layout](../../../src/pipeline/L2-Common/L2_3-UiLayers.h)：23 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：72 | same_name | 无 |
| P-888ded1f5daaadd8 | [cred::ui::ReadWorkers::Acquire](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：32 | [cred::&lt;anonymous-namespace&gt;::GrantFileLock::Acquire](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：42 | same_name | 无 |
| P-89c8004e09c82216 | [cred::append_history_restore](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1084 | [cred::append_restore](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1100 | name_words | 无 |
| P-89e0deb2863f74b9 | [cred::find_current_row](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：598 | [cred::ui::CurrentFolderRow](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1205 | name_words | 无 |
| P-8a73a4ef1878f77b | [cred::ui::CreateContractActions](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：30 | [cred::ui::CreateContractField](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：39 | name_words | 无 |
| P-8ae5411cc29efa24 | [cred::ui::ProxyRuntime::Begin](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：43 | [cred::ui::&lt;anonymous-namespace&gt;::Begin](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：318 | same_name | 无 |
| P-8bf33128603eb684 | [cred::&lt;anonymous-namespace&gt;::row_rev](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：509 | [cred::&lt;anonymous-namespace&gt;::GetPort](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：46 | call_pattern | 无 |
| P-8c0698fc80be0c53 | [cred::&lt;anonymous-namespace&gt;::PreviewEntityWrite](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：85 | [cred::&lt;anonymous-namespace&gt;::CommitEntityWrite](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：265 | name_words | 无 |
| P-8c7adc925d289d42 | [cred::ui::&lt;anonymous-namespace&gt;::Selected](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：76 | [cred::ui::&lt;anonymous-namespace&gt;::Selected](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：70 | same_name | 无 |
| P-8d14f099e88bf1ce | [cred::validate_human_grant](../../../src/pipeline/L3_2-Permissions/L4_2_2-HumanGrant.cpp)：18 | [cred::ui::CreateHumanGrant](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：271 | name_words | 无 |
| P-8d791d74416c673d | [cred::set_folder_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：95 | [cred::ui::SetFolderCollections](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1247 | name_words | 无 |
| P-8dcc35aaaa27746b | [cred::ui::&lt;anonymous-namespace&gt;::WriteOptions](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：313 | [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.cpp)：38 | call_pattern | 无 |
| P-8e674df4732bff50 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：182 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：36 | same_name | 无 |
| P-8f1f835278b3dcc5 | [cred::&lt;anonymous-namespace&gt;::GrantFileLock::GrantFileLock](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：35 | [cred::&lt;anonymous-namespace&gt;::GrantFileLock::GrantFileLock](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：39 | name_words | 无 |
| P-8f56b8b82371249e | [cred::HandleBrokerRequestInternal](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：555 | [cred::handle_broker_request](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：744 | name_words | 无 |
| P-9070a19a75ab8d8e | [cred::&lt;anonymous-namespace&gt;::ValidPlacementId](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：141 | [cred::&lt;anonymous-namespace&gt;::ValidPlacementState](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：152 | name_words | 无 |
| P-90af53fc14af3ea3 | [Invoke-DesktopJsonProcess](../../../src/pipeline/L3_6-Isolation/L4_6_2-DesktopRuntime.ps1)：2 | [Invoke-ManagedWorkspaceNative](../../../src/pipeline/L3_6-Isolation/L4_6_3-ManagedWorkspace.ps1)：13 | call_pattern | 无 |
| P-90dd9af392a66365 | [cred::ui::&lt;anonymous-namespace&gt;::CreateWorkspaceFolder](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：422 | [cred::ui::CreateCredentialFolder](../../../src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp)：58 | name_words | 无 |
| P-915819138bf4d08f | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：75 | [cred::ui::PageLayer::Layout](../../../src/pipeline/L2-Common/L2_3-UiLayers.h)：23 | same_name | 无 |
| P-916416e4907ce7d1 | [cred::ui::WorkspaceCanClose](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)：25 | [cred::ui::CanCreateWorkspace](../../../src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp)：44 | name_words | 无 |
| P-92b3a75c7a6ebce0 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：85 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：157 | same_name_weak | 无 |
| P-92e4fdf85c3ffe32 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：153 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：19 | same_name | 无 |
| P-93bb3d16fd9f1d15 | [cred::ui::PermissionDialogFolder](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：738 | [cred::ui::ProjectPermissionFolder](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：62 | name_words | 无 |
| P-948123ca4219977d | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：594 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：30 | same_name_weak | 无 |
| P-94ce6e45cbfdb550 | [Get-WorkspaceCurrentSid](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1)：15 | [Get-WorkspaceAccountSid](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1)：16 | name_words | 无 |
| P-94f69c8b89eb10c4 | [cred::ui::ShowGatewayDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：278 | [cred::ui::ShowGatewayEditor](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：140 | name_words | 无 |
| P-960ad7c138e92915 | [cred::ui::ReadWorkers::Lease::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：27 | [cred::ui::GatewayController::operator=](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h)：28 | same_name_weak | 无 |
| P-9636284cf19bc077 | [cred::ScopedSecretWipe::operator=](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：12 | [cred::&lt;anonymous-namespace&gt;::GrantFileLock::operator=](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：40 | same_name_weak | 无 |
| P-96d16f3834f7cc2e | [cred::ui::FileFieldReferences](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：204 | [cred::ui::CopyFileField](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：220 | name_words | 无 |
| P-9713b03305db61c0 | [cred::ui::ReadWorkers::Lease::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：29 | [cred::&lt;anonymous-namespace&gt;::GrantFileLock::operator=](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：40 | same_name_weak | 无 |
| P-97d689eb14c4db63 | [cred::network_primary_endpoint](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：265 | [cred::network_endpoint_matches](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：282 | name_words | 无 |
| P-9812a58bb7b1c7b7 | [cred::StreamRedactor::operator=](../../../src/pipeline/L1-Core/L1-StreamRedactor.h)：21 | [cred::ScopedSecretWipe::operator=](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：12 | same_name_weak | 无 |
| P-9876e3d0f2a695a1 | [cred::is_public_label_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：65 | [cred::ui::folder::DetailFieldLabel](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：93 | name_words | 无 |
| P-99231adee51c4485 | [cred::ui::SetFolderWorkspace](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1186 | [cred::ui::SetFolderCollections](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1247 | name_words | 无 |
| P-9974e01ccc7bf242 | [cred::&lt;anonymous-namespace&gt;::HandleGitLsRemote](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：370 | [cred::handle_git_credential](../../../src/pipeline/L3_4-Git/L4_4_2-GitCredential.cpp)：93 | name_words | 无 |
| P-9c588ddd4bbd0be0 | [cred::load_gateway_config](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：122 | [cred::validate_gateway_config](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：135 | name_words | 无 |
| P-9c6310738c32d5d6 | [cred::ChildEnvironment::operator=](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：39 | [cred::ui::ReadWorkers::Lease::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：27 | same_name_weak | 无 |
| P-9c721eed29ede88c | [cred::ui::EditGrantScope](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：219 | [cred::ui::EditGrantModels](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：267 | name_words | 无 |
| P-9ccc7aa74556abe3 | [cred::FolderWriteSession::operator=](../../../src/pipeline/L2-Common/L2_1-FolderModel.h)：217 | [cred::ui::PermissionTooltips::operator=](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h)：24 | same_name_weak | 无 |
| P-9e019fed65588ff3 | [cred::FolderWriteSession::operator=](../../../src/pipeline/L2-Common/L2_1-FolderModel.h)：217 | [cred::ui::theme::DpiScope::operator=](../../../src/pipeline/L2-Common/L2_3-UiTheme.h)：36 | same_name_weak | 无 |
| P-9fb5058e55352873 | [cred::ui::GatewayController::Begin](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp)：50 | [cred::ui::ProxyRuntime::Begin](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：43 | same_name | 无 |
| P-9fc53bc4c8c1a023 | [cred::ui::&lt;anonymous-namespace&gt;::LayoutAiHttpDialog](../../../src/pipeline/L3_2-Permissions/L4_2_3-AiHttpDialog.cpp)：80 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：182 | call_pattern | 无 |
| P-a08dfed80e747cfc | [cred::ui::folder::ActiveFile](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：69 | [cred::ui::folder::ActiveFile](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：78 | name_words | 无 |
| P-a1760fe5407d71bb | [&lt;anonymous-namespace&gt;::command_credential_upsert](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：665 | [cred::UpsertCredential](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：393 | name_words | 无 |
| P-a208868bdd6ab8e0 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：552 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：53 | same_name | 无 |
| P-a276f65a8b42db65 | [cred::ui::GatewayController::Begin](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp)：50 | [cred::ui::&lt;anonymous-namespace&gt;::Begin](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：318 | same_name | 无 |
| P-a27ac3637788f03d | [cred::ui::&lt;anonymous-namespace&gt;::PermissionActions](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：570 | [cred::ui::PermissionActionsText](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：46 | name_words | 无 |
| P-a3576122aaa94ace | [cred::ui::&lt;anonymous-namespace&gt;::Poll](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：169 | [cred::ui::WorkspaceController::Poll](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)：90 | same_name | 无 |
| P-a364cf58cf7716bb | [&lt;anonymous-namespace&gt;::command_list_folder](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：189 | [&lt;anonymous-namespace&gt;::command_folder_check](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：862 | name_words | 无 |
| P-a38136b2ca6ad26e | [cred::ui::CopyFileField](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：220 | [cred::ui::FileFieldValue](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：236 | name_words | 无 |
| P-a3cdf2c4131c69d3 | [cred::StreamRedactor::operator=](../../../src/pipeline/L1-Core/L1-StreamRedactor.h)：21 | [cred::ui::PermissionTooltips::operator=](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h)：24 | same_name_weak | 无 |
| P-a3eefcbe082ed217 | [cred::ui::ShowNetworkDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp)：365 | [cred::ui::ShowRecordDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-RecordDialog.cpp)：12 | name_words | 无 |
| P-a414046caa891df4 | [cred::ui::ReadTask::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：65 | [cred::ui::GatewayController::operator=](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h)：28 | same_name_weak | 无 |
| P-a4450731468b5f18 | [cred::&lt;anonymous-namespace&gt;::ModelSax::key](../../../src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp)：56 | [cred::ui::&lt;anonymous-namespace&gt;::Key](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：12 | same_name | 无 |
| P-a505f555cf05e604 | [cred::ui::ShowFieldDialog](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：699 | [cred::ui::&lt;anonymous-namespace&gt;::ShowTextDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp)：100 | name_words | 无 |
| P-a5d7ab9880c9cc15 | [cred::ui::ShowFieldDialog](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：699 | [cred::ui::ShowPermissionDialog](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：740 | name_words | 无 |
| P-a5dce4e4cc9e8ec3 | [cred::ui::ShowAiHttpAccessDialog](../../../src/pipeline/L3_2-Permissions/L4_2_3-AiHttpDialog.cpp)：224 | [cred::ui::ShowAiAccessDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：283 | name_words | 无 |
| P-a619825f515f739e | [cred::find_auth_file](../../../src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.cpp)：20 | [cred::find_ai_auth_key](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：406 | name_words | 无 |
| P-a69abffc12faf975 | [cred::PipeStreamSink::PipeStreamSink](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.cpp)：29 | [cred::BrokerStreamSink::~BrokerStreamSink](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerStream.h)：10 | name_words | 无 |
| P-a6c41c743a4eab2a | [cred::ui::&lt;anonymous-namespace&gt;::ShowTextDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp)：100 | [cred::ui::ShowRecordDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-RecordDialog.cpp)：12 | name_words | 无 |
| P-a6e1521dedd15167 | [cred::&lt;anonymous-namespace&gt;::LogFolderFailure](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：774 | [cred::ui::&lt;anonymous-namespace&gt;::ShowFolderFailure](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：236 | name_words | 无 |
| P-a6e55792f83ea649 | [cred::validate_human_grant](../../../src/pipeline/L3_2-Permissions/L4_2_2-HumanGrant.cpp)：18 | [cred::ui::&lt;anonymous-namespace&gt;::HumanGrant](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：428 | name_words | 无 |
| P-a6eb059ae9eca752 | [cred::ui::CreateFolderView](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1133 | [cred::ui::CreateDemoFolder](../../../src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp)：82 | name_words | 无 |
| P-a7a758bf661159b3 | [cred::ScopedLogTimer::operator=](../../../src/pipeline/L2-Common/L2_2-Log.h)：49 | [cred::ScopedSecretWipe::operator=](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：14 | same_name_weak | 无 |
| P-a887961c30aed80c | [cred::ScopedSecretWipe::ScopedSecretWipe](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：9 | [cred::ScopedSecretWipe::ScopedSecretWipe](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：13 | name_words | 无 |
| P-a9a27e2a319f7436 | [cred::set_folder_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：95 | [cred::ui::&lt;anonymous-namespace&gt;::SetWorkspaceFolder](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：437 | name_words | 无 |
| P-aa9defc15745fb5a | [cred::ChildEnvironment::operator=](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：41 | [cred::ui::ReadTask::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：65 | same_name_weak | 无 |
| P-aaba7ce27ad21842 | [cred::FolderWriteSession::operator=](../../../src/pipeline/L2-Common/L2_1-FolderModel.h)：217 | [cred::ui::ReadWorkers::Lease::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：27 | same_name_weak | 无 |
| P-ab311d91b023b022 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：18 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：75 | same_name_weak | 无 |
| P-ababbd886996ca9b | [cred::StreamRedactor::operator=](../../../src/pipeline/L1-Core/L1-StreamRedactor.h)：21 | [cred::ChildEnvironment::operator=](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：41 | same_name_weak | 无 |
| P-abf2d138b993882d | [cred::ui::permission_duration::Populate](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDuration.h)：22 | [cred::ui::&lt;anonymous-namespace&gt;::Populate](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：98 | same_name | 无 |
| P-ac066d7cbbc1dda6 | [cred::ui::FileFieldLabel](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：120 | [cred::ui::FileFieldValue](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：236 | name_words | 无 |
| P-ac425e079e9b26e9 | [cred::ui::controls::AddColumn](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：198 | [cred::ui::controls::AddRow](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：207 | call_pattern | 无 |
| P-ad535643e1bcfbc8 | [cred::ui::PageLayer::Layout](../../../src/pipeline/L2-Common/L2_3-UiLayers.h)：23 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：153 | same_name | 无 |
| P-ae0a549d9021df52 | [cred::network_endpoint_matches](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：282 | [cred::network_endpoint_openable](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：311 | name_words | 无 |
| P-ae1fe535fc0073e9 | [cred::&lt;anonymous-namespace&gt;::Text](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：20 | [cred::ui::&lt;anonymous-namespace&gt;::Text](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：50 | same_name_weak | 无 |
| P-b02f2cbce575f9ac | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：18 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：594 | same_name_weak | 无 |
| P-b04e07a42ddb54ef | [cred::clipboard_write_text](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：220 | [cred::&lt;anonymous-namespace&gt;::WriteTextFileW](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：168 | name_words | 无 |
| P-b051a3a1850b1a35 | [cred::ui::&lt;anonymous-namespace&gt;::LayoutServiceApiDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp)：172 | [cred::ui::ShowServiceApiDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp)：389 | name_words | 无 |
| P-b10444f44d1e5da7 | [cred::BrokerHttpUseCase::Execute](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：374 | [cred::&lt;anonymous-namespace&gt;::execute](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：91 | same_name | 无 |
| P-b1159fd93ba56c5b | [cred::&lt;anonymous-namespace&gt;::StartsWithLower](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：66 | [cred::&lt;anonymous-namespace&gt;::SanitizeName](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：69 | call_pattern | 无 |
| P-b16f1dc627b29fac | [cred::ui::ProxyRuntime::Busy](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：110 | [cred::ui::ProxyInstance::Busy](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h)：21 | same_name | 无 |
| P-b1c4f2bf6b5dd680 | [cred::ui::folder::CommandServiceApi](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：264 | [cred::load_service_api](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：325 | name_words | 无 |
| P-b1e211e4e01e5ac6 | [cred::ui::FileFieldLabel](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：120 | [cred::ui::FileFieldReferences](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：204 | name_words | 无 |
| P-b1fcdb51d6d87bcd | [cred::EditCommands::Edit](../../../src/pipeline/L2-Common/L2_1-EditCommands.cpp)：24 | [cred::ui::&lt;anonymous-namespace&gt;::Edit](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：255 | same_name | 无 |
| P-b2b4d0f9ff875625 | [cred::ui::&lt;anonymous-namespace&gt;::CreateWorkspaceFolder](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：422 | [cred::ui::CanCreateWorkspace](../../../src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp)：44 | name_words | 无 |
| P-b2e3812c4008be65 | [&lt;anonymous-namespace&gt;::write_folder_audit](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：451 | [cred::folder_audit_path](../../../src/pipeline/L2-Common/L2_1-FolderAudit.cpp)：29 | name_words | 无 |
| P-b2ea4aff08fde8a5 | [cred::ScopedSecretWipe::operator=](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：14 | [cred::ui::ReadTask::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：65 | same_name_weak | 无 |
| P-b4347e37b93cc249 | [cred::StreamRedactor::operator=](../../../src/pipeline/L1-Core/L1-StreamRedactor.h)：21 | [cred::&lt;anonymous-namespace&gt;::GrantFileLock::operator=](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：40 | same_name_weak | 无 |
| P-b464bd97eaaf1b1b | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：594 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：72 | same_name_weak | 无 |
| P-b49a7ee80e84022b | [cred::ChildEnvironment::operator=](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：39 | [cred::&lt;anonymous-namespace&gt;::GrantFileLock::operator=](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：40 | same_name_weak | 无 |
| P-b4a8bc5e0639f324 | [cred::ui::PageLayer::Layout](../../../src/pipeline/L2-Common/L2_3-UiLayers.h)：23 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：19 | same_name | 无 |
| P-b4dbaf3460086c6a | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：174 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：72 | same_name_weak | 无 |
| P-b54ce8b22014586f | [cred::save_gateway_config](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：199 | [loadGatewayConfig](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayConfig.mjs)：28 | name_words | 无 |
| P-b54cf2fb88dea090 | [cred::folder_field_groups](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：135 | [cred::folder_field_removable](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：257 | name_words | 无 |
| P-b5f6b71314359a7c | [cred::ui::CurrentCredentialFolder](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1163 | [cred::ui::CurrentFolderCollection](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1212 | name_words | 无 |
| P-b6d3b8c091874de0 | [cred::ScopedSecretWipe::operator=](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：14 | [cred::ui::GatewayController::operator=](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h)：28 | same_name_weak | 无 |
| P-b6f53ee99dccc01b | [cred::ui::&lt;anonymous-namespace&gt;::LayoutFieldDialog](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：143 | [cred::ui::ShowFieldDialog](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：699 | name_words | 无 |
| P-b704a12b02fcc071 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：552 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：23 | same_name | 无 |
| P-b779514c5e063279 | [cred::ui::EditGrantScope](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：219 | [cred::ui::ShowPermissionConcepts](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：67 | call_pattern | 无 |
| P-b797662f07af4462 | [cred::seed_text_file](../../../src/pipeline/L2-Common/L2_1-FolderSupport.cpp)：67 | [cred::&lt;anonymous-namespace&gt;::WriteTextFileW](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：168 | name_words | 无 |
| P-b80c34905b7e995c | [&lt;anonymous-namespace&gt;::command_grant_check](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：310 | [&lt;anonymous-namespace&gt;::command_placement_check](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：466 | name_words | 无 |
| P-b8160d3cde5efa49 | [cred::ui::CreateFolderView](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1133 | [cred::ui::CreateCredentialFolder](../../../src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp)：58 | name_words | 无 |
| P-b881a5dc12c375b8 | [cred::ScopedSecretWipe::operator=](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：12 | [cred::ui::ReadTask::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：65 | same_name_weak | 无 |
| P-b8ab35381b7b55e3 | [cred::ui::GatewayController::GatewayController](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h)：26 | [cred::ui::GatewayController::GatewayController](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h)：27 | name_words | 无 |
| P-b8b3fe0cc12a296e | [cred::validate_required_fields](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：81 | [cred::&lt;anonymous-namespace&gt;::ReadStringArray](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：112 | call_pattern | 无 |
| P-b9712a943e2106b5 | [&lt;anonymous-namespace&gt;::write_folder_audit](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：451 | [cred::append_folder_audit_to](../../../src/pipeline/L2-Common/L2_1-FolderAudit.cpp)：37 | name_words | 无 |
| P-b9832063d1517fd4 | [cred::ScopedLogTimer::Result](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：256 | [&lt;anonymous-namespace&gt;::Result](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：115 | same_name | 无 |
| P-ba275fef876dfc52 | [cred::ScopedSecretWipe::ScopedSecretWipe](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：11 | [cred::ScopedSecretWipe::ScopedSecretWipe](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：13 | name_words | 无 |
| P-ba44f6a1eb59e32b | [cred::ui::theme::Card](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：176 | [cred::ui::&lt;anonymous-namespace&gt;::Arrow](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：156 | call_pattern | 无 |
| P-ba5a5bc34014456b | [cred::ChildEnvironment::operator=](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：39 | [cred::ui::ReadWorkers::Lease::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：29 | same_name_weak | 无 |
| P-bb3107c2089bdd47 | [cred::ui::&lt;anonymous-namespace&gt;::Read](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：35 | [cred::ui::&lt;anonymous-namespace&gt;::Read](../../../src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp)：11 | same_name_weak | 无 |
| P-bb5425b16a44dd92 | [cred::ChildEnvironment::operator=](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：41 | [cred::&lt;anonymous-namespace&gt;::GrantFileLock::operator=](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：40 | same_name_weak | 无 |
| P-bbd4dfba768712bc | [cred::ui::PageLayer::Layout](../../../src/pipeline/L2-Common/L2_3-UiLayers.h)：23 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：23 | same_name | 无 |
| P-bbebf99167159a14 | [cred::load_folder_file](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：785 | [cred::load_folder](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：790 | name_words | 无 |
| P-bc2f3ae172edcaa0 | [cred::ChildEnvironment::operator=](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：41 | [cred::ui::ReadWorkers::Lease::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：27 | same_name_weak | 无 |
| P-bc46b4ae10d7b178 | [cred::ui::PageLayer::Layout](../../../src/pipeline/L2-Common/L2_3-UiLayers.h)：23 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：10 | same_name | 无 |
| P-bc7a5e3a810f9c5f | [cred::gateway_config_files](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：115 | [cred::load_gateway_config](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：122 | name_words | 无 |
| P-bd0458cc8ed119f4 | [cred::parse_service_api](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：538 | [cred::ui::&lt;anonymous-namespace&gt;::ServiceApiProc](../../../src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp)：217 | name_words | 无 |
| P-bde5d0003ee14cbb | [cred::load_folder_file](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：785 | [cred::find_folder_file](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：591 | name_words | 无 |
| P-bde61f0bb08ba413 | [createFolderSnapshot](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs)：9 | [cred::ui::CreateCredentialFolder](../../../src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp)：58 | name_words | 无 |
| P-bdfb6f5fae2f18ae | [Check-Path](../../../src/pipeline/L3_6-Isolation/L4_6_2-IsolationApply.ps1)：34 | [Assert-WorkspacePath](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1)：7 | call_pattern | 无 |
| P-be1075cb06278a58 | [cred::StreamRedactor::operator=](../../../src/pipeline/L1-Core/L1-StreamRedactor.h)：21 | [cred::ScopedSecretWipe::operator=](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：14 | same_name_weak | 无 |
| P-bf0175e1b2a4e046 | [cred::ui::SetFolderWorkspace](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1186 | [cred::ui::&lt;anonymous-namespace&gt;::CreateWorkspaceFolder](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：422 | name_words | 无 |
| P-bf799bbe9103ab65 | [cred::ui::ShowPermissionDialog](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：740 | [cred::ui::ShowGatewayDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：278 | name_words | 无 |
| P-bff096ac3ee0fb96 | [cred::&lt;anonymous-namespace&gt;::NormalizeBasePath](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：142 | [cred::ui::&lt;anonymous-namespace&gt;::EndpointBasePath](../../../src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp)：82 | name_words | 无 |
| P-c03da6e2ea9dee4c | [cred::proxy_command_dispatched](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：35 | [cred::next_proxy_command](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：38 | name_words | 无 |
| P-c0dded890206b419 | [cred::ui::CreateWorkspacePage](../../../src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp)：77 | [cred::ui::&lt;anonymous-namespace&gt;::CreateWorkspaceFolder](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：422 | name_words | 无 |
| P-c0df1a06d48c233e | [cred::ui::theme::DpiScope::operator=](../../../src/pipeline/L2-Common/L2_3-UiTheme.h)：36 | [cred::ui::WorkspaceController::operator=](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h)：18 | same_name_weak | 无 |
| P-c1004780a3d2b4bb | [cred::ui::CreateAppActions](../../../src/pipeline/L2-Common/L2_3-AppActions.cpp)：40 | [cred::ui::CreateAppWindow](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：840 | name_words | 无 |
| P-c12b9f3323536d44 | [cred::ChildEnvironment::operator=](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：41 | [cred::ScopedSecretWipe::operator=](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：12 | same_name_weak | 无 |
| P-c1ebf2c75671418c | [loadGatewayConfig](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayConfig.mjs)：28 | [cred::ui::LoadUserConfig](../../../src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp)：34 | name_words | 无 |
| P-c2d17fe30e366c1a | [cred::ScopedLogTimer::operator=](../../../src/pipeline/L2-Common/L2_2-Log.h)：49 | [cred::ui::ReadTask::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：65 | same_name_weak | 无 |
| P-c3bea745baaced51 | [cred::ui::CreateContractField](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：39 | [cred::ui::CreateContractFields](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：97 | name_words | 无 |
| P-c5776ff8076e030e | [cred::ui::GatewayController::Busy](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h)：34 | [cred::ui::ProxyInstance::Busy](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h)：21 | same_name | 无 |
| P-c57e892dd60566d6 | [cred::ui::WorkspaceController::WorkspaceController](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h)：16 | [cred::ui::WorkspaceController::WorkspaceController](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h)：17 | name_words | 无 |
| P-c592c658a274ccb5 | [cred::ui::AppIcon](../../../src/pipeline/L2-Common/L2_3-AppIcon.cpp)：15 | [cred::ui::DrawAppIcon](../../../src/pipeline/L2-Common/L2_3-AppIcon.cpp)：23 | name_words | 无 |
| P-c5c17388c47f1339 | [cred::erase_folder_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：100 | [cred::folder_field_removable](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：257 | name_words | 无 |
| P-c6ee16c994244977 | [cred::parse_git_credential_request](../../../src/pipeline/L3_4-Git/L4_4_2-GitCredential.cpp)：70 | [cred::parse_git_credential_request](../../../src/pipeline/L3_4-Git/L4_4_2-GitCredential.cpp)：77 | name_words | 无 |
| P-c75429863f4d3ecd | [cred::ui::same_file_reference](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：18 | [cred::ui::ChooseFileReference](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：207 | name_words | 无 |
| P-c7812428fc5636a7 | [cred::ui::PickDataFile](../../../src/pipeline/L2-Common/L2_3-UiFilePicker.cpp)：9 | [cred::ui::PickDataFiles](../../../src/pipeline/L2-Common/L2_3-UiFilePicker.cpp)：27 | name_words | 无 |
| P-c84bf852711cd5ab | [cred::row_state_active](../../../src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp)：12 | [cred::&lt;anonymous-namespace&gt;::ActiveRow](../../../src/pipeline/L3_2-Permissions/L4_2_2-HumanGrant.cpp)：11 | name_words | 无 |
| P-c8e8f8df87712ee8 | [cred::ui::theme::&lt;anonymous-namespace&gt;::Measure](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：51 | [cred::ui::&lt;anonymous-namespace&gt;::Measure](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：126 | same_name | 无 |
| P-c90b3892f3e1ffdb | [cred::read_request_audit](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：107 | [cred::read_audit_directory](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：139 | name_words | 无 |
| P-c98f3d8ccf263b8b | [&lt;anonymous-namespace&gt;::command_list_folder](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：189 | [&lt;anonymous-namespace&gt;::command_folder_ssh](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：920 | name_words | 无 |
| P-c9aa4583767fb860 | [Convert-DesktopPassword](../../../src/pipeline/L3_6-Isolation/L4_6_2-DesktopRuntime.ps1)：38 | [New-DesktopPassword](../../../src/pipeline/L3_6-Isolation/L4_6_2-DesktopRuntime.ps1)：45 | name_words | 无 |
| P-ca5dcb7242eb9c19 | [cred::ScopedLogTimer::operator=](../../../src/pipeline/L2-Common/L2_2-Log.h)：49 | [cred::&lt;anonymous-namespace&gt;::GrantFileLock::operator=](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：40 | same_name_weak | 无 |
| P-cb0aa4b93cdb3033 | [cred::ui::PermissionConcepts](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：42 | [cred::ui::ShowPermissionConcepts](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：67 | name_words | 无 |
| P-cb5f186a3d640e11 | [cred::ui::CreateHumanGrant](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：271 | [cred::ui::CreateHumanGrantWithSubmit](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：276 | name_words | 无 |
| P-cbbfcffded677586 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：153 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：36 | same_name | 无 |
| P-cbf3c2a5e7af3cb0 | [cred::ui::PermissionDialogFolder](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：738 | [cred::ui::ShowPermissionDialog](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：740 | name_words | 无 |
| P-cc076479d1987aa4 | [cred::ui::&lt;anonymous-namespace&gt;::CandidateSummary](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：111 | [cred::ui::&lt;anonymous-namespace&gt;::SelectedSummary](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：132 | call_pattern | 无 |
| P-cc4d92c1517dd6ea | [cred::validate_gateway_config](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：135 | [cred::save_gateway_config](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：199 | name_words | 无 |
| P-cc8ef9666c53b361 | [cred::gateway_config_files](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：115 | [loadGatewayConfig](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayConfig.mjs)：28 | name_words | 无 |
| P-ccd5752bcc89e5df | [cred::ui::ShowFieldDialog](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：699 | [cred::ui::ShowAiAccessDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：283 | name_words | 无 |
| P-cd251d5d83f7f0e2 | [cred::folder_audit_path](../../../src/pipeline/L2-Common/L2_1-FolderAudit.cpp)：29 | [cred::append_folder_audit](../../../src/pipeline/L2-Common/L2_1-FolderAudit.cpp)：33 | name_words | 无 |
| P-cdb394cdc153b80e | [cred::ChildEnvironment::operator=](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：41 | [cred::ui::theme::DpiScope::operator=](../../../src/pipeline/L2-Common/L2_3-UiTheme.h)：36 | same_name_weak | 无 |
| P-cea8dbf9c14e4201 | [cred::ui::ReadTask::Busy](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：68 | [cred::ui::WorkspaceController::Busy](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h)：23 | same_name | 无 |
| P-d10b984ca8e8df9f | [&lt;anonymous-namespace&gt;::write_folder_audit](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：451 | [cred::FolderWriteSession::FolderWriteSession](../../../src/pipeline/L2-Common/L2_1-FolderModel.h)：216 | name_words | 无 |
| P-d113b83ecda3e505 | [cred::AppContext::log_path](../../../src/pipeline/L2-Common/L2_2-AppContext.cpp)：23 | [cred::DefaultLogPath](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：144 | name_words | 无 |
| P-d1467d31fc09c4af | [cred::ui::ShowRawText](../../../src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp)：117 | [cred::ui::ShowSecretText](../../../src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp)：137 | name_words | 无 |
| P-d1bb7c4cb050bcb1 | [cred::ChildEnvironment::operator=](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：39 | [cred::ScopedLogTimer::operator=](../../../src/pipeline/L2-Common/L2_2-Log.h)：49 | same_name_weak | 无 |
| P-d2335d1c7d18c601 | [cred::ScopedSecretWipe::operator=](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：12 | [cred::ui::ReadWorkers::Lease::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：29 | same_name_weak | 无 |
| P-d261613debf37b33 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：72 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：53 | same_name | 无 |
| P-d26b5fca8c38c7ac | [cred::ui::&lt;anonymous-namespace&gt;::Actions](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：74 | [cred::ui::&lt;anonymous-namespace&gt;::Actions](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：97 | same_name | 无 |
| P-d2f18a112d981829 | [cred::FolderWriteSession::operator=](../../../src/pipeline/L2-Common/L2_1-FolderModel.h)：217 | [cred::ui::ReadTask::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：65 | same_name_weak | 无 |
| P-d34d38cb1a0af317 | [cred::ui::PickFolder](../../../src/pipeline/L2-Common/L2_3-FolderPicker.cpp)：72 | [cred::ui::PickCredentialFolder](../../../src/pipeline/L2-Common/L2_3-FolderPicker.cpp)：82 | name_words | 无 |
| P-d37f830cec405182 | [cred::write_text_atomic](../../../src/pipeline/L2-Common/L2_1-FolderSupport.cpp)：113 | [cred::clipboard_write_text](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：220 | name_words | 无 |
| P-d3f78207025d050a | [cred::ui::PageLayer::Layout](../../../src/pipeline/L2-Common/L2_3-UiLayers.h)：23 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：392 | same_name | 无 |
| P-d4591847b166fc86 | [cred::narrow_grant_models](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：440 | [cred::ui::&lt;anonymous-namespace&gt;::NarrowModels](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：477 | name_words | 无 |
| P-d48afc54894c6746 | [cred::parse_grant_event](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：490 | [cred::&lt;anonymous-namespace&gt;::WriteGrantEvent](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：262 | name_words | 无 |
| P-d4ae869a16593d2f | [cred::check_placement](../../../src/pipeline/L3_2-Permissions/L4_2_1-Placements.cpp)：7 | [cred::ui::&lt;anonymous-namespace&gt;::ListHttpCredentials](../../../src/pipeline/L3_2-Permissions/L4_2_3-AiHttpDialog.cpp)：50 | call_pattern | 无 |
| P-d4e921f1d1284ae8 | [cred::ui::ReadWorkers::Lease::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：27 | [cred::&lt;anonymous-namespace&gt;::GrantFileLock::operator=](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：40 | same_name_weak | 无 |
| P-d657e58673a11e80 | [cred::folder_field_value](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：89 | [cred::ui::FileFieldValue](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：236 | name_words | 无 |
| P-d734ab3db9f688d4 | [cred::set_folder_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：95 | [cred::folder_field_removable](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：257 | name_words | 无 |
| P-d74b04c34e112764 | [&lt;anonymous-namespace&gt;::command_grant_list](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：261 | [&lt;anonymous-namespace&gt;::command_grant_revoke](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：418 | name_words | 无 |
| P-d836343a4ee9ba4e | [cred::&lt;anonymous-namespace&gt;::Read](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：52 | [cred::ui::&lt;anonymous-namespace&gt;::Read](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：35 | same_name_weak | 无 |
| P-d8e0d1e00e252250 | [cred::ui::ReadWorkers::Lease::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：29 | [cred::ui::theme::DpiScope::operator=](../../../src/pipeline/L2-Common/L2_3-UiTheme.h)：36 | same_name_weak | 无 |
| P-d91ec6246a062471 | [cred::ui::locale::Text](../../../src/pipeline/L2-Common/L2_3-UiLocale.cpp)：46 | [cred::ui::WorkspaceLabel::Text](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：21 | same_name_weak | 无 |
| P-d997a91f5b896ab3 | [cred::ui::&lt;anonymous-namespace&gt;::BuildServiceApi](../../../src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp)：133 | [cred::ui::&lt;anonymous-namespace&gt;::ServiceApiProc](../../../src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp)：217 | name_words | 无 |
| P-d9bc904141d46a3b | [cred::StreamRedactor::operator=](../../../src/pipeline/L1-Core/L1-StreamRedactor.h)：21 | [cred::ChildEnvironment::operator=](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：39 | same_name_weak | 无 |
| P-d9d2b96dec51151c | [&lt;anonymous-namespace&gt;::command_folder_ssh](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：920 | [&lt;anonymous-namespace&gt;::command_folder_keys](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：939 | name_words | 无 |
| P-da74385e5dfafac9 | [cred::StreamRedactor::operator=](../../../src/pipeline/L1-Core/L1-StreamRedactor.h)：21 | [cred::ScopedLogTimer::operator=](../../../src/pipeline/L2-Common/L2_2-Log.h)：49 | same_name_weak | 无 |
| P-dad7db9135b33655 | [cred::ui::FileFieldLabel](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：120 | [cred::ui::folder::DetailFieldLabel](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：93 | name_words | 无 |
| P-db0e6b1f9ac47892 | [cred::ui::&lt;anonymous-namespace&gt;::LayoutAiHttpDialog](../../../src/pipeline/L3_2-Permissions/L4_2_3-AiHttpDialog.cpp)：80 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：19 | call_pattern | 无 |
| P-db7ef34c20e63b67 | [cred::ChildEnvironment::operator=](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：39 | [cred::ui::WorkspaceController::operator=](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h)：18 | same_name_weak | 无 |
| P-dbd497332f58c6ea | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：92 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：36 | same_name | 无 |
| P-dbe7f857ffec7d62 | [cred::StreamRedactor::operator=](../../../src/pipeline/L1-Core/L1-StreamRedactor.h)：21 | [cred::ui::GatewayController::operator=](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h)：28 | same_name_weak | 无 |
| P-dc9d58d35b065f10 | [cred::proxy_command_name](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：6 | [cred::proxy_command_allowed](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：10 | name_words | 无 |
| P-dcdc175b9625ef49 | [cred::broker_call_stream](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.cpp)：199 | [cred::broker_cli_call](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.cpp)：317 | name_words | 无 |
| P-dd70e95ca89b9f63 | [cred::ScopedLogTimer::operator=](../../../src/pipeline/L2-Common/L2_2-Log.h)：49 | [cred::ui::GatewayController::operator=](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h)：28 | same_name_weak | 无 |
| P-ded13f8bcccb0a49 | [cred::ui::locale::Text](../../../src/pipeline/L2-Common/L2_3-UiLocale.cpp)：46 | [cred::ui::theme::Text](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：184 | same_name_weak | 无 |
| P-dede432cf6c55b5e | [cred::ui::PageLayer::Layout](../../../src/pipeline/L2-Common/L2_3-UiLayers.h)：23 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：92 | same_name | 无 |
| P-dfbaa3e890b6f801 | [cred::&lt;anonymous-namespace&gt;::StreamFailureCode](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：114 | [cred::&lt;anonymous-namespace&gt;::StreamFailureMessage](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：119 | name_words | 无 |
| P-dfe332c0a604f7a7 | [cred::ui::theme::&lt;anonymous-namespace&gt;::Measure](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：51 | [cred::ui::&lt;anonymous-namespace&gt;::Measure](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：86 | same_name | 无 |
| P-e02c1eccc6a92803 | [Invoke-WorkspaceLauncher](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1)：132 | [Invoke-WorkspaceOperation](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1)：171 | name_words | 无 |
| P-e0416c2fcd0bea42 | [cred::ui::controls::AddRow](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：207 | [cred::ui::controls::SelectRecord](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：241 | call_pattern | 无 |
| P-e07e1dfeeea2a903 | [cred::ui::theme::DpiScope::operator=](../../../src/pipeline/L2-Common/L2_3-UiTheme.h)：36 | [cred::&lt;anonymous-namespace&gt;::GrantFileLock::operator=](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：40 | same_name_weak | 无 |
| P-e1304b191ac49f92 | [cred::ui::&lt;anonymous-namespace&gt;::EditPreference](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：39 | [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：63 | call_pattern | 无 |
| P-e208d16d8691b74d | [cred::erase_folder_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：100 | [cred::folder_field_groups](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：135 | name_words | 无 |
| P-e22f4c3f5fd7378a | [cred::ui::PageLayer::Layout](../../../src/pipeline/L2-Common/L2_3-UiLayers.h)：23 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：182 | same_name | 无 |
| P-e250e63f66bb5b2d | [cred::&lt;anonymous-namespace&gt;::ParseHttpsUrl](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：47 | [cred::&lt;anonymous-namespace&gt;::IsPrivateHost](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：113 | call_pattern | 无 |
| P-e3047fd062a4416f | [cred::ui::ContractViewFields](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：27 | [cred::ui::LayoutContractFields](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：101 | name_words | 无 |
| P-e34a41939fe36ee0 | [cred::&lt;anonymous-namespace&gt;::Text](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：20 | [cred::ui::WorkspaceLabel::Text](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：21 | same_name_weak | 无 |
| P-e35bae1bece5757a | [cred::ui::FolderCollectionLabel](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1180 | [cred::ui::CurrentFolderCollection](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1212 | name_words | 无 |
| P-e38ba63962c60297 | [cred::grant_scope_subset](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：405 | [cred::ui::EditGrantScope](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：219 | name_words | 无 |
| P-e3ccd8bdea661b76 | [cred::Result::value](../../../src/pipeline/L1-Core/L1-Result.h)：61 | [cred::CliOptions::value](../../../src/pipeline/L2-Common/L2_2-CliSupport.h)：24 | same_name | 无 |
| P-e3f65e002258709a | [cred::ScopedSecretWipe::operator=](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：14 | [cred::ui::WorkspaceController::operator=](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h)：18 | same_name_weak | 无 |
| P-e60744ae50df40b0 | [cred::ui::ParseWorkspaceContract](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：47 | [cred::ui::BuiltinWorkspaceContract](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：98 | name_words | 无 |
| P-e68d81ab648e9677 | [cred::ui::theme::DpiScope::operator=](../../../src/pipeline/L2-Common/L2_3-UiTheme.h)：36 | [cred::ui::GatewayController::operator=](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h)：28 | same_name_weak | 无 |
| P-e693a49ae6bf54d0 | [cred::ui::folder::CommandServiceApi](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：264 | [cred::parse_service_api](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：538 | name_words | 无 |
| P-e698fb232b2a82fb | [cred::ui::ReadTask::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：65 | [cred::ui::WorkspaceController::operator=](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h)：18 | same_name_weak | 无 |
| P-e7c9a1a7310058f4 | [cred::FolderWriteSession::~FolderWriteSession](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：977 | [cred::FolderWriteSession::FolderWriteSession](../../../src/pipeline/L2-Common/L2_1-FolderModel.h)：214 | name_words | 无 |
| P-e7e2fb16b45a36d8 | [cred::run_folder_git_credential](../../../src/pipeline/L0-Pre/L0-AuthCli.cpp)：48 | [&lt;anonymous-namespace&gt;::command_folder_git_credential](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：898 | name_words | 无 |
| P-e8cfe05432987857 | [cred::&lt;anonymous-namespace&gt;::PrepareEntityWrite](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：232 | [cred::&lt;anonymous-namespace&gt;::RollbackEntityWrite](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：252 | name_words | 无 |
| P-e91a6314638d4493 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：75 | [cred::ui::&lt;anonymous-namespace&gt;::LayoutDevelopment](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：115 | call_pattern | 无 |
| P-e99ae79b84a5b2cf | [cred::ui::ReadWorkers::Lease::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：29 | [cred::ui::PermissionTooltips::operator=](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h)：24 | same_name_weak | 无 |
| P-ea35bd6f53e15b29 | [cred::append_create_unlocked](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：869 | [cred::append_create](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1021 | name_words | 无 |
| P-ea5537f5110fdc82 | [cred::ui::&lt;anonymous-namespace&gt;::Selected](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：127 | [cred::ui::ProxyRuntime::Selected](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：34 | same_name | 无 |
| P-ea7ead112d2d8376 | [cred::ui::ReadTask::operator=](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：65 | [cred::ui::PermissionTooltips::operator=](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h)：24 | same_name_weak | 无 |
| P-ebb8f53aa022605f | [cred::StreamRedactor::operator=](../../../src/pipeline/L1-Core/L1-StreamRedactor.h)：21 | [cred::ui::theme::DpiScope::operator=](../../../src/pipeline/L2-Common/L2_3-UiTheme.h)：36 | same_name_weak | 无 |
| P-ebd33dbebdbe23a6 | [cred::FolderWriteSession::operator=](../../../src/pipeline/L2-Common/L2_1-FolderModel.h)：217 | [cred::ScopedSecretWipe::operator=](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：12 | same_name_weak | 无 |
| P-ec94127b9f2185ae | [cred::field_label](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：123 | [cred::ui::folder::DetailFieldLabel](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：93 | name_words | 无 |
| P-edcc9ac23a417d92 | [cred::ChildEnvironment::operator=](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：39 | [cred::ui::PermissionTooltips::operator=](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h)：24 | same_name_weak | 无 |
| P-ee057da995bdc0b9 | [cred::ScopedLogTimer::operator=](../../../src/pipeline/L2-Common/L2_2-Log.h)：49 | [cred::ui::theme::DpiScope::operator=](../../../src/pipeline/L2-Common/L2_3-UiTheme.h)：36 | same_name_weak | 无 |
| P-ee5c67d451de3b78 | [cred::detail::read_folder_rows](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：539 | [cred::detail::scan_max_revision](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：715 | call_pattern | 无 |
| P-ee7480c10042ef56 | [cred::ui::&lt;anonymous-namespace&gt;::ShowTextDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp)：100 | [cred::ui::ShowPermissionDialog](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：740 | name_words | 无 |
| P-eea1628aafc23a71 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：72 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：421 | same_name_weak | 无 |
| P-eeac6143e4899a86 | [cred::ui::CreateDevelopmentView](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：507 | [cred::ui::CreateWelcomeView](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：333 | name_words | 无 |
| P-ef0017f7b24e21e9 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：157 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：594 | same_name_weak | 无 |
| P-ef224fa276a71fa4 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：85 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：72 | same_name_weak | 无 |
| P-ef9e381fda7d2a8b | [cred::ui::FileFieldLabel](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：120 | [cred::ui::OpenFileField](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：268 | name_words | 无 |
| P-f0c97f38730b86ba | [cred::write_text_atomic](../../../src/pipeline/L2-Common/L2_1-FolderSupport.cpp)：113 | [cred::&lt;anonymous-namespace&gt;::WriteTextFileW](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：168 | name_words | 无 |
| P-f0d93daffdcfd746 | [cred::load_service_api](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：325 | [cred::ui::&lt;anonymous-namespace&gt;::ServiceApiProc](../../../src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp)：217 | name_words | 无 |
| P-f12969a7abe9b56f | [cred::load_gateway_config](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：122 | [loadGatewayConfig](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayConfig.mjs)：28 | name_words | 无 |
| P-f15c20c4d7b54507 | [cred::ui::WorkspaceTemplateFolder](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：75 | [cred::ui::&lt;anonymous-namespace&gt;::CreateWorkspaceFolder](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：422 | name_words | 无 |
| P-f1fa61d98adaf3ee | [cred::ui::FileFieldCopyValue](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：231 | [cred::ui::FileFieldValue](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：236 | name_words | 无 |
| P-f25e53ba0edb6820 | [cred::ScopedSecretWipe::operator=](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：14 | [cred::ui::theme::DpiScope::operator=](../../../src/pipeline/L2-Common/L2_3-UiTheme.h)：36 | same_name_weak | 无 |
| P-f2a164ec43e575a6 | [cred::ui::&lt;anonymous-namespace&gt;::Refresh](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：32 | [&lt;anonymous-namespace&gt;::Refresh](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：182 | same_name | 无 |
| P-f2c93421de1d6417 | [cred::ui::theme::Text](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：184 | [cred::ui::WorkspaceLabel::Text](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：21 | same_name_weak | 无 |
| P-f2eae6f0034061f3 | [cred::ui::ShowRecordDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-RecordDialog.cpp)：12 | [cred::ui::ShowAiAccessDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：283 | name_words | 无 |
| P-f393a51e819e7043 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.cpp)：10 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：552 | same_name | 无 |
| P-f3bf4b4a6c616263 | [cred::&lt;anonymous-namespace&gt;::PreviewEntityWrite](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：85 | [cred::&lt;anonymous-namespace&gt;::RollbackEntityWrite](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：252 | name_words | 无 |
| P-f3df03b9d79b4b26 | [cred::ui::ShowIsolationSetup](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：24 | [cred::ui::&lt;anonymous-namespace&gt;::ShowSetupReview](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：168 | name_words | 无 |
| P-f43f460a386f1695 | [cred::HandleBrokerRequestInternal](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：555 | [cred::handle_broker_request_stream](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：751 | name_words | 无 |
| P-f480a3617d4bc922 | [cred::FolderWriteSession::operator=](../../../src/pipeline/L2-Common/L2_1-FolderModel.h)：217 | [cred::ScopedSecretWipe::operator=](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：14 | same_name_weak | 无 |
| P-f49bcf708a4ccda6 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：72 | [cred::ui::&lt;anonymous-namespace&gt;::LayoutDevelopment](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：115 | call_pattern | 无 |
| P-f4b282195160bbfc | [cred::ui::ShowFieldDialog](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：699 | [cred::ui::ShowNetworkDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp)：365 | name_words | 无 |
| P-f56be68e34ff40e0 | [cred::&lt;anonymous-namespace&gt;::Text](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：20 | [cred::ui::theme::Text](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：184 | same_name_weak | 无 |
| P-f61bc5c642c01e17 | [cred::ui::WorkspaceTemplateFolder](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：75 | [cred::ui::&lt;anonymous-namespace&gt;::SetWorkspaceFolder](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：437 | name_words | 无 |
| P-f62400162f730772 | [cred::ScopedLogTimer::operator=](../../../src/pipeline/L2-Common/L2_2-Log.h)：49 | [cred::ui::PermissionTooltips::operator=](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h)：24 | same_name_weak | 无 |
| P-f63d1d4c5e4a2050 | [&lt;anonymous-namespace&gt;::command_service_upsert](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：722 | [cred::ui::folder::CommandServiceApi](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：264 | name_words | 无 |
| P-f68202bc7febbfa6 | [cred::proxy_command_name](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：6 | [cred::reject_proxy_command](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：30 | name_words | 无 |
| P-f6a1e256ddd64abc | [cred::Result::Result](../../../src/pipeline/L1-Core/L1-Result.h)：28 | [&lt;anonymous-namespace&gt;::Result](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：115 | same_name | 无 |
| P-f70612dc9fcfa4a5 | [cred::validate_required_fields](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：81 | [cred::&lt;anonymous-namespace&gt;::ReadRunId](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：337 | call_pattern | 无 |
| P-f72a31d7f59ec455 | [cred::ui::ShowRecordDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-RecordDialog.cpp)：12 | [cred::ui::ShowGatewayDialog](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：278 | name_words | 无 |
| P-f7957f05107697ec | [cred::ui::&lt;anonymous-namespace&gt;::HttpBinding](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：533 | [cred::check_http_binding_limits](../../../src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp)：112 | name_words | 无 |
| P-f7a27f2e997ac0fd | [&lt;anonymous-namespace&gt;::command_service_upsert](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：722 | [cred::UpsertService](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：560 | name_words | 无 |
| P-f7ae132bcc47e184 | [cred::config_path](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：109 | [cred::ui::DefaultUserConfigPath](../../../src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp)：57 | name_words | 无 |
| P-f8050b766d794a73 | [cred::ui::&lt;anonymous-namespace&gt;::FieldTabProc](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：265 | [cred::ui::&lt;anonymous-namespace&gt;::FieldProc](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：428 | name_words | 无 |
| P-f818fa6052f711cb | [cred::run_folder_git_credential](../../../src/pipeline/L0-Pre/L0-AuthCli.cpp)：48 | [cred::&lt;anonymous-namespace&gt;::RunGit](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：112 | name_words | 无 |
| P-f856d46cf2d51341 | [cred::ui::&lt;anonymous-namespace&gt;::ShowTextDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp)：100 | [cred::ui::ShowSecretText](../../../src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp)：137 | name_words | 无 |
| P-f8663a72fd82399a | [cred::ui::PageLayer::Layout](../../../src/pipeline/L2-Common/L2_3-UiLayers.h)：23 | [cred::ui::&lt;anonymous-namespace&gt;::Layout](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：53 | same_name | 无 |
| P-f8ec60653ab455b2 | [cred::FolderWriteSession::Acquire](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：983 | [cred::ui::ReadWorkers::Acquire](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：32 | same_name | 无 |
| P-fa356b954e7b880a | [cred::ChildEnvironment::operator=](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：41 | [cred::ui::GatewayController::operator=](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h)：28 | same_name_weak | 无 |
| P-fa9d35b91c92faa4 | [cred::ui::EditGrantScope](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：219 | [cred::ui::&lt;anonymous-namespace&gt;::Show](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：262 | call_pattern | 无 |
| P-faea7a9578ca77f9 | [cred::BuildGitHelperPlan](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：213 | [cred::ui::&lt;anonymous-namespace&gt;::BuildPlan](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：306 | name_words | 无 |
| P-fb8f4a6d5a99c2c6 | [cred::grant_event_json](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：496 | [cred::&lt;anonymous-namespace&gt;::WriteGrantEvent](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：262 | name_words | 无 |
| P-fbbcc206107324b8 | [cred::ui::&lt;anonymous-namespace&gt;::LayoutFieldDialog](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：143 | [cred::ui::&lt;anonymous-namespace&gt;::LayoutAiHttpDialog](../../../src/pipeline/L3_2-Permissions/L4_2_3-AiHttpDialog.cpp)：80 | name_words | 无 |
| P-fbd018f6ce069ef2 | [cred::ChildEnvironment::operator=](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：41 | [cred::ui::WorkspaceController::operator=](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h)：18 | same_name_weak | 无 |
| P-fbf3afc1642cfb03 | [cred::&lt;anonymous-namespace&gt;::IsSecretKey](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：93 | [cred::&lt;anonymous-namespace&gt;::ContainsSecretKey](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：156 | name_words | 无 |
| P-fcfbac93e9044121 | [cred::Result::Result](../../../src/pipeline/L1-Core/L1-Result.h)：29 | [cred::ScopedLogTimer::Result](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：256 | same_name | 无 |
| P-fd1c917a44936b01 | [cred::FolderWriteSession::operator=](../../../src/pipeline/L2-Common/L2_1-FolderModel.h)：217 | [cred::ChildEnvironment::operator=](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：41 | same_name_weak | 无 |
| P-fdde63e26e9e4d03 | [cred::ChildEnvironment::operator=](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：39 | [cred::ScopedSecretWipe::operator=](../../../src/pipeline/L2-Common/L2_2-SecretWipe.h)：14 | same_name_weak | 无 |
| P-fecd75d8422c00a1 | [&lt;anonymous-namespace&gt;::command_folder_git_credential](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：898 | [&lt;anonymous-namespace&gt;::command_folder_git_config](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：946 | name_words | 无 |
| P-513ca5ae7d09ce3d | [cred::&lt;anonymous-namespace&gt;::ReadString](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：63 | [cred::&lt;anonymous-namespace&gt;::ReadString](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：316 | same_name, name_words, call_pattern, shape_supported；shape=0.7803 | S01 |
| P-5aab7f9a39a171fe | [cred::&lt;anonymous-namespace&gt;::ReadStringArray](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：112 | [cred::&lt;anonymous-namespace&gt;::ReadStringArray](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：350 | same_name, name_words, call_pattern；shape=0.6175 | S04 |
| P-090788c26eb7fa9b | [cred::append_delete](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1061 | [cred::append_restore](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1076 | call_pattern, shape_supported；shape=1.0 | S19 |
| P-1a9252aa0b64f347 | [cred::ui::&lt;anonymous-namespace&gt;::Restricted](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：20 | [cred::ui::&lt;anonymous-namespace&gt;::Restricted](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：43 | same_name, shape_supported；shape=1.0 | S23 |
| P-853e63a9b88fbac5 | [cred::append_update](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1029 | [cred::append_delete](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1061 | call_pattern, shape_supported；shape=0.7875 | S19 |
| P-d38def3d9c1109dd | [cred::append_update](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1029 | [cred::append_restore](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1076 | call_pattern, shape_supported；shape=0.7875 | S19 |
| P-908945a3ff7f058d | [cred::utf8_to_wide](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：55 | [cred::wide_to_utf8](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：64 | name_words, shape_supported；shape=0.7722 | S08 |
| P-e3bac09f690a57e2 | [cred::begin_proxy_command](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：16 | [cred::reject_proxy_command](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：30 | name_words, shape_supported；shape=0.7586 | S32 |
| P-dcd671c54dd13abe | [cred::append_update](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1029 | [cred::append_update](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1037 | name_words, shape_supported；shape=0.75 | S19 |
| P-b7773367f2876588 | [cred::append_create](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1013 | [cred::append_create](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1021 | name_words, shape_supported；shape=0.7344 | S19 |
| P-ed121aab3cfb8b89 | [cred::find_unique_id](../../../src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp)：18 | [cred::&lt;anonymous-namespace&gt;::FindUniqueCurrent](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：37 | name_words, shape_supported；shape=0.7226 | S13 |
| P-93704748ae102d14 | [cred::find_current_row](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：598 | [cred::&lt;anonymous-namespace&gt;::FindUniqueCurrent](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：37 | name_words, shape_supported；shape=0.7092 | S13 |
| P-0403a3e0839eed68 | [cred::ui::CanCreateCredentialFolder](../../../src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp)：26 | [cred::ui::CanCreateWorkspace](../../../src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp)：44 | call_pattern, shape_supported；shape=0.7027 | S44 |
| P-7ce4fe9b61ea62d8 | [cred::&lt;anonymous-namespace&gt;::Failure](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：81 | [cred::&lt;anonymous-namespace&gt;::Failure](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：59 | same_name, shape_supported；shape=0.6869 | S45 |
| P-64925cc75e867b1b | [cred::append_restore](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1076 | [cred::append_restore](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1100 | name_words, shape_supported；shape=0.6857 | S19 |
| P-c92d1afd41d41818 | [cred::append_delete](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1061 | [cred::append_delete](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1069 | name_words, shape_supported；shape=0.6857 | S19 |
| P-e9b3dfac0bbbe8ab | [cred::&lt;anonymous-namespace&gt;::format_local](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：523 | [cred::today_iso](../../../src/pipeline/L2-Common/L2_1-FolderSupport.cpp)：160 | call_pattern, shape_supported；shape=0.6827 | S10 |
| P-b83576420db651dc | [cred::&lt;anonymous-namespace&gt;::ReadString](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：63 | [cred::&lt;anonymous-namespace&gt;::ReadRunId](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：337 | call_pattern, shape_supported；shape=0.6667 | S01 |
| P-2ea040880bad03d9 | [cred::FolderWriteSession::Acquire](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：983 | [cred::&lt;anonymous-namespace&gt;::GrantFileLock::Acquire](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：42 | same_name, call_pattern；shape=0.5366 | S17 |
| P-cede3b504b2b5fda | [cred::ui::GatewayController::Begin](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp)：50 | [cred::ui::WorkspaceController::Begin](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)：35 | same_name, call_pattern；shape=0.4793 | S09, S31 |
| P-5ec2e16e06c2c65c | [cred::seed_gateway_configs](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：19 | [cred::seed_git_configs](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：28 | name_words, call_pattern；shape=0.4603 | S20 |
| P-175458ac433b0671 | [cred::ui::ProjectProxyFolder](../../../src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.cpp)：36 | [cred::ui::ProjectGitFolder](../../../src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp)：43 | name_words, call_pattern；shape=0.3032 | S35 |
| P-05c599cfdc0e108b | [cred::append_delete](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1069 | [cred::append_restore](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1100 | shape_supported；shape=1.0 | S19 |
| P-4eebbf98c9e4bda4 | [cred::is_secret_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：60 | [cred::&lt;anonymous-namespace&gt;::is_hidden_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：183 | shape_supported；shape=1.0 | S23 |
| P-c449dfb6f29008be | [cred::ui::dialog::W](../../../src/pipeline/L2-Common/L2_3-UiDialogSupport.h)：18 | [cred::ui::folder::W](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h)：95 | shape_supported；shape=1.0 | S08 |
| P-aa65c4f598caea33 | [cred::today_iso](../../../src/pipeline/L2-Common/L2_1-FolderSupport.cpp)：160 | [cred::now_iso8601_utc](../../../src/pipeline/L2-Common/L2_1-FolderSupport.cpp)：173 | shape_supported；shape=0.9792 | S10 |
| P-92076236b16aef75 | [cred::&lt;anonymous-namespace&gt;::ValidId](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：94 | [cred::&lt;anonymous-namespace&gt;::ValidPlacementId](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：141 | shape_supported；shape=0.956 | S07 |
| P-70edc4aca5bc61ff | [cred::lower_ascii](../../../src/pipeline/L1-Core/L1-Text.h)：9 | [cred::ui::folder::LowerCopy](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：62 | shape_supported；shape=0.8788 | S05 |
| P-1bb216fdb196c609 | [cred::ui::&lt;anonymous-namespace&gt;::RandomId](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：346 | [cred::broker_random_nonce](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：401 | shape_supported；shape=0.8333 | S21 |
| P-48f460fc6a539eb4 | [cred::find_current_row](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：598 | [cred::find_unique_id](../../../src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp)：18 | shape_supported；shape=0.8193 | S13 |
| P-5624bd9e0232dc88 | [cred::&lt;anonymous-namespace&gt;::FindService](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：136 | [cred::&lt;anonymous-namespace&gt;::FindUnique](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：22 | shape_supported；shape=0.8169 | S13 |
| P-40bdd95c954807ac | [cred::append_update](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1037 | [cred::append_restore](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1100 | shape_supported；shape=0.803 | S19 |
| P-d379cdc6d3226d2e | [cred::append_update](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1037 | [cred::append_delete](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1069 | shape_supported；shape=0.803 | S19 |
| P-e48f72fc3e55285d | [cred::&lt;anonymous-namespace&gt;::Redact](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：203 | [cred::&lt;anonymous-namespace&gt;::ReplaceAll](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：32 | shape_supported；shape=0.7931 | S25 |
| P-75abe7e20b293710 | [cred::ui::dialog::W](../../../src/pipeline/L2-Common/L2_3-UiDialogSupport.h)：18 | [cred::ui::&lt;anonymous-namespace&gt;::W](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：42 | shape_supported；shape=0.7843 | S08 |
| P-9e9483c1374cd4ae | [cred::ui::folder::W](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h)：95 | [cred::ui::&lt;anonymous-namespace&gt;::W](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：42 | shape_supported；shape=0.7843 | S08 |
| P-80f4eb7f54d900fe | [cred::append_create](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1013 | [cred::append_restore](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1076 | shape_supported；shape=0.7838 | S19 |
| P-8d4bea2360b0d4bc | [cred::append_create](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1013 | [cred::append_delete](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1061 | shape_supported；shape=0.7838 | S19 |
| P-052d63da32a960b6 | [cred::&lt;anonymous-namespace&gt;::Audit](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：58 | [cred::&lt;anonymous-namespace&gt;::audit_http](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：26 | shape_supported；shape=0.7674 | S24 |
| P-1e94346728ce2380 | [cred::append_create](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1021 | [cred::append_delete](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1069 | shape_supported；shape=0.7667 | S19 |
| P-3442e28908ed1d47 | [cred::append_create](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1021 | [cred::append_restore](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1100 | shape_supported；shape=0.7667 | S19 |
| P-754fc224de6fd072 | [cred::append_create](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1013 | [cred::append_update](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1029 | shape_supported；shape=0.7662 | S19 |
| P-b0cc86b6a9248ca0 | [cred::append_create](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1021 | [cred::append_update](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1037 | shape_supported；shape=0.7619 | S19 |
| P-de69287a7b15e792 | [cred::&lt;anonymous-namespace&gt;::StartsWithLower](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：66 | [cred::&lt;anonymous-namespace&gt;::equals_ignore_case](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：27 | shape_supported；shape=0.7397 | S05 |
| P-a284e39f4bb44027 | [cred::append_delete](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1069 | [cred::append_restore](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1076 | shape_supported；shape=0.7286 | S19 |
| P-2b01f2e55b5d0c9b | [cred::append_update](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1029 | [cred::append_restore](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1100 | shape_supported；shape=0.7123 | S19 |
| P-4a09d3364c46afcd | [cred::append_update](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1029 | [cred::append_delete](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1069 | shape_supported；shape=0.7123 | S19 |
| P-d1c275c1de14d99d | [cred::append_create](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1021 | [cred::append_update](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1029 | shape_supported；shape=0.7 | S19 |
| P-19c7b380c460ef39 | [cred::ui::&lt;anonymous-namespace&gt;::ScrollFieldDialog](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：252 | [cred::ui::folder::ScrollDetail](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：302 | shape_supported；shape=0.6996 | S40 |
| P-b8ba18d5842f8fff | [cred::append_update](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1037 | [cred::append_delete](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1061 | shape_supported；shape=0.6986 | S19 |
| P-efe2a02c4ac0cb1a | [cred::append_update](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1037 | [cred::append_restore](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1076 | shape_supported；shape=0.6986 | S19 |
| P-010c472e6fcf6400 | [cred::is_secret_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：60 | [cred::ui::&lt;anonymous-namespace&gt;::Restricted](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：43 | shape_supported；shape=0.6906 | S23 |
| P-29d9f21f3baa8720 | [cred::&lt;anonymous-namespace&gt;::is_hidden_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：183 | [cred::ui::&lt;anonymous-namespace&gt;::Restricted](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：43 | shape_supported；shape=0.6906 | S23 |
| P-84e508c1b24a4a48 | [cred::is_secret_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：60 | [cred::ui::&lt;anonymous-namespace&gt;::Restricted](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：20 | shape_supported；shape=0.6906 | S23 |
| P-f68aa92451fbc315 | [cred::&lt;anonymous-namespace&gt;::is_hidden_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：183 | [cred::ui::&lt;anonymous-namespace&gt;::Restricted](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：20 | shape_supported；shape=0.6906 | S23 |
| P-f9d11f3cc9e83682 | [cred::append_delete](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1061 | [cred::append_restore](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1100 | shape_supported；shape=0.6857 | S19 |
| P-b2e4240526e2030c | [cred::&lt;anonymous-namespace&gt;::format_local](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：523 | [cred::now_iso8601_utc](../../../src/pipeline/L2-Common/L2_1-FolderSupport.cpp)：173 | shape_supported；shape=0.6827 | S10 |
| P-032ea888c64eb4e7 | [cred::append_create](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1013 | [cred::append_delete](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1069 | shape_supported；shape=0.6716 | S19 |
| P-98eea36aa2530405 | [cred::append_create](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1013 | [cred::append_restore](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1100 | shape_supported；shape=0.6716 | S19 |
| P-3f0876834ba1a8d5 | [cred::broker_denial](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerProtocol.h)：9 | [cred::broker_success](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerProtocol.h)：25 | shape_supported；shape=0.6667 | S45 |
| P-d9ada56252e2a4e3 | [cred::&lt;anonymous-namespace&gt;::Text](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：20 | [cred::ui::&lt;anonymous-namespace&gt;::String](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：36 | shape_supported；shape=0.6667 | S01 |
| P-401822d5adf8ab63 | [cred::&lt;anonymous-namespace&gt;::SanitizeText](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：55 | [cred::&lt;anonymous-namespace&gt;::SanitizeName](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：69 | call_pattern；shape=0.6581 | S24 |
| P-9e84a468d5264613 | [cred::&lt;anonymous-namespace&gt;::ReadString](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：316 | [cred::&lt;anonymous-namespace&gt;::ReadRunId](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：337 | call_pattern；shape=0.6056 | S01 |
| P-11cd96c431de3475 | [cred::ui::&lt;anonymous-namespace&gt;::SetHorizontal](../../../src/pipeline/L2-Common/L2_3-UiModal.cpp)：28 | [cred::ui::&lt;anonymous-namespace&gt;::SetScroll](../../../src/pipeline/L2-Common/L2_3-UiModal.cpp)：35 | call_pattern；shape=0.5638 | S40 |
| P-b27ef951a678d31c | [cred::format_timestamp_local](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：552 | [cred::format_timestamp_local](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：556 | name_words；shape=0.5556 | S10 |
| P-18eb5ad4574e6cec | [cred::issue_grant](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：351 | [cred::revoke_grant](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：370 | call_pattern；shape=0.5541 | S46 |
| P-9ce60047a09ba48f | [cred::ui::&lt;anonymous-namespace&gt;::ShowPlan](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：41 | [cred::ui::&lt;anonymous-namespace&gt;::Uninstall](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：79 | call_pattern；shape=0.5386 | S47 |
| P-455cc6fff0ced6b5 | [&lt;anonymous-namespace&gt;::matches_filter](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：181 | [cred::ui::folder::MatchesFilter](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：196 | name_words；shape=0.5256 | S34 |
| P-668337269ebe56bc | [cred::&lt;anonymous-namespace&gt;::FindUniqueCurrent](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：37 | [cred::&lt;anonymous-namespace&gt;::FindEntityCurrent](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：44 | name_words；shape=0.5139 | S13 |
| P-1bbc5c21d73ef2cf | [cred::ui::&lt;anonymous-namespace&gt;::Install](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：69 | [cred::ui::&lt;anonymous-namespace&gt;::Uninstall](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：79 | call_pattern；shape=0.5032 | S47 |
| P-c5c47fd74eb6081c | [cred::ChildEnvironment::Set](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：42 | [cred::ChildEnvironment::Erase](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：46 | call_pattern；shape=0.4818 | S49 |
| P-a0685e2e7ce9d9cb | [cred::find_current_row](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：598 | [cred::find_unique_row](../../../src/pipeline/L2-Common/L2_1-SnapshotQuery.h)：26 | name_words；shape=0.4774 | S13 |
| P-e29332ca9a7837b2 | [cred::ui::WorkspaceCanStart](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)：21 | [cred::ui::WorkspaceCanClose](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)：25 | name_words；shape=0.4706 | S02, S32 |
| P-595f56d0127fd51f | [cred::find_current_row](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：598 | [cred::&lt;anonymous-namespace&gt;::FindEntityCurrent](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：44 | name_words；shape=0.4516 | S13 |
| P-ac093d7a295967b8 | [cred::ui::InitializeWorkspaceFiles](../../../src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp)：112 | [cred::ui::PrepareWorkspaceFiles](../../../src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp)：135 | name_words；shape=0.4409 | S20 |
| P-ac7a46531371e1aa | [cred::find_unique_id](../../../src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp)：18 | [cred::find_unique_row](../../../src/pipeline/L2-Common/L2_1-SnapshotQuery.h)：26 | name_words；shape=0.4379 | S13 |
| P-270744481930d93e | [cred::issue_reviewed_permission](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp)：65 | [cred::issue_human_permission](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp)：73 | name_words；shape=0.4167 | S46 |
| P-78b33c4bfc8f1ad8 | [cred::ui::controls::ChildLayout::Hide](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：37 | [cred::ui::&lt;anonymous-namespace&gt;::ScrollChildren](../../../src/pipeline/L2-Common/L2_3-UiModal.cpp)：18 | call_pattern；shape=0.4032 | S40 |
| P-926b3feef4f9110d | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：230 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：103 | same_name_weak；shape=0.4017 | S39 |
| P-12f24cf1a50d8655 | [cred::derive_detail_fields](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：300 | [cred::derive_edit_fields](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：323 | name_words；shape=0.4004 | S36 |
| P-9fe8f22bd1357734 | [cred::ui::CreateCredentialFolder](../../../src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp)：58 | [cred::ui::CreateDemoFolder](../../../src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp)：82 | name_words；shape=0.3956 | S20 |
| P-554b04785a5fcdc1 | [cred::find_unique_row](../../../src/pipeline/L2-Common/L2_1-SnapshotQuery.h)：26 | [cred::&lt;anonymous-namespace&gt;::FindUniqueCurrent](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：37 | name_words；shape=0.3889 | S13 |
| P-0c99b763788bffc1 | [cred::folder_reference_label](../../../src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp)：27 | [cred::ui::&lt;anonymous-namespace&gt;::ReferenceLabel](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：46 | name_words；shape=0.3857 | S42 |
| P-71b8d4a491a41c56 | [cred::field_strings](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：580 | [cred::&lt;anonymous-namespace&gt;::ReadStringArray](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：350 | call_pattern；shape=0.3694 | S04 |
| P-6d0001cee54f68fd | [cred::load_gateway_config](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：122 | [cred::ui::LoadUserConfig](../../../src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp)：34 | name_words；shape=0.369 | S11 |
| P-d36caeb78af14160 | [cred::&lt;anonymous-namespace&gt;::safe_jsonl_name](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：56 | [cred::is_safe_key_name](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：141 | name_words；shape=0.3651 | S07 |
| P-a97079e771821d30 | [cred::ApplyGitHelper](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：300 | [cred::RemoveGitHelper](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：344 | name_words；shape=0.3495 | S47 |
| P-91fe962661f43fa1 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：85 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：230 | same_name_weak；shape=0.3371 | S39 |
| P-be67903842a9953e | [cred::derive_table_fields](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：268 | [cred::derive_detail_fields](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：300 | name_words；shape=0.3299 | S36 |
| P-05c1c8e7e20f3083 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：30 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：230 | same_name_weak；shape=0.324 | S39 |
| P-7b1b52fa65301586 | [cred::ui::PermissionWorkspaceAdapter](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：18 | [cred::ui::ProxyWorkspaceAdapter](../../../src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.cpp)：16 | name_words；shape=0.2963 | S43 |
| P-45757d855c2fc373 | [cred::save_gateway_config](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：199 | [cred::ui::SaveUserConfig](../../../src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp)：40 | name_words；shape=0.2701 | S19 |
| P-39a11d169c9daaca | [cred::ui::ShowFieldDialog](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：699 | [cred::ui::ShowRecordDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-RecordDialog.cpp)：12 | name_words；shape=0.2651 | S38 |
| P-539cad8ddc4fe25d | [cred::parse_utc_rfc3339](../../../src/pipeline/L1-Core/L1-Utc.cpp)：21 | [cred::&lt;anonymous-namespace&gt;::parse_rfc3339_utc](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：435 | name_words；shape=0.2077 | S10 |
| P-60d12399de725c8a | [cred::derive_table_fields](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：268 | [cred::derive_edit_fields](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：323 | name_words；shape=0.1925 | S36 |
| P-427a24917279f5f2 | [cred::install_git_helper](../../../src/pipeline/L3_4-Git/L4_4_1-GitUseCase.cpp)：6 | [cred::RemoveGitHelper](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：344 | name_words；shape=0.1708 | S47 |
| P-4faad4122103685b | [cred::ui::CopyFileField](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：220 | [cred::ui::folder::CopyField](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：354 | name_words；shape=0.1617 | S23 |
| P-af154b00701324c1 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：174 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：421 | same_name_weak；shape=0.1524 | S39 |
| P-033cdda9f3e42f42 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：174 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：230 | same_name_weak | S39 |
| P-04777db9b8d19252 | [&lt;anonymous-namespace&gt;::command_desktop_account](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：526 | [Invoke-DesktopAccount](../../../src/pipeline/L3_6-Isolation/L4_6_2-DesktopRuntime.ps1)：19 | name_words | S48 |
| P-04fcb643c7903a6f | [cred::reject_proxy_command](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：30 | [cred::next_proxy_command](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：38 | name_words | S32 |
| P-0dced7b58d53492d | [cred::&lt;anonymous-namespace&gt;::format_local](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：523 | [cred::format_timestamp_local](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：556 | name_words | S10 |
| P-12a746fc602039ad | [cred::issue_grant](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：351 | [cred::ui::&lt;anonymous-namespace&gt;::IssueGrant](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：367 | name_words | S46 |
| P-14722fc204cf6ebe | [Find-OwnedProcess](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayProcess.ps1)：34 | [Get-WorkspaceProcesses](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1)：86 | call_pattern | S33 |
| P-158670677e0d5b57 | [cred::convert_editor_value](../../../src/pipeline/L2-Common/L2_1-EditorDraft.cpp)：7 | [cred::convert_editor_fields](../../../src/pipeline/L2-Common/L2_1-EditorDraft.cpp)：32 | name_words | S37 |
| P-199bb0ad0f59963b | [cred::append_folder_audit](../../../src/pipeline/L2-Common/L2_1-FolderAudit.cpp)：33 | [cred::append_folder_audit_to](../../../src/pipeline/L2-Common/L2_1-FolderAudit.cpp)：37 | name_words | S24 |
| P-1d4357abc9324971 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：230 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：421 | same_name_weak | S39 |
| P-1e995a50926f8b2c | [cred::should_clear_clipboard](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：216 | [cred::ui::folder::ClearClipboard](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：208 | name_words | S23 |
| P-1f7784924b82947c | [cred::ui::&lt;anonymous-namespace&gt;::Split](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：36 | [cred::ui::&lt;anonymous-namespace&gt;::Split](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：44 | same_name | S06 |
| P-1fcc4e0864d6d5b3 | [cred::&lt;anonymous-namespace&gt;::Failure](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：59 | [cred::&lt;anonymous-namespace&gt;::failure](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：15 | same_name | S45 |
| P-202dd1d88bd686a2 | [cred::ui::SetContractFieldValue](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：56 | [cred::ui::ReadContractFieldValue](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：71 | name_words | S37 |
| P-2469c67669f5afdf | [cred::ui::&lt;anonymous-namespace&gt;::AdapterFor](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：75 | [cred::ui::&lt;anonymous-namespace&gt;::AdapterFor](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：81 | name_words | S43 |
| P-2df449b47052255e | [cred::install_git_helper](../../../src/pipeline/L3_4-Git/L4_4_1-GitUseCase.cpp)：6 | [cred::ApplyGitHelper](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：300 | name_words | S47 |
| P-2f4df8b1a157799a | [cred::ui::ParseWorkspaceJson](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：23 | [cred::ui::ParseWorkspaceContract](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：47 | name_words | S12 |
| P-3053390053a2be12 | [cred::&lt;anonymous-namespace&gt;::format_local](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：523 | [cred::format_timestamp_local](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：537 | name_words | S10 |
| P-31a34268527b47ba | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：174 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：30 | same_name_weak | S39 |
| P-31c5ce42928856fc | [cred::begin_proxy_command](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：16 | [cred::next_proxy_command](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：38 | name_words | S32 |
| P-333aadd1d9ff0e3f | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：85 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：174 | same_name_weak | S39 |
| P-338eeb6c29d4fdba | [cred::&lt;anonymous-namespace&gt;::Read](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：52 | [cred::ui::&lt;anonymous-namespace&gt;::Read](../../../src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp)：11 | same_name_weak | S11 |
| P-380f4ca7986be2d0 | [cred::save_config_record](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1045 | [cred::save_gateway_config](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：199 | name_words | S19 |
| P-3acf44e6de0094eb | [cred::broker_random_hex](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：371 | [cred::broker_random_nonce](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：401 | name_words | S21 |
| P-3d4d16acda7b059e | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：30 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：103 | same_name_weak | S39 |
| P-42ceafdf11896831 | [cred::ui::AuditFileReveal](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：215 | [cred::ui::folder::AuditGuiReveal](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：302 | name_words | S23 |
| P-481c67af1bbb3a32 | [cred::ChildEnvironment::ChildEnvironment](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：29 | [cred::ChildEnvironment::ChildEnvironment](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：40 | name_words | S49 |
| P-493d84a22ff2fcca | [cred::read_json_object_file](../../../src/pipeline/L2-Common/L2_2-CliSupport.cpp)：30 | [&lt;anonymous-namespace&gt;::ReadJson](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：86 | name_words | S11 |
| P-51e15fa8862c0d02 | [cred::remove_git_helper](../../../src/pipeline/L3_4-Git/L4_4_1-GitUseCase.cpp)：22 | [cred::RemoveGitHelper](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：344 | name_words | S47 |
| P-537fb17573dbabb6 | [cred::ui::&lt;anonymous-namespace&gt;::LayoutFieldDialog](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：143 | [cred::ui::&lt;anonymous-namespace&gt;::ScrollFieldDialog](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：252 | name_words | S40 |
| P-5495674a9965f1a6 | [cred::ui::ParseWorkspaceContract](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：47 | [cred::ui::ParseUserPreferences](../../../src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp)：21 | call_pattern | S12 |
| P-54dee3dc9405c446 | [cred::find_folder_file](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：591 | [cred::find_entity_file](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：629 | name_words | S13 |
| P-559c11f2353a7b86 | [cred::&lt;anonymous-namespace&gt;::HttpSecretPatterns](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：44 | [cred::&lt;anonymous-namespace&gt;::RedactHttpSecret](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：76 | name_words | S25 |
| P-5df822fd9c64c506 | [cred::ui::controls::ChildLayout::Place](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：16 | [cred::ui::controls::ChildLayout::Hide](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：37 | call_pattern | S40 |
| P-60243e437d74ea50 | [cred::ui::ProjectProxyFolder](../../../src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.cpp)：36 | [cred::ui::ProjectProxyStatus](../../../src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.cpp)：89 | name_words | S35 |
| P-67030982547afef2 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：103 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：421 | same_name_weak | S39 |
| P-69f85cfa1a10be14 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：85 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：30 | same_name_weak | S39 |
| P-6c74b2e358b6e927 | [cred::&lt;anonymous-namespace&gt;::Failure](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：81 | [cred::ui::&lt;anonymous-namespace&gt;::Failure](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)：11 | same_name | S45 |
| P-78ea057afee570bd | [cred::ui::folder::CommandAdd](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：74 | [cred::ui::folder::CommandEdit](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：90 | call_pattern | S43 |
| P-80bf9f93e4d49b8b | [cred::format_timestamp_local](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：537 | [cred::format_timestamp_local](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：556 | name_words | S10 |
| P-823ab7ee88ce6d1b | [cred::ui::CopyFileField](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：220 | [cred::ui::FileFieldCopyValue](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：231 | name_words | S23 |
| P-828101696882922d | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：30 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：421 | same_name_weak | S39 |
| P-8965cec554e30dcd | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：85 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：421 | same_name_weak | S39 |
| P-8b1004a40a64674c | [cred::format_timestamp_local](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：537 | [cred::format_timestamp_local](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：552 | name_words | S10 |
| P-943966e098bd7336 | [cred::ui::ShowGatewayEditor](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：140 | [cred::ui::ShowGatewayEditor](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：206 | name_words | S38 |
| P-984d3b300326e46b | [cred::&lt;anonymous-namespace&gt;::FindUniqueCurrent](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：37 | [cred::&lt;anonymous-namespace&gt;::FindUnique](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：22 | name_words | S13 |
| P-99fbd89ebe24be16 | [cred::install_git_helper](../../../src/pipeline/L3_4-Git/L4_4_1-GitUseCase.cpp)：6 | [cred::remove_git_helper](../../../src/pipeline/L3_4-Git/L4_4_1-GitUseCase.cpp)：22 | name_words | S47 |
| P-9b7a95138fbf43b2 | [cred::&lt;anonymous-namespace&gt;::failure](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：15 | [cred::ui::&lt;anonymous-namespace&gt;::Failure](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)：11 | same_name | S45 |
| P-9e4c303b051ae543 | [cred::&lt;anonymous-namespace&gt;::FilterResponseHeaders](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：99 | [cred::&lt;anonymous-namespace&gt;::ParseResponseHeaders](../../../src/pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.cpp)：30 | name_words | S30 |
| P-9ebd6c5be9fb562e | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：85 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：103 | same_name_weak | S39 |
| P-a11035a23fa5ba32 | [cred::&lt;anonymous-namespace&gt;::format_local](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：523 | [cred::format_timestamp_local](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：552 | name_words | S10 |
| P-a2e37023a0c96c89 | [cred::ui::PermissionWorkspaceAdapter](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：18 | [cred::ui::GitWorkspaceAdapter](../../../src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp)：16 | name_words | S43 |
| P-a7fe18cb5129bd64 | [cred::&lt;anonymous-namespace&gt;::Quote](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：101 | [&lt;anonymous-namespace&gt;::Quote](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：200 | same_name_weak | S09 |
| P-a96bc4e2c44b2594 | [cred::clipboard_clear_if_sequence](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：292 | [cred::ui::folder::ClearClipboard](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：208 | name_words | S23 |
| P-aa225c7c5371a59d | [cred::ui::ProjectPermissionFolder](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：62 | [cred::ui::ProjectGitFolder](../../../src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp)：43 | name_words | S35 |
| P-aa7f05f8ec340278 | [cred::ui::ProxyWorkspaceAdapter](../../../src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.cpp)：16 | [cred::ui::GitWorkspaceAdapter](../../../src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp)：16 | name_words | S43 |
| P-abf18087f7616825 | [cred::find_unique_id](../../../src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp)：18 | [cred::&lt;anonymous-namespace&gt;::FindUnique](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：22 | name_words | S13 |
| P-b4855b34a4e9c22d | [cred::lower_ascii](../../../src/pipeline/L1-Core/L1-Text.h)：9 | [cred::to_lower_ascii](../../../src/pipeline/L1-Core/L1-Text.h)：21 | name_words | S05 |
| P-b633579668ca7806 | [cred::save_config_record](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：1045 | [cred::ui::SaveUserConfig](../../../src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp)：40 | name_words | S19 |
| P-be43d638292e581c | [cred::ui::PrimaryPanel](../../../src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp)：12 | [cred::ui::LayoutPrimaryPanel](../../../src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp)：17 | name_words | S40 |
| P-c53f566d6c26bee8 | [cred::find_unique_row](../../../src/pipeline/L2-Common/L2_1-SnapshotQuery.h)：26 | [cred::&lt;anonymous-namespace&gt;::FindUnique](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：22 | name_words | S13 |
| P-c8a1e31412cf4ae2 | [cred::desktop_account](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：126 | [Invoke-DesktopAccount](../../../src/pipeline/L3_6-Isolation/L4_6_2-DesktopRuntime.ps1)：19 | name_words | S48 |
| P-cbcd927804117a4c | [cred::&lt;anonymous-namespace&gt;::Failure](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：81 | [cred::&lt;anonymous-namespace&gt;::failure](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：15 | same_name | S45 |
| P-cc997cb634cfb574 | [cred::should_clear_clipboard](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：216 | [cred::clipboard_clear_if_sequence](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：292 | name_words | S23 |
| P-cda4994257ad4cc9 | [cred::find_entity_file](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：629 | [cred::&lt;anonymous-namespace&gt;::FindEntityCurrent](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：44 | name_words | S13 |
| P-d02d10f1eebe614e | [Get-WorkspaceProcesses](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1)：86 | [Get-WorkspaceStatus](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1)：109 | name_words | S33 |
| P-d095bf307f28e81c | [cred::ui::ProjectPermissionFolder](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：62 | [cred::ui::ProjectProxyFolder](../../../src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.cpp)：36 | name_words | S35 |
| P-d44048d82d97e194 | [cred::ChildEnvironment::ChildEnvironment](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：29 | [cred::ChildEnvironment::ChildEnvironment](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：38 | name_words | S49 |
| P-d87f604e7c2847a8 | [cred::&lt;anonymous-namespace&gt;::Failure](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：59 | [cred::ui::&lt;anonymous-namespace&gt;::Failure](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)：11 | same_name | S45 |
| P-db39a33b61e68c4e | [cred::ui::GatewayController::Poll](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp)：75 | [cred::ui::WorkspaceController::Poll](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)：90 | same_name | S31 |
| P-dc86d36096c86dc7 | [cred::field_matches](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：47 | [cred::field_or_child_matches](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：55 | name_words | S23 |
| P-de4486e39c48c4a8 | [cred::ui::FileFieldCopyValue](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：231 | [cred::ui::folder::CopyField](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：354 | name_words | S23 |
| P-dfb8ef9a2163f129 | [cred::&lt;anonymous-namespace&gt;::parse_contract_line](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：100 | [cred::ui::ParseWorkspaceContract](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：47 | name_words | S12 |
| P-e02d4e6a3727c3d0 | [&lt;anonymous-namespace&gt;::command_desktop_reference_prepare](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：555 | [Invoke-DesktopReferencePrepare](../../../src/pipeline/L3_6-Isolation/L4_6_2-DesktopRuntime.ps1)：32 | name_words | S48 |
| P-e08685804a589575 | [cred::ChildEnvironment::ChildEnvironment](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：38 | [cred::ChildEnvironment::ChildEnvironment](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：40 | name_words | S49 |
| P-e0c76019dfbc8b37 | [cred::load_service_api](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：325 | [cred::parse_service_api](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：538 | name_words | S29 |
| P-e15702784a757bcc | [cred::remove_git_helper](../../../src/pipeline/L3_4-Git/L4_4_1-GitUseCase.cpp)：22 | [cred::ApplyGitHelper](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：300 | name_words | S47 |
| P-e9072d4c21523987 | [cred::grant_models_subset](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：396 | [cred::grant_scope_subset](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：405 | name_words | S26 |
| P-eea351adf3cee589 | [cred::ui::GatewaySnapshot::CanStart](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h)：16 | [cred::ui::WorkspaceCanStart](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)：21 | name_words | S02 |
| P-eee17e62c06207cb | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：174 | [cred::ui::&lt;anonymous-namespace&gt;::Proc](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：103 | same_name_weak | S39 |
| P-f8b22d3461a5c55e | [cred::revoke_grant](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：370 | [cred::ui::&lt;anonymous-namespace&gt;::RevokeGrant](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：518 | name_words | S46 |
| P-fd24a40676975c57 | [&lt;anonymous-namespace&gt;::command_desktop_account](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：526 | [cred::desktop_account](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：126 | name_words | S48 |

## 未命中函数

下列是规则未命中，不是人工确认没有复用机会。完整命中与零命中状态均在JSON逐函数记录。

| 函数 | 类型 |
|---|---|
| [cred::&lt;anonymous-namespace&gt;::write_error](../../../src/pipeline/L0-Pre/L0-AuthCli.cpp)：22 | definition |
| [cred::&lt;anonymous-namespace&gt;::load_for_auth](../../../src/pipeline/L0-Pre/L0-AuthCli.cpp)：31 | definition |
| [cred::run_folder_ensure_keys](../../../src/pipeline/L0-Pre/L0-AuthCli.cpp)：142 | definition |
| [&lt;anonymous-namespace&gt;::parse_options](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：133 | definition |
| [&lt;anonymous-namespace&gt;::split_csv](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：237 | definition |
| [&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：272 | lambda |
| [&lt;anonymous-namespace&gt;::print_grant_write_result](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：367 | definition |
| [&lt;anonymous-namespace&gt;::CheckAllowedOptions](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：501 | definition |
| [&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：528 | lambda |
| [&lt;anonymous-namespace&gt;::read_secret_source](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：570 | definition |
| [&lt;anonymous-namespace&gt;::print_entity_upsert](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：636 | definition |
| [&lt;anonymous-namespace&gt;::parse_expected_revision](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：658 | definition |
| [&lt;anonymous-namespace&gt;::command_ai_plan](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：813 | definition |
| [main](../../../src/pipeline/L0-Pre/L0-Cli.cpp)：1025 | definition |
| [&lt;anonymous-namespace&gt;::StartupArgument](../../../src/pipeline/L0-Pre/L0-Gui.cpp)：24 | definition |
| [wWinMain](../../../src/pipeline/L0-Pre/L0-Gui.cpp)：41 | definition |
| [cred::ChangeBus::Subscribe](../../../src/pipeline/L1-Core/L1-Events.h)：24 | definition |
| [cred::ChangeBus::Publish](../../../src/pipeline/L1-Core/L1-Events.h)：34 | definition |
| [cred::ChangeBus::Dispatch](../../../src/pipeline/L1-Core/L1-Events.h)：38 | definition |
| [cred::ChangeBus::&lt;lambda&gt;](../../../src/pipeline/L1-Core/L1-Events.h)：43 | lambda |
| [cred::Changes](../../../src/pipeline/L1-Core/L1-Events.h)：61 | definition |
| [cred::&lt;anonymous-namespace&gt;::Deny](../../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp)：33 | definition |
| [cred::&lt;anonymous-namespace&gt;::LoadFailure](../../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp)：44 | definition |
| [cred::&lt;anonymous-namespace&gt;::ValidateRequest](../../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp)：55 | definition |
| [cred::&lt;anonymous-namespace&gt;::IdentityMatch](../../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp)：118 | definition |
| [cred::&lt;anonymous-namespace&gt;::StaticMatch](../../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp)：130 | definition |
| [cred::&lt;anonymous-namespace&gt;::CheckPolicy](../../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp)：134 | definition |
| [cred::&lt;anonymous-namespace&gt;::CheckConstraints](../../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp)：152 | definition |
| [cred::evaluate_grants](../../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp)：201 | definition |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp)：225 | lambda |
| [cred::HttpTransport::~HttpTransport](../../../src/pipeline/L1-Core/L1-HttpTransport.h)：52 | definition |
| [cred::valid_model_id](../../../src/pipeline/L1-Core/L1-ModelPolicy.h)：11 | definition |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L1-Core/L1-ModelPolicy.h)：13 | lambda |
| [cred::merge_proxy_observation](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：20 | definition |
| [cred::request_proxy_stop](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：45 | definition |
| [cred::rollback_proxy_start](../../../src/pipeline/L1-Core/L1-ProxyState.cpp)：50 | definition |
| [cred::Error::empty](../../../src/pipeline/L1-Core/L1-Result.h)：21 | definition |
| [cred::Result::ok](../../../src/pipeline/L1-Core/L1-Result.h)：31 | definition |
| [cred::Result::operator bool() const noexcept](../../../src/pipeline/L1-Core/L1-Result.h)：32 | definition |
| [cred::Result::error](../../../src/pipeline/L1-Core/L1-Result.h)：66 | definition |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L1-Core/L1-StreamRedactor.cpp)：13 | lambda |
| [cred::StreamRedactor::Abort](../../../src/pipeline/L1-Core/L1-StreamRedactor.cpp)：22 | definition |
| [cred::StreamRedactor::Emit](../../../src/pipeline/L1-Core/L1-StreamRedactor.cpp)：25 | definition |
| [cred::StreamRedactor::DrainOne](../../../src/pipeline/L1-Core/L1-StreamRedactor.cpp)：31 | definition |
| [cred::StreamRedactor::Push](../../../src/pipeline/L1-Core/L1-StreamRedactor.cpp)：39 | definition |
| [cred::has_control_chars](../../../src/pipeline/L1-Core/L1-Text.h)：15 | definition |
| [cred::&lt;anonymous-namespace&gt;::Clean](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：15 | definition |
| [cred::&lt;anonymous-namespace&gt;::Number](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：23 | definition |
| [cred::&lt;anonymous-namespace&gt;::Timestamp](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：27 | definition |
| [cred::&lt;anonymous-namespace&gt;::Match](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：51 | definition |
| [cred::SourceHandles::~SourceHandles](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：139 | definition |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：153 | lambda |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-AuditView.cpp)：159 | lambda |
| [cred::&lt;anonymous-namespace&gt;::Writable](../../../src/pipeline/L2-Common/L2_1-EditCommands.cpp)：11 | definition |
| [cred::&lt;anonymous-namespace&gt;::UndoField](../../../src/pipeline/L2-Common/L2_1-EditCommands.cpp)：14 | definition |
| [cred::&lt;anonymous-namespace&gt;::Same](../../../src/pipeline/L2-Common/L2_1-EditCommands.cpp)：20 | definition |
| [cred::EditCommands::Remember](../../../src/pipeline/L2-Common/L2_1-EditCommands.cpp)：33 | definition |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-EditCommands.cpp)：39 | lambda |
| [cred::EditCommands::UndoLast](../../../src/pipeline/L2-Common/L2_1-EditCommands.cpp)：49 | definition |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-EditCommands.cpp)：62 | lambda |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-EditCommands.cpp)：63 | lambda |
| [cred::EditCommands::Last](../../../src/pipeline/L2-Common/L2_1-EditCommands.h)：28 | definition |
| [cred::EditCommands::Count](../../../src/pipeline/L2-Common/L2_1-EditCommands.h)：29 | definition |
| [cred::submit_editor_draft](../../../src/pipeline/L2-Common/L2_1-EditorDraft.cpp)：43 | definition |
| [cred::&lt;anonymous-namespace&gt;::SanitizeNote](../../../src/pipeline/L2-Common/L2_1-FolderAudit.cpp)：19 | definition |
| [cred::seed_config_records](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：25 | definition |
| [cred::&lt;anonymous-namespace&gt;::trim_copy](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：44 | definition |
| [cred::&lt;anonymous-namespace&gt;::load_contracts](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：449 | definition |
| [cred::&lt;anonymous-namespace&gt;::row_key](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：494 | definition |
| [cred::&lt;anonymous-namespace&gt;::revision_out_of_range](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：519 | definition |
| [cred::&lt;anonymous-namespace&gt;::better_row](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：529 | definition |
| [cred::&lt;anonymous-namespace&gt;::ensure_trailing_newline](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：679 | definition |
| [cred::&lt;anonymous-namespace&gt;::append_json](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：692 | definition |
| [cred::&lt;anonymous-namespace&gt;::contract_path](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：706 | definition |
| [cred::&lt;anonymous-namespace&gt;::max_rev_for_key](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：756 | definition |
| [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)：956 | lambda |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：21 | lambda |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：28 | lambda |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：62 | lambda |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：67 | lambda |
| [cred::is_readonly_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：70 | definition |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：73 | lambda |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：163 | lambda |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：164 | lambda |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：174 | lambda |
| [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：185 | lambda |
| [cred::&lt;anonymous-namespace&gt;::system_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：188 | definition |
| [cred::&lt;anonymous-namespace&gt;::declared_field](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：194 | definition |
| [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：195 | lambda |
| [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：195 | lambda |
| [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：224 | lambda |
| [cred::&lt;anonymous-namespace&gt;::fallback_fields](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：227 | definition |
| [cred::&lt;anonymous-namespace&gt;::expanded_fields](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：242 | definition |
| [cred::folder_custom_field_key_valid](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：262 | definition |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：326 | lambda |
| [cred::parse_edited_value](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：372 | definition |
| [cred::&lt;anonymous-namespace&gt;::is_date_only](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：431 | definition |
| [cred::&lt;anonymous-namespace&gt;::local_offset_label](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：501 | definition |
| [cred::field_display](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)：560 | definition |
| [cred::CredFolderRepository::CredFolderRepository](../../../src/pipeline/L2-Common/L2_1-FolderRepository.cpp)：10 | definition |
| [cred::seed_filename_id](../../../src/pipeline/L2-Common/L2_1-FolderSupport.cpp)：62 | definition |
| [cred::pipeline::JsonlReader::Next](../../../src/pipeline/L2-Common/L2_1-JsonlReader.cpp)：8 | definition |
| [cred::pipeline::JsonlReader::JsonlReader](../../../src/pipeline/L2-Common/L2_1-JsonlReader.h)：19 | definition |
| [cred::&lt;anonymous-namespace&gt;::SafeSshHost](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：22 | definition |
| [cred::&lt;anonymous-namespace&gt;::ValueFor](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：77 | definition |
| [cred::network_visible_record](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：92 | definition |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：93 | lambda |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：98 | lambda |
| [cred::has_network_info](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：143 | definition |
| [cred::resource_links](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：151 | definition |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：155 | lambda |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：159 | lambda |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：163 | lambda |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：177 | lambda |
| [cred::network_endpoints](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：184 | definition |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_1-NetworkView.cpp)：287 | lambda |
| [cred::workspace_seed_rows](../../../src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp)：6 | definition |
| [cred::folder_search_text](../../../src/pipeline/L2-Common/L2_1-SnapshotQuery.cpp)：50 | definition |
| [cred::ChildEnvironment::Wipe](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：17 | definition |
| [cred::ChildEnvironment::Rebuild](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：18 | definition |
| [cred::ChildEnvironment::Validate](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：25 | definition |
| [cred::ChildEnvironment::~ChildEnvironment](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：37 | definition |
| [cred::ChildEnvironment::data](../../../src/pipeline/L2-Common/L2_2-ChildEnvironment.h)：47 | definition |
| [cred::parse_integer_option](../../../src/pipeline/L2-Common/L2_2-CliSupport.cpp)：12 | definition |
| [cred::CliOptions::has_flag](../../../src/pipeline/L2-Common/L2_2-CliSupport.h)：21 | definition |
| [cred::&lt;anonymous-namespace&gt;::IsUtf8Continuation](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：39 | definition |
| [cred::&lt;anonymous-namespace&gt;::TruncateUtf8](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：44 | definition |
| [cred::InitLog](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：148 | definition |
| [cred::ScopedLogTimer::Field](../../../src/pipeline/L2-Common/L2_2-Log.cpp)：252 | definition |
| [cred::path_exists_without_reparse](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：26 | definition |
| [cred::quote_process_argument](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：30 | definition |
| [cred::&lt;anonymous-namespace&gt;::get_env_utf8](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：45 | definition |
| [cred::expand_home](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：98 | definition |
| [cred::portable_path](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：115 | definition |
| [cred::runtime_resource](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：125 | definition |
| [cred::&lt;anonymous-namespace&gt;::CaptureLine](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：164 | definition |
| [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：168 | lambda |
| [cred::capture_process](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)：199 | definition |
| [cred::ui::AppFeature::Contract](../../../src/pipeline/L2-Common/L2_3-AppActions.cpp)：10 | definition |
| [cred::ui::AppFeatures](../../../src/pipeline/L2-Common/L2_3-AppActions.cpp)：12 | definition |
| [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-AppActions.cpp)：13 | lambda |
| [cred::ui::ForwardAppAction](../../../src/pipeline/L2-Common/L2_3-AppActions.cpp)：47 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::SharedIcon](../../../src/pipeline/L2-Common/L2_3-AppIcon.cpp)：10 | definition |
| [cred::ui::ProxyIcon](../../../src/pipeline/L2-Common/L2_3-AppIcon.cpp)：14 | definition |
| [cred::ui::SetAppIcons](../../../src/pipeline/L2-Common/L2_3-AppIcon.cpp)：17 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::ExportPage](../../../src/pipeline/L2-Common/L2_3-AuditDialog.cpp)：62 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::RefreshGroups](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：72 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::CanRemoveField](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：102 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：103 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::AddCustomField](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：117 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：125 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：128 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：180 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：272 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：277 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：290 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::ReadDraft](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：309 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::StepError](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：334 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::SetStepDescription](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：349 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::ShowStep](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：354 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::ValidGuide](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：370 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::BuildFields](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：384 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：596 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：608 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-FieldDialog.cpp)：610 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::PickWithFileDialog](../../../src/pipeline/L2-Common/L2_3-FolderPicker.cpp)：13 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::PickWithBrowse](../../../src/pipeline/L2-Common/L2_3-FolderPicker.cpp)：55 | definition |
| [cred::ui::controls::ChildLayout::Damage](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：12 | definition |
| [cred::ui::controls::ChildLayout::Apply](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：45 | definition |
| [cred::ui::controls::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：72 | lambda |
| [cred::ui::controls::Create](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：95 | definition |
| [cred::ui::controls::&lt;anonymous-namespace&gt;::LabelProc](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：107 | definition |
| [cred::ui::controls::DrawToggle](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：144 | definition |
| [cred::ui::controls::SetChoices](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：190 | definition |
| [cred::ui::controls::ClearList](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：221 | definition |
| [cred::ui::controls::PasteSecretFromClipboard](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：274 | definition |
| [cred::ui::controls::PopupMenu](../../../src/pipeline/L2-Common/L2_3-UiControls.cpp)：313 | definition |
| [cred::ui::controls::ChildLayout::ChildLayout](../../../src/pipeline/L2-Common/L2_3-UiControls.h)：13 | definition |
| [cred::ui::theme::&lt;anonymous-namespace&gt;::Metric::Scale](../../../src/pipeline/L2-Common/L2_3-UiDpi.cpp)：13 | definition |
| [cred::ui::theme::&lt;anonymous-namespace&gt;::Stored](../../../src/pipeline/L2-Common/L2_3-UiDpi.cpp)：23 | definition |
| [cred::ui::theme::&lt;anonymous-namespace&gt;::RefreshControl](../../../src/pipeline/L2-Common/L2_3-UiDpi.cpp)：29 | definition |
| [cred::ui::theme::&lt;anonymous-namespace&gt;::NotifyControl](../../../src/pipeline/L2-Common/L2_3-UiDpi.cpp)：58 | definition |
| [cred::ui::theme::&lt;anonymous-namespace&gt;::FinishControl](../../../src/pipeline/L2-Common/L2_3-UiDpi.cpp)：62 | definition |
| [cred::ui::theme::&lt;anonymous-namespace&gt;::RefreshOwned](../../../src/pipeline/L2-Common/L2_3-UiDpi.cpp)：73 | definition |
| [cred::ui::theme::EnablePerMonitorDpi](../../../src/pipeline/L2-Common/L2_3-UiDpi.cpp)：84 | definition |
| [cred::ui::theme::DpiUpdating](../../../src/pipeline/L2-Common/L2_3-UiDpi.cpp)：93 | definition |
| [cred::ui::theme::ClientRect](../../../src/pipeline/L2-Common/L2_3-UiDpi.cpp)：96 | definition |
| [cred::ui::theme::UpdateDpi](../../../src/pipeline/L2-Common/L2_3-UiDpi.cpp)：105 | definition |
| [cred::ui::PageLayer::Window](../../../src/pipeline/L2-Common/L2_3-UiLayers.h)：14 | definition |
| [cred::ui::PageLayer::Replace](../../../src/pipeline/L2-Common/L2_3-UiLayers.h)：15 | definition |
| [cred::ui::ToolLayer::~ToolLayer](../../../src/pipeline/L2-Common/L2_3-UiLayers.h)：39 | definition |
| [cred::ui::ToolLayer::Attach](../../../src/pipeline/L2-Common/L2_3-UiLayers.h)：47 | definition |
| [cred::ui::ToolLayer::Close](../../../src/pipeline/L2-Common/L2_3-UiLayers.h)：48 | definition |
| [cred::ui::ToolLayer::Depth](../../../src/pipeline/L2-Common/L2_3-UiLayers.h)：54 | definition |
| [cred::ui::locale::&lt;anonymous-namespace&gt;::Catalog](../../../src/pipeline/L2-Common/L2_3-UiLocale.cpp)：16 | definition |
| [cred::ui::locale::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-UiLocale.cpp)：17 | lambda |
| [cred::ui::locale::&lt;anonymous-namespace&gt;::Detect](../../../src/pipeline/L2-Common/L2_3-UiLocale.cpp)：35 | definition |
| [cred::ui::locale::English](../../../src/pipeline/L2-Common/L2_3-UiLocale.cpp)：45 | definition |
| [cred::ui::locale::Get](../../../src/pipeline/L2-Common/L2_3-UiLocale.cpp)：47 | definition |
| [cred::ui::locale::CatalogValid](../../../src/pipeline/L2-Common/L2_3-UiLocale.cpp)：52 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::ModalStyleProc](../../../src/pipeline/L2-Common/L2_3-UiModal.cpp)：43 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-UiModal.cpp)：54 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-UiModal.cpp)：56 | lambda |
| [cred::ui::ConstrainModalGeometry](../../../src/pipeline/L2-Common/L2_3-UiModal.cpp)：136 | definition |
| [cred::ui::RunModal](../../../src/pipeline/L2-Common/L2_3-UiModal.cpp)：144 | definition |
| [cred::ui::ReadWorkers::Instance](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：20 | definition |
| [cred::ui::ReadWorkers::Lease::Lease](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：24 | definition |
| [cred::ui::ReadWorkers::Lease::Lease](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：26 | definition |
| [cred::ui::ReadWorkers::Lease::Lease](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：28 | definition |
| [cred::ui::ReadWorkers::Lease::~Lease](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：30 | definition |
| [cred::ui::ReadWorkers::End](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：38 | definition |
| [cred::ui::ReadWorkers::Drain](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：43 | definition |
| [cred::ui::ReadWorkers::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：44 | lambda |
| [cred::ui::ReadWorkers::~ReadWorkers](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：48 | definition |
| [cred::ui::ReadTask::~ReadTask](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：66 | definition |
| [cred::ui::ReadTask::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：76 | lambda |
| [cred::ui::ReadTask::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：77 | lambda |
| [cred::ui::ReadTask::Take](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：91 | definition |
| [cred::ui::ReadTask::Cancel](../../../src/pipeline/L2-Common/L2_3-UiReadTask.h)：100 | definition |
| [cred::ui::theme::&lt;anonymous-namespace&gt;::Resources::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：17 | lambda |
| [cred::ui::theme::&lt;anonymous-namespace&gt;::Resources::~Resources](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：29 | definition |
| [cred::ui::theme::&lt;anonymous-namespace&gt;::SystemDpi](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：34 | definition |
| [cred::ui::theme::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：35 | lambda |
| [cred::ui::theme::&lt;anonymous-namespace&gt;::Cache](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：39 | definition |
| [cred::ui::theme::&lt;anonymous-namespace&gt;::R](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：42 | definition |
| [cred::ui::theme::&lt;anonymous-namespace&gt;::RoleFont](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：46 | definition |
| [cred::ui::theme::Dpi](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：92 | definition |
| [cred::ui::theme::WindowDpi](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：93 | definition |
| [cred::ui::theme::DpiScope::~DpiScope](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：110 | definition |
| [cred::ui::theme::Body](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：113 | definition |
| [cred::ui::theme::Small](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：114 | definition |
| [cred::ui::theme::Heading](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：115 | definition |
| [cred::ui::theme::Hero](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：116 | definition |
| [cred::ui::theme::Metric](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：117 | definition |
| [cred::ui::theme::Strong](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：118 | definition |
| [cred::ui::theme::BackgroundBrush](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：119 | definition |
| [cred::ui::theme::SurfaceBrush](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：120 | definition |
| [cred::ui::theme::SidebarBrush](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：121 | definition |
| [cred::ui::theme::RefreshFont](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：137 | definition |
| [cred::ui::theme::Move](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：143 | definition |
| [cred::ui::theme::Box](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：170 | definition |
| [cred::ui::theme::Fill](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：173 | definition |
| [cred::ui::theme::DrawButton](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：215 | definition |
| [cred::ui::theme::ControlColor](../../../src/pipeline/L2-Common/L2_3-UiTheme.cpp)：246 | definition |
| [cred::ui::MakeEditableField](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：13 | definition |
| [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：25 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::Members](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：35 | definition |
| [cred::ui::WorkspaceResource](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：86 | definition |
| [cred::ui::WorkspaceFolderViewContract](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：100 | definition |
| [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：104 | lambda |
| [cred::ui::ProjectFileFields](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：123 | definition |
| [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp)：127 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::DisplayValue](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：21 | definition |
| [cred::ui::DispatchContractAction](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：34 | definition |
| [cred::ui::ContractDetails](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：119 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::ResolveReferences](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：126 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：150 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：157 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：169 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：176 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：191 | lambda |
| [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)：263 | lambda |
| [cred::ui::WorkspaceDraft::Capture](../../../src/pipeline/L2-Common/L2_3-WorkspaceSession.h)：48 | definition |
| [cred::ui::WorkspaceDraft::Saved](../../../src/pipeline/L2-Common/L2_3-WorkspaceSession.h)：49 | definition |
| [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp)：19 | lambda |
| [cred::ui::WorkspaceFeedback](../../../src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp)：55 | definition |
| [cred::ui::ResolveWorkspaceDraft](../../../src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp)：57 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::PageStyle](../../../src/pipeline/L2-Common/L2_3-WorkspaceUi.cpp)：64 | definition |
| [cred::&lt;anonymous-namespace&gt;::HasAuthMapping](../../../src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.cpp)：11 | definition |
| [cred::resolve_auth](../../../src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.cpp)：33 | definition |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.cpp)：51 | lambda |
| [cred::resolve_credential_secret](../../../src/pipeline/L3_1-Credentials/L4_1_1-AuthResolver.cpp)：98 | definition |
| [cred::&lt;anonymous-namespace&gt;::Ids](../../../src/pipeline/L3_1-Credentials/L4_1_1-FolderValidation.cpp)：27 | definition |
| [cred::&lt;anonymous-namespace&gt;::CheckMetaMismatch](../../../src/pipeline/L3_1-Credentials/L4_1_1-FolderValidation.cpp)：38 | definition |
| [cred::&lt;anonymous-namespace&gt;::CheckRevision](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：72 | definition |
| [cred::&lt;anonymous-namespace&gt;::ValidSecret](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：104 | definition |
| [cred::&lt;anonymous-namespace&gt;::RestoreBackup](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：214 | definition |
| [cred::&lt;anonymous-namespace&gt;::ReloadEntity](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：287 | definition |
| [cred::&lt;anonymous-namespace&gt;::FindSemanticPlacement](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：334 | definition |
| [cred::&lt;anonymous-namespace&gt;::ReloadService](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：382 | definition |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：550 | lambda |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：700 | lambda |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)：927 | lambda |
| [cred::ui::folder::RejectReadOnly](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：34 | definition |
| [cred::ui::folder::ResolveCurrentRecord](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：45 | definition |
| [cred::ui::folder::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：67 | lambda |
| [cred::ui::folder::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：68 | lambda |
| [cred::ui::folder::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：82 | lambda |
| [cred::ui::folder::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：112 | lambda |
| [cred::ui::folder::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：113 | lambda |
| [cred::ui::folder::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：113 | lambda |
| [cred::ui::folder::CommandUndo](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：124 | definition |
| [cred::ui::folder::CommandRaw](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：192 | definition |
| [cred::ui::folder::CommandNetwork](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：203 | definition |
| [cred::ui::folder::CommandResource](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：220 | definition |
| [cred::ui::folder::CommandAiHttpAccess](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：250 | definition |
| [cred::ui::folder::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：275 | lambda |
| [cred::ui::folder::CommandHistory](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：291 | definition |
| [cred::ui::folder::CommandToggleDeleted](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：297 | definition |
| [cred::ui::folder::ToggleShow](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp)：308 | definition |
| [cred::ui::Workspace](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderLayout.cpp)：15 | definition |
| [cred::ui::folder::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：63 | lambda |
| [cred::ui::folder::LiveRowCount](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：82 | definition |
| [cred::ui::folder::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：85 | lambda |
| [cred::ui::folder::ManagedKeyAvailable](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：99 | definition |
| [cred::ui::folder::ReadDetailValue](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：112 | definition |
| [cred::ui::folder::ComputeVisibleDetailFields](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：136 | definition |
| [cred::ui::folder::AutoSizeColumns](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：150 | definition |
| [cred::ui::folder::DestroyDetail](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：228 | definition |
| [cred::ui::folder::LayoutDetailChildren](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：244 | definition |
| [cred::ui::folder::DetailHostProc](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：314 | definition |
| [cred::ui::folder::UpdateActionButtons](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：389 | definition |
| [cred::ui::folder::ShowDetail](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：443 | definition |
| [cred::ui::folder::PopulateTable](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：517 | definition |
| [cred::ui::folder::RebuildColumns](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：562 | definition |
| [cred::ui::folder::RebuildDetail](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：577 | definition |
| [cred::ui::folder::CollectionIndices](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：646 | definition |
| [cred::ui::folder::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：651 | lambda |
| [cred::ui::folder::ShowOverview](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：655 | definition |
| [cred::ui::folder::ActivateCollection](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：671 | definition |
| [cred::ui::folder::CreateControls](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：721 | definition |
| [cred::ui::folder::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：796 | lambda |
| [cred::ui::folder::PollReload](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：820 | definition |
| [cred::ui::folder::FolderProc](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：865 | definition |
| [cred::ui::SetFolderRecordWriter](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1202 | definition |
| [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1224 | lambda |
| [cred::ui::TrackFolderClipboard](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp)：1240 | definition |
| [cred::ui::folder::PaintFolder](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderViewLayout.cpp)：12 | definition |
| [cred::ui::folder::LayoutFolder](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderViewLayout.cpp)：27 | definition |
| [cred::ui::folder::ReferenceSource](../../../src/pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h)：99 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::HistoryProc](../../../src/pipeline/L3_1-Credentials/L4_1_3-HistoryDialog.cpp)：26 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::NetworkUpdateActions](../../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp)：61 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::NetworkPopulate](../../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp)：85 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::NetworkCopy](../../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp)：116 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::NetworkOpen](../../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp)：147 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::NetworkProc](../../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp)：164 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp)：176 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_3-NetworkDialog.cpp)：257 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::RawProc](../../../src/pipeline/L3_1-Credentials/L4_1_3-RawDialog.cpp)：24 | definition |
| [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_1-Credentials/L4_1_3-RecordDialog.cpp)：35 | lambda |
| [cred::&lt;anonymous-namespace&gt;::ProfileActions](../../../src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp)：21 | definition |
| [cred::&lt;anonymous-namespace&gt;::NeedsOperations](../../../src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp)：40 | definition |
| [cred::&lt;anonymous-namespace&gt;::DefaultMetadataFields](../../../src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp)：52 | definition |
| [cred::&lt;anonymous-namespace&gt;::AddWarning](../../../src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp)：60 | definition |
| [cred::&lt;anonymous-namespace&gt;::PlacedCredentials](../../../src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp)：82 | definition |
| [cred::AddAiHttpPermission](../../../src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp)：108 | definition |
| [cred::plan_ai_grants](../../../src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp)：138 | definition |
| [cred::seed_grant_partitions](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：29 | definition |
| [cred::&lt;anonymous-namespace&gt;::SameImmutable](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：398 | definition |
| [cred::&lt;anonymous-namespace&gt;::BuildGrants](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：422 | definition |
| [cred::load_grants](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：556 | definition |
| [cred::grant_partition](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：629 | definition |
| [cred::grant_files](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：640 | definition |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)：663 | lambda |
| [cred::&lt;anonymous-namespace&gt;::Identifier](../../../src/pipeline/L3_2-Permissions/L4_2_1-RouteReadiness.cpp)：8 | definition |
| [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_1-RouteReadiness.cpp)：9 | lambda |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_1-RouteReadiness.cpp)：17 | lambda |
| [cred::check_route_scope](../../../src/pipeline/L3_2-Permissions/L4_2_1-RouteReadiness.cpp)：20 | definition |
| [cred::&lt;anonymous-namespace&gt;::permission_binding](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp)：10 | definition |
| [cred::same_permission](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp)：21 | definition |
| [cred::permission_within](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp)：26 | definition |
| [cred::permission_candidates](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp)：38 | definition |
| [cred::revalidate_ai_permission](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp)：49 | definition |
| [cred::find_active_permission](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp)：58 | definition |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp)：76 | lambda |
| [cred::set_human_permission_scope](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp)：85 | definition |
| [cred::&lt;anonymous-namespace&gt;::FromStoreError](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：92 | definition |
| [cred::&lt;anonymous-namespace&gt;::ValidateOptions](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：98 | definition |
| [cred::&lt;anonymous-namespace&gt;::CheckCas](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：148 | definition |
| [cred::&lt;anonymous-namespace&gt;::BuildCandidate](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：164 | definition |
| [cred::&lt;anonymous-namespace&gt;::CandidatePath](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：251 | definition |
| [cred::&lt;anonymous-namespace&gt;::WritePartition](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：332 | definition |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：366 | lambda |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：389 | lambda |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：400 | lambda |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp)：452 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::AiHttpProc](../../../src/pipeline/L3_2-Permissions/L4_2_3-AiHttpDialog.cpp)：101 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::AddChoices](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：55 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::CollectChecked](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：65 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::EditConstraintRows](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：97 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：108 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：113 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::ApplyScope](../../../src/pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.cpp)：127 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::IssuanceField](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：62 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::ReadEpoch](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：66 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::Operations](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：77 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::BindingId](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：83 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::Scope](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：89 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::CandidateLabel](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：96 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::SetNote](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：99 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::Status](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：121 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::RenewalPlan](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：140 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::Buttons](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：167 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::Replan](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：184 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::RenderGrants](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：223 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::Reload](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：279 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::Report](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：322 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::ChooseScope](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：350 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：419 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：434 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：443 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：443 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::NewAuthorization](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：457 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：492 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：538 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：572 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：573 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：574 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：575 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：576 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：577 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：578 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：579 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：580 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.cpp)：581 | lambda |
| [cred::ui::permission_duration::FormatUtc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDuration.h)：10 | definition |
| [cred::ui::permission_duration::Update](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDuration.h)：29 | definition |
| [cred::ui::permission_duration::Expiry](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDuration.h)：35 | definition |
| [cred::ui::permission_duration::ConfirmPermanent](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionDuration.h)：51 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::FormField](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：20 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::Tokens](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：41 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::UpdatePreview](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：77 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::Accept](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionForms.cpp)：115 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::Action](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：10 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::HelpProc](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：25 | definition |
| [cred::ui::DescribePermission](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：50 | definition |
| [cred::ui::PermissionTooltips::~PermissionTooltips](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.cpp)：87 | definition |
| [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：20 | lambda |
| [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：21 | lambda |
| [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：22 | lambda |
| [cred::ui::PermissionState](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：30 | definition |
| [cred::ui::PermissionStatus](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：36 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::DeviceLabel](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：51 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：56 | lambda |
| [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：70 | lambda |
| [cred::ui::EditPermissionPresentation](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：140 | definition |
| [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.cpp)：159 | lambda |
| [cred::ui::DescribeRoute](../../../src/pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.cpp)：9 | definition |
| [cred::&lt;anonymous-namespace&gt;::Plain](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：49 | definition |
| [cred::gateway_route_choices](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：59 | definition |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：62 | lambda |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：66 | lambda |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：79 | lambda |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：89 | lambda |
| [cred::gateway_lifecycle](../../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)：110 | definition |
| [cred::&lt;anonymous-namespace&gt;::JsonMedia](../../../src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp)：16 | definition |
| [cred::&lt;anonymous-namespace&gt;::ModelSax::Scalar](../../../src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp)：32 | definition |
| [cred::&lt;anonymous-namespace&gt;::ModelSax::null](../../../src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp)：40 | definition |
| [cred::&lt;anonymous-namespace&gt;::ModelSax::boolean](../../../src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp)：41 | definition |
| [cred::&lt;anonymous-namespace&gt;::ModelSax::number_integer](../../../src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp)：42 | definition |
| [cred::&lt;anonymous-namespace&gt;::ModelSax::number_unsigned](../../../src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp)：43 | definition |
| [cred::&lt;anonymous-namespace&gt;::ModelSax::number_float](../../../src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp)：44 | definition |
| [cred::&lt;anonymous-namespace&gt;::ModelSax::binary](../../../src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp)：46 | definition |
| [cred::&lt;anonymous-namespace&gt;::ModelSax::start_object](../../../src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp)：54 | definition |
| [cred::&lt;anonymous-namespace&gt;::ModelSax::start_array](../../../src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp)：55 | definition |
| [cred::&lt;anonymous-namespace&gt;::ModelSax::end_object](../../../src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp)：60 | definition |
| [cred::&lt;anonymous-namespace&gt;::ModelSax::end_array](../../../src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp)：61 | definition |
| [cred::&lt;anonymous-namespace&gt;::ModelSax::parse_error](../../../src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp)：62 | definition |
| [cred::&lt;anonymous-namespace&gt;::ResourceId](../../../src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp)：64 | definition |
| [cred::check_http_model_wire](../../../src/pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.cpp)：150 | definition |
| [cred::configure_http_transport](../../../src/pipeline/L3_3-Proxy/L4_3_1-HttpTransportPolicy.h)：13 | definition |
| [cred::&lt;anonymous-namespace&gt;::PrefixMatches](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：179 | definition |
| [cred::&lt;anonymous-namespace&gt;::ForbiddenHeader](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：204 | definition |
| [cred::base64_encode](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：214 | definition |
| [cred::base64_decode](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：245 | definition |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：248 | lambda |
| [cred::decode_service_http_body](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：280 | definition |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：283 | lambda |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：286 | lambda |
| [cred::OpenAiCompatibleApi](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：564 | definition |
| [cred::build_service_http_request](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：587 | definition |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp)：692 | lambda |
| [cred::&lt;anonymous-namespace&gt;::MakeTempFile](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：160 | definition |
| [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：221 | lambda |
| [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：254 | lambda |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：657 | lambda |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：706 | lambda |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp)：706 | lambda |
| [cred::&lt;anonymous-namespace&gt;::HasProxyExecCapability](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：49 | definition |
| [cred::&lt;anonymous-namespace&gt;::IsHex](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：66 | definition |
| [cred::&lt;anonymous-namespace&gt;::DecodeHex32](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：70 | definition |
| [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：72 | lambda |
| [cred::&lt;anonymous-namespace&gt;::ConstantTimeEqual](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：88 | definition |
| [cred::&lt;anonymous-namespace&gt;::ParseAuthClaims](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：111 | definition |
| [cred::&lt;anonymous-namespace&gt;::FindBinding](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：197 | definition |
| [cred::&lt;anonymous-namespace&gt;::SafeAdd](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：279 | definition |
| [cred::hmac_sha256_hex](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp)：297 | definition |
| [cred::broker_pipe_path](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.cpp)：19 | definition |
| [cred::PipeStreamSink::Write](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.cpp)：30 | definition |
| [cred::&lt;anonymous-namespace&gt;::ResponseHeaderAllowed](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：81 | definition |
| [cred::&lt;anonymous-namespace&gt;::UrlPathForAudit](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：89 | definition |
| [cred::&lt;anonymous-namespace&gt;::HandleHttpStream](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：129 | definition |
| [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：141 | lambda |
| [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：146 | lambda |
| [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：147 | lambda |
| [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：153 | lambda |
| [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：165 | lambda |
| [cred::&lt;anonymous-namespace&gt;::execute_buffered_http](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：214 | definition |
| [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp)：225 | lambda |
| [opt](../../../src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs)：21 | lambda |
| [&lt;anonymous&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs)：70 | lambda |
| [loadCredential](../../../src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs)：75 | lambda |
| [loadService](../../../src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs)：76 | lambda |
| [loadIdentity](../../../src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs)：77 | lambda |
| [loadBinding](../../../src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs)：78 | lambda |
| [loadDevice](../../../src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs)：79 | lambda |
| [appendAudit](../../../src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs)：82 | lambda |
| [sendJson](../../../src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs)：92 | lambda |
| [&lt;anonymous&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs)：104 | lambda |
| [&lt;anonymous&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs)：152 | lambda |
| [&lt;anonymous&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs)：217 | lambda |
| [&lt;anonymous&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs)：219 | lambda |
| [&lt;anonymous&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs)：236 | lambda |
| [&lt;anonymous&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs)：245 | lambda |
| [decodeGrantProcessResult](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)：9 | definition |
| [&lt;anonymous&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)：20 | lambda |
| [createAuthorizationStages](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)：25 | definition |
| [placementAllows](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)：27 | lambda |
| [bindingAllows](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)：39 | lambda |
| [&lt;anonymous&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)：59 | lambda |
| [&lt;anonymous&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)：69 | lambda |
| [identityAllows](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)：83 | lambda |
| [grantCheck](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)：102 | lambda |
| [authorizeRoute](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs)：123 | definition |
| [&lt;anonymous&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayConfig.mjs)：60 | lambda |
| [validModelId](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayModelPolicy.mjs)：4 | lambda |
| [prepareUpstream](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayPreparation.mjs)：6 | definition |
| [referenceRouteValid](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayReferences.mjs)：7 | lambda |
| [resolveReferenceRoute](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayReferences.mjs)：14 | definition |
| [safeRequestTarget](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs)：6 | lambda |
| [&lt;anonymous&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs)：10 | lambda |
| [bindingExpiry](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs)：14 | lambda |
| [endpointFor](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs)：21 | lambda |
| [&lt;anonymous&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs)：24 | lambda |
| [pathAllowed](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs)：31 | lambda |
| [&lt;anonymous&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs)：33 | lambda |
| [matchRoute](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs)：40 | lambda |
| [authOk](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs)：51 | lambda |
| [readBody](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs)：59 | lambda |
| [&lt;anonymous&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs)：59 | lambda |
| [&lt;anonymous&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs)：62 | lambda |
| [&lt;anonymous&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs)：71 | lambda |
| [parseModel](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs)：76 | lambda |
| [createResponseHandler](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponse.mjs)：6 | definition |
| [onUpstreamResponse](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponse.mjs)：9 | lambda |
| [write](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponse.mjs)：20 | lambda |
| [&lt;anonymous&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponse.mjs)：20 | lambda |
| [cleanup](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponse.mjs)：23 | lambda |
| [drain](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponse.mjs)：24 | lambda |
| [closed](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponse.mjs)：24 | lambda |
| [responseRedactor](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponseRedactor.mjs)：6 | definition |
| [&lt;anonymous&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponseRedactor.mjs)：7 | lambda |
| [&lt;anonymous&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponseRedactor.mjs)：7 | lambda |
| [&lt;anonymous&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponseRedactor.mjs)：11 | lambda |
| [&lt;anonymous&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponseRedactor.mjs)：15 | lambda |
| [snapshotFor](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs)：11 | lambda |
| [collections](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs)：38 | lambda |
| [&lt;anonymous&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs)：55 | lambda |
| [load](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs)：65 | lambda |
| [openUpstream](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayTransport.mjs)：9 | definition |
| [&lt;anonymous&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayTransport.mjs)：31 | lambda |
| [failed](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayTransport.mjs)：32 | lambda |
| [&lt;anonymous&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayTransport.mjs)：34 | lambda |
| [ready](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayTransport.mjs)：35 | lambda |
| [cred::&lt;anonymous-namespace&gt;::QueryRawHeaders](../../../src/pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.cpp)：66 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::Adapter](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp)：12 | definition |
| [cred::ui::ParseGatewaySnapshot](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp)：17 | definition |
| [cred::ui::ExplainGateway](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp)：28 | definition |
| [cred::ui::GatewayController::~GatewayController](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.cpp)：45 | definition |
| [cred::ui::GatewaySnapshot::CanStop](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayController.h)：17 | definition |
| [&lt;scriptblock&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayProcess.ps1)：27 | scriptblock |
| [Listening](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayProcess.ps1)：47 | definition |
| [&lt;scriptblock&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_3-GatewayProcess.ps1)：131 | scriptblock |
| [cred::ui::&lt;anonymous-namespace&gt;::NodeState](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：18 | definition |
| [cred::ui::ProxyRuntime::Find](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：35 | definition |
| [cred::ui::ProxyRuntime::Observe](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：38 | definition |
| [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：47 | lambda |
| [cred::ui::ProxyRuntime::StartSelected](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：58 | definition |
| [cred::ui::ProxyRuntime::StopSelected](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：67 | definition |
| [cred::ui::ProxyRuntime::StopAll](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：70 | definition |
| [cred::ui::ProxyRuntime::ConfigureStartup](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：77 | definition |
| [cred::ui::ProxyRuntime::RollbackNewStarts](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：80 | definition |
| [cred::ui::ProxyRuntime::Tick](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：83 | definition |
| [cred::ui::ProxyRuntime::RunningCount](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：107 | definition |
| [cred::ui::ProxyRuntime::Running](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：108 | definition |
| [cred::ui::ProxyRuntime::Unknown](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：109 | definition |
| [cred::ui::ProxyRuntime::Summary](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：111 | definition |
| [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.cpp)：112 | lambda |
| [cred::ui::ProxyRuntime::Instances](../../../src/pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h)：33 | definition |
| [cred::ui::ManagementMenu](../../../src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.cpp)：8 | definition |
| [cred::ui::ProxyMenu](../../../src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.cpp)：11 | definition |
| [cred::ui::AiAccessMenu](../../../src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.cpp)：15 | definition |
| [cred::ui::AiAccessTray::Notify](../../../src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.cpp)：18 | definition |
| [cred::ui::AiAccessTray::SetEnabled](../../../src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.cpp)：26 | definition |
| [cred::ui::AiAccessTray::RestoreIcon](../../../src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.cpp)：31 | definition |
| [cred::ui::AiAccessTray::Enabled](../../../src/pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.h)：27 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::ProxyRow](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：41 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::ConfigRow](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：42 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::ProjectionSelection::ProjectionSelection](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：48 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::ProjectionSelection::~ProjectionSelection](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：51 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::RenderStatus](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：123 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::Control](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：155 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::ChooseConfig](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：175 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::ProxyActions](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：194 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：196 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：197 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：200 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：215 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.cpp)：223 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::Nick](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：28 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::BuildChoices](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：33 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：36 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::MatchRoute](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：65 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::Guided](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：74 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：83 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：96 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：98 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：99 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：102 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：103 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：110 | lambda |
| [cred::ui::SaveGatewayWorkspaceRecord](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：123 | definition |
| [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.cpp)：174 | lambda |
| [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.cpp)：18 | lambda |
| [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.cpp)：19 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::SelectedEndpoint](../../../src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp)：92 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::SetApiControls](../../../src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp)：101 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_3-Proxy/L4_3_4-ServiceApiDialog.cpp)：228 | lambda |
| [cred::normalize_auth_host](../../../src/pipeline/L3_4-Git/L4_4_1-HostPolicy.cpp)：20 | definition |
| [cred::auth_hosts_match](../../../src/pipeline/L3_4-Git/L4_4_1-HostPolicy.cpp)：30 | definition |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_1-HostPolicy.cpp)：54 | lambda |
| [cred::&lt;anonymous-namespace&gt;::SlashPath](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：94 | definition |
| [cred::&lt;anonymous-namespace&gt;::HelperQuote](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：105 | definition |
| [cred::&lt;anonymous-namespace&gt;::RunConfig](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：117 | definition |
| [cred::&lt;anonymous-namespace&gt;::ConfigPrefix](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：126 | definition |
| [cred::&lt;anonymous-namespace&gt;::FindCredExe](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：136 | definition |
| [cred::&lt;anonymous-namespace&gt;::ValidateRepo](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：154 | definition |
| [cred::&lt;anonymous-namespace&gt;::ClearSecret](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：196 | definition |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)：316 | lambda |
| [cred::&lt;anonymous-namespace&gt;::strip_carriage_return](../../../src/pipeline/L3_4-Git/L4_4_2-GitCredential.cpp)：18 | definition |
| [cred::&lt;anonymous-namespace&gt;::consume_line](../../../src/pipeline/L3_4-Git/L4_4_2-GitCredential.cpp)：25 | definition |
| [cred::&lt;anonymous-namespace&gt;::parse_lines](../../../src/pipeline/L3_4-Git/L4_4_2-GitCredential.cpp)：54 | definition |
| [cred::&lt;anonymous-namespace&gt;::has_bad_filename_char](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：37 | definition |
| [cred::&lt;anonymous-namespace&gt;::is_reserved_dos_name](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：60 | definition |
| [cred::&lt;anonymous-namespace&gt;::is_simple_key_filename](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：83 | definition |
| [cred::&lt;anonymous-namespace&gt;::key_basename](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：92 | definition |
| [cred::&lt;anonymous-namespace&gt;::is_reparse_point](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：99 | definition |
| [cred::&lt;anonymous-namespace&gt;::validate_existing_keys_dir](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：110 | definition |
| [cred::resolve_managed_key_path](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：153 | definition |
| [cred::resolve_ssh_identity](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：264 | definition |
| [cred::ensure_managed_keys_dir](../../../src/pipeline/L3_4-Git/L4_4_2-SshKey.cpp)：300 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::LoadOptions](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：20 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::SameConfig](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：24 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::LocalDevice](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：30 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::Dependencies](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：52 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：98 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：99 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitHelperUi.cpp)：100 | lambda |
| [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp)：18 | lambda |
| [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp)：22 | lambda |
| [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_4-Git/L4_4_3-GitProjection.cpp)：33 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::PreferenceKind](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：19 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::DetailsText](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：21 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：44 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::SettingsActions](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：60 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：62 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：67 | lambda |
| [cred::ui::CreateUserSettingsPage](../../../src/pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.cpp)：90 | definition |
| [cred::&lt;anonymous-namespace&gt;::mappings](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：18 | definition |
| [cred::&lt;anonymous-namespace&gt;::active_reference](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：41 | definition |
| [cred::&lt;anonymous-namespace&gt;::valid_account](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：45 | definition |
| [cred::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：46 | lambda |
| [cred::&lt;anonymous-namespace&gt;::resolve](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：51 | definition |
| [cred::prepare_desktop_references](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：141 | definition |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：142 | lambda |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：143 | lambda |
| [cred::&lt;lambda&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.cpp)：150 | lambda |
| [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：47 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::StateLabel](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：75 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::BeginDevelopment](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：106 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::DevelopmentProc](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：121 | definition |
| [cred::ui::ShowDevelopmentWorkspace](../../../src/pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.cpp)：176 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::DisableUnverified](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)：15 | definition |
| [cred::ui::WorkspaceController::~WorkspaceController](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)：30 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::SuccessfulScript](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：43 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::NewId](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：47 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::NewAccountName](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：50 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::RouteSubject](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：54 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::EnsureStore](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：64 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::File](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：87 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::Row](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：88 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::Applied](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：89 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::Manifest](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：90 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::ManifestValid](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：91 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::PaintModule](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：110 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::LoadModule](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：155 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::FormFields](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：163 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：165 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::Defaults](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：207 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::SaveRow](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：243 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：261 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：280 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::RuntimeStatus](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：328 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::OperationDone](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：334 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::Delete](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)：381 | definition |
| [&lt;scriptblock&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_2-DesktopRuntime.ps1)：7 | scriptblock |
| [&lt;scriptblock&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_2-DesktopRuntime.ps1)：25 | scriptblock |
| [Test-DesktopChild](../../../src/pipeline/L3_6-Isolation/L4_6_2-DesktopRuntime.ps1)：65 | definition |
| [Fail](../../../src/pipeline/L3_6-Isolation/L4_6_2-IsolationApply.ps1)：17 | definition |
| [Confirm-GuiApply](../../../src/pipeline/L3_6-Isolation/L4_6_2-IsolationApply.ps1)：20 | definition |
| [&lt;scriptblock&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_2-IsolationApply.ps1)：99 | scriptblock |
| [&lt;scriptblock&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_2-IsolationApply.ps1)：100 | scriptblock |
| [&lt;scriptblock&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_2-IsolationApply.ps1)：130 | scriptblock |
| [&lt;scriptblock&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_2-IsolationApply.ps1)：216 | scriptblock |
| [Expand-Value](../../../src/pipeline/L3_6-Isolation/L4_6_2-IsolationApply.ps1)：229 | definition |
| [&lt;scriptblock&gt;](../../../src/pipeline/L3_6-Isolation/L4_6_2-IsolationApply.ps1)：231 | scriptblock |
| [Get-ManagedWorkspaceBinary](../../../src/pipeline/L3_6-Isolation/L4_6_3-ManagedWorkspace.ps1)：3 | definition |
| [Start-ManagedWorkspaceAccount](../../../src/pipeline/L3_6-Isolation/L4_6_3-ManagedWorkspace.ps1)：30 | definition |
| [&lt;anonymous-namespace&gt;::ErrorCode](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：31 | definition |
| [&lt;anonymous-namespace&gt;::Wide](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：36 | definition |
| [&lt;anonymous-namespace&gt;::Utf8](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：43 | definition |
| [&lt;anonymous-namespace&gt;::Sid](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：49 | definition |
| [&lt;anonymous-namespace&gt;::TokenInfo](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：54 | definition |
| [&lt;anonymous-namespace&gt;::TokenIdentity](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：61 | definition |
| [&lt;anonymous-namespace&gt;::ProcessIdentity](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：70 | definition |
| [&lt;anonymous-namespace&gt;::Path](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：76 | definition |
| [&lt;anonymous-namespace&gt;::Image](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：90 | definition |
| [&lt;anonymous-namespace&gt;::SameBinary](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：94 | definition |
| [&lt;anonymous-namespace&gt;::Manager](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：100 | definition |
| [&lt;anonymous-namespace&gt;::PipeName](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：111 | definition |
| [&lt;anonymous-namespace&gt;::Created](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：136 | definition |
| [&lt;anonymous-namespace&gt;::CollectWindow](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：162 | definition |
| [&lt;anonymous-namespace&gt;::WindowList](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：167 | definition |
| [&lt;anonymous-namespace&gt;::StartWindow](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：206 | definition |
| [&lt;anonymous-namespace&gt;::Receive](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：231 | definition |
| [&lt;anonymous-namespace&gt;::AuthenticatedRequest](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：236 | definition |
| [&lt;anonymous-namespace&gt;::GrantQuery](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：246 | definition |
| [&lt;anonymous-namespace&gt;::Host](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：260 | definition |
| [&lt;anonymous-namespace&gt;::LogonRecord](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：331 | definition |
| [&lt;anonymous-namespace&gt;::LogonGone](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：335 | definition |
| [&lt;anonymous-namespace&gt;::RememberLogon](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：340 | definition |
| [&lt;anonymous-namespace&gt;::Client](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：348 | definition |
| [wmain](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp)：383 | definition |
| [Get-WorkspaceRuntimeFiles](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1)：19 | definition |
| [Install-WorkspaceRuntime](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1)：33 | definition |
| [Read-WorkspaceContext](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1)：52 | definition |
| [New-WorkspaceResult](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1)：83 | definition |
| [Test-WorkspaceIdentity](../../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1)：106 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::ContentTop](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：70 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::CurrentEntry](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：72 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::OpenAiAccess](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：90 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::ShowTrayMenu](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：91 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::SyncRuntime](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：100 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::NavigationWidth](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：129 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::RevealManagementWindow](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：131 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::LayoutApp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：136 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::ScrollApp](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：200 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::RevealFocus](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：210 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::Navigate](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：250 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::CanLeave](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：321 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::OpenCollection](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：324 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::Back](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：336 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::OpenPermissions](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：347 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::OpenFeatureTool](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：351 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::RefreshNavigation](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：370 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：426 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：430 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::ReplaceView](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：447 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::OpenFolder](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：462 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：467 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::PollFolder](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：474 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::WorkArea](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：489 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::RecordGuide](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：496 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::ApplyGuide](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：500 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::WorkspaceReady](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：531 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::RunGuide](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：532 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::EnsureCoreWorkspace](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：554 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::AppProc](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：569 | definition |
| [cred::ui::&lt;lambda&gt;](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)：817 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::DefaultNote](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：22 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::Choices](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：54 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：56 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::Pick](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：65 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::ExistingResult](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：74 | definition |
| [cred::ui::OnboardingNeedsGuide](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：120 | definition |
| [cred::ui::SaveOnboardingState](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：133 | definition |
| [cred::ui::ShowInitializationGuide](../../../src/pipeline/L5-Workspace/L5-InitializationGuide.cpp)：139 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::Fonts::~Fonts](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：31 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::TextFont](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：40 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：41 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::CopyHeight](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：54 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::DrawText](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：57 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::DrawCopy](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：60 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::Rounded](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：65 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::LayoutWelcome](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：127 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::AccessibleStatus](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：146 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：158 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::FeatureIcon](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：162 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：166 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：167 | lambda |
| [cred::ui::&lt;anonymous-namespace&gt;::PaintWelcome](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：184 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::DrawWelcomeItem](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：216 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::&lt;lambda&gt;](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：237 | lambda |
| [cred::ui::WelcomeContentHeight](../../../src/pipeline/L5-Workspace/L5-WelcomeUi.cpp)：332 | definition |
| [cred::ui::&lt;anonymous-namespace&gt;::CreateFile](../../../src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp)：20 | definition |
| [cred::ui::WorkspaceCredentials](../../../src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp)：39 | definition |
