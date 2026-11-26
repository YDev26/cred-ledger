# CredLedger Grants 单写入口（v1）

> 路径：`docs/design/access/CRED-GRANTS-WRITER.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-GRANTS-WRITER.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> 状态：2026-11-13 ｜ 已实现 + 测试
> 设计：[CRED-GRANTS-v1.md](CRED-GRANTS-v1.md) §7 第 2 步
> 判定器仍只读：[CRED-GRANTS-EVALUATOR.md](CRED-GRANTS-EVALUATOR.md)

## 1. 边界

- 唯一写入口：`cred grant-issue` / `cred grant-revoke`。
- 跨进程排他锁：`<grants>.lock`。
- CAS：`--expected-event-id` 或 `--expect-empty` 二选一。
- 默认 dry-run；`--apply` 才落盘。
- 现有文件损坏/链冲突 → 拒绝写入。
- 不写 credential secret；不接 broker/audit/签名/GUI。
- grants 路径仍由 `--grants` 传入；本轮不决定放夹内还是夹外。

## 2. issue

```powershell
.\cred.exe grant-issue --grants D:\path\grants.jsonl `
  --json-file .\issue.json --expect-empty
```

首次写入必须 `--expect-empty`；已有文件必须给当前尾部：

```powershell
.\cred.exe grant-issue --grants D:\path\grants.jsonl `
  --json-file .\issue2.json --expected-event-id e1 --apply
```

`issue.json` 是完整的 schema v1 issue 事件，字段见判定器文档；不做字段补全。

输出：

```text
dry-run id=g1 event=e1 tail=e1
issued id=g1 event=e1 tail=e1
```

## 3. revoke

```powershell
.\cred.exe grant-revoke --grants D:\path\grants.jsonl `
  --id g1 --event-id e1r `
  --expected-event-id e1 `
  --revoked-by-id idn-player `
  --reason "rotate" `
  --apply
```

- `event-id` 是新 revoke 事件 ID；
- `--expected-event-id` 是当前尾部；
- `--revoked-by-type` 默认 `human`；
- `--revoked-at` 默认当前 UTC；
- 幂等性由 event ID/CAS 保证；重复 revoke 会 `write_conflict`。

输出：

```text
revoked id=g1 event=e1r tail=e1r
```

## 4. 锁与 CAS

- 锁文件：`<grants>.lock`，Win32 `CreateFileW(..., share=0, ...)`。
- 锁被占用 → `lock_busy`（17）。
- dry-run 也加锁，保证读取的尾部一致。
- CAS 使用 `GrantStore.tail_event_id`（文件物理行序最后一条事件）。
- `--expect-empty` 只允许空文件/不存在文件；否则 `cas_conflict`。
- `--expected-event-id` 与尾部不匹配 → `cas_conflict`。
- 旧锁文件可以保留；Windows 关闭句柄即释放，不用手工删。

## 5. 写入流程

1. 加锁。
2. 读旧文件原始字节；`load_grants` 校验现有链。
3. 检查 CAS。
4. 构造候选内容（旧字节 + 新事件行）。
5. 写临时候选文件，`load_grants` 再校验。
6. 候选必须包含正确的新 issue/revoke。
7. `write_text_atomic` 原子替换正式文件。
8. 释放锁。

候选校验失败不会修改正式文件；不会留下半行。

## 6. 退出码

| exit | code | 含义 |
|---|---|---|
| 0 | `issued` / `revoked` / `dry_run` | 成功/预演 |
| 2 | `usage` | 参数/CAS 参数错误 |
| 10 | `grants_invalid` / `grants_unreadable` | schema/读取错误 |
| 14 | `chain_conflict` | 现有/候选事件链冲突 |
| 15 | `cas_conflict` | 尾部或空文件条件不匹配 |
| 16 | `write_conflict` | id 已存在、grant 不存在、已撤销 |
| 17 | `lock_busy` | 锁被其他写入者占用 |
| 18 | `write_failed` | 临时文件/原子替换失败 |

## 7. 安全

- 结果/错误只含 id、event_id、code；不回显 `reason`/`note`。
- 不读取 credential secret。
- 不自动创建 live `D:\Backup\creds\grants.jsonl`；测试只用临时文件。
- `proof` 仍不验签；写路径不补签名。

## 8. 测试

`tests/cred_grant_write_tests.cpp` 覆盖首次 issue、dry-run、CAS、重复 event/id、损坏文件、revoke、重复 revoke、锁占用、缺参数、哨兵不泄漏。全量 `ctest` 以当前输出为准（当前 **23/23**，2026-11-17）。

下一步 placements/audit 见 [CRED-PLACEMENTS-AUDIT.md](../data/CRED-PLACEMENTS-AUDIT.md)。
