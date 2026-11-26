// 宿主与功能页之间的内部消息/请求及共享布局接口。
// 带请求指针的消息由调用方同步 SendMessage 使用，接收方不得把借用的栈指针留到消息返回以后。
#pragma once
#include <windows.h>
#include <functional>
#include <string>
#include <vector>
#include <filesystem>
namespace cred::ui {
inline constexpr UINT kWorkspaceLeave=WM_APP+180;
inline constexpr UINT kWorkspaceRefresh=WM_APP+181;
inline constexpr UINT kProxyToggle=WM_APP+182;
inline constexpr int kWorkspaceHome=15801,kWorkspaceFolder=15802,kWorkspaceBack=15803;
inline constexpr int kWorkspaceChooseFolder=15808;
inline constexpr int kWorkspaceSetup=15809,kWorkspaceQuickGuide=15810,kWorkspaceDemo=15811;
inline constexpr int kWorkspaceFirstGuide=15812,kWorkspaceContinueGuide=15813;
inline constexpr int kWorkspaceDevelopment=15815;
inline constexpr UINT kWorkspacePermissions=WM_APP+183,kWorkspacePermissionChanged=WM_APP+184;
inline constexpr UINT kWorkspaceContext=WM_APP+186,kWorkspaceObject=WM_APP+187;
inline constexpr UINT kWorkspaceTool=WM_APP+188;
inline constexpr UINT kWorkspaceProxyCommand=WM_APP+189;
inline constexpr UINT kWorkspaceReference=WM_APP+190;
inline constexpr UINT kWorkspaceClipboard=WM_APP+191;
struct WorkspaceClipboardRequest {unsigned long sequence=0;bool sensitive=false;std::wstring label;};
struct WorkspaceReferenceRequest {std::string file,id;std::filesystem::path folder;};
struct WorkspacePermissionRequest {std::filesystem::path folder;std::string binding;};
void WorkspaceFeedback(HWND parent,int id,const std::wstring& text);
bool ResolveWorkspaceDraft(HWND owner,bool dirty,const std::function<bool()>& save,const std::function<void()>& discard);
// 页面控件由页面持有，session 缓存页面；只有显式放弃／最终退出才销毁草稿。
HWND CreateWorkspacePage(HWND parent,const wchar_t* name,WNDPROC proc,void* state);
struct PrimaryPanelLayout {RECT list,details;bool beside;};
PrimaryPanelLayout PrimaryPanel(int width,int height,int left,int top,int bottom=24);
void LayoutPrimaryPanel(HWND page,HWND list,HWND details,int top=100,int bottom=80);
void PaintPrimaryPanel(HWND page,HDC dc);
void PaintWorkspaceNavigation(HDC dc,int width,int height,const std::wstring& feature);
void PaintNavigationLabel(HDC dc,const std::wstring& text,RECT area,COLORREF color);
} // namespace cred::ui
