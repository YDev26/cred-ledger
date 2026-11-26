# 给 Hermes 的回执：临时凭证写入授权（2026-11-14）

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

> 读者：本机 Hermes。
> 授权人：维护者（本项目所有者）。
> 性质：**临时放权**，不是最终权限模型，也不是安全边界。
> 代码基线：`571b30d`（`credential-upsert` / `service-upsert` / `placement-upsert` + ROUND-09～12 收口）。
> 相关：[Hermes 操作手册](../../manuals/CRED-HERMES-MANUAL.md) · [数据模型 v3](../../design/data/CRED-DATA-MODEL-v3.md) · [HTTP RPC](../../design/access/CRED-BROKER-HTTP-RPC.md) · [当前交接](CRED-HANDOFF-2026-11-14.md) · [ROUND-09～12 状态](CRED-ROUNDS-09-12-STATUS.md)

## 1. 授权范围

维护者 临时允许本机 Hermes：

- 写 `D:\Backup\creds\credentials.jsonl` 的密钥值；
- 写 `D:\Backup\creds\services.jsonl` 的无 secret 元数据；
- 写 `D:\Backup\creds\placements.jsonl` 的常规登记（present/missing/registered/archived）；
- 使用 `cred credential-upsert` / `cred service-upsert` / `cred placement-upsert`；
- 写后用 `placement-check` 抽样 + `folder-check` / `list --folder` 验证；
- 向 维护者 回报 ID/rev/快照路径（不含 secret）。

placement 写入约束：

- 默认 dry-run；`--apply` 才写；`origin=hermes-authorized`；
- 同 `credential_id@device_id` 已有 present 行默认 skip，不重复 append；
- `store` 必须是实测/已确认的位置，不许猜；
- 写前快照；写后 `placement-check` 抽样 + `folder-check` errors=0；
- 不修改 credential/device 的 ID；不物理删除、不恢复旧秘密。

**不允许**：

- 写 `grants.jsonl`、`ai-bindings.jsonl`；
- 写 `ai-identities.auth_key` / `identities.auth_key`；
- 使用 `cred ai-auth-key`（新增 GUI/CLI 生成器也不在 Hermes 临时授权内；仍由 Player/人工执行）；
- 改 `ui-contract.jsonl` 的 key/secret/readonly 字段；
- 改 `devices.jsonl` 策略、`apps.jsonl` / `Game.jsonl` 的 secret；
- 改 credential 的 `id/service_id/app_id/identity_id/owner_identity_id/state`；
- 删除、归档、恢复任何行；
- 改 `service.api` / `network.endpoints` 的 egress（除 维护者 明确列出的 service）；开启 `allow_private_network`；
- 改 ACL、host policy、4b 账号、Git helper 配置；
- 物理删除、覆盖历史行、恢复旧秘密；
- 复制第二主脑；
- 把 secret 写进回执、聊天、日志、Git、Gitee。

到期：当 UI 做到“apps 官网可点击 + 人工复制 key + 回 UI 粘贴”并经 维护者 确认后，本授权撤销，改为人工/GUI 写 key。届时 维护者 会更新本文。

这不是 OS 安全边界：同一 Windows 用户仍可直接读写文件；命令只是把正常流程变得可验证、可审计。

## 2. 当前项目状态

- 主程序：Win32 / Common Controls 凭证夹管理器，v3 folder 主线。
- live：`D:\Backup\creds`；audit：`D:\Backup\creds-audit\audit.jsonl`。
- `grants.jsonl` 当前为空；没有签发真实 grants。
- ROUND-11 复核：credentials 24（active 22）、placements 42（present 27）、services 14；`folder-check` 0 errors / 8 warnings。
- broker 已有 B2 run 认证和 C1 `http.request`，但仍是同用户 broker，**不是安全边界**。
- `credential-upsert` / `service-upsert` 是本轮新增的受控写入命令；默认 dry-run。

不要用旧手册里的行数当现状。以这些只读命令为准：

```powershell
.\cred.exe folder-check --folder D:\Backup\creds --json
.\cred.exe list --folder D:\Backup\creds --file credentials.jsonl --json
.\cred.exe list --folder D:\Backup\creds --file services.jsonl --json
```

## 3. 写前必须做

1. **确认单 writer**：关闭 GUI、其他 AI、编辑器、broker 写入者。
2. **完整快照**（含 `keys/`、audit、必要配置）到 `D:\Backup\creds-snapshots\...`；记录路径。
3. 基线只读检查：

```powershell
.\cred.exe folder-check --folder D:\Backup\creds --json
.\cred.exe list --folder D:\Backup\creds --file credentials.jsonl --json
```

4. 确认目标 service 已存在。没有 service 时，先写 service 元数据。

## 4. 写 service 元数据（无 secret）

### 4.1 JSON 模板（GLM 示例）

保存到凭证夹外的文件（例如 `D:\secure\svc-glm.json`）：

```json
{
  "id": "svc-glm",
  "name": "GLM",
  "kind": "ai",
  "category": "ai",
  "api": {
    "endpoint_id": "ep-glm-api",
    "auth": {"model": "bearer", "header": "Authorization", "scheme": "Bearer"},
    "allowed_methods": ["POST"],
    "allowed_path_prefixes": ["/api/paas/v4/chat/completions"],
    "allowed_request_headers": ["Content-Type", "Accept"],
    "max_request_bytes": 262144,
    "max_response_bytes": 4194304,
    "timeout_seconds": 120,
    "allow_private_network": false
  },
  "network": {
    "endpoints": [{
      "id": "ep-glm-api",
      "kind": "url",
      "label": "API",
      "url": "https://open.bigmodel.cn/api/paas/v4",
      "host": "open.bigmodel.cn",
      "scheme": "https",
      "port": 443
    }]
  },
  "state": "active"
}
```

- 不要放 `secret` / `auth_key` / `password` / `token` / `api_key` / `access_key` 字段；
- `api` 会被校验；失败则不写；
- `endpoint.url` 必须 HTTPS，`api.endpoint_id` 必须指向该 endpoint；
- `service-upsert` 不能修改 `state`；新建必须 active；
- 默认不允许 `api.allow_private_network=true`；只有 维护者 明确批准的私网 service 才加 `--allow-private-network`；
- 不要用 `service-upsert` 扩大 `allowed_methods/path_prefixes` 或新增 host，除非 维护者 明确列出该 service。

### 4.2 执行

```powershell
# 先 dry-run
.\cred.exe service-upsert --folder D:\Backup\creds `
  --json-file D:\secure\svc-glm.json --origin hermes --json

# 审核输出后用 apply
.\cred.exe service-upsert --folder D:\Backup\creds `
  --json-file D:\secure\svc-glm.json --origin hermes --json --apply
```

- 输出只含 id/action/rev/backup；不含 secret；
- 已有同 id 时是 update，保留 `created/created_ts`，rev+1；
- `--expected-rev N` 可做 CAS；不匹配则拒绝。

## 5. 写 credential（真实 key）

### 5.1 命令

```powershell
# 先 dry-run
.\cred.exe credential-upsert --folder D:\Backup\creds `
  --id cred-glm --service-id svc-glm `
  --kind api_key --category ai `
  --host open.bigmodel.cn --username "" `
  --secret-file D:\secure\glm.key `
  --origin hermes --json

# 审核输出后用 apply
.\cred.exe credential-upsert --folder D:\Backup\creds `
  --id cred-glm --service-id svc-glm `
  --kind api_key --category ai `
  --host open.bigmodel.cn --username "" `
  --secret-file D:\secure\glm.key `
  --origin hermes --json --apply
```

- `--secret-file` 或 `--secret-stdin` 二选一；**不要用 argv 传 secret**；
- 默认 dry-run；`--apply` 才写；
- `--expected-rev N` 可做 CAS；
- `--update-only` 禁止 create；`--allow-create` 默认允许 create；
- `--allow-missing-service` 只在确实没有 service 时用；
- `--no-backup` 不推荐。

### 5.2 行为

- create：写 `v=3`、`entity=credential`、`rev=1`、`op=create`、`created`、`created_ts`、`updated_ts`、`origin=hermes`、`state=active`；
- update：复制当前完整行，只改指定字段；保留 `created/created_ts/v/entity`；`rev+1`、`op=update`、新 `updated_ts`；
- 已删除（tombstone）的 credential 不会自动 create/update；停止并报告；
- 写前加 CLI lock `<file>.lock`；写前备份到 `<folder>/../creds-snapshots/<timestamp>-credential-upsert/`；
- 写后重新加载并校验 id/rev/secret；
- audit 写 `credential_write`（caller=`hermes-cli`），不含 secret；
- 结果只输出 id/action/rev/secret_set/backup；不含 secret。

### 5.3 字段说明

```text
id, kind, category, host, username, service_id, app_id?,
env?, scope?, endpoint?, secret (secret field)
```

- `secret` 只放真实 key；
- `host` 是认证目标（例如 `open.bigmodel.cn`）；
- `username` 可空（bearer/header/query）；basic 必填；
- `service_id` 必须存在且 active（除非 `--allow-missing-service`）；
- `app_id` 非空时会校验 apps 中 active 记录。

## 5.4 写 placement（常规登记）

```powershell
# 先 dry-run
.\cred.exe placement-upsert --folder D:\Backup\creds `
  --credential-id deepseek-host-a --device-id host-a-01 `
  --store "~/.env" --store-kind env-file `
  --origin hermes-authorized --json

# 审核后写入
.\cred.exe placement-upsert --folder D:\Backup\creds `
  --credential-id deepseek-host-a --device-id host-a-01 `
  --store "~/.env" --store-kind env-file `
  --origin hermes-authorized --json --apply
```

- 已有同 `credential_id@device_id` present 行默认 skip；要改现有行加 `--update`；
- `--update-only` 只更新；`--create-only` 只新建；
- `device-id` 可用 alias，写入 canonical；`usable-on`/`backup-only` 也会 canonical 化；
- `--verify-store` 只在本机文件 store 上检查；远程设备返回 `store_checked=false`，不假装验证；
- 写后 audit `placement_write`，不写 secret；
- 不写 placement 的 `secret`/`auth_key`；更新时保留原值。

## 6. 写后验证

```powershell
.\cred.exe folder-check --folder D:\Backup\creds --strict --json
.\cred.exe list --folder D:\Backup\creds --file credentials.jsonl --json
.\cred.exe list --folder D:\Backup\creds --file services.jsonl --json
```

- `folder-check` 必须 0 errors；warning 逐条判断；
- `list --json` 不输出 secret，只核对 id/kind/host/username/state；
- 如涉及 placement：`placement-check --folder ... --credential ID --machine M --json`；
- 不要用 Raw 视图截图或把 raw JSONL 发到聊天。

## 7. 冲突与回滚

立即停止并报告（不发值）：

- 同 id 多个当前行；
- 同 id 更高 rev/更新 `updated_ts`；
- `expected-rev` 不匹配；
- JSONL 坏行；
- lock 被占用；
- 备份失败；
- 写后校验失败。

回滚由 维护者 决定；Hermes 不自行恢复旧秘密、不物理删除、不覆盖历史。快照路径写进回执。

## 8. 回执格式

```text
结果：PASS / FAIL / SKIP
snapshot: <path>
service: id, action, rev
credential: id, action, rev, secret_set=true
folder-check: errors=N warnings=N
未解决/待确认: ...
secret: 未包含（不要写任何值）
```

## 9. 未来 UI 与授权撤销

下一阶段 UI 最小切片（尚未实现）：

1. apps 详情解析官网 URL：自身 `network.endpoints` → 顶层 `url` → `service_id` 对应 service 的 endpoints/url；
2. 只允许 http/https，拒绝 userinfo/控制字符；
3. 详情显示“官网(Official site) ↗”，点击打开默认浏览器；
4. credential 编辑框 secret 字段加“粘贴(Paste)”（`WM_PASTE`，不新增 clipboard read API）；
5. 可选：apps 详情“新增凭证”预填 `service_id/app_id/host`。

UI 验收后：

- 维护者 更新本文，标记 **temporary authorization revoked**；
- Hermes 不再写 key；人工从官网复制 key，回 UI 粘贴；
- grants/bindings/auth_key 仍人工。

## 10. 速查

```powershell
# 基线
.\cred.exe folder-check --folder D:\Backup\creds --json
.\cred.exe list --folder D:\Backup\creds --file credentials.jsonl --json

# service
.\cred.exe service-upsert --folder D:\Backup\creds --json-file D:\secure\svc-glm.json --origin hermes --json
# 加 --apply 写入

# credential
.\cred.exe credential-upsert --folder D:\Backup\creds `
  --id cred-glm --service-id svc-glm --kind api_key --category ai `
  --host open.bigmodel.cn --secret-file D:\secure\glm.key --origin hermes --json
# 加 --apply 写入

# placement
.\cred.exe placement-upsert --folder D:\Backup\creds `
  --credential-id deepseek-host-a --device-id host-a-01 `
  --store "~/.env" --store-kind env-file --origin hermes-authorized --json
# 加 --apply 写入；默认跳过已存在

# 写后
.\cred.exe folder-check --folder D:\Backup\creds --strict --json
```

## 11. 例外记录

**2026-11-14 例外记录**：`ssh-p2-host-c` 的 credential（1 条）+ placement（2 条：`@host-c-01` 私钥 / `@seoul-02` 公钥）+ `keys/` 目录 ACL 收紧，由 Hermes 经 维护者 口头授权写入，**保留现状，不回滚**。

- 写入方式：手写 append JSONL（当时尚未读到本文，属流程越权，非数据错误）
- 校验结果：私钥副本 sha 与天选原件一致；`folder-ssh --machine host-c-01` 返回 host/user；`--machine host-a-01` 正确拒绝
- ACL 背景：`keys/` 曾被重置为继承权限（`Authenticated Users:(I)(M)`），重新收紧为 Administrators/System/ExampleUser 三条显式
- 后续同类写入一律走 `credential-upsert` / `service-upsert` / `placement-upsert`；placement 按 §12 的常规登记授权执行，超出范围仍须 维护者 点名

## 12. 放权记录：Hermes 可直接写 placements（维护者 2026-11-14 口头放行）

> **本条须由 CC 记入项目规则，不要在后续 ROUND 里把 Hermes 的 placement 写入判为违规。**

维护者 原话（2026-11-14）：

> 「放权『写 placements』-回执记得让 CC 记下-你被人工放权-因为主脑本就应该拥有一定替人省事的权限。」

据此，Hermes（台式主脑）的写入权限变更为：

| 对象 | 变更前 | 变更后 |
|---|---|---|
| `placements.jsonl` | ❌ 禁止 | ✅ **允许**（present/archived 的常规登记） |
| `services.jsonl` | ✅ 允许（无 secret 元数据） | 不变 |
| `credentials.jsonl` 的 secret 值 | ✅ 允许（走 `credential-upsert`） | 不变 |
| `grants.jsonl` / `ai-bindings.jsonl` | ❌ 禁止 | **不变（仍禁止）** |
| `ai-identities.auth_key` / `identities.auth_key` | ❌ 禁止 | **不变（仍禁止）** |
| 改 `id` / `service_id` / `state` / 物理删除 | ❌ 禁止 | **不变（仍禁止）** |

约束（Hermes 自持）：

1. placement 写入前必须先快照，写入后必须 `placement-check` 抽样验证 + `folder-check` errors=0；
2. `store` 必须是**实测存在的路径**，不许猜；
3. 同 `credential_id@device_id` 已有 `present` 行时只做跳过，不做重复 append；
4. 每次 placement 批量写入须在回执里列出 `id` 清单与依据（哪台机器、哪个文件、哪个环境变量名）。

**依据**：主脑本就是「替人省事」的执行位，人工不该为每次登记去逐条点名；放权范围限定为「有实测依据的 placement 登记」，不含授权策略（grants）与身份密钥。

**CC 已记入（2026-11-14）**：§1 已改为允许 placement；`CRED-HERMES-MANUAL §7`、`CRED-ADMIN-MANUAL`、`CRED-DEV-MANUAL` 同步；新增 `cred placement-upsert` 作为默认写入路径。
