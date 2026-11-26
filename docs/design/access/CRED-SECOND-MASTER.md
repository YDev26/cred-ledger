# 第二主脑副本（天选 host-c）

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 路径：`docs/design/access/CRED-SECOND-MASTER.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-SECOND-MASTER.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> 2026-11-14 核对：本文是待实施方案，不是部署回执。命令 `cred broker-check` 当前不存在；broker 验证应使用经过审核的 `broker-serve` / `broker-sign` / `broker-call` 测试（mock 或 fake-git，不碰真实网络），具体入口与边界见 [最新交接](../../log/history/CRED-HANDOFF-2026-11-14.md)。

> 状态：2026-11-13 ｜ 方案已定，**等 4b/ACL 后执行**
> 目标机器：`host-c`
> 形态：全量可提取副本（第二主脑），不是普通归档包。

## 1. 为什么放天选

- 天选是个人信任域，比工作笔记本更适合持有全量副本。
- 仍在跨失效域上，主脑 `host-a` 灭失时可恢复。
- 不放进 Gitea、不放进项目 git。

## 2. 前置条件（必须先在 4b 完成）

1. 独立 Windows 账号：
   - `CredLedgerSvc`：broker 服务账号，拥有凭证/keys/audit；
   - `CredLedgerAI`：AI 运行账号，无这些目录权限。
2. `D:\Backup\creds` / `D:\Backup\creds-audit` ACL：
   - 关闭继承；
   - 移除 `Authenticated Users`；
   - 只给 维护者 + `CredLedgerSvc`。
3. 恢复演练脚本/步骤已确定。
4. 确认天选磁盘可用、在线、备份介质可信。

## 3. 复制内容

```text
D:\Backup\creds\             全部台账 + keys/
D:\Backup\creds-audit\       audit.jsonl
%USERPROFILE%\.config\cred\  必要的 machine/audit-dir 配置（按天选调整）
```

- 不复制 `~/.ssh` 外部私钥；如果需要，单独评估。
- 不复制旧夹历史，除非需要完整回滚。
- 不复制 `D:\Backup\creds-v2-2026-11-13` 到日常路径。

## 4. 天选上的配置

- `~/.config/cred/machine` 写 `host-c`。
- `~/.config/cred/audit-dir` 写 `D:\Backup\creds-audit`（或天选本地等价路径）。
- `CRED_KEYS_DIR` 不设，默认 `~/.keys`；或明确设置到受保护目录。
- 检查 Git helper 是否还指向 `D:\Backup\creds`；如路径不同需重配。

## 5. 执行步骤（4b 后）

1. 在天选创建受保护目录。
2. 复制 `creds`、`creds-audit`、必要配置。
3. 逐文件 SHA256 对比主脑。
4. 在天选运行：
   - `cred folder-ssh ...`（只读 host）
   - `cred placement-check ...`
   - `cred ai-plan ...`
   - 以专用虚构 grants 通过 `broker-serve` / `broker-sign` / `broker-call` 验证 mock 或 fake-git，步骤按当前运维 / 开发手册审核，不使用不存在的 broker-check 命令
5. 关闭主脑，模拟主脑灭失；确认天选能独立读取/使用。
6. 记录恢复时间、失败点、需要的人工步骤。
7. 恢复主脑；决定是否反向同步或保持双主。

## 6. 风险

- 当前无加密：天选丢失 = 全量 secret 丢失。
- 第二主脑 = 第二个全量失陷点。
- 双主同时写 = 冲突/分叉；默认只让 host-a 写，host-c 只读/待命。
- audit 可能双写；需要单向汇总或合并策略。
- 4b 未完成前复制，只是“全量备份”，不是受保护的第二主脑。

## 7. 验收

- [ ] 天选 ACL 只允许 维护者 + CredLedgerSvc
- [ ] 文件哈希与主脑一致
- [ ] 只读提取/placement/ai-plan 通过
- [ ] 主脑关闭后恢复演练通过
- [ ] audit 路径正确
- [ ] 没有把副本放进 git/Gitea
- [ ] 记录恢复步骤和耗时

## 8. 不做

- 4b 前不复制。
- 不做自动双向同步。
- 不把天选当第二个日常写入口。
- 不省略 ACL/恢复演练。
