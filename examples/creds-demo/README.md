# DEMO ONLY / 分类教学示例

全部为虚构数据，秘密使用 DEMO，SSH 文件内容为 DEMO-ONLY；不能用于真实认证。

## 先复制，再填写

开发 Debug 默认打开本目录。练习编辑建议复制整个文件夹，在凭证管理路径栏选择副本。复制时保留 folder-contract.jsonl；它是集合归属、默认值、字段标签、掩码和认证字段映射的统一声明。

```powershell
node scripts/dev/make-demo-creds.mjs --out build/my-demo
build/vs/bin/Debug/cred.exe folder-check --folder build/my-demo --strict --json
```

复制工具只允许新目录或空目录，不覆盖已有资料。无参数默认复制到 build/demo-creds，不重写源示例。

## 统一记录编辑与契约映射

所有普通集合共用记录、字段、引用、修订和编辑机制。机器使用稳定的 `id` 与实体/修订信息；人使用可修改的 `name` 昵称、说明、备注和契约标签。修改昵称不修改 ID，也不要求逐个修改引用方。不同目录的关系含义由契约声明，反向关联和摘要只读推导，不另存一份关系列表。

| 声明 | 用途 |
|---|---|
| `key_fields` | 固定记录键；已有记录编辑时不可改 |
| `required_fields` | 新增/更新保存必须存在且非 null、非空字符串；false、0 有效；键字段自动必填 |
| `defaults` | 新记录默认值，不重写已有记录 |
| `ui.id_generator: "random_hex_32"` | 单 `id` 键的新建窗口生成 32 随机字节的 64 位十六进制 ID；同一草稿只生成一次 |
| `field_labels`、`ui.column_labels` | 将存储键映射为人类名称，可用中英双语；不改变存储键含义 |
| `ui.columns`、`ui.groups` | 固定表格列序和详情分组 |
| `ui.type_view` | 按已有类型字段选择优先显示的组，保留其他类型已有数据；不改变保存或安全规则 |
| `ui.custom_fields: true` | 同一编辑窗口允许新增自定义字段、删除可编辑的非必填字段 |
| `ui.append_columns: true` | 当前记录中出现的未声明自定义字段追加为表格列；已删除、仅历史存在的字段不追加 |
| `ui.append_columns_before: "state"` | 将自定义列插在指定固定列之前；本例让状态和备注始终保持在末尾 |
| `ui.references` | 通过稳定 ID 选择/查看对象，按当前昵称显示；前置、所属、后续关系复用此声明 |
| `ui.detail_omit_fields` | 仅隐藏可选派生摘要的详情/编辑行，保留主表摘要；不能省略真实必填字段 |

15 个教学集合均开启自定义字段和追加列，保存必填 `id/v/entity/state`；14 个集合启用随机 ID。凭证位置集合继续原有语义 ID 规则。已有固定 ID 保留，CLI/文件写入仍须提供 ID，生成器目前只用于 GUI 新建草稿。

例如将设备的 `name` 显示为“设备昵称”，服务的同一键显示为“服务昵称”；`id` 始终是内部引用键。下面是声明片段，应合并到对应完整契约行；JSONL 落盘时每条对象占一行：

```json
{
  "required_fields": ["id", "v", "entity", "state"],
  "field_labels": {"id": "内部 ID / Internal ID", "name": "设备昵称 / Device nickname"},
  "ui": {
    "custom_fields": true,
    "append_columns": true,
    "append_columns_before": "state",
    "id_generator": "random_hex_32",
    "columns": ["name", "function_description", "prerequisites", "downstream", "state", "note"],
    "references": {"owner_identity_id": {"identity": "identity", "label_field": "name"}}
  }
}
```

“添加字段 / Add field”输入英文键、JSON 类型和值；支持 string、number、boolean、object、array、null。字符串可为空，布尔值填写 `true/false`，对象/数组填写合法 JSON，null 填写 `null`。新增后复用原复制/删除和分组编辑；保存才追加修订，取消丢弃整个草稿。必填、只读、隐藏字段及含受保护成员的重复字段组不可删除。增加字段不会自动赋予程序新的业务行为。

普通自定义字段按公开资料显示；密码/Token 等必须先通过 `secret_fields` 声明掩码规则，再使用契约字段编辑。已声明字段不能通过“添加字段”覆盖；已存在字段直接编辑。重复联系项仍可沿用契约的 `email-N`、`phone-N` 等编号字段。现有授权、代理、Git 运行字段仍按各自协议读取，此次没有将这些协议键任意互换，也没有自动转换仓外文件或覆盖生成工作区。

## 类型与当前记录详情

主表在“后续关联”之后显示已有“类型／类别”，再排列其余专有列、状态和备注。不新增一份 `type`：L0 两集合、服务及三类身份使用 `kind`；五类账号使用 `category`；应用定义与执行实例使用已有 `usage_form`；模型服务使用 `service_source`。凭证位置只读显示原 `entity=placement`，不冒充所引用凭证的类型。执行实例的权限 `profile` 不用作展示类型，也不会随类型选择修改。

十五集合继续复用原布局。只有 L0_1 目前需要把口令与 SSH 资料按类型区分，下面片段合并到该集合已有 `ui`，不要替换完整契约；实际 JSONL 每对象占一行：

```json
{
  "type_view": {
    "selector": "kind",
    "variants": {
      "password": {"label": "密码 / Password", "groups": ["password"]},
      "passphrase": {"label": "访问口令 / Passphrase", "groups": ["password"]},
      "ssh_key": {"label": "SSH 密钥 / SSH key", "groups": ["materials"]}
    }
  }
}
```

`selector` 指向原记录键，`variants` 的 `groups` 引用已有分组 ID。未出现在任何 variant 的组是所有类型共用组；这里基本、所属、后续关联、链接、备注和机器组仍共用。未选类型中尚不存在的字段不铺空表；已经保存的字段仍可在原组展开查看，包括空值，不会清除。主详情依据当前选中行投影，另一条 SSH 记录不会让密码记录出现一排空 SSH 字段。未知自定义资料继续显示在补充分组。

二级编辑器的“选择类型 / Choose type”列出契约标签，保存对应原英文值；也允许直接输入未知类型，离开输入框后应用布局。未知或缺失类型回退全部分组，不偷偷补默认类型。切换前保留完整草稿，切回可继续编辑已有值；稳定 ID 不改，只有明确保存才追加修订，取消不写入。类型声明只能包含 `selector`、`variants` 和每项 `label/groups`，不能覆盖原 `required_fields`、`secret_fields`、`readonly_fields`、`auth` 或默认值。

详情和编辑窗口的滚动绘制同步已调整，当前集成验证由主代理完成；真实结果与边界见[回执 §46](../../docs/log/OPT-04-EXECUTION-RECEIPT.md#46-类型驱动详情与滚动重绘)。本说明不代替当前测试或实机验收。

## 公共表头与关系方向

左侧只有“概览”和实际 JSONL 列表，四个核心功能按钮及返回保持在下方。普通集合和另外三个核心功能使用相同公共列序：

| 名称 | 功能说明 | 前置依赖 | 后续关联 | 必要专有列 | 状态 | 备注 |
|---|---|---|---|---|---|---|
| 账号昵称 | 账号用途 | 所属服务、所属身份、选用凭证 | 管理设备、所属密钥 | 登录名 | 记录状态 | 备注 |
| 服务昵称 | 服务用途 | 部署设备、选用凭证 | 服务账号 | 内网 IP、域名 | 记录状态 | 备注 |
| 设备昵称 | 设备用途 | 所属身份、管理账号 | 部署服务 | 内网 IP、域名 | 记录状态 | 备注 |
| AI 应用实例 | 实例用途 | AI 身份、设备、应用使用配置 | 模型服务关联 | AI 应用、使用形式、设备 | 记录状态 | 备注 |

“必要专有列”表示中间可以有若干实际列，不是一个合并存储字段。L0保留凭证类型，服务密钥还保留所属服务；人员保留类型，AI身份保留执行设备，模型服务保留模型、来源、服务入口，位置保留最近确认。应用定义的宿主应用作为前置依赖显示，位置的凭证引用作为名称显示；原字段名/ID含义不改。

前后关系由契约`summary_fields/references`汇总已有引用，详情继续显示实际组成字段，不存冗余摘要。没有关系或说明的旧记录留空，可通过共享编辑器补充真实说明；不会为了填满表格编造关系或覆写历史。Proxy/Git/权限的关系摘要是内存展示投影，不追加到配置或授权事件。Git状态只表示配置完整/待补齐/历史，不能视为已应用到真实Git设置。较窄窗口中表头和单元格可能省略文字，完整内容可在详情查看/复制。

## 实际左侧列表

编号表示使用区、同层类型分支和浏览顺序，不代表强制执行依赖。列表按真实英文文件名排序，中文和双语字段标签由契约配置。

| 文件 | 内容 |
|---|---|
| L0_1-Credentials.jsonl | 独立或共享凭证、SSH 密钥文件引用 |
| L0_2-ServiceKeys.jsonl | API Key、Token、PAT |
| L1_1-CommunicationAccounts.jsonl | 邮箱、社交、社区 |
| L1_2-EntertainmentAccounts.jsonl | 游戏、视频、音乐 |
| L1_3-LifeServiceAccounts.jsonl | 购物、金融服务登录、出行 |
| L1_4-ProductivityAccounts.jsonl | 办公、学习、AI 工具 |
| L1_5-InfrastructureAccounts.jsonl | 开发平台、云平台、设备登录 |
| L2-Services.jsonl | 服务名称、域名和地址 |
| L2_1-ExecutionEnvironments.jsonl | AI 应用与使用形式目录：应用、使用形式、宿主及资料来源 |
| L2_2-ModelServices.jsonl | 模型与具体服务入口共同编辑，不包含模型加载或兼容性判断 |
| L3_1-PersonIdentities.jsonl | 人员、用途身份、组织和团队 |
| L3_2-DeviceIdentities.jsonl | Host-1、Laptop-1、CloudServer-1、GameConsole-1、EdgeDevice-1 |
| L3_3-AIIdentities.jsonl | AI 使用身份 |
| L4_1-CredentialPlacements.jsonl | 凭证与设备的位置关系 |
| L4_2-ExecutionBindings.jsonl | AI 应用实例；关联身份、设备、应用使用配置、模型与服务来源 |

五个账号大类共享 identity:app；细用途写 category。账号只保存一次，工作/个人归属由 owner_identity_id 表达。两个 L0 集合都声明 identity:credential，共用生产逻辑；kind 区分具体凭证类型，SSH 不再单独占一个文件。现有 app_id 引用保持账号 ID 语义，未另造应用实体。

## 关联和填写规则

- id 是本地稳定 ID；同一实体类型跨文件必须唯一。account_id 是外部平台 UID，不代替 id。
- 账号的 service_id 引用服务，owner_identity_id 引用身份。账号专用密码只放本账号的 secret-1、secret-2 等字段，与 username-1、username-2 配对；L0 只保存独立或共享凭证及服务密钥，不为每个账号复制一条密码记录。需要共用已有凭证时才使用可选 credential_id 引用；同一个密码只保留一个来源。恢复/联系字段继续沿用秘密掩码。
- 设备 ID 必须与 AI allowed_devices、models_by_device、placement.device_id、binding.device_id 完全一致；改显示名称不改变引用。
- JSONL 每行一个 JSON 对象；v/rev 为整数，列表保持数组，布尔保持 true/false。编辑已有数据追加修订，不把历史重新从 rev:1 覆写。
- 新类别可新增任意安全 JSONL 文件名，并在 folder-contract.jsonl 注册实际 file、identity、key_fields 和显示规则。普通集合复用共享表格、详情、二级编辑窗口；五类名称未写死进渲染代码。
- 新账号文件可以复制一条现有 app 契约并改 file、label、defaults.category。秘密字段必须列入 secret_fields；field_labels 控制双语标签。
- 新建凭证的 CLI upsert 在多集合时要求 kind 能唯一定位集合；GUI 已明确选定文件。契约 defaults.kind 给出类型提示。多凭证引用形式尚待共同设计，本轮使用单 credential_id，不添加猜测字段。

## 账号右侧字段与共享编辑器

五类账号都使用同一模板：主表为名称、登录账号-1、服务、所属身份、状态；详情与编辑器依次为基本信息、登录信息、联系信息、关联关系、补充信息、默认折叠的机器字段。记录名称的可重复实例从 `-1` 开始；稳定 `id` 和已有引用不改名。

`folder-contract.jsonl` 的 `ui.columns` 决定列及顺序，`ui.groups` 决定分组字段与默认折叠状态，`ui.unlisted_group` 指定未分组字段的归属。示例将未分组实际字段保留到补充组，不丢弃自定义数据。`field_labels` 的 `email-*` 等编号标签会替换两种语言中的全部星号；`secret_fields` 也支持正整数编号模式，秘密不会因为添加第二项而变为明文列。账号目前声明 `secret-*`、`email-*`、`phone-*` 等秘密模式；L0 的字段未改变。

```json
{"ui":{"columns":["name","username-1","service_id","owner_identity_id","state"],"groups":[{"id":"login","label":"登录信息 / Login","fields":["username-*","secret-*"]},{"id":"contact","label":"联系信息 / Contact","fields":["email-*","phone-*"]}],"repeatable":[{"group":"login","label":"添加登录项 / Add login","fields":["username","secret"]},{"group":"contact","label":"添加邮箱 / Add email","fields":["email"]},{"group":"contact","label":"添加手机号 / Add phone","fields":["phone"]}],"references":{"service_id":{"identity":"service","label_field":"name"}}}}
```

以上是可合并到完整集合契约的局部示例；完整分组请复制实际 app 契约。登录项按相同编号一起添加/删除；邮箱与手机号独立增删，不设固定项数。二级编辑器的增删只更改草稿，保存才追加修订；取消不落盘。机器字段与稳定 ID 保持原只读规则。

引用目标由 `ui.references` 声明实体类型与名称字段，按当前目录的稳定 ID 唯一定位，不写死物理文件名。主表显示目标名称，详情“查看”跳转到实际文件及记录，使用共享“返回”；目标缺失、删除或有歧义时保留原 ID、不提供可执行跳转。只支持当前声明的单 ID 引用，不自行生成前置/后置关系或新增业务字段。

## 服务关系与网络字段

`L2-Services.jsonl` 的主表复用同一模板，按名称、功能说明、前置依赖、内网 IP、域名、后续关联、备注七列展示。契约的 `ui.column_labels` 控制列标签，`ui.fit_columns:true` 让列在可用宽度内分配空间；内容过长仍需查看详情，不缩小字体或引入第二套页面。

服务部署在设备上是明确的 `deployment_device-1`、`deployment_device-2` 等引用；契约声明 `identity:"device"`、`role:"deployed_on"`，详情或编辑器可查看原设备记录。外部托管服务允许没有自有部署设备，不从域名或网络地址猜设备。`function_description` 和 `note` 是记录字段。

后续账号通过契约反向读取账号的 `service_id`，不在服务记录保存第二份账号列表：

```json
{"ui":{"references":{"deployment_device-*":{"identity":"device","label_field":"name","role":"deployed_on"},"associated_accounts":{"identity":"app","direction":"inverse","field":"service_id","label_field":"name","role":"provided_accounts"}}}}
```

示例 `CloudServer-1 → Gitea-1 → Gitea-Account-1 / Gitea-Account-2` 由设备ID、服务ID、账号service_id形成真实引用。详情“查看”可选择目标并跳转原文件；二级编辑中的“查看”在同一个工具窗口显示只读关联记录，返回保留原草稿。

网络项只存服务自己的 `network` 对象；内网IP、IPv4、IPv6、域名分别为 `internal_ip-1`、`ipv4-1`、`ipv6-1`、`domain-1`，各类可独立增删。契约 `ui.expand_objects:["network"]` 把对象子字段映射为 `/network/domain-1` 等 JSON Pointer 控件键，保存仍写回原对象，不保存名为 `/network/domain-1` 的重复顶层字段。机器字段和隐藏/秘密规则继续生效。

```json
{"network":{"internal_ip-1":"192.0.2.20","ipv4-1":"198.51.100.20","ipv6-1":"2001:db8::20","domain-1":"gitea.example.com"}}
```

这些是服务自身的资料，不自动复制部署设备IP，也不自动覆盖原 `network.endpoints` 的执行URL/端口。现有端点完整保留，库存地址修改不等于改变代理路由。原网络域名数组已在仓内示例转为编号项，生产网络概览也读取编号域名；仓外现有资料没有自动迁移。

共享编辑器由契约 `ui.operations` 声明 `copy/reveal/view/remove`，`ui.removable_fields` 声明可直接移除的可选字段。复制用实际值；秘密显示/隐藏和确认复制继续复用掩码、审计和剪贴板按序号清理。重复项增删与其他字段修改都只作用于草稿，统一保存才追加一条修订，取消沿用原放弃草稿确认。主详情现在按实际字段创建控件，不再只显示前64项。

## 设备、管理账号与部署服务

设备页沿用服务页的七列：名称、功能说明、前置依赖、内网IP、域名、后续关联、备注。详情和二级编辑器共用基本、前置依赖、网络、后续关联、补充、默认折叠机器六组。账号页保留原五列，在关联详情增加只读的“管理的设备”；不另建云平台或部署专用页面。

三种实体各存自己的事实，名称只用于显示，引用始终保存稳定ID：

| 事实 | 唯一写入位置 | 反向显示 |
|---|---|---|
| 账号属于服务 | 账号的 `service_id` | 服务的 `associated_accounts` |
| 设备由账号管理 | 设备的 `managing_account-1` 等 | 账号的 `managed_devices` |
| 服务部署在设备上 | 服务的 `deployment_device-1` 等 | 设备的 `deployed_services` |
| 设备归属人员 | 原有 `owner_identity_id` | 本批不增加人员页功能 |

后三个显示名称 `associated_accounts`、`managed_devices`、`deployed_services` 中的反向关联都只是只读查询，不写入原记录。管理账号与所属人员分别有明确角色，不互相替代。本地设备可以没有云管理账号，外部托管服务可以没有自有部署设备；空关系有效。

```json
{"id":"CloudServer-1","managing_account-1":"demo-account-cloud","owner_identity_id":"demo-player"}
```

```json
{"ui":{"references":{"managing_account-*":{"identity":"app","label_field":"name","role":"managed_by"},"owner_identity_id":{"identity":"identity","label_field":"name","role":"owned_by"},"deployed_services":{"identity":"service","direction":"inverse","field":"deployment_device-*","label_field":"name","role":"hosts"}}}}
```

账号的 `managed_devices` 声明为 `identity:"device"`、`direction:"inverse"`、`field:"managing_account-*"`、`role:"manages"`。编号反向查询匹配全部有效编号，同一目标只出现一次；删除或无法唯一定位的目标不提供查看。

教学链现有13集合/63条虚构记录：`CloudProvider-1 → Cloud-Account-1 → CloudServer-1 → Gitea-1 → Gitea-Account-1 / Gitea-Account-2`；本地示例为 `Host-1 → Gitea-2 → Gitea-Account-3`；外部托管示例为 `GitHub-1 → GitHub-Account-1`，不虚构自有GitHub设备。云厂商仍是service，云平台账号仍是app，CloudServer-1才是device。

设备网络同服务网络一样，在自身 `network` 对象独立保存 `internal_ip-N`、`ipv4-N`、`ipv6-N`、`domain-N`，从-1开始，可分别增删。IPv4/IPv6在详情和编辑器显示，不新增表格列。CloudServer-1展示四种资料项；现有执行端点保持原值。编号字段是可编辑的网络资料，`network.endpoints`仍是既有执行描述；两者不自动同步，不从关联设备/服务继承或复制地址。修改资料不等于修改运行路由，填写两种用途时需要自己保证含义一致。

添加、修改、删除只作用于共享草稿，保存才追加修订；取消沿用放弃草稿确认。复制、秘密显隐和关联查看继续使用原共享操作、审计与剪贴板清理。L0字段及SSH连接没有在本批扩展。

## 人员与用途身份

真实人员和个人/工作用途身份仍放在同一份 `L3_1-PersonIdentities.jsonl`，集合实体为 `identity`；`kind:"person"` 表示真实人员，`kind:"persona"` 表示用途身份。示例保留原 `demo-player`、`demo-personal`，显示为 Person-1、Personal-Identity-1，新增 demo-work / Work-Identity-1。用途身份的上级使用原 `owner_id`，不另加同义归属字段：

```json
{"id":"demo-work","name":"Work-Identity-1","kind":"persona","owner_id":"demo-team","responsible_identity_id":"demo-player","function_description":"工作用途身份 / Work purpose identity"}
```

主表八列为名称、类型、功能说明、上级身份、直接账号、直接设备、直接AI、备注。主表只计算该行身份直接拥有的对象；Person-1不把Personal-Identity-1或Work-Identity-1的对象混入自己的直接列。详情/编辑器共用基本、归属、联系、关联、补充、折叠机器六组。联系字段为独立的 `email-N`、`phone-N`，从-1开始，秘密掩码覆盖新增编号；已有secret/auth_key继续保留并掩码。

| 关系 | 唯一写入位置 | 只读显示 |
|---|---|---|
| 用途身份归属人员 | 用途身份 `owner_id` | 人员 `child_identities` |
| 账号直接归属身份 | 账号 `owner_identity_id` | 身份 `associated_accounts` |
| 设备直接归属身份 | 设备 `owner_identity_id` | 身份 `associated_devices` |
| AI直接归属身份 | AI `owner_identity_id` | 身份 `associated_ai` |

人员详情另外显示按子用途归属的账号、设备、AI，各目标前标明用途身份名称，例如 `Personal-Identity-1 → Laptop-1`、`Work-Identity-1 → CloudServer-1`。这些是明确分开的只读查询，不是人员直接拥有、自动归属传播或授权继承；查看仍进入原对象文件/记录。契约示例：

```json
{"ui":{"references":{"child_identities":{"identity":"identity","direction":"inverse","field":"owner_id","label_field":"name","role":"child_purposes"},"purpose_devices":{"identity":"device","direction":"inverse","field":"owner_identity_id","label_field":"name","role":"child_purpose_devices","via":"child_identities"}}}}
```

`via` 只能指向同契约中的直接反向关系，再查一次目标；不支持多层via、循环或递归图。`purpose_accounts`、`purpose_devices`、`purpose_ai`和所有其他反向字段都不保存为记录列表。窄详情栏会截断长关联名称，编辑器/查看菜单用于继续查看具体目标。

此前人员批仅调整五条教学归属：demo-account-email、Laptop-1归demo-personal；demo-account-cloud、CloudServer-1、demo-ai-codex归demo-work。本轮增加 Example-Company-1 → Development-Team-1 → Work-Identity-1；组织/团队仍用同一 identity 集合的 kind 区分，owner_id 表示上级，responsible_identity_id 单独指向 Person-1。个人身份归属不变，不继承授权；完整当前示例为15集合141条记录。

## AI 层级与应用实例

`L3_3-AIIdentities.jsonl` 用 parent_ai_id 表示上级 AI，owner_identity_id 仍表示所属人员/用途身份，两者独立。原 demo-ai-hermes 显示为 Work-AI-1，原 demo-ai-codex 显示为 Coding-Identity-1；原 ID、认证字段、运行模型映射及两条原执行绑定完整保留。示例为 Work-AI-1 → Coding/Review；Laptop-AI-1 → Document；CloudServer-AI-1 → Deployment/Monitoring；EdgeDevice-AI-1 → Local-Processing，共10条 AI 身份。

AI 主表七列为名称、功能说明、上级 AI、所属身份、直接执行设备、配置状态、备注。详情分为基本、归属、执行配置、服务账号、补充、默认折叠机器六组。直接绑定/设备与下级绑定/设备明确分开，后者带下级名称前缀；上级可逐层查看。循环关系查询通过实际文件和 ID 去重终止，不静默截断层数，不表示授权继承。active 仅表示配置状态，不能当作进程运行证据。

`L4_2-ExecutionBindings.jsonl` 同时作为应用实例的唯一存储，不另建重复实例表。右侧八列为：**名称｜AI 应用｜使用形式｜执行设备｜功能说明｜前置依赖｜后续关联｜备注**。application、usage_form 由 environment_id 引用目录的字段显示，只读、不重复保存；前置依赖显示该应用使用配置，后续关联显示原 model_id 指向的模型。所属 AI、应用使用配置、设备、模型、账号、服务与原执行策略仍可在分组详情/编辑器查看；没有人为生成另一份前后关系列表。

七条新增实例分别为 ClaudeCode-VSCode-1、Junie-JetBrains-1、Codex-CLI-1、OpenCode-CLI-1、OpenClaw-Gateway-1、OpenCode-CLI-2、Codex-Desktop-1，使用原批准的设备/模型/账号关系。全部为 draft、read_only、2020年已过期，不生成可执行代理路由或新授权。两条原运行绑定未改，缺少新展示字段时显示为空，不能把它们偷偷迁成新的运行模型。

| 权威字段 | 来源 / 显示 |
|---|---|
| binding.ai_id / device_id | AI 身份 / 执行设备 |
| binding.environment_id | 应用使用配置目录；应用、形式和宿主只存目录 |
| binding.model_id | model-service组合记录的稳定ID；不是发给provider的实际模型ID，不保证应用兼容 |
| binding.service_account_id | 只读派生模型服务选择的密钥所属账号，不再保存新实例账号覆盖值 |
| 新实例访问来源 | binding.model_id → model-service.credential_id → credential.app_id → app.service_id；无密钥的本地配置可仅填部署设备 |
| service_entry、反向查询及摘要列 | 计算字段，只读不落盘；查看仍进入实际记录 |

应用目录19条形式示例覆盖 Claude Code、Codex、OpenCode、Cursor、Windsurf、GitHub Copilot、Junie、Gemini CLI、Gemini Code Assist、Cline、Roo Code、Aider、Hermes、OpenClaw、DeepSeek Harness。source_url 和 verification_state 保存本轮资料核对情况：Junie、Gemini Code Assist、Cursor未取得足够页面证据，DSH尚无确认链接，均为 unconfirmed；不把候选形式声称为已验证安装。Windsurf原官方文档跳转 Devin Desktop，保留用户讨论名称并标 source_redirected。其余依据官方文档或上游 README 核对使用形式，仍不代表版本、安装、模型/服务兼容或启动验证。Codex来源为其官方[上游说明](https://github.com/openai/codex)，Claude Code为[VS Code说明](https://code.claude.com/docs/en/vs-code)，其余具体链接在目录行。

目录全部为可编辑草稿资料；原6条单独模型草案已由下节18条模型服务记录替代，不保留旧文件。新增6个通用服务示例仍用于账号归属/部署资料，不保存组合目录的模型与API端点；服务账号使用虚构非空用户名、空密码。原 AI 的 model/provider/models_by_device 仍由现有运行逻辑消费；新目录/引用本轮只用于编辑与关系浏览，不双写、不安装、不加载模型、不发 provider 请求。

共享契约使用已有 field/label_field 引用显示标量，例如 `"application":{"identity":"execution-environment","field":"environment_id","label_field":"application"}`。跨一条真实关系的投影例如密钥的 `"belonging_service":{"identity":"app","field":"app_id","project":{"identity":"service","field":"service_id","label_field":"name"},"fallback_field":"service_id"}`；仅没有所属账号时读取直接服务，无效账号不回退。同实体反向查询可加 recursive:true 查询下级，via 可使用该关系查询下级对象；秘密、隐藏、删除或歧义目标不提供跳转。所有派生字段保持只读，并复用原修订/CAS、取消和秘密操作。

## 模型与服务入口共同编辑

`L2_2-ModelServices.jsonl`是唯一模型服务配置目录，identity为model-service；每条记录是某个模型经某个服务入口访问的资料。主表八列：**名称｜模型｜服务来源｜服务入口｜功能说明｜前置依赖｜后续关联｜备注**。七组详情为基本、模型资料、服务入口、访问/前置依赖、后续关联、补充备注、默认折叠机器。model_display/model_family面向人；本记录的model_id是实际请求模型标识，目前全部明确为`<set-actual-model-id>`，必须人工核实填写，不能将示例当作已可执行配置。应用绑定的model_id则引用此组合记录的稳定id，角色不同；原运行绑定和AI运行模型字段不改。

```json
{"entity":"model-service","id":"modelsvc-qwen-local","name":"Qwen-Local-1","model_display":"Qwen","model_family":"Qwen","model_id":"<set-actual-model-id>","service_source":"self_hosted","deployment_location":"local","api_base_url":"http://localhost:11435/v1","documentation_url-1":"https://localhost/docs","deployment_device_id":"EdgeDevice-1","state":"draft"}
```

以上为字段示意，复制新记录时仍应保留实际集合中的v/rev/op/时间等修订字段。service_source为official/aggregated/self_hosted，deployment_location为local/cloud。api_base_url为唯一可编辑地址，service_entry只读派生host[:port]，不保存第二份主机。documentation_url-N从-1开始独立增删；访问选择credential_id和部署设备deployment_device_id可选，未填密钥的本地模型有效。access_account/access_provider由密钥引用只读派生；prerequisites仅汇总密钥、派生账号和设备原引用，subsequent_associations按binding.model_id反向查询应用实例，不存第二份列表。

契约局部声明如下；完整契约仍复制本目录的实际行：

```json
{"ui":{"link_fields":["api_base_url","documentation_url-*"],"url_host_fields":{"service_entry":"api_base_url"},"summary_fields":{"prerequisites":["credential_id","access_account","deployment_device_id"]},"repeatable":[{"group":"service","label":"添加文档链接 / Add documentation link","fields":["documentation_url"]}],"operations":["copy","reveal","view","remove","open"]}}
```

同一主详情提供复制、声明网页的打开、引用查看、秘密显隐；修改/删除仍在共享二级草稿窗口，新增文档行自动带复制/打开/删除，引用删除只移除字段，不删除目标记录。http/https且主机有效才允许打开，file/javascript/脚本/控制字符/带userinfo地址拒绝；读取秘密或隐藏字段不会生成网页动作。复制秘密继续使用既有确认/审计/剪贴板清理；保存统一追加修订/CAS，取消不落盘。主窗口不因查看或点击详情直接删除数据。

18条示例覆盖GPT官方/聚合、Claude Opus/Sonnet/Haiku、Gemini Pro/Flash、DeepSeek Chat/Reasoner、Grok、Mistral/Codestral、Qwen、Kimi、GLM、本地Llama/Qwen、云端自托管DeepSeek。只使用系列名称，不猜版本ID/能力。DeepSeek与Kimi公开文档本轮确认基础URL；Qwen文档可读但完整endpoint仍未确认，其他资料请求403/超时/失败或未足以确认端点，verification_state如实保留。localhost/example.com是合成地址，不代表本机安装或运行服务。每条实际模型ID都待填，示例应用关系不保证兼容，目录不会自动生成路由/授权。

通用L2-Services继续表示服务/提供方实体与账号归属；模型入口只在ModelServices共同编辑，不将API端点偷偷分回另一处。应用详情中原service_entry显示名称改为“账号所属服务”，与组合目录的API入口区别开来。原两条运行绑定及三份已有业务工作区保持；临时生成仍为2份代理配置、0授权。真实用户资料和SSH设计未随模型服务批次改动；服务密钥随后按下节批准方案实施。

## 服务密钥与唯一访问关系

实际集合为 L0_2-ServiceKeys.jsonl，一条记录保存一把 API Key、Token 或 PAT。主表七列：**名称｜密钥类型｜所属服务｜功能说明｜前置依赖｜后续关联｜备注**。八组详情为基本、密钥内容、所属关系、使用说明、管理/文档链接、后续关联、补充、折叠机器。秘密仅使用原 secret 字段；不再另存 secret-1 或第二份密钥。

| 权威字段 | 含义与只读展示 |
|---|---|
| credential.app_id | 所属账号；复用原账号引用，不新建 owner_account 字段 |
| app.service_id / owner_identity_id | 密钥所属服务和账号所属身份的来源；界面只读推导 |
| app 的 owned_keys | 按 credential.app_id 反查多把密钥，不保存名单 |
| app.credential_id | 本账号选用的凭证，与“所属密钥”方向和用途不同 |
| model-service.credential_id | 模型服务选用密钥；访问账号/提供方从该密钥推导 |
| 新 binding.model_id | 选模型服务；账号/提供方沿同一访问路径推导，不另填覆盖值 |
| credential.service_id | 原写入/认证/生成器仍消费的运行时引用，保留在折叠机器组；本轮没有消除这个存储约束 |

没有所属账号的自托管 Token 可直接引用 service_id；填了无效、删除或歧义账号不会悄悄显示另一个服务。已有密钥的 service_id、app_id、owner/identity、秘密和稳定 ID 完全保留，只给原三条密钥增加展示名称。未选择密钥的本地模型仍可使用部署设备和本地 API 地址；聚合模型未示范密钥时显示空，不冒用官方密钥。只读展示不能改变现有运行时服务字段；本轮不是运行时规范化迁移。

~~~json
{"entity":"credential","id":"demo-key-openai-1","name":"OpenAI-Key-1","kind":"api_key","app_id":"demo-account-official-1","service_id":"demo-service-official-1","owner_identity_id":"demo-work","secret":"DEMO","function_description":"应用交互 / Application interaction","management_url-1":"https://console.example.com/keys","documentation_url-1":"https://docs.example.com/keys","state":"draft"}
~~~

这是关系示意，新增时保留实际行的 v/rev/op/时间等修订字段。OpenAI-Key-1/Key-2归同一 OpenAI-Account-1但用途不同；Anthropic-Key-1供Opus/Sonnet/Haiku三个模型服务引用；DeepSeek-Key-1供Chat/Reasoner引用；CloudInference-Token-1无账号、直接归Cloud-SelfHosted-1。复用原GitHub/Gitea记录作为GitHub-PAT-1、Gitea-PAT-1，不改其原值或绑定；原通用AI Key显示为Existing-API-Key-1。当前共8条服务密钥、15集合141条记录，新增秘密均为DEMO，新密钥为draft，不增加placement、授权或代理路由。

管理链接-N、文档链接-N分别从-1开始增删，新增行自动有复制/打开/删除。秘密默认掩码，复制保留确认/审计/剪贴板清理，显示/隐藏复用同一共享动作。删除可选字段只改编辑草稿；不删除关联目标，也不调用平台撤销。平台权限说明和到期备注仅为资料，不进行平台授权、续期、有效性探测、计费或轮换。统一保存追加修订/CAS，取消不落盘。

契约 through 只指定目标记录契约里一个已有引用名，例如模型的 access_provider 引用密钥 belonging_service，应用实例再沿模型 access_provider 读取；不支持表达式、脚本或另存链条。直接/反向关系均复用同一个解析器，每跳检查秘密、隐藏、删除和歧义，按实际文件/ID/字段防止循环。派生账号、提供方和反查列表均只读不落盘。

Git助手实际 helper 配置在另一个同级工作区，本凭证夹没有加载它；因此本页只能反查当前已加载账号与模型服务，不能宣称已列出所有Git用途。不会隐式读取真实Git配置或用户home，也不手填第二份used_by列表。现有临时生成仍仅2份代理配置、0授权；三个已有业务目录不覆盖。

## SSH 密钥、系统登录账号与设备服务

SSH 资料仍在现有四个集合中，共享表格、详情和二级编辑器。L0_1主表六列：**名称｜凭证类型｜功能说明｜前置依赖｜后续关联｜备注**；原共享密码保留，暂未重做密码设计。

~~~text
Work-Identity-1
├─ SSH-Key-1（文件持有设备 Host-1）
│  ├─ CloudServer-Deploy-1（deploy）→ CloudServer-SSH-1 → CloudServer-1
│  └─ EdgeDevice-Operator-1（operator）→ EdgeDevice-SSH-1 → EdgeDevice-1
└─ SSH-Key-2（独立管理员密钥）
   └─ CloudServer-Admin-1（admin）→ CloudServer-SSH-1 → CloudServer-1

Cloud-Account-1 → 管理 CloudServer-1（云平台账号，独立于以上系统登录账号）
~~~

原云平台账号显示名仍是Cloud-Account-1，角色对应讨论中的CloudProvider-Account-1；不为匹配示意名改动其原记录。设备的managing_account-1继续指向它。SSH-Key-2另作为CloudServer-Deploy-1的一条补充关联密钥示例；这仅表示资料关系，没有自动尝试、顺序或失败回退。

| 集合与权威字段 | 含义 |
|---|---|
| L0_1-Credentials：ssh_key | 唯一私钥来源：凭证夹keys/下简单文件名或keys/文件名，不接受任意磁盘路径 |
| L0_1：owner_identity_id、holding_device_id | 所属用途身份、私钥文件持有设备；后者不是远程登录目标 |
| L0_1：passphrase、public_key、user_key_fingerprint | 可选口令掩码；公钥/用户指纹仅登记且未验证，不解析或计算 |
| InfrastructureAccounts：service_id、username-1 | 登录服务与系统用户名，账号专用密码仍保存在本账号secret-1 |
| InfrastructureAccounts：credential_id | 原选用凭证，作为第一把／选用密钥，保留现有语义 |
| InfrastructureAccounts：additional_credential-N | 额外关联，不重复保存选用凭证清单、不提供自动执行策略 |
| SSH服务：deployment_device-N | 真实部署设备引用；账号目标设备沿此关系只读显示 |
| SSH服务：protocol、port、device_address_field | ssh、22、明确选择的设备地址字段，如/network/domain-1 |
| SSH服务：resolved_address | 按选定设备/字段只读显示地址，不保存复制值；多设备、缺失、秘密、隐藏或歧义时为空 |
| SSH服务：server_host_fingerprint | 可选登记的服务器主机指纹，与用户密钥指纹不同，未自动校验 |

新增两条SSH草稿使用ssh_key demo_ssh_work_1/demo_ssh_work_2，这两个文件不存在，未创建私钥；UI中私钥内容不可读。原demo-cred-ssh仅增加展示name Existing-SSH-Key-1，ssh_key demo_id、host/username、owner/identity/service和其他运行字段全保留，不能把原个人密钥偷偷改为工作身份密钥。新密钥不复制目标地址、用户名或保存inline私钥；持有设备只是资料，不提供文件传送或多机路径映射。

新增CloudServer-SSH-1选择CloudServer-1的/network/domain-1，显示demo.example.com；EdgeDevice-SSH-1选择EdgeDevice-1的/network/internal_ip-1，显示新增的合成资料192.0.2.40。EdgeDevice原network为空，仅添加这一编号资料字段；不修改原运行endpoints/hostname，也不与旧执行端点双写。其他独立服务仍用自己的显式网络资料，不自动套设备地址。

~~~json
{"entity":"service","id":"demo-service-cloud-ssh","name":"CloudServer-SSH-1","deployment_device-1":"CloudServer-1","protocol":"ssh","port":22,"device_address_field":"/network/domain-1","state":"draft"}
{"entity":"app","id":"demo-login-cloud-deploy","name":"CloudServer-Deploy-1","username-1":"deploy","secret-1":"","service_id":"demo-service-cloud-ssh","credential_id":"demo-ssh-key-1","additional_credential-1":"demo-ssh-key-2","owner_identity_id":"demo-work","state":"draft"}
~~~

以上为关系示意，复制记录时保留实际v/rev/op/时间等修订字段。账号仍使用统一五列表格，目标设备/选用密钥/补充关联在共享分组详情。密钥后续账号、服务后续登录账号、设备部署服务均从原引用反查，不手写used_by列表。新2密钥/3账号/2服务共7条均draft，仅DEMO口令，最终15集合141条记录；不增加placement、授权或代理路由，临时生成仍2份代理配置、0授权。

契约小型投影声明如下：reference必须是本契约已有引用名；field_from只能读取当前行明确选择的目标字段名。没有表达式或地址自动选择。

~~~json
{"ui":{"references":{"deployed_devices":{"identity":"device","field":"deployment_device-*","label_field":"name"}},"value_fields":{"resolved_address":{"reference":"deployed_devices","field_from":"device_address_field"}}}}
~~~

多个不同部署设备、任一非空部署引用缺失/删除/歧义、所选地址字段缺失或为对象时，不显示猜测地址。选择设备的其他地址字段立即刷新只读显示；保存不写resolved_address。设备引用可查看原记录，地址可复制，ssh地址不会获得HTTP Open按钮，更不启动ssh.exe。文档链接-N复用复制/HTTP(S)打开/删除，测试未打开外部链接。可选口令沿用确认复制、掩码/显示/隐藏和审计；所有编辑统一保存追加修订/CAS，取消不落盘。移除本地关联或墓碑不撤销远程公钥。SSH连接、生成密钥、部署公钥、远端账号修改仍未实施。

## 配置与执行边界

这 15 份 JSONL 是实际加载输入，并非只用于展示的别名。选择账号行可以显示、编辑现有字段；不会因新增购物/金融等 category 自动获得交易或远程设备能力。金融示例只管理登录资料；服务 API 未补齐、无授权事件，代理与 Git 草稿不能视为已可执行。

授权、代理和 Git 仍在各自同级功能目录中。初始化仅创建缺失文件，不替换已有工作区或自动签发、应用、启停。左侧设备 ID.jsonl 是设备分组标签，权限磁盘使用编码分区、代理一实例一文件、Git 使用 helpers-device-ID.jsonl。

## 契约更名

当前入口为 folder-contract.jsonl，行标记为 kind:folder-contract，v 仍为 1。仓外维护者需在离线副本将旧 ui-contract.jsonl 改为新名称，并把每行 kind 改为 folder-contract；字段映射和业务值保留。没有旧名回退或双写。实际 JSONL 改名也必须同步契约 file；引用依赖稳定 ID。

## 独立／共享口令与实际引用

L0_1-Credentials.jsonl继续使用六列表格：名称、凭证类型、功能说明、前置依赖、后续关联、备注。每条记录只保存一个secret，账号专用密码／恢复码／PIN／OTP仍放在账号中。相同字符串不代表应合并为共享口令，不扫描或合并秘密值。

| 示例 | 权威关系 | 资料边界 |
|---|---|---|
| Shared-Password-1 | Host-Maintenance-1、Edge-Maintenance-1各自credential_id引用它，secret-1空 | 保留原demo-cred-shared-password的Person-1归属、原secret/host/username；只改善名称、说明、文档和备注 |
| WiFi-Passphrase-1 | Office-WiFi-1服务的credential_id引用它 | 网络服务仅资料示例，不配置／连接网络 |
| Archive-Passphrase-1 | 无后续引用，Personal-Identity-1所属 | 独立保存，备注交代归档，不新增文件／制品管理或解密功能 |

维护账号仍在基础设施账号集合，五列表格不变；Host通过新Host-Maintenance-Service-1部署引用，Edge复用已有EdgeDevice-SSH-1。目标设备沿原账号service_id→服务deployment_device-N派生。账号中的credential_id是选用凭证，密钥所属账号和账号选用凭证仍是不同关系；新教学账号只选共享口令且不填写重复的内联密码。原账号密码、SSH选用/补充关联均不改。现有通用编辑器不自动清空矛盾配置、不改变运行时选择优先级，用户编辑其他账号时仍需按认证用途选择一个来源；本轮不建立新的通用认证策略引擎。

凭证后续账号按credential_id和additional_credential-N反查；后续服务按service.credential_id反查；列表不手填，不声称跨未加载工作区完整。归属身份不授予读取／执行权限，原grant机制仍独立。服务选用口令是资料引用，不自动成为服务运行配置。

详情口令内容独立成组，SSH密钥资料默认折叠；已有通用编辑器仍允许展开其他可选资料，本轮未新增条件渲染。普通口令默认掩码，复制仍经过原确认、审计和倒计时；显示／隐藏复用共享按钮。管理链接-N、文档链接-N独立添加，新增行自动有复制／HTTP(S)打开／草稿删除；不执行链接测试。可选行删除/关联移除在二级编辑统一保存，取消不写，修订/CAS保持；本地改动或墓碑不会同步更改或撤销外部密码。

当前15集合147条虚构记录，新增2口令、2维护账号、2服务均draft/DEMO，原SSH和服务密钥值保留。无需运行部署、授权、新增placement或自动轮换。现有原两条代理配置生成和0授权保持。新增配置由folder-contract.jsonl声明，无新增产品源码。
