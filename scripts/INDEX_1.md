# scripts 导航

> 文件版号：v1 · 状态：当前导航 · 读者：人 / AI · 来源：本目录实际文件；职责依据为结构执行计划。

工具按操作目的分流。setup/migrate 工具可能写本机配置或数据，阅读接口后运行；本批仅合成验证。

| 直接子项 | 内容 / 下一跳 |
|---|---|
| [4b-lite/](4b-lite/INDEX_2.md) | 其他会话新增的原路径账号/凭证工具，未运行；与 setup/4b-lite 区分，原位保留以保护 PSScriptRoot/外部引用。 |
| [build/](build/INDEX_2.md) | 构建包装与 CMake 辅助；统一共享 presets 与 build/vs 输出。 |
| [checks/](checks/INDEX_2.md) | 只读结构检查与验收工具；acceptance 显式 -SkipLive。player/ACL 等入口有实际环境依赖，本批不运行 live。 |
| [dev/](dev/INDEX_2.md) | 图标、demo、hook 与离线页生成辅助。生成页来源保持在 Markdown；--check 只检查漂移。 |
| [git-hooks/](git-hooks/INDEX_2.md) | 旧 hooksPath 的薄兼容入口；唯一实现位于 dev/git-hooks。 |
| [migrate/](migrate/INDEX_2.md) | 数据迁移与字段修正；先临时副本预检，不触碰 live。 |
| [setup/](setup/INDEX_2.md) | 客户端安装、启动和配置包装；apply-ai-plan 是 grant 执行命令包装，默认 dry-run，--apply 写数据。4b-lite 涉及账号/任务，不自动执行。 |

本机可能存在 __pycache__ 字节码缓存；检查器单独报告，克隆无需复制，未删除现有缓存。
