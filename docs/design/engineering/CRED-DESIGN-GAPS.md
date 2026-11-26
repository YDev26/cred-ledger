# 编译性能与 Hazel 式设计差距

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 路径：`docs/design/engineering/CRED-DESIGN-GAPS.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-DESIGN-GAPS.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> 日期：2026-11-15 ｜ 读者：维护者、CC、CodexGPT、Hermes
> 状态：P0、P1、P2 已实现；P3-1 CMake Presets 已完成，CI/sccache 延后。
> 不是要求把 CredLedger 做成游戏引擎；只借成熟工程化做法。

## 1. 编译慢的直接原因

P0 前只读核实：

- `CMakeLists.txt` 没有 `target_precompile_headers`，也没有 `/MP`；
- `CredLedger/src` 有 **59** 个 `.cpp`，tests 20 个；
- `nlohmann/json.hpp` 出现在 **21** 个源文件；`windows.h` **31** 个；`commctrl.h` **9** 个；
- VS 2022 生成器默认项目内串行编译；公共重头文件每个 TU 重复解析。

结论：**没有 PCH，也没有项目内并行**；这确实是当前编译慢的主要原因之一。

### 1.1 P0 实现（2026-11-15）

改动：

- 新增 `CredLedger/src/pch_core.h`：`windows.h`、`winhttp.h`、常用标准库、`nlohmann/json.hpp`；
- 新增 `CredLedger/src/pch_ui.h`：`windows.h`、`commctrl.h`、`windowsx.h`、常用标准库、`nlohmann/json.hpp`；
- `CMakeLists.txt` 给 `cred_folder_core` / `cred_ui` 加 `target_precompile_headers`；
- 两个 target 的编译选项加 `/MP`（`PUBLIC`，测试目标一并继承）；
- PCH 只放系统/第三方头，不放项目头，避免业务改动使整块 PCH 失效。

`shobjidl.h` 没有放进 `pch_ui.h`：它经 `rpcndr.h` 引入 `small` / `strong` 等 MIDL 宏，会把 `UiTheme.cpp` 里的同名成员改写掉。仍由需要文件选择器的 `.cpp` 自行包含。

### 1.2 实测基准

同一台开发机、Debug、x64、VS 2022、`--parallel 4`，配置阶段不计入：

| 场景 | P0 前 | P0 后 | 变化 |
| --- | ---: | ---: | ---: |
| 干净全量构建 | 50.2 s | 14.5 s | 约 3.5× 更快 |
| 改 `CredFolderModel.cpp` + 链接 | 14.2 s | 6.1 s | 约 2.3× 更快 |
| 改 `CredFolderUi.cpp` + 链接 | 5.4 s | 1.5 s | 约 3.6× 更快 |

命令：

```powershell
cmake -S . -B build/perf-before -G "Visual Studio 17 2022" -A x64
cmake --build build/perf-before --config Debug --parallel 4

cmake -S . -B build/perf-after -G "Visual Studio 17 2022" -A x64
cmake --build build/perf-after --config Debug --parallel 4
ctest --test-dir build/perf-after -C Debug --output-on-failure
```

验证结果：干净构建成功；`ctest` **18/18** 通过；改单个 `.cpp` 的增量构建正常。数字是一次实机测量，不是固定性能承诺。

### 1.3 后续选项（未做）

1. 再评估 CMake Presets、sccache/ccache、`/Z7`；
2. 观察 PCH 是否让 `build/` 磁盘占用或首次构建明显变差；
3. 若后续引入更多三方库，只把稳定、重头的头放进 PCH。

## 2. Hazel 式设计对照

Hazel（The Cherno）是游戏引擎，很多设计不适用于凭证管理器；下表只列**可借鉴的工程化部分**。

| Hazel 设计 | 本项目现状 | 是否值得借鉴 |
| --- | --- | --- |
| Application 层 / 入口抽象 | `main.cpp` + `AppWindow`；路径/服务靠参数和全局约定 | **部分**：引入 `AppContext`/service registry，减少隐式依赖，便于测试 |
| Layer / LayerStack / Overlay | `ReplaceView` + 模态对话框；工具/页面切换手写 | **是**：轻量“工具层/面板”模型，便于托盘、AI Access、Gateway 并存 |
| Event / EventDispatcher | Win32 `WM_COMMAND` + 直接函数调用 | **是**：轻量事件/命令总线，解耦 UI ↔ 服务 ↔ audit |
| Renderer 抽象 / RenderCommand | Win32 GDI / owner-draw | **不适用**（非渲染引擎）；可抽象控件/主题，但不必做 RendererAPI |
| ECS / Scene / Component | JSONL 行 + 手写视图 | **不适用**（游戏专用）；可借鉴“数据驱动视图” |
| Asset Manager / Project | `load_folder` + `ui-contract` | **部分**：`Repository`/`CredentialStore` 接口，demo/live/内存实现 |
| Serialization / YAML scene | 手写 JSONL + contract | **部分**：schema 版本/编解码层，减少重复 parse 与字段散落 |
| Instrumentation / Profiler | 仅零散 timing（gateway audit） | **是**：启动/加载/写入/请求耗时，帮助定位 UI/IO 卡顿 |
| Logging（spdlog） | vendor 有 spdlog，但项目基本不用 | **是**：结构化、脱敏日志，替代 MessageBox/临时输出 |
| PCH / premake / build scripts | CMake；P0 已加 PCH + `/MP`；P3-1 已加 `CMakePresets.json`；`build.bat` | **是**：ccache 仍可后续做 |
| ImGui editor / panels / gizmos | Win32 原生控件 + 模态 | **部分**：面板化/属性网格；不引入 ImGui |
| Scripting / hot reload | 无 | **不适用**（安全敏感；不做热加载执行） |
| Job system / threading | UI 同步读取/加载 | **部分**：后台加载/审计读取 + 消息回 UI，避免卡顿 |
| Command / undo-redo | 普通 Edit 命令与元数据会话撤销已接入 | **已实现限定范围**：name/note/tags/category 追加新 rev，CAS/契约重验；无 redo/秘密或授权恢复，见持续回执 |
| Test framework / CI | 自定义 CHECK + CTest；无 CI；当前 23/23 | **部分**：统一测试框架/CI 可选；无 Windows Gitea runner |
| Result/Error 类型 | `bool + string error` 分散 | **是**：统一 `Result<T>`/错误码，减少重复判断 |

## 3. 明确不适用/非目标

- Renderer / ECS / 3D / 资产管线 / 脚本引擎 / 热重载；
- 游戏循环 / 帧调度；
- 为了“像引擎”而引入重型框架或重写 UI。

## 4. 优先级建议

| 优先级 | 事项 | 理由 |
| --- | --- | --- |
| P0（已完成） | PCH + `/MP` + 构建基准 | 编译慢的直接原因；低风险；见 §1.1–1.2 |
| P1a（已完成） | `Result<T>`、JSONL 日志、只读 Repository、`AppContext` 路径 | 见 §4.1 |
| P1b（已完成） | AppContext 进 `AppState`；`OpenFolder`/`ReloadFolder` 接 Repository | 见 §4.2；UI 行为不变 |
| P2（已完成） | Layer/面板、事件总线、命令/undo、后台 IO、Profiler | 提升可维护性与 UI 响应 |
| P3-1（已完成） | CMake Presets | VS 2022 Debug/Release；见 §4.5 |
| P3-2/P3-3 | CI、sccache/ccache | 无 runner / 未安装，延后 |

### 4.1 P1a 基础设施（2026-11-15）

完成：

- `CredResult.h`：`Error{code,message}` + `Result<T>`，`std::optional` 支持 move-only，不抛异常；
- `CredLog.h/.cpp`：线程安全 JSONL 日志，固定字段、脱敏 denylist、CR/LF 清洗、1 MiB 轮转，`InitLog` 失败静默；
- `CredFolderModel`：`FolderLoad.code` 稳定诊断码（`folder_unavailable`、`contract_missing`、`contract_invalid`、`file_invalid`、`contract_empty`），原有 `error` 文本不变；
- `CredFolderRepository`：只读单次加载，返回 `Result<FolderLoad>`；CLI `folder-check` 已接入，输出/退出码保持；
- `CredAppContext`：启动参数、audit/keys/log 路径；GUI `main.cpp` 初始化日志；
- `cred_foundation_tests`：Result、日志脱敏/清洗/轮转、AppContext、Repository/demo parity；CTest **19/19**。

暂不用 spdlog：其文件 sink 初始化/格式化可抛异常，和核心“不向调用方抛异常”冲突；先用与审计一致的 JSONL logger，后续可在 `CredLog.cpp` 内部替换。未改 `AppWindow.cpp`、`CredFolderUi.cpp`、Gateway/AI Access/原生端点等 Codex 热文件。

### 4.2 P1b UI 接线（2026-11-15）

完成：

- `AppContext` 由 `AppState` 持有，`gateway_config` 也收进 context；
- `CreateAppWindow` / `RunApplication` 新增 context 入口，保留路径旧入口供测试和调用方兼容；
- `OpenFolder` 使用 `CredFolderRepository(path).Load()`；失败保持旧视图，错误文本不变；
- `ReloadFolder` 使用 Repository；失败保留旧快照，成功 `state->load = std::move(*load)`；
- `cred_ui_tests` 增加打开后刷新断言；CTest **19/19**；
- 未改 `AppWindow` 之外 Codex WIP 的文案/SSH host 逻辑；WIP 在 `CredFolderUi.cpp` 的两处改动与本轮 `ReloadFolder` 不重叠。

P1 完成。P2 已完成 Layer/事件总线/命令/后台 IO/Profiler；P3-1 Presets 已完成，CI/sccache 延后。

### 4.3 A1 / D2 与计时边界（2026-11-16）

- A1：native 每请求通过只读 Repository 返回 `Result<FolderLoad>`，不缓存、不在 Repository 中新增授权/审计/重试。外部 `NativeRequestResult`、HTTP 状态/稳定错误码和请求审计仍沿原逻辑。
- D2：保留现有 `bool + string&` writer/transport/config API 兼容层，不批量重写。新独立服务使用 Result；迁移旧接口仅在实际改动其职责时进行，必须保留失败关闭、锁/CAS、备份/审计语义。此边界无需改 schema 或 live 数据。
- P2-5：`ScopedLogTimer` 使用单调时钟、析构不抛异常，日志禁用时无输出。接入应用窗口启动/运行、Repository 加载、普通 JSONL 行追加、native 请求；记录 `duration_ms`、结果及限定元数据，不传正文/请求头/query/秘密/原始异常。沿用现有 JSONL 脱敏与 1 MiB 轮转。
- 合成验证包含 timer 输出、Repository parity 与 native 原有授权/吊销/流式响应测试；真实端点 E2E 归 维护者。

### 4.4 P2 实施结果（2026-11-16）

P2 的 Layer、失效事件、后台目录/审计读取、普通元数据编辑撤销及 ScopedLogTimer 已接入，见 [持续回执](../../log/history/CRED-ROUND-29-CONTINUE-RECEIPT.md)。使用 Win32 控件与既有 append-only schema，未引入渲染/脚本框架。事件不携带正文，不替代审计；同进程通知自动刷新，其他进程改动仍手动重载。读任务每槽 1 个、全进程最多 4 个；页面关闭取消交付，最终退出等待已启动文件读取结束。写入仍同步串行，保持现有锁/CAS 顺序；撤销仅覆盖普通 name/note/tags/category 元数据，无 redo、秘密恢复或授权回滚。真实大目录/桌面体验由 维护者 验收。

### 4.5 P3-1 CMake Presets（2026-11-16）

新增 `CMakePresets.json`（version 2，CMake 3.21+）：

```powershell
cmake --list-presets
cmake --preset vs2022-x64
cmake --build --preset debug --parallel
ctest --preset debug
cmake --build --preset release --parallel
```

- configure：`vs2022-x64` → VS 2022 x64、`build/vs`；
- build/test：`debug`、`release`；
- Debug 23/23 PASS；Release 构建 PASS；
- 未改 `CMakeLists.txt`、静态 CRT、PCH；CI 无 runner、sccache 未安装，延后。

## 5. 待决定

- P0/P1/P2/P3-1 已完成；P3-2 CI 需 Windows Gitea runner，P3-3 sccache 未安装；
- 后续只做验收/维护，不与功能改动混在同一提交；
- 不再修改 Codex 正在改的文件。

## 6. 边界

- P0 只改 CMake、PCH 头和本文档，不改业务代码/行为；
- P1a 只加核心基础设施与 CLI `folder-check` 接入，不改 UI 行为；
- P1b 只做 AppContext/Repository 接线，不改 UI 布局/文案；
- 不引入 ImGui/ECS/渲染框架；
- 不改数据/凭证/grants/ACL。
