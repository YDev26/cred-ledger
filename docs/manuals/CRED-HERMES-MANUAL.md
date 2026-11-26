# CredLedger Hermes 操作手册

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 历史运行说明：旧 Python/迁移/多副本参数已在 OPT-04 删除；下文保留历史，不作为当前执行指令。当前能力与替代见 [回执 §12](../log/OPT-04-EXECUTION-RECEIPT.md#12-授权删除与单后端收缩)。

> 读者：Hermes。
> 目标：安全地补 live 数据、跑真实验收、回执；不泄露 secret、不破坏 append-only。
> **当前临时授权回执：[CRED-HERMES-RECEIPT-2026-11-14.md](../log/history/CRED-HERMES-RECEIPT-2026-11-14.md)**。写 key 优先用 `credential-upsert`，不要手写 JSONL。
> 相关：`ROUND-08-真实环境验收与数据补齐-给Hermes.md`、`ROUND-08-回执-给Hermes.md`。

## 1. 当前状态

- live：`D:\Backup\creds`
- 旧夹：`D:\Backup\creds-v2-2026-11-13`
- audit：`D:\Backup\creds-audit\audit.jsonl`
- `grants.jsonl`：存在但为空；未签发真实 grants
- ctest：18/18（2026-11-14 Debug `build/vs`）
- 2026-11-14 ROUND-11 复核（当前行数；以 `folder-check` / `list --folder` 为准）：
  - credentials 24（active 22）
  - placements 42（present 27）
  - services 14
  - identities 4
  - apps 3
  - devices 6
  - Game 4
  - ai-identities 4
  - ai-bindings 6
- `ai-plan`：bindings=6、grants 数以实际输出为准
- `gh-player404-pat`：已归档（404Player 174722329，不是空壳 player404）
- `gh-ydev26-pat`：`host-b-01` placement 已补，主脑值仍空（等极光代理/重发）
- 第二主脑：天选 `host-c-01`，**4b 后**才能复制
- 设备 id 已统一 `<name>-NN`；旧 id 在 `aliases`，`current_machine()` 旧名由 `resolve_device_id()` 解析

## 2. 冻结/协调

Hermes ROUND-08/09 已回执；CC 已做 ROUND-09 收口（C1/C2/C5/C6、404 归档）。规则：

- **任一时刻只允许一个 writer**；
- 你开始写前，确认没有其他进程在写；
- 先快照，再 append；
- 不要覆盖/重写旧行；
- 发现同 id 新 rev/时间冲突 → 停止并报告，不要猜赢家。

## 3. append-only 修订流程

1. 读取目标 JSONL 全部行；
2. 找当前行：同 key 最大 `(rev, updated_ts, line)`；
3. 复制当前行；
4. 只改需要的字段；
5. 设置：
   - `rev = 当前 rev + 1`
   - `op = "update"`
   - `updated_ts = 当前 UTC`
   - 保留 `created`
6. append 新行；
7. 不删除/改写旧行。

删除：

- 复制当前行，`op="delete"`，`rev+1`；
- 不要物理删除。

恢复：

- `op="restore"`，`rev+1`，`state="active"`。

## 4. 契约/字段

- `folder-contract.jsonl` 决定 GUI tab/字段；
- `key_fields` 不可改；
- `secret_fields` 只存值，不进回执；
- `hidden_fields` 不显示；
- `readonly_fields` 显示但 GUI 不编辑；
- 新字段直接加到 JSONL 行；GUI 自动显示，不需要改 C++；
- 新文件必须在 `folder-contract.jsonl` 加契约。

## 5. 任务

### 5.1 placements / accounts

- 盘点每台机器实际凭证；优先用 `cred placement-upsert`（默认 dry-run，写后验证），不要手写 append；
- 补 `placements.jsonl`：
  - `credential_id`, `device_id`
  - `usable_on`, `backup_only`
  - `state=present|missing|registered|archived`
  - `store`, `store_kind`
- 同服务不同账号 → 新增 `credentials` 行，不要混用；
- 已完成：
  - `gh-ydev26-pat@host-b-01` placement
  - `gitea-host-c-store` + placement
  - `gitea-host-b-dev` + placement
  - `gh-player404-pat` 归档
- 仍缺：
  - `gh-ydev26-pat` 主脑值（等极光代理/重发）
  - 非 `host-a-01` 的 SSH placement（如实际存在）

### 5.2 expires

- 13 条已统一 `expires=null` + `meta.rotation`：
  - sshkey：`not-applicable`
  - token/pat：`permanent`
- 后续 维护者 要改期限时再 append rev。

### 5.3 seoul-01

补：

- public IPv4/IPv6（未知写 `unknown`）
- private IP
- OS/platform
- provider/region/instance_id
- 域名 `playerfree.art` 已有
- exposure/public_services
- `network.endpoints`（domain/http/https/segment）

### 5.4 network.endpoints

- `Game` / `apps` / `devices` 共用 `network.endpoints[]`；
- 设备：公网/内网/Tailscale 地址、网段、端口/服务；
- 游戏：官网、商店页、客服页、区服登录；
- app：URL/域名；
- 已种子：seoul-02、seoul-01、host-b-01/host-c-01 tailnet、GitHub/Gitea；
- 验证 whitelist 种子；
- 地址不是 key；不要猜未确认 URL/网段；
- 详见 [CRED-NETWORK-MODEL.md](../design/data/CRED-NETWORK-MODEL.md)。

### 5.5 AI identities / bindings

- 当前 4 条 identity、6 条 binding；
- `models_by_device` 已加；`model` 保留摘要；
- 补 10+ AI 工具：provider/model；
- `full` 不含 `modify_resource`；`manage` 才包含；
- `modify_grant` 永远不给 AI；
- `run_id` 先用稳定实例 ID；
- `operation_ids` 目前 mock，真实操作后替换；
- 审核 profile/scope/expires。

## 6. 命令

```powershell
# 验收
.\scripts\checks\acceptance.ps1 -CredFolder D:\Backup\creds

# placement 只读
.\cred.exe placement-check --folder D:\Backup\creds `
  --credential gitea-host-a-push --machine host-a

# AI 草案
.\cred.exe ai-plan --folder D:\Backup\creds --out build\ai-plan-hermes.jsonl `
  --now 2026-11-13T12:00:00Z

# grants 只读
.\cred.exe grant-check --grants FILE ...

# credential / service 写入（默认 dry-run；--apply 才写）
.\cred.exe credential-upsert --folder D:\Backup\creds `
  --id cred-glm --service-id svc-glm --secret-file D:\secure\glm.key `
  --origin hermes --json
.\cred.exe service-upsert --folder D:\Backup\creds `
  --json-file D:\secure\svc-glm.json --origin hermes --json
.\cred.exe placement-upsert --folder D:\Backup\creds `
  --credential-id deepseek-host-a --device-id host-a-01 `
  --store "~/.env" --store-kind env-file --origin hermes-authorized --json
```

- `ai-plan` 只写 build 输出，不写 live grants；
- `grant-check` 只读；
- 不执行 `grant-issue`/`grant-revoke`，除非 维护者 明确要求。

## 7. 禁止

- 不把 live/keys/audit 提交 git/Gitea；
- 不把 secret 写进回执/聊天/日志；
- placements 按回执条件允许写（`placement-upsert`，默认 dry-run，写后验证）；不绕过 D4/grants；
- 不现在复制第二主脑；
- 不改 `modify_grant`/授权逻辑；
- 不自动轮换 token；
- 不物理删除 live 行。

## 8. 冲突处理

发现以下情况立即停止：

- 同 id 有更高 rev/更新 updated_ts；
- 同一 key 多行不同内容；
- JSONL 坏行；
- 文件被占用/锁；
- 自己的快照与当前文件不一致。

处理：

1. 不再写；
2. 记录文件/行号/ID（不写值）；
3. 保留快照；
4. 回报 Player/Claude。

## 9. 回执格式

新建：

```text
ROUND-08-回执-真实环境验收与数据补齐.md
```

包含：

- PASS/FAIL/SKIP；
- live 行数；
- 新增/修改 ID 清单；
- `ai-plan` bindings/grants 计数；
- 未解决/待确认；
- 不含 secret。

## 10. Claude 已追加的文件（避免重复）

- `devices.jsonl`：network endpoints + 设备 id 统一 `name-01`
- `placements.jsonl`：device_id/id 迁移到新设备 id
- `ai-bindings.jsonl`：6 条，id/device_id 迁移
- `ai-identities.jsonl`：4 条，allowed_devices 迁移
- `apps.jsonl`：app-github/app-gitea 的 network endpoints
- `folder-contract.jsonl`：ai-bindings 契约、network/models_by_device 标签
- `Game.jsonl` 行未动；credentials/grants 未动

快照：

```text
D:\Backup\creds-snapshots\2026-11-13-network-endpoints
D:\Backup\creds-snapshots\2026-11-13-ai-bindings
D:\Backup\creds-snapshots\2026-11-13-round09-cc-fixes
D:\Backup\creds-snapshots\2026-11-13-device-ids
```

## 11. 相关文档

- [临时写 key 回执](../log/history/CRED-HERMES-RECEIPT-2026-11-14.md)
- [CRED-STATUS-2026-11-13.md](../log/history/CRED-STATUS-2026-11-13.md)
- [CRED-AI-MACHINE-MODEL.md](../design/access/CRED-AI-MACHINE-MODEL.md)
- [CRED-NETWORK-MODEL.md](../design/data/CRED-NETWORK-MODEL.md)
- [CRED-PLACEMENTS-AUDIT.md](../design/data/CRED-PLACEMENTS-AUDIT.md)
- [CRED-DATA-MODEL-v3.md](../design/data/CRED-DATA-MODEL-v3.md)
