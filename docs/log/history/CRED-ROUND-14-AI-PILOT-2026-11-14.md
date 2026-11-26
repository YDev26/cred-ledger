# ROUND-14：AI HTTP pilot（DashScope）— 未通过，待排查

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

> 更新：2026-11-14 ｜ 读者：维护者、CC、Hermes
> 性质：一次受控的真实只读 pilot 记录。**不是成功验收**；没有把 timeout 当成 PASS。
> 相关：[Broker HTTP RPC](../../design/access/CRED-BROKER-HTTP-RPC.md) · [Broker v0](../../design/access/CRED-BROKER-v0.md) · [当前交接](CRED-HANDOFF-2026-11-14.md) · [ROUND-13](CRED-ROUND-13-2026-11-14.md)

## 1. 结果摘要

| 项 | 结果 |
| --- | --- |
| `ai-hermes.auth_key` | 已设置，rev=5；不读取/不记录值 |
| binding | `bind-hermes-host-a-01` rev=2；`http.request` + `dashscope-shared` |
| `svc-dashscope.api` | rev=3；只允许 `GET /compatible-mode/v1/models` |
| grant | 已签发 1 小时窄 grant；`grant-check` 对目标 allow，对错误 operation/resource deny |
| broker 真实调用 | **HTTP timeout（12s）**，未取得 200/模型列表 |
| revoke | 已撤销；同一请求再调用返回 `grant_revoked` |
| 结论 | 认证/绑定/grant/策略链走通到了 HTTP transport；**上游请求超时，pilot 未成功** |

## 2. 实际配置与请求

目标：

```text
https://dashscope.aliyuncs.com/compatible-mode/v1/models
GET, Accept: application/json
credential: dashscope-shared
```

请求：

```json
{
  "request_id": "req-round14-1b",
  "run_id": "hermes-host-a",
  "subject_type": "ai",
  "subject_id": "ai-hermes",
  "execution_node_id": "host-a-01",
  "resource_type": "credential",
  "resource_id": "dashscope-shared",
  "action": "proxy_exec",
  "operation_id": "http.request",
  "resource_revision": "1",
  "input": {
    "method": "GET",
    "path": "models",
    "headers": {"Accept": "application/json"},
    "stream": false
  }
}
```

broker 返回：

```text
allow=false
code=timeout
message=HTTP 超时
grant_id=grant-ai-bind-hermes-host-a-01-dashscope-shared-051596d418
event_id=ev-apply-issue-1794654889854-0
```

audit：

```text
action=exec caller=broker result=error
credential_id=dashscope-shared service_id=svc-dashscope
GET /compatible-mode/v1/models
duration_ms=12000 note=timeout
```

## 3. 已排除“完全没网”的可能

从本机只读探测：

- `curl.exe` 直接访问同一 URL（不带 key）→ **HTTP 401**，约 0.08–0.10s；
- `curl -4` / `curl -6` 均 401；
- WinHTTP COM `WinHttp.WinHttpRequest.5.1` 同 URL → **HTTP 401**；
- DNS 同时返回 IPv4/IPv6；TCP 443 可达；
- `netsh winhttp show proxy`：Direct access (no proxy)。

因此不是简单的 DNS/断网，也不是“必须走 127.0.0.1:4000”。更可能是 `CredHttpTransport` 的 WinHTTP 请求/TLS/超时行为，或 DashScope 对该 key/请求的响应方式；需要单独排查。

## 4. 已撤销与清理

- grant `grant-ai-bind-hermes-host-a-01-dashscope-shared-051596d418` 已 revoke；
- 同一请求新 `request_id=req-round14-2` 返回 `grant_revoked`；
- broker 进程已停止；
- binding 保留 `http.request` + `dashscope-shared`；没有 grant 不会生效；
- `svc-dashscope.api` 与 `ai-hermes.auth_key` 保留；
- 天选备份已刷新，manifest `sha256sum -c` 全 OK；
- 没有打印/写入 auth_key、signed request 内容到文档或 Git。

## 5. 下一步建议

1. 先排查 `CredHttpTransport` 对 DashScope 的 WinHTTP 超时：抓取 WinHTTP 错误码/阶段，区分 connect、send、receive；检查 TLS 协议/ALPN/证书链；用同机 WinHTTP COM 带真实 key 的只读请求做对照（不输出 key）。
2. 若 DashScope 路径仍不稳定，换一个已确认 endpoint 的服务做同链路只读 pilot（例如 SiliconFlow `/v1/models`），不要改 broker 的 HTTPS-only/禁代理规则。
3. 不要为了通过 pilot 关闭证书校验、启用私网/代理，或把 `127.0.0.1:4000` 塞进通用 `http.request`。
4. 4b、daemon、proxy listener 仍不做；这次失败不影响“同用户 broker 不是安全边界”的结论。
