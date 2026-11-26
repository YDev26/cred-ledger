# ROUND-29 设计与实施计划

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

> 历史计划：以下 18 项 CTest、当时“不推送”等记录属于原 WIP 阶段；后续修复单授权推送独立修复分支。当前集成/21 项测试和真实验收边界见 [2026-11-16 交接](CRED-HANDOFF-2026-11-16.md)。

基线：2026-11-15，HEAD 55adb06；ROUND-22/23 已验收代码不重做，ROUND-28 fleet 不修改。仅 demo/临时配置；不读 live key/config/grants/audit。不新增台账契约字段，不改变白名单或发布。

1. AI Access 使用附属状态窗口，复用 Gateway 配置/任务控制、权限和审计入口；抽出可复用任务控制器。托盘显式启用，默认关闭退出；启用后关闭隐藏并提示托盘退出入口，任务不自动启停。托盘提供打开、状态、启动、停止、退出；仅已验证任务可控制。
2. opencode 适配器默认预览，输出 OpenAI-compatible provider 的 baseURL/placeholder/models；显式目标和确认后锁/CAS/备份/原子写。只接受 cred-local-* 占位值，不改真实用户 home。身份/binding/route 仅合成草案，复用当前鉴权链。
3. 原生端点 v0 选 Winsock（无需 http.sys URL ACL/管理员注册），进程内单 worker、单 route、127.0.0.1:4011。每连接一请求 Connection: close，不接受 pipelining/upgrade/CONNECT；有界 HTTP 头/Content-Length，拒绝 chunked 请求和 CL/TE 歧义。POST Responses JSON，body 中 model/stream；验证 route/placeholder、最新 identity/binding/run/device、grant/revision/model、placement、service.api 后注入 key。WinHTTP 出站复用 HTTPS/TLS/策略/显式外部 HTTP 代理；不实现 SOCKS/TUN/MITM。响应采用 chunked，可转发 SSE；有背压、超时/字节限制、停止连接与 join。Node 4010 保留回滚。测试注入 transport，不连接真实上游。
4. 网络动作只用显式 HTTP(S) url、显式 SSH endpoint host（不猜 DNS/账号/密码），多项选择；HTTP(S) 打开、SSH host 仅复制。
5. 审计增强为显式多文件/轮转选择、各元数据过滤、最新时间排序/分页、固定白名单导出；不输出 body/key/headers/query/raw JSON。导出确认目标，备份/CAS/原子写。

每阶段 Debug + 18 项 CTest + 相关 PowerShell 合成测试；必要的 native/adapter 回归合入现有 target，另提供脚本。最终回执区分代码/合成结果与 维护者 真实桌面/任务/客户端验收。按工作单小步提交；不推送。

实施记录：五项 P1 已实现，原生细节见 `docs/CRED-NATIVE-ENDPOINT.md`。原生审计复用 Node 已有的 `model` 请求审计元数据；未新增台账契约字段。opencode 适配器固定 placeholder，不接受输入真实 key。审计导出范围为明确标注的“当前页”，不是所有历史。托盘设置仅当前进程有效，任务不随退出自动停止；原生端点随 UI 退出。Player/CC 在中断期间保留的 `71e3cdc` WIP 提交照常保留，不重写历史。最终验证与人工验收边界见 ROUND-29 回执。
