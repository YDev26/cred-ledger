# CredLedger 开发导航

[English](../README.md) | [简体中文](README.zh-CN.md)

> **早期测试阶段，当前版本不建议用于生产部署。** 稳定性、可靠性和面向人的交互仍需优化；个人体验建议直接交由 AI 助手完成配置与操作。

CredLedger 是 Windows 原生凭证管理工具，提供凭证记录、权限管理、本地 API 中转和 Git 配置。四项功能共用列表、详情与编辑器；数据使用 JSONL，每行一个 JSON 对象，集合及字段由 `folder-contract.jsonl` 声明。界面基于 C++17 / Win32，中转使用 Node。

本页供开发者与编码助手了解背景、选择任务路线。各文档分工如下，语言不决定权威：

| 文档 | 职责 |
|---|---|
| 英文 [README](../README.md) | 产品展示、截图、演示与使用者上手 |
| [AGENTS](../AGENTS.md) | 开发与协作约定 |
| 本页 | 项目背景与开发导航 |
| 任务对应的设计与契约 | 具体功能、数据和接口行为，以其适用范围为准 |
| [STATUS](log/STATUS.md)／[执行回执](log/STRUCTURE-EXECUTION-RECEIPT.md) | 当前验证与待办／历史证据；历史通过结论仅适用于当时验证的版本与范围 |

## 项目边界

- 稳定 ID 关联记录，昵称供人识别。记录编辑与逻辑删除保留修订；字段可编辑不代表获得业务权限。
- GUI 与 CLI 复用生产模块。保存配置、签发授权、启停中转和应用 Git 设置分别执行。
- 本地中转通过配置的路由使用凭证；完整授权检查取决于路由设置。界面掩码不等于文件加密，项目不是加密保险库。
- 首页已接入可选开发空间：配置、预览、账号与 ACL 应用、客户端启动。代码实现、机器部署和当前版本实机验证分别记录。

## 开始开发

阅读顺序：**AGENTS → 本页 → STATUS 当前条目 → 任务相关索引与契约 → 实现、调用方和必要测试**。按下表选路线；各级索引列直接子项，专用文档维护细节。

| 工作 | 入口 |
|---|---|
| 理解产品与当前设计 | [项目总览](manuals/CRED-PROJECT-OVERVIEW.md)、[设计入口](design/CRED-CONFIRMED-DESIGN.md) |
| 修改 JSONL、字段、集合或接口 | [统一契约](manuals/CRED-JSONL-CONTRACT-REFERENCE.md) → [目录与实体关系](design/data/CRED-FOLDER-CONTRACT-DESIGN.md) |
| 授权签发、撤销、校验与 CAS | [权限契约](manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md) |
| 中转、Git 与客户端接入 | [Proxy／Git 配置](manuals/CRED-JSONL-PROXY-GIT.md)、[程序接入](manuals/CRED-AI-INTEGRATION.md) |
| 界面与共享编辑器 | [工作区设计](design/ui/CRED-JSONL-WORKSPACE-DESIGN.md) → [源码地图](../src/INDEX_1.md) |
| 独立账号与开发空间 | [桌面配置规范](design/engineering/CRED-AI-DESKTOP-PROVISIONING.md)、[CC 实机接续](manuals/CRED-AI-WORKSPACE-CC-HANDOFF.md) |
| 构建、运行与验证 | [开发手册](manuals/CRED-DEV-MANUAL.md)、[测试地图](../tests/INDEX_1.md)、[检查工具](../scripts/checks/INDEX_2.md) |
| 分发、部署与恢复 | [Windows 分发](manuals/CRED-WINDOWS-DISTRIBUTION.md)、[运维手册](manuals/CRED-ADMIN-MANUAL.md)、[仓外调用迁移](manuals/STRUCTURE-DEPLOYMENT-MIGRATION.md) |
| 独立仓库与发行准备 | [发行准备清单](manuals/CRED-RELEASE-PREPARATION.md) |
| 函数与复用维护 | [功能对照](design/engineering/CRED-FUNCTION-REUSE-MAP.md)、[逐函数说明](design/engineering/CRED-FUNCTION-AUDIT.md)、[完整索引](../Index_1-All.md) |
| 复用设计与实施 | [集中讨论](design/engineering/CRED-REUSE-DESIGN-DISCUSSION.md)、[实施规格](design/engineering/CRED-REUSE-EXECUTION-SPEC.md)、[阶段记录](design/engineering/CRED-REUSE-IMPLEMENTATION.json) |
| 文档与共同审阅 | [文档地图](INDEX_1.md)、[学习路线](guide/learning.md)、[HTML 教程](guide/index.html) |

源码位于 `src/pipeline`：L0 入口、L1 规则、L2 共享能力、L3 功能及 L4 阶段、L5 窗口装配；第三方代码保留在 `src/vendor`。查看真实调用关系后再调整职责，不为层号增加空模块。

## 构建与示例

需要 Windows 10/11、VS2022 C++ 工具、Windows SDK、CMake 3.21+ 和 Node 20+。在仓库根目录运行：

```powershell
cmake --preset vs2022-x64
cmake --build --preset debug --parallel
```

输出在 `build/vs/bin/Debug`。安装包用户从公开仓库的GitHub Releases获取安装器或便携ZIP，无需开发工具链；尚无发行附件时可从源码构建。打包与版本核对见[分发说明](manuals/CRED-WINDOWS-DISTRIBUTION.md)，内部构建进度见STATUS。

首页可创建工作区、打开已有目录或体验虚构示例。示例会建立独立可编辑副本；源码样例见 [examples/creds-demo](../examples/creds-demo/README.md)。不要在样例或仓库中写入真实凭证，不要将随包 `templates` 当个人工作区。

## 维护与审阅

英文标识符、路径和协议键保持原样；说明与新增代码注释使用中文，解释职责、输入输出、生命周期、失败和副作用。注释、契约与调用者应一致。

Markdown 是可编辑正文，HTML 是派生阅读页；变更后按 AGENTS 重新生成并检查漂移。测试、工具和构建由编码助手验证；人工阅读范围、工时口径及审阅状态见 [学习路线](guide/learning.md)。验证结果、未验证项与历史证据按上述文档分工记录。

项目采用 [Apache License 2.0](LICENSE-2.0.txt)；第三方组件保留各自许可证。
