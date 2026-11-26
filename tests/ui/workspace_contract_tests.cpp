#include "pipeline/L2-Common/L2_3-UiModal.h"
// 工作区契约/偏好/共享编辑/关系投影/向导和原生 UI 的合成回归集合；main 用独立参数选择专题。
// 临时根使用 PID+单调 tick，固定 fixture 记录均虚构；UI/CAS/像素断言不等于真实账号/ACL/provider/多屏验收。
#include "pipeline/L3_5-Preferences/L4_5_1-UserConfig.h"
#include "WorkspaceTestHost.h"
#include "pipeline/L5-Workspace/L5-WorkspaceSeed.h"
#include "pipeline/L5-Workspace/L5-InitializationGuide.h"
#include "pipeline/L5-Workspace/L5-WelcomeUi.h"
#include "pipeline/L3_2-Permissions/L4_2_1-Grants.h"
#include "pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.h"
#include "pipeline/L1-Core/L1-Utc.h"
#include "UiTestWait.h"
#include <atomic>
#include <thread>
#include "pipeline/L2-Common/L2_3-WorkspaceFields.h"
#include "pipeline/L2-Common/L2_3-FieldDialog.h"
#include "pipeline/L2-Common/L2_1-FolderSupport.h"
#include "pipeline/L2-Common/L2_3-UiDialogSupport.h"
#include "pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.h"
#include "pipeline/L2-Common/L2_1-NetworkView.h"
#include "pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.h"
#include "pipeline/L2-Common/L2_3-WorkspaceUi.h"
#include "pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h"
#include "pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.h"
#include "pipeline/L2-Common/L2_3-UiControls.h"
#include "pipeline/L2-Common/L2_3-UiTheme.h"
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L3_1-Credentials/L4_1_3-FolderCommands.h"
#include "pipeline/L3_1-Credentials/L4_1_3-FolderUi.h"
#include "pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h"
#include "pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.h"
#include "pipeline/L3_2-Permissions/L4_2_3-PermissionDuration.h"
#include "pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.h"
#include "pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.h"
#include "pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.h"
#include "pipeline/L3_4-Git/L4_4_2-GitConfig.h"
#include "pipeline/L3_4-Git/L4_4_3-GitProjection.h"
#include "pipeline/L2-Common/L2_3-FolderDialogs.h"
#include "pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.h"
#include <ctime>
#include "pipeline/L2-Common/L2_3-AppCommands.h"
#include "pipeline/L2-Common/L2_3-AppActions.h"
#include "pipeline/L2-Common/L2_2-Platform.h"
#include <commctrl.h>
#include <objbase.h>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <sstream>
#include <set>

int RunWorkspaceRepaintProbe(bool strict);
int RunHomepageResizeProbe();
namespace {
using namespace cred::ui;
int checks=0;
bool trace_permission_checks=false;
// 只枚举本测试线程窗口，避免把同类名的用户程序当目标；需要就绪的场景还会额外检查 IsWindowVisible。
HWND FindTestWindow(const wchar_t* name,const wchar_t* title=nullptr){
    struct Search {const wchar_t* name;const wchar_t* title;HWND result=nullptr;} search{name,title};
    // 回归只寻找本测试线程窗口，不把用户同时打开的真实程序当作测试对象。
    EnumThreadWindows(GetCurrentThreadId(),[](HWND hwnd,LPARAM value)->BOOL{auto& state=*reinterpret_cast<Search*>(value);wchar_t type[160]{},text[1024]{};GetClassNameW(hwnd,type,160);if(state.title)GetWindowTextW(hwnd,text,1024);if(wcscmp(type,state.name)==0&&(!state.title||wcscmp(text,state.title)==0)){state.result=hwnd;return FALSE;}return TRUE;},reinterpret_cast<LPARAM>(&search));
    return search.result;
}
void Check(bool value,const char* message){++checks;if(trace_permission_checks)std::cerr<<"permission check "<<checks<<": "<<message<<"\n";if(!value){std::cerr<<"workspace check "<<checks<<": "<<message<<"\n";std::exit(1);}}
std::string Read(const std::filesystem::path& path){std::ifstream input(path,std::ios::binary);return {std::istreambuf_iterator<char>(input),{}};}
void Write(const std::filesystem::path& path,const std::string& bytes){std::ofstream output(path,std::ios::binary);output<<bytes;}
std::vector<nlohmann::json> Rows(const std::string& bytes);
std::string Lines(const std::vector<nlohmann::json>& rows);
void Preview(HWND window,const std::filesystem::path& path);
void Pump();
void ShowGuideTestWindow(HWND window){ShowWindow(window,SW_SHOW);SetWindowPos(window,nullptr,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE|SWP_SHOWWINDOW);Pump();}
// 单一教学只在首次核心操作触发；所有文件夹均为本测试生成的临时数据。
enum class GuideAction { Close, Create, Existing, Demo, Skip, FailedPick };
GuideAction guide_action=GuideAction::Close;
int guide_seen=0;
// timer 在唯一向导真正显示后执行一次；GuideAction 明确区分关闭/创建/已有/体验/跳过/失败，防止把浏览当完成。
void CALLBACK InspectSingleGuide(HWND,UINT,UINT_PTR timer,DWORD){
    const auto window=FindTestWindow(L"CredLedgerInitializationGuide");if(!window||!IsWindowVisible(window))return;
    KillTimer(nullptr,timer);++guide_seen;const auto list=GetDlgItem(window,16001);
    Check(SendMessageW(list,LB_GETCOUNT,0,0)>=4&&SendMessageW(list,LB_GETCURSEL,0,0)==0,"The single guide must default to Create and include Existing, Demo and Skip");
    Check(!IsWindowEnabled(GetWindow(window,GW_OWNER)),"The single guide must disable its owner");
    Check(!FindTestWindow(L"CredLedgerFirstRunGuide")&&!FindTestWindow(L"CredLedgerWorkspaceChooser"),"No second guide or startup chooser may exist");
    Check(!controls::ReadText(GetDlgItem(window,16002)).empty(),"The guide must explain the selected action");
    if(guide_action==GuideAction::Close){SendMessageW(window,WM_COMMAND,16005,0);return;}
    const auto select=[&](int value){SendMessageW(list,LB_SETCURSEL,value,0);SendMessageW(window,WM_COMMAND,MAKEWPARAM(16001,LBN_SELCHANGE),0);};
    const auto action=[&](){SendMessageW(window,WM_COMMAND,16003,0);};
    if(guide_action==GuideAction::Create){
        action();Check(SendMessageW(list,LB_GETCOUNT,0,0)==3,"Creation must continue within the same modal using three tutorial steps");
        select(2);Check(SendMessageW(list,LB_GETCURSEL,0,0)==0,"Unread tutorial steps must remain locked");
        action();Check(SendMessageW(list,LB_GETCURSEL,0,0)==1,"Successful location selection must advance to preview");
        action();Check(SendMessageW(list,LB_GETCURSEL,0,0)==2,"Preview must advance to explicit creation");action();
        Check(!IsWindow(window),"Successful creation must close the same guide");return;
    }
    select(guide_action==GuideAction::Existing||guide_action==GuideAction::FailedPick?1:guide_action==GuideAction::Demo?2:3);action();
    if(guide_action==GuideAction::FailedPick){Check(IsWindow(window),"Cancelled or invalid selection must leave the guide unfinished");SendMessageW(window,WM_COMMAND,16005,0);}
}
bool guide_checked=false;
void CALLBACK InspectHomeGuide(HWND,UINT,UINT_PTR timer,DWORD){
    const auto window=FindTestWindow(L"CredLedgerInitializationGuide",nullptr);if(!window)return;KillTimer(nullptr,timer);
    guide_checked=true;SendMessageW(window,WM_COMMAND,16005,0);
}
bool development_checked=false;
int development_scenario=0;
LRESULT CALLBACK ConfirmHomeStop(int code,WPARAM wp,LPARAM lp){if(code==HCBT_ACTIVATE){wchar_t name[32]{};GetClassNameW(reinterpret_cast<HWND>(wp),name,32);if(wcscmp(name,L"#32770")==0)PostMessageW(reinterpret_cast<HWND>(wp),WM_COMMAND,IDOK,0);}return CallNextHookEx(nullptr,code,wp,lp);}
void CALLBACK InspectDevelopmentWorkspace(HWND,UINT,UINT_PTR timer,DWORD){
    const auto window=FindTestWindow(L"CredLedgerDevelopmentWorkspace",nullptr);if(!window)return;KillTimer(nullptr,timer);
    Check(SendDlgItemMessageW(window,16101,LB_GETCOUNT,0,0)==1,"Development space must include only complete launchers for the selected credential folder");
    Check(SendDlgItemMessageW(window,16101,LB_GETCURSEL,0,0)==0,"One installed workspace may be selected without starting it");
    Check(!IsWindowEnabled(GetWindow(window,GW_OWNER)),"Workspace picker must disable its owner while open");
    development_checked=true;
    const auto start=GetDlgItem(window,16102),stop=GetDlgItem(window,16106);
    Check(!controls::ReadText(GetDlgItem(window,16108)).empty(),"Development status must explain the current observation");
    if(development_scenario==3){
        Check(!IsWindowEnabled(start)&&!IsWindowEnabled(stop),"Unknown workspace observation must disable both session actions");
        SendMessageW(window,WM_COMMAND,16102,0);SendMessageW(window,WM_COMMAND,16106,0);
    }else{
        Check(IsWindowEnabled(start)&&!IsWindowEnabled(stop),"Confirmed stopped workspace must allow only Start");
        if(development_scenario){
            SendMessageW(window,WM_COMMAND,16102,0);
            Check(IsWindow(window)&&!IsWindowEnabled(start)&&IsWindowEnabled(stop),"Start must retain the manager and show the observed running session");
            SendMessageW(window,WM_COMMAND,16102,0);
            if(development_scenario==1){
                const auto confirmation=SetWindowsHookExW(WH_CBT,ConfirmHomeStop,nullptr,GetCurrentThreadId());
                Check(confirmation!=nullptr,"Close-session confirmation hook must attach to this test thread");
                SendMessageW(window,WM_COMMAND,16106,0);UnhookWindowsHookEx(confirmation);
                Check(IsWindow(window)&&!IsWindowEnabled(start)&&IsWindowEnabled(stop),"Editor save prompt must leave the session running and the manager open");
                SendMessageW(window,WM_COMMAND,16107,0);
                Check(!IsWindowEnabled(start)&&IsWindowEnabled(stop),"Refreshing an editor awaiting save must not report stopped");
            }
        }
    }
    SendMessageW(window,WM_COMMAND,16104,0);
}
// 仅用同步观察替身驱动真实模态窗口，不启动 PowerShell、编辑器或真实隔离账号。
void DevelopmentTests(HWND owner,const std::filesystem::path& root,const std::filesystem::path& folder){
    const auto launcher_root=root/"isolated-launchers";
    for(const auto* name:{"matching","other-folder","incomplete"}){
        const auto directory=launcher_root/name;std::filesystem::create_directories(directory);
        const auto manifest=nlohmann::json{{"account","SyntheticAI"},{"profile",(root/"client").u8string()},
            {"record",{{"folder",std::string(name)=="other-folder"?root.u8string():folder.u8string()}}}};
        Write(directory/"manager.json",manifest.dump());
        if(std::string(name)!="incomplete")Write(directory/"Start-Client.ps1","throw 'Synthetic fixture must never execute'\n");
    }
    for(development_scenario=0;development_scenario<4;++development_scenario){
        int starts=0,closes=0,statuses=0;std::string state=development_scenario==3?"unknown":"stopped";
        development_checked=false;
        const auto timer=SetTimer(nullptr,0,20,InspectDevelopmentWorkspace);
        ShowDevelopmentWorkspace(owner,folder,launcher_root,[&](const auto& manifest,const auto& operation){
            Check(manifest==launcher_root/"matching"/"manager.json","Every session operation must use only the selected matching manifest");
            if(operation=="Start"){++starts;state="running";}
            else if(operation=="Close"){++closes;state="still_running";}
            else {Check(operation=="Status","Workspace picker must not apply configuration during session management");++statuses;}
            return nlohmann::json{{"ok",state!="unknown"},{"state",state},{"code",state=="still_running"?"save_pending":"synthetic_observation"},
                {"can_start",state=="stopped"},{"can_close",state=="running"||state=="still_running"}};
        });
        KillTimer(nullptr,timer);
        Check(development_checked&&IsWindowEnabled(owner),"Closing the workspace manager must restore its owner");
        Check(starts==(development_scenario==1||development_scenario==2?1:0),"Repeated Start and unknown status must not create another session");
        Check(closes==(development_scenario==1?1:0),"Closing the manager window must never request session termination");
        Check(statuses==(development_scenario==1?2:1),"Initial observation and explicit refresh must use Status");
    }
    const nlohmann::json stopped={{"ok",true},{"state","stopped"},{"can_start",true},{"can_close",false}};
    const nlohmann::json running={{"ok",true},{"state","running"},{"can_start",false},{"can_close",true}};
    Check(WorkspaceCanStart(stopped)&&!WorkspaceCanClose(stopped)&&!WorkspaceCanStart(running)&&WorkspaceCanClose(running),"Capabilities must match confirmed stopped or running state");
    auto preparation=stopped;preparation["state"]="needs_preparation";
    Check(WorkspaceCanStart(preparation)&&!WorkspaceCanClose(preparation),"Initial helper preparation may start only through the checked runtime");
    preparation["state"]="unknown";
    Check(!WorkspaceCanStart(preparation),"Unknown state cannot become startable even with a true capability flag");
    for(const auto& invalid:{nlohmann::json(),nlohmann::json::array(),nlohmann::json(4),nlohmann::json("running")}){
        Check(!WorkspaceCanStart(invalid)&&!WorkspaceCanClose(invalid),"Malformed observation objects must fail closed");
    }
    for(const auto& invalid:{nlohmann::json(),nlohmann::json::array(),nlohmann::json::object(),nlohmann::json(4),nlohmann::json(true)}){
        auto bad_start=stopped,bad_close=running;bad_start["state"]=invalid;bad_close["state"]=invalid;
        Check(!WorkspaceCanStart(bad_start)&&!WorkspaceCanClose(bad_close),"Malformed state types must fail closed without throwing");
    }
    for(const auto* key:{"ok","can_start","state"}){auto incomplete=stopped;incomplete.erase(key);Check(!WorkspaceCanStart(incomplete),"Start requires explicit typed capability and state");}
    for(const auto* key:{"ok","can_close","state"}){auto incomplete=running;incomplete.erase(key);Check(!WorkspaceCanClose(incomplete),"Close requires explicit typed capability and state");}
}
std::filesystem::path module_test_root;
int module_form_ticks=0;
HHOOK module_prompt_hook=nullptr;
LRESULT CALLBACK DiscardModulePrompt(int code,WPARAM wp,LPARAM lp){
    if(code==HCBT_ACTIVATE){wchar_t name[32]{};GetClassNameW(reinterpret_cast<HWND>(wp),name,32);
        if(wcscmp(name,L"#32770")==0)PostMessageW(reinterpret_cast<HWND>(wp),WM_COMMAND,IDNO,0);}
    return CallNextHookEx(module_prompt_hook,code,wp,lp);
}
void CALLBACK FillWorkspaceModuleForm(HWND,UINT,UINT_PTR timer,DWORD){
    const auto dialog=FindTestWindow(L"CredLedgerCredRecordDialog");if(!dialog)return;
    if(module_form_ticks++>40){
        std::cerr<<"AI Workspace form save feedback: "<<cred::wide_to_utf8(controls::ReadText(GetDlgItem(dialog,12004)))<<"\n";
        SendMessageW(dialog,WM_CLOSE,0,0);KillTimer(nullptr,timer);return;
    }
    if(module_form_ticks>1)return;
    Check(controls::ReadText(GetDlgItem(dialog,12206)).empty(),"Multiple gateway configs must require an explicit choice, never the first directory entry");
    SetWindowTextW(GetDlgItem(dialog,12200),L"Synthetic AI workspace");
    SetWindowTextW(GetDlgItem(dialog,12204),(module_test_root/"project").c_str());
    SetWindowTextW(GetDlgItem(dialog,12205),(module_test_root/"Code.exe").c_str());
    SetWindowTextW(GetDlgItem(dialog,12206),(module_test_root/"proxy.jsonl").c_str());
    SetWindowTextW(GetDlgItem(dialog,12209),L"synthetic-model");
    SendMessageW(dialog,WM_COMMAND,12001,0);
}
// 用脚本替身只验证页面接线；文件与 manifest 都在独占临时根，绝不请求真实账号或 ACL。
void WorkspaceModuleTests(HWND owner,const std::filesystem::path& root,const std::filesystem::path& folder){
    module_test_root=root;std::filesystem::create_directories(folder);
    Write(folder/"folder-contract.jsonl",R"({"v":1,"kind":"folder-contract","file":"accounts.jsonl","label":"Accounts","identity":"app","key_fields":["id"],"secret_fields":["secret-*"],"defaults":{"v":3,"entity":"app","state":"active"}})" "\n");
    Write(folder/"accounts.jsonl","");
    const auto config=root/"RunWorkspaces"/"ai_workspace",launcher=root/"launchers";
    // 两个仅供选择测试的配置；不启动代理，也不把目录枚举顺序当用户意图。
    const auto proxies=config.parent_path()/"credential_proxy";std::filesystem::create_directories(proxies);
    Write(proxies/"folder-contract.jsonl",R"({"v":1,"kind":"folder-contract","file":"proxy-*.jsonl","label":"Proxy","identity":"id","key_fields":["id"]})" "\n");
    Write(proxies/"proxy-first.jsonl",R"({"id":"first","v":3})" "\n");
    Write(proxies/"proxy-second.jsonl",R"({"id":"second","v":3})" "\n");
    int plans=0,applies=0,statuses=0,accounts=0,windows=0;
    bool account_on=false,window_on=false;
    const auto manifest=launcher/"synthetic"/"manager.json";
    std::filesystem::create_directories(manifest.parent_path());
    Write(manifest,nlohmann::json{{"account","CredAISynthetic"},{"profile",(root/"profile").u8string()},
        {"record",{{"folder",folder.u8string()}}}}.dump());
    const auto view=CreateDevelopmentView(owner,folder,config,launcher,[&](const auto&,const std::string& operation){
        if(operation=="Plan"){++plans;return nlohmann::json{{"ok",true},{"code","planned"},{"profile",(root/"profile").u8string()},
            {"password_action","generate_on_apply"}};}
        if(operation=="Apply"){++applies;return nlohmann::json{{"ok",true},{"code","applied"},{"manifest",manifest.u8string()},
            {"profile",(root/"profile").u8string()}};}
        if(operation=="Status")++statuses;
        if(operation=="AccountStart") {++accounts;account_on=true;}
        if(operation=="WindowStart") {++windows;window_on=true;}
        return nlohmann::json{{"protocol",2},{"ok",true},{"code","session_verified"},
            {"state",window_on?"running":"stopped"},{"window_state",window_on?"running":"stopped"},
            {"account_state",account_on?"signed_in":"signed_out"},{"can_start",!window_on},
            {"can_close",window_on},{"can_account_start",!account_on},{"can_account_stop",account_on}};
    });
    Check(view!=nullptr,"AI Workspace must create an in-page native view");MoveWindow(view,0,0,1150,740,TRUE);ShowWindow(view,SW_SHOW);
    RECT list_rect{},new_rect{},edit_rect{},more_rect{},refresh_rect{},window_rect{};
    GetWindowRect(GetDlgItem(view,17401),&list_rect);GetWindowRect(GetDlgItem(view,17402),&new_rect);
    GetWindowRect(GetDlgItem(view,17403),&edit_rect);GetWindowRect(GetDlgItem(view,17404),&more_rect);
    GetWindowRect(GetDlgItem(view,17409),&refresh_rect);GetWindowRect(GetDlgItem(view,17407),&window_rect);
    Check(new_rect.bottom<=list_rect.top&&edit_rect.bottom<=list_rect.top&&more_rect.bottom<=list_rect.top,
        "New, Edit and More must remain visible above the list without overlap");
    Check(refresh_rect.bottom<=window_rect.top,"Refresh and dual capsules must occupy separate action rows");
    Check(SendMessageW(view,kWorkspaceLeave,0,0)==FALSE,"Browsing an empty AI Workspace must not lock navigation");
    Check(statuses==0&&plans==0&&applies==0,"Browsing must not request system or runtime operations");
    module_form_ticks=0;module_prompt_hook=SetWindowsHookExW(WH_CBT,DiscardModulePrompt,nullptr,GetCurrentThreadId());
    const auto timer=SetTimer(nullptr,0,20,FillWorkspaceModuleForm);
    SendMessageW(view,WM_COMMAND,17402,0);KillTimer(nullptr,timer);
    UnhookWindowsHookEx(module_prompt_hook);module_prompt_hook=nullptr;
    const auto loaded=cred::load_folder(config);const auto* file=cred::find_folder_file(loaded,"workspaces.jsonl");
    Check(loaded.ok&&file&&file->current_rows.size()==1,"New configuration must persist in the selected workspace JSONL folder");
    const auto& saved=file->current_rows.front().obj;
    Write(manifest,nlohmann::json{{"account",cred::field_raw(saved,"account")},{"profile",(root/"profile").u8string()},
        {"record",{{"folder",folder.u8string()}}}}.dump());
    Check(!cred::field_raw(saved,"account_id").empty()&&!cred::field_raw(saved,"device_id").empty()&&
        !cred::field_raw(saved,"ai_identity_id").empty(),"First-user stable account and reference IDs must be generated without manual commands");
    Check(saved.value("desktop_shortcut",false)&&saved.value("create_account",false),"First-user shortcut and account creation must default on");
    Check(GetWindowLongPtrW(GetDlgItem(view,17407),GWL_STYLE)&BS_OWNERDRAW,"VS Code action must render as a capsule");
    Check(GetWindowLongPtrW(GetDlgItem(view,17408),GWL_STYLE)&BS_OWNERDRAW,"ACL account action must render as a capsule");
    SendMessageW(view,WM_COMMAND,17405,0);Check(plans==1&&IsWindowEnabled(GetDlgItem(view,17406)),"Plan success must enable Apply without system mutation");
    SendMessageW(view,WM_COMMAND,17406,0);Check(applies==1,"Apply must use the selected saved plan through the controller adapter");
    SendMessageW(view,WM_COMMAND,17409,0);Check(statuses>=1,"Applied configuration must query actual runtime state");
    SendMessageW(view,WM_COMMAND,17408,0);Check(accounts==1&&windows==0,"ACL capsule must establish account session without opening VS Code");
    SendMessageW(view,WM_COMMAND,17407,0);Check(windows==1,"VS Code capsule must open only the selected window");
    const auto preview=std::filesystem::path(__FILE__).parent_path().parent_path().parent_path()/"build/ai-workspace-module-preview/native-module.bmp";
    std::filesystem::create_directories(preview.parent_path());UpdateWindow(view);Preview(view,preview);
    DestroyWindow(view);
}
void CALLBACK DismissHomepageWarning(HWND,UINT,UINT_PTR timer,DWORD){
    const auto dialog=FindTestWindow(L"#32770",L"CredLedger");if(!dialog)return;KillTimer(nullptr,timer);
    std::cerr<<"Observed ambiguous relay warning\n";SendMessageW(dialog,WM_CLOSE,0,0);
}
LRESULT CALLBACK RecordHomepageAction(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp,UINT_PTR id,DWORD_PTR data){
    if(msg==WM_GETMINMAXINFO){const auto result=DefSubclassProc(hwnd,msg,wp,lp);reinterpret_cast<MINMAXINFO*>(lp)->ptMaxTrackSize={4096,4096};return result;}
    if(data&&(msg==WM_COMMAND||msg==kProxyToggle)){reinterpret_cast<std::vector<int>*>(data)->push_back(msg==kProxyToggle?kProxyToggle:LOWORD(wp));return 0;}
    return DefSubclassProc(hwnd,msg,wp,lp);
}
void CheckHomepageInteraction(){
    const auto app=CreateWindowExW(0,L"STATIC",L"Synthetic homepage viewport",WS_OVERLAPPEDWINDOW,0,0,1440,960,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
    std::vector<int> actions;SetWindowSubclass(app,RecordHomepageAction,702,reinterpret_cast<DWORD_PTR>(&actions));
    // 独立原生容器隔离后台监视器裁剪；下方真实工作区用例继续验证实际路由。
    theme::UpdateDpi(app,96);const auto home=CreateWelcomeView(app);MoveWindow(home,0,0,1440,960,TRUE);ShowWindow(home,SW_SHOW);ShowWindow(app,SW_SHOWNOACTIVATE);Pump();
    theme::DpiScope dpi(home);
    const auto bounds=[&](HWND button){RECT r{};GetWindowRect(button,&r);MapWindowPoints(HWND_DESKTOP,home,reinterpret_cast<POINT*>(&r),2);return r;};
    const auto click=[&](HWND button,POINT point,int command){
        const auto r=bounds(button);POINT parent{r.left+point.x,r.top+point.y};
        const auto hit=ChildWindowFromPointEx(home,parent,CWP_SKIPINVISIBLE|CWP_SKIPDISABLED);
        if(hit!=button)std::cerr<<"Homepage hit mismatch: expected "<<GetDlgCtrlID(button)<<" actual "<<GetDlgCtrlID(hit)<<" point "<<parent.x<<","<<parent.y<<" bounds "<<r.left<<","<<r.top<<","<<r.right<<","<<r.bottom<<"\n";
        Check(hit==button,"Visible row hit must resolve to its native button");
        const auto count=actions.size();SendMessageW(button,WM_LBUTTONDOWN,MK_LBUTTON,MAKELPARAM(point.x,point.y));SendMessageW(button,WM_LBUTTONUP,0,MAKELPARAM(point.x,point.y));Pump();
        Check(actions.size()==count+1&&actions.back()==command,"A native row click must dispatch exactly its existing action");
    };
    for(const int command:{static_cast<int>(IDM_OPEN_CRED_FOLDER),static_cast<int>(IDM_PERMISSIONS),static_cast<int>(IDM_GATEWAY),static_cast<int>(IDM_GIT_HELPER),kWorkspaceDevelopment}){
        const auto button=GetDlgItem(home,command);const auto r=bounds(button);const int height=r.bottom-r.top,width=r.right-r.left;
        for(const POINT point:{POINT{theme::Px(24),height/2},POINT{theme::Px(80),height-theme::Px(16)},POINT{width-theme::Px(18),theme::Px(8)}})click(button,point,command);
        SetFocus(button);const auto count=actions.size();SendMessageW(button,WM_KEYDOWN,VK_SPACE,0);SendMessageW(button,WM_KEYUP,VK_SPACE,0);Pump();
        Check(actions.size()==count+1&&actions.back()==command,"Space must activate the same native feature action");
        SendMessageW(button,WM_KEYDOWN,VK_RETURN,0);Pump();Check(actions.size()==count+2&&actions.back()==command,"Enter must activate the same native feature action");
    }
    const auto setup=GetDlgItem(home,kWorkspaceSetup);
    SendMessageW(setup,WM_MOUSEMOVE,0,MAKELPARAM(12,12));Check(GetPropW(setup,L"CredHover")!=nullptr,"Setup must enter hover state");
    wchar_t capture[32768]{};if(GetEnvironmentVariableW(L"CRED_UI_PREVIEW_DIR",capture,32768)){
        std::filesystem::create_directories(capture);SendMessageW(setup,WM_MOUSELEAVE,0,0);SetFocus(app);
        Preview(home,std::filesystem::path(capture)/L"homepage-wide.bmp");SendMessageW(setup,WM_MOUSEMOVE,0,MAKELPARAM(12,12));Preview(home,std::filesystem::path(capture)/L"setup-hover.bmp");
        SendMessageW(setup,WM_MOUSELEAVE,0,0);const auto row=GetDlgItem(home,IDM_PERMISSIONS);SendMessageW(row,WM_MOUSEMOVE,0,MAKELPARAM(12,12));Preview(home,std::filesystem::path(capture)/L"feature-row-hover.bmp");SendMessageW(row,WM_MOUSELEAVE,0,0);SetFocus(app);
    }
    SendMessageW(setup,WM_MOUSELEAVE,0,0);Check(!GetPropW(setup,L"CredHover"),"Setup hover must clear on pointer leave");
    for(int id:{kWorkspaceSetup,7030,7031,7032,7033}){const auto button=GetDlgItem(home,id);Check(GetWindowLongPtrW(button,GWL_STYLE)&WS_TABSTOP,"Guide entry must remain keyboard reachable");click(button,{theme::Px(12),theme::Px(12)},kWorkspaceSetup);}
    const auto toggle=GetDlgItem(home,kProxyToggle);const auto toggle_bounds=bounds(toggle);
    click(toggle,{(toggle_bounds.right-toggle_bounds.left)/2,(toggle_bounds.bottom-toggle_bounds.top)/2},kProxyToggle);
    SendMessageW(home,kWorkspaceRefresh,0,1);const auto pending_count=actions.size();SendMessageW(toggle,BM_CLICK,0,0);Pump();
    Check(!IsWindowEnabled(toggle)&&actions.size()==pending_count,"Pending relay must reject repeated toggle activation");SendMessageW(home,kWorkspaceRefresh,0,0);
    const auto before=bounds(GetDlgItem(home,IDM_GATEWAY)),exit_before=bounds(GetDlgItem(home,7002));
    const auto setup_before=bounds(setup),step_before=bounds(GetDlgItem(home,7030));
    MoveWindow(home,0,0,1440,1200,TRUE);Pump();const auto setup_tall=bounds(setup),step_tall=bounds(GetDlgItem(home,7030));
    Check(setup_tall.top>setup_before.top&&setup_tall.bottom-setup_tall.top>setup_before.bottom-setup_before.top&&step_tall.bottom-step_tall.top>step_before.bottom-step_before.top,
        "Height growth alone must expand left guide controls and spacing");
    if(capture[0])Preview(home,std::filesystem::path(capture)/L"homepage-tall.bmp");
    MoveWindow(home,0,0,1920,1200,TRUE);Pump();const auto after=bounds(GetDlgItem(home,IDM_GATEWAY)),exit_after=bounds(GetDlgItem(home,7002));
    Check(after.right-after.left>before.right-before.left&&exit_after.top>exit_before.top,"Larger viewport must expand feature width and move footer down");
    if(capture[0])Preview(home,std::filesystem::path(capture)/L"homepage-wide-expanded.bmp");
    const auto expanded=GetDlgItem(home,IDM_GATEWAY);click(expanded,{theme::Px(24),(after.bottom-after.top)/2},IDM_GATEWAY);
    MoveWindow(home,0,0,800,2000,TRUE);Pump();const auto narrow=bounds(GetDlgItem(home,IDM_OPEN_CRED_FOLDER)),step=bounds(GetDlgItem(home,7033));
    Check(narrow.left==step.left-(step.right-step.left+theme::Px(27))*3&&narrow.top>step.bottom,"Narrow layout must stack features below the guide steps");
    RemoveWindowSubclass(app,RecordHomepageAction,702);DestroyWindow(app);Pump();
}
// 注入临时偏好/选夹与 runtime 替身，核对启动不执行服务、首页导航/胶囊命中与固定高度变更；真实安装不在此证明。
void HomepageTests(const std::filesystem::path& root){
    WorkspaceOptions options;options.user_config_path=root/"settings.jsonl";options.workspace_root=root/"workspaces";
    const auto app=CreateAppWindow(GetModuleHandleW(nullptr),cred::AppContext{},options);Check(app!=nullptr,"Homepage must create without a credential source");
    MoveWindow(app,0,0,theme::Px(1440),theme::Px(960),TRUE);ShowGuideTestWindow(app);KillTimer(app,92);
    const auto session=reinterpret_cast<WorkspaceSession*>(GetPropW(app,L"CredWorkspaceSession"));const auto home=session->pages[0];
    CheckHomepageInteraction();
    auto& runtime=*reinterpret_cast<ProxyRuntime*>(GetPropW(app,L"CredProxyRuntime"));
    reinterpret_cast<AiAccessTray*>(GetPropW(app,L"CredProxyTray"))->test_shell=[](DWORD,auto*){return true;};
    std::atomic<int> starts{0},stops{0};std::atomic<bool> running{false};
    runtime.test_adapter=[&](const auto&,const auto& operation){if(operation=="Start"){++starts;running=true;}if(operation=="Stop"){++stops;running=false;}return ProxyObservation{true,running,true,running?"running":"stopped"};};
    for(const int command:{static_cast<int>(IDM_OPEN_CRED_FOLDER),static_cast<int>(IDM_PERMISSIONS),static_cast<int>(IDM_GATEWAY),static_cast<int>(IDM_GIT_HELPER),kWorkspaceDevelopment})Check(IsWindowVisible(GetDlgItem(home,command))&&(GetWindowLongPtrW(GetDlgItem(home,command),GWL_STYLE)&WS_TABSTOP),"All five feature entries must be visible keyboard buttons");
    for(const auto command:{kProxyToggle,static_cast<UINT>(kWorkspaceDevelopment)}){
        guide_checked=false;SetTimer(nullptr,0,20,InspectHomeGuide);
        if(command==kProxyToggle)SendMessageW(app,kProxyToggle,0,0);else SendMessageW(app,WM_COMMAND,command,0);
        Check(guide_checked&&session->active==0&&starts==0&&stops==0,"Unconfigured actions must open setup without service operations");
    }
    const auto folder=root/"credentials";std::string code;Check(CreateCredentialFolder(folder,cred::executable_directory(),code),"Homepage fixture must create an empty synthetic source");session->folders[1]=folder;
    const auto proxies=options.workspace_root/"credential_proxy";std::filesystem::create_directories(proxies.parent_path());std::filesystem::copy(WorkspaceTemplateFolder("credential_proxy"),proxies,std::filesystem::copy_options::recursive);
    const auto config=proxies/"proxy.jsonl";
    const nlohmann::json value={{"v",3},{"id","proxy"},{"rev",1},{"op","create"},{"updated_ts","2026-11-23T00:00:00Z"},{"listen","127.0.0.1:4011"},{"folder",folder.u8string()},{"routes",nlohmann::json::array({{{"prefix","/synthetic"},{"service_id","synthetic-service"},{"credential_id","synthetic-key"},{"placeholder","SYNTHETIC-HOME"},{"enforce_auth",false}}})}};
    Write(config,value.dump()+"\n");Check(cred::validate_gateway_config(value,code),"Synthetic relay must meet the real configuration contract");const auto before=Read(config);
    SendMessageW(app,WM_COMMAND,IDM_GATEWAY,0);Check(session->feature==3&&starts==0&&stops==0,"Relay title must browse configuration without starting it");SendMessageW(app,WM_COMMAND,kWorkspaceHome,0);
    SendMessageW(app,kProxyToggle,0,0);WaitUi([&]{runtime.Tick();return starts==1&&!runtime.Busy();},"Homepage relay start timed out");SendMessageW(app,WM_TIMER,92,0);
    Check(runtime.Selected()&&runtime.Selected()->config==config&&runtime.Running()&&session->active==0,"One configured relay must start through the existing runtime and stay home");
    Check(controls::ReadText(GetDlgItem(home,kProxyToggle))==locale::Text(L"ui.proxy_toggle_on"),"Capsule must show confirmed runtime state");
    const auto confirmation=SetWindowsHookExW(WH_CBT,ConfirmHomeStop,nullptr,GetCurrentThreadId());SendMessageW(app,kProxyToggle,0,0);UnhookWindowsHookEx(confirmation);WaitUi([&]{runtime.Tick();return stops==1&&!runtime.Busy();},"Homepage relay stop timed out");SendMessageW(app,WM_TIMER,92,0);
    Check(!runtime.Running()&&Read(config)==before,"Runtime operations must preserve configuration revisions");
    DevelopmentTests(app,root,folder);
    Check(starts==1&&stops==1&&!std::filesystem::exists(options.user_config_path),"Development session actions must not write preferences or run a relay");
    wchar_t capture[32768]{};if(GetEnvironmentVariableW(L"CRED_UI_PREVIEW_DIR",capture,32768)){
        SetWindowSubclass(app,RecordHomepageAction,702,0);
        std::filesystem::create_directories(capture);SendMessageW(app,WM_DPICHANGED,MAKELONG(96,96),0);MoveWindow(app,0,0,1440,960,TRUE);SendMessageW(app,WM_COMMAND,kWorkspaceHome,0);session->history.clear();SendMessageW(app,WM_SIZE,0,0);ShowWindow(GetDlgItem(app,kWorkspaceBack),SW_HIDE);
        Preview(app,std::filesystem::path(capture)/L"homepage-native.bmp");
        const auto setup=GetDlgItem(home,kWorkspaceSetup),row=GetDlgItem(home,IDM_PERMISSIONS);
        SendMessageW(setup,WM_MOUSEMOVE,0,MAKELPARAM(12,12));SendMessageW(row,WM_MOUSEMOVE,0,MAKELPARAM(12,12));Preview(app,std::filesystem::path(capture)/L"homepage-hover.bmp");
        SendMessageW(setup,BM_SETSTATE,TRUE,0);Preview(app,std::filesystem::path(capture)/L"homepage-pressed.bmp");SendMessageW(setup,BM_SETSTATE,FALSE,0);
        SendMessageW(setup,WM_MOUSELEAVE,0,0);SendMessageW(row,WM_MOUSELEAVE,0,0);MoveWindow(app,0,0,1920,1200,TRUE);Pump();Preview(app,std::filesystem::path(capture)/L"homepage-expanded.bmp");MoveWindow(app,0,0,1440,960,TRUE);Pump();RemoveWindowSubclass(app,RecordHomepageAction,702);
    }
    DestroyWindow(app);Pump();
    // 每个代理文件只有一个实例；以两份合法配置构造选择歧义，不用同文件多实例的非法输入。
    auto duplicate=value;duplicate["id"]="second-proxy";Write(proxies/"proxy-second.jsonl",duplicate.dump()+"\n");options.credential_directory=folder;
    const auto ambiguous=CreateAppWindow(GetModuleHandleW(nullptr),cred::AppContext{},options);const auto ambiguous_session=reinterpret_cast<WorkspaceSession*>(GetPropW(ambiguous,L"CredWorkspaceSession"));
    auto& ambiguous_runtime=*reinterpret_cast<ProxyRuntime*>(GetPropW(ambiguous,L"CredProxyRuntime"));int calls=0;ambiguous_runtime.test_adapter=[&](const auto&,const auto&){++calls;return ProxyObservation{true,false,true,"stopped"};};
    SetTimer(nullptr,0,20,DismissHomepageWarning);SendMessageW(ambiguous,kProxyToggle,0,0);
    Check(calls==0&&!ambiguous_runtime.Selected()&&ambiguous_session->feature==3,"Ambiguous relay configurations must open configuration without guessing a target");
    DestroyWindow(ambiguous);Pump();std::cout<<"Homepage action checks passed: "<<checks<<"\n";
}

void GuideCommand(HWND app,int command,GuideAction action,bool expected=true){
    guide_action=action;const auto previous=guide_seen;const auto timer=SetTimer(nullptr,0,20,InspectSingleGuide);
    SendMessageW(app,WM_COMMAND,command,0);KillTimer(nullptr,timer);Pump();
    Check(guide_seen-previous==(expected?1:0),expected?"Core operation must open exactly one guide":"Completed state or active demo must not reopen the guide");
    Check(IsWindowEnabled(app),"Closing the guide must restore its owner");
}
nlohmann::json GuideRecord(const std::filesystem::path& path){
    const auto rows=Rows(Read(path));Check(rows.size()==1,"Onboarding JSONL must contain one current record");
    Check(rows.front().contains("note")&&rows.front()["note"].is_string()&&!rows.front()["note"].get<std::string>().empty(),"Each onboarding outcome must have a nonempty human-readable note");return rows.front();
}
void CheckRecord(const std::filesystem::path& path,const std::string& status){Check(GuideRecord(path).value("status",std::string())==status,"Onboarding must record the actual outcome");}
std::set<std::string> Children(const std::filesystem::path& folder){std::set<std::string> result;for(const auto& item:std::filesystem::directory_iterator(folder))result.insert(item.path().filename().u8string());return result;}
std::map<std::filesystem::path,std::string> Snapshot(const std::filesystem::path& folder){std::map<std::filesystem::path,std::string> result;for(const auto& item:std::filesystem::recursive_directory_iterator(folder))if(item.is_regular_file())result[item.path().lexically_relative(folder)]=Read(item.path());return result;}
void CALLBACK InspectHomeStartup(HWND,UINT,UINT_PTR timer,DWORD){
    const auto app=FindTestWindow(L"CredLedgerCredentialApp");if(!app)return;KillTimer(nullptr,timer);
    const auto session=reinterpret_cast<WorkspaceSession*>(GetPropW(app,L"CredWorkspaceSession"));
    Check(session&&session->active==0&&session->folder.empty(),"Normal startup must show Home without selecting data");
    Check(!FindTestWindow(L"CredLedgerInitializationGuide")&&!FindTestWindow(L"CredLedgerFirstRunGuide")&&!FindTestWindow(L"CredLedgerWorkspaceChooser"),"Startup must not open a guide or workspace chooser");DestroyWindow(app);
}
struct GuideLeaveProbe {int calls=0;bool reject=false;};
LRESULT CALLBACK ProbeGuideLeave(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp,UINT_PTR,DWORD_PTR data){
    auto& probe=*reinterpret_cast<GuideLeaveProbe*>(data);
    if(msg==kWorkspaceLeave&&++probe.calls>1&&probe.reject)return TRUE;
    return DefSubclassProc(hwnd,msg,wp,lp);
}
int guide_folder_creations=0,guide_reject_creation=0,guide_failure_dialogs=0;
bool guide_reject_navigation=false;
HWND guide_disabled_owner=nullptr,guide_pending_page=nullptr,guide_dismissed_dialog=nullptr;
void CALLBACK CloseGuideCreationError(HWND window,UINT,UINT_PTR timer,DWORD){
    KillTimer(window,timer);
    if(!IsWindow(window))return;
    // MessageBox 的初始化钩子早于其模态循环；等下一条timer后再点击真实默认按钮。
    std::cerr<<"guide rollback: clicking initialized creation-error OK button\n"<<std::flush;
    SetActiveWindow(window);
    if(const auto button=GetDlgItem(window,IDOK))SendMessageW(button,BM_CLICK,0,0);
    if(IsWindow(window)){
        const bool ended=EndDialog(window,IDOK)!=FALSE;
        std::cerr<<"guide rollback: creation-error EndDialog="<<ended<<"\n"<<std::flush;
    }
    if(const auto guide=FindTestWindow(L"CredLedgerInitializationGuide")){
        std::cerr<<"guide rollback: cancelling remaining guide after expected creation failure\n"<<std::flush;
        PostMessageW(guide,WM_COMMAND,16005,0);
    }
}
void DismissGuideCreationError(HWND window){
    if(guide_reject_creation!=1||window==guide_dismissed_dialog)return;
    wchar_t name[128]{},title[256]{};GetClassNameW(window,name,128);GetWindowTextW(window,title,256);
    if(std::wstring(name)!=L"#32770"||std::wstring(title)!=locale::Text(L"ui.credledger"))return;
    guide_dismissed_dialog=window;++guide_failure_dialogs;
    std::cerr<<"guide rollback: dismissing expected folder creation error\n"<<std::flush;
    Check(SetTimer(window,706,20,CloseGuideCreationError)!=0,"Creation-error dialog must schedule a post-initialization close");
}
LRESULT CALLBACK ProbeGuideDialog(int code,WPARAM wp,LPARAM lp){
    if(code>=0){
        const auto& message=*reinterpret_cast<CWPSTRUCT*>(lp);
        if(message.message==WM_INITDIALOG)DismissGuideCreationError(message.hwnd);
        if(message.message==WM_NCDESTROY&&message.hwnd==guide_dismissed_dialog)std::cerr<<"guide rollback: creation-error dialog destroyed\n"<<std::flush;
    }
    return CallNextHookEx(nullptr,code,wp,lp);
}
LRESULT CALLBACK ProbeGuideCreation(int code,WPARAM wp,LPARAM lp){
    wchar_t name[128]{};if(code==HCBT_CREATEWND||code==HCBT_ACTIVATE)GetClassNameW(reinterpret_cast<HWND>(wp),name,128);
    if(code==HCBT_CREATEWND&&std::wstring(name)==L"CredLedgerCredFolderView"){
        std::cerr<<"guide rollback: candidate creation "<<guide_folder_creations+1<<"\n"<<std::flush;
        if(++guide_folder_creations==guide_reject_creation)return 1;
        if(guide_reject_navigation){guide_pending_page=reinterpret_cast<HWND>(wp);guide_disabled_owner=reinterpret_cast<CBT_CREATEWNDW*>(lp)->lpcs->hwndParent;EnableWindow(guide_disabled_owner,FALSE);}
    }
    if(code==HCBT_DESTROYWND&&reinterpret_cast<HWND>(wp)==guide_pending_page){EnableWindow(guide_disabled_owner,TRUE);guide_disabled_owner=nullptr;guide_pending_page=nullptr;}
    if(code==HCBT_ACTIVATE)DismissGuideCreationError(reinterpret_cast<HWND>(wp));
    return CallNextHookEx(nullptr,code,wp,lp);
}
// 独立线程在20秒后结束本测试进程；即使UI消息泵卡住也不会依赖模态timer自救。
struct GuideTestDeadline {
    HANDLE finished=CreateEventW(nullptr,TRUE,FALSE,nullptr);
    std::atomic<int> scenario{-1},stage{0};
    std::thread worker;
    GuideTestDeadline(){
        Check(finished!=nullptr,"Guide rollback watchdog must allocate its completion event");
        worker=std::thread([this]{if(WaitForSingleObject(finished,20000)==WAIT_TIMEOUT){
            std::cerr<<"guide rollback: 20s watchdog expired; scenario="<<scenario.load()<<" stage="<<stage.load()<<"\n"<<std::flush;
            TerminateProcess(GetCurrentProcess(),124);
        }});
    }
    ~GuideTestDeadline(){SetEvent(finished);worker.join();CloseHandle(finished);}
    void Progress(int next_scenario,int next_stage,const char* message){scenario=next_scenario;stage=next_stage;std::cerr<<"guide rollback: scenario="<<next_scenario<<" stage="<<next_stage<<" "<<message<<"\n"<<std::flush;}
};
// 仅拒绝合成页面离开/创建；失败不得把新目录与仍显示的旧页面混合，也不得消耗导航历史。
void GuideRollbackTests(const std::filesystem::path& root){
    GuideTestDeadline deadline;deadline.Progress(-1,0,"preparing synthetic folders");
    const auto original=root/"original",selected=root/"selected",executable=cred::executable_directory();std::string code;
    Check(CreateCredentialFolder(original/"creds",executable,code)&&CreateCredentialFolder(selected/"creds",executable,code),"Guide rollback fixtures must create synthetic sources");
    Check(PrepareWorkspaceFiles(original/"creds",original/"RunWorkspaces",executable,code)&&PrepareWorkspaceFiles(selected/"creds",selected/"RunWorkspaces",executable,code),"Guide rollback fixtures must prepare feature directories");
    const auto helpers=selected/"RunWorkspaces"/"git_assistant"/"helpers.jsonl";const auto valid_helpers=Read(helpers);
    for(int scenario=0;scenario<5;++scenario){
        deadline.Progress(scenario,1,"creating original workspace window");
        Write(helpers,scenario==2?"{broken}\n":valid_helpers);
        WorkspaceOptions options;options.user_config_path=root/("settings-"+std::to_string(scenario))/"user.jsonl";
        options.credential_directory=original/"creds";options.workspace_directory=original;options.workspace_root=original/"RunWorkspaces";options.permissions_directory=options.workspace_root/"permissions_management";
        int errors=0;options.show_folder_error=[&](HWND,const std::wstring&){++errors;};options.choose_folder=[&](HWND,std::filesystem::path& folder){folder=selected;return true;};
        Check(SaveOnboardingState(options.user_config_path.parent_path()/"onboarding.jsonl","existing_selected"),"Rollback fixture must start with completed onboarding");
        const auto app=CreateAppWindow(GetModuleHandleW(nullptr),cred::AppContext{},options);Check(app!=nullptr,"Rollback fixture must create its app");ShowGuideTestWindow(app);
        const auto session=reinterpret_cast<WorkspaceSession*>(GetPropW(app,L"CredWorkspaceSession"));SendMessageW(app,WM_COMMAND,IDM_GIT_HELPER,0);
        // 空 Git 夹具按正式投影显示未归属设备组，原始 helpers.jsonl 不是页面集合键。
        Check(session->feature==2&&FolderCollections(session->pages[1])==std::vector<std::string>{"unscoped.jsonl"}&&SelectFolderCollection(session->pages[1],"unscoped.jsonl"),"Rollback fixture must show the original unscoped Git collection");
        const WorkspaceSession before=*session;const auto old_bytes=Snapshot(original);const auto onboarding=Read(options.user_config_path.parent_path()/"onboarding.jsonl");
        GuideLeaveProbe leave{0,scenario==0};Check(SetWindowSubclass(before.pages[1],ProbeGuideLeave,704,reinterpret_cast<DWORD_PTR>(&leave))!=FALSE,"Rollback fixture must intercept page leave");
        guide_folder_creations=0;guide_reject_creation=scenario==1?1:0;guide_failure_dialogs=0;guide_reject_navigation=scenario==3;guide_dismissed_dialog=nullptr;
        const auto hook=SetWindowsHookExW(WH_CBT,ProbeGuideCreation,nullptr,GetCurrentThreadId());Check(hook!=nullptr,"Rollback fixture must intercept candidate creation");
        const auto dialog_hook=SetWindowsHookExW(WH_CALLWNDPROC,ProbeGuideDialog,nullptr,GetCurrentThreadId());Check(dialog_hook!=nullptr,"Rollback fixture must close the expected creation-error dialog at initialization");
        deadline.Progress(scenario,2,"opening guide and applying selection");
        GuideCommand(app,kWorkspaceSetup,GuideAction::Existing);UnhookWindowsHookEx(dialog_hook);UnhookWindowsHookEx(hook);
        deadline.Progress(scenario,3,"checking preserved state");
        if(IsWindow(before.pages[1]))RemoveWindowSubclass(before.pages[1],ProbeGuideLeave,704);
        if(scenario<4){
            Check(session->options.credential_directory==before.options.credential_directory&&session->options.workspace_directory==before.options.workspace_directory&&session->options.workspace_root==before.options.workspace_root&&session->options.permissions_directory==before.options.permissions_directory&&session->options.user_config_path==before.options.user_config_path,"Failed guide must preserve all workspace option paths");
            Check(session->folder==before.folder&&session->folders==before.folders&&session->pages==before.pages&&session->focus==before.focus&&session->active==before.active&&session->feature==before.feature&&session->object==before.object&&session->collections==before.collections,"Failed guide must preserve current page, folder associations and selection");
            Check(IsWindow(before.pages[1])&&IsWindowVisible(before.pages[1])&&CurrentCredentialFolder(before.pages[1])==before.folder&&CurrentFolderCollection(before.pages[1])=="unscoped.jsonl","Failed guide must keep the original live page and collection");
            Check(session->history.size()==before.history.size(),"Failed guide must preserve history length");
            for(size_t i=0;i<before.history.size();++i){const auto& a=session->history[i];const auto& b=before.history[i];Check(a.index==b.index&&a.folder==b.folder&&a.binding==b.binding&&a.feature==b.feature&&a.collections==b.collections&&a.source==b.source,"Failed guide must preserve every history entry");}
            for(size_t i=0;i<before.positions.size();++i)Check(session->positions[i].x==before.positions[i].x&&session->positions[i].y==before.positions[i].y,"Failed guide must preserve cached scroll positions");
            Check(Read(options.user_config_path.parent_path()/"onboarding.jsonl")==onboarding,"Failed change must preserve completed onboarding bytes");
            Check(scenario==0?leave.calls==2&&guide_folder_creations==0:scenario==1?guide_folder_creations==1&&guide_failure_dialogs==1:scenario==2?errors==1&&guide_folder_creations==0:guide_folder_creations==1&&!guide_pending_page&&IsWindowEnabled(app),"Each failure must reach its intended rejection without replacing the old page");
        }else{
            Check(guide_folder_creations==1&&session->feature==2&&session->folder==selected/"RunWorkspaces"/"git_assistant"&&session->folders[1]==selected/"creds"&&!IsWindow(before.pages[1]),"Successful guide must commit one final feature page and release the old page");
            Check(session->history.size()==before.history.size()+1&&session->history.back().folder==before.folder&&session->history.back().feature==before.feature,"Successful guide must retain the original context in history");
        }
        Check(Snapshot(original)==old_bytes,"Guide changes must preserve original workspace data");DestroyWindow(app);Pump();deadline.Progress(scenario,4,"complete");
    }
    std::cout<<"Guide rollback checks passed: "<<checks<<"\n";
}
// 覆盖完成状态记录与目录字节快照；取消、体验、失败不冒充完成，已有数据不得被向导覆盖。
void SingleGuideTests(const std::filesystem::path& root){
    const auto executable=cred::executable_directory();std::string code;const int commands[]={IDM_OPEN_CRED_FOLDER,IDM_GIT_HELPER,IDM_GATEWAY,IDM_PERMISSIONS};
    const auto record=root/"state"/"onboarding.jsonl";Check(OnboardingNeedsGuide(record),"Missing record must remain unfinished");
    for(const auto* status:{"pending","record_failed","completed","skipped","existing_selected"}){
        Check(SaveOnboardingState(record,status),"Known onboarding outcomes must be writable");CheckRecord(record,status);
        Check(OnboardingNeedsGuide(record)==(std::string(status)=="pending"||std::string(status)=="record_failed"),"Only terminal onboarding outcomes suppress auto teaching");
    }
    Write(record,"{\"v\":1,\"kind\":\"onboarding\",\"generator\":\"CredLedger\",\"status\":\"completed\"}\n");Check(!OnboardingNeedsGuide(record),"Legacy completed records must remain valid");
    for(const auto& bytes:{std::string("broken"),std::string(4097,'x'),std::string("{\"v\":1,\"kind\":\"onboarding\",\"generator\":\"CredLedger\",\"status\":\"completed\",\"note\":\"\"}\n")}){Write(record,bytes);Check(OnboardingNeedsGuide(record),"Malformed, oversized or empty-note state must remain unfinished");}
    const auto blocked=root/"blocked";Write(blocked,"not a directory");Check(!SaveOnboardingState(blocked/"onboarding.jsonl","completed")&&OnboardingNeedsGuide(blocked/"onboarding.jsonl"),"A failed state write must not suppress the guide");
    WorkspaceOptions startup;startup.select_workspace=true;startup.user_config_path=root/"startup"/"settings.jsonl";
    const auto startup_timer=SetTimer(nullptr,0,100,InspectHomeStartup);Check(RunApplication(GetModuleHandleW(nullptr),SW_SHOW,cred::AppContext{},startup)==0,"Home-only startup must exit normally");KillTimer(nullptr,startup_timer);Pump();Check(!std::filesystem::exists(root/"startup"),"Startup alone must not create personal data or state");
    for(int feature=0;feature<4;++feature){
        WorkspaceOptions options;options.select_workspace=true;options.user_config_path=root/("cancel-"+std::to_string(feature))/"settings.jsonl";
        const auto app=CreateAppWindow(GetModuleHandleW(nullptr),cred::AppContext{},options);Check(app!=nullptr,"Core-click fixture must open");ShowGuideTestWindow(app);
        const auto session=reinterpret_cast<WorkspaceSession*>(GetPropW(app,L"CredWorkspaceSession"));
        const auto home=session->pages[0];Check(GetDlgItem(home,kWorkspaceSetup)&&!GetDlgItem(home,kWorkspaceQuickGuide)&&!GetDlgItem(home,kWorkspaceDemo),"Home must contain exactly one teaching entry and no redundant demo entry");
        GuideCommand(app,commands[feature],GuideAction::Close);Check(session->active==0&&session->folder.empty(),"Cancelled first core operation must preserve Home");
        const auto state=options.user_config_path.parent_path()/"onboarding.jsonl";CheckRecord(state,"record_failed");Check(OnboardingNeedsGuide(state),"Cancelled guide must trigger again");
        GuideCommand(app,commands[feature],GuideAction::Close);DestroyWindow(app);Pump();
    }
    const auto selected=root/"personal container";int picks=0;WorkspaceOptions options;options.select_workspace=true;options.user_config_path=root/"create"/"settings.jsonl";
    options.choose_folder=[&](HWND,std::filesystem::path& value){++picks;value=selected;return true;};
    auto app=CreateAppWindow(GetModuleHandleW(nullptr),cred::AppContext{},options);ShowGuideTestWindow(app);auto session=reinterpret_cast<WorkspaceSession*>(GetPropW(app,L"CredWorkspaceSession"));
    GuideCommand(app,IDM_GIT_HELPER,GuideAction::Create);Check(session->feature==2&&session->folders[1]==selected/"creds"&&session->options.workspace_root==selected/"RunWorkspaces","Creation must route the originally requested feature using two children of the selected container");
    Check(picks==1&&Children(selected)==std::set<std::string>{"creds","RunWorkspaces"},"A single selection must create exactly two child folders once");
    Check(!std::filesystem::exists(selected/"folder-contract.jsonl")&&!std::filesystem::exists(root/"personal container-workspaces"),"No contract at the outer level or sibling workspace may be invented");
    const auto personal=cred::load_folder(selected/"creds");Check(personal.ok,"Created personal credential folder must validate");for(const auto& file:personal.files)Check(file.current_rows.empty(),"Personal creation must not contain demo records");
    const auto created_state=options.user_config_path.parent_path()/"onboarding.jsonl";CheckRecord(created_state,"completed");
    Write(selected/"RunWorkspaces"/"user-preserved.txt","SYNTHETIC-EDIT");const auto original=Snapshot(selected/"creds");
    for(const auto command:commands)GuideCommand(app,command,GuideAction::Close,false);
    Check(picks==1&&Snapshot(selected/"creds")==original&&Read(selected/"RunWorkspaces"/"user-preserved.txt")=="SYNTHETIC-EDIT","Normal core navigation must reuse the pair and preserve data without another picker");
    GuideCommand(app,kWorkspaceSetup,GuideAction::Close);CheckRecord(created_state,"completed");DestroyWindow(app);Pump();
    options.user_config_path=root/"existing"/"settings.jsonl";app=CreateAppWindow(GetModuleHandleW(nullptr),cred::AppContext{},options);ShowGuideTestWindow(app);session=reinterpret_cast<WorkspaceSession*>(GetPropW(app,L"CredWorkspaceSession"));
    GuideCommand(app,IDM_PERMISSIONS,GuideAction::Existing);Check(session->feature==4&&session->folders[1]==selected/"creds","Selecting an existing outer workspace must resolve creds and route the requested core feature");CheckRecord(options.user_config_path.parent_path()/"onboarding.jsonl","existing_selected");DestroyWindow(app);Pump();
    WorkspaceOptions skipped;skipped.select_workspace=true;skipped.user_config_path=root/"skipped"/"settings.jsonl";skipped.choose_folder=options.choose_folder;
    app=CreateAppWindow(GetModuleHandleW(nullptr),cred::AppContext{},skipped);ShowGuideTestWindow(app);GuideCommand(app,IDM_GATEWAY,GuideAction::Skip);const auto skip_state=skipped.user_config_path.parent_path()/"onboarding.jsonl";CheckRecord(skip_state,"skipped");
    Check(!std::filesystem::exists(root/"skipped"/"creds")&&!std::filesystem::exists(root/"skipped"/"RunWorkspaces"),"Explicit skip must not create workspace folders");GuideCommand(app,IDM_GATEWAY,GuideAction::Close,false);CheckRecord(skip_state,"existing_selected");DestroyWindow(app);Pump();
    WorkspaceOptions failure;failure.select_workspace=true;failure.user_config_path=root/"failed-pick"/"settings.jsonl";failure.choose_folder=[](HWND,std::filesystem::path&){return false;};
    app=CreateAppWindow(GetModuleHandleW(nullptr),cred::AppContext{},failure);ShowGuideTestWindow(app);GuideCommand(app,IDM_OPEN_CRED_FOLDER,GuideAction::FailedPick);const auto failed_record=GuideRecord(failure.user_config_path.parent_path()/"onboarding.jsonl");Check(failed_record.value("status",std::string())=="record_failed"&&failed_record.value("note",std::string()).find("cancelled")!=std::string::npos,"Cancelled picker must preserve its specific unfinished annotation");DestroyWindow(app);Pump();
    WorkspaceOptions demo;demo.select_workspace=true;demo.user_config_path=root/"demo-state"/"settings.jsonl";demo.choose_folder=options.choose_folder;
    app=CreateAppWindow(GetModuleHandleW(nullptr),cred::AppContext{},demo);ShowGuideTestWindow(app);session=reinterpret_cast<WorkspaceSession*>(GetPropW(app,L"CredWorkspaceSession"));GuideCommand(app,IDM_OPEN_CRED_FOLDER,GuideAction::Demo);
    const auto demo_folder=demo.user_config_path.parent_path()/"demo"/"creds";Check(session->folders[1]==demo_folder&&cred::load_folder(demo_folder).ok&&session->options.workspace_root==demo_folder.parent_path()/"RunWorkspaces","Demo must be a valid separate copy outside the personal workspace");
    CheckRecord(demo.user_config_path.parent_path()/"onboarding.jsonl","pending");Check(!std::filesystem::exists(selected/"RunWorkspaces"/"demo"),"Demo must not create nested personal workspace folders");
    Check(IsWindowVisible(GetDlgItem(app,kWorkspaceContinueGuide))&&!reinterpret_cast<ProxyRuntime*>(GetPropW(app,L"CredProxyRuntime"))->RetainHost(),"Demo must show Continue without starting services");
    const auto demo_bytes=Snapshot(demo_folder);for(const auto command:commands)GuideCommand(app,command,GuideAction::Close,false);Check(Snapshot(demo_folder)==demo_bytes,"Demo feature exploration must preserve the same copy");
    GuideCommand(app,kWorkspaceContinueGuide,GuideAction::Close);Check(OnboardingNeedsGuide(demo.user_config_path.parent_path()/"onboarding.jsonl"),"Closing Continue must leave onboarding unfinished");
    GuideCommand(app,kWorkspaceContinueGuide,GuideAction::Existing);CheckRecord(demo.user_config_path.parent_path()/"onboarding.jsonl","existing_selected");Check(session->folders[1]==selected/"creds"&&!IsWindowVisible(GetDlgItem(app,kWorkspaceContinueGuide)),"Successful personal selection after demo must finish teaching");DestroyWindow(app);Pump();
    const auto partial=root/"partial container";Check(CreateCredentialFolder(partial/"creds",executable,code),"Interrupted setup fixture must create only creds");const auto partial_bytes=Snapshot(partial/"creds");
    WorkspaceOptions resume;resume.select_workspace=true;resume.user_config_path=root/"resume"/"settings.jsonl";resume.choose_folder=[&](HWND,std::filesystem::path& value){value=partial;return true;};
    app=CreateAppWindow(GetModuleHandleW(nullptr),cred::AppContext{},resume);ShowGuideTestWindow(app);GuideCommand(app,IDM_OPEN_CRED_FOLDER,GuideAction::Create);
    Check(Children(partial)==std::set<std::string>{"creds","RunWorkspaces"}&&Snapshot(partial/"creds")==partial_bytes,"Interrupted setup must reuse existing creds and create only the missing companion");CheckRecord(resume.user_config_path.parent_path()/"onboarding.jsonl","existing_selected");DestroyWindow(app);Pump();
    GuideRollbackTests(root/"rollback");std::cout<<"single guide lifecycle checks passed: "<<checks<<"\n";
}
void DiscardEditor(HWND editor);
HWND account_editor=nullptr;
bool account_editor_checked=false;
std::vector<HWND> EditorChildren(HWND parent){std::vector<HWND> result;for(auto child=GetWindow(parent,GW_CHILD);child;child=GetWindow(child,GW_HWNDNEXT))result.push_back(child);return result;}
HWND NamedControl(HWND parent,const std::wstring& prefix){for(auto child:EditorChildren(parent))if(controls::ReadText(child).rfind(prefix,0)==0)return child;return nullptr;}
HWND LabeledEditor(HWND parent,const std::wstring& prefix){const auto label=NamedControl(parent,prefix);return label?GetDlgItem(parent,GetDlgCtrlID(label)-1):nullptr;}
void ClickControl(HWND parent,HWND control){Check(control!=nullptr,"Configured control must exist");SendMessageW(parent,WM_COMMAND,MAKEWPARAM(GetDlgCtrlID(control),BN_CLICKED),reinterpret_cast<LPARAM>(control));}
LRESULT CALLBACK ConfirmFieldCopy(int code,WPARAM wp,LPARAM lp){if(code==HCBT_ACTIVATE){wchar_t title[256]{};GetWindowTextW(reinterpret_cast<HWND>(wp),title,256);if(std::wstring(title)==locale::Text(L"ui.copy"))PostMessageW(reinterpret_cast<HWND>(wp),WM_COMMAND,IDOK,0);}return CallNextHookEx(nullptr,code,wp,lp);}
void CALLBACK EditAccountFields(HWND,UINT,UINT_PTR timer,DWORD){
    const auto editor=FindTestWindow(L"CredLedgerCredRecordDialog",nullptr);if(!editor||!IsWindowVisible(editor))return;KillTimer(nullptr,timer);account_editor=editor;
    Check(NamedControl(editor,L"▶ 机器字段")!=nullptr,"Machine fields must default to collapsed in the shared editor");
    Check(LabeledEditor(editor,L"密码-1")&&(GetWindowLongPtrW(LabeledEditor(editor,L"密码-1"),GWL_STYLE)&ES_PASSWORD),"Numbered account passwords must be masked");
    const auto password=LabeledEditor(editor,L"密码-1"),reveal=GetDlgItem(editor,GetDlgCtrlID(password)+5);ClickControl(editor,reveal);
    Check(controls::ReadText(password)==L"DEMO"&&SendMessageW(password,EM_GETPASSWORDCHAR,0,0)==0,"Shared reveal must show the actual preserved secret");ClickControl(editor,reveal);
    Check(SendMessageW(password,EM_GETPASSWORDCHAR,0,0)!=0,"Shared hide must restore password masking");
    const auto sequence=cred::clipboard_sequence();const auto hook=SetWindowsHookExW(WH_CBT,ConfirmFieldCopy,nullptr,GetCurrentThreadId());ClickControl(editor,GetDlgItem(editor,GetDlgCtrlID(password)+4));UnhookWindowsHookEx(hook);
    Check(cred::clipboard_sequence()!=sequence,"Confirmed secret copy must use the shared actual-value clipboard path");
    const auto add=[&](const wchar_t* name){ClickControl(editor,NamedControl(editor,name));};
    add(L"+ 添加邮箱");Check(LabeledEditor(editor,L"邮箱-2")!=nullptr,"Email must independently add a second field");
    controls::SetText(LabeledEditor(editor,L"邮箱-2"),L"backup@example.com");
    add(L"+ 添加手机号");Check(LabeledEditor(editor,L"手机号-2")!=nullptr,"Phone must independently add a second field");
    controls::SetText(LabeledEditor(editor,L"手机号-2"),L"+1 202 555 0123");
    add(L"+ 添加邮箱");const auto third=LabeledEditor(editor,L"邮箱-3");Check(third!=nullptr,"Repeated contacts must not stop at two");
    const auto remove=GetDlgItem(editor,GetDlgCtrlID(third)+3);ClickControl(editor,remove);
    Check(!LabeledEditor(editor,L"邮箱-3")&&LabeledEditor(editor,L"手机号-2"),"Removing one email must preserve phone entries");
    ClickControl(editor,NamedControl(editor,L"▶ 机器字段"));Check(NamedControl(editor,L"▼ 机器字段")!=nullptr,"Machine fields must expand on demand");
    const auto id=NamedControl(editor,L"ID");Check(id&&(GetWindowLongPtrW(GetDlgItem(editor,GetDlgCtrlID(id)-1),GWL_STYLE)&ES_READONLY),"Stable record ID must remain read-only on edit");
    wchar_t capture[32768]{};if(GetEnvironmentVariableW(L"CRED_UI_PREVIEW_DIR",capture,32768)){std::filesystem::create_directories(capture);Preview(editor,std::filesystem::path(capture)/L"account-fields-editor.bmp");SendMessageW(editor,WM_VSCROLL,SB_PAGEDOWN,0);Preview(editor,std::filesystem::path(capture)/L"account-fields-contacts.bmp");}
    SendMessageW(editor,WM_COMMAND,12001,0);account_editor_checked=!IsWindow(editor);
}
// 在声明式账号契约副本上编辑字段/关联，读取磁盘修订核对结果，秘密/只读字段的显示约束不能当核心授权替代。
void AccountFieldsTests(const std::filesystem::path& root){
    SetEnvironmentVariableW(L"CRED_AUDIT_DIR",(root/L"account-audit").c_str());
    const auto source=root/"account-source";std::filesystem::copy(std::filesystem::path(CRED_TEST_FIXTURE_DIR),source,std::filesystem::copy_options::recursive);
    auto rows=Rows(Read(source/"L1_5-InfrastructureAccounts.jsonl"));rows[0]["custom_typed"]={{"enabled",true},{"ports",nlohmann::json::array({1,2})}};rows[0]["email-1"]="first@example.com";rows[0]["phone-1"]="+86 138 0000 1234";Write(source/"L1_5-InfrastructureAccounts.jsonl",Lines(rows));
    auto load=cred::load_folder(source);Check(load.ok,"Numbered account contracts must parse");const auto* file=cred::find_folder_file(load,"L1_5-InfrastructureAccounts.jsonl");
    Check(file&&cred::derive_table_fields(*file)==std::vector<std::string>({"name","function_description","prerequisites","downstream","category","username-1","state","id","note"}),"Account list columns must follow the folder contract exactly");
    const auto paired=cred::folder_field_groups(file->contract,{"username-2","secret-1","username-1","secret-2"});
    Check(paired[1].fields==std::vector<std::string>({"username-1","secret-1","username-2","secret-2"}),"Repeated login tuples must stay adjacent and ordered by number");
    Check(cred::field_label(file->contract,"email-12").find('*')==std::string::npos&&cred::is_secret_field(file->contract,"secret-12"),"All numbered bilingual labels must expand and secret patterns remain masked");
    Check(cred::is_secret_field(file->contract,"email-234")&&cred::field_label(file->contract,"phone-12").find("12")!=std::string::npos,"Repeatable fields must inherit wildcard masks and numbered labels");
    auto changed=load;changed.files.front().contract.ui["columns"]=nlohmann::json::array({"id"});Check(!cred::same_folder_snapshot(load,changed),"Contract-only presentation changes must invalidate the snapshot");
    WorkspaceOptions options;options.credential_directory=source;options.workspace_root=root/"account-workspaces";options.permissions_directory=options.workspace_root/"permissions_management";options.user_config_path=root/"account-settings.jsonl";
    const auto app=CreateAppWindow(GetModuleHandleW(nullptr),cred::AppContext{},options);SendMessageW(app,WM_COMMAND,kWorkspaceFolder,0);
    auto session=reinterpret_cast<WorkspaceSession*>(GetPropW(app,L"CredWorkspaceSession"));const auto page=session->pages[1];SelectFolderCollection(page,file->contract.file);
    auto state=reinterpret_cast<folder::FolderViewState*>(GetWindowLongPtrW(page,GWLP_USERDATA));
    Check(state->detail_groups.size()==6&&state->group_collapsed.back(),"Main details must render ordered groups with machine metadata collapsed");
    wchar_t service[256]{};ListView_GetItemText(state->table,0,2,service,256);Check(std::wstring(service).find(L"demo-svc-")==std::wstring::npos&&std::wstring(service).find(L"-1")!=std::wstring::npos,"Relations must display resolved names rather than raw machine IDs");
    ShowWindow(app,SW_SHOW);MoveWindow(app,0,0,theme::Px(1500),theme::Px(1000),TRUE);UpdateWindow(app);Pump();
    SetTimer(nullptr,0,20,EditAccountFields);SendMessageW(page,WM_COMMAND,kFolderEdit,0);Check(account_editor_checked,"Shared repeatable field editor must save without a specialized account form");
    WaitUi([&]{return !state->reload.Busy();},"Account save refresh timed out");
    Check(state->clipboard_sequence!=0&&state->clipboard_remaining>0&&std::filesystem::exists(root/"account-audit"),"Secondary secret copy must reuse page cleanup tracking and synthetic audit storage");
    load=cred::load_folder(source);file=cred::find_folder_file(load,"L1_5-InfrastructureAccounts.jsonl");const auto* saved=cred::find_current_row(file,rows[0]["id"]);
    Check(saved&&saved->rev==2&&saved->obj["secret-1"]==rows[0]["secret-1"]&&saved->obj["custom_typed"]==rows[0]["custom_typed"],"Saving contacts must preserve the masked password, typed custom data and append a revision");
    Check(saved->obj["email-2"]=="backup@example.com"&&saved->obj["phone-2"]=="+1 202 555 0123"&&!saved->obj.contains("email-3"),"Added contacts and deletion must persist independently");
    wchar_t capture[32768]{};if(GetEnvironmentVariableW(L"CRED_UI_PREVIEW_DIR",capture,32768)){std::filesystem::create_directories(capture);MoveWindow(app,0,0,theme::Px(1500),theme::Px(1000),TRUE);UpdateWindow(app);Preview(app,std::filesystem::path(capture)/L"account-fields-main.bmp");}
    const auto account_file=file->contract.file;
    const auto service_field=static_cast<size_t>(std::find(state->detail_fields.begin(),state->detail_fields.end(),"service_id")-state->detail_fields.begin());
    Check(service_field<state->show_buttons.size()&&IsWindowEnabled(state->show_buttons[service_field]),"Declared references must expose an enabled View action");
    SendMessageW(state->detail_host,WM_COMMAND,MAKEWPARAM(GetDlgCtrlID(state->show_buttons[service_field]),BN_CLICKED),reinterpret_cast<LPARAM>(state->show_buttons[service_field]));Pump();
    const auto referenced=CurrentFolderRow(page);Check(referenced&&cred::field_raw(referenced->obj,"id")==cred::field_raw(rows[0],"service_id"),"View must navigate to the referenced physical file and record");
    SendMessageW(app,WM_COMMAND,kWorkspaceBack,0);Pump();Check(CurrentFolderCollection(page)==account_file,"Reference navigation must reuse the shared Back history");
    DestroyWindow(app);Pump();std::cout<<"account field checks passed: "<<checks<<"\n";
}
HWND service_editor=nullptr;
bool service_editor_checked=false;
int service_editor_case=0;
std::filesystem::path service_source;
void CaptureService(HWND window,const wchar_t* name){wchar_t output[32768]{};if(GetEnvironmentVariableW(L"CRED_UI_PREVIEW_DIR",output,32768)){std::filesystem::create_directories(output);Preview(window,std::filesystem::path(output)/name);}}
void CALLBACK CloseServiceReference(HWND,UINT,UINT_PTR timer,DWORD){
    const auto viewer=reinterpret_cast<HWND>(GetPropW(service_editor,L"CredEmbeddedPanel"));if(!viewer)return;KillTimer(nullptr,timer);
    // 引用窗标签来自契约，不能假定ID标题以英文ID开头；核验所有实际编辑控件的只读属性。
    size_t fields=0;bool read_only=true;
    for(const auto control:EditorChildren(viewer)){
        wchar_t kind[32]{};GetClassNameW(control,kind,32);
        if(_wcsicmp(kind,L"EDIT")!=0)continue;
        ++fields;read_only=read_only&&((GetWindowLongPtrW(control,GWL_STYLE)&ES_READONLY)!=0);
    }
    Check(fields>0&&read_only,"Reference viewer must contain fields and keep every field read-only");
    Check(!IsWindowVisible(GetDlgItem(viewer,12001)),"Reference viewer must not expose a save action");SendMessageW(viewer,WM_COMMAND,12002,0);
}
void CALLBACK EditServiceFields(HWND,UINT,UINT_PTR timer,DWORD){
    const auto editor=FindTestWindow(L"CredLedgerCredRecordDialog",nullptr);if(!editor||!IsWindowVisible(editor))return;KillTimer(nullptr,timer);service_editor=editor;
    Check(controls::ReadText(GetDlgItem(editor,12005)).find(L"草稿")!=std::wstring::npos,"Shared editor must explain staged save/cancel behavior");
    const auto domain=LabeledEditor(editor,L"域名-1");Check(domain!=nullptr,"Network object fields must use the shared editor directly");
    const auto copy=GetDlgItem(editor,GetDlgCtrlID(domain)+3);ClickControl(editor,copy);
    WaitUi([&]{return OpenClipboard(editor)!=FALSE;},"Synthetic clipboard read remained busy");Check(true,"Synthetic value copy must be readable");const auto memory=GetClipboardData(CF_UNICODETEXT);const auto value=memory?static_cast<const wchar_t*>(GlobalLock(memory)):nullptr;
    const bool actual=value&&std::wstring(value)==L"gitea.example.com";if(value)GlobalUnlock(memory);EmptyClipboard();CloseClipboard();Check(actual,"Copy must copy the actual field value");
    const auto deployment=LabeledEditor(editor,L"部署设备-1");Check(deployment!=nullptr,"Deployment prerequisite must be editable by declared reference");
    const auto view=GetDlgItem(editor,GetDlgCtrlID(deployment)+4);SetTimer(nullptr,0,20,CloseServiceReference);ClickControl(editor,view);
    Check(controls::ReadText(domain)==L"gitea.example.com","Viewing a reference must retain the original editing draft");
    const auto before=Read(service_source/"L2-Services.jsonl");
    ClickControl(editor,NamedControl(editor,L"+ 添加部署设备"));const auto second_device=LabeledEditor(editor,L"部署设备-2");Check(second_device!=nullptr,"Deployment prerequisite references must be repeatable");
    controls::SetText(second_device,L"Laptop-1");Check(IsWindowEnabled(GetDlgItem(editor,GetDlgCtrlID(second_device)+4)),"Reference View must become enabled when a new draft ID resolves");
    for(const auto* prefix:{L"+ 添加 内网 IP",L"+ 添加 IPv4",L"+ 添加 IPv6",L"+ 添加 域名"})ClickControl(editor,NamedControl(editor,prefix));
    Check(LabeledEditor(editor,L"内网 IP-2")&&LabeledEditor(editor,L"IPv4-2")&&LabeledEditor(editor,L"IPv6-2")&&LabeledEditor(editor,L"域名-2"),"Each network item type must add independently");
    controls::SetText(LabeledEditor(editor,L"内网 IP-2"),L"192.0.2.21");controls::SetText(LabeledEditor(editor,L"IPv4-2"),L"198.51.100.21");controls::SetText(LabeledEditor(editor,L"IPv6-2"),L"2001:db8::21");controls::SetText(LabeledEditor(editor,L"域名-2"),L"git-alt.example.com");
    ClickControl(editor,NamedControl(editor,L"+ 添加 域名"));const auto third=LabeledEditor(editor,L"域名-3");Check(third!=nullptr,"Network repeat items must not stop at two");ClickControl(editor,GetDlgItem(editor,GetDlgCtrlID(third)+2));
    Check(!LabeledEditor(editor,L"域名-3")&&LabeledEditor(editor,L"IPv6-2"),"Removing one domain must preserve other network items");
    Check(Read(service_source/"L2-Services.jsonl")==before,"All add/remove actions must remain staged until save");
    CaptureService(editor,L"service-editor.bmp");SendMessageW(editor,WM_VSCROLL,SB_PAGEDOWN,0);CaptureService(editor,L"service-editor-network.bmp");
    if(service_editor_case)DiscardEditor(editor);else SendMessageW(editor,WM_COMMAND,12001,0);service_editor_checked=!IsWindow(editor);
}
// 服务字段与只读关联窗口在虚构副本内验证；通过引用的稳定 file/id 保持身份，不依赖展示标签猜目标。
void ServiceFieldsTests(const std::filesystem::path& root){
    std::cerr<<"service: prepare synthetic source\n";
    service_source=root/"service-source";std::filesystem::copy(std::filesystem::path(CRED_TEST_FIXTURE_DIR),service_source,std::filesystem::copy_options::recursive);
    auto load=cred::load_folder(service_source);Check(load.ok,"Service contract must parse");auto file=cred::find_entity_file(load,"service","demo-svc-gitea");const auto row=cred::find_current_row(file,"demo-svc-gitea");
    Check(file&&row&&cred::derive_table_fields(*file)==std::vector<std::string>({"name","function_description","prerequisites","downstream","kind","/network/internal_ip-*","/network/domain-*","state","id","note"}),"Service list must follow the aligned common columns and network fields");
    Check(FileFieldValue(file->contract,row->obj,"deployment_device-*",&load)==L"CloudServer-1","Prerequisite column must resolve the deployment device");
    const auto associated=FileFieldReferences(file->contract,row->obj,"associated_accounts",load);Check(associated.size()==2&&FileFieldValue(file->contract,row->obj,"associated_accounts",&load).find(L"Gitea-Account-2")!=std::wstring::npos,"Inverse account relation must resolve both real records");
    Check(!row->obj.contains("associated_accounts")&&FileFieldCopyValue(file->contract,row->obj,"associated_accounts",&load).find("demo-account-gitea-2")!=std::string::npos,"Inverse relation must copy IDs and never become stored duplicate data");
    const auto external=cred::find_current_row(file,"demo-svc-github");Check(external&&FileFieldReferences(file->contract,external->obj,"deployment_device-1",load).empty(),"External hosted services must not require an owned deployment device");
    const auto device=cred::find_current_row(cred::find_entity_file(load,"device","CloudServer-1"),"CloudServer-1");Check(cred::field_raw(row->obj,"/network/ipv4-1")!="198.51.100.10"&&device,"Service network values must remain independent from device addresses");
    std::cerr<<"service: projection checks complete\n";
    WorkspaceOptions options;options.credential_directory=service_source;options.workspace_root=root/"service-workspaces";options.permissions_directory=options.workspace_root/"permissions_management";options.user_config_path=root/"service-settings.jsonl";
    const auto app=CreateAppWindow(GetModuleHandleW(nullptr),cred::AppContext{},options);SendMessageW(app,WM_COMMAND,kWorkspaceFolder,0);auto session=reinterpret_cast<WorkspaceSession*>(GetPropW(app,L"CredWorkspaceSession"));const auto page=session->pages[1];SelectFolderCollection(page,file->contract.file);SelectFolderRecord(page,"demo-svc-gitea");
    std::cerr<<"service: app created and service selected\n";
    auto state=reinterpret_cast<folder::FolderViewState*>(GetWindowLongPtrW(page,GWLP_USERDATA));ShowWindow(app,SW_SHOW);MoveWindow(app,0,0,theme::Px(1650),theme::Px(1100),TRUE);UpdateWindow(app);Pump();
    Check(state->detail_groups.size()==6&&state->group_collapsed.back(),"Service details must show six declared groups with machine fields collapsed");MoveWindow(app,0,0,theme::Px(1650),theme::Px(1100),TRUE);UpdateWindow(app);ClickControl(state->detail_host,state->group_buttons[0]);ClickControl(state->detail_host,state->group_buttons[2]);CaptureService(app,L"service-main.bmp");
    RECT table_area{};GetClientRect(state->table,&table_area);int column_width=0;for(int i=0;i<7;++i)column_width+=ListView_GetColumnWidth(state->table,i);Check(column_width<=table_area.right,"Configured service columns must fit the current table viewport");
    const auto prerequisite=static_cast<size_t>(std::find(state->detail_fields.begin(),state->detail_fields.end(),"deployment_device-1")-state->detail_fields.begin());
    ClickControl(state->detail_host,state->show_buttons[prerequisite]);Pump();Check(CurrentFolderCollection(page)=="L3_2-DeviceIdentities.jsonl"&&cred::field_raw(CurrentFolderRow(page)->obj,"id")=="CloudServer-1","Detail View must navigate to the actual deployment device record");
    SendMessageW(app,WM_COMMAND,kWorkspaceBack,0);Pump();SelectFolderRecord(page,"demo-svc-gitea");Check(CurrentFolderCollection(page)=="L2-Services.jsonl","Back must restore the original service collection");
    const auto before=Read(service_source/"L2-Services.jsonl");service_editor_case=1;SetTimer(nullptr,0,20,EditServiceFields);SendMessageW(page,WM_COMMAND,kFolderEdit,0);Check(service_editor_checked&&Read(service_source/"L2-Services.jsonl")==before,"Cancel must discard the entire staged service draft");
    service_editor_case=0;service_editor_checked=false;SetTimer(nullptr,0,20,EditServiceFields);SendMessageW(page,WM_COMMAND,kFolderEdit,0);Check(service_editor_checked,"Service edit must save through the shared editor");WaitUi([&]{return !state->reload.Busy();},"Service refresh timed out");
    load=cred::load_folder(service_source);file=cred::find_entity_file(load,"service","demo-svc-gitea");const auto saved=cred::find_current_row(file,"demo-svc-gitea");
    Check(saved&&saved->rev==2&&cred::field_raw(saved->obj,"/network/internal_ip-2")=="192.0.2.21"&&cred::field_raw(saved->obj,"/network/ipv4-2")=="198.51.100.21"&&cred::field_raw(saved->obj,"/network/ipv6-2")=="2001:db8::21"&&cred::field_raw(saved->obj,"/network/domain-2")=="git-alt.example.com","Saving must append one revision containing independently added network fields");
    Check(!saved->obj.contains("/network/domain-2")&&!saved->obj.contains("associated_accounts")&&!saved->obj["network"].contains("domain-3")&&saved->obj["deployment_device-2"]=="Laptop-1","Nested fields must have one source; inverse/deleted fields stay absent and explicit prerequisites persist");
    Check(saved->obj["network"]["endpoints"].is_array()&&saved->obj["totp_supported"].is_boolean(),"Existing execution endpoints and typed values must retain their JSON types");
    MoveWindow(app,0,0,theme::Px(1650),theme::Px(1100),TRUE);UpdateWindow(app);CaptureService(app,L"service-main-saved.bmp");DestroyWindow(app);Pump();std::cout<<"service field checks passed: "<<checks<<"\n";
}
bool device_editor_checked=false,device_discard=false;
std::filesystem::path device_source;
void CALLBACK EditDeviceFields(HWND,UINT,UINT_PTR timer,DWORD){
    const auto editor=FindTestWindow(L"CredLedgerCredRecordDialog",nullptr);if(!editor||!IsWindowVisible(editor))return;KillTimer(nullptr,timer);service_editor=editor;
    Check(NamedControl(editor,L"▶ 机器字段")!=nullptr,"Device machine metadata must start collapsed");
    const auto manager=LabeledEditor(editor,L"管理账号-1"),owner=LabeledEditor(editor,L"所属身份");
    Check(manager&&owner&&controls::ReadText(manager)==L"demo-account-cloud"&&controls::ReadText(owner)==L"demo-work","Management and ownership must remain separate explicit references");
    const auto deployed=LabeledEditor(editor,L"部署的服务");Check(deployed&&(GetWindowLongPtrW(deployed,GWL_STYLE)&ES_READONLY),"Deployed services must be a read-only inverse projection");
    SetTimer(nullptr,0,20,CloseServiceReference);ClickControl(editor,GetDlgItem(editor,GetDlgCtrlID(manager)+4));
    Check(controls::ReadText(manager)==L"demo-account-cloud","Related record inspection must retain the device draft");
    ClickControl(editor,NamedControl(editor,L"+ 添加管理账号"));const auto second=LabeledEditor(editor,L"管理账号-2");controls::SetText(second,L"demo-account-device");
    Check(IsWindowEnabled(GetDlgItem(editor,GetDlgCtrlID(second)+4)),"New managing account IDs must immediately resolve in the shared draft");
    for(const auto prefix:{L"+ 添加 内网 IP",L"+ 添加 IPv4",L"+ 添加 IPv6",L"+ 添加 域名"})ClickControl(editor,NamedControl(editor,prefix));
    Check(LabeledEditor(editor,L"内网 IP-2")&&LabeledEditor(editor,L"IPv4-2")&&LabeledEditor(editor,L"IPv6-2")&&LabeledEditor(editor,L"域名-2"),"Device network items must independently number additional values");
    controls::SetText(LabeledEditor(editor,L"内网 IP-2"),L"192.0.2.31");controls::SetText(LabeledEditor(editor,L"IPv4-2"),L"198.51.100.30");
    controls::SetText(LabeledEditor(editor,L"IPv6-2"),L"2001:db8::30");controls::SetText(LabeledEditor(editor,L"域名-2"),L"cloud-alt.example.com");
    ClickControl(editor,NamedControl(editor,L"+ 添加 域名"));const auto third=LabeledEditor(editor,L"域名-3");ClickControl(editor,GetDlgItem(editor,GetDlgCtrlID(third)+2));
    Check(!LabeledEditor(editor,L"域名-3")&&LabeledEditor(editor,L"IPv6-1"),"Deleting one domain must retain the other independent fields");
    CaptureService(editor,L"device-editor.bmp");SendMessageW(editor,WM_VSCROLL,SB_PAGEDOWN,0);CaptureService(editor,L"device-editor-network.bmp");
    if(device_discard)DiscardEditor(editor);else SendMessageW(editor,WM_COMMAND,12001,0);device_editor_checked=!IsWindow(editor);
}
void DeviceFieldsTests(const std::filesystem::path& root){
    device_source=root/"device-source";std::filesystem::copy(std::filesystem::path(CRED_TEST_FIXTURE_DIR),device_source,std::filesystem::copy_options::recursive);
    auto load=cred::load_folder(device_source);Check(load.ok,"Device relationship contract must load");auto file=cred::find_entity_file(load,"device","CloudServer-1");const auto original=cred::find_current_row(file,"CloudServer-1")->obj;
    Check(cred::derive_table_fields(*file)==std::vector<std::string>({"name","function_description","prerequisites","downstream","kind","/network/internal_ip-*","/network/domain-*","state","id","note"}),"Device list must use the aligned common columns and network fields");
    Check(FileFieldValue(file->contract,original,"managing_account-*",&load)==L"Cloud-Account-1","Device prerequisite must display the cloud account name");
    Check(FileFieldValue(file->contract,original,"owner_identity_id",&load)==L"Work-Identity-1","Ownership must resolve independently to the configured purpose identity");
    Check(FileFieldValue(file->contract,original,"deployed_services",&load).find(L"Gitea-1")!=std::wstring::npos&&!original.contains("deployed_services"),"Hosted services must derive from the single service deployment reference");
    const auto accounts=cred::find_entity_file(load,"app","demo-account-cloud");const auto account=cred::find_current_row(accounts,"demo-account-cloud");
    Check(account&&FileFieldValue(accounts->contract,account->obj,"managed_devices",&load)==L"CloudServer-1"&&!account->obj.contains("managed_devices"),"Cloud account must read its devices through the inverse management reference");
    Check(FileFieldValue(accounts->contract,account->obj,"service_id",&load)==L"CloudProvider-1","Cloud provider must remain a service rather than another device or account");
    const auto local=cred::find_current_row(file,"Host-1");const auto local_services=local?FileFieldReferences(file->contract,local->obj,"deployed_services",load):std::vector<FileReferenceTarget>{};Check(local&&FileFieldReferences(file->contract,local->obj,"managing_account-1",load).empty()&&std::any_of(local_services.begin(),local_services.end(),[](const auto& target){return target.label==L"Gitea-2";}),"Local host may omit a cloud account and explicitly host Gitea alongside its other services");
    auto modified=load;auto services=cred::find_entity_file(modified,"service","demo-svc-gitea");
    for(auto& current:modified.files)if(current.contract.file==services->contract.file)for(auto& row:current.current_rows)if(row.obj["id"]=="demo-svc-gitea"){row.obj["deployment_device-2"]="CloudServer-1";row.obj["deployment_device-3"]="Laptop-1";}
    const auto deployed=FileFieldReferences(file->contract,original,"deployed_services",modified);Check(std::count_if(deployed.begin(),deployed.end(),[](const auto& target){return target.id=="demo-svc-gitea";})==1&&deployed.size()==FileFieldReferences(file->contract,original,"deployed_services",load).size(),"Repeated links must de-duplicate Gitea while retaining every independently deployed service");
    const auto laptop=cred::find_current_row(file,"Laptop-1");Check(FileFieldValue(file->contract,laptop->obj,"deployed_services",&modified).find(L"Gitea-1")!=std::wstring::npos,"Numbered inverse references must match later indexes, not only the first");
    for(auto& current:modified.files)if(current.contract.identity=="service")for(auto& row:current.current_rows)if(row.obj["id"]=="demo-svc-gitea")row.deleted=true;
    Check(FileFieldValue(file->contract,original,"deployed_services",&modified).find(L"Gitea-1")==std::wstring::npos,"Deleted service records must not remain available through inverse references");
    WorkspaceOptions options;options.credential_directory=device_source;options.workspace_root=root/"device-workspaces";options.permissions_directory=options.workspace_root/"permissions_management";options.user_config_path=root/"device-settings.jsonl";
    const auto app=CreateAppWindow(GetModuleHandleW(nullptr),cred::AppContext{},options);SendMessageW(app,WM_COMMAND,kWorkspaceFolder,0);const auto session=reinterpret_cast<WorkspaceSession*>(GetPropW(app,L"CredWorkspaceSession"));const auto page=session->pages[1];SelectFolderCollection(page,file->contract.file);SelectFolderRecord(page,"CloudServer-1");
    auto state=reinterpret_cast<folder::FolderViewState*>(GetWindowLongPtrW(page,GWLP_USERDATA));ShowWindow(app,SW_SHOW);MoveWindow(app,0,0,theme::Px(1650),theme::Px(1100),TRUE);UpdateWindow(app);Pump();
    Check(state->detail_groups.size()==6&&state->group_collapsed.back(),"Device details must use six declared groups with collapsed machine metadata");
    ClickControl(state->detail_host,state->group_buttons[0]);MoveWindow(app,0,0,theme::Px(1650),theme::Px(1100),TRUE);UpdateWindow(app);CaptureService(app,L"device-main.bmp");
    const auto manager_index=static_cast<size_t>(std::find(state->detail_fields.begin(),state->detail_fields.end(),"managing_account-1")-state->detail_fields.begin());ClickControl(state->detail_host,state->show_buttons[manager_index]);Pump();
    Check(CurrentFolderCollection(page)=="L1_5-InfrastructureAccounts.jsonl"&&cred::field_raw(CurrentFolderRow(page)->obj,"id")=="demo-account-cloud","Device View must navigate to its actual management account");
    ClickControl(state->detail_host,state->group_buttons[0]);ClickControl(state->detail_host,state->group_buttons[1]);ClickControl(state->detail_host,state->group_buttons[2]);
    MoveWindow(app,0,0,theme::Px(1650),theme::Px(1100),TRUE);UpdateWindow(app);CaptureService(app,L"device-account-link.bmp");SendMessageW(app,WM_COMMAND,kWorkspaceBack,0);Pump();SelectFolderRecord(page,"CloudServer-1");
    Check(CurrentFolderCollection(page)=="L3_2-DeviceIdentities.jsonl","Back must restore the device collection");
    const auto before=Read(device_source/"L3_2-DeviceIdentities.jsonl"),services_before=Read(device_source/"L2-Services.jsonl"),accounts_before=Read(device_source/"L1_5-InfrastructureAccounts.jsonl");
    device_discard=true;SetTimer(nullptr,0,20,EditDeviceFields);SendMessageW(page,WM_COMMAND,kFolderEdit,0);Check(device_editor_checked&&Read(device_source/"L3_2-DeviceIdentities.jsonl")==before,"Cancel must leave all staged device fields unsaved");
    device_discard=false;device_editor_checked=false;SetTimer(nullptr,0,20,EditDeviceFields);SendMessageW(page,WM_COMMAND,kFolderEdit,0);Check(device_editor_checked,"Device must save through the original shared editor");WaitUi([&]{return !state->reload.Busy();},"Device save refresh timed out");
    load=cred::load_folder(device_source);file=cred::find_entity_file(load,"device","CloudServer-1");const auto saved=cred::find_current_row(file,"CloudServer-1");
    Check(saved&&saved->rev==2&&saved->obj["managing_account-2"]=="demo-account-device"&&saved->obj["secret"]==original["secret"]&&saved->obj["fingerprint"]==original["fingerprint"],"Device save must append one revision and preserve masked secrets and explicit links");
    Check(cred::field_raw(saved->obj,"/network/internal_ip-2")=="192.0.2.31"&&cred::field_raw(saved->obj,"/network/ipv4-2")=="198.51.100.30"&&cred::field_raw(saved->obj,"/network/ipv6-2")=="2001:db8::30"&&cred::field_raw(saved->obj,"/network/domain-2")=="cloud-alt.example.com","Device network additions must persist in the original nested object");
    Check(!saved->obj.contains("deployed_services")&&!saved->obj.contains("/network/domain-2")&&!saved->obj["network"].contains("domain-3")&&saved->obj["network"]["endpoints"]==original["network"]["endpoints"],"Device editor must not duplicate inverse fields, retain deleted fields or rewrite execution endpoints");
    Check(Read(device_source/"L2-Services.jsonl")==services_before&&Read(device_source/"L1_5-InfrastructureAccounts.jsonl")==accounts_before,"Device save must not copy data into related service/account records");
    const auto second_accounts=cred::find_entity_file(load,"app","demo-account-device");Check(FileFieldValue(second_accounts->contract,cred::find_current_row(second_accounts,"demo-account-device")->obj,"managed_devices",&load)==L"CloudServer-1","Saved later-index account references must appear inversely without a second write");
    MoveWindow(app,0,0,theme::Px(1650),theme::Px(1100),TRUE);UpdateWindow(app);CaptureService(app,L"device-main-saved.bmp");DestroyWindow(app);Pump();std::cout<<"device relationship checks passed: "<<checks<<"\n";
}
bool person_editor_checked=false,person_discard=false;
void CALLBACK EditPersonFields(HWND,UINT,UINT_PTR timer,DWORD){
    const auto editor=FindTestWindow(L"CredLedgerCredRecordDialog",nullptr);if(!editor||!IsWindowVisible(editor))return;KillTimer(nullptr,timer);
    Check(NamedControl(editor,L"▶ 机器字段")!=nullptr,"Person machine metadata must default to collapsed");
    const auto email=LabeledEditor(editor,L"邮箱-1"),phone=LabeledEditor(editor,L"手机号-1");Check(email&&phone&&SendMessageW(email,EM_GETPASSWORDCHAR,0,0)&&SendMessageW(phone,EM_GETPASSWORDCHAR,0,0),"Numbered person contacts must retain secret masking");
    const auto children=LabeledEditor(editor,L"直接下级身份");Check(children&&(GetWindowLongPtrW(children,GWL_STYLE)&ES_READONLY),"Direct child identities must be read-only inverse values");
    ClickControl(editor,NamedControl(editor,L"+ 添加邮箱"));controls::SetText(LabeledEditor(editor,L"邮箱-2"),L"person-backup@example.com");
    ClickControl(editor,NamedControl(editor,L"+ 添加手机号"));controls::SetText(LabeledEditor(editor,L"手机号-2"),L"+1 202 555 0100");
    ClickControl(editor,NamedControl(editor,L"+ 添加邮箱"));const auto third=LabeledEditor(editor,L"邮箱-3");Check(third!=nullptr,"Contact repeat fields must support a third entry");ClickControl(editor,GetDlgItem(editor,GetDlgCtrlID(third)+3));
    Check(!LabeledEditor(editor,L"邮箱-3")&&LabeledEditor(editor,L"手机号-2"),"Removing an email must preserve independent phone entries");
    ClickControl(editor,NamedControl(editor,L"▼ 基本信息"));ClickControl(editor,NamedControl(editor,L"▼ 归属关系"));CaptureService(editor,L"person-editor-contacts.bmp");
    ClickControl(editor,NamedControl(editor,L"▼ 联系信息"));SendMessageW(editor,WM_VSCROLL,SB_TOP,0);CaptureService(editor,L"person-editor-relations.bmp");
    if(person_discard)DiscardEditor(editor);else SendMessageW(editor,WM_COMMAND,12001,0);person_editor_checked=!IsWindow(editor);
}
void PersonFieldsTests(const std::filesystem::path& root){
    const auto source=root/"person-source";std::filesystem::copy(std::filesystem::path(CRED_TEST_FIXTURE_DIR),source,std::filesystem::copy_options::recursive);
    auto load=cred::load_folder(source);Check(load.ok,"Person and purpose contracts must load");auto file=cred::find_entity_file(load,"identity","demo-player");const auto original=cred::find_current_row(file,"demo-player")->obj;
    Check(file->current_rows.size()==5&&cred::derive_table_fields(*file)==std::vector<std::string>({"name","function_description","prerequisites","downstream","kind","state","id","note"}),"People, organizations and purpose identities must share one collection and aligned common columns");
    const auto children=FileFieldReferences(file->contract,original,"child_identities",load);Check(children.size()==1,"Person must resolve the directly owned personal purpose without inheriting the team purpose");
    const auto personal=cred::find_current_row(file,"demo-personal"),work=cred::find_current_row(file,"demo-work");
    Check(personal&&work&&FileFieldValue(file->contract,personal->obj,"owner_id",&load)==L"Person-1","Purpose identity must reference its person using the original owner_id");
    const auto direct=FileFieldReferences(file->contract,original,"associated_devices",load),indirect=FileFieldReferences(file->contract,original,"purpose_devices",load);
    Check(direct.size()==3&&indirect.size()==1,"Direct and child-purpose devices must remain separate query results");
    Check(FileFieldValue(file->contract,original,"associated_devices",&load).find(L"CloudServer-1")==std::wstring::npos&&FileFieldValue(file->contract,original,"purpose_devices",&load).find(L"Personal-Identity-1 → Laptop-1")!=std::wstring::npos,"Child-purpose names must label their devices without silently aggregating ownership");
    Check(FileFieldValue(file->contract,original,"purpose_accounts",&load).find(L"Personal-Identity-1 → Demo Email-1")!=std::wstring::npos&&FileFieldValue(file->contract,original,"purpose_ai",&load).find(L"Personal-Identity-1 → Laptop-AI-1")!=std::wstring::npos,"Representative account and AI links must retain their purpose grouping");
    Check(FileFieldReferences(file->contract,personal->obj,"purpose_accounts",load).empty()&&!FileFieldReferences(file->contract,work->obj,"associated_ai",load).empty(),"One-level queries must not imply inherited ownership or recurse through purpose records");
    auto secret_contract=file->contract;secret_contract.secret_fields.push_back("child_identities");Check(FileFieldReferences(secret_contract,original,"purpose_devices",load).empty(),"Hidden child relation through a secret field must not reveal its targets");
    auto cyclic=file->contract;cyclic.ui["references"]["child_identities"]["via"]="purpose_devices";Check(FileFieldReferences(cyclic,original,"purpose_devices",load).empty(),"Malformed in-memory via cycles must not recurse");
    const auto contract_bytes=Read(source/"folder-contract.jsonl");auto contract_rows=Rows(contract_bytes);
    for(auto& row:contract_rows)if(row["identity"]=="identity")row["ui"]["references"]["child_identities"]["via"]="purpose_devices";
    Write(source/"folder-contract.jsonl",Lines(contract_rows));Check(!cred::load_folder(source).ok,"Contract parser must reject chained or cyclic via relationships");Write(source/"folder-contract.jsonl",contract_bytes);
    contract_rows=Rows(contract_bytes);for(auto& row:contract_rows)if(row["identity"]=="identity"){auto malformed=row["ui"]["references"]["child_identities"];malformed["direction"]=7;row["ui"]["references"]["z_malformed"]=malformed;row["ui"]["references"]["purpose_ai"]["via"]="z_malformed";}
    Write(source/"folder-contract.jsonl",Lines(contract_rows));Check(!cred::load_folder(source).ok,"Malformed later-key via direction must return a contract error rather than throw");Write(source/"folder-contract.jsonl",contract_bytes);
    WorkspaceOptions options;options.credential_directory=source;options.workspace_root=root/"person-workspaces";options.permissions_directory=options.workspace_root/"permissions_management";options.user_config_path=root/"person-settings.jsonl";
    const auto app=CreateAppWindow(GetModuleHandleW(nullptr),cred::AppContext{},options);SendMessageW(app,WM_COMMAND,kWorkspaceFolder,0);const auto session=reinterpret_cast<WorkspaceSession*>(GetPropW(app,L"CredWorkspaceSession"));const auto page=session->pages[1];SelectFolderCollection(page,file->contract.file);SelectFolderRecord(page,"demo-player");
    auto state=reinterpret_cast<folder::FolderViewState*>(GetWindowLongPtrW(page,GWLP_USERDATA));ShowWindow(app,SW_SHOW);Pump();MoveWindow(app,0,0,theme::Px(1800),theme::Px(1100),TRUE);UpdateWindow(app);
    Check(state->detail_groups.size()==6&&state->group_collapsed.back(),"Person details must use six shared groups with machine metadata collapsed");
    ClickControl(state->detail_host,state->group_buttons[0]);CaptureService(app,L"person-main.bmp");ClickControl(state->detail_host,state->group_buttons[1]);ClickControl(state->detail_host,state->group_buttons[2]);
    for(int i=0;i<14;++i)SendMessageW(state->detail_host,WM_VSCROLL,SB_LINEDOWN,0);CaptureService(app,L"person-purpose-relations.bmp");
    const auto purpose=FileFieldReferences(file->contract,original,"purpose_devices",load).front();Check(purpose.file=="L3_2-DeviceIdentities.jsonl"&&purpose.id=="Laptop-1","Via targets must navigate to the original object, not the intermediate purpose record");
    const auto field_index=static_cast<size_t>(std::find(state->detail_fields.begin(),state->detail_fields.end(),"purpose_devices")-state->detail_fields.begin());ClickControl(state->detail_host,state->show_buttons[field_index]);Pump();
    Check(CurrentFolderCollection(page)==purpose.file&&cred::field_raw(CurrentFolderRow(page)->obj,"id")==purpose.id,"Child-purpose View must use actual shared file/record navigation");SendMessageW(app,WM_COMMAND,kWorkspaceBack,0);Pump();SelectFolderRecord(page,"demo-player");
    Check(CurrentFolderCollection(page)=="L3_1-PersonIdentities.jsonl","Shared Back must restore the person identity collection");
    const auto before=Read(source/"L3_1-PersonIdentities.jsonl");person_discard=true;SetTimer(nullptr,0,20,EditPersonFields);SendMessageW(page,WM_COMMAND,kFolderEdit,0);Check(person_editor_checked&&Read(source/"L3_1-PersonIdentities.jsonl")==before,"Cancel must discard independent staged contacts");
    person_discard=false;person_editor_checked=false;SetTimer(nullptr,0,20,EditPersonFields);SendMessageW(page,WM_COMMAND,kFolderEdit,0);Check(person_editor_checked,"Person contacts must save through the original shared editor");WaitUi([&]{return !state->reload.Busy();},"Person save refresh timed out");
    load=cred::load_folder(source);file=cred::find_entity_file(load,"identity","demo-player");const auto saved=cred::find_current_row(file,"demo-player");
    Check(saved&&saved->rev==2&&saved->obj["secret"]==original["secret"]&&saved->obj["auth_key"]==original["auth_key"]&&saved->obj["email-1"]==original["email-1"]&&saved->obj["phone-1"]==original["phone-1"],"Person save must append one revision and retain existing contacts and auth secrets");
    Check(saved->obj["email-2"]=="person-backup@example.com"&&saved->obj["phone-2"]=="+1 202 555 0100"&&!saved->obj.contains("email-3")&&!saved->obj.contains("child_identities")&&!saved->obj.contains("purpose_ai"),"Only edited contacts must persist; inverse relation lists stay unstored");
    SelectFolderRecord(page,"demo-personal");MoveWindow(app,0,0,theme::Px(1800),theme::Px(1100),TRUE);UpdateWindow(app);CaptureService(app,L"person-purpose-main.bmp");DestroyWindow(app);Pump();std::cout<<"person relationship checks passed: "<<checks<<"\n";
}
bool ai_binding_editor_checked=false,ai_binding_discard=false;
void CALLBACK EditAiBinding(HWND,UINT,UINT_PTR timer,DWORD){
    const auto editor=FindTestWindow(L"CredLedgerCredRecordDialog",nullptr);if(!editor||!IsWindowVisible(editor))return;KillTimer(nullptr,timer);service_editor=editor;
    const auto account=LabeledEditor(editor,L"模型访问账号（派生） /"),entry=LabeledEditor(editor,L"账号所属服务 /");Check(account&&entry&&(GetWindowLongPtrW(entry,GWL_STYLE)&ES_READONLY),"Binding service entry must be a computed read-only projection");
    Check(controls::ReadText(entry)==L"OpenAI-1"&&(GetWindowLongPtrW(account,GWL_STYLE)&ES_READONLY),"Binding account/provider must derive from selected model service");controls::SetText(LabeledEditor(editor,L"模型服务配置 /"),L"modelsvc-claude-opus");
    Check(controls::ReadText(entry)==L"Anthropic-1","Changing model selection must refresh account/provider without duplicate overrides");
    const auto model=LabeledEditor(editor,L"模型服务配置 /");Check(model!=nullptr,"Binding model must use the shared reference editor");SetTimer(nullptr,0,20,CloseServiceReference);ClickControl(editor,GetDlgItem(editor,GetDlgCtrlID(model)+3));
    controls::SetText(LabeledEditor(editor,L"备注 /"),L"Synthetic draft reviewed");
    ClickControl(editor,NamedControl(editor,L"▼ 基本信息"));ClickControl(editor,NamedControl(editor,L"▼ 原执行策略"));CaptureService(editor,L"ai-binding-editor.bmp");
    if(ai_binding_discard)DiscardEditor(editor);else SendMessageW(editor,WM_COMMAND,12001,0);ai_binding_editor_checked=!IsWindow(editor);
}
void AiFieldsTests(const std::filesystem::path& root){
    const auto source=root/"ai-source";std::filesystem::copy(std::filesystem::path(CRED_TEST_FIXTURE_DIR),source,std::filesystem::copy_options::recursive);
    auto load=cred::load_folder(source);Check(load.ok&&load.files.size()==15,"AI contract and actual model/environment collections must load");auto ai_file=cred::find_entity_file(load,"ai-identity","demo-ai-hermes");const auto ai=cred::find_current_row(ai_file,"demo-ai-hermes")->obj;
    Check(cred::derive_table_fields(*ai_file)==std::vector<std::string>({"name","function_description","prerequisites","downstream","kind","execution_devices","state","id","note"}),"AI table must use the aligned common columns");
    Check(FileFieldReferences(ai_file->contract,ai,"child_ai",load).size()==2&&FileFieldReferences(ai_file->contract,ai,"descendant_ai",load).size()==2,"Shared Work AI must resolve Coding and Review identities");
    Check(FileFieldValue(ai_file->contract,ai,"execution_devices",&load)==L"Host-1"&&FileFieldValue(ai_file->contract,ai,"descendant_devices",&load).find(L"Coding-Identity-1 → Laptop-1")!=std::wstring::npos,"Direct and descendant execution devices must stay distinctly labeled");
    const auto binding_file=cred::find_entity_file(load,"ai-binding","demo-binding-coding-host");const auto binding=cred::find_current_row(binding_file,"demo-binding-coding-host")->obj;
    Check(cred::derive_table_fields(*binding_file)==std::vector<std::string>({"name","function_description","prerequisites","downstream","usage_form","application","device_id","state","id","note"}),"Application instance table must use the common columns plus application fields");
    Check(FileFieldValue(binding_file->contract,binding,"application",&load)==L"Claude Code"&&FileFieldValue(binding_file->contract,binding,"usage_form",&load)==L"VS Code extension"&&!binding.contains("application")&&!binding.contains("usage_form"),"Application and usage form must derive from one catalog record without duplicate storage");
    const auto editor_fields=cred::derive_edit_fields(*binding_file,cred::find_current_row(binding_file,"demo-binding-coding-host"));Check(std::find(editor_fields.begin(),editor_fields.end(),"application")!=editor_fields.end()&&cred::is_readonly_field(binding_file->contract,"application"),"Aliased scalar references must reach the shared details/editor read-only inventory");
    Check(FileFieldValue(binding_file->contract,binding,"service_entry",&load)==L"OpenAI-1"&&!binding.contains("service_entry")&&!binding.contains("service_id"),"Account-backed service must derive from app.service_id and stay unstored");
    const auto local=cred::find_current_row(binding_file,"demo-binding-processing-edge");Check(FileFieldValue(binding_file->contract,local->obj,"service_entry",&load).empty()&&!local->obj.contains("service_account_id"),"Accountless local binding must not invent an access provider override");
    auto protected_load=load;for(auto& file:protected_load.files)if(file.contract.identity=="app")file.contract.secret_fields.push_back("service_id");
    Check(FileFieldReferences(binding_file->contract,binding,"service_entry",protected_load).empty(),"Projection must not read a secret intermediate service field");
    protected_load=load;for(auto& file:protected_load.files)if(file.contract.identity=="app")file.contract.hidden_fields.push_back("service_id");Check(FileFieldReferences(binding_file->contract,binding,"service_entry",protected_load).empty(),"Projection must not read a hidden intermediate service field");
    protected_load=load;for(auto& file:protected_load.files)if(file.contract.identity=="service")for(auto& row:file.current_rows)if(row.obj["id"]=="demo-service-official-1")row.deleted=true;
    Check(FileFieldReferences(binding_file->contract,binding,"service_entry",protected_load).empty(),"Projection must not expose deleted final records");
    auto duplicate=*cred::find_entity_file(load,"service","demo-service-official-1");duplicate.contract.file="synthetic-ambiguous-service.jsonl";protected_load=load;protected_load.files.push_back(duplicate);
    Check(FileFieldReferences(binding_file->contract,binding,"service_entry",protected_load).empty(),"Projection must reject ambiguous final target IDs");
    auto cycle=load;for(auto& file:cycle.files)if(file.contract.identity=="ai-identity"){auto deep=cred::find_current_row(&file,"demo-ai-review")->obj;deep["id"]="demo-ai-deep";deep["name"]="Deep-Identity-1";deep["parent_ai_id"]="demo-ai-codex";auto added=file.current_rows.front();added.obj=deep;file.current_rows.push_back(added);for(auto& row:file.current_rows)if(row.obj["id"]=="demo-ai-hermes")row.obj["parent_ai_id"]="demo-ai-deep";}
    Check(FileFieldReferences(ai_file->contract,ai,"descendant_ai",cycle).size()==3,"Iterative hierarchy must traverse successive levels and terminate a cycle without adding its root");
    const auto contract_bytes=Read(source/"folder-contract.jsonl");for(const auto property:{"project","recursive"}){
        auto declarations=Rows(contract_bytes);for(auto& row:declarations)if(row["identity"]=="ai-identity")row["ui"]["references"]["descendant_ai"][property]=17;
        Write(source/"folder-contract.jsonl",Lines(declarations));Check(!cred::load_folder(source).ok,"Malformed query properties must return contract errors");
    }Write(source/"folder-contract.jsonl",contract_bytes);
    const auto destination=root/"ai-generated",executable=cred::executable_directory();std::string code;Check(PrepareWorkspaceFiles(source,destination,executable,code),"Existing generator must accept new catalog and draft records");
    int proxies=0;for(const auto& entry:std::filesystem::directory_iterator(destination/"credential_proxy"))if(entry.path().filename().u8string().rfind("proxy-",0)==0)++proxies;
    Check(proxies==2&&cred::load_grant_directory(destination/"permissions_management").event_count==0,"Seven draft bindings must not generate routes or grants beyond the original two proxy configurations");
    WorkspaceOptions options;options.credential_directory=source;options.workspace_root=root/"ai-workspaces";options.permissions_directory=options.workspace_root/"permissions_management";options.user_config_path=root/"ai-settings.jsonl";
    const auto app=CreateAppWindow(GetModuleHandleW(nullptr),cred::AppContext{},options);SendMessageW(app,WM_COMMAND,kWorkspaceFolder,0);const auto session=reinterpret_cast<WorkspaceSession*>(GetPropW(app,L"CredWorkspaceSession"));const auto page=session->pages[1];SelectFolderCollection(page,ai_file->contract.file);SelectFolderRecord(page,"demo-ai-hermes");
    auto state=reinterpret_cast<folder::FolderViewState*>(GetWindowLongPtrW(page,GWLP_USERDATA));ShowWindow(app,SW_SHOW);Pump();MoveWindow(app,0,0,theme::Px(1800),theme::Px(1100),TRUE);UpdateWindow(app);ClickControl(state->detail_host,state->group_buttons[0]);CaptureService(app,L"ai-hierarchy-main.bmp");
    ClickControl(state->detail_host,state->group_buttons[1]);for(int i=0;i<10;++i)SendMessageW(state->detail_host,WM_VSCROLL,SB_LINEDOWN,0);CaptureService(app,L"ai-execution-relations.bmp");
    SelectFolderRecord(page,"demo-ai-codex");const auto parent_index=static_cast<size_t>(std::find(state->detail_fields.begin(),state->detail_fields.end(),"parent_ai_id")-state->detail_fields.begin());ClickControl(state->detail_host,state->show_buttons[parent_index]);Pump();Check(cred::field_raw(CurrentFolderRow(page)->obj,"id")=="demo-ai-hermes"&&IsWindowVisible(page),"Same-collection parent navigation must keep the real AI record visible");
    SelectFolderCollection(page,binding_file->contract.file);SelectFolderRecord(page,"demo-binding-coding-host");MoveWindow(app,0,0,theme::Px(1800),theme::Px(1100),TRUE);UpdateWindow(app);ClickControl(state->detail_host,state->group_buttons[0]);CaptureService(app,L"ai-bindings-main.bmp");
    const auto before=Read(source/"L4_2-ExecutionBindings.jsonl");ai_binding_discard=true;SetTimer(nullptr,0,20,EditAiBinding);SendMessageW(page,WM_COMMAND,kFolderEdit,0);Check(ai_binding_editor_checked&&Read(source/"L4_2-ExecutionBindings.jsonl")==before,"Cancel must discard binding account changes and computed values");
    ai_binding_discard=false;ai_binding_editor_checked=false;SetTimer(nullptr,0,20,EditAiBinding);SendMessageW(page,WM_COMMAND,kFolderEdit,0);Check(ai_binding_editor_checked,"Binding must save through the shared revision editor");WaitUi([&]{return !state->reload.Busy();},"AI binding refresh timed out");
    load=cred::load_folder(source);const auto saved_file=cred::find_entity_file(load,"ai-binding","demo-binding-coding-host");const auto saved=cred::find_current_row(saved_file,"demo-binding-coding-host");Check(saved&&saved->rev==2&&saved->obj["model_id"]=="modelsvc-claude-opus"&&!saved->obj.contains("service_account_id")&&!saved->obj.contains("service_entry")&&!saved->obj.contains("service_id")&&!saved->obj.contains("application")&&!saved->obj.contains("usage_form")&&saved->obj["state"]=="draft","Save must append one draft revision without duplicated derived service or application fields");
    for(const auto collection:{"L2_1-ExecutionEnvironments.jsonl","L2_2-ModelServices.jsonl"}){SelectFolderCollection(page,collection);MoveWindow(app,0,0,theme::Px(1800),theme::Px(1100),TRUE);UpdateWindow(app);CaptureService(app,std::string(collection).find("ModelServices")!=std::string::npos?L"ai-models-main.bmp":L"ai-environments-main.bmp");}
    SelectFolderCollection(page,"L2-Services.jsonl");SelectFolderRecord(page,"demo-service-cloud-ai");MoveWindow(app,0,0,theme::Px(1800),theme::Px(1100),TRUE);UpdateWindow(app);CaptureService(app,L"ai-service-main.bmp");DestroyWindow(app);Pump();std::cout<<"AI relationship checks passed: "<<checks<<"\n";
}
HWND FieldAction(HWND editor,HWND field,const wchar_t* text){
    if(!field)return nullptr;for(int offset=2;offset<9;++offset){const auto control=GetDlgItem(editor,GetDlgCtrlID(field)+offset);wchar_t kind[32]{};GetClassNameW(control,kind,32);if(_wcsicmp(kind,L"EDIT")==0||_wcsicmp(kind,L"COMBOBOX")==0)break;if(controls::ReadText(control).find(text)!=std::wstring::npos)return control;}return nullptr;
}
bool model_editor_discard=false,model_editor_checked=false;
void CALLBACK EditModelService(HWND,UINT,UINT_PTR timer,DWORD){
    const auto editor=FindTestWindow(L"CredLedgerCredRecordDialog",nullptr);if(!editor||!IsWindowVisible(editor))return;KillTimer(nullptr,timer);service_editor=editor;
    const auto base=LabeledEditor(editor,L"API 基础地址 /"),authority=LabeledEditor(editor,L"服务入口 /");Check(base&&authority&&(GetWindowLongPtrW(authority,GWL_STYLE)&ES_READONLY),"API authority must be a read-only shared computed field");
    Check(FieldAction(editor,base,L"打开")&&IsWindowEnabled(FieldAction(editor,base,L"打开")),"API URL must have an applicable Open action");
    controls::SetText(base,L"javascript:alert(1)");Check(!IsWindowEnabled(FieldAction(editor,base,L"打开"))&&controls::ReadText(authority).empty(),"Unsafe URL edits must disable Open and clear computed authority");
    controls::SetText(base,L"https://api.example.com:9443/v1");Check(controls::ReadText(authority)==L"api.example.com:9443"&&IsWindowEnabled(FieldAction(editor,base,L"打开")),"API edits must refresh authority and applicability without extra stored fields");
    ClickControl(editor,NamedControl(editor,L"+ 添加文档链接"));auto documentation=LabeledEditor(editor,L"文档链接-2");Check(documentation!=nullptr,"Documentation links must add an independent second numbered field");
    controls::SetText(documentation,L"https://docs.example.com/model");Check(FieldAction(editor,documentation,L"打开")&&IsWindowEnabled(FieldAction(editor,documentation,L"打开"))&&FieldAction(editor,documentation,L"删除"),"New documentation row must acquire Open/Copy/Delete shared actions");
    auto sequence=cred::clipboard_sequence();ClickControl(editor,FieldAction(editor,documentation,L"复制"));Check(cred::clipboard_sequence()!=sequence,"Documentation Copy must use actual shared clipboard path without opening a browser");
    ClickControl(editor,NamedControl(editor,L"+ 添加文档链接"));const auto third=LabeledEditor(editor,L"文档链接-3");Check(third!=nullptr,"Documentation list must not be capped at two entries");ClickControl(editor,FieldAction(editor,third,L"删除"));Check(!LabeledEditor(editor,L"文档链接-3")&&LabeledEditor(editor,L"文档链接-2"),"Deleting a document draft row must preserve other rows");
    const auto account=LabeledEditor(editor,L"访问密钥 /");Check(account&&FieldAction(editor,account,L"查看")&&FieldAction(editor,account,L"删除"),"Optional key selection must support View and draft removal");
    SetTimer(nullptr,0,20,CloseServiceReference);ClickControl(editor,FieldAction(editor,account,L"查看"));ClickControl(editor,FieldAction(editor,LabeledEditor(editor,L"访问密钥 /"),L"删除"));Check(!LabeledEditor(editor,L"访问密钥 /"),"Removing optional account field must not delete the referenced account");
    const auto token=LabeledEditor(editor,L"测试秘密 /"),reveal=FieldAction(editor,token,L"显示");Check(token&&reveal&&SendMessageW(token,EM_GETPASSWORDCHAR,0,0),"Synthetic secret fields must retain shared masking");ClickControl(editor,reveal);Check(controls::ReadText(token)==L"DEMO-MODEL-TOKEN","Shared secret reveal must preserve actual synthetic value");
    sequence=cred::clipboard_sequence();const auto hook=SetWindowsHookExW(WH_CBT,ConfirmFieldCopy,nullptr,GetCurrentThreadId());ClickControl(editor,FieldAction(editor,token,L"复制"));UnhookWindowsHookEx(hook);Check(cred::clipboard_sequence()!=sequence,"Secret Copy must keep existing confirmation/audit path");
    for(const auto label:{L"▼ 基本信息",L"▼ 模型资料",L"▼ 访问与前置依赖",L"▼ 后续关联",L"▼ 补充与备注"})if(const auto button=NamedControl(editor,label))ClickControl(editor,button);SendMessageW(editor,WM_VSCROLL,SB_TOP,0);CaptureService(editor,L"model-service-editor-docs.bmp");
    if(model_editor_discard)DiscardEditor(editor);else SendMessageW(editor,WM_COMMAND,12001,0);model_editor_checked=!IsWindow(editor);
}
void ModelServiceTests(const std::filesystem::path& root){
    const auto source=root/"model-service-source";std::filesystem::copy(std::filesystem::path(CRED_TEST_FIXTURE_DIR),source,std::filesystem::copy_options::recursive);
    auto load=cred::load_folder(source);Check(load.ok&&load.files.size()==15&&!std::filesystem::exists(source/"L2_2-Models.jsonl"),"Combined actual catalog must replace the batch-only model draft without compatibility copies");
    const auto file=cred::find_entity_file(load,"model-service","modelsvc-gpt-official");const auto row=cred::find_current_row(file,"modelsvc-gpt-official")->obj;Check(file&&file->current_rows.size()==18&&cred::derive_table_fields(*file)==std::vector<std::string>({"name","function_description","prerequisites","downstream","service_source","model_display","service_entry","state","id","note"}),"Combined model/service catalog must use the common columns plus model/service fields");
    Check(FileFieldValue(file->contract,row,"service_entry",&load)==L"api.openai.com"&&!row.contains("service_entry")&&cred::is_readonly_field(file->contract,"service_entry"),"Service entry must derive host/port without duplicate editable address");
    const auto local=cred::find_current_row(file,"modelsvc-qwen-local")->obj;Check(FileFieldValue(file->contract,local,"service_entry",&load)==L"localhost:11435"&&!local.contains("service_account_id"),"Accountless local model service must retain explicit local endpoint and device");
    Check(FileFieldReferences(file->contract,row,"subsequent_associations",load).size()==2,"Downstream application instances must query the one authoritative binding reference");
    for(const auto bad:{"file:///C:/Windows/notepad.exe","javascript:alert(1)","https://user:password@example.com","https://example.com\\path","https://example.com/ space","powershell:hello","https://"}){auto value=row;value["api_base_url"]=bad;Check(cred::field_web_url(file->contract,value,"api_base_url").empty(),"Unsafe URL must not become an Open action");}
    auto nested=load;for(auto& part:nested.files)if(part.contract.identity=="app"){part.contract.hidden_fields.push_back("private");for(auto& record:part.current_rows)record.obj["private"]={{"service_id","demo-service-official-1"},{"name","Hidden account name"}};}
    auto projected=cred::find_entity_file(load,"ai-binding","demo-binding-coding-host")->contract;projected.ui["references"]["service_entry"]={{"identity","app"},{"field","test_account"},{"project",{{"identity","service"},{"field","/private/service_id"}}}};auto binding=cred::find_current_row(cred::find_entity_file(load,"ai-binding","demo-binding-coding-host"),"demo-binding-coding-host")->obj;binding["test_account"]="demo-account-official-1";
    Check(FileFieldReferences(projected,binding,"service_entry",nested).empty(),"Projection must preserve hidden parent-object boundaries for nested fields");projected.ui["references"]["service_account_id"]={{"identity","app"},{"field","test_account"},{"label_field","/private/name"}};Check(FileFieldValue(projected,binding,"service_account_id",&nested)==L"demo-account-official-1","Hidden nested reference labels must fall back to stable IDs");
    const auto original_contract=Read(source/"folder-contract.jsonl");for(const auto property:{"link_fields","url_host_fields"}){auto declarations=Rows(original_contract);for(auto& declaration:declarations)if(declaration["identity"]=="model-service")declaration["ui"][property]=42;Write(source/"folder-contract.jsonl",Lines(declarations));Check(!cred::load_folder(source).ok,"Malformed link declarations must return bounded contract errors");}
    {auto declarations=Rows(original_contract);for(auto& declaration:declarations)if(declaration["identity"]=="ai-binding")declaration["ui"]["references"]["application"]["label_field"]="";Write(source/"folder-contract.jsonl",Lines(declarations));Check(!cred::load_folder(source).ok,"Empty projected label field must reject like a direct label declaration");}Write(source/"folder-contract.jsonl",original_contract);
    auto fixture=Rows(Read(source/"L2_2-ModelServices.jsonl"));fixture[0]["access_token"]="DEMO-MODEL-TOKEN";Write(source/"L2_2-ModelServices.jsonl",Lines(fixture));auto declarations=Rows(original_contract);for(auto& declaration:declarations)if(declaration["identity"]=="model-service"){declaration["secret_fields"].push_back("access_token");declaration["field_labels"]["access_token"]="测试秘密 / Synthetic secret";}Write(source/"folder-contract.jsonl",Lines(declarations));
    WorkspaceOptions options;options.credential_directory=source;options.workspace_root=root/"model-workspaces";options.permissions_directory=options.workspace_root/"permissions_management";options.user_config_path=root/"model-settings.jsonl";
    const auto app=CreateAppWindow(GetModuleHandleW(nullptr),cred::AppContext{},options);SendMessageW(app,WM_COMMAND,kWorkspaceFolder,0);const auto session=reinterpret_cast<WorkspaceSession*>(GetPropW(app,L"CredWorkspaceSession"));const auto page=session->pages[1];Check(SelectFolderCollection(page,"L2_2-ModelServices.jsonl")&&SelectFolderRecord(page,"modelsvc-gpt-official"),"Combined collection must be selectable through the original shared workspace");
    auto state=reinterpret_cast<folder::FolderViewState*>(GetWindowLongPtrW(page,GWLP_USERDATA));ShowWindow(app,SW_SHOW);Pump();MoveWindow(app,0,0,theme::Px(1800),theme::Px(1100),TRUE);UpdateWindow(app);
    const auto detail_index=static_cast<size_t>(std::find(state->detail_fields.begin(),state->detail_fields.end(),"api_base_url")-state->detail_fields.begin());Check(state->show_buttons[detail_index]&&controls::ReadText(state->show_buttons[detail_index]).find(L"打开")!=std::wstring::npos&&IsWindowEnabled(state->show_buttons[detail_index]),"Read-only main details must expose applicable Open and Copy actions");
    ClickControl(state->detail_host,state->group_buttons[0]);ClickControl(state->detail_host,state->group_buttons[1]);CaptureService(app,L"model-service-official-main.bmp");
    SelectFolderRecord(page,"modelsvc-qwen-local");CaptureService(app,L"model-service-local-main.bmp");SelectFolderRecord(page,"modelsvc-deepseek-cloud");ClickControl(state->detail_host,state->group_buttons[2]);CaptureService(app,L"model-service-cloud-main.bmp");SelectFolderRecord(page,"modelsvc-gpt-official");
    const auto before=Read(source/"L2_2-ModelServices.jsonl"),accounts=Read(source/"L1_5-InfrastructureAccounts.jsonl");model_editor_discard=true;SetTimer(nullptr,0,20,EditModelService);SendMessageW(page,WM_COMMAND,kFolderEdit,0);Check(model_editor_checked&&Read(source/"L2_2-ModelServices.jsonl")==before,"Cancel must discard document additions, URL edits and removed references");
    model_editor_discard=false;model_editor_checked=false;SetTimer(nullptr,0,20,EditModelService);SendMessageW(page,WM_COMMAND,kFolderEdit,0);Check(model_editor_checked,"Combined record must save through shared original revision editor");WaitUi([&]{return !state->reload.Busy();},"Model service save refresh timed out");load=cred::load_folder(source);const auto saved=cred::find_current_row(cred::find_entity_file(load,"model-service","modelsvc-gpt-official"),"modelsvc-gpt-official");
    Check(saved&&saved->rev==2&&saved->obj["documentation_url-2"]=="https://docs.example.com/model"&&saved->obj["api_base_url"]=="https://api.example.com:9443/v1"&&!saved->obj.contains("service_account_id")&&!saved->obj.contains("service_entry")&&saved->obj["access_token"]=="DEMO-MODEL-TOKEN"&&Read(source/"L1_5-InfrastructureAccounts.jsonl")==accounts,"Save must append one revision without deleting target account, leaking secrets or storing derived authority");DestroyWindow(app);Pump();
    const auto destination=root/"model-generated",executable=cred::executable_directory();std::string code;Check(PrepareWorkspaceFiles(source,destination,executable,code),"Combined inventory must remain compatible with unchanged generation");int proxies=0;for(const auto& entry:std::filesystem::directory_iterator(destination/"credential_proxy"))if(entry.path().filename().u8string().rfind("proxy-",0)==0)++proxies;Check(proxies==2&&cred::load_grant_directory(destination/"permissions_management").event_count==0,"New model/service inventory must not provision additional routes or grants");std::cout<<"model/service shared field checks passed: "<<checks<<"\n";
}

bool key_editor_discard=false,key_editor_checked=false;
void CALLBACK EditServiceKey(HWND,UINT,UINT_PTR timer,DWORD){
    const auto editor=FindTestWindow(L"CredLedgerCredRecordDialog",nullptr);if(!editor||!IsWindowVisible(editor))return;KillTimer(nullptr,timer);service_editor=editor;
    Check(NamedControl(editor,L"▶ 机器字段")!=nullptr,"Key runtime/machine metadata must default to collapsed");
    const auto secret=LabeledEditor(editor,L"密钥值 /"),reveal=FieldAction(editor,secret,L"显示");Check(secret&&reveal&&SendMessageW(secret,EM_GETPASSWORDCHAR,0,0),"Service key must use shared masked secret field");
    ClickControl(editor,reveal);Check(controls::ReadText(secret)==L"DEMO","Reveal must show the existing single key value");ClickControl(editor,FieldAction(editor,secret,L"隐藏"));Check(SendMessageW(secret,EM_GETPASSWORDCHAR,0,0)!=0,"Hide must restore masking");
    const auto sequence=cred::clipboard_sequence();const auto hook=SetWindowsHookExW(WH_CBT,ConfirmFieldCopy,nullptr,GetCurrentThreadId());ClickControl(editor,FieldAction(editor,secret,L"复制"));UnhookWindowsHookEx(hook);Check(cred::clipboard_sequence()!=sequence,"Key copy must use confirmed shared clipboard/audit path");
    const auto account=LabeledEditor(editor,L"所属账号 /"),provider=LabeledEditor(editor,L"所属服务 /"),owner=LabeledEditor(editor,L"账号所属身份 /");Check(account&&provider&&owner&&controls::ReadText(provider)==L"OpenAI-1"&&(GetWindowLongPtrW(provider,GWL_STYLE)&ES_READONLY)&&(GetWindowLongPtrW(owner,GWL_STYLE)&ES_READONLY),"Key service and account owner must derive read-only from owning account");
    SetTimer(nullptr,0,20,CloseServiceReference);ClickControl(editor,FieldAction(editor,account,L"查看"));
    controls::SetText(account,L"demo-account-official-2");Check(controls::ReadText(provider)==L"Anthropic-1","Changing draft owning account must refresh derived service");controls::SetText(account,L"demo-account-official-1");
    for(const auto caption:{L"密钥值 /",L"所属服务 /"})Check(!FieldAction(editor,LabeledEditor(editor,caption),L"删除"),"Required secret and computed fields must not acquire Delete");
    ClickControl(editor,NamedControl(editor,L"+ 添加管理链接"));ClickControl(editor,NamedControl(editor,L"+ 添加文档链接"));
    auto management=LabeledEditor(editor,L"管理链接-2"),documentation=LabeledEditor(editor,L"文档链接-2");Check(management&&documentation,"Management and documentation links must increment independently");
    controls::SetText(management,L"https://console.example.com/keys/second");controls::SetText(documentation,L"https://docs.example.com/keys/second");
    Check(FieldAction(editor,management,L"复制")&&FieldAction(editor,management,L"删除")&&IsWindowEnabled(FieldAction(editor,management,L"打开")),"Added link rows must have applicable shared Copy/Delete/Open");
    ClickControl(editor,NamedControl(editor,L"+ 添加管理链接"));const auto third=LabeledEditor(editor,L"管理链接-3");ClickControl(editor,FieldAction(editor,third,L"删除"));Check(!LabeledEditor(editor,L"管理链接-3")&&LabeledEditor(editor,L"文档链接-2"),"Removing a staged link must preserve independent documentation links");
    for(const auto label:{L"▼ 基本信息",L"▼ 密钥内容",L"▼ 所属关系",L"▼ 使用说明",L"▼ 后续关联",L"▼ 补充与备注"})if(const auto button=NamedControl(editor,label))ClickControl(editor,button);SendMessageW(editor,WM_VSCROLL,SB_TOP,0);CaptureService(editor,L"service-key-editor-links.bmp");
    if(key_editor_discard)DiscardEditor(editor);else SendMessageW(editor,WM_COMMAND,12001,0);key_editor_checked=!IsWindow(editor);
}
struct ColumnWidthTrace { int changed=0; };
LRESULT CALLBACK TraceColumnWidth(HWND hwnd,UINT message,WPARAM wp,LPARAM lp,UINT_PTR,DWORD_PTR data){
    if(message==LVM_SETCOLUMNWIDTH&&ListView_GetColumnWidth(hwnd,static_cast<int>(wp))!=static_cast<int>(LOWORD(lp)))++reinterpret_cast<ColumnWidthTrace*>(data)->changed;
    return DefSubclassProc(hwnd,message,wp,lp);
}
// 跟踪列宽通知和重复刷新前后控件布局，目的是发现不必要的反复调整；不设置新的性能门槛或扩大产品行为。
void LayoutStabilityTests(const std::filesystem::path& root){
    const auto source=root/"layout-source";std::filesystem::copy(std::filesystem::path(CRED_TEST_FIXTURE_DIR),source,std::filesystem::copy_options::recursive);
    WorkspaceOptions options;options.credential_directory=source;options.workspace_root=root/"layout-workspaces";options.permissions_directory=options.workspace_root/"permissions_management";options.user_config_path=root/"layout-settings.jsonl";
    std::string seed_error;Check(PrepareWorkspaceFiles(source,options.workspace_root,cred::executable_directory(),seed_error),"Layout fixtures must generate only temporary core workspaces");
    const auto app=CreateAppWindow(GetModuleHandleW(nullptr),cred::AppContext{},options);Check(app!=nullptr,"Layout fixture must create");KillTimer(app,92);ShowWindow(app,SW_SHOW);SendMessageW(app,WM_COMMAND,kWorkspaceFolder,0);
    const auto session=reinterpret_cast<WorkspaceSession*>(GetPropW(app,L"CredWorkspaceSession"));const auto page=session->pages[1];MoveWindow(app,0,0,theme::Px(1800),theme::Px(1100),TRUE);Pump();
    for(const auto id:{"demo-key-openai-1","demo-cred-ssh","demo-key-openai-1"}){
        const auto load=cred::load_folder(source);const auto file=cred::find_entity_file(load,"credential",id);Check(file!=nullptr,"Layout sample must exist");Check(SelectFolderCollection(page,file->contract.file),"Layout sample collection must select");
        auto* state=reinterpret_cast<folder::FolderViewState*>(GetWindowLongPtrW(page,GWLP_USERDATA));theme::DpiScope dpi(page);Check(file->contract.ui.value("fit_columns",false),"Layout sample must exercise fitted columns");
        ColumnWidthTrace trace;SetWindowSubclass(state->table,TraceColumnWidth,17,reinterpret_cast<DWORD_PTR>(&trace));
        folder::AutoSizeColumns(state);std::cout<<file->contract.file<<" repeated sizing mutations="<<trace.changed<<"\n";
        Check(trace.changed==0,"Unchanged fitted table must not expand and shrink its columns on relayout");
        RECT area{};GetClientRect(state->table,&area);int total=0;for(size_t i=0;i<state->visible_fields.size();++i)total+=ListView_GetColumnWidth(state->table,static_cast<int>(i));Check(total<=area.right,"Fitted columns must remain inside the main table");
        SetFocus(state->table);const auto selected=controls::SelectedRecord(state->table);const auto focus=GetFocus();folder::LayoutFolder(page,state);Pump();
        if(focus!=state->table)std::cout<<"layout focus acquisition unavailable; checking retained actual focus="<<focus<<"\n";
        if(trace.changed||controls::SelectedRecord(state->table)!=selected||GetFocus()!=focus)std::cerr<<"layout state changed widths="<<trace.changed<<" selected="<<selected<<"/"<<controls::SelectedRecord(state->table)<<" focus="<<focus<<"/"<<GetFocus()<<"\n";
        Check(trace.changed==0&&controls::SelectedRecord(state->table)==selected&&GetFocus()==focus,"Same-size layout must preserve fitted widths, selection and focus");RemoveWindowSubclass(state->table,TraceColumnWidth,17);
    }
    const auto common_headers=[&](HWND current){
        const auto table=GetDlgItem(current,kFolderTable),header=ListView_GetHeader(table);const int count=Header_GetItemCount(header);
        for(const auto& item:std::vector<std::pair<int,const wchar_t*>>{{0,L"自定义昵称"},{1,L"功能说明"},{2,L"前置依赖"},{3,L"后续关联"},{4,L"类型"},{count-3,L"状态"},{count-2,L"唯一标识 ID"},{count-1,L"备注"}}){
            wchar_t text[256]{};HDITEMW column{};column.mask=HDI_TEXT;column.pszText=text;column.cchTextMax=256;Header_GetItem(header,item.first,&column);
            if(std::wstring(text).find(item.second)==std::wstring::npos)std::cerr<<"column mismatch "<<CurrentFolderCollection(current)<<" index="<<item.first<<" actual="<<cred::wide_to_utf8(text)<<"\n";
            Check(std::wstring(text).find(item.second)!=std::wstring::npos,"All JSONL tables must retain the same common heading sequence around dedicated columns");
        }
    };
    for(const auto& file:FolderCollections(page)){Check(SelectFolderCollection(page,file),"Aligned collection must select");common_headers(page);}
    for(const int command:{static_cast<int>(IDM_OPEN_CRED_FOLDER),static_cast<int>(IDM_PERMISSIONS),static_cast<int>(IDM_GATEWAY),static_cast<int>(IDM_GIT_HELPER)}){
        SendMessageW(app,WM_COMMAND,command,0);const auto current=session->pages[1],navigation=GetDlgItem(app,15806);const auto files=FolderCollections(current);
        Check(SendMessageW(navigation,LB_GETCOUNT,0,0)==static_cast<LRESULT>(files.size()+1),"Sidebar must contain one overview followed by physical JSONL entries");
        SendMessageW(navigation,LB_SETCURSEL,0,0);SendMessageW(app,WM_COMMAND,MAKEWPARAM(15806,LBN_SELCHANGE),reinterpret_cast<LPARAM>(navigation));
        Check(CurrentFolderCollection(current).empty(),"First sidebar row must open the overview");
        SendMessageW(navigation,LB_SETCURSEL,1,0);SendMessageW(app,WM_COMMAND,MAKEWPARAM(15806,LBN_SELCHANGE),reinterpret_cast<LPARAM>(navigation));
        Check(CurrentFolderCollection(current)==files.front(),"First JSONL must use the index immediately after overview");common_headers(current);
        const auto view=reinterpret_cast<folder::FolderViewState*>(GetWindowLongPtrW(current,GWLP_USERDATA));
        for(const auto& file:view->load.files)if(!file.current_rows.empty()){SelectFolderCollection(current,file.contract.file);break;}
        common_headers(current);
        CaptureService(app,(L"common-columns-f"+std::to_wstring(session->feature)+L".bmp").c_str());
        SelectFolderCollection(current,files.front());
        SendMessageW(app,WM_COMMAND,kWorkspaceBack,0);Check(CurrentFolderCollection(current).empty(),"Back must restore overview after removing Workspace");
    }
    DestroyWindow(app);Pump();std::cout<<"layout stability checks passed: "<<checks<<"\n";
}
std::string custom_key,custom_type,custom_value,generated_record_id;
int generic_editor_mode=0;
HWND custom_owner=nullptr;
void CALLBACK FillCustomField(HWND,UINT,UINT_PTR timer,DWORD){
    const auto title=locale::Text(L"ui.add_custom_field");auto editor=FindWindowExW(custom_owner,nullptr,L"CredLedgerCredRecordDialog",title.c_str());if(!editor)editor=FindTestWindow(L"CredLedgerCredRecordDialog",title.c_str());if(!editor)return;KillTimer(nullptr,timer);
    controls::SetText(GetDlgItem(editor,12200),cred::utf8_to_wide(custom_key));
    const std::vector<std::string> types={"string","number","boolean","object","array","null"};SendMessageW(GetDlgItem(editor,12201),CB_SETCURSEL,std::find(types.begin(),types.end(),custom_type)-types.begin(),0);
    controls::SetText(GetDlgItem(editor,12202),cred::utf8_to_wide(custom_value));SendMessageW(editor,WM_COMMAND,12001,0);Check(!IsWindow(editor),"Typed custom field must close after validation");
}
void AddGenericTestField(HWND editor,const char* key,const char* type,const char* value){
    custom_key=key;custom_type=type;custom_value=value;custom_owner=editor;SetTimer(nullptr,0,20,FillCustomField);ClickControl(editor,GetDlgItem(editor,12006));
}
void CALLBACK EditGenericRecord(HWND,UINT,UINT_PTR timer,DWORD){
    const auto editor=FindTestWindow(L"CredLedgerCredRecordDialog",nullptr);if(!editor||!IsWindowEnabled(editor))return;KillTimer(nullptr,timer);
    const auto id=LabeledEditor(editor,L"Internal ID"),name=LabeledEditor(editor,L"Nickname");Check(id&&name,"Contract must map machine ID and human nickname in the same editor");
    Check((GetWindowLongPtrW(id,GWL_STYLE)&ES_READONLY)&&!FieldAction(editor,id,L"删除")&&!FieldAction(editor,name,L"删除"),"Stable keys and required fields must not be deletable");
    Check(!FieldAction(editor,LabeledEditor(editor,L"protected-value-1"),L"删除"),"Removing a repeated tuple must preserve its hidden machine field");
    if(generic_editor_mode==0){
        generated_record_id=cred::wide_to_utf8(controls::ReadText(id));Check(generated_record_id.size()==64,"New records must generate the configured ID once");
        controls::SetText(name,L"Sample-1");const auto target=LabeledEditor(editor,L"Target");ClickControl(editor,FieldAction(editor,target,L"选择"));Check(controls::ReadText(target)==L"fixed-target-1","Nickname selection must store the stable target ID");
        AddGenericTestField(editor,"custom-text-1","string","example");AddGenericTestField(editor,"custom-empty-1","string","");AddGenericTestField(editor,"custom-number-1","number","0");AddGenericTestField(editor,"custom-flag-1","boolean","false");AddGenericTestField(editor,"custom-list-1","array","[]");AddGenericTestField(editor,"custom-object-1","object","{}");AddGenericTestField(editor,"custom-null-1","null","null");
        AddGenericTestField(editor,"discard-field-1","string","temporary");ClickControl(editor,FieldAction(editor,LabeledEditor(editor,L"discard-field-1"),L"删除"));Check(!LabeledEditor(editor,L"discard-field-1"),"Optional custom field removal must rebuild the existing editor");
        const auto text=LabeledEditor(editor,L"custom-text-1");ClickControl(editor,FieldAction(editor,text,L"复制"));Check(cred::clipboard_sequence()!=0,"Custom rows must reuse shared Copy");
    }else{
        Check(cred::wide_to_utf8(controls::ReadText(id))==generated_record_id,"Editing must preserve generated stable ID");controls::SetText(name,L"Renamed-1");
        if(generic_editor_mode==1){AddGenericTestField(editor,"cancelled-field-1","string","draft");DiscardEditor(editor);return;}
        ClickControl(editor,FieldAction(editor,LabeledEditor(editor,L"custom-text-1"),L"删除"));
    }
    CaptureService(editor,L"generic-jsonl-editor.bmp");SendMessageW(editor,WM_COMMAND,12001,0);Check(!IsWindow(editor),"Generic editor must save through the shared record writer");
}
// 不同 JSON 类型/自定义字段通过真实共享编辑器转换与校验；取消不写，错误保留草稿，不能修改嵌入 fixture 让期望跟随实现。
void GenericEditorTests(const std::filesystem::path& root){
    const auto source=root/"generic-source";std::filesystem::create_directories(source);
    nlohmann::json contract={{"v",1},{"kind","folder-contract"},{"file","records.jsonl"},{"label","Records"},{"identity","sample"},{"key_fields",{"id"}},{"required_fields",{"id","name","v","entity","state"}},{"readonly_fields",{"v","entity","rev","op","origin","created_ts","updated_ts"}},{"field_labels",{{"name","Nickname"},{"id","Internal ID"},{"target_id","Target"}}},{"defaults",{{"v",3},{"entity","sample"},{"state","draft"},{"name",""},{"target_id",""},{"id",""}}},{"ui",{{"custom_fields",true},{"append_columns",true},{"id_generator","random_hex_32"},{"columns",{"name","target_id"}},{"unlisted_group","extra"},{"groups",nlohmann::json::array({{{"id","basic"},{"label","Basic"},{"fields",{"name","target_id","id"}}},{{"id","extra"},{"label","Extra"},{"fields",nlohmann::json::array()}}})},{"references",{{"target_id",{{"identity","target"},{"label_field","name"}}}}}}}};
    contract["hidden_fields"]={"protected-key-*"};contract["defaults"]["protected-key-1"]="fixed";contract["defaults"]["protected-value-1"]="visible";
    contract["ui"]["repeatable"]=nlohmann::json::array({{{"group","extra"},{"label","Protected pair"},{"fields",{"protected-key","protected-value"}}}});
    auto target=contract;target["file"]="targets.jsonl";target["identity"]="target";target["required_fields"]={"id"};target["ui"]=nlohmann::json::object();target["defaults"]={{"v",3},{"entity","target"},{"state","draft"},{"id",""},{"name",""}};
    Write(source/"folder-contract.jsonl",contract.dump()+"\n"+target.dump()+"\n");Write(source/"records.jsonl","");Write(source/"targets.jsonl",nlohmann::json({{"v",3},{"entity","target"},{"id","fixed-target-1"},{"name","Target-Nickname-1"},{"state","draft"}}).dump()+"\n");
    WorkspaceOptions options;options.credential_directory=source;options.workspace_root=root/"generic-workspaces";options.permissions_directory=options.workspace_root/"permissions_management";options.user_config_path=root/"generic-settings.jsonl";
    const auto app=CreateAppWindow(GetModuleHandleW(nullptr),cred::AppContext{},options);Check(app!=nullptr,"Generic JSONL workspace must create");SendMessageW(app,WM_COMMAND,kWorkspaceFolder,0);const auto session=reinterpret_cast<WorkspaceSession*>(GetPropW(app,L"CredWorkspaceSession"));const auto page=session->pages[1];
    auto load=cred::load_folder(source);auto file=load.files.front();nlohmann::json result;
    generic_editor_mode=0;SetTimer(nullptr,0,20,EditGenericRecord);Check(ShowRecordDialog(page,file,file.contract,nullptr,result,[&](const auto& row){std::string error;cred::append_create(source,file.contract,row,error);return error;}),"Generic record creation must succeed");
    load=cred::load_folder(source);file=load.files.front();auto current=file.current_rows.front();Check(current.obj["id"]==generated_record_id&&current.obj["custom-number-1"].is_number()&&current.obj["custom-flag-1"]==false&&current.obj["custom-list-1"].is_array()&&current.obj["custom-object-1"].is_object()&&current.obj["custom-null-1"].is_null()&&!current.obj.contains("discard-field-1"),"Custom values must preserve JSON types without storing removed fields");
    const auto columns=cred::derive_table_fields(file);Check(columns.size()==9&&columns[0]=="name"&&columns[1]=="target_id"&&std::find(columns.begin(),columns.end(),"custom-empty-1")!=columns.end(),"Custom empty fields must become columns after the configured pinned columns");
    const auto before=Read(source/"records.jsonl");generic_editor_mode=1;SetTimer(nullptr,0,20,EditGenericRecord);Check(!ShowRecordDialog(page,file,file.contract,&current.obj,result,{})&&Read(source/"records.jsonl")==before,"Cancel must discard custom fields and nickname edits together");
    generic_editor_mode=2;SetTimer(nullptr,0,20,EditGenericRecord);Check(ShowRecordDialog(page,file,file.contract,&current.obj,result,[&](const auto& row){std::string error;cred::append_update(source,file.contract,current,row,error);return error;}),"Rename and optional field removal must share the normal revision writer");
    load=cred::load_folder(source);file=load.files.front();const auto saved=file.current_rows.front();Check(saved.obj["id"]==generated_record_id&&saved.obj["name"]=="Renamed-1"&&saved.rev==2&&saved.obj["custom-null-1"].is_null()&&!saved.obj.contains("custom-text-1")&&cred::derive_table_fields(file).size()==8,"Rename must retain identity and null values, and removed columns must disappear despite history");
    auto referring=file.contract;referring.ui["references"]["target_id"]["identity"]="sample";Check(FileFieldValue(referring,nlohmann::json{{"target_id",generated_record_id}},"target_id",&load)==L"Renamed-1","All references must resolve the current nickname through the unchanged ID");
    DestroyWindow(app);Pump();std::cout<<"generic editor checks passed: "<<checks<<"\n";
}
void ServiceKeyTests(const std::filesystem::path& root){
    const auto source=root/"service-key-source";std::filesystem::copy(std::filesystem::path(CRED_TEST_FIXTURE_DIR),source,std::filesystem::copy_options::recursive);
    auto load=cred::load_folder(source);Check(load.ok&&load.files.size()==15,"Actual service-key contracts must load");const auto file=cred::find_entity_file(load,"credential","demo-key-openai-1");const auto original=*cred::find_current_row(file,"demo-key-openai-1");
    Check(file->current_rows.size()==8&&cred::derive_table_fields(*file)==std::vector<std::string>({"name","function_description","prerequisites","downstream","kind","belonging_service","state","id","note"}),"Service keys must use aligned common columns and eight teaching rows");
    Check(FileFieldValue(file->contract,original.obj,"secret",&load)==L"••••••"&&FileFieldValue(file->contract,original.obj,"belonging_service",&load)==L"OpenAI-1"&&FileFieldValue(file->contract,original.obj,"account_owner",&load)==L"Work-Identity-1","Key main/details must mask secret and derive service/owner");
    const auto account_file=cred::find_entity_file(load,"app","demo-account-official-1");const auto account=cred::find_current_row(account_file,"demo-account-official-1")->obj;Check(FileFieldReferences(account_file->contract,account,"owned_keys",load).size()==2,"One account must inverse-resolve both owned keys without a stored list");
    const auto model_file=cred::find_entity_file(load,"model-service","modelsvc-claude-opus"),binding_file=cred::find_entity_file(load,"ai-binding","demo-binding-review-host");const auto model=cred::find_current_row(model_file,"modelsvc-claude-opus")->obj,binding=cred::find_current_row(binding_file,"demo-binding-review-host")->obj;
    Check(FileFieldValue(model_file->contract,model,"access_account",&load)==L"Anthropic-Account-1"&&FileFieldValue(model_file->contract,model,"access_provider",&load)==L"Anthropic-1","Model access must derive from one selected key");
    Check(FileFieldValue(binding_file->contract,binding,"service_account_id",&load)==L"Anthropic-Account-1"&&FileFieldValue(binding_file->contract,binding,"service_entry",&load)==L"Anthropic-1"&&!binding.contains("service_account_id")&&!binding.contains("local_service_id"),"Application instance must derive the same model/key access path without overrides");
    const auto ai_file=cred::find_entity_file(load,"ai-identity","demo-ai-codex");Check(FileFieldValue(ai_file->contract,cred::find_current_row(ai_file,"demo-ai-codex")->obj,"service_accounts",&load)==L"OpenAI-Account-1","AI service accounts must inverse-resolve model/key-derived binding references without copied account IDs");
    const auto anthropic=cred::find_current_row(file,"demo-key-anthropic-1")->obj;Check(FileFieldReferences(file->contract,anthropic,"model_services",load).size()==3,"One Anthropic key must inverse-resolve Opus, Sonnet and Haiku");
    const auto cloud=cred::find_current_row(file,"demo-key-cloud-inference-1")->obj;Check(FileFieldValue(file->contract,cloud,"belonging_service",&load)==L"Cloud-SelfHosted-1"&&FileFieldReferences(file->contract,cloud,"account_owner",load).empty(),"Accountless key must show explicit retained service without invented account");
    auto dangling=original.obj;dangling["app_id"]="missing-account";Check(FileFieldReferences(file->contract,dangling,"belonging_service",load).empty(),"Dangling account must not fall back to a conflicting runtime service");
    for(const auto restricted:{"secret","hidden"}){auto protected_load=load;for(auto& part:protected_load.files)if(part.contract.identity=="credential")if(std::string(restricted)=="secret")part.contract.secret_fields.push_back("app_id");else part.contract.hidden_fields.push_back("app_id");Check(FileFieldReferences(binding_file->contract,binding,"service_account_id",protected_load).empty(),"Every through/project hop must preserve restricted intermediate field boundaries");}
    auto ambiguous=load;auto duplicate=*account_file;duplicate.contract.file="ambiguous-account.jsonl";ambiguous.files.push_back(duplicate);Check(FileFieldReferences(model_file->contract,model,"access_account",ambiguous).empty(),"Projected account ambiguity must reject arbitrary resolution");
    auto deleted=load;for(auto& part:deleted.files)if(part.contract.file==file->contract.file)for(auto& row:part.current_rows)if(row.obj["id"]=="demo-key-anthropic-1")row.deleted=true;Check(FileFieldReferences(binding_file->contract,binding,"service_entry",deleted).empty(),"Deleted key must block downstream provider resolution");
    auto cycle=load;for(auto& part:cycle.files)if(part.contract.identity=="model-service"){part.contract.ui["references"]["loop"]={{"identity","model-service"},{"field","id"},{"through","loop"}};}Check(FileFieldReferences(cred::find_entity_file(cycle,"model-service","modelsvc-claude-opus")->contract,model,"loop",cycle).empty(),"Declared relation cycle must terminate without arbitrary depth limits");
    const auto contract_bytes=Read(source/"folder-contract.jsonl");for(const auto malformed:{nlohmann::json(42),nlohmann::json("")}){auto declarations=Rows(contract_bytes);for(auto& declaration:declarations)if(declaration["identity"]=="model-service")declaration["ui"]["references"]["access_provider"]["through"]=malformed;Write(source/"folder-contract.jsonl",Lines(declarations));Check(!cred::load_folder(source).ok,"Malformed through declarations must return contract error");}Write(source/"folder-contract.jsonl",contract_bytes);
    WorkspaceOptions options;options.credential_directory=source;options.workspace_root=root/"key-workspaces";options.permissions_directory=options.workspace_root/"permissions_management";options.user_config_path=root/"key-settings.jsonl";
    const auto app=CreateAppWindow(GetModuleHandleW(nullptr),cred::AppContext{},options);SendMessageW(app,WM_COMMAND,kWorkspaceFolder,0);const auto session=reinterpret_cast<WorkspaceSession*>(GetPropW(app,L"CredWorkspaceSession"));const auto page=session->pages[1];Check(SelectFolderCollection(page,file->contract.file)&&SelectFolderRecord(page,"demo-key-openai-1"),"Service key must use original shared workspace");
    auto state=reinterpret_cast<folder::FolderViewState*>(GetWindowLongPtrW(page,GWLP_USERDATA));ShowWindow(app,SW_SHOW);Pump();MoveWindow(app,0,0,theme::Px(1800),theme::Px(1100),TRUE);UpdateWindow(app);ClickControl(state->detail_host,state->group_buttons[0]);CaptureService(app,L"service-key-main.bmp");
    SelectFolderRecord(page,"demo-key-anthropic-1");for(size_t i=0;i<state->group_buttons.size();++i)if(state->group_collapsed[i]!=(i!=2))ClickControl(state->detail_host,state->group_buttons[i]);SendMessageW(state->detail_host,WM_VSCROLL,SB_TOP,0);CaptureService(app,L"service-key-derived-relations.bmp");ClickControl(state->detail_host,state->group_buttons[2]);ClickControl(state->detail_host,state->group_buttons[5]);SendMessageW(state->detail_host,WM_VSCROLL,SB_BOTTOM,0);CaptureService(app,L"service-key-downstream.bmp");SelectFolderRecord(page,"demo-key-openai-1");
    const auto before=Read(source/file->contract.file),accounts=Read(source/account_file->contract.file);key_editor_discard=true;SetTimer(nullptr,0,20,EditServiceKey);SendMessageW(page,WM_COMMAND,kFolderEdit,0);Check(key_editor_checked&&Read(source/file->contract.file)==before,"Cancel must discard all staged links and relation edits");
    key_editor_discard=false;key_editor_checked=false;SetTimer(nullptr,0,20,EditServiceKey);SendMessageW(page,WM_COMMAND,kFolderEdit,0);Check(key_editor_checked,"Service key must save through shared revision editor");WaitUi([&]{return !state->reload.Busy();},"Key save refresh timed out");
    auto saved_load=cred::load_folder(source);const auto saved=cred::find_current_row(cred::find_entity_file(saved_load,"credential","demo-key-openai-1"),"demo-key-openai-1");Check(saved&&saved->rev==2&&saved->obj["secret"]=="DEMO"&&saved->obj["app_id"]=="demo-account-official-1"&&saved->obj["service_id"]==original.obj["service_id"]&&saved->obj["management_url-2"]=="https://console.example.com/keys/second"&&saved->obj["documentation_url-2"]=="https://docs.example.com/keys/second"&&!saved->obj.contains("management_url-3")&&!saved->obj.contains("belonging_service")&&!saved->obj.contains("account_owner")&&!saved->obj.contains("model_services")&&Read(source/account_file->contract.file)==accounts,"Save must append one revision, retain runtime fields, omit computed fields and preserve referenced records");
    const auto saved_bytes=Read(source/file->contract.file);auto stale=original.obj;stale["note"]="stale edit";Check(!state->commands.Edit(source,file->contract,original,stale)&&Read(source/file->contract.file)==saved_bytes,"Stale shared key edit must fail CAS without overwriting saved bytes");DestroyWindow(app);Pump();
    const auto destination=root/"key-generated",executable=cred::executable_directory();std::string code;Check(PrepareWorkspaceFiles(source,destination,executable,code),"Existing generator must accept synthetic key inventory");int proxies=0;for(const auto& entry:std::filesystem::directory_iterator(destination/"credential_proxy"))if(entry.path().filename().u8string().rfind("proxy-",0)==0)++proxies;Check(proxies==2&&cred::load_grant_directory(destination/"permissions_management").event_count==0,"New keys and draft inventory must create no additional proxy routes or grants");std::cout<<"service-key shared field checks passed: "<<checks<<"\n";
}

bool password_editor_discard=false,password_editor_checked=false;
void CALLBACK EditSharedPassword(HWND,UINT,UINT_PTR timer,DWORD){
    const auto editor=FindTestWindow(L"CredLedgerCredRecordDialog",nullptr);if(!editor||!IsWindowVisible(editor))return;KillTimer(nullptr,timer);service_editor=editor;
    const auto secret=LabeledEditor(editor,L"口令值 /");Check(secret&&SendMessageW(secret,EM_GETPASSWORDCHAR,0,0)!=0,"Shared password must start masked");
    ClickControl(editor,FieldAction(editor,secret,L"显示"));Check(controls::ReadText(secret)==L"DEMO","Reveal must read original synthetic shared secret");ClickControl(editor,FieldAction(editor,secret,L"隐藏"));Check(SendMessageW(secret,EM_GETPASSWORDCHAR,0,0)!=0,"Hide must restore masking");
    const auto sequence=cred::clipboard_sequence();const auto hook=SetWindowsHookExW(WH_CBT,ConfirmFieldCopy,nullptr,GetCurrentThreadId());ClickControl(editor,FieldAction(editor,secret,L"复制"));UnhookWindowsHookEx(hook);Check(cred::clipboard_sequence()!=sequence,"Confirmed copy must use shared sensitive clipboard path");
    // 当前type_view可直接省略其他类型的分组；不要求密码编辑器生成SSH分组标题。
    Check(!NamedControl(editor,L"▼ SSH 密钥资料")&&!IsWindowVisible(LabeledEditor(editor,L"私钥口令（可选）")),"Unrelated SSH materials must stay hidden or collapsed in password editor");
    controls::SetText(LabeledEditor(editor,L"管理链接-1"),L"https://console.example.com/password");ClickControl(editor,NamedControl(editor,L"+ 添加管理链接"));const auto management=LabeledEditor(editor,L"管理链接-2");Check(management!=nullptr,"Management links must independently add the second numbered row");controls::SetText(management,L"https://console.example.com/password/second");
    ClickControl(editor,NamedControl(editor,L"+ 添加文档链接"));const auto document=LabeledEditor(editor,L"文档链接-2");Check(document!=nullptr,"Shared password must add document-2 independently");controls::SetText(document,L"https://docs.example.com/password/second");Check(FieldAction(editor,document,L"复制")&&FieldAction(editor,document,L"删除")&&IsWindowEnabled(FieldAction(editor,document,L"打开")),"New links must gain Copy/Delete/Open without a special password renderer");
    ClickControl(editor,NamedControl(editor,L"+ 添加文档链接"));ClickControl(editor,FieldAction(editor,LabeledEditor(editor,L"文档链接-3"),L"删除"));Check(!LabeledEditor(editor,L"文档链接-3")&&LabeledEditor(editor,L"管理链接-1"),"Removing one document must preserve independent management link");
    for(const auto caption:{L"▼ 基本信息",L"▼ 口令内容",L"▼ 所属与前置依赖",L"▼ 后续关联",L"▼ 补充与备注"})if(const auto button=NamedControl(editor,caption))ClickControl(editor,button);SendMessageW(editor,WM_VSCROLL,SB_BOTTOM,0);CaptureService(editor,L"shared-password-editor-links.bmp");
    if(password_editor_discard)DiscardEditor(editor);else SendMessageW(editor,WM_COMMAND,12001,0);password_editor_checked=!IsWindow(editor);
}
void SharedPasswordTests(const std::filesystem::path& root){
    const auto source=root/"shared-password-source";std::filesystem::copy(std::filesystem::path(CRED_TEST_FIXTURE_DIR),source,std::filesystem::copy_options::recursive);auto load=cred::load_folder(source);Check(load.ok&&load.files.size()==15,"Independent/shared secrets must use existing collections");
    const auto file=cred::find_entity_file(load,"credential","demo-cred-shared-password");const auto original=*cred::find_current_row(file,"demo-cred-shared-password");Check(cred::derive_table_fields(*file)==std::vector<std::string>({"name","function_description","prerequisites","downstream","kind","state","id","note"}),"Shared secret must retain the common columns and credential type");
    Check(original.obj["owner_identity_id"]=="demo-player"&&FileFieldValue(file->contract,original.obj,"secret",&load)==L"••••••","Original owner and secret masking must be preserved");
    Check(FileFieldReferences(file->contract,original.obj,"using_accounts",load).size()==2&&FileFieldValue(file->contract,original.obj,"downstream",&load).find(L"Edge-Maintenance-1")!=std::wstring::npos,"Shared secret must resolve both actual account references");
    const auto wifi=cred::find_current_row(file,"demo-wifi-passphrase-1")->obj,archive=cred::find_current_row(file,"demo-archive-passphrase-1")->obj;Check(FileFieldValue(file->contract,wifi,"downstream",&load)==L"Office-WiFi-1"&&FileFieldValue(file->contract,archive,"downstream",&load).empty(),"Service use must inverse-resolve and standalone phrase must allow no consumers");
    const auto account_file=cred::find_entity_file(load,"app","demo-login-host-maintenance");const auto account=cred::find_current_row(account_file,"demo-login-host-maintenance")->obj;Check(account["secret-1"]==""&&account["credential_id"]==original.obj["id"]&&FileFieldValue(account_file->contract,account,"target_devices",&load)==L"Host-1","Maintenance account must use one password source and derive its actual device");
    const auto service_file=cred::find_entity_file(load,"service","demo-service-office-wifi");Check(FileFieldValue(service_file->contract,cred::find_current_row(service_file,"demo-service-office-wifi")->obj,"credential_id",&load)==L"WiFi-Passphrase-1","Service must view selected secret by reference without copied value");
    const auto account_bytes=Read(source/account_file->contract.file),service_bytes=Read(source/service_file->contract.file);WorkspaceOptions options;options.credential_directory=source;options.workspace_root=root/"password-workspaces";options.permissions_directory=options.workspace_root/"permissions_management";options.user_config_path=root/"password-settings.jsonl";
    const auto app=CreateAppWindow(GetModuleHandleW(nullptr),cred::AppContext{},options);SendMessageW(app,WM_COMMAND,kWorkspaceFolder,0);const auto session=reinterpret_cast<WorkspaceSession*>(GetPropW(app,L"CredWorkspaceSession"));const auto page=session->pages[1];Check(SelectFolderCollection(page,file->contract.file)&&SelectFolderRecord(page,"demo-cred-shared-password"),"Shared secret must use the actual common workspace");auto state=reinterpret_cast<folder::FolderViewState*>(GetWindowLongPtrW(page,GWLP_USERDATA));ShowWindow(app,SW_SHOW);Pump();MoveWindow(app,0,0,theme::Px(1800),theme::Px(1100),TRUE);UpdateWindow(app);CaptureService(app,L"shared-password-main.bmp");
    for(size_t i=0;i<state->group_buttons.size();++i)if(state->group_collapsed[i]!=(i!=4))ClickControl(state->detail_host,state->group_buttons[i]);SendMessageW(state->detail_host,WM_VSCROLL,SB_TOP,0);CaptureService(app,L"shared-password-relations.bmp");
    const auto before=Read(source/file->contract.file);password_editor_discard=true;SetTimer(nullptr,0,20,EditSharedPassword);SendMessageW(page,WM_COMMAND,kFolderEdit,0);Check(password_editor_checked&&Read(source/file->contract.file)==before,"Cancel must preserve shared password file byte-for-byte");password_editor_discard=false;password_editor_checked=false;SetTimer(nullptr,0,20,EditSharedPassword);SendMessageW(page,WM_COMMAND,kFolderEdit,0);Check(password_editor_checked,"Shared password links must save through existing editor");WaitUi([&]{return !state->reload.Busy();},"Shared password refresh timed out");
    const auto saved_load=cred::load_folder(source);const auto saved=cred::find_current_row(cred::find_entity_file(saved_load,"credential","demo-cred-shared-password"),"demo-cred-shared-password");Check(saved&&saved->rev==2&&saved->obj["secret"]=="DEMO"&&saved->obj["owner_identity_id"]==original.obj["owner_identity_id"]&&saved->obj.contains("documentation_url-2")&&!saved->obj.contains("documentation_url-3")&&!saved->obj.contains("downstream")&&Read(source/account_file->contract.file)==account_bytes&&Read(source/service_file->contract.file)==service_bytes,"Save must append one revision without changing secrets, targets or storing inverse lists");
    const auto saved_bytes=Read(source/file->contract.file);auto stale=original.obj;stale["note"]="stale";Check(!state->commands.Edit(source,file->contract,original,stale)&&Read(source/file->contract.file)==saved_bytes,"Stale shared password edit must reject CAS without writes");
    SelectFolderRecord(page,"demo-archive-passphrase-1");MoveWindow(app,0,0,theme::Px(1800),theme::Px(1100),TRUE);UpdateWindow(app);CaptureService(app,L"standalone-password-main.bmp");SelectFolderCollection(page,account_file->contract.file);SelectFolderRecord(page,"demo-login-host-maintenance");MoveWindow(app,0,0,theme::Px(1800),theme::Px(1100),TRUE);UpdateWindow(app);CaptureService(app,L"shared-password-consumer.bmp");DestroyWindow(app);Pump();
    const auto destination=root/"password-generated",executable=cred::executable_directory();std::string code;Check(PrepareWorkspaceFiles(source,destination,executable,code),"Existing generator must accept shared secret inventory");int proxies=0;for(const auto& entry:std::filesystem::directory_iterator(destination/"credential_proxy"))if(entry.path().filename().u8string().rfind("proxy-",0)==0)++proxies;Check(proxies==2&&cred::load_grant_directory(destination/"permissions_management").event_count==0,"Shared phrase drafts must create no extra proxy routes/grants");std::cout<<"Shared password checks passed: "<<checks<<"\n";
}
bool ssh_editor_discard=false,ssh_editor_checked=false;
void CALLBACK EditSshKey(HWND,UINT,UINT_PTR timer,DWORD){
    const auto editor=FindTestWindow(L"CredLedgerCredRecordDialog",nullptr);if(!editor||!IsWindowVisible(editor))return;KillTimer(nullptr,timer);service_editor=editor;
    Check(NamedControl(editor,L"▶ 机器字段")!=nullptr,"SSH machine fields must default collapsed");
    if(const auto header=NamedControl(editor,L"▶ SSH 密钥资料"))ClickControl(editor,header);const auto locator=LabeledEditor(editor,L"私钥文件引用 /"),passphrase=LabeledEditor(editor,L"私钥口令（可选） /");Check(locator&&controls::ReadText(locator)==L"demo_ssh_work_1"&&!FieldAction(editor,locator,L"删除"),"SSH material must keep one managed file locator with no inline import/Delete action");
    Check(passphrase&&SendMessageW(passphrase,EM_GETPASSWORDCHAR,0,0)!=0,"Optional SSH passphrase must remain masked by the shared secret control");
    ClickControl(editor,FieldAction(editor,passphrase,L"显示"));Check(controls::ReadText(passphrase)==L"DEMO","Passphrase reveal must use existing synthetic value");ClickControl(editor,FieldAction(editor,passphrase,L"隐藏"));Check(SendMessageW(passphrase,EM_GETPASSWORDCHAR,0,0)!=0,"Passphrase Hide must restore shared masking");
    const auto sequence=cred::clipboard_sequence();const auto hook=SetWindowsHookExW(WH_CBT,ConfirmFieldCopy,nullptr,GetCurrentThreadId());ClickControl(editor,FieldAction(editor,passphrase,L"复制"));UnhookWindowsHookEx(hook);Check(cred::clipboard_sequence()!=sequence,"Passphrase Copy must retain confirmation/audit clipboard path");
    const auto holding=LabeledEditor(editor,L"文件持有设备 /");Check(holding&&controls::ReadText(holding)==L"Host-1"&&FieldAction(editor,holding,L"查看"),"Holding device must be a separate shared reference from remote targets");SetTimer(nullptr,0,20,CloseServiceReference);ClickControl(editor,FieldAction(editor,holding,L"查看"));
    controls::SetText(LabeledEditor(editor,L"公钥（登记，未验证） /"),L"DEMO-PUBLIC-KEY-NOT-VALID");controls::SetText(LabeledEditor(editor,L"用户密钥指纹（登记） /"),L"UNVERIFIED-DEMO-FINGERPRINT");
    ClickControl(editor,NamedControl(editor,L"+ 添加文档链接"));auto document=LabeledEditor(editor,L"文档链接-2");Check(document!=nullptr,"SSH documentation must reuse independently numbered shared rows");controls::SetText(document,L"https://docs.example.com/ssh/usage");Check(IsWindowEnabled(FieldAction(editor,document,L"打开"))&&FieldAction(editor,document,L"删除"),"New SSH docs row must gain Open/Delete applicability without launching it");
    ClickControl(editor,NamedControl(editor,L"+ 添加文档链接"));ClickControl(editor,FieldAction(editor,LabeledEditor(editor,L"文档链接-3"),L"删除"));Check(!LabeledEditor(editor,L"文档链接-3")&&LabeledEditor(editor,L"文档链接-2"),"Removing staged SSH document must preserve other links");
    for(const auto caption:{L"▼ 基本信息",L"▼ 口令内容",L"▼ 所属与前置依赖",L"▼ 后续关联",L"▼ 管理与文档链接",L"▼ 补充与备注"})if(const auto button=NamedControl(editor,caption))ClickControl(editor,button);SendMessageW(editor,WM_VSCROLL,SB_TOP,0);CaptureService(editor,L"ssh-key-editor-materials.bmp");
    ClickControl(editor,NamedControl(editor,L"▼ SSH 密钥资料"));ClickControl(editor,NamedControl(editor,L"▶ 管理与文档链接"));SendMessageW(editor,WM_VSCROLL,SB_TOP,0);CaptureService(editor,L"ssh-key-editor-links.bmp");
    if(ssh_editor_discard)DiscardEditor(editor);else SendMessageW(editor,WM_COMMAND,12001,0);ssh_editor_checked=!IsWindow(editor);
}
bool ssh_service_checked=false,ssh_account_checked=false;
void CALLBACK InspectSshService(HWND,UINT,UINT_PTR timer,DWORD){
    const auto editor=FindTestWindow(L"CredLedgerCredRecordDialog",nullptr);if(!editor||!IsWindowVisible(editor))return;KillTimer(nullptr,timer);
    const auto selector=LabeledEditor(editor,L"设备地址字段 /"),address=LabeledEditor(editor,L"设备解析地址（只读） /"),port=LabeledEditor(editor,L"端口 /");Check(selector&&address&&port&&(GetWindowLongPtrW(address,GWL_STYLE)&ES_READONLY)&&controls::ReadText(address)==L"demo.example.com"&&controls::ReadText(port)==L"22","SSH service must show selected device address and explicit port in shared editor");
    Check(!FieldAction(editor,address,L"删除")&&!FieldAction(editor,address,L"打开"),"Computed SSH address must not acquire Delete or HTTP Open action");controls::SetText(selector,L"/network/ipv4-1");Check(controls::ReadText(address)==L"198.51.100.10","Changing selected address field must refresh device-derived scalar without duplicate storage");controls::SetText(selector,L"/network/missing-1");Check(controls::ReadText(address).empty(),"Missing selected address must remain empty without first-address fallback");
    controls::SetText(selector,L"/network/domain-1");for(const auto caption:{L"▼ 基本信息",L"▼ 前置依赖",L"▼ 后续关联",L"▼ 补充信息"})if(const auto button=NamedControl(editor,caption))ClickControl(editor,button);SendMessageW(editor,WM_VSCROLL,SB_TOP,0);CaptureService(editor,L"ssh-service-editor.bmp");SendMessageW(editor,WM_VSCROLL,SB_BOTTOM,0);CaptureService(editor,L"ssh-service-editor-address.bmp");DiscardEditor(editor);ssh_service_checked=!IsWindow(editor);
}
void CALLBACK InspectSshAccount(HWND,UINT,UINT_PTR timer,DWORD){
    const auto editor=FindTestWindow(L"CredLedgerCredRecordDialog",nullptr);if(!editor||!IsWindowVisible(editor))return;KillTimer(nullptr,timer);service_editor=editor;
    const auto target=LabeledEditor(editor,L"目标设备（由服务派生） /"),selected=LabeledEditor(editor,L"选用凭证 /"),additional=LabeledEditor(editor,L"补充关联凭证-1");Check(target&&selected&&additional&&(GetWindowLongPtrW(target,GWL_STYLE)&ES_READONLY)&&controls::ReadText(target)==L"CloudServer-1","OS login account must derive target from service and preserve separate additional-key association");
    SetTimer(nullptr,0,20,CloseServiceReference);ClickControl(editor,FieldAction(editor,selected,L"查看"));ClickControl(editor,NamedControl(editor,L"+ 添加补充关联凭证"));const auto extra=LabeledEditor(editor,L"补充关联凭证-2");Check(extra!=nullptr,"Additional associated keys must reuse contract repeatable fields");controls::SetText(extra,L"demo-ssh-key-1");Check(IsWindowEnabled(FieldAction(editor,extra,L"查看")),"Added key reference must resolve with shared View");ClickControl(editor,FieldAction(editor,extra,L"删除"));Check(!LabeledEditor(editor,L"补充关联凭证-2")&&LabeledEditor(editor,L"补充关联凭证-1"),"Removing extra draft association must not delete selected key or existing association");
    for(const auto caption:{L"▼ 基本信息",L"▼ 登录信息",L"▼ 联系信息",L"▼ 补充信息"})if(const auto button=NamedControl(editor,caption))ClickControl(editor,button);SendMessageW(editor,WM_VSCROLL,SB_TOP,0);CaptureService(editor,L"ssh-login-account-editor.bmp");SendMessageW(editor,WM_VSCROLL,SB_BOTTOM,0);CaptureService(editor,L"ssh-login-account-editor-keys.bmp");DiscardEditor(editor);ssh_account_checked=!IsWindow(editor);
}
void SshFieldsTests(const std::filesystem::path& root){
    const auto source=root/"ssh-source";std::filesystem::copy(std::filesystem::path(CRED_TEST_FIXTURE_DIR),source,std::filesystem::copy_options::recursive);auto load=cred::load_folder(source);Check(load.ok&&load.files.size()==15,"SSH examples must use existing actual collections");
    const auto file=cred::find_entity_file(load,"credential","demo-ssh-key-1");const auto original=*cred::find_current_row(file,"demo-ssh-key-1");Check(file->current_rows.size()==6&&cred::derive_table_fields(*file)==std::vector<std::string>({"name","function_description","prerequisites","downstream","kind","state","id","note"}),"L0 credentials must use aligned columns while preserving password and original SSH rows");
    Check(original.obj["ssh_key"]=="demo_ssh_work_1"&&!original.obj.contains("secret")&&!original.obj.contains("host")&&!original.obj.contains("username")&&!std::filesystem::exists(source/"keys"/"demo_ssh_work_1"),"New SSH key must use one nonexistent synthetic managed locator without copied host/user or inline private material");
    Check(FileFieldValue(file->contract,original.obj,"passphrase",&load)==L"••••••"&&FileFieldValue(file->contract,original.obj,"holding_device_id",&load)==L"Host-1","SSH passphrase must be masked and holding device distinct");
    Check(FileFieldReferences(file->contract,original.obj,"using_accounts",load).size()==2,"SSH-Key-1 must inverse-resolve cloud deploy and edge operator accounts");const auto key2=cred::find_current_row(file,"demo-ssh-key-2")->obj;Check(FileFieldReferences(file->contract,key2,"using_accounts",load).size()==1&&FileFieldReferences(file->contract,key2,"additional_accounts",load).size()==1,"SSH-Key-2 must show actual admin selection and separate deploy association");
    const auto cloud_file=cred::find_entity_file(load,"service","demo-service-cloud-ssh"),edge_file=cred::find_entity_file(load,"service","demo-service-edge-ssh");const auto cloud=cred::find_current_row(cloud_file,"demo-service-cloud-ssh")->obj,edge=cred::find_current_row(edge_file,"demo-service-edge-ssh")->obj;
    Check(FileFieldValue(cloud_file->contract,cloud,"resolved_address",&load)==L"demo.example.com"&&FileFieldValue(edge_file->contract,edge,"resolved_address",&load)==L"192.0.2.40"&&!cloud.contains("resolved_address")&&!edge.contains("resolved_address"),"SSH addresses must project explicitly selected device fields without stored copy");
    Check(FileFieldCopyValue(cloud_file->contract,cloud,"resolved_address",&load)=="demo.example.com"&&cred::is_readonly_field(cloud_file->contract,"resolved_address")&&!cred::field_is_web_link(cloud_file->contract,"resolved_address"),"Computed address Copy must copy scalar, remain readonly and never imply HTTP Open");
    auto ambiguous=cloud;ambiguous["deployment_device-2"]="EdgeDevice-1";Check(FileFieldValue(cloud_file->contract,ambiguous,"resolved_address",&load).empty(),"Multiple distinct deployment devices must not choose an arbitrary address");ambiguous["deployment_device-2"]="missing-device";Check(FileFieldValue(cloud_file->contract,ambiguous,"resolved_address",&load).empty(),"Dangling second deployment reference must not leave an apparently unique first address");
    auto missing=cloud;missing["device_address_field"]="/network/absent-1";Check(FileFieldValue(cloud_file->contract,missing,"resolved_address",&load).empty(),"Missing device address must remain empty");missing["device_address_field"]="network";Check(FileFieldValue(cloud_file->contract,missing,"resolved_address",&load).empty(),"Address projection must not serialize arbitrary target objects");
    for(const auto restriction:{"hidden","secret"}){auto protected_load=load;for(auto& part:protected_load.files)if(part.contract.identity=="device")if(std::string(restriction)=="hidden")part.contract.hidden_fields.push_back("network");else part.contract.secret_fields.push_back("network");Check(FileFieldValue(cloud_file->contract,cloud,"resolved_address",&protected_load).empty(),"Address projection must preserve hidden/secret parent-object boundaries");}
    auto selector_hidden=cloud_file->contract;selector_hidden.hidden_fields.push_back("device_address_field");Check(FileFieldValue(selector_hidden,cloud,"resolved_address",&load).empty(),"Hidden source selector must not project address");
    auto deleted=load;for(auto& part:deleted.files)if(part.contract.identity=="device")for(auto& row:part.current_rows)if(row.obj["id"]=="CloudServer-1")row.deleted=true;Check(FileFieldValue(cloud_file->contract,cloud,"resolved_address",&deleted).empty(),"Deleted target device must not project address");auto duplicate=*cred::find_entity_file(load,"device","CloudServer-1");duplicate.contract.file="ambiguous-device.jsonl";auto duplicate_load=load;duplicate_load.files.push_back(duplicate);Check(FileFieldValue(cloud_file->contract,cloud,"resolved_address",&duplicate_load).empty(),"Duplicate target identity must not resolve address arbitrarily");
    const auto account_file=cred::find_entity_file(load,"app","demo-login-cloud-deploy");const auto account=cred::find_current_row(account_file,"demo-login-cloud-deploy")->obj;Check(cred::derive_table_fields(*account_file)==std::vector<std::string>({"name","function_description","prerequisites","downstream","category","username-1","state","id","note"})&&FileFieldValue(account_file->contract,account,"target_devices",&load)==L"CloudServer-1"&&!account.contains("target_device_id"),"OS accounts must keep aligned account columns and derive target device from login service");
    Check(FileFieldReferences(cloud_file->contract,cloud,"associated_accounts",load).size()==2,"SSH service must inverse-resolve its two actual system login accounts");const auto device_file=cred::find_entity_file(load,"device","CloudServer-1");Check(FileFieldValue(device_file->contract,cred::find_current_row(device_file,"CloudServer-1")->obj,"deployed_services",&load).find(L"CloudServer-SSH-1")!=std::wstring::npos,"Device must inverse-resolve deployed SSH service without copied use list");
    const auto contract_bytes=Read(source/"folder-contract.jsonl");for(int mode=0;mode<4;++mode){auto declarations=Rows(contract_bytes);for(auto& declaration:declarations)if(declaration["identity"]=="service"){auto& value=declaration["ui"]["value_fields"]["resolved_address"];if(mode==0)value=42;else if(mode==1)value["reference"]="not-declared";else if(mode==2)value["field_from"]=42;else value["field_from"]="resolved_address";}Write(source/"folder-contract.jsonl",Lines(declarations));Check(!cred::load_folder(source).ok,"Malformed source-field projection must return bounded contract error");}Write(source/"folder-contract.jsonl",contract_bytes);
    WorkspaceOptions options;options.credential_directory=source;options.workspace_root=root/"ssh-workspaces";options.permissions_directory=options.workspace_root/"permissions_management";options.user_config_path=root/"ssh-settings.jsonl";const auto app=CreateAppWindow(GetModuleHandleW(nullptr),cred::AppContext{},options);SendMessageW(app,WM_COMMAND,kWorkspaceFolder,0);const auto session=reinterpret_cast<WorkspaceSession*>(GetPropW(app,L"CredWorkspaceSession"));const auto page=session->pages[1];Check(SelectFolderCollection(page,file->contract.file)&&SelectFolderRecord(page,"demo-ssh-key-1"),"SSH key must use original shared workspace");
    auto state=reinterpret_cast<folder::FolderViewState*>(GetWindowLongPtrW(page,GWLP_USERDATA));ShowWindow(app,SW_SHOW);Pump();MoveWindow(app,0,0,theme::Px(1800),theme::Px(1100),TRUE);UpdateWindow(app);CaptureService(app,L"ssh-credentials-main.bmp");
    for(size_t i=0;i<state->group_buttons.size();++i)if(state->group_collapsed[i]!=(i!=2&&i!=3))ClickControl(state->detail_host,state->group_buttons[i]);SendMessageW(state->detail_host,WM_VSCROLL,SB_TOP,0);CaptureService(app,L"ssh-key-relations.bmp");
    const auto before=Read(source/file->contract.file),accounts=Read(source/account_file->contract.file);ssh_editor_discard=true;SetTimer(nullptr,0,20,EditSshKey);SendMessageW(page,WM_COMMAND,kFolderEdit,0);Check(ssh_editor_checked&&Read(source/file->contract.file)==before,"Cancel must discard SSH metadata and link edits without writing");
    ssh_editor_discard=false;ssh_editor_checked=false;SetTimer(nullptr,0,20,EditSshKey);SendMessageW(page,WM_COMMAND,kFolderEdit,0);Check(ssh_editor_checked,"SSH metadata must save through original shared revision editor");WaitUi([&]{return !state->reload.Busy();},"SSH metadata save refresh timed out");auto saved_load=cred::load_folder(source);const auto saved=cred::find_current_row(cred::find_entity_file(saved_load,"credential","demo-ssh-key-1"),"demo-ssh-key-1");Check(saved&&saved->rev==2&&saved->obj["ssh_key"]==original.obj["ssh_key"]&&saved->obj["passphrase"]=="DEMO"&&saved->obj["public_key"]=="DEMO-PUBLIC-KEY-NOT-VALID"&&saved->obj["user_key_fingerprint"]=="UNVERIFIED-DEMO-FINGERPRINT"&&saved->obj["documentation_url-2"]=="https://docs.example.com/ssh/usage"&&!saved->obj.contains("documentation_url-3")&&!saved->obj.contains("downstream")&&!saved->obj.contains("using_accounts")&&Read(source/account_file->contract.file)==accounts,"Save must append one revision, preserve managed locator/passphrase, omit computed lists and leave target accounts unchanged");
    const auto saved_bytes=Read(source/file->contract.file);auto stale=original.obj;stale["note"]="stale SSH edit";Check(!state->commands.Edit(source,file->contract,original,stale)&&Read(source/file->contract.file)==saved_bytes,"Stale SSH edit must fail CAS without overwriting current metadata");
    SelectFolderCollection(page,account_file->contract.file);SelectFolderRecord(page,"demo-login-cloud-deploy");MoveWindow(app,0,0,theme::Px(1800),theme::Px(1100),TRUE);UpdateWindow(app);CaptureService(app,L"ssh-login-account-main.bmp");SetTimer(nullptr,0,20,InspectSshAccount);SendMessageW(page,WM_COMMAND,kFolderEdit,0);Check(ssh_account_checked&&Read(source/account_file->contract.file)==accounts,"Canceling additional key associations must preserve account bytes and keys");
    SelectFolderCollection(page,cloud_file->contract.file);SelectFolderRecord(page,"demo-service-cloud-ssh");MoveWindow(app,0,0,theme::Px(1800),theme::Px(1100),TRUE);UpdateWindow(app);for(size_t i=0;i<state->group_buttons.size();++i)if(state->group_collapsed[i]!=(i!=2))ClickControl(state->detail_host,state->group_buttons[i]);SendMessageW(state->detail_host,WM_VSCROLL,SB_BOTTOM,0);CaptureService(app,L"ssh-service-address.bmp");const auto service_before=Read(source/cloud_file->contract.file);SetTimer(nullptr,0,20,InspectSshService);SendMessageW(page,WM_COMMAND,kFolderEdit,0);Check(ssh_service_checked&&Read(source/cloud_file->contract.file)==service_before,"Canceling SSH address selection must not write or synchronize device/service endpoints");DestroyWindow(app);Pump();
    const auto destination=root/"ssh-generated",executable=cred::executable_directory();std::string code;Check(PrepareWorkspaceFiles(source,destination,executable,code),"Existing generator must accept draft SSH inventory");int proxies=0;for(const auto& entry:std::filesystem::directory_iterator(destination/"credential_proxy"))if(entry.path().filename().u8string().rfind("proxy-",0)==0)++proxies;Check(proxies==2&&cred::load_grant_directory(destination/"permissions_management").event_count==0,"SSH inventory must create no extra proxy route or grant");Check(!std::filesystem::exists(source/"keys"/"demo_ssh_work_1")&&!std::filesystem::exists(source/"keys"/"demo_ssh_work_2"),"UI metadata edits must not generate, import or read real private key material");std::cout<<"SSH shared field checks passed: "<<checks<<"\n";
}

// 工作区生成只操作测试树，检查已存在资料保留、可解析共享引用和无重复秘密；不签发/启动真实服务。
void WorkspaceSeedTests(const std::filesystem::path& root){
    const auto source=std::filesystem::path(CRED_TEST_FIXTURE_DIR),destination=root/"generated";
    const auto executable=cred::executable_directory();std::string code;
    const auto preserved_path=root/"seed-existing.jsonl";Write(preserved_path,"user-owned-bytes\n");
    Check(cred::seed_config_records(preserved_path,{{{"id","new"}}},code)&&Read(preserved_path)=="user-owned-bytes\n","Shared seed writer must preserve any existing file byte for byte");
    Check(!cred::seed_text_file(preserved_path,"replace",code,true)&&Read(preserved_path)=="user-owned-bytes\n","Require-new seed must reject an occupied destination without overwrite");
    const auto locked_path=root/"seed-locked.jsonl";
    {cred::FolderWriteSession lock;Check(lock.Acquire(locked_path,code),"Seed conflict fixture must own the file lock");
     Check(!cred::seed_config_records(locked_path,{{{"id","new"}}},code)&&!std::filesystem::exists(locked_path),"Seed writer must fail under another writer's lock without creating a partial file");}
    const auto multiple=root/"seed-multiple.jsonl";
    Check(cred::seed_config_records(multiple,{{{"id","first"}},{{"id","second"}}},code)&&Rows(Read(multiple)).size()==2,"Shared seed writer must keep multiple Git IDs in one physical file");
    Check(!PrepareWorkspaceFiles(root/"missing",root/"not-created",executable,code)&&!std::filesystem::exists(root/"not-created"),"Invalid source must not create output");
    Check(PrepareWorkspaceFiles(source,destination,executable,code),"Production generator must initialize from actual demo catalog");
    for(const auto* feature:{"permissions_management","credential_proxy","git_assistant"})Check(cred::load_folder(destination/feature).ok,"Generated directories must use real shared loader contracts");
    const auto grants=cred::load_grant_directory(destination/"permissions_management");
    Check(grants.ok&&grants.event_count==0,"Device files must not invent grants when source has none");
    const auto proxy=destination/"credential_proxy"/"proxy-demo-bind-hermes-host-1.jsonl";
    const auto config=cred::load_gateway_config(proxy);
    const auto execution=cred::resolve_gateway_paths(config.value,proxy);
    Check(config.ok&&std::filesystem::u8path(execution["folder"].get<std::string>())==source&&std::filesystem::u8path(execution["grants"].get<std::string>())==destination/"permissions_management"&&config.value["cred"]=="","Generated proxy must retain portable references and use the adjacent CLI");
    const auto& route=config.value["routes"].front();
    Check(route["credential_id"]=="demo-cred-ai"&&route["subject_id"]=="demo-ai-hermes"&&route["node"]=="Host-1"&&route["enforce_auth"]==true,"Proxy relationships must come from credential, binding and placement");
    const auto helper=destination/"git_assistant"/"helpers-demo-cred-gitea.jsonl";
    const auto helper_rows=Rows(Read(helper));
    Check(helper_rows.size()==1&&helper_rows[0]["key"]=="demo-cred-gitea"&&helper_rows[0]["url"]=="https://gitea.example.com"&&helper_rows[0]["global"]==false,"Git draft must use shared URL resolver and avoid global configuration");
    auto edited=helper_rows[0];edited["repo"]="D:/synthetic/reviewed";const auto preserved=edited.dump()+"\n";Write(helper,preserved);
    const auto proxy_bytes=Read(proxy);
    Check(PrepareWorkspaceFiles(source,destination,executable,code)&&Read(helper)==preserved&&Read(proxy)==proxy_bytes,"Second initialization must preserve edited records and placeholders byte for byte");
    WorkspaceOptions options;options.workspace_root=destination;options.permissions_directory=destination/"permissions_management";options.credential_directory=source;options.user_config_path=root/"settings.jsonl";
    const auto app=CreateAppWindow(GetModuleHandleW(nullptr),cred::AppContext{},options);
    Check(app!=nullptr,"Generated workspace must create shared application shell");
    const auto session=reinterpret_cast<WorkspaceSession*>(GetPropW(app,L"CredWorkspaceSession"));
    Check(session&&session->folders[1]==source&&session->active==0,"Development default must associate source while preserving homepage");
    SendMessageW(app,WM_COMMAND,kWorkspaceFolder,0);
    const auto page=session->pages[1];const auto files=FolderCollections(page);
    Check(files.size()==15&&std::is_sorted(files.begin(),files.end()),"Credential sidebar must show all actual numbered files including model/environment catalogs");
    const auto catalog=cred::load_folder(source);
    const auto* ordinary=cred::find_folder_file(catalog,"L0_1-Credentials.jsonl");
    Check(ordinary&&ordinary->current_rows.size()>=2&&files[1]=="L0_2-ServiceKeys.jsonl"&&files[2].rfind("L1_",0)==0,"L0 must retain standalone/shared credentials and service-key file order as examples expand");
    int accounts=0;
    for(const auto& file:files){
        Check(FolderCollectionLabel(page,file)==cred::utf8_to_wide(file)&&SelectFolderCollection(page,file),"Each sidebar entry must select its real physical JSONL collection");
        Check(ListView_GetItemCount(GetDlgItem(page,kFolderTable))>0,"Each beginner collection must have a visible copyable example");
        if(file.rfind("L1_",0)==0)++accounts;
    }
    Check(accounts==5,"Account examples must use five broad categories");
    int inline_passwords=0;
    for(const auto& file:catalog.files)if(file.contract.identity=="app"){
        Check(cred::is_secret_field(file.contract,"secret-1")&&std::find(file.contract.hidden_fields.begin(),file.contract.hidden_fields.end(),"secret-1")==file.contract.hidden_fields.end(),"Account password must remain masked and editable in the shared form");
        for(const auto& row:file.current_rows){
            if(!cred::field_raw(row.obj,"secret-1").empty())++inline_passwords;
            const auto credential_id=cred::field_raw(row.obj,"credential_id");
            if(!credential_id.empty()){
                const auto* credential=cred::find_current_row(cred::find_entity_file(catalog,"credential",credential_id),credential_id);
                Check(credential&&!credential->deleted,"Optional account references must resolve to an existing independent/shared credential");
                const auto kind=cred::field_raw(credential->obj,"kind"),shared_secret=cred::field_raw(credential->obj,"secret");
                // 引用共享口令合法；只阻止把同一秘密再复制到账号内联字段。
                if((kind=="password"||kind=="passphrase")&&!shared_secret.empty())for(const auto& field:row.obj.items())
                    if(field.key().rfind("secret-",0)==0)Check(cred::field_raw(row.obj,field.key())!=shared_secret,"Account inline passwords must not duplicate the referenced shared secret");
            }
        }
    }
    Check(inline_passwords==20,"All account passwords including three Gitea examples must be preserved inline");
    const auto navigation=GetDlgItem(app,15806);
    SendMessageW(navigation,LB_SETTOPINDEX,5,0);
    const auto top=SendMessageW(navigation,LB_GETTOPINDEX,0,0);
    Check(top>0,"Sidebar regression must exercise a scrolled file list");
    for(int selected:{static_cast<int>(top)+1,static_cast<int>(top)}){
        SendMessageW(navigation,LB_SETCURSEL,selected,0);
        SendMessageW(app,WM_COMMAND,MAKEWPARAM(15806,LBN_SELCHANGE),reinterpret_cast<LPARAM>(navigation));
        Check(SendMessageW(navigation,LB_GETTOPINDEX,0,0)==top&&CurrentFolderCollection(page)==files[selected-1],"Clicking visible JSONL entries must preserve sidebar scroll and select the correct collection");
    }
    SendMessageW(app,WM_COMMAND,kWorkspaceBack,0);
    Check(CurrentFolderCollection(page)==files[top]&&SendMessageW(navigation,LB_GETTOPINDEX,0,0)==top,"Back must restore the previous JSONL without resetting sidebar scroll");
    SelectFolderCollection(page,"L1_3-LifeServiceAccounts.jsonl");
    wchar_t capture[32768]{};
    if(GetEnvironmentVariableW(L"CRED_UI_PREVIEW_DIR",capture,32768)){
        ShowWindow(app,SW_SHOW);UpdateWindow(app);std::filesystem::create_directories(capture);
        Preview(app,std::filesystem::path(capture)/L"credentials-numbered.bmp");
    }
    for(const int command:{static_cast<int>(IDM_PERMISSIONS),static_cast<int>(IDM_GATEWAY),static_cast<int>(IDM_GIT_HELPER)}){
        SendMessageW(app,WM_COMMAND,command,0);
        Check(session->active==1&&session->folder==destination/FeatureForPage(session->feature).id,"Each core feature must browse the generated directory");
    }
    DestroyWindow(app);
    std::cout<<"workspace initialization checks passed: "<<checks<<"\n";
}
std::string Lines(const std::vector<nlohmann::json>& rows){std::string text;for(const auto& row:rows)text+=row.dump()+"\n";return text;}
std::vector<nlohmann::json> Rows(const std::string& bytes){std::vector<nlohmann::json> rows;std::istringstream input(bytes);std::string line;while(std::getline(input,line))if(!line.empty())rows.push_back(nlohmann::json::parse(line));return rows;}
// 契约解析器的正反例覆盖重复键/未知声明/类型/上界等，失败应落到对应校验，而不是因无关 JSON 语法先坏。
void ContractTests(){
    const auto permission=PermissionWorkspaceAdapter({}),git=GitWorkspaceAdapter({});
    cred::FolderRow filter_row;
    for(bool history:{false,true})for(bool current:{false,true})for(bool global:{false,true})for(int scope:{0,1,2,-1,42}){
        filter_row.obj={{"_permission_effective",current},{"_git_current",current},{"_git_global",global}};
        Check(permission.visible(filter_row,{history,scope})==(history||current),"Permission filter must preserve history semantics");
        Check(git.visible(filter_row,{history,scope})==((history||current)&&(scope==0||global==(scope==1))),"Git filter must preserve raw scope and history semantics");
    }
    for(const auto& bad:{nlohmann::json(),nlohmann::json(1),nlohmann::json("true")}){
        filter_row.obj={{"_permission_effective",bad}};
        Check(permission.visible(filter_row,{true,0}),"History must short-circuit invalid permission fields");
        bool threw=false;try{permission.visible(filter_row,{false,0});}catch(const nlohmann::json::exception&){threw=true;}
        Check(threw,"Read invalid permission booleans must retain type errors");
    }
    Check(same_file_reference({"a","id",L"old"},{"a","id",L"new"})&&!same_file_reference({"a","id",L"same"},{"b","id",L"same"}),"Reference identity must use file/id rather than labels");
    const RECT monitor{-1920,-200,0,880};
    const auto bounded_geometry=ConstrainModalGeometry({2200,1400,100,100},monitor);
    Check(bounded_geometry.width==1920&&bounded_geometry.height==1080&&bounded_geometry.x==-1920&&bounded_geometry.y==-200,"Modal geometry must clamp to the supplied monitor without primary-screen assumptions");
    const auto preserved=ConstrainModalGeometry({400,300,-1000,20},monitor);
    Check(preserved.width==400&&preserved.height==300&&preserved.x==-1000&&preserved.y==20,"In-bounds modal geometry must remain unchanged");
    const auto old_cwd=std::filesystem::current_path();std::filesystem::current_path(std::filesystem::temp_directory_path());
    for(const auto id:{"credential_management","permissions_management","credential_proxy","git_assistant","user_settings"})Check(BuiltinWorkspaceContract(id).id==id,"Packaged contracts must work outside the checkout cwd");
    std::filesystem::current_path(old_cwd);
    const auto bytes=WorkspaceResource("user_settings");auto rows=Rows(bytes);
    auto invalid=[&](const std::vector<nlohmann::json>& value){const auto result=ParseWorkspaceContract(Lines(value),"synthetic");Check(!result.ok&&result.error.rfind("synthetic:",0)==0,"Invalid contract must report source and line");};
    Check(ParseWorkspaceContract("\n"+bytes,"synthetic").ok,"Empty lines must be ignored");
    Check(!ParseWorkspaceContract("{bad}\n","synthetic").ok,"Malformed JSON must fail");
    auto changed=rows;changed[0]["v"]=2;invalid(changed);
    changed=rows;changed[1]["id"]=changed[2]["id"];invalid(changed);
    changed=rows;changed[1]["key"]=changed[2]["key"];invalid(changed);
    changed=rows;changed[1]["label"].erase("en-US");invalid(changed);
    changed=rows;changed[1]["label"]["en-US"]="";invalid(changed);
    changed=rows;changed[1]["type"]="script";invalid(changed);
    changed=rows;changed[1]["view"]={"unknown"};invalid(changed);
    changed=rows;changed[1]["unknown"]=true;invalid(changed);
    changed=rows;changed.back()["command"]="shell.execute";invalid(changed);
    changed=rows;changed.back()["fields"]={"unregistered"};invalid(changed);
    changed=rows;changed[1]["min"]=400;invalid(changed);
    changed=rows;changed[1]["required"]="true";invalid(changed);
    changed=rows;changed[2]["type"]="enum";changed[2]["options"]={"a","a"};invalid(changed);
    Check(!ParseWorkspaceContract("{\"v\":1,\"v\":1}\n","synthetic").ok,"Duplicate JSON members must fail");
    Check(!ParseWorkspaceContract(std::string(kWorkspaceMaxBytes+1,' '),"synthetic").ok,"File bound must be enforced");
    Check(!ParseWorkspaceContract(std::string(kWorkspaceMaxLineBytes+1,' '),"synthetic").ok,"Line bound must be enforced");
    std::string many=rows[0].dump()+"\n";for(size_t i=1;i<=kWorkspaceMaxLines;++i){auto row=rows[2];row["id"]="field-"+std::to_string(i);row["key"]="key-"+std::to_string(i);many+=row.dump()+"\n";}
    const auto bounded=ParseWorkspaceContract(many,"synthetic");Check(!bounded.ok&&bounded.error.find("too_many_lines")!=std::string::npos,"Nonempty line count must be bounded independently");
    changed=rows;changed[2]["order"]=-1;changed[2]["description"]={{"zh-CN","说明"},{"en-US","Description"}};
    const auto ordered=ParseWorkspaceContract(Lines(changed),"synthetic");Check(ordered.ok&&ordered.contract.fields[0].key=="permissions.show_concepts"&&ordered.contract.fields[0].description.english=="Description","JSONL order and descriptions must reach the model");
    cred::FileContract source;source.secret_fields={"name"};source.readonly_fields={"name"};
    const auto field=MergeWorkspaceField(WorkspaceFieldFor(BuiltinWorkspaceContract("credential_management"),"name"),source);
    Check(field.sensitive&&field.access=="read_only","FileContract constraints must only become stricter");
    source.read_only_collection=true;Check(MergeWorkspaceField(WorkspaceFieldFor(BuiltinWorkspaceContract("credential_management"),"note"),source).access=="read_only","Collection read-only must dominate presentation");
    const auto masked=ContractDetails(BuiltinWorkspaceContract("credential_proxy"),{{"placeholder","synthetic-secret-value"}});Check(masked.find(L"synthetic-secret-value")==std::wstring::npos&&masked.find(L"••••••")!=std::wstring::npos,"Contract details must mask sensitive fields");
    auto contract=BuiltinWorkspaceContract("user_settings");auto control=CreateWindowExW(0,L"STATIC",L"",WS_OVERLAPPED,0,0,600,400,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
    CreateContractFields(control,contract,{{"workspace.navigation_width",101,201},{"permissions.show_concepts",102,202}});
    Check(GetDlgItem(control,101)&&GetDlgItem(control,102),"Contract fields must create real controls");
    auto fewer=contract;fewer.actions.erase(fewer.actions.begin());CreateContractActions(control,fewer,{{"settings.save",301},{"settings.defaults",302},{"settings.repair",303}});
    Check(!GetDlgItem(control,301)&&GetDlgItem(control,302),"Only JSONL-selected registered actions may create buttons");
    int executed=0;const std::vector<ContractActionBinding> bindings={{"settings.save",301,[&]{++executed;}},{"settings.defaults",302,[&]{++executed;}}};
    Check(!DispatchContractAction(fewer,bindings,301)&&executed==0,"Removing an action from JSONL must also prevent its registered execution");
    Check(DispatchContractAction(fewer,bindings,302)&&executed==1,"A declared action must dispatch exactly once");DestroyWindow(control);
}
// 使用固定契约/记录验证字段标签、秘密遮罩和引用投影，展示文案不作为回写 JSON 或业务 ID。
void RecordPresentationTests(){
    const auto host=CreateWindowExW(0,L"STATIC",L"",WS_OVERLAPPED,0,0,600,400,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
    const auto list=controls::RecordList(host,401);
    controls::RenderRecordList(list,{{17,{L"first",L"a"}},{42,{L"second",L"b"}}},42);
    Check(controls::SelectedRecord(list)==42,"Visible row one must resolve to source identity 42");
    controls::RenderRecordList(list,{{42,{L"renamed",L"b"}},{17,{L"first",L"a"}}},42);
    Check(controls::SelectedRecord(list)==42&&ListView_GetNextItem(list,-1,LVNI_SELECTED)==0,"Refresh and reorder must preserve the selected source identity");
    controls::RenderRecordList(list,{{17,{L"filtered",L"a"}}},42);
    Check(controls::SelectedRecord(list)==-1&&!controls::SelectRecord(list,42),"Filtered-out identity must not select an unrelated record");
    controls::RenderRecordList(list,{});
    Check(ListView_GetItemCount(list)==0&&controls::SelectedRecord(list)==-1,"Empty refresh must clear both records and selection");
    cred::FileContract source;source.secret_fields={"name"};source.readonly_fields={"name"};
    const auto field=ProjectFileFields(BuiltinWorkspaceContract("credential_management"),source,{"name"}).front();
    CreateContractField(host,field,{"name",402,403});
    Check((GetWindowLongPtrW(GetDlgItem(host,402),GWL_STYLE)&(ES_PASSWORD|ES_READONLY))==(ES_PASSWORD|ES_READONLY),"Shared record fields must preserve source secrecy and read-only constraints");
    Check(FileFieldValue(source,{{"name","synthetic-secret"}},"name")==L"••••••","Main and history projection must apply the same secret mask");
    source.field_labels={{"name","自定义名称"},{"optional","可选字段"}};
    const auto projected=ProjectFileFields(BuiltinWorkspaceContract("credential_management"),source,{"optional","name"});
    Check(projected.front().key=="optional"&&projected.back().label.Text()==L"自定义名称","JSONL field order and labels must dominate packaged presentation");
    cred::FolderFile empty;empty.contract=source;
    const auto editable=cred::derive_edit_fields(empty,nullptr);
    Check(std::find(editable.begin(),editable.end(),"optional")!=editable.end(),"Declared optional fields must be editable before their first value exists");
    WorkspaceContract form;
    ContractField long_field;long_field.key="long";long_field.type="string";long_field.access="editable";
    long_field.label={"长标签用于验证真实文本测量与后续字段布局，不应该重叠或缩小字体","A long configurable label must wrap and move following rows without shrinking their font."};
    auto short_field=long_field;short_field.key="short";short_field.label={"短","Short"};form.fields={long_field,short_field};
    CreateContractFields(host,form,{{"long",410,411},{"short",412,413}});
    const auto bottom=LayoutContractFields(host,form,{{"long",410,411},{"short",412,413}},8,8,420);
    RECT first{},second{};GetWindowRect(GetDlgItem(host,411),&first);GetWindowRect(GetDlgItem(host,413),&second);
    Check(first.bottom<second.top&&bottom>136,"Measured long labels must move following rows and return the consumed height");
    const auto font=SendMessageW(GetDlgItem(host,411),WM_GETFONT,0,0);
    controls::SetText(GetDlgItem(host,411),L"Short");
    const auto compact=LayoutContractFields(host,form,{{"long",410,411},{"short",412,413}},8,8,420);
    Check(compact<bottom&&SendMessageW(GetDlgItem(host,411),WM_GETFONT,0,0)==font,"Short labels must release space while keeping the same font");
    controls::Button(host,414,L"A");controls::Button(host,415,L"B");
    const auto compact_buttons=controls::LayoutButtons(host,{414,415},8,8,420,2);
    controls::SetText(GetDlgItem(host,414),L"This configurable action has a much longer label and must wrap while the next action stays below it.");
    const auto expanded_buttons=controls::LayoutButtons(host,{414,415},8,8,420,2);
    RECT action{},next{};GetWindowRect(GetDlgItem(host,414),&action);GetWindowRect(GetDlgItem(host,415),&next);
    Check(expanded_buttons>compact_buttons&&action.bottom<next.top,"Shared toolbars must move long action labels onto rows without overlap");
    DestroyWindow(host);
}
// 临时偏好快照验证默认/格式错误/显式修复与外部冲突；测试不能证明最终比较与 Replace 之间不存在并发窗口。
void PreferenceTests(const std::filesystem::path& root){
    const auto defaults=WorkspaceResource("user_config");const auto path=root/L"user"/L"user_config.jsonl";
    auto missing=LoadUserConfig(path);Check(missing.ok&&!missing.exists&&missing.value.navigation_width==240&&!std::filesystem::exists(path.parent_path()),"Startup must use packaged defaults without writes");
    auto invalid=[&](const std::string& bytes){Check(!ParseUserPreferences(bytes,"synthetic").ok,"Invalid preference must fail");};
    invalid("{bad}\n");invalid(defaults+defaults);auto rows=Rows(defaults),bad=rows;bad[0]["v"]=2;invalid(Lines(bad));bad=rows;bad[0]["key"]="secret";invalid(Lines(bad));bad=rows;bad[0]["value"]=179;invalid(Lines(bad));bad=rows;bad[0]["value"]=361;invalid(Lines(bad));bad=rows;bad[0]["value"]=18446744073709551615ull;invalid(Lines(bad));bad=rows;bad[1]["value"]="true";invalid(Lines(bad));
    UserPreferences value;value.navigation_width=300;value.show_concepts=false;std::string error;
    Check(SaveUserConfig(path,missing,value,error)&&LoadUserConfig(path).value.navigation_width==300,"Explicit preference save must persist supported fields");
    auto stale=missing;Write(path,defaults);Check(!SaveUserConfig(path,stale,value,error)&&error=="user_config_conflict"&&Read(path)==defaults,"External changes must not be overwritten");
    Write(path,"{broken}\n");auto corrupt=LoadUserConfig(path);Check(!corrupt.ok&&corrupt.bytes=="{broken}\n","Corrupt file bytes must be retained");
    Check(!SaveUserConfig(path,corrupt,value,error)&&Read(path)=="{broken}\n","Normal save must not silently repair a corrupt file");
    Check(SaveUserConfig(path,corrupt,value,error,true)&&LoadUserConfig(path).ok,"Explicit repair must validate and replace the loaded corrupt file");
    auto locked=LoadUserConfig(path);const auto before=Read(path);const auto lock=CreateFileW(path.c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
    Check(lock!=INVALID_HANDLE_VALUE,"Synthetic replace-failure lock must open");value.navigation_width=320;Check(!SaveUserConfig(path,locked,value,error)&&Read(path)==before,"Replacement failure must retain original bytes and draft");CloseHandle(lock);
    Check(SaveUserConfig(path,locked,value,error)&&LoadUserConfig(path).value.navigation_width==320,"Draft retry after releasing lock must succeed");
    Check(WorkspaceResource("user_config")==defaults,"Packaged default template must remain unchanged");
    Check(!LoadUserConfig({}).ok,"Known-directory failure must not fall back to cwd");
}
void Pump(){MSG msg{};while(PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)){if(msg.message!=WM_QUIT){TranslateMessage(&msg);DispatchMessageW(&msg);}}}
// 预览仅在显式目录导出 BMP；DC/bitmap 的选择与释放遵循 GDI 所有权，不把预览渲染直接当正常屏幕重绘证据。
void Preview(HWND window,const std::filesystem::path& path){
    RECT r{};GetClientRect(window,&r);auto dc=GetDC(window),memory=CreateCompatibleDC(dc);BITMAPINFO info{};info.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);info.bmiHeader.biWidth=r.right;info.bmiHeader.biHeight=-r.bottom;info.bmiHeader.biPlanes=1;info.bmiHeader.biBitCount=32;info.bmiHeader.biCompression=BI_RGB;void* bits=nullptr;auto bitmap=CreateDIBSection(dc,&info,DIB_RGB_COLORS,&bits,nullptr,0);auto old=SelectObject(memory,bitmap);PrintWindow(window,memory,PW_CLIENTONLY);BITMAPFILEHEADER file{};file.bfType=0x4d42;file.bfOffBits=sizeof(file)+sizeof(info.bmiHeader);file.bfSize=file.bfOffBits+r.right*r.bottom*4;std::ofstream output(path,std::ios::binary);output.write(reinterpret_cast<char*>(&file),sizeof(file));output.write(reinterpret_cast<char*>(&info.bmiHeader),sizeof(info.bmiHeader));output.write(static_cast<char*>(bits),r.right*r.bottom*4);SelectObject(memory,old);DeleteObject(bitmap);DeleteDC(memory);ReleaseDC(window,dc);
}
std::filesystem::path permission_action_source;
bool permission_action_checked=false;
bool permission_notes_cancel=false,permission_notes_checked=false;
void CALLBACK EditPermissionNotes(HWND,UINT,UINT_PTR timer,DWORD){
    const auto editor=FindTestWindow(L"CredLedgerCredRecordDialog",nullptr);if(!editor||!IsWindowVisible(editor))return;KillTimer(nullptr,timer);
    const auto note=LabeledEditor(editor,L"补充备注-1");Check(note!=nullptr,"Supplemental notes must use shared editor");controls::SetText(note,L"Synthetic review note");
    controls::SetText(LabeledEditor(editor,L"自定义昵称 /"),L"Synthetic grant nickname");
    ClickControl(editor,NamedControl(editor,L"+ 添加备注"));const auto second=LabeledEditor(editor,L"补充备注-2");Check(second!=nullptr,"Supplemental note rows must add independently");controls::SetText(second,L"Second synthetic note");
    ClickControl(editor,NamedControl(editor,L"+ 添加文档链接"));const auto link=LabeledEditor(editor,L"文档链接-2");Check(link!=nullptr,"Supplemental links must add independently");controls::SetText(link,L"https://docs.example.com/permissions");
    const auto sequence=cred::clipboard_sequence();ClickControl(editor,FieldAction(editor,link,L"复制"));Check(cred::clipboard_sequence()!=sequence,"Supplemental link Copy must use real clipboard");
    Check(IsWindowEnabled(FieldAction(editor,link,L"打开")),"HTTP(S) supplemental link must have applicable Open action without launching browser");
    ClickControl(editor,FieldAction(editor,LabeledEditor(editor,L"补充备注-2"),L"删除"));Check(!LabeledEditor(editor,L"补充备注-2"),"Draft row removal must rebuild shared editor");
    MoveWindow(editor,0,0,theme::Px(980),theme::Px(760),TRUE);SendMessageW(editor,WM_VSCROLL,SB_TOP,0);UpdateWindow(editor);Pump();CaptureService(editor,L"permissions-notes-editor.bmp");permission_notes_checked=true;
    if(permission_notes_cancel)DiscardEditor(editor);else ClickControl(editor,NamedControl(editor,L"保存"));
}
bool permission_scope_cancel=false;
void CALLBACK EditPermissionConstraintRows(HWND,UINT,UINT_PTR timer,DWORD){
    const auto scope=FindTestWindow(L"CredLedgerGrantScopeDialog",nullptr);
    auto editor=FindTestWindow(L"CredLedgerCredRecordDialog",nullptr);if(!editor&&scope)editor=FindWindowExW(scope,nullptr,L"CredLedgerCredRecordDialog",nullptr);if(!editor||!IsWindowVisible(editor))return;KillTimer(nullptr,timer);
    const auto operation=LabeledEditor(editor,L"操作 ID-1"),model=LabeledEditor(editor,L"请求模型 ID-1");Check(operation&&model,"Constraint arrays must share repeatable row editor");
    ClickControl(editor,NamedControl(editor,L"+ 添加请求模型 ID"));auto second=LabeledEditor(editor,L"请求模型 ID-2");Check(second!=nullptr,"Model draft must add row");controls::SetText(second,L"deepseek-chat");
    ClickControl(editor,FieldAction(editor,second,L"复制"));ClickControl(editor,FieldAction(editor,second,L"删除"));Check(!LabeledEditor(editor,L"请求模型 ID-2"),"Model draft must remove row");
    controls::SetText(LabeledEditor(editor,L"请求模型 ID-1"),L"deepseek-chat");CaptureService(editor,L"permissions-constraint-rows.bmp");
    if(permission_scope_cancel)DiscardEditor(editor);else ClickControl(editor,NamedControl(editor,L"保存"));
}
void CALLBACK EditPermissionScope(HWND,UINT,UINT_PTR timer,DWORD){
    const auto scope=FindTestWindow(L"CredLedgerGrantScopeDialog",nullptr);if(!scope||!IsWindowVisible(scope))return;KillTimer(nullptr,timer);
    SetTimer(nullptr,0,20,EditPermissionConstraintRows);ClickControl(scope,NamedControl(scope,L"逐行编辑操作与模型"));
    SendMessageW(scope,WM_COMMAND,permission_scope_cancel?IDCANCEL:IDOK,0);
}
void CALLBACK InspectPermissionAction(HWND,UINT,UINT_PTR timer,DWORD){
    const auto dialog=FindTestWindow(L"CredLedgerPermissionDialog",nullptr);if(!dialog||!IsWindowVisible(dialog))return;
    KillTimer(nullptr,timer);Check(PermissionDialogFolder(dialog)==permission_action_source,"Primary permission action must retain explicitly associated credential source");
    const auto list=GetDlgItem(dialog,13001);const int selected=ListView_GetNextItem(list,-1,LVNI_SELECTED);wchar_t id[128]{};
    ListView_GetItemText(list,selected,7,id,128);Check(std::wstring(id)==L"review-active","Secondary permission action must select the stable grant ID");
    permission_action_checked=true;SendMessageW(dialog,WM_COMMAND,13016,0);
}
void CoreTypeViewsTests(const std::filesystem::path& root){
    const auto source=cred::load_folder(std::filesystem::path(CRED_TEST_FIXTURE_DIR));Check(source.ok,"Core view source fixture must load");
    for(const auto* workspace:{"permissions_management","credential_proxy","git_assistant"}){
        const auto defaults=cred::load_folder(WorkspaceTemplateFolder(workspace));Check(defaults.ok&&!defaults.files.empty(),"Packaged feature folder contract must parse");
        const auto& original=defaults.files.front().contract;cred::FolderFile file;file.contract=WorkspaceFolderViewContract(original,workspace);const auto columns=cred::derive_table_fields(file);
        Check(columns.size()>=8&&columns.front()=="name"&&columns[2]=="prerequisites"&&columns[3]=="downstream"&&columns[columns.size()-2]=="id"&&columns.back()=="note","Feature table must preserve common column order and stable ID");
        const std::string feature=workspace;const auto type=feature=="permissions_management"?"permission_type":feature=="credential_proxy"?"proxy_type":"git_scope";
        Check(columns[0]=="name"&&columns[1]==(feature=="permissions_management"?"scope_description":"function_description"),"Feature nickname and function columns must come from its presentation contract");
        Check(columns[4]==type&&columns[columns.size()-3]==(feature=="permissions_management"?"permission_status":feature=="credential_proxy"?"runtime_status":"git_status"),"Feature type and status must be meaningful contract columns");
        cred::FileContract local;local.file="local.jsonl";local.key_fields={"local_key"};local.required_fields={"local_required"};local.secret_fields={"local_secret"};local.readonly_fields={"local_machine"};local.defaults={{"fixed","retained"}};local.field_labels={{"local","Local label"}};local.ui={{"columns",{"local"}}};
        const auto explicit_view=WorkspaceFolderViewContract(local,workspace);Check(explicit_view.ui==local.ui&&explicit_view.field_labels==local.field_labels,"Local explicit columns and labels must beat default presentation");
        local.ui=nlohmann::json::object();const auto fallback=WorkspaceFolderViewContract(local,workspace);
        Check(fallback.ui.contains("columns")&&fallback.defaults==local.defaults&&fallback.key_fields==local.key_fields&&fallback.required_fields==local.required_fields&&cred::is_secret_field(fallback,"local_secret")&&cred::is_readonly_field(fallback,"local_machine")&&fallback.field_labels.at("local")=="Local label","Fallback presentation must preserve source keys, defaults and security constraints");
    }
    const auto workspace=root/"core-type-workspace";std::string code;
    Check(PrepareWorkspaceFiles(source.folder,workspace,cred::executable_directory(),code),"Core view fixtures must use production workspace generation");
    auto proxies=cred::load_folder(workspace/"credential_proxy");Check(proxies.ok,"Generated proxy source must load");const auto original_proxies=proxies;
    ProjectProxyFolder(proxies,source);int proxy_rows=0;
    for(const auto& file:proxies.files)for(const auto& row:file.current_rows){
        ++proxy_rows;const auto raw_file=cred::find_folder_file(original_proxies,row.file);Check(raw_file!=nullptr,"Projected proxy must retain physical source file");const auto raw=cred::find_current_row(raw_file,cred::field_raw(row.obj,"id"));Check(raw!=nullptr,"Projected proxy must retain original record identity");
        std::set<std::string> modes,bindings,credentials,identities;for(const auto& route:raw->obj["routes"])if(cred::field_raw(route,"node")==cred::field_raw(row.obj,"device_id")){
            for(const auto& item:std::vector<std::pair<const char*,std::set<std::string>*>>{{"mode",&modes},{"binding_id",&bindings},{"credential_id",&credentials},{"subject_id",&identities}}){const auto value=cred::field_raw(route,item.first);if(!value.empty())item.second->insert(value);}
        }
        Check(row.obj["proxy_type"]==nlohmann::json(modes)&&row.obj["application_instances"]==nlohmann::json(bindings)&&row.obj["bound_credentials"]==nlohmann::json(credentials)&&row.obj["use_identity"]==nlohmann::json(identities),"Proxy associations must contain only actual device route IDs and modes");
        Check(cred::is_secret_field(file.contract,"routes")&&FileFieldValue(file.contract,row.obj,"routes",&source)==L"••••••","Proxy routes must remain masked under shared presentation");
        Check(FileFieldReferences(file.contract,row.obj,"bound_credentials",source).size()==credentials.size()&&FileFieldReferences(file.contract,row.obj,"application_instances",source).size()==bindings.size(),"Proxy credential and consumer references must resolve through declared source identities");
        Check(!FileFieldValue(file.contract,row.obj,"prerequisites",&source).empty()&&(!bindings.empty()||FileFieldValue(file.contract,row.obj,"downstream",&source).empty()),"Proxy prerequisites must be visible and missing bindings must not invent downstream consumers");
        Check(!raw->obj.contains("proxy_type")&&!raw->obj.contains("application_instances"),"Proxy view must not persist type or consumer aliases");
    }
    Check(proxy_rows>0,"Production generation must provide real proxy rows for projection checks");
    auto unbound=original_proxies;for(auto& file:unbound.files)for(auto& row:file.current_rows)if(row.obj.contains("routes"))for(auto& route:row.obj["routes"])route.erase("binding_id");ProjectProxyFolder(unbound,source);
    for(const auto& file:unbound.files)for(const auto& row:file.current_rows)Check(row.obj["application_instances"].empty()&&FileFieldValue(file.contract,row.obj,"downstream",&source).empty(),"A route without binding_id must not infer downstream consumers from identity/device");
    auto permissions=cred::load_folder(WorkspaceTemplateFolder("permissions_management"));Check(permissions.ok,"Permission defaults must load for in-memory projection");permissions.folder=root/"memory-permissions";
    cred::FolderFile partition;partition.contract.file=cred::grant_partition(permissions.folder,"Host-1").filename().u8string();partition.contract.identity="id";partition.contract.key_fields={"id"};
    cred::GrantStore grants;grants.ok=true;
    for(const auto* type:{"ai","human"}){
        cred::GrantEvent event;event.id=std::string("type-")+type;event.event_id=event.id+"-issue";event.op="issue";event.authority_id="taishi";event.authority_epoch=1;event.subject_type=type;event.subject_id=std::string(type)=="ai"?"demo-ai-hermes":"demo-player";event.run_id="demo-hermes";event.execution_node_id="Host-1";event.resource_type="credential";event.resource_id="demo-cred-ai";event.actions={"proxy_exec"};event.constraints.operation_ids={"demo.op"};event.constraints.resource_revision="1";event.issued_by_type="human";event.issued_by_id="demo-player";event.issued_at="2026-01-01T00:00:00Z";event.not_before=event.issued_at;event.expires_at="2090-01-01T00:00:00Z";event.state="active";event.reason="synthetic type view";
        const nlohmann::json raw=cred::grant_event_json(event);cred::Grant parsed;std::string error;Check(cred::parse_grant_event(raw,parsed.issue,error),"Synthetic type grant must satisfy real event parser");grants.grants.push_back(parsed);cred::FolderRow row;row.obj=raw;row.file=partition.contract.file;row.key=event.id;row.current=true;partition.all_rows.push_back(row);
    }
    const auto original_events=partition.all_rows;permissions.files.push_back(partition);ProjectPermissionFolder(permissions,grants,source,1800000000);const auto shown=cred::find_folder_file(permissions,partition.contract.file);Check(shown&&shown->current_rows.size()==2,"Permission types must project original AI and human events");
    for(const auto& row:shown->current_rows){const auto type=cred::field_raw(row.obj,"subject_type");Check(cred::field_raw(row.obj,"permission_type")==type&&row.obj["_permission_effective"]==true,"Permission category must preserve authoritative subject type and active state");const auto groups=cred::folder_field_groups(shown->contract,cred::derive_detail_fields(*shown,&row),&row.obj);const auto active=std::find_if(groups.begin(),groups.end(),[&](const auto& group){return group.id==(type=="ai"?"ai_subject":"human_subject");});Check(active!=groups.end()&&!active->collapsed,"Permission subject must select its declared detail group");}
    for(size_t i=0;i<original_events.size();++i)Check(shown->all_rows[i].obj==original_events[i].obj&&!shown->all_rows[i].obj.contains("permission_type"),"Permission view aliases must not rewrite authoritative events");
    auto git=cred::load_folder(WorkspaceTemplateFolder("git_assistant"));Check(git.ok&&!git.files.empty(),"Git default source contract must load");auto definition=git.files.front().contract;git.files.clear();cred::FolderFile configs;configs.contract=definition;
    for(const bool global:{true,false}){cred::FolderRow row;row.file=definition.file;row.obj={{"v",3},{"id",global?"global-example":"repo-example"},{"name","Example"},{"repo","D:/synthetic/preserved-repo"},{"folder",source.folder.u8string()},{"key","demo-cred-ai"},{"url","https://example.invalid"},{"global",global},{"device_id","Host-1"},{"state","active"}};row.key=cred::field_raw(row.obj,"id");row.current=true;configs.all_rows.push_back(row);}
    const auto original_git=configs.all_rows;git.files.push_back(configs);ProjectGitFolder(git,source);const auto device=cred::find_folder_file(git,cred::grant_partition(git.folder,"Host-1").filename().u8string());Check(device&&device->current_rows.size()==2,"Git global and repository rows must share the device projection");
    for(const auto& row:device->current_rows){const auto global=row.obj["global"].get<bool>();const auto groups=cred::folder_field_groups(device->contract,cred::derive_detail_fields(*device,&row),&row.obj);const auto repo=std::find_if(groups.begin(),groups.end(),[](const auto& group){return group.id=="repository_scope";});Check(repo!=groups.end()&&repo->collapsed==global&&std::find(repo->fields.begin(),repo->fields.end(),"repo")!=repo->fields.end(),"Boolean Git type must fold retained repository input only for global rows");Check(row.obj["repo"]=="D:/synthetic/preserved-repo"&&!row.obj.contains("profile"),"Global scope must retain stored repository value without fabricated profile");
        for(const auto& invalid:std::vector<nlohmann::json>{nullptr,17,"unknown"}){auto fallback=row.obj;if(invalid.is_null())fallback.erase("global");else fallback["global"]=invalid;const auto fallback_groups=cred::folder_field_groups(device->contract,cred::derive_detail_fields(*device),&fallback);const auto visible=std::find_if(fallback_groups.begin(),fallback_groups.end(),[](const auto& group){return group.id=="repository_scope";});Check(visible!=fallback_groups.end()&&!visible->collapsed,"Missing or invalid raw Git scope must use unknown-type fallback");}
    }
    for(size_t i=0;i<original_git.size();++i)Check(device->all_rows[i].obj==original_git[i].obj,"Git projection must retain untouched original configurations");
    std::cout<<"core type-view contract/projection checks passed: "<<checks<<"\n";
}

// 使用合成授权分区/引用驱动二级操作；确认前后重读和 CAS 由实际用例执行，列表投影不能悄悄改授予语义。
void PermissionsUiTests(const std::filesystem::path& root){
    trace_permission_checks=true;
    for(const auto* id:{"permissions_management","credential_management","credential_proxy","git_assistant","user_settings"})BuiltinWorkspaceContract(id);
    const auto fixture=std::filesystem::path(CRED_TEST_FIXTURE_DIR),source=root/"source",workspace=root/"workspace";
    std::filesystem::copy(fixture,source,std::filesystem::copy_options::recursive);
    const auto catalog=cred::load_folder(source);const auto bindings=cred::find_entity_file(catalog,"ai-binding");Check(bindings!=nullptr,"Synthetic bindings must use contract-selected collection");
    auto binding=bindings->current_rows.front().obj;std::vector<nlohmann::json> binding_rows=Rows(Read(source/bindings->contract.file));
    for(const auto& pair:std::vector<std::pair<std::string,std::string>>{{"review-deepseek","modelsvc-deepseek-chat"},{"review-kimi","modelsvc-kimi"}}){auto entry=binding;entry["id"]=pair.first;entry["name"]=pair.first;entry["ai_id"]="demo-ai-hermes";entry["device_id"]="Host-1";entry["run_id"]="demo-hermes";entry["model_id"]=pair.second;entry["state"]="draft";binding_rows.push_back(entry);}
    Write(source/bindings->contract.file,Lines(binding_rows));
    std::string code;
    Check(PrepareWorkspaceFiles(source,workspace,cred::executable_directory(),code),"Permission UI fixture must use production workspace generation");
    const auto directory=workspace/"permissions_management",device=cred::grant_partition(directory,"Host-1");
    cred::GrantEvent event;event.id="review-active";event.event_id="review-active-issue";event.op="issue";
    event.authority_id="taishi";event.authority_epoch=1;event.subject_type="ai";event.subject_id="demo-ai-hermes";
    event.run_id="demo-hermes";event.execution_node_id="Host-1";event.resource_type="credential";event.resource_id="demo-cred-ai";
    event.actions={"proxy_exec"};event.constraints.operation_ids={"demo.op"};event.constraints.resource_revision="1";
    event.issued_by_type="human";event.issued_by_id="demo-player";event.issued_at="2026-01-01T00:00:00Z";event.not_before=event.issued_at;
    event.expires_at="2090-01-01T00:00:00Z";event.state="active";event.reason="synthetic permission UI review";
    std::vector<nlohmann::json> rows{cred::grant_event_json(event)};
    auto expired=event;expired.id="review-expired";expired.event_id="review-expired-issue";expired.expires_at="2026-01-02T00:00:00Z";rows.push_back(cred::grant_event_json(expired));
    auto pending=event;pending.id="review-pending";pending.event_id="review-pending-issue";pending.not_before="2080-01-01T00:00:00Z";rows.push_back(cred::grant_event_json(pending));
    auto revoked=event;revoked.id="review-revoked";revoked.event_id="review-revoked-issue";rows.push_back(cred::grant_event_json(revoked));
    revoked.prev_event_id=revoked.event_id;revoked.event_id="review-revoked-revoke";revoked.op="revoke";revoked.state="revoked";revoked.rev=2;
    revoked.revoked_at="2026-01-02T00:00:00Z";revoked.revoked_by_type="human";revoked.revoked_by_id="demo-player";revoked.revoke_reason="synthetic review";rows.push_back(cred::grant_event_json(revoked));
    Write(device,Lines(rows));const auto before=Read(device),source_before=Read(source/"grants.jsonl");
    const auto store=cred::load_grants(directory);if(!store.ok)std::cerr<<store.error_code<<": "<<store.error<<"\n";Check(store.ok&&store.event_count==5,"Synthetic permission lifecycle events must satisfy real grant chain parser");
    WorkspaceOptions options;options.workspace_root=workspace;options.permissions_directory=directory;options.credential_directory=source;options.user_config_path=root/"preferences.jsonl";
    const auto app=CreateAppWindow(GetModuleHandleW(nullptr),cred::AppContext{},options);Check(app!=nullptr,"Permission UI must create real application shell");
    SendMessageW(app,WM_COMMAND,IDM_PERMISSIONS,0);const auto session=reinterpret_cast<WorkspaceSession*>(GetPropW(app,L"CredWorkspaceSession"));
    const auto page=session->pages[1];const auto files=FolderCollections(page);
    Check(files.size()==5&&std::find(files.begin(),files.end(),"definition.jsonl")==files.end(),"Sidebar must list device partitions without internal field definitions");
    Check(FolderCollectionLabel(page,device.filename().u8string())==L"Host-1.jsonl","Sidebar labels must decode stable device partition identities");
    const auto empty=cred::grant_partition(directory,"CloudServer-1").filename().u8string();
    Check(SelectFolderCollection(page,empty),"Empty execution device must remain selectable");
    const auto table=GetDlgItem(page,kFolderTable);
    Check(Header_GetItemCount(ListView_GetHeader(table))==10&&ListView_GetItemCount(table)==0,"Empty device must keep all configured table columns");
    Check(SelectFolderCollection(page,device.filename().u8string()),"Device partition selection must retain physical identity");
    Check(ListView_GetItemCount(table)==1,"Default permission view must contain only effective, unrevoked issues");
    auto* state=reinterpret_cast<folder::FolderViewState*>(GetWindowLongPtrW(page,GWLP_USERDATA));
    const auto* file=folder::ActiveFile(state);Check(file&&file->all_rows.size()==5&&file->current_rows.size()==5,"Permission history projection must retain every authoritative event");
    const auto& current=file->current_rows[controls::SelectedRecord(table)].obj;
    Check(cred::field_raw(current,"application").find("review-deepseek")!=std::string::npos&&cred::field_raw(current,"application").find("review-kimi")!=std::string::npos,"Exact tuple association must show all inventory bindings, including explicitly marked draft associations");
    Check(cred::field_raw(current,"use_identity").find("Work-AI-1")!=std::string::npos&&cred::field_raw(current,"available_credentials").find("demo-cred-ai")!=std::string::npos,"Readable projection must join current identity name and credential by stable IDs");
    Check(IsWindowVisible(GetDlgItem(page,kFolderAdd))&&IsWindowVisible(GetDlgItem(page,kFolderEdit))&&IsWindowVisible(GetDlgItem(page,kFolderShowHistory)),"Permission toolbar must expose actions and history on shared template");
    Check(cred::field_raw(current,"allowed_actions").find("proxy_exec")!=std::string::npos&&FileFieldReferences(file->contract,current,"application",state->references).size()==3,"Main actions must include actual vocabulary and all matching references");
    Check(std::none_of(state->detail_fields.begin(),state->detail_fields.end(),[&](const auto& key){return cred::is_secret_field(file->contract,key);}),"Permission details must contain no credential secrets");
    SendMessageW(page,WM_COMMAND,kFolderShowHistory,0);Check(ListView_GetItemCount(table)==5,"Show history must include active, expired, pending and both revoked events");
    SendMessageW(page,WM_COMMAND,kFolderShowHistory,0);Check(ListView_GetItemCount(table)==1,"Clearing history must restore effective-only view");
    permission_action_source=source;SetTimer(nullptr,0,20,InspectPermissionAction);SendMessageW(page,WM_COMMAND,kFolderEdit,0);
    Check(permission_action_checked&&IsWindowEnabled(app),"Edit must return through retained permission workflow without raw event CRUD");
    WaitUi([&]{return !state->reload.Busy();},"Permission action refresh timed out");
    const auto detail=state->detail_host,editor=state->edits.front();
    SetFocus(state->search);SetWindowTextW(state->search,L"demo-ai-hermes");state->detail_scroll=20;
    for(int i=0;i<3;++i){
        SetFocus(state->search);
        SendMessageW(page,kFolderReloadMessage,1,0);
        Check(IsWindowEnabled(state->search)&&GetFocus()==state->search,"Quiet polling must not disable focused controls");
        WaitUi([&]{return !state->reload.Busy();},"Permission quiet refresh timed out");
        Check(state->detail_host==detail&&state->edits.front()==editor&&state->detail_scroll==20&&controls::ReadText(state->search)==L"demo-ai-hermes",
            "Unchanged permission polls must preserve detail controls, scroll and search without rebuilding");
    }
    auto boundary=store.grants.front();boundary.has_revoke=false;boundary.issue.not_before_epoch=100;boundary.issue.expires_epoch=200;
    Check(PermissionState(boundary,99)=="pending"&&PermissionState(boundary,100)=="active"&&PermissionState(boundary,200)=="expired","Projection must preserve inclusive start and exclusive expiry boundaries");
    auto invalid_load=cred::load_folder(directory);auto invalid_store=store;invalid_store.ok=false;invalid_store.error_code="chain_conflict";
    ProjectPermissionFolder(invalid_load,invalid_store,cred::load_folder(source),static_cast<int64_t>(std::time(nullptr)));
    Check(std::all_of(invalid_load.files.begin(),invalid_load.files.end(),[](const auto& part){return std::none_of(part.current_rows.begin(),part.current_rows.end(),[](const auto& row){return row.obj.value("_permission_effective",false);});}),"Invalid event chains must never project effective permissions");
    ShowWindow(app,SW_SHOW);UpdateWindow(app);Pump();
    MoveWindow(app,0,0,theme::Px(1800),theme::Px(1100),TRUE);UpdateWindow(app);
    wchar_t capture[32768]{};if(GetEnvironmentVariableW(L"CRED_UI_PREVIEW_DIR",capture,32768)){
        std::filesystem::create_directories(capture);Preview(app,std::filesystem::path(capture)/L"permissions-effective.bmp");
        SendMessageW(page,WM_COMMAND,kFolderShowHistory,0);Preview(app,std::filesystem::path(capture)/L"permissions-all.bmp");
        for(size_t i=0;i<state->detail_groups.size();++i)if(state->detail_groups[i].id=="basic"||state->detail_groups[i].id=="execution")state->group_collapsed[i]=true;
        state->detail_scroll=0;folder::LayoutDetailChildren(state);UpdateWindow(app);Pump();Preview(app,std::filesystem::path(capture)/L"permissions-model-relations.bmp");
    }
    Check(Read(device)==before&&Read(source/"grants.jsonl")==source_before,"Browsing and filters must not mutate permission events or credential source");
    auto original_source=cred::load_folder(source),unmatched=original_source;
    for(auto& collection:unmatched.files)if(collection.contract.identity=="ai-binding")for(auto& row:collection.current_rows)row.obj["run_id"]="different-run";
    auto mismatch=cred::load_folder(directory);ProjectPermissionFolder(mismatch,store,unmatched,static_cast<int64_t>(std::time(nullptr)));
    Check(cred::field_raw(cred::find_folder_file(mismatch,device.filename().u8string())->current_rows.front().obj,"application")==cred::wide_to_utf8(locale::Text(L"ui.permissions_unassigned")),"Different runs must never inherit application matches");
    for(auto& collection:original_source.files)if(collection.contract.identity=="credential"||collection.contract.identity=="ai-identity"){collection.contract.secret_fields.push_back("name");for(auto& row:collection.current_rows)row.obj["name"]="DO-NOT-LEAK";}
    auto masked=cred::load_folder(directory);ProjectPermissionFolder(masked,store,original_source,static_cast<int64_t>(std::time(nullptr)));
    Check(cred::find_folder_file(masked,device.filename().u8string())->current_rows.front().obj.dump().find("DO-NOT-LEAK")==std::string::npos,"Protected target labels must not leak into permission projection");
    permission_notes_cancel=true;SetTimer(nullptr,0,20,EditPermissionNotes);Check(!EditPermissionPresentation(app,directory,"review-active")&&permission_notes_checked&&!std::filesystem::exists(directory/"presentation"),"Cancel must leave no supplemental directory or files");
    permission_notes_cancel=false;SetTimer(nullptr,0,20,EditPermissionNotes);Check(EditPermissionPresentation(app,directory,"review-active"),"Supplemental shared editor must save real metadata");
    const auto notes=cred::load_folder(directory/"presentation");const auto note_row=cred::find_current_row(cred::find_entity_file(notes,"grant-presentation","review-active"),"review-active");
    Check(notes.ok&&note_row&&note_row->rev==1&&note_row->obj["name"]=="Synthetic grant nickname"&&note_row->obj["note-1"]=="Synthetic review note"&&!note_row->obj.contains("note-2")&&note_row->obj["documentation_url-2"]=="https://docs.example.com/permissions","Supplemental nickname and rows must reopen with deleted draft row absent");
    const auto notes_bytes=Read(directory/"presentation"/"GrantNotes.jsonl");permission_notes_cancel=true;SetTimer(nullptr,0,20,EditPermissionNotes);Check(!EditPermissionPresentation(app,directory,"review-active")&&Read(directory/"presentation"/"GrantNotes.jsonl")==notes_bytes,"Cancel existing metadata must preserve bytes");
    Check(cred::load_grants(directory).ok&&cred::load_grants(directory).event_count==5&&Read(device)==before,"Supplemental save must leave grant scan/count/events unchanged");
    auto projected_notes=cred::load_folder(directory);ProjectPermissionFolder(projected_notes,store,cred::load_folder(source),static_cast<int64_t>(std::time(nullptr)));
    const auto& named_grant=cred::find_folder_file(projected_notes,device.filename().u8string())->current_rows.front().obj;
    Check(named_grant.contains("note-1")&&named_grant["name"]=="Synthetic grant nickname"&&named_grant["id"]=="review-active","Saved nickname must reach the shared table without replacing stable grant identity");
    const auto note_contract=cred::find_entity_file(notes,"grant-presentation","review-active")->contract;auto changed_note=note_row->obj;changed_note["note-1"]="Revised supplemental note";std::string metadata_error;
    Check(cred::append_update(directory/"presentation",note_contract,*note_row,changed_note,metadata_error),"Supplemental update must use existing revision writer");
    const auto revised_notes=Read(directory/"presentation"/"GrantNotes.jsonl");
    Check(!cred::append_update(directory/"presentation",note_contract,*note_row,changed_note,metadata_error)&&Read(directory/"presentation"/"GrantNotes.jsonl")==revised_notes,"Stale supplemental revision must fail CAS without modifying bytes");
    Write(directory/"presentation"/"GrantNotes.jsonl","{broken}\n");auto invalid_notes=cred::load_folder(directory);ProjectPermissionFolder(invalid_notes,store,cred::load_folder(source),static_cast<int64_t>(std::time(nullptr)));
    Check(cred::load_grants(directory).ok&&cred::find_folder_file(invalid_notes,device.filename().u8string())->current_rows.front().obj.value("_permission_effective",false)&&std::find(invalid_notes.warnings.begin(),invalid_notes.warnings.end(),"permission_presentation_unavailable")!=invalid_notes.warnings.end(),"Invalid presentation must warn without changing grant validity");
    Write(directory/"presentation"/"GrantNotes.jsonl",revised_notes);
    auto ceiling=store.grants.front().issue,selected=ceiling;ceiling.constraints.models.clear();permission_scope_cancel=true;SetTimer(nullptr,0,20,EditPermissionScope);Check(!EditGrantScope(app,ceiling,selected)&&selected.constraints.models==store.grants.front().issue.constraints.models,"Cancel constraints must preserve original arrays");
    permission_scope_cancel=false;SetTimer(nullptr,0,20,EditPermissionScope);Check(EditGrantScope(app,ceiling,selected)&&selected.constraints.models==std::vector<std::string>{"deepseek-chat"},"Constraint row draft must serialize once to existing models array");
    const auto reference_state=reinterpret_cast<folder::FolderViewState*>(GetWindowLongPtrW(page,GWLP_USERDATA));
    Check(reference_state->adapter.project&&reference_state->adapter.edit&&reference_state->adapter.source==source,"Permission projection and edits must come from the injected domain adapter");
    const auto active_file=folder::ActiveFile(reference_state);const auto active_row=CurrentFolderRow(page);Check(active_file&&active_row.has_value(),"Permission selection must remain available");
    const auto target=FileFieldReferences(active_file->contract,active_row->obj,"credential_reference",reference_state->references);Check(target.size()==1,"Credential detail must have real target");
    WorkspaceReferenceRequest rejected{target.front().file,target.front().id,root/"unselected-source"};SendMessageW(app,kWorkspaceReference,0,reinterpret_cast<LPARAM>(&rejected));Check(session->feature==4,"Reference navigation must reject folders outside selected source");
    const auto reference_index=static_cast<size_t>(std::find(reference_state->detail_fields.begin(),reference_state->detail_fields.end(),"credential_reference")-reference_state->detail_fields.begin());Check(reference_index<reference_state->detail_fields.size(),"Actual credential reference detail must be present");
    folder::ToggleShow(page,reference_state,reference_index);
    Check(session->feature==1&&CurrentFolderCollection(session->pages[1])==target.front().file&&cred::field_raw(CurrentFolderRow(session->pages[1])->obj,"id")==target.front().id,"View must navigate to actual credential collection without secret reveal");
    SendMessageW(app,WM_COMMAND,kWorkspaceBack,0);Pump();Check(session->feature==4&&CurrentFolderCollection(session->pages[1])==device.filename().u8string(),"Back must restore original permission partition across workspaces");
    DestroyWindow(app);Pump();std::cout<<"permissions UI checks passed: "<<checks<<"\n";
}
HWND record_parent=nullptr;
bool embedded_record_checked=false;
void CALLBACK InspectEmbeddedRecord(HWND,UINT,UINT_PTR timer,DWORD){
    const auto editor=FindTestWindow(L"CredLedgerCredRecordDialog",nullptr);if(!editor||!(GetWindowLongPtrW(editor,GWL_STYLE)&WS_VISIBLE))return;KillTimer(nullptr,timer);
    const auto root=GetAncestor(record_parent,GA_ROOT);auto* session=reinterpret_cast<WorkspaceSession*>(GetPropW(root,L"CredWorkspaceSession"));
    Check(GetAncestor(GetWindow(editor,GW_OWNER),GA_ROOT)==root&&GetAncestor(editor,GA_ROOT)==editor&&!IsWindowEnabled(root),"Ordinary record editing must be a secondary modal window");
    SendMessageW(root,WM_COMMAND,kWorkspaceHome,0);Check(session->active==1,"Workspace navigation must respect an active embedded editor");
    embedded_record_checked=true;SendMessageW(editor,WM_COMMAND,12002,0);
}
int preference_kind=0;
int preference_scenario=0;
std::filesystem::path preference_path;
std::string external_bytes;
LRESULT CALLBACK DiscardDraft(int code,WPARAM wp,LPARAM lp){if(code==HCBT_ACTIVATE){wchar_t title[256]{};GetWindowTextW(reinterpret_cast<HWND>(wp),title,256);if(std::wstring(title)==locale::Text(L"ui.unsaved_draft"))SendMessageW(reinterpret_cast<HWND>(wp),WM_COMMAND,IDNO,0);}return CallNextHookEx(nullptr,code,wp,lp);}
void DiscardEditor(HWND editor){auto hook=SetWindowsHookExW(WH_CBT,DiscardDraft,nullptr,GetCurrentThreadId());SendMessageW(editor,WM_COMMAND,IDCANCEL,0);UnhookWindowsHookEx(hook);}
// 驱动真实共享二级编辑器，验证步骤、昵称映射及失败后草稿；不创建真实代理或权限。
int guided_scenario=0,guided_saves=0;
LRESULT CALLBACK DiscardGuided(int code,WPARAM wp,LPARAM lp){if(code==HCBT_ACTIVATE){const auto window=reinterpret_cast<HWND>(wp);wchar_t type[64]{};GetClassNameW(window,type,64);if(wcscmp(type,L"#32770")==0)SendMessageW(window,WM_COMMAND,GetDlgItem(window,IDCANCEL)?IDNO:IDYES,0);}return CallNextHookEx(nullptr,code,wp,lp);}
void CancelGuided(HWND editor){auto hook=SetWindowsHookExW(WH_CBT,DiscardGuided,nullptr,GetCurrentThreadId());SendMessageW(editor,WM_COMMAND,12002,0);UnhookWindowsHookEx(hook);}
void CALLBACK InspectGuidedFields(HWND,UINT,UINT_PTR timer,DWORD){
    const auto editor=FindTestWindow(L"CredLedgerCredRecordDialog");if(!editor||!IsWindowVisible(editor))return;KillTimer(nullptr,timer);
    const auto owner=GetWindow(editor,GW_OWNER);
    Check(owner&&!IsWindowEnabled(owner)&&GetAncestor(editor,GA_ROOT)==editor,"Guided form must preserve a disabled primary window and use a secondary root");
    Check(controls::ReadText(GetDlgItem(editor,12008)).find(L"1 / 3")!=std::wstring::npos,"Guided form must start at the first step");
    SendMessageW(editor,WM_COMMAND,12001,0);
    Check(guided_saves==0&&controls::ReadText(GetDlgItem(editor,12008)).find(L"1 / 3")!=std::wstring::npos&&!controls::ReadText(GetDlgItem(editor,12004)).empty(),"Missing required first-step input must block advance without saving");
    controls::SetText(GetDlgItem(editor,12200),L"Synthetic relay");SendMessageW(editor,WM_COMMAND,12001,0);
    Check(controls::ReadText(GetDlgItem(editor,12008)).find(L"2 / 3")!=std::wstring::npos&&guided_saves==0,"Next must advance without calling the writer");
    const auto choice=GetDlgItem(editor,12201);wchar_t caption[256]{};SendMessageW(choice,CB_GETLBTEXT,1,reinterpret_cast<LPARAM>(caption));
    Check(std::wstring(caption)==L"Readable second record","Choice must display a readable label");
    SendMessageW(choice,CB_SETCURSEL,1,0);SendMessageW(editor,WM_COMMAND,MAKEWPARAM(12201,CBN_SELCHANGE),reinterpret_cast<LPARAM>(choice));
    SendMessageW(editor,WM_COMMAND,12007,0);
    Check(controls::ReadText(GetDlgItem(editor,12200))==L"Synthetic relay","Back must preserve earlier input");
    SendMessageW(editor,WM_COMMAND,12001,0);
    Check(SendMessageW(choice,CB_GETCURSEL,0,0)==1,"Back and next must preserve the selected stable record");
    SendMessageW(editor,WM_COMMAND,12001,0);
    Check(controls::ReadText(GetDlgItem(editor,12008)).find(L"3 / 3")!=std::wstring::npos&&guided_saves==0,"Writer must wait for the final confirmation");
    Check(!IsWindowVisible(GetDlgItem(editor,12202)),"Advanced fields must initially remain collapsed");
    HWND advanced=nullptr;for(auto child=GetWindow(editor,GW_CHILD);child;child=GetWindow(child,GW_HWNDNEXT))if(controls::ReadText(child).find(L"Advanced options")!=std::wstring::npos){advanced=child;break;}
    Check(advanced!=nullptr,"Advanced settings must have an explicit expandable control");
    SendMessageW(editor,WM_COMMAND,MAKEWPARAM(GetDlgCtrlID(advanced),BN_CLICKED),reinterpret_cast<LPARAM>(advanced));
    Check(IsWindowVisible(GetDlgItem(editor,12202)),"Advanced control must reveal its fields in the same secondary window");
    controls::SetText(GetDlgItem(editor,12202),L"127.0.0.1:4022");
    if(guided_scenario==1){CancelGuided(editor);return;}
    SendMessageW(editor,WM_COMMAND,12001,0);
    if(guided_scenario==2){
        Check(IsWindow(editor)&&guided_saves==1&&!controls::ReadText(GetDlgItem(editor,12004)).empty(),"Rejected save must retain feedback and the secondary draft");
        Check(controls::ReadText(GetDlgItem(editor,12202))==L"127.0.0.1:4022","Rejected save must preserve advanced input");CancelGuided(editor);
    }
}
void SharedFieldAndTimeTests(){
    const auto field=cred::ui::MakeEditableField("model",{"模型","Model"},"enum");
    Check(field.key=="model"&&field.label.chinese=="模型"&&field.label.english=="Model"&&field.type=="enum"&&field.access=="editable","Shared construction must preserve key, bilingual label and requested type");
    Check(field.id.empty()&&field.views.empty()&&field.options.empty()&&field.option_labels.empty()&&field.group.empty()&&field.generator.empty()&&field.collection.empty(),"Shared construction must not invent identity, views, choices or sources");
    Check(!field.required&&!field.sensitive&&!field.bounded&&field.minimum==0&&field.maximum==0&&field.order==0,"Domain restrictions and numeric bounds must retain their defaults");
    Check(cred::ui::MakeEditableField("name",{"名称","Name"}).type=="string","Default field type must remain string");
    for(const auto& [epoch,text]:std::vector<std::pair<int64_t,const char*>>{{0,"1970-01-01T00:00:00Z"},{951782400,"2000-02-29T00:00:00Z"},{2147483648,"2038-01-19T03:14:08Z"},{32503680000,"3000-01-01T00:00:00Z"}})
        Check(cred::ui::permission_duration::FormatUtc(epoch)==text,"Permissions must retain UTC seconds through leap days and long-term expiry");
}
void GuidedFieldTests(){
    SharedFieldAndTimeTests();
    Check(dialog::JoinValues({"A","","B"})==L"A, , B"&&dialog::JoinValues({}).empty(),"Shared permission summaries must preserve the existing empty-item and delimiter behavior");
    const auto owner=CreateWindowExW(0,L"STATIC",L"Synthetic primary",WS_OVERLAPPEDWINDOW,0,0,900,700,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);Check(owner!=nullptr,"Guided fixture must create a primary window");ShowWindow(owner,SW_SHOW);
    std::vector<ContractField> fields;
    for(const auto& key:{"name","choice","listen"}){ContractField field;field.key=key;field.type="string";field.access="editable";field.label={key,""};fields.push_back(std::move(field));}
    fields[0].required=true;fields[1].type="enum";fields[1].required=true;fields[1].options={"record-first-id","record-second-id"};fields[1].option_labels={{"record-first-id",L"Readable first record"},{"record-second-id",L"Readable second record"}};
    FieldDialogGuide guide;guide.steps={{L"Basics",{"name"},{},{},{}},{L"Records",{"choice"},{},{},{}},{L"Review",{},{"listen"},[](const auto& draft){return cred::utf8_to_wide(draft.value("choice",std::string()));},{}}};
    const nlohmann::json initial={{"name",""},{"listen","127.0.0.1:4011"},{"unlisted",{{"keep",true}}}};
    for(guided_scenario=0;guided_scenario<3;++guided_scenario){
        guided_saves=0;nlohmann::json result;SetTimer(nullptr,0,20,InspectGuidedFields);
        const auto saved=ShowFieldDialog(owner,L"Synthetic guided editor",fields,&initial,result,[&](const auto& candidate){++guided_saves;Check(candidate["choice"]=="record-second-id"&&candidate["unlisted"]["keep"]==true,"Save must use stable IDs and retain unlisted values");return guided_scenario==2?std::string("synthetic_conflict"):std::string();},{},nullptr,nullptr,true,false,&guide);
        Check(saved==(guided_scenario==0)&&guided_saves==(guided_scenario==1?0:1)&&IsWindowEnabled(owner),"Save or cancel must restore the unchanged primary owner");
        if(saved)Check(result["listen"]=="127.0.0.1:4022","Successful save must return the reviewed advanced value");
    }
    DestroyWindow(owner);Pump();std::cout<<"guided fields checks passed: "<<checks<<"\n";
}
int proxy_editor_scenario=0;
std::filesystem::path proxy_editor_file;
std::string proxy_editor_external;
void ProxyGuidePreview(HWND editor,const wchar_t* name){wchar_t output[32768]{};if(GetEnvironmentVariableW(L"CRED_UI_PREVIEW_DIR",output,32768)){std::filesystem::create_directories(output);UpdateWindow(editor);Pump();Preview(editor,std::filesystem::path(output)/name);}}
void CALLBACK InspectProxyGuide(HWND,UINT,UINT_PTR timer,DWORD){
    const auto editor=FindTestWindow(L"CredLedgerCredRecordDialog");if(!editor||!IsWindowVisible(editor))return;KillTimer(nullptr,timer);
    if(proxy_editor_scenario==4||proxy_editor_scenario==5){Check(!GetDlgItem(editor,12008),"Complex routes and custom contracts must retain the complete editor");CancelGuided(editor);return;}
    Check(GetDlgItem(editor,12008)!=nullptr,"Simple new and existing proxy configs must use the shared secondary guide");
    if(proxy_editor_scenario==0){ProxyGuidePreview(editor,L"proxy-basics.bmp");CancelGuided(editor);return;}
    controls::SetText(GetDlgItem(editor,12200),L"Reviewed synthetic relay");SendMessageW(editor,WM_COMMAND,12001,0);
    const auto combo=GetDlgItem(editor,12201);
    if(proxy_editor_scenario==6){
        Check(SendMessageW(combo,CB_GETCOUNT,0,0)==1,"Empty source must not invent selectable credentials");
        SendMessageW(editor,WM_COMMAND,12001,0);Check(controls::ReadText(GetDlgItem(editor,12008)).find(L"2 / 3")!=std::wstring::npos&&!controls::ReadText(GetDlgItem(editor,12004)).empty(),"Missing records must retain the guide with a concrete explanation");CancelGuided(editor);return;
    }
    Check(SendMessageW(combo,CB_GETCOUNT,0,0)>1,"Synthetic active bindings must produce a readable route choice");
    if(proxy_editor_scenario==1)ProxyGuidePreview(editor,L"proxy-records.bmp");
    SendMessageW(combo,CB_SETCURSEL,1,0);SendMessageW(editor,WM_COMMAND,MAKEWPARAM(12201,CBN_SELCHANGE),reinterpret_cast<LPARAM>(combo));SendMessageW(editor,WM_COMMAND,12001,0);
    Check(controls::ReadText(GetDlgItem(editor,12008)).find(L"3 / 3")!=std::wstring::npos,"Chosen proxy records must advance to review");
    if(proxy_editor_scenario==1)ProxyGuidePreview(editor,L"proxy-review.bmp");
    if(proxy_editor_scenario==2){CancelGuided(editor);return;}
    if(proxy_editor_scenario==3){
        const auto snapshot=cred::load_gateway_config(proxy_editor_file);auto changed=snapshot.value;changed["name"]="External newer revision";std::filesystem::path backup;std::string code;
        Check(cred::save_gateway_config(proxy_editor_file,snapshot,changed,backup,code),"Conflict fixture must append a valid newer revision");proxy_editor_external=Read(proxy_editor_file);
    }
    SendMessageW(editor,WM_COMMAND,12001,0);
    if(proxy_editor_scenario==3){Check(IsWindow(editor)&&Read(proxy_editor_file)==proxy_editor_external&&!controls::ReadText(GetDlgItem(editor,12004)).empty(),"Stale proxy save must preserve the external revision and keep the draft");CancelGuided(editor);}
}
void ProxyEditorTests(const std::filesystem::path& root){
    const auto source=root/"guided-source",directory=root/"guided-proxies";
    std::filesystem::copy(std::filesystem::path(CRED_TEST_FIXTURE_DIR),source,std::filesystem::copy_options::recursive);
    std::filesystem::copy(WorkspaceTemplateFolder("credential_proxy"),directory,std::filesystem::copy_options::recursive);
    auto loaded=cred::load_folder(source);const cred::FolderRow* binding=nullptr;const cred::FolderRow* credential=nullptr;
    for(const auto& file:loaded.files)for(const auto& row:file.current_rows){
        if(!binding&&file.contract.identity=="ai-binding"&&!row.deleted)binding=&row;
        if(!credential&&file.contract.identity=="credential"&&row.obj.value("kind",std::string())=="api_key"&&!row.deleted)credential=&row;
    }
    Check(binding&&credential,"Proxy guide needs synthetic binding and API credential fixtures");
    const auto bid=cred::field_raw(binding->obj,"id"),cid=cred::field_raw(credential->obj,"id"),sid=cred::field_raw(credential->obj,"service_id"),ai=cred::field_raw(binding->obj,"ai_id"),device=cred::field_raw(binding->obj,"device_id");
    const auto amend=[&](const std::string& entity,const std::string& id,const nlohmann::json& patch){
        const auto* file=cred::find_entity_file(loaded,entity,id);const auto* row=cred::find_current_row(file,id);Check(file&&row,"Synthetic relationship must have a real source row");auto value=row->obj;value.update(patch);std::string error;Check(cred::append_update(source,file->contract,*row,value,error),"Synthetic guide dependencies must use valid revisions");
    };
    amend("ai-binding",bid,{{"state","active"},{"scope","explicit"},{"profile","use_only"},{"resource_ids",nlohmann::json::array({cid})},{"operation_ids",nlohmann::json::array({"http.request"})},{"expires_at","2099-12-31T00:00:00Z"}});
    amend("credential",cid,{{"state","active"}});amend("service",sid,{{"state","active"},{"api",nlohmann::json::object()}});
    amend("ai-identity",ai,{{"state","active"},{"allowed_devices",nlohmann::json::array({device})},{"capabilities",nlohmann::json::array({"proxy_exec"})}});amend("device",device,{{"state","active"}});
    // 领域候选可脱离HWND验证；时间由调用方注入，不能把可选资料当成授权成功。
    const auto catalog=cred::load_folder(source);const auto now=static_cast<int64_t>(std::time(nullptr));
    const auto choices=cred::gateway_route_choices(catalog,now);
    Check(!choices.empty(),"Domain route choices must be available without a UI host");
    Check(choices.front().references["credential_id"]==cid&&!choices.front().references.contains("secret"),"Domain choices must contain stable references rather than credential material");
    int64_t expiry=0;cred::parse_utc_rfc3339("2099-12-31T00:00:00Z",expiry);
    Check(cred::gateway_route_choices(catalog,expiry).empty(),"Domain route selection must enforce the exclusive expiry boundary");
    auto invalid=catalog;invalid.ok=false;Check(cred::gateway_route_choices(invalid,now).empty(),"Partial source snapshots must not supply choices");
    auto inactive=catalog;for(auto& file:inactive.files)if(file.contract.identity=="device")for(auto& row:file.current_rows)row.obj["state"]="inactive";
    Check(cred::gateway_route_choices(inactive,now).empty(),"Inactive devices must not supply route choices");
    const auto owner=CreateWindowExW(0,L"STATIC",L"Synthetic proxy primary",WS_OVERLAPPEDWINDOW,0,0,900,700,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);Check(owner!=nullptr,"Proxy guide must create an owner");ShowWindow(owner,SW_SHOW);
    GatewayEditorContext context;context.directory=directory;context.credentials=source;context.grants=root/"synthetic-grants";
    auto count=[&](){size_t files=0;for(const auto& entry:std::filesystem::directory_iterator(directory))if(entry.path().extension()==".jsonl")++files;return files;};const auto initial_count=count();
    std::filesystem::path path;SetTimer(nullptr,0,20,InspectProxyGuide);Check(!ShowGatewayEditor(owner,path,context)&&path.empty()&&count()==initial_count,"Cancelled New must leave no proxy file");
    proxy_editor_scenario=1;SetTimer(nullptr,0,20,InspectProxyGuide);Check(ShowGatewayEditor(owner,path,context)&&!path.empty(),"New must save in the selected proxy directory without Save As");proxy_editor_file=path;
    const auto config=cred::load_gateway_config(path);std::string code;Check(config.ok&&cred::validate_gateway_config(config.value,code),"Guided output must satisfy the unchanged gateway validator");const auto& route=config.value["routes"][0];
    const auto file_catalog=cred::load_folder(directory);
    Check(cred::gateway_config_files(file_catalog)==std::vector<std::filesystem::path>{path},"Gateway file choices must use declared current records and ignore empty seed files");
    auto invalid_files=file_catalog;invalid_files.ok=false;Check(cred::gateway_config_files(invalid_files).empty(),"Invalid catalog must not supply a default gateway file");
    auto duplicate_files=file_catalog;for(auto& file:duplicate_files.files)if(!file.current_rows.empty()){file.current_rows.push_back(file.current_rows.front());break;}
    Check(cred::gateway_config_files(duplicate_files)==std::vector<std::filesystem::path>{path},"Gateway file choices must deduplicate projection rows from one physical config");
    auto deleted_files=file_catalog;for(auto& file:deleted_files.files)for(auto& row:file.current_rows)row.deleted=true;
    Check(cred::gateway_config_files(deleted_files).empty(),"Deleted gateway records must never become a default selection");
    Check(config.value["listen"]=="127.0.0.1:4011"&&config.value["auto_start"]==false&&config.value["stop_on_app_exit"]==true&&route["enforce_auth"]==true&&route["mode"]=="direct","Guided defaults must preserve lifecycle and forced authorization");
    Check(route["binding_id"]==bid&&route["credential_id"]==cid&&route["service_id"]==sid&&route["node"]==device&&context.saved_node==device,"Readable choice must save the actual related stable IDs");
    const auto before=Read(path);proxy_editor_scenario=2;SetTimer(nullptr,0,20,InspectProxyGuide);Check(!ShowGatewayEditor(owner,path,context)&&Read(path)==before,"Cancelled Edit must preserve exact existing bytes");
    proxy_editor_scenario=3;SetTimer(nullptr,0,20,InspectProxyGuide);Check(!ShowGatewayEditor(owner,path,context)&&Read(path)==proxy_editor_external,"Conflicting Edit must not overwrite a concurrent revision");
    auto complex=config.value;complex["routes"].push_back(route);complex["routes"][1]["prefix"]="/second";const auto complex_file=directory/"proxy-complex.jsonl";Write(complex_file,complex.dump()+"\n");path=complex_file;proxy_editor_scenario=4;SetTimer(nullptr,0,20,InspectProxyGuide);Check(!ShowGatewayEditor(owner,path,context),"Multi-route fallback cancellation must complete");
    const auto contract_path=directory/"folder-contract.jsonl";auto contract_lines=Rows(Read(contract_path));for(auto& entry:contract_lines)entry["required_fields"]=nlohmann::json::array({"custom_required"});Write(contract_path,Lines(contract_lines));path=proxy_editor_file;proxy_editor_scenario=5;SetTimer(nullptr,0,20,InspectProxyGuide);Check(!ShowGatewayEditor(owner,path,context),"Custom-contract fallback cancellation must complete");
    std::filesystem::copy_file(WorkspaceTemplateFolder("credential_proxy")/"folder-contract.jsonl",contract_path,std::filesystem::copy_options::overwrite_existing);path.clear();context.credentials=root/"missing-source";proxy_editor_scenario=6;SetTimer(nullptr,0,20,InspectProxyGuide);Check(!ShowGatewayEditor(owner,path,context)&&path.empty(),"Missing source must not produce an invalid saved config");
    DestroyWindow(owner);Pump();std::cout<<"proxy guided editor checks passed: "<<checks<<"\n";
}
void SecondaryPreview(HWND editor,const std::wstring& name){wchar_t directory[32768]{};if(GetEnvironmentVariableW(L"CRED_UI_PREVIEW_DIR",directory,32768)){std::filesystem::create_directories(directory);}else return;for(int dpi:{96,144,240}){RECT viewport{0,0,MulDiv(720,dpi,96),MulDiv(600,dpi,96)};theme::UpdateDpi(editor,dpi,&viewport);SendMessageW(editor,WM_VSCROLL,SB_BOTTOM,0);Preview(editor,std::filesystem::path(directory)/(name+L"-dpi"+std::to_wstring(dpi)+L".bmp"));}}
void CALLBACK InspectPreference(HWND,UINT,UINT_PTR timer,DWORD){
    const auto editor=FindTestWindow(L"CredLedgerCredRecordDialog",nullptr);if(!editor||!IsWindowVisible(editor))return;KillTimer(nullptr,timer);
    const auto root=GetAncestor(GetWindow(editor,GW_OWNER),GA_ROOT);Check(!IsWindowEnabled(root)&&GetAncestor(editor,GA_ROOT)==editor,"Preference editor must disable the primary root");
    if(preference_scenario){
        const auto before=Read(preference_path);const auto history=reinterpret_cast<WorkspaceSession*>(GetPropW(root,L"CredWorkspaceSession"))->history.size();
        SendMessageW(root,WM_COMMAND,kWorkspaceBack,0);Check(reinterpret_cast<WorkspaceSession*>(GetPropW(root,L"CredWorkspaceSession"))->history.size()==history,"Back must not consume history while a secondary editor is active");
        controls::SetText(GetDlgItem(editor,12200),preference_scenario==2?L"999":L"320");
        HANDLE lock=INVALID_HANDLE_VALUE;
        if(preference_scenario==3){external_bytes=WorkspaceResource("user_config");Write(preference_path,external_bytes);}
        if(preference_scenario==4){lock=CreateFileW(preference_path.c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);Check(lock!=INVALID_HANDLE_VALUE,"UI replace failure needs a synthetic file lock");}
        if(preference_scenario>1){SendMessageW(editor,WM_COMMAND,12001,0);Check(IsWindow(editor)&&controls::ReadText(GetDlgItem(editor,12200))==(preference_scenario==2?L"999":L"320"),"Invalid, conflicting or failed saves must retain the secondary draft");Check(!controls::ReadText(GetDlgItem(editor,12004)).empty(),"Failed save must provide visible feedback");}
        if(lock!=INVALID_HANDLE_VALUE)CloseHandle(lock);
        SecondaryPreview(editor,L"preference-editor");DiscardEditor(editor);Check(!IsWindow(editor),"Discard must close secondary editor");
        Check(Read(preference_path)==(preference_scenario==3?external_bytes:before),"Cancel and save failure must preserve authoritative bytes");return;
    }
    if(preference_kind==0)controls::SetText(GetDlgItem(editor,12200),L"300");else SendDlgItemMessageW(editor,12200,CB_SETCURSEL,1,0);
    SendMessageW(editor,WM_COMMAND,12001,0);
}
std::filesystem::path tool_source;
nlohmann::json config_draft;
std::vector<std::string> config_fields;
bool config_editor_checked=false;
void CALLBACK SaveConfigDraft(HWND,UINT,UINT_PTR timer,DWORD){
    const auto editor=FindTestWindow(L"CredLedgerCredRecordDialog",nullptr);if(!editor||!IsWindowVisible(editor))return;KillTimer(nullptr,timer);
    for(size_t i=0;i<config_fields.size();++i)if(config_draft.contains(config_fields[i]))controls::SetText(GetDlgItem(editor,12200+static_cast<int>(i)),cred::utf8_to_wide(cred::field_raw(config_draft,config_fields[i])));
    SendMessageW(editor,WM_COMMAND,12001,0);
    Check(!IsWindow(editor),"Valid configuration must save through the shared record editor");config_editor_checked=true;
}
LRESULT CALLBACK ConfirmConfigDelete(int code,WPARAM wp,LPARAM lp){
    if(code==HCBT_ACTIVATE){wchar_t title[256]{};GetWindowTextW(reinterpret_cast<HWND>(wp),title,256);if(std::wstring(title)==locale::Text(L"ui.delete"))PostMessageW(reinterpret_cast<HWND>(wp),WM_COMMAND,IDOK,0);}return CallNextHookEx(nullptr,code,wp,lp);
}
void EditConfiguration(HWND page,int command,const nlohmann::json& draft){
    auto* state=reinterpret_cast<folder::FolderViewState*>(GetWindowLongPtrW(page,GWLP_USERDATA));
    config_fields=cred::derive_edit_fields(*folder::ActiveFile(state),nullptr);config_draft=draft;config_editor_checked=false;
    SetTimer(nullptr,0,20,SaveConfigDraft);SendMessageW(page,WM_COMMAND,command,0);
    Check(config_editor_checked,"Configuration edit must open the shared editor");WaitUi([&]{return !state->reload.Busy();},"Configuration reload timed out");
}
void ConfigurationCrud(HWND page,int feature,const std::filesystem::path& source){
    auto* state=reinterpret_cast<folder::FolderViewState*>(GetWindowLongPtrW(page,GWLP_USERDATA));const auto path=state->load.folder/folder::ActiveFile(state)->contract.file;
    nlohmann::json draft={{"id",feature==2?"synthetic-git":"proxy"},{"name","Synthetic configuration"},{"folder",source.u8string()}};
    if(feature==2){draft["repo"]=source.u8string();draft["key"]="synthetic-credential";draft["url"]="https://example.invalid";draft["global"]=false;}
    else{draft["cred"]=(source/"cred.exe").u8string();draft["routes"]=nlohmann::json::array({{{"prefix","/cred/demo"},{"service_id","demo"},{"credential_id","synthetic-credential"},{"placeholder","SYNTHETIC-PLACEHOLDER"},{"enforce_auth",false}}});}
    Check(ListView_GetItemCount(state->table)==0,"Shipped real configuration JSONL must start empty");EditConfiguration(page,kFolderAdd,draft);
    Check(ListView_GetItemCount(state->table)==1&&Rows(Read(path)).back()["rev"]==1,"Adding real configuration must persist revision one");
    controls::SelectRecord(state->table,0);EditConfiguration(page,kFolderEdit,{{"name","Edited configuration"}});
    Check(Rows(Read(path)).back()["name"]=="Edited configuration"&&Rows(Read(path)).back()["rev"]==2,"Editing configuration must append revision two");
    const auto hook=SetWindowsHookExW(WH_CBT,ConfirmConfigDelete,nullptr,GetCurrentThreadId());SendMessageW(page,WM_COMMAND,kFolderDelete,0);UnhookWindowsHookEx(hook);WaitUi([&]{return !state->reload.Busy();},"Configuration delete reload timed out");
    Check(Rows(Read(path)).back()["op"]=="delete","Deleting configuration must append a tombstone");
    SendMessageW(page,WM_COMMAND,kFolderRestore,0);WaitUi([&]{return !state->reload.Busy();},"Configuration restore reload timed out");
    Check(!folder::ActiveFile(state)->current_rows.front().deleted&&Rows(Read(path)).back()["rev"]==4,"Configuration restore must preserve its revision history");
}
void CALLBACK InspectGitRecord(HWND,UINT,UINT_PTR timer,DWORD){
    const auto editor=FindTestWindow(L"CredLedgerCredRecordDialog",nullptr);if(!editor||!IsWindowVisible(editor))return;
    KillTimer(nullptr,timer);embedded_record_checked=true;DiscardEditor(editor);
}
void GitUiTests(const std::filesystem::path& root){
    const auto source=root/"source",workspace=root/"workspace";
    std::filesystem::copy(std::filesystem::path(CRED_TEST_FIXTURE_DIR),source,std::filesystem::copy_options::recursive);
    std::string code;Check(PrepareWorkspaceFiles(source,workspace,cred::executable_directory(),code),"Git fixture must use production generator");
    const auto path=workspace/"git_assistant"/"helpers-device-Host-1.jsonl";
    const auto seeded=Rows(Read(path));Check(seeded.size()==2&&seeded[0]["name"]=="GitHub"&&seeded[1]["name"]=="Gitea"&&seeded[1]["url"]=="","Device JSONL must contain configurable GitHub/Gitea empty global examples");
    cred::GitHelperOptions execution;nlohmann::json loaded;
    Check(!cred::load_git_helper_config(path,"github-global",execution,loaded,code),"Unbound draft must not pass execution validation");
    cred::FileContract contract;contract.file=path.filename().u8string();contract.identity="id";contract.key_fields={"id"};
    const nlohmann::json repo={{"v",3},{"id","repo-example"},{"name","Repository example"},{"device_id","Host-1"},{"repo","D:/synthetic/project"},{"folder",source.u8string()},{"key","demo-cred-gitea"},{"url","https://example.invalid"},{"global",false}};
    Check(cred::append_create(path.parent_path(),contract,repo,code),"Shared writer must create repo helper beside global drafts");
    const auto before=Read(path);Check(PrepareWorkspaceFiles(source,workspace,cred::executable_directory(),code)&&Read(path)==before,"Restart generation must preserve device edits");
    WorkspaceOptions options;options.workspace_root=workspace;options.credential_directory=source;options.permissions_directory=workspace/"permissions_management";options.user_config_path=root/"preferences.jsonl";
    const auto app=CreateAppWindow(GetModuleHandleW(nullptr),cred::AppContext{},options);Check(app!=nullptr,"Git UI must create");KillTimer(app,92);ShowWindow(app,SW_SHOW);
    const auto session=reinterpret_cast<WorkspaceSession*>(GetPropW(app,L"CredWorkspaceSession"));SendMessageW(app,WM_COMMAND,IDM_GATEWAY,0);SendMessageW(app,WM_COMMAND,IDM_GIT_HELPER,0);
    const auto page=session->pages[1],table=GetDlgItem(page,kFolderTable);const auto device=cred::grant_partition(path.parent_path(),"Host-1").filename().u8string();
    Check(FolderCollectionLabel(page,device)==L"Host-1.jsonl","Left Git list must display explicit device JSONL label");SelectFolderCollection(page,device);
    auto* state=reinterpret_cast<folder::FolderViewState*>(GetWindowLongPtrW(page,GWLP_USERDATA));
    Check(state->adapter.project&&state->adapter.edit&&state->adapter.source==source,"Git must inject its own projection and edit workflow into the shared table");
    Check(Header_GetItemCount(ListView_GetHeader(table))==10&&ListView_GetItemCount(table)==3,"Global and repo entries must use the common columns plus Git fields");
    SendMessageW(state->scope_filter,CB_SETCURSEL,1,0);SendMessageW(page,WM_COMMAND,MAKEWPARAM(kFolderGitScope,CBN_SELCHANGE),0);Check(ListView_GetItemCount(table)==2,"Global scope filter must retain both services");
    SendMessageW(state->scope_filter,CB_SETCURSEL,2,0);SendMessageW(page,WM_COMMAND,MAKEWPARAM(kFolderGitScope,CBN_SELCHANGE),0);Check(ListView_GetItemCount(table)==1,"Repository filter must exclude global entries");
    SendMessageW(state->scope_filter,CB_SETCURSEL,0,0);SendMessageW(page,WM_COMMAND,MAKEWPARAM(kFolderGitScope,CBN_SELCHANGE),0);
    record_parent=page;embedded_record_checked=false;SetTimer(nullptr,0,20,InspectGitRecord);SendMessageW(page,WM_COMMAND,kFolderEdit,0);Check(embedded_record_checked&&Read(path)==before,"Grouped editing cancellation must preserve physical device file");
    controls::SelectRecord(table,2);ShowWindow(app,SW_SHOW);RECT capture_area{0,0,theme::Px(1200),theme::Px(1000)};MoveWindow(app,0,0,capture_area.right,capture_area.bottom,TRUE);UpdateWindow(app);Pump();
    wchar_t directory[32768]{};if(GetEnvironmentVariableW(L"CRED_UI_PREVIEW_DIR",directory,32768)){std::filesystem::create_directories(directory);Preview(app,std::filesystem::path(directory)/L"git-device.bmp");}
    controls::SelectRecord(table,0);const auto original=CurrentFolderRow(page);auto changed=seeded[0];changed["name"]="Renamed global";
    const auto file=cred::load_folder_file(path,contract,code);
    Check(state->writer(contract,&file.current_rows.front(),changed).empty(),"Shared table writer must save a Git draft with an unbound credential");
    const auto saved_draft=Read(path);
    Check(!state->writer(contract,&file.current_rows.front(),changed).empty()&&Read(path)==saved_draft,"Stale Git draft must preserve the newer revision");
    SendMessageW(page,kFolderReloadMessage,1,0);WaitUi([&]{return !state->reload.Busy();},"Git quiet reload timed out");
    Check(ListView_GetItemCount(table)==3,"Default view must show only latest entries");SendMessageW(page,WM_COMMAND,kFolderShowHistory,0);Check(ListView_GetItemCount(table)==4,"Show history must display every physical entry");
    controls::SelectRecord(table,0);Check(!IsWindowEnabled(state->edit)&&!IsWindowEnabled(state->git_apply),"Historical entries must remain read-only and cannot apply");SendMessageW(page,WM_COMMAND,kFolderShowHistory,0);
    Check(Rows(Read(path)).back().contains("device_id")&&!Rows(Read(path)).back().contains("git_scope"),"Presentation fields must never persist");
    auto extra=repo;extra["id"]="additional-helper";
    Check(state->writer(contract,nullptr,extra).empty()&&Rows(Read(path)).back()["id"]=="additional-helper","Git table writer must allow another helper ID in the same file");
    DestroyWindow(app);Pump();std::cout<<"git UI checks passed: "<<checks<<"\n";
}
// local 参数选择真实本地 Node 或注入观察；两种都要求临时 JSONL。pending 不亮运行托盘，运行命令不得改配置修订。
void ProxyUiTests(const std::filesystem::path& root,bool local=false){
    const auto source=root/"source",workspace=root/"workspace";
    std::filesystem::copy(std::filesystem::path(CRED_TEST_FIXTURE_DIR),source,std::filesystem::copy_options::recursive);
    std::string code;Check(PrepareWorkspaceFiles(source,workspace,cred::executable_directory(),code),"Proxy UI fixture must use production generator");
    const auto config=workspace/"credential_proxy"/"proxy-demo-bind-hermes-host-1.jsonl";
    auto original=cred::load_gateway_config(config);Check(original.ok,"Generated proxy must be readable");
    Check(original.value["listen"]=="127.0.0.1:4011"&&original.value["auto_start"]==false,"New proxy must default to loopback 4011 with startup disabled");
    if(local){wchar_t port[16]{};Check(GetEnvironmentVariableW(L"CRED_TEST_PROXY_PORT",port,16)!=0,"Local UI test requires an isolated free port");auto value=original.value;value["listen"]="127.0.0.1:"+cred::wide_to_utf8(port);Write(config,value.dump()+"\n");original=cred::load_gateway_config(config);std::cout<<"Local UI config: "<<config.u8string()<<std::endl;}
    auto second=original.value;second["id"]="review-second";second["name"]="Review second proxy";second["listen"]="127.0.0.1:4011";
    const auto second_file=config.parent_path()/"proxy-review-second.jsonl";Write(second_file,second.dump()+"\n");
    const auto before=Read(config),second_before=Read(second_file);
    WorkspaceOptions options;options.workspace_root=workspace;options.credential_directory=source;options.permissions_directory=workspace/"permissions_management";options.user_config_path=root/"preferences.jsonl";
    const auto app=CreateAppWindow(GetModuleHandleW(nullptr),cred::AppContext{},options);Check(app!=nullptr,"Proxy UI must create shared application shell");
    const auto session=reinterpret_cast<WorkspaceSession*>(GetPropW(app,L"CredWorkspaceSession"));
    auto& runtime=*reinterpret_cast<ProxyRuntime*>(GetPropW(app,L"CredProxyRuntime"));
    reinterpret_cast<AiAccessTray*>(GetPropW(app,L"CredProxyTray"))->test_shell=[](DWORD,auto*){return true;};
    std::atomic<int> operations{0};std::atomic<bool> running{false};
    if(!local)runtime.test_adapter=[&](const auto& path,const auto& operation){++operations;if(operation=="Start")running=true;if(operation=="Stop")running=false;return ProxyObservation{true,running,true,running?"running":"stopped"};};
    SendMessageW(app,WM_COMMAND,IDM_GATEWAY,0);const auto page=session->pages[1];
    const auto device=cred::grant_partition(config.parent_path(),"Host-1").filename().u8string();
    Check(FolderCollections(page).size()==5&&FolderCollectionLabel(page,device)==L"Host-1.jsonl","Proxy sidebar must group explicit route devices and retain empty registered devices");
    const auto table=GetDlgItem(page,kFolderTable);
    SelectFolderCollection(page,cred::grant_partition(config.parent_path(),"CloudServer-1").filename().u8string());
    Check(Header_GetItemCount(ListView_GetHeader(table))==11&&ListView_GetItemCount(table)==0,"Empty proxy device must retain configured columns and lifecycle options");
    SelectFolderCollection(page,device);
    Check(ListView_GetItemCount(table)==2&&operations==0,"Two proxies on one device must share a table without automatic runtime commands");
    auto* state=reinterpret_cast<folder::FolderViewState*>(GetWindowLongPtrW(page,GWLP_USERDATA));
    Check(state->adapter.project&&state->adapter.present&&state->adapter.runtime&&state->adapter.edit&&state->adapter.source==source,"Proxy projection, runtime presentation and edit workflow must be explicitly injected");
    const auto already_projected=state->load;SetFolderWorkspace(page,"credential_proxy",state->adapter);
    Check(cred::same_folder_snapshot(already_projected,state->load),"Reapplying the same feature must not project an already grouped snapshot twice");
    const auto selected=CurrentFolderRow(page);Check(selected&&selected->file==config.filename().u8string(),"Grouped row must retain actual config identity");
    ShowWindow(app,SW_SHOW);UpdateWindow(app);Pump();
    const auto field_index=[&](const char* key){const auto found=std::find(state->detail_fields.begin(),state->detail_fields.end(),key);Check(found!=state->detail_fields.end(),"Proxy detail field must exist");return static_cast<size_t>(found-state->detail_fields.begin());};
    const auto listen_index=field_index("listen");
    Check(controls::ReadText(state->edits[field_index("auto_start")])==locale::Text(L"ui.no"),"Proxy startup must display No in shared details");
    Check(IsWindowEnabled(state->copy_buttons[listen_index]),"Configured listen address must be copyable");
    SendMessageW(state->copy_buttons[listen_index],BM_CLICK,0,0);
    bool clipboard_open=false;for(int attempt=0;attempt<20&&!clipboard_open;++attempt){clipboard_open=OpenClipboard(app)!=FALSE;if(!clipboard_open)Sleep(10);}Check(clipboard_open,"Copied proxy address must open");
    const auto copied=static_cast<const wchar_t*>(GlobalLock(GetClipboardData(CF_UNICODETEXT)));
    const bool matches=copied&&std::wstring(copied)==cred::utf8_to_wide(original.value["listen"].get<std::string>());if(copied)GlobalUnlock(GetClipboardData(CF_UNICODETEXT));CloseClipboard();
    Check(matches,"Actual detail Copy button must put listen address on clipboard");
    Check(cred::field_raw(selected->obj,"use_identity").find("demo-ai-hermes")!=std::string::npos&&cred::field_raw(selected->obj,"bound_credentials").find("demo-cred-ai")!=std::string::npos,"Proxy relation labels must retain the referenced stable IDs");
    Check(cred::is_secret_field(folder::ActiveFile(state)->contract,"routes")&&cred::field_raw(selected->obj,"runtime_status")==cred::wide_to_utf8(locale::Text(L"ui.proxy_not_observed")),"Routes must remain masked and unobserved runtime must not claim stopped");
    RECT bounds{};GetWindowRect(state->proxy_start,&bounds);const POINT center{(bounds.left+bounds.right)/2,(bounds.top+bounds.bottom)/2};
    Check(WindowFromPoint(center)==state->proxy_start,"Mouse hit must reach the visible proxy capsule");
    SendMessageW(state->proxy_start,BM_CLICK,0,0);
    SendMessageW(app,WM_TIMER,92,0);
    Check(!reinterpret_cast<AiAccessTray*>(GetPropW(app,L"CredProxyTray"))->Enabled(),"Pending start must not display a running proxy key");
    const auto wait_runtime=[&](bool expected){const auto deadline=GetTickCount64()+30000;while(GetTickCount64()<deadline){runtime.Tick();const auto item=runtime.Find(config);if(item&&item->known&&item->running==expected&&!runtime.Busy())return;Pump();Sleep(20);}std::cerr<<"Proxy code: "<<runtime.last_code<<", notice: "<<runtime.notice<<std::endl;Check(false,"Proxy UI runtime operation timed out");};
    wait_runtime(true);
    SendMessageW(app,WM_TIMER,92,0);
    Check(reinterpret_cast<AiAccessTray*>(GetPropW(app,L"CredProxyTray"))->Enabled(),"Confirmed proxy start must display the key tray icon");
    WaitUi([&]{return !state->reload.Busy();},"Proxy initial quiet read timed out");
    SendMessageW(page,kFolderReloadMessage,1,0);WaitUi([&]{return !state->reload.Busy();},"Proxy running projection timed out");
    Check(cred::field_raw(CurrentFolderRow(page)->obj,"runtime_status")==cred::wide_to_utf8(locale::Text(L"ui.proxy_running")),"Selected proxy start must update actual runtime projection");
    Check(GetPropW(state->proxy_start,L"CredToggleOn"),"Main table capsule must display the actual running state");
    proxy_editor_scenario=0;SetTimer(nullptr,0,20,InspectProxyGuide);SendMessageW(page,WM_COMMAND,kFolderAdd,0);
    Check(IsWindowEnabled(app)&&Read(config)==before&&Read(second_file)==second_before,"Cancelling New from the unified proxy table must restore the same primary and preserve configs");
    record_parent=page;embedded_record_checked=false;SetTimer(nullptr,0,20,InspectEmbeddedRecord);SendMessageW(page,WM_COMMAND,kFolderEdit,0);
    Check(embedded_record_checked&&Read(config)==before,"Projected proxy edit must open original shared editor and cancellation must preserve bytes");
    ShowWindow(app,SW_SHOW);UpdateWindow(app);Pump();
    wchar_t capture[32768]{};if(GetEnvironmentVariableW(L"CRED_UI_PREVIEW_DIR",capture,32768)){std::filesystem::create_directories(capture);Preview(app,std::filesystem::path(capture)/L"proxy-device.bmp");}
    if(!local){
        const auto physical=cred::load_folder(config.parent_path());
        const auto* file=cred::find_folder_file(physical,config.filename().u8string());
        Check(file&&!file->current_rows.empty(),"Proxy writer test must load the physical record");
        Check(state->writer(file->contract,nullptr,second)=="one_proxy_per_file"&&Read(config)==before&&!runtime.Find(config)->pending_restart,"A rejected second proxy must leave disk and running state unchanged");
        auto renamed=original.value;renamed["name"]="Pending restart fixture";
        Check(state->writer(file->contract,&file->current_rows.front(),renamed).empty()&&runtime.Find(config)->pending_restart,"Saving a running proxy must mark its existing instance for manual restart");
        original=cred::load_gateway_config(config);
        Check(original.ok&&!state->writer(file->contract,&file->current_rows.front(),renamed).empty()&&Read(config)==original.snapshot,"A stale proxy draft must preserve the saved revision");
        SendMessageW(page,kFolderReloadMessage,1,0);WaitUi([&]{return !state->reload.Busy();},"Saved proxy refresh timed out");
    }
    SendMessageW(state->proxy_start,BM_CLICK,0,0);wait_runtime(false);
    SendMessageW(app,WM_TIMER,92,0);
    Check(!reinterpret_cast<AiAccessTray*>(GetPropW(app,L"CredProxyTray"))->Enabled(),"Confirmed stop must remove the proxy key tray icon");
    Check(runtime.Find(config)&&!runtime.Find(config)->running&&!runtime.Find(second_file),"Stopping must affect held selected config only");
    Check(Read(config)==original.snapshot&&Read(second_file)==second_before,"Runtime commands and projection must preserve configuration revisions");
    auto changed=original.value;changed["name"]="Edited proxy";std::filesystem::path backup;
    Check(cred::save_gateway_config(config,original,changed,backup,code),"Shared proxy writer must append configuration changes");
    SendMessageW(page,kFolderReloadMessage,1,0);WaitUi([&]{return !state->reload.Busy();},"Changed proxy refresh timed out");
    Check(cred::field_raw(CurrentFolderRow(page)->obj,"proxy_name")=="Edited proxy","Quiet polling must apply changed JSONL while preserving physical identity");
    const auto confirm=SetWindowsHookExW(WH_CBT,ConfirmConfigDelete,nullptr,GetCurrentThreadId());
    SendMessageW(page,WM_COMMAND,kFolderDelete,0);UnhookWindowsHookEx(confirm);
    WaitUi([&]{return !state->reload.Busy();},"Grouped proxy deletion refresh timed out");
    Check(Rows(Read(config)).back()["op"]=="delete"&&!Rows(Read(config)).back().contains("proxy_name"),"Grouped deletion must append only original schema fields to real config");
    SendMessageW(page,WM_COMMAND,kFolderRestore,0);WaitUi([&]{return !state->reload.Busy();},"Grouped proxy restore refresh timed out");
    Check(Rows(Read(config)).back()["op"]=="restore"&&Read(second_file)==second_before,"Grouped restoration must target selected real config without touching its neighbour");
    DestroyWindow(app);Pump();std::cout<<"proxy UI checks passed: "<<checks<<"\n";
}
bool git_tool_checked=false,permission_tool_checked=false;
void CALLBACK InspectGitOptions(HWND,UINT,UINT_PTR timer,DWORD){
    const auto editor=FindTestWindow(L"CredLedgerCredGitHelper",nullptr);if(!editor||!IsWindowVisible(editor))return;KillTimer(nullptr,timer);
    const auto root=GetAncestor(GetWindow(editor,GW_OWNER),GA_ROOT);Check(!IsWindowEnabled(root)&&GetAncestor(editor,GA_ROOT)==editor,"Git operations must use a secondary modal root");
    const auto details=controls::ReadText(GetDlgItem(editor,14114));
    const bool selected=details.find(tool_source.wstring())!=std::wstring::npos&&details.find(L"synthetic-git")!=std::wstring::npos&&!GetDlgItem(editor,14111);
    if(!selected){
        std::cerr<<"Git tool diagnostic: expected="<<tool_source.u8string()<<"; details="<<cred::wide_to_utf8(details)
            <<"; preview="<<cred::wide_to_utf8(controls::ReadText(GetDlgItem(editor,14106)))<<"; duplicate_form="<<(GetDlgItem(editor,14111)!=nullptr)<<"\n";
        const auto app=FindTestWindow(L"CredLedgerCredentialApp");
        const auto* session=app?reinterpret_cast<WorkspaceSession*>(GetPropW(app,L"CredWorkspaceSession")):nullptr;
        if(session){
            const auto view=session->pages[1];const auto row=CurrentFolderRow(view);
            std::cerr<<"Git selection: session_folder="<<session->folder.u8string()<<"; view_folder="<<CurrentCredentialFolder(view).u8string();
            if(row){
                const auto id=cred::field_raw(row->obj,"id");cred::GitHelperOptions options;nlohmann::json parsed;std::string code;
                const auto actual=session->folder/row->file;
                std::cerr<<"; file="<<row->file<<"; id="<<id<<"; rev="<<row->rev<<"; direct_load="<<cred::load_git_helper_config(actual,id,options,parsed,code)<<"; code="<<code;
            }
            std::cerr<<"\n";
        }
    }
    Check(selected,"Git tool must consume the selected saved configuration and expose no duplicate form");
    git_tool_checked=true;SendMessageW(editor,WM_COMMAND,14110,0);
}
void CALLBACK InspectPermissionOptions(HWND,UINT,UINT_PTR timer,DWORD){
    const auto editor=FindTestWindow(L"CredLedgerPermissionDialog",nullptr);if(!editor||!IsWindowVisible(editor))return;KillTimer(nullptr,timer);const auto root=GetAncestor(GetWindow(editor,GW_OWNER),GA_ROOT);
    Check(GetAncestor(editor,GA_ROOT)==editor&&!IsWindowEnabled(root),"Permission operations must retain one secondary root");Check(PermissionDialogFolder(editor)==tool_source,"Permission tool must retain its explicit credential source");
    SendMessageW(editor,WM_HELP,0,0);const auto concepts=GetDlgItem(editor,13022);const auto complete=controls::ReadText(concepts);Check(complete.find(L"Resource:")!=std::wstring::npos&&complete.find(L"Model:")!=std::wstring::npos,"Concept help must retain complete bilingual text");
    permission_tool_checked=true;SendMessageW(editor,WM_COMMAND,13016,0);
}
// 各功能共享主表/详情但保持各自来源与选中对象；导航、DPI、预览不得引发服务操作，矩阵只在非 pipelines 路径执行。
void WorkspaceTests(const std::filesystem::path& root,bool pipelines=false){
    const auto folder=SyntheticWorkspaceFolder();WorkspaceOptions options;options.user_config_path=root/L"ui"/L"user_config.jsonl";int chooses=0;bool cancel=true;
    options.workspace_root=root/L"workspaces";std::filesystem::create_directories(options.workspace_root);
    for(const auto* id:{"permissions_management","credential_proxy","git_assistant"})std::filesystem::copy(WorkspaceTemplateFolder(id),options.workspace_root/id,std::filesystem::copy_options::recursive);
    Write(cred::grant_partition(options.workspace_root/"permissions_management","synthetic-empty"),"");
    options.choose_folder=[&](HWND,std::filesystem::path& selected){++chooses;if(cancel)return false;selected=folder;return true;};
    const auto app=CreateAppWindow(GetModuleHandleW(nullptr),cred::AppContext{},options);Check(app!=nullptr,"Synthetic workspace must create");ShowWindow(app,SW_SHOW);KillTimer(app,92);Pump();
    Check(!GetDlgItem(app,15804),"Workspace must not create a duplicate white feature title");
    auto* session=reinterpret_cast<WorkspaceSession*>(GetPropW(app,L"CredWorkspaceSession"));auto& runtime=*reinterpret_cast<ProxyRuntime*>(GetPropW(app,L"CredProxyRuntime"));int operations=0;runtime.test_adapter=[&](const auto&,const auto&){++operations;return ProxyObservation{true,false,true,"stopped"};};
    SendMessageW(app,WM_COMMAND,IDM_OPEN_CRED_FOLDER,0);Check(session->active==0&&session->history.empty()&&session->folder.empty(),"Cancelled credential folder selection must preserve page and history");
    SendMessageW(app,WM_COMMAND,kWorkspaceSettings,0);const auto settings=session->pages[5];Check(settings&&!std::filesystem::exists(options.user_config_path),"Settings must work without a folder and startup writes");
    Check(ListView_GetItemCount(GetDlgItem(settings,15908))==2&&!GetDlgItem(settings,15901),"Primary preferences must display records without inline edit controls");
    SetTimer(nullptr,0,20,InspectPreference);SendMessageW(settings,WM_COMMAND,15903,0);
    preference_kind=1;ListView_SetItemState(GetDlgItem(settings,15908),1,LVIS_SELECTED|LVIS_FOCUSED,LVIS_SELECTED|LVIS_FOCUSED);SetTimer(nullptr,0,20,InspectPreference);SendMessageW(settings,WM_COMMAND,15903,0);
    Check(LoadUserConfig(options.user_config_path).value.navigation_width==300&&!session->preferences.value.show_concepts,"Settings controls must save both real preferences");
    preference_path=options.user_config_path;preference_kind=0;ListView_SetItemState(GetDlgItem(settings,15908),0,LVIS_SELECTED|LVIS_FOCUSED,LVIS_SELECTED|LVIS_FOCUSED);
    for(preference_scenario=1;preference_scenario<=4;++preference_scenario){const auto saved=Read(preference_path);SetTimer(nullptr,0,20,InspectPreference);SendMessageW(settings,WM_COMMAND,15903,0);if(preference_scenario==3)Write(preference_path,saved);}
    preference_scenario=0;
    // 固定足够宽的视口后验证 300 偏好；列表扣除左右各 12，避免初始桌面宽度触发上限。
    MoveWindow(app,0,0,theme::Px(1200),theme::Px(900),TRUE);Pump();
    RECT navigation{};GetWindowRect(GetDlgItem(app,15806),&navigation);Check(navigation.right-navigation.left==theme::Px(276),"Navigation width preference must affect the common shell");
    const auto before_defaults=chooses;
    for(const int command:{static_cast<int>(IDM_PERMISSIONS),static_cast<int>(IDM_GATEWAY),static_cast<int>(IDM_GIT_HELPER)}){
        SendMessageW(app,WM_COMMAND,command,0);
        Check(session->folder==options.workspace_root/FeatureForPage(session->feature).id&&!FolderCollections(session->pages[1]).empty(),"Default features must load their real JSONL without a credential source");
        Check(!IsWindowVisible(GetDlgItem(app,15807))&&!IsWindowVisible(GetDlgItem(app,kWorkspaceChooseFolder)),"Default features must not show credential path navigation");
        RECT bounds{};GetWindowRect(session->pages[session->active],&bounds);MapWindowPoints(HWND_DESKTOP,app,reinterpret_cast<POINT*>(&bounds),2);
        Check(bounds.top==0,"Default feature content must reclaim the removed title area");
    }
    Check(chooses==before_defaults&&session->folders[1].empty()&&!session->pages[2]&&!session->pages[3]&&!session->pages[4],"Default navigation must use one primary page without inventing a credential source");
    cancel=false;SendMessageW(app,WM_COMMAND,IDM_OPEN_CRED_FOLDER,0);Check(session->active==1&&session->folder==folder,"Credentials must use the explicitly chosen folder");
    // 源目录选择会更新会话中的运行目录；后续夹具和预期均跟随新绑定，不保留启动参数快照。
    Check(!session->options.workspace_root.empty()&&session->folders[2]==session->options.workspace_root/"git_assistant", "Selected credentials must bind Git to the session workspace root");
    options.workspace_root=session->options.workspace_root;
    Check(IsWindowVisible(GetDlgItem(app,15807))&&IsWindowVisible(GetDlgItem(app,kWorkspaceChooseFolder)),"Only credentials must display path navigation");
    {RECT bounds{};GetWindowRect(session->pages[1],&bounds);MapWindowPoints(HWND_DESKTOP,app,reinterpret_cast<POINT*>(&bounds),2);Check(bounds.top==theme::Px(60),"Credentials must reserve only the path toolbar");}
    const auto chosen=chooses;for(const int command:{static_cast<int>(kWorkspaceFolder),static_cast<int>(IDM_PERMISSIONS),static_cast<int>(IDM_GATEWAY),static_cast<int>(IDM_GIT_HELPER)}){SendMessageW(app,WM_COMMAND,command,0);Check(IsWindowVisible(session->pages[session->active])&&IsWindowVisible(GetDlgItem(app,15806)),"All four entries must reuse one left/right workspace");}
    Check(chooses==chosen&&operations==0&&!runtime.RetainHost(),"Only credential management selects a folder without executing operations");
    const auto feature_choices=chooses;
    for(const int command:{static_cast<int>(IDM_OPEN_CRED_FOLDER),static_cast<int>(IDM_PERMISSIONS),static_cast<int>(IDM_GATEWAY),static_cast<int>(IDM_GIT_HELPER)}){
        SendMessageW(app,WM_COMMAND,command,0);const auto feature=session->feature;const auto files=FolderCollections(session->pages[1]);
        const auto navigation=GetDlgItem(app,15806);SendMessageW(navigation,LB_SETCURSEL,0,0);SendMessageW(app,WM_COMMAND,MAKEWPARAM(15806,LBN_SELCHANGE),reinterpret_cast<LPARAM>(navigation));
        Check(session->active==1&&session->feature==feature&&session->collections&&CurrentFolderCollection(session->pages[1]).empty(),"Every core overview must retain its feature and reuse the shared statistics view");
        Check(ListView_GetItemCount(GetDlgItem(session->pages[1],kFolderOverview))==static_cast<int>(files.size()),"Overview must reflect the loaded feature folder");
        Check(session->active==1&&!session->pages[2]&&!session->pages[3]&&!session->pages[4],"All core features must use the one shared primary renderer");
        wchar_t capture_directory[32768]{};const bool capture=GetEnvironmentVariableW(L"CRED_UI_PREVIEW_DIR",capture_directory,32768)!=0;
        if(capture)Preview(app,std::filesystem::path(capture_directory)/(L"shared-overview-f"+std::to_wstring(feature)+L".bmp"));
        SendMessageW(navigation,LB_SETCURSEL,1,0);SendMessageW(app,WM_COMMAND,MAKEWPARAM(15806,LBN_SELCHANGE),reinterpret_cast<LPARAM>(navigation));
        Check(session->feature==feature&&CurrentFolderCollection(session->pages[1])==files.front(),"JSONL selection must retain feature identity and use the stable filename");
        if(feature==2||feature==3){Check(IsWindowVisible(GetDlgItem(session->pages[1],kFolderAdd))&&IsWindowVisible(GetDlgItem(session->pages[1],kFolderEdit)),"Actual Proxy and Git configurations must expose shared record editing");}
        Check((feature>=2||ListView_GetItemCount(GetDlgItem(session->pages[1],kFolderTable))>0)&&GetDlgItem(session->pages[1],kDetailHostBase),"Each core feature must share record/detail rendering, including empty device partitions");
        if(feature==3)Check(Header_GetItemCount(ListView_GetHeader(GetDlgItem(session->pages[1],kFolderTable)))==11,"An empty proxy device must retain its configured table columns, including startup and exit policy");
        if(feature==4)Check(IsWindowVisible(GetDlgItem(session->pages[1],kFolderTool))&&IsWindowVisible(GetDlgItem(session->pages[1],kFolderAdd))&&IsWindowVisible(GetDlgItem(session->pages[1],kFolderEdit)),"Permission partitions must expose secondary authorization actions on shared toolbar");
        if(capture)Preview(app,std::filesystem::path(capture_directory)/(L"shared-table-f"+std::to_wstring(feature)+L".bmp"));
        {const auto button=GetDlgItem(app,IDM_GIT_HELPER);const auto dc=GetDC(button);const auto memory=CreateCompatibleDC(dc);const auto bitmap=CreateCompatibleBitmap(dc,8,8);const auto old=SelectObject(memory,bitmap);
        SendMessageW(button,WM_ERASEBKGND,reinterpret_cast<WPARAM>(memory),0);const auto background=GetPixel(memory,2,2);SelectObject(memory,old);DeleteObject(bitmap);DeleteDC(memory);ReleaseDC(button,dc);
        Check(background==theme::Sidebar,"Sidebar buttons must erase dark before their owner-drawn content");}
        SendMessageW(app,WM_COMMAND,kWorkspaceBack,0);Check(session->feature==feature&&CurrentFolderCollection(session->pages[1]).empty(),"Back must restore the overview of the same feature");
        SendMessageW(app,WM_COMMAND,kWorkspaceBack,0);
    }
    Check(chooses==feature_choices,"Returning to a core feature must reuse its own associated folder");
    SendMessageW(app,WM_COMMAND,IDM_GIT_HELPER,0);
    Check(session->active==1&&session->feature==2&&!FindWindowExW(app,nullptr,L"CredLedgerCredGitHelper",nullptr),"Git must browse actual JSONL in the shared primary UI");
    // 选择凭证源后 ApplyGuide 可重绑定运行目录；夹具必须写入当前会话来源，不能沿用启动参数副本。
    const auto git_folder=session->folders[2];
    {const auto target=git_folder/"helpers.jsonl";Write(target,"{\"v\":3,\"id\":\"synthetic-git\",\"rev\":1,\"op\":\"create\",\"updated_ts\":\"2026-11-20T00:00:00Z\",\"name\":\"Synthetic\",\"repo\":\"D:/synthetic\",\"folder\":\"D:/synthetic\",\"key\":\"synthetic-key\",\"url\":\"https://example.invalid\",\"global\":false}\n");SendMessageW(session->pages[1],kFolderReloadMessage,0,0);auto* state=reinterpret_cast<folder::FolderViewState*>(GetWindowLongPtrW(session->pages[1],GWLP_USERDATA));WaitUi([&]{return !state->reload.Busy();},"Git navigation fixture reload timed out");}
    SelectFolderCollection(session->pages[1],cred::grant_partition(git_folder,"").filename().u8string());controls::SelectRecord(GetDlgItem(session->pages[1],kFolderTable),0);
    tool_source=git_folder/"helpers.jsonl";SetTimer(nullptr,0,20,InspectGitOptions);SendMessageW(session->pages[1],WM_COMMAND,kFolderTool,0);Pump();Check(git_tool_checked&&IsWindowEnabled(app),"Shared toolbar must open saved Git operations and return without applying changes");
    tool_source=folder;
    SendMessageW(app,WM_COMMAND,IDM_PERMISSIONS,0);SetTimer(nullptr,0,20,InspectPermissionOptions);SendMessageW(session->pages[1],WM_COMMAND,kFolderTool,0);Pump();Check(permission_tool_checked&&IsWindowEnabled(app),"Shared toolbar must open permission operations and return to the same page");
    {const auto page=session->pages[1];SelectFolderCollection(page,FolderCollections(page).front());ListView_SetItemState(GetDlgItem(page,kFolderTable),0,LVIS_SELECTED|LVIS_FOCUSED,LVIS_SELECTED|LVIS_FOCUSED);}
    wchar_t directory[32768]{};const bool previews=GetEnvironmentVariableW(L"CRED_UI_PREVIEW_DIR",directory,32768)!=0;if(previews)std::filesystem::create_directories(directory);
    if(!pipelines)for(int dpi:{96,144,240})for(int width:{520,1440}){
        RECT viewport{0,0,MulDiv(width,dpi,96),MulDiv(900,dpi,96)};SendMessageW(app,WM_DPICHANGED,MAKELONG(dpi,dpi),reinterpret_cast<LPARAM>(&viewport));
        for(int feature:{1,2,3,4,5}){const int commands[]={0,kWorkspaceFolder,IDM_GIT_HELPER,IDM_GATEWAY,IDM_PERMISSIONS,kWorkspaceSettings};SendMessageW(app,WM_COMMAND,commands[feature],0);const auto page=session->pages[session->active];Check(IsWindowVisible(page),"Every feature must remain reachable across DPI/width changes");
            if(feature<=4)SelectFolderCollection(page,FolderCollections(page).front());
            {theme::DpiScope page_dpi(page);const auto list=feature<=4?GetDlgItem(page,kFolderTable):static_cast<HWND>(GetPropW(page,L"CredPrimaryList"));const auto details=feature<=4?GetDlgItem(page,kDetailHostBase):static_cast<HWND>(GetPropW(page,L"CredPrimaryDetails"));Check(list&&details,"Every primary feature must use a list and read-only details");RECT lr{},dr{},area{};GetWindowRect(list,&lr);GetWindowRect(details,&dr);GetClientRect(page,&area);const bool beside=theme::Logical(area.right)-(feature<=4?28:24)-24>=860;if(!(beside?dr.left>lr.right:dr.top>lr.bottom))std::cerr<<"geometry feature="<<feature<<" dpi="<<dpi<<" width="<<width<<" area="<<area.right<<" beside="<<beside<<" list="<<lr.left<<","<<lr.top<<","<<lr.right<<","<<lr.bottom<<" details="<<dr.left<<","<<dr.top<<","<<dr.right<<","<<dr.bottom<<"\n";Check(beside?dr.left>lr.right:dr.top>lr.bottom,"Primary list/details must follow actual responsive geometry");}
            const auto focus=GetNextDlgTabItem(page,nullptr,FALSE);if(focus){SetFocus(focus);Check(GetFocus()==focus,"Page controls must remain keyboard focusable");}
            if(previews){const auto filename=L"workspace-p"+std::to_wstring(feature)+L"-dpi"+std::to_wstring(dpi)+L"-w"+std::to_wstring(width)+L".bmp";Preview(app,std::filesystem::path(directory)/filename);}
        }
    }
    const auto second=root/L"folder-b";std::filesystem::copy(folder,second,std::filesystem::copy_options::recursive);
    const auto previous_folder=session->folder;
    WorkspacePermissionRequest request{second,{}};tool_source=second;SetTimer(nullptr,0,20,InspectPermissionOptions);SendMessageW(app,kWorkspacePermissions,0,reinterpret_cast<LPARAM>(&request));
    Check(permission_tool_checked&&session->folders[4]==options.workspace_root/"permissions_management"&&session->folders[1]==folder,"Explicit permission operations must not replace feature folders or credential sources");
    Check(session->folder==previous_folder&&CurrentCredentialFolder(session->pages[1])==previous_folder,"Closing an explicit permission tool must preserve the current browsing identity");
    SendMessageW(app,WM_COMMAND,kWorkspaceFolder,0);record_parent=session->pages[1];
    SelectFolderCollection(record_parent,FolderCollections(record_parent).front());
    const auto table=GetDlgItem(record_parent,kFolderTable);ListView_SetItemState(table,0,LVIS_SELECTED|LVIS_FOCUSED,LVIS_SELECTED|LVIS_FOCUSED);
    const auto original_bytes=Read(folder/L"credentials.jsonl");SetTimer(nullptr,0,20,InspectEmbeddedRecord);SendMessageW(record_parent,WM_COMMAND,kFolderEdit,0);
    Check(embedded_record_checked&&Read(folder/L"credentials.jsonl")==original_bytes,"Cancelling a secondary record editor must preserve the JSONL bytes");
    Check(operations==0,"DPI, preview and navigation must not execute service operations");
    DestroyWindow(app);Pump();
}
}
int RunWorkspaceRepaintProbe(bool strict);
int RunFolderScrollProbe();
int RunWindowPresentationProbe();
// 先初始化 STA COM/DPI，再按专题参数只运行相应组；root 为合成独占路径，失败可能保留证据目录，不能声称所有提前返回都完整清理。
int main(int argc,char** argv){
    std::cout.setf(std::ios::unitbuf);
    const auto com=CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED);cred::ui::theme::EnablePerMonitorDpi();
    if(argc>1&&std::string(argv[1])=="--r8-repaint-probe")return RunWorkspaceRepaintProbe(false);
    if(argc>1&&std::string(argv[1])=="--folder-scroll")return RunFolderScrollProbe();
    if(argc>1&&std::string(argv[1])=="--window-presentation")return RunWindowPresentationProbe();
    const auto root=std::filesystem::temp_directory_path()/(L"cred-r67-contract-"+std::to_wstring(GetCurrentProcessId())+L"-"+std::to_wstring(GetTickCount64()));std::filesystem::create_directories(root);
    if(argc>1&&std::string(argv[1])=="--ai-workspace-module"){
        try{
            const auto owner=CreateWindowExW(0,L"STATIC",L"Synthetic AI Workspace",WS_OVERLAPPEDWINDOW,0,0,1200,800,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
            Check(owner!=nullptr,"AI Workspace test must create a synthetic owner");ShowWindow(owner,SW_SHOWNOACTIVATE);
            WorkspaceModuleTests(owner,root,root/"creds");DestroyWindow(owner);Pump();
            std::cout<<"AI Workspace module checks passed: "<<checks<<"\n";if(SUCCEEDED(com))CoUninitialize();return 0;
        }catch(const std::exception& error){std::cerr<<"AI Workspace module test failure: "<<error.what()<<"\n";if(SUCCEEDED(com))CoUninitialize();return 1;}
    }
    if(argc>1&&std::string(argv[1])=="--development"){
        const auto folder=root/"credentials";std::filesystem::create_directories(folder);
        const auto owner=CreateWindowExW(0,L"STATIC",L"Synthetic workspace owner",WS_OVERLAPPEDWINDOW,0,0,1100,760,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
        Check(owner!=nullptr,"Development test must create a synthetic owner");ShowWindow(owner,SW_SHOWNOACTIVATE);
        DevelopmentTests(owner,root,folder);DestroyWindow(owner);Pump();
        std::cout<<"Development session UI checks passed: "<<checks<<"\n";if(SUCCEEDED(com))CoUninitialize();return 0;
    }
    if(argc>1&&std::string(argv[1])=="--onboarding-only"){SingleGuideTests(root/"onboarding");return 0;}
    if(argc>1&&std::string(argv[1])=="--guide-rollback"){GuideRollbackTests(root/"guide-rollback");if(SUCCEEDED(com))CoUninitialize();return 0;}
    if(argc>1&&std::string(argv[1])=="--homepage"){HomepageTests(root);Check(RunHomepageResizeProbe()==0,"Half-screen height resize and scrolling must leave no stale pixels");if(SUCCEEDED(com))CoUninitialize();return 0;}
    if(argc>1&&std::string(argv[1])=="--initialization-guide"){
        try{SingleGuideTests(root);if(SUCCEEDED(com))CoUninitialize();return 0;}
        catch(const std::exception& error){std::cerr<<"initialization guide failure: "<<error.what()<<"\n";return 1;}
    }
    if(argc>1&&std::string(argv[1])=="--core-type-views"){
        try{CoreTypeViewsTests(root);if(SUCCEEDED(com))CoUninitialize();return 0;}
        catch(const std::exception& error){std::cerr<<"core type-view failure: "<<error.what()<<"\n";if(SUCCEEDED(com))CoUninitialize();return 1;}
    }
    if(argc>1&&std::string(argv[1])=="--generic-editor"){GenericEditorTests(root);if(SUCCEEDED(com))CoUninitialize();return 0;}
    if(argc>1&&std::string(argv[1])=="--layout-stability"){LayoutStabilityTests(root);if(SUCCEEDED(com))CoUninitialize();return 0;}
    if(argc>1&&std::string(argv[1])=="--account-fields"){
        try{AccountFieldsTests(root);if(SUCCEEDED(com))CoUninitialize();return 0;}
        catch(const std::exception& error){std::cerr<<"account field UI failure: "<<error.what()<<"\n";return 1;}
    }
    if(argc>1&&std::string(argv[1])=="--service-fields"){
        try{ServiceFieldsTests(root);if(SUCCEEDED(com))CoUninitialize();return 0;}
        catch(const std::exception& error){std::cerr<<"service field UI failure: "<<error.what()<<"\n";return 1;}
    }
    if(argc>1&&std::string(argv[1])=="--device-fields"){
        try{DeviceFieldsTests(root);if(SUCCEEDED(com))CoUninitialize();return 0;}
        catch(const std::exception& error){std::cerr<<"device relationship UI failure: "<<error.what()<<"\n";return 1;}
    }
    if(argc>1&&std::string(argv[1])=="--person-fields"){
        try{PersonFieldsTests(root);if(SUCCEEDED(com))CoUninitialize();return 0;}
        catch(const std::exception& error){std::cerr<<"person relationship UI failure: "<<error.what()<<"\n";return 1;}
    }
    if(argc>1&&std::string(argv[1])=="--ai-fields"){
        try{AiFieldsTests(root);if(SUCCEEDED(com))CoUninitialize();return 0;}
        catch(const std::exception& error){std::cerr<<"AI relationship UI failure: "<<error.what()<<"\n";return 1;}
    }
    if(argc>1&&std::string(argv[1])=="--shared-passwords"){
        try{SharedPasswordTests(root);if(SUCCEEDED(com))CoUninitialize();return 0;}
        catch(const std::exception& error){std::cerr<<"Shared password UI failure: "<<error.what()<<"\n";return 1;}
    }
    if(argc>1&&std::string(argv[1])=="--ssh-fields"){
        try{SshFieldsTests(root);if(SUCCEEDED(com))CoUninitialize();return 0;}
        catch(const std::exception& error){std::cerr<<"SSH field UI failure: "<<error.what()<<"\n";return 1;}
    }
    if(argc>1&&std::string(argv[1])=="--service-keys"){
        try{ServiceKeyTests(root);if(SUCCEEDED(com))CoUninitialize();return 0;}
        catch(const std::exception& error){std::cerr<<"Service key UI failure: "<<error.what()<<"\n";return 1;}
    }
    if(argc>1&&std::string(argv[1])=="--model-services"){
        try{ModelServiceTests(root);if(SUCCEEDED(com))CoUninitialize();return 0;}
        catch(const std::exception& error){std::cerr<<"Model/service UI failure: "<<error.what()<<"\n";return 1;}
    }
    if(argc>1&&std::string(argv[1])=="--permissions-ui"){
        try{PermissionsUiTests(root);if(SUCCEEDED(com))CoUninitialize();return 0;}
        catch(const std::exception& error){std::cerr<<"permissions UI failure: "<<error.what()<<"\n";return 1;}
    }
    if(argc>1&&std::string(argv[1])=="--guided-editor"){
        try{GuidedFieldTests();ProxyEditorTests(root);if(SUCCEEDED(com))CoUninitialize();return 0;}
        catch(const std::exception& error){std::cerr<<"guided editor failure: "<<error.what()<<"\n";return 1;}
    }
    if(argc>1&&(std::string(argv[1])=="--proxy-ui"||std::string(argv[1])=="--proxy-local-ui")){
        try{ProxyUiTests(root,std::string(argv[1])=="--proxy-local-ui");if(SUCCEEDED(com))CoUninitialize();return 0;}
        catch(const std::exception& error){std::cerr<<"proxy UI failure: "<<error.what()<<"\n";return 1;}
    }
    if(argc>1&&std::string(argv[1])=="--git-ui"){
        try{GitUiTests(root);if(SUCCEEDED(com))CoUninitialize();return 0;}
        catch(const std::exception& error){std::cerr<<"git UI failure: "<<error.what()<<"\n";return 1;}
    }
    if(argc>1&&std::string(argv[1])=="--workspace-seed"){
        try{WorkspaceSeedTests(root);if(SUCCEEDED(com))CoUninitialize();return 0;}
        catch(const std::exception& error){std::cerr<<"workspace initialization failure: "<<error.what()<<"\n";return 1;}
    }
    const bool pipelines=argc>1&&std::string(argv[1])=="--pipelines";
    try{ContractTests();RecordPresentationTests();PreferenceTests(root);WorkspaceTests(root,pipelines);if(!pipelines)Check(RunWorkspaceRepaintProbe(true)==0,"Normal message-driven repaint frames must match invalidated references");std::cout<<"workspace contract/preferences/UI checks passed: "<<checks<<"\n";if(SUCCEEDED(com))CoUninitialize();return 0;}
    catch(const std::exception& error){std::cerr<<"workspace contract failure after "<<checks<<" checks: "<<error.what()<<"\n";if(SUCCEEDED(com))CoUninitialize();return 1;}
}
