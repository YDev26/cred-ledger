# ARCH-D1-B1：配置路由访问检查的应用服务提取

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；历史验证仍仅适用于原日期与原环境。未替换原文保留于仓外审阅存档。

> 文件版号：v1 · 状态：B1 代码与合成检查已执行；既有全仓结构失败保留，B 后续仍为设计 · 读者：维护者 / 执行会话 / 审阅者 · 来源：[ARCH-D2 差异矩阵](CRED-ARCH-D2-HTTP-FLOW-MATRIX.md)、[ARCH-D1 契约](CRED-ARCH-D1-POLICY-BOUNDARY.md)与当前 Native 实现；项目状态见 [STATUS](../../log/STATUS.md)。

目标：把 Native 已有的 identity、binding、placement、资源关联与 grant 检查提取成有明确输入输出的应用服务，让检查顺序可以独立验证。保留 socket、placeholder、body 解析、route model、FolderLoad 加载、服务 HTTP 规则、秘密解析、审计和传输的既有行为。首批使用者只有 Native；Broker 和 Node 仍沿原调用路径。

本计划基于 HEAD `29b65b2` 加未提交的结构迁移及 ARCH-D1-A。执行必须保存实际工作区输入，不能回退到 HEAD。此处 B1 只是 ARCH-D1-B 的第一片，不代表完整 AccessService 已建成。

交接时工作区补充：本次文档检查发现其他新增材料：根 `.gitconfig`、三份 `docs/log/HERMES-GITEA-AI-*2026-11-17*.md` 与 `scripts/4b-lite`。当时根为 15 项，结构检查因根项/索引/目录未登记报 7 错；离线页无漂移。B0 应重新核实来源与当时状态，保护这些材料并记录已有问题，不能自动删除、随意扩充豁免或把它们误算成本批引入的失败。继续独立的 B1 工作；最终结构仍失败则如实报告，不声称全绿。

## 1. 阅读与改动路线

先读 [AGENTS](../../../AGENTS.md)、[中文入口](../../README.zh-CN.md)、[源码地图](../../../src/INDEX_1.md)、[STATUS](../../log/STATUS.md)，再读差异矩阵。实施范围以此计划为准，旧 S0–S7/A0–A3 清单不再重复执行。

重点实现：`src/adapters/CredNativeRequest.cpp`（已删除）、[CredPlacements.cpp](../../../src/pipeline/L3_2-Permissions/L4_2_1-Placements.cpp)、[CredGrantEvaluation.h](../../../src/pipeline/L1-Core/L1-GrantEvaluation.h)、[CredFolderRepository.h](../../../src/pipeline/L2-Common/L2_1-FolderRepository.h)。测试起点：[cred_broker_http_tests.cpp](../../../tests/integration/cred_broker_http_tests.cpp) 的 test_native_endpoint。

## 2. 文件与构建职责

| 路径 | 本批改动与理由 |
|---|---|
| `src/core/CredConfiguredAccess.h/.cpp` | 新增；配置路由的访问检查用例，具名函数 `check_configured_access` 即可，无状态服务无需额外 class 包装 |
| `src/adapters/CredNativeRequest.cpp` | 用一次服务调用替换原 identity 到 evaluate_grants 段；生产时钟/加载回调在这里装配；原 finish/audit/transport 留在原处 |
| `tests/core/cred_configured_access_tests.cpp` | 新增；内存 FolderLoad、固定时间、可计数/抛错的回调，验证调用顺序与拒绝优先级 |
| `tests/integration/cred_broker_http_tests.cpp` | 补 Native 前后兼容断言；Broker F1/F2 探针只核实问题，不把泄露或约束缺失设为长期成功标准 |
| `tests/integration/cred_grant_cli_contract_tests.mjs` | 将 A 批临时 CLI 契约检查转为可重复回归，参数化当前配置的 cred.exe，避免依赖 build 中历史脚本 |
| `CMakeLists.txt` | 新实现暂加入 cred_folder_core；新增两项测试；cred_grant_policy 仍保持独立，无反向链接 |
| 对应索引、STATUS、离线页 | 登记真实文件与状态；B1 回执执行时新增到 docs/log 并登记索引 |

不新建根项或 application 空目录，不新增全套端口/库。该模块仍借用 FolderLoad/placement，因此是应用服务提取，不能称为已经完全实现“领域只依赖标准库”的新纯模块。

## 3. 接口草案与边界

```cpp
struct ConfiguredAccessContext {
    std::string authority_id;
    int authority_epoch = 1;
    std::string subject_id;
    std::string binding_id;
    std::string run_id;
    std::string execution_node_id;
    std::string service_id;
    std::string credential_id;
};

struct ConfiguredAccessDependencies {
    std::function<std::string()> now_utc;
    std::function<GrantStore()> load_grants;
};

struct ConfiguredAccessDecision {
    bool allow = false;
    std::string code;
    GrantDecision grant;
};

ConfiguredAccessDecision check_configured_access(
    const FolderLoad& load,
    const ConfiguredAccessContext& context,
    const std::string& model,
    const ConfiguredAccessDependencies& dependencies);
```

代码片段为同一 `cred` 命名空间中的接口。头文件显式包含所需标准头、FolderLoad 与窄 grant 类型头；不包含 NativeEndpoint 或 Windows 头。具体局部变量可调整，公共契约按下述定义实现。

- context 只由入口从已加载配置映射；不含 placeholder、路径、body、auth proof 或 caller-selected trusted 标志。入口必须先完成 route/placeholder/body/route model 校验；这个 C++ struct 本身不是防伪能力令牌。
- load 是入口刚读取且 `ok` 的同一 FolderLoad，按 const 引用借用；model 是已通过 valid_model_id 的同一值。前置条件由生产入口保证，测试用有效内存输入；不新增提前校验来重排原错误。
- 两个回调都是必需依赖，生产装配为 `now_iso8601_utc()` 和捕获本次 cfg.grants 的 `load_grants(...)`。选择回调是因为已有自由函数可直接装配、测试需要控制顺序，不再引入两套纯虚类。
- 回调仅在原调用点同步执行，不提前捕获时间或加载 grants。缺回调、回调异常及 JSON 类型异常不在服务内吞掉，继续由 native_responses 的原 catch/finish 路径处理。测试确认异常传播；不引入失败后重试。
- grant 字段默认空/拒绝；只有执行过 evaluate_grants 后才填原始结果。外层 code 为既有 identity_denied、binding_denied、binding_expired、binding_model、placement_denied、resource_denied 或 grant_denied；成功为 allow。
- Native 继续将该段拒绝传给 `finish(403, code)`，不把内部 grant message/ID 新增到拒绝 HTTP 输出或审计。成功时仍把 grant ID/event ID 填原审计，再继续 service policy。
- 输出不含 FolderLoad、secret 或行指针；不缓存/保存输入，不重读 folder，不改变数据所有权。输入本身可能含秘密，暂不宣称服务没有接触秘密数据。
- 保留现有 Row/Has/Text 的具体语义；仅供此段使用的 Row/Has 可随模块迁入，配置加载仍需的 Text 可在原处保留局部短 helper。不要为了去掉几个重复字符引入全局 JSON 工具库。

未来将宽 FolderLoad 替换为窄投影时，再单独确认字段类型、行选择、错误顺序和版本一致性；本批不复制整份 ledger、不生成缓存投影。

## 4. 精确提取顺序

从 Native 完成 `CredFolderRepository(cfg.folder).Load()` 并得到 load 后开始，直到现有 evaluate_grants 放行后设置 audit.grant_id/event_id 之前结束。

1. 找到 ai 与配置 binding；检查 active device、allowed_devices、proxy_exec capability。
2. 检查 binding ai/device/run、http.request 操作，再检查 profile。
3. 调用 now_utc **一次**；按原顺序解析 binding expiry 和 now，检查有效期。
4. 检查 binding.models 的类型、内容、重复及包含关系，保留原分支顺序。
5. 调用已有 check_placement；按原组合条件检查 enforcement、scope、resource_ids。不要把 explicit 资源检查提前到 placement 之前。
6. 检查 active credential/service 及 service_id 关联。
7. 组装原 GrantRequest：AI、credential、proxy_exec、http.request、model、当前 credential rev、同一 now 和配置身份。
8. 调用 load_grants **一次**，再调用原 evaluate_grants；返回 grant_denied 或 allow。

拒绝前未到达的回调必须零调用；成功路径两个回调各一次。`check_placement` 内部仍可能依赖平台（空 machine 时 current_machine），本批不改它，不把整个服务放进 cred_grant_policy；正常配置节点仍走原规则。

生产接线示意：

```text
native_responses
  原 route/placeholder/body/route model
  原 repository.Load
  check_configured_access(load, config projection, model, clock/grants callbacks)
  拒绝 -> 原 finish(403, code)
  放行 -> 原 audit grant IDs -> 原 service/secret/build/start audit/transport/finish
```

这种提取同时获得可独立调用的应用边界与可测试的依赖顺序。不会提前统一 Broker 的 run 认证或 Node 的时间/读取行为，也不改变 start/terminal audit 处理。

## 5. 验收矩阵

| 层次 | 必须验证的结果 |
|---|---|
| 旧入口特征 | 提取前后 Native 的 status/code/started、外发次数、grant/event 审计字段、拒绝记录及 哨兵不泄露；多错误组合以原入口优先级为准 |
| 服务早期拒绝 | identity、binding 基础/profile 失败：clock/grants 均不调用；明确 ID 精确匹配，不偷偷规范化 alias |
| 服务中期拒绝 | expiry/model/placement/resource 失败：clock 一次、grants 零次；expiry==now 拒绝；models 缺省/空数组/非法类型/重复项保留 |
| grant 段 | clock 一次、grants 一次；失效 store、撤销、model/revision 错配均保留原 grant 决定，但外层仍 grant_denied；多次调用可观察后一次撤销，不能缓存 |
| 多错误顺序 | identity+grants 坏、profile+expiry 坏、model+placement 坏、placement+resource 坏、resource+grant 坏；断言确切 code 与调用计数 |
| 异常与所有权 | clock/load 回调抛错：服务向外传播，入口仍按原 internal_error/finish 处理（audit 失败可能覆盖）；不保存引用；所有输入存活至同步调用结束 |
| 整体后半段 | 原 service/secret/start audit/transport/跨块脱敏/断流测试保持；start audit 不可写时无外发。已发头后的状态不被新服务改写 |
| CLI 长期回归 | 每配置四类：允许、模型拒绝、默认拒绝省略空 ID、usage；完整 JSON/退出码/哨兵断言；CTest 显式传 `$<TARGET_FILE:cred>`，不能使用旧 exe |
| 全仓回归 | 原 26 个 CTest 名称保留，加 configured_access 与 CLI 契约两项，正常环境预计 28 项；两配置构建/CTest、-SkipLive、结构/链接/漂移检查 |

测试通过不能推出跨文件快照、并发撤销线性化、OS 隔离或实机/live 完成。F1/F2 单独记录结果，不把尚未实施的安全修复算进 B1 完成标准。

CLI 测试采用 Node 内置模块、独立临时目录、显式固定时间和调用超时；每个配置只测 CTest 传入的 exe，不在一个测试里强行运行 Debug 和 Release。并行运行不共享临时文件；清理只针对该测试拥有的目录。Node 缺失时报告未注册/未验证，不静默宣称 28/28。

## 6. 执行待办

**B0：基线和问题核实**

- [x] B0.1 保存实际 HEAD、局部状态和相关原文件到 build 下独立批次目录；保留迁移/A 批设计及实现，记录既有 26 项注册和基线测试事实。
- [x] B0.2 在旧 Native 上补齐必要兼容特征并运行，包含多个错误同时出现和审计/外发结果；期望来自原行为，禁止从新实现生成期望。
- [x] B0.3 使用虚构 grant/binding 和 FakeTransport 核实 ARCH-D2 的 HTTP-F1/F2；回执逐项写 observed/not reproduced/inconclusive 及前置条件。临时诊断可留在 build，不把不安全输出设为长期通过断言；不修改 Broker/Node 生产语义。

**B1：服务提取与接线**

- [x] B1.1 新建 CredConfiguredAccess.h/.cpp，按接口及精确顺序提取现有检查；继续调用已有 placement/grant 实现，不复制其规则。
- [x] B1.2 在 Native 原位置构造配置上下文与两个同步回调，替换原检查段；保持加载位置、finish、服务/秘密/审计/传输不变。
- [x] B1.3 将新实现加入 cred_folder_core；核对无 core -> adapters 新 include、无 cred_grant_policy 反向依赖，原策略独立测试仍可单独构建。

**B2：可持续验证**

- [x] B2.1 新增内存服务测试，覆盖拒绝优先级、调用次数、时间边界、model/scope/revision、异常及每次重新取 grants；注册 cred_configured_access_tests。
- [x] B2.2 将 CLI 契约检查整理为正式 Node 测试，注册 cred_grant_cli_contract_tests；使用目标路径和独占临时目录，保留 A 批四种真实 JSON 形状。
- [x] B2.3 运行聚焦服务、Native/Broker HTTP、grant policy/grants、CLI 契约和 Node 回归；对比 Native 前后行为，记录任何偏差，不调整产品规则来迎合测试。

**B3：整体交付**

执行说明：下列勾选表示已执行并如实记录结果，不表示全仓全绿。Debug/Release 各 27/28；既有结构 7 错使正式 SkipLive 提前失败，build 内诊断续跑为 13 PASS / 1 FAIL / 2 live SKIP。详见 [B1 回执](../../log/ARCH-D1-B1-EXECUTION-RECEIPT.md)。

- [x] B3.1 两配置构建和完整 CTest；逐名确认原 26 项保留与新增项实际运行，记录真实数量、失败和跳过。
- [x] B3.2 运行显式 -BuildDir build/vs -SkipLive 合成验收及仓库无真实凭证检查；不调用 provider 或修改本机安装状态。
- [x] B3.3 更新索引、源码地图、STATUS 和本计划复选框；创建唯一 B1 回执 `docs/log/ARCH-D1-B1-EXECUTION-RECEIPT.md`，分别记录提取证据与 F1/F2 调查，不重写 A 批历史结论。
- [x] B3.4 生成离线页并跑结构/链接/漂移检查；核对差异限定在本计划范围、根仍少于 16 项，新增文件也检查空白/编码。最终文档变化只补跑相关检查。
- [x] B3.5 交回结果、实际偏差、F1/F2 证据与剩余问题；明确 B1 完成不代表 B/ARCH-D2/ARCH-D3 全部完成。未提交、未部署，所有未验证边界如实保留。

F1/F2 与 Native 提取相互独立；探针受工具或夹具阻碍时记录具体原因，继续 B1，不造假勾选核实结果。遇到实质语义冲突向设计会话报告最小问题，例行 include/CMake/测试修复自行推进。

## 7. 验证命令与回滚

```powershell
cmake --preset vs2022-x64
cmake --build --preset debug --parallel
ctest --preset debug --output-on-failure
cmake --build --preset release --parallel
ctest --preset release --output-on-failure
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/acceptance.ps1 -BuildDir build/vs -SkipLive
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/checks/verify-repo-no-live-creds.ps1
node scripts/dev/generate-guide.mjs
node scripts/checks/structure-check.mjs
node scripts/dev/generate-guide.mjs --check
```

更新文档后先生成离线页再运行最终结构测试，避免把已知生成漂移当成产品回归失败。回滚只恢复本批保存的对应文件和接线，不 reset/clean/stash 整个仓库。

## 8. 给执行会话的指令

```text
Work in D:\Projects\cred-ledger.
You are the implementation session for ARCH-D1-B1.
Read AGENTS.md, the Chinese entry, source map and STATUS, then:
docs/design/engineering/CRED-ARCH-D2-HTTP-FLOW-MATRIX.md
docs/design/engineering/CRED-ARCH-D1-B1-CONFIGURED-ACCESS-PLAN.md

Execute B0-B3 only. Preserve the actual uncommitted S0-S7 and ARCH-D1-A inputs.
Extract Native configured-route admission into check_configured_access with
the specified context, decision and synchronous clock/grant-load callbacks.
Keep error ordering, load timing, audit, secrets, transport, protocol and
existing policy semantics unchanged. Retain current APIs and targets.
Do not implement a universal AccessService or merge Broker/Node ingress.

Use synthetic probes to investigate HTTP-F1/F2 and report exact observations.
Do not silently fix those separate behavior issues, bless insecure behavior
as a permanent compatibility requirement, or claim they were verified from
source inspection alone. Continue independent Native work if a probe blocks.
Promote the grant CLI contract checks into configuration-aware CTest coverage.

Update the checklist against evidence, the single STATUS, relevant indexes,
and docs/log/ARCH-D1-B1-EXECUTION-RECEIPT.md. Regenerate the offline guide.
Use English identifiers/code and Chinese explanations/authored comments.
Run appropriate focused and full checks with synthetic data and explicit SkipLive.
Do not commit, push, deploy, call real providers, or change live credentials,
ACLs, scheduled tasks, installed helpers, or client homes. Preserve user work.
Resolve routine implementation details autonomously; report material design
conflicts with evidence and a recommendation while continuing independent work.
Return a concise Chinese handoff with results, deviations, HTTP-F1/F2 findings
and remaining unverified boundaries. B1 completion does not complete all of B.
```

> OPT-04 删除批说明：文中标为“已删除”的源码路径是历史设计/实施事实；当前替代路径和删除影响见 [回执 §12](../../log/OPT-04-EXECUTION-RECEIPT.md#12-授权删除与单后端收缩)。
