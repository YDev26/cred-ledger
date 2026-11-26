# 凭证夹管理器 v2

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 路径：`docs/design/data/CRED-FOLDER-MANAGER-v1.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-FOLDER-MANAGER-v1.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> 早期凭证夹设计。当前侧栏 UI、字段自举、Git / SSH 接线与限制以 [用户说明书](../../manuals/CRED-USER-MANUAL.md)、[开发说明书](../../manuals/CRED-DEV-MANUAL.md) 为准；本文件保留设计演变记录。

> 状态：新主线 UI（2026-11-12）；旧 JSONL 编辑器入口已移除，旧 helper/体检/审计保留在 `cred.exe` CLI。
> 本文件不含真实值；示例字段名只用于说明契约。
> v2：文件夹下所有 `.jsonl` 每个一 tab；支持新增/编辑/删除/恢复/历史，全部追加修订。

## 1. 入口

启动 `CredLedger.exe` 显示欢迎页：

- `打开凭证夹`：每次手动选择目录（不记住路径）；
- `退出`。

目录可以是任意位置，不要求 C:。程序只接受包含 `ui-contract.jsonl` 且校验通过的文件夹；否则显示“文件夹不安全”。

## 2. 凭证夹目录

```text
<凭证夹>\
  ui-contract.jsonl
  <contract 列出的>.jsonl
  ...（未列出的 JSONL 忽略，并显示 warning）
```

`ui-contract.jsonl` 每行一个文件契约：

```json
{"v":1,"kind":"ui-contract","file":"RF.jsonl","label":"RF","identity":"RF","key_fields":["UserName","platform"],"account_field":"UserName","platform_field":"platform","display_fields":["UserName","User","User_ID","Label","World","Key2","platform","purpose","write_source","permission","Time","note"],"secret_fields":["User","User_ID","Key2"],"time_field":"Time"}
{"v":1,"kind":"ui-contract","file":"identities.jsonl","label":"身份","identity":"identity","key_fields":["id"],"display_fields":["id","kind","label","domain","owner_id","status","note"],"secret_fields":[]}
```

字段：

- `v` = 1，`kind` = `ui-contract`；
- `file`：直接子 `.jsonl` 文件名；每个文件恰好一行契约；
- `label`：tab 标题；`identity`：身份标签（展示）；
- `key_fields`：分组 key；每行这些字段必须非空。已有行的 key 字段只读；新建记录时可填。
- `account_field` / `platform_field`：可选；若声明则每行必须非空；
- `hidden_fields`：系统字段（如 `v/entity/op/origin`），不进入表格/详情/编辑表单；
- `readonly_fields`：显示在详情但不可编辑（如 `created/updated_ts/rev`）；
- `display_fields`：旧字段，当前 GUI 已改为从 JSONL 自举；新契约无需提供；
- `secret_fields`：掩码/显示/复制（可为空）；
- `time_field`：可选，数字 epoch 按运行机器本地时间展示（标 UTC±偏移）；存储仍 UTC；
- `rev_field` / `updated_ts_field` / `op_field` / `state_field`：可选，默认 `rev/updated_ts/op/state`；
- `note`：可选自由文本备注，单行、建议 ≤2000 字符；不是 key、不是 secret，**不得写凭证值**。只有加入 `display_fields` 才会在表格/详情/搜索/历史/新增编辑中出现；全空列自动隐藏。旧数据没有 note 仍然合法，不需要迁移。
- RF 的 `Home2` 已重命名为 `Key2`，仍是 secret；新增 `purpose`（作用）、`write_source`（写入来源）、`permission`（权限）三个普通可选字段。旧行没有新字段值，编辑该行后写入新修订。
- `Game.jsonl` 的 `key_fields` 已改为 `["id"]`；`service`/`username` 是普通可编辑字段。

校验失败（缺契约、坏 JSON、路径穿越、缺失文件、坏行、key 字段空、secret 不在 display、文件夹内有 `.jsonl` 未声明）→ “文件夹不安全”，不进入凭证页；错误只含文件/行号/字段名，不含值。

## 2.1 追加修订

- 同一 `key_fields` 取最高 `(rev, updated_ts, 行号)` 作为当前版本。
- 新增：追加 `rev=1, op=create`；编辑：复制当前行，`rev+1, op=update`；删除：`rev+1, op=delete` 墓碑，当前隐藏；恢复：`rev+1, op=restore`。
- 每次追加前重读文件，取该 key 的**全局最大 rev + 1**；从历史旧修订恢复也不会输给当前墓碑。
- 旧 ledger 的 `id/rev/updated_ts/op` 直接兼容；RF 缺 `rev` 视为 1。
- 旧行永不物理删除；历史对话框保留全部修订。

## 2.2 统一 envelope 与迁移

所有行尽量补齐：`record_type`、`id`、`rev`、`created`、`updated`、`updated_ts`、`op`、`state`、`origin`；域字段保留。RF 迁移后 key 改为 `id`；旧文件保持自己的域字段。空字段/全空列在 UI 隐藏。

```bat
build\bin\Debug\cred.exe folder-migrate --folder D:\credentials --dry-run
build\bin\Debug\cred.exe folder-migrate --folder D:\credentials --apply --backup-dir D:\cred-backup
```

- 迁移前备份；逐文件原子重写；坏行中止；不迁移坏行；报告只含文件/行/字段名，不含值。
- 迁移只做一次；之后仍只追加修订。旧 `cred.exe` 不要求读取 RF。

## 2.3 Gitea / SSH 提取器

- 凭证夹应在 git 仓外；带值的 JSONL 不进 Gitea。契约示例可进仓。
- 新 GUI 不读 `~/.keys`；提取器只读凭证夹。
- 契约 `auth` 映射字段名，C++ 不写死 provider 字段：

  ```json
  {"file":"index.jsonl","secret_fields":["secret"],"auth":{"host_field":"host","username_field":"username","secret_field":"secret","ssh_key_field":"ssh_key"}}
  ```

  映射到 `secret` 的值必须同时列入 `secret_fields`，否则表格会当普通字段显示。
- 在 GUI 里编辑该行补 `secret`（token/密码）或 `ssh_key`（受管 `keys/` 文件名）；
  `auth` 映射字段即使当前全空也会出现在编辑表单里。
- git helper（stdout 只有 `username=...` / `password=...`；`store`/`erase` 一律 no-op）：

  ```bat
  git config --local credential.helper "!D:\path\cred.exe folder-git-credential --folder D:\Backup\creds --file index.jsonl --key gitea-host-a-push"
  ```

  git 会自动追加 `get`/`store`/`erase`。host 白名单 `github.com` / `192.0.2.14:3000` /
  `192.0.2.23` / `192.0.2.13` / `192.0.2.20`；
  `host-a` 拒绝 GitHub；非白名单 host 静默成功、不输出。
- SSH 提取器（只返回受管路径/用户名，不读取私钥内容）：

  ```bat
  cred.exe folder-keys --folder D:\Backup\creds
  cred.exe folder-ssh --folder D:\Backup\creds --file index.jsonl --key gitea-ssh --print key
  ```

  `ssh_key` 只能是 `keys/` 下的单层文件名；拒绝 `..`、盘符、符号链接/重解析点、
  Windows 设备名。`--print key|host|user` 默认 `key`。
- 提取器不写日志/审计，不把 secret 放进 argv；错误只含文件/key/host 字段名。
- Git helper 配置（只改 Gitea URL，不影响其它 host）：
  - CLI：`cred folder-git-config --folder DIR --key gitea-host-a-push --scope repo --repo DIR [--apply]`
    或 `--scope global [--apply]`；默认 dry-run，`--remove` 删除。
  - GUI：菜单栏 `Git helper`（与 `凭证夹` 同级）→ 选仓库路径、凭证夹路径 →
    `加载 key` → 选 scope/key → 预览 → 安装/移除。
  - 写入 `credential.http://192.0.2.14:3000.helper` 的空值重置 + folder helper；
    删除后该 URL 回到系统 GCM，不回退 GCM。
- GUI 详情面板把 auth 字段（host/username/secret/ssh_key）排在最前：
  - `secret` 默认 `••••••`，`显示` 切换明文，`复制` 带确认和 30 秒清除；
  - `ssh_key` 显示 `keys/` 下的文件名；
  - `私钥内容` 是 UI 合成字段，`显示` 打开只读多行窗口，`复制` 复制完整私钥；
  - 外部脚本写入后点 `重新加载`；GUI 不会自动监听文件变化。

## 3. 凭证页

- 顶部菜单：`凭证夹`（打开/返回欢迎/退出）+ `Git helper`；凭证页不再有单独的标题栏。
- 内容区：`概览` + 每个实际 `.jsonl` 文件一个 tab；概览显示路径、文件清单和行数。
- 概览显示各文件当前行数/历史行数/告警；刷新时重建 tab。
- 文件 tab：表格列按 `display_fields`；**全空列隐藏**；秘密列固定显示 `••••••` 或 `（空）`，秘密值不进入 ListView。
- 可选 `edit_fields` / `detail_fields`：表格仍用 `display_fields`；详情/编辑器可用更大字段集。详情面板可滚动，编辑表单可滚动，支持 40+ 字段；`readonly_fields` 不进入编辑提交。
- 搜索只匹配非秘密字段；不搜索秘密。
- 选中行下方详情面板按字段显示：
  - 非秘密字段：只读文本；
  - 秘密字段：只读值框 + 紧跟 `显示` / `复制`。
- 按钮排固定在搜索栏下方、表格上方；详情面板在表格下方独立滚动，字段多时也不会覆盖或挤压按钮。
- `显示`：点击显示明文，按钮变 `隐藏`；再次点击/切换行/离开页面恢复掩码并清空。无确认。
- `复制`：弹一次确认（字段名，不含值）；写入剪贴板；30 秒后按 sequence 清除；状态栏倒计时。
- 按钮：`新增` / `编辑` / `删除` / `恢复` / `历史` / `原始文本` / `显示已删除`；没有 `刷新` 按钮，操作后自动重载。
- 修改全部只追加行；删除后自动显示墓碑行，可查看历史/恢复。
- `原始文本`：打开当前文件整个 JSONL 的只读窗口，显示原始行/全部字段（含明文秘密）；标题/提示明确警告，不提供编辑/保存。
- `返回欢迎`：按钮排最后一项；销毁凭证页，回到欢迎页；不记住路径。概览页可用 `凭证夹 → 返回欢迎`。

## 4. 安全边界

- 凭证夹是**明文 JSONL**；契约/路径选择只做形状/身份门，不是加密，也不是 ACL 保证。
- 路径由用户手动选择；每次打开都要重新选择。
- 契约 `files` 只允许直接子文件；拒绝绝对路径、`..`、路径分隔符、符号链接越界。
- 表格/日志/错误不输出秘密值；详情临时明文在隐藏/切换时清空。
- 剪贴板 30 秒清除；第三方剪贴板工具/截屏/肩窥仍不可完全防护。

## 5. 旧 UI

- 旧 JSONL 文本/表格编辑器、旧 7 标签页台账、按住显示不再有菜单/欢迎页入口。
- 旧 `CredUi.cpp/.h` 已从工作树删除，保留在 git 历史；本版 UI 只构建凭证夹视图。
- 旧 CLI `cred.exe` 仍在，但不是本 GUI 主线。

## 5.1 字段审查

字段必要性、已有字段与 `note` 的边界见
[CRED-FIELD-REVIEW-2026-11-13.md](../../log/history/CRED-FIELD-REVIEW-2026-11-13.md)。
本轮只暴露 `note`，不裁剪任何现有字段。

## 6. 验收

- 欢迎页显示；`打开凭证夹` 每次弹目录选择。
- 合法契约文件夹显示表格/详情；秘密列掩码；显示/复制正常。
- 非法文件夹显示“文件夹不安全”，不进入表格。
- `返回欢迎` 可用；启动不自动打开上次路径。
