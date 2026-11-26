# 权限管理默认工作区

| 直接子项 | 职责 |
|---|---|
| [definition.jsonl](definition.jsonl) | 生产页面实际消费的字段及动作定义，通用表格只读展示 |
| [folder-contract.jsonl](folder-contract.jsonl) | 定义行及实际设备授权文件的只读表格契约，动态发现分区，不创建演示事件 |

CMake 将此目录的数据复制到可执行文件旁的 workspaces/permissions_management；运行时权限写入该目录的device-<hex>.jsonl或unscoped.jsonl，授权操作的凭证来源仍独立。字段与仓外接入见[适配指南](../../../../../docs/manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md)，实施边界见[回执§23](../../../../../docs/log/OPT-04-EXECUTION-RECEIPT.md#23-执行设备授权目录与仓外-jsonl-适配)。

definition.jsonl声明主表六列及二级授权工具字段；folder-contract.jsonl的definition条目携带共享分组、安全引用、expand_objects、补充资料与约束草稿布局。仅首次明确保存补充资料时在目标权限目录presentation中生成GrantNotes.jsonl和其标准契约，授权事件扫描仍仅直接子文件，不写示例有效授权。见[回执§42](../../../../../docs/log/OPT-04-EXECUTION-RECEIPT.md#42-权限关联内容与共享展示资料)。
