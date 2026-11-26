# 凭证目录契约、实体层级与单源关系

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 文件版号：v1 · 状态：已确认设计与实现对照 · 读者：用户／凭证夹维护AI／开发者 · 来源：本会话确认、creds-demo契约及OPT-04回执§31–§49。

这份设计参考汇总已确认的目录组织和当前实现使用的字段，不定义另一套状态板。实施证据见 [OPT-04 回执 §31–48](../../log/OPT-04-EXECUTION-RECEIPT.md#31-凭证编号分类与-folder-contract-统一声明)，当前交付与未验收事项以 [STATUS](../../log/STATUS.md) 为准。完整教学目录在 [creds-demo](../../../examples/creds-demo/README.md)，集合声明见其 [folder-contract.jsonl](../../../examples/creds-demo/folder-contract.jsonl)；安装后的空白创建流程从程序旁 `templates/credential-folder.jsonl` 生成契约及空集合，不复制教学账号和凭证。历史 v2/v3 文档保留其原文，不应用其中旧文件名或已删除实现覆盖本设计。

## 1. 已确认的组织原则

查字段必填、版本／修订、如何调用／扩展及四核心功能的消费者，先读[统一契约参考](../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)；本文集中维护十五集合、关系与展示声明的设计语义。

凭证目录是一组 JSONL 记录及其声明文件。人通过昵称、说明、分组和引用名称理解数据；程序通过稳定键、实体类型和明确引用使用数据。增加业务分类通常是增加契约和 JSONL，不是复制页面或增加一套实体读取器。

`folder-contract.jsonl` 同时声明集合归属、键、秘密/只读/必填规则和人类展示，因此名称从 `ui-contract.jsonl` 改为 `folder-contract.jsonl`。每条声明的 `kind` 也是 `folder-contract`，契约 `v` 为 `1`；普通示例记录的 `v` 为 `3`，两者不是同一个版本字段。当前加载器不提供旧名称回退或双写；仓外目录应在离线副本中同步文件名、`kind` 和实际 `file`，参见 [改名回执](../../log/OPT-04-EXECUTION-RECEIPT.md#31-凭证编号分类与-folder-contract-统一声明)。

左栏显示真实文件名，文件名和字段键使用 English；`label`、`field_labels` 提供可配置中文或双语名称。`L0`、`L1_2` 等编号表达使用区、同层分支和浏览次序，并不强制数据只能引用前一层，也不是运行调度器。服务需要设备、设备可以由账号管理，这些真实关系不必被文件排序改造成单向树。

### 十五个集合

| 文件 | `identity` | 职责与拆分依据 |
| --- | --- | --- |
| `L0_1-Credentials.jsonl` | `credential` | 独立/共享口令、SSH 等凭证；不再按密码、SSH 各拆一个来源 |
| `L0_2-ServiceKeys.jsonl` | `credential` | API Key、Token、PAT；与普通凭证共用实体生产逻辑 |
| `L1_1-CommunicationAccounts.jsonl` | `app` | 邮箱、社交、社区账号 |
| `L1_2-EntertainmentAccounts.jsonl` | `app` | 游戏、视频、音乐账号 |
| `L1_3-LifeServiceAccounts.jsonl` | `app` | 购物、金融服务登录、出行账号 |
| `L1_4-ProductivityAccounts.jsonl` | `app` | 办公、学习、AI 服务等账号 |
| `L1_5-InfrastructureAccounts.jsonl` | `app` | 开发平台、云平台、设备系统登录账号 |
| `L2-Services.jsonl` | `service` | 服务/提供方目录、部署位置、网络地址；不是人的上级 |
| `L2_1-ExecutionEnvironments.jsonl` | `execution-environment` | 可复用的 AI 应用与使用形式定义，应用优先、宿主环境次之 |
| `L2_2-ModelServices.jsonl` | `model-service` | 模型与具体服务入口放在同一记录；官方/第三方/自部署及本地/云端为资料 |
| `L3_1-PersonIdentities.jsonl` | `identity` | 人员、组织、团队及个人/工作等用途身份 |
| `L3_2-DeviceIdentities.jsonl` | `device` | 执行/部署设备，如 Host-1、Laptop-1、CloudServer-1、GameConsole-1、EdgeDevice-1 |
| `L3_3-AIIdentities.jsonl` | `ai-identity` | 独立助手、助手下级身份及跨设备的逻辑归属 |
| `L4_1-CredentialPlacements.jsonl` | `placement` | 凭证与持有设备的位置关系，独立于凭证秘密历史 |
| `L4_2-ExecutionBindings.jsonl` | `ai-binding` | AI 应用实例：身份、设备、应用配置与模型服务的具体连接 |

五类账号不是五种不同实体，细用途由 `category` 表达；两类 L0 同为 `credential`，用 `kind` 表达类型。新账号类别可以注册另一个安全文件名及同类契约，无需新增渲染分支。同一实体类型跨集合的 `id` 应唯一；不能因为文件不同就重用一个 ID 指向不同对象。

## 2. 先分清来源，再连接层级

### 账号密码与独立凭证

账号自己的登录名/密码放在账号记录的 `username-1`、`secret-1`，可增加配对的 `-2`。邮箱 `email-1` 与手机 `phone-1` 独立增加。普通账号不必再去 L0 建一份相同密码。

只有独立或共享材料才放 L0：例如共享维护口令、Wi-Fi 口令或 SSH 密钥文件引用。账号选择共享凭证使用 `credential_id`；账号专用密码与共享来源不要为同一用途重复填写。程序不会扫描相同秘密或自动删除用户填入的矛盾来源。

服务密钥的 `secret` 是密钥唯一值；`app_id` 表示密钥所属账号。账号的 `credential_id` 是“选用凭证”，不是“这个账号拥有的全部密钥”。后者由 `credential.app_id` 反查为 `owned_keys`，不另存一份列表。无账号密钥允许明确指向 `service_id`；账号存在时所属服务由 `app.service_id` 推导。

SSH 的 `ssh_key` 是私钥文件引用，`holding_device_id` 是文件持有设备；目标设备由登录账号对应服务的部署关系连接。持有设备、登录账号、目标设备与服务器指纹不能合并成一个 host 字段。`passphrase` 为可选私钥口令；公钥、用户密钥指纹与服务器指纹是不同资料，登记并不等于已验证远端。

### 已有规范键及方向

| 来源 | 存储键 → 目标 | 含义与反查 |
| --- | --- | --- |
| 用途/组织身份 | `owner_id` → `identity.id` | 上级身份；`responsible_identity_id` 单独指负责人 |
| 账号 | `owner_identity_id` → `identity.id`；`service_id` → `service.id` | 所属身份与账号所在服务；不是授权继承 |
| 设备 | `owner_identity_id` → `identity.id`；`managing_account-1` → `app.id` | 归属与购买/管理账号；不等于系统登录账号 |
| 服务 | `deployment_device-1` → `device.id`；可选 `credential_id` → `credential.id` | 部署位置及选用凭证；外部托管服务不强配自有设备 |
| 服务密钥 | `app_id` → `app.id`；既有 `service_id` → `service.id` | 所属账号与运行时服务引用，二者当前均有实际消费方 |
| AI 身份 | `owner_identity_id` → `identity.id`；`parent_ai_id` → `ai-identity.id` | 人类归属和 AI 层级两条轴独立 |
| AI 应用实例 | `ai_id`、`device_id`、`environment_id`、`model_id` | 分别引用 AI 身份、设备、应用使用配置、模型服务 |
| 模型服务 | `credential_id` → `credential.id`；可选 `deployment_device_id` → `device.id` | 所用服务密钥及自部署位置 |
| 凭证位置 | `credential_id`、`device_id` | 凭证与实际持有设备；不自动代表已获授权 |

人员的 `child_identities` 反查 `owner_id`，表达直接下级；`purpose_accounts`、`purpose_devices`、`purpose_ai` 经直接下级身份查看，不能把它读成完整组织树汇总。AI 的 `child_ai` 与 `descendant_ai` 分别表示直接和全部下级；`direct_bindings` 与 `descendant_bindings` 保留同样区分。递归目录关系不授予子身份权限。

应用定义可命名为 `ClaudeCode-VSCode-1`、`Codex-CLI-1` 等，字段为 `application`、`usage_form`、`host_application`。同一份定义可以被多个实例的 `environment_id` 引用；实例再决定实际 `ai_id`、`device_id`、`model_id`。模型与服务入口共用一份 JSONL；不为每个品牌、IDE 或设备组合制造新的实体种类。

`model-service.model_id` 是服务要求的实际模型 ID；`ai-binding.model_id` 是模型服务记录的稳定 ID。这两个同名键分属不同实体，不能互换。`api_base_url` 是具体 API 基址，`documentation_url-1` 是资料链接；`service_entry` 可以由 URL 提取，域名并不替代完整基址。资料登记不表示客户端兼容性、可用性或调用许可已验证。

### 网络字段

服务和设备的 `network` 可包含 `internal_ip-1`、`ipv4-1`、`ipv6-1`、`domain-1`。主列默认突出内网 IP 和域名；完整 IPv4/IPv6 在详情可见。契约以 `/network/internal_ip-*` 等 JSON Pointer 声明展示，但磁盘仍保存嵌套对象，不新增一个名为 `/network/...` 的重复顶层字段。服务明确选择设备地址时使用既有 `device_address_field` 与只读 `resolved_address` 投影；无唯一目标或指定字段不可读时不猜测地址。

## 3. `folder-contract` 是声明边界

| 声明 | 当前职责 |
| --- | --- |
| `file`、`identity`、`key_fields` | 注册物理集合、逻辑实体及稳定键；读取关系依实体找实际文件，不写死 `apps.jsonl` |
| `defaults` | 新建草稿的默认字段；不代表旧记录会自动重写，也不证明业务有效 |
| `required_fields` | 保存必填，连同 `key_fields` 检查缺失/null/空字符串；`false`、`0` 不是空值 |
| `secret_fields` | 秘密掩码与复制/显示约束；可配置编号模式，不构成静态存储加密 |
| `readonly_fields`、`hidden_fields` | 编辑和展示限制；派生引用/汇总另由共享规则自动只读 |
| `field_labels`、`label` | 人类标题；不能以改标题改变实际字段语义 |
| `auth` | 已支持的 host/username/secret/SSH 字段映射；不是任意运行协议映射器 |
| `ui.columns`、`column_labels`、`groups` | 主表顺序、列标题、详情/编辑分组与折叠 |
| `ui.references`、`summary_fields` | 可追溯引用与只读人类摘要，避免存储反向列表 |
| `ui.repeatable`、`custom_fields` | 编号项与普通自定义字段共用草稿编辑器 |
| `ui.append_columns`、`append_columns_before` | 开启时追加真正的自定义主列；秘密/隐藏/系统/已声明资料不因此变成新列 |
| `ui.detail_omit_fields` | 省略非必填派生展示字段，保留主表摘要而详情只显示组成关系 |
| `ui.type_view` | 用已有类型键选择已有组；不覆盖必填、秘密、只读、auth 或默认值 |

当前示例十五集合的保存必填是 `id`、`v`、`entity`、`state`。它们并不替代凭证写入器、授权、代理或 Git 原有业务校验；旧记录也不会因补充必填声明而自动补值。普通集合读取与严格配置回放不是同一套完整 schema 校验，完整性应继续用当前 `folder-check` 和所属业务入口核对。`key_fields` 不是要求用户在所有临时弹窗填写 ID；只有真实持久记录承接其键，临时数组草稿不应继承持久记录键约束。

### 稳定 ID 与可编辑昵称

`id` 面向机器，`name` 是可空、可修改的人类昵称；`account_id` 是外部平台 UID，不能替代本地 `id`。主列直接显示原 `name` 与 `id`，缺昵称时不伪装为已填写。历史修订重用记录 ID；同一配置跨设备投影也不另造 ID。

普通示例中十四集合通过 `ui.id_generator:"random_hex_32"` 在 GUI 新建时生成一次 ID，编辑已有记录保持键只读。`placement` 保留有语义的位置 ID，不开启该生成器。生成能力只适用于默认 ID 为空且 `key_fields:["id"]` 的契约；不迁移任何已有 ID。下面是**合并片段**，不能替换完整集合契约：

```json
{"required_fields":["id","v","entity","state"],"field_labels":{"name":"自定义昵称 / Nickname","id":"唯一标识 ID / ID","email-*":"邮箱-* / Email-*","phone-*":"手机号-* / Phone-*"},"ui":{"id_generator":"random_hex_32","custom_fields":true,"append_columns":true,"append_columns_before":"state"}}
```

### 可重复字段和自由字段

可能有多个的资料从 `-1` 开始，包括账号登录项、邮箱、手机、部署设备、管理账号、地址和链接；示例对象的昵称也可用 `CloudServer-1` 等清楚表达实例。不为唯一内部键增加后缀规则；引用仍使用完整实际 ID。

`ui.repeatable` 声明登录项 `username/secret` 同号增删，邮箱与手机各自独立。字段匹配的 `*` 表示从 1 开始的正整数后缀；`secret-*` 包括 `secret-2`，新项不会因编号增加而失去掩码。详情复制/显示/查看等能力按声明复用；删除可选字段只改二级编辑草稿，不删除引用目标。

共享“添加字段”支持 `string`、`number`、`boolean`、`object`、`array`、`null`，保留 JSON 类型。键使用安全英文名称，不允许覆盖已声明/隐藏/只读/系统字段，也不是添加 JSON Pointer 或通配符的入口。秘密字段应先在契约中声明；新增普通字段默认按公开资料展示。必填、键、只读、隐藏及含受保护成员的重复组不可删除。自定义数据被保存和显示，不会自动变成代理运行参数。

## 4. 引用、摘要与修订

引用保存稳定 ID；人类名称在展示时解析。普通引用、反查 `direction:"inverse"`、编号引用、`project`、`through`、`via` 和 AI 层级递归用于已经存在的关系，不复制关联实体字段。秘密/隐藏的中间字段、已删除目标、歧义 ID 不可变成可执行跳转。未解析的原 ID 保留，不把未知对象自动匹配到近似名称。

这些声明的执行边界不同：`via` 只允许一层中间关联，不能继续嵌套 `via`；`recursive:true` 在已加载的真实记录上遍历并按物理记录去重，循环终止但不暗示授权继承；`through` 沿目标契约已有引用继续解析，`project` 读取目标上的明确引用键。它们是受限的资料解析能力，不是可执行表达式或任意关系查询语言。

例如模型服务以 `credential_id` 选密钥，`access_account` 再投影密钥的 `app_id`，`access_provider` 沿所属服务投影。应用实例从 `model_id` 取同一路径的账号与服务，不另写可编辑覆盖字段。

```json
{"ui":{"references":{"credential_id":{"identity":"credential","label_field":"name","role":"accessed_with"}},"summary_fields":{"prerequisites":["credential_id"]},"detail_omit_fields":["prerequisites"]}}
```

这个局部片段表达：真实可编辑选择在 `credential_id`，主表 `prerequisites` 汇总它，详情只显示有角色的实际字段。`summary_fields` 是人类导航，不是授权策略、运行计划或可写关系表。

当前应用实例契约的公共 `downstream` 汇总 `model_id`；这表示“所选模型服务关联”，**不是实例产出的下游对象**。详情原别名 `subsequent_associations` 已明确标“模型服务关联”。公共表头不能抹掉这个角色差异；模型服务本身则反查真实引用它的应用实例。阅读前后列时以 `references` 的目标与角色为准，不根据列名推导权限或自动执行。

普通记录增改走共享写入器：持锁重新核对当前记录与修订，CAS 冲突时不覆盖他人写入，成功追加修订并保留历史。二级编辑的增删和类型切换保留完整草稿，明确保存才写，取消不落盘。权限与 Git 的“显示历史”切换各自当前有效条目与全部条目；普通凭证仍使用“显示已删除”及单记录历史，不能把所有集合的生命周期当成同一种状态。不要以重写旧行、重新从 `rev:1` 开始或仅改表格投影来替代更新。

`strict_revisions` 是现有配置集合规则，不应无差别套到所有实体。授权事件继续遵守独立的不可变事件/授权链规则；权限昵称/备注的展示资料不写回事件正文。本文件不另定义授权 schema，见 [权限设计目录](../access/INDEX_3.md)。

## 5. 一条完整的虚构目录链

以下是与当前集合键兼容的**教学行**，均为 `draft`、秘密为 `DEMO-ONLY`，不是已导入/校验通过或可以启动的部署配置。复制实际完整契约，再把各段行放进对应文件；示例 ID 是易读的固定教学值，GUI 新建实际生成的随机 ID 可以不同。时间和 rev 演示首条记录；生产更新应使用原写入器。

人员及工作用途，`L3_1-PersonIdentities.jsonl`：

```jsonl
{"v":3,"entity":"identity","id":"example-person-1","name":"Person-1","kind":"person","state":"draft","rev":1,"op":"create","origin":"example","created_ts":"2026-11-22T00:00:00Z","updated_ts":"2026-11-22T00:00:00Z"}
{"v":3,"entity":"identity","id":"example-work-1","name":"Work-Identity-1","kind":"persona","owner_id":"example-person-1","state":"draft","rev":1,"op":"create","origin":"example","created_ts":"2026-11-22T00:00:00Z","updated_ts":"2026-11-22T00:00:00Z"}
```

部署设备，`L3_2-DeviceIdentities.jsonl`：

```jsonl
{"v":3,"entity":"device","id":"example-cloud-1","name":"CloudServer-1","owner_identity_id":"example-work-1","kind":"cloud_server","network":{"internal_ip-1":"192.0.2.11","ipv4-1":"192.0.2.20","ipv6-1":"2001:db8::20","domain-1":"inference.example.com"},"state":"draft","rev":1,"op":"create","origin":"example","created_ts":"2026-11-22T00:00:00Z","updated_ts":"2026-11-22T00:00:00Z"}
```

自部署服务与其登录账号，分别是 `L2-Services.jsonl`、`L1_4-ProductivityAccounts.jsonl`：

```jsonl
{"v":3,"entity":"service","id":"example-service-1","name":"Inference-Service-1","function_description":"Self-hosted inference inventory","deployment_device-1":"example-cloud-1","network":{"domain-1":"inference.example.com"},"state":"draft","rev":1,"op":"create","origin":"example","created_ts":"2026-11-22T00:00:00Z","updated_ts":"2026-11-22T00:00:00Z"}
```

```jsonl
{"v":3,"entity":"app","id":"example-account-1","name":"Inference-Account-1","kind":"account","category":"productivity","service_id":"example-service-1","owner_identity_id":"example-work-1","username-1":"example-user","secret-1":"DEMO-ONLY","email-1":"user@example.com","phone-1":"+1 202 555 0100","state":"draft","rev":1,"op":"create","origin":"example","created_ts":"2026-11-22T00:00:00Z","updated_ts":"2026-11-22T00:00:00Z"}
```

服务密钥归该账号，`L0_2-ServiceKeys.jsonl`；登录密码不在这里再存一份：

```jsonl
{"v":3,"entity":"credential","id":"example-key-1","name":"Inference-Key-1","kind":"api_key","app_id":"example-account-1","service_id":"example-service-1","secret":"DEMO-ONLY","state":"draft","rev":1,"op":"create","origin":"example","created_ts":"2026-11-22T00:00:00Z","updated_ts":"2026-11-22T00:00:00Z"}
```

助手与可复用应用定义，分别是 `L3_3-AIIdentities.jsonl`、`L2_1-ExecutionEnvironments.jsonl`：

```jsonl
{"v":3,"entity":"ai-identity","id":"example-ai-1","name":"CloudServer-AI-1","owner_identity_id":"example-work-1","state":"draft","rev":1,"op":"create","origin":"example","created_ts":"2026-11-22T00:00:00Z","updated_ts":"2026-11-22T00:00:00Z"}
```

```jsonl
{"v":3,"entity":"execution-environment","id":"example-application-1","name":"OpenCode-CLI-1","application":"OpenCode","usage_form":"CLI","host_application":"Terminal","verification_state":"synthetic","state":"draft","rev":1,"op":"create","origin":"example","created_ts":"2026-11-22T00:00:00Z","updated_ts":"2026-11-22T00:00:00Z"}
```

模型与具体服务入口，`L2_2-ModelServices.jsonl`：

```jsonl
{"v":3,"entity":"model-service","id":"example-model-service-1","name":"DeepSeek-SelfHosted-1","model_display":"DeepSeek","model_family":"DeepSeek","model_id":"<set-actual-model-id>","service_source":"self_hosted","deployment_location":"cloud","api_base_url":"https://inference.example.com/v1","documentation_url-1":"https://inference.example.com/docs","credential_id":"example-key-1","deployment_device_id":"example-cloud-1","verification_state":"synthetic","state":"draft","rev":1,"op":"create","origin":"example","created_ts":"2026-11-22T00:00:00Z","updated_ts":"2026-11-22T00:00:00Z"}
```

实例选择上述四个对象，`L4_2-ExecutionBindings.jsonl`：

```jsonl
{"v":3,"entity":"ai-binding","id":"example-instance-1","name":"OpenCode-CloudServer-1","ai_id":"example-ai-1","device_id":"example-cloud-1","environment_id":"example-application-1","model_id":"example-model-service-1","profile":"read_only","scope":"placed","resource_ids":[],"operation_ids":[],"run_id":"example-run-1","expires_at":"2020-01-01T00:00:00Z","state":"draft","note":"Inventory only; no authorization or compatibility claim","rev":1,"op":"create","origin":"example","created_ts":"2026-11-22T00:00:00Z","updated_ts":"2026-11-22T00:00:00Z"}
```

位置单独记录于 `L4_1-CredentialPlacements.jsonl`，不会复制密钥值：

```jsonl
{"v":3,"entity":"placement","id":"example-key-1@example-cloud-1","name":"Inference-Key-Placement-1","credential_id":"example-key-1","device_id":"example-cloud-1","state":"draft","rev":1,"op":"create","origin":"example","created_ts":"2026-11-22T00:00:00Z","updated_ts":"2026-11-22T00:00:00Z"}
```

读取链是实例 → 模型服务 → 密钥 → 所属账号 → 服务；人类归属沿账号/设备/AI → 工作身份 → 人员。服务部署沿服务 → 设备，位置沿凭证 → 持有设备。示例没有授权事件、运行路由或真实模型 ID，因此不能据此推断它能启动、获准调用或已验证客户端适配。其余四类账号及 L0_1 可直接从完整目录模板复制，不需要为这条链创建空记录。

## 6. 当前实现边界与维护依据

目录加载、字段策略和投影已有共享实现：[FolderModel](../../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)、[FolderProjection](../../../src/pipeline/L2-Common/L2_1-FolderProjection.cpp)、[WorkspaceFields](../../../src/pipeline/L2-Common/L2_3-WorkspaceFields.cpp)、[RecordDialog](../../../src/pipeline/L3_1-Credentials/L4_1_3-RecordDialog.cpp)。新增字段、分组和显示标题优先修改契约；新增运行行为必须检查实际消费方。

当前仍有必要的机器契约，例如 `credential.service_id`、请求身份、授权动作、revision/CAS、代理路由和 Git 配置字段。`auth` 和 UI 引用声明没有让这些字段全部可任意重命名。账号所属服务的可推导展示不代表原运行时 `service_id` 已删除。Node 可消费 `model_service_id` 引用路由，但 C++ 保存入口仍要求普通路由的 `service_id`／`credential_id`；现行差异见[统一契约参考](../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)，不宣称全部入口已经对等。

当前向导把凭证契约与十五集合放在所选外层目录的 `creds`，配套授权、中转和 Git 资料位于 `RunWorkspaces/permissions_management`、`RunWorkspaces/credential_proxy`、`RunWorkspaces/git_assistant`。直接含契约的已有凭证目录仍可打开；具体配套路径由启动参数及工作区选择决定。程序旁 `templates/workspaces` 只供初始化缺失文件与展示默认使用，不是个人资料的默认写入目录；初始化不覆盖已有文件，也不自动升级已有契约。

四功能共用主表、详情和字段控件，领域投影、编辑与写入通过适配器接入；普通中转可使用三步编辑，授权仍走签发／撤销流程，启停和 Git 预览／应用也独立执行。根据本设计生成目录后，先在明确离线副本执行 `cred.exe folder-check --folder <folder> --strict --json`；静态通过只确认本地数据约束，不确认 provider、真实客户端、ACL 隔离或 Git 远端认证。完整部署与运行接入以对应手册和当前 STATUS 的边界为准。
