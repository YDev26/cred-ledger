# permissions-directory-1：按执行设备分文件的授权适配

本页说明当前授权目录、事件字段、写入与离线适配方式。核对日期：2026-11-26。实际验证及开放项见 [STATUS](../log/STATUS.md) 和[执行回执](../log/STRUCTURE-EXECUTION-RECEIPT.md)；本文不代表已迁移用户数据。

## 1. 版本和目录归属

`permissions-directory-1` 只命名授权存储目录布局。凭证行仍为 v3；凭证夹 `folder-contract.jsonl` 仍为 v1；工作区 UI definition 仍为 v1；grant 事件的 `schema_version` 仍为 `1`。不得新增 v4 envelope、改写事件版本或凭空补字段。

`--grants` 可显式传单个授权文件，或传一个专用权威目录。目录模式读取其中的设备授权文件，`definition.jsonl` / `folder-contract.jsonl` 是 UI 元数据，不参与授权判定。普通凭证集合仍由凭证夹的源契约管理，不把授权事件当作普通凭证行编辑。

```text
permissions_management/
  definition.jsonl
  folder-contract.jsonl
  device-6e6f64652d61.jsonl
  device-6e6f64652d62.jsonl
  unscoped.jsonl
```

上例设备分别为虚构的 `node-a` / `node-b`。加载器接受空授权目录和空分区文件；工作区初始化可按凭证目录中已有设备建立空分区，并可将源目录已登记的 grant 历史按原设备分区复制到尚不存在的目标文件。它不会据设备记录签发新 grant，也不会覆盖已有分区。每个非空 `execution_node_id` 按其完整 UTF-8 字节逐字节转为小写十六进制，文件名为 `device-<hex>.jsonl`；设备 ID 最多 100 个 UTF-8 字节。大小写不同的 ID 不合并。明确为空的人工授权放入 `unscoped.jsonl`；AI 授权必须有设备 ID。不得从当前机器名、资源 host 或凭证夹位置猜测设备。

人工空设备是一个明确的空值，只匹配同样为空设备的人工请求；不会匹配任意非空设备。`unscoped` 不是通配、免认证或 AI 回退分区，其他主体、资源、动作、时间及可信管理入口检查仍照常执行。

目录只扫描直接子项中的 `.jsonl`，跳过 `definition.jsonl`、`folder-contract.jsonl`；其他 JSONL 文件必须符合设备分区命名并为普通文件。`presentation/GrantNotes.jsonl` 是单独子目录中的展示资料，不参与授权判定。目录聚合逐文件读取，不提供跨文件原子快照。

文件名映射可用以下 Node 片段核对；它只计算虚构名称，不读写文件，也不是迁移工具：

```javascript
function partitionName(node) {
  if (typeof node !== 'string' || node.includes('*')) throw new Error('invalid_node');
  const bytes = Buffer.from(node, 'utf8');
  if (bytes.length > 100) throw new Error('node_too_long');
  return bytes.length ? `device-${bytes.toString('hex')}.jsonl` : 'unscoped.jsonl';
}
console.log(partitionName('node-a'));
```

GUI 从当前所选工作区的 `permissions_management` 读取，不应假定为可执行文件旁目录；当前向导创建个人 `creds`／`RunWorkspaces`，显式参数仍按[配置来源](../design/engineering/CRED-CONFIGURATION-OWNERSHIP.md)解析。Node 配置的 `grants` 和 Broker 的 `--grants` 必须指向同一个绝对权威目录。Node 未显式配置时使用其凭证夹下的 `permissions`，与 GUI 工作区可能不同；接入部署应配置同一路径。不要保留旧 `folder/grants.jsonl` 作为第二权威源或自动回退。跨功能版本／输入总表见[统一契约参考](CRED-JSONL-CONTRACT-REFERENCE.md)。

## 2. 事件字段和授权语义

以 [事件解析器](../../src/pipeline/L3_2-Permissions/L4_2_1-Grants.cpp)、[类型](../../src/pipeline/L1-Core/L1-GrantTypes.h) 和 [动作词表](../../src/pipeline/L1-Core/L1-GrantVocabulary.h) 为准。下表描述序列化事件，不是请求参数或新 schema。

| 字段 | issue | revoke |
|---|---|---|
| `schema_version` | 整数 `1` | 整数 `1` |
| `event_id` / `id` | 唯一事件 ID / grant ID，非空字符串 | 新事件 ID；原 grant ID |
| `rev` / `op` / `state` | `1` / `issue` / `active` | `2` / `revoke` / `revoked` |
| `prev_event_id` | 必须出现，值为 `null` | 原 issue 的 `event_id` |
| `authority_id` / `authority_epoch` | 非空字符串 / 非负整数 | 保持原 issue 值 |
| `subject_type` / `subject_id` | `human` 或 `ai` / 非空字符串 | 保持原 issue 值 |
| `run_id` | 必须出现；AI 为非空字符串，human 可为 `null` | 保持原 issue 值 |
| `execution_node_id` | 必须为字符串；AI 非空，human 可空；最多 100 UTF-8 字节 | 保持原 issue 值和分区 |
| `resource_type` / `resource_id` | `credential` / 非空且不含 `*` 的 ID | 保持原 issue 值 |
| `actions` / `constraints` | 非空合法动作数组 / 对象 | 保持原 issue 值 |
| `issued_by` | 含 `subject_type`、`subject_id` 的对象；类型为 human/ai，ID 非空 | 保持原 issue 值 |
| `issued_at` / `expires_at` | RFC3339 UTC 时间，后者严格晚于签发及生效时间 | 保持原 issue 值 |
| `not_before` | 可省略或为 `null`，按 `issued_at` 生效；有值时不得早于签发 | 保持原生效时间语义，不在迁移时补写 |
| `reason` / `note` | reason 非空；note 可省略、null 或字符串 | reason 保持原值；note 不用于放宽授权 |
| `revoked_at` / `revoked_by` / `revoke_reason` | 省略或为 `null` | 必填；撤销 UTC 时间不得早于签发；撤销人对象同 issued_by；原因非空 |

动作仅为 `read_metadata`、`read_secret`、`use_credential`、`proxy_exec`、`modify_resource`、`modify_grant`。解析支持某动作不等于请求入口允许执行；例如 AI 默认不得直接 `read_secret`。数组项必须为非空字符串，不得重复或含 `*`。不认识的顶层字段或 constraint 字段会拒绝。

| `constraints` 字段 | 规则 |
|---|---|
| `metadata_fields` | 可选；`read_metadata` 时必须有非空数组 |
| `operation_ids` | 可选；`proxy_exec` / `use_credential` 时必须有非空数组 |
| `models` | 可选非空数组；有值时限制模型范围，迁移不得删除或扩大 |
| `resource_revision` | 可选非空字符串；保留原修订约束 |

未使用的可选 constraint 可省略或为 `null`；提供数组时必须非空。不要给模型收窄操作补空数组表示“不限”，也不要为了适配新文件名改 ID、能力、有效期或审计信息。

## 3. 写入和 CAS

### 权限页浏览与操作

左侧按授权使用方执行设备显示 `node-a.jsonl` 等可读名称，每项对应一份实际 `device-<hex>.jsonl` 分区，空设备显示未指定设备分区；显示名不改变事件内容。右侧复用统一列表与详情，打包默认列为昵称、功能说明、前置依赖、后续关联、类型、可用凭证、允许操作、状态、ID、备注；本地显式展示声明优先。字段和动作仍由 JSONL 配置，`definition.jsonl` 不作为业务表显示。

“显示历史”关闭时，只显示事件链有效、未撤销且在生效时间内的签发条目；打开时显示全部事件条目，包括撤销、过期、尚未生效及历史事件。筛选不写入、不恢复授权。状态随页面刷新更新，只描述授权生命周期；实际请求仍须通过原有主体、设备、绑定、动作、约束及authority检查，表格中的凭证关联不代表任意请求均可执行。

执行身份和凭证名称从当前凭证来源按稳定 ID 关联；找不到时保留 ID 并标未解析。AI 应用关联按 grant 的 `subject_id`、`execution_node_id`、`run_id` 精确匹配未删除、引用字段可读的 `ai-binding`，可显示一个或多个匹配；找不到才显示未关联。它是资料关联，不证明绑定当前可执行，也不把账号 `app` 当作执行应用。昵称、编号备注和文档链接另写 `presentation/GrantNotes.jsonl`，不修改 grant 事件。

签发、续期、撤销和模型收窄使用专用二级授权工具与事件 writer；续期产生独立新 grant，旧 grant 按原有效期保留，收窄则撤销旧 grant 并签发更窄替代项。授权事件不进入普通 JSONL 修订编辑器，不能通过恢复旧行撤销一次撤销。

### 事件写入

同一 grant 的 issue 与 revoke 必须在同一设备文件。续期产生的新 grant、模型收窄产生的替代 grant 也保持原执行设备；收窄的 revoke + issue 在同一文件中替换提交。目录 writer 先持有 store 锁检查全局 ID，再持有目标文件锁并核对尾事件 CAS；这是遵守同一协议的写入者之间的协调，不能阻止外部程序直接改文件。

目录没有全局 `tail_event_id`。`--expect-empty` 指目标设备文件为空；`--expected-event-id` 指目标设备文件最后一条事件，而非目录中按文件名最后读取的事件。向目录签发/撤销时由写入模块定位分区；显式单文件 `--grants` 仍是底层入口，调用方必须遵守同样的事件和唯一性规则，不能混用两套权威源。

先用只读 `grant-list` 获取目标分区尾事件。下面路径与设备均为虚构示例；第一条列出整个目录，第二条只选择 `node-a`：

```powershell
.\build\vs\bin\Debug\cred.exe grant-list --grants D:/synthetic/output/permissions
.\build\vs\bin\Debug\cred.exe grant-list --grants D:/synthetic/output/permissions --node node-a
```

结果为 JSON：`ok` 表示加载和事件链检查成功；`items` 中每项含 `issue` 及可选 `revoke`，覆盖历史与已撤销项，不等于当前允许清单；`partitions` 中每项含 `path`、`tail_event_id` 及可确定时的 `node`。选定但尚不存在的设备文件返回空 items 和该分区的空尾事件。人工空设备可用末尾不带值的 `--node` 显式选择；省略 `--node` 才表示列出全部分区。

取匹配 `path` / `node` 的 `partitions[].tail_event_id` 用于 CAS。空尾表示目标分区尚无事件，可选择 `--expect-empty`；非空时传 `--expected-event-id`。列表命令先验证整个权威目录，即使指定某设备，也不会忽略其他分区的冲突。成功 exit 0；usage 为 2，不可读/无效为 10，链冲突为 14。输出包含完整授权事件及路径，可能含敏感 reason/note/ID；仅在本机读取，不直接贴入公开审阅回执。`items` 是解析后的序列化投影，可能规范化可选字段，不作为原始历史转换源；转换仍保留原始行和值。

以下仅为备份副本中的 dry-run 命令形态，未在真实授权上执行。未传 `--apply` 不提交正式授权文件，但 writer 仍可能创建目录、锁文件并写入后删除候选临时文件，因此 dry run 不是纯只读操作。先创建专用输出目录，并核对 issue JSON 的设备分区及该分区尾事件；非空目标将 `--expect-empty` 换成准确的 `--expected-event-id`：

```powershell
.\build\vs\bin\Debug\cred.exe grant-issue --grants D:/synthetic/output/permissions --json-file D:/synthetic/issue.json --expect-empty
```

运行时指向目录不触发旧文件自动迁移、旧文件名回退或双写。变更 Node 配置及 Broker 启动参数属于部署应用步骤；先完成离线核对，再按现有部署授权执行。

## 4. 已有 v3 凭证夹的格式核对

目录适配只改变授权存储位置，不把其他集合升级成另一种格式。维护已有 v3 凭证夹时，先读取其 `folder-contract.jsonl`，逐集合保留原字段、关系和完整修订历史。当前解析规则见 [FolderModel](../../src/pipeline/L2-Common/L2_1-FolderModel.cpp)；历史数据模型可作背景，已删除的 v2/envelope 迁移命令不得作为当前工具使用。

可对照仓内无真实凭证的 [v3 凭证行](../../examples/creds-demo/L0_2-ServiceKeys.jsonl) 和 [v1 文件契约](../../examples/creds-demo/folder-contract.jsonl) 检查形状；这些虚构值只作格式参考，不复制进自己的授权或凭证数据。秘密字段机制详见 [实体内联秘密说明](../design/data/CRED-ENTITY-SECRETS.md)；其中历史命令及安全边界仍需以当前源码和对应回执核对。

| 层次 | 需要保持的内容 |
|---|---|
| 凭证夹文件契约 | 每行 `v:1`、`kind:"folder-contract"`，安全的 `file`、非空 `label` / `identity`、非空且无重复的 `key_fields`；每个顶层业务 JSONL 都登记，凭证夹需至少一个集合 |
| 秘密和展示 | 保持 `secret_fields`、`hidden_fields`、`readonly_fields`、`field_labels` 及 `auth` 映射；secret/readonly 不相交；映射为认证秘密的字段也必须属于 secret_fields，不能为了可见或可编辑而放宽 |
| 普通 v3 数据行 | 保持 `v:3`、`entity`、主键、`rev`、`op`、`state` 及原字段值；`entity` 与集合身份一致；保留 create/update/delete 历史，不压成当前快照 |
| 修订和时间 | `rev` 为正整数，同逻辑主键保持已有修订关系；`created` 为原本地日期，`created_ts` / `updated_ts` 为原 UTC 时间；保留 `origin`，不在文件重排时重置时间或增加假修订 |
| 关系和自定义字段 | 保持 credential/service/app/identity/device/placement/binding 的既有引用和自定义字段；不替换 ID、不生成未知实体或示例记录、不把服务目录变成秘密表 |

普通集合的契约 `row_version` 默认是 3；UI definition 等专用数据可由自己的契约声明 1，不能据此把凭证行降到 v1。发现旧 v1/v2 普通凭证 envelope 时停止并报告单独适配需求，不只改 `v` 数字冒充完成转换。授权事件则始终走 grant schema 1 解析器，不使用普通行的 `v/entity/op=create` 格式。

可在备份副本执行只读 `folder-check --folder D:/synthetic/credential-folder --strict` 核对登记、关系及问题；运行前核对当前 exe 支持的参数。该检查通过不证明秘密有效、远端可访问或迁移内容与源相等，转换仍需逐事件值与计数核对。

```powershell
.\build\vs\bin\Debug\cred.exe folder-check --folder D:/synthetic/credential-folder --strict
.\build\vs\bin\Debug\cred.exe grant-list --grants D:/synthetic/output/permissions --node node-a
Get-FileHash -LiteralPath D:/synthetic/output/permissions/device-6e6f64652d61.jsonl -Algorithm SHA256
```

保留各命令实际退出码，分别记录凭证夹检查和授权目录检查，不把其中一个当作另一个已通过。以上命令是复现步骤，本页未宣称已在用户仓外数据或 live 环境执行。

## 5. 仓外旧授权文件的离线转换

当前说明提供算法，不假称已有转换命令。先把源凭证夹与完整旧授权历史备份到独立位置，在新的输出目录 dry run；不能只复制当前有效 grant 或只保留最新行。

1. 记录源文件相对路径、字节数及 SHA-256。严格读取 UTF-8 JSONL：不含 BOM，每个非空行一个对象；拒绝重复 JSON key、非法字段和损坏数据，错误只记录行号/错误码，不回显行内容。
2. 按 grant `id` 建立完整事件链。拒绝重复 event_id、同 ID 多次 issue/revoke、缺失 issue、错误 prev_event_id、不可变字段或撤销时间冲突。合法的 issue 与其 revoke 共享 grant ID，不把这一对误判为重复 ID。
3. 从每个原 issue 的 `execution_node_id` 确定文件；AI 缺失或为空即停止，不从资源或 host 推导。human 明确空字符串归 unscoped；缺字段仍属非法。检查设备长度、通配符及同一事件链跨设备不一致。续期是独立的新 grant，按自己的原 issue 归属，不从 reason/note 猜测或新增关联字段。
4. 按原文件行序分组输出原事件行，保留 JSON 值、ID、时间、rev、撤销引用、约束和每分区内部相对顺序。不要通过重新签发或序列化默认值来“转换”。对每个目标文件重新解析和验证完整链，核对事件总数及逐事件值相等，检查目录全局 grant/event 唯一性及文件名映射。
5. 输出仅含计数和摘要的回执：源/目标文件数、issue/revoke/有效 grant 数、设备分区数、unscoped 数、每文件 SHA-256、失败行号/错误码、未验证项。值相等的核对在本机完成，回执不包含秘密、事件正文或敏感 ID。
6. 审阅 dry run 结果后，由明确授权的 apply 更新所有消费者到同一绝对目录。备份与核对完成后才移除旧凭证夹 folder-contract 中的 grants 集合条目，并将原旧文件移至运行目录外的历史备份；不删除历史，不保留运行时兼容回退。配置变更前后都核对 Node、Broker、GUI 实际所用路径。

## 6. 可复制给维护仓外凭证夹的 AI

```text
适配目标为 CredLedger permissions-directory-1。先只读审阅本地源契约和完整 grant 历史，再在我指定的备份/输出目录执行 dry run；本消息不授权修改 live 凭证、ACL、计划任务、真实 client home，或启动/停止代理。

读取项目 docs/manuals/CRED-JSONL-PERMISSIONS-DIRECTORY-1.md、当前 STATUS，并核对现行 Grants parser 和 GrantVocabulary。凭证行 v3、folder-contract v1、UI definition v1、grant schema_version=1 均不升级；不新增兼容代码、迁移 envelope 或自造字段。

保留全部 issue/revoke 事件及 JSON 值。每个 grant 按原 issue.execution_node_id 分组；device- 加完整 UTF-8 字节的小写十六进制，空 human 设备归 unscoped.jsonl。AI 无设备/无 run、错误链、重复事件/重复 issue、跨设备 revoke、超长设备、未知字段或转换扩权全部停止并报告。续期产生的独立 grant 按原 issue 处理，不解析 reason/note 推断关系。不要根据机器名、resource、host 猜设备。

人工空设备仅匹配空设备请求，不是通配。用 grant-list --grants DIR_OR_FILE [--node ID] 读取 items 及 partitions[].tail_event_id，CAS 使用目标分区尾事件，目录没有全局尾。输出含完整授权事件，只在本机核对，不直接公开。

只在隔离输出目录生成文件；逐分区维持原行序，逐事件核对值相等，重新验证事件链、目录唯一性和分区文件名。保留 secrets 在源 contract.secret_fields 中，不打印或附到回执。不得把清洗/重签发/扩大动作或时间范围当作转换。

其他凭证集合保留 v3 原行和全部修订，保留 folder-contract v1 的 key_fields、秘密/只读/隐藏规则、标签和 auth 映射，保持引用关系；不要迁移普通集合到新格式。发现旧 envelope 时单独报告，不调用已删除的 v2/v3 自动迁移命令，也不只改版本数字。

交付文件/事件/分区计数、源和每个输出文件 SHA-256、失败行号及错误码、未验证项和具体 apply 路径清单。列出 Node config.grants、Broker --grants、GUI 权威目录应统一成的同一绝对路径；不要启动运行时。apply 仅在我明确授权后执行，保留旧历史备份并移出运行目录，不双写、不做旧文件名自动回退。
```

本指南本身不证明迁移已执行或运行时已验收。当前合成检查和真实部署未验证项见 STATUS 与执行回执；早期目录适配证据保留在 [OPT-04 回执](../log/OPT-04-EXECUTION-RECEIPT.md)。
