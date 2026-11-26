# CredLedger 三通道白名单（字段级）

> 文件版号：v2 · 状态：AIDM-S1 现行字段边界 · 读者：人 / AI · 来源：迁移前白名单、[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)及 AIDM 冻结 v2 §1.1–1.7（摘要见[现行契约](CRED-FLEET-PUBLIC-CONTRACT.md)）。

> 日期：2026-11-15 ｜ 范围：**仅 CredLedger 本仓** ｜ 读者：CC / Hermes / Codex
> 目的：明确“进 Git / 进公开投影 / 跨机队列”各允许什么字段，防止 secret、私钥、隐私、业务明文外流。
> 其它仓（`_fleet`、CloudConnectivity、AIDM）**不在本会话审查范围**；需另开会话/由对应 owner 出回执。

## 1. 总规则

- 任何 secret 字段值（`secret`、`auth_key`、`ssh_key`、`fingerprint`、`password`、`token`、`pin`、`otp_key`、`recovery_codes` 等）不得进入 Git、公开投影或跨机队列。
- 公开投影使用字段白名单与完整结构校验，生成物可 diff；秘密哨兵扫描只证明所扫描表示未出现，不能证明未知秘密、任意编码或自由文本均无秘密。白名单与自产摘要不构成签名或来源认证。
- Codex/Hermes 设计时只引用本文件，不直接翻 live 台账源文件。
- 新增字段先更新本文件，再改生成器/测试。

## 2. 通道 A：进 Git

### 2.1 允许

- 源码、文档、`examples/creds-demo`（全 DEMO）、测试 fixture；
- 字段名、契约、字段标签、schema、审计事件形状；
- 非 secret 的示例值（仅 `DEMO` / `example.com` / TEST-NET）。

### 2.2 禁止

- live 凭证夹 `D:\Backup\creds`、`creds-audit`、`creds-snapshots`；
- `keys/`、`.env`、私钥、token、cookie、auth_key；
- 真实手机号/邮箱/客户名/主机名敏感段；
- audit body、请求体、Authorization、真实 URL query。

### 2.3 字段级（本仓）

| 集合 | 允许 | 禁止 |
| --- | --- | --- |
| credentials | id/kind/category/host/service_id/identity_id/state 等元数据 | secret、ssh_key、真实 username |
| services | id/name/kind/category/url 的**示例值** | api.auth、任何 key、真实内网地址 |
| apps | 示例 id/name/kind/category | secret/auth_key/email/phone/recovery_* |
| Game | 示例 id/name/platform | secret/pin/otp_key/product_key/recovery_* |
| devices | 示例 id/name/platform/kind | secret/fingerprint/login_user、真实 hostname |
| identities | 示例 id/kind/name | secret/auth_key/email/phone |
| ai-identities | 示例 id/kind/models/capabilities/allowed_devices | auth_key/secret/email/account_id |
| ai-bindings | 示例 id/ai_id/device_id/run_id/operation_ids/resource_ids/state | secret/auth_key |
| placements | 示例 id/credential_id/device_id/state | secret/auth_key/store 路径 |
| grants | 事件形状/约束/状态 | proof、key、真实签名材料 |

## 3. 通道 B：公开投影

最小版只投影三个集合；字段严格如下。

| 集合 | 允许字段 | 说明 |
| --- | --- | --- |
| devices | `id`、`name`、`os`、`role`、`tailnet_ip`、`capabilities` | `os` 取 `platform`；`tailnet_ip` 只取 100.64/10；不输出 hostname |
| ai-identities | `id`、`models`、`capabilities`、`allowed_devices` | 不输出 auth_key/secret/email/account_id |
| services | `id`、`name`、`kind`、`base_url` | `base_url` 只允许 http(s)、无 userinfo/query |

后续（暂不实现）：

| 集合 | 允许 |
| --- | --- |
| placements | `id`、`credential_id`、`device_id`、`state`；禁止 `store` |
| credentials | 只允许“某设备是否存在某凭证”的布尔，不输出 credential_id/值 |

生成物 schema：

```json
{
  "schema": "credledger/fleet-public/v0",
  "generated_at": "2026-11-17T00:00:00Z",
  "source": "credledger-synthetic-v1",
  "devices": [],
  "ai_identities": [],
  "services": []
}
```

禁止：secret/auth_key/email/phone/fingerprint/login_user/store/原始 network/api.auth/绝对路径。

概念集合 `ai-identities` 对应源文件 ai-identities.jsonl；封装只使用 `ai_identities`。六个顶层键是 v0 封装，不扩展冻结对象。source 改为显式公开标签（默认 credledger），不再推导目录 basename。完整字段、空值、URL/IP、严格解析、摘要与新鲜度规则见[现行契约](CRED-FLEET-PUBLIC-CONTRACT.md)。

## 4. 通道 C：跨机队列 payload（接口建议，不是其它仓审计）

指针队列只允许：

```text
task_id
target_machine
status
lease_id
lease_expires_at
attempts
priority
error_code
created_at
updated_at
```

禁止：

- prompt/body/文件内容/业务明文；
- 凭证值/私钥/token/Authorization；
- 绝对路径/客户名/真实手机号/邮箱；
- 任务内容本身（内容留在发起端）。

以上由历史八字段补为冻结的十字段，新增 priority/error_code；不是本仓队列实现。六态为 queued/leased/running/done/failed/cancelled。error_code 共 35 值（34 错误 + NONE），R/N/P 分类和完整码表以 AIDM 冻结 v2 §1.6 为准；P 类仅协议响应，不持久化，也不复用 CloudConnectivity EXIT 0–7。program 为 aidm-chat/aidm-kb/aidm-workflow/aidm-shadow，identity 派生 ai-<program>；设备标签 aidm.source.v1/aidm.worker.v1 与 module_capabilities 元信息分开。本仓只修正文档和合成例子，不实现调度或任务准入。

## 5. 校验与交接

- 生成器：[project-fleet-public.ps1](../../../scripts/setup/project-fleet-public.ps1)（严格生成与规范字节）；
- 校验器：[verify-fleet-public.ps1](../../../scripts/checks/verify-fleet-public.ps1)（结构/工件模式、适用秘密扫描）；
- 测试：[fleet_projection_tests.ps1](../../../tests/integration/fleet_projection_tests.ps1)及[Node 契约测试](../../../tests/integration/fleet_public_contract_tests.mjs)；
- 交接：Codex/Hermes 只引用本文件；`_fleet` 的发布仍由 Hermes 决定（Hermes 是 `_fleet` 唯一写者）。
