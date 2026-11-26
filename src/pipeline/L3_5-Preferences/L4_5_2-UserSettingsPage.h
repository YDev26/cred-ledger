// 偏好页面工厂和宿主刷新消息；页面借用 WorkspaceSession，主窗口必须比页面活得更久。
// kWorkspacePreferencesChanged 只通知重新读取会话偏好，不表示凭证或授权被修改。
#pragma once
#include "pipeline/L2-Common/L2_3-WorkspaceSession.h"
namespace cred::ui {
HWND CreateUserSettingsPage(HWND parent,WorkspaceSession& session);
inline constexpr int kWorkspaceSettings=15805;
inline constexpr UINT kWorkspacePreferencesChanged=WM_APP+185;
}
