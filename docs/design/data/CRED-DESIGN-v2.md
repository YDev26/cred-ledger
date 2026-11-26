# 身份 / 设备 / 应用账号 · 总体设计 v2

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 路径：`docs/design/data/CRED-DESIGN-v2.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-DESIGN-v2.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> 状态：设计已定，Phase 1–3 已实现（2026-11-12）；OTP 留 Phase 3.5，加密/值库 v2 留 Phase 4。
> 本文件只描述设计，不含任何凭证值。
> 配套文档：[CRED-SCHEMA-v2.md](CRED-SCHEMA-v2.md) · [CRED-VALUE-STORE-v2.md](CRED-VALUE-STORE-v2.md) · [CRED-THREAT-MODEL-v2.md](../access/CRED-THREAT-MODEL-v2.md) · [CRED-GUI-IA-v2.md](../ui/CRED-GUI-IA-v2.md) · [CRED-OPEN-DECISIONS-v2.md](../access/CRED-OPEN-DECISIONS-v2.md)

---

## 1. 背景与目标

当前实现（v1）是**基础设施凭证台账**：

- `creds/index.jsonl`：扁平 credential 元数据；
- `creds/presence.jsonl`：每台机器的存在记录；
- `~/.keys/<machine>.json`：本机明文值库；
- `cred.exe` / GUI 凭证视图 / git credential helper / Windows-Linux bootstrap。

维护者 2026-11-12 明确下一阶段目标：

1. **自定义身份（多身份/人设）**；
2. **设备台账**，不只是人的台账；
3. 个人名下持有**各 app 的账号密码**管理。

本设计把 v1 扩展为三层：

| 层 | 内容 | 是否含值 |
|---|---|---|
| 身份层 | person / persona / service identity | 否 |
| 设备层 | device 台账、设备策略、存在记录 | 否 |
| 账号层 | app、account、credential 元数据 | 否 |
| 值层 | 本机 `~/.keys`，按 credential id 存 | **是，仅本机** |

### 已定决策（维护者 2026-11-12）

| # | 决策 |
|---|---|
| 1 | persona 先建 `personal` / `work` / `anonymous` 三个 |
| 2 | 设备用独立 `devices` 表，`owner_identity` 指向所属人/persona |
| 3 | 值读取**复制 + 按住显示都要**（具体护栏见值库文档） |
| 4 | v2 先沿用**明文 + 无 ACL**；设计 D14 升级路径，实施前再决策加密 |
| 5 | 先完成设计评审，再写代码 |
| 6 | 匿名身份 canonical = `404Player`；`player404` 入 aliases |
| 7 | 设备台账包含服务器与退役设备（`seoul`、`aliyun-gz`） |
| 8 | 一个 account = 一个登录；一账号多凭据（PAT/SSH/密码/OTP/恢复码各一条） |
| 9 | 台账**全部 append 修订**；**现在硬升 v2**；值库 Phase 1–3 仍 v1 |

---

## 2. 设计原则

1. **元数据进仓，值只在本机**：台账/文档/日志/GUI 默认都不出现值。
2. **值与身份/设备解耦**：身份、设备、账号是元数据；值按 credential id 存本机。
3. **可合并**：JSONL 分表、append 修订、最后修订生效；避免二进制/SQLite。
4. **可回滚**：归档不物理删除；迁移单独 commit；旧版本可重新构建。
5. **一次分界**：台账现在硬升 v2；值库 Phase 1–3 保持 v1，Phase 4 加密门再升。
6. **不新增第三方库**：JSON 用现有 `nlohmann/json`；加密只用系统 API（如果将来启用）。
7. **D4 是硬边界**：`host-a` 永不服务 GitHub 凭证；代码守卫是最终权威，设备策略是纵深防御。
8. **设备值不自动同步**：同一账号在不同设备上的值，只有显式配置才有副本。

---

## 3. 实体模型

### 3.1 关系图

```
person ─owns→ persona / service ─1:N→ account ─N:1→ app
account ─1:N→ credential ─1:N→ presence ─N:1→ device
person ─owns→ device ─N:N→ allowed identities
```

### 3.2 实体定义

| 实体 | 含义 | 关键点 |
|---|---|---|
| **Identity** | 人、persona、服务身份 | `kind: person \| persona \| service`；一个文件 |
| **Device** | 工作机、服务器、退役设备 | id 用稳定机器名；有 owner、role、policy |
| **App** | GitHub / Gitea / SSH / Steam / 云控制台… | 仅展示与分组；domains **不是** helper 白名单 |
| **Account** | identity + app + username + host/tenant | 一个登录绑定；无密码 |
| **Credential** | 密码、PAT、SSH key、OTP seed、恢复码… | 一条 credential 只属于一个 account |
| **Presence** | credential 在某台设备上的存在 | `(credential, device)` 最后修订生效 |

### 3.3 所有权规则

- **Person** 是根所有者，拥有 persona、service、device、account 的最终归属。
- **Persona** 用于路由与署名：提交身份、发布身份、公开面账号。
- **Service identity** 是非人类登录（Gitea `player`、Seoul `ubuntu`）。
- **Account** 恰好属于一个 identity 和一个 app。
- **Credential** 恰好属于一个 account；共享密钥请建多条 credential，不在 v2 做共享模型。
- **Device** 属于一个 person，并授权一组 identity 使用；设备本身不拥有 credential，只拥有 presence。
- **Presence** 只记录“这台设备上有这个 credential 的什么指针”，不记录值。

---

## 4. 身份设计

### 4.1 人 + 人设 + 服务身份

```
idn-player (person, 本人)
├─ idn-personal   (persona, 个人; aliases: PlayerYonyar)
├─ idn-work       (persona, 工作; aliases: YDev26)
└─ idn-anonymous  (persona, 匿名; canonical: 404Player; aliases: player404)
服务身份：
├─ idn-gitea-player (service, aliases: player)
└─ idn-ubuntu       (service, Seoul 登录)
```

- 用户可以新增 persona（Phase 2 GUI），不改代码枚举。
- `persona` 不等于设备：设备在 `devices.jsonl`，不是 identity 的一种 kind（按 维护者 决策 2）。
- `aliases` 保存历史账号字符串、旧名字、GitHub 数字 id 等**非密**信息，便于搜索与迁移。

### 4.2 身份字段（摘要）

完整字段与校验见 [CRED-SCHEMA-v2.md](CRED-SCHEMA-v2.md)。

`kind, label, display, domain, owner_id, aliases[], status`

- `kind=person`：`owner_id=null`。
- `kind=persona|service`：`owner_id` 指向 person/persona，链不得成环。
- `domain`：`personal | work | life | game | infra | public | other`。

---

## 5. 设备台账

### 5.1 为什么独立成表

- 设备有 OS、角色、信任域、策略、值库路径、允许身份等属性，和 persona 不同。
- 现有 `presence.machine` 只是字符串；需要一份可 review 的设备清单。
- 设备包括服务器（`seoul`）和退役设备（`aliyun-gz`），不只是三台工作机。

### 5.2 设备 id 与别名

- `device.id` 是人类可读的稳定机器名：`host-a`、`host-b`、`host-c`、`seoul`、`aliyun-gz`。
- `~/.config/cred/machine` 继续保存这个 id；`CRED_MACHINE` / `COMPUTERNAME` 只是别名/回退。
- `aliases[]` 保存 hostname、旧机器名、tailnet 名。
- 可选 `hardware.fingerprint_sha256`：只存哈希，作为附加属性；**不作主键、不用于鉴权/D4/关联**。
- 换硬件：归档旧设备，新建 id；不重用旧 id。指纹相同/不同只触发 `doctor` warning，不自动合并。

### 5.3 设备字段（摘要）

`label, os, role, trust_zone, owner_id, allowed_identity_ids[], aliases[], address, value_store, policy, hardware?, status`

- `role`：`dev | publish | backup | server | linux-prior | retired | other`。
- `trust_zone`：`personal | work | public | infra`。
- `value_store`：`{kind:"keys-file", path:"~/.keys/<machine>.json", encryption:"none"}`。
- `policy`：例如 `{ "github_credentials": "deny", "publishing": "none" }`。
- `status`：`active | retired | archived`。

### 5.4 迁移时创建的设备

| 设备 | OS | role | trust_zone | 允许身份（建议） | 说明 |
|---|---|---|---|---|---|
| `host-a` | windows | dev | personal | personal, gitea-player | D4：GitHub deny |
| `host-b` | windows | publish | work | work, gitea-player | 工作发布 |
| `host-c` | linux | publish | personal | anonymous, gitea-player | 匿名/生活发布 |
| `seoul` | linux | server | infra | gitea-player | Gitea 主机 |
| `aliyun-gz` | linux | retired | infra | （空） | 已退役，仅历史 |

> 具体允许身份是**建议**，需 维护者 在 P0 决策中确认。

---

## 6. App / Account / Credential

### 6.1 App

- app 是展示与分组用的注册表：`app-github`、`app-gitea`、`app-ssh`、`app-steam`…
- `domains[]` 只用于展示/搜索，**不驱动** git helper 白名单；白名单继续硬编码在 `CredHelper.cpp` / `cred.py`。
- `totp_supported` 只表示 app 是否支持 TOTP，不代表本机已存 seed。

### 6.2 Account

- 一个 account = 一个登录绑定：`identity_id + app_id + username + host/tenant`。
- 同一 app 的多个登录（个人/工作/匿名）是多个 account，不是多个 credential。
- SSH 账号用 `app-ssh` + `target_device_id` 表示登录目标设备。
- 活跃 account 的 `(app_id, host, username)` 应唯一。

### 6.3 Credential

- 一条 credential 只属于一个 account；密码、OTP seed、恢复码分别建行。
- `kind` 保持 v1 七种；新语义放 `value_kind`（`otp/recovery/cert/...`）。
- 增加 `sensitivity`（low/medium/high/irreplaceable）与 `recovery`（resettable/not-resettable/unknown）。
- `sensitivity=irreplaceable` 在 Phase 4 前**拒绝写入值**，只允许元数据/指针。

### 6.4 Presence

- 继续 append-only，一行一个 `(credential, machine)`；新增 `device_id` 必须等于 `machine`。
- `store` 保留为主指针；`stores[]` 可记录多份副本（外部文件、值库、Windows 凭据管理器）。
- `credential_rev` 用于检测“credential 已改但 presence 未更新”的 stale 状态。

---

## 7. 文件布局与版本策略

```
creds/manifest.json
creds/identities.jsonl
creds/devices.jsonl
creds/apps.jsonl
creds/accounts.jsonl
creds/index.jsonl
creds/presence.jsonl
```

> 全部台账文件统一 append 修订，历史就在文件里；不再需要单独的 `history/index-history.jsonl`。

### 7.1 版本策略（已定：现在硬升 v2）

- **所有台账文件统一 `v: 2`**：`identities/devices/apps/accounts/index/presence`。
- 旧 `cred.exe` / `cred.py` 拒绝 `v != 1`；迁移后旧 binary 会 fail closed。当前没有外部用户和真实值，接受这次有计划的分界。
- `manifest.json` 的 `generation: 2`、`row_schema.index/presence = 2`。
- **值库** `~/.keys` Phase 1–3 仍保持 `v: 1`；硬升值库 v2 留到 Phase 4 加密门。
- 旧 binary 的失败方式要明确：打印“需要升级到支持 schema v2 的版本”，不静默失败。

### 7.2 v1 文件的处理

- 新工具遇到 `v: 1` 台账时，不尝试兼容读写；提示先运行 `cred migrate-v2 --apply`。
- 迁移前先在 `host-a` 构建新 binary，迁移并 review 后提交；host-b/host-c 拉取并重编后再使用。
- 没有 legacy 双读写模式；避免两套语义并存。

细节见 [CRED-SCHEMA-v2.md](CRED-SCHEMA-v2.md)。

---

## 8. 编辑与合并（摘要）

| 文件 | 写法 | 合并 |
|---|---|---|
| identities/devices/apps/accounts | append 修订行 | 取最高 `(rev, updated_ts)`；同 rev/时间不同内容 = conflict |
| `index.jsonl` | append 修订行 | 取最高 `(rev, updated_ts)`；同 rev/时间不同内容 = conflict |
| `presence.jsonl` | append 修订行 | 同一 `(id, device)` 取最高 rev/时间 |
| 值库 | 本机原子重写 | 永不合并/同步 |

- 所有台账文件只追加、不原地改；历史就在文件里。
- 迁移时一次性写 v2 规范行（每个 id 一条 `rev:1`）；之后编辑只 append。
- 文件会长大；Phase 2 之后可加 compaction（把同一 id 的多行压成一行新 rev），compaction 本身也是一次受控重写。
- 归档是唯一“删除”；`op: archive` + `state: archived`，保留历史和引用。
- 冲突不静默选边：`doctor` 报 `revision-conflict`，GUI 显示 banner。

---

## 9. 安全与读取（摘要）

- Phase 1–3：明文值库 + 无 ACL（沿用 D7）；`doctor` 继续提示。
- 读取：复制到剪贴板（30 秒自动清除）+ 按住显示（松开隐藏）；均需显式确认；不提供 CLI `get/print/export`。
- 不可重建的机密（root 密码、恢复码、OTP 备份码、钱包 seed、域名注册商恢复）在 Phase 4 前拒绝 `set`。
- D14 触发：值离开本机（自动同步/手机/云）或存储不可重建机密。
- 升级路径：DPAPI + Linux 系统设施 → 主密码加密 → 外部管理器。

详见 [CRED-VALUE-STORE-v2.md](CRED-VALUE-STORE-v2.md) 与 [CRED-THREAT-MODEL-v2.md](../access/CRED-THREAT-MODEL-v2.md)。

---

## 10. 迁移（摘要）

- 命令：`cred migrate-v2 --dry-run | --apply | --report <path>`。
- 只在 `host-a` 跑一次，review 后提交；其他机器 pull 后重编。
- 一次性把所有台账重写为 `v:2` 规范行（每个 id 一条 `rev:1`）；`presence` 也写成 v2，`device_id = machine`。
- 现有 11 条 credential 映射到 8 个 account；10 条 presence 保持有效；创建 5 台设备、1 个 person、3 个 persona、2 个 service。
- 不移动、不读取任何值；`~/.keys` 不变。
- 迁移是单独 commit，`git revert` 可回滚；回滚后重编旧版本即可。

完整映射见 [CRED-SCHEMA-v2.md](CRED-SCHEMA-v2.md) §7。

---

## 11. GUI 总体

凭证视图从单列表扩展为标签页：

`概览 / 身份 / 设备 / 应用与账号 / 凭证 / 体检 / 审计`

- Phase 1（已实现）：新增只读标签页；凭证页保留现有操作；v1 台账提示先迁移。
- Phase 2（已实现）：实体增/改/归档、凭证编辑、搜索、修订查看。
- Phase 3（已实现）：复制值、按住显示、本地审计页；OTP 延后。
- 任何列都不显示值；v1→v2 迁移提示显示 banner。

详见 [CRED-GUI-IA-v2.md](../ui/CRED-GUI-IA-v2.md)。

---

## 12. 路线图

| Phase | 内容 | 重开 D7/D14 | 回滚 |
|---|---|---|---|
| 0 | 6 份设计文档 | 否 | 删除草稿 |
| 1 | 元数据实体台账 + 迁移 + 只读 GUI | 否 | `git revert` |
| 2 | 实体编辑/归档、凭证编辑、搜索 | 否 | revert 代码 |
| 3 | 复制 + 按住显示 + 审计 + 可选 OTP | 否 | 移除入口 |
| 4 | 加密门（DPAPI/主密码/外部管理器） | **是** | 保留加密备份 |
| 5 | 加密导出/同步/手机 | **是** | 撤销导出密钥 |

---

## 13. 非目标（v2 设计范围外）

- 浏览器 autofill / SendInput / 手机 App。
- 明文云同步、Gitea 同步值。
- 多人共享与权限模型。
- 二进制数据库（SQLite/.kdbx）。
- 自动清理 Windows 凭据管理器（仍只报红）。
- 自动轮换 token（`revoke` 仍是文本说明）。

---

## 14. 参考

- [CRED-HANDOFF-2026-11-12.md](../../log/history/CRED-HANDOFF-2026-11-12.md)
- creds/README.md（历史路径 `creds/README.md` 已随真实凭证夹移出仓库，见[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)）
- [README.md](../../../README.md)
- 原始简报：`_briefs/身份与凭证/HANDOFF-01-身份凭证与发布规则-v1.md`
