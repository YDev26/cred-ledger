# CredLedger 授权边界：grants / broker / 4b OS 隔离

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 路径：`docs/design/access/CRED-AUTH-BOUNDARY.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-AUTH-BOUNDARY.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

> 更新：2026-11-14 ｜ 代码基线：`571b30d`（Phase C1 + Hermes credential/service/placement upsert + ROUND-09～12 收口）｜ 读者：项目所有者、运维、接手开发者
> 目的：解释“真实 grants 未签发”“broker 不是安全边界”“4b OS 隔离未做”分别意味着什么、不做的风险、做了的效果。
> 相关：[Grants v1](CRED-GRANTS-v1.md) · [Evaluator](CRED-GRANTS-EVALUATOR.md) · [Writer](CRED-GRANTS-WRITER.md) · [Broker v0](CRED-BROKER-v0.md) · [Placements/Audit](../data/CRED-PLACEMENTS-AUDIT.md) · [当前交接](../../log/history/CRED-HANDOFF-2026-11-14.md)

## 1. 一句话结论

- **grants** 是“允许谁做什么”的授权单；
- **broker** 是“按授权单替 AI 执行固定操作”的代理；
- **4b OS 隔离** 是“让代理真正拦得住 AI”的系统边界。

三者没有完整落地时，CredLedger 仍然是一个**个人单机凭证夹管理器**，不是生产级加密保险库，也不是可信的 AI 自动授权系统。

## 2. 当前状态

| 能力 | 当前状态 | 说明 |
| --- | --- | --- |
| grants 判定器 | 已实现 | `cred grant-check` 可解析、校验事件链、时间、约束、稳定退出码 |
| grants 单写入口 | 已实现 | `grant-issue` / `grant-revoke`，跨进程锁 + `expected_event_id` CAS |
| live `grants.jsonl` | **空，只读 tab** | 没有签发真实授权；`ai-plan` 只生成草案，不写 live |
| broker v0 | 已实现（mock + Git 只读 + HTTP RPC） | 命名管道；`mock.status` / `mock.echo` / `git.ls_remote` / `http.request` |
| broker 真实操作 | **部分实现** | HTTPS `git.ls_remote` + 固定 service 的 HTTPS API；不做 SSH/云部署/烧录 |
| 同用户 IPC 认证 | **B2 HMAC** | 有 HMAC/binding/run 校验；仍是同用户、默认 DACL，可绕过 |
| 防重放 | **进程内** | nonce/request_id 缓存；重启/多实例会重置 |
| 4b OS 隔离 | **未实施** | 没有独立 Windows 账号、ACL、服务、受保护 IPC |
| proof 验签 | **未实现** | grant 的 `proof` 只校验形状，不验签 |
| placements | 已有数据/提取器消费 | 表示“哪台机器可用”，不是 AI 授权，也不是 OS ACL |
| audit | best-effort | allow/deny 会写；写入失败不阻断，不是防篡改账本 |

## 3. grants（授权单）

### 3.1 它回答什么

一条 grant 至少回答：

```text
谁（subject_type / subject_id）
在哪个 run（run_id）
在哪台执行节点（execution_node_id）
对哪个资源（resource_type / resource_id）
允许哪些动作（actions）
有什么约束（constraints）
什么时间窗（not_before / expires_at）
```

它支持撤销、过期、默认拒绝、精确资源匹配和事件链。AI 身份（`ai-identities.jsonl`）可以承载 `secret`/`auth_key` 作为认证材料，但**身份本身不等于授权**；grant 才是授权。

### 3.2 “未签发”是什么意思

- 代码里有判定器和写入口，也有测试；
- live `D:\Backup\creds` 有空的只读 `grants.jsonl` tab；
- `cred ai-plan` 能生成草案，但只写到指定文件，不写 live；
- 没有一条真实 grant 被签发、撤销或用于运行时判定；
- grant 的 `proof` 字段没有验签，跨机分发前不能当作可信凭证。

### 3.3 不做的影响

- AI 自动化没有可撤销、可过期、按操作限制的权限；
- 只能靠“相信 AI 不直接读文件”；
- 出问题后无法用 grant 链证明“它本来被允许做什么”；
- GUI 不检查 grants；GUI 是给人用的。

### 3.4 做了的效果

- 最小权限：AI 只能执行明确列出的操作；
- 撤销立即生效，过期自动失效；
- 可按 run、机器、资源、操作分别授权；
- audit 能对应到具体 grant；
- AI 不需要拿到 secret，只需让 broker 执行允许的操作。

例子：Hermes 在 `host-a-01` 对某个 Git credential 只能执行固定 `git.push`，1 小时后过期；AI 拿不到 token。

## 4. broker（代理执行器）

### 4.1 它回答什么

```text
AI 发请求
→ broker 检查 grant
→ 执行固定 operation
→ 返回结果
→ 写 allow/deny audit
```

AI 拿到的是“操作成功/失败”，不是凭证值。

### 4.2 当前实现：mock + Git 只读 + HTTP RPC

- 命名管道 `\\.\pipe\CredLedgerBroker`；
- `mock.status` / `mock.echo`；
- `git.ls_remote`：HTTPS token、code-host service、placement/revision/host 校验、超时/输出上限；
- `http.request`：固定 service.api endpoint，注入 credential key，限制 method/path/header/caps/timeout，支持非流式/流式；
- 不执行 Git push、SSH、云部署、烧录；
- B2 增加 `ai-identities.auth_key` HMAC、binding/run/device/operation/resource_ids 校验和进程内防重放；C1 增加固定 service 的 HTTPS API 注入。
- 每次请求重新加载 grants 和身份/绑定，撤销/过期立即生效；
- allow/deny 写 audit；
- 服务端固定 `online=true`、`trusted_management_entry=false`。

### 4.3 为什么“不是安全边界”

同一个 Windows 用户下的 AI 进程可以完全绕过 broker：

- 直接打开 `D:\Backup\creds\credentials.jsonl`；
- 直接读取 `keys/` 和 `ai-identities.jsonl` 里的 `auth_key`；
- 不经过 grant 判定；
- 不写 audit；
- 不需要 `run_id`。

B2 的 HMAC 只能防“没有 key 的随意冒充”和重放；能读 key 的同用户进程仍可自己签请求。broker 的用途是固定协议、判定、受控操作、audit 和退出码；它**不能**阻止同用户 AI 直接读文件。

### 4.4 不做的影响

- 不能安全地让 AI 无人值守使用凭证；
- broker 的 allow/deny 只对“愿意走 broker 的 AI”有效；
- audit 只记录走了 broker 的请求，绕过的不记录；
- 真实操作仍然要人工执行。

### 4.5 做了的效果（真实 broker）

- AI 只拿操作结果，不拿 secret；
- 只允许固定 operation，未知操作拒绝；
- 可校验资源是否存在、placement 是否允许、revision/摘要是否匹配；
- allow/deny 都有 audit；
- 可以加超时、限额、环境限制；
- 可以为 Git/SSH/云 API/部署分别提供固定操作。

但**只做真实 broker、不做 4b，仍然不是安全边界**，因为同用户 AI 还能直接读文件。

## 5. 4b OS 隔离

### 5.1 目标形态

- 独立 Windows 账号：
  - `CredLedgerSvc`：运行 broker，拥有 `creds`、`keys`、`audit`；
  - `CredLedgerAI`：运行 AI，没有这些目录权限。
- `D:\Backup\creds` / `creds-audit` ACL：
  - 关闭继承；
  - 移除 `Authenticated Users`；
  - 只给 维护者 + `CredLedgerSvc`。
- broker 安装为服务/自启；
- 命名管道加安全描述符，只允许 `CredLedgerAI` 连接；
- run 注册、认证、防重放；
- AI 只能通过受保护 IPC 请求操作。

### 5.2 当前“未做”的含义

- GUI、CLI、AI 都是同一个用户权限；
- 任何同用户进程都能读全部 JSONL 和 `keys/`；
- broker v0 无法阻止绕过；
- audit 不是可信记录，因为可以不经过 broker；
- 第二主脑、备份、截图、剪贴板都可能成为泄漏点。

补充：`D:\Backup\creds\keys` 的显式 ACL 收紧（只允许 Administrators / SYSTEM / 当前用户）**不是 4b**。它只是同一用户下的文件权限，能减少其他标准账户/继承 ACE 的暴露，但不阻止同一用户的 AI 进程直接读文件；父目录 `D:\Backup\creds` 仍是宽继承。4b 仍按本文的独立账号/服务/受保护 IPC 方案单独实施。

### 5.3 不做的影响

- AI 被提示注入或本身不可信时，grants/broker 都可以绕过；
- 不能把「记录了一条 allow/deny」当成安全证明；
- 多机复制仍然只是多一份全量明文副本；
- 合规/追责场景不成立。

### 5.4 做了的效果

- 即使 AI 进程被控制，也读不到凭证文件；
- 只能请求被允许的固定操作；
- 撤销、过期、审计才真正有意义；
- broker 成为同机 AI 的安全边界；
- 跨机分发可以进一步结合签名快照/信任锚。

### 5.5 代价

- 需要管理员权限和两个 Windows 账号；
- 要改 ACL、装服务、配置 IPC；
- 可能影响 Git helper、SSH、备份、日常登录；
- 需要恢复演练，不能直接在生产目录上试；
- 必须先设计好服务账号的密钥/配置/日志路径。

## 6. 三者关系

```text
grants  = 政策：允许做什么
broker  = 执行点：按政策替 AI 做
4b      = 边界：让 AI 没法绕过执行点
```

| 组合 | 效果 |
| --- | --- |
| 只有 grants | 有规则，但没人强制执行 |
| grants + broker | AI 走 broker 时受控；可以直接读文件绕过 |
| grants + broker + 4b | 真正的安全边界 |

`placements` 只表示“哪台机器可以使用这个凭证”，不是 AI 授权，也不是 OS ACL。

## 7. 现在不做的实际影响

### 7.1 个人单机日常使用

影响很小，可以继续使用：

- 浏览、搜索、显示/复制秘密、增删改恢复、历史、网络端点；
- 风险主要是文件本身是明文：同用户程序、备份、截图、剪贴板都可能读取；
- 建议：单 writer、完整备份、不要把 Raw Text 内容发给别人。

### 7.2 让 AI 自动化

不建议无人值守：

- AI 与你是同一权限；
- 可以直接读 `credentials.jsonl` / `keys/`；
- grants/broker 可以被绕过；
- audit 不完整。

### 7.3 多机/第二主脑

- placements 可以限制提取器在未登记机器上使用；
- 但不是加密、签名或 ACL；
- 第二主脑仍是全量明文副本；
- 4b/ACL 完成前复制，只是“全量备份”，不是受保护的第二主脑。

### 7.4 合规/追责

- audit 是 best-effort，不是防篡改账本；
- 审计写入失败不阻断；
- Raw Text 查看目前没有独立 `gui_reveal` 审计；
- 不能把当前 audit 当作完整取证材料。

## 8. 如果要做，分阶段

| 阶段 | 内容 | 完成后的效果 | 是否安全边界 |
| --- | --- | --- | --- |
| A | 审计查看、Raw/restore 确认、普通写入锁/冲突检测 | 敏感操作更可追踪，减少误操作 | 否 |
| B | 真实 broker：固定 Git/SSH/云操作、资源/placement/revision 校验、B2 HMAC/run/防重放、secret 不回显 | AI 可执行受控操作，拿不到 secret；能读 key 的同用户仍可绕过 | 否（同用户仍可绕过） |
| C | 4b：独立账号/ACL/服务/受保护 IPC/run 认证/防重放 | AI 读不到文件，只能走认证 IPC | **是** |
| D | proof 验签、签名快照、Gitea 分发、跨机 audit 汇总 | 跨机信任与可验证分发 | 是（配合 C） |

注意：阶段 A 不做 4b 也能改善审计，但**不是安全边界**。

## 9. 决策清单

1. 是否让 AI 无人值守使用凭证？
   - 是 → 需要 B + C。
   - 否 → A 足够，继续个人使用。
2. 是否有同机不受信任进程/AI？
   - 是 → 需要 C；否则 grants/broker 可绕过。
3. 是否能接受明文 JSONL/keys？
   - 不能 → 需要加密/ACL/OS 隔离，单独立项。
4. 是否需要撤销、过期、按操作审计？
   - 是 → 需要 grants + 真实 broker。
5. 是否有管理员权限做两个账号/ACL/服务？
   - 没有 → 不能做完整 4b，只能先做 A/B。
6. 是否有多机/第二主脑需求？
   - 是 → 先做 C + ACL + 恢复演练，再复制。
7. 是否需要跨机分发授权？
   - 是 → 还需要 D（验签/信任锚）。

## 10. 术语表

| 术语 | 含义 |
| --- | --- |
| grant | 一条授权记录：谁、在哪、对什么、做什么、何时有效 |
| event chain | grant 的 issue/revoke 事件链；分叉/缺前驱会被拒绝 |
| authority epoch | 主脑恢复/切换时递增，旧 epoch 的 grant 被拒绝 |
| run_id | AI 一次运行的身份；当前只是请求字符串，未认证 |
| placement | 凭证在哪台机器可用/仅备份/缺失；不是 ACL |
| broker | 按 grant 执行固定操作的本地代理 |
| 4a | 同用户 broker v0（mock + Git 只读 + B2 认证） |
| 4b | 独立 OS 账号/ACL/服务/受保护 IPC（未实现） |
| ACL | Windows 文件/管道访问控制列表 |
| IPC | 进程间通信；当前是命名管道 |
| proof | grant 的签名占位；当前不验签 |
| replay | 重放旧请求；当前无防重放 |

## 11. 相关文档

- [Grants v1](CRED-GRANTS-v1.md)：授权契约、事件链、动作/约束闭集
- [Evaluator](CRED-GRANTS-EVALUATOR.md)：纯判定器与退出码
- [Writer](CRED-GRANTS-WRITER.md)：单写入口、锁、CAS
- [Broker v0](CRED-BROKER-v0.md)：同用户 mock 的边界与限制
- [Placements/Audit](../data/CRED-PLACEMENTS-AUDIT.md)：机器可用性与本地审计
- [第二主脑](CRED-SECOND-MASTER.md)：4b 后的副本方案
- [当前交接](../../log/history/CRED-HANDOFF-2026-11-14.md)：完成项、未完成项、下一步
