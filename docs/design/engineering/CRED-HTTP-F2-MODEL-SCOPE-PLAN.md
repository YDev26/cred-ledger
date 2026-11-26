# HTTP-F2：Broker 模型与资源范围修复计划

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 文件版号：v1 · 状态：M0–M3 的 12 项已实施并完成合成验收；实机/live 与 ARCH-D2/D3 未完成 · 读者：维护者 / 执行会话 / 审阅者 · 来源：[B1 复现回执](../../log/ARCH-D1-B1-EXECUTION-RECEIPT.md)、[HTTP 差异矩阵](CRED-ARCH-D2-HTTP-FLOW-MATRIX.md)、[F1 回执](../../log/HTTP-F1-EXECUTION-RECEIPT.md)及本文链接源码；当前进度见 [STATUS](../../log/STATUS.md)。

本批修复 Broker `http.request` 的 model/scope 契约。F1 已解决约定认证值的流式泄露；F2 要使允许模型正常通过，同时阻止 binding 模型限制与 explicit 空列表失效。保留现有 run 认证、重放状态、grant 判定器和 F1 流协议处理，不直接合并 Native/Node。

设计基线：2026-11-17 实际工作区，HEAD `29b65b2` 加未提交结构、A/B1/F1 成果。F1 两配置 29/29 与正式 SkipLive 通过是上一批证据；本设计不冒称新一轮运行结果。

## 1. 现状与本批决定

[CredBroker.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-Broker.cpp) 当前在验证 run 后调用 grant 判定，但没有填 `GrantRequest.model`。[CredBrokerAuth.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.cpp) 的 FindBinding 仅把非空 resource_ids 作为限制，没有完整的 explicit/placed 分支，也不消费 binding.models。[CredAiBindings.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_1-AiBindings.cpp) 的计划生成却已有 models 和 scope 意图，运行时需要补齐。

本批选择：

- **从已经签名的实际请求体提取模型，不新增可单独伪造的顶层 model 参数。** 不信任请求自称的 binding_id 或 trusted 标志。
- **只有有明确模型语义的 JSON 请求才能使用模型受限授权。** GET /models、二进制、未知接口等没有可验证模型的请求仍可走通用 HTTP，但必须获得不限模型的 binding 和某一个完整匹配且不限模型的 grant。
- **模型上限取交集，不能跨 grant 拼接权限。** binding.models 先约束，再调用原 evaluate_grants；不得搜集所有 grant 的模型列表合并放行。
- **explicit 空列表是拒绝，不是全部资源。** placed 必须有实际 enforcement 且允许该凭证/节点；保留原认证阶段已存在的其他限制。
- **新检查位于 run 认证之后、grant 判定之前。** 认证成功但新策略拒绝仍消耗 nonce/request_id，重试必须使用新值；不撤回重放记录、不自动重签。

这是明确的授权修复，以下新增拒绝及错误优先级是有意改变；AGENTS 中保持行为的通用要求不应用来保留已复现的 F2 缺口。没有授权部署或修改真实 binding/grant 数据。

## 2. 模型来源：小范围、可验证的请求契约

### 2.1 首批支持的模型请求

模型可用于权限判定必须同时满足以下条件，称为“支持的 JSON 模型请求”：

1. method 按原规则大小写归一后为 POST。
2. input.path 精确为 `responses`、`chat/completions`、`completions` 或 `embeddings`。使用的是 service base_path 后的相对路径；不为匹配去掉尾斜杠、解码百分号或猜测 `/v1`。service builder 仍独立检查最终 URL/path 白名单。
3. query 缺省、null 或空对象，不接受通过 query 的第二种模型来源。
4. 请求 header 名按 ASCII 不区分大小写，只含 Content-Type/Accept；同名不同大小写重复、非字符串值不能成为可信模型请求。Content-Type 若提供，去首尾空白、按大小写不敏感匹配 `application/json` 或 `application/json; charset=utf-8`（分号两侧允许空白），其他类型/参数不归该契约。
5. 有效 UTF-8 JSON 对象，只有唯一的顶层 model。所有对象层级禁止重复 key，最大对象/数组嵌套深度 128；不允许解析失败后以部分 model 值放行。
6. model 为现有 [valid_model_id](../../../src/pipeline/L1-Core/L1-ModelPolicy.h) 接受的字符串，保留其大小写和原值，不 trim、不做模型别名映射。

header 缺失时可以识别合法模型，但在发送前必须向**派生 input 副本**补 `Content-Type: application/json`，以固定服务器解释方式。只在已经识别出支持的有效模型时补，不修改原始签名请求、不重序列化 body、不对通用不透明请求猜 Content-Type；service 不允许该 header 时仍由原 builder 拒绝。提供合法 Content-Type 的客户端不被改写。

这些路径覆盖当前 OpenAI-compatible 使用场景；它们不是新 service 白名单，也不能证明任意自定义 provider 遵守该字段。未知 endpoint 需要另行定义模型提取契约，不能靠在任意正文塞一个 allowed model 字段取得模型受限授权。Native/Node 的现有能力和解析策略本批不变，不宣称三端已经完全一致。

### 2.2 提取结果分类

| 输入 | 分类/处理 | binding/grant 的模型判定 |
|---|---|---|
| 支持的请求，唯一且合法的 model | Known，保留原值 | binding 列表与 grant 列表分别检查同一值 |
| 支持的请求，空 body 或 JSON 对象缺 model | Missing | binding 有非空 models 时 binding_model_required；否则以空 model 调用 grant，受限 grant 自行 constraint_model 拒绝 |
| 支持的请求，model=null/数字/空串/非法字符，重复 key、无效 JSON/UTF-8、非对象或深度超限 | Invalid，`http_model_invalid`/13，固定消息 | 无外发，不能退化成“不限模型” |
| 非上述 method/path/header/query/媒体类型，含二进制等 | Opaque，不解析其 model | binding 有非空 models 时 binding_model_unverifiable；否则空 model 进入 grant，只有不限模型的完整 grant 才可能允许 |
| body/body_b64 同时存在、类型错误或 base64 非法 | `bad_input`/13 | 不外发，不忽略其中一个来源 |
| 解码后 body 超过 1 MiB 预检上限 | `request_too_large`/13 | 不外发；service 更小的上限仍由 builder 检查 |

分类顺序：先校验 body 编码/大小与必要的 method/path/header/query 类型；再判定是否属于支持契约；仅对支持契约执行严格 JSON 检查。method/path 缺失或非字符串、headers/query 非对象且非 null、header 值非字符串或重复大小写名字为 bad_input，不将明显结构错误伪装成 Opaque。

合法但未知的 header/path/query/媒体类型属于 Opaque；服务 builder 仍可能因自身规则拒绝。不得通过 `grant.policy.allow_ai_read_secret` 或其他绕行机制放行模型解析失败。顶层 broker model、input.model 继续是未知字段，不能提供第二份与 body 不一致的模型声明。

此选择保留已有 F1 `{}` 流式夹具：binding 与 grant 均不限模型时，Missing 请求仍可沿原流程执行；不会把所有 http.request 改成必须带 model。模型受限授权访问 GET /models 也不被自动豁免；需要独立不限模型的 grant，或未来设计更细的目录读取操作。

## 3. body 解码必须只有一份语义

[CredServiceApi.cpp](../../../src/pipeline/L3_3-Proxy/L4_3_1-ServiceApi.cpp) 已支持 body 字符串或 body_b64，且原 builder 的 service.max_request_bytes 最大为 1 MiB。新增 `ServiceHttpBodyResult` 与 `decode_service_http_body(input, max_bytes)`，将原 body 读取、二选一、base64 解码和大小检查移入共用 helper。

```cpp
struct ServiceHttpBodyResult {
    bool ok = false;
    std::string code;
    std::string message;
    std::string body;
};
ServiceHttpBodyResult decode_service_http_body(
    const nlohmann::json& input, size_t max_bytes);
```

builder 在原来的位置调用它，维持 method/path/header 在 body 前的既有顺序；Broker 模型预检在新位置以 1 MiB 调用。没有 service 读取前移，也不提前解析 secret。成功 body 字节必须与 transport 最终收到的 body 完全相同；不规范化 JSON、不从 DOM 重新 dump、不额外解码压缩或表单。

保留现有 null/缺省语义与 base64_decode 接受规则，不顺手改全局 decoder。新增编码输入长度上界 `4 * ceil(max_bytes/3)` 的安全运算检查以免先解码巨大串；先按原字符/padding 规则检查格式，再判容量，使非法编码仍为 bad_input。检查可扫描但不能先分配整份超大解码值。对超过服务上限、但编码本身合法的输入保持 request_too_large。执行者需验证边界及整数溢出，不增加第二个实际解码器。

重复 key 检查仅针对**body 字符串中的 JSON**；顶层 broker JSON 在进入 handler 前的重复字段问题不是本批新增解析器的保证，原 HMAC/线协议保持。

## 4. binding 范围与模型上限

仅使用 `verify_broker_auth` 返回的 `binding_id` 和同次 auth_load。Broker 从该次 FolderLoad 的 ai-bindings current_rows 定位唯一、未删除、active 的对应行，并再次对照已认证 subject/run/device；设备比较调用现有 resolve_device_id，和 auth_result.device_id 比较。无法唯一定位或信息不一致则 `binding_context_invalid`/13，禁止退回“找另一个更宽松 binding”。

这一步不是重新认证：不再调用 verify_broker_auth，不重读文件，不修改其 run TTL/重放状态。原 FindBinding 的前置拒绝和歧义检查保留；新的限制只在其成功后收紧。core helper 接收已选 binding 的 JSON，不 include BrokerAuth.h；可信来源由 Broker 装配。

| 字段/状态 | 新检查契约 |
|---|---|
| scope 缺失/null/非字符串/非 explicit 或 placed | binding_scope_invalid/13 |
| explicit.resource_ids 缺失/null/非数组/空数组/含空或非字符串/通配符/重复 | binding_resource_invalid/13 |
| explicit 有效列表但不含目标 | binding_resource_denied/13；若原认证已先拒绝，保留原结果 |
| explicit 含目标 | 继续 check_placement；有 enforcement 且不允许则 placement_denied；无 placements 仍沿现有 v2 兼容 |
| placed | 必须 check_placement.enforce=true 且 allowed=true，否则 placement_denied |
| placed.resource_ids 缺失或空数组 | 不提供额外资源限制，但不能替代 placement |
| placed.resource_ids 非空数组 | 本批保留 Broker 原有额外包含限制，不能扩大原来被认证阶段拒绝的权限；严格检查元素类型/唯一性，目标不在列表则拒绝 |
| placed.resource_ids 存在但 null/非数组/非法元素 | binding_resource_invalid/13，不将坏格式当不限范围 |
| models 缺失或空数组 | binding 不限模型，grant 仍独立约束 |
| models 存在但 null/非数组/非法 model/重复 | binding_model_invalid/13 |
| models 非空且 Known 不在列表 | binding_model_denied/13 |
| models 非空且 Missing/Opaque | 分别 binding_model_required/binding_model_unverifiable，exit 13 |

`placed` 携带非空 resource_ids 的收紧规则是 Broker 兼容保留，与 Native 忽略该额外列表的分支仍有差异。之后若统一为纯 placement 动态集合，需要明确授权范围扩大影响，本批不做。现有精确资源 ID 匹配不改成模糊搜索，不合并多个 binding。

placement 用认证结果的 canonical device ID；GrantRequest.execution_node_id 仍保留原请求字段，避免顺手扩大 grant 的别名匹配。后段既有 placement/revision 检查暂保留，使用同次 FolderLoad，无新的磁盘读取；它们与新提前检查同时存在是过渡状态，需在回执说明。

## 5. 接线、接口与失败顺序

新增 `src/core/CredHttpAccessPolicy.h/.cpp`，职责为有界请求模型提取和已选 binding 的 HTTP 上限校验，放入 cred_folder_core；不放入纯 grant 库，不创建通用 AccessService。建议接口：

```cpp
enum class HttpModelKind { Known, Missing, Opaque };
struct HttpModelEvidence {
    bool ok = false;
    std::string code;
    std::string message;
    HttpModelKind kind = HttpModelKind::Opaque;
    std::string model;
    bool add_json_content_type = false;
};
HttpModelEvidence inspect_http_model(const nlohmann::json& input);

struct HttpBindingDecision {
    bool allow = false;
    std::string code;
    std::string message;
    bool model_limited = false;
};
HttpBindingDecision check_http_binding_limits(
    const nlohmann::json& binding, const FolderLoad& load,
    const std::string& credential_id, const std::string& canonical_node,
    const HttpModelEvidence& model);
```

Json/FolderLoad 暂为现有借用输入，不保存引用、不输出 secret、body 或 raw row；model 只在 Known 时非空，失败消息使用固定文本，不包含任意 key/value。接口不接受路径/时钟/I/O 回调；复用 model ID 和 placement 判定。Invalid 通过 ok=false/code 表达，不另造一个有效模型枚举值。

Broker 的新 HTTP 顺序（Git/mock 分支保持原样）：

```text
原请求字段校验 + 原 run 认证（成功消耗 replay state）
  -> 原 input object 检查
  -> HTTP 必须为 credential（resource_not_supported/13 提前）
  -> 按 auth_result 在同份 auth_load 定位已选 binding
  -> inspect_http_model（失败直接拒绝）
  -> check_http_binding_limits：scope/resource 格式 -> models 格式
       -> models 匹配/可识别性 -> placement
  -> Known.model 填 GrantRequest.model，否则留空
  -> 原 load_grants + evaluate_grants，原 grant 决定映射
  -> 原 HandleHttpRequest：secret/service/host/placement/revision/builder/F1 stream
```

只在成功进入 HandleHttpRequest 前按证据需要构造有效 input 副本，补 JSON Content-Type；其余方法、路径、query、body/body_b64 字节均保留。不把新增 model 写回原 request 再做 HMAC；旧 proof 正确覆盖原输入，派生解释由服务端决定。

**有限模型授权还必须经过最终发送形式校验。** binding 判定返回 model_limited；grant 放行后用 decision.grant_id/event_id 在同一次已加载 store 中定位所选 grant，读取其 models 是否非空，不重新选择 grant。两者任一个有限即得到内部 `require_model_wire_check=true`。只将此内部值传给 HandleHttpRequest，不新增线协议字段；定位失败则固定 http_policy_error，零外发。

在原 builder 成功之后、stream 入口/transport 之前检查最终 built.request：仍为 POST；body 与 preflight 共用 helper 解码的签名字节一致；URL 不含 query；Content-Type 按大小写计恰好一个且为上文允许的 JSON 类型；其余 header 仅 Accept、Accept-Encoding、Authorization、X-Api-Key、Api-Key，禁止重复大小写名字。由 service auth 注入 query（包括 model 参数）、覆盖 Content-Type/Accept-Encoding，或任意其他自定义 header 都拒绝 `http_model_unverifiable`/13，不忽略、不删除后继续发送。Accept-Encoding 必须是 builder 自己的 identity，不接受额外注入值。固定安全诊断，不反射 URL/header/body。

此校验是“有限模型权限可用于已约定发送形式”的一部分，不把所有自定义认证 header 都认定安全。binding 和所选 grant 均不限模型时无需此额外 wire 门槛，仍由原 builder 规则决定；known model 继续用于原 grant 匹配。模型受限授权搭配 query auth 或未知认证 header 暂不支持，需要未来明确可信传输契约。无需新缓存/新 repo 读；可以把内部校验上下文作为私有参数传入，实际 body 比较通过共用 helper 获取，允许一次有界重复解码，不保存整份请求到长期状态。

新 preflight 在 grant 文件读取之前，因此同时有 model/scope 错误和坏 grants 文件时，优先返回 preflight 错误。这是有意顺序变化；已经未通过 run 认证的请求仍优先认证错误。grant 的模型约束仍由原 evaluator 处理，保持 constraint_model/13、原 grant/event ID 和诊断选择。新 preflight 拒绝没有 grant/event ID，不虚构匹配信息。

新拒绝沿原 Audit best-effort 记录固定 note/code、request/run/resource，不写 body、原始 model 错误值、完整 binding 或 auth proof。新成功模型无需新增审计 schema，本批不扩大模型审计字段范围。异常路径使用固定 http_policy_error/13，零外发；不暴露解析器 what()。认证成功后发生任何新拒绝，重复原 nonce/request ID 必须得到 replay。

## 6. 边界与兼容例外

执行时不用再选择一整套方案，只需关注这些具体改变：

1. 旧的 malformed/缺 scope 或 explicit 空 binding 将被拒绝；不自动修补真实文件，也不把缺省 scope 当 explicit 全资源。
2. 模型受限授权仅支持第 2 节明确的 JSON 模型请求；未知路径、额外 query/header 或不同媒体类型需要不限模型授权，后续可另加可信契约，不能静默扩大首批覆盖。
3. 合法模型且未给 Content-Type 时，派生输入补 application/json；服务白名单可以继续拒绝该 header。body 与签名请求字节保持。
4. preflight 拒绝早于 grant 文件加载，且认证成功的拒绝仍消耗防重放状态。
5. 有限模型授权不支持 query auth 或未约定的自定义认证 header；最终发送形式校验拒绝服务配置对模型语义的二次覆盖。不限模型授权保留原通用 HTTP 能力。

本批不把 model 字段视为 provider 实际执行模型的密码学证明，也不解析上游转发/别名行为；更细的端点权限、非 JSON 模型接口和动态 provider 协议留后续设计。上述不限模型路径是明确授权选择，不是对有限模型授权的豁免。

## 7. 验证矩阵

| 测试组 | 必须断言 |
|---|---|
| 原 F2 三例 | 合法 body model + 相同 grant.models 通过且外发一次（缺 Content-Type 时实际发送已补 JSON）；binding.models 不含模型拒绝零外发；explicit 空列表拒绝零外发 |
| 来源一致 | body 与 body_b64 相同字节产生相同模型决定；两者并存/非法编码拒绝；外发 body 不重序列化；原签名未变化，签名后篡改 body 认证失败 |
| 最终发送形式 | 有限 binding 或所选 grant 的任一模型限制都触发 wire 校验；query auth、重复/覆盖 Content-Type、任意未知 auth header、非 identity 编码均拒绝零外发；常见 Authorization/x-api-key/basic 通过；两者不限模型时原通用认证能力保留 |
| JSON | 顶层/嵌套重复 key、转义后的同名 key、重复 model 同值/异值、无效 UTF-8、null/数组根、超深度；解析失败零外发且诊断无哨兵 |
| model 类型 | 缺省、空、null、数字、合法值、160/161 字节、控制符/通配符；不 trim、不把空值当不限范围 |
| 请求分类 | 四个已定路径、大小写方法、尾斜杠/绝对路径/未知路径、GET /models、非空 query、额外 header、重复 Content-Type、不同媒体类型、binary；Known/Missing/Opaque/Invalid 分类符合表格 |
| 多授权 | binding 和 grant 不同模型限制取交集；有一个完整 unrestricted grant 时可覆盖 Opaque/Missing，但不能跨两个受限 grant 拼接；不更改 evaluator 顺序/ID 结果 |
| scope | explicit 缺/空/坏类型/重复/通配/目标不在/目标在；placed 无 enforcement/拒绝/允许、额外非空列表限制、非法 scope；保留 backup-only/device aliases 现有 placement 语义 |
| 可信 binding | 使用认证选中 ID，不挑更宽松候选；歧义仍由原 auth 拒绝；过期/非 active/不同 subject/run/device 拒绝；重复 nonce 在策略拒绝后仍 replay |
| 顺序 | 认证失败+坏模型；坏 scope+model 不匹配；坏 model+坏 grants；binding 模型限制+grant unrestricted；固定优先级、code/exit、IDs 省略、零 transport |
| 回归 | Git/mock、CLI grant-check、Native、Node、F1 六例与流终态、已有 service builder 全部保留；body helper 提取不改变非 Broker 消费者原错误顺序 |
| 资源界限 | 1 MiB body/base64 预检、服务更小上限、深度 128 边界、格式错误与超限；无先完整分配超大解码值，无对真实数据写入 |

纯 helper 用内存 JSON/FolderLoad；Broker 集成使用 FakeTransport、虚构 HMAC 和独立 BrokerAuthState。所有拒绝同时断言 transport 次数、stream sink 无 start/chunk、输出/审计无哨兵。场景需要重新请求时使用新 nonce/request ID，不能因重放失败掩盖模型断言。

复用 F1 的假上游和临时审计环境；不新增外部 provider 测试。完整 CTest 预计保留 29 项并新增 `cred_http_access_policy_tests` 为 30 项；实际按名称核对，不只数总数。

## 8. 文件范围与执行清单

产品范围：新增 CredHttpAccessPolicy.h/.cpp；CredServiceApi.h/.cpp 增加/复用 body helper；CredBroker.cpp 新 HTTP preflight；CMake 接线。测试范围：新增 `tests/core/cred_http_access_policy_tests.cpp`，扩展现有 broker HTTP/必要 broker 用例。BrokerAuth、grant policy、ConfiguredAccess、Native/Node、F1 redactor/流处理生产代码保留；发现必须改它们时报告具体冲突，不静默扩大任务。

**M0：基线与复现**

- [x] M0.1 保存实际工作区/HEAD/相关文件与摘要，保留既有设计和本机材料；记录 29 项注册及当前结构检查，不以 HEAD 覆盖未提交成果。
- [x] M0.2 将原 F2 三例转为正式回归，在旧实现验证失败类型；为新媒体/分类/范围语义准备明确固定期望，不让 replay 或早期夹具错误替代目标断言。

**M1：明确数据来源与策略**

- [x] M1.1 提取共用 body helper，保留 builder 原调用位置/格式规则；验证安全长度检查和 body 字节一致。
- [x] M1.2 实现 inspect_http_model 的 Known/Missing/Opaque 与失败分类、重复 key/深度/有效模型规则及补 Content-Type 证据。
- [x] M1.3 实现已选 binding 的 scope/resources/models/placement 限制；复用既有判定，不读文件、不另选授权。
- [x] M1.4 在 Broker HTTP 原认证后接入，使用原 auth_result/同份 load；设置唯一模型来源、派生 input、所选 grant 有限标识、最终 wire 校验、固定错误/审计与既定顺序；Git/mock 不变。

**M2：针对性回归**

- [x] M2.1 注册内存策略测试，覆盖分类、格式、模型交集、资源范围与边界；核心输出不携带 secret/body/raw row。
- [x] M2.2 扩展 Broker 集成验证签名、replay、ID 来源、外发次数、原 body 字节与安全诊断；原三例转为通过。
- [x] M2.3 运行 F1/Native/Node/CLI、grant、broker auth 与 service builder 相关回归，确认无范围外授权扩大或流式脱敏回退。

**M3：交付**

- [x] M3.1 两配置构建/完整 CTest，原版 -SkipLive 正式验收、仓库无真实凭证检查；记录实际失败/跳过和测试注册。
- [x] M3.2 更新本清单、源码/测试索引、适用的开发/使用说明与 STATUS，创建 `docs/log/HTTP-F2-EXECUTION-RECEIPT.md` 并登记。写清路径/媒体范围、Content-Type 派生行为、scope 兼容例外与仍未统一的三端行为。
- [x] M3.3 生成离线页并检查结构/链接/漂移，核对原未提交材料和实际差异；交回结果/偏差/未验证边界，不把 F2 修复等同完整 AccessService 或 ARCH-D3 完成。

所有新增文本遵守英文代码/标识符、中文说明与注释。回退只恢复本批保存的对应文件，不 reset/clean/stash 全仓；不执行部署工具、不修改真实 binding、grants、配置、ACL、任务或客户端 home。

## 9. 验证与给执行会话的指令

```powershell
cmake --preset vs2022-x64
cmake --build --preset debug --parallel
ctest --preset debug --output-on-failure
cmake --build --preset release --parallel
ctest --preset release --output-on-failure
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/acceptance.ps1 -BuildDir build/vs -SkipLive
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/verify-repo-no-live-creds.ps1
node scripts/dev/generate-guide.mjs
node scripts/checks/structure-check.mjs
node scripts/dev/generate-guide.mjs --check
```

文档或源码统计变化后先生成离线页再跑最终结构检查。固定预算/未知项检查保留，不能为通过验收缩小扫描范围。最终只变文档时补跑受影响检查即可，不重复无变化的耗时产品回归。

```text
Work in D:\Projects\cred-ledger.
You are the implementation session for HTTP-F2.
Read AGENTS.md and the scoped entry/source/status route, then:
docs/design/engineering/CRED-HTTP-F2-MODEL-SCOPE-PLAN.md

Execute M0-M3. This is an intentional HTTP model/scope authorization fix.
Preserve the actual uncommitted S0-S7, ARCH-D1-A/B1 and HTTP-F1 inputs.
Implement the documented supported JSON model request contract and explicit
Known/Missing/Opaque handling, shared bounded body decoding, and selected-binding
model/resource/placement ceilings. Use the authenticated binding and existing
FolderLoad. Keep run authentication/replay processing and the grant evaluator.
Derive model from signed body/body_b64 only; do not accept a new caller model field.
Preserve raw body bytes and the original signed request; add JSON Content-Type
only to the derived input when the plan requires it. Keep service builder checks.
Enforce the final wire-form gate whenever the selected binding or grant limits
models; service auth injection must not bypass the model evidence contract.
Do not widen model-constrained access to unknown endpoints or opaque payloads.

Retain Git/mock, Native/Node and HTTP-F1 streaming behavior. Do not merge all
ingress flows, rewrite authentication, or alter live binding/grant data.
Run synthetic tests, both full configurations and original explicit SkipLive.
Update checklist, STATUS, indexes, offline guide and one receipt at
docs/log/HTTP-F2-EXECUTION-RECEIPT.md. Report compatibility changes and limits.
Use English code/identifiers and Chinese explanations/authored comments.
No commit/push/deployment, real provider calls, credential/ACL/task/client-home
changes, reset, clean or stash of user work.
Resolve routine implementation issues autonomously; report material conflicts
with evidence and a recommendation while continuing independent tasks.
Return a concise Chinese handoff. F2 completion does not complete ARCH-D2/D3.
```

本批逐项运行证据、兼容改变和未验证项见 [HTTP-F2 执行回执](../../log/HTTP-F2-EXECUTION-RECEIPT.md)，不引用 F1 历史 PASS 充当本批结果。
