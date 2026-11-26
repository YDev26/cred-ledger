# scripts/setup 导航

> 文件版号：v1 · 状态：当前导航 · 读者：人 / AI · 来源：本目录实际文件；职责依据为结构执行计划。

客户端安装、启动和配置包装；apply-ai-plan 是 grant 执行命令包装，默认 dry-run，--apply 写数据。4b-lite 涉及账号/任务，不自动执行。

当前入口不再预填开发者盘符、账号或客户端home。configure-codex/opencode需明确目标、模型及代理JSONL/路由（或明确连接参数），连接信息复用生产读取器；broker-http需明确Folder/Cred，apply-ai-plan需明确cred、authority-id和revoked-by-id。源码run-gateway使用空cred配置时须传-CredPath；成品包直接使用相邻cred.exe。4b-lite是已部署4010的历史专用脚本，仍含本机参数，不属于可移植安装入口；本轮不改其真实部署。

| 直接子项 | 内容 / 下一跳 |
|---|---|
| [4b-lite/](4b-lite/INDEX_3.md) | AI 会话和网关任务包装；安装器涉及真实账户/计划任务，本批只改路径、跑临时合成测试。 |
| [apply-ai-plan.mjs](apply-ai-plan.mjs) | apply-ai-plan.mjs |
| [broker-http.ps1](broker-http.ps1) | broker-http.ps1 |
| [configure-codex.ps1](configure-codex.ps1) | configure-codex.ps1 |
| [configure-opencode.mjs](configure-opencode.mjs) | configure-opencode.mjs |
| [proxy-connection.mjs](proxy-connection.mjs) | 复用代理 JSONL 读取器，为客户端配置生成连接信息 |
| [project-fleet-public.ps1](project-fleet-public.ps1) | project-fleet-public.ps1 |
| [run-codex-bridge.ps1](run-codex-bridge.ps1) | run-codex-bridge.ps1 |
| [run-gateway.ps1](run-gateway.ps1) | CLI薄入口；与GUI共用按所选JSONL管理独立代理进程的生产模块 |
| [write-opencode-config.ps1](write-opencode-config.ps1) | write-opencode-config.ps1 |
