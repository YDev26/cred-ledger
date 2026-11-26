# ROUND-09～12 状态汇总（Hermes → CC）

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

> 更新：2026-11-14 ｜ 读者：维护者、CC、Hermes
> 来源（仓库外的 Hermes briefs）：
> - `D:\Projects\_briefs\凭证管理器\ROUND-09-回执-缺口清单-给CC.md`
> - `D:\Projects\_briefs\凭证管理器\ROUND-10-回执-AI密钥补录-给CC.md`
> - `D:\Projects\_briefs\凭证管理器\ROUND-11-回执-极光补录与placement放权-给CC.md`
> - `D:\Projects\_briefs\凭证管理器\ROUND-12-回执-三endpoint定案-给CC.md`
> 相关：[ROUND-13 执行记录](CRED-ROUND-13-2026-11-14.md) · [Hermes 回执](CRED-HERMES-RECEIPT-2026-11-14.md) · [当前交接](CRED-HANDOFF-2026-11-14.md) · [数据模型](../../design/data/CRED-DATA-MODEL-v3.md)

## 1. 一句话

ROUND-09 的 CC 侧验收/文档缺口已收口；ROUND-10/11/12 的 upsert、placement 放权、三 endpoint 定案已记录。维护者 已在 ROUND-13 对备份、归档、Tavily、push 等作出决定；剩余的是暂缓项和 Hermes 侧实测项，不需要 CC 再猜数据。执行记录见 [ROUND-13](CRED-ROUND-13-2026-11-14.md)。

## 2. 已关闭 / 已记录

| 项 | 来源 | 状态 |
| --- | --- | --- |
| `acceptance.ps1` 捕获 `cred list --json` 中文时 `items=0` | ROUND-09 C1 | **已修**：脚本设置 `[Console]::OutputEncoding = UTF8` |
| 二进制不含 upsert 命令、文档先有 | ROUND-10 §1 | **已加自检**：`acceptance.ps1` 检查 `credential-upsert` / `service-upsert` / `placement-upsert`，缺失直接 FAIL |
| `placements.jsonl` 无 v3 写入工具 | ROUND-10 §4 / ROUND-11 §5 | **已实现** `cred placement-upsert`；维护者 已放权；默认 dry-run、默认 skip existing |
| 回执 §1 仍禁止 placement、§12 已允许 | ROUND-11 | **已对齐**：§1 允许 placement 并写约束；§12 标记 CC 已记入 |
| `glm-host-a` 命名 | ROUND-11 §5 | **接受现状**：不改 ID；文档注明 host-a + host-b 共用 |
| `svc-zai` 是否单独建 | ROUND-11/12 | **不单独建**：`svc-zhipu-glm` rev3 已含 `open.bigmodel.cn/api/paas/v4` + `api.z.ai/api/paas/v4` |
| `svc-dashscope` / `svc-siliconflow` / `svc-tavily` endpoint | ROUND-12 | **已定案**（Hermes 真/假 key 对照，rev=2）；CC 不再猜 |
| identity/service/app 引用校验、meta 重复 warning | ROUND-09 C2/C3 | `folder-check` 已有；本轮不重复实现 |
| `models_by_device` | ROUND-09 C6 | 数据已有；强制校验留后续 |
| GUI 启动偶发 FAIL | ROUND-09 C5 | acceptance 已有 3 次重试；本轮保留 |
| 18/18 测试、placement 测试 | 本轮 | `cred_placement_write_tests` 已加入 |

## 3. CC 本轮实际改动

- `scripts/acceptance.ps1`：
  - UTF-8 输出编码；
  - `tools write` 二进制/文档同步自检；
- `docs/CRED-HERMES-RECEIPT-2026-11-14.md`：§1/§12 对齐，补 `placement-upsert`；
- `docs/CRED-HERMES-MANUAL.md`、`CRED-ADMIN-MANUAL.md`、`CRED-DEV-MANUAL.md`、`CRED-DATA-MODEL-v3.md`、`CRED-PLACEMENTS-AUDIT.md`、`CRED-HANDOFF`：同步 placement 授权/命令/计数；
- ROUND-09～12 收口时未写 live credentials/services/placements、未改 ACL、未 push；ROUND-13 另行更新了 `svc-tavily` 元数据、完成天选备份并 push。

## 4. 待决项与 ROUND-13 结果

| # | 事项 | 来源 | 状态 / 结果 |
| --- | --- | --- | --- |
| 1 | `gh-player404-pat` 归档还是重发 | ROUND-09 D2 | **已确认归档**：rev=3，`state=archived`；只读确认，无写入 |
| 2 | 跨失效域备份放哪 | ROUND-09 D4 | **已完成天选备份**：`/home/example-user/backup/2026-11-14-creds`，19/19 SHA256 OK；详见 [ROUND-13](CRED-ROUND-13-2026-11-14.md) |
| 3 | 5 个非 AI service 是否补 endpoint | ROUND-12 §5 | **暂缓**：`svc-ssh` / `svc-steam` / `svc-hoyoverse` / `svc-bilibili` / `svc-taomee` 等实际使用时再定 |
| 4 | 天选 `127.0.0.1:4000` | ROUND-10 §3.2 / ROUND-11 | **已确认 / 仅文档**：维护者 自研代理，开发期；不写 devices、不接 broker；稳定后再评估复用/参考 |
| 5 | `svc-tavily` 是否改成完整 `/search` | ROUND-12 §5 | **已完成**：保留 base `ep-tavily-api`，新增 `ep-tavily-search`（`https://api.tavily.com/search`，`path=/search`），rev=3 |
| 6 | region 约定 | ROUND-12 §5 | **暂缓**：先文档约定 `meta.region`，不批量改 live |
| 7 | 是否 push 本地提交到 Gitea | ROUND-09 R1/R2 | **维护者 已授权**；本轮正常 commit + `git push origin main` |
| 8 | keys ACL 回退根因 | ROUND-10 §7 | **已排查**：keys 当前显式 ACL 正常；父目录仍宽；最可能是外部恢复/复制重建目录；新增只读 `verify-keys-acl.ps1`；不是 4b |
| 9 | Linux 跨平台 | ROUND-09 C4 | 当前为 0；拆 core 是大项目，本轮不做 |

## 5. 数据现状（只读复核）

- live：`D:\Backup\creds`
- `folder-check`：**0 errors / 8 warnings**（未新增）
- `grants.jsonl`：本状态记录时为空；ROUND-14 已 issue + revoke 一条 pilot grant，见 [ROUND-14](CRED-ROUND-14-AI-PILOT-2026-11-14.md)
- ROUND-11/12 报告当前行数：credentials 24（active 22）、placements 42（present 27）、services 14
- `glm-host-a` 在 `host-a-01` / `host-b-01` 各一条 placement；值为共用，轮换会影响两台
- 极光 3 把 key 已补：`deepseek-host-b`、`beeapi-host-b`，以及现有 `glm-host-a@host-b-01`

## 6. 不要重复踩的坑

- 不要把 Hermes 的 placement 写入判为越权；维护者 已在 ROUND-11 §12 放权。
- 不要手写 placements；用 `placement-upsert`。
- 不要猜 `svc-zai` / 非 AI endpoint；`127.0.0.1:4000` 已确认是 维护者 自研代理，但开发期只写文档，不要当 broker service。
- `svc-tavily` 现在有两个 endpoint：`ep-tavily-api` 是 base，`ep-tavily-search` 才是完整 `/search`；不要拿 base 当搜索 URL。
- 不要因为 keys ACL 收紧就认为已经做了 4b；它只是同用户文件权限，父目录仍是宽继承。
- 不要为了“让 Git 能通”关闭证书校验或把 token 拼进 remote URL。

## 7. 验证

- `ctest`：18/18
- `acceptance.ps1 -BuildDir build/vs -SkipBuild -SkipLive`：`tools write` PASS，18/18 PASS
- demo `folder-check`：0/0
- live 只读 `folder-check`：0 errors / 8 warnings
- ROUND-09～12 收口时未写 live、未打印真实 key、未 push；ROUND-13 已更新 `svc-tavily` 元数据、完成天选备份并 push（见 [ROUND-13](CRED-ROUND-13-2026-11-14.md)）
