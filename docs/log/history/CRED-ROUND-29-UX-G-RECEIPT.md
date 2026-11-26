# ROUND-29 UX-G 权限说明与新手引导回执

> 公开导出版：机器地址、用户路径与个人标识已替换为示例；测试结论仅记录原日期的历史执行，不代表示例环境已验证。未替换原文保留于仓外审阅存档。

日期：2026-11-16；执行：CodexGPT；分支：`fix/round29-gateway-security-20261115`。
任务来源：`ROUND-29-CONTINUE-TO-CODEX.md`；起点：维护者 已推送的 `4368d35`。
从 [剩余清单](CRED-ROADMAP-REMAINING-2026-11-16.md) 选择 UX-G。本批完成代码与合成验证，实机待 维护者。

## 交付

- 权限主窗口首次显示资源 / 动作 / 操作 / 模型四层说明，明确 `proxy_exec` 为代执行、`http.request` 为操作标识。右上按钮可收起，F1 重新展开并定位；收起时将空间还给 grant 列表。
- 收起状态仅在当前进程记忆；重开权限窗口沿用，重启应用后恢复提示。未添加跨进程“不再显示”偏好或配置写入。
- 候选保留精确 binding/run/device/operations/models 与绑定到期上限，增加自然语言摘要。选中、重新点击或聚焦已有 grant 可查看其摘要、grant ID、精确范围和本地到期时间；当前可用性仍须结合状态和策略。
- grant 条目提供自然语言 infotip；候选、收窄模型和人工/模型表单字段提供固定说明 tooltip。
- 人工签发表单新增只读草案摘要，随主体、资源、动作、操作、模型变化更新；空操作或无效标识提示检查，不把草案表述为已签发。
- 人工与模型表单提供说明按钮/F1。帮助只读，关闭后保留草案及校验消息；帮助窗口内再次 F1 聚焦说明，避免重复打开。
- 新摘要仅投影固定 grant 元数据，不读取秘密、reason、note 或原始 JSON。既有签发、续期、撤销、模型收窄、确认、CAS 与校验逻辑保持原流程。

## 改动文件

- `CredLedger/src/CredPermissionHelp.h`、`.cpp`：共享概念文本、自然语言投影、帮助窗口与 tooltip 生命周期。
- `CredLedger/src/CredPermissionDialog.cpp`：说明展开/收起、候选及 grant 摘要、列表 infotip。
- `CredLedger/src/CredPermissionForms.cpp`：字段提示、F1、人工草案预览，沿用现有长表单滚动容器。
- `CMakeLists.txt`：注册帮助实现到 `cred_ui`。
- `tests/cred_ui_tests.cpp`、`tests/round23_tests.cpp`：合成 UI 回归。
- `docs/CRED-ROADMAP-REMAINING-2026-11-16.md`、`docs/CRED-UX-BACKLOG.md`、`docs/CRED-USER-MANUAL.md` 和本回执：记录入口、交付与边界。

## 验证

- Debug 构建：`cmake --build build/vs --config Debug --parallel 4` PASS。
- `ctest --test-dir build/vs -C Debug --output-on-failure --timeout 45`：**21/21 PASS**，含现有 Node Gateway/adapter 合成测试。
- 新增覆盖：说明收起释放空间、同进程记忆、F1 定位、损坏 grants 时仍可查看帮助且写入禁用；查看帮助不生成 grant；候选范围与自然语言并存；已选 grant 重复点击仍可查看摘要；列表 infotip 投影；人工资源/动作/模型变化及无效输入预览；从帮助返回保留输入与校验消息；自由文本 reason/note 不进入新摘要。
- 原有签发取消/确认、续期、撤销、CAS 冲突、模型收窄、人工签发与永久二次确认继续通过。
- `scripts/verify-repo-no-live-creds.ps1 -Repo .` PASS；`git diff --check` PASS。
- 审计 symlink fixture 仍明确 **SKIP**：Windows 账号缺少创建权限，未改变 ACL 以运行它。

## 剩余缺口与交接

- tooltip 的真实鼠标交互、真实 F1/Tab 键盘体验、视觉布局、多屏/DPI 与屏幕阅读器未做人工验收，交 维护者。本批自动测试直接发送窗口通知，不替代实机验收。
- 跨进程提示偏好未实现；当前按钮明确“本次记住”。
- UX-H（统一危险动作样式与可访问性）、UX-I（国际化）仍待做；A1/D2 待决策，P2 与 T1–T6 保持原状态。P3 Presets 留 CC。
- 真实桌面/托盘/任务、opencode home/live、Codex/BeeAPI/native E2E、live 凭证/grants/ACL/审计仍未验收，留 维护者。
- 未重做 H1–H5、UX-A–F、M1–M5、L1–L6 或 D1；未改 live 数据、credential helper、实际 ACL，未 push、未合并 main。既有 adapter 测试仅操作临时合成配置与权限。
