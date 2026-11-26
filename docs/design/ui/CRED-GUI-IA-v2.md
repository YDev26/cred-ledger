# 凭证视图 GUI 信息架构 v2

> 路径：`docs/design/ui/CRED-GUI-IA-v2.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-GUI-IA-v2.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> 状态：Phase 1 标签页 + Phase 2 编辑/归档/搜索/修订 + Phase 3 复制/按住显示/审计已实现；OTP 延后。
> 本文件不含值；所有“值”操作只描述交互，不描述内容。
> 相关：[CRED-DESIGN-v2.md](../data/CRED-DESIGN-v2.md) · [CRED-VALUE-STORE-v2.md](../data/CRED-VALUE-STORE-v2.md)

---

## 1. 设计原则

1. **默认不显示值**：任何表格列、标题、状态栏都不出现值。
2. **元数据可读**：用户名、主机、用途、状态、过期时间可以显示。
3. **显式暴露**：复制/按住显示必须由用户主动触发，并有确认与审计。
4. **可回滚**：归档/卸载/删除值都有确认；不物理删除台账。
5. **兼容旧习惯**：从菜单“凭证”进入时默认落在“凭证”标签页。
6. **无新库**：继续 Win32 / Common Controls（Tab、ListView、Button、Edit、Static）。
7. **版本明确**：检测到 v1 台账时显示“需要迁移”banner，不进入双读写旧模式。

---

## 2. 总体结构

```
凭证视图（容器子窗口）
├─ 顶部：root | machine | generation | 明文值库徽标 | doctor 计数
├─ 标签页：概览 / 身份 / 设备 / 应用与账号 / 凭证 / 体检 / 审计
└─ 底部：状态栏 + 操作按钮（随标签页变化）
```

### 2.1 标签页与阶段

| Tab | Phase 1 | Phase 2 | Phase 3 |
|---|---|---|---|
| 概览 | 只读计数/健康 | 同左 | 同左 |
| 身份 | 只读列表 | 新增/编辑/归档 | 同左 |
| 设备 | 只读列表 | 新增/编辑/归档 | 同左 |
| 应用与账号 | 只读列表 | 新增/编辑/归档 + 账号选择器 | 同左 |
| 凭证 | 现有全部操作 | + 编辑/归档、账号选择器 | + 复制/按住显示 |
| 体检 | 只读 | + 引用/修订/设备检查 | 同左 |
| 审计 | 占位 | 占位 | 只读本地审计 |

---

## 3. 各标签页

### 3.1 概览

只读卡片/计数：

- 身份数、设备数、app 数、账号数、credential 数；
- 有值 / 缺值 / 过期 / D4 error 数；
- 最近一次 doctor 时间；
- v1 台账迁移提示（若有）。

按钮：`刷新`、`体检`。

### 3.2 身份

列：

`ID | KIND | LABEL | DOMAIN | OWNER | STATUS | ACCOUNTS | DEVICES | UPDATED`

- `ACCOUNTS` / `DEVICES` 是计数（点击可跳到过滤后的账号/设备页，Phase 2）。
- Phase 2 按钮：`新增`、`编辑`、`归档`。
- 编辑对话框字段：`id`（只读）、`kind`、`label`、`display`、`domain`、`owner_id`（下拉）、`aliases`（多行/逗号分隔）、`status`、`note`。
- `id` 创建后不可改；改名用 `display`/`aliases`。

### 3.3 设备

列：

`ID | OS | ROLE | TRUST | OWNER | ALLOWED IDENTITIES | POLICY | VALUE STORE | PRESENCE | FINGERPRINT | STATUS`

- `POLICY` 显示 `github=deny` 等摘要。
- `VALUE STORE` 只显示路径/加密状态，不显示内容。
- `FINGERPRINT` 只显示 `recorded` / `absent` / `conflict`，**不显示哈希原文**。
- Phase 2 按钮：`新增`、`编辑`、`归档`。
- 编辑对话框字段：`id`（只读）、`label`、`os`、`role`、`trust_zone`、`owner_id`、`allowed_identity_ids`（多选）、`aliases`、`address`、`value_store`（路径/加密只读或受限编辑）、`policy`、`status`、`note`。
- 不允许在 GUI 修改 `value_store` 指向的文件内容。

### 3.4 应用与账号

列：

`ID | IDENTITY | APP | USERNAME | HOST | TARGET DEVICE | PURPOSE | CREDS | PRESENCE | STATUS`

- 支持按 identity/app/status 过滤（Phase 2）。
- Phase 2 按钮：`新增`、`编辑`、`归档`。
- 新增账号时：先选 identity 和 app，再填 username/host/tenant/target_device/purpose/domain/status。
- 账号只存元数据；密码/OTP 由 credential 行承载。

### 3.5 凭证

保留现有列并新增：

`ID | KIND | ACCOUNT | IDENTITY | APP | HOST | EXPIRES | PRESENCE | HAS-VALUE | KEYS | STATE | REV`

- 现有按钮保留：`初始化`、`设置值`、`删除值`、`新增`、`helper`、`刷新`、`体检`、`返回`。
- Phase 2 新增：`编辑`、`归档`、账号选择器（新增 credential 时选 account）。
- Phase 3 新增：`复制值`、`按住显示`。
- `HAS-VALUE`/`KEYS`/`FILE` 仍是状态指示，不显示值。
- 新增 credential 对话框扩展现有 13 字段：
  - `account_id`（必选，Phase 2 起）
  - `value_kind`、`sensitivity`、`recovery`（下拉）
  - `identity_id`/`app_id` 由 account 自动带出（只读）
  - 仍然没有 value 字段。

### 3.6 体检

列：

`LEVEL | CODE | MESSAGE | ENTITY/ID | FILE | LINE`

- 新增检查：引用完整性、revision-conflict、stale-presence、device-unregistered、archived-reference、D4 扩展。
- 后台线程运行，不阻塞 UI。
- 点击某行可跳到对应实体/凭证（Phase 2）。

### 3.7 审计（Phase 3）

列：

`TS | ACTION | CREDENTIAL | ACCOUNT | SOURCE | RESULT`

- 只读本地 `~/.keys/audit.jsonl`。
- 无值、无剪贴板内容。
- 支持按 action/credential 过滤。

---

## 4. 关键流程

### 4.1 打开凭证视图

- 菜单“凭证 → 打开台账”进入，默认“凭证”标签。
- 菜单“凭证 → 体检”进入并立即运行 doctor。
- 顶部显示 root、machine、generation、明文值库徽标。

### 4.2 新增/编辑/归档实体（Phase 2）

1. 点击 `新增`/`编辑`/`归档`。
2. 模态对话框；字段按实体类型显示。
3. 实时校验：必填、枚举、引用存在、id 格式。
4. 保存前显示 JSON 修订预览（不含值）。
5. 确认后 append 修订行；列表刷新；状态栏提示。
6. 归档需二次确认；说明“不会物理删除，历史/引用保留”。

### 4.3 新增/编辑 credential

- 新增：现有 13 字段 + account 选择器 + `value_kind/sensitivity/recovery`。
- 编辑：只改元数据；不显示值；保存 append `rev+1` 修订行（不原地改、无单独 history 文件）。
- 归档：append `op: archive` / `state=archived`；不删除值文件（值由 `删除值` 单独处理）。

### 4.4 设置/删除值（现有）

- `设置值`：隐藏输入 + 两次确认；不回显旧值；D4/白名单检查；只写 `~/.keys`。
- `删除值`：二次确认；只删本机值，不改台账。
- `sensitivity=irreplaceable`：Phase 4 前拒绝设置。

### 4.5 复制值（Phase 3）

1. 选中 credential。
2. 点击 `复制值`。
3. 确认对话框：说明“值会进入剪贴板，30 秒后自动清除”。
4. 成功后状态栏倒计时；不显示值。
5. 30 秒后若剪贴板仍是本程序写入的，清除。
6. 审计 `copy`。

### 4.6 按住显示（Phase 3）

1. 选中 credential。
2. 点击 `按住显示`；首次每会话确认。
3. 按住鼠标/键盘时，临时只读控件显示值；松开/失焦立即隐藏。
4. 隐藏时清零 buffer；不进入剪贴板。
5. `sshkey` / `irreplaceable` 按钮禁用。
6. 审计 `reveal`。

### 4.7 搜索/过滤（Phase 2）

- 每个标签页一个过滤框。
- 匹配 id、label、username、host、purpose、note；大小写不敏感。
- **永不搜索值**。
- 过滤结果为空时显示提示，不报错。

### 4.8 v1 台账（需要迁移）

- 检测到任何台账文件仍是 `v:1` 或缺少 `manifest.json` 时：
  - 顶部 banner：“检测到 v1 台账，请先运行 `cred migrate-v2 --apply`”；
  - 不进入双读写模式；实体页/凭证页只显示只读提示；
  - 不自动迁移、不自动改写文件。
- 迁移后重新打开视图，显示 generation 2。

### 4.9 冲突

- doctor 报 `revision-conflict` 时：
  - 顶部持久 banner；
  - 对应实体行标红；
  - 不自动选边；
  - 提供“查看修订”对话框（只读），由用户写更高 rev 解决。

---

## 5. 掩码与确认规则

| 操作 | 确认 | 显示值 | 审计 |
|---|---|---|---|
| 设置值 | 两次输入 + 确认 | 隐藏输入 | `set` |
| 删除值 | 二次确认 | 否 | `unset` |
| 复制值 | 确认 + 倒计时 | 否 | `copy` |
| 按住显示 | 首次每会话确认 | 按住时临时显示 | `reveal` |
| 编辑元数据 | 保存前预览 | 否 | `update` |
| 归档 | 二次确认 | 否 | `archive` |
| helper 安装/卸载 | 二次确认 | 否 | 无（git config 操作） |
| 删除台账行 | **不提供**（只归档） | — | — |

- 任何列都不显示值。
- 错误对话框只显示错误码/路径，不回显值。
- 状态栏不显示值。

---

## 6. Win32 实现要点

- 继续使用现有 `CredView` 容器子窗口与 `GWLP_USERDATA`。
- 用 `WC_TABCONTROL`（`SysTabControl32`）承载标签页；每个标签页一个 `ListView`。
- 现有两个 ListView（台账、体检）迁移到“凭证”“体检”标签页；布局随 `WM_SIZE` 调整。
- 对话框沿用现有模式：`WS_POPUP | WS_CAPTION | WS_SYSMENU`、`EnableWindow(owner,FALSE)`、嵌套 `GetMessage` 循环、`IsDialogMessageW`。
- 字体统一 `DEFAULT_GUI_FONT`。
- 不引入 ImGui/第三方 UI 库。
- 后台 doctor 线程与 `WM_APP+1` 保持不变。
- 剪贴板：`OpenClipboard`/`SetClipboardData`/`GetClipboardSequenceNumber`；定时器 `SetTimer`。
- 按住显示：`WM_LBUTTONDOWN`/`WM_LBUTTONUP` 或 `WM_KEYDOWN`/`WM_KEYUP`；失焦 `WM_KILLFOCUS` 隐藏。
- 所有新控件 ID 使用独立区间，避免与现有 `2001–2008`、`3001–3003`、`4014`、`5001–5005` 冲突。

---

## 7. 验收清单

### Phase 1

- 凭证视图打开；7 个标签页可见；默认“凭证”。
- 身份/设备/应用与账号只读列表显示迁移数据。
- 凭证页现有按钮全部可用。
- 无值列；无值出现在标题/状态栏/日志。
- v1 台账显示“需要迁移”banner；新 binary 读 v2。
- 旧 binary 明确提示升级，不静默失败。
- 体检后台运行；新增引用/设备检查。
- 原文本/表格编辑模式切换不受影响。

### Phase 2

- 每个实体可新增/编辑/归档；校验与冲突提示正确。
- credential 可编辑/归档；当前修订唯一；append 修订不产生重复 id 错误。
- 搜索只匹配元数据。
- 账号选择器工作；`account_id` 自动带出 identity/app。
- 冲突 banner 与“查看修订”。

### Phase 3

- 复制 30 秒清除；其他程序改写剪贴板不误清。
- 按住显示按住/松开/失焦行为正确；buffer 清零。
- `sshkey`/`irreplaceable` 禁用。
- 审计页只读、无值。
- 截图/远程风险提示可见。
