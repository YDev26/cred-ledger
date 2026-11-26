// 统一窗口、系统图标和首页品牌的呈现接口。
// AppIcon/ProxyIcon 返回共享 HICON，调用者不 DestroyIcon；DrawAppIcon 只借用 HDC。
#pragma once

#include <windows.h>

namespace cred::ui {
// 系统图标供程序和窗口共享；首页品牌采用同一造型的 GDI 绘制，具体见 DrawAppIcon。
HICON AppIcon(int size);
HICON ProxyIcon(int size);
void SetAppIcons(WNDCLASSEXW& window_class);
void DrawAppIcon(HDC dc, RECT rect);
}  // namespace cred::ui
