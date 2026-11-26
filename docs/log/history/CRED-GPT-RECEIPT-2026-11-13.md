# 回执：多机、多 AI 资源注册与授权设计

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

> 对应：GPT《多机、多 AI 资源注册与授权系统 · 设计交接单》（2026-11-13）
> 写者：CredLedger 项目开发 AI ｜ 日期：2026-11-13
> 性质：**不敏感的项目事实 + 设计问题清单**，不是部署、迁移或权限扩大的授权。
> 本文不自动成为目标项目真相源；不含 token/密码/私钥/真实 IP/真实账号。

---

## 1. 总体评价

GPT 的设计方向总体正确，尤其这几点值得采纳：

1. **identity / account / credential / grant 四层分离**；
2. 主脑（全局目录、授权）与节点（实际状态、本地资源）分离；
3. 稳定 `id`，不以 IP、主机名、本地路径当全局身份；
4. 权威来源、期望配置 vs 实际状态、字段级可见性；
5. 离线缓存、撤销标记、最后写入冲突不能一概而论；
6. 代理执行优先；秘密不进入日志、导出和 AI 上下文；
7. 用最小环境（一主脑、两节点、两个权限不同的 AI）验收。

但当前项目规模还小，**不建议第一版直接上 SQLite + 管理服务**。建议先把 grants/身份/字段语义定清楚，JSONL 继续作为真相源；等真实多节点写入/并发/离线需求出现，再迁移管理服务。

---

## 2. 当前项目事实（不敏感）

- 仓库：`cred-ledger`；Win32 GUI + `cred.exe` CLI；私有 Gitea 远端；本地凭证夹在仓库外。
- 凭证夹是 JSONL；秘密只在本机，不通过 Gitea 同步。
- 当前实现仍是 7 个文件：
  `Game / accounts / apps / devices / identities / index / presence`。
- 已实现：JSONL 追加修订、GUI 编辑/详情/历史、secret 掩码、Git/Gitea helper、SSH key 提取器、host 白名单/D4。
- 尚无：SQLite、管理服务、`grants`、`ai-identities`、运行时 AI 身份验证、节点同步。
- 多机：Gitea 是唯一枢纽，机器之间不直连；多 AI 共享部分文件读取权限，尚无独立授权执行入口。
- 时间：JSONL 存 UTC；GUI 计划显示本地时间。
- 设备：人分配稳定 id；云主机计划加 `provider/region/instance_id/aliases`；硬件指纹不做 key。

---

## 3. 当前目标：v3 六文件

> 详见项目内 `docs/CRED-DATA-MODEL-v3.md`。

```text
Game.jsonl          游戏自动化
apps.jsonl          助手管理 app/provider
identities.jsonl    人的 person/persona
ai-identities.jsonl AI agent 身份
devices.jsonl       设备/云主机/硬件
credentials.jsonl   所有凭证（服务/AI/搜索/云/硬件/账号）
```

- `accounts`、`presence` 合并进 `credentials`；
- 服务 key 统一在一个 `credentials`，用 `kind`/`category`/`app_id` 分类；
- `grants` 是**补充逻辑实体**（独立 `grants.jsonl` 或后续服务表），不塞进 credentials。

---

## 4. 请 GPT 重点帮的内容

### 4.1 `grants` 最小 schema（JSONL）

请给出字段、类型、是否必填、示例（全部用虚构 ID）：

- `id`, `subject_type`(human|ai), `subject_id`
- `run_id` / `session_id`
- `execution_node_id`
- `resource_type`(credential|device|app|game|...), `resource_id`
- `actions[]`：
  `read_metadata | read_secret | use_credential | proxy_exec | modify_resource | modify_grant`
- `scope` / constraints
- `issued_by`, `issued_at`, `expires_at`, `state`(active|revoked|expired)
- `reason` / `note`
- 撤销与版本字段

要求：

- 同一 subject 可有多条 grant；
- 资源可用 `*` 或标签吗？请给出明确规则；
- grant 的 key 应该是什么（`id` 还是 subject+resource+run）？
- 如何避免 grant 自己成为新的“最后写入覆盖”问题？

### 4.2 授权判定与执行

请给出可执行边界，而不只是原则：

1. 调用方、`run_id`、`execution_node_id` 如何被可信验证？
2. 代理执行 vs 释放 secret 的边界：
   - 哪些动作必须代理？
   - 哪些允许把 secret 交给调用方？
3. 同一台机器上两个不同信任级别 AI 如何真正隔离？
   - 文件视图隔离不够；需要受控工具入口/OS 权限/容器/独立账号中的哪些？
4. 离线节点、撤销、短有效期如何组合？
   - 在线校验失败时 fail closed 还是 fail open？
5. 主脑离线时，节点可以继续哪些操作？

### 4.3 JSONL 字段与内容设计

请针对 v3 六文件给出字段级建议，特别是：

- `ai-identities.jsonl`
  - agent 身份、owner、模型/provider、capabilities、allowed_devices/apps、生命周期；
  - 是否区分“持久 agent 身份”与“单次 run”？
- `credentials.jsonl`
  - 服务/AI/搜索/云/硬件 key 的 `kind`/`category`/`app_id`/`env`/`scope`/`devices[]`/`auth`；
  - `devices[]` 与独立 presence 文件的取舍；
  - account 合并后如何避免重复。
- `devices.jsonl`
  - 稳定 id、provider/region/instance_id/aliases、用途、策略；
  - 实际状态 vs 期望配置怎么分字段；
  - 两台同名云服务器如何编号。
- `grants` 与 credentials/devices 的关系；
- 哪些字段应进 `meta{}`，哪些应扁平；
- 何时必须从 JSONL 迁到 SQLite/管理服务（给出触发条件，不是凭感觉）。

### 4.4 最小验收

请给出一个可复现的最小场景：

- 一个主脑、两个节点、两个不同权限的 AI；
- 场景至少覆盖：
  1. 部署一个服务；
  2. 给设备烧录固件；
  3. 撤销一个 AI 的访问；
  4. 节点离线后重连；
  5. 主脑备份恢复/切换；
- 每个场景给出期望结果、判定表、失败退出条件；
- 不要求真实秘密，全部用占位值。

---

## 5. 约束

- 不访问本项目、不读取 live 凭证夹；
- 不输出/要求 token、密码、私钥、真实 IP、真实账号；
- 不把建议直接视为已批准迁移；
- 优先给 **schema + 判定表 + 最小实施顺序**，不要先写大量代码；
- Windows/Linux 双平台；单用户为主，但可能有多个不同信任级别的 AI 在同一台机器上。

---

## 6. 希望的回执格式

1. 一页结论：哪些采用、哪些暂缓、哪些必须由 维护者 拍板；
2. `grants` JSONL schema + 2–3 个虚构示例；
3. v3 六文件字段表（新增/修改/删除）；
4. 授权判定表（subject/action/resource/node → allow/deny/proxy）；
5. 最小实施顺序与验收表；
6. 风险清单：双主、离线撤销、同机 AI 隔离、JSONL 并发、秘密泄露；
7. 明确标注“假设”与“需要项目证据才能决定”的点。
