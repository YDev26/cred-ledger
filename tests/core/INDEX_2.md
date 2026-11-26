# tests/core 导航

> 文件版号：v1 · 状态：当前导航 · 读者：人 / AI · 来源：本目录实际文件；职责依据为结构执行计划。

模型、编辑、授权、写入、审计、foundation；含临时文件 I/O，不等同纯函数。

| 直接子项 | 内容 / 下一跳 |
|---|---|
| [cred_desktop_account_tests.cpp](cred_desktop_account_tests.cpp) | 设备登录账号契约查找、显式秘密读取、引用与跨设备绑定、锁/CAS 追加及字段映射 |
| [cred_pipeline_tests.cpp](cred_pipeline_tests.cpp) | 编辑取消/失败/身份、授权确认后重验/CAS/dry-run、Git 冲突短路和假时钟状态事件 |
| [cred_ai_bindings_tests.cpp](cred_ai_bindings_tests.cpp) | cred_ai_bindings_tests.cpp |
| [cred_edit_commands_tests.cpp](cred_edit_commands_tests.cpp) | cred_edit_commands_tests.cpp |
| [cred_entity_write_tests.cpp](cred_entity_write_tests.cpp) | cred_entity_write_tests.cpp |
| [cred_folder_audit_tests.cpp](cred_folder_audit_tests.cpp) | cred_folder_audit_tests.cpp |
| [cred_folder_validation_tests.cpp](cred_folder_validation_tests.cpp) | cred_folder_validation_tests.cpp |
| [cred_foundation_tests.cpp](cred_foundation_tests.cpp) | cred_foundation_tests.cpp |
| [cred_grant_policy_tests.cpp](cred_grant_policy_tests.cpp) | 只链接 cred_grant_policy；内存与显式时间、六字段结果、选择顺序与 UTC 边界 |
| [cred_grant_write_tests.cpp](cred_grant_write_tests.cpp) | cred_grant_write_tests.cpp |
| [cred_http_access_policy_tests.cpp](cred_http_access_policy_tests.cpp) | 模型分类、重复键/UTF-8/深度、解码边界、binding 与 wire gate 的内存合成测试 |
| [cred_grants_tests.cpp](cred_grants_tests.cpp) | cred_grants_tests.cpp |
| [cred_network_view_tests.cpp](cred_network_view_tests.cpp) | cred_network_view_tests.cpp |
| [cred_placement_write_tests.cpp](cred_placement_write_tests.cpp) | cred_placement_write_tests.cpp |
| [cred_placements_tests.cpp](cred_placements_tests.cpp) | cred_placements_tests.cpp |
| [cred_stream_redactor_tests.cpp](cred_stream_redactor_tests.cpp) | 直接编译脱敏实现；离线区间参考、固定种子、切分点、失败终止与大块输入 |

| [cred_tests.cpp](cred_tests.cpp) | 从旧测试保留的当前 JSONL 契约、字段、修订、编辑和认证用例；不含旧产品测试 |
