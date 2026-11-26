# AI / Human 签发入口统一流程（A15 设计与实现）

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 路径：`docs/design/ui/CRED-HUMAN-AI-ISSUANCE-DESIGN.md` · 文件版号：v1（迁移定位） · 读者：人 / AI · 作用：保留原设计依据 · 状态：原文状态保留，以当前状态板和执行计划为准 · 来源：迁移前 `docs/CRED-HUMAN-AI-ISSUANCE-DESIGN.md`；[迁移回执](../../log/STRUCTURE-EXECUTION-RECEIPT.md)。

日期：2026-11-17。用户确认并要求继续完成可做项后，已实施推荐的统一导航，状态 **CODE/SYNTHETIC**。Human 直达入口保留；subject、issuer、各自校验与 writer/CAS 语义保留。

## 当前易错点

AI 绑定授权和 Human 授权在同一主窗口下使用不同来源：AI 从 binding/planner 收窄候选，Human 从人工目录对象构造草案。签发人都是 human，并不代表授权主体也是 human。点击 Human 创建的是 human subject grant，不能用来修复 Codex 的 AI grant。

源码入口：`CredPermissionDialog.cpp::IssueGrant/HumanGrant`、`CredGrantScopeDialog.cpp`、`CredPermissionForms.cpp::CreateHumanGrant`、`CredHumanGrant.cpp::validate_human_grant`。两条路径都已有最后确认与 grants tail CAS，不应因 UI 统一而合并成绕过专属校验的通用 writer。

## 推荐方案：统一导航，保留两条校验路径

```mermaid
flowchart TD
  A[新建授权] --> B{授权给谁}
  B -->|AI 主体| C[显式选 binding / AI / Run / 设备]
  B -->|Human 主体| D[显式选人类身份 / 节点 / 可选 Run]
  C --> E[planner 候选与范围子集校验]
  D --> F[Human 资源与动作矩阵校验]
  E --> G[共同只读摘要与最终确认]
  F --> G
  G --> H[各自重新校验 + 既有 writer/CAS]
  H --> I[保存结果 / route 检查状态 / 明确新 Grant ID]
```

“新建授权…”先选主体类型，再选具体主体。首次不默认 AI 或 Human，不把上次选择作为静默授权选择。导航取消保留当前草案且不写；明确继续后清空旧 AI scope/candidate/route。AI 返回候选区并要求重新明确选择，Human 打开独立的人类主体表单。现有 AI 候选入口和“人工主体签发…”仍可直达原流程。

## 共同界面与专属信息

| 步骤 | AI 路径 | Human 路径 | 共同规则 |
| --- | --- | --- | --- |
| 主体 | binding、ai_id、Run、device；绑定上限 | human identity、node、可选 Run | 顶部持续显示“授权给 AI/Human”，与“由谁签发”分开 |
| 资源 | 现有 planner credential 候选 | 已有资源与动作矩阵 | 只读展示类型、ID、当前 revision；不自动推断 app/service 使用权限 |
| 动作/操作/模型 | 只能在 binding 范围内收窄 | 既有 validate_human_grant 限制 | 空模型明确允许所有模型；有限名单不可清空放宽 |
| Route 检查 | 显式人工元数据要求，proxy_exec/http.request | AI route 不适用于 human subject，应标不适用 | ready 仅是范围检查；未知不得伪装可用 |
| 有效期 | 不超过当前 binding | 既有时间上限与永久二次确认 | 本地时间+UTC 偏移；不自动续期 |
| 确认 | planner 重新计划、子集与绑定有效性检查 | 当前目录重新 validate_human_grant | issuer 独立显示、最终范围、ID、grants tail CAS，不自动重试写入 |
| 成功 | 指定新 grant，并展示范围检查状态 | 指定新 human grant | 新记录明确定位；历史独立分组，不把同一资源其他 grant 一并撤销 |

建议统一摘要只包含有类型的元数据，不接收任意 JSON/note/reason。显示“将由 X 为 Y 签发”，其中 X 为 issuer，Y 为 subject。AI 不因为 issuer 是人而获得 Human 的动作范围。

## 比较与选择

| 方案 | 优点 | 成本/风险 | 建议 |
| --- | --- | --- | --- |
| 保持入口，仅加引导 | 改动小，旧流程不变 | 两套导航仍易误点 | 可作第一阶段，但仍需真实体验验证 |
| 统一导航 + 专属校验（推荐） | 主体选择明确、摘要一致，保留既有边界 | 需要提取共享 presentation；必须防止跨类型草案残留 | 本次续做已实现 |
| 合并成一个通用签发表单 | 表面控件更少 | 极易丢 binding ceiling、subject 类型约束及专属重验 | 暂不采用 |

## 实施与测试结果

1. 新增 `CredIssuanceNavigation.{h,cpp}`：未选择时禁用继续，程序化 IDOK 同样不能绕过选择；取消返回 None，无写入。
2. `CredPermissionDialog.cpp` 接入新入口与明确主体提示，共享只读最终摘要，区分 subject_type / human issuer / subject；保留原 Human 入口。AI scope/route 与 Human 本地表单状态分离。
3. `CredRouteRequirementDialog.cpp::DescribeRoute` 对 Human 明确返回“不适用”；Human 摘要标 human_id，避免展示为 ai_id。各自重新计划/校验、确认和 CAS 路径保持。
4. `tests/round31_ui_tests.cpp` 覆盖未选不能继续、导航取消不写、AI/Human 选择切换、重新选择 AI 候选、保留 Human 入口、AI subject 与 human issuer 分离、Human 成功签发及精确结果 ID、Human 并发 CAS 冲突不重试。原 binding ceiling/动作矩阵/模型/有效期回归仍接全量 CTest；新测试只使用 demo 副本与临时文件。

Debug build 与全量 CTest 结果见 [执行回执](../../log/history/CRED-ROUND-31-GPT-RECEIPT.md)。代码/合成验证完成；维护者 仍需真实签发、键盘/辅助技术和中英文视觉验收。app/service 三方案仍只设计，没有因导航统一增加授权资源或扩展动作。
