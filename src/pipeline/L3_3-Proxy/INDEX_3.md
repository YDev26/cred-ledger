# src/pipeline/L3_3-Proxy 导航

L4_3_1策略→L4_3_2认证/授权/准备/传输/响应；L4_3_3异步运行→L4_3_4呈现为另一支线。Gateway开头为Node模块，WinHttpTransport为Broker具体传输。

一级浏览复用FolderView；ShowCredentialProxyDialog为二级运行工具，引用主窗唯一ProxyRuntime，关闭工具不停止实例。旧一级factory与布局已删除。

命名/复用规则见[计划§10](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md#10-文件阶段命名与同类函数合并)，验证、保留差异和映射见[回执§19](../../../docs/log/OPT-04-EXECUTION-RECEIPT.md#19-文件阶段命名目录收缩与重复函数合并)。

| 直接子项 | 职责 / 下一跳 |
|---|---|
| [L4_3_2-BrokerCli.h](L4_3_2-BrokerCli.h) | Broker CLI 的 serve／call／sign 入口；由 L0 分派已解析输入 |
| [L4_3_2-BrokerCli.cpp](L4_3_2-BrokerCli.cpp) | 命名管道与流终态／签名适配，调用原认证和业务处理，不复制授权判定 |
| [L4_3_1-GatewayConfig.cpp](L4_3_1-GatewayConfig.cpp) | 配置回放／校验／快照CAS、无UI路由资料候选及缺失多路由配置派生 |
| [L4_3_1-GatewayConfig.h](L4_3_1-GatewayConfig.h) | 配置与路由候选公开接口；不含昵称／HWND或授权承诺 |
| [L4_3_1-HttpAccessPolicy.cpp](L4_3_1-HttpAccessPolicy.cpp) | L4_3_1 |
| [L4_3_1-HttpAccessPolicy.h](L4_3_1-HttpAccessPolicy.h) | L4_3_1 |
| [L4_3_1-HttpTransportPolicy.h](L4_3_1-HttpTransportPolicy.h) | L4_3_1 |
| [L4_3_1-ServiceApi.cpp](L4_3_1-ServiceApi.cpp) | L4_3_1 |
| [L4_3_1-ServiceApi.h](L4_3_1-ServiceApi.h) | L4_3_1 |
| [L4_3_2-Broker.cpp](L4_3_2-Broker.cpp) | L4_3_2 |
| [L4_3_2-Broker.h](L4_3_2-Broker.h) | L4_3_2 |
| [L4_3_2-BrokerAuth.cpp](L4_3_2-BrokerAuth.cpp) | L4_3_2 |
| [L4_3_2-BrokerAuth.h](L4_3_2-BrokerAuth.h) | L4_3_2 |
| [L4_3_2-BrokerHttpUseCase.cpp](L4_3_2-BrokerHttpUseCase.cpp) | L4_3_2 |
| [L4_3_2-BrokerHttpUseCase.h](L4_3_2-BrokerHttpUseCase.h) | L4_3_2 |
| [L4_3_2-BrokerProtocol.h](L4_3_2-BrokerProtocol.h) | L4_3_2 |
| [L4_3_2-BrokerStream.h](L4_3_2-BrokerStream.h) | L4_3_2 |
| [L4_3_2-Gateway.mjs](L4_3_2-Gateway.mjs) | L4_3_2 |
| [L4_3_2-GatewayReferences.mjs](L4_3_2-GatewayReferences.mjs) | 既有未提交模型服务引用管线；本轮仅登记，不改源码或宣称端到端已交付 |
| [L4_3_2-GatewayConfig.mjs](L4_3_2-GatewayConfig.mjs) | Node 与任务脚本共用的实际 JSONL 修订投影；单文件单实例 |
| [L4_3_2-GatewayAuthorization.mjs](L4_3_2-GatewayAuthorization.mjs) | L4_3_2 |
| [L4_3_2-GatewayModelPolicy.mjs](L4_3_2-GatewayModelPolicy.mjs) | L4_3_2 |
| [L4_3_2-GatewayPreparation.mjs](L4_3_2-GatewayPreparation.mjs) | L4_3_2 |
| [L4_3_2-GatewayRequest.mjs](L4_3_2-GatewayRequest.mjs) | L4_3_2 |
| [L4_3_2-GatewayResponse.mjs](L4_3_2-GatewayResponse.mjs) | L4_3_2 |
| [L4_3_2-GatewayResponseRedactor.mjs](L4_3_2-GatewayResponseRedactor.mjs) | L4_3_2 |
| [L4_3_2-GatewaySnapshot.mjs](L4_3_2-GatewaySnapshot.mjs) | L4_3_2 |
| [L4_3_2-GatewayTransport.mjs](L4_3_2-GatewayTransport.mjs) | L4_3_2 |
| [L4_3_2-WinHttpTransport.cpp](L4_3_2-WinHttpTransport.cpp) | L4_3_2 |
| [L4_3_2-WinHttpTransport.h](L4_3_2-WinHttpTransport.h) | L4_3_2 |
| [L4_3_3-GatewayController.cpp](L4_3_3-GatewayController.cpp) | L4_3_3 |
| [L4_3_3-GatewayProcess.ps1](L4_3_3-GatewayProcess.ps1) | GUI／CLI共用的按JSONL配置启动、识别及停止；各实例独立状态和日志，不依赖固定计划任务 |
| [L4_3_3-GatewayController.h](L4_3_3-GatewayController.h) | L4_3_3 |
| [L4_3_3-ProxyRuntime.cpp](L4_3_3-ProxyRuntime.cpp) | L4_3_3 |
| [L4_3_3-ProxyRuntime.h](L4_3_3-ProxyRuntime.h) | L4_3_3 |
| [L4_3_4-AiAccessTray.cpp](L4_3_4-AiAccessTray.cpp) | L4_3_4 |
| [L4_3_4-AiAccessTray.h](L4_3_4-AiAccessTray.h) | L4_3_4 |
| [L4_3_4-GatewayDialog.cpp](L4_3_4-GatewayDialog.cpp) | L4_3_4 |
| [L4_3_4-GatewayDialog.h](L4_3_4-GatewayDialog.h) | L4_3_4 |
| [L4_3_4-GatewayEditor.cpp](L4_3_4-GatewayEditor.cpp) | L4_3_4 |
| [L4_3_4-GatewayEditor.h](L4_3_4-GatewayEditor.h) | L4_3_4 |
| [L4_3_4-ProxyProjection.cpp](L4_3_4-ProxyProjection.cpp) | 按明确设备关联投影代理配置与实际运行状态，复用共享列表 |
| [L4_3_4-ProxyProjection.h](L4_3_4-ProxyProjection.h) | 代理工作区投影入口 |
| [L4_3_4-ServiceApiDialog.cpp](L4_3_4-ServiceApiDialog.cpp) | L4_3_4 |
