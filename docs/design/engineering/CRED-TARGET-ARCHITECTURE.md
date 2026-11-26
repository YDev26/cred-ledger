# CredLedger 目标架构：一个 UI、两个职责、一个外部出口

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> OPT-01 适用说明：本文保留 2026-11-14 冻结目标；下述“当前过渡件”与 UI 方案属于当时设计，不能当已实现布局或当前安装事实。现状责任见[开发手册 §4](../../manuals/CRED-DEV-MANUAL.md#4-模块职责与编辑入口)，接口见[AI 接入](../../manuals/CRED-AI-INTEGRATION.md)。Native 4011 子集已存在、Node 4010 保留，未统一 Broker/Node 应用编排；UI／托盘新设计另行讨论。

> 路径：`docs/design/engineering/CRED-TARGET-ARCHITECTURE.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-TARGET-ARCHITECTURE.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> 状态：2026-11-14 设计冻结 ｜ 读者：维护者、CC、Hermes
> 目的：收敛当前 Node gateway / codex-bridge / SOCKS5 带来的职责膨胀；把网络出口交还给自研代理程序。
> 相关：[API 网关](../access/CRED-API-GATEWAY.md) · [客户端矩阵](../access/CRED-CLIENT-MATRIX.md) · [授权边界](../access/CRED-AUTH-BOUNDARY.md)

## 1. 结论

CredLedger 最终只做两件事：

1. **管理凭证/身份等秘密**；
2. **安全地供 AI agent 使用**。

网络出口（首尔 / SOCKS5 / TUN / 国际站）**不属于 CredLedger**，属于外部自研代理程序。

```text
CredLedger.exe（唯一 UI + 可选托盘，单进程）
  ├─ Vault：credentials / identities / ai-identities / bindings / grants
  ├─ AI Access：loopback HTTP + named pipe
  │    - 检查 identity/binding/grant/model
  │    - 注入真实 key
  │    - 返回响应/流
  └─ 托盘：打开、AI Access 启停、状态、退出

外部代理程序（CloudConnectivity / 自研）
  └─ 网络出口：TUN / 系统代理 / 本地 HTTP CONNECT / 首尔
```

## 2. 冻结时实现与目标差距（历史）

当前是过渡实现：

- Node `src/adapters/gateway/cred-gateway.mjs` 长驻 4010；
- `codex-bridge` 外部 Node 翻译进程（4000）；
- gateway 内 SOCKS5 到 `192.0.2.14:1080`；
- `run-gateway.ps1` / `run-codex-bridge.ps1` 启动控制台；
- Codex/opencode 适配器脚本分散。

目标是：

- 原生 AI 端点在 CredLedger 进程内；
- Node gateway、codex-bridge、SOCKS5 从主路径移除/归档；
- 适配器只写 base_url + placeholder，不写真实 key；
- 出口由外部代理程序提供。

## 3. 职责边界

| 组件 | 负责 | 不负责 |
| --- | --- | --- |
| CredLedger UI | 浏览/编辑/搜索/历史/恢复、AI Access 状态、托盘 | 网络代理、DNS、首尔 |
| CredLedger Vault | credentials/identities/bindings/grants/service.api | 复制 secret 到第二台机器 |
| CredLedger AI Access | 授权、key 注入、审计、局部路由 | 协议翻译、任意 URL、shell |
| 外部代理程序 | TUN/系统代理/HTTP CONNECT/SOCKS5/首尔 | 凭证、授权、审计 |
| 目标客户端适配器 | 写 base_url + placeholder | 真实 key、代理实现 |
| codex-bridge | 仅 Responses↔Chat 翻译（可选外部件） | 凭证/授权/出口 |

## 4. 原生 AI 端点（目标）

- 在 `CredLedger.exe` 进程内，新增 loopback HTTP listener（127.0.0.1，可配置端口，建议 4011）；
- 与现有 named-pipe broker 并列；两者共享核心；
- 复用：
  - `CredServiceApi`：endpoint/auth/method/path/headers/caps；
  - `CredHttpTransport`：HTTPS/流式；
  - `CredGrants`：evaluate/issue/revoke；
  - `CredFolderAudit`：每请求 audit；
- 每请求步骤：
  1. placeholder → route；
  2. identity/binding/run/device 检查；
  3. grant action/operation/revision/model 检查；
  4. 读取 credential secret；
  5. 注入 auth；
  6. 上游请求（经外部代理时使用配置的 HTTP proxy）；
  7. 返回响应/流；
  8. audit：route/client/credential/model/status/bytes，不写 body/key。
- 安全边界：仍不是 4b；同用户 AI 可读文件；端点只避免 key 进入客户端/AI 上下文。

## 5. UI 收敛

一个主窗口 + 内部页签/侧栏：

| 区域 | 内容 |
| --- | --- |
| Vault | 集合导航、表格、详情、搜索、增删改/历史/恢复 |
| AI Access | 客户端/route、binding、grant 状态、端点启停、最近 audit |
| Services | service.api 配置（从“更多”弹窗迁入或复用面板） |
| Applications | Codex/opencode 配置生成（只写 placeholder） |
| Settings | folder、端口、托盘、启动、代理地址（仅外部代理地址） |

- 托盘菜单：打开、AI Access start/stop、状态、退出；
- 关闭窗口可最小化到托盘（可选）；
- 保留模态窗只用于删除确认、秘密显示、Raw JSONL；
- 不再打开 Node/codex-bridge 控制台。

## 6. 出口边界

- CredLedger 不实现 SOCKS5/首尔/TUN；
- 需要代理的 provider，由外部代理程序提供：
  - TUN，或
  - 系统代理，或
  - 本地 HTTP CONNECT 代理；
- CredLedger 最多配置一个 **外部 HTTP 代理地址**（host:port），默认空=直连；
- 真实 key 不复制到代理程序/首尔。

## 7. 冻结时过渡件状态（历史）

| 组件 | 状态 |
| --- | --- |
| `src/adapters/gateway/cred-gateway.mjs` | 原型；目标被原生端点替代 |
| `scripts/setup/run-gateway.ps1` | 原型；目标删除/归档 |
| `scripts/setup/run-codex-bridge.ps1` | 仅 DeepSeek 回退；非主路径 |
| `codex-bridge` | 可选外部翻译件；不属于 CredLedger |
| `scripts/setup/configure-codex.ps1` | 保留为一次性适配器 |
| gateway SOCKS5 | 原型；目标移除 |

## 8. 迁移顺序

1. Hermes 对照极光 Codex 配置（ROUND-17）；
2. 代理项目接 Codex 登录/出口（ROUND-18，请求已写）；
3. 架构冻结（本文）；
3. 原生端点 v0（一个 route，BeeAPI/Responses）；
4. 托盘 + AI Access 页；
5. Codex/opencode 适配器指向原生端点；
6. 归档 Node gateway/codex-bridge/SOCKS5；
7. 外部代理程序接驳（独立项目）。

## 9. 非目标

- 不在 CredLedger 内实现首尔/SOCKS5/TUN；
- 不把 key 复制到首尔；
- 不做 4b（独立账号/ACL/受保护 IPC）；
- 不保留 Node gateway 作为长期主路径；
- 不做跨机客户端。
