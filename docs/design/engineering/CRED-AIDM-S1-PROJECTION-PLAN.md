# AIDM-S1：投影契约、合成工件与跨仓交付计划

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 文件版号：v1 · 状态：P0–P4 共 18 项完成，CODE/SYNTHETIC；跨仓 S1 未退出 · 日期：2026-11-17 · 读者：执行会话 / CredLedger owner / 协作方 · 来源：AIDM 第一、第二份协作回执及冻结 v2；本仓 [公开面白名单](../access/CRED-EXFIL-WHITELIST.md)、实际投影脚本；当前状态见 [STATUS](../../log/STATUS.md)。

目标：交付可复现的 CredLedger 投影生产与严格校验、共享合成候选包及准确的版本证据，让 AIDM/CloudConnectivity 能各自在自己的仓库复验。保持独立产品边界，不实现队列、调度、模型切换，也不等待 B2／D2 完成。

本批完成不等于跨仓 S1 退出。签名/信任根、消费方共同接收、真实服务及部署分别记录；不能用生成器字段白名单或自算摘要冒充来源认证。

## 1. 阅读路线与事实基线

先读 AGENTS、中文入口、源码地图和 STATUS，再读本文及下列范围。外仓路径仅作只读来源定位，不写入对方仓、不执行其启动或部署脚本。若路径失效，记录未取到的版本证据，继续本仓独立工作；不擅自用另一份冻结契约替换。

```text
D:\Projects\AIDM\design\collaboration\receipt-to-credledger-s1-2026-11-17.md
D:\Projects\AIDM\design\collaboration\receipt-02-project-goals-mvp-and-principles-2026-11-17.md
D:\Projects\AIDM\design\imported-workspace\00-汇总白名单与接口契约.md
D:\Projects\AIDM\design\collaboration\s1-evidence-2026-11-17.md
D:\Projects\AIDM\projects\CloudConnectivity\docs\collaboration\s1-receipt-2026-11-17.md
```

本仓重点文件：

- [project-fleet-public.ps1](../../../scripts/setup/project-fleet-public.ps1)：按白名单生成，当前 IP 仅匹配前缀，source 来自目录 basename；非法行会跳过、部分值会强制转字符串。
- [verify-fleet-public.ps1](../../../scripts/checks/verify-fleet-public.ps1)：当前扫描秘密值和已有属性白名单，缺少完整必填/类型/地址检查。
- [fleet_projection_tests.ps1](../../../tests/integration/fleet_projection_tests.ps1)：当前覆盖生成字段与秘密哨兵，不覆盖完整生产/消费契约。
- [CRED-EXFIL-WHITELIST.md](../access/CRED-EXFIL-WHITELIST.md)：当前队列建议仍是八字段，脚本路径为迁移前字面量；本次更新现行契约入口并保留旧版本来源。

设计时本仓 HEAD 为 `29b65b2fd005086e31a68d8ae6fbdc1532a48a7a`，分支 `fix/round29-gateway-security-20261115`，含大量既有未提交工作。AIDM 历史观察为 `main / 37b06f375f1713899c61723b73a761945160e270`。二者不能凭分支名推断新旧或包含关系；执行时重新读取。

## 2. 文件与职责

本批不增加根项，不创建发行仓。新文件只在真实需要处建立；下表是执行目标，不表示已经存在。

| 路径 | 职责 |
|---|---|
| `docs/design/access/CRED-FLEET-PUBLIC-CONTRACT.md` | 本仓现行 v0 生产契约、封装映射、失败/空值语义与候选消费策略；引用冻结来源版本和摘要 |
| `docs/design/access/CRED-EXFIL-WHITELIST.md` | 八字段修正为精确十字段，说明六态/35 值来源、对象字段不扩展及现行脚本路径；避免另复制完整码表形成第二真相源 |
| `scripts/setup/project-fleet-public.ps1` | 保留 CLI 入口，修正生成边界、来源标签和确定性输出；生产前自校验 |
| `scripts/checks/verify-fleet-public.ps1` | 保留入口及秘密哨兵扫描，调用同一结构验证实现；区分结构检查与带可信摘要/时间策略的工件检查 |
| `scripts/checks/fleet-public-contract.mjs` | 使用现有 Node 依赖提供有界严格 JSON、投影校验、规范输出和可选消费策略检查；无网络、无新 npm 包 |
| `tests/integration/fleet_projection_tests.ps1` | 合成端到端生成、失败不覆盖、秘密与诊断不回显、两次生成一致 |
| `tests/integration/fleet_public_contract_tests.mjs` | 新增快速正反例与摘要/时间边界测试；通过 CTest 注册一个测试，保留原名字 |
| `tests/fixtures/fleet-public/` | 合成源 JSONL、固定预期 fleet.synthetic.json、schema、测试策略、manifest、README 和实际深度 INDEX_3；生成物由正式生成器产生 |
| `docs/log/AIDM-S1-EXECUTION-RECEIPT.md` | 执行时创建唯一人类回执，含六项请求对照、来源差异、测试、兼容矩阵和未完成项 |
| `docs/log/AIDM-S1-VERIFICATION.json` | 执行时创建机器证据：相对路径、文件摘要、环境/命令/退出码与来源标识；不含秘密或私有配置原文 |

精确登记新增目录到结构注册表，父索引只列直接子项；不能通过宽泛豁免绕过检查。build/aidm-s1-work 保存基线、原始运行日志及本仓合成临时输出，不替代可交付的 fixture。

## 3. 版本对账和交付身份

1. 保存涉及文件的实际工作区版本、摘要和 Git 状态。原结构迁移、F1/F2、B2 文档或同期实现均为输入，不回退到 HEAD。
2. 只读核对本仓与 AIDM 工作区内 CredLedger 副本的仓根、分支、完整 commit、相关三个脚本及白名单差异；迁移后的路径按内容对应。使用已有 Git 对象判断祖先关系；对象缺失就记 unknown，不 fetch/pull/checkout/merge，不复制覆盖旧工作副本。
3. 读取远端身份时不输出嵌入式密码/token；回执使用脱敏 URL。必要时只对当前 git 命令设置 safe.directory，不改全局/本地配置，不打印根 .gitconfig。
4. 本批没有 commit/push 授权。交付准确写“基线 commit + 未提交文件摘要清单”；不得把基线 commit 写成包含新实现的交付 commit。远端可达/已发布状态未验证时写明，不能声称接收方 pull 即可取得。
5. 即使版本对账发现另一份已实现同项，也先核对接口与测试证据，再复用本仓必要改动；不要求重复开发，不切换正在运行的 4010 网关。

## 4. 冻结对象与 v0 封装

冻结 v2 是字段/命名来源，不修改外仓冻结文件。以下 v0 封装与增强校验是本仓生产契约；与消费方的组合在其复验前仍是候选兼容范围。

| 层 | 精确字段 |
|---|---|
| 顶层 | schema、generated_at、source、devices、ai_identities、services |
| devices 每项 | id、name、os、role、tailnet_ip、capabilities |
| ai_identities 每项 | id、models、capabilities、allowed_devices |
| services 每项 | id、name、kind、base_url |

`ai-identities` 是概念集合和源文件名，`ai_identities` 是现有 v0 封装键；不同时接受两种拼写，不新增 version/expiry/signature 到冻结对象。schema 精确为 `credledger/fleet-public/v0`。缺键和多键均拒绝；集合必须为数组，每项必须为非 null 对象，即使零项/单项也保持数组形状。

所有标量字段为字符串；数组字段 models/capabilities/allowed_devices 只含非空、非纯空白字符串。id 非空且不得有首尾空白，同集合唯一且大小写敏感；不把同名显示名、IP 或别名当作 ID。数组去重/排序在生成端明确执行，不为此新增对外对象字段。空数组允许，不表示已获授权。

name/os/role/kind 可为空字符串，保留现有元数据缺省兼容；tailnet_ip/base_url 空字符串表示没有可用地址，不是连通或准入成功。null、数值、布尔、对象不能强转成合法字符串。消费完整文档时不要求每个 allowed_devices ID 都存在于当前投影；设备准入由消费方结合实际目标另验，不扩大本批为授权引擎。

generated_at：输出并要求严格有效 UTC 秒 `YYYY-MM-DDTHH:mm:ssZ`，拒绝无时区、非法日期或宽松日期归一化。CloudConnectivity 候选还允许小数秒；本仓输出秒级是其可消费子集，不宣称所有消费者已互验。

source：改为显式公开标签 `-SourceId`，默认固定 `credledger`，不再推导任何目录名称。值为 1–64 个 ASCII 字母/数字/点/下划线/连字符，首字符为字母或数字，不接受路径分隔符、URL 或空白。文档标明其由操作者选择且不是身份凭证；任意标签都不能被扫描器证明无敏感语义，正式交付只用固定合成标签。

生成器保留既有 -Folder/-Out 参数和默认 demo 行为；新增 -SourceId 与用于重现的 -GeneratedAtUtc。省略时间时使用当前 UTC；显式时间只用于受控重现，不代表可信生产时间。普通默认生成输出仍可被仅结构模式验证。

队列模板更新为精确十字段：task_id、target_machine、status、lease_id、lease_expires_at、attempts、priority、error_code、created_at、updated_at。六态 queued/leased/running/done/failed/cancelled；35 值由 34 错误 + NONE 构成，P 类不持久化。CredLedger 仅更新模板和引用，不实现队列或将自己的 CLI 错误映射为队列码。四 program 命名和 devices.capabilities 标签 aidm.source.v1/aidm.worker.v1 用合成 fixture 表达，不推断实际机器已经具备能力。

## 5. 生产与校验行为

### 5.1 地址与 URL

- 非空 tailnet_ip 必须为规范四段十进制 IPv4，每段 0–255，无前导零（单独 0 除外）、空白、端口、CIDR、后缀或 IPv6；数值落在 100.64.0.0–100.127.255.255。不能只用前缀正则或接受 .NET 的缩写地址。
- 生成器忽略合法但不在 tailnet 范围的其他网络端点；没有合法 tailnet 地址则输出空字符串。对被选作 tailnet 候选但格式损坏的地址拒绝生成，不原样透传；其他类型 endpoint 不当作 IPv4 验证。按源 endpoint 原有顺序选择首个合法 tailnet 地址并记录此规则。
- 非空 base_url 必须为绝对 http/https URL、有合法 host/port；拒绝 userinfo、任何字面 query 分隔符（包括空 ?）、fragment、控制/空白字符和反斜杠。解析器不能先归一化后掩盖原始违规文本，非法端口、空 host、相对 URL 拒绝。
- 生产保留旧代码“从候选 URL 取无 query/fragment 的基址”的行为，明确为有损投影：含 userinfo 或其他非法结构的候选不选用；合法 query/fragment 被剥离，只保留原有 path 语义。公开投影验证器对已生成物上的任何 query/fragment 直接拒绝，不静默修复。
- 无可公开 URL 则输出空字符串，不把源错误 URL 或其中认证信息放进诊断。非空结果必须通过同一严格校验。

以上额外 URL 限制与 CloudConnectivity 已有候选对齐；属于公开投影契约，不改变 Native/Broker/Node 的上游 HTTP URL 规则。

### 5.2 JSON、来源读取与输出

Node 模块先对原始字节实施有界读取、严格 UTF-8 和 JSON 校验，再检查结构。JSON 重复键在任意层拒绝，包括转义后同名；不得依赖 JSON.parse/ConvertFrom-Json 丢弃前值后再查。可用小范围词法扫描维护对象键集合，并让 JSON.parse 验证完整语法；测试覆盖转义、数组嵌套和重复键，不自研通用 JSON 框架。文档深度上限 64，默认大小上限 1 MiB；两者是本仓工具资源上限，不修改冻结字段。消费模式按显式策略可进一步收窄大小。

只对三个投影源及 ui-contract.jsonl 做本批必要处理，不重写 CredLedger 的通用 ledger 解释器。非空源行非法 JSON/重复键、缺 id、非法 rev 或投影所需字段类型错误，拒绝整个生成；不再悄悄跳过后生成看似完整的文件。三个源文件缺失与合法空文件区分，缺失拒绝；完整空文件允许空集合。

保留现有按最大 rev 取行、archived/delete 不输出的选择规则；相同 id/rev 但不同内容拒绝，完全相同行可合并。rev 为非负整数，缺省沿用旧 0；不能强制把小数、负数或字符串当作版本。未提供的可选源数组映射为空数组、可选展示字段映射空字符串；显式 null 或错误类型拒绝。源字段的其他非投影内容不输出，不因合法额外私有字段而拒绝源行。

不顺便裁决 disabled 等其他 state 的跨仓准入含义；投影成员资格不是可执行权限，回执明确保留的过滤行为。不是 revision/CAS/事件链验证器，不宣称验证了源真实性或取得了跨文件一致快照。

生成集合按 id 的 ordinal 顺序排序；字符串数组去重后 ordinal 排序；固定字段次序、UTF-8 无 BOM、LF、两空格缩进和末尾一个 LF。PS5.1 的单项展开与文化排序不能影响规范字节。规范输出由同一 Node 模块完成，不依赖不同 PowerShell 版本的 JSON 排版。固定合成输入、SourceId 和 GeneratedAtUtc 连续生成两次必须逐字节相同。

先在内存/本批临时输出生成并验证成功，才替换显式 Out。失败不能覆盖既有有效输出或留下“成功”的新 manifest；拒绝输出路径与任何源文件重合。临时写入与最终替换保证正常进程失败不发布半文件；不得宣称已证明断电耐久或文件系统事务。所有路径操作使用 LiteralPath，拒绝本批输出涉及的 symlink/reparse 重定向；不改真实 ACL。

### 5.3 两种验证结果明确区分

保留 PS 校验入口的源秘密哨兵扫描，并调用同一结构模块；修复源行/契约解析失败时静默跳过的行为。扫描结果只证明所扫描的秘密表示未出现，不证明所有编码、未知秘密或任意自由文本都安全。

- **结构模式**：完整 JSON/字段/类型/IP/URL 检查 + 适用秘密哨兵检查；固定输出标明结构/脱敏扫描通过，完整性与新鲜度未检查。
- **工件模式**：调用者显式提供 ExpectedSha256、PolicyFile 和当前时间（默认真实 UTC，NowUtc 只用于合成重现）。摘要与解析使用同一次读取的原始字节；先限制大小、核对摘要，再解析及检查时间/结构。缺任一必需策略输入、摘要错误、过期或未来偏移越界均拒绝。

建议 PS 参数使用 `-ArtifactCheck -ExpectedSha256 ... -PolicyFile ... [-NowUtc ...]`；不让缺摘要静默降级为结构 PASS。两个模式成功 exit=0、失败 exit=1，并输出固定模式及检查结果。原始输入、文件内容、secret、URL/query、用户路径、JSON 键值和堆栈不进入失败诊断；可输出固定 code/集合名/受控用例 ID。日志需要路径时仅证据层记录允许的仓内相对路径。

## 6. 摘要、新鲜度与候选交付包

采用与 CloudConnectivity 候选相同的策略键：tailnet_ipv4_cidr、service_url_schemes、max_age_seconds、max_future_skew_seconds、max_document_bytes。精确字段和类型检查；整数非负，bytes > 0；CIDR 只能在 100.64/10 内收窄，scheme 只能为 http/https 的非空子集，不能扩大冻结约束。

测试策略使用固定 now 和固定 generated_at，例：最大年龄 3600 秒、未来偏移 0、最大字节 262144；这是 synthetic policy，不作生产默认。定义边界：age > max_age 拒绝，age == max_age 可接受；generated_at-now > future_skew 拒绝。非法策略、未知键、时区缺失和非法日期拒绝，不从投影自身接受阈值。

交付目录包含：

| 工件 | 最少内容 |
|---|---|
| 合成源 | 完整最小 ui-contract 与三集合 JSONL，虚构秘密哨兵只留源侧；覆盖 source/worker 标签、四 program 派生和无地址项 |
| fleet.synthetic.json | 正式生产器生成的固定字节，只有六个顶层键与冻结对象字段 |
| fleet-public-v0.schema.json | 版本化 JSON Schema（声明方言），required/additionalProperties/类型与数组形状；IP、URL、唯一 ID 等补充语义由同模块验证，不能声称 schema 单独涵盖全部规则 |
| policy.synthetic.json | 上述显式消费策略，与固定 now 的使用说明 |
| manifest.json | package_version=`credledger-aidm-s1-candidate/v1`、生产 schema、固定生成参数、工件相对路径/字节数/SHA-256、冻结依据摘要；不含绝对路径/远端凭证/自身哈希 |
| README.md | 两次复现命令、消费者输入、预期正反例、兼容差异和信任缺口；解释 manifest 在投影外，不增加冻结对象字段 |

manifest 是本仓候选外层工件格式，消费方尚未承诺直接解析它。交回时可由人/受信发布流程从 manifest 提取预期摘要并按既有消费 CLI 传入。**投影与 manifest 同时被替换时，自算摘要无法发现来源伪造。** 可信摘要需要独立受信交付渠道；本批本地生成并不建立该渠道。

数字签名、信任根分发、密钥轮换、撤销/回滚防护以及生产安装收据本批不实现。在回执写“适用但未完成”，提供后续待决问题：签谁的原始字节、受信 signer、密钥来源、过期/回滚政策、消费者验证入口。不能写“不适用”或假造签名成功测试；也不把现有 grant proof 当作投影签名。

同样，generated_at 加年龄检查不能阻止可信时间/内容被一并伪造，不能证明源文件快照一致。输出仅供离线协作复验，不自动供运行网关或任务准入使用。

## 7. 反例与兼容验证

每个负例从独立有效基线只破坏一个性质，断言固定 code、非零退出码及零敏感值回显，避免被另一个错误遮住。工件内容变异的结构测试要更新其合成预期摘要，专门测试摘要失败时才保留旧摘要。

| 类别 | 最少覆盖 |
|---|---|
| JSON/形状 | 根数组/null、重复键（含转义/嵌套）、非法 UTF-8、超深/超大；缺每个必填字段、额外字段、两种 identity 键同时出现、未知 schema |
| 类型 | null/数值/布尔/对象替代字符串；数组换标量、数组含 null/对象、空集合及单项数组；重复 ID、空 ID、首尾空白 |
| 地址 | 100.64.0.0 和 100.127.255.255 允许；100.63.255.255/100.128.0.0、100.64.999.1、缺段、额外段、前导零、空白、端口、IPv6 拒绝；空字符串不等于可连接 |
| URL | 合法 http/https 与空字符串；userinfo、非空/空 query、fragment、反斜杠、控制字符、非法端口/host/相对地址；分别验证源侧剥离和投影侧拒绝 |
| 生成来源 | 目录 basename 哨兵不进入 source；字段秘密/原始 network/api.auth 不进入投影；非法源/缺文件/冲突 rev 导致失败且旧输出不变；与源路径相同拒绝 |
| 可复现 | 固定参数两次原始字节与 SHA 相同；源行顺序变化在不改变选中修订/endpoint 顺序时结果一致；输出更换目录不影响 source |
| 摘要/时间 | 缺/非法/错误摘要、单字节篡改；年龄/未来偏移相等与越界；invalid policy；结构模式不能报告 artifact PASS |
| 协作 | 对 CloudConnectivity 候选 fleet.synthetic.json 做本仓兼容检查；对本仓新生成物调用可用的既有离线消费者入口；AIDM 没有对应消费入口则记待实现，不拿 152 项队列测试代替 |

外仓复验只调用确认无网络/写入副作用的离线消费 API，禁用字节码/缓存，输入与日志放本仓 build；解释器或入口缺失就记录 not run，不安装新依赖、不修改对方代码。消费者候选限制有差异时列出具体输入、结果与推荐处理，不暗改冻结约束。实际消费者 commit+源码摘要必记；对方回执中的历史 20/152 PASS 不作本轮运行结果。

## 8. 执行清单：P0–P4，共 18 项

**P0 — 来源、基线与契约**

- [x] P0.1 保存实际工作区基线和相关文件摘要，核对两个 CredLedger 副本的分支/commit/相关差异，保护未提交工作和服务。
- [x] P0.2 记录 AIDM 冻结 v2、请求回执及 CloudConnectivity 候选的内容摘要和适用版本；将“已确认冻结”“本仓方案”“消费者候选”分开。
- [x] P0.3 在原脚本上运行合成基线并记录 schema/IP/类型缺口的最小探针；失败是调查证据，不保留“漏洞必须通过”的长期断言。

**P1 — 文档与可验证契约**

- [x] P1.1 更新白名单八→十字段及真实脚本路径；标明六态、35 值和命名来源，不实现队列。
- [x] P1.2 编写现行投影契约与 JSON Schema，落实封装/空值/SourceId/时间/重复键/IP/URL/源选择规则及本批兼容变化。
- [x] P1.3 建立最小共享合成源与测试策略，登记 fixture 目录/索引；先核对 CloudConnectivity 候选，复用其合理输入，不复制另一套生产源码。

**P2 — 生产、验证与规范输出**

- [x] P2.1 实现共用 Node 合约模块、严格 JSON 和有界校验；PS 入口检查 Node 可用，缺失固定失败，不能跳过验证继续写产物。
- [x] P2.2 修正生成器的源读取、IPv4、公开 SourceId、确定性排序/时间/字节与失败不覆盖行为；保留原 -Folder/-Out 调用方式。
- [x] P2.3 接入 verifier 两种模式与固定诊断；保留适用秘密扫描，加入摘要/显式策略/新鲜度；签名不伪装已实现。
- [x] P2.4 用正式生成器产生版本化 fixture 和外层 manifest，验证两次 byte-for-byte 相同，记录实际 SHA-256，不填写占位摘要。

**P3 — 测试与跨仓兼容证据**

- [x] P3.1 扩充 PS 生成端到端测试及 Node 契约正反例，注册新增 CTest；原测试名保留，确保 PS 测试有显式独立运行证据。
- [x] P3.2 运行第 7 节矩阵，失败和秘密不回显分别验证；记录实际断言、退出码与适用权限边界。
- [x] P3.3 执行可用离线消费者兼容复验，逐版本记录通过/拒绝/未运行；外仓不改动，三仓接收状态不得代签。
- [x] P3.4 完成回执六项请求对照、未完成签名/信任/部署清单、源码/工件摘要及可重现命令；区分本地候选和远端发布状态。

**P4 — 仓内回归与交回**

- [x] P4.1 更新 STATUS、实际层级索引、结构注册及本计划清单，生成离线页；回执在 docs/log 登记一次，不复制多套当前状态。
- [x] P4.2 按 AGENTS 完成 Debug/Release 构建与完整 CTest、原版 SkipLive、仓库无 live 凭证检查；按实际基线计数，B2 若同期新增测试不能硬编码总数。
- [x] P4.3 跑结构/链接/反例/漂移与 diff 检查，核对相关文件未丢失、根少于 16；不删除本机材料满足计数。
- [x] P4.4 交回中文摘要、唯一回执、机器证据和 fixture 路径/版本/SHA；列明未提交未发布、等待接收方复验及签名缺口，不发送跨仓消息或写入对方仓。

## 9. 执行与交接要求

聚焦验证先执行：

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tests/integration/fleet_projection_tests.ps1
node tests/integration/fleet_public_contract_tests.mjs
```

完整检查沿 AGENTS 的两配置构建/CTest、显式 `-BuildDir build/vs -SkipLive`、无 live 凭证检查及结构/离线页命令。新文档先生成离线页，再跑最终含结构检查的 CTest。PS5.1 继续使用仓内已规定的 UTF-8 BOM/CRLF；新中文注释不引入编码回归。

回执包含：工作目录、OS/Node/PowerShell/可选 Python 版本、执行账号/权限、Asia/Shanghai 开始时间、命令/退出码、证据相对路径、基线与未提交文件摘要、公开远端身份与发布是否验证。私有日志不打包，只交合成证据。

工件与三仓兼容表至少列：CredLedger 实际基线+工作区摘要、AIDM 实际消费入口版本或未实现、CloudConnectivity 实际消费者版本、fixture/package/schema 版本、生产/消费各自结果。静态审阅、合成运行、真实环境、来源认证四类证据不得合并为一个 PASS。

例行实现细节自主处理；不增加批准流程。若冻结契约无法满足实际需求，保留冻结原文并在回执列最小 challenge、影响和建议，继续不依赖该冲突的事项。本批无 commit/push/merge/deploy 权限，不读真实凭证夹、配置或私有审计，不调用 provider、切换服务或修改 ACL/计划任务/client home。

与 B2／D2：本批优先交付协作所需投影；B2 计划不撤销。若 B2 正在执行，先协调同一会话或顺序处理 CMake/STATUS/索引/离线页，不能用旧副本覆盖对方变更。本批不修改 HTTP 产品实现。

## 10. 给 GPT-6.1-sol 的英文启动指令

```text
Work in D:\Projects\cred-ledger.
You are the implementation session for AIDM-S1 projection delivery.
Read AGENTS.md, docs/README.zh-CN.md, src/INDEX_1.md and docs/log/STATUS.md,
then docs/design/engineering/CRED-AIDM-S1-PROJECTION-PLAN.md.

Execute P0-P4 (18 tasks). Reconcile the observed main copy and this dirty fix
working tree using read-only evidence; preserve all existing changes and services.
Deliver the 8-to-10 field documentation correction, strict v0 projection
generation/validation, deterministic synthetic fixtures, external manifest,
digest/freshness checks, negative tests and scoped consumer compatibility evidence.
Keep the frozen object fields unchanged. Distinguish concept ai-identities
from envelope ai_identities. Do not implement the queue or change HTTP flows.
Retain the PowerShell entry points and use the existing Node prerequisite.
Do not treat field allowlists or self-computed hashes as signatures or authenticity.
Record signing/trust roots, consumer acceptance and deployment as unfinished.

Follow the exact input, URL/IP, empty-value, failure and reproducibility rules
in the plan. Capture pre-change behavior, then verify positive and negative cases.
Run scoped tests and required Debug/Release, official -SkipLive and repository
checks. Do not substitute historical PASS or another project's test totals.

Create docs/log/AIDM-S1-EXECUTION-RECEIPT.md and
docs/log/AIDM-S1-VERIFICATION.json; update STATUS, checklists, indexes and the
offline guide. Report baseline commit separately from uncommitted file hashes.
Return actual fixture version/SHA-256, compatibility results and remaining gaps.

Do not commit, push, merge, deploy, fetch/pull, change services or write into
AIDM/CloudConnectivity. Use only synthetic inputs and read-only external sources.
Do not read live credentials/configs/audit bodies or change ACLs/tasks/client homes.
Do not send cross-project messages. Use Chinese explanations/comments and English
identifiers/execution instructions. Resolve routine details autonomously;
report material frozen-contract conflicts with evidence and continue independent work.
```

本批执行证据见[唯一回执](../../log/AIDM-S1-EXECUTION-RECEIPT.md)及[机器记录](../../log/AIDM-S1-VERIFICATION.json)；各项以实际命令/版本/工件摘要核对，不以消费方历史测试总数代替。

最终证据：正式 PS 独立运行 exit=0；Node 310 项（212 次负例 CLI）通过；Debug/Release 各 33/33，保留原 31 名；原版 SkipLive 14 PASS / 2 live SKIP；结构/反例/漂移/保全通过。签名/信任、AIDM 消费适配、三仓共同接收及部署仍未完成，不计作本清单的已实现内容。
