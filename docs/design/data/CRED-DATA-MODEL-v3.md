# CredLedger 数据模型 v3（consumer-first）

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 历史模型及迁移证据，保留原文；旧 envelope／迁移命令已删除，不作为当前操作规范。当前集合／文件名见[目录设计](CRED-FOLDER-CONTRACT-DESIGN.md)，版本、输入及扩展步骤见[统一契约参考](../../manuals/CRED-JSONL-CONTRACT-REFERENCE.md)。

> 路径：`docs/design/data/CRED-DATA-MODEL-v3.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-DATA-MODEL-v3.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> 状态：2026-11-14 ｜ 类型：设计 + 迁移实现 + live 已切换；已补 services/apps 拆分、账号字段、`created_ts` 与本地时间显示。
> live `D:\Backup\creds` 已是 v3；旧夹归档为
> `D:\Backup\creds-v2-2026-11-13`。运行单见
> [CRED-V3-MIGRATION-2026-11-13.md](../../log/history/CRED-V3-MIGRATION-2026-11-13.md)。
> 已并入 ROUND-06：主脑持全量值、本轮不加密、两机发布规则为流程约束。
> **placements 已拍板采用方案 A（独立文件）**。
> 子设备范围：`host-b-01` / `host-c-01` / `seoul-01` / `seoul-02`；首尔-02 metadata 待补。
> 目标：按“谁读、能提供什么”重新分层，减少重复；同时容纳人的身份、AI 身份、设备/云主机、服务 key（AI/搜索/云）与游戏账号。

## 1. 消费者矩阵

| 文件 | 主要消费者 | 提供什么 | 写入者 |
|---|---|---|---|
| `Game.jsonl` | 游戏自动化、人 | 游戏账号/密码/平台/区服/拥有关系 | 人、自动化 |
| `services.jsonl` | 人、助手 | 服务/提供方目录（GitHub、Gitea、SSH、Steam、微信…）；无 secret | 人、助手 |
| `apps.jsonl` | 人、助手 | 应用账号（404Player@GitHub、微信、Steam 小号…）+ secret/auth_key + category | 人、助手 |
| `identities.jsonl` | 人、AI | 人的 person/persona 身份 + 可选认证 key | 人 |
| `ai-identities.jsonl` | AI、人 | AI agent 身份/模型/能力/权限 + 可选 secret/auth_key | 人、AI |
| `ai-bindings.jsonl` | AI、人 | AI × 机器 profile/scope/run | 人、助手 |
| `devices.jsonl` | 人、AI | 设备/云主机稳定 id、用途、实例号、策略 + 可选设备密码/指纹 | 人、AI |
| `credentials.jsonl` | 提取器、AI、人 | 所有凭证 + service_id/app_id/identity_id 关联 | 人、助手、脚本 |
| `placements.jsonl`（已定） | 提取器、人 | 哪台机器有/能用哪份凭证；可带可选协议 secret/auth_key | 人、助手、脚本 |
| `grants.jsonl`（独立） | 提取器、AI、人 | 谁在哪个节点/run 能对哪条资源做什么 | 人（经可信入口） |
| `audit.jsonl`（夹外） | 人、AI 只读 | 谁/何时/用哪条/结果 | 运行时 |

关键判断：

- 唯一需要机器直接读取的认证文件是 `credentials.jsonl`（git/Gitea/SSH/AI 提取器）。
- `services.jsonl` 是“服务/提供方目录”（GitHub、Gitea、SSH、Steam、微信…），不含 secret；
- `apps.jsonl` 是“应用账号”（404Player@GitHub、微信、Steam 小号…），`owner_identity_id` 指向人，`service_id` 指向服务，`category` 为 life/work/study/social/...；可带 `secret`/`auth_key`。`api_key` 仍属于 credentials/服务，不放在 app。
- 所有权链：`identities`（人）→ apps/devices/credentials；引用链：services ← apps ← credentials，详见 [实体关系](CRED-ENTITY-RELATIONS.md)。
- `devices.jsonl` 是“机器/云主机目录”，供人和 AI 了解每台机器用途、找关联 key、管理硬件；可带可选的 `secret` 设备密码和 `fingerprint` 认证指纹。
- `identities.jsonl` 是人的 person/persona 目录；可带可选的 `auth_key` 自定义认证 key。
- `Game.jsonl` 是独立领域，给游戏自动化用；不强行并入通用 credentials。
- 实体内联秘密是**手动/协议认证材料**；当前不会被 Git/SSH 提取器或 placements 执行逻辑自动读取。broker 读取 `ai-identities.auth_key` 做请求 HMAC，并在 `http.request`/`git.ls_remote` 内部使用 `credentials.secret`；其他实体内联 secret/auth_key 仍不自动进入 broker/提取器。详见 [实体内联密码字段](CRED-ENTITY-SECRETS.md)。
- placements / ai-bindings 是两方协议/策略记录，可以有可选的协议 `secret` / `auth_key`；字段默认可为空，不代表 broker 已经验 key。
- 旧 `accounts` 迁移进 credentials；当前**应用账号**在 `apps.jsonl`，credentials 用 `service_id`/可选 `app_id` 关联；`state=registered` 表示有账号但本机无值。
- **placements 独立已拍板（方案 A）**：设备副本事件不写含 secret 的 credentials 历史。
- `audit` 是主脑全量模型下的 P0 发现手段，必须在设计中有位置。
- `grants` 是独立授权集合，不塞进 credentials；schema/判定见 [CRED-GRANTS-v1.md](../access/CRED-GRANTS-v1.md)。
- 人的身份与 AI 身份分开：AI 需要自己的 agent 身份、权限、允许设备/app。
- 主脑（host-a-01）持全量凭证；本轮不加密；两机发布规则是**流程约束**，`CredHostPolicy` 继续拒绝 host-a-01 的 GitHub。安全目标从“藏住”改为“缩短暴露窗口 + 可审计”。

## 2. 目标文件结构（已定：方案 A）

```text
<凭证夹>/
  ui-contract.jsonl
  Game.jsonl            游戏自动化
  services.jsonl        服务/提供方目录（无 secret）
  apps.jsonl            应用账号（service_id + owner_identity_id + secret/auth_key）
  identities.jsonl      人的 person/persona
  ai-identities.jsonl   AI agent 身份
  ai-bindings.jsonl     AI × 机器绑定（profile/scope/run）
  devices.jsonl         设备/云主机/硬件
  credentials.jsonl     凭证元数据/值；service_id + 可选 app_id
  placements.jsonl      哪台机有/能用哪份凭证；可带可选协议 secret/auth_key
  grants.jsonl          授权事件（夹内/夹外待定）
audit.jsonl             夹外；各机本地 → 主脑汇总
```

### 2.1 为什么不折进 credentials

| 维度 | A：独立 placements（采用） | B：credentials.devices[]（否决） |
|---|---|---|
| 秘密历史繁殖 | 无 | 每次设备变动重写含 secret 行，历史多份值 |
| 设备查询 | 一次过滤 | 展开嵌套数组 |
| append-only 语义 | 清晰 | 秘密值与设备事件耦合 |

### 2.2 删除/合并

- `index.jsonl` → `credentials.jsonl`
- `accounts.jsonl` → `credentials.account_id/host/username/identity_id/service_id`；允许 `state=registered`
- `identities` 的 `kind=service` → 不再保留；服务定义归 `services.jsonl`，服务登录归 credentials
- `services.jsonl` 保留服务/提供方目录；`apps.jsonl` 只做应用账号；不在 accounts/credentials 里重复域名信息
- `presence.jsonl` → `placements.jsonl`（`usable_on[]`/`backup_only[]`）
- `audit.jsonl` 夹外，不在凭证夹同步范围内

## 3. credentials.jsonl（一个文件，按分类不拆文件）

### 3.1 核心字段

```text
id, kind, category, account_id, host, username,
secret, ssh_key, service_id, app_id?, identity_id, owner_identity_id,
env, scope, endpoint,
expires, issued_at, rotated_at, last_used_at, use_count, state,
auth{}, note, meta{}
```

- `service_id` 指向 `services.jsonl`（服务级凭证）；`app_id` 可选，指向 `apps.jsonl`（账号专属凭证）。
- 供应商能力由 `service_id` → `services.category` 承担；**不再使用 `provider`/`service` 字段**。
- `expires` 为 P0：必须有值，或显式 `null` + `rotation: not-applicable` + note。
- `last_used_at` / `use_count` 由机器写，进 `readonly_fields`。
- `state=registered` 允许账号存在但本机无值。
- `placements` 方案 A 时不在此文件放 `devices[]`；方案 B 时放 `devices[]`。

### 3.2 分类

- `kind`（凭证形态）：
  `password | token | pat | api_key | oauth_refresh | jwt | session | ssh_key | certificate | license | wifi | otp_seed`
- `category`（用途域）：
  `ai | search | cloud | device | service | code-host | social | life | other`
- `service_id`：指向 `services.jsonl` 的服务定义；`app_id` 可选，指向 `apps.jsonl` 的应用账号。
- 供应商能力由 `service_id` → `services.category` 承担；**不再使用 `provider`/`service` 字段**。
- `env`：AI/服务 key 的环境变量名，例如 `ANTHROPIC_API_KEY`。
- `scope` / `endpoint`：权限范围/接口地址。

示例：

| category | kind | service_id 示例 | 典型字段 |
|---|---|---|---|
| ai | api_key | `svc-anthropic` / `svc-openai` / `svc-deepseek` | `env=ANTHROPIC_API_KEY`、`scope=...` |
| search | api_key | `svc-serpapi` / `svc-brave-search` | `env=...`、`endpoint=...` |
| cloud | api_key/token | `svc-tencent-cloud` / `svc-aliyun` | `service_id`、`scope`、`account_id` |
| device | ssh_key/certificate | `svc-openssh` / `svc-nas` | `ssh_key`、placements |
| code-host | pat/token | `svc-github` / `svc-gitea` | `host`、`username`、`scope` |
| service | password/token | 任意 service | `host`、`username`、`secret` |

### 3.3 placements / 设备存放（已定：独立文件）

```text
id, credential_id, device_id,
usable_on[], backup_only[],
store, store_kind, state(present|missing|registered|archived),
last_seen, note, meta{},
secret?, auth_key?  # 可选协议认证材料；默认可为空
```

- 一条 placement 主要描述“哪台机器有/能用哪份凭证”；可以带可选的协议 `secret` / `auth_key`，用于双方协议/防呆，但不被提取器自动使用；
- v3 写入优先用 `cred placement-upsert`（默认 dry-run，默认跳过已存在，`origin=hermes-authorized`）；它 canonical 化 device/usable_on/backup_only，不写 secret/auth_key；
- 设备增删副本不会写 credentials 的含值历史；
- `credential_rev` 是 placement 写入时的 credential rev 快照，可保留用于诊断；不作为授权判定依据；
- 机器提取器读 `credentials.jsonl` + `placements.jsonl` + `devices.jsonl`。
- `credentials.jsonl` **不再包含 devices[]**。

### 3.4 auth

契约 `auth` 继续映射 `host_field/username_field/secret_field/ssh_key_field`；不把 provider 字段名写进 C++。

## 4. 其它文件字段草案

### services.jsonl（服务目录，无 secret）

```text
id(svc-*), name, kind, category,
domains[], network{}, owner_identity_id?,
api? {
  endpoint_id, auth{model, header?, scheme?, query_param?},
  allowed_methods[], allowed_path_prefixes[],
  allowed_request_headers[], max_request_bytes?, max_response_bytes?,
  timeout_seconds?, allow_private_network?
},
state, note, aliases[], meta{}
```

- `api` 用于通用 HTTP RPC；`auth_model` 仍是人工登录模型，不复用。
- endpoint 指向 `network.endpoints[]` 的 `id`，必须 HTTPS。
- 详细教程：[HTTP RPC](../access/CRED-BROKER-HTTP-RPC.md)。

### apps.jsonl（应用账号）

```text
id(app-*), service_id(svc-*), owner_identity_id,
name, category(life|work|study|social|finance|other),
kind(account), username?, account_id?, email?, phone?,
secret?, auth_key?, pin?, otp_key?,
recovery_email?, recovery_phone?, recovery_codes?,
registered_at?, last_used_at?, expires?, tags?,
network?, state, note, aliases?, meta{}
```

- app 不存 `api_key`；API key 归 credentials/服务；
- 应用账号是 Game 同类的非游戏账号域；
- `owner_identity_id` 是人的所有权，`service_id` 是服务引用；
- email/phone/recovery/pin/otp_key 按 secret 掩码；详见 [账号字段模型](CRED-ACCOUNT-SCHEMA.md)。

### identities.jsonl（人）

```text
id, kind(person|persona), name, owner_id,
aliases[], domains[], state, tags, note, meta{},
auth_key?  # 可选自定义认证 Key
```

### ai-identities.jsonl（AI）

```text
id, kind(agent), name, provider, model,
owner_identity_id, capabilities[], scopes[],
allowed_devices[], allowed_apps[],
secret?, auth_key?, state, note, meta{}
```

- 可存可选的 `secret` 和 `auth_key`（身份/权限 Key）；没有 key 的 AI 身份只是声明，无法用于身份认证；
- API key 仍归 `credentials.jsonl` / 服务，不放在 AI 身份；
- B2 broker 已用 `auth_key` 做 HMAC、binding/run/device/operation 校验和进程内防重放；key 仍是同用户可读明文，4b 才能形成 OS 边界；
- AI 能用哪些 credentials 由 `ai-bindings.jsonl` + placements 展开成 exact grants；profile 不直接参与判定。
- 详见 [CRED-AI-MACHINE-MODEL.md](../access/CRED-AI-MACHINE-MODEL.md)。

### ai-bindings.jsonl（AI × 机器）

```text
id, ai_id, device_id, profile(full|manage|use_only|read_only),
scope(placed|explicit), resource_ids[],
run_id, operation_ids[], state, expires_at, note, meta{},
secret?, auth_key?  # 可选绑定协议认证材料
```

- 一行一个 AI × 机器绑定；
- `full` 不含 `modify_resource`；`manage` 才包含；
- `modify_grant` 永远只给 human；
- 由 `ai-plan`/后续 compiler 展开成精确 grants，判定器不读 profile。

### devices.jsonl

```text
id, name, kind(local|cloud|server|nas|retired),
platform, provider, region, instance_id,
addresses[], aliases[], owner_identity_id,
purpose, policy{}, hardware{}, state, note, meta{},
secret?, fingerprint?  # 可选设备密码/认证指纹；fingerprint 不是硬件序列号
```

### Game.jsonl

```text
id, owner_identity_id, service_id, service, platform, launcher, region,
name, username, account_id, email, phone,
secret, auth_key, pin, otp_key, product_key,
recovery_email, recovery_phone, recovery_codes,
registered_at, last_used_at, expires, tags, network, host,
state, note, meta{}
```

- `owner_identity_id` 指向人，`service_id` 指向 services；
- `service` 保留旧显示文本；
- email/phone/recovery/pin/otp_key 按 secret 掩码。

## 5. 设备身份与网络字段

原则：

- **key = 人分配的稳定 id**，不是硬件指纹/IP/域名；
- **设备 id 统一 `<name>-NN`**：`host-a-01`、`host-b-01`、`host-c-01`、`aliyun-gz-01`、`seoul-01`、`seoul-02`；
- 旧 id 保留在 `aliases`，`current_machine()` 的旧别名由 `resolve_device_id()` 解析；
- 云主机用 provider + region + instance_id 做稳定识别；
- `aliases` 放主机名、旧名字；**地址不进 aliases 当身份**；
- `hardware` 只作为可选元数据，重装/迁移变化不影响 key。

### 5.1 `network` 对象

地址必须分类型记录，不混在 `meta.address`：

```json
"network": {
  "hostname": "linux-seoul-02-sx",
  "public_ipv4": "192.0.2.23",
  "public_ipv6": "2001:db8::10",
  "private_ipv4": "192.0.2.12",
  "private_ipv6": null,
  "tailscale_ipv4": "192.0.2.14",
  "tailscale_ipv6": null,
  "domains": [],
  "exposure": "public",
  "public_services": ["gitea:3000"],
  "source": "hermes-round-07",
  "observed_at": "2026-11-13T09:00:00Z"
}
```

- `public_*` / `private_*` / `tailscale_*` 明确区分；
- `exposure`：`none|internal|public|mixed`；
- `domains` / `public_services` 是资产与暴露面记录；
- `source` / `observed_at` 标明来源与观测时间；
- 地址不是 key。

### 5.1.1 `network.endpoints[]`（共享明细）

`devices` / `apps` / `Game` 都可以有 `network.endpoints[]`；一行一个地址/网段/URL/端口/服务：

```json
"endpoints": [
  {"id":"ep-seoul-02-public-v4","kind":"address","address":"192.0.2.23","family":"ipv4","scope":"public","exposure":"public"},
  {"id":"ep-seoul-02-gitea","kind":"service","service":"gitea","protocol":"tcp","port":3000,"scope":"public","exposure":"public"},
  {"id":"ep-genshin-official","kind":"url","url":"https://ys.mihoyo.com/","host":"ys.mihoyo.com","scheme":"https","port":443,"scope":"public","exposure":"public"}
]
```

- `kind`: `address|segment|url|domain|port|service|route`；
- Game 官网/商店/区服、app URL、设备端口/网段都进这里；
- 现有 GUI 直接显示/编辑 `network` 对象；
- 详见 [CRED-NETWORK-MODEL.md](CRED-NETWORK-MODEL.md)。

`devices.network` 现有摘要字段先保留；`endpoints` 为明细/权威，后续再决定是否删摘要。

### 5.2 首尔实际形态

| id | name | provider | instance_id | public | private | tailscale | domain |
|---|---|---|---|---|---|---|---|
| `seoul-02` | 新首尔·基建侧 | tencent-lighthouse | `instance-example-2`（元数据 `instance-example-1`） | `192.0.2.23` / IPv6 | `192.0.2.12` | `192.0.2.14` | — |
| `seoul-01` | 老首尔·游戏侧 | unknown | unknown | unknown | null | null | `playerfree.art` |

- `seoul` 是 `seoul-02` 的旧 id，已归档；`aliases` 保留 `seoul`。
- `seoul-01` 未入 tailnet，只有域名/公网暴露面；IP/OS/实例待补。

当前 4 台子设备：`host-b-01` / `host-c-01` / `seoul-01` / `seoul-02`。
主脑 host-a-01 可通过**公网和内网**管理子设备；白名单计划同时保留已知公网/内网/tailnet/域名入口（IPv6 端口写法另验）。

## 6. 时间

- 存储：`updated_ts` / `created_ts` / `expires` / `registered_at` 等绝对时间用 UTC RFC3339 `Z`（`now_iso8601_utc` 使用 `gmtime_s`）。
- `created_ts`：精确创建时刻，UTC；新建记录写入，旧记录可空。
- `created` / `updated`：本地日历日期，只作日期显示，不换算。
- 展示：GUI/表格/详情/历史把绝对时间转运行机器本地并标 `(UTC±HH:MM)`；排序、搜索、编辑、复制、Raw 仍用 UTC 原值。
- 不引入 NTP；使用系统时钟。旅行/跨时区不改变存储，只改变显示偏移。

## 7. audit（夹外，P0）

- 位置：各设备本地 `audit.jsonl`，单向汇总到主脑；不在凭证夹同步范围内。
- 字段：`ts, device, credential_id, action(extract|exec|gui_reveal), caller, result`；
- 不记录 secret；`D:\Backup\creds-audit\audit.jsonl`（`CRED_AUDIT_DIR` 或 `~/.config/cred/audit-dir` 可覆盖）已有 folder 提取/GUI 显示复制的新行，未跨机汇总；
- 主脑全量模型下，审计是主要发现手段；action/caller/result 已实现，汇总/签名仍待做。

## 8. 白名单与子设备（部分待 Hermes）

当前 `CredHostPolicy` 白名单：

| host | 当前用途 | 状态 |
|---|---|---|
| `github.com` | GitHub HTTPS/SSH | D4：host-a-01 拒绝，保留 |
| `192.0.2.14:3000` | Gitea | 工作枢纽，保留 |
| `192.0.2.23` | seoul-02 公网 SSH | 保留（主脑可公网管理） |
| `192.0.2.12` | seoul-02 内网 SSH | 保留（主脑可内网管理） |
| `192.0.2.14` | seoul-02 tailnet SSH | 保留 |
| `playerfree.art` | seoul-01 公网域名 | 保留（子设备公网管理） |
| `192.0.2.13` | host-c-01 tailnet SSH | 保留 |
| `192.0.2.20` | host-b-01 tailnet SSH | 保留 |

结论：

- host-a-01 是主脑，**不提交 GitHub**；`github.com` 保留在策略中但 host-a-01 拒绝；
- 4 台子设备 `host-b-01` / `host-c-01` / `seoul-01` / `seoul-02` 均可由主脑管理；
- 维护者 明确：主脑可通过**公网和内网**管理子设备，因此不采纳 Hermes 的“只留 tailnet”收窄；
- IPv6 `240d:...` 先记录在 `network`，代码白名单是否加入待端口写法验证。

## 9. 备份与 ACL

- 主脑全量值；副本必须跨失效域，包含台账 + `keys\` + audit（当前 `D:\Backup\creds-audit\audit.jsonl`）；
- **阶段计划：程序稳定后先放一份到极光笔记本**，其它机器陆续加入；
- 备份形态 维护者 暂未定：归档包（不注册 usable）或全量可提取副本（需承认极光是第二主脑）；
- 当前只有一份，且与 `~/.ssh` 同盘 = 唯一致命项；
- `D:\Backup\creds` 本体 ACL 仍继承 `Authenticated Users: Modify`，待 维护者 批准收紧；
- 恢复演练：定义“主脑灭失 → 副本重建”并跑通一次。

## 10. 迁移策略（已实现并切换）

迁移器：`cred folder-migrate-v3 --folder DIR --out DIR [--dry-run|--apply]`。

1. 快照 live 凭证夹（含 SHA256）。
2. 生成 `credentials.jsonl`：
   - accounts 的 host/username/identity/app；
   - index 的 secret/ssh_key/kind/scope/expires；
   - 不把设备副本写进含值历史。
3. 生成 `placements.jsonl`（`usable_on[]`/`backup_only[]`）；credentials 不放 devices。
4. 生成 `ai-identities.jsonl`（迁移时为空，后续登记 AI）；identities 只留 person/persona。
5. 生成 `ai-bindings.jsonl`（迁移时为空，后续登记 AI × 机器）。
6. devices 提升 provider/region/instance_id/aliases/owner_identity_id/policy；`purpose` 不猜。
7. apps 扩 category（按 kind 映射）。
8. 更新契约、GUI tab、提取器默认文件名（index ↔ credentials 双读）。
9. 旧文件留在旧夹归档；新夹只保留当前行，历史由旧夹保留。

实现细节：

- service 身份（`kind=service`）移除，`identity_id` 与 `devices.meta.allowed_identity_ids` 映射到 owner；
- 没有凭证的 account 生成 `state=registered` 的 `kind=account` 占位行；
- `Game.jsonl` 字节级复制；
- 新夹每个实体压成 `rev=1, op=create, v=3` 的当前行；
- `index.jsonl` 与 `credentials.jsonl` 在认证解析器中互为别名，旧 helper 切换后仍可用。

## 11. 待做（Hermes / 维护者）

- `seoul` → `seoul-02` 已完成；`seoul-01` 占位已建；`seoul-01` 的 IP/OS/实例待补；
- `network` 字段与 devices 契约标签已加；白名单已加 `192.0.2.12`/`192.0.2.14`/`playerfree.art`；
- 4 台子设备的 `usable_on`/`backup_only`：placements 已由 presence 迁移并被提取器消费，后续补设备副本；
- audit action/caller/result 已实现；folder 写入新增 `credential_write`/`service_write`（caller=`hermes-cli`）；跨机汇总、expires、备份恢复：后续阶段；
- `origin=hermes` 标记临时授权写入；正常 GUI/手工写入仍为 `manual`；
- `grants` 判定器、单写入口/锁/CAS、placements/audit、同用户 broker（mock + `git.ls_remote` + B2 HMAC/run/防重放 + C1 `http.request`）已实现；独立 OS 账号/持久 run 状态仍待做：见 [CRED-GRANTS-v1.md](../access/CRED-GRANTS-v1.md) / [CRED-BROKER-v0.md](../access/CRED-BROKER-v0.md)。

## 12. 开放问题

- `expires` 11 条全部为空：逐条填值，还是显式 not-applicable？
- AI 身份 `kind` 枚举用 `agent` / `assistant` / `bot` / `worker` 哪一个？
- AI 身份是否需要审批/委托/有效期字段？
- app 是否需要 owner/policy？
- 生活/社交是否另开文件，还是靠 credentials.category + apps.category 足够？
- account_id 生成规则：人工 id，还是 host+username 派生？
- 游戏自动化是否需要独立于 Game 的“脚本/任务”文件？
- 跨失效域副本最终放天选、首尔，还是再加一份？

## 13. 非目标

- 本轮不自动切换 live；切换按运行单人工执行。
- 不拆成软件/硬件/云三个凭证文件。
- 不决定生活/社交最终结构。
