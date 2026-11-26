# 回执：cred 凭证功能未接入 GUI

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 路径：`docs/design/data/cred-ui-integration-receipt.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/cred-ui-integration-receipt.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> 早期整合回执，保留历史。WindowProcedure.h / Head_y1.h 已删除，当前 UI 模块入口见 [开发说明书](../../manuals/CRED-DEV-MANUAL.md) 与 [最新交接](../../log/history/CRED-HANDOFF-2026-11-14.md)，不要据此恢复旧菜单 / 全局状态。

- **回执对象**：负责 CredLedger 项目的会话 AI（用于后续调整修复）
- **抄送**：项目所有者
- **日期**：2026-11-11
- **仓库根**：`d:\Projects\cred-ledger`
- **状态**：事实核实完毕，待责任会话处理

## 1. 结论

**真。** 凭证台账功能被实现成了一个**独立的控制台程序 `cred.exe`**，没有接入
`CredLedger.exe` 的窗口、菜单或消息处理。

更准确地说：不是“功能附在 UI 上”，而是 **GUI 之外并行多了一个 exe**；GUI 目标连
承载凭证逻辑的 `cred_core` 静态库都没有链接。

历史澄清：已跟踪的提交里从未存在过“UI 内凭证管理”功能，所以不是把已有 UI 功能
拆出去，而是**从来就没加进去**。

## 2. 代码证据

### 2.1 构建层

- `CMakeLists.txt:11-14`：GUI 目标 `CredLedger` 只编译 `main.cpp` + `FileHandler.cpp`。
- `CMakeLists.txt:30`：GUI 只链接 `comctl32 user32 gdi32`，没有 `cred_core`。
- `CMakeLists.txt:43-48`：`cred_core` 是独立静态库。
- `CMakeLists.txt:65-70`：`cred` 是独立控制台可执行文件。
- `CMakeLists.txt:73-79`：`cred_tests` 是独立测试目标。

### 2.2 菜单与消息层

- `CredLedger/src/Head_y1.h:27-34`：菜单 ID 只有 `IDM_NEW`…`IDM_Switch`（1–7），
  没有任何凭证相关 ID。
- `CredLedger/src/main.cpp:61-76`：菜单只有
  文件/新建/打开/保存/另存为/退出 + 打开Jsonl/保存/切换。
- `CredLedger/src/WindowProcedure.h:86-367`：命令分支只处理上述 7 个 ID，
  没有 cred 分支。

### 2.3 引用层

- 在 `main.cpp`、`WindowProcedure.h`、`FileHandler.h/.cpp`、`Head_y1.h` 中搜索
  `cred|Cred|ledger|presence`：**0 命中**。
- `CredLedger/src/cred/CredCli.cpp:488`：`int main(...)`，是控制台入口；
  用法文本见 `CredCli.cpp:24-39`，只有 `doctor/list/add/presence`。

### 2.4 文档层

- `README.md:84-105`：明确把 `cred.exe` 描述为独立工具，示例全是命令行。
- `creds/README.md:85-90`：L0 边界里明确写着“**不做 GUI**、DPAPI、age 备份”。

### 2.5 版本层

- `git status`：`CredLedger/src/cred/`、`creds/`、`tests/` 全部是未跟踪新增。
- `git ls-files | grep -i cred`：空。凭证功能从未进入过受跟踪历史。

## 3. 性质判断

| 说法 | 判定 |
|---|---|
| “功能有了但没加进 UI 本体” | **真** |
| “AI 又新建了一个附上” | **基本真，但“附上”说轻了**——它完全独立，GUI 与它无链接、无调用 |
| “已有 UI 功能被拆成 CLI” | **假**，历史上没有该 UI 功能 |
| “按当时 L0 设计做的” | **真**，`creds/README.md` 明确把 GUI 排除在 L0 外 |
| “已集成到 UI” | **假**，不成立 |

关键矛盾：实现符合**书面 L0 范围**（只做 CLI、不做 GUI），但不符合所有者
“**一个 UI 统一管理**”的产品目标。这是需求优先级冲突，需要所有者拍板；
责任会话不应默认“有 CLI 就算完成”。

## 4. 给责任会话的修复任务书

### 4.1 先定架构，再动手

- **推荐：共享核心 + 双入口。** `cred_core` 同时被 GUI 和 CLI 链接，逻辑只写一份，
  CLI 保留给自动化/无头场景。
- 若目标是“UI 唯一入口”，可以保留 CLI 但明确降级为内部工具。
- 不建议复制一份逻辑进 GUI。

### 4.2 最小接入步骤

1. **CMake**：给 `CredLedger` 增加
   `target_link_libraries(CredLedger PRIVATE cred_core)`。
   `cred_core` 的 include 目录、宏定义、`advapi32` 都是 `PUBLIC`，可直接复用，
   无需改源码结构。
2. **菜单 ID**：在 `CredLedger/src/Head_y1.h` 增加
   `IDM_CRED_LIST` / `IDM_CRED_DOCTOR` / `IDM_CRED_REFRESH` 等。
3. **菜单项**：在 `CredLedger/src/main.cpp` 增加“凭证”顶级菜单；
   现有“文件”菜单保持不动。
4. **消息处理**：在 `CredLedger/src/WindowProcedure.h` 增加分支。
   **不要硬塞进现有 `currentState`**——它只有 Edit/ListView 两态，
   且 `GWLP_USERDATA` 假设“当前只有一个子控件”。
   建议用模态对话框或独立子窗口展示凭证结果，避免破坏现有切换逻辑。
5. **渲染结果**：直接调用 `cred::Ledger` 的 `load_index/load_presence` 和
   `cred::run_doctor`，把 `Issue` 列表渲染成 ListView/MessageBox。
   UTF-8 转宽字符可复用 `FileHandler::ConvertToWideString`。
6. **不要依赖 stdout**：`CredLedger` 是 `WIN32` 子系统，`std::cout` 不可见。
   doctor 的结论必须以返回值/结构体形式进 UI。
7. **线程**：`doctor` 会枚举 Windows 凭据管理器并调用 `git`，可能卡顿；
   建议后台线程执行后在 UI 线程回填结果。
8. **台账根目录必须显式解决**（重要坑）：CLI 的 `--root` 默认当前目录；
   从资源管理器启动 GUI 时 cwd 是 `build\bin\Debug`，会读到空台账。
   需要定义 GUI 的根目录来源（配置项、上次选择、或 exe 相对路径），
   否则功能看起来“没数据”。
9. **保持 L0 边界**：UI 也不得提供值的查看/编辑，不得新增 `--value` 或值库。

### 4.3 验收标准

1. GUI 菜单出现“凭证”，能列出 `creds/index.jsonl` 的 11 条记录。
2. “体检”能显示 `doctor` 的 issue 列表，error/warning 数量与 CLI 一致。
3. 启动/操作过程中不弹控制台窗口，不依赖 stdout。
4. 构建仍产出 `CredLedger.exe`、`cred.exe`、`cred_tests.exe`，`ctest` 通过。
5. 原有文本打开/保存、Edit↔ListView 切换无回归。
6. L0 约束仍生效：带值字段/`--value` 被拒绝。
7. README 更新为“GUI + CLI 双入口”，并同步修正 `creds/README.md` 里
   “不做 GUI”的表述（若所有者确认要 UI）。

### 4.4 不要做的事

- 不要删除 `cred.exe` 和 `cred_tests`，除非所有者明确要求；测试依赖 `cred_core`。
- 不要把任何凭证值写入 UI、台账或仓库。
- 不要在验收前宣称“已接入 UI”。

## 5. 一句话回执

**“凭证功能已有，但只存在于独立 CLI `cred.exe`；GUI 目标 `CredLedger` 未链接、
未引用、未提供任何入口。属实。责任会话应按第 4 节完成 UI 接入，或由所有者明确
改回 CLI-only 并更新文档。”**
