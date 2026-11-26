// 仅在本测试线程的顶层窗口及其子树中查找指定类名/可选标题，返回借用 HWND。
// 只认 WS_VISIBLE，避免定时器操纵 WM_CREATE 尚未装配或缓存隐藏的页面；返回后仍需保证窗口有效。
#pragma once
#include <windows.h>
// 定时器只能驱动已显示的窗口，不能选中 WM_CREATE 中尚未装配完成的工具或缓存页。
inline HWND FindUiWindow(const wchar_t* name,const wchar_t* title=nullptr){
    struct Search{const wchar_t* name;const wchar_t* title;HWND found=nullptr;} search{name,title};
    EnumThreadWindows(GetCurrentThreadId(),[](HWND root,LPARAM data)->BOOL{
        auto& r=*reinterpret_cast<Search*>(data);wchar_t rn[128]{},rt[256]{};GetClassNameW(root,rn,128);GetWindowTextW(root,rt,256);
        if((GetWindowLongPtrW(root,GWL_STYLE)&WS_VISIBLE)&&wcscmp(rn,r.name)==0&&(!r.title||wcscmp(rt,r.title)==0)){r.found=root;return FALSE;}
        EnumChildWindows(root,[](HWND child,LPARAM data)->BOOL{
            auto& s=*reinterpret_cast<Search*>(data);wchar_t name[128]{},title[256]{};
            GetClassNameW(child,name,128);GetWindowTextW(child,title,256);
            if((GetWindowLongPtrW(child,GWL_STYLE)&WS_VISIBLE)&&wcscmp(name,s.name)==0&&(!s.title||wcscmp(title,s.title)==0)){s.found=child;return FALSE;}return TRUE;
        },data);return reinterpret_cast<Search*>(data)->found?FALSE:TRUE;
    },reinterpret_cast<LPARAM>(&search));return search.found;
}
