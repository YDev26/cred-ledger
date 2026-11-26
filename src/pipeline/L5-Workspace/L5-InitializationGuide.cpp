// 唯一初始化向导管理选择/预览/创建状态；创建凭证夹、体验和跳过返回不同结果。
// State 由模态调用栈持有，窗口不 delete；浏览或关闭不等于完成，完成记录由宿主在实际打开成功后写入。
#include "pipeline/L5-Workspace/L5-InitializationGuide.h"
#include "pipeline/L5-Workspace/L5-WorkspaceSeed.h"
#include "pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.h"
#include "pipeline/L2-Common/L2_3-WorkspaceContract.h"
#include "pipeline/L2-Common/L2_3-FolderPicker.h"
#include "pipeline/L2-Common/L2_3-UiModal.h"
#include "pipeline/L2-Common/L2_3-UiControls.h"
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L2-Common/L2_3-UiTheme.h"
#include "pipeline/L2-Common/L2_2-Platform.h"
#include "pipeline/L2-Common/L2_1-FolderSupport.h"
#include <fstream>
#include <algorithm>
#include <commctrl.h>

namespace cred::ui {
namespace {
constexpr int Steps=16001,Description=16002,Action=16003,Existing=16004,Close=16005,Status=16006;
bool Terminal(const std::string& status){return status=="completed"||status=="skipped"||status=="existing_selected";}
std::string DefaultNote(const std::string& status){
    if(status=="completed")return "个人工作区创建并打开成功 / Personal workspace created and opened successfully.";
    if(status=="skipped")return "用户明确跳过教学 / User explicitly skipped the guide.";
    if(status=="existing_selected")return "已有工作区选择并打开成功 / Existing workspace selected and opened successfully.";
    if(status=="pending")return "教学尚未完成 / The guide has not been completed.";
    return "教学关闭、取消或操作失败，尚未完成 / Guide closed, cancelled or failed before completion.";
}
struct State {
    std::filesystem::path workspace,current;
    std::function<bool(HWND,std::filesystem::path&)> choose;
    GuideResult result;
    bool creating=false;
    int progress=0;
};
void Layout(HWND hwnd){
    RECT area{};theme::ClientRect(hwnd,&area);const int w=theme::Logical(area.right),h=theme::Logical(area.bottom),side=std::min(280,w/3);
    theme::Move(GetDlgItem(hwnd,Steps),20,20,side,h-100);theme::Move(GetDlgItem(hwnd,Description),side+40,20,w-side-60,h-160);
    theme::Move(GetDlgItem(hwnd,Status),side+40,h-132,w-side-60,44);
    theme::Move(GetDlgItem(hwnd,Action),20,h-64,(w-64)/3,44);theme::Move(GetDlgItem(hwnd,Existing),32+(w-64)/3,h-64,(w-64)/3,44);theme::Move(GetDlgItem(hwnd,Close),w-20-(w-64)/3,h-64,(w-64)/3,44);
}
void Select(HWND hwnd,State& state){
    const int selected=static_cast<int>(SendDlgItemMessageW(hwnd,Steps,LB_GETCURSEL,0,0));if(selected<0)return;
    const wchar_t* description=state.creating?(selected==0?L"ui.onboarding_location":selected==1?L"ui.onboarding_preview":L"ui.onboarding_after"):
        selected==0?L"ui.onboarding_create_intro":selected==1?L"ui.single_guide_existing_intro":selected==2?L"ui.onboarding_demo_intro":selected==3?L"ui.onboarding_skip_intro":L"ui.setup_isolation_changes";
    auto text=locale::Text(description);
    if(!state.workspace.empty())text+=L"\r\n\r\n"+locale::Text(L"ui.onboarding_location_label")+L"\r\n"+state.workspace.wstring();
    controls::SetText(GetDlgItem(hwnd,Description),text);
    controls::SetText(GetDlgItem(hwnd,Action),locale::Text(state.creating?(selected==2?L"ui.onboarding_create_now":L"ui.onboarding_next"):
        selected==0?L"ui.onboarding_create":selected==1?L"ui.workspace_open":selected==2?L"ui.onboarding_demo":selected==3?L"ui.onboarding_skip":L"ui.setup_isolation"));
    ShowWindow(GetDlgItem(hwnd,Existing),state.creating&&selected==0?SW_SHOW:SW_HIDE);
    controls::SetText(GetDlgItem(hwnd,Status),locale::Text(L"ui.onboarding_pending"));
}
void Choices(HWND hwnd,State& state){
    const auto list=GetDlgItem(hwnd,Steps);SendMessageW(list,LB_RESETCONTENT,0,0);
    const auto add=[&](const wchar_t* key){const auto label=locale::Text(key);SendMessageW(list,LB_ADDSTRING,0,reinterpret_cast<LPARAM>(label.c_str()));};
    if(state.creating){for(const auto* key:{L"ui.onboarding_step_location",L"ui.onboarding_step_preview",L"ui.onboarding_step_create"})add(key);}
    else{
        for(const auto* key:{L"ui.onboarding_choice_create",L"ui.single_guide_choice_existing",L"ui.single_guide_choice_demo",L"ui.single_guide_choice_skip"})add(key);
        if(!state.current.empty())add(L"ui.setup_isolation");
    }
    SendMessageW(list,LB_SETCURSEL,0,0);Select(hwnd,state);
}
// 已有效的目录与可新建空目录分开判定；拒绝模板目录作为个人工作区，取消保留未完成语义。
bool Pick(HWND hwnd,State& state,bool existing){
    std::filesystem::path folder;
    if(!(state.choose?state.choose(hwnd,folder):PickFolder(hwnd,locale::Get(existing?L"ui.workspace_open":L"ui.workspace_create"),folder))){state.result.note="文件夹选择已取消，教学未完成 / Folder selection cancelled; guide unfinished.";return false;}
    const auto credentials=WorkspaceCredentials(folder);const bool valid_existing=folder.is_absolute()&&!IsWorkspaceTemplate(folder)&&cred::load_folder(credentials).ok;
    if(valid_existing){state.workspace=folder;state.current=credentials;return true;}
    if(!existing&&CanCreateWorkspace(folder)){state.workspace=folder;state.current.clear();return true;}
    state.result.note="所选目录未通过工作区校验 / The selected folder failed workspace validation.";
    controls::SetText(GetDlgItem(hwnd,Description),locale::Text(existing?L"ui.workspace_open_help":L"ui.workspace_create_help")+L"\r\n\r\n"+folder.wstring());return false;
}
void ExistingResult(State& state){state.result={1,state.current,false,false,false,state.workspace,true,{}};}
LRESULT CALLBACK Proc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp){
    theme::DpiScope dpi(hwnd,msg);auto* state=reinterpret_cast<State*>(GetWindowLongPtrW(hwnd,GWLP_USERDATA));
    switch(msg){
    case WM_CREATE:
        state=static_cast<State*>(reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams);SetWindowLongPtrW(hwnd,GWLP_USERDATA,reinterpret_cast<LONG_PTR>(state));
        controls::Create(hwnd,L"LISTBOX",L"",Steps,WS_VISIBLE|WS_TABSTOP|WS_BORDER|LBS_NOTIFY|LBS_NOINTEGRALHEIGHT|WS_VSCROLL);
        controls::Create(hwnd,L"EDIT",L"",Description,WS_VISIBLE|WS_TABSTOP|ES_READONLY|ES_MULTILINE|WS_VSCROLL);
        controls::Label(hwnd,Status);controls::Button(hwnd,Action,L"",true);controls::Button(hwnd,Existing,locale::Text(L"ui.onboarding_change_folder"));controls::Button(hwnd,Close,locale::Text(L"ui.onboarding_later"));
        Choices(hwnd,*state);Layout(hwnd);return 0;
    case WM_SIZE:Layout(hwnd);return 0;
    case WM_DRAWITEM:if(theme::DrawButton(reinterpret_cast<DRAWITEMSTRUCT*>(lp)))return TRUE;break;
    case WM_CTLCOLORSTATIC:case WM_CTLCOLOREDIT:return theme::ControlColor(reinterpret_cast<HDC>(wp),reinterpret_cast<HWND>(lp));
    case WM_COMMAND:
        if(!state)break;
        if(LOWORD(wp)==Close||LOWORD(wp)==IDCANCEL){DestroyWindow(hwnd);return 0;}
        if(LOWORD(wp)==Steps&&HIWORD(wp)==LBN_SELCHANGE){
            if(state->creating&&SendDlgItemMessageW(hwnd,Steps,LB_GETCURSEL,0,0)>state->progress)SendDlgItemMessageW(hwnd,Steps,LB_SETCURSEL,state->progress,0);
            Select(hwnd,*state);return 0;
        }
        if(LOWORD(wp)==Existing&&state->creating){if(Pick(hwnd,*state,false))Select(hwnd,*state);return 0;}
        if(LOWORD(wp)==Action){
            const int selected=static_cast<int>(SendDlgItemMessageW(hwnd,Steps,LB_GETCURSEL,0,0));if(selected<0)return 0;
            if(!state->creating){
                if(selected==0){state->creating=true;Choices(hwnd,*state);return 0;}
                if(selected==1){if(Pick(hwnd,*state,true)){ExistingResult(*state);DestroyWindow(hwnd);}return 0;}
                if(selected==2){state->result.demo=true;DestroyWindow(hwnd);return 0;}
                if(selected==3){state->result.skipped=true;DestroyWindow(hwnd);return 0;}
                ShowIsolationSetup(hwnd,state->current);return 0;
            }
            if(selected==0&&state->workspace.empty()){if(!Pick(hwnd,*state,false))return 0;}
            if(selected<2){state->progress=std::max(state->progress,selected+1);SendDlgItemMessageW(hwnd,Steps,LB_SETCURSEL,selected+1,0);Select(hwnd,*state);return 0;}
            if(!state->current.empty()){ExistingResult(*state);DestroyWindow(hwnd);return 0;}
            std::string code;const auto credentials=state->workspace/"creds";
            if(!CanCreateWorkspace(state->workspace)||!CreateCredentialFolder(credentials,cred::executable_directory(),code)){
                state->result.note="凭证工作区创建失败，教学未完成 / Credential workspace creation failed; guide unfinished.";
                controls::SetText(GetDlgItem(hwnd,Description),locale::Text(L"ui.onboarding_creation_failed")+L"\r\n\r\n"+state->workspace.wstring());
                state->progress=0;SendDlgItemMessageW(hwnd,Steps,LB_SETCURSEL,0,0);controls::SetText(GetDlgItem(hwnd,Action),locale::Text(L"ui.onboarding_next"));ShowWindow(GetDlgItem(hwnd,Existing),SW_SHOW);return 0;
            }
            state->result={1,credentials,true,false,false,state->workspace,false,{}};DestroyWindow(hwnd);return 0;
        }break;
    case WM_CLOSE:DestroyWindow(hwnd);return 0;
    }return DefWindowProcW(hwnd,msg,wp,lp);
}
}
// 丢失、过大、损坏或未知状态均按未完成处理；仅明确的终态记录能关闭首次引导。
bool OnboardingNeedsGuide(const std::filesystem::path& path){
    try{
        std::error_code ec;if(std::filesystem::file_size(path,ec)>4096||ec)return true;
        std::ifstream input(path,std::ios::binary);std::string line,extra;if(!std::getline(input,line))return true;
        while(std::getline(input,extra))if(extra.find_first_not_of(" \t\r")!=std::string::npos)return true;
        const auto row=ParseWorkspaceJson(line);
        // 旧版四字段完成记录继续有效；新记录增加说明，未知／损坏记录始终视为未完成。
        if(!row.is_object()||(row.size()!=4&&row.size()!=5)||row.value("v",0)!=1||row.value("kind",std::string())!="onboarding"||row.value("generator",std::string())!="CredLedger")return true;
        if(row.size()==5&&(!row.contains("note")||!row["note"].is_string()||row["note"].get<std::string>().empty()||row["note"].get<std::string>().size()>1024))return true;
        return !Terminal(row.value("status",std::string()));
    }catch(...){return true;}
}
// 状态记录用文件锁和原子文本替换，写失败向调用者返回 false，不谎报教学完成。
bool SaveOnboardingState(const std::filesystem::path& path,const std::string& status,const std::string& note){
    if(path.empty()||!path.is_absolute()||(!Terminal(status)&&status!="pending"&&status!="record_failed")||note.size()>1024)return false;
    std::error_code ec;std::filesystem::create_directories(path.parent_path(),ec);if(ec)return false;
    cred::FolderWriteSession lock;std::string error;if(!lock.Acquire(path,error))return false;
    return cred::write_text_atomic(path,nlohmann::json{{"v",1},{"kind","onboarding"},{"generator","CredLedger"},{"status",status},{"note",note.empty()?DefaultNote(status):note}}.dump()+"\n",error);
}
GuideResult ShowInitializationGuide(HWND owner,const std::filesystem::path& folder,bool,const std::function<bool(HWND,std::filesystem::path&)>& choose){
    State state;state.choose=choose;state.workspace=folder;
    if(!folder.empty()){
        const auto credentials=WorkspaceCredentials(folder);
        if(!IsWorkspaceTemplate(folder)&&cred::load_folder(credentials).ok){state.current=credentials;if(credentials==folder&&folder.filename()=="creds"&&std::filesystem::is_directory(folder.parent_path()/"RunWorkspaces"))state.workspace=folder.parent_path();}
    }
    RECT area{};if(owner)GetWindowRect(owner,&area);
    RunModal(owner, L"CredLedgerInitializationGuide", Proc, locale::Text(L"ui.setup_wizard"), &state, cred::ui::ModalOptions{{theme::Px(1080), theme::Px(700), area.left+24, area.top+24}, true, 0, 560, cred::ui::ModalDraftOwner::Host, 0, IDCANCEL});
    return state.result;
}
}
