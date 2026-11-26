# 凭证代理默认工作区

| 直接子项 | 职责 |
|---|---|
| [proxy.jsonl](proxy.jsonl) | 初始空白的实际代理配置；首次保存创建 v3 修订 |
| [folder-contract.jsonl](folder-contract.jsonl) | 可编辑 proxy.jsonl / proxy-*.jsonl 的身份、类型默认值、修订和脱敏契约 |

CMake 仅在目标不存在时创建空白 proxy.jsonl，重新构建不会覆盖保存的配置。字段/动作元数据打包在父目录的 credential_proxy.jsonl，不混入业务列表。每份代理文件承载一个实例；更多实例使用 proxy-*.jsonl。操作说明见[实际配置手册](../../../../../docs/manuals/CRED-JSONL-PROXY-GIT.md)。
