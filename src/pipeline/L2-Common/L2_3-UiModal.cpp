// 通用模态宿主负责类注册、owner 禁用、嵌入式下一步、滚动和消息分派。
// 业务 WNDPROC 管理具体编辑逻辑；局部 scroll 与调用者 parameter 仅在同步模态循环存活。
#include "pipeline/L2-Common/L2_3-UiModal.h"
#include "pipeline/L2-Common/L2_3-UiLayers.h"
#include "pipeline/L2-Common/L2_3-WorkspaceUi.h"
#include "pipeline/L2-Common/L2_3-UiControls.h"

#include <commctrl.h>
#include <algorithm>
#include <windowsx.h>
#include "pipeline/L2-Common/L2_3-AppIcon.h"
#include "pipeline/L2-Common/L2_3-UiTheme.h"

namespace cred::ui {
namespace {
// 逻辑最小宽高来自内容声明，position/position_x 是实际像素偏移；重入标志隔离布局与草稿确认。
struct ModalScroll { int minimum=0, position=0, logical_minimum=0, minimum_width=0, position_x=0;bool resizing=false,dirty=false,resolving=false;int save=0,cancel=IDCANCEL; };
void ScrollChildren(HWND hwnd,int delta,int dx=0) {
    if(!delta&&!dx)return;
    controls::ChildLayout layout(hwnd);
    for(HWND child=GetWindow(hwnd,GW_CHILD);child;child=GetWindow(child,GW_HWNDNEXT)) {
        RECT rect{};GetWindowRect(child,&rect);MapWindowPoints(HWND_DESKTOP,hwnd,reinterpret_cast<POINT*>(&rect),2);
        const bool visible = (GetWindowLongPtrW(child,GWL_STYLE) & WS_VISIBLE) != 0;
        layout.Place(child,rect.left+dx,rect.top+delta,rect.right-rect.left,rect.bottom-rect.top,visible);
    }
    layout.Apply();
}
void SetHorizontal(HWND hwnd,ModalScroll& state,int desired) {
    RECT rc{};GetClientRect(hwnd,&rc);const int minimum=theme::Px(state.minimum_width);
    const int next=std::clamp(desired,0,std::max(0,minimum-static_cast<int>(rc.right)));
    ScrollChildren(hwnd,0,state.position_x-next);state.position_x=next;
    SCROLLINFO info{sizeof(info),SIF_RANGE|SIF_PAGE|SIF_POS};
    info.nMax=std::max(0,minimum-1);info.nPage=rc.right;info.nPos=next;SetScrollInfo(hwnd,SB_HORZ,&info,TRUE);
}
void SetScroll(HWND hwnd,ModalScroll& state,int desired) {
    RECT rc{};GetClientRect(hwnd,&rc);
    const int next=std::clamp(desired,0,std::max(0,state.minimum-static_cast<int>(rc.bottom)));
    ScrollChildren(hwnd,state.position-next);state.position=next;
    SCROLLINFO info{sizeof(info),SIF_RANGE|SIF_PAGE|SIF_POS};
    info.nMax=std::max(0,state.minimum-1);info.nPage=static_cast<UINT>(rc.bottom);info.nPos=next;
    SetScrollInfo(hwnd,SB_VERT,&info,TRUE);
}
LRESULT CALLBACK ModalStyleProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp,
                                UINT_PTR id, DWORD_PTR data) {
    theme::DpiScope dpi(hwnd,msg);
    auto* scroll=reinterpret_cast<ModalScroll*>(data);
    const auto panel=static_cast<HWND>(GetPropW(hwnd,L"CredEmbeddedPanel"));
    if(IsWindow(panel)&&msg==WM_CLOSE){SendMessageW(panel,WM_CLOSE,0,0);return 0;}
    if(scroll&&scroll->save&&!scroll->resolving){
        if(msg==WM_COMMAND&&(HIWORD(wp)==EN_CHANGE||HIWORD(wp)==CBN_SELCHANGE||HIWORD(wp)==LBN_SELCHANGE))scroll->dirty=true;
        if(msg==WM_NOTIFY&&reinterpret_cast<NMHDR*>(lp)->code==LVN_ITEMCHANGED)scroll->dirty=true;
        if(msg==WM_CLOSE||(msg==WM_COMMAND&&(LOWORD(wp)==IDCANCEL||LOWORD(wp)==scroll->cancel))){
            scroll->resolving=true;
            const bool leave=ResolveWorkspaceDraft(hwnd,scroll->dirty,[&]{
                SendMessageW(hwnd,WM_COMMAND,scroll->save,0);return !IsWindow(hwnd);
            },[&]{scroll->dirty=false;});
            scroll->resolving=false;if(!IsWindow(hwnd)||!leave)return 0;
        }
    }
    if(msg==WM_DPICHANGED) {
        theme::UpdateDpi(hwnd,HIWORD(wp),reinterpret_cast<const RECT*>(lp));return 0;
    }
    if(msg==theme::DpiChanged&&scroll) {
        scroll->minimum=theme::Px(scroll->logical_minimum);
        if(wp)scroll->position=MulDiv(scroll->position,static_cast<int>(lp),static_cast<int>(wp));
        if(wp)scroll->position_x=MulDiv(scroll->position_x,static_cast<int>(lp),static_cast<int>(wp));
    }
    if(scroll) {
        if(msg==WM_SIZE) {
            if(scroll->resizing)return 0;
            scroll->resizing=true;LRESULT result=0;
            // Showing a scrollbar can resize the client synchronously. A
            // bounded second pass handles that size without nested layouts.
            for(int pass=0;pass<2;++pass) {
                result=DefSubclassProc(hwnd,msg,wp,lp);
                scroll->logical_minimum=static_cast<int>(reinterpret_cast<INT_PTR>(GetPropW(hwnd,L"CredContentHeight")));
                scroll->minimum=theme::Px(scroll->logical_minimum);
                const int x=scroll->position_x;scroll->position_x=0;SetHorizontal(hwnd,*scroll,x);
                if(scroll->minimum){const int desired=scroll->position;scroll->position=0;SetScroll(hwnd,*scroll,desired);}
            }
            if(IsWindow(panel)){
                RECT area{};GetClientRect(hwnd,&area);
                for(auto child=GetWindow(hwnd,GW_CHILD);child;child=GetWindow(child,GW_HWNDNEXT))if(child!=panel)ShowWindow(child,SW_HIDE);
                SetWindowPos(panel,nullptr,0,0,area.right,area.bottom,SWP_NOZORDER|SWP_NOACTIVATE);
            }
            scroll->resizing=false;return result;
        }
        if(msg==WM_HSCROLL) {
            SCROLLINFO info{sizeof(info),SIF_ALL};GetScrollInfo(hwnd,SB_HORZ,&info);int next=scroll->position_x;
            switch(LOWORD(wp)) {
            case SB_LEFT:next=0;break;case SB_RIGHT:next=theme::Px(scroll->minimum_width);break;
            case SB_LINELEFT:next-=theme::Px(32);break;case SB_LINERIGHT:next+=theme::Px(32);break;
            case SB_PAGELEFT:next-=info.nPage;break;case SB_PAGERIGHT:next+=info.nPage;break;
            case SB_THUMBPOSITION:case SB_THUMBTRACK:next=info.nTrackPos;break;
            }SetHorizontal(hwnd,*scroll,next);return 0;
        }
        if(msg==WM_VSCROLL&&scroll->minimum) {
            SCROLLINFO info{sizeof(info),SIF_ALL};GetScrollInfo(hwnd,SB_VERT,&info);
            int next=scroll->position;
            switch(LOWORD(wp)) {
            case SB_TOP:next=0;break;case SB_BOTTOM:next=scroll->minimum;break;
            case SB_LINEUP:next-=theme::Px(32);break;case SB_LINEDOWN:next+=theme::Px(32);break;
            case SB_PAGEUP:next-=info.nPage;break;case SB_PAGEDOWN:next+=info.nPage;break;
            case SB_THUMBPOSITION:case SB_THUMBTRACK:next=info.nTrackPos;break;
            }
            SetScroll(hwnd,*scroll,next);return 0;
        }
        if(msg==WM_MOUSEWHEEL&&scroll->minimum) {
            SetScroll(hwnd,*scroll,scroll->position-GET_WHEEL_DELTA_WPARAM(wp)/WHEEL_DELTA*theme::Px(72));return 0;
        }
    }
    switch (msg) {
    case DM_GETDEFID:
        for(HWND child=GetWindow(hwnd,GW_CHILD);child;child=GetWindow(child,GW_HWNDNEXT))
            if(GetPropW(child,L"CredPrimary")&&!GetPropW(child,L"CredDanger")&&IsWindowEnabled(child)&&IsWindowVisible(child))
                return MAKELONG(GetDlgCtrlID(child),DC_HASDEFID);
        return 0;
    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLOREDIT:
    case WM_CTLCOLORBTN:
        return theme::ControlColor(reinterpret_cast<HDC>(wp), reinterpret_cast<HWND>(lp));
    case WM_DRAWITEM:
        if (theme::DrawButton(reinterpret_cast<DRAWITEMSTRUCT*>(lp))) return TRUE;
        break;
    case WM_NCDESTROY:
        RemovePropW(hwnd,L"CredContentWidth");RemovePropW(hwnd,L"CredContentHeight");
        RemoveWindowSubclass(hwnd, ModalStyleProc, id);
        break;
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}
}  // namespace

void SetModalContentHeight(HWND window,int height){SetPropW(window,L"CredContentHeight",reinterpret_cast<HANDLE>(static_cast<INT_PTR>(height)));}

ModalGeometry ConstrainModalGeometry(ModalGeometry geometry,const RECT& work) {
    geometry.width=std::min(geometry.width,static_cast<int>(work.right-work.left));
    geometry.height=std::min(geometry.height,static_cast<int>(work.bottom-work.top));
    geometry.x=std::clamp(geometry.x,static_cast<int>(work.left),static_cast<int>(work.right)-geometry.width);
    geometry.y=std::clamp(geometry.y,static_cast<int>(work.top),static_cast<int>(work.bottom)-geometry.height);
    return geometry;
}

bool RunModal(HWND owner,const wchar_t* class_name,WNDPROC proc,
              const std::wstring& title,void* parameter,const ModalOptions& options) {
    auto [width,height,x,y]=options.geometry;
    const auto dialog_messages=options.dialog_messages;
    const auto extra_style=options.extra_style;
    const auto minimum_content_height=options.minimum_content_height;
    theme::DpiScope owner_dpi(owner);
    const int intended_width=width;
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = proc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = theme::SurfaceBrush();
    wc.lpszClassName = class_name;
    SetAppIcons(wc);
    if (!RegisterClassExW(&wc) && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) return false;
    MONITORINFO monitor{}; monitor.cbSize=sizeof(monitor);
    if (GetMonitorInfoW(MonitorFromWindow(owner,MONITOR_DEFAULTTONEAREST),&monitor)) {
        const auto constrained=ConstrainModalGeometry({width,height,x,y},monitor.rcWork);
        width=constrained.width;height=constrained.height;x=constrained.x;y=constrained.y;
    }
    // 二级编辑中的下一步复用当前工具窗口内部，不再新增顶层编辑窗口。
    const HWND panel_parent=ToolLayer::Current();
    const bool embedded=panel_parent&&(owner==panel_parent||IsChild(panel_parent,owner));
    ToolLayer layer(embedded?owner:GetAncestor(owner,GA_ROOT),embedded);
    std::vector<HWND> hidden;
    if(embedded){
        for(HWND child=GetWindow(panel_parent,GW_CHILD);child;child=GetWindow(child,GW_HWNDNEXT))
            if(IsWindowVisible(child)){hidden.push_back(child);ShowWindow(child,SW_HIDE);}
        RECT area{};GetClientRect(panel_parent,&area);x=y=0;width=area.right;height=area.bottom;
    }
    HWND dialog = CreateWindowExW(WS_EX_DLGMODALFRAME|WS_EX_CONTROLPARENT, class_name, title.c_str(),
        WS_CLIPCHILDREN | (embedded ? WS_CHILD : WS_POPUP | WS_CAPTION | WS_SYSMENU | extra_style), x, y, width, height,
        embedded?panel_parent:owner, nullptr, wc.hInstance, parameter);
    if (!dialog) {
        for(auto child:hidden)if(IsWindow(child))ShowWindow(child,SW_SHOW);
        return false;
    }
    layer.Attach(dialog);
    if(embedded)SetPropW(panel_parent,L"CredEmbeddedPanel",dialog);
    if(minimum_content_height)ShowScrollBar(dialog,SB_VERT,TRUE);
    RECT outer{},client{};GetWindowRect(dialog,&outer);GetClientRect(dialog,&client);
    const int content_width=theme::Logical(intended_width-(outer.right-outer.left-client.right));
    SetPropW(dialog,L"CredContentWidth",reinterpret_cast<HANDLE>(static_cast<INT_PTR>(content_width)));
    SetPropW(dialog,L"CredContentHeight",reinterpret_cast<HANDLE>(static_cast<INT_PTR>(minimum_content_height)));
    ModalScroll scroll{theme::Px(minimum_content_height),0,minimum_content_height,content_width,0};
    // 只为有明确应用动作的编辑器处理草稿；保存调用既有校验，不代替签发。
    if(options.draft_owner==ModalDraftOwner::Host){scroll.save=options.save_command;scroll.cancel=options.cancel_command;}
    SetWindowSubclass(dialog, ModalStyleProc, 1, reinterpret_cast<DWORD_PTR>(&scroll));
    SendMessageW(dialog,WM_SIZE,0,0);
    ShowWindow(dialog, SW_SHOW);
    if (HWND first=GetNextDlgTabItem(dialog,nullptr,FALSE)) SetFocus(first);
    // 嵌套消息循环仍处理线程上的消息；IsDialogMessage 提供 Tab/默认按钮行为，焦点改变后滚动到可见区。
    MSG msg{};
    int result = 1;
    while (IsWindow(dialog) && (result = GetMessageW(&msg, nullptr, 0, 0)) > 0) {
        theme::DpiScope dialog_dpi(dialog);
        const HWND previous_focus=GetFocus();
        if (!dialog_messages || !IsDialogMessageW(dialog, &msg)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        const HWND focus=GetFocus();
        if(IsWindow(dialog)&&focus!=previous_focus&&IsChild(dialog,focus)) {
            RECT bounds{},client{};GetWindowRect(focus,&bounds);GetClientRect(dialog,&client);
            MapWindowPoints(HWND_DESKTOP,dialog,reinterpret_cast<POINT*>(&bounds),2);
            if(bounds.left<0)SetHorizontal(dialog,scroll,scroll.position_x+bounds.left-theme::Px(8));
            else if(bounds.right>client.right)SetHorizontal(dialog,scroll,scroll.position_x+bounds.right-client.right+theme::Px(8));
            if(scroll.minimum) {
                if(bounds.top<0)SetScroll(dialog,scroll,scroll.position+bounds.top-theme::Px(8));
                else if(bounds.bottom>client.bottom)SetScroll(dialog,scroll,scroll.position+bounds.bottom-client.bottom+theme::Px(8));
            }
        }
    }
    layer.Close();
    if(embedded)RemovePropW(panel_parent,L"CredEmbeddedPanel");
    for(auto child:hidden)if(IsWindow(child))ShowWindow(child,SW_SHOW);
    if(embedded)RedrawWindow(panel_parent,nullptr,nullptr,RDW_INVALIDATE|RDW_ERASE|RDW_ALLCHILDREN);
    // 嵌套循环若读到 WM_QUIT，必须重新投递给外层应用循环，不能吞掉进程退出请求。
    if (result == 0) PostQuitMessage(static_cast<int>(msg.wParam));
    return true;
}
}  // namespace cred::ui
