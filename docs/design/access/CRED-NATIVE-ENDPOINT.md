# 原生 AI 端点 v0（ROUND-29）

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 当前机器入口见[AI 接入](../../manuals/CRED-AI-INTEGRATION.md)，配置归属见[来源表](../engineering/CRED-CONFIGURATION-OWNERSHIP.md)。OPT-01 仅合并 Native proxy 语法及 8 个常量，未改变 socket 生命周期／协议。

> 路径：`docs/design/access/CRED-NATIVE-ENDPOINT.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-NATIVE-ENDPOINT.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

AI Access 附属窗口提供“原生：选择配置并启动 / 停止”。也可显式运行 `CredLedger.exe --native-config <绝对路径>`；默认不开端点，不读取默认 live 配置。端点生命周期归该 UI 实例，托盘驻留时继续工作，退出会停止并 join。Node 4010 完整保留；原生配置拒绝 4010。

选择 Winsock 而非 http.sys：仅绑定 127.0.0.1，独占地址，无 URL ACL/管理员配置。单 worker、队列 4，每连接一请求，Connection: close；v0 不支持 keep-alive、并行请求、GET models、CONNECT、upgrade、请求 chunked、压缩与 pipeline。16 KiB 请求头、256 KiB body；重复头、CL/TE 混合、非精确 Host、query 均拒绝。请求读取总预算 5 秒（单次 socket 等待最多额外 3 秒），发送单次等待 3 秒。响应为 HTTP chunked，支持 SSE 背压，失败/超限中断连接且不发送正常终结块。

配置复用 Gateway JSON 格式，仅允许一个 direct + enforce_auth 路由；必须显式给出绝对 folder/grants/audit。`cred` 路径为兼容校验字段，原生端点不启动 CLI。例：

```json
{
  "folder": "D:/demo/creds", "cred": "D:/demo/cred.exe",
  "grants": "D:/demo/grants.jsonl", "audit": "D:/demo/audit.jsonl",
  "listen": "127.0.0.1:4011", "authority_id": "host-a", "authority_epoch": 1,
  "routes": [{
    "prefix": "/cred/codex", "mode": "direct", "enforce_auth": true,
    "subject_id": "demo-ai", "binding_id": "demo-binding", "run_id": "demo-run",
    "node": "demo-device", "service_id": "demo-beeapi", "credential_id": "demo-token",
    "placeholder": "cred-local-native", "allowed_models": ["gpt-6-sol"],
    "proxy": "127.0.0.1:7890"
  }]
}
```

只接收 POST `/cred/codex/responses` 或 `/cred/codex/v1/responses`。每次重新加载契约夹和 grants，检查 active AI/device/binding/credential/service、device/capabilities、binding run/profile/scope/expiry/model、placement、grant model/revision/authority。随后复用 `CredServiceApi` 拼接 `responses` 相对路径，策略应配置允许的 HTTPS endpoint（虚构示例 https://api.example.com/v1）和 `/v1/responses` 路径。v0 仅 bearer 注入。

出站复用 WinHTTP HTTPS/TLS/禁止重定向等策略；proxy 只接受外部 HTTP CONNECT `host:port`，空为显式直连，不读取系统代理。没有 SOCKS5/TUN/MITM。v0 上游总读取预算最多 15 秒、idle 最多 5 秒，DNS/connect 仍沿用 transport 的 10 秒等待；停止先关闭客户端，等待正在执行的 WinHTTP 操作超时后 join，可能花费数十秒。单 worker 不适合长 reasoning/多客户端生产负载。

响应只投影 HTTP status 和固定 Content-Type；不转发上游 headers/cookies/location/原始错误。跨 chunk 保留 suffix，过滤上游回显的注入 key；日志复用 `CredFolderAudit` 的显式路径写入，secret 出站前验证 audit 可写，输出固定事件/结果码，不写 body/query/key。结束审计失败无法撤回已发送响应，应由 维护者 监控审计存储。配置/模型/run 仍是同用户路由标识；placeholder 不是新的 OS 安全边界，也没有修改 broker 的 HMAC 要求。

Codex 合成/人工验收接法（由 维护者 选择已签发身份与真实配置）：

```powershell
codex exec -c 'model_provider="cred_native"' -c 'model_providers.cred_native={name="CredLedger native",base_url="http://127.0.0.1:4011/cred/codex",wire_api="responses",env_key="CRED_NATIVE_PLACEHOLDER"}' "hi"
```

仅将 `CRED_NATIVE_PLACEHOLDER` 设置为本地占位值。当前仅 fake transport + 临时 loopback 测试通过，不声称真实 Codex/BeeAPI 请求通过。

读取不是跨文件原子快照；后续读取观察撤销后拒绝，已经判允许／已发送不保证中止。用例 started 表示尝试 head sink，不等于成功写 socket 或远端接收。socket 解析超大 body 返回 400/request_invalid；直接用例返回 413/request_too_large。配置文件端口 0 拒绝，直接 Start(0) 仍供合成动态端口使用。
