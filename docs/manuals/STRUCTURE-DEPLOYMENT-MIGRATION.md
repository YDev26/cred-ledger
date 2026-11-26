# 结构迁移后的仓外调用调整

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 文件版号：v1 · 状态：操作说明，未修改本机安装状态 · 读者：运维 / 开发 · 来源：[执行回执](../log/STRUCTURE-EXECUTION-RECEIPT.md)。

本批仓内路径已更新；以下真实 helper、hook、任务、客户端配置与 live 兼容性没有实机验收。操作员在维护窗口核对实际安装值，再按新入口更新；本批没有运行安装器。

| 旧入口或引用 | 新入口 / 兼容方式 | 操作员动作 |
|---|---|---|
| build.bat、build/bin/Debug | scripts/build/build.bat、build/vs/bin/Debug | 重新构建；快捷方式和 exe 引用改为 build/vs；旧缓存保留不清理 |
| scripts/cred-gateway.mjs | src/pipeline/L3_3-Proxy/L4_3_2-Request/gateway/cred-gateway.mjs | 若直接启动 Node，更新参数；包装改用 scripts/setup/run-gateway.ps1 |
| scripts/run-gateway.ps1 | scripts/setup/run-gateway.ps1 | 更新启动快捷方式；核对配置、日志路径，勿在迁移时启动 live |
| scripts/4b-lite/ | scripts/setup/4b-lite/ | 核对已安装任务 action/working directory、AI 快捷方式和 launcher；在 维护者 窗口按原说明重装，不复制旧绝对路径 |
| scripts/cred-git-helper.cmd | scripts/setup/cred-git-helper.cmd | 核对 Git URL scoped helper 配置，改为新包装；包装默认用 build/vs/bin/Debug/cred.exe |
| scripts/cred.py | 已在OPT-04删除 | 旧Python入口已移除；不再安装旧helper，按当前Windows CLI文档人工配置 |
| scripts/git-hooks/pre-commit | scripts/dev/git-hooks/pre-commit | 旧位置保留无逻辑转发壳；也可人工运行新 scripts/dev/install-git-hooks.bat 更新 core.hooksPath |
| scripts/acceptance.ps1 | scripts/checks/acceptance.ps1 | 自动化改用新入口；本轮仅 -BuildDir build/vs -SkipLive |
| docs/README.md | docs/INDEX_1.md | 原 README 仅短跳转；历史命令字面量按回执迁移表解释 |

全部脚本和测试的逐文件去向见回执。没有重新引入根兼容入口。旧 hook 壳只为已安装 core.hooksPath 过渡保留，所有安装引用迁移后可在另次维护中移除。
