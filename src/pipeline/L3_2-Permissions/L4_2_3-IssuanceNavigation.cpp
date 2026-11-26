// 每次新授权都从未选择状态开始，让用户明确区分 AI 绑定与人类身份。
// 窗口只返回分流枚举，不预先创建草案或 grant，避免沿用上一次操作意图。
#include "pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.h"
#include "pipeline/L2-Common/L2_3-UiDialogSupport.h"
#include "pipeline/L2-Common/L2_3-UiLocale.h"
namespace cred::ui {
namespace {
// 默认 None；不能凭下拉框首项存在就隐式同意该主体。
struct State { IssuanceSubject subject=IssuanceSubject::None; };
void Layout(HWND hwnd) {
    RECT rc{};theme::ClientRect(hwnd,&rc);const int width=theme::Logical(rc.right);
    theme::Move(GetDlgItem(hwnd,15201),16,16,width-32,76);
    theme::Move(GetDlgItem(hwnd,15202),16,104,width-32,32);
    theme::Move(GetDlgItem(hwnd,15203),16,152,width-32,84);
    theme::Move(GetDlgItem(hwnd,IDOK),width-240,256,104,30);
    theme::Move(GetDlgItem(hwnd,IDCANCEL),width-120,256,104,30);
}
LRESULT CALLBACK Proc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp) {
    cred::ui::theme::DpiScope dpi(hwnd,msg);
    auto* state=reinterpret_cast<State*>(GetWindowLongPtrW(hwnd,GWLP_USERDATA));
    switch(msg) {
    case WM_CREATE:
        state=static_cast<State*>(reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams);
        SetWindowLongPtrW(hwnd,GWLP_USERDATA,reinterpret_cast<LONG_PTR>(state));
        controls::Label(hwnd,15201,locale::Text(L"ui.new_grant_choose_who_receives_access_the_issuer_approves_the_grant_the_s"));
        controls::Create(hwnd,WC_COMBOBOXW,L"",15202,WS_VISIBLE|WS_TABSTOP|CBS_DROPDOWNLIST);
        for(const auto& label:{locale::Text(L"ui.ai_subject_binding_run_device"),locale::Text(L"ui.human_subject_identity_node")})
            SendDlgItemMessageW(hwnd,15202,CB_ADDSTRING,0,reinterpret_cast<LPARAM>(label.c_str()));
        controls::Label(hwnd,15203,locale::Text(L"ui.choose_a_subject_type_the_previous_choice_is_never_reused_automatically_"));
        controls::Button(hwnd,IDOK,locale::Text(L"ui.continue"),true);
        controls::Button(hwnd,IDCANCEL,locale::Text(L"ui.cancel_1924c5f9"));EnableWindow(GetDlgItem(hwnd,IDOK),FALSE);
        Layout(hwnd);return 0;
    case WM_SIZE:Layout(hwnd);return 0;
    case WM_COMMAND:
        if(LOWORD(wp)==15202&&HIWORD(wp)==CBN_SELCHANGE) {
            const int choice=static_cast<int>(SendDlgItemMessageW(hwnd,15202,CB_GETCURSEL,0,0));
            EnableWindow(GetDlgItem(hwnd,IDOK),choice==0||choice==1);return 0;
        }
        if(LOWORD(wp)==IDOK&&state) {
            const int choice=static_cast<int>(SendDlgItemMessageW(hwnd,15202,CB_GETCURSEL,0,0));
            if(choice!=0&&choice!=1)return 0;
            state->subject=choice==0?IssuanceSubject::Ai:IssuanceSubject::Human;DestroyWindow(hwnd);return 0;
        }
        if(LOWORD(wp)==IDCANCEL){DestroyWindow(hwnd);return 0;}break;
    case WM_CLOSE:DestroyWindow(hwnd);return 0;
    }
    return DefWindowProcW(hwnd,msg,wp,lp);
}
}
// RunModal 内 State 存活；窗口关闭后只带出枚举，没有悬空控件或快照引用。
IssuanceSubject ChooseIssuanceSubject(HWND owner) {
    State state;RECT rc{};GetWindowRect(owner,&rc);
    RunModal(owner, L"CredLedgerIssuanceNavigation", Proc, locale::Text(L"ui.new_grant_choose_subject"), &state, cred::ui::ModalOptions{{theme::Px(660), theme::Px(350), rc.left+24, rc.top+24}, true, 0, 310, cred::ui::ModalDraftOwner::Host, 0, IDCANCEL});
    return state.subject;
}
}
