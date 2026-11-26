# Fleet public 合成候选包

版本为 `credledger-aidm-s1-candidate/v1`，wire schema 为 `credledger/fleet-public/v0`。全部为虚构数据，不用于真实认证或连接。对象冻结依据和实现规则见[现行契约](../../../docs/design/access/CRED-FLEET-PUBLIC-CONTRACT.md)，版本与本次运行结论见[回执](../../../docs/log/AIDM-S1-EXECUTION-RECEIPT.md)。本包在 CredLedger 工作树中，未提交、发布或获三仓共同接收。

源 JSONL 的秘密哨兵只在源侧；fleet.synthetic.json 不包含它们或原始 network/api.auth。设备含 source/worker 标签和无地址项；naming.synthetic.json 用四个 program 表达冻结派生规则，其固定 home 示例不参与投影。ai-identities 是概念/文件名，ai_identities 是封装键。

从仓根连续执行两次正式生产器，输出到本仓 build；固定参数及相同源应给出与本目录 fleet.synthetic.json 完全相同的字节：

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/setup/project-fleet-public.ps1 -Folder tests/fixtures/fleet-public -Out build/aidm-s1-work/reproduce-1.json -SourceId credledger-synthetic-v1 -GeneratedAtUtc 2026-11-17T00:00:00Z
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/setup/project-fleet-public.ps1 -Folder tests/fixtures/fleet-public -Out build/aidm-s1-work/reproduce-2.json -SourceId credledger-synthetic-v1 -GeneratedAtUtc 2026-11-17T00:00:00Z
Get-FileHash -LiteralPath build/aidm-s1-work/reproduce-1.json,build/aidm-s1-work/reproduce-2.json -Algorithm SHA256
```

预期 SHA-256 为 `7dc6c7c370f60b5dcfd0ff95a5de3e824f869e38f8cf9f01016d99defd29e9fa`。固定测试 now 为 2026-11-17T00:30:00Z；policy.synthetic.json 的 3600 秒年龄/0 秒未来偏移/262144 字节仅合成策略，不作生产默认。

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/verify-fleet-public.ps1 -Folder tests/fixtures/fleet-public -PublicFile tests/fixtures/fleet-public/fleet.synthetic.json
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/verify-fleet-public.ps1 -Folder tests/fixtures/fleet-public -PublicFile tests/fixtures/fleet-public/fleet.synthetic.json -ArtifactCheck -ExpectedSha256 7dc6c7c370f60b5dcfd0ff95a5de3e824f869e38f8cf9f01016d99defd29e9fa -PolicyFile tests/fixtures/fleet-public/policy.synthetic.json -NowUtc 2026-11-17T00:30:00Z
powershell -NoProfile -ExecutionPolicy Bypass -File tests/integration/fleet_projection_tests.ps1
node tests/integration/fleet_public_contract_tests.mjs
```

正例：空集合/单项数组、规范 tailnet 两端点、合法空地址、严格字段和显式摘要/时间。反例：缺/额外字段、错误类型、重复键/ID、非法 UTF-8/深度/大小、非完整 IP、URL 认证/query/fragment、错误摘要和过期。独立有效基线每次只破坏一个性质；结构变异时更新合成预期摘要，专门摘要测试才保留旧摘要。失败 exit=1、固定 code，无输入或秘密回显；源失败还核对旧输出不变。

JSON Schema 使用 draft 2020-12，不能单独证明重复键、有效日期、唯一 ID、IP/URL 与完整性/新鲜度。manifest.json 是外层候选工件，不向投影对象增加字段，也不是签名。自产摘要无法识别投影与 manifest 同时伪造；独立可信摘要渠道、签名/信任根/回滚防护、消费者接受、部署及安装收据都未完成。

CloudConnectivity 候选秒级时间和本包可兼容，空地址设备应拒绝解析为可用目标，显示名不能替代 ID。它允许小数秒等更宽输入，本仓工具会拒绝；局部合成通过不代表全输入等价。AIDM 的队列目标集合检查不是 v0 文件加载/摘要校验，待消费方补入口复验。任何测试均不发网络请求、不证明设备连通或任务授权。
