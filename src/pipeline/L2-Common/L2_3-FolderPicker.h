// 目录选择的统一入口；每次弹窗，不缓存最近路径。
// out 在调用开始清空，取消或失败返回 false；成功仅表示选择到文件系统路径。
#pragma once

#include <windows.h>
#include <filesystem>

namespace cred {
namespace ui {

// 每次调用都弹目录选择；取消返回 false。
bool PickCredentialFolder(HWND owner, std::filesystem::path& out);
bool PickFolder(HWND owner, const wchar_t* title,
                std::filesystem::path& out);

}  // namespace ui
}  // namespace cred
