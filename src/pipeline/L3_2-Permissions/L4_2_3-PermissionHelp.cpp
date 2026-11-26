// 把动作和约束转为可读说明，并管理 tooltip 文本的稳定寿命。
// 这里只描述已有事件，不修改它，也不把“可读摘要”当作可执行授权判据。
#include "pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h"
#include "pipeline/L2-Common/L2_3-UiDialogSupport.h"
#include "pipeline/L2-Common/L2_3-UiLocale.h"

namespace cred::ui {
namespace {
using namespace dialog;
std::wstring Action(const std::string& value) {
    if(value=="read_metadata")return locale::Text(L"ui.read_approved_metadata");
    if(value=="use_credential")return locale::Text(L"ui.use_credential_e9db9783");
    if(value=="proxy_exec")return locale::Text(L"ui.execute_through_credledger");
    if(value=="read_secret")return locale::Text(L"ui.read_secret");
    if(value=="modify_resource")return locale::Text(L"ui.modify_resource");
    if(value=="modify_grant")return locale::Text(L"ui.manage_grants");
    return W(value);
}
void Layout(HWND hwnd) {
    RECT rc{};theme::ClientRect(hwnd,&rc);
    const int width=theme::Logical(rc.right),height=std::max(330,theme::Logical(rc.bottom));
    theme::Move(GetDlgItem(hwnd,14101),16,16,width-32,height-76);
    theme::Move(GetDlgItem(hwnd,14102),width-126,height-44,110,28);
}
LRESULT CALLBACK HelpProc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp) {
    cred::ui::theme::DpiScope dpi(hwnd,msg);
    switch(msg) {
    case WM_CREATE:
        controls::Create(hwnd,L"EDIT",PermissionConcepts(),14101,
            WS_VISIBLE|WS_TABSTOP|WS_VSCROLL|ES_MULTILINE|ES_READONLY);
        controls::Button(hwnd,14102,cred::ui::locale::Get(L"ui.close_help"),true);Layout(hwnd);return 0;
    case WM_SIZE:Layout(hwnd);return 0;
    case WM_HELP:SetFocus(GetDlgItem(hwnd,14101));return TRUE;
    case WM_COMMAND:
        if(LOWORD(wp)==14102||LOWORD(wp)==IDOK||LOWORD(wp)==IDCANCEL){DestroyWindow(hwnd);return 0;}
        break;
    case WM_CLOSE:DestroyWindow(hwnd);return 0;
    }
    return DefWindowProcW(hwnd,msg,wp,lp);
}
}
const wchar_t* PermissionConcepts() {
    return cred::ui::locale::Get(L"ui.resource_which_credential_device_app_or_game_receives_access_action_what");
}
// 未知动作保留稳定字面值供排查，不在帮助层猜测对应权限或静默映射成已知动作。
std::wstring PermissionActionsText(const std::vector<std::string>& values) {
    std::wstring text;for(const auto& value:values){if(!text.empty())text+=L"; ";text+=Action(value)+L" ("+W(value)+L")";}return text;
}
// 摘要用于人工理解；字段的空/不限语义要与机器子集判据同时阅读，不能只凭一句摘要比较授权。
std::wstring DescribePermission(const cred::GrantEvent& event) {
    const auto actions=PermissionActionsText(event.actions);
    const auto kind=cred::ui::locale::Get(L"ui.credential_6f499036");
    std::wstring text=
        cred::ui::locale::Get(L"ui.allow")+W(event.subject_id)+cred::ui::locale::Get(L"ui.on")+kind+L" "+W(event.resource_id)+L" "+actions+L"。";
    if(!event.constraints.operation_ids.empty()) {
        text+=cred::ui::locale::Get(L"ui.operations");
        for(size_t i=0;i<event.constraints.operation_ids.size();++i) {
            if(i)text+=L", ";
            const auto& operation=event.constraints.operation_ids[i];
            text+=operation=="http.request"?cred::ui::locale::Get(L"ui.http_request_http_request"):W(operation);
        }
        text+=std::wstring(cred::ui::locale::Get(L"ui.models"))+(event.constraints.models.empty()?cred::ui::locale::Get(L"ui.unrestricted_55726374"):dialog::JoinValues(event.constraints.models))+L"。";
    }else if(event.actions==std::vector<std::string>{"read_metadata"})text+=locale::Text(L"ui.metadata_access_does_not_call_an_operation_or_model");
    else text+=locale::Text(L"ui.no_operation_scope_is_listed_check_the_grant_details");
    return text;
}
void ShowPermissionConcepts(HWND owner) {
    RECT rc{};GetWindowRect(owner,&rc);
    RunModal(owner, L"CredLedgerPermissionHelp", HelpProc, cred::ui::locale::Get(L"ui.permission_concepts"), nullptr, cred::ui::ModalOptions{{theme::Px(740), theme::Px(390), rc.left+24, rc.top+24}, true, 0, 330, cred::ui::ModalDraftOwner::Host, 0, IDCANCEL});
}
// 控件长期借用提示字符串指针，所以先存到稳定容器，再把地址交 Windows。
void PermissionTooltips::Add(HWND owner,HWND control,const wchar_t* text) {
    if(!control)return;
    if(!window_) {
        window_=CreateWindowExW(WS_EX_TOPMOST,TOOLTIPS_CLASSW,nullptr,WS_POPUP|TTS_ALWAYSTIP|TTS_NOPREFIX,
            CW_USEDEFAULT,CW_USEDEFAULT,CW_USEDEFAULT,CW_USEDEFAULT,owner,nullptr,GetModuleHandleW(nullptr),nullptr);
        if(!window_)return;
        theme::Font(window_);
        SendMessageW(window_,TTM_SETMAXTIPWIDTH,0,theme::Px(460));
        SendMessageW(window_,TTM_SETDELAYTIME,TTDT_AUTOPOP,15000);
    }
    text_.emplace_back(text);
    TOOLINFOW tool{sizeof(tool)};tool.uFlags=TTF_IDISHWND|TTF_SUBCLASS;tool.hwnd=owner;
    tool.uId=reinterpret_cast<UINT_PTR>(control);tool.lpszText=text_.back().data();
    SendMessageW(window_,TTM_ADDTOOLW,0,reinterpret_cast<LPARAM>(&tool));
}
PermissionTooltips::~PermissionTooltips(){if(IsWindow(window_))DestroyWindow(window_);}
}
