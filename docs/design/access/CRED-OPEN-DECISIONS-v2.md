# 凭证管理器 v2 · 待定决策

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 路径：`docs/design/access/CRED-OPEN-DECISIONS-v2.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-OPEN-DECISIONS-v2.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> 状态：**P0/P1 已定，Phase 1–3 已按此实施**（2026-11-12）；OTP 留 Phase 3.5，加密留 Phase 4。
> 用法：每条决策有编号、优先级、默认建议、状态。维护者 确认后把 `状态` 改为 `已定`，并写明日期与结论。
> 相关：[CRED-DESIGN-v2.md](../data/CRED-DESIGN-v2.md) · [CRED-SCHEMA-v2.md](../data/CRED-SCHEMA-v2.md) · [CRED-THREAT-MODEL-v2.md](CRED-THREAT-MODEL-v2.md)

---

## 1. 优先级定义

| 级别 | 含义 |
|---|---|
| **P0** | 阻塞 Phase 1（元数据台账/迁移），必须先定 |
| **P1** | 阻塞 Phase 2/3（编辑、读取），可在 Phase 1 后定 |
| **P2** | 可后定，不阻塞当前实现 |

状态：`已定` / `待定` / `需重开`。

---

## 2. 已定决策

| # | 决策 | 结论 | 日期 |
|---|---|---|---|
| D2-1 | 身份清单 | `personal` / `work` / `anonymous` 三个 persona | 2026-11-12 |
| D2-2 | 设备建模 | 独立 `devices` 表；`owner_identity` 指向 person/persona | 2026-11-12 |
| D2-3 | 读取方式 | 复制 + 按住显示**都要** | 2026-11-12 |
| D2-4 | D7/D14 | v2 先明文 + 无 ACL；设计升级路径；实施前再决策加密 | 2026-11-12 |
| D2-5 | 实施顺序 | 先设计评审，再写代码 | 2026-11-12 |
| D2-6 | 匿名身份 canonical | `404Player`；`player404` 入 aliases | 2026-11-12 |
| D2-7 | 设备范围 | 包含服务器与退役设备（`seoul`、`aliyun-gz`） | 2026-11-12 |
| D2-8 | 账号/凭据粒度 | 一登录一 account；一账号多凭据 | 2026-11-12 |
| D2-9 | 编辑语义 | 所有台账文件 append 修订；读取取最高 `(rev, updated_ts)` | 2026-11-12 |
| D2-10 | 版本策略 | 台账现在硬升 v2；旧 binary fail closed；值库 v1 至 Phase 4 | 2026-11-12 |
| D2-11 | 设备指纹 | 可选 `hardware.fingerprint_sha256` 哈希存 `devices.jsonl`；非主键、不用于鉴权/D4 | 2026-11-12 |

---

## 3. P0（阻塞 Phase 1）

### P0-1 `player404` vs `404Player`

- **结论**：`404Player` 为 canonical；`player404` 放入 `aliases`。
- **影响**：`idn-anonymous`、`acct-github-anonymous`、`gh-player404-pat` 的显示与搜索。
- **状态**：**已定**（2026-11-12）。

### P0-2 设备台账范围

- **结论**：包含服务器与退役设备（`seoul` 为 server、`aliyun-gz` 为 retired）；手机/路由器以后按需加入。
- **影响**：`devices.jsonl` 行数；`presence` 的 `device_id` 校验；D4 范围。
- **状态**：**已定**（2026-11-12）。

### P0-3 设备 id 稳定性

- **结论**：人类可读稳定 id + aliases 作为主键；可选 `hardware.fingerprint_sha256` 作为附加属性（哈希存 `devices.jsonl`），不存原始序列号；不作主键、不用于鉴权/D4/关联查询；可缺失、可漂移，只触发 doctor warning。
- **影响**：设备合并/迁移/审计的可读性；指纹可辅助发现硬件复用，但不自动合并。
- **状态**：**已定**（2026-11-12）。

### P0-4 账号粒度

- **结论**：一个登录一个 account；组织/租户放 `tenant`；同一 app 的多个登录建多个 account。
- **影响**：`accounts.jsonl` 唯一键 `(app_id, host, username)`。
- **状态**：**已定**（2026-11-12）。

### P0-5 credential 粒度

- **结论**：一账号多凭据；密码、OTP seed、恢复码、SSH key、PAT 各一条 credential，各自 id、审计、`value_kind`。
- **影响**：值库 key、helper/exec、审计、轮换。
- **状态**：**已定**（2026-11-12）。

### P0-6 编辑语义

- **结论**：所有台账文件 append 修订；读取按 id 取最高 `(rev, updated_ts, 行号)`；不再有 hybrid 重写/history 文件。
- **影响**：Phase 2 的写路径、冲突处理、Git 合并；旧 binary 不支持 v2。
- **状态**：**已定**（2026-11-12）。

### P0-7 版本策略

- **结论**：台账现在硬升 v2；旧 `cred.exe`/`cred.py` 明确 fail closed；值库 Phase 1–3 仍 v1，Phase 4 再升。
- **影响**：迁移后三台机器需重编/升级；Phase 4 再有一次值库分界。
- **状态**：**已定**（2026-11-12）。

---

## 4. P1（阻塞 Phase 2/3）

### P1-1 不可重建机密清单

- **问题**：哪些账号只存元数据/指针，Phase 4 前拒绝 `set`？
- **建议**：恢复码、OTP 备份码、root/管理员密码、钱包 seed、域名注册商恢复码、无备份的证书私钥；统一用 `sensitivity=irreplaceable` 阻断。
- **结论**：Phase 3 起 `sensitivity=irreplaceable` 的 `set` 与 copy/reveal 一律拒绝；具体清单仍可在 Phase 4 前细化。
- **影响**：`set` 拒绝规则；`doctor` warning；用户预期。
- **状态**：**已定（阻断规则）**。

### P1-2 读取护栏细节

- **结论**：复制 30 秒自动清除；按住显示首次每会话确认，暂不加 OS 再认证（Phase 4 可加）。
- **影响**：Phase 3 交互与实现复杂度。
- **状态**：**已定**（2026-11-12）。

### P1-3 TOTP 是否纳入 Phase 3

- **结论**：**本期不做 OTP**；seed/当前码留到 Phase 3.5。
- **影响**：敏感度、实现（CNG/Python stdlib）、审计。
- **状态**：**已定**（2026-11-12）。

### P1-4 审计位置

- **结论**：只在本机 `~/.keys/audit.jsonl`；repo 级审计是单独决策。
- **影响**：隐私、合并、跨机可见性。
- **状态**：**已定（本机）**。

### P1-5 CLI copy

- **结论**：仅 GUI；CLI 保持自动化路径（helper/exec），不输出值。
- **影响**：CLI 攻击面、脚本兼容。
- **状态**：**已定（仅 GUI）**。

---

## 5. P2（可后定）

### P2-1 app domains 与白名单

- **问题**：`apps.domains` 是否驱动 helper 白名单？
- **建议**：不驱动；白名单继续硬编码 `github.com`、`192.0.2.14:3000`。
- **状态**：待定（默认不驱动）。

### P2-2 SSH 建模

- **问题**：SSH 作为 `app-ssh` + `target_device_id`，还是 key 直接挂设备？
- **建议**：`app-ssh` + account 的 `target_device_id`；保持统一账号模型。
- **状态**：待定（默认按建议）。

### P2-3 history 是否进仓

- **结论**：不需要单独的 history 文件；全部台账 append 修订，历史在文件内。
- **状态**：**已定**（2026-11-12）。

### P2-4 散落凭证是否登记

- **问题**：现有 `.env`/`token.txt`/`auth.json` 等是否登记为账号/指针？
- **建议**：只登记愿意纳管的；不导入值；保留原文件路径作为 `store` 指针。
- **状态**：待定。

---

## 6. 决策记录模板

```markdown
### P?-? 标题

- **结论**：
- **日期**：YYYY-MM-DD
- **理由**：
- **影响文件/阶段**：
- **回滚方式**：
```

---

## 7. 决策对阶段的影响

| 决策 | 阻塞阶段 | 状态 / 默认行为 |
|---|---|---|
| P0-1 | Phase 1 迁移 | 已定：`404Player` canonical，`player404` alias |
| P0-2 | Phase 1 设备行 | 已定：含 seoul/aliyun-gz |
| P0-3 | Phase 1 设备 id | 已定：稳定名 + aliases 主键；可选哈希指纹为附加属性 |
| P0-4 | Phase 1 account | 已定：一登录一 account |
| P0-5 | Phase 1 映射 | 已定：一账号多凭据 |
| P0-6 | Phase 2 写路径 | 已定：全部 append 修订 |
| P0-7 | Phase 1 版本 | 已定：台账现在硬升 v2；值库 v1 至 Phase 4 |
| P1-1 | Phase 3 `set` | 已定：`irreplaceable` 的 set/copy/reveal 一律拒绝 |
| P1-2 | Phase 3 UX | 已定：复制 30 秒清除；按住显示首次会话确认 |
| P1-3 | Phase 3 | 已定：本期不做 OTP（Phase 3.5） |
| P1-4 | Phase 3 | 已定：本机 `~/.keys/audit.jsonl` |
| P1-5 | Phase 3 | 已定：仅 GUI 复制；CLI 不输出值 |

---

## 8. 下一步

1. P0/P1 已定，Phase 1–3 已实施；剩余 P2 项按需再定。
2. Phase 3.5：OTP seed/当前码（单独评审）。
3. Phase 4：值库加密/ACL 与 `irreplaceable` 解禁。
