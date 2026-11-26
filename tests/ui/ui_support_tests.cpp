// 共享模态宿主的键盘回归：Tab 滚动到主动作、Enter 不触发危险动作、Escape 关闭后恢复 owner 与启动焦点。
// 测试创建合成 HWND 并用定时器驱动真实消息循环，不调用任何授权/网络业务；这不替代真人键盘/辅助技术验收。
#include "pipeline/L2-Common/L2_3-UiControls.h"
#include "pipeline/L2-Common/L2_3-UiModal.h"
#include "pipeline/L2-Common/L2_3-UiTheme.h"
#include <commctrl.h>
#include <cstdlib>
#include <iostream>

namespace {
void Check(bool value,const char* message) {
    if(!value){std::cerr<<message<<'\n';std::exit(1);}
}
int phase=0,primary_calls=0,danger_calls=0;
LRESULT CALLBACK Proc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp) {
    using namespace cred::ui;
    switch(msg) {
    case WM_CREATE:
        controls::Create(hwnd,L"EDIT",L"draft",101,WS_VISIBLE|WS_TABSTOP|WS_BORDER);
        controls::Button(hwnd,102,L"Continue",true);
        controls::DangerButton(hwnd,103,L"Revoke");
        controls::Button(hwnd,104,L"Cancel");return 0;
    case WM_SIZE:
        theme::Move(GetDlgItem(hwnd,101),16,16,220,28);
        theme::Move(GetDlgItem(hwnd,102),16,720,100,28);
        theme::Move(GetDlgItem(hwnd,103),124,720,100,28);
        theme::Move(GetDlgItem(hwnd,104),232,720,100,28);return 0;
    case WM_COMMAND:
        if(LOWORD(wp)==102){++primary_calls;return 0;}
        if(LOWORD(wp)==103){++danger_calls;return 0;}
        if(LOWORD(wp)==IDCANCEL||LOWORD(wp)==104){DestroyWindow(hwnd);return 0;}
        break;
    }
    return DefWindowProcW(hwnd,msg,wp,lp);
}
// 分阶段定时器在模态循环内派发键盘消息；进入下一阶段后再观察焦点/动作次数，避免同一调用栈读到旧状态。
void CALLBACK Exercise(HWND,UINT,UINT_PTR timer,DWORD) {
    HWND hwnd=FindWindowW(L"CredLedgerModalKeyboardTest",nullptr);if(!hwnd)return;
    if(phase==0) {
        Check(HIWORD(SendMessageW(hwnd,DM_GETDEFID,0,0))==DC_HASDEFID&&
            LOWORD(SendMessageW(hwnd,DM_GETDEFID,0,0))==102,"Modal Enter must use its declared primary action");
        Check(GetPropW(GetDlgItem(hwnd,103),L"CredDanger")!=nullptr,"Danger action must have a distinct style");
        SendMessageW(GetDlgItem(hwnd,102),BM_SETSTYLE,BS_DEFPUSHBUTTON,TRUE);
        Check((GetWindowLongPtrW(GetDlgItem(hwnd,102),GWL_STYLE)&BS_TYPEMASK)==BS_OWNERDRAW,
            "Default-button navigation must preserve owner-drawn styles");
        SetWindowPos(hwnd,nullptr,0,0,cred::ui::theme::Px(400),cred::ui::theme::Px(300),SWP_NOMOVE|SWP_NOZORDER);
        SetFocus(GetDlgItem(hwnd,101));++phase;
        PostMessageW(GetDlgItem(hwnd,101),WM_KEYDOWN,VK_TAB,0);return;
    }
    if(phase==1) {
        Check(GetFocus()==GetDlgItem(hwnd,102),"Tab must move from the editor to the primary action");
        RECT button{},client{};GetWindowRect(GetFocus(),&button);GetClientRect(hwnd,&client);
        MapWindowPoints(HWND_DESKTOP,hwnd,reinterpret_cast<POINT*>(&button),2);
        Check(button.top>=0&&button.bottom<=client.bottom,"Keyboard focus must scroll a long form into view");
        ++phase;PostMessageW(GetFocus(),WM_KEYDOWN,VK_RETURN,0);return;
    }
    Check(primary_calls==1&&danger_calls==0,"Enter must invoke the primary action once without invoking danger");
    KillTimer(nullptr,timer);++phase;PostMessageW(GetFocus(),WM_KEYDOWN,VK_ESCAPE,0);
}
}
// 保存原焦点，单独创建测试 owner/按钮，RunModal 返回后销毁 owner 并在仍有效时恢复；子控件由父树销毁。
void TestUiSupport(HWND) {
    const auto original_focus=GetFocus();
    HWND owner=CreateWindowExW(0,L"STATIC",L"Synthetic modal host",WS_OVERLAPPEDWINDOW|WS_VISIBLE,
        0,0,500,400,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
    Check(owner!=nullptr,"Synthetic modal host failed");
    HWND anchor=cred::ui::controls::Button(owner,14900,L"Open tool");
    cred::ui::theme::Move(anchor,0,0,120,30);SetFocus(anchor);
    phase=primary_calls=danger_calls=0;
    Check(SetTimer(nullptr,0,30,Exercise)!=0,"Keyboard exercise timer failed");
    Check(cred::ui::RunModal(owner, L"CredLedgerModalKeyboardTest", Proc, L"Keyboard test", nullptr, cred::ui::ModalOptions{{500, 500, 0, 0}, true, 0, 800, cred::ui::ModalDraftOwner::Host, 0, IDCANCEL}),"Keyboard test modal failed");
    Check(phase==3&&IsWindowEnabled(owner)&&GetFocus()==anchor,"Esc must close the tool and restore its launch control's focus");
    DestroyWindow(owner);if(IsWindow(original_focus))SetFocus(original_focus);
    static_assert((cred::ui::controls::ConfirmWarning&MB_DEFMASK)==MB_DEFBUTTON2,
        "Mutation warning must default to Cancel");
}
