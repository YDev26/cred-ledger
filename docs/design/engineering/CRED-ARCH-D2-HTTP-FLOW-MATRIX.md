# ARCH-D2：HTTP 入口差异与共享边界

> 文件版号：v1 · 状态：源码调查与设计交付，未实施流程统一 · 读者：维护者 / 设计与执行会话 · 来源：[ARCH-D1](CRED-ARCH-D1-POLICY-BOUNDARY.md)、本文链接的当前实现与测试；当前进度见 [STATUS](../../log/STATUS.md)。

调查日期：2026-11-17；HEAD `29b65b2` 加未提交的 S0–S7、ARCH-D1-A 成果。以下矩阵为设计时源码观察，不是完整安全审计；26/26 属于 A 批证据。后续 B1 批已用 FakeTransport 合成复现 HTTP-F1/F2，实际响应、外发次数及覆盖边界见 [B1 执行回执](../../log/ARCH-D1-B1-EXECUTION-RECEIPT.md)，两项修复仍未实施。

结论：现有 grant 判定和部分 HTTP 组装已经复用，三个入口的完整用例尚不等价。先提取 Native 配置路由的访问检查，让调用顺序和依赖可以单独验证；Broker 和 Node 的差异先显式记录。首批执行依据见 [ARCH-D1-B1 计划](CRED-ARCH-D1-B1-CONFIGURED-ACCESS-PLAN.md)。

B1 已交回后的下一批：[HTTP-F1 修复计划](CRED-HTTP-F1-STREAM-REDACTION-PLAN.md) 明确流式认证值脱敏、截断/发送失败与结构登记恢复。以下矩阵保留调查时事实，不能将新设计当作已修复；HTTP-F2 继续单列。

后续定位：F1 已有[实现回执](../../log/HTTP-F1-EXECUTION-RECEIPT.md)；下一批按 [HTTP-F2 模型与范围修复计划](CRED-HTTP-F2-MODEL-SCOPE-PLAN.md)，用支持的请求契约、已认证 binding 与最终发送形式约束修复 model/scope，不把未知 HTTP 接口假设为已知模型协议。以下历史矩阵不重写成实现后的事实。

## 1. 阅读路线与事实来源

| 问题 | 阅读位置 |
|---|---|
| Native 的入口和流程 | `src/adapters/CredNativeEndpoint.cpp`（已删除） 的 Read/Serve；`src/adapters/CredNativeRequest.cpp`（已删除） 的 native_responses |
| Broker 的认证与执行 | [CredBroker.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp) 的 HandleBrokerRequestInternal/HandleHttpRequest；[CredBrokerAuth.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp) 的 verify_broker_auth/FindBinding |
| Node 的多路由访问 | [cred-gateway.mjs](../../../src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs) 的 authOk、identityAllows、bindingAllows、grantCheck 与 server handler |
| 已有共用实现 | [CredGrantEvaluation.cpp](../../../src/pipeline/L1-Core/L1-GrantEvaluation.cpp)、[CredPlacements.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_1-Placements.cpp)、[CredServiceApi.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp) |
| 响应与测试 | [cred_broker_http_tests.cpp](../../../tests/integration/cred_broker_http_tests.cpp)、[cred_broker_auth_tests.cpp](../../../tests/integration/cred_broker_auth_tests.cpp)、[opencode_gateway_tests.mjs](../../../tests/integration/opencode_gateway_tests.mjs) |

## 2. 能力和信任来源矩阵

Node 列主要指 `enforce_auth=true` 的 direct 路由。proxy 模式与关闭 enforce_auth 的配置分支另列，不能把它们的保证与强制授权路由合并。

| 维度 | Native | Broker http.request | Node gateway |
|---|---|---|---|
| 协议面 | 本机 HTTP，单配置路由，POST Responses 两种后缀 | broker 请求/流帧，通用 http.request 操作 | 多配置路由、service 允许的方法与路径，direct/proxy |
| 入口证明 | Bearer placeholder 与配置值精确比较 | http.request 必须 run 认证；HMAC、时间窗、audience、nonce/request ID 防重放 | Bearer 或 x-api-key 与路由 placeholder 比较 |
| 主体来源 | subject/binding/run/node/credential/service 来自配置 | 请求携带主体/节点/资源等，由认证与授权校验；authority/epoch 来自 broker 配置 | 身份和目标来自 route 配置 |
| 证明边界 | 配置路由口令匹配，不证明 OS 主体或持有 run key | 验证 run 认证；防重放状态在进程内，重启不持久化 | 配置路由口令匹配，不等价于 Broker run 认证 |
| binding 选择 | 按配置 binding ID 查找 active 行 | 按主体/run/节点/操作查找，多个匹配会拒绝 | 按 route binding ID 读取最新 active 行 |
| 设备 ID | 当前 identity/binding 比较使用配置 ID 的精确字符串；placement 内部可解析别名 | 认证阶段解析设备别名；不能假定 grant_request 所有字段同步被规范化 | identity/binding 用配置值精确比较；placement 通过 CLI 复用核心 |
| binding scope | explicit 要求 resource_ids 命中；placed 要求有 placement enforcement；其他 scope 拒绝 | FindBinding 对非空 resource_ids 做包含检查；未看到与 Native 等价的 scope 分支 | explicit/placed 分支及 placement 检查，scope 非法拒绝 |
| model | 严格解析 body.model；route、binding、grant 三处检查 | 当前 grant_request.model 未从 input body 提取；binding 校验未消费 models | 从 JSON body 提取 model；enforce_auth 路由检查 route、binding 和 CLI grant |
| 当前 revision | 从已读 credential 行填入 grant_request | grant 使用请求携带 revision，随后与已读 credential.rev 比较（非空时） | 从已读 credential.rev 传 CLI grant-check |
| 服务 HTTP 规则 | 共用 load_service_api/build_service_http_request；仅 bearer，固定 Responses | 同一 C++ service builder；bearer/header/query/basic/none，方法/路径由 service 限定 | Node 自行选 endpoint、检查方法/路径并注入多种 auth，不能默认与 C++ 完全一致 |
| 配置变体 | 不允许 enforce_auth=false；只支持 direct | mock 操作可走不同认证分支，本表不将其当 HTTP 分支 | enforce_auth=false 时跳过 identity/binding/placement/grant 块；proxy 向上游发送配置 placeholder |

这些差异要区分三类：产品能力不同（路由/协议）、可信来源不同（placeholder/run）、需要明确修复或决策的缺口（model、流式脱敏等）。不能用一个 `trusted=true` 或任意 caller-selected profile 掩盖它们。

## 3. 检查顺序与副作用

```text
Native
  socket/framing -> route -> placeholder -> body/model -> route model
  -> LoadFolder -> identity/device -> binding identity/operation/profile
  -> NowUtc -> binding expiry/model -> placement/scope -> credential/service relation
  -> LoadGrants + evaluate -> service policy -> resolve secret -> build request
  -> start audit -> transport + streaming redaction -> finish audit

Broker http.request
  request fields -> authority -> proxy_exec/operation
  -> LoadFolder -> verify run auth (including replay-state mutation on success)
  -> input object -> LoadGrants + evaluate
  -> credential type -> resolve secret -> service policy -> secret/host
  -> placement -> revision -> build request -> stream-entry check
  -> transport -> response/frame processing + best-effort audit

Node enforce_auth direct
  target/route -> placeholder -> read service/credential -> method -> read body/model
  -> route model -> read identity/device -> read binding -> placement-check subprocess
  -> grant-check subprocess -> endpoint/path -> copy secret/auth injection
  -> transport + streaming redaction -> best-effort audit
```

Native 在部分拒绝路径也调用 finish audit；socket/framing 错误在 native_responses 之外。Node 并非每个提前返回分支都有审计。Broker 认证成功会消耗重放状态，之后 grant 拒绝也不会撤回该消耗。把所有输入先加载、所有错误统一排序或认证后自动重试，都可能改变可观察行为。

| 维度 | 当前事实及影响 |
|---|---|
| 时间 | Native 在 binding 基础检查后取一次 now，供 binding/grant 共用；Broker 接收 handler 的 now；Node binding 用 Date.now，grant CLI 独立取时。不能把三者标成同一时刻快照 |
| 快照 | Native/Broker 的 FolderLoad 与 grants 分别加载；Node 多次读文件并调用子进程。没有跨文件原子快照或“授权后撤销立即阻止在途外发”的保证 |
| 秘密读取 | Native 的显式 resolve 在 grant/service 后；Broker 在 grant 后、placement/revision 前；Node credential JSON 在 grant 前已加载。FolderLoad 本身也可能带 secret，显式 resolve 的位置不等于首次进入内存的位置 |
| 审计 start | Native 外发前强制 start append 成功；Broker/Node 当前没有等价的强制 start 门槛 |
| 审计 terminal | Native append 失败且 result.started=false 时改为 503/audit_unavailable；started=true 时不再改状态。这个 started 在调用 head_sink 前就置位，不等于客户端已完整收到头。Broker/Node 忽略 append 失败 |
| 响应 | Native 固定安全 Content-Type、跨块原始 key 脱敏；Broker 非流式 body/允许头脱敏，流式 chunk 直接 base64；Node direct 对原始/编码/basic 变体跨块脱敏，proxy 未掌握 provider secret |
| 限额 | Native 超时 min(15,service)，idle min(5,timeout)，响应上限取 service；Broker service timeout、idle min(30,timeout)，非流式最多 512 KiB；Node 当前响应循环计数但未看到 max_response_bytes 拦截，超时也非相同实现 |

## 4. 错误映射与比较口径

| 场景 | Native | Broker | Node |
|---|---|---|---|
| 身份证明失败 | 401/placeholder_required | auth_* 等 code，通常 exit 13，非直接 HTTP 401 | 401/invalid placeholder token |
| 凭证夹/资源不可用 | folder_unavailable/503；资源关系 resource_denied/403 | folder_unavailable/13 或具体 credential/service 拒绝 | route credential/service unavailable/503 等 |
| grant 拒绝 | 403/grant_denied，内部结果不直接暴露 | 保留 grant code/exit/message/相关 ID | HTTP 403，附 grant code/ID/诊断字段 |
| 上游失败 | 通常 502/upstream_failed；已发送头时连接截断 | http_* code/13 或流 error frame | 502 或已开始响应时销毁连接 |
| 审计失败 | 可能覆盖原状态，取决于阶段/started | 忽略 | 忽略 |

共享用例返回内部决定，入口保留协议映射。首批不用一个通用 HTTP status 重写所有结果。所谓 parity 是在身份、资源、模型、时间、读取版本均等价的前提下比较决定及必要副作用；认证失败、多个同时错误、尚未对齐的 scope/model 等属于差异用例，不能伪造全等期望。

## 5. 两项优先核实的问题

以下为设计阶段识别的问题；B1 执行已用虚构数据与 FakeTransport 观察到 F1 的三种认证表示在完整/跨块流帧中回显，以及 F2 的三个指定 model/scope 场景。运行证据与前置条件见 [B1 回执](../../log/ARCH-D1-B1-EXECUTION-RECEIPT.md)。修复属于独立行为变更，不混入 Native 的机械提取。发现问题不阻断不相关的 Native 工作，也不将危险行为固化成“必须永久兼容”的断言。

**HTTP-F1：Broker 流式响应缺少与非流式等价的 body 脱敏。**

HandleHttpRequest 的 chunk_sink 直接将 data 编成 base64；非流式路径才调用 RedactHttpSecret。现有 test_stream 只发送普通文本，且检查的是汇总 response，不足以检查所有解码后的帧。用假上游完整回显和跨块回显哨兵 secret，收集并解码全部 chunk 后判断是否泄露；同时覆盖 bearer、basic 编码、query 编码。base64 不是保密或脱敏措施。

建议核实后优先设计一个有界、跨块的响应脱敏修复；明确正常结束、失败结束、sink 拒绝和多种 secret 表示的尾部处理，保留帧协议而不保证原 chunk 数量。不要直接复制第二套易漂移的脱敏器。此修复不需等完整 AccessService，但本文件不授权执行者自行选择其全部语义。

**HTTP-F2：Broker 的 model/scope 约束与配置路由路径不同。**

kRequestFields 没有 model，GrantRequest 未从 body/body_b64 提取 model，service builder 将 body 当载荷而非模型策略来源。结果可能是有 grant models 限制时合法请求也被拒绝，而 binding.models 在无 grant models 限制时不生效。FindBinding 也未按 Native 的 explicit/placed scope 语义处理。

合成核实至少分开：grant.models 非空且 body model 允许；grant.models 空而 binding.models 仅允许另一模型；binding scope=explicit 且 resource_ids 空。记录真实 code、是否调用 transport、经过哪些前置条件，不笼统报告“model 可绕过”。未来需决定通用 HTTP 的非 JSON 请求、GET /models、body_b64、重复 JSON key 的模型提取规则；不能要求所有 http.request 都必须带 model。

后续设计优先级：F1 响应秘密保护 → F2 model/scope 契约 → 补齐 ARCH-D3 必要契约并继续应用服务／共享 HTTP。F1/F2 已交回；下一批为 [ARCH-D1-B2／D2](CRED-ARCH-D1-B2-HTTP-APPLICATION-PLAN.md)：提取 Native 完整配置 HTTP 用例、共享传输抽象，保持审计与读取行为。无需先实施完整 D3；跨入口审计策略统一、跨进程一致性另行设计。响应限额、认证兼容模式和 Node 文件读取容错分别交 ARCH-D4/D5 或对应契约设计。

## 6. 本次架构决定

- **先提取配置路由访问检查。** 选 Native 的 identity 到 grant 段，明确输入、输出和取时/读 grants 的顺序，实施见 B1 计划。
- **保留不同入口的身份来源。** B1 不引入能由外部 JSON 选择的 trusted 标志，不让 Broker 直接套用配置路由上下文。
- **复用现有判定与 builder。** 不新增通用 grant 引擎，不让 UI 必须经 CLI，也不建立万能 service locator。
- **应用服务逐步缩窄数据依赖。** B1 暂借用已有 FolderLoad，明确它可能含秘密；不宣称获得了无秘密投影或纯策略库。服务不返回 FolderLoad、不缓存，也不保留其引用。
- **审计与执行暂留现有入口。** 这样 B1 可以保留错误顺序及 start/terminal 行为，避免提前裁决 ARCH-D3。

ARCH-D2 当前交付的是差异矩阵、共享边界和已识别问题；完整三端语义对齐与统一 HTTP 服务仍未实施，B1 已完成本节指定场景的合成复现，尚未修复安全问题或验证全部变体。

> OPT-04 删除批说明：文中标为“已删除”的源码路径是历史设计/实施事实；当前替代路径和删除影响见 [回执 §12](../../log/OPT-04-EXECUTION-RECEIPT.md#12-授权删除与单后端收缩)。
