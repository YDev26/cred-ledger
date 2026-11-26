# AI × 机器权限模型（ai-identities / ai-bindings / grants）

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 路径：`docs/design/access/CRED-AI-MACHINE-MODEL.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-AI-MACHINE-MODEL.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> 状态：2026-11-13 ｜ 管理表已落地；`ai-plan` 草案已实现；真实 grants 未签发
> 目标：支持 10+ 种 AI 工具/模型，不为每个 AI × 机器 × 凭证手写 grant。

## 1. 三层模型

```text
ai-identities.jsonl   谁：Hermes / Claude Code / Codex / ...
ai-bindings.jsonl     在哪台机器、什么 profile、什么资源范围
        ↓ ai-plan / 后续 compiler
grants.jsonl          精确：AI × run × 节点 × 某凭证 × 某动作
        ↓
grant-check / broker  只读 exact grants
```

- profile 只是模板，不直接被判定器使用。
- 判定器和 broker 仍只认 exact grants。
- 这样可以支持很多 AI，同时保持授权可审计、可撤销、可过期。

## 2. `ai-identities.jsonl`

一行一个 AI 工具/模型实例。

```json
{"v":3,"entity":"ai-identity","id":"ai-hermes","kind":"agent","name":"Hermes","provider":"deepseek","model":"deepseek-flash","models_by_device":{"host-a-01":"deepseek-flash","host-b-01":"provider-default"},"owner_identity_id":"idn-player","allowed_devices":["host-a-01","host-b-01"],"capabilities":["read_metadata","read_secret","use_credential","proxy_exec"],"scopes":[],"state":"active","rev":1,"op":"create","created":"2026-11-13","updated_ts":"2026-11-13T12:00:00Z","origin":"manual"}
```

- 可存可选的 `secret` 和 `auth_key`（身份/权限 Key）；没有 key 的 AI 身份只是声明，无法用于身份认证。API key 仍归 credentials/服务。
- B2 broker 已用 `auth_key` 做 HMAC、binding/run/device/operation 校验和进程内防重放；字段存在才可认证，但仍不是 OS 边界。
- provider/model 可以先填 `unknown`，后续用现有 GUI 编辑。
- 多机模型不同用 `models_by_device: {host-a:"...", host-b:"..."}`；`model` 保留默认/摘要。
- 10+ 工具就 10+ 行。

## 3. `ai-bindings.jsonl`

一行一个 AI × 机器绑定。

```json
{"v":3,"entity":"ai-binding","id":"bind-hermes-host-a-01","ai_id":"ai-hermes","device_id":"host-a-01","profile":"full","scope":"placed","resource_ids":[],"run_id":"hermes-host-a","operation_ids":["mock.status","mock.echo"],"state":"active","expires_at":"2027-12-31T00:00:00Z","rev":1,"op":"create","created":"2026-11-13","updated_ts":"2026-11-13T12:00:00Z","origin":"manual"}
```

字段：

| 字段 | 说明 |
|---|---|
| `id` | 稳定绑定 ID |
| `ai_id` | 指向 `ai-identities.id` |
| `device_id` | 指向 `devices.id` |
| `profile` | `full / manage / use_only / read_only` |
| `scope` | `placed` 或 `explicit` |
| `resource_ids` | `explicit` 时使用 |
| `run_id` | 每个 run 唯一；broker 首次认证后注册，TTL 到期需换新 ID |
| `operation_ids` | `use_credential`/`proxy_exec` 必需；真实操作后替换 |
| `expires_at` | AI 授权必须过期 |
| `state` | `active / archived` |

GUI 快捷操作：选中 `ai-bindings` 行 → `更多 → 授权 HTTP 凭证`，会列出所有 active AI 凭证，并显示 `API 已配置/未配置`；保存会自动追加 `http.request` 到 `operation_ids`、把凭证追加到 `resource_ids`，其他字段/操作/资源保留。未配置 `service.api` 的凭证会先警告“binding 可保存但调用会失败”。它只更新 binding，不签发 grant。注意 `resource_ids` 为空在 broker 语义中是“不限制/按 placed”，不是“无权限”；快捷操作会把空限制收窄为所选凭证，并在保存前确认。服务调用方式分别配置在 `services.api`，见 [服务 API 配置](CRED-SERVICE-API-CONFIG.md)。

## 4. Profile

| profile | 动作 |
|---|---|
| `full` | read_metadata / read_secret / use_credential / proxy_exec |
| `manage` | full + modify_resource |
| `use_only` | read_metadata / use_credential / proxy_exec |
| `read_only` | read_metadata |

- `full` **不含** `modify_resource`。
- `modify_resource` 只给 `manage`；AI 修改凭证需要更严审计。
- `modify_grant` 永远只给 human，任何 profile 都不包含。

## 5. Scope

- `placed`：该机器 placements 里所有可用凭证（state=present / usable_on 命中）。
- `explicit`：`resource_ids` 指定，但必须在该机器 placement 允许。
- 不做通配符 `*`；编译时展开为 exact resource_id。

## 6. Run ID

当前 grant 要求精确 `run_id`。B2 已有进程内 run 注册/TTL：

- 首次认证时绑定 AI、device、binding、run；
- TTL = min(binding `expires_at`, now + `--run-ttl-seconds`)；
- run 过期后需换新 ID；重启 broker 会清空注册状态；
- 跨进程/持久 run 状态留到 4b。

## 7. Operation IDs

`use_credential` / `proxy_exec` 的 grant 必须带 operation_ids。

- broker 支持 `mock.status` / `mock.echo` / `git.ls_remote` / `http.request`；
- 初始 binding 可用 mock 占位；要执行 Git 只读，必须把 `git.ls_remote` 加进 binding 的 `operation_ids`；
- 要调用 HTTP API，把 `http.request` 加进 binding 的 `operation_ids`，并在 credential 的 service 配置 `api`；
- `git.ls_remote` / `http.request` 强制 run 认证；其他真实操作实现后同样使用固定 operation ID。

## 8. 现有 live 数据

当前 live：

| AI | 机器 | profile |
|---|---|---|
| Hermes | host-a-01 | full |
| Claude Code | host-a-01 | full |
| Hermes | host-b-01 | full |
| Claude Code | host-b-01 | full |
| Codex | host-b-01 | use_only |
| Ollama | host-a-01 | read_only |

- `ai-plan` 对 live 生成草案；数量以实际 `ai-plan` 输出为准。
- `models_by_device` 已补齐；现有 binding 的 `operation_ids` 仍是 mock 占位，执行 `git.ls_remote` 前必须显式加入。
- 尚未签发真实 grants；live `grants.jsonl` 为空。

## 9. CLI

```powershell
.\cred.exe ai-plan --folder D:\Backup\creds --out build\ai-plan.jsonl `
  --authority-id host-a --authority-epoch 1 --issued-by idn-player `
  --now 2026-11-13T12:00:00Z
```

- 只读 + 写草案文件；不写 live grants。
- 输出 `bindings=N grants=N` 和 warnings。
- 草案审查后，用 `scripts/apply-ai-plan.mjs` 做 dry-run/apply diff（锁/CAS/撤销由 `grant-issue`/`grant-revoke` 执行）。

## 10. 为什么不用另外两种

- 直接 `grants.jsonl`：10+ AI × 多机器 × 多凭证会爆炸。
- `devices.ai_policies`：嵌套数组在现有通用 UI 中编辑/跨机查询差；设备行会膨胀。
- `ai-bindings.jsonl`：一行一个 AI×机器，现有 GUI 直接 tab；编译器展开 exact grants。

## 11. GUI

- `AI 身份` / `AI 绑定` 直接是现有 JSONL tab；
- 搜索/编辑/详情/历史都能用；
- 没有自定义 AI 授权 GUI；这是有意选择。

## 12. 未完成

- live grants 签发/真实网络验证；
- 真实 broker 操作（SSH/云/部署；Git 只读已实现）；
- 持久 run 注册表/4b OS 隔离；
- Hermes/用户补 10+ AI 清单、provider/model、operation_ids；
- placements/expires 数据补齐。
