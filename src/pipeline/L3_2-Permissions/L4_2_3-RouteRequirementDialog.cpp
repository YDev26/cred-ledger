// 收集路由前缀、主体/run/设备/凭证和模型，用共用规则校验格式并显示范围差异。
// 不打开用户网关配置，不解析认证材料，不探测网络；信息不完整明确表示未验证。
#include "pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.h"
#include "pipeline/L2-Common/L2_3-UiDialogSupport.h"
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include <sstream>
namespace cred::ui {
// 人类授权不适用 AI 路由对照；AI 结果只反映字段覆盖，实际有效期和绑定由运行入口验证。
std::wstring DescribeRoute(const cred::GrantEvent& event,const cred::RouteRequirement& r) {
    if(event.subject_type=="human")return locale::Text(L"ui.ai_route_check_not_applicable_to_a_human_subject_eb47a75c");
    const auto result=cred::check_route_scope(event,r);
    if(result.state==cred::RouteState::Unverified) return locale::Text(L"ui.route_unverified_requirements_or_target_models_are_incomplete_issuance_d");
    const auto label=cred::utf8_to_wide(r.prefix);
    if(result.state==cred::RouteState::Ready)return locale::Text(L"ui.scope_fits")+label+
        locale::Text(L"ui.user_supplied_requirements_expiry_binding_revision_model_and_runtime_che");
    std::wstring missing;
    for(const auto& item:result.missing){if(!missing.empty())missing+=L", ";missing+=cred::utf8_to_wide(item);}
    return locale::Text(L"ui.scope_does_not_fit_route")+label+locale::Text(L"ui.missing_mismatched")+missing;
}
namespace {
using namespace dialog;
struct State {cred::RouteRequirement draft;bool accepted=false;};
void Layout(HWND hwnd) {
    RECT rect{};theme::ClientRect(hwnd,&rect);const auto w=theme::Logical(rect.right);
    theme::Move(GetDlgItem(hwnd,15110),16,12,w-32,80);
    for(int i=0;i<6;++i){theme::Move(GetDlgItem(hwnd,15120+i),16,102+40*i,170,28);theme::Move(GetDlgItem(hwnd,15101+i),192,102+40*i,w-208,28);}
    theme::Move(GetDlgItem(hwnd,15111),16,350,w-32,60);
    theme::Move(GetDlgItem(hwnd,IDOK),w-236,420,104,30);theme::Move(GetDlgItem(hwnd,IDCANCEL),w-120,420,104,30);
}
LRESULT CALLBACK Proc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp) {
    cred::ui::theme::DpiScope dpi(hwnd,msg);
    auto* state=reinterpret_cast<State*>(GetWindowLongPtrW(hwnd,GWLP_USERDATA));
    switch(msg) {
    case WM_CREATE:{
        state=static_cast<State*>(reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams);SetWindowLongPtrW(hwnd,GWLP_USERDATA,reinterpret_cast<LONG_PTR>(state));
        controls::Label(hwnd,15110,locale::Text(L"ui.enter_route_metadata_only_never_paste_config_tokens_or_placeholders_requ"));
        const auto& r=state->draft;
        std::string models;for(const auto& m:r.models){if(!models.empty())models+=", ";models+=m;}
        const std::string values[]={r.prefix,r.subject_id,r.run_id,r.node_id,r.credential_id,models};
        const wchar_t* labels[]={L"路由 / Route (/cred/name)",L"AI 主体 / subject_id",L"运行 / Run ID",L"设备 / Device / node ID",L"凭证 / Credential ID",L"模型 / Models (, optional)"};
        for(int i=0;i<6;++i){controls::Label(hwnd,15120+i,labels[i]);const auto edit=controls::Create(hwnd,L"EDIT",W(values[i]),15101+i,WS_VISIBLE|WS_TABSTOP|WS_BORDER|ES_AUTOHSCROLL);SendMessageW(edit,EM_SETLIMITTEXT,i==5?2048:160,0);}
        controls::Label(hwnd,15111);controls::Button(hwnd,IDOK,locale::Text(L"ui.apply_requirements"),true);controls::Button(hwnd,IDCANCEL,locale::Text(L"ui.cancel_1924c5f9"));Layout(hwnd);return 0;}
    case WM_SIZE:Layout(hwnd);return 0;
    case WM_COMMAND:
        if(LOWORD(wp)==IDCANCEL){DestroyWindow(hwnd);return 0;}
        if(LOWORD(wp)==IDOK&&state) {
            cred::RouteRequirement r;
            r.prefix=cred::wide_to_utf8(ReadText(GetDlgItem(hwnd,15101)));r.subject_id=cred::wide_to_utf8(ReadText(GetDlgItem(hwnd,15102)));
            r.run_id=cred::wide_to_utf8(ReadText(GetDlgItem(hwnd,15103)));r.node_id=cred::wide_to_utf8(ReadText(GetDlgItem(hwnd,15104)));r.credential_id=cred::wide_to_utf8(ReadText(GetDlgItem(hwnd,15105)));
            auto model_text=cred::wide_to_utf8(ReadText(GetDlgItem(hwnd,15106)));std::replace(model_text.begin(),model_text.end(),',',' ');std::istringstream input(model_text);std::string model;while(input>>model)r.models.push_back(model);
// 全空允许清除手工需求；半填则拒绝，避免以部分信息得出误导性的 Ready。
            const bool empty=r.prefix.empty()&&r.subject_id.empty()&&r.run_id.empty()&&r.node_id.empty()&&r.credential_id.empty()&&r.models.empty();
            if(!empty&&!cred::valid_route_requirement(r)){SetText(GetDlgItem(hwnd,15111),locale::Text(L"ui.invalid_requirements_use_complete_ids_cred_name_and_concrete_model_ident"));return 0;}
            state->draft=std::move(r);state->accepted=true;DestroyWindow(hwnd);return 0;
        }break;
    case WM_CLOSE:DestroyWindow(hwnd);return 0;
    }
    return DefWindowProcW(hwnd,msg,wp,lp);
}
}
// 只有 accepted 才把局部 draft 移回调用者；关窗/取消不泄露半填写结果。
bool EditRouteRequirement(HWND owner,cred::RouteRequirement& requirement) {
    State state{requirement};RECT rect{};GetWindowRect(owner,&rect);
    RunModal(owner, L"CredLedgerRouteRequirementDialog", Proc, locale::Text(L"ui.route_scope_requirements_manual_metadata"), &state, cred::ui::ModalOptions{{theme::Px(820), theme::Px(510), rect.left+24, rect.top+24}, true, 0, 480, cred::ui::ModalDraftOwner::Host, IDOK, IDCANCEL});
    if(state.accepted)requirement=std::move(state.draft);return state.accepted;
}
}
