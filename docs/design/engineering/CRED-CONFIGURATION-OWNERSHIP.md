# 配置来源与规则归属

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 文件版号：v2 · 状态：当前实现对照 · 来源：配置加载器、写入器及现有回执；核对日期2026-11-26。本文说明配置由谁保存、由谁消费及何时产生副作用；字段和接口详见[统一契约参考](../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)，验证及开放项见 [STATUS](../../log/STATUS.md)。

## 1. 配置分工

| 来源 | 当前消费者与写入规则 |
|---|---|
| `src/pipeline/L2-Common/assets` | 项目维护的资源、模板和声明；构建后由嵌入资源或程序旁 `templates` 加载。权限 `definition.jsonl` 在功能子目录，Proxy／Git 动作定义在 assets 根目录 |
| `--folder`、`--workspace`、初始化向导所选目录 | [GUI 入口](../../../src/pipeline/L0-Pre/L0-Gui.cpp)与 [AppWindow](../../../src/pipeline/L5-Workspace/L5-AppWindow.cpp)装配本次工作区；正常启动先显示首页，显式 `--folder` 可打开指定资料，`--proxy-only` 不进入普通向导 |
| 个人容器的 `creds`、`RunWorkspaces/<feature>` | `creds` 保存凭证；后者保存 `permissions_management`、`credential_proxy`、`git_assistant` 及可选 `ai_workspace`。切换工作区同步切换所属功能的资料来源；也支持直接含契约的已有凭证目录 |
| 当前功能目录的 `folder-contract.jsonl` 与业务 JSONL | 契约声明集合、键、保护规则及显示；记录是实际数据来源。显示默认可补缺失声明，不替代真实数据或放宽秘密／只读约束 |
| `proxy.jsonl`／`proxy-*.jsonl` | 每文件一个实例的修订配置；Node、GUI 和控制脚本读取同一配置。保存不热更新运行实例；运行中的旧配置标记为需重启，登录启动入口按保存值同步 |
| `RunWorkspaces/permissions_management` 或显式授权来源 | GUI 使用当前权限目录；Node 显式 `config.grants` 优先，缺省为其凭证夹下 `permissions`；Broker 使用显式 `--grants`。部署须核对三者指向同一权威来源 |
| `helpers.jsonl`／`helpers-*.jsonl` | Git 配置草稿及修订；预览、实际应用／移除和删除记录分别执行，删除 JSONL 记录不会卸载 helper |
| `%LOCALAPPDATA%/CredLedger/user_config.jsonl` | 个人显示偏好，见第3节；正常加载不改写原文件，明确保存才写入 |
| 同一设置目录的 `onboarding.jsonl` | 唯一向导的完成／跳过／已有工作区选择等状态，不保存另一套凭证、代理或工作区业务参数 |
| `RunWorkspaces/ai_workspace/workspaces.jsonl`、`plans` | 原生开发空间配置修订与选定 `id/rev` 生成的计划；保存草稿、预览计划、应用账号／ACL、启停会话分别执行 |
| 设置目录下 `isolated-launchers` | 开发空间的受保护管理清单与运行资料；[WorkspaceController](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.cpp)通过固定操作查询／控制宿主，不以配置中旧状态代替实际窗口或账号状态 |

`templates/credential-folder.jsonl` 创建空白凭证集合，`templates/demo` 提供虚构演示副本，`templates/workspaces` 初始化配套目录并提供显示默认。模板不能作为个人资料打开；初始化保留已有文件，不是旧工作区升级器。初始化可按已有设备建立空授权分区或向缺失分区复制源中已登记的授权历史，不会据设备存在而签发授权。

## 2. 路径与运行配置

运行配置中的 `folder`、`cred`、`audit`、`grants` 和 Git `repo` 等相对路径绑定所属配置文件的父目录；拒绝依赖隐含当前盘符的 `C:relative` 等部分根路径。路径规范化只整理路径，不证明 ACL、符号链接、远端可用性或授权成立。确切字段见 [Proxy／Git 手册](../../manuals/CRED-JSONL-PROXY-GIT.md)。

| 设置 | 当前规则与边界 |
|---|---|
| 中转监听与生命周期 | 标准新建默认 `127.0.0.1:4011`、`auto_start:false`、`stop_on_app_exit:true`。配置保存与启停分开；登录启动会重新核对 `auto_start`，不会因旧快捷方式仍存在就强行启动 |
| Node 的配置入口 | 必须显式 `--config`，不回退旧固定 JSON 路径；当前只保留 Node gateway，Broker 是独立认证命令入口 |
| Node 的 authority 默认 | `authority_id` 由 `value || "host-a"`，`authority_epoch` 由 `Number(value || 1)` 取得；显式数值 `0` 也变为 `1`。这是当前实现差异，部署需核对实际值，不能据字段存在声称各入口一致 |
| Node 的凭证工具 | 显式 `cred` 路径优先；路径适配器还接受传入的工具路径，否则尝试随包位置或 Node 旁的 `cred`。标准控制入口负责传入当前安装的工具，不能依赖历史源码 Debug 路径 |
| 本机身份 | `current_machine()` 依次取非空 `~/.config/cred/machine`、`CRED_MACHINE`、`COMPUTERNAME`、`unknown`，转为小写；用于本机约束，不会代替显式设备 ID 或授权 |
| 密钥与审计默认目录 | `CRED_KEYS_DIR` → `~/.keys`；审计目录为 `CRED_AUDIT_DIR` → 非空 `~/.config/cred/audit-dir` → 密钥目录。显式中转 `audit` 按自身配置解析，诊断日志与授权审计分开 |

[Platform](../../../src/pipeline/L2-Common/L2_2-Platform.cpp)维护通用路径和本机来源；[GatewayConfig](../../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayConfig.mjs)维护 Node 的配置回放及路径适配。不要通过修改机器别名、删除约束或增加第二授权来源来修复拒绝结果。

## 3. 各类写入的边界

- **普通记录与配置修订：**所属 writer 在锁内重读并校验修订；界面草稿和只读投影不是持久化真相。Proxy／Git 配置启用严格修订；不能把它们的规则当成所有普通集合加载器的规则。
- **授权事件：**issue/revoke 保持不可变事件链，目录 writer 先锁 store，再核对目标分区尾事件。读取目录是逐文件聚合，不是跨文件原子快照。dry run 不提交正式事件，但可能写锁文件与临时候选；纯只读核对使用 `grant-list`／`grant-check`。
- **个人偏好：**[UserConfig](../../../src/pipeline/L3_5-Preferences/L4_5_1-UserConfig.cpp)只接受 `workspace.navigation_width`（整数180–360，默认240）与 `permissions.show_concepts`（布尔，默认true）。坏文件可在会话中显示默认值，但保留失败状态；只有明确修复才覆盖。保存会两次比较已读字节再替换文件，比较与替换间仍有窗口，不宣称原子 CAS。
- **开发空间：**[WorkspaceModule](../../../src/pipeline/L3_6-Isolation/L4_6_1-WorkspaceModule.cpp)保存配置和生成计划；应用绑定选定记录的 `id/rev`。已应用配置的运行字段只读，窗口／账号分别查询和控制。账号秘密由 `desktop-account` 记录管理；配置页及回执不应保存或输出明文密码。详见[桌面规范](CRED-AI-DESKTOP-PROVISIONING.md#9-原生配置模块与双开关2026-11-25)。

## 4. 历史与尚存差异

当前配置使用 `folder-contract.jsonl` 和修订 JSONL。旧 Native 后端、固定 `D:\secure` JSON 默认路径、程序旁可写 `workspaces`、`ui-contract.jsonl` 及旧 ledger 根目录发现逻辑不再作为现行配置入口。

历史设计与验证保留在 [OPT-04 回执](../../log/OPT-04-EXECUTION-RECEIPT.md)（尤其§19–§23）及 [OPT-01 状态](../../log/STATUS.md)的对应历史记录。本文不重写其时间、配置示例或当时结论，也不要求恢复旧兼容行为。

Node `model_service_id` 引用路由与 C++ 普通路由保存校验仍未完全对等；authority 默认转换、各入口校验范围和读快照也有差异。具体限制见[统一契约参考](../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)，修改模板或通过导航检查不能算作解决这些差异。真实安装、账号／ACL、客户端与 provider 的验证结论以 STATUS 对应版本记录为准。
