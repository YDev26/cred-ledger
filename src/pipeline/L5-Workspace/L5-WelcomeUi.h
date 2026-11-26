// 首页子窗口工厂及内容高度测量接口；父主窗口拥有返回的 HWND。
// 内容高度使用逻辑宽度计算，供宿主决定滚动范围；首页不保存业务凭证或启动代理。
#pragma once

#include <windows.h>

namespace cred {
namespace ui {

HWND CreateWelcomeView(HWND parent);
int WelcomeContentHeight(int width);

}  // namespace ui
}  // namespace cred
