# 值库 v2 与读取策略

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 路径：`docs/design/data/CRED-VALUE-STORE-v2.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-VALUE-STORE-v2.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> 状态：**Phase 3 已实现**（2026-11-12；OTP 延后到 Phase 3.5，维护者 决定）
> 本文件不含任何真实值；示例中的 `<secret>` 是占位符。
> **台账已定现在硬升 v2；值库 `~/.keys` 在 Phase 1–3 仍保持 `v:1`，Phase 4 加密门再升。**
> 相关：[CRED-DESIGN-v2.md](CRED-DESIGN-v2.md) · [CRED-THREAT-MODEL-v2.md](../access/CRED-THREAT-MODEL-v2.md) · [CRED-SCHEMA-v2.md](CRED-SCHEMA-v2.md)

---

## 1. 现状（值库 v1）

- 路径：`~/.keys/<machine>.json`；测试/高级可用 `CRED_KEYS_DIR` 覆盖目录。
- 形状：

```json
{"v":1,"machine":"host-a","items":{"<credential-id>":{"value":"<secret>","username":"<user>","updated":"2026-11-12"}}}
```

- 明文 JSON；无 ACL、无加密（D7 决策）；原子写（temp + `MoveFileExW`）。
- 值必须单行；空值/多行拒绝；CRLF/BOM 会被规范化。
- 只有 `set --stdin` 写入；无 `get/show/print/export`；helper/exec 是自动化路径。
- 台账 v2 与值库 v1 相互独立：台账 `v:2` 由新 binary 读取；值库仍是本机 v1 JSON。

---

## 2. 扩展形状（值库仍 `v: 1`）

```json
{
  "v": 1,
  "machine": "host-a",
  "device_id": "host-a",
  "crypto": {"mode": "plaintext", "provider": "none"},
  "items": {
    "<credential-id>": {
      "value": "<secret>",
      "username": "<user>",
      "updated": "2026-11-12",
      "kind": "password",
      "account_id": "acct-example",
      "sensitivity": "medium",
      "otp": null
    }
  }
}
```

### 2.1 字段

| 字段 | 必填 | 说明 |
|---|---|---|
| `v` | 是 | 值库继续 `1`（台账是 `2`；值库 Phase 4 再升） |
| `machine` | 是 | 机器名，与 `~/.config/cred/machine` 一致 |
| `device_id` | 否 | 新写建议加；必须等于 `machine` |
| `crypto` | 否 | `{mode:"plaintext", provider:"none"}`；Phase 4 才可能变 |
| `items` | 是 | key = credential id |
| `items.*.value` | 是 | 唯一承载秘密的字段 |
| `items.*.username` | 否 | 元数据；可来自 account |
| `items.*.updated` | 是 | 日期 |
| `items.*.kind` | 否 | `password/token/pat/sshkey/otp/recovery/cert/env/config/phrase` |
| `items.*.account_id` | 否 | 展示/审计用 |
| `items.*.sensitivity` | 否 | 与 credential 元数据一致 |
| `items.*.otp` | 否 | 仅非密参数：`{digits, period, algorithm}` |

### 2.2 Key 规则

- **按 credential id 存，不按 account id 存**。
- 一个账号的密码、OTP seed、恢复码是**多条 credential**：
  - `acct-x-password`（`kind=password`, `value_kind=password`）
  - `acct-x-otp`（`kind=password`, `value_kind=otp`）
  - `acct-x-recovery`（`kind=password`, `value_kind=recovery`）
- 这样 helper/exec/set/unset 不需要改 key 语义，审计也按 credential 粒度。
- 未来 UI 可以按 `account_id` 分组显示，不改存储 key。

---

## 3. 写入与持久化

### 3.1 原子写

- Windows：temp 文件 → `FlushFileBuffers` → `MoveFileExW(MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)`。
- Linux：temp 文件 → `fsync` → `os.replace` → 目录 `fsync`。
- 失败时保留原文件，删除 temp。
- 不产生额外明文备份文件。

### 3.2 权限

- Linux：`0600`；目录 `0700`。
- Windows：**不改 ACL**（维护者 决定）；`doctor` 继续打 `store-plaintext` info。
- 不在值库目录放 `.git`、备份、导出文件。

### 3.3 内存

- C++：临时 buffer 用 `SecureZeroMemory`；避免长生命周期副本。
- Python：`str` 无法可靠清零；避免日志/异常消息包含值，缩短生命周期。

---

## 4. 设备维度

- 值库是**设备特定**的：`~/.keys/<machine>.json`。
- 同一账号在另一台设备上的值不会自动出现；需要显式 `set`。
- 手动复制值到另一台设备：设计上视为**用户显式例外**，但应记录；自动同步/手机/云属于 D14 触发。
- 不建立跨机 identity-keyed 值库。

---

## 5. 读取策略（已定：复制 + 按住显示）

### 5.1 总则

- 在 Phase 3 之前，GUI 不提供任何读取入口；CLI 永远不提供 `get/show/print/export`。
- Phase 3 只提供两种 GUI 读取方式：**复制**、**按住显示**。
- 两者都必须：
  - 先选中一条 credential；
  - 显式点击；
  - 通过 D4 / 白名单 / `sensitivity` 检查；
  - 写本地审计（不含值）；
  - 不进入窗口标题、状态栏、日志、异常消息、命令行参数。
- `sshkey` 不提供复制/显示（走文件/agent 路径）。
- `sensitivity=irreplaceable` 在 Phase 4 前禁用复制/显示（值本身也不允许写入）。

### 5.2 复制到剪贴板

| 项 | 规则 |
|---|---|
| 入口 | GUI“复制值”按钮；确认对话框 |
| 剪贴板 | 只写系统剪贴板，不写 stdout |
| 自动清除 | 30 秒后，仅当剪贴板内容仍是本程序写入的才清除 |
| 序列号 | Windows 用 `GetClipboardSequenceNumber` 判断是否被其他程序改写 |
| 历史/云 | 尽力设置 `CanIncludeInClipboardHistory=0`、`CanUploadToCloudClipboard=0` |
| 审计 | `action=copy`, `result=ok/denied`；不记录值 |
| Linux | Phase 3 暂不做；等 `wl-copy`/`xclip` 策略确定后再议，不新增 Python 包 |
| 失败 | 剪贴板打开失败时提示，不重试到日志 |

> 复制不是“显示”；值不进入任何 UI 文本。

### 5.3 按住显示

| 项 | 规则 |
|---|---|
| 入口 | GUI“按住显示”按钮；首次每会话确认 |
| 交互 | 鼠标按下/键盘按住时，在临时只读控件显示；松开/失焦立即隐藏 |
| 掩码 | 默认 `********`；显示期间也不进入剪贴板 |
| 清除 | 隐藏时 `SecureZeroMemory` 临时 buffer |
| 禁用 | `sshkey`、`sensitivity=irreplaceable`、D4 拒绝项 |
| 审计 | `action=reveal`, `result=ok/denied`；不记录值 |
| 风险 | 截屏、肩窥、远程协助；见威胁模型 §6 |
| 再认证 | 是否要求 Windows Hello/本机口令：P1 待定（见 open decisions） |

### 5.4 不提供的路径

- CLI `get` / `show` / `print` / `export` / `--value`。
- 复制到 stdout、文件、环境变量（除显式 `exec`）。
- 浏览器 autofill / SendInput / 自动填表。
- 批量导出明文。

---

## 6. OTP（可选，Phase 3）

- `value` 存 Base32 seed；`otp` 只存非密参数（digits/period/algorithm）。
- 当前验证码按需生成，显示 6 位数字；**永不显示 seed**。
- Windows：CNG（`bcrypt.dll`）HMAC-SHA1；Base32 解码用本地小函数。
- Linux：Python stdlib `hmac`/`hashlib`/`base64`/`struct`。
- 不新增第三方库。
- 显示当前码也需显式动作；30 秒后自动隐藏；审计 `action=otp`。
- OTP 备份码/恢复码属于不可重建机密，Phase 4 前只允许元数据/指针。

---

## 7. 本地审计

### 7.1 文件

`~/.keys/audit.jsonl`（不进仓、不同步、不备份到 Gitea）。

### 7.2 字段

| 字段 | 说明 |
|---|---|
| `ts` | RFC3339 UTC |
| `device` | 设备 id |
| `credential_id` | credential id |
| `account_id` | 可选 |
| `action` | `set` / `unset` / `copy` / `reveal` / `otp` / `exec` / `helper-get` / `doctor` |
| `source` | `gui` / `cli` / `helper` / `bootstrap` |
| `result` | `ok` / `denied` / `missing` / `error` |
| `note` | 简短原因，绝不含值 |

### 7.3 规则

- append-only；按大小轮转（如 1 MB）。
- 不记录值、剪贴板内容、可能含值的命令行。
- 审计只在本机；repo 级审计是单独决策。

---

## 8. D7 / D14 与升级路径

### 8.1 当前立场

- Phase 1–3：**明文 + 无 ACL**（沿用 D7）；`doctor` 继续提示。
- 不因为“个人 app 密码”自动重开 D7；但记录风险与触发点。

### 8.2 阻断规则

- `sensitivity=irreplaceable` 的 credential：Phase 4 前拒绝 `set`，只允许元数据/指针。
- 不可重建清单（建议）：root 密码、恢复码、OTP 备份码、钱包 seed、域名注册商恢复、证书私钥。
- `recovery=not-resettable` 且本机有值：`doctor` warning。

### 8.3 D14 触发

- 值离开本机：自动同步、手机、云、共享。
- 存储不可重建机密。
- 触发后必须选择升级路径，再继续。

### 8.4 升级路径

| 选项 | 保护 | 跨平台 | 依赖 | 复杂度 |
|---|---|---|---|---|
| A 保持明文 | 仅靠 OS 账户/物理控制 | 是 | 无 | 最低 |
| B DPAPI + Linux 系统设施 | 离线文件、其他 OS 用户 | 部分 | 系统 API/gpg/libsecret | 中 |
| C 主密码 KDF + AES-GCM | 静态文件；可携带 | 是 | 系统 CNG/OpenSSL | 高 |
| D 外部管理器 | 成熟加密/共享 | 是 | 外部产品 | 中（运维） |

建议：Phase 4 先评估 B；需要跨机/手机时再考虑 C；不想自研加密则 D。

---

## 9. 验收测试

### 9.1 存储

- 原子写成功；失败保留旧文件。
- 单行值；空值/多行拒绝。
- BOM/CRLF 规范化。
- Linux `0600`；Windows 不改 ACL 且 doctor 提示。
- v1 旧文件可读；新字段可忽略。

### 9.2 复制

- 值进入剪贴板；30 秒后清除。
- 若其他程序改写剪贴板，不误清除。
- 剪贴板历史/云同步格式尽力排除。
- 审计有 `copy`，无值。
- 不写 stdout。

### 9.3 按住显示

- 按住显示、松开隐藏；失焦隐藏。
- 临时 buffer 清零。
- `sshkey` / `irreplaceable` 禁用。
- 审计有 `reveal`，无值。
- 截图/远程协助风险写入威胁模型。

### 9.4 OTP（若启用）

- RFC 6238 测试向量通过。
- 当前码显示；seed 永不显示。
- 审计有 `otp`，无 seed/码。

### 9.5 安全

- 仓库 `grep` 无值/无 token 前缀。
- pre-commit 拦截禁止字段与 secret pattern。
- `cred set` 无 `--stdin` 失败；`--value` 失败。
- helper 白名单/D4 不变。
