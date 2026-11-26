# Fleet public v0 生产与验证契约

> 文件版号：v1 · 状态：AIDM-S1 本仓候选实现；消费方共同接收未完成 · 读者：维护者 / 消费方 / AI · 来源：[S1 计划](../engineering/CRED-AIDM-S1-PROJECTION-PLAN.md)、[白名单](CRED-EXFIL-WHITELIST.md)、AIDM 冻结 v2 §1.1–1.7 和 CloudConnectivity 消费候选；当前状态见 [STATUS](../../log/STATUS.md)。

冻结来源为 AIDM design/imported-workspace/00-汇总白名单与接口契约.md，SHA-256 `ba7ac6112c02df5752e89a6f14b88d86387579fdfbb001e11bdeeb40d52b9f49`。冻结对象字段保持原样；下述封装及增强校验是本仓 v0 生产契约，不代替跨仓冻结裁决。具体来源版本、源码摘要及本次兼容结果见[机器证据](../../log/AIDM-S1-VERIFICATION.json)和[唯一回执](../../log/AIDM-S1-EXECUTION-RECEIPT.md)。

## 封装与类型

| 层 | 精确字段 |
|---|---|
| 顶层 | schema、generated_at、source、devices、ai_identities、services |
| devices 每项 | id、name、os、role、tailnet_ip、capabilities |
| ai_identities 每项 | id、models、capabilities、allowed_devices |
| services 每项 | id、name、kind、base_url |

schema 固定为 `credledger/fleet-public/v0`。概念/源文件 `ai-identities` 映射为封装 `ai_identities`，不能同时出现两种键。缺键/多键均拒绝，集合始终为数组、成员为非 null 对象。所有标量为字符串；models/capabilities/allowed_devices 为仅含非空、非纯空白字符串的数组。数组可空；不要求 allowed_devices 的每个引用都在投影中。

id 非空、无首尾空白，同集合大小写敏感唯一。name/os/role/kind 可为空；tailnet_ip/base_url 空字符串表示没有可用地址，不能证明可连接或准入。generated_at 严格为有效 UTC 秒 `YYYY-MM-DDTHH:mm:ssZ`，拒绝非法日期归一化。source 为操作者公开标签：1–64 个 ASCII 字母/数字/点/下划线/连字符，首位字母或数字。默认 credledger，不读取源目录名；标签本身不是身份凭证，也无法自动判断任意标签是否语义敏感。

[JSON Schema](../../../tests/fixtures/fleet-public/fleet-public-v0.schema.json) 声明 draft 2020-12，覆盖必填、额外字段、类型和数组形状。有效日期、重复 JSON 键、唯一 ID、完整 IP/URL、策略和秘密扫描由[共用模块](../../../scripts/checks/fleet-public-contract.mjs)补充；不声称 Schema 单独覆盖所有语义。

## 源读取与确定性生成

保留 PowerShell `-Folder/-Out` 及 demo 默认输入；新增 `-SourceId` 和 `-GeneratedAtUtc`。Node 是既有依赖，缺失时 exit=1、固定 node_unavailable，不能继续写产物。

必须存在 devices.jsonl、ai-identities.jsonl、services.jsonl 及 ui-contract.jsonl；合法空文件可生成空集合。每个文件默认上限 1 MiB，严格 UTF-8；非空行非法 JSON、任意层重复键（含转义同名）、深度超过 64、缺 id、非法 rev、投影所需字段错误类型均整体失败。缺省 rev=0，显式 rev 必须为非负安全整数；同 id/rev 不同内容拒绝，语义相同且键序不同可合并。按最大 rev 选择，archived 或 op=delete 不输出；disabled 等其他 state 保留旧过滤语义，不等于授予权限。

可选展示字段缺失映射空串，可选数组缺失映射空数组；显式 null/错误类型不强转。models 来自 model 和 models_by_device 的值；空缺值不生成 model 项。network/endpoints、服务候选 url 类型也严格检查。合法非投影私有字段不输出，不重写通用 ledger/revision/CAS 解释器。

设备依 endpoint 原顺序选择首个合法 tailnet IPv4：仅 address（或未标 kind）的 IPv4/未标 family 地址；domain/service/IPv6 等其他类型不作 IPv4 验证。scope=tailnet 或 100.64–127 前缀的候选若完整格式损坏则失败，合法范围外地址忽略，无可用项输出空串。规范 IPv4 要求四段十进制、0–255、无前导零/空白/端口/CIDR/后缀，仅允许 100.64.0.0–100.127.255.255。

服务依源 url、kind=url endpoint 的顺序选择首个可公开候选；仅绝对 http/https、合法 host 与 1–65535 端口，拒绝 userinfo、空 host、反斜杠、控制/空白、缩写或十六进制 IP 等被解析器掩盖的非法 host。源侧合法 query/fragment 被剥离，保留原 path 文本并沿用旧尾部斜杠移除行为，是有损投影；非法候选跳过，无可用项输出空串。投影验证器对任何字面 ?/#（包括空 query）直接拒绝，不静默修复。不改变 HTTP 产品 URL 规则。

集合按 id ordinal 排序；字符串数组去重后 ordinal 排序；字段次序固定，UTF-8 无 BOM、LF、两空格缩进、末尾一个 LF。固定源/SourceId/GeneratedAtUtc 重复运行逐字节相同，行顺序变化不改变所选修订/endpoint 顺序时结果相同。省略时间用当前 UTC；显式时间仅受控重现，不代表可信生产时间。

生成和自校验全部成功后才以同目录临时文件替换 Out；失败不覆盖旧有效输出，不生成成功 manifest。拒绝 Out 等于源文件（含同 inode 硬链接），拒绝路径现存 symlink/junction/reparse 重定向，不修改 ACL。只保证正常进程失败不发布半文件，不声称断电耐久、跨文件一致快照或抵御并发路径替换。

## 两种验证模式

ui-contract 指定的 secret_fields 扫描继续保留；契约/被扫描文件非法 JSON、重复键、错误字段类型或缺失均拒绝，文件名限定本目录 JSONL，不能遍历目录。扫描覆盖所读取字符串的原始及 JSON 转义表示（长度至少 4）；不证明任意编码、未知秘密或所有自由文本都安全。只在合成目录执行本批测试。

| 模式 | 输入与结论 |
|---|---|
| 结构 | 字节/JSON/字段/类型/ID/IP/URL 和适用秘密扫描；固定输出 integrity=not_checked、freshness=not_checked |
| 工件 | 显式 -ArtifactCheck、-ExpectedSha256、-PolicyFile；可选 -NowUtc 作合成重现，默认当前真实 UTC。缺策略或摘要不降级为结构 PASS |

工件模式先有界读取、对同一原字节核对摘要，再解析/验证结构与时间；上限取本仓 1 MiB 与策略大小之较小者。PolicyFile 精确包含 tailnet_ipv4_cidr、service_url_schemes、max_age_seconds、max_future_skew_seconds、max_document_bytes。CIDR 只能在 100.64/10 内收窄且为规范网络，schemes 仅 http/https 非空子集；阈值为非负安全整数，bytes>0。策略不可从投影自身取得。

age>max_age_seconds 拒绝，等于允许；generated_at-now>max_future_skew_seconds 拒绝，等于允许。无时区或非法日期拒绝。两个模式成功 exit=0，失败 exit=1，输出仅固定 code/模式/检查状态，不回显原文、键值、URL/query、路径或堆栈。固定 code 属本地工具诊断，不是队列 error_code。

## 工件与信任边界

[合成候选包](../../../tests/fixtures/fleet-public/README.md)包括源、规范投影、schema、策略、四 program 派生示例及外层 manifest。manifest 不在冻结对象内，无自身哈希；它记录 package_version、参数、文件相对路径/大小/SHA-256、冻结摘要和生产器摘要。消费方未承诺直接解析 manifest，应由人或受信流程提供预期摘要和策略。

SHA-256 检查内容完整性，年龄检查时间一致性；投影和 manifest 同时被替换可伪造自算摘要，generated_at 与可信时钟也可能被伪造。本批没有建立独立可信交付渠道。签名、信任根、密钥来源/轮换/撤销、回滚防护、安装收据均适用但未完成；后续需确定签谁的原始字节、受信 signer、消费者验证入口及到期/回滚政策，不能把 grant proof 当投影签名。

本批工件仅离线协作复验；不接入网关/队列、任务准入或连通探测。CloudConnectivity 接受本仓秒级时间，但其候选允许小数秒，本仓会拒绝；本仓 source 标签、URL host 和 schemes 限制也更窄。双向合成兼容不等于全输入等价、生产服务集成或三仓共同接收，AIDM 缺加载入口则明确未运行。
