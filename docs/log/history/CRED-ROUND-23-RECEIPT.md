# ROUND-23 回执：剩余 UI 与权限/Gateway

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

日期：2026-11-15。

结果：**PARTIAL（P0 代码与合成验收通过；真实桌面/任务验收待 维护者）**。

开始基线为 `f4157e5`。工作期间仓库新增 `7537c72`（三通道白名单和 fleet 投影）；未修改/回退该提交，最终构建和测试在该 HEAD 加本轮工作区上通过。ROUND-22 的 维护者 验收仍以仓内原回执为准，未重做安装、授权或 live 请求。

## 完成项

- **Gateway 编辑/首次创建**：独立表单编辑监听、绝对路径、路由、subject/binding/run/node、模式、上游、模型和占位认证材料；秘密不预填，空输入保留旧值，未知字段保留。应用路由仅改草稿；切换和关闭会提示未保存输入。清空当前路由必需字段会阻止保存，不会静默写入旧草稿。
- **配置持久化**：显示并确认完整目标；校验 loopback/端口、路径、路由必需字段、唯一 prefix、强制授权字段、模式和模型类型。锁内精确字节 CAS，唯一备份，同目录临时文件和原子替换；备份/写入/替换失败保留原文件。新目标若已存在，必须先读取再编辑。
- **Gateway 证据与错误**：最近请求健康摘要展示 audit 时间、主体、资源、结果和 HTTP 状态，明确只代表历史观察；缺失/相对 audit 路径或无记录时为未知。保留任务状态接口，并新增 Node 缺失固定错误；任务缺失/不匹配、端口冲突、启动失败继续可读。
- **模型限制**：AI binding 可声明 `models` 上限，格式错误拒绝规划；签发可选子集，有限名单不能清空解除，续期保留限制且重查绑定。现有 grant 的模型收窄走专用 writer：一次锁/CAS/候选校验/原子替换，同时追加旧 grant 撤销和新受限 grant；不延长到期时间，保留未来 not-before。AI 敏感动作不重新签发。
- **人工主体签发**：独立表单选择 active person/persona、节点、credential/device/app/game 资源，填写 run/动作/操作/模型/有效期；支持注册的 `Game.jsonl`。确认后重查有效目录、资源修订、issuer、placement，再经 writer/锁/CAS 写入。只开放 read_metadata/use_credential/proxy_exec，设备/应用限元数据动作；不提供秘密提取或修改资源动作。
- **请求审计查看器**：权限和 Gateway 均可打开；显式选文件、文本/结果过滤、最新在前、每页 50 项。固定元数据投影，不展示/搜索 body、key、headers、query、path、note、原始错误或 raw JSON。
- **旧窗口整理**：九类窗口完成盘点。共享 modal 限制 owner 所在屏幕工作区、初始焦点、主题和必要时滚动；Record 逻辑 DPI、按钮、全字段 Tab/Shift+Tab 滚动；History 主题/宽按钮/关闭/Esc/恢复确认；Raw 主题/DPI/Tab/Esc；AI HTTP 与 Service API 主题/DPI/按钮顺序；Git Helper Esc。Enter 在可编辑表单提交/校验，其他窗口执行刷新、预览、审计或确认恢复等明确动作。
- **文档**：UI 计划、用户/开发手册、4b-lite 使用说明、UI 设计和导航同步。网络五项完成状态保留。

## 未完成项

- 维护者 对真实桌面、实际系统缩放/多屏、真实配置保存后重启、真实 route/grant 请求及任务启停的验收。本轮没有操作 live 任务、grants、配置或审计，不能将合成测试写为部署验收。
- P1/P2 按工作单留后续：托盘/AI Access 状态页、opencode、原生 AI 端点、审计深化、专门网络动作、OTP/加密/服务化/同步、完整跨屏动态 DPI。
- 未执行 Git 提交/推送，按既有交接由 维护者 完成。本轮工作保留在工作区。

## UI 变更与线框

设计：[CRED-ROUND-23-UI-PLAN.md](CRED-ROUND-23-UI-PLAN.md)。凭证管理仍为主视图，Gateway/权限/Git Helper 为附属工具。

```text
Gateway 工具 → 编辑/首次配置 → 路由表单 → 应用草稿 → 校验/目标确认 → 备份/CAS/原子保存
            → 最近请求健康 / 请求审计
权限工具    → AI 规划签发/续期 → 模型子集 → 确认 → 重查绑定 → writer
            → 选中 grant → 模型收窄 → 确认 → 原子 revoke + issue
            → 人工主体签发 → subject/run/node/resource 表单 → 确认 → 目录重查 → writer
            → 请求审计 → 文件选择/筛选/分页
```

本机 demo 渲染位于忽略目录 `build/round23-{gateway-editor,human-grant,permissions,request-audit,record,history,service-api,ai-http}.bmp`；已复核布局、按钮及秘密输入留空。仅是示例窗口渲染，不是实际桌面/任务验收材料。

## 代码变更范围

- Gateway：`CredGatewayDialog`、新增 `CredGatewayEditor`、`cred/CredGatewayConfig`、`UiFilePicker`；`GatewayTaskSupport.ps1`。
- 权限：`CredPermissionDialog`、新增 `CredPermissionForms`、`cred/CredHumanGrant`；`CredAiBindings` 模型解析、`CredGrantWrite` 原子收窄。
- 审计：新增 `CredAuditDialog`、`cred/CredAuditView`，核心与 Win32 UI 分离。
- 旧窗口：`UiModal`、Record/History/Raw/Network/AiHttp/ServiceApi、`GitHelperUi`。
- 测试：`round23_tests.cpp` 合入原 `cred_ui_tests`，更新 AI binding/UI/PowerShell 回归；CTest target 数保持 18。

审核/提交建议按 Gateway 与审计核心及入口、权限核心及表单、旧窗口与文档分组。共享 CMake 和测试入口需随分组调整；当前没有声称已经形成独立 Git 提交。

## 测试与构建

- `cmake --build build/vs --config Debug --parallel 4`：PASS，无新增编译警告。
- `ctest --test-dir build/vs -C Debug --output-on-failure --timeout 45`：**18/18 PASS**。
- `tests/ai_session_tests.ps1`：PASS（服务/任务缺失、失败/成功启动、已运行与脚本解析，均模拟）。
- `tests/gateway_control_tests.ps1`：PASS（任务缺失/不匹配、Node 缺失、受管启动/停止、冲突与脱敏，均模拟）。
- `git diff --check`：PASS。
- 配置合成测试：首次保存、未知字段/合成秘密保留、备份、旧快照拒绝、非法监听/重复路由/缺失授权字段、占用目标导致替换失败且原文件不变、表单草稿/确认保存/清空 prefix 拒绝。
- 权限合成测试：人工表单确认/取消、有效目录/修订/issuer、模型子集/清空与扩大拒绝、dry-run 不修改、CAS 拒绝、替换失败不撤销原授权、原子收窄、旧宽 grant 不再放行被排除模型、到期边界、取消续期/撤销、撤销后收窄拒绝、不签发 AI read_secret/modify_resource。
- UI/审计：50 项分页、筛选重置、坏行跳过、隐藏秘密不可搜索；缩小 Gateway 到 400 像素后 Save 可滚动访问；Record 全字段 Tab；History 恢复取消和关闭；Raw 键盘入口；现有 Network/API/掩码/Copy 回归。

## 真实桌面/任务验收

**本轮未执行。** 之前 ROUND-22 的 维护者 任务安装和 Codex 200 记录仍有效于当时验收，不代表本轮新编辑/权限功能已在 live 数据上验证。

维护者 可先用复制的 demo 和临时配置核对新表单，再按运维流程验收真实配置/重启/请求审计。回填实际时间、路径及结果；不记录秘密或请求正文。

## 风险/未决

- 审计只读取最近 4 MiB；更早记录通过显式选择轮转文件查看。摘要是历史证据，未新增主动上游请求或承诺当前 grant 健康。
- 配置备份可能含原配置认证材料；保存在所选目标旁，本轮未更改 ACL。GUI 不安装任务；保存不自动重启运行中的 Gateway。
- 模型收窄只替换选中的 grant，其他重叠授权独立有效；续期也创建独立 grant，撤销旧 grant 不撤销其他 grant。
- 人工签发人/机构仍为审计与授权标识，不是新认证机制或 OS 隔离；部署认证与 4b-lite 边界不变。
- 字体按系统 DPI 初始化；本轮覆盖逻辑缩放、屏幕约束和长表单可达性，未验证跨显示器动态 DPI 全覆盖。
- 未读取/修改 live `D:\Backup\creds`、真实 key/token/auth_key、真实 grants/Gateway 配置/audit、ACL、代理或隔离设置。

secret：未包含。
