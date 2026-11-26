# JSONL 与程序接口契约参考

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 核对日期：2026-11-26。读者：凭证夹维护者、接口调用者、开发者。本文负责查阅路线、跨功能输入和扩展操作；详细字段语义由下表的专用文档维护。当前验证及未完成项见 [STATUS](../log/STATUS.md)，历史命令不能直接当作当前接口。

## 1. 先选契约和消费者

AI 阅读顺序由根 [AGENTS](../../AGENTS.md) 和[中文入口](../README.zh-CN.md)规定。只查格式时从本表进入；改实现时继续由[源码索引](../../src/INDEX_1.md)进入所属分支及调用方。下面的源码／测试链接用于定位，不要求一次读完。

| 对象 | 规范及实际模板 | 程序需要的信息／执行入口 |
|---|---|---|
| 凭证目录与集合 | [目录契约设计](../design/data/CRED-FOLDER-CONTRACT-DESIGN.md)、[完整示例契约](../../examples/creds-demo/folder-contract.jsonl) | 目录、集合声明、稳定键、实体与引用；GUI 选夹、CLI `list`／`folder-check`，写入走共享 writer |
| 权限事件 | [设备授权规范](CRED-JSONL-PERMISSIONS-DIRECTORY-1.md)、[权限元数据](../../src/pipeline/L2-Common/assets/permissions_management/folder-contract.jsonl) | 权威目录、authority、主体／run、执行设备、凭证、动作／约束、时间、目标分区 CAS；`grant-list/check/issue/revoke` |
| 代理配置 | [Proxy／Git 手册](CRED-JSONL-PROXY-GIT.md)、[代理契约](../../src/pipeline/L2-Common/assets/credential_proxy/folder-contract.jsonl) | 选定配置文件、监听地址、凭证来源、路由、授权目录和 `cred.exe`；GUI 或 `run-gateway.ps1` 控制实例 |
| Git 配置 | [Proxy／Git 手册](CRED-JSONL-PROXY-GIT.md)、[Git 契约](../../src/pipeline/L2-Common/assets/git_assistant/folder-contract.jsonl) | 原文件／id、设备、凭证夹／key、URL、作用域／仓库；GUI 预览／应用／移除，CLI `folder-git-config` |
| AI 开发空间 | [桌面配置 §9](../design/engineering/CRED-AI-DESKTOP-PROVISIONING.md#9-原生配置模块与双开关2026-11-25) | `ai-workspace` 配置集合、严格修订；程序内创建／预览／应用，引用准备 CLI 与 protocol 2 固定操作；秘密仍由 `desktop-account` 管理 |
| HTTP 调用 | [AI 接入](CRED-AI-INTEGRATION.md)、本文 §4 | 本地 base URL、placeholder、配置允许的方法／路径／模型；不是任意 URL 转发接口 |
| Broker 调用 | [Broker v0](../design/access/CRED-BROKER-v0.md)、[HTTP RPC](../design/access/CRED-BROKER-HTTP-RPC.md) | 命名管道、已签名请求、请求主体／run／设备／资源／动作／operation 及 input；`broker-sign`／`broker-call` |
| 公开文件投影 | [fleet-public v0](../design/access/CRED-FLEET-PUBLIC-CONTRACT.md) | 固定 schema、外层 manifest、显式摘要和 freshness 策略；不是授权或 REST API |

`folder-contract.jsonl` 是集合／字段声明；同目录其他 JSONL 是业务记录；打包的工作区 definition 是控件／动作元数据。三者均不是远程 API 文档，也不会因为加了字段就自动产生可执行功能。四功能共用显示与编辑能力，各自保留业务校验。

当前向导把个人数据放在所选容器的 `creds` 和 `RunWorkspaces/<feature>`。程序旁 `templates` 用于创建空白资料、复制虚构演示及提供展示默认，不是个人资料目录，也不会自动升级已有契约。路径选择和各配置消费者见[配置归属](../design/engineering/CRED-CONFIGURATION-OWNERSHIP.md)。

## 2. 文件格式、版本与修订

新文件使用 UTF-8 无 BOM、每个非空物理行一个 JSON 对象，以换行结束；允许数组／嵌套对象作为对象内的值，不把整个文件包成 JSON 数组。保留 boolean／number／null 的实际类型；不写注释、尾逗号或重复成员名。C++ 通用读取器会接受首行 BOM 和跳过空行，这不构成所有入口都接受相同输入的承诺。

| 层次 | 版本／身份 | 必须区别的规则 |
|---|---|---|
| 目录契约行 | `v:1, kind:"folder-contract"` | 必填 `file,label,identity,key_fields`；不是修订日志。契约文件至少一条声明；注册的业务文件可以为空 |
| 普通凭证／资料行 | `v:3, entity:<集合实体>` | 当前示例要求 `id,v,entity,state`；使用稳定 ID 和已有字段引用。`rev/op/created_ts/updated_ts/origin` 由 writer 管理 |
| Proxy／Git 配置行 | `v:3`，键为 `id` | `strict_revisions:true`：首条 `rev:1,op:create`；随后同键 rev 连续，正常 update/delete，删除后 restore；`updated_ts` 非空。Proxy 一文件一实例；Git 可多 ID |
| grant 事件 | `schema_version:1` | issue/revoke、event_id 与 grant id、prev_event_id、不可变字段及分区事件链；不使用普通记录 `op:create` 或恢复操作 |
| 开发空间配置 | `v:3,entity:"ai-workspace"` | `workspaces.jsonl` 使用严格修订；保存配置、预览计划、应用账号／ACL 与会话启停是不同操作 |
| UI definition | 自身 v1 契约 | 与 folder-contract v1、数据 v3 分开；资源格式详见[开发手册](CRED-DEV-MANUAL.md)及 [WorkspaceContract](../../src/pipeline/L2-Common/L2_3-WorkspaceContract.cpp) |

`identity` 表示集合的实体／标识语义：普通凭证如 `credential`／`app`；代理／Git 配置的声明是 `identity:"id"`，不能据此给它们补 `entity:"credential"`。`file` 是直接子文件名或现有加载器支持的单个 `*` 模式，不是任意路径／递归 glob。不要注册契约自身、用路径穿越或符号链接绕过目录边界。具体文件声明要对应实际文件；模式可匹配零个文件。

| 声明项 | 作用／边界 |
|---|---|
| `row_version`、`strict_revisions` | 数据版本默认 3，严格修订默认 false；不能把 Proxy／Git 的严格规则称为所有普通集合加载器的规则 |
| `key_fields` | 非空、无重复的字段名数组；同实体 ID 跨集合唯一，昵称 `name` 不作关联键 |
| `defaults`、`required_fields` | 默认新建草稿及保存必填；默认值不回填旧记录。必填不替代运行校验；0／false 不算缺值 |
| `secret_fields`、`hidden_fields`、`readonly_fields` | 分别控制脱敏、隐藏和编辑；secret 与 readonly 不相交。新增秘密字段须先声明；掩码不是加密 |
| `auth` | 既有 host／username／secret／SSH key 字段映射，不是自定义协议执行器 |
| `ui`、`field_labels` | 列、分组、类型视图、引用、摘要、编号字段等；完整选项见[目录设计](../design/data/CRED-FOLDER-CONTRACT-DESIGN.md)和[共享工作区设计](../design/ui/CRED-JSONL-WORKSPACE-DESIGN.md)。派生显示不作为另一份可写数据 |

普通读取器历史投影按 rev、updated_ts、行号选当前记录，不等价于完整 schema 验证；不能依赖宽松加载把缺失版本、错误实体或坏历史视为合法。不同入口对重复 JSON 成员和未知字段的拒绝能力也不同；grant 明确拒绝未知事件／约束字段，普通资料允许自定义字段。没有一份覆盖全部 JSONL 的统一 JSON Schema/OpenAPI 文件；`folder-check --strict` 的 strict 指警告也失败，不会开启全字段 schema 校验。发现这些差异需按具体消费者测试，不能只改模板宣称全部入口已统一。

## 3. 四核心功能要准备什么

### 凭证与引用

先读实际凭证夹契约，再按其中 `file` 查数据，不假定仍叫 `credentials.jsonl`／`services.jsonl`。当前示例是十五集合，文件、实体及关系清单由[目录设计](../design/data/CRED-FOLDER-CONTRACT-DESIGN.md)统一维护。两类 L0 均为 credential，五类账号均为 app；增加同类集合通常不需要新实体或新 UI 分支。

机器使用稳定 ID：凭证的 `service_id` 指服务，`app_id` 可指所属账号，账号的 `credential_id` 表示选用共享凭证；服务／设备／人员／AI 及 binding 各有独立引用。账号专用密码为 `secret-1` 等；独立密钥放 credential，秘密文件可在仓外。位置是 `credential_id + device_id` 的关系，不复制秘密，不授予权限。`auth` 或 UI 的展示投影不能替换运行时保留的 service_id 等机器字段。

写 credential 至少准备 `folder,id,service-id` 及 `secret-file`／`secret-stdin` 二选一；秘密不放 argv。写 service 准备完整候选对象 JSON 文件；写 placement 准备现存 credential/device 的 ID。先 dry run，再由已获授权的调用者执行 `--apply`，修改时传已读 `--expected-rev`；不覆盖历史、重用 ID 改对象或重置 rev。

### 权限

准备单一权威 grants 目录或明确文件，以及 issue 的 authority、epoch、唯一事件／grant ID、主体、AI run、执行设备、credential 资源、动作／约束、签发人、原因及 UTC 时间。精确必填／nullable／可选字段、动作词表由[设备授权规范 §2](CRED-JSONL-PERMISSIONS-DIRECTORY-1.md#2-事件字段和授权语义)维护。

目录按原 `execution_node_id` 的 UTF-8 hex 分区；人工空设备不匹配任意设备，AI 不得空设备。`grant-list` 先验证整个目录，再从匹配分区取 `tail_event_id`；空分区用 `--expect-empty`，否则用 `--expected-event-id`。签发／撤销默认 dry run，`--apply` 才提交正式事件；没有授权续期／修改的通用 JSONL 编辑 API，续期是新 grant。Node、Broker、GUI 必须配置到同一权威来源，不能各读不同目录再声称授权一致。

这里的 dry run 表示不提交正式授权文件；授权 writer 仍获取文件锁并验证临时候选，可能产生目录和锁文件。需要纯只读核对时使用 `grant-list`／`grant-check`。工作区初始化可按现有设备建立空分区或从源凭证夹复制已登记的授权历史到缺失目标文件，不等于签发新授权或完成旧数据迁移。

### Proxy

配置文件包含 `id,listen,folder,routes` 及修订字段。listen 使用 `127.0.0.1:1..65535`；新建默认 4011。可选 `cred,audit,grants,authority_id,authority_epoch,auto_start,stop_on_app_exit`。auto_start 默认 false、stop_on_app_exit 默认 true，必须为布尔值。folder／cred／audit／grants 相对所属 JSONL 的父目录解析；空 grants 的 Node 默认是凭证夹下 permissions，不能假定等于 GUI 所选授权目录。运行控制及登录启动副作用详见[Proxy 手册](CRED-JSONL-PROXY-GIT.md)。

| 路由字段 | 调用含义 |
|---|---|
| `prefix,placeholder,service_id,credential_id` | 普通路由必备；prefix 唯一，客户端使用本地前缀和 placeholder，真实秘密由管理端读取 |
| `mode` | direct 或 proxy；proxy 要求 upstream，使用 upstream_placeholder 对接上游桥接。HTTP 方法／路径仍受 service API 配置限制 |
| `enforce_auth:true` | 还要 subject_id、binding_id、run_id、node；检查 active 身份／设备、binding 的资源／operation／模型／期限／placement，以及 grant；不是只校验 placeholder |
| `allowed_models` | 可选模型限制，仍受 binding/grant 收窄，不覆盖上游实际支持情况 |
| `model_service_id` | Node 的引用路由要求 direct、enforce_auth=true，禁止同时带 service_id/credential_id；解析 model-service 的 credential_id、api_base_url、model_id、request_profile=json-model。当前 C++ 专用保存校验仍要求普通路由两 ID，不能宣称两入口已完全对等；GUI 三步选择模型服务时仍保存解析出的普通路由引用 |

资料目录中的 model-service 并不自动变成运行路由。绑定 `model_id` 是模型服务记录 ID，HTTP body 的 `model` 和目录 `model-service.model_id` 才是实际模型名。绑定需有 `http.request`、合适资源范围及有效期限；`placed` 还需本设备有效位置；存在非空`resource_ids`时取位置集合与该名单的交集，空或缺省名单不额外收窄，坏类型及坏项拒绝。身份设备和能力上限必须显式、有效且非空，不能把缺失或损坏列表当作不限制。原有非强制授权 route 的存在不代表可用它代替受控 AI 路由；示例扩展不关闭 enforce_auth。

C++ 保存校验与 Node 启动校验仍有差异：C++ 要求合法 loopback `listen`、唯一 prefix 及布尔 `enforce_auth`；直接运行 Node 的校验不等价。Node 的 `authority_id` 缺省为 `host-a`，`authority_epoch` 以 `Number(value || 1)` 取得，因此 `0` 也会落到 `1`。部署须显式核对实际 authority/epoch，不能把 JSON 中有字段等同于消费方已采用同一值。

### Git

helpers.jsonl／helpers-*.jsonl 保存 `id,folder,key,url,global,repo` 及修订字段，可选字符串 device_id。global 为布尔：true 是当前 Windows 用户全局，false 是单仓库且需要 repo；folder/repo 相对配置文件解析。key 指 credential ID，不是秘密值。配置可保存空草稿，应用需要可用凭证及有效目标；有 device_id 时仅匹配本机身份才执行，不提供远程执行。

保存 JSONL、应用 Git 设置、移除已安装 helper 是三件事。GUI 按原文件/id 载入，CLI `folder-git-config` 直接接收 folder/key/url/scope/repo，不接受 `--config helpers.jsonl`。预览不写 Git；`--apply`／移除有外部副作用，迁移设备后需重新预览。删除配置不会卸载 helper，移除建议保留明确 HTTP(S) URL，不依赖凭证仍存在。

## 4. HTTP 与 CLI 怎么调用

HTTP 是已配置的本地路由，不是管理 CRUD API。创建 credential、service、授权和路由使用上述管理入口；客户端拿到的最少信息是 base URL（含 route prefix 和所需 API 路径）、placeholder、模型名、请求体格式和流式能力。原生后端已删除，当前使用 Node。

服务的 `network.endpoints[]` 定义带 id 的 HTTPS URL，`api.endpoint_id` 选中它；`api.auth` 定义 bearer/header/query/basic/none 及相应 header/scheme/query_param。方法白名单、最终路径白名单必备；路径含 endpoint 的 base path。bearer认证缺省scheme为`Bearer`，显式空字符串仍表示裸值；建议配置明确写出需要的scheme。默认 caps 为请求 256 KiB、响应 4 MiB、超时 120s；Node累计响应按服务max_response_bytes执行（缺省4 MiB、最高16 MiB），grant子进程等待上限10秒；其他执行上限仍按入口核对。请求头不能自选 Host／Authorization 绕过注入规则。精确 RPC 字段、拒绝及流式协议见 [HTTP RPC](../design/access/CRED-BROKER-HTTP-RPC.md)；早期 [service.api 说明](../design/access/CRED-SERVICE-API-CONFIG.md)保留历史背景。

请求形态示例：`POST http://127.0.0.1:4011/cred/demo/v1/chat/completions`，header `Authorization: Bearer synthetic-placeholder`、`Content-Type: application/json`，body `{"model":"synthetic-model","messages":[]}`。只有 route prefix、endpoint base path、方法／路径、模型与授权都匹配才可能执行。此处是格式示例，不含可启动的完整服务／授权，也没有实际发请求；可复现的成功／401／403 合成场景见[接入手册](CRED-AI-INTEGRATION.md)。

以下均从仓根运行；使用现有 Debug 构建（构建步骤见 [AGENTS](../../AGENTS.md)），不读取真实凭证：

```powershell
.\build\vs\bin\Debug\cred.exe --help
.\build\vs\bin\Debug\cred.exe list --folder examples/creds-demo --file L0_2-ServiceKeys.jsonl --json
.\build\vs\bin\Debug\cred.exe folder-check --folder examples/creds-demo --strict --json
```

| 调用 | 必填输入／结果及副作用 |
|---|---|
| `list` | folder，可选 file／filter／kind；默认汇总 credential 集合，输出字符串字段投影，secret 掩码、hidden 省略；不是可回写原始记录 |
| `folder-check` | folder；JSON `ok,errors,warnings,issues[]`，issue 含 severity/file/id/message；只读，错误或 strict 下有警告 exit1，usage exit2；加载失败可只有 stderr |
| `credential-upsert`／`service-upsert` | 上述候选输入，可选 expected-rev；结果含 ok/applied/code/id/action/rev 等，不含 secret。默认预览，apply 写修订／备份／审计；usage exit2，业务失败通常 exit1 |
| `placement-upsert` | folder/credential-id/device-id；默认跳过已有位置，用 update 类选项明确修改；CAS exit15、锁忙 exit17，不能套用 grant 的退出码 |
| `grant-list`／`grant-check` | 权威来源／请求维度；list 输出 items 和 partitions；check 输出 allow/code/exit_code 及可用 ID，允许 0、default_deny 11、撤销 12、约束拒绝 13 等，以专用文档为准；都不签发权限 |
| `grant-issue`／`grant-revoke` | issue JSON 或撤销参数、目标分区 CAS；默认 dry run，apply 写事件；成功／允许与实际应用分开判断 |
| `folder-git-config` | folder、key（移除可不用）、scope global 或 repo+repo；预览计划后显式 apply，URL 专属配置，协议详细见[用户手册](CRED-USER-MANUAL.md) |
| `broker-sign`／`broker-call` | folder+request，pipe+signed request；读取认证材料／访问管道，输出由操作决定；不是任意 shell，详见 Broker 规范 |
| `ai-plan` | folder，可选 out；生成授权候选文件，默认 build/ai-plan.jsonl，有文件写入，不签发 grant，不能归为纯只读检查 |

先读 stdout JSON（如有），同时保留 stderr 和进程 exit code；不是所有错误都有 JSON，也不存在跨 CLI／HTTP／Broker 统一错误 envelope。Broker stream 成功必须收到 `end`；`error` 保留其失败退出码。终态之前断管／零字节读取返回退出码 2（“broker 流缺少终态帧”），部分正文不能当作成功，也不能据此自动重放请求。实现入口见 [BrokerCli](../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerCli.h)。HTTP 还需检查实际 status；静态 check、dry run 和接口返回 allow 均不代表真实 provider／Git／ACL 已验收。

## 5. 怎样增加字段、集合或执行能力

增加普通资料字段：确认公开／秘密及 JSON 类型，修改当前目录契约的 label、分组、required/secret/readonly 等；引用存稳定 ID 并声明目标。保留既有记录未知字段，不重写历史。不增加消费者时它只是资料；需要运行时读取必须另改对应共享业务模块及其调用方。

增加同实体集合：在离线副本增加安全英文文件名和同实体契约，实际创建空 JSONL 或合法首条记录；不要复制页面或创建同实体重复 ID。以下最小教学目录演示自定义 app 分类，不包含凭证、授权或网络请求；不是替代十五集合的生产模板。固定目录已存在即停止，避免重复运行覆盖材料。

```powershell
$demoFolder = Join-Path (Get-Location) 'build/contract-doc-demo'
if (Test-Path -LiteralPath $demoFolder) { throw 'demo_target_exists' }
New-Item -ItemType Directory -Path $demoFolder -ErrorAction Stop | Out-Null
$demoEncoding = [System.Text.UTF8Encoding]::new($false)
$demoContract = '{"v":1,"kind":"folder-contract","file":"L1_6-ResearchAccounts.jsonl","label":"研究账号 / Research accounts","identity":"app","key_fields":["id"],"required_fields":["id","v","entity","state"],"defaults":{"v":3,"entity":"app","state":"draft"},"ui":{"columns":["name","id","state"]}}'
$demoRow = '{"v":3,"entity":"app","id":"synthetic-research-1","name":"Research-1","state":"draft","rev":1,"op":"create","origin":"synthetic","created_ts":"2026-11-24T00:00:00Z","updated_ts":"2026-11-24T00:00:00Z"}'
[System.IO.File]::WriteAllText((Join-Path $demoFolder 'folder-contract.jsonl'), $demoContract + "`n", $demoEncoding)
[System.IO.File]::WriteAllText((Join-Path $demoFolder 'L1_6-ResearchAccounts.jsonl'), $demoRow + "`n", $demoEncoding)
.\build\vs\bin\Debug\cred.exe folder-check --folder $demoFolder --strict --json
.\build\vs\bin\Debug\cred.exe list --folder $demoFolder --file L1_6-ResearchAccounts.jsonl --json
```

预期检查 exit0，errors/warnings 均为 0；list 含该记录的 id/name 等字段。这是可复现示例，不是本次运行回执；实际结果须记录命令与退出码。GUI 可用 `CredLedger.exe --folder <demoFolder>` 打开实际路径，CLI 通过不代替 GUI 验证。历史文件只用 append writer 更新；教学脚本仅首次创建隔离目录。

增加真正的行为／API：先明确调用者、必填输入、输出／错误、权限／revision／审计、副作用和取消／失败边界，检查现有 consumer 是否支持；在所属 L3/L4 共享模块实现，再接需要的 GUI/CLI/Node 入口。新增字段不会自动注册 Broker operation／HTTP endpoint。更新专用规范、调用示例、直接父索引及相关合成测试；用已有拒绝／CAS／秘密脱敏场景验证，禁止为了测试通过放宽授权。修改打包默认契约只影响新模板，不会自动升级已有工作区。

## 6. 源码、测试与维护

| 范围 | 实现定位 | 相关已有测试 |
|---|---|---|
| 读取／修订／展示 | [FolderModel](../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)、[JsonlReader](../../src/pipeline/L2-Common/L2_1-JsonlReader.cpp)、[FolderValidation](../../src/pipeline/L3_1-Credentials/L4_1_1-FolderValidation.cpp) | [folder validation](../../tests/core/cred_folder_validation_tests.cpp)、[UI contracts](../../tests/ui/workspace_contract_tests.cpp) |
| credential/service/placement 写入 | [EntityWrite](../../src/pipeline/L3_1-Credentials/L4_1_2-EntityWrite.cpp)、[CLI](../../src/pipeline/L0-Pre/L0-Cli.cpp) | [entity write](../../tests/core/cred_entity_write_tests.cpp)、[placement write](../../tests/core/cred_placement_write_tests.cpp) |
| grant 事件／判定／写入 | [Grants](../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)、[GrantEvaluation](../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp)、[GrantWrite](../../src/pipeline/L3_2-Permissions/L4_2_2-GrantWrite.cpp) | [grant write](../../tests/core/cred_grant_write_tests.cpp)、[CLI contract](../../tests/integration/cred_grant_cli_contract_tests.mjs) |
| Proxy／service.api | [GatewayConfig C++](../../src/pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.cpp)、[GatewayConfig Node](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayConfig.mjs)、[GatewayReferences](../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayReferences.mjs)、[ServiceApi](../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp) | [集成测试索引](../../tests/integration/INDEX_2.md)中的 opencode_gateway／gateway_security／proxy runtime 专项 |
| Git 计划／执行 | [GitConfig](../../src/pipeline/L3_4-Git/L4_4_2-GitConfig.cpp)、[Git 分支索引](../../src/pipeline/L3_4-Git/INDEX_3.md) | [核心测试索引](../../tests/core/INDEX_2.md)中的 Git 专项 |

本页并未把历史 data-v2/v3、Native gateway 或旧部署回执改写为现行规范。历史材料保留原文，现行入口优先本页及上述专用契约。当前没有自动从契约生成 API 文档或完整 schema 校验的承诺；本次检查覆盖文件路线、示例和已指明消费者，真实客户端、provider、跨设备、安装／ACL 不在文档验证结论中。

文档改动后运行以下命令；结构检查同时覆盖链接、锚点、直接子项索引和根项预算，不检查模型是否遵循阅读路线。实际命令／退出码记入同一[结构回执](../log/STRUCTURE-EXECUTION-RECEIPT.md)，更新 STATUS，避免另建状态板。

```powershell
node scripts/dev/generate-guide.mjs
node scripts/dev/generate-guide.mjs --check
node scripts/checks/structure-check.mjs
git diff --check
```
