// 可选 Windows 隔离配置的管理侧 UI：收集计划并落 JSONL，经确认后启动提权 Apply；也可选现有受保护启动器。
// 脚本启动与结果分开：预览／应用回执和会话观察均在窗口内更新；关窗口不会结束工作会话。
#include "pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.h"
#include "pipeline/L2-Common/L2_3-FieldDialog.h"
#include "pipeline/L2-Common/L2_3-UiControls.h"
#include "pipeline/L2-Common/L2_3-WorkspaceContract.h"
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L2-Common/L2_2-Platform.h"
#include "pipeline/L3_5-Preferences/L4_5_1-UserConfig.h"
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include <shellapi.h>
#include <sddl.h>
#include <shlobj.h>
#include <sstream>
#include <fstream>
#include <algorithm>
#include <commctrl.h>
#include "pipeline/L2-Common/L2_3-UiModal.h"
#include "pipeline/L2-Common/L2_3-UiTheme.h"

namespace cred::ui {
namespace { bool ShowSetupReview(HWND owner,const std::filesystem::path& plan); }
// 先捕获发起者 SID/桌面/本地数据路径，提权使用其他管理员身份时仍把管理侧产物归原用户。
bool ShowIsolationSetup(HWND owner,const std::filesystem::path& folder){
    std::vector<ContractField> fields;auto draft=nlohmann::json{{"folder",folder.u8string()}};
    // 提权前捕获发起用户，避免管理员凭据改变桌面和启动器归属。
    HANDLE token=nullptr;DWORD bytes=0;std::string ownerSid;
    if(OpenProcessToken(GetCurrentProcess(),TOKEN_QUERY,&token)){
        GetTokenInformation(token,TokenUser,nullptr,0,&bytes);std::vector<unsigned char> info(bytes);
        if(GetTokenInformation(token,TokenUser,info.data(),bytes,&bytes)){LPWSTR sid=nullptr;
            if(ConvertSidToStringSidW(reinterpret_cast<TOKEN_USER*>(info.data())->User.Sid,&sid)){ownerSid=cred::wide_to_utf8(sid);LocalFree(sid);}}
        CloseHandle(token);
    }
    wchar_t desktop[MAX_PATH]{},data[MAX_PATH]{};
    if(ownerSid.empty()||FAILED(SHGetFolderPathW(nullptr,CSIDL_DESKTOPDIRECTORY|CSIDL_FLAG_DONT_VERIFY,nullptr,SHGFP_TYPE_CURRENT,desktop))||
       FAILED(SHGetFolderPathW(nullptr,CSIDL_LOCAL_APPDATA,nullptr,SHGFP_TYPE_CURRENT,data)))return false;
    draft["owner_sid"]=ownerSid;draft["owner_desktop"]=cred::wide_to_utf8(desktop);draft["owner_data"]=cred::wide_to_utf8(data);
    std::istringstream input(WorkspaceResource("setup_guide"));std::string line;
    while(std::getline(input,line))if(!line.empty()){
        const auto row=ParseWorkspaceJson(line);if(row.value("kind",std::string())!="isolation-field")continue;
        if(row.value("generated",false))continue;
        ContractField field;field.key=row.at("key");field.label={row["label"]["zh-CN"],row["label"]["en-US"]};field.type=row.value("type",std::string("string"));field.access=field.key=="folder"?"read_only":"editable";field.required=row.value("required",false);
        if(row.contains("options"))field.options=row["options"].get<std::vector<std::string>>();
        if(!draft.contains(field.key))draft[field.key]=row.value("default",nlohmann::json(""));fields.push_back(std::move(field));
    }
    nlohmann::json result;std::filesystem::path saved;
    if(!ShowFieldDialog(owner,locale::Text(L"ui.setup_isolation"),fields,&draft,result,[&](const auto& value){
        try{
        for(const auto& key:{"folder","gateway_config","project","editor"})if(!std::filesystem::u8path(cred::field_raw(value,key)).is_absolute())return std::string("absolute_paths_required");
        const auto root=DefaultUserConfigPath().parent_path()/"setup";std::filesystem::create_directories(root);
        saved=root/("isolation-"+std::to_string(GetTickCount64())+".jsonl");cred::FileContract contract;contract.file=saved.filename().u8string();contract.identity="id";contract.key_fields={"id"};
        auto record=value;record["v"]=3;record["id"]="isolation";std::string error;
        return cred::append_create(root,contract,record,error)?std::string():error;
        }catch(...){return std::string("setup_plan_write_failed");}
    }))return false;
    return ShowSetupReview(owner,saved);
}

namespace {
constexpr int DevelopmentList=16101,DevelopmentStart=16102,DevelopmentAdd=16103,DevelopmentClose=16104;
constexpr int DevelopmentStop=16106,DevelopmentRefresh=16107,DevelopmentStatus=16108;
// 模态调用栈拥有控制器和候选；异步子进程不持有 HWND，关窗只解除观察。
struct DevelopmentState {
    std::filesystem::path folder,root,plan;
    std::vector<std::pair<std::filesystem::path,std::wstring>> manifests;
    WorkspaceController controller;
    bool configure=false,setup=false,applied=false;
    ULONGLONG next_poll=0;
};
std::filesystem::path Selected(HWND hwnd,const DevelopmentState& state) {
    if(state.setup)return state.plan;
    const auto index=SendDlgItemMessageW(hwnd,DevelopmentList,LB_GETCURSEL,0,0);
    return index>=0&&static_cast<size_t>(index)<state.manifests.size()?state.manifests[index].first:std::filesystem::path{};
}
std::wstring StateLabel(const std::string& code) {
    for(const auto* known:{"stopped","running","starting","closing","still_running","unknown","needs_update","unmanaged","busy","planned","applied","needs_preparation"})
        if(code==known)return locale::Text(cred::utf8_to_wide("ui.development_state_"+code).c_str());
    return locale::Text(L"ui.development_state_unknown");
}
void RefreshDevelopment(HWND hwnd,DevelopmentState& state) {
    const auto& result=state.controller.result;
    const auto code=cred::json_string(result,"code");
    std::wstring detail=state.setup?locale::Text(L"ui.development_plan_help"):locale::Text(L"ui.development_session_help");
    const auto status=state.setup&&(code=="planned"||code=="applied")?code:cred::json_string(result,"state");
    detail+=L"\r\n\r\n"+StateLabel(state.controller.Busy()?"busy":status);
    detail+=L"\r\n"+cred::utf8_to_wide(code);
    if(code=="query_requires_login")detail+=L"\r\n"+locale::Text(L"ui.development_login_required");
    // 只显示列出的非秘密元数据；不会把脚本的任意 JSON 或客户端环境输出到界面。
    for(const auto* key:{"account","client","profile","folder","project","stage","receipt","acl_backup"}) {
        const auto value=cred::json_string(result,key);
        if(!value.empty())detail+=L"\r\n"+cred::utf8_to_wide(key)+L": "+cred::utf8_to_wide(value);
    }
    if(state.setup) {
        detail+=L"\r\n"+state.plan.wstring();
        if(code=="planned")detail+=L"\r\n\r\n"+locale::Text(L"ui.development_plan_ready");
        if(code=="applied") {state.applied=true;detail+=L"\r\n\r\n"+locale::Text(L"ui.development_applied");}
    }
    SetWindowTextW(GetDlgItem(hwnd,DevelopmentStatus),detail.c_str());
    const bool busy=state.controller.Busy();
    EnableWindow(GetDlgItem(hwnd,DevelopmentList),!busy);
    EnableWindow(GetDlgItem(hwnd,DevelopmentStart),!busy&&(state.setup?code=="planned":WorkspaceCanStart(result)));
    EnableWindow(GetDlgItem(hwnd,DevelopmentStop),!busy&&!state.setup&&WorkspaceCanClose(result));
    EnableWindow(GetDlgItem(hwnd,DevelopmentRefresh),!busy);
    EnableWindow(GetDlgItem(hwnd,DevelopmentAdd),!busy);
}
void BeginDevelopment(HWND hwnd,DevelopmentState& state,const std::string& operation) {
    const auto file=Selected(hwnd,state);
    if(file.empty())return;
    if(!state.setup&&(!cred::path_exists_without_reparse(file.parent_path())||!cred::path_exists_without_reparse(file))) {
        state.controller.result={{"ok",false},{"state","unknown"},{"code","manifest_unavailable"}};
    } else state.controller.Begin(file,operation);
    state.next_poll=GetTickCount64()+3000;
    RefreshDevelopment(hwnd,state);
}
void LayoutDevelopment(HWND hwnd){RECT area{};theme::ClientRect(hwnd,&area);const int width=theme::Logical(area.right),height=theme::Logical(area.bottom);
    theme::Move(GetDlgItem(hwnd,16105),24,20,width-48,64);
    theme::Move(GetDlgItem(hwnd,DevelopmentList),24,92,width-48,112);
    theme::Move(GetDlgItem(hwnd,DevelopmentStatus),24,216,width-48,height-328);
    controls::LayoutButtons(hwnd,{DevelopmentStart,DevelopmentStop,DevelopmentRefresh,DevelopmentAdd,DevelopmentClose},24,height-96,width-48,5);
}
LRESULT CALLBACK DevelopmentProc(HWND hwnd,UINT message,WPARAM wp,LPARAM lp){
    theme::DpiScope dpi(hwnd,message);auto* state=reinterpret_cast<DevelopmentState*>(GetWindowLongPtrW(hwnd,GWLP_USERDATA));
    switch(message){
    case WM_CREATE:{state=static_cast<DevelopmentState*>(reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams);SetWindowLongPtrW(hwnd,GWLP_USERDATA,reinterpret_cast<LONG_PTR>(state));
        controls::Label(hwnd,16105,locale::Text(state->setup?L"ui.development_plan_help":L"ui.development_choose"));const auto list=controls::Create(hwnd,L"LISTBOX",L"",DevelopmentList,WS_VISIBLE|WS_TABSTOP|WS_BORDER|LBS_NOTIFY|LBS_NOINTEGRALHEIGHT|WS_VSCROLL|WS_HSCROLL);
        if(state->setup)state->manifests.emplace_back(state->plan,state->plan.wstring());
        for(const auto& item:state->manifests)SendMessageW(list,LB_ADDSTRING,0,reinterpret_cast<LPARAM>(item.second.c_str()));
        if(state->manifests.size()==1)SendMessageW(list,LB_SETCURSEL,0,0);
        controls::Create(hwnd,L"EDIT",L"",DevelopmentStatus,WS_VISIBLE|WS_TABSTOP|WS_BORDER|WS_VSCROLL|ES_MULTILINE|ES_AUTOVSCROLL|ES_READONLY);
        controls::Button(hwnd,DevelopmentStart,locale::Text(state->setup?L"ui.development_apply":L"ui.development_start"),true);
        controls::Button(hwnd,DevelopmentStop,locale::Text(L"ui.development_stop"));
        controls::Button(hwnd,DevelopmentRefresh,locale::Text(L"ui.development_refresh"));
        controls::Button(hwnd,DevelopmentAdd,locale::Text(L"ui.development_add"));
        controls::Button(hwnd,DevelopmentClose,locale::Text(L"ui.development_close_window"));
        if(state->setup){ShowWindow(GetDlgItem(hwnd,DevelopmentStop),SW_HIDE);ShowWindow(GetDlgItem(hwnd,DevelopmentAdd),SW_HIDE);}
        LayoutDevelopment(hwnd);SetTimer(hwnd,1,200,nullptr);
        BeginDevelopment(hwnd,*state,state->setup?"Plan":"Status");return 0;
    }
    case WM_SIZE:LayoutDevelopment(hwnd);return 0;
    case WM_TIMER:
        // 轮询间隔从完成时计，跨账号登录较慢时仍给用户留下可操作的按钮时间。
        if(state->controller.Poll()){state->next_poll=GetTickCount64()+3000;RefreshDevelopment(hwnd,*state);}
        if(!state->setup&&!state->controller.Busy()&&GetTickCount64()>=state->next_poll)BeginDevelopment(hwnd,*state,"Status");
        return 0;
    case WM_DRAWITEM:if(theme::DrawButton(reinterpret_cast<DRAWITEMSTRUCT*>(lp)))return TRUE;break;
    case WM_COMMAND:
        if(LOWORD(wp)==DevelopmentClose||LOWORD(wp)==IDCANCEL){DestroyWindow(hwnd);return 0;}
        if(LOWORD(wp)==DevelopmentAdd){if(!state->setup&&!state->controller.Busy()){state->configure=true;DestroyWindow(hwnd);}return 0;}
        if(LOWORD(wp)==DevelopmentList&&HIWORD(wp)==LBN_SELCHANGE){BeginDevelopment(hwnd,*state,"Status");return 0;}
        if(LOWORD(wp)==DevelopmentRefresh){BeginDevelopment(hwnd,*state,state->setup?"Plan":"Status");return 0;}
        if(LOWORD(wp)==DevelopmentStop){
            if(!state->controller.Busy()&&WorkspaceCanClose(state->controller.result)&&
               MessageBoxW(hwnd,locale::Text(L"ui.development_stop_confirm").c_str(),locale::Text(L"ui.home_development").c_str(),controls::ConfirmWarning)==IDOK)
                BeginDevelopment(hwnd,*state,"Close");
            return 0;
        }
        if(LOWORD(wp)==DevelopmentStart){
            if(state->controller.Busy())return 0;
            if(state->setup){
                if(cred::json_string(state->controller.result,"code")=="planned")BeginDevelopment(hwnd,*state,"Apply");
            }else if(WorkspaceCanStart(state->controller.result))BeginDevelopment(hwnd,*state,"Start");
            return 0;
        }break;
    case WM_CLOSE:DestroyWindow(hwnd);return 0;
    case WM_DESTROY:KillTimer(hwnd,1);return 0;
    }return DefWindowProcW(hwnd,message,wp,lp);
}
bool ShowSetupReview(HWND owner,const std::filesystem::path& plan) {
    DevelopmentState state;state.setup=true;state.plan=plan;
    RECT area{};GetWindowRect(owner,&area);
    RunModal(owner, L"CredLedgerDevelopmentWorkspace", DevelopmentProc, locale::Text(L"ui.setup_apply_isolation"), &state, cred::ui::ModalOptions{{theme::Px(1000), theme::Px(640), area.left+24, area.top+24}, true, 0, 640, cred::ui::ModalDraftOwner::Host, 0, IDCANCEL});
    return state.applied;
}
}
// 只列出声明关联到当前凭证夹的 manager 清单；非链接检查和大小限制是本地筛选，不应扩写为完整 ACL 证明。
void ShowDevelopmentWorkspace(HWND owner,const std::filesystem::path& folder,const std::filesystem::path& launcher_root,WorkspaceController::Adapter adapter){
    DevelopmentState state;state.folder=folder;state.root=launcher_root;
    state.controller.test_adapter=std::move(adapter);
    try{if(cred::path_exists_without_reparse(launcher_root))for(const auto& entry:std::filesystem::directory_iterator(launcher_root)){
        const auto manifest=entry.path()/"manager.json",script=entry.path()/"Start-Client.ps1";
        if(!entry.is_directory()||!cred::path_exists_without_reparse(entry.path())||!cred::path_exists_without_reparse(manifest)||!cred::path_exists_without_reparse(script)||std::filesystem::file_size(manifest)>65536)continue;
        try{std::ifstream input(manifest);const auto row=nlohmann::json::parse(input);std::error_code error;
            if(!row.is_object()||cred::field_raw(row,"account").empty()||cred::field_raw(row,"profile").empty()||!row.contains("record")||!row["record"].is_object())continue;
            if(std::filesystem::equivalent(std::filesystem::u8path(cred::field_raw(row["record"],"folder")),folder,error)&&!error)state.manifests.emplace_back(manifest,cred::utf8_to_wide(cred::field_raw(row,"account")+" · "+cred::field_raw(row,"profile")));
        }catch(...){continue;}
    }}catch(...){MessageBoxW(owner,locale::Text(L"ui.development_invalid").c_str(),L"CredLedger",MB_OK|MB_ICONERROR);return;}
    if(state.manifests.empty()){ShowIsolationSetup(owner,folder);return;}
    std::sort(state.manifests.begin(),state.manifests.end());RECT area{};GetWindowRect(owner,&area);
    RunModal(owner, L"CredLedgerDevelopmentWorkspace", DevelopmentProc, locale::Text(L"ui.home_development"), &state, cred::ui::ModalOptions{{theme::Px(1000), theme::Px(640), area.left+24, area.top+24}, true, 0, 640, cred::ui::ModalDraftOwner::Host, 0, IDCANCEL});
    if(state.configure)ShowIsolationSetup(owner,folder);
}
}
