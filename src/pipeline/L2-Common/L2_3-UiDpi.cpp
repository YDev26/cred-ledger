// 处理跨屏 DPI 改变：先刷新字体与控件度量，再通知布局，最后应用受工作区约束的窗口矩形。
// 缓存原始有理尺寸避免反复缩放取整累积；子类在 WM_NCDESTROY 释放控件度量对象。
#include "pipeline/L2-Common/L2_3-UiTheme.h"
#include <algorithm>
#include <commctrl.h>
#include <vector>
namespace cred::ui::theme {
namespace {
// Keep the original rational size until the user/layout changes it. Scaling
// from the last rounded pixel size causes drift after repeated crossings.
struct Metric {
    int value=0,dpi=0,last=0;
    int Scale(int actual,int before,int after) {
        if(!dpi||actual!=last){value=actual;dpi=before;}
        return last=MulDiv(value,after,dpi);
    }
};
struct Metrics {std::vector<Metric> columns;Metric drop,item,selection,left,right,tip;bool drop_pending=false;};
LRESULT CALLBACK Cleanup(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp,UINT_PTR id,DWORD_PTR data) {
    if(msg==WM_NCDESTROY){RemovePropW(hwnd,L"CredDpiMetrics");RemoveWindowSubclass(hwnd,Cleanup,id);delete reinterpret_cast<Metrics*>(data);}
    return DefSubclassProc(hwnd,msg,wp,lp);
}
Metrics& Stored(HWND window) {
    auto* state=reinterpret_cast<Metrics*>(GetPropW(window,L"CredDpiMetrics"));
    if(!state){state=new Metrics;SetPropW(window,L"CredDpiMetrics",state);SetWindowSubclass(window,Cleanup,153,reinterpret_cast<DWORD_PTR>(state));}
    return *state;
}
struct Refresh {int before,after;};
BOOL CALLBACK RefreshControl(HWND hwnd,LPARAM data) {
    const auto& dpi=*reinterpret_cast<Refresh*>(data);DpiScope scope(hwnd);
    wchar_t name[80]{};GetClassNameW(hwnd,name,80);
    const bool combo=wcscmp(name,L"ComboBox")==0,edit=wcscmp(name,L"Edit")==0;
    const int drop=combo?static_cast<int>(SendMessageW(hwnd,CB_GETDROPPEDWIDTH,0,0)):0;
    const int selection=combo?static_cast<int>(SendMessageW(hwnd,CB_GETITEMHEIGHT,-1,0)):0;
    const int item=combo?static_cast<int>(SendMessageW(hwnd,CB_GETITEMHEIGHT,0,0)):0;
    const auto margins=edit?SendMessageW(hwnd,EM_GETMARGINS,0,0):0;
    RefreshFont(hwnd);
    if(wcscmp(name,WC_LISTVIEWW)==0) {
        auto& m=Stored(hwnd);const int count=Header_GetItemCount(ListView_GetHeader(hwnd));m.columns.resize(std::max(0,count));
        for(int i=0;i<count;++i)ListView_SetColumnWidth(hwnd,i,m.columns[i].Scale(ListView_GetColumnWidth(hwnd,i),dpi.before,dpi.after));
    }else if(combo) {
        auto& m=Stored(hwnd);
        if(drop>0){m.drop.Scale(drop,dpi.before,dpi.after);m.drop_pending=true;}
        for(const int index:{-1,0}) {
            const int height=index<0?selection:item;
            if(height>0)SendMessageW(hwnd,CB_SETITEMHEIGHT,index,(index<0?m.selection:m.item).Scale(height,dpi.before,dpi.after));
        }
    }else if(edit) {
        auto& m=Stored(hwnd);
        SendMessageW(hwnd,EM_SETMARGINS,EC_LEFTMARGIN|EC_RIGHTMARGIN,MAKELPARAM(
            m.left.Scale(LOWORD(margins),dpi.before,dpi.after),m.right.Scale(HIWORD(margins),dpi.before,dpi.after)));
    }else if(wcscmp(name,TOOLTIPS_CLASSW)==0) {
        auto& m=Stored(hwnd);const int width=static_cast<int>(SendMessageW(hwnd,TTM_GETMAXTIPWIDTH,0,0));
        if(width>0)SendMessageW(hwnd,TTM_SETMAXTIPWIDTH,0,m.tip.Scale(width,dpi.before,dpi.after));
    }
    return TRUE;
}
BOOL CALLBACK NotifyControl(HWND hwnd,LPARAM data) {
    const auto& dpi=*reinterpret_cast<Refresh*>(data);
    SendMessageW(hwnd,DpiChanged,dpi.before,dpi.after);return TRUE;
}
BOOL CALLBACK FinishControl(HWND hwnd,LPARAM) {
    auto* metrics=reinterpret_cast<Metrics*>(GetPropW(hwnd,L"CredDpiMetrics"));
    if(metrics&&metrics->drop_pending) {
        // CB_SETDROPPEDWIDTH clamps to the current control width. Apply only
        // after layout has reduced the control on a move to a smaller DPI.
        SendMessageW(hwnd,CB_SETDROPPEDWIDTH,metrics->drop.last,0);
        metrics->drop.last=static_cast<int>(SendMessageW(hwnd,CB_GETDROPPEDWIDTH,0,0));
        metrics->drop_pending=false;
    }return TRUE;
}
struct Owned {HWND owner;Refresh dpi;};
BOOL CALLBACK RefreshOwned(HWND hwnd,LPARAM data) {
    const auto& owned=*reinterpret_cast<Owned*>(data);
    // Owned feature modals get their own WM_DPICHANGED and independent DPI.
    // Only tooltip popups are part of the owner's presentation resources.
    wchar_t name[80]{};GetClassNameW(hwnd,name,80);
    if(GetWindow(hwnd,GW_OWNER)==owned.owner&&wcscmp(name,TOOLTIPS_CLASSW)==0) {
        SetPropW(hwnd,L"CredWindowDpi",reinterpret_cast<HANDLE>(static_cast<INT_PTR>(owned.dpi.after)));
        RefreshControl(hwnd,reinterpret_cast<LPARAM>(&owned.dpi));
    }return TRUE;
}
}
bool EnablePerMonitorDpi() {
    using Enable=BOOL(WINAPI*)(HANDLE);
    const auto enable=reinterpret_cast<Enable>(GetProcAddress(GetModuleHandleW(L"user32.dll"),"SetProcessDpiAwarenessContext"));
    if(enable&&enable(reinterpret_cast<HANDLE>(static_cast<INT_PTR>(-4))))return true;
    // ERROR_ACCESS_DENIED can mean the host/manifest already selected a mode.
    // Never lower a previously selected process awareness.
    if(!enable||GetLastError()!=ERROR_ACCESS_DENIED)SetProcessDPIAware();
    return false;
}
bool DpiUpdating(HWND window) {
    const HWND root=GetAncestor(window,GA_ROOT);return GetPropW(root,L"CredDpiUpdating")!=nullptr;
}
void ClientRect(HWND window,RECT* rect) {
    GetClientRect(window,rect);
    const int minimum=static_cast<int>(reinterpret_cast<INT_PTR>(GetPropW(window,L"CredContentWidth")));
    rect->right=std::max(rect->right,static_cast<LONG>(Px(minimum)));
    const int height=static_cast<int>(reinterpret_cast<INT_PTR>(GetPropW(window,L"CredContentHeight")));
    rect->bottom=std::max(rect->bottom,static_cast<LONG>(Px(height)));
}
// DPI 更新会同步引发 WM_SIZE；根窗口属性防止递归进入同一次更新。
// 下拉宽度必须等布局完成再写，否则系统会按旧控件宽度钳制，缩屏后无法恢复预期尺寸。
void UpdateDpi(HWND window,int dpi,const RECT* suggested) {
    if(!window||dpi<48||dpi>768||DpiUpdating(window))return;
    const int before=WindowDpi(window);
    SetPropW(window,L"CredDpiUpdating",reinterpret_cast<HANDLE>(1));
    SetPropW(window,L"CredWindowDpi",reinterpret_cast<HANDLE>(static_cast<INT_PTR>(dpi)));
    DpiScope scope(window);Refresh refresh{before,dpi};
    EnumChildWindows(window,RefreshControl,reinterpret_cast<LPARAM>(&refresh));
    EnumChildWindows(window,NotifyControl,reinterpret_cast<LPARAM>(&refresh));
    Owned owned{window,refresh};EnumThreadWindows(GetCurrentThreadId(),RefreshOwned,reinterpret_cast<LPARAM>(&owned));
    RefreshFont(window);SendMessageW(window,DpiChanged,before,dpi);
    if(suggested) {
        RECT target=*suggested;MONITORINFO monitor{sizeof(monitor)};
        if(GetMonitorInfoW(MonitorFromRect(&target,MONITOR_DEFAULTTONEAREST),&monitor)) {
            const auto& work=monitor.rcWork;const int width=std::min(target.right-target.left,work.right-work.left);
            const int height=std::min(target.bottom-target.top,work.bottom-work.top);
            target.left=std::clamp(target.left,work.left,work.right-width);target.top=std::clamp(target.top,work.top,work.bottom-height);
            target.right=target.left+width;target.bottom=target.top+height;
        }
        SetWindowPos(window,nullptr,target.left,target.top,target.right-target.left,target.bottom-target.top,SWP_NOZORDER|SWP_NOACTIVATE);
    }
    SendMessageW(window,WM_SIZE,0,0);
    EnumChildWindows(window,FinishControl,0);
    RemovePropW(window,L"CredDpiUpdating");
    RedrawWindow(window,nullptr,nullptr,RDW_INVALIDATE|RDW_ERASE|RDW_ALLCHILDREN);
}
}
