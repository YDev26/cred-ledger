# src/pipeline/L0-Pre 导航

L0-Gui为GUI启动，L0-Cli/L0-AuthCli为机器入口；调用工作区与用例，不复制规则。

命名/复用规则见[计划§10](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md#10-文件阶段命名与同类函数合并)，验证、保留差异和映射见[回执§19](../../../docs/log/OPT-04-EXECUTION-RECEIPT.md#19-文件阶段命名目录收缩与重复函数合并)。

| 直接子项 | 职责 / 下一跳 |
|---|---|
| [L0-AuthCli.cpp](L0-AuthCli.cpp) | 解析 Git／SSH helper 协议输入并调用既有凭证能力；按 helper 协议输出，不复制授权规则。 |
| [L0-AuthCli.h](L0-AuthCli.h) | helper 命令入口声明，供 CLI 分派；具体参数与协议处理见实现。 |
| [L0-Cli.cpp](L0-Cli.cpp) | UTF-8 argv、选项解析、命令分派及机器结果；Broker 命令委托功能模块，领域校验和写入调用共享用例。 |
| [L0-Gui.cpp](L0-Gui.cpp) | Windows GUI 启动、命令行与应用生命周期；装配 L5 工作区，不实现 JSONL 写入或授权判据。 |
