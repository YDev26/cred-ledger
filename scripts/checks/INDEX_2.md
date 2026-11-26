# scripts/checks 导航

> 文件版号：v1 · 状态：当前导航 · 读者：人 / AI · 来源：本目录实际文件；职责依据为结构执行计划。

只读结构检查与验收工具；acceptance 显式 -SkipLive。player/ACL 等入口有实际环境依赖，本批不运行 live。

| 直接子项 | 内容 / 下一跳 |
|---|---|
| [fleet-public-contract.mjs](fleet-public-contract.mjs) | 共用严格 JSON/投影/来源/摘要/时间模块；固定脱敏诊断 |
| [acceptance.ps1](acceptance.ps1) | 合成验收用-SkipLive；CTest可另行分上下文执行，-SkipCTest明确记SKIP，不能代替测试证据 |
| [player-acceptance.ps1](player-acceptance.ps1) | player-acceptance.ps1 |
| [structure-check.mjs](structure-check.mjs) | structure-check.mjs |
| [function-map-check.mjs](function-map-check.mjs) | 从磁盘核对功能清单全覆盖、唯一归属、规范／验证引用；不等同功能验收 |
| [verify-fleet-public.ps1](verify-fleet-public.ps1) | verify-fleet-public.ps1 |
| [verify-keys-acl.ps1](verify-keys-acl.ps1) | verify-keys-acl.ps1 |
| [verify-repo-no-live-creds.ps1](verify-repo-no-live-creds.ps1) | verify-repo-no-live-creds.ps1 |

| [structure-registry.json](structure-registry.json) | 自有目录、生成目录与可选外部引用的检查口径 |

## 检查口径

structure-check.mjs 只读检查实际根预算、structure-registry.json 登记目录、逐层索引和本层清单、Markdown 本地链接/锚点/引用定义、设计来源/状态/版号、生成页漂移。源码根包含 src/tests/docs/examples/scripts；src/vendor 内部沿用上游导航，examples/creds-demo 使用已有 README。build 是本机生成根，不扫描其缓存和临时验收材料；已有 __pycache__ 单独报告。额外根项报错并提示保留/解释，不自动删除。DevelopmentExample 为可选外部文献，报告可用性而不作为运行依赖；历史命令字面量由回执映射解释，可点击的历史链接仍检查。没有行数或思想配额。

生成器摘要覆盖 Markdown 来源、生成器、外置模板与实际产品源码统计；--check 不改写。反例运行 node tests/integration/structure_checks_tests.mjs，逐项断言 exit=1 与对应规则，全部只在系统临时虚构目录操作。

OPT-04 扩展 native-application-boundaries.mjs：逐文件 include 登记、Broker 私有可信入口、无平台代理状态模型与 34 个临时反例；另拒绝重引入旧 Native 转发文件；不泛准整个 application 或 Windows API。

| [application-boundaries.mjs](application-boundaries.mjs) | 当前 Grant/Git/Broker 用例与纯代理状态模型的 include/I/O 边界；不再保留旧 Native 名称清单 |
