# tests/integration 导航

集中审阅反例：[gateway_regression_tests.mjs](gateway_regression_tests.mjs)覆盖绑定资源上限、畸形Host、响应预算、子进程超时与认证默认值；只使用合成资料及回环服务。

| [function_map_tests.mjs](function_map_tests.mjs) | 功能清单检查的独占临时反例：遗漏、重复、失效匹配、空清单和非零CLI |
| [function_inventory_tests.py](function_inventory_tests.py) | 逐函数解析反例：C++模板／重载／lambda、JS方法与箭头、PowerShell嵌套及嵌入C# |
| [function_inventory_view_tests.mjs](function_inventory_view_tests.mjs) | 离线索引脚本语法、搜索、类型／功能组过滤，无浏览器或产品执行 |
| [function_similarity_tests.py](function_similarity_tests.py) | 职责失效／重复成员、覆盖互斥、常量保留及头文件跨实现检索反例 |
| [function_similarity_view_tests.mjs](function_similarity_view_tests.mjs) | 源码／规则指纹、职责覆盖、候选和全部未分组搜索；已接入CTest |
| [reuse_candidate_tests.py](reuse_candidate_tests.py) | 全量粗筛计数、零命中保留、无top3截断与弱证据分类反例 |
| [reuse_review_tests.mjs](reuse_review_tests.mjs) | 粗筛覆盖、专项证据快照、未实施设计和跨代理审查一致性；已接入CTest |
| [complete_reuse_review_tests.py](complete_reuse_review_tests.py) | 全量初审覆盖反例：缺失、重复、无效证据、源码漂移、未决项保留 |
| [complete_reuse_review_tests.mjs](complete_reuse_review_tests.mjs) | 当前候选及零命中覆盖、结论类型、派生文档与明确未决计数；已接入CTest |
| [reuse_deep_review_tests.py](reuse_deep_review_tests.py) | 深审缺项、矩阵错配、证据/设计问题缺失等7组反例 |
| [reuse_deep_review_tests.mjs](reuse_deep_review_tests.mjs) | 初审未决与深审矩阵完整对应、实际证据缺口及快照一致性 |
| [reuse_move_traits_probe.cpp](reuse_move_traits_probe.cpp) | 仅编译当前四种ReadTask结果的nothrow移动性质，不执行线程 |
| [reuse_execution_spec_tests.py](reuse_execution_spec_tests.py) | 定稿规格的循环依赖、遗漏、源码漂移与模糊变更类型反例；冻结审阅的迁移证据与篡改拒绝 |
| [reuse_execution_spec_tests.mjs](reuse_execution_spec_tests.mjs) | 五组接口、8阶段、迁移边界和未来验证向量的结构一致性；Node审阅快照反例 |
| [workspace_adapter_boundary_tests.mjs](workspace_adapter_boundary_tests.mjs) | 共享主表／L5不得回引领域编辑、投影与派生实现的隔离反例 |

> 文件版号：v1 · 状态：当前导航 · 读者：人 / AI · 来源：本目录实际文件；职责依据为结构执行计划。

CLI、Git/SSH、broker、Node gateway/adapter 与 PowerShell 合成协作；临时数据和回环网络。

| 直接子项 | 内容 / 下一跳 |
|---|---|
| [reuse_process_tests.ps1](reuse_process_tests.ps1) | 编译并运行假CLI，验证桌面进程壳的stdin/双输出流/固定错误；不操作真实账号 |
| [cred_broker_cli_tests.cpp](cred_broker_cli_tests.cpp) | 合成真实命名管道的完整／中断流、帧错误、原错误退出码与非流式调用；不使用真实凭证 |
| [cred_desktop_account_cli_tests.mjs](cred_desktop_account_cli_tests.mjs) | 临时凭证夹的 CLI 标准输入写入、默认元数据、显式读取、固定错误码及审计无秘密 |
| [isolated_client_tests.ps1](isolated_client_tests.ps1) | 合成SID校验与客户端启动入口；禁止真实编辑器及账号切换 |
| [workspace_runtime_tests.ps1](workspace_runtime_tests.ps1) | 合成会话启动／查询／正常关闭、PID与SID／profile核对、未知状态及旧清单复用；不操作真实进程或账号 |
| [managed_workspace_tests.ps1](managed_workspace_tests.ps1) | 双状态固定操作适配与保存取消；账号、原生执行及快捷方式均用替身 |
| [workspace_native_tests.cpp](workspace_native_tests.cpp) | 原生令牌及PID创建时间检查、同进程合成窗口的保存取消；不执行真实登录或注销 |
| [gateway_pipeline_tests.mjs](gateway_pipeline_tests.mjs) | Node 阶段来源/路由/授权顺序及 proxy 不读取直接秘密的反例 |
| [gateway_reference_tests.mjs](gateway_reference_tests.mjs) | 模型服务引用的真实Node管线、授权与修订变化拒绝、秘密流式脱敏；使用合成目录与回环传输 |
| [fleet_public_contract_tests.mjs](fleet_public_contract_tests.mjs) | 投影字段/类型/地址/JSON/摘要/新鲜度与失败保全反例 |
| [ai_codex_config_tests.ps1](ai_codex_config_tests.ps1) | 合成代理路由读取与 Codex 配置生成：路由变更后重建、占位符一致、字段不变不重写、非法输入不落盘 |
| [ai_session_tests.ps1](ai_session_tests.ps1) | ai_session_tests.ps1 |
| [cred_auth_cli_tests.cpp](cred_auth_cli_tests.cpp) | cred_auth_cli_tests.cpp |
| [cred_broker_auth_tests.cpp](cred_broker_auth_tests.cpp) | cred_broker_auth_tests.cpp |
| [cred_broker_http_tests.cpp](cred_broker_http_tests.cpp) | FakeTransport：F1 脱敏/终态、F2 签名模型/范围/wire gate、Native/socket 与提取前 16 例特征；无 provider |
| [cred_broker_tests.cpp](cred_broker_tests.cpp) | cred_broker_tests.cpp |
| [cred_grant_cli_contract_tests.mjs](cred_grant_cli_contract_tests.mjs) | CTest 传入当前配置 cred.exe；独占临时目录、四种 JSON/退出码/哨兵契约 |
| [cred_git_tests.cpp](cred_git_tests.cpp) | cred_git_tests.cpp |
| [cred_ssh_tests.cpp](cred_ssh_tests.cpp) | cred_ssh_tests.cpp |
| [fleet_projection_tests.ps1](fleet_projection_tests.ps1) | fleet_projection_tests.ps1 |
| [gateway_control_tests.ps1](gateway_control_tests.ps1) | gateway_control_tests.ps1 |
| [gateway_process_tests.ps1](gateway_process_tests.ps1) | 两个真实本地Node实例、JSONL改端口、精确所有权、冲突不接管及保留现有4010；不请求上游 |
| [isolation_plan_tests.ps1](isolation_plan_tests.ps1) | 合成JSONL计划与三个客户端模板；替换账号查询，不执行Apply、真实ACL或客户端 |
| [opencode_adapter_tests.mjs](opencode_adapter_tests.mjs) | opencode_adapter_tests.mjs |
| [opencode_gateway_tests.mjs](opencode_gateway_tests.mjs) | opencode_gateway_tests.mjs |
| [structure_checks_tests.mjs](structure_checks_tests.mjs) | structure_checks_tests.mjs |
