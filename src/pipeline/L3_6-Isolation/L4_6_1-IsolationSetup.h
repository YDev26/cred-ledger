// 隔离计划及开发空间选择入口；此能力带 Windows 账号/ACL/客户端副作用，须由显式 UI 操作进入。
// 仅显示或保存计划与真正 Apply 分开，launcher_root 是管理侧启动器目录而非客户端可写资料目录。
#pragma once
#include <windows.h>
#include <filesystem>
#include "pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h"
namespace cred::ui {
bool ShowIsolationSetup(HWND owner,const std::filesystem::path& folder);
// 与主工作区同级的原生页面；folder 是本次选择的凭证夹，config_root 是 RunWorkspaces/ai_workspace。
// 页面拥有控制器和快照，父窗口销毁页面时仅停止观察，不结束账号或编辑器会话。
HWND CreateDevelopmentView(HWND parent,const std::filesystem::path& folder,
                           const std::filesystem::path& config_root,const std::filesystem::path& launcher_root,
                           WorkspaceController::Adapter adapter = {});
void RefreshDevelopmentView(HWND view);
void ShowDevelopmentWorkspace(HWND owner,const std::filesystem::path& folder,const std::filesystem::path& launcher_root,
                              WorkspaceController::Adapter adapter = {});
}
