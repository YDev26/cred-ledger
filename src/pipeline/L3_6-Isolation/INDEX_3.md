# src/pipeline/L3_6-Isolation 导航

可选系统配置：JSONL计划→预览与明确应用→独立账号客户端会话管理。默认Plan；开发验证不修改真实账号、ACL或桌面。

| 直接子项 | 职责 |
|---|---|
| [L4_6_1-DesktopAccount.h](L4_6_1-DesktopAccount.h) | 凭证夹设备登录账号的元数据、显式秘密读取和修订写入契约 |
| [L4_6_1-DesktopAccount.cpp](L4_6_1-DesktopAccount.cpp) | 按目录契约定位账号，校验设备及 AI 引用，复用锁/CAS 追加写入 |
| [L4_6_1-IsolationSetup.cpp](L4_6_1-IsolationSetup.cpp) | 共享编辑器保存计划，显示预览／应用结果；按凭证夹选择开发空间并查询、启动和正常关闭会话 |
| [L4_6_1-IsolationSetup.h](L4_6_1-IsolationSetup.h) | 可选隔离配置及已配置开发空间选择入口 |
| [L4_6_1-WorkspaceModule.cpp](L4_6_1-WorkspaceModule.cpp) | 原生配置列表／详情、持久草稿、预览应用及独立窗口／账号胶囊 |
| [L4_6_1-WorkspaceController.h](L4_6_1-WorkspaceController.h) | 固定配置／会话操作的异步适配与可启动／关闭判定接口 |
| [L4_6_1-WorkspaceController.cpp](L4_6_1-WorkspaceController.cpp) | 启动脚本、回收结果和超时处理；关闭观察不结束脚本或编辑器 |
| [L4_6_2-IsolationApply.ps1](L4_6_2-IsolationApply.ps1) | 校验计划；显式APPLY后配置标准账号、指定凭证夹ACL和新客户端资料 |
| [L4_6_2-DesktopRuntime.ps1](L4_6_2-DesktopRuntime.ps1) | 管理侧CLI账号访问、标准输入密码与路径关系复用 |
| [L4_6_3-IsolatedClient.ps1](L4_6_3-IsolatedClient.ps1) | 读取受保护管理清单，切换并核对目标SID后启动客户端或执行固定Status／Close；不安装扩展 |
| [L4_6_3-WorkspaceRuntime.ps1](L4_6_3-WorkspaceRuntime.ps1) | 明确Start时准备当前受保护脚本副本，核对会话身份并委派目标账号执行Status／Close；只正常关闭，不删除账号或改ACL |
| [L4_6_3-ManagedWorkspace.ps1](L4_6_3-ManagedWorkspace.ps1) | 双状态固定操作适配：已有凭据启动原生账号宿主，成功开窗后创建可选快捷方式 |
| [L4_6_3-WorkspaceHost.cpp](L4_6_3-WorkspaceHost.cpp) | 持有真实登录令牌，通过认证管道管理同一登录 SID 的窗口；正常关闭后验证令牌会话释放，不注销共享 WTS 桌面 |
