# scripts/4b-lite 导航

> 文件版号：v1 · 状态：原位登记，未运行 · 读者：维护者 / 操作员 · 来源：本目录实际文件及 HTTP-F1 计划第 7 节。

其他会话新增的原路径工具，可能依赖 PSScriptRoot 并操作账号/凭证；本批只登记，不执行、不迁移。与 [setup/4b-lite](../setup/4b-lite/INDEX_3.md) 的既有账号隔离/任务工具分开；后续迁移需核实调用引用。

| 直接子项 | 职责 |
|---|---|
| [Configure-AiGitea.ps1](Configure-AiGitea.ps1) | AI Gitea 配置工具；其他会话交付，事实以原脚本为准，本批未运行 |
| [Restore-PlayerGiteaCredential.ps1](Restore-PlayerGiteaCredential.ps1) | 按显式参数恢复选定 Gitea 凭据；保留历史文件名，不预置个人目标，本批未运行 |
