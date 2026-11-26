# 凭证台账 · 交接（2026-11-12）

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

> 历史记录，保留当时内容。当前接手请先读 [2026-11-14 交接](CRED-HANDOFF-2026-11-14.md)；下文旧 UI、路径、状态和测试数量不作为最新操作说明。

> **2026-11-12 主线变更**：GUI 改为「凭证夹管理器」——欢迎页 + 每次手动选目录 + 多行 `ui-contract.jsonl` + 文件夹下每个 JSONL 一个 tab；支持新增/编辑/删除/恢复/历史（全部追加修订）。值全部来自文件夹 JSONL；旧 JSONL 编辑器和按住显示不再有 UI 入口。旧 helper/体检/审计保留在 `cred.exe` CLI。说明见 [CRED-FOLDER-MANAGER-v1.md](../../design/data/CRED-FOLDER-MANAGER-v1.md)。本文件后面的旧 Phase 1–3 记录保留为历史；加密/OTP 暂停。

> 仓库：`D:\Projects\cred-ledger`
> 状态：L0 + L1 + 多机引导 + **schema v2 Phase 1–3** 已落地；凭证相关本地提交多段（见 `git log`），未 push。
> 阅读顺序：本文件 → `creds/README.md` → `docs/CRED-TASKS-LINUX.md`。

---

## 1. 一句话

凭证台账已经是“**台账元数据进仓、值只在本机 `~/.keys`、git 走 helper**”的可运行版本；
Windows 用 `cred.exe`，Linux 用 `scripts/cred.py`；每台机只需签一次自己的 Gitea token，
再跑一次 bootstrap。**文档里没有任何真实值。**

---

## 2. 已落地

| 块 | 内容 |
|---|---|
| C++ `cred.exe` | `init` / `set --stdin` / `unset` / `exec` / `git-credential --id` / `list` / `doctor` / `add` / `presence`；全部值操作写本地审计 |
| 值库 | `~/.keys/<machine>.json`，原子写，**不设 ACL**（维护者 决定） |
| git helper | `scripts/cred-git-helper.cmd`；`--id` 必填；host 白名单；`store`/`erase` no-op |
| D4 守卫 | `set` / `exec` / `git-credential` 在 `host-a` 拒绝 GitHub；值库里的 GitHub 值会被 `doctor` 报 error |
| GUI | 主窗口「凭证」第三视图：7 标签页；实体/凭证可新增/编辑/归档/恢复/搜索/查看修订；值操作含 `设置值` / `删除值` / `复制值`（30 秒清除）/ `按住显示`（首次会话确认）；审计页只读；值输入隐藏、不回显、D4 守卫 |
| Linux | `scripts/cred.py`（stdlib only，同台账/值库格式，`doctor` 为子集，含审计） |
| 多机引导 | `scripts/cred-bootstrap.ps1`（Windows）、`scripts/cred-bootstrap.sh`（Linux），支持 dry-run/rollback |
| 测试 | C++ `ctest` 1/1；Python `tests/cred_py_tests.py` 15/15；`.sh` 语法检查通过；GUI 自动化 E2E 通过（新增/编辑/归档/搜索/修订/copy/reveal/审计/D4） |
| 本地提交 | 凭证相关多段（L0 / 首批台账 / L1 / 多机 / 文档 / GUI / v2 Phase 1–3）；均在 `main`，不 push |

---

## 3. 已定决策（不要重新讨论，除非 维护者 当场推翻）

| # | 决策 |
|---|---|
| 1 | 方案 C：`creds/index.jsonl`（规范）+ `creds/presence.jsonl`（每机 append） |
| 2 | 值只在本机 `~/.keys/<machine>.json`；**永不进台账/仓/文档；GUI 不显示已存在的值** |
| 3 | **不加密、不设 ACL**（维护者 2026-11-12：暂不过度限制；D14 触发再议） |
| 4 | `cred set` **只接受 `--stdin`**；`--value` 一律拒绝 |
| 5 | git helper **必须固定 `--id`**；不做隐式选择 |
| 6 | host 白名单写死：`github.com`、`192.0.2.14:3000` |
| 7 | `host-a` 永不服务 GitHub 凭证（D4）；极光/天选负责发布 |
| 8 | 每台机在 Gitea 签自己的 token（按机可吊销）；值不通过 Gitea 同步 |
| 9 | 根目录：`--root` → `CRED_ROOT` → `~/.config/cred/root` → exe/脚本向上 → cwd |
| 10 | 机器名：`~/.config/cred/machine` → `CRED_MACHINE` → hostname |

---

## 4. 数据与文件地图

| 路径 | 作用 | 是否进仓 |
|---|---|---|
| `creds/index.jsonl` | 规范记录（元数据，无值） | ✓ |
| `creds/presence.jsonl` | 每机存在记录（append-only） | ✓ |
| `creds/README.md` | schema/命令/边界 | ✓ |
| `~/.keys/<machine>.json` | 值库（明文，值） | ✗ |
| `~/.config/cred/machine` | 本机机器名 | ✗ |
| `~/.config/cred/root` | 台账根目录 | ✗ |
| `CredLedger/src/cred/CredStore.*` | 值库 | ✓ |
| `CredLedger/src/cred/CredHelper.*` | helper/exec 逻辑 | ✓ |
| `CredLedger/src/cred/CredUi.*` | GUI 凭证视图 | ✓ |
| `scripts/cred.py` | Linux CLI/helper | ✓ |
| `scripts/cred-bootstrap.ps1/.sh` | 多机引导 | ✓ |
| `scripts/cred-git-helper.cmd` | git helper wrapper | ✓ |
| `tests/cred_tests.cpp` / `tests/cred_py_tests.py` | 测试 | ✓ |

---

## 5. 现状

- 真实 `~/.keys`：**不存在**（尚未初始化）。
- git helper：仓库级/全局均为空；Gitea 的 `provider=generic` 仍在。
- 台账：**schema v2**；`manifest.json` + 6 identities + 5 devices + 3 apps + 8 accounts + 11 credentials + 10 presence；仓内没有任何值。
- `host-a`：代码/helper 就绪；还差 `cred init` + `cred set` + 可选 helper 配置。
- GUI：7 个标签页（概览/身份/设备/应用与账号/凭证/体检/审计）；实体/凭证可编辑/归档/恢复/搜索/查看修订；凭证页可复制/按住显示；审计页只读；v1 台账显示迁移 banner。
- 旧 `cred.exe`/`cred.py` 不再兼容 v2；host-b/host-c 拉取后必须重编。
- 极光/天选：尚未跑 bootstrap，尚未签本机 token。

---

## 6. 机器任务摘要

### `host-a`（本机，Windows）

1. `build.bat Debug`
2. `.\build\bin\Debug\cred.exe init --root .`
3. 从 600 token 文件导入：`Get-Content <token-file> | .\build\bin\Debug\cred.exe set --id gitea-host-a-push --stdin`
4. 可选 helper：仓库级或全局 URL 级；`--id gitea-host-a-push`
5. `cred list` 确认 `KEYS=YES`；`cred doctor` 确认无新的 `missing-store`

### `host-b`（Windows）

1. clone/pull 本仓；`build.bat Debug`
2. 在 Gitea 签 `gitea-host-b-push`（`write:repository`），放进 600 文件
3. `.\scripts\cred-bootstrap.ps1 -Machine host-b -Id gitea-host-b-push -TokenFile <file> -AddLedgerEntry`
4. GitHub：`-Id gh-ydev26-pat -HostName github.com`（台账已有该 id）
5. review 新台账/presence 行，commit/push 到 Gitea

### `host-c`（Linux）

详见 [CRED-TASKS-LINUX.md](../../manuals/CRED-TASKS-LINUX.md)。要点：签 `gitea-host-c-push`、
`cred-bootstrap.sh --machine host-c --add-entry`、GitHub 用 `gh-player404-pat`。

---

## 7. 未决 / 下一轮

| # | 事项 | 现状 |
|---|---|---|
| 1 | `gh-player404-pat` 账号名 `player404` vs `404Player` | 已定 2026-11-12：`404Player` canonical，`player404` 入 aliases |
| 2 | D4 清理：2 把 GitHub SSH key、3 个 Windows 凭据、AIDM/spec-kit remote | 未动；清理需确认 + trash 留证 |
| 3 | R8：`--repo-root` 多根/递归 D4 | 未做 |
| 4 | Hermes 复核 R1–R6/R7 修正回执 | 已发，未回 |
| 5 | **GUI 人操作界面** | Phase 1–3 已完成（值操作/编辑/归档/搜索/修订/复制/按住显示/审计）；仅剩 OTP（Phase 3.5）与 Phase 4 加密 |

---

## 8. 安全边界（必须保持）

- 文档/台账/仓/GUI/日志里**不出现值**。
- token 只通过 `--stdin` 或 600 文件进入 `~/.keys`；不贴聊天、不进 argv。
- `host-a` 不配置 GitHub helper；即使误配，helper 的 D4 守卫也会拒绝。
- 每机 token 独立；轮换只吊销对应 token。
- 不通过 Gitea 同步 `~/.keys`；离线备份走 RepoDurability 的敏感包流程。

---

## 9. 常用命令

```bat
:: Windows
build\bin\Debug\cred.exe list --machine host-a
build\bin\Debug\cred.exe doctor --root . --machine host-a
Get-Content <token-file> | build\bin\Debug\cred.exe set --id <id> --stdin
build\bin\Debug\cred.exe unset --id <id>
build\bin\Debug\cred.exe git-credential --id <id> get
```

```sh
# Linux
python3 scripts/cred.py list --machine host-c
python3 scripts/cred.py doctor --machine host-c --root .
python3 scripts/cred.py set --id <id> --stdin
python3 scripts/cred.py git-credential --id <id> get
```

---

## 10. GUI 人操作界面（Phase 1–3 已完成）

第一刀（值操作）：

- `初始化`：建本机值库/root 配置；**不覆盖机器名**。
- `设置值`：选中一条台账 → 隐藏输入 + 两次确认；**不回显已存在的值**；
  D4 守卫；只写 `~/.keys`。
- `删除值`：二次确认；只删本机值，不删台账记录。

第二刀（台账新增 + helper）：

- `新增`：13 个 metadata 字段，无值字段；默认 `kind=token`、`account=player`、
  `created=今天`；`parse_credential` 校验；重复 id 拒绝；可选“同时登记本机 presence”。
- `helper`：选中一条台账后安装/卸载；可选仓库级或全局 URL 级；二次确认；
  host 白名单 + D4 守卫；卸载即回滚；只改 `git config`。
- 按钮改为两行：`初始化` / `设置值` / `删除值` / `新增` / `返回`；
  `helper` / `刷新` / `体检`。

第三刀（v2 Phase 1–3）：

- 7 标签页；实体/凭证可新增/编辑/归档/恢复；每页搜索；修订历史只读。
- `复制值`：确认 → 剪贴板 → 30 秒自动清除；`按住显示`：首次会话确认、按住显示、松开隐藏。
- 审计页只读最近 200 条；任何列都不显示值。

剩余：OTP（Phase 3.5）；值库加密/ACL 与 `irreplaceable` 解禁（Phase 4）。

安全边界：**GUI 不显示已存在的值**（按住显示除外，且立即隐藏）；值只通过隐藏输入进入 `~/.keys`；
helper 不写值；审计不写值。

---

## 11. 下一步：身份 / 设备 / 应用账号 v2（设计已按决策修订）

维护者 2026-11-12 决定：扩展到**多身份/人设 + 设备台账 + 个人各 app 账号密码**，先设计再实施。

设计文档（Phase 1–3 已按此实施；OTP/加密仍为后续阶段）：

- [CRED-DESIGN-v2.md](../../design/data/CRED-DESIGN-v2.md) — 实体模型、所有权、文件布局、路线图
- [CRED-SCHEMA-v2.md](../../design/data/CRED-SCHEMA-v2.md) — JSONL schema v2、校验、修订/合并、迁移映射
- [CRED-VALUE-STORE-v2.md](../../design/data/CRED-VALUE-STORE-v2.md) — 值库、复制/按住显示、审计
- [CRED-THREAT-MODEL-v2.md](../../design/access/CRED-THREAT-MODEL-v2.md) — D4/D7/D14、不可重建机密、残余风险
- [CRED-GUI-IA-v2.md](../../design/ui/CRED-GUI-IA-v2.md) — 标签页、列、流程、掩码/确认
- [CRED-OPEN-DECISIONS-v2.md](../../design/access/CRED-OPEN-DECISIONS-v2.md) — P0/P1/P2 决策记录

已定（2026-11-12）：

- persona：`personal` / `work` / `anonymous`；匿名 canonical = `404Player`（`player404` 入 aliases）。
- 设备独立 `devices` 表，含服务器与退役设备（`seoul`、`aliyun-gz`）。
- 设备主键是人类可读 id + aliases；可选 `hardware.fingerprint_sha256` 作为附加属性（哈希存 `devices.jsonl`），非主键、不用于鉴权/D4。
- 一登录一 account；一账号多凭据（PAT/SSH/密码/OTP/恢复码各一条）。
- 读取：“复制 + 按住显示”都要。
- 编辑：所有台账 **append 修订**，读取取最高 `(rev, updated_ts)`；不再有 history 文件。
- 版本：台账**现在硬升 v2**，旧 binary fail closed；值库 Phase 1–3 仍 v1，Phase 4 再升。
- D7/D14：先明文 + 无 ACL，设计升级路径；`irreplaceable` 值在 Phase 4 前禁用。
- Phase 0 只设计；Phase 1 已按上述决策实施，真实台账已迁移为 v2。

---

## 12. Phase 1 实施结果（2026-11-12）

- `cred migrate-v2 --dry-run|--apply|--rollback|--report`：v1→v2 一次性迁移，dry-run 计数 6/5/3/8/11/10；二次 apply no-op。
- C++/Python reader 均为 v2：所有台账 append 修订，读取取最高 `(rev, updated_ts, line)`；v1 台账 fail closed 并提示迁移。
- 实体命令：`cred identity|device|app|account list [--json]`。
- doctor：schema/manifest、revision-conflict、引用完整性、设备注册、stale-presence、D4 presence、硬件指纹复用。
- GUI：7 标签页；实体页只读；凭证页现有操作；v1 banner；任何列不显示值。
- 真实台账已迁移（commit `43b8c30`）：6 identities / 5 devices / 3 apps / 8 accounts / 11 credentials / 10 presence；值库未动。
- 旧 binary 不再兼容 v2；host-b/host-c 需拉取并重编。
- 当时未做的实体编辑/归档、复制/按住显示/审计已由 Phase 2/3 完成（见 §13/§14）；仍剩 OTP 与加密/值库 v2。

---

## 13. Phase 2 实施结果（2026-11-12）

- 所有台账支持编辑/归档/恢复：追加 `rev = max_rev + 1`，保留历史；archive 同时写 `op/state/status`。
- CLI/Python：`identity|device|app|account add|edit|archive|restore`、`cred edit|archive|restore`、`--filter`。
- resolver 改为只在最高 rev 层报 `revision-conflict`；追加更高 rev 即解决。
- credential 归档后 `set/exec/git-credential` 拒绝；`is_helper_eligible` 只接受 active。
- GUI：新增 `编辑` / `归档` / `恢复` / `修订` / `新增应用`；实体页可编辑；每页搜索框；修订历史只读；冲突 banner。
- GUI 凭证编辑使用 account 选择器；account 被 credential 引用时禁止改 identity/app。
- 真实台账未被 Phase 2 测试修改；`~/.keys` 仍不存在。
- 剩余：Phase 3 复制/按住显示/审计/OTP；Phase 4 加密/值库 v2。

---

## 14. Phase 3 实施结果（2026-11-12）

- `复制值`：GUI 确认 → 剪贴板 → 30 秒自动清除（仅当仍是本程序写入）；历史/云尽力排除；审计。
- `按住显示`：首次会话确认；按住显示、松开/失焦隐藏；`hold_value` 清空；审计。
- 读取 gating：active、非 sshkey/cert、非 irreplaceable、D4、本机有非空值；点击时重查。
- `CredAudit`：`~/.keys/audit.jsonl`（`CRED_KEYS_DIR` 兼容），字段固定、无值；copy/reveal/set/unset/exec/helper-get/doctor；1 MB 轮转。
- GUI 审计页只读列表；C++/Python CLI 接入审计；`is_helper_eligible` 运行时守卫；`sensitivity=irreplaceable` 的 set 拒绝。
- **OTP 未做**（维护者 2026-11-12 决定，留 Phase 3.5）。
- 验证：C++ ctest 1/1（audit/gate/clipboard decision）；Python 15/15；Phase 3 GUI E2E 通过（dummy 值复制/2 秒清除/按住显示/审计无值）。
- 真实台账与 `~/.keys` 未被 Phase 3 测试修改。
