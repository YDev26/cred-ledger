# CredLedger UI 双语清单

> 路径：`docs/design/ui/CRED-UI-BILINGUAL.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-UI-BILINGUAL.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> 命名：对外 `CredLedger`，中文「凭证管理器」，数据体「凭证夹」，CLI `cred`。
> 格式统一 `中文(English)`；英文单行、简短。
> **不翻译**由 JSONL 自然解析出的值、文件名、路径、key ID、secret/私钥内容，以及契约 `field_labels` 驱动的表头。

## A. 本次已落地（固定 UI）

### 窗口 / 菜单

| 位置 | 文本 |
|---|---|
| 窗口标题 | `凭证管理器 (CredLedger)` |
| 顶级菜单 | `凭证夹(Cred Folder)` |
| 顶级菜单 | `Git 助手(Git Helper)` |
| 子菜单 | `打开凭证夹(Open Folder)...` |
| 子菜单 | `返回欢迎(Back)` |
| 子菜单 | `退出(Exit)` |

### 欢迎页

| 元素 | 文本 |
|---|---|
| 标题 | `凭证管理器 (CredLedger)` |
| 说明 | `选择一个含 ui-contract.jsonl 的凭证文件夹(Select a credential folder)` |
| 按钮 | `打开凭证夹(Open Folder)` |
| 按钮 | `退出(Exit)` |

### 凭证页

| 元素 | 文本 |
|---|---|
| 概览 tab | `概览(Overview)` |
| 搜索标签 | `搜索(Search)` |
| 按钮 | `新增(Add)` / `编辑(Edit)` / `删除(Delete)` / `恢复(Restore)` |
| 按钮 | `历史(History)` / `原始(Raw)` |
| 按钮 | `显示已删除(Show Deleted)` / `隐藏已删除(Hide Deleted)` |
| 按钮 | `重载(Reload)` / `返回欢迎(Back)` |
| 详情按钮 | `显示(Show)` / `隐藏(Hide)` / `复制(Copy)` |
| 合成字段 | `私钥内容(Private Key)` |
| 空值 | `（空）(empty)` / `（无法读取）(unreadable)` |

### 对话框

| 元素 | 文本 |
|---|---|
| 记录 | `新增记录(Add Record)` / `编辑记录(Edit Record)` |
| 记录按钮 | `保存(Save)` / `取消(Cancel)` |
| 历史 | `修订历史(History)` / `恢复选中(Restore Selected)` |
| 原始文本 | `原始文本(Raw JSONL)` / `关闭(Close)` |
| Git 助手 | `Git 助手(Git Helper)` |
| Git 助手字段 | `仓库(Repo)` / `凭证夹(Folder)` / `Gitea key` |
| Git 助手按钮 | `浏览...(Browse...)` / `加载 key(Load Keys)` |
| Git 助手 scope | `当前仓(This Repo)` / `全局(Global)` |
| Git 助手操作 | `预览(Preview)` / `安装(Install)` / `移除(Remove)` / `关闭(Close)` |
| 目录选择 | `选择目录(Select Folder)` / `选择凭证夹(Cred Folder)` / `选择 Git 仓库目录(Select Repository)` |

### 状态 / 概览 / 消息框（本轮已落地）

| 类别 | 文本 |
|---|---|
| 选中状态 | `选中(Selected): ...` / `[已删除(Deleted)]` |
| 无匹配 | `没有匹配的记录(No matches)` |
| 概览 | `凭证夹(Cred Folder): ...` / `当前(Current) N 行 / 历史(History) M 行` / `警告(Warnings):` |
| 剪贴板 | `已复制字段(Copied) ...；N 秒后清除(auto-clear)` / `剪贴板已清除(Clipboard cleared)` / `剪贴板将在(Clipboard clears in) N 秒(s)` / `剪贴板已被修改或无法打开，未清除(Clipboard changed or unavailable; not cleared)` |
| 消息框 | 选择记录/删除墓碑/恢复状态/复制确认/安装与移除 Git helper 的固定正文 |
| 错误前缀 | `文件夹不安全(Unsafe Folder)` / `字段格式错误(Invalid Field)` / `无法读取当前文件(Cannot read...)` 等固定前缀 |

动态错误详情（`load_folder`/clipboard 返回的 error）保持中文；固定前缀已双语。

## B. 建议后续（本轮未做）

| 类别 | 示例 | 建议 |
|---|---|---|
| 表头 | `ID`、`修订`、`状态`… | 由 `ui-contract.jsonl` 的 `field_labels` 驱动；改数据为 `中文(English)`，C++ 不硬编码 |
| 契约/模型错误文本 | `load_folder`、`clipboard_write_text` 的返回 | 中文为主；需要时在错误层加英文 |
| 其它动态长句 | 极长的组合提示 | 按需加英文，避免动态值被包进括号 |

## C. 明确不改

- JSONL 字段值、文件内容、文件名、路径、key ID、secret/私钥内容；
- `cred.exe` 命令名；
- `cred-ledger` 仓库目录、`CredLedger/` 源码目录、CMake project/exe 名（已统一为 `CredLedger`）；
- 表头字段名本身（只通过契约 `field_labels` 改展示）。
