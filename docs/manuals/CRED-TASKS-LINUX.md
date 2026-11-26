# Linux 任务书 · 天选接入凭证台账（2026-11-12）

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 历史运行说明：旧 Python/迁移/多副本参数已在 OPT-04 删除；下文保留历史，不作为当前执行指令。当前能力与替代见 [回执 §12](../log/OPT-04-EXECUTION-RECEIPT.md#12-授权删除与单后端收缩)。

> 目标机：`host-c`（Linux，Python3）
> 仓库：从 Gitea 拉取的 `cred-ledger`
> 前置阅读：`docs/CRED-HANDOFF-2026-11-12.md`、`creds/README.md`
> **文档与任务过程中不得出现任何 token/值。**
> **v2 提示（2026-11-12）：** 台账已硬升 v2 并完成迁移（append 修订）。
> 本任务书按 v2 编写；格式见 [CRED-SCHEMA-v2.md](../design/data/CRED-SCHEMA-v2.md)。

---

## 1. 你会得到什么

- 本机值库：`~/.keys/host-c.json`（明文、无 ACL；只在本机）。
- 本机机器名/根目录：`~/.config/cred/machine`、`~/.config/cred/root`。
- git helper：Gitea 与 GitHub 的推送走 `src/legacy/cred.py`，不再依赖 GCM。
- 台账新增：`gitea-host-c-push` 的规范记录 + 本机 presence 行（元数据，可提交到 Gitea）。

**不会发生**：值不会进仓/台账；不会自动签 Gitea token；不会自动 push。

---

## 2. 前置

1. 已从 Gitea clone/pull 本仓。
2. 台账必须已是 **schema v2**（有 `creds/manifest.json`）。若仍是 v1，先在
   Windows/host-a 运行 `cred.exe migrate-v2 --apply`，再 pull。
3. `python3 --version` 可用（3.8+）。
4. 在 Gitea（首尔，`http://192.0.2.14:3000`）给天选签一个 token：
   - 名称建议：`gitea-host-c-push`；
   - scope：`write:repository`；
   - 把 token 放进一个仅本人可读的文件，例如 `~/.config/gitea/token.txt`（600）。
5. GitHub 发布用 `gh-player404-pat`（台账已有该 id）；值在你自己准备的 600 文件里。
6. 确认 `creds/index.jsonl` 里已有 `gh-player404-pat`；`gitea-host-c-push` 若没有，
   由 bootstrap 的 `--add-entry` 补。

---

## 3. 步骤

### 3.1 Gitea（新增台账条目 + 本机值 + helper）

```sh
cd <repo>
chmod +x scripts/setup/cred-bootstrap.sh

# 先 dry-run
./scripts/setup/cred-bootstrap.sh \
  --machine host-c \
  --id gitea-host-c-push \
  --token-file ~/.config/gitea/token.txt \
  --add-entry --dry-run

# 确认输出无误后真跑
./scripts/setup/cred-bootstrap.sh \
  --machine host-c \
  --id gitea-host-c-push \
  --token-file ~/.config/gitea/token.txt \
  --add-entry
```

- 默认只改本仓的 git helper（仓库级）。
- 想全局生效才加 `--global`。
- `--add-entry` 会往 `creds/index.jsonl` / `presence.jsonl` 追加元数据；**不写值**。

### 3.2 GitHub（发布凭证）

```sh
./scripts/setup/cred-bootstrap.sh \
  --machine host-c \
  --id gh-player404-pat \
  --host github.com \
  --token-file <github-600-file> --dry-run

./scripts/setup/cred-bootstrap.sh \
  --machine host-c \
  --id gh-player404-pat \
  --host github.com \
  --token-file <github-600-file>
```

- `gh-player404-pat` 已在台账，不需要 `--add-entry`。
- 天选允许 GitHub（D4 只限制台式）。

### 3.3 验证（不打印值）

```sh
python3 src/legacy/cred.py list --machine host-c
python3 src/legacy/cred.py doctor --machine host-c --root .

# 只显示 username，password 行被过滤
printf 'protocol=http\nhost=192.0.2.14:3000\n\n' | \
  python3 src/legacy/cred.py git-credential --id gitea-host-c-push get | \
  grep '^username='

printf 'protocol=https\nhost=github.com\n\n' | \
  python3 src/legacy/cred.py git-credential --id gh-player404-pat get | \
  grep '^username='

git config --local --get-all credential.helper
```

### 3.4 提交台账元数据

bootstrap 只在台账/presence 追加行；请 review 后：

```sh
git diff -- creds/
git add creds/index.jsonl creds/presence.jsonl
git commit -m "Cred: add host-c ledger presence"
git push gitea main
```

> 只用 Gitea 远端；不要把 `~/.keys`、token 文件或任何值提交。

---

## 4. 验收

1. `cred.py list --machine host-c`：`gitea-host-c-push` / `gh-player404-pat` 的 `KEYS=YES`。
2. `cred.py doctor`：没有新的 `missing-store`；D4 检查按 Linux 子集执行（不查 Windows 凭据/SSH pub）。
3. `git push`/`git ls-remote` 到 Gitea 成功，不再弹 GCM。
4. GitHub 发布操作由你手动执行；helper 能返回凭证。
5. `creds/` 的 diff 只有元数据，没有值。

---

## 5. 回滚

```sh
# 撤 helper + 删除本机该 id 的值
./scripts/setup/cred-bootstrap.sh --machine host-c --id gitea-host-c-push --rollback
./scripts/setup/cred-bootstrap.sh --machine host-c --id gh-player404-pat --host github.com --rollback

# 连 ~/.keys 一起删（需输入 DELETE 确认）
./scripts/setup/cred-bootstrap.sh --machine host-c --id gitea-host-c-push --rollback --purge
```

- 台账/presence 的元数据行不会被自动删除；如需撤销，review 后追加 `op=archive` 修订（不物理删除）。
- Gitea token 由你在 Gitea 侧吊销。

---

## 6. 已知限制

- Linux `cred.py doctor` 是子集：不查 Windows Credential Manager / SSH 公钥。
- helper 必须固定 `--id`；同一 host 多条时不会隐式选择。
- 每机 token 独立；值不跨机同步。
- `CRED_KEYS_DIR` 只用于测试/高级用法，正常情况不要设。
- 值库明文、无 ACL（维护者 决定）；同账户程序可读。

---

## 7. 回执格式（发给台式/Player）

请只回元数据与结果，**不要贴 token/值**：

```
machine: host-c
gitea id: gitea-host-c-push
github id: gh-player404-pat
cred.py list: KEYS=YES / ...
cred.py doctor: errors=... warnings=... infos=...
git helper: local entries = ...
push test: OK / FAIL (错误摘要)
ledger diff: 新增 N 行（只列 id/字段）
```
