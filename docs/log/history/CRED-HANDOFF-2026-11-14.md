# CredLedger 交接文档（2026-11-14）

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

> 历史快照：以下“当前”均指 2026-11-14；后续集成、安全修复和 21 项测试入口见 [2026-11-16 交接](CRED-HANDOFF-2026-11-16.md)。本页保留原 18/18 记录，不代表最新代码/live 状态。

> 当前交接入口。代码基线：`ca54cc7`（ROUND-13，`main`）；`origin/main` 已同步（含后续文档提交，最新见 `git log`）。
> 工作区：`D:\Projects\cred-ledger`；分支 `main`。用户要求：完善使用说明和交接材料。日期使用 Asia/Shanghai。
> 本轮包含 UI/测试/文档/虚构 demo、services/apps 拆分、账号字段、时间本地显示和 live 契约 apply；没有修改真实凭证值、Git Helper 配置、机器别名、ACL 或 grants。

## 1. 接手人先知道的结论

当前主程序是 **Win32 / Common Controls 的本地凭证夹管理器**，GUI 使用 v3 folder 主线；旧元数据台账 / 本机值库 CLI 仍保留，但不是当前 GUI 数据源。

UI 已完成欢迎页、深色侧栏、概览卡片、文件导航、共享操作、搜索、宽窄响应详情、自定义图标和模块分离。全宽顶部栏已经删除，Folder / Git Helper 位于侧栏底部，欢迎页则放入动作卡片。

最近一次复核：Debug **18/18 CTest PASS**；虚构 demo 的 `folder-check` 为 0 error / 0 warning；默认 / 指定 credentials 的 `list --folder --json` 均输出 4 条摘要。没有将历史机器状态或历史 acceptance 结果冒充本次 live 验证。

## 2. 文档交付与阅读顺序

| 顺序 | 文档 | 用途 |
| --- | --- | --- |
| 1 | [文档导航](../../README.md) | 当前 / 专题 / 历史文档分类 |
| 2 | [用户说明书](../../manuals/CRED-USER-MANUAL.md) | 带虚构示例插图；启动、浏览、搜索、秘密、CRUD、历史、网络、Git 助手、FAQ |
| 3 | [运维说明书](../../manuals/CRED-ADMIN-MANUAL.md) | 部署、路径、备份、staging 恢复、audit、helper、策略和排障 |
| 4 | [开发说明书](../../manuals/CRED-DEV-MANUAL.md) | 构建、模块、数据流、测试、已知行为和下一步 |
| 5 | [UI 设计](../../design/ui/CRED-UI-DESIGN.md) / 对应专题 | 做界面 / 模型 / grants 等改动前按需阅读 |

旧 `CRED-HANDOFF-2026-11-12.md` 和 `CRED-STATUS-2026-11-13.md` 保留为历史快照。它们含旧 UI、旧数量、旧机器路径与历史 push 状态，不是当前操作指令。

## 3. 代码与本地备份记录

| 提交 | 内容 |
| --- | --- |
| `b3dae5a` | 虚构 UI demo，供设计和测试 |
| `74b207f` | 第一轮原生 UI 重设计 checkpoint |
| `657c9a9` | 应用图标、操作区、模块分离与共享控件 |
| `afd9570` | 删除空顶部条，操作放入 sidebar / welcome |
| `b6130db` | services/apps 语义拆分；credentials service_id/app_id |
| `9ad72c4` | 账号联系方式/恢复/生命周期字段；Game owner/service |
| `cd550ee` | UTC 存储、本地显示 + 偏移；新增 created_ts |
| `f4f8631` | live account apply 记录与 created_ts 测试 |
| `93e9582` | 消除 sscanf C4996 警告 |
| `f2dfc56` | broker `git.ls_remote` + fake-git 回归 |
| `fe7d127` | broker HMAC/run/binding/防重放 + `broker-sign`（Phase B2） |
| `b04d4fb` | 通用 `http.request`、service.api、WinHTTP、流式 frame（Phase C1） |
| `b2d1728` | HTTP RPC 硬化：credential resolver、路径校验、文档/测试基线 |
| `2a80c2f` | Hermes `credential-upsert` / `service-upsert`、folder 写入锁、回执 |
| `16e41ac` | ROUND-11 placement 放权、`placement-upsert`、回执 §1/§12 对齐 |
| `571b30d` | ROUND-09～12 收口：acceptance UTF-8/upsert 自检、状态汇总 |

2026-11-14 复核：本地 `main = 571b30d`（含 ROUND-09～12 收口）；`origin/main = 2eea87a`，尚未 push。文档提交号以 `git log -1 --oneline` 和交付回执为准，避免在提交自身文件里嵌入不可能稳定的自引用哈希。

相对 `74b207f`，顶层 UI C++ / headers 从 3,512 行变为 3,540 行（含空行）；main 114→31，FolderUi 1,566→1,361，FolderDialogs 1,246→723。减少大文件耦合和重复代码是主要收益，大量逻辑被抽出共享模块，并非同等比例地删除总代码。

## 4. 环境与可复现入口

### 当前本机

- Windows / PowerShell，工程目录如页首。
- MSVC `14.44.35207`，工具根 `D:/Develop/Program_IDE/VisualStudio/2022/Community`。
- 当前本机使用 Visual Studio 17 2022 生成 `build/vs`；EXE 在 `build/vs/bin/Debug`。历史 Ninja `build/native` 目录不在本机，不能作为通用路径。
- 本机曾因 VS / SDK 注册不完整，使用 `build/sdk` 缓存与 `build/verify.ps1` 验证。它们在忽略目录内，不是可分发或 fresh clone 的构建依赖。
- 无打包安装器；GUI、CLI 配套交付，Git 助手另依赖可运行的 Git。

### 新机器

按开发手册装标准 VS2022 C++ / SDK / CMake，然后：

```powershell
cmake -S . -B build/vs -G "Visual Studio 17 2022" -A x64
cmake --build build/vs --config Debug --parallel
ctest --test-dir build/vs -C Debug --output-on-failure
.\build\vs\bin\Debug\CredLedger.exe --folder ".\examples\creds-demo"
```

不要把本机绝对路径写入通用构建脚本。Release 需独立构建 / 测试后才能宣称通过。

## 5. 结构与修改入口

| 要做的事 | 首选入口 |
| --- | --- |
| 启动 / 路由 / root 窗口 | `main.cpp`、`AppWindow.*` |
| Folder / Git 共用动作 | `AppActions.*`、`AppCommands.h` |
| 配色 / 字体 / DPI / 按钮 | `UiTheme.*` |
| 控件 / 列表 / 菜单工具 | `UiControls.*` |
| 模态生命周期 / owner / 图标 | `UiModal.*`、`AppIcon.*`、`resources/` |
| 集合行为 / 选择 / 搜索 / 详情 | `CredFolderUi.*`、`CredFolderCommands.h` |
| 卡片 / sidebar / 宽窄布局 | `CredFolderLayout.*` |
| Record / History / Raw / Network | `CredFolderDialogs.*` |
| Gitea Helper 界面 | `GitHelperUi.*`；配置业务在 `cred/CredGitConfig.*` |
| 文件和修订语义 | `cred/CredFolderModel.*`、Support / Validation |
| 提取 / key / 主机策略 | AuthResolver / GitCredential / SshKey / HostPolicy / Placements |
| 授权 / writer / broker / AI | Grants / GrantWrite / Broker / AiBindings |

`cred_ui` 静态库被应用与 UI tests 共用；GUI 只链接 folder core，legacy 仅由 CLI 保留。`WindowProcedure.h`、`Head_y1.h` 已删除，不再使用实现写在头文件和启动全局状态的旧模式。

## 6. 本次验证记录

| 检查 | 结果 | 范围 |
| --- | --- | --- |
| 最近代码构建 | MSVC VS2022 Debug 成功，C4996 已消除 | `build/vs`，含剪贴板、重绘、账号字段、时间显示 |
| 本次重跑 CTest | 18/18，0 失败 | `ctest --test-dir build/vs -C Debug --output-on-failure` |
| UI regression | PASS | 共用动作转发、图标、占满客户区、工具布局、overview 列、Enter / sidebar、掩码、空搜索、宽窄详情 |
| acceptance（demo） | 18/18 PASS，0 FAIL | `acceptance.ps1 -BuildDir build/vs -SkipLive` |
| acceptance（live 只读） | 20/20 PASS，0 FAIL | `acceptance.ps1 -BuildDir build/vs` |
| demo folder-check | exit 0，errors=0，warnings=0 | 仓内虚构 `examples/creds-demo` |
| demo list JSON | exit 0，4 items | 默认文件及显式 credentials 文件 |
| demo 基线 | 9 collections，34 current / revision rows | `services=11`、`apps=4` |
| live folder-check | exit 0，errors=0，warnings=8 | `D:\Backup\creds`，只读 |
| live list JSON | exit 0，14 items | `D:\Backup\creds`，只读 |
| 实体密码字段 | PASS | demo UI tests 覆盖 apps `secret`、identities `auth_key`、devices `secret`/`fingerprint` 掩码；live 契约 folder-check 0/8 |
| services/apps 语义拆分 | PASS | live services=7（含 game services）、apps=2（app-github-01/02）；demo services=11、apps=4；folder-check 0 errors / 8 warnings、demo 0/0 |
| 文档插图 | 欢迎、概览、集合、Git Helper 4 张 | 隐藏 demo 窗口渲染；目录 `docs/images` |
| 欢迎页按钮重绘 | PASS | 首次启动 / 返回欢迎截图检查；owner-draw 按钮无悬停前残影 |
| 时间本地显示 | PASS | RFC3339/epoch 显示本地并带 `(UTC±HH:MM)`；created 纯日期不变；Raw 仍 UTC；ctest 18/18 |
| grants tab / apply 草案 | PASS | live grants 空只读 tab；demo 副本 apply-ai-plan 首次 4 issue、重复 0 issue；folder-check 0/0 |
| broker git.ls_remote / B2 auth | PASS | fake `git.exe` 成功返回 refs；无 folder / 非 https / 错 host / revision 漂移 / 无认证 / 篡改 / 时间漂移 / replay / 设备不匹配拒绝；响应与 audit 无 secret sentinel；未执行真实网络 Git |

文档链接已复核（本地 Markdown 链接/插图/目录锚点存在）；`git diff --check` 无空白错误。备份 / 恢复模板只做静态检查，没有对真实目录执行。

**未验证：** 本轮 Release、第三方剪贴板软件 / 真实用户剪贴板 E2E、机器 ACL、当前线上 grants、真实 Git 认证 / push、真实 SSH / 云操作、所有多屏 DPI 与模态键盘交互。不要根据历史文档自行补成 PASS。

### 6.1 实体内联密码字段（2026-11-14）

- `services.jsonl` 是服务目录，不含 secret
- 密码/协议集合有 `secret`：credentials / placements / Game / apps / identities / ai-identities / ai-bindings / devices
- 身份/协议集合另有 `auth_key`：identities / apps / ai-identities / placements / ai-bindings
- devices 另有 `fingerprint`（设备认证指纹）
- 说明：[CRED-ENTITY-SECRETS.md](../../design/data/CRED-ENTITY-SECRETS.md)、[实体关系](../../design/data/CRED-ENTITY-RELATIONS.md)
- 表格不显示 secret/auth_key 列；字段在新增/编辑和详情，有值后 masked + Show/Copy
- 字段是认证材料，不代表 broker/run 已验 key；实际认证需要证明/防重放/4b
- 提取器、placements 执行逻辑、grants/broker、AI bindings 仍以 `credentials.jsonl` 为准

### 6.2 账号联系方式/恢复字段（2026-11-14）

- 账号字段：`account_id`、`email`、`phone`、`recovery_email`、`recovery_phone`、`recovery_codes`、`pin`、`otp_key`、`auth_key`；apps/Game 共享；
- email/phone/recovery 全部按 secret 掩码，表格不显示；
- identities 增加 `handle`/`url`/`email`/`phone`；services 增加 `url`/`auth_model`/`totp_supported`；devices 增加 `login_user`/`hostname`；AI 身份增加 `account_id`/`email`/`api_base_url`；
- 说明：[CRED-ACCOUNT-SCHEMA.md](../../design/data/CRED-ACCOUNT-SCHEMA.md)；
- 脚本：`scripts/complete-account-fields.mjs`（dry-run/apply）；
- **状态：live apply 已完成 2026-11-14**：契约账号字段、created_ts 标签、Game owner/service、game service 目录已写入；未填任何 secret 值。
- live services=7，Game 4/4 有 owner/service_id。

### 6.3 时间显示（2026-11-14）

- JSONL 绝对时间仍存 UTC；新增 `created_ts` 为精确创建时刻；
- GUI 表格/详情/历史把 `updated_ts`、`created_ts`、`expires`、`registered_at` 等显示为 **运行机器本地时间 + `(UTC±HH:MM)`**；
- `created` / `updated` 是本地日历日期，不换算；
- Raw JSONL、编辑、复制、搜索、排序仍用 UTC 原值；
- 代码/测试已实现；live 契约已 apply（见 6.2）。旧记录没有 `created_ts` 的保持为空，新记录写入。

### 6.4 Grants Phase A 进度（2026-11-14）

- live `D:\Backup\creds\grants.jsonl` 已注册为只读“授权事件”tab；**本节记录时为空**；ROUND-14 已 issue + revoke 一条 pilot grant，见 §6.10；
- `ai-plan` 已收紧 allowed_devices/capabilities、alias/archived placement、resource_revision；
- `scripts/apply-ai-plan.mjs` 支持 dry-run/apply diff，已在 demo 副本验证首次签发和重复 apply 幂等；
- **当时**尚未签发 live grants；ROUND-14 已签发一条 1 小时 pilot grant 并 revoke；
- broker 已加 `--folder` 和固定 `git.ls_remote`（HTTPS token、host/placement/revision 校验、超时/输出上限、secret 不进 argv/响应/audit）；
- Git 网络操作未在自动化中执行；4b OS 隔离仍未实现，broker 仍不是安全边界。

### 6.5 Grants/Broker Phase B2 进度（2026-11-14）

- `git.ls_remote` 现在强制 run 认证；
- 请求 `auth` 使用 `ai-identities.auth_key` 做 HMAC-SHA256，签名覆盖 `version/timestamp/nonce/audience` 和请求正文；
- 每次请求校验 active AI 身份、`allowed_devices`、`capabilities=proxy_exec`、active/未过期 binding、`ai_id/device_id/run_id/operation_ids`；
- 进程内 run TTL + nonce/request_id 防重放；broker 重启会清空；
- `broker-serve --run-auth` 让 mock 也要求认证；`broker-sign` 生成签名请求；
- 仍不是安全边界：`auth_key` 是明文 JSONL，同用户可读并自行签名；
- **当时** live grants 为空；ROUND-14 已填 `ai-hermes.auth_key`、签发并 revoke pilot grant；

### 6.6 Grants/Broker Phase C1 HTTP RPC 进度（2026-11-14）

- 新增通用 `http.request`：AI 通过 broker 调用固定 service 的 HTTPS API，broker 注入 credential key，AI 不读 key；
- `services.jsonl` 新增独立 `api` 对象：`endpoint_id`、`auth`、`allowed_methods/path_prefixes/request_headers`、caps/timeout、`allow_private_network`；
- AI 不能选 service/endpoint/URL/host；service 从 credential.service_id 推导；
- binding `resource_ids` 现在强制执行，空数组保持旧行为；
- 非流式返回 status/headers/body；流式用 `broker-call --stream` 读取 start/chunk/end/error（chunk base64）；
- WinHTTP：HTTPS-only、TLS 1.2+、禁重定向/代理、总超时、请求/响应/头/帧上限、secret 脱敏；
- fake transport 回归 18/18；未跑真实 API/网络；本地代理端口留给用户自有项目后续整合；
- 详细教程：[HTTP RPC](../../design/access/CRED-BROKER-HTTP-RPC.md)。

### 6.7 Hermes 临时凭证写入（2026-11-14）

- 维护者 临时授权本机 Hermes 写 `credentials.jsonl` 和 service 元数据；grants/bindings/auth_key/contract/ACL 仍人工；
- 新增 `cred credential-upsert` / `cred service-upsert`：默认 dry-run，secret 只从受限文件/stdin 读，`v=3`，append-only，CLI 锁 + 文件夹备份 + 写后校验 + `credential_write`/`service_write` audit；
- 普通 folder 写入新增 `FolderWriteSession` 跨进程锁；update/delete 检查当前 rev，恢复仍允许从旧修订恢复；
- 测试 18/18；未写 live、未打印真实 key；
- 回执：[CRED-HERMES-RECEIPT-2026-11-14.md](CRED-HERMES-RECEIPT-2026-11-14.md)；
- UI 便利化（apps 官网链接、粘贴 key）尚未实现；验收后撤销临时授权。

### 6.8 ROUND-11 placement 放权与工具（2026-11-14）

- Hermes 回执：极光补录 3 key（2 新 credential）、14 条 placement；维护者 口头放权写 placements；
- `CRED-HERMES-RECEIPT §1` 与 §12 已对齐：placement 允许按条件写，不再判越权；
- 新增 `cred placement-upsert`：默认 dry-run、默认跳过已存在、`--update` 更新、锁/备份/校验/audit；不写 secret/auth_key；
- 接受 `glm-host-a` 现状（host-a+host-b 共用），不改 ID；
- 待确认：`svc-zai` endpoint、4 个 service endpoint、天选 `127.0.0.1:4000` 进程/归属；不猜；
- live 复核：`folder-check` 0 errors / 8 warnings；回执报告当前 credentials 24（active 22）/ placements 42（present 27）/ services 14；
- 测试 18/18；未写 live、未打印真实 key。

### 6.9 ROUND-09～12 收口（2026-11-14）

- ROUND-09 C1：acceptance 捕获 `cred list --json` 中文假失败 → 设置 UTF-8 输出编码；
- ROUND-10 §1：新增 `tools write` 二进制自检，缺 credential/service/placement/ai-auth-key 直接 FAIL；
- ROUND-10/11 placement 缺口 → `placement-upsert` + 维护者 放权；
- ROUND-11 `glm-host-a` 接受现状；`svc-zai` 由 `svc-zhipu-glm` rev3 的 `api.z.ai` endpoint 覆盖；
- ROUND-12 三 endpoint 已定案；`svc-tavily` 仍为 host + probe path；
- 待 维护者：gh-player404 归档确认、跨失效域备份位置、5 个非 AI endpoint、127.0.0.1:4000、push；
- 详细状态：[ROUND-09～12](CRED-ROUNDS-09-12-STATUS.md)；
- 未写 live、未 push。

### 6.10 ROUND-13 决定执行（2026-11-14）

- `gh-player404-pat` 已确认 archived（rev=3），不再写；
- 天选跨失效域备份：`/home/example-user/backup/2026-11-14-creds`，含 creds（keys）、audit、config；19/19 SHA256 OK；明文备份，目录 700/文件 600；
- `svc-tavily` rev=3：保留 base `ep-tavily-api`，新增 `ep-tavily-search`（`https://api.tavily.com/search`，`path=/search`）；无 `service.api`；
- `127.0.0.1:4000` 确认为 维护者 自研代理，开发期**只写文档**；不登记 devices，不接 broker；
- keys ACL：当前显式 ACL 正常；父目录仍宽；最可能是外部恢复/复制重建目录；新增只读 `scripts/verify-keys-acl.ps1`；不是 4b；
- 新增 `ai-auth-key` / GUI Generate：32 字节随机 auth_key，不复用 API key；默认 dry-run，写后 audit `ai_auth_key_write`；
- 新增 `ai-bindings` 快捷操作：`更多 → 授权 HTTP 凭证`；现在列出**所有 active AI 凭证**并显示 API 状态，未配置会警告；自动追加 `http.request`/`resource_ids`，不手写数组；仍走 `append_update` 锁/CAS，不签发 grant；
- 新增 API 网关 `scripts/cred-gateway.mjs`（direct key 注入 + codex proxy 授权；DeepSeek GET/POST 实测 PASS）；新增 Codex 接驳：Codex → 网关 4010（binding/grant/model）→ codex-bridge 4000（Responses→Chat、真实 key 在子进程环境）→ DeepSeek，`codex exec "say hi"` PASS；grant constraints 加 `models`，gateway 调 `grant-check --model`；撤销后 403 不回落；broker 加 `--http-proxy`（默认直连）；详见 [API 网关](../../design/access/CRED-API-GATEWAY.md)；
- 客户端矩阵：[CRED-CLIENT-MATRIX.md](../../design/access/CRED-CLIENT-MATRIX.md)。Hermes 已安装 opencode 1.19.5、VSCode `sst-dev.opencode` / `openai.chatgpt`；CC 已把 Codex 切到 BeeAPI：Codex → gateway 4010 `/cred/codex`（ai-codex/binding/grant/models）→ SOCKS5 192.0.2.14:1080 → beeapi `/v1/responses`，`codex exec "say ok"` PASS（gpt-6-sol，200，136753 bytes）；不再经 codex-bridge；opencode 配置待写；
- **目标架构已冻结**：CredLedger 只保留一个 UI（+托盘）、两个职责（凭证/身份 + 安全供 AI 使用）；原生 AI 端点进 CredLedger；Node gateway / codex-bridge / SOCKS5/首尔退为原型，出口归外部代理程序。见 [CRED-TARGET-ARCHITECTURE.md](../../design/engineering/CRED-TARGET-ARCHITECTURE.md)；
- VSCode Codex 卡加载：扩展日志显示 app-server 已启动、未看到 gateway 请求；当前 VSCode 进程是 12:09 旧进程，未继承后来设置的 CODEX_HOME。ROUND-17 已交 Hermes 对照极光；ROUND-18 代理项目回执（登录/OAuth/出口）已写 `_briefs/凭证管理器/ROUND-18-代理项目-Codex登录与出口-给代理项目.md`；
- 新增 `services` 的 `更多 → 配置 API`：结构化编辑 endpoint/auth/method/path/headers/caps，带 OpenAI 兼容预设；写入走 `UpsertService`（锁/备份/校验/audit）；详见 [服务 API 配置](../../design/access/CRED-SERVICE-API-CONFIG.md)；
- P0 pilot 已尝试：auth_key/binding/service.api/grant/revoke 链走通，但 broker 对 DashScope `GET /models` **HTTP 超时**；未取得 200。curl/WinHTTP COM 同 URL 可快速 401，问题在 transport/请求层，待排查。详见 [ROUND-14](CRED-ROUND-14-AI-PILOT-2026-11-14.md)；
- ROUND-15：`svc-deepseek` rev=2 已配 `api`（`/models` + `/chat/completions`）；**DeepSeek GET /models pilot PASS**（200、802 bytes、172ms）与 **POST /chat/completions pilot PASS**（200、531 bytes、359ms、1 completion token），均无 key 泄漏、已 revoke；`svc-beeapi` 需代理而台式 broker 无代理，暂不配；Qwen 403 暂不配；新增 `scripts/broker-http.ps1` 稳定客户端（内部 sign+call、清理临时文件、不打印 key/signed 路径），GET/POST 实测 PASS；详见 [ROUND-15](CRED-ROUND-15-SERVICE-API-2026-11-14.md)；
- 5 个非 AI service endpoint 与 region 批量改动暂缓；
- Gitea 全局 Git helper 已由 维护者 经 UI 安装并**保持全局**：作用于 `http://192.0.2.14:3000` 全部仓库，key `gitea-host-a-push`（token，`write:repository`，user `player`）；不是 push-only（该 host 所有 Git 认证共用），也不是管理员全权；仓库外 `git ls-remote` 只读复核成功；helper 指向 `build/bin/Debug/cred.exe`，清理该构建目录前需重装。详见 [运维说明书 §8.1](../../manuals/CRED-ADMIN-MANUAL.md)；
- 详细记录：[ROUND-13](CRED-ROUND-13-2026-11-14.md)。

### 6.11 ROUND-17 收口：Codex home 切默认（2026-11-14）

- Hermes 回执确认模型链路已通（gateway→SOCKS5→BeeAPI 200）；扩展卡加载是 home/环境继承问题，不是网关问题；
- 复核修正：只有一个 VSCode 主进程 32092（12:09 启动），extension host 12020；app-server 均为其子进程；22:32 窗口重载只重启 renderer，不刷新环境变量；
- 采用“甲”：`~/.codex/config.toml` 写 gateway 配置（`base_url` 不带 `/v1`），`~/.codex/auth.json` 换成占位 `cred-local-codex`；用户级 `CODEX_HOME` 已移除；`D:\secure\codex-cred` 保留为休眠副本；
- 默认 home 中原有真 key 明文已按 维护者 决定清除；**未轮换**，残留风险已记入 [客户端矩阵](../../design/access/CRED-CLIENT-MATRIX.md)；
- 验证：`codex login status` 显示占位；`codex exec "say ok"` → `ok`；gateway audit 200（`gpt-6-sol`，136684 bytes）；
- 测试 grant `grant-ai-bind-codex-host-a-01-beeapi-shared-r17test`（1h）已签发；扩展验证后必须 revoke；
- 扩展仍需**完整退出 VSCode 再启动**（CC 无法自杀）；若扩展不发请求，归因 chatgpt.com 云层，转 ROUND-18；
- `GET /models` 暂不改；出现 403 `route_model` 再评估。

### 6.12 ROUND-18 代理回执：VSCode 需带代理启动（2026-11-14）

- 代理项目 PASS：mihomo mixed-port `127.0.0.1:7890`（HTTP CONNECT+SOCKS5），出口首尔 ICN；清单含 openai.com/chatgpt.com/oaistatic.com/oaiusercontent.com/beeapi.ai；
- 实测经 7890：chatgpt 200、auth 302、api.openai.com 401（GET models）、beeapi 404；
- VSCode 默认不读 `HTTP_PROXY`，必须 `--use-env-proxy` 且完全退出旧进程；
- **启动器职责已转交代理项目**（ROUND-20）：要求交付 P2-VSCode / 扩展 `P2-Client-Start`，CredLedger 不再维护启动脚本；临时参考实现移到 `_briefs/凭证管理器/attachments/launch-vscode-proxy.ps1`，不属于产品；
- `NO_PROXY` 必须含 `127.0.0.1`，保证 Codex → gateway 4010 直连；
- 23:32 重启后的主进程 **7268** 已带 `--use-env-proxy`；23:33 的 “hi” 走 gateway 200（155374 bytes）；23:28 的 17844 是未带 flag 的旧状态；
- 回执中的 `--http-proxy http://127.0.0.1:7890` 语法不适用：本 CLI 要 `host:port`，Node gateway 目前只有 SOCKS5；
- 模型路径不变（gateway→SOCKS5→BeeAPI）；VSCode 代理只解决 chatgpt.com 云层。

### 6.13 4b-lite：AI 独立账号隔离（2026-11-15）

- 旧目录合并到 `D:\Backup\creds-snapshots\_legacy`；只保留 `creds`、`creds-audit`、`creds-snapshots` 3 个根；
- ACL 已收紧：3 个根递归复核 `Authenticated Users`/`Users` = 0；维护者 仍 FullControl；
- `CredLedgerAI` 标准账号已建（非管理员）；密码已设置（`PasswordRequired=True`）；
- AI 账号对项目目录有 Modify；Codex CLI 副本在 `D:\Tools\CredLedgerAI`；
- AI VSCode 窗口已用 `--use-env-proxy --new-window` 启动（PID 37020，owner `EXAMPLE-PC\CredLedgerAI`）；
- 启动方式：`scripts/4b-lite/Start-AiSession.ps1`（不存密码）；备用 `runas` 需 `seclogon` Running、全名 `EXAMPLE-PC\CredLedgerAI`；
- 已验证：AI 账号 `whoami` = `desktop-a2qbarj\credledgerai`；读 `D:\Backup\creds\credentials.jsonl` 时 `Test-Path` 直接 Access Denied（ACL 生效）；代理 7890 可达（Codex 默认直连 `api.openai.com` 收到 401）；
- 初次 Codex 测试失败原因：AI 账号 `~/.codex` 未配置，Codex 用默认 `provider: openai` / `model: gpt-5.5`；新增 `scripts/4b-lite/Set-AiCodexConfig.ps1` 写占位配置；
- `Test-AiIsolation.ps1` 已修：捕获 `Test-Path` 的 Access Denied，继续检查端口/临时写；并打印 `CODEX_HOME` 与 config/auth 是否存在；
- **验收 PASS（2026-11-15）**：AI 账号读 live/快照 `DENIED (path access)`；`Test-AiIsolation` 端口/临时写正常；`codex login status` 显示占位；`codex exec "say ok"` → `ok`，`provider: local_proxy`、`model: gpt-6-sol`；gateway audit `16:27:44.268Z codex 200 135619 bytes`；
- 测试 grant `grant-ai-bind-codex-host-a-01-beeapi-shared-4blite1` 到 `17:10Z`，过期后需重签；
- AI 窗口使用独立 `--user-data-dir`，扩展目录改为共享 `D:\Tools\AiExtensions`；新增 `scripts/4b-lite/Sync-AiExtensionsFromPlayer.ps1`（维护者 本地复制约 2 GB，避免 Marketplace 大包下载）；`Install-AiExtensions.ps1` 仅作 Marketplace fallback；清单含 Codex/opencode/CC/C++/CMake/PowerShell/Markdown；
- 已知预期失败：AI 账号下 Git helper/`folder-ssh` 直接读凭证会被拒；
- 桌面快捷方式：`D:\Desktop\CredLedger AI.lnk`，调用 `Start-AiSession.ps1 -Auto`，从 `idn-CredLedgerAI-01.secret` 读取密码；快捷方式本身不含密码；
- 快捷方式还会检查 `127.0.0.1:4010` gateway，未运行时隐藏启动 `run-gateway.ps1`；失败写 `D:\secure\ai-session.log` 并弹窗；`seclogon` 停时同样可见报错；
- 当前 gateway 的 `cred` 路径已改为 `build\bin\Debug\cred.exe`（`build/vs` 已不存在）；
- 待决定：AI 的 VS Code 是否统一走云首尔（A/B/C），见 [待决定事项](../../design/access/CRED-OPEN-DECISIONS.md)；
- 细节：[4b-lite](../../manuals/CRED-4B-LITE.md) · [日常使用](../../manuals/CRED-4B-LITE-USAGE.md)。

### 6.14 AI 窗口首个 UI 任务：网络端点 Open URL（2026-11-15）

- GPT/Codex 在 `CredLedgerAI` 窗口完成网络端点窗口的 `打开 URL`：仅有效 HTTP(S) 可打开，SSH/地址/畸形 URL 只可复制；
- 修复状态栏与 endpoint 列表重叠；更新用户手册与 backlog；
- 测试：`cred_ui_tests` + `cred_network_view_tests` 通过，CTest 18/18；构建 `build/ai-ui/bin/Debug/CredLedger.exe`；
- 未使用 live 凭证；改动已单独提交；
- 网络端点 UI backlog 五项已完成：主表格 endpoint 摘要及顺序、结构化展示/折叠/筛选、hostname/domains、source/observed_at、普通字段统一 Copy；
- 主构建 `build/vs` Debug 全量 18/18 通过；剩余方向只有“打开官网/复制 SSH host”等资源动作，先定义数据来源；
- 细节：[网络端点 UI 清单](../../design/ui/CRED-UI-NETWORK-BACKLOG.md)。
- grant 拒绝优先级修正：`grant_expired` 优先于 `grant_revoked`，避免历史撤销 grant 掩盖“全部过期”；新增混合场景测试；重签 `…4blite2`（1h）并验证 `grant-check` allow。

### 6.15 ROUND-22 验收与 Gateway 任务（2026-11-15）

- CodexGPT 交付 PARTIAL：权限/Gateway 附属窗口、资源链接/粘贴、Service API 校验、六个 dialog 拆分、Folder Controller/ViewLayout；UI 计划见 [ROUND-22 UI 计划](CRED-ROUND-22-UI-PLAN.md)；
- 维护者 验收：`build/vs` Debug 构建成功、CTest 18/18；两个 PowerShell 模拟测试 PASS；
- 提交推送：`b70fb45 Implement ROUND-22 permission, gateway, and UI modules`；
- 已安装 `CredLedger-Gateway` 计划任务（维护者 交互式令牌，不存密码）；`Start-AiSession` 实测可拉起 4010 上的 `cred-gateway.mjs`；
- `codex exec "say ok"` 200（06:55:17Z，136684 bytes）；
- 剩余 PARTIAL：Gateway JSON 编辑/向导/健康探测/托盘、权限模型编辑/通用人工签发/完整审计、旧窗口视觉/DPI、P1/P2；
- 计划任务不是服务化 4b，维护者 注销后不可用；细节见 [ROUND-22 回执](CRED-ROUND-22-RECEIPT.md)。

### 6.16 仓库凭证残留清理与 demo 同步（2026-11-15）

- 删除 `cred-ledger/creds/RF.jsonl`（敏感残留，用户授权）；
- 整个旧 `creds/` 移到 `D:\Backup\creds-snapshots\_legacy\repo-creds-v2`，从工作树/Git HEAD 移除；`.gitignore` 增加 `/creds/`；
- Git 历史仍含旧提交，本轮不改写历史；
- `examples/creds-demo/ui-contract.jsonl` 已按 live `D:\Backup\creds\ui-contract.jsonl` 同步；demo 数据仍全为 DEMO；
- Hermes ROUND-24 回执 PASS：credentials 的 4 个时间/计数字段、devices/identities 的 `entity` 标签本已存在；`grants.created_ts` 不补（用 `issued_at`）；只补了 `Game.product_key = "产品密钥"`；
- 回执：`_briefs/凭证管理器/ROUND-24-回执-Hermes-真实凭证夹结构.md`；live 写前备份 `D:\Backup\creds-snapshots\2026-11-15-round24-ui-contract-pre\ui-contract.jsonl`；
- demo 已再次同步 live 契约；`folder-check` 0/0，CTest 18/18；
- 新增只读守卫 `scripts/verify-repo-no-live-creds.ps1`；仓库内只允许 `examples/creds-demo`。

### 6.17 ROUND-28 三通道白名单与最小投影（2026-11-15）

- 范围：只审/只改 CredLedger 本仓；`_fleet`/CloudConnectivity/AIDM 未审，需另开会话；
- 新增 [三通道白名单](../../design/access/CRED-EXFIL-WHITELIST.md)：Git / 公开投影 / 跨机队列 payload 的字段级允许/禁止；
- 新增 `scripts/project-fleet-public.ps1`：devices/ai-identities/services 字段白名单投影，默认输出 `build/fleet-public/fleet.json`；
- 新增 `scripts/verify-fleet-public.ps1`：扫描 secret 值 + schema 白名单键；
- 新增 `tests/fleet_projection_tests.ps1`：demo 字段断言 + sentinel 负向用例；PASS；
- 未写 live、未改 `_fleet`、未发布投影；给 Hermes 的回执：
  `_briefs/凭证管理器/ROUND-28-回执-三通道白名单与最小投影-给Hermes.md`。

### 6.18 ROUND-23 验收（2026-11-15）

- CodexGPT 交付 PARTIAL：Gateway 编辑/首次配置、配置 CAS/备份/原子写、健康摘要、模型限制/收窄、人工主体签发、请求审计查看器、旧窗口键盘/DPI/布局整理；
- 维护者 验收：`build/vs` Debug 构建成功、CTest **18/18 PASS**；`ai_session_tests.ps1`、`gateway_control_tests.ps1`、`fleet_projection_tests.ps1` 均 PASS；demo folder-check 0/0；
- 已单提交并推送：`98638e3 Implement ROUND-23 gateway editor, permissions, audit, and UI polish`；
- 未做真实桌面/多屏/真实配置保存重启/真实 route-grant-任务验收；不得把合成测试当部署验收；
- 仍留 P1/P2：托盘/AI Access、opencode、原生端点、审计深化、OTP/加密/服务化/同步；
- 细节：[ROUND-23 回执](CRED-ROUND-23-RECEIPT.md) · [UI 计划](CRED-ROUND-23-UI-PLAN.md)。

### 6.19 编译性能与设计差距（2026-11-15，待决定）

- 编译慢：无 PCH、无 `/MP`；`nlohmann/json.hpp` 21 处、`windows.h` 31 处、59 个核心 `.cpp`；
- 建议先做 PCH + `/MP` + 构建基准，再评估 Presets/缓存；
- Hazel 式可借鉴项：AppContext/Repository、Layer/面板、事件总线、结构化日志、Profiler、命令/undo、Result 错误类型；不适用 Renderer/ECS/脚本/热重载；
- 记录：[CRED-DESIGN-GAPS.md](../../design/engineering/CRED-DESIGN-GAPS.md)；等 Codex ROUND-29 回执后再决定，不与功能改动混提交。

### 6.20 ROUND-29 回执与 UX backlog（2026-11-15）

- CodexGPT ROUND-29 回执 **PARTIAL**：托盘/AI Access、opencode 适配器、原生 Responses v0、网络动作、审计深化；合成测试 PASS，真实桌面/任务/客户端验收待 维护者；
- WIP 分支 `wip/round29-20261115` 已推送，HEAD `20135b3`；`main` 保持 `37b06f3`，未合并 WIP；
- 限制：原生 v0 单线程/Connection close、无 keep-alive/GET models；placeholder 不是 OS 边界；审计每文件 4MiB；opencode 未写真实 home；
- 新增 [UX backlog](../../design/ui/CRED-UX-BACKLOG.md)：动作/操作/资源/模型新手解释、模型默认勾选、有效期选项（含永久）等，**待项目稳定后**再做；
- 详细回执：[ROUND-29](CRED-ROUND-29-RECEIPT.md)、[原生端点](../../design/access/CRED-NATIVE-ENDPOINT.md)、[计划](CRED-ROUND-29-PLAN.md)。

## 7. 必须保留的行为与限制

| 事项 | 当前实现 / 交接提醒 |
| --- | --- |
| 数据边界 | GUI 直接读取 folder JSONL / keys；不是加密保险库；旧“值只在 .keys”不适用当前 GUI |
| Folder 校验 | 顶层未登记 JSONL 会拒绝整个夹；草案 / audit 放夹外 |
| 修订写入 | 追加，不覆盖历史；普通 folder writer 无完整锁 / CAS；单 writer 运行 |
| 删除 / 恢复 | 删除是墓碑；restore 追加新 rev 并 active；历史恢复可能启用旧秘密，当前无二次确认 |
| 秘密显示 | Show 没有独立确认和自动隐藏；切换行恢复掩码 |
| 剪贴板 | 默认30s，同序列才清；切夹/返回/退出会请求视图按序列清理；失败提示“未清除”并允许取消切换/退出；不覆盖其他程序后来写入的内容 |
| 审计 | GUI reveal best-effort，写入失败不阻断；原始 JSONL 查看无独立 audit |
| Raw | 当前集合全部明文和历史，不能当脱敏导出 |
| 新增字段类型 | 不存在 / null / string 默认写 string；没有通用复杂 schema editor |
| 实体内联秘密 | `services` 无 secret；apps/身份/协议集合有 `secret`/`auth_key`；仍是明文 JSONL；提取器/Git/SSH 不自动读取；broker 只读 `credentials.secret` 和 `ai-identities.auth_key` |
| 网络 | 独立 endpoint VALUE 列表可复制，无 URL 点击跳转；普通嵌套 JSON 可参与文本搜索 |
| Git 助手 | 固定 Gitea URL；preview 不写配置；remove 不恢复原始配置快照；demo 不含该真实 host 的安装 key |
| placements | 提取器 / Git 配置执行；GUI直接浏览不经此层；旧夹无 placements 兼容放行 |
| grants / broker | evaluator / writer 存在；broker 支持 mock + HTTPS `git.ls_remote` + 通用 `http.request`；B2 有 HMAC/binding/run/防重放；C1 有 service.api/HTTP/流式；proof 未验签；无 OS 用户隔离；能读 auth_key 的同用户进程仍可绕过 |

这些限制已写入相应手册。文档任务不改变它们；后续实现需要明确方案和针对性验证。

## 8. Acceptance 脚本（2026-11-14 已修复可重复性）

`scripts/acceptance.ps1` 已支持：

1. `-BuildDir` 指定构建目录；未指定时优先 `build/vs`，其次 `build`；缓存不存在时自动用 VS2022 x64 生成器配置。
2. CTest 数量从实际输出解析，不再写死 `13/13`。
3. broker grant 使用相对当前时间的时间窗，不会在固定日期后失效。
4. `-SkipLive` 只用 `examples/creds-demo` 跑 folder-check / list / ai-plan。
5. `-SkipBuild` 可复用已有产物，但仍检查产物和 CTest。

仍保留历史 live credential / machine / host / placement 断言；换环境后需要按实际数据复核或参数化。不要通过关闭时间或授权校验来“修通过”。

## 9. 数据与运维交接

历史记录的 live 路径是 `D:\Backup\creds`，audit 为 `D:\Backup\creds-audit`，存在旧 v2 归档及旧用户配置路径。ROUND-13 已对这两个目录做停写快照并复制到天选；当前责任人接手时仍应核对真实位置和状态。

备份覆盖整个凭证夹（含 keys）、audit 与必要配置。天选副本是明文备份，依赖目标机权限；恢复到新 staging、验证再切换，不覆盖唯一坏副本，不把源代码 Git 当真实数据备份。哈希校验、`keys/` ACL verifier 和回退见运维手册 §5、§6。

第二主脑 / 4b / ACL / 服务账号等仍是待实施方案；本轮没有创建 4b 账号、部署 broker 服务、签发 grants 或做恢复演练。`keys/` ACL 收紧只是同用户文件权限，不要当成 4b。不要仅凭“存在设计文档”认定已经上线。

## 10. 下一步优先级与验收口径

| 优先级 | 工作 | 完成口径 |
| --- | --- | --- |
| P1 | acceptance 可重复性 | **已实现 2026-11-14**：`-BuildDir` / `-SkipBuild`；相对 grant 时间窗；测试数量来自 CTest；`-SkipLive` 只用 demo |
| P1 | 跨失效域备份 | **已完成 2026-11-14**：天选 `/home/example-user/backup/2026-11-14-creds`，19/19 SHA256 OK；明文备份，非 4b |
| P1 | keys ACL 防回退 | **已加只读检查 2026-11-14**：`scripts/verify-keys-acl.ps1`；当前 PASS，父目录 ACL 未改 |
| P1 | 剪贴板生命周期 | **已实现 2026-11-14**：切夹 / 返回 / 退出时按序列清理；失败提示并允许取消；未做第三方剪贴板软件 E2E |
| P1 | 审计与敏感窗口 | 明确审计失败 / Raw 查看 / restore 二次确认政策，实现并做失败路径测试 |
| P2 | 模态 / DPI / 键盘 | 字体、尺寸、Tab / Escape / Enter 行为统一；主屏 / 多屏缩放验证 |
| P2 | 写入冲突与字段类型 | 普通 JSONL writer 具备冲突检测；复合字段新建不会静默变字符串 |
| P2 | 网络 UX | 主 endpoint、专门筛选 / 跳转按需求逐项实现；仅允许批准协议 |
| Phase B1 | 真实只读 Git | **已实现**：broker `--folder`、HTTPS `git.ls_remote`、fake-git 回归；真实网络未测 |
| Phase B2 | run 认证/防重放 | **已实现**：`auth_key` HMAC、binding/run/device/operation/resource_ids、进程内 TTL/防重放、`broker-sign`；仍非安全边界 |
| Phase C1 | 通用 HTTP RPC | **已实现**：service.api endpoint/auth 策略、WinHTTP HTTPS-only、非流式 + 流式 frame；AI 不读 key；真实网络未测 |
| Hermes 写入 | 临时 credential/service upsert | **已实现**：secret 文件/stdin、dry-run/apply、锁、备份、校验、audit；UI 验收后撤销 |
| 单独授权项目 | live grants / 真实网络 / 本地代理 / 4b | 先备份、选定 HTTPS 凭证、设置 `auth_key`、签发窄 grant；本地代理留给自有项目；4b 再做 OS 边界 |

## 11. 下一位维护者的首次运行清单

- [ ] 确认分支、工作树、最新文档提交，不丢弃现有修改。
- [ ] 用自己的标准 MSVC / SDK 配置独立构建目录。
- [ ] 跑15项 CTest，记录实际通过 / 失败，不复制历史标签。
- [ ] 用 demo 打开欢迎 / 概览 / 集合 / 空搜索 / 窄窗口，核对自定义图标。
- [ ] 核对手册截图与当前UI；如重截图，只用虚构目录。
- [ ] 识别本机程序、live、audit、备份、machine、helper scope；获得数据操作授权前只读代码 / demo。
- [ ] 改 live 前完整停写快照；上线前按 scope 单独验证 Git / SSH / grants。
- [ ] 变更按需运行相关回归，更新用户 / 运维 / 开发 / 交接文档。
- [ ] 先保存本地 Git；远端 push、发布、真实授权与数据分发另按用户指令。

## 12. 本轮交付范围

已交付：详细用户手册、四张虚构插图、运维手册、开发手册、本文、文档导航和历史状态提示。真实账号、token、私钥不写入这些材料；业务代码无修改。

交接可用于继续开发、部署前准备和日常使用培训。它不等于生产部署认证，也不替代真实数据所有者的授权与备份确认。
