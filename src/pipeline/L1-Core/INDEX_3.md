# src/pipeline/L1-Core 导航

L1 集中公共类型、状态转换、字节文本、授权判定、UTC 解析和传输端口。输入由调用方提供，输出为值、决策或回调数据；本层不创建窗口、不读取凭证夹、不启动代理或发送 HTTP。`HttpTransport` 定义可替换的发送接口，具体 I/O 在功能分支实现。

共同审阅先看 GrantTypes → GrantEvaluation 的输入和默认拒绝，再核对 UTC／词表、流脱敏的跨块及终止边界、代理状态所有权，最后读其余契约和工具。授权的调用方身份真实性、数据加载与执行前复验仍须沿调用方检查，纯判定函数不替入口完成认证；事件总线只传刷新信号。相关现有用例可从[授权判据测试](../../../tests/core/cred_grant_policy_tests.cpp)、[流脱敏测试](../../../tests/core/cred_stream_redactor_tests.cpp)进入；这里列定位，不代表本轮已运行。

命名/复用规则见[计划§10](../../../docs/design/engineering/CRED-OPT-04-PIPELINES-AND-REUSE-PLAN.md#10-文件阶段命名与同类函数合并)，验证、保留差异和映射见[回执§19](../../../docs/log/OPT-04-EXECUTION-RECEIPT.md#19-文件阶段命名目录收缩与重复函数合并)。

| 直接子项 | 职责 / 下一跳 |
|---|---|
| [L1-Events.h](L1-Events.h) | Folder／Audit 代际通知：Publish 只递增信号，消费 UI 线程 Dispatch 合并刷新；不传记录、路径、秘密或审计正文，不参与授权判定 |
| [L1-GitTypes.h](L1-GitTypes.h) | Git 配置输入与预览结果：folder／repo／范围／key／URL → helper 命令、现有值及冲突；只定义数据，实际读取和应用在 Git 分支 |
| [L1-GrantEvaluation.cpp](L1-GrantEvaluation.cpp) | GrantStore＋请求＋策略 → allow／拒绝原因与退出码；核对主体、资源、动作、时间、撤销及约束，不加载文件或执行获准操作 |
| [L1-GrantEvaluation.h](L1-GrantEvaluation.h) | 纯授权判定入口 evaluate_grants；借用输入并要求显式 now，不取系统时间，不证明调用方声明的身份 |
| [L1-GrantTypes.h](L1-GrantTypes.h) | grant 事件／重放快照、请求、策略和结果的共享值类型；默认 allow=false，AI read_secret 默认禁止，now 必填，错误消息约定不含秘密 |
| [L1-GrantVocabulary.h](L1-GrantVocabulary.h) | 解析器与判定器共用的动作和 credential 资源词表；内部实现细节，增词不自动赋予调用方权限 |
| [L1-HttpTransport.h](L1-HttpTransport.h) | 请求规格 → 响应头／字节回调、错误及截断标记的抽象端口；声明超时、响应上限、代理与流标志，sink 返回 false 要求终止；不实施认证或授权 |
| [L1-ModelPolicy.h](L1-ModelPolicy.h) | 模型 ID 字节格式 → bool：1–160 字节可见 ASCII 并排除 ?、=、&、*；格式合法不等于模型获准，授权仍由专用判据决定 |
| [L1-ProxyState.cpp](L1-ProxyState.cpp) | 当前状态＋busy／命令／观测＋显式时间 → 状态更新、提示与下一命令；处理未知、启停失败和回滚，Stop 受 owned 约束；不启动或终止进程 |
| [L1-ProxyState.h](L1-ProxyState.h) | ProxyObservation／ProxyState 和状态转换接口；区分已知运行事实、实例所有权、待重启与停止意图，供 ProxyRuntime 调用 |
| [L1-Result.h](L1-Result.h) | Result<T> 保存成功值或 Error；取值前检查 ok，错误码稳定且消息不得含秘密；类型本身不自动脱敏，也不强制迁移全部旧 bool 接口 |
| [L1-StreamRedactor.cpp](L1-StreamRedactor.cpp) | 模式字节串＋分块响应 → 将命中区间替为 *** 的同步输出；保留跨块尾部，Finish 冲刷，Abort 丢弃未输出内容，sink 拒绝或异常则关闭 |
| [L1-StreamRedactor.h](L1-StreamRedactor.h) | 单次同步响应的 Push／Finish／Abort 契约；sink 借用视图只在回调期间有效，实例不可复制，模式选择与编码变体由调用方提供 |
| [L1-Text.h](L1-Text.h) | 字节文本 → 小写／控制字符检查／裁边；区分 C locale 与固定 ASCII 小写，默认只裁空格、Tab、CR、LF，不替代协议专用解析 |
| [L1-Utc.cpp](L1-Utc.cpp) | 严格 YYYY-MM-DDTHH:MM:SSZ → UTC 秒；检查日历与闰年、沿用 MSVC CRT 日期范围；拒绝偏移、分数秒及非法日期，失败不改输出 |
| [L1-Utc.h](L1-Utc.h) | parse_utc_rfc3339 的共享声明：成功返回解析秒值，失败返回 false；只解析输入，不获取当前时间 |
