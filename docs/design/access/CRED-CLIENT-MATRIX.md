# 客户端接驳矩阵（2026-11-14）

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> OPT-01 当前能力入口：[AI 接入](../../manuals/CRED-AI-INTEGRATION.md)。下文安装版本、home、进程号和 provider PASS 均为各日期的历史观察，本批没有读取客户端 home 或复验真实请求，不能当当前服务状态。

| 消费入口 | 当前范围 | 本批证据与剩余 |
|---|---|---|
| Node 4010 | 配置 route 的 method/path/auth，SDK base_url + placeholder | gateway／adapter 合成回归；真实客户端接受待验 |
| Native 4011 | 单 route、direct bearer、POST Responses，两路径、单 worker | 假 transport／本地 socket；不是完整 Node 替代 |
| Broker | mock.status／mock.echo／git.ls_remote／http.request，run auth | 合成 HMAC/replay/F1/F2／fake Git；无真实 provider |
| CLI／文件 | list/folder-check/grant-check／fleet-public | 合成实跑；不提供 OS 隔离／来源签名 |

> 路径：`docs/design/access/CRED-CLIENT-MATRIX.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-CLIENT-MATRIX.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> 原则：真实 key 不进入客户端配置/AI 上下文/日志；客户端只拿 placeholder。
> 目标：CredLedger 原生端点，一个 UI/托盘；Node gateway/codex-bridge/SOCKS5 只作原型，见 [目标架构](../engineering/CRED-TARGET-ARCHITECTURE.md)。
> 相关：[API 网关](CRED-API-GATEWAY.md) · [服务 API 配置](CRED-SERVICE-API-CONFIG.md)

| 客户端 | 安装 | 接驳方式 | 状态 |
| --- | --- | --- | --- |
| Codex CLI | 0.135.0 已安装 | Codex → gateway 4010 所选 `route.prefix`（示例 `/cred/codex`；当前实例 `/cred/beeapi-shared`，含 ai-codex/binding/grant/model）→ SOCKS5 → beeapi `/v1/responses` | **PASS** |
| opencode CLI | 1.19.5 已安装（Hermes） | `scripts/setup/configure-opencode.mjs` 生成 OpenAI-compatible provider，placeholder + gateway `/cred/opencode/v1` | 适配器合成测试 PASS；live 配置/签发/请求待 维护者 |
| VSCode Claude Code | 1.146 + `anthropic.claude-code` | 未接 gateway | 未配置 |
| VSCode opencode 扩展 | `sst-dev.opencode@1.0.0` 已装 | 读取 opencode CLI 配置 | 待 CLI 配置 |
| VSCode Codex/OpenAI 扩展 | `openai.chatgpt@26.1111.21308` 已装 | 读取默认 `~/.codex`（已切“甲”；`CODEX_HOME` 已移除）；VSCode 由代理项目 P2-VSCode 带 `--use-env-proxy` 启动 | 模型链路 PASS（“hi” 200）；云面板需代理启动器；启动器交付见 ROUND-20 |

## Codex 历史配置记录（2026-11-14）

> 2026-11-23 更新：下列 `/cred/codex`、`gpt-6-sol`、`cred-local-codex` 是当时路由的示例值，不是固定配置。
> 现在 `Set-AiCodexConfig.ps1` 只接受显式连接，值由启动链从所选代理 JSONL 的
> `listen` + `route.prefix` + `route.placeholder` 解析（`D:\secure\ai-launcher\client-route.json` 选择路由），
> 每次重开 AI 窗口重建；不要再手填旧前缀或旧占位符。

- Codex home（维护者 窗口）：`C:\Users\ExampleUser\.codex`（默认 home；2026-11-14 起采用“甲”，用户级 `CODEX_HOME` 已移除）
- Codex home（AI 窗口）：`C:\Users\CredLedgerAI\.codex`（4b-lite 独立账号；由 `Set-AiCodexConfig.ps1` 写占位）
- 休眠副本：`D:\secure\codex-cred` 仅保留同一份占位配置，不再被客户端读取；不要删除，留作回退参照
- `config.toml`：
  - `model = "gpt-6-sol"`
  - `base_url = "http://127.0.0.1:4010/cred/codex"`
  - `wire_api = "responses"`
- `auth.json`：`OPENAI_API_KEY=cred-local-codex`（placeholder）
- 网关 → BeeAPI：Bearer `beeapi-shared`，经 `socks5h://192.0.2.14:1080`
- 不再经 codex-bridge；DeepSeek 回退仍保留 codex-bridge
- 扩展安装 vs 模型流量是两条路：AI 窗口扩展由 `Sync-AiExtensionsFromPlayer.ps1` 从 维护者 本地复制到 `D:\Tools\AiExtensions`（约 2 GB，不走 Marketplace/首尔）；Marketplace 仅作 fallback；Codex 模型请求走 `127.0.0.1:4010` → gateway → SOCKS5 首尔

## ROUND-17 诊断与 home 决策（2026-11-14）

Hermes 只读回执确认：**模型链路已通**（curl 经 gateway→SOCKS5→BeeAPI 200），扩展卡加载不是网关问题。

关键事实（CC 复核后修正）：

- 扩展用 `process.env.CODEX_HOME ?? ~/.codex` 解析 home（`out/extension.js`）。
- 当时只有一个 VSCode 主进程 **32092**（12:09:20 启动），extension host **12020**；`codex app-server` 39940/43852 都是它的子进程。回执提到的“实例 B 主进程 7244”已不存在（23:28 后已换为新的主进程 17844）。
- 22:32 的窗口重载只重启 renderer，**不刷新 extension host 的环境变量**。所以 22:00 后设置的 `CODEX_HOME` 对扩展无效，扩展一直读默认 `~/.codex`（当时无 `config.toml`，只有真 key `auth.json`）。
- 网关 audit 中没有扩展发出的模型请求，只有人工 curl。

决策“甲”（默认 home）：

- `~/.codex/config.toml` 指向 gateway（`base_url` **不带 `/v1`**）；
- `~/.codex/auth.json` 只有占位 `cred-local-codex`；原先的真 key 明文已按 维护者 决定清除，**未轮换**；
- 用户级 `CODEX_HOME` 已移除；CLI 与扩展今后都读默认 home；
- 恢复个人直连：删除 `~/.codex/config.toml` 并重新设置 `CODEX_HOME` / 登录即可。

残留风险：该真 key 曾出现在聊天与 `~/.codex/auth.json` 明文；本轮未轮换，key 仍有效。建议后续在 BeeAPI 轮换并同步台账、极光配置。

`GET /models`：暂不改。audit 出现 403 `route_model` 再评估；仅跳过 route_model 不够，`CredGrants` 的 `constraints.models` 在 model 为空时也会拒绝（`CredLedger/src/cred/CredGrants.cpp:693`）。

## ROUND-18 代理回执（2026-11-14）

代理项目（CloudConnectivity）交付出口链路：

- mihomo mixed-port `127.0.0.1:7890`（同端口 HTTP CONNECT + SOCKS5，无 TLS MITM），控制器 `127.0.0.1:9090`；
- 出口腿 `192.0.2.14:1080`（首尔 sing-box over Tailscale），trace `ip=192.0.2.23 · colo=ICN · loc=KR`；
- 显式清单覆盖：`openai.com`、`chatgpt.com`、`oaistatic.com`、`oaiusercontent.com`、`beeapi.ai`；
- 实测经 7890：chatgpt 200、auth.openai.com 302、api.openai.com 421（HEAD）/401（GET models）、beeapi 404；均到达上游。

VSCode / Codex 接法：

- VSCode 默认不读 `HTTP_PROXY`，必须带 `--use-env-proxy` 启动，并**完全退出旧进程**后重启；
- **启动器归代理项目负责**（ROUND-20）：请求交付 P2-VSCode 快捷方式/启动器，或扩展 `P2-Client-Start`；CredLedger 不再维护 VSCode 启动脚本。临时参考实现已移到 `_briefs/凭证管理器/attachments/launch-vscode-proxy.ps1`（不属于产品）；
- `NO_PROXY` 必须含 `127.0.0.1`，否则 Codex 连本地 gateway `127.0.0.1:4010` 也会被送进代理；
- `codex app-server` 作为 VSCode 子进程继承环境；OAuth 回调是 Codex 自己的 loopback 临时端口，代理不参与；浏览器需单独带 `--proxy-server=http://127.0.0.1:7890`；
- 清单外遥测域（`statsigapi.net`、`featuregates.org`、`*.sentry.io`、Datadog、Stripe 等）默认直连；若首屏仍零星 `fetch failed`，按实际主机名再评估。

历史观察（该日 23:32 重启后）：VSCode 主进程 **7268** 已带 `--use-env-proxy`；23:33 的 “hi” 走 gateway `route=codex` 200（155374 bytes）。模型链路正常；UI/settings 是否恢复需 维护者 观察（清单外遥测仍可能零星失败）。23:28 的旧主进程 17844 当时未带 flag，是脚本验证前的状态。

网关出口：模型路径继续用现有 `socks5h://192.0.2.14:1080`，不受 VSCode 代理影响；Node gateway 的 `route.proxy` 目前只实现 SOCKS5，尚无 HTTP 代理分支。

## 授权

- `ai-codex` rev=5，`allowed_devices` 含 `host-a-01`
- `bind-codex-host-a-01` rev=2，`http.request` + `beeapi-shared`
- grant `models` 允许 `gpt-6-sol` / `gpt-6.1-sol` / `gpt-5.6-sol` / `gpt-6-astra` / `codex-auto-review`
- gateway 调 `grant-check --model`；撤销 grant 后 403，不回落
- opencode live 身份/binding 尚未建；`examples/opencode-draft.json` 提供 `ai-opencode` + `bind-opencode-host-a-01` 合成草案，不能直接导入 live。由 维护者 调整设备/资源/run/有效期并签发。

## ROUND-29 opencode 适配器

`node scripts/setup/configure-opencode.mjs --target <绝对临时路径>/opencode.json` 默认仅预览专用 provider 与目标快照 SHA-256（不存在时 `absent`），不输出已有 provider 内容。生成 `@ai-sdk/openai-compatible` provider `cred-ledger`，baseURL 为 `http://127.0.0.1:4010/cred/opencode/v1`，固定占位 `cred-local-opencode`。不读取环境 key 或 opencode auth 文件。

审核后用相同参数加 `--apply --expected <预览快照> --confirm`。要求显式目标；加锁并再次检查快照，已有文件唯一备份，临时文件 flush 后同目录 rename。保留其他配置/provider，仅替换专用 provider。JSONC/非法 JSON 拒绝处理，由 维护者 手工迁移；不会自动重写。选择模型：opencode 内选 `cred-ledger/gpt-6-sol`，或适配器 `--model` 指定已获授权模型。真实 home 写入仅由 维护者 执行。

## VSCode 重要发现

两个扩展都**没有** baseURL/apiKey settings：

- Codex 扩展读取 `CODEX_HOME/config.toml` + `auth.json`；
- opencode 扩展读取 CLI config + auth；
- 不要往 `settings.json` 写 provider/key。

## 安全边界

维护者 账号下仍可读 CredLedger/keys；这是人工侧，按设计保留。Codex 已改为在 `EXAMPLE-PC\CredLedgerAI` 的第二个 VSCode 窗口运行，实测读 `D:\Backup\creds` 与快照均 `DENIED`，模型仍走 `127.0.0.1:4010`（4b-lite，2026-11-15 PASS）。这不是完整 4b：USB/其他盘/远程副本、剪贴板粘贴、AI 账号提权、中转看到已发送内容等仍不在保护范围；详见 [4b-lite](../../manuals/CRED-4B-LITE.md)。
