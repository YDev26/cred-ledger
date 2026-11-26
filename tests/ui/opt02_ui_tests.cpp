// OPT-02/04 的编辑器、工作区导航、代理状态/所有权/托盘与生命周期回归，优先通过 test_adapter 控制异步观察。
// 少数显式入口接受真实本地 Node 配置，必须与普通模拟场景区分；合成通过不证明真人托盘、登录启动或 provider 成功。
#include "WorkspaceTestHost.h"
#include <winsock2.h>
#include "pipeline/L5-Workspace/L5-AppWindow.h"
#include "pipeline/L2-Common/L2_3-AppCommands.h"
#include "pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h"
#include "pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.h"
#include "pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.h"
#include "pipeline/L2-Common/L2_3-WorkspaceUi.h"
#include "pipeline/L2-Common/L2_3-UiModal.h"
#include "pipeline/L2-Common/L2_3-UiLayers.h"
#include "pipeline/L2-Common/L2_3-UiControls.h"
#include "pipeline/L2-Common/L2_3-FolderDialogs.h"
#include "pipeline/L3_1-Credentials/L4_1_3-FolderCommands.h"
#include "pipeline/L3_1-Credentials/L4_1_3-FolderUi.h"
#include "pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.h"
#include "pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.h"
#include "pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.h"
#include "pipeline/L3_2-Permissions/L4_2_1-AiBindings.h"
#include "pipeline/L3_2-Permissions/L4_2_2-GrantWrite.h"
#include <oleacc.h>
#include <commctrl.h>
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L2-Common/L2_3-UiTheme.h"
#include "UiTestFind.h"
#include "ui_dpi_tests.h"
#include <atomic>
#include <future>
#include <fstream>
#include <iostream>
void TestOpt02Description(HWND app);
namespace {
int assertions=0;
void Check(bool value,const char* message){++assertions;if(!value){std::cerr<<"OPT-02: "<<message<<'\n';std::exit(1);}}
// 五秒单调截止并泵当前线程消息；Drain 在此反复 Tick 到非 Busy，仅用于测试观察异步收尾，不用于产品阻塞等待。
template<class Predicate> void Until(Predicate predicate){const auto deadline=GetTickCount64()+5000;while(!predicate()&&GetTickCount64()<deadline){MSG message{};while(PeekMessageW(&message,nullptr,0,0,PM_REMOVE)){if(message.message!=WM_QUIT){TranslateMessage(&message);DispatchMessageW(&message);}}Sleep(1);}Check(predicate(),"bounded synthetic wait timed out");}
void Drain(cred::ui::ProxyRuntime& runtime){Until([&]{runtime.Tick();return !runtime.Busy();});}
void PaintPreview(HWND window,HDC dc){
    const int saved=SaveDC(dc);RECT client{};GetClientRect(window,&client);IntersectClipRect(dc,0,0,client.right,client.bottom);
    const auto region=CreateRectRgn(0,0,0,0);if(GetWindowRgn(window,region)!=ERROR){RECT bounds{};GetRgnBox(region,&bounds);IntersectClipRect(dc,bounds.left,bounds.top,bounds.right,bounds.bottom);}DeleteObject(region);
    SendMessageW(window,WM_PRINT,reinterpret_cast<WPARAM>(dc),PRF_CLIENT|PRF_ERASEBKGND);
    // 离屏按实际 Z 顺序和裁剪区合成，避免 WM_PRINT 默认递归覆盖固定标题栏。
    std::vector<HWND> children;for(auto child=GetWindow(window,GW_CHILD);child;child=GetWindow(child,GW_HWNDNEXT))if(GetWindowLongPtrW(child,GWL_STYLE)&WS_VISIBLE)children.push_back(child);
    for(auto it=children.rbegin();it!=children.rend();++it){RECT bounds{};GetWindowRect(*it,&bounds);MapWindowPoints(HWND_DESKTOP,window,reinterpret_cast<POINT*>(&bounds),2);const int nested=SaveDC(dc);OffsetViewportOrgEx(dc,bounds.left,bounds.top,nullptr);PaintPreview(*it,dc);RestoreDC(dc,nested);}RestoreDC(dc,saved);
}
// 调试预览把窗口绘入测试位图，使用后恢复并释放 GDI 对象；它不是正常屏幕滚动残影的像素验收路径。
void Preview(HWND page,const std::filesystem::path& target){
    std::filesystem::create_directories(target.parent_path());
    SendMessageW(page,WM_SIZE,0,0);
    RECT area{};GetClientRect(page,&area);const int w=area.right,h=area.bottom;
    BITMAPINFO info{};info.bmiHeader={sizeof(BITMAPINFOHEADER),w,-h,1,32,BI_RGB};void* bytes=nullptr;
    HDC dc=CreateCompatibleDC(nullptr);auto bitmap=CreateDIBSection(dc,&info,DIB_RGB_COLORS,&bytes,nullptr,0);auto before=SelectObject(dc,bitmap);
    PaintPreview(page,dc);
    BITMAPFILEHEADER header{};header.bfType=0x4d42;header.bfOffBits=sizeof(header)+sizeof(BITMAPINFOHEADER);header.bfSize=header.bfOffBits+w*h*4;
    std::ofstream file(target,std::ios::binary);file.write(reinterpret_cast<char*>(&header),sizeof(header));file.write(reinterpret_cast<char*>(&info.bmiHeader),sizeof(BITMAPINFOHEADER));file.write(static_cast<char*>(bytes),w*h*4);
    SelectObject(dc,before);DeleteObject(bitmap);DeleteDC(dc);Check(file.good(),"synthetic preview write failed");
}
int draft_choice=IDCANCEL;
LRESULT CALLBACK DraftHook(int code,WPARAM wp,LPARAM lp){if(code==HCBT_ACTIVATE){wchar_t title[128]{};GetWindowTextW(reinterpret_cast<HWND>(wp),title,128);if(std::wstring(title)==cred::ui::locale::Text(L"ui.unsaved_draft")){SendMessageW(reinterpret_cast<HWND>(wp),WM_COMMAND,draft_choice,0);return 0;}}return CallNextHookEx(nullptr,code,wp,lp);}
bool nested_checked=false,editor_checked=false;
HWND nested_root=nullptr;
LRESULT CALLBACK StepProc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp){
    using namespace cred::ui;
    if(msg==WM_CREATE){controls::Create(hwnd,L"EDIT",L"step draft",101,WS_VISIBLE|WS_TABSTOP|WS_BORDER);controls::Button(hwnd,102,L"Cancel");return 0;}
    if(msg==WM_SIZE){theme::Move(GetDlgItem(hwnd,101),16,16,300,28);theme::Move(GetDlgItem(hwnd,102),16,72,100,28);return 0;}
    if(msg==WM_COMMAND&&LOWORD(wp)==IDCANCEL){DestroyWindow(hwnd);return 0;}
    return DefWindowProcW(hwnd,msg,wp,lp);
}
void CALLBACK CloseStep(HWND,UINT,UINT_PTR timer,DWORD){using namespace cred::ui;
    const auto step=ToolLayer::Current();if(!step||step==nested_root)return;KillTimer(nullptr,timer);
    std::cerr<<"OPT-02 editors: closing embedded step\n";
    Check(GetAncestor(step,GA_ROOT)==nested_root&&(GetWindowLongPtrW(step,GWL_STYLE)&WS_CHILD),"nested editing must remain within one top-level tool");
    Check(IsWindowEnabled(nested_root)&&!IsWindowVisible(GetDlgItem(nested_root,101)),"internal step must hide prior content without disabling its ancestor");
    SetWindowTextW(GetDlgItem(step,101),L"cancelled step draft");nested_checked=true;SendMessageW(step,WM_COMMAND,IDCANCEL,0);
}
void CALLBACK OpenStep(HWND,UINT,UINT_PTR timer,DWORD){using namespace cred::ui;
    nested_root=ToolLayer::Current();if(!nested_root)return;KillTimer(nullptr,timer);SetFocus(GetDlgItem(nested_root,102));
    std::cerr<<"OPT-02 editors: opening embedded step\n";
    SetTimer(nullptr,0,20,CloseStep);RunModal(nested_root, L"CredLedgerOpt02Step", StepProc, L"Internal step", nullptr, cred::ui::ModalOptions{{700, 500, 0, 0}, true, 0, 0, cred::ui::ModalDraftOwner::Host, 0, IDCANCEL});
    Check(nested_checked&&GetFocus()==GetDlgItem(nested_root,102)&&controls::ReadText(GetDlgItem(nested_root,101))==L"step draft","return must restore launch focus and parent draft");
    Check(IsWindowVisible(GetDlgItem(nested_root,101)),"parent content must return after cancel");SendMessageW(nested_root,WM_COMMAND,IDCANCEL,0);
}
void CALLBACK ExerciseEditor(HWND,UINT,UINT_PTR timer,DWORD){using namespace cred::ui;
    auto window=FindUiWindow(L"CredLedgerCredRecordDialog");if(!window)return;KillTimer(nullptr,timer);
    std::cerr<<"OPT-02 editors: record timer entered\n";
    // 契约布局动态分配控件 ID；选择真实可编辑文本框，避免对已删除的固定 ID 空操作。
    HWND edit=nullptr;
    for(auto child=GetWindow(window,GW_CHILD);child;child=GetWindow(child,GW_HWNDNEXT)){
        wchar_t name[32]{};GetClassNameW(child,name,32);
        if(wcscmp(name,L"Edit")==0&&IsWindowVisible(child)&&IsWindowEnabled(child)&&!(GetWindowLongPtrW(child,GWL_STYLE)&ES_READONLY)){edit=child;break;}
    }
    Check(edit!=nullptr,"record editor must expose an editable text field");
    SetWindowTextW(edit,L"SYNTHETIC-DRAFT");const auto before=controls::ReadText(edit);
    std::cerr<<"OPT-02 editors: submitting synthetic CAS failure\n";
    SendMessageW(window,WM_COMMAND,12001,0);
    Check(IsWindow(window)&&controls::ReadText(edit)==before&&controls::ReadText(GetDlgItem(window,12004)).find(L"cas_conflict")!=std::wstring::npos,"CAS failure must keep original editor and draft with inline feedback");
    std::cerr<<"OPT-02 editors: cancelling dirty close\n";
    draft_choice=IDCANCEL;auto hook=SetWindowsHookExW(WH_CBT,DraftHook,nullptr,GetCurrentThreadId());SendMessageW(window,WM_CLOSE,0,0);
    Check(IsWindow(window),"cancel-close must preserve failed editor");draft_choice=IDNO;SendMessageW(window,WM_CLOSE,0,0);UnhookWindowsHookEx(hook);
    editor_checked=true;
}
void TestEditors(HWND owner,const cred::FolderLoad& fixture){using namespace cred::ui;
    std::cerr<<"OPT-02 editors: starting nested modal\n";
    SetTimer(nullptr,0,20,OpenStep);RunModal(owner, L"CredLedgerOpt02Tool", StepProc, L"Tool", nullptr, cred::ui::ModalOptions{{700, 500, 0, 0}, true, 0, 0, cred::ui::ModalDraftOwner::Host, 0, IDCANCEL});
    std::cerr<<"OPT-02 editors: nested modal returned\n";
    const cred::FolderFile* file=nullptr;for(const auto& candidate:fixture.files)if(!candidate.current_rows.empty()&&!candidate.contract.read_only_collection){file=&candidate;break;}
    Check(file!=nullptr,"editor synthetic fixture missing");
    Check(CurrentCredentialFolder(owner).empty(),"app owner must not be read as folder-view state");
    const auto editor_owner=CreateFolderView(owner,fixture);
    Check(editor_owner&&CurrentCredentialFolder(editor_owner)==fixture.folder,"record editor requires its synthetic folder-view owner");
    nlohmann::json result;SetTimer(nullptr,0,20,ExerciseEditor);
    std::cerr<<"OPT-02 editors: showing record, rows="<<file->current_rows.size()<<" identity="<<file->contract.identity<<'\n';
    Check(!ShowRecordDialog(editor_owner,*file,file->contract,&file->current_rows.front().obj,result,[](const auto&){return std::string("cas_conflict: synthetic stale revision");})&&editor_checked,"failed editor must not report saved");
    DestroyWindow(editor_owner);
}
void WriteProxyConfig(const std::filesystem::path& path){
    const auto directory=path.parent_path();nlohmann::json config={{"listen","127.0.0.1:49321"},{"folder",directory.string()},
        {"cred",(directory/"synthetic-cred.exe").string()},{"grants",(directory/"grants.jsonl").string()},
        {"audit",(directory/"audit.jsonl").string()},{"routes",nlohmann::json::array({{
            {"prefix","/cred/synthetic"},{"service_id","synthetic-service"},{"credential_id","synthetic-credential"},
            {"placeholder","SYNTHETIC-REWORK"},{"enforce_auth",true},{"mode","direct"},
            {"subject_id","synthetic-ai"},{"binding_id","synthetic-binding"},{"run_id","synthetic-run"},{"node","synthetic-node"}}})}};
    config["v"]=3;config["id"]="synthetic-proxy";config["rev"]=1;config["op"]="create";config["updated_ts"]="2026-11-20T00:00:00Z";
    std::ofstream(path)<<config.dump()<<'\n';
}
void TestRelativeConfig(const std::filesystem::path& root){using namespace cred::ui;
    const auto path=root/L"relative-proxy.json";WriteProxyConfig(path);const auto cwd=std::filesystem::current_path();std::filesystem::current_path(root);const auto relative=std::filesystem::path(L"relative-proxy.json");
    ProxyRuntime runtime;runtime.test_adapter=[](const auto&,const auto&){return ProxyObservation{true,false,true,"stopped"};};auto* selected=runtime.Select(relative);Drain(runtime);
    Check(selected&&selected->config.is_absolute()&&selected->config.lexically_normal()==path.lexically_normal(),"relative config must capture stable absolute file identity");
    Check(selected==runtime.Select(path)&&runtime.Instances().size()==1,"relative and absolute config must deduplicate");
    bool absolute_input=false;
    runtime.test_adapter=[&](const auto& received,const auto& operation){absolute_input=received==path;return ProxyObservation{true,operation=="Start",true,"running"};};
    std::filesystem::current_path(cwd);const bool started=runtime.StartSelected();Drain(runtime);
    Check(started&&absolute_input,"scheduled start must retain resolved identity after working directory changes");
    std::filesystem::current_path(cwd);runtime.StopAll();Drain(runtime);Check(!runtime.Select({})&&!runtime.Selected()&&!runtime.StartSelected(),"failed selection must not retain a startable previous selection");
}
LRESULT CALLBACK ConfirmStop(int code,WPARAM wp,LPARAM lp){if(code==HCBT_ACTIVATE){wchar_t name[32]{};GetClassNameW(reinterpret_cast<HWND>(wp),name,32);if(wcscmp(name,L"#32770")==0)PostMessageW(reinterpret_cast<HWND>(wp),WM_COMMAND,IDOK,0);}return CallNextHookEx(nullptr,code,wp,lp);}
cred::ui::ProxyRuntime* stop_runtime=nullptr;int stop_scenario=0;
void CALLBACK ExerciseInvalidConfigStop(HWND,UINT,UINT_PTR timer,DWORD){using namespace cred::ui;
    const auto page=FindUiWindow(L"CredLedgerGatewayDialog");if(!page)return;KillTimer(nullptr,timer);
    Check(!IsWindowEnabled(GetDlgItem(page,13205))&&IsWindowEnabled(GetDlgItem(page,13206)),"invalid config must block Start while preserving Stop");
    SendMessageW(page,WM_COMMAND,13205,0);Drain(*stop_runtime);
    auto hook=SetWindowsHookExW(WH_CBT,ConfirmStop,nullptr,GetCurrentThreadId());SendMessageW(page,WM_COMMAND,13206,0);UnhookWindowsHookEx(hook);Drain(*stop_runtime);SendMessageW(page,WM_TIMER,1,0);
    if(stop_scenario)Check(controls::ReadText(GetDlgItem(page,13221)).find(L"synthetic_stop_failed")!=std::wstring::npos,"Stop failure must remain visible in the secondary runtime tool");
    SendMessageW(page,WM_COMMAND,13209,0);
}
void TestInvalidConfigStop(HWND owner,const std::filesystem::path& root){using namespace cred::ui;
    for(int scenario=0;scenario<3;++scenario){
        const auto path=root/(L"stop"+std::to_wstring(scenario)+L".json");WriteProxyConfig(path);
        ProxyRuntime runtime;std::atomic<int> stops{0},starts{0};std::atomic<bool> running{false};
        runtime.test_adapter=[&](const auto&,const auto& operation){if(operation=="Start"){++starts;running=true;}if(operation=="Stop"){++stops;if(scenario==0)running=false;else return ProxyObservation{scenario==1,true,true,"synthetic_stop_failed"};}return ProxyObservation{true,running,true,running?"running":"stopped"};};
        runtime.Select(path);Check(runtime.StartSelected(),"synthetic start missing");Drain(runtime);
        if(scenario==0)std::filesystem::remove(path);else std::ofstream(path)<<"invalid synthetic JSON";
        stop_runtime=&runtime;stop_scenario=scenario;SetTimer(nullptr,0,20,ExerciseInvalidConfigStop);ShowCredentialProxyDialog(owner,runtime,{});
        Check(starts==1&&stops==1,"invalid config must preserve selected Stop without dispatching another Start");
        if(scenario==0)Check(!runtime.Running()&&!runtime.RetainHost(),"confirmed Stop must clear running state despite missing file");
        else Check(runtime.Running()&&runtime.Selected()->code=="synthetic_stop_failed"&&(scenario==1||runtime.Unknown()),"Stop failure must retain running or unknown state");
    }
    stop_runtime=nullptr;
}
// 原子变量/promise 使 running/unknown/stop_failed/晚到结果可重复；未知保留最后确认状态，不应投影成已停止。
void TestState(const std::filesystem::path& root){
    using namespace cred::ui;
    ProxyRuntime runtime;Check(!runtime.RetainHost()&&!runtime.StartSelected(),"cold session must stay OFF without config");
    std::atomic<bool> a{false},b{true},unknown{false},fail_stop{false};std::atomic<int> starts{0},stops{0};
    runtime.test_adapter=[&](const auto& path,const std::string& operation){
        auto& running=path.filename()==L"a.json"?a:b;
        if(operation=="Start"){++starts;running=true;}
        if(operation=="Stop"){++stops;if(!fail_stop||path.filename()==L"a.json")running=false;else return ProxyObservation{false,false,true,"stop_failed"};}
        if(unknown)return ProxyObservation{false,false,true,"timeout"};
        return ProxyObservation{true,running,true,running?"running":"stopped"};
    };
    auto* first=runtime.Select(root/L"a.json");
    Check(first==runtime.Select(root/L"."/L"a.json")&&runtime.Instances().size()==1,"canonical backend/path dedup failed");
    Check(runtime.StartSelected()&&!runtime.StartSelected(),"start must deduplicate pending operation");Drain(runtime);
    Check(runtime.RunningCount()==1&&starts==1,"confirmed start must aggregate ON");
    auto* second=runtime.Select(root/L"b.json");Drain(runtime);
    Check(second->owned&&runtime.RunningCount()==2&&starts==1,"selected running managed Node must be adopted without starting or stopping it");
    unknown=true;Sleep(1010);runtime.Tick();Drain(runtime);
    Check(runtime.Unknown()&&runtime.RunningCount()==2&&first->confirmed_at!=0,"unknown must retain last confirmed state and time");
    unknown=false;Sleep(1010);runtime.Tick();Drain(runtime);Check(!runtime.Unknown(),"unknown state must recover via polling");
    fail_stop=true;runtime.StopAll();Drain(runtime);
    Check(runtime.Running()&&runtime.RunningCount()==1&&runtime.Unknown(),"partial stop failure must retain ON and uncertainty");
    fail_stop=false;Sleep(1010);runtime.Tick();Drain(runtime);runtime.StopAll();Drain(runtime);
    Check(!runtime.RetainHost()&&stops==3,"all confirmed stopped must release runtime residency");
    std::promise<void> release;auto gate=release.get_future().share();std::atomic<bool> entered{false};
    runtime.test_adapter=[gate,&entered](const auto&,const auto&){entered=true;gate.wait();return ProxyObservation{true,true,true,"running"};};
    runtime.Select(root/L"c.json");
    const auto before=GetTickCount64();Check(runtime.StartSelected(),"gated start not scheduled");Until([&]{return entered.load();});
    Check(GetTickCount64()-before<1000&&runtime.Busy()&&runtime.RetainHost(),"start must not block UI or lose pending ownership");release.set_value();Drain(runtime);
    runtime.RollbackNewStarts();Drain(runtime);Check(runtime.Running(),"failed rollback must not report OFF");
    // 晚到回调只写独立邮箱，页面／会话释放不访问 HWND。
    std::promise<void> late;auto late_gate=late.get_future().share();{
        ProxyRuntime temporary;temporary.test_adapter=[late_gate](const auto&,const auto&){late_gate.wait();return ProxyObservation{true,false,true,"stopped"};};temporary.Select(root/L"late.json");temporary.StartSelected();
    }late.set_value();ReadWorkers::Instance().Drain();
}
// 先占满四个 worker，再验证第五个 Stop 暴露调度失败而不丢运行所有权；释放闸门后只查状态，实际重停需显式请求。
void TestWorkerLimit(const std::filesystem::path& root){using namespace cred::ui;
    ProxyRuntime runtime;runtime.test_adapter=[](const auto&,const auto& operation){return ProxyObservation{true,operation=="Start",true,operation=="Start"?"running":"stopped"};};
    for(int i=0;i<5;++i){runtime.Select(root/(L"limit"+std::to_wstring(i)+L".json"));Check(runtime.StartSelected(),"sequential owned start failed");Drain(runtime);}
    std::promise<void> release;auto gate=release.get_future().share();std::atomic<int> stops{0};
    runtime.test_adapter=[gate,&stops](const auto& path,const auto& operation){if(operation=="Stop"){++stops;gate.wait();return ProxyObservation{true,false,true,"stopped"};}return ProxyObservation{true,path.filename()==L"limit4.json",true,"running"};};
    runtime.StopAll();Until([&]{return stops==4;});auto* last=runtime.Selected();
    Check(last->code=="worker_busy"&&!last->known&&last->running&&!last->Busy()&&!last->stop_requested,"fifth stop must expose scheduling failure and retain running ownership");
    release.set_value();Drain(runtime);Until([&]{runtime.Tick();return last->known&&!runtime.Busy();});
    Check(stops==4&&last->known&&last->running&&runtime.RetainHost(),"worker recovery must query status without retrying failed stop");
    Check(runtime.StopSelected(),"explicit retry after worker recovery failed");Drain(runtime);Check(stops==5&&!runtime.RetainHost(),"explicit retry must stop final owned instance");
    auto& workers=ReadWorkers::Instance();std::vector<ReadWorkers::Lease> leases;for(int i=0;i<4;++i){auto lease=workers.Acquire();Check(bool(lease),"synthetic worker reservation failed");leases.push_back(std::move(*lease));}
    runtime.Select(root/L"blocked-start.json");const bool started=runtime.StartSelected();leases.clear();
    Check(!started&&runtime.Selected()->code=="worker_busy"&&!runtime.Selected()->known&&!runtime.Selected()->newly_started&&!runtime.RetainHost(),"rejected status/start must retain uncertainty without fictitious ownership");
}
void TestTray(HWND owner){using namespace cred::ui;
    AiAccessTray key,shield(true);unsigned key_id=0,shield_id=0;UINT key_callback=0,shield_callback=0;int adds=0,deletes=0;bool fail=false;
    key.test_shell=[&](DWORD op,NOTIFYICONDATAW* data){key_id=data->uID;key_callback=data->uCallbackMessage;if(op==NIM_ADD){++adds;return !fail;}++deletes;return true;};
    shield.test_shell=[&](DWORD,NOTIFYICONDATAW* data){shield_id=data->uID;shield_callback=data->uCallbackMessage;return true;};
    Check(key.SetEnabled(owner,true)&&shield.SetEnabled(owner,true)&&key_id!=shield_id&&key_callback!=shield_callback,"dual tray identities/callbacks must be distinct");
    Check(key.RestoreIcon(owner)&&adds==2,"Explorer recovery must restore required key");key.SetEnabled(owner,false);key.RestoreIcon(owner);Check(adds==2&&deletes==1&&shield.Enabled(),"stopped key must not resurrect or remove shield");
    fail=true;Check(!key.SetEnabled(owner,true)&&!key.Enabled(),"Shell add failure must be observable");
    auto menu=ProxyMenu(L"ON",false,true);Check(menu.size()==4&&menu[0].command==TrayOpen&&menu[2].command==TrayStop&&menu[3].command==TrayProxyExit,"proxy menu routing incorrect");
    Check(ManagementMenu()[1].command==TrayExit,"management exit must be separate");
}
void CheckProxyDescription(HWND app){using namespace cred::ui;
    const auto home=FindWindowExW(app,nullptr,L"CredLedgerWelcomeView",nullptr);const auto label=GetDlgItem(home,IDM_GATEWAY);
    Check(controls::ReadText(label)==locale::Text(L"ui.home_relay")+L"\n"+locale::Text(L"ui.home_relay_copy"),"native relay row must expose its complete bilingual title and purpose");
    RECT original{};GetWindowRect(app,&original);const int before=theme::WindowDpi(app);
    for(int dpi:{96,120,144,192,240}){RECT viewport{original.left,original.top,original.left+600,original.top+450};SendMessageW(app,WM_DPICHANGED,MAKELONG(dpi,dpi),reinterpret_cast<LPARAM>(&viewport));
        RECT area{},bounds{},exit{};GetClientRect(label,&area);GetWindowRect(label,&bounds);GetWindowRect(GetDlgItem(home,7002),&exit);
        auto dc=GetDC(label);auto previous=SelectObject(dc,reinterpret_cast<HFONT>(SendMessageW(label,WM_GETFONT,0,0)));const auto text=controls::ReadText(label);RECT needed{0,0,area.right,0};DrawTextW(dc,text.c_str(),-1,&needed,DT_CALCRECT|DT_WORDBREAK|DT_NOPREFIX);SelectObject(dc,previous);ReleaseDC(label,dc);
        Check(area.bottom>=needed.bottom&&bounds.bottom<=exit.top,"full proxy description must wrap without clipping or overlapping Exit at each DPI");
        SendMessageW(app,WM_HSCROLL,SB_RIGHT,0);SendMessageW(app,WM_VSCROLL,SB_BOTTOM,0);RECT visible{};GetClientRect(app,&visible);GetWindowRect(label,&bounds);MapWindowPoints(HWND_DESKTOP,app,reinterpret_cast<POINT*>(&bounds),2);
        Check(bounds.right<=visible.right&&bounds.bottom<=visible.bottom,"small viewport must scroll to the final lines and right edge of the full description");
        SendMessageW(app,WM_HSCROLL,SB_LEFT,0);SendMessageW(app,WM_VSCROLL,SB_TOP,0);
    }SendMessageW(app,WM_DPICHANGED,MAKELONG(before,before),reinterpret_cast<LPARAM>(&original));
}

void PumpNavigation(){MSG m{};while(PeekMessageW(&m,nullptr,0,0,PM_REMOVE)){if(m.message!=WM_QUIT){TranslateMessage(&m);DispatchMessageW(&m);}}}
void CALLBACK CloseHomeSetup(HWND,UINT,UINT_PTR timer,DWORD){
    const auto guide=FindUiWindow(L"CredLedgerInitializationGuide");if(!guide)return;
    KillTimer(nullptr,timer);SendMessageW(guide,WM_COMMAND,16005,0);
}
void CALLBACK CloseProxyTool(HWND,UINT,UINT_PTR timer,DWORD){
    const auto tool=FindUiWindow(L"CredLedgerGatewayDialog");if(!tool)return;
    KillTimer(nullptr,timer);SendMessageW(tool,WM_COMMAND,IDCANCEL,0);
}
std::filesystem::path permission_source;
int folder_refreshes=0;
LRESULT CALLBACK ObserveRefresh(HWND window,UINT msg,WPARAM wp,LPARAM lp,UINT_PTR,DWORD_PTR){if(msg==cred::ui::kFolderReloadMessage)++folder_refreshes;return DefSubclassProc(window,msg,wp,lp);}
void CALLBACK RevokePermission(HWND,UINT,UINT_PTR timer,DWORD){using namespace cred::ui;
    const auto tool=FindUiWindow(L"CredLedgerPermissionDialog");if(!tool)return;KillTimer(nullptr,timer);
    Check(GetAncestor(tool,GA_ROOT)==tool&&!IsWindowEnabled(GetAncestor(GetWindow(tool,GW_OWNER),GA_ROOT))&&PermissionDialogFolder(tool)==permission_source,"Permission operations must use a secondary window with the explicit credential source");
    SendDlgItemMessageW(tool,13025,CB_SETCURSEL,3,0);SendMessageW(tool,WM_COMMAND,MAKEWPARAM(13025,CBN_SELCHANGE),0);
    Check(controls::SelectRecord(GetDlgItem(tool,13001),0),"Synthetic permission must remain selectable in the secondary tool");
    auto hook=SetWindowsHookExW(WH_CBT,ConfirmStop,nullptr,GetCurrentThreadId());SendMessageW(tool,WM_COMMAND,13013,0);UnhookWindowsHookEx(hook);SendMessageW(tool,WM_COMMAND,13016,0);
}
void TestPermissionRefresh(const std::filesystem::path& root){using namespace cred::ui;
    const auto folder=root/L"permissions-a";const auto app=CreateTestAppWindow(GetModuleHandleW(nullptr),folder);ShowWindow(app,SW_SHOW);
    HWND view=nullptr;Until([&]{view=FindWindowExW(app,nullptr,L"CredLedgerCredFolderView",nullptr);return view&&IsWindowVisible(view)&&CurrentCredentialFolder(view)==folder;});
    const auto session=reinterpret_cast<WorkspaceSession*>(GetPropW(app,L"CredWorkspaceSession"));
    cred::AiPlanOptions planning;planning.folder=folder;planning.authority_id="taishi";planning.issued_by_id="idn-player";const auto plan=cred::plan_ai_grants(planning);Check(plan.ok&&!plan.planned_grants.empty(),"Permission refresh needs a synthetic grant");
    cred::GrantWriteOptions write;write.grants=session->options.permissions_directory;write.dry_run=false;write.expect_empty=true;Check(cred::issue_grant(write,plan.planned_grants.front()).applied,"Permission fixture must use its isolated authoritative directory");
    folder_refreshes=0;SetWindowSubclass(view,ObserveRefresh,991,0);permission_source=folder;
    WorkspacePermissionRequest request{folder,{}};SetTimer(nullptr,0,20,RevokePermission);SendMessageW(app,kWorkspacePermissions,0,reinterpret_cast<LPARAM>(&request));PumpNavigation();
    Check(cred::load_grants(session->options.permissions_directory).grants.front().has_revoke&&folder_refreshes==1,"Successful permission write must notify its actual source exactly once");
    const auto unrelated=root/L"permissions-b";SendMessageW(app,kWorkspacePermissionChanged,0,reinterpret_cast<LPARAM>(&unrelated));PumpNavigation();Check(folder_refreshes==1,"Another source must not reload an unrelated shared page");
    DestroyWindow(app);MSG quit{};while(PeekMessageW(&quit,nullptr,WM_QUIT,WM_QUIT,PM_REMOVE)){}
}
std::string partition_selected;
cred::GrantEvent partition_concurrent;
std::filesystem::path partition_directory;
void CALLBACK RevokePartition(HWND,UINT,UINT_PTR timer,DWORD){using namespace cred::ui;
    const auto tool=FindUiWindow(L"CredLedgerPermissionDialog");if(!tool)return;KillTimer(nullptr,timer);
    const auto snapshot=cred::load_grants(partition_directory);const auto found=std::find_if(snapshot.grants.begin(),snapshot.grants.end(),[](const auto& grant){return grant.issue.id==partition_selected;});Check(snapshot.ok&&found!=snapshot.grants.end(),"Partition issue must remain available to the operation tool");
    SendDlgItemMessageW(tool,13025,CB_SETCURSEL,3,0);SendMessageW(tool,WM_COMMAND,MAKEWPARAM(13025,CBN_SELCHANGE),0);Check(controls::SelectRecord(GetDlgItem(tool,13001),static_cast<int>(found-snapshot.grants.begin())),"Partition issue must be selectable in the operation tool");
    cred::GrantWriteOptions options;options.grants=partition_directory;options.dry_run=false;options.expected_event_id=partition_concurrent.event_id;partition_concurrent.id="grant-partition-ui-other";partition_concurrent.event_id="event-partition-ui-other";Check(cred::issue_grant(options,cred::grant_event_json(partition_concurrent)).applied,"Other-device writer must advance only its own file");
    auto hook=SetWindowsHookExW(WH_CBT,ConfirmStop,nullptr,GetCurrentThreadId());SendMessageW(tool,WM_COMMAND,13013,0);UnhookWindowsHookEx(hook);SendMessageW(tool,WM_COMMAND,13016,0);
}
void TestPermissionPartitions(const cred::FolderLoad& fixture){using namespace cred::ui;
    const auto app=CreateTestAppWindow(GetModuleHandleW(nullptr));ShowWindow(app,SW_SHOW);
    const auto session=reinterpret_cast<WorkspaceSession*>(GetPropW(app,L"CredWorkspaceSession"));
    const auto directory=session->options.permissions_directory;
    SendMessageW(app,WM_COMMAND,IDM_PERMISSIONS,0);
    const auto page=session->pages[1];
    Check(page&&session->active==1&&session->feature==4&&session->folders[4]==directory&&session->folders[1].empty(),"Permissions default must browse the injected store in the single shared page");
    const auto empty=cred::load_folder(directory);
    Check(empty.ok&&empty.files.size()==1,"Empty permission directory must show metadata without fabricated partitions");
    cred::AiPlanOptions planning;planning.folder=fixture.folder;planning.authority_id="taishi";planning.issued_by_id="idn-player";
    const auto plan=cred::plan_ai_grants(planning);Check(plan.ok&&!plan.planned_grants.empty(),"Partition UI needs a synthetic planned grant");
    cred::GrantEvent first;std::string parse_error;
    Check(cred::parse_grant_event(plan.planned_grants.front(),first,parse_error),"Partition fixture must use the strict event parser");
    auto second=first;
    first.id="grant-partition-ui-a";first.event_id="event-partition-ui-a";first.execution_node_id="partition-ui-a";
    second.id="grant-partition-ui-b";second.event_id="event-partition-ui-b";second.execution_node_id="partition-ui-b";
    cred::GrantWriteOptions options;options.grants=directory;options.dry_run=false;options.expect_empty=true;
    Check(cred::issue_grant(options,cred::grant_event_json(first)).applied&&cred::issue_grant(options,cred::grant_event_json(second)).applied,"Real issue must create two distinct device files");
    const auto partition=cred::grant_partition(directory,first.execution_node_id);
    partition_selected=first.id;partition_concurrent=second;partition_directory=directory;
    WorkspacePermissionRequest request{fixture.folder,{}};SetTimer(nullptr,0,20,RevokePartition);SendMessageW(app,kWorkspacePermissions,0,reinterpret_cast<LPARAM>(&request));
    auto store=cred::load_grants(directory);
    const auto revoked=std::find_if(store.grants.begin(),store.grants.end(),[&](const auto& grant){return grant.issue.id==first.id;});
    Check(store.ok&&store.event_count==4&&revoked!=store.grants.end()&&revoked->has_revoke,"UI revoke must append to the selected device with target-tail CAS");
    Check(cred::load_grants(partition).event_count==2&&cred::load_grants(cred::grant_partition(directory,second.execution_node_id)).event_count==2,"UI revoke must leave the other partition history intact");
    Until([&]{return SelectFolderCollection(session->pages[1],partition.filename().u8string());});
    const auto table=FindWindowExW(app,nullptr,L"CredLedgerCredFolderView",nullptr);
    Check(table&&IsWindowVisible(table)&&CurrentCredentialFolder(table)==directory&&CurrentFolderCollection(table)==partition.filename().u8string(),"Device file must open in the existing shared folder table");
    const auto projection=cred::load_folder(directory);
    const auto* file=cred::find_folder_file(projection,partition.filename().u8string());
    Check(projection.ok&&file&&file->contract.read_only_collection&&file->current_rows.size()==2,"Shared projection must show schema_version1 issue/revoke rows with no v envelope");
    DestroyWindow(app);MSG quit{};while(PeekMessageW(&quit,nullptr,WM_QUIT,WM_QUIT,PM_REMOVE)){}
}
// 工作区、偏好与选夹全部注入合成路径；matrix 参数控制是否展开尺寸/DPI 组合，不把快速入口暗中扩成全矩阵。
void TestNavigation(const cred::FolderLoad& fixture,const std::filesystem::path& root,bool matrix=true){using namespace cred::ui;
    const auto folder_a=root/L"permissions-a";std::filesystem::create_directories(folder_a);std::filesystem::copy(fixture.folder,folder_a,std::filesystem::copy_options::recursive|std::filesystem::copy_options::overwrite_existing);
    cred::AiPlanOptions planning;planning.folder=folder_a;planning.authority_id="taishi";planning.issued_by_id="idn-player";const auto plan=cred::plan_ai_grants(planning);Check(plan.ok&&!plan.planned_grants.empty(),"synthetic permissions plan missing");
    const auto app=CreateTestAppWindow(GetModuleHandleW(nullptr));ShowWindow(app,SW_SHOW);KillTimer(app,92);const auto home=FindWindowExW(app,nullptr,L"CredLedgerWelcomeView",nullptr);
    auto& runtime=*reinterpret_cast<ProxyRuntime*>(GetPropW(app,L"CredProxyRuntime"));auto& tray=*reinterpret_cast<AiAccessTray*>(GetPropW(app,L"CredProxyTray"));tray.test_shell=[](DWORD,auto*){return true;};
    const auto session=reinterpret_cast<WorkspaceSession*>(GetPropW(app,L"CredWorkspaceSession"));
    const auto proxy_visible=[&]{return session->active==1&&session->feature==3&&IsWindowVisible(session->pages[1]);};
    cred::GrantWriteOptions write;write.grants=session->options.permissions_directory;write.dry_run=false;write.expect_empty=true;Check(cred::issue_grant(write,plan.planned_grants.front()).applied,"synthetic permissions grant creation failed");
    Check(!IsWindowVisible(GetDlgItem(app,kWorkspaceBack)),"home without history must hide Back");
    SendMessageW(app,WM_COMMAND,IDM_GIT_HELPER,0);Check(session->active==1&&session->feature==2,"Git must use the common folder page");
    SendMessageW(app,WM_COMMAND,IDM_GATEWAY,0);SendMessageW(app,WM_COMMAND,IDM_GATEWAY,0);SendMessageW(app,WM_COMMAND,kWorkspaceBack,0);
    Check(session->active==1&&session->feature==2&&IsWindowVisible(session->pages[1]),"Back must skip duplicate feature navigation and restore Git identity");
    SendMessageW(app,WM_COMMAND,kWorkspaceBack,0);Check(IsWindowVisible(home)&&!IsWindowVisible(GetDlgItem(app,kWorkspaceBack)),"Back must consume exactly one feature entry");
    SendMessageW(app,WM_COMMAND,IDM_PERMISSIONS,0);Check(session->active==1&&session->feature==4&&session->folders[1].empty(),"Permissions browsing must not invent a credential source");
    const auto permissions=session->pages[1];Check(GetDlgItem(permissions,kFolderOverview)&&!FindWindowExW(app,nullptr,L"CredLedgerPermissionDialog",nullptr),"Permissions browsing must use the shared list, not an operation form");
    SendMessageW(app,WM_COMMAND,IDM_GATEWAY,0);auto proxy=session->pages[1];
    Check(session->feature==3&&GetDlgItem(proxy,kFolderOverview)&&!FindWindowExW(app,nullptr,L"CredLedgerGatewayDialog",nullptr),"Proxy browsing must use the shared list");
    if(matrix){TestWindowDpi(proxy);SendMessageW(app,WM_SIZE,0,0);}
    RECT preview{0,0,1200,900};SendMessageW(app,WM_DPICHANGED,MAKELONG(96,96),reinterpret_cast<LPARAM>(&preview));
    wchar_t out[32768]{};if(GetEnvironmentVariableW(L"CRED_UI_PREVIEW_DIR",out,32768))Preview(app,std::filesystem::path(out)/(locale::English()?L"permissions-en-after.bmp":L"permissions-zh-after.bmp"));
    SendMessageW(app,WM_COMMAND,kWorkspaceHome,0);
    std::atomic<int> starts{0},stops{0};std::atomic<bool> selected_running{false},other_running{true},wrong_target{false};
    const auto selected_path=(root/L"navigation-selected.json").lexically_normal(),other_path=root/L"navigation-other.json";
    WriteProxyConfig(selected_path);WriteProxyConfig(other_path);
    std::promise<void> start_release,stop_release;const auto start_gate=start_release.get_future().share(),stop_gate=stop_release.get_future().share();
    runtime.test_adapter=[&](const auto& path,const auto& operation){
        auto& running=path==selected_path?selected_running:other_running;
        if(operation=="Start"){++starts;if(path!=selected_path)wrong_target=true;start_gate.wait();running=true;}
        if(operation=="Stop"){++stops;if(path!=selected_path)wrong_target=true;stop_gate.wait();running=false;}
        return ProxyObservation{true,running,true,running?"running":"stopped"};
    };
    const auto toggle=GetDlgItem(home,kProxyToggle),title=GetDlgItem(home,IDM_GATEWAY);
    const auto check_capsule=[&](bool on,bool pending){
        Check(controls::ReadText(toggle)==locale::Text(pending?L"ui.proxy_toggle_pending":on?L"ui.proxy_toggle_on":L"ui.proxy_toggle_off"),"capsule must show selected state or pending, never aggregate state");
        Check((IsWindowEnabled(toggle)!=FALSE)==!pending&&IsWindowEnabled(title),"pending must disable only the switch and keep the proxy title navigable");
        IAccessible* accessible=nullptr;Check(SUCCEEDED(AccessibleObjectFromWindow(toggle,OBJID_CLIENT,IID_IAccessible,reinterpret_cast<void**>(&accessible))),"capsule accessibility object missing");
        VARIANT self{};self.vt=VT_I4;self.lVal=CHILDID_SELF;BSTR name=nullptr;accessible->get_accName(self,&name);
        const std::wstring actual=name?name:L"";SysFreeString(name);accessible->Release();
        Check(actual==locale::Text(L"ui.open_credential_proxy_current_state")+(on?L"ON":L"OFF")+(pending?L" · "+locale::Text(L"ui.proxy_toggle_pending"):L""),"capsule accessible name must describe the toggle, confirmed state and pending truthfully");
    };
    const auto open_title=[&]{
        const int before_starts=starts.load(),before_stops=stops.load();
        SendMessageW(title,BM_CLICK,0,0);PumpNavigation();
        proxy=session->pages[1];Check(session->feature==3&&proxy_visible()&&starts==before_starts&&stops==before_stops,"proxy title must always navigate without issuing Start or Stop");
        SendMessageW(app,WM_COMMAND,kWorkspaceBack,0);Check(IsWindowVisible(home),"proxy title must register a return to home");
    };
    SendMessageW(app,WM_TIMER,92,0);check_capsule(false,false);open_title();
    const auto setup_timer=SetTimer(nullptr,0,20,CloseHomeSetup);SendMessageW(toggle,BM_CLICK,0,0);PumpNavigation();KillTimer(nullptr,setup_timer);
    Check(IsWindowVisible(home)&&starts==0&&stops==0,"unconfigured switch must open setup and return home without service operations");
    // 另一个实例保持运行，开关只呈现和操作当前所选实例。
    auto* other=runtime.Select(other_path);Drain(runtime);Check(other&&other->running,"synthetic unrelated running instance missing");
    auto* selected=runtime.Select(selected_path);Drain(runtime);SendMessageW(app,WM_TIMER,92,0);
    Check(selected&&!selected->running&&runtime.Running(),"selected OFF must coexist with another running instance");check_capsule(false,false);open_title();
    SendMessageW(toggle,BM_CLICK,0,0);PumpNavigation();Until([&]{return starts==1;});
    Check(runtime.Busy()&&IsWindowVisible(home)&&!proxy_visible(),"configured switch must start asynchronously without navigating");check_capsule(false,true);open_title();
    SendMessageW(home,WM_COMMAND,kProxyToggle,0);PumpNavigation();Check(starts==1&&stops==0,"pending switch must not dispatch duplicate operations");
    start_release.set_value();Drain(runtime);SendMessageW(app,WM_TIMER,92,0);check_capsule(true,false);
    auto hook=SetWindowsHookExW(WH_CBT,ConfirmStop,nullptr,GetCurrentThreadId());
    SendMessageW(toggle,BM_CLICK,0,0);PumpNavigation();Until([&]{return stops==1;});
    Check(runtime.Busy()&&IsWindowVisible(home),"configured ON switch must request selected Stop without navigating");check_capsule(true,true);open_title();
    SendMessageW(home,WM_COMMAND,kProxyToggle,0);PumpNavigation();Check(starts==1&&stops==1,"pending Stop must not dispatch another operation");
    stop_release.set_value();Drain(runtime);SendMessageW(app,WM_TIMER,92,0);check_capsule(false,false);
    Check(!selected->running&&other->running&&runtime.Running()&&!wrong_target,"Stop must affect only the selected instance, leaving other instances running");
    selected->known=false;SendMessageW(home,kWorkspaceRefresh,false,true);check_capsule(false,true);open_title();
    const auto proxy_timer=SetTimer(nullptr,0,20,CloseProxyTool);SendMessageW(home,WM_COMMAND,kProxyToggle,0);PumpNavigation();KillTimer(nullptr,proxy_timer);Check(starts==1&&stops==1,"unknown selected state must not guess Start or Stop");selected->known=true;SendMessageW(home,kWorkspaceRefresh,false,false);
    EnableWindow(app,FALSE);SendMessageW(home,WM_COMMAND,kProxyToggle,0);PumpNavigation();SendMessageW(app,WM_COMMAND,kWorkspaceBack,0);
    Check(IsWindowVisible(home)&&!proxy_visible()&&starts==1&&stops==1,"switch and Back must respect modal owner disable");EnableWindow(app,TRUE);
    Check(GetWindowLongPtrW(toggle,GWL_STYLE)&WS_TABSTOP,"capsule must remain a keyboard button");
    open_title();SendMessageW(title,BM_CLICK,0,0);PumpNavigation();SetFocus(GetDlgItem(app,kWorkspaceBack));
    SendMessageW(GetDlgItem(app,kWorkspaceBack),WM_KEYDOWN,VK_SPACE,0);SendMessageW(GetDlgItem(app,kWorkspaceBack),WM_KEYUP,VK_SPACE,0);PumpNavigation();
    Check(IsWindowVisible(home),"Space on Back must perform ordinary history navigation");
    SetFocus(title);MSG enter{};enter.hwnd=GetFocus();enter.message=WM_KEYDOWN;enter.wParam=VK_RETURN;
    Check(IsDialogMessageW(app,&enter),"Enter must be handled by standard dialog navigation");PumpNavigation();Check(proxy_visible(),"Enter on title must open the proxy workspace");SendMessageW(app,WM_COMMAND,kWorkspaceBack,0);
    SetFocus(toggle);enter.hwnd=GetFocus();Check(IsDialogMessageW(app,&enter),"Enter on switch must use standard dialog navigation");PumpNavigation();Drain(runtime);SendMessageW(app,WM_TIMER,92,0);
    Check(starts==2&&selected->running&&IsWindowVisible(home),"Enter on switch must start the selected instance and remain home");
    SetFocus(toggle);SendMessageW(toggle,WM_KEYDOWN,VK_SPACE,0);SendMessageW(toggle,WM_KEYUP,VK_SPACE,0);PumpNavigation();Drain(runtime);SendMessageW(app,WM_TIMER,92,0);
    Check(stops==2&&!selected->running&&other->running&&IsWindowVisible(home),"Space on switch must stop only the selected instance and remain home");
    UnhookWindowsHookEx(hook);
    SetFocus(title);MSG tab{};tab.hwnd=GetFocus();tab.message=WM_KEYDOWN;tab.wParam=VK_TAB;IsDialogMessageW(app,&tab);
    Check(GetFocus()==toggle,"Tab must reach the capsule from the proxy title");
    runtime.StopAll();Drain(runtime);Check(!runtime.RetainHost(),"synthetic navigation runtime must be stopped before removing its adapter");
    runtime.test_adapter={};DestroyWindow(app);MSG quit{};while(PeekMessageW(&quit,nullptr,WM_QUIT,WM_QUIT,PM_REMOVE)){}
}
// 用注入 runtime 观察管理窗口关闭、留驻和双托盘关系；窗口隐藏不等于 Node 已停止，也不等于用户已安装开机任务。
void TestHost(const std::filesystem::path& root,const std::filesystem::path& previews){using namespace cred::ui;
    HWND app=CreateTestAppWindow(GetModuleHandleW(nullptr),std::filesystem::path{});Check(app!=nullptr,"host creation failed");
    auto& runtime=*reinterpret_cast<ProxyRuntime*>(GetPropW(app,L"CredProxyRuntime"));
    auto& tray=*reinterpret_cast<AiAccessTray*>(GetPropW(app,L"CredProxyTray"));
    auto& shield=*reinterpret_cast<AiAccessTray*>(GetPropW(app,L"CredManagementTray"));
    tray.test_shell=[](DWORD,auto*){return true;};shield.test_shell=[](DWORD,auto*){return true;};
    HWND home=FindWindowExW(app,nullptr,L"CredLedgerWelcomeView",nullptr);Check(home&&GetDlgItem(home,kProxyToggle)&&GetDlgItem(home,IDM_GATEWAY),"home needs separate keyboard targets");
    Check(!runtime.RetainHost()&&!tray.Enabled(),"ordinary startup must not probe or start a backend");
    TestOpt02Description(app);Preview(home,previews/L"workspace-home.bmp");
    SendMessageW(app,WM_COMMAND,IDM_GIT_HELPER,0);auto* session=reinterpret_cast<WorkspaceSession*>(GetPropW(app,L"CredWorkspaceSession"));const auto git=session->pages[1];
    TestWindowDpi(git);Check(git&&GetAncestor(git,GA_ROOT)==app&&session->feature==2,"Git browsing must use the shared primary page");
    SendMessageW(app,WM_COMMAND,IDM_GATEWAY,0);auto proxy=session->pages[1];TestWindowDpi(proxy);
    const auto proxy_visible=[&]{return session->active==1&&session->feature==3&&IsWindowVisible(session->pages[1]);};
    Check(proxy&&GetAncestor(proxy,GA_ROOT)==app&&session->feature==3&&!FindWindowExW(app,nullptr,L"CredLedgerGatewayDialog",nullptr),"Proxy controls must remain in secondary tools");
    SendMessageW(app,WM_COMMAND,kWorkspaceHome,0);
    std::atomic<bool> running{false};runtime.test_adapter=[&](const auto&,const auto& operation){if(operation=="Start")running=true;if(operation=="Stop")running=false;return ProxyObservation{true,running,true,running?"running":"stopped"};};
    const auto absolute_path=root/L"explicit.json";std::ofstream(absolute_path)<<R"({"v":3,"id":"host","rev":1,"op":"create","updated_ts":"2026-11-22T00:00:00Z","stop_on_app_exit":false})"<<'\n';const auto path=std::filesystem::path(L"explicit.json");const auto cwd=std::filesystem::current_path();std::filesystem::current_path(root);SendMessageW(app,WM_APP+92,0,reinterpret_cast<LPARAM>(&path));std::filesystem::current_path(cwd);Drain(runtime);SendMessageW(app,WM_TIMER,92,0);
    Check(runtime.Running()&&tray.Enabled()&&runtime.Selected()->config==absolute_path,"relative explicit native startup must share state/key and absolute identity");
    SendMessageW(app,WM_COMMAND,TrayManageMinimize,0);Check(!IsWindowVisible(app)&&shield.Enabled()&&tray.Enabled(),"explicit management residency must coexist with proxy");
    SendMessageW(app,WM_COMMAND,TrayManageOpen,0);Check(IsWindowVisible(app),"shield open routing failed");
    SendMessageW(app,WM_CLOSE,0,0);Check(IsWindow(app)&&!IsWindowVisible(app)&&runtime.Running()&&!shield.Enabled()&&tray.Enabled(),"management close must retain running proxy without shield");
    SendMessageW(app,kTrayMessage,2,WM_LBUTTONDBLCLK);proxy=session->pages[1];Check(IsWindowVisible(app)&&proxy_visible(),"key double click must reopen proxy page");
    SendMessageW(app,WM_COMMAND,kWorkspaceHome,0);EnableWindow(app,FALSE);SendMessageW(app,kTrayMessage,2,WM_LBUTTONDBLCLK);
    Check(IsWindowVisible(home)&&!proxy_visible(),"tray activation must not navigate through modal editing");running=false;Sleep(1010);SendMessageW(app,WM_TIMER,92,0);Drain(runtime);SendMessageW(app,WM_TIMER,92,0);
    Check(!runtime.notice.empty()&&IsWindowVisible(home)&&!proxy_visible(),"modal polling must defer notification navigation and retain the active page");EnableWindow(app,TRUE);SendMessageW(app,WM_TIMER,92,0);
    Check(runtime.notice.empty()&&proxy_visible(),"deferred notification must navigate after modal editing ends");
    Check(!runtime.Running()&&!tray.Enabled()&&IsWindow(app),"modal/hidden polling must observe unexpected stop and preserve management");
    SendMessageW(app,RegisterWindowMessageW(L"TaskbarCreated"),0,0);Check(!tray.Enabled(),"Explorer restart must not resurrect stopped proxy");
    tray.test_shell=[](DWORD op,auto*){return op!=NIM_ADD;};runtime.StartSelected();Drain(runtime);SendMessageW(app,WM_TIMER,92,0);Drain(runtime);SendMessageW(app,WM_TIMER,92,0);
    Check(IsWindowVisible(app)&&!runtime.Running(),"Shell add failure must expose UI and roll back new start");
    std::atomic<int> unintended_starts{0};runtime.Select(root/L"previous-selection.json");
    runtime.test_adapter=[&](const auto&,const auto& operation){if(operation=="Start")++unintended_starts;return ProxyObservation{true,false,true,"stopped"};};
    const std::filesystem::path empty;SendMessageW(app,WM_APP+92,0,reinterpret_cast<LPARAM>(&empty));Drain(runtime);
    Check(unintended_starts==0&&!runtime.Selected()&&IsWindowVisible(app)&&controls::ReadText(app).find(L"配置路径无效")!=std::wstring::npos,"failed explicit selection must show an error without starting the previous object");

}
}
void TestOpt02Description(HWND app){using namespace cred::ui;CheckProxyDescription(app);wchar_t dir[32768]{};const bool output=GetEnvironmentVariableW(L"CRED_UI_PREVIEW_DIR",dir,32768)!=0;
    const auto target=std::filesystem::path(dir);if(output)std::filesystem::create_directories(target);
    const auto Capture=[&](HWND page,const std::filesystem::path& file){if(output)Preview(page,file);};const auto lang=locale::English()?L"en":L"zh";
    RECT original{};GetWindowRect(app,&original);const int initial=theme::WindowDpi(app);
    for(int dpi:{96,120,144,192,240})for(int width:{600,1100}){
        const int height=760;RECT rect{original.left,original.top,original.left+MulDiv(width,dpi,96),original.top+MulDiv(height,dpi,96)};
        SendMessageW(app,WM_DPICHANGED,MAKELONG(dpi,dpi),reinterpret_cast<LPARAM>(&rect));
        SCROLLINFO scroll{sizeof(scroll),SIF_ALL};GetScrollInfo(app,SB_HORZ,&scroll);Check(scroll.nMax<static_cast<int>(scroll.nPage),"ordinary homepage width must not require horizontal scrolling");
        Capture(app,target/(std::wstring(L"home-")+lang+L"-"+std::to_wstring(width)+L"-"+std::to_wstring(dpi)+L".bmp"));
        SendMessageW(app,WM_VSCROLL,SB_BOTTOM,0);Capture(app,target/(std::wstring(L"home-")+lang+L"-"+std::to_wstring(width)+L"-"+std::to_wstring(dpi)+L"-bottom.bmp"));SendMessageW(app,WM_VSCROLL,SB_TOP,0);
    }
    SendMessageW(app,WM_DPICHANGED,MAKELONG(initial,initial),reinterpret_cast<LPARAM>(&original));Capture(app,target/(std::wstring(L"home-")+lang+L"-after.bmp"));
    SendMessageW(app,WM_COMMAND,IDM_PERMISSIONS,0);const auto page=FindWindowExW(app,nullptr,L"CredLedgerCredFolderView",nullptr);
    Check(!GetDlgItem(app,15804)&&controls::ReadText(GetDlgItem(app,IDM_PERMISSIONS))==locale::Text(L"ui.permissions_management")&&controls::ReadText(GetDlgItem(app,kWorkspaceBack))==locale::Text(L"ui.back"),"Localized permissions navigation and Back must remain without a duplicate content title");
    TestWindowDpi(page);SendMessageW(app,WM_SIZE,0,0);Capture(app,target/(std::wstring(L"permissions-")+lang+L"-empty.bmp"));SendMessageW(app,WM_COMMAND,kWorkspaceBack,0);
}
void TestOpt02(HWND owner,const cred::FolderLoad& fixture){
    const auto root=std::filesystem::temp_directory_path()/(L"cred-opt02-"+std::to_wstring(GetCurrentProcessId()));std::filesystem::create_directories(root);
    const auto previews=fixture.folder.parent_path().parent_path()/L"build"/L"opt-02-work";std::filesystem::create_directories(previews);
    std::cerr<<"OPT-02 stage: TestRelativeConfig\n";TestRelativeConfig(root);
    std::cerr<<"OPT-02 stage: TestInvalidConfigStop\n";TestInvalidConfigStop(owner,root);
    std::cerr<<"OPT-02 stage: TestState\n";TestState(root);
    std::cerr<<"OPT-02 stage: TestWorkerLimit\n";TestWorkerLimit(root);
    std::cerr<<"OPT-02 stage: TestTray\n";TestTray(owner);
    std::cerr<<"OPT-02 stage: TestEditors\n";TestEditors(owner,fixture);
    std::cerr<<"OPT-02 stage: TestNavigation\n";TestNavigation(fixture,root);
    std::cerr<<"OPT-02 stage: TestPermissionRefresh\n";TestPermissionRefresh(root);
    std::cerr<<"OPT-02 stage: TestHost\n";TestHost(root,previews);
    std::cerr<<"OPT-02 stage: cleanup\n";std::filesystem::remove_all(root);
    std::cout<<"OPT-02 synthetic state/workspace assertions: "<<assertions<<"; desktop/Explorer/live remain unverified.\n";
}

void TestOpt02EnglishNavigation(){
    const auto fixture=std::filesystem::path(__FILE__).parent_path().parent_path().parent_path()/L"examples"/L"creds-demo";
    const auto load=cred::load_folder(fixture);Check(load.ok,"English synthetic permissions fixture missing");
    const auto root=std::filesystem::temp_directory_path()/(L"cred-opt02-en-"+std::to_wstring(GetCurrentProcessId()));std::filesystem::create_directories(root);TestNavigation(load,root);TestPermissionRefresh(root);std::filesystem::remove_all(root);
}

// 只验证受影响状态/工作槽/邮箱/托盘，不运行尺寸或 DPI 矩阵。
void TestOpt04Runtime(HWND owner){
    const auto root=std::filesystem::temp_directory_path()/(L"cred-opt04-runtime-"+std::to_wstring(GetCurrentProcessId()));
    std::filesystem::create_directories(root);
    TestRelativeConfig(root);
    TestInvalidConfigStop(owner,root);
    TestState(root);
    TestWorkerLimit(root);
    TestTray(owner);
    const auto fixture=cred::load_folder(cred::ui::SyntheticWorkspaceFolder());Check(fixture.ok,"Navigation needs a synthetic workspace fixture");
    TestPermissionPartitions(fixture);
    TestNavigation(fixture,root,false);
    std::filesystem::remove_all(root);
    std::cout<<"OPT-04 runtime behavior checks: "<<assertions<<"\n";
}
// 此专项与 test_adapter 不同，会使用调用方显式指定配置启动/停止实际本地 Node；入口参数须是合成配置而非 live 数据。
void TestOpt04Process(const std::filesystem::path& config){
    using namespace cred::ui;
    ProxyRuntime runtime;
    auto* instance=runtime.Select(config);Drain(runtime);
    Check(instance&&instance->known&&!instance->running&&instance->gateway.snapshot.CanStart(),"Configured local process must be startable through the real GUI adapter");
    Check(runtime.StartSelected(),"Real GUI runtime must dispatch configured Start");Drain(runtime);
    Check(runtime.Running()&&instance->owned&&instance->gateway.snapshot.CanStop(),"Real GUI adapter must observe its owned Node process");
    Check(runtime.StopSelected(),"Real GUI runtime must dispatch Stop");Drain(runtime);
    Check(!runtime.Running()&&!instance->running,"Real GUI adapter must confirm process stop");
    std::cout<<"Configured GUI process checks: "<<assertions<<"\n";
}

// 显式 false/true 生命周期与在途 Start/关闭交错由 promise 控制；验证后 StopAll/Drain 清理所持实例再删临时目录。
void TestOpt04Lifecycle(){using namespace cred::ui;
    const auto root=std::filesystem::temp_directory_path()/(L"cred-lifecycle-"+std::to_wstring(GetCurrentProcessId()));std::filesystem::create_directories(root);
    cred::GatewayLifecycle policy;Check(cred::gateway_lifecycle(nlohmann::json::object(),policy)&&!policy.auto_start&&policy.stop_on_app_exit,"Lifecycle defaults must be opt-in startup and stop with management");
    Check(!cred::gateway_lifecycle({{"auto_start","true"}},policy),"String booleans must not silently enable startup");
    for(bool persist:{false,true}){
        const auto config=root/(persist?L"persistent.jsonl":L"default.jsonl");
        auto row=nlohmann::json{{"v",3},{"id","test"},{"rev",1},{"op","create"},{"updated_ts","2026-11-22T00:00:00Z"}};
        if(persist)row["stop_on_app_exit"]=false;std::ofstream(config)<<row.dump()<<'\n';
        ProxyRuntime runtime;std::atomic<bool> running=false;runtime.test_adapter=[&](const auto&,const auto& op){if(op=="Start")running=true;if(op=="Stop")running=false;return ProxyObservation{true,running,true,running?"running":"stopped"};};
        runtime.Select(config);Drain(runtime);runtime.StartSelected();Drain(runtime);Check(runtime.Running(),"Lifecycle fixture must start");
        runtime.CloseManagement();Drain(runtime);Check(runtime.Running()==persist,"Management exit must honor the saved JSONL policy");
        runtime.StopAll();Drain(runtime);
    }
    ProxyRuntime delayed;std::promise<void> release;auto ready=release.get_future().share();std::atomic<bool> running=false;
    delayed.test_adapter=[&](const auto&,const auto& op){if(op=="Start"){ready.wait();running=true;}if(op=="Stop")running=false;return ProxyObservation{true,running,true,running?"running":"stopped"};};
    delayed.Select(root/L"default.jsonl");Drain(delayed);Check(delayed.StartSelected(),"Pending Start must dispatch");delayed.CloseManagement();release.set_value();Drain(delayed);
    Check(!delayed.RetainHost()&&!running,"Closing while Start is in flight must stop the eventual owned process");
    ProxyRuntime retry;std::atomic<int> observations=0;bool available=false;
    retry.test_adapter=[&](const auto&,const auto& op){++observations;if(!available)return ProxyObservation{false,false,false,"port_conflict"};return ProxyObservation{true,op=="Start",true,op=="Start"?"running":"stopped"};};
    retry.Select(root/L"default.jsonl");Drain(retry);Check(!retry.Selected()->known,"Conflict must preserve uncertainty rather than claim a stopped proxy");
    available=true;const int previous=observations;Check(retry.StartSelected(),"Explicit retry must accept a fresh status check");Drain(retry);
    Check(observations>=previous+2&&retry.Running(),"Explicit retry must check status and dispatch Start after recovery");
    cred::ProxyState failed;failed.operation="Start";
    Check(cred::merge_proxy_observation(failed,{false,false,false,"start_failed"},0)=="start_failed","Uncertain failed Start must notify rather than remain silent");
    std::filesystem::remove_all(root);std::cout<<"Proxy lifecycle checks: "<<assertions<<"\n";
}
