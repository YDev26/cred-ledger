# 待决定事项

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 路径：`docs/design/access/CRED-OPEN-DECISIONS.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-OPEN-DECISIONS.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> 记录需要 维护者 拍板、但当前不阻塞开发的事项。决定后把结论写回对应文档，不在这里改实现。

## 1. AI 的 VS Code 是否统一走云首尔

**状态：待决定（2026-11-15）**

### 现状

- AI 窗口由 `scripts/4b-lite/launch-vscode-ai.cmd` 启动：
  - `--use-env-proxy`
  - `HTTP_PROXY/HTTPS_PROXY=http://127.0.0.1:7890`
  - `NO_PROXY` 含 `127.0.0.1`、tailnet、私网；
- mihomo 只把显式清单内的域名送首尔；`marketplace.visualstudio.com`、`*.vscode-unpkg.net` 等不在清单，默认直连；
- 扩展已本地复制到 `D:\Tools\AiExtensions`，不依赖 Marketplace 下载；
- Codex 模型流量独立：`127.0.0.1:4010` → gateway → `socks5h://192.0.2.14:1080`（首尔）→ BeeAPI。

### 方案

| 方案 | 做法 | 优点 | 代价 |
| --- | --- | --- | --- |
| A | 只把 Marketplace 域名加入 mihomo 清单 | 影响最小；扩展缺失时可下载 | 需要改代理项目规则 |
| B | 代理项目提供专用全量出口端口（如 `127.0.0.1:7891`，`MATCH,出口`），AI 启动器只指向它 | AI VS 所有流量统一首尔 | 延迟/流量增加；需要代理项目加端口/规则 |
| C | 保持现状：本地扩展 + 规则分流 | 不改任何东西；当前可用 | Marketplace 等仍直连；若被墙需临时处理 |

### 建议

- 默认选 **C**；如果以后频繁需要从 Marketplace 装扩展，再选 **A**；
- 不建议默认 **B**：本地扩展已经避开大包下载，全量绕首尔只会增加延迟；
- 无论选哪个，都不写系统级代理，也不把 `127.0.0.1` 送进代理。

### 需要 维护者 决定

1. 选 A / B / C；
2. 若选 A，是否请代理项目加 `marketplace.visualstudio.com`、`*.vscode-unpkg.net`；
3. 若选 B，专用端口号与启动器由谁维护（CredLedger 不实现出口）。
