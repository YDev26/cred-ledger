# 网络/端点模型：实体 `network.endpoints`

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 路径：`docs/design/data/CRED-NETWORK-MODEL.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-NETWORK-MODEL.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> 状态：2026-11-13 ｜ 设计 + live 种子
> 目标：Game 官网/商店/区服、设备端口/网段、app URL 用同一套子结构，不新增独立文件。

## 1. 结论

- `Game.jsonl` / `apps.jsonl` / `devices.jsonl` 都有同名 `network` 字段。
- `network.endpoints[]` 一行一个地址/网段/URL/端口/服务。
- 现有 GUI 直接显示/编辑 `network` 对象；不写自定义 UI。
- 不新增 `endpoints.jsonl`，不做 owner_type/owner_id 关联。
- UI 展开/复制/点击跳转的后续优化见 [CRED-UI-NETWORK-BACKLOG.md](../ui/CRED-UI-NETWORK-BACKLOG.md)。

## 2. 为什么不是扁平字段

服务器可能有多个 IP/网段/端口；Game 可能有官网/商店/客服/区服；app 可能有多个 URL/域名。

扁平字段会变成：

```text
official_url, store_url, support_url,
public_ipv4, public_ipv6, private_ipv4,
port1, port2, segment1, ...
```

字段会膨胀、重复、难统一。共享 `network.endpoints` 只加一个字段，schema 统一。

## 3. 为什么不是独立文件

- 数据量不大，实体自带 endpoint 更直观；
- 不用 owner_type/owner_id 关联；
- 现有 GUI 直接显示；
- 如果未来端点数量爆炸，再迁移到独立表也不迟。

## 4. `network` schema

```json
"network": {
  "hostname": "linux-seoul-02-sx",
  "exposure": "public",
  "domains": ["playerfree.art"],
  "endpoints": [
    {
      "id": "ep-seoul-02-public-v4",
      "kind": "address",
      "label": "公网 IPv4",
      "address": "192.0.2.23",
      "family": "ipv4",
      "scope": "public",
      "exposure": "public",
      "source": "hermes-round-07",
      "observed_at": "2026-11-13T10:24:46Z",
      "state": "active"
    }
  ],
  "source": "hermes-round-07",
  "observed_at": "2026-11-13T10:24:46Z"
}
```

`endpoints[]` 字段按需出现：

| 字段 | 说明 |
|---|---|
| `id` | 稳定端点 ID |
| `kind` | `address / segment / url / domain / port / service / route` |
| `label` | 展示名 |
| `address` / `family` | IP 与 ipv4/ipv6 |
| `cidr` / `gateway` / `vlan_id` | 网段 |
| `host` / `domain` / `url` / `scheme` / `port` / `protocol` / `path` | URL/端口 |
| `service` | gitea/ssh/http/game-login 等 |
| `scope` | `public / private / tailscale / loopback / lan / vpn` |
| `exposure` | `none / internal / public / mixed` |
| `provider` / `region` | 云厂商/区域 |
| `source` / `observed_at` | 来源与观测时间 |
| `state` / `note` / `meta` | 状态/备注/扩展 |

- 地址不是实体 key；key 仍是 `id`。
- 只写有值的字段，避免空字段膨胀。
- `source`/`observed_at` 标明不是实时值。

## 5. 各实体用法

### devices

- 主摘要：`network.hostname/public_ipv4/private_ipv4/tailscale_ipv4/domains/exposure` 先保留；
- 明细：`network.endpoints` 放全部地址/网段/端口/服务；
- 后续可把摘要迁进 endpoints，再删除摘要。

### Game

- 官网、商店页、客服页、区服登录都进 `network.endpoints`；
- 不再新增 `official_url/store_url` 等字段；
- 本轮不重写含 secret 的 Game 行，由 Hermes/用户补。

### services

- API base URL 进 `network.endpoints[]`，用 `kind=url`；
- service 的 `api.endpoint_id` 精确引用该 endpoint；
- 通用 HTTP RPC 只接受 `https`，并在 `api.allowed_path_prefixes` 限制最终路径；
- 只有 host 级 URL（如 `https://api.tavily.com`）时，可在 `meta.probe.endpoint_path` 或 endpoint `path` 记录具体路径；不要把未确认路径写成 base URL；
- 需要 UI 直接打开完整路径时，可同时保留 base endpoint 和第二个 `kind=url` endpoint（例如 `svc-tavily` 的 `ep-tavily-api` + `ep-tavily-search`）；不要让未来 `service.api` 误用带 `/search` 的 URL 当 base；
- 国内/国际双站服务建议在 service 上写 `meta.region="cn"`（或实际 region），避免注入时在两个站点间猜；
- 详见 [HTTP RPC](../access/CRED-BROKER-HTTP-RPC.md)。

### apps

- URL/域名进 `network.endpoints`；
- `meta.url/domains` 保留兼容。

### credentials

- 继续用 `host` 做认证目标；
- 不在 credentials 里复制网络资产。

## 6. 当前 live 种子

- `seoul-02`：public v4/v6、private v4、tailscale v4、gitea:3000；
- `seoul-01`：playerfree.art、http:80、https:443；
- `host-b-01`：tailscale IPv4 192.0.2.20（source=whitelist，待 Hermes 验证）；
- `host-c-01`：tailscale IPv4 192.0.2.13（source=whitelist，待 Hermes 验证）；
- `host-b-01` / `host-c-01`：`127.0.0.1:4000` 是 维护者 自研代理（开发期），**仅文档记录**；未写入 `devices.network`，未当 broker service；等稳定后再评估复用/参考与接驳方式；
- `app-github`：github.com / gist.github.com / https URL；
- `app-gitea`：http://192.0.2.14:3000（tailscale scope）；
- Game：契约已加 `network`，数据待 Hermes 填官网/商店/区服。

## 7. 后续

- Hermes 验证 whitelist 种子；
- 补 Game 官网/商店/区服；
- 补设备网段/端口/路由；
- 自研代理稳定后，再决定是否登记 `127.0.0.1:4000` 及采用复用/参考/适配哪种接驳方式；
- 视情况迁移 `devices.network` 摘要到 endpoints；
- 不把网络地址当实体 key。

## 8. 非目标

- 不新增 `endpoints.jsonl`；
- 不改 GUI 代码；
- 不做网段扫描/DNS 探测；
- 不发明未确认的 URL/网段。
