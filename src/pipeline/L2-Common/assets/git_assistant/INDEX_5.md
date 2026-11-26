# Git 助手默认工作区

| 直接子项 | 职责 |
|---|---|
| [helpers.jsonl](helpers.jsonl) | 初始空白的实际 Git helper 配置；每个 id 对应一条配置及其修订 |
| [folder-contract.jsonl](folder-contract.jsonl) | 可编辑 helpers.jsonl / helpers-*.jsonl 的身份、类型默认值和修订契约 |

CMake 仅在目标不存在时创建空白 helpers.jsonl，不覆盖保存的数据。字段/动作元数据位于父目录 git_assistant.jsonl。主表保存配置后，工具按所选文件/id 读取并预览、确认、应用或移除；保存本身不修改 Git。见[实际配置手册](../../../../../docs/manuals/CRED-JSONL-PROXY-GIT.md)。
