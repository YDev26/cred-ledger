// 偏好页将契约定义的两项完整快照投影到列表，再复用共享字段编辑器修改一个值。
// State 由页面分配/释放，session 借用主窗口会话；默认值按钮仅影响会话，保存/修复才写个人配置。
#include "pipeline/L3_5-Preferences/L4_5_1-UserConfig.h"
#include "pipeline/L2-Common/L2_1-EditorDraft.h"
#include "pipeline/L2-Common/L2_2-Platform.h"
#include "pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.h"
#include "pipeline/L2-Common/L2_3-WorkspaceFields.h"
#include "pipeline/L2-Common/L2_3-WorkspaceUi.h"
#include "pipeline/L2-Common/L2_3-UiControls.h"
#include "pipeline/L2-Common/L2_3-UiTheme.h"
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L2-Common/L2_3-UiModal.h"
#include "pipeline/L2-Common/L2_3-FieldDialog.h"
#include <commctrl.h>
namespace cred::ui {
namespace {
enum {Width=15901,Concepts,Edit,Defaults,Repair,Note,Path,List,Details};
struct State {WorkspaceSession* session;int selected=0;};
int PreferenceKind(int selected){return BuiltinWorkspaceContract("user_settings").fields.at(selected).key=="workspace.navigation_width"?0:1;}
std::wstring Value(const UserPreferences& value,int index){return PreferenceKind(index)==0?std::to_wstring(value.navigation_width):value.show_concepts?locale::Text(L"ui.expanded"):locale::Text(L"ui.collapsed");}
void DetailsText(HWND hwnd,State& state){
    const auto& field=BuiltinWorkspaceContract("user_settings").fields.at(state.selected);
    const auto defaults=ParseUserPreferences(WorkspaceResource("user_config"),"packaged_defaults");
    const auto source=state.session->preferences.exists?locale::Text(L"ui.user_snapshot_this_session"):locale::Text(L"ui.packaged_defaults_this_session");
    controls::SetText(GetDlgItem(hwnd,Details),field.label.Text()+L"\r\n\r\n"+
        locale::Text(L"ui.current")+Value(state.session->preferences.value,state.selected)+L"\r\n"+
        locale::Text(L"ui.default")+Value(defaults.value,state.selected)+L"\r\n"+
        locale::Text(L"ui.type")+cred::utf8_to_wide(field.type)+L"\r\n"+
        (field.bounded?locale::Text(L"ui.range")+std::to_wstring(field.minimum)+L"–"+std::to_wstring(field.maximum)+locale::Text(L"ui.logical_pixels"):locale::Text(L"ui.applies_to_new_permission_pages_f1_affects_only_the_current_page"))+L"\r\n\r\n"+
        locale::Text(L"ui.source_93783d60")+source+L"\r\n"+state.session->options.user_config_path.wstring());
}
void Refresh(HWND hwnd,State& state){
    std::vector<controls::RecordListRow> rows;int index=0;
    for(const auto& field:BuiltinWorkspaceContract("user_settings").fields){rows.push_back({index,{field.label.Text(),Value(state.session->preferences.value,index),state.session->preferences.exists?locale::Text(L"ui.user_session"):locale::Text(L"ui.default_session")}});++index;}
    controls::RenderRecordList(GetDlgItem(hwnd,List),rows,state.selected);DetailsText(hwnd,state);
    if(!state.session->preferences.ok)controls::SetText(GetDlgItem(hwnd,Note),locale::Text(L"ui.invalid_configuration_retained_use_session_defaults_or_explicitly_repair")+cred::utf8_to_wide(state.session->preferences.error));
}
// 编辑开始复制 expected；回调从完整旧值只改选中项，SaveUserConfig 成功后才替换 session 并通知宿主重排。
void EditPreference(HWND hwnd,State& state,bool repair){
    auto expected=state.session->preferences;
    const auto& field=BuiltinWorkspaceContract("user_settings").fields.at(state.selected);
    const bool width=PreferenceKind(state.selected)==0;
    nlohmann::json current={{field.key,width?nlohmann::json(expected.value.navigation_width):nlohmann::json(expected.value.show_concepts)}},result;
    const auto saved=ShowFieldDialog(hwnd,locale::Text(L"ui.edit_preference"),{field},&current,result,[&](const nlohmann::json& draft){
        auto value=expected.value;
        if(width)value.navigation_width=draft.at(field.key).get<int>();else value.show_concepts=draft.at(field.key).get<bool>();
        std::string error;
        if(!SaveUserConfig(state.session->options.user_config_path,expected,value,error,repair))return error;
        state.session->preferences=expected;return std::string();
    });
    if(saved){Refresh(hwnd,state);controls::SetText(GetDlgItem(hwnd,Note),locale::Text(L"ui.saved_concepts_preference_applies_to_new_permission_pages"));SendMessageW(GetParent(hwnd),kWorkspacePreferencesChanged,0,0);}
}
void Layout(HWND hwnd){
    RECT area{};GetClientRect(hwnd,&area);const int width=theme::Logical(area.right),height=theme::Logical(area.bottom);
    theme::Move(GetDlgItem(hwnd,Path),24,16,width-48,44);
    const int bottom=controls::LayoutButtons(hwnd,{Edit,Defaults,Repair},24,70,width-48,3);
    LayoutPrimaryPanel(hwnd,GetDlgItem(hwnd,List),GetDlgItem(hwnd,Details),bottom+8,90);theme::Move(GetDlgItem(hwnd,Note),24,height-76,width-48,64);
}
// 动作声明与回调在当前消息内匹配；默认值不是自动保存，repair 先明确确认也仍检查冲突。
std::vector<ContractActionBinding> SettingsActions(HWND hwnd,State& state){
    return {
        {"settings.edit",Edit,[&state,hwnd]{EditPreference(hwnd,state,false);},true},
        {"settings.defaults",Defaults,[&state,hwnd]{
            const auto defaults=ParseUserPreferences(WorkspaceResource("user_config"),"packaged_defaults");
            if(defaults.ok){state.session->preferences.value=defaults.value;Refresh(hwnd,state);controls::SetText(GetDlgItem(hwnd,Note),locale::Text(L"ui.using_session_defaults_no_file_written"));SendMessageW(GetParent(hwnd),kWorkspacePreferencesChanged,0,0);}
        }},
        {"settings.repair",Repair,[&state,hwnd]{
            if(MessageBoxW(hwnd,locale::Text(L"ui.open_explicit_repair_editor_saving_still_checks_external_changes").c_str(),L"CredLedger",MB_OKCANCEL|MB_ICONWARNING)==IDOK)EditPreference(hwnd,state,true);
        }}
    };
}
LRESULT CALLBACK Proc(HWND hwnd,UINT message,WPARAM wp,LPARAM lp){
    theme::DpiScope dpi(hwnd,message);auto* state=reinterpret_cast<State*>(GetWindowLongPtrW(hwnd,GWLP_USERDATA));
    switch(message){
    case WM_CREATE:{state=new State{static_cast<WorkspaceSession*>(reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams)};SetWindowLongPtrW(hwnd,GWLP_USERDATA,reinterpret_cast<LONG_PTR>(state));
        controls::Create(hwnd,L"EDIT",state->session->options.user_config_path.wstring(),Path,WS_VISIBLE|WS_TABSTOP|ES_READONLY|ES_AUTOHSCROLL);
        const auto list=controls::RecordList(hwnd,List,WS_HSCROLL,LVS_EX_LABELTIP);
        controls::AddColumn(list,0,theme::Px(280),locale::Text(L"ui.preference"));controls::AddColumn(list,1,theme::Px(160),locale::Text(L"ui.current_value"));controls::AddColumn(list,2,theme::Px(180),locale::Text(L"ui.source_6631ba48"));
        controls::Create(hwnd,L"EDIT",L"",Details,WS_VISIBLE|WS_TABSTOP|ES_READONLY|ES_MULTILINE|WS_VSCROLL);controls::Create(hwnd,L"EDIT",L"",Note,WS_VISIBLE|WS_TABSTOP|ES_READONLY|ES_MULTILINE|WS_VSCROLL);
        CreateContractActions(hwnd,BuiltinWorkspaceContract("user_settings"),SettingsActions(hwnd,*state));Refresh(hwnd,*state);Layout(hwnd);return 0;}
    case WM_NOTIFY:if(state&&reinterpret_cast<NMHDR*>(lp)->idFrom==List&&reinterpret_cast<NMHDR*>(lp)->code==LVN_ITEMCHANGED){const int selected=controls::SelectedRecord(GetDlgItem(hwnd,List));if(selected>=0){state->selected=selected;DetailsText(hwnd,*state);}}return 0;
    case WM_SIZE:if(state)Layout(hwnd);return 0;
    case WM_COMMAND:
        if(state&&DispatchContractAction(BuiltinWorkspaceContract("user_settings"),SettingsActions(hwnd,*state),LOWORD(wp)))return 0;
        break;
    case WM_NCDESTROY:delete state;SetWindowLongPtrW(hwnd,GWLP_USERDATA,0);break;
    }return DefWindowProcW(hwnd,message,wp,lp);
}
}
HWND CreateUserSettingsPage(HWND parent,WorkspaceSession& session){return CreateWorkspacePage(parent,L"CredLedgerUserSettings",Proc,&session);}
}
