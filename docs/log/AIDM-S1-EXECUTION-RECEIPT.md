# AIDM-S1 投影交付执行回执

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

> 文件版号：v1 · 日期：2026-11-17 · 状态：P0–P4 共 18 项完成，CODE/SYNTHETIC；跨仓 S1 未退出 · 读者：维护者 / 消费方 / AI · 来源：[18 项计划](../design/engineering/CRED-AIDM-S1-PROJECTION-PLAN.md)、[现行契约](../design/access/CRED-FLEET-PUBLIC-CONTRACT.md)及本批实测；项目结论以 [STATUS](STATUS.md) 为准。

本批仅实现公开投影生产/校验、合成工件和离线兼容验证，不实现队列或更改 HTTP。人类回执仅此一份；[机器证据](AIDM-S1-VERIFICATION.json)区分静态观察、实际合成运行、live 未运行和来源认证未建立。跨仓 S1 整体未退出。

## 基线、版本对账与保全

工作目录为 D:\Projects\cred-ledger，开始时间 2026-11-17 21:24:32 Asia/Shanghai。Windows 10.0.19045、Node v24.16.0、PowerShell 5.1.19041.6456；账号 CredLedgerAI，Windows 管理员 token=False。工具写入/构建经 sandbox escalation 执行，不改变 ACL 或系统权限。离线消费者使用既有 Python 3.12.12，-B 禁止字节码，不安装依赖。

本批基线 commit 为 `18bbcb8b9ebb05b778080d8f0e93830aba52fbbc`，分支 `fix/round29-gateway-security-20261115`；**不是包含本批实现的交付 commit**。远端身份只读脱敏为 `http://192.0.2.14:3000/player/cred-ledger.git`；未联网检查可达性或发布状态。本批未 stage/commit/push/fetch/pull/merge/reset/clean/stash。build/aidm-s1-work 保存 449 份自有文件原字节/摘要、原注册及索引状态；没有读取根 .gitconfig 内容。根仍为 15 项，包括原本机 .gitconfig 和 build，未为预算删除材料。

| 对象 | 本次只读事实 |
|---|---|
| AIDM 工作区内 CredLedger 副本 | main / `37b06f375f1713899c61723b73a761945160e270`；三个旧脚本与白名单对应路径无本地修改 |
| 祖先关系 | 使用本地已有 Git 对象，37b06f3 是本仓 18bbcb8 的祖先，反向不是；没有 fetch/pull 或切换服务 |
| 三个脚本差异 | 原工作树相对 main 副本仅 BOM、迁移后的仓根定位、setup/checks/integration 路径差异；算法缺口相同，未复制另一工作副本覆盖 B2 |
| 白名单差异 | 原工作树多迁移版头，历史八字段仍相同；本批补 priority/error_code 成十字段 |
| CloudConnectivity | 实际 main / `eac6461d7ff2475d980f53642d40133dbe1e6613`，其候选 manifest 已为 cloudconnectivity-s1-candidate/v2；不是旧回执中的 23363feb；实际 projection.py SHA-256 为 `c1a2bc4bac08f0c1f95026cbf39e0da1fdc448f9a0a9b8e708aa7d6d2a6025c7` |
| AIDM | 实际 aidm-track2-w1-d2 / `fc39cc1cef69725bcd418acd3d3b7fdefd798b41`；仅检查 Core 契约源码，未运行其历史 152 项队列测试 |

冻结 v2 摘要为 `ba7ac6112c02df5752e89a6f14b88d86387579fdfbb001e11bdeeb40d52b9f49`，只读不改。两份协作请求、S1 证据矩阵、CloudConnectivity 回执/消费者/fixture 的实际摘要详见机器证据；“冻结依据”“本仓 v0 契约”“消费候选”分别记录。旧输出探针日志、main 对账差异存于 old-probes.json 和 observed-vs-baseline.patch。

## 旧行为实际探针与兼容改变

变更前原 PS 测试 exit=0；它不足以验证完整契约。本批先对旧脚本运行独立合成探针：

| 探针 | 变更前实际观察 |
|---|---|
| 生成损坏 IP 192.0.2.19 | exit=0，原样输出 |
| source 来源 | 输出合成目录 basename 哨兵 |
| 未知 schema、缺 name、数值 name、损坏 IP | 旧 verifier 均 exit=0 |
| 非法源行 | 生成器 exit=0，悄悄输出 devices=[] |

这些是已运行的调查证据，不是永久兼容期望。现行严格校验拒绝未知/缺/额外字段、错误类型、损坏地址、重复键/ID/rev 冲突、非法源及超限输入；source 改显式标签而非目录名。合法源 query/fragment 继续有损剥离，投影侧直接拒绝。正常 -Folder/-Out 和 demo 默认行为保留；错误不回显输入、不覆盖旧产物。

保留最大 rev、archived/delete 过滤；disabled 等其他 state 未重新定义。并非 revision/CAS/事件链校验或授权引擎；投影成员、空地址、设备标签均不证明准入或连通。

## 六项请求对照与交付工件

| 请求 | 本批证据 / 结果 |
|---|---|
| 1 仓/远端/分支/版本对账 | 上表及机器证据；基线 commit 与未提交文件 hash 分列，远端发布未验证 |
| 2 八→十字段 | [白名单](../design/access/CRED-EXFIL-WHITELIST.md)新增 priority/error_code；六态、35 值（34+NONE）、P 不持久化及四 program 引用冻结 v2，不复制第二份码表，不实现队列 |
| 3 生产物/版本/摘要/封装 | [候选包](../../tests/fixtures/fleet-public/README.md)、JSON Schema 和外层 manifest；概念 ai-identities 与封装 ai_identities 分开，冻结对象无新增字段 |
| 4 严格负例 | 共用 Node 模块、正式 PS 端到端、新增 CTest；字段/类型/完整 IP/URL/UTF-8/重复键/深度/大小/源选择/失败保全及诊断实跑 |
| 5 完整性/新鲜度 | 显式工件模式核对同一读取字节的摘要，再结构和显式策略/时间校验；缺输入不降级；结构模式明确不检查完整性/新鲜度 |
| 6 可复现/脱敏/适用测试 | 正式生产器两次字节一致、行序不影响选择时一致；PS 独立实跑，Node 正反例与离线消费复验；只用 synthetic，不交真实源/私有日志 |

包版本 `credledger-aidm-s1-candidate/v1`，schema `credledger/fleet-public/v0`；正式生成的 fleet.synthetic.json 为 **2134 bytes**，SHA-256：

```text
7dc6c7c370f60b5dcfd0ff95a5de3e824f869e38f8cf9f01016d99defd29e9fa
```

固定 source=credledger-synthetic-v1、generated_at=2026-11-17T00:00:00Z、now=2026-11-17T00:30:00Z；生产器两次输出与交付 fixture 逐字节一致。manifest 在投影之外，记录源/工件相对路径、字节数、SHA、冻结摘要及生产器摘要，不含自身哈希。源端哨兵、原 network/api.auth、目录 basename 不进入投影。规范字节为 UTF-8 无 BOM、LF、两空格与末尾一个 LF；PS 脚本保持 UTF-8 BOM/CRLF。

## 本轮离线消费者兼容矩阵

| 生产 / 消费组合 | 实际运行结果 |
|---|---|
| CloudConnectivity v2 合成投影 → 本仓校验 | exit=0；其 fixture SHA 为 496f71c6298aab75f007c344b78c0b296a85066c68570e509ee8e3c20b9108d1 |
| CloudConnectivity 合成源 → 本仓新生成器 | 生成与其候选三个集合按 ID 比较相同；只补本批最小空 ui-contract，不复制其生产源码 |
| 本仓新 fixture → 当前 CloudConnectivity 既有 CLI | worker ID exit=0；无地址 ID exit=1/address_unavailable；显示名代替 ID exit=1/unknown_device。-B、无网络/探测/外仓写入 |
| AIDM 当前 Core | 静态范围内只有队列 target set 引用检查，没有 v0 envelope/摘要/新鲜度加载入口；投影消费 not run，待 owner 实现；不代签接收 |

另有三项实际差异探针：小数秒 generated_at、带空格 source、策略增加 ftp（仍保留 https）均由 CloudConnectivity 当前 CLI 接受，本仓分别拒绝 invalid_timestamp/invalid_source/invalid_policy。保留本计划明确的秒级/公开标签/http(s) 子集，建议消费方确认契约后收窄策略；不暗改冻结对象、不宣称两个校验器接受的所有输入等价。这是兼容范围差异，不阻塞固定合法合成包交付。

## 命令与回归证据

命令逐条退出码和日志在 build/aidm-s1-work/commands.json；机器证据同时记录本批运行，历史 PASS 不算本批结果。以下为本批执行命令：

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File tests/integration/fleet_projection_tests.ps1
node tests/integration/fleet_public_contract_tests.mjs
cmake --preset vs2022-x64
ctest --preset debug -R '^fleet_(projection|public_contract)_tests$' --output-on-failure
cmake --build --preset debug --parallel
ctest --preset debug --output-on-failure
cmake --build --preset release --parallel
ctest --preset release --output-on-failure
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/acceptance.ps1 -BuildDir build/vs -SkipLive
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/verify-repo-no-live-creds.ps1
node scripts/dev/generate-guide.mjs
node scripts/checks/structure-check.mjs
node tests/integration/structure_checks_tests.mjs
node scripts/dev/generate-guide.mjs --check
git -c safe.directory=D:/Projects/cred-ledger diff --check
```

正式生产两次复现/工件模式的精确命令在[候选包 README](../../tests/fixtures/fleet-public/README.md)；外仓消费精确命令、版本和摘要见机器证据。正式 PS 端到端独立 exit=0；最终 Node 合约 310 用例、0 失败、212 次负例 CLI exit=1/固定诊断验证，junction 夹具无跳过。早期聚焦 CTest 2/2、9.66s；最终 Debug 33/33、38.62s，Release 33/33、35.61s，两配置构建 exit=0。原 31 项逐名保留，仅新增 fleet_public_contract_tests 和 fleet_projection_tests。

首次 Node 反例发现十六进制 IP host 会被 URL 解析器归一化，测试 exit=1；补原始 host 与规范 IP 检查后通过，未放宽预期。最初读取时尝试了不存在的 generate-fleet-projection.ps1 路径，随后依计划确认实际 project-fleet-public.ps1；未更改其他脚本。收尾审查进一步发现 JavaScript $ 锚点可在末尾换行前匹配，补 source/IP/时间/摘要/CIDR/契约文件名的绝对结尾检查与换行反例，随后重新生成 manifest，并重跑两配置及正式验收。修正前通过日志以 before-anchor-review 后缀保存，不代替最终结果。无冻结对象字段冲突，无服务切换。

最终官方验收为原版 acceptance.ps1 的显式 -SkipLive，exit=0，**14 PASS / 2 live SKIP**，内含当前 Debug CTest 33/33；不是诊断续跑。合成夹具 build/acceptance-20261117-215549，报告及详细 CTest 输出复制到本批 acceptance-report.txt / acceptance-last-test.log。两项 live SKIP 为 placement/ssh；原 audit symlink 子夹具仍因 Windows 权限不足 SKIP，33/33 不表示该子分支已验证。

| 最终检查 | 实际结果 |
|---|---|
| 配置、Debug/Release 构建、两配置完整 CTest | 全部 exit=0，各 33/33；实际逐条命令见机器证据 |
| 原版显式 SkipLive、仓库无 live 凭证检查 | 全部 exit=0；14 PASS / 2 live SKIP；未打印秘密 |
| 正式生产器两次复现、PS 工件模式 | exit=0，2134 字节及 SHA 相同 |
| 结构/链接、结构反例、离线漂移、diff 空白 | 全部 exit=0；根预算/未知项检查未缩小扫描范围 |
| 文件保全及工件清单 | 449 份基线无丢失；433 份字节不变、16 份本批允许文件改变、新增 16 份；根 15，HEAD/索引未变；manifest 摘要复核通过 |
| 外部来源最终核对 | 捕获的文档/源码/fixture 摘要与三个外仓 HEAD 未变；未写外仓 |

新增目录精确登记 tests/fixtures/fleet-public，本层 INDEX_3 和父层 INDEX_2 均已更新；唯一回执/机器记录在 docs/log 登记。完整测试前已生成离线页并检查结构；最终仅改文档/证据后重新生成离线页，补跑受影响结构/反例/漂移/保全，不重复无变化的产品回归。完整命令退出码保留中间失败；最终检查日志与相对路径摘要见机器记录。P0/P1 对应基线、冻结摘要和契约；P2 对应正式工件/manifest；P3 对应 PS/Node/离线消费者；P4 对应两配置、正式验收及保全。

## 未完成边界

签名与信任根**适用但未完成**：签谁的原始字节、谁是受信 signer、密钥来源/轮换/撤销、到期/回滚政策及消费者验证入口待决。自产摘要、白名单和年龄检查不能证明来源真实性；投影与 manifest 同时被替换、内容与时间一并伪造均无法据此发现。没有独立可信摘要渠道，也不拿 grant proof 当签名。

AIDM 消费适配、三仓 owner 接收/共同 fixture 锁定、生产安装收据/部署、S0 其他仓公开面/YAML 和完整跨仓 S1 退出均未完成。本批不证明跨文件原子快照、并发路径替换防御、断电耐久、设备所有权或网络连通；只验证合成文件与离线接口。未读真实凭证/配置/审计体，未改变服务、ACL、任务、client homes、installed helpers，未发送跨项目消息或写入 AIDM/CloudConnectivity。

## 后续授权推送准备

实施交付后，用户另行要求 push gitea。提交钩子将两个合成 URL userinfo 字面量拦为疑似凭证；改为通过 URL API 运行时构造相同类别的反例，保留拒绝期望、不跳过钩子。重新运行 Node 契约：310 项、212 次负例 CLI、0 失败，exit=0；产品实现和 fixture 未变。本节记录推送准备，实施阶段的未发布结论保留为当时事实；实际提交与远端确认见后续会话交回。
