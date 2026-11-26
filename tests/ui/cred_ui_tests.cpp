// UI 回归主入口，按参数路由至单次双语 smoke、聚焦编辑器、异步 runtime，以及分开的功能和布局套件。
// Windows/COM 控件真实创建，但业务资料使用虚构 fixture；发送消息和 hook 驱动不等于真人桌面、多屏或真实客户端验收。
#include "pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.h"
#include "pipeline/L2-Common/L2_3-WorkspaceContract.h"
#include "pipeline/L2-Common/L2_3-WorkspaceUi.h"
#include "WorkspaceTestHost.h"
#include "UiTestFind.h"
#include "pipeline/L2-Common/L2_3-UiLayers.h"
#include "pipeline/L2-Common/L2_3-AppCommands.h"
#include "pipeline/L5-Workspace/L5-AppWindow.h"
#include "UiTestWait.h"
#include "ui_dpi_tests.h"
#include "pipeline/L3_1-Credentials/L4_1_3-FolderCommands.h"
#include "pipeline/L2-Common/L2_3-FolderDialogs.h"
#include "pipeline/L3_1-Credentials/L4_1_3-FolderUi.h"
#include "pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h"
#include "pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.h"
#include "pipeline/L3_2-Permissions/L4_2_3-PermissionDuration.h"
#include "pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h"
#include "pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.h"
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.h"
#include "pipeline/L2-Common/L2_3-UiControls.h"
#include "pipeline/L2-Common/L2_3-UiTheme.h"
#include "pipeline/L2-Common/L2_2-Platform.h"
#include "pipeline/L2-Common/L2_1-NetworkView.h"
#include "pipeline/L3_2-Permissions/L4_2_2-GrantWrite.h"
#include "pipeline/L2-Common/L2_1-FolderModel.h"

#include <algorithm>
#include <set>
#include <commctrl.h>
#include <cstdlib>
#include <iostream>
#include <fstream>
#include <cstdio>
#include <csignal>
#include <exception>
#include <thread>
#include <chrono>
#include <crtdbg.h>
#include <nlohmann/json.hpp>
void TestRound23Core();
void TestUiSupport(HWND owner);
void TestOpt02(HWND owner,const cred::FolderLoad& fixture);
void TestOpt02Description(HWND app);
void TestP2Ui(HWND owner,const cred::FolderLoad& fixture);
void TestRound29(HWND owner);
void TestRound31Ui(HWND owner,const cred::FolderLoad& fixture);
void TestRound23Dialogs(HWND owner,const cred::FolderLoad& catalog);

namespace {
const char* fatal_phase="startup";
// 使用单调时钟记录完整阶段耗时；失败时仍保留当前阶段，不缩短等待或跳过断言。
template<class Run> void RunUiStage(const char* phase, Run&& run) {
    fatal_phase=phase;
    const auto started=std::chrono::steady_clock::now();
    std::cerr<<"UI begin: "<<phase<<'\n';
    run();
    const auto elapsed=std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now()-started).count();
    std::cerr<<"UI done: "<<phase<<" elapsed_ms="<<elapsed<<'\n';
}

LONG WINAPI FatalNativeException(EXCEPTION_POINTERS* exception) {
    const auto* record=exception?exception->ExceptionRecord:nullptr;
    std::fprintf(stderr,"UI native exception phase=%s code=0x%08lx address=%p\n",fatal_phase,
        record?record->ExceptionCode:0,record?record->ExceptionAddress:nullptr);
    void* frames[32]{};USHORT count=0;
    if(record)frames[count++]=record->ExceptionAddress;
    count+=CaptureStackBackTrace(0,static_cast<DWORD>(32-count),frames+count,nullptr);
    for(USHORT i=0;i<count;++i){HMODULE module=nullptr;GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,reinterpret_cast<LPCWSTR>(frames[i]),&module);wchar_t path[MAX_PATH]{};GetModuleFileNameW(module,path,MAX_PATH);const auto name=wcsrchr(path,L'\\');std::fprintf(stderr,"UI native stack[%u]=%p module=%ls base=%p rva=0x%llx\n",i,frames[i],name?name+1:path,module,static_cast<unsigned long long>(reinterpret_cast<uintptr_t>(frames[i])-reinterpret_cast<uintptr_t>(module)));}
    std::fflush(stderr);
    // 仅记录，继续系统异常分派，绝不把访问异常改成通过。
    return EXCEPTION_EXECUTE_HANDLER;
}
void FatalAbort(int) {
    std::fprintf(stderr,"UI fatal abort phase=%s thread=%lu\n",fatal_phase,GetCurrentThreadId());
    void* frames[32]{};const auto count=CaptureStackBackTrace(0,32,frames,nullptr);
    for(USHORT i=0;i<count;++i){HMODULE module=nullptr;GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,reinterpret_cast<LPCWSTR>(frames[i]),&module);wchar_t path[MAX_PATH]{};GetModuleFileNameW(module,path,MAX_PATH);const auto name=wcsrchr(path,L'\\');std::fprintf(stderr,"UI fatal stack[%u]=%p module=%ls base=%p rva=0x%llx\n",i,frames[i],name?name+1:path,module,static_cast<unsigned long long>(reinterpret_cast<uintptr_t>(frames[i])-reinterpret_cast<uintptr_t>(module)));}
    std::fflush(stderr);std::_Exit(134);
}
// 安装测试进程专用 abort/异常诊断，输出当前阶段以定位原生退出；只为本测试诊断，不改变产品业务错误契约。
void InstallFatalDiagnostics() {
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    SetUnhandledExceptionFilter(FatalNativeException);
    // 仅测试进程：异常仍失败退出，诊断写入 CTest 日志，不再等待运行库交互弹窗。
    _set_abort_behavior(0,_WRITE_ABORT_MSG|_CALL_REPORTFAULT);
#ifdef _DEBUG
    for(int kind:{_CRT_WARN,_CRT_ERROR,_CRT_ASSERT}){_CrtSetReportMode(kind,_CRTDBG_MODE_FILE);_CrtSetReportFile(kind,_CRTDBG_FILE_STDERR);}
#endif
    std::signal(SIGABRT,FatalAbort);
    std::set_terminate([]{
        std::fprintf(stderr,"UI terminate phase=%s\n",fatal_phase);
        if(const auto error=std::current_exception())try{std::rethrow_exception(error);}catch(const std::exception& exception){std::fprintf(stderr,"UI exception: %s\n",exception.what());}catch(...){std::fprintf(stderr,"UI exception: unknown\n");}
        std::abort();
    });
}
void Check(bool ok, const char* message) {
    if (!ok) { std::cerr << message << '\n'; std::exit(1); }
}

RECT Bounds(HWND child, HWND parent) {
    RECT rect{};
    GetWindowRect(child, &rect);
    MapWindowPoints(HWND_DESKTOP, parent, reinterpret_cast<POINT*>(&rect), 2);
    return rect;
}

void CheckActions(HWND view, HWND app) {
    using namespace cred::ui;
    std::vector<int> actions = {IDM_OPEN_CRED_FOLDER, IDM_GIT_HELPER};
    if (GetDlgItem(view, IDM_PERMISSIONS)) actions.push_back(IDM_PERMISSIONS);
    if (GetDlgItem(view, IDM_GATEWAY)) actions.push_back(IDM_GATEWAY);
    for (int id : actions) {
        HWND button = GetDlgItem(view, id);
        Check(button != nullptr, "App action missing");
        SendMessageW(view, WM_COMMAND, MAKEWPARAM(id, BN_CLICKED), reinterpret_cast<LPARAM>(button));
        MSG command{};
        Check(PeekMessageW(&command, app, WM_COMMAND, WM_COMMAND, PM_REMOVE) && LOWORD(command.wParam) == id,
              "App action must route to main window");
    }
}

int MaskedSecretCount(HWND detail) {
    using namespace cred::ui;
    int count = 0;
    for (int i = 0; GetDlgItem(detail, kDetailEditBase + i); ++i) {
        HWND show = GetDlgItem(detail, kDetailShowBase + i);
        if (!show || !IsWindowEnabled(show)) continue;
        if (cred::ui::controls::ReadText(GetDlgItem(detail, kDetailEditBase + i)) ==
            L"••••••") {
            ++count;
        }
    }
    return count;
}

// 先按集合定位，再设置 ListView 选择并发送通知，让实际页面渲染详情；不能直接改 State 伪造选中后的 UI。
void SelectCollectionRow(HWND view, HWND table, const std::string& collection,
                         int row) {
    using namespace cred::ui;
    Check(SelectFolderCollection(view,collection),"Collection selection failed");
    ListView_SetItemState(table, row, LVIS_SELECTED | LVIS_FOCUSED,
                          LVIS_SELECTED | LVIS_FOCUSED);
    NMLISTVIEW change{};
    change.hdr.hwndFrom = table;
    change.hdr.code = LVN_ITEMCHANGED;
    change.iItem = row;
    SendMessageW(view, WM_NOTIFY, 0, reinterpret_cast<LPARAM>(&change));
}

bool g_network_dialog_checked = false;
bool g_network_overview_only = false;

void CALLBACK CheckNetworkDialog(HWND, UINT, UINT_PTR, DWORD) {
    HWND dialog = FindUiWindow(L"CredLedgerNetworkDialog", nullptr);
    if (!dialog) return;
    TestWindowDpi(dialog);
    HWND list = GetDlgItem(dialog, 12001);
    HWND status = GetDlgItem(dialog, 12005);
    HWND open = GetDlgItem(dialog, 12006);
    Check(list && status && open, "Network dialog controls missing");
    if (g_network_overview_only) {
        Check(ListView_GetItemCount(list) == 0 && !IsWindowEnabled(open),
              "Overview-only network must not invent endpoint rows");
        Check(cred::ui::controls::ReadText(GetDlgItem(dialog, 12010)) == L"demo-node" &&
                  IsWindowEnabled(GetDlgItem(dialog, 12012)) &&
                  IsWindowEnabled(GetDlgItem(dialog, 12013)),
              "Overview-only network should still expose hostname/domains Copy");
        g_network_dialog_checked = true;
        SendMessageW(dialog, WM_CLOSE, 0, 0);
        return;
    }
    Check(Bounds(list, dialog).bottom <= Bounds(status, dialog).top,
          "Network status overlaps endpoint list");
    Check(IsWindowEnabled(open), "HTTP URL should enable Open URL");
    ListView_SetItemState(list, 1, LVIS_SELECTED | LVIS_FOCUSED,
                          LVIS_SELECTED | LVIS_FOCUSED);
    Check(!IsWindowEnabled(open), "SSH URL must disable Open URL");
    ListView_SetItemState(list, 2, LVIS_SELECTED | LVIS_FOCUSED,
                          LVIS_SELECTED | LVIS_FOCUSED);
    Check(!IsWindowEnabled(open), "Address must disable Open URL");
    ListView_SetItemState(list, 0, LVIS_SELECTED | LVIS_FOCUSED,
                          LVIS_SELECTED | LVIS_FOCUSED);
    Check(IsWindowEnabled(open), "Returning to HTTP URL must enable Open URL");
    Check(cred::ui::controls::ReadText(GetDlgItem(dialog, 12010)) == L"demo-node",
          "Top-level hostname missing");
    Check(cred::ui::controls::ReadText(GetDlgItem(dialog, 12011)) == L"demo.example\r\nother.example",
          "Top-level domains missing");
    Check(cred::ui::controls::ReadText(GetDlgItem(dialog, 12014)).find(L"fixture-import") != std::wstring::npos,
          "Network source missing");
    Check(cred::ui::controls::ReadText(GetDlgItem(dialog, 12015)).find(L"https://example.com") != std::wstring::npos,
          "Structured endpoint details missing");
    const int expanded_bottom = Bounds(list, dialog).bottom;
    SendMessageW(dialog, WM_COMMAND, 12016, 0);
    Check(!(GetWindowLongPtrW(GetDlgItem(dialog, 12015), GWL_STYLE) & WS_VISIBLE) &&
              Bounds(list, dialog).bottom > expanded_bottom,
          "Collapsing details must give space to the list");
    SendMessageW(dialog, WM_COMMAND, 12016, 0);
    Check(GetWindowLongPtrW(GetDlgItem(dialog, 12015), GWL_STYLE) & WS_VISIBLE,
          "Expanding details failed");
    SetWindowTextW(GetDlgItem(dialog, 12007), L"192.0.2.1");
    Check(ListView_GetItemCount(list) == 1 && !IsWindowEnabled(open),
          "Filtered selection must map to address, not the original URL row");
    SetWindowTextW(GetDlgItem(dialog, 12007), L"no-matches");
    Check(ListView_GetItemCount(list) == 0 && !IsWindowEnabled(open) &&
              !IsWindowEnabled(GetDlgItem(dialog, 12002)) &&
              !IsWindowEnabled(GetDlgItem(dialog, 12003)) &&
              cred::ui::controls::ReadText(GetDlgItem(dialog, 12015)).empty(),
          "Empty filter must clear details and disable actions");
    SetWindowTextW(GetDlgItem(dialog, 12007), L"");
    HWND kinds = GetDlgItem(dialog, 12009);
    SendMessageW(kinds, CB_SETCURSEL, 2, 0); // service
    SendMessageW(dialog, WM_COMMAND, MAKEWPARAM(12009, CBN_SELCHANGE), reinterpret_cast<LPARAM>(kinds));
    Check(ListView_GetItemCount(list) == 1 && !IsWindowEnabled(open), "Kind filter failed");
    g_network_dialog_checked = true;
    SendMessageW(dialog, WM_CLOSE, 0, 0);
}

void TestNetworkDialog(HWND app) {
    nlohmann::json row = {
        {"network", {{"hostname", "demo-node"},
                     {"domains", {"demo.example", "other.example"}},
                     {"source", "fixture-import"}, {"observed_at", "2026-11-15T04:00:00Z"},
                     {"endpoints", {
            {{"kind", "url"}, {"url", "https://example.com"}},
            {{"kind", "service"}, {"url", "ssh://example.com:22"}},
            {{"kind", "address"}, {"address", "192.0.2.1"}}
        }}}}
    };
    const UINT_PTR timer = SetTimer(nullptr, 0, 20, CheckNetworkDialog);
    Check(timer != 0, "Network dialog test timer failed");
    cred::ui::ShowNetworkDialog(app, "demo", row);
    KillTimer(nullptr, timer);
    Check(g_network_dialog_checked, "Network dialog was not checked");
    g_network_overview_only = true;
    g_network_dialog_checked = false;
    row["network"].erase("endpoints");
    const UINT_PTR overview_timer = SetTimer(nullptr, 0, 20, CheckNetworkDialog);
    Check(overview_timer != 0, "Overview test timer failed");
    cred::ui::ShowNetworkDialog(app, "demo-overview", row);
    KillTimer(nullptr, overview_timer);
    Check(g_network_dialog_checked, "Overview-only network was not checked");
    g_network_overview_only = false;
}

HHOOK g_confirmation_hook = nullptr;
int g_confirmation_result = IDCANCEL;
bool g_set_model_restriction = false;
bool g_narrow_scope = false;
bool g_create_human = false;
std::wstring g_permission_prompt;
int g_permanent_result=IDCANCEL;
int g_permanent_confirmations=0;
bool g_paste_error=false;
bool IsPasteWarning(HWND window){
    bool warning=false;EnumChildWindows(window,[](HWND child,LPARAM data)->BOOL{
        if(cred::ui::controls::ReadText(child).find(L"Clipboard text is unavailable, empty or too large.")!=std::wstring::npos)*reinterpret_cast<bool*>(data)=true;return TRUE;
    },reinterpret_cast<LPARAM>(&warning));return warning;
}
void CALLBACK PasteWarningTimer(HWND,UINT,UINT_PTR,DWORD){
    EnumThreadWindows(GetCurrentThreadId(),[](HWND window,LPARAM)->BOOL{
        if(IsWindowVisible(window)&&IsPasteWarning(window)){g_paste_error=true;std::cerr<<"Synthetic paste warning detected; dispatching OK button\n";SendMessageW(GetDlgItem(window,IDOK),BM_CLICK,0,0);}return TRUE;
    },0);
}
LRESULT CALLBACK ConfirmPasteHook(int code, WPARAM wp, LPARAM lp) {
    if (code == HCBT_ACTIVATE) {
        HWND window = reinterpret_cast<HWND>(wp);
        wchar_t name[512]{};
        GetWindowTextW(window,name,512);
        if(std::wstring(name)==cred::ui::locale::Get(L"ui.paste_secret")&&IsPasteWarning(window)){g_paste_error=true;PostMessageW(GetDlgItem(window,IDOK),BM_CLICK,0,0);return 0;}
        if(std::wstring(name)==cred::ui::locale::Get(L"ui.confirm_permanent_validity")) {
            ++g_permanent_confirmations;PostMessageW(window,WM_COMMAND,g_permanent_result,0);
        }
        if(std::wstring(name)==cred::ui::locale::Get(L"ui.confirm_issue")||std::wstring(name)==cred::ui::locale::Get(L"ui.confirm_renewal")) {
            g_permission_prompt.clear();
            EnumChildWindows(window,[](HWND child,LPARAM)->BOOL {
                g_permission_prompt+=cred::ui::controls::ReadText(child)+L"\n";return TRUE;
            },0);
        }
        if (std::wstring(name)==cred::ui::locale::Get(L"编辑权限范围(Scope)")) {
            if (g_narrow_scope) {
                const auto only = [&](int id, const wchar_t* keep) {
                    HWND list = GetDlgItem(window, id);
                    for (int i = 0; i < ListView_GetItemCount(list); ++i) {
                        wchar_t text[256]{};
                        ListView_GetItemText(list, i, 0, text, 256);
                        ListView_SetCheckState(list, i, wcscmp(text, keep) == 0);
                    }
                };
                only(15001, L"proxy_exec");
                only(15002, L"demo.op");
                PostMessageW(window,WM_COMMAND,15005,0);
            } else {
                PostMessageW(window,WM_COMMAND,IDOK,0);
            }
        }
        if (std::wstring(name)==cred::ui::locale::Get(L"ui.model_restrictions")) {
            if (g_set_model_restriction) SetWindowTextW(GetDlgItem(window,13808),L"demo-model");
            PostMessageW(window,WM_COMMAND,IDOK,0);
        }
        if (std::wstring(name)==cred::ui::locale::Get(L"ui.human_permission")&&g_create_human) {
            // 示例集合顺序会变化；明确选择已有部署关系的虚构主体、设备和凭证。
            for(const auto& choice:std::vector<std::pair<int,const wchar_t*>>{{13801,L"demo-player"},{13802,L"Host-1"},{13805,L"demo-cred-gitea"}}){
                const auto combo=GetDlgItem(window,choice.first);bool found=false;
                for(int i=0;i<SendMessageW(combo,CB_GETCOUNT,0,0);++i){
                    wchar_t label[1024]{};SendMessageW(combo,CB_GETLBTEXT,i,reinterpret_cast<LPARAM>(label));
                    if(std::wstring(label).rfind(choice.second,0)==0){SendMessageW(combo,CB_SETCURSEL,i,0);found=true;break;}
                }
                Check(found,"Human permission test must select an active, placed synthetic scope");
            }
            SetWindowTextW(GetDlgItem(window,13803),L"demo-human-run");
            PostMessageW(window,WM_COMMAND,IDOK,0);
        }
        if (std::wstring(name)==cred::ui::locale::Get(L"ui.paste_secret") ||
            std::wstring(name)==cred::ui::locale::Get(L"ui.confirm_issue") || std::wstring(name)==cred::ui::locale::Get(L"ui.confirm_renewal") ||
            std::wstring(name)==cred::ui::locale::Get(L"ui.revoke") || std::wstring(name)==cred::ui::locale::Get(L"ui.narrow_models_ba61c232") ||
            std::wstring(name)==cred::ui::locale::Get(L"ui.confirm_human_permission")) {
            PostMessageW(window, WM_COMMAND, g_confirmation_result, 0);
            if(std::wstring(name)==cred::ui::locale::Get(L"ui.confirm_human_permission")&&g_confirmation_result==IDCANCEL)PostMessageW(cred::ui::ToolLayer::Current(),WM_COMMAND,IDCANCEL,0);
        }
    }
    return CallNextHookEx(g_confirmation_hook, code, wp, lp);
}

void CALLBACK InternalStepTimer(HWND,UINT,UINT_PTR,DWORD){
    const auto step=cred::ui::ToolLayer::Current();
    if(step&&(GetWindowLongPtrW(step,GWL_STYLE)&WS_CHILD)&&g_confirmation_hook&&!GetPropW(step,L"CredTestStepDriven")){
        SetPropW(step,L"CredTestStepDriven",reinterpret_cast<HANDLE>(1));
        ConfirmPasteHook(HCBT_ACTIVATE,reinterpret_cast<WPARAM>(step),0);
    }
}
LRESULT CALLBACK DraftTestHook(int code,WPARAM wp,LPARAM lp){
    if(code==HCBT_ACTIVATE){wchar_t title[128]{};GetWindowTextW(reinterpret_cast<HWND>(wp),title,128);
        if(std::wstring(title)==cred::ui::locale::Text(L"ui.unsaved_draft"))PostMessageW(reinterpret_cast<HWND>(wp),WM_COMMAND,IDNO,0);
    }return CallNextHookEx(nullptr,code,wp,lp);
}
// 用合成剪贴板文本和确认 hook 覆盖取消/错误/成功路径；测试可能实际占用系统剪贴板，内容不是生产秘密。
void TestSecretPaste(HWND app) {
    // 粘贴测试的外部失败必须明确退出，不能卡在同标题的单按钮警告框。
    g_paste_error=false;const auto warning_timer=SetTimer(nullptr,0,20,PasteWarningTimer);
    HWND edit = CreateWindowExW(0, L"EDIT", L"original",
        WS_CHILD | ES_PASSWORD | ES_AUTOHSCROLL, 0, 0, 100, 24,
        app, nullptr, GetModuleHandleW(nullptr), nullptr);
    Check(edit != nullptr, "Paste test edit creation failed");
    g_confirmation_hook = SetWindowsHookExW(WH_CBT, ConfirmPasteHook, nullptr, GetCurrentThreadId());
    Check(g_confirmation_hook != nullptr, "Paste confirmation hook failed");
    g_confirmation_result = IDCANCEL;
    Check(!cred::ui::controls::PasteSecretFromClipboard(app, edit) &&
              cred::ui::controls::ReadText(edit) == L"original",
          "Cancel must preserve the old secret without reading clipboard");
    // 稳定触发单按钮错误提示：必须返回失败并保留原值，而不是挂起或吞掉错误。
    Check(OpenClipboard(app)!=FALSE,"Synthetic empty clipboard setup failed");Check(EmptyClipboard()!=FALSE,"Synthetic empty clipboard preparation failed");CloseClipboard();
    g_confirmation_result=IDOK;Check(!cred::ui::controls::PasteSecretFromClipboard(app,edit)&&g_paste_error&&cred::ui::controls::ReadText(edit)==L"original","Empty clipboard must fail explicitly and preserve the original secret");g_paste_error=false;
    unsigned long sequence = 0;
    std::string error;
    Check(cred::clipboard_write_text("FICTIONAL-PASTE-SECRET", sequence, error), "Synthetic clipboard write failed");
    g_confirmation_result = IDOK;
    const auto before_sequence=GetClipboardSequenceNumber();const auto clipboard_owner=GetClipboardOwner();
    const bool pasted=cred::ui::controls::PasteSecretFromClipboard(app,edit);
    if(!pasted)std::cerr<<"Synthetic paste failed: warning="<<g_paste_error<<" written_sequence="<<sequence<<" before="<<before_sequence<<" after="<<GetClipboardSequenceNumber()<<" owner="<<clipboard_owner<<" open_window="<<GetOpenClipboardWindow()<<"\n";
    Check(pasted&&!g_paste_error,"Confirmed synthetic paste failed (see clipboard sequence diagnostics)");
    Check(cred::ui::controls::ReadText(edit) == L"FICTIONAL-PASTE-SECRET" &&
              SendMessageW(edit, EM_GETPASSWORDCHAR, 0, 0) != 0,
          "Pasted secret must stay masked");
    cred::clipboard_clear_if_sequence(sequence);
    UnhookWindowsHookEx(g_confirmation_hook);
    g_confirmation_hook = nullptr;
    KillTimer(nullptr,warning_timer);DestroyWindow(edit);
}

// 只写虚构文本，不读取已有剪贴板正文；另一线程只持锁，模拟外部应用短暂占用。
void TestClipboardRetry(HWND owner) {
    using namespace cred::ui;
    cred::FolderLoad load;load.ok=true;
    const auto view=CreateFolderView(owner,load);
    Check(view!=nullptr,"Synthetic clipboard view failed");
    auto* state=reinterpret_cast<folder::FolderViewState*>(GetWindowLongPtrW(view,GWLP_USERDATA));
    unsigned long sequence=0;std::string error;
    Check(cred::clipboard_write_text("FICTIONAL-RETRY-SECRET",sequence,error,owner),"Synthetic retry clipboard write failed");
    TrackFolderClipboard(view,sequence,true,L"Synthetic retry");
    const auto ready=CreateEventW(nullptr,TRUE,FALSE,nullptr),release=CreateEventW(nullptr,TRUE,FALSE,nullptr);
    Check(ready&&release,"Clipboard contention events failed");
    bool opened=false;
    std::thread holder([&]{
        // nullptr 与被测函数使用相同打开窗口身份，无法模拟独立应用的锁；持锁线程必须拥有自己的 HWND。
        const auto lock_window=CreateWindowExW(0,L"STATIC",L"Synthetic clipboard lock",0,0,0,0,0,HWND_MESSAGE,nullptr,GetModuleHandleW(nullptr),nullptr);
        opened=lock_window&&OpenClipboard(lock_window)!=FALSE;SetEvent(ready);
        if(opened){WaitForSingleObject(release,5000);CloseClipboard();}
        if(lock_window)DestroyWindow(lock_window);
    });
    const bool arrived=WaitForSingleObject(ready,5000)==WAIT_OBJECT_0;
    const bool platform_refused=arrived&&opened&&!cred::clipboard_clear_if_sequence(sequence);
    const auto blocked=arrived&&opened?SendMessageW(view,kFolderClearClipboardMessage,0,0):0;
    const bool retained=state->clipboard_sequence==sequence&&state->clipboard_remaining==1;
    SetEvent(release);holder.join();CloseHandle(ready);CloseHandle(release);
    if(!(arrived&&opened&&platform_refused&&blocked==-1&&retained))
        std::cerr<<"Clipboard contention diagnostics: arrived="<<arrived<<" opened="<<opened
            <<" platform_refused="<<platform_refused<<" view_result="<<blocked<<" retained="<<retained
            <<" expected_sequence="<<sequence<<" tracked_sequence="<<state->clipboard_sequence
            <<" current_sequence="<<cred::clipboard_sequence()<<" countdown="<<state->clipboard_remaining<<'\n';
    Check(arrived&&opened&&platform_refused&&blocked==-1&&retained,"Clipboard contention must fail without losing the pending sequence or retry state");
    // 不手动发 WM_TIMER：真实计时器必须在占用解除后自行完成清理。
    WaitUi([&]{return state->clipboard_sequence==0;},"Pending clipboard timer did not retry after contention ended");
    Check(state->clipboard_remaining==0&&!IsClipboardFormatAvailable(CF_UNICODETEXT),"Successful retry must clear fictional text and pending countdown");

    Check(cred::clipboard_write_text("FICTIONAL-STALE-SECRET",sequence,error,owner),"Synthetic stale clipboard write failed");
    TrackFolderClipboard(view,sequence,true,L"Synthetic stale");
    unsigned long replacement=0;
    Check(cred::clipboard_write_text("FICTIONAL-EXTERNAL-REPLACEMENT",replacement,error,owner),"Synthetic replacement clipboard write failed");
    Check(replacement!=sequence&&!cred::clipboard_clear_if_sequence(sequence),"Stale platform clear must refuse a newer clipboard version");
    Check(SendMessageW(view,kFolderClearClipboardMessage,0,0)==0&&state->clipboard_sequence==0&&
        state->clipboard_remaining==0&&cred::clipboard_sequence()==replacement&&IsClipboardFormatAvailable(CF_UNICODETEXT),
        "External replacement must stay intact while obsolete tracking is discarded");
    // 系统可能在写入后短暂持有剪贴板；仅重试同一版本的清理，不读取或删除后来写入的内容。
    WaitUi([&]{return cred::clipboard_clear_if_sequence(replacement);},"Synthetic replacement cleanup failed");
    DestroyWindow(view);
}

bool g_api_checked = false;
bool g_focused_editors = false;
void CALLBACK CheckServiceApi(HWND, UINT, UINT_PTR, DWORD) {
    HWND dialog = FindUiWindow(L"CredLedgerServiceApiDialog", nullptr);
    if (!dialog) return;
    if(!g_focused_editors)TestWindowDpi(dialog);
    SetWindowTextW(GetDlgItem(dialog, 12508), L"invalid");
    SendMessageW(dialog, WM_COMMAND, 12512, 0);
    Check(cred::ui::controls::ReadText(GetDlgItem(dialog, 12531)).find(L"Please correct") != std::wstring::npos,
          "Service API validation must show an inline error");
    Check(cred::ui::controls::ReadText(GetDlgItem(dialog, 12508)) == L"invalid",
          "Service API validation must preserve input");
    SendMessageW(dialog, WM_COMMAND, 12511, 0);
    SetWindowTextW(GetDlgItem(dialog, 12508), L"262144");
    SendMessageW(dialog, WM_COMMAND, 12512, 0);
    Check(cred::ui::controls::ReadText(GetDlgItem(dialog, 12531)).find(L"Valid") != std::wstring::npos,
          "OpenAI preset should validate inline without a network request");
    g_api_checked = true;
    SendMessageW(dialog, WM_COMMAND, IDCANCEL, 0);
}

void TestServiceApi(HWND app) {
    cred::FolderRow service;
    service.obj = {{"id", "svc-demo"}, {"name", "Demo"},
        {"network", {{"endpoints", {{{"id", "ep-demo"}, {"kind", "url"},
                                      {"url", "https://example.com/v1"}}}}}}};
    nlohmann::json result;
    const UINT_PTR timer = SetTimer(nullptr, 0, 20, CheckServiceApi);
    Check(timer != 0, "Service API timer failed");
    Check(!cred::ui::ShowServiceApiDialog(app, service, result, {}), "Cancel should not save API config");
    KillTimer(nullptr, timer);
    Check(g_api_checked, "Service API dialog was not checked");
}

bool g_record_checked = false;
void CALLBACK CheckRecordEditor(HWND, UINT, UINT_PTR, DWORD) {
    HWND dialog = FindUiWindow(L"CredLedgerCredRecordDialog", nullptr);
    if (!dialog) return;
    if(!g_focused_editors)TestWindowDpi(dialog);
    // 按实际控件与键盘顺序验证，契约分组使用动态 ID，不能假定旧版连续编号。
    std::vector<HWND> fields;
    int secrets=0,pastes=0,children=0;
    for(auto child=GetWindow(dialog,GW_CHILD);child;child=GetWindow(child,GW_HWNDNEXT)) {
        ++children;wchar_t type[32]{};GetClassNameW(child,type,32);
        if(wcscmp(type,L"Button")==0) {
            const auto text=cred::ui::controls::ReadText(child);
            if(text.rfind(L"▶ ",0)==0)SendMessageW(dialog,WM_COMMAND,MAKEWPARAM(GetDlgCtrlID(child),BN_CLICKED),reinterpret_cast<LPARAM>(child));
            if(text==cred::ui::locale::Text(L"ui.paste")) {
                Check((GetWindowLongPtrW(child,GWL_STYLE)&WS_TABSTOP)!=0,"Secret Paste must be keyboard accessible");++pastes;
            }
        }
        if(wcscmp(type,L"Edit")==0||wcscmp(type,L"ComboBox")==0) {
            fields.push_back(child);
            const auto style=GetWindowLongPtrW(child,GWL_STYLE);
            if((style&ES_PASSWORD)&&!(style&ES_READONLY))++secrets;
        }
    }
    Check(secrets>0&&pastes==secrets,"Record editor must expose Paste for each editable secret");
    // 类型条件不适用的字段仍有 HWND，但不会参与展示；以滚动可见集合检验键盘可达性。
    std::set<HWND> displayed;
    SendMessageW(dialog,WM_VSCROLL,SB_TOP,0);
    for(int step=0;step<3000;++step) {
        for(auto field:fields)if(IsWindowVisible(field)&&IsWindowEnabled(field))displayed.insert(field);
        const int position=GetScrollPos(dialog,SB_VERT);
        SendMessageW(dialog,WM_VSCROLL,SB_LINEDOWN,0);
        if(GetScrollPos(dialog,SB_VERT)==position)break;
    }
    SendMessageW(dialog,WM_VSCROLL,SB_TOP,0);
    const auto first=std::find_if(fields.begin(),fields.end(),[](HWND field){return IsWindowVisible(field)&&IsWindowEnabled(field);});
    Check(first!=fields.end(),"Record editor must expose an input");SetFocus(*first);
    std::set<HWND> visited;
    for(int step=0;step<children*2;++step) {
        const HWND focused=GetFocus();
        if(std::find(fields.begin(),fields.end(),focused)!=fields.end()) {
            Check(IsWindowVisible(focused),"Focused Record field must be visible");visited.insert(focused);
        }
        SendMessageW(focused,WM_KEYDOWN,VK_TAB,0);
        if(GetFocus()==*first)break;
    }
    Check(!displayed.empty()&&std::includes(visited.begin(),visited.end(),displayed.begin(),displayed.end()),"Record Tab must reach every displayed field, including scrolled fields");
    g_record_checked = true;
    SendMessageW(dialog, WM_COMMAND, IDCANCEL, 0);
}

// 同步模态调用内由 timer 驱动控件，保存回调只接收候选；取消和失败要保留原记录，不能按窗口关闭推断成功。
void TestRecordEditor(HWND app, const cred::FolderFile& file) {
    nlohmann::json result;
    const UINT_PTR timer = SetTimer(nullptr, 0, 20, CheckRecordEditor);
    Check(timer != 0, "Record editor test timer failed");
    Check(!cred::ui::ShowRecordDialog(app, file, file.contract,
              &file.current_rows.front().obj, result, {}), "Esc/Cancel must not save editor");
    KillTimer(nullptr, timer);
    Check(g_record_checked, "Record editor was not checked");
}

std::filesystem::path g_permission_folder;
bool g_permission_checked = false;
bool g_permission_invalid = false;
const cred::Grant& FindGrant(const cred::GrantStore& store, const std::string& id) {
    const auto found = std::find_if(store.grants.begin(), store.grants.end(), [&](const auto& g) { return g.issue.id == id; });
    Check(found != store.grants.end(), "Expected grant ID missing");
    return *found;
}
void SelectGrant(HWND dialog, const cred::GrantStore& store, const std::string& id) {
    const auto& grant = FindGrant(store, id);
    // The list is filtered: storage order is never a visible row index.
    const int filter=grant.has_revoke||grant.issue.expires_epoch<=static_cast<int64_t>(std::time(nullptr))?1:0;
    SendDlgItemMessageW(dialog,13025,CB_SETCURSEL,filter,0);
    SendMessageW(dialog,WM_COMMAND,MAKEWPARAM(13025,CBN_SELCHANGE),0);
    HWND list = GetDlgItem(dialog, 13001);
    int row=-1;
    for(int i=0;i<ListView_GetItemCount(list);++i){wchar_t text[256]{};ListView_GetItemText(list,i,7,text,256);if(cred::utf8_to_wide(id)==text)row=i;}
    Check(row>=0,"Requested grant must be present in the correct filter");
    ListView_SetItemState(list, -1, 0, LVIS_SELECTED);
    ListView_SetItemState(list, row, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
}
void CALLBACK CheckPermissions(HWND, UINT, UINT_PTR timer, DWORD) {
    HWND dialog = FindUiWindow(L"CredLedgerPermissionDialog", nullptr);
    if (!dialog) return;
    KillTimer(nullptr, timer);
    RECT permission_client{};cred::ui::theme::ClientRect(dialog,&permission_client);
    for(int id:{13011,13012,13013,13014,13015,13016}) {
        const RECT row=Bounds(GetDlgItem(dialog,id),dialog);
        Check(row.top>=0&&row.bottom<=permission_client.bottom,
              "Permission bottom action row must remain within the declared scrollable content");
    }
    const auto session=reinterpret_cast<cred::ui::WorkspaceSession*>(GetPropW(GetAncestor(dialog,GA_ROOTOWNER),L"CredWorkspaceSession"));
    Check(session!=nullptr,"Permission tests require an isolated workspace session");
    const auto path=session->options.permissions_directory;
    if (g_permission_invalid) {
        Check(IsWindowVisible(GetDlgItem(dialog,13022)),"New permission editors must use their initial concepts preference");
        SendMessageW(dialog,WM_HELP,0,0);
        Check(IsWindowVisible(GetDlgItem(dialog,13022)),"Help must remain available for invalid grants");
        for (int id : {13011, 13012, 13013}) Check(!IsWindowEnabled(GetDlgItem(dialog, id)), "Invalid grants must disable writes");
        SendMessageW(dialog, WM_COMMAND, IDCANCEL, 0); return;
    }
    if (SendDlgItemMessageW(dialog, 13005, CB_GETCOUNT, 0, 0) <= 0)
        std::cerr << "Permission note: " << cred::wide_to_utf8(cred::ui::controls::ReadText(GetDlgItem(dialog, 13003))) << '\n';
    Check(SendDlgItemMessageW(dialog, 13005, CB_GETCOUNT, 0, 0) > 0, "Demo must produce planned permissions");
    Check(SendDlgItemMessageW(dialog,13005,CB_GETCURSEL,0,0)==CB_ERR && !IsWindowEnabled(GetDlgItem(dialog,13011)),
          "Candidate must require explicit selection before issuing");
    Check(GetDlgItem(dialog,13023)!=nullptr,"Permissions window must expose the allow-actions entry");
    Check(!IsWindowEnabled(GetDlgItem(dialog,13023)),
          "Allow-actions entry must require an explicitly selected candidate");
    Check(SendDlgItemMessageW(dialog,13004,CB_GETCOUNT,0,0)>0,"Agent demo must expose bindings");
    SendDlgItemMessageW(dialog,13004,CB_SETCURSEL,0,0);
    SendMessageW(dialog,WM_COMMAND,MAKEWPARAM(13004,CBN_SELCHANGE),0);
    Check(SendDlgItemMessageW(dialog,13005,CB_GETCURSEL,0,0)!=CB_ERR,
          "Selecting a binding must select its matching grant candidate");
    Check(IsWindowEnabled(GetDlgItem(dialog,13023)),
          "Allow-actions entry must be enabled once a candidate is selected");
    SendMessageW(dialog,WM_COMMAND,MAKEWPARAM(13005,CBN_SELCHANGE),0);
    Check(SendDlgItemMessageW(dialog,13004,CB_GETCURSEL,0,0)!=CB_ERR,
          "Selecting a candidate must keep the binding selector aligned");
    Check(IsWindowVisible(GetDlgItem(dialog,13022)),"First permission window must explain the four concepts");
    RECT expanded{},collapsed{};GetWindowRect(GetDlgItem(dialog,13001),&expanded);
    SendMessageW(dialog,WM_COMMAND,13021,0);
    GetWindowRect(GetDlgItem(dialog,13001),&collapsed);
    Check(!IsWindowVisible(GetDlgItem(dialog,13022))&&collapsed.bottom-collapsed.top>expanded.bottom-expanded.top,
          "Collapsing help must return space to the grant list");
    SendMessageW(dialog,WM_HELP,0,0);
    Check(IsWindowVisible(GetDlgItem(dialog,13022))&&GetFocus()==GetDlgItem(dialog,13022),"F1 help must reopen and focus the guide");
    SendMessageW(dialog,WM_COMMAND,13021,0);
    Check(GetFocus()==GetDlgItem(dialog,13021)&&cred::load_grants(path).grants.empty(),"Closing help must preserve focus and never issue grants");
    wchar_t candidate_label[4096]{};
    SendDlgItemMessageW(dialog,13005,CB_GETLBTEXT,0,reinterpret_cast<LPARAM>(candidate_label));
    for(const auto* field:{L"binding_id=",L"ai_id=",L"run_id=",L"device_id=",L"resource=",L"operations=",L"models="})
        Check(std::wstring(candidate_label).find(field)!=std::wstring::npos,"Candidate scope must be visible");
    Check(SendDlgItemMessageW(dialog,13006,CB_GETCOUNT,0,0)==15,"Duration presets/custom options incomplete");
    constexpr int64_t durations[]={900,3600,14400,28800,43200,86400,259200,604800,1209600,2592000,7776000,31536000};
    for(int i=0;i<12;++i) {
        SendDlgItemMessageW(dialog,13006,CB_SETCURSEL,i,0);int64_t expiry=0;bool permanent=false;
        Check(cred::ui::permission_duration::Expiry(dialog,13006,13020,100,40000000,expiry,permanent)&&
            expiry==100+durations[i]&&!permanent,"Preset duration must match requested interval");
    }
    for(int unit:{13,14}) {
        SendDlgItemMessageW(dialog,13006,CB_SETCURSEL,unit,0);
        SetWindowTextW(GetDlgItem(dialog,13020),L"2");int64_t expiry=0;bool permanent=false;
        Check(cred::ui::permission_duration::Expiry(dialog,13006,13020,100,40000000,expiry,permanent)&&
            expiry==100+2*(unit==13?3600:86400),"Custom hours/days must use correct unit");
        SetWindowTextW(GetDlgItem(dialog,13020),L"0");
        Check(!cred::ui::permission_duration::Expiry(dialog,13006,13020,100,40000000,expiry,permanent),"Zero custom interval must fail closed");
    }
    SendDlgItemMessageW(dialog,13006,CB_SETCURSEL,5,0);
    SendDlgItemMessageW(dialog,13005,CB_SETCURSEL,0,0);
    SendMessageW(dialog,WM_COMMAND,MAKEWPARAM(13005,CBN_SELCHANGE),0);
    const auto candidate_summary=cred::ui::controls::ReadText(GetDlgItem(dialog,13003));
    Check(candidate_summary.find(L"待签发摘要")!=std::wstring::npos&&candidate_summary.find(L"binding_id=")!=std::wstring::npos,
          "Candidate selection must include a plain language summary and exact scope");
    g_confirmation_hook = SetWindowsHookExW(WH_CBT, ConfirmPasteHook, nullptr, GetCurrentThreadId());
    Check(g_confirmation_hook != nullptr, "Grant confirmation hook failed");
    g_narrow_scope = true;
    std::cerr<<"Permission stage: narrow candidate scope\n";
    SendMessageW(dialog, WM_COMMAND, 13023, 0); // choose allowed actions
    g_narrow_scope = false;
    Check(cred::ui::controls::ReadText(GetDlgItem(dialog,13003)).find(
              L"actions=proxy_exec · operations=demo.op") != std::wstring::npos,
          "Main window must show the narrowed action/operation scope");
    if (SendDlgItemMessageW(dialog,13005,CB_GETCOUNT,0,0) > 1) {
        SendDlgItemMessageW(dialog,13005,CB_SETCURSEL,1,0);
        SendMessageW(dialog,WM_COMMAND,MAKEWPARAM(13005,CBN_SELCHANGE),0);
        Check(cred::ui::controls::ReadText(GetDlgItem(dialog,13003)).find(
                  L"actions=proxy_exec · operations=demo.op") == std::wstring::npos,
              "Changing candidate must clear the previously selected scope");
        SendDlgItemMessageW(dialog,13005,CB_SETCURSEL,0,0);
        SendMessageW(dialog,WM_COMMAND,MAKEWPARAM(13005,CBN_SELCHANGE),0);
        g_narrow_scope = true;
        SendMessageW(dialog, WM_COMMAND, 13023, 0);
        g_narrow_scope = false;
    }
    g_confirmation_result = IDCANCEL;
    std::cerr<<"Permission stage: issue cancellation and confirmation\n";
    SendMessageW(dialog, WM_COMMAND, 13011, 0); // issue
    Check(cred::load_grants(path).grants.empty(), "Cancel must not create a grant");
    g_confirmation_result = IDOK;
    SendMessageW(dialog, WM_COMMAND, 13011, 0);
    auto first = cred::load_grants(path);
    Check(first.ok && first.grants.size() == 1, "Confirmed issue must use grant writer");
    Check(IsWindowEnabled(GetDlgItem(dialog,13013)),
          "Revoke must be enabled after the issued grant is selected");
    const auto original = first.grants.front().issue;
    Check(original.actions == std::vector<std::string>{"proxy_exec"} &&
              original.constraints.operation_ids == std::vector<std::string>{"demo.op"},
          "Issued grant must use the actions/operations selected in the main window");
    wchar_t tip_text[2048]{};NMLVGETINFOTIPW tip{};
    tip.hdr.hwndFrom=GetDlgItem(dialog,13001);tip.hdr.idFrom=13001;tip.hdr.code=LVN_GETINFOTIPW;
    tip.iItem=0;tip.pszText=tip_text;tip.cchTextMax=2048;
    SendMessageW(dialog,WM_NOTIFY,13001,reinterpret_cast<LPARAM>(&tip));
    Check(std::wstring(tip_text).find(cred::utf8_to_wide(original.subject_id))!=std::wstring::npos&&
          std::wstring(tip_text).find(cred::utf8_to_wide(original.resource_id))!=std::wstring::npos,
          "Grant row tooltip must describe its own subject and resource");
    for(const auto* field:{L"grant_id=",L"binding_id=",L"ai_id=",L"run_id=",L"device_id=",L"operations=",L"models=",L"绑定到期上限",L"UTC"})
        Check(g_permission_prompt.find(field)!=std::wstring::npos,"Issue confirmation must show complete scope and local UTC offset");
    const auto success=cred::ui::controls::ReadText(GetDlgItem(dialog,13003));
    Check(SendDlgItemMessageW(dialog,13003,EM_GETLINECOUNT,0,0)>=4,"Success details must render as multiple lines");
    for(const auto* field:{L"grant_id=",L"binding_id=",L"run_id=",L"device_id=",L"operations=",L"models=",L"绑定上限",L"UTC"})
        Check(success.find(field)!=std::wstring::npos,"Success result must show complete issued scope");
    Check(success.find(cred::utf8_to_wide(original.id))!=std::wstring::npos&&
        ListView_GetNextItem(GetDlgItem(dialog,13001),-1,LVNI_SELECTED)==0,"New issue must be selected and identified in success result");
    NMHDR click{};click.hwndFrom=GetDlgItem(dialog,13001);click.idFrom=13001;click.code=NM_CLICK;
    SendMessageW(dialog,WM_NOTIFY,13001,reinterpret_cast<LPARAM>(&click));
    const auto selected_summary=cred::ui::controls::ReadText(GetDlgItem(dialog,13003));
    Check(selected_summary.find(L"所选授权摘要")!=std::wstring::npos&&
        selected_summary.find(cred::utf8_to_wide(original.id))!=std::wstring::npos,
        "Clicking an already selected grant must still show its readable summary");
    Check(std::find(original.actions.begin(), original.actions.end(), "read_secret") == original.actions.end(),
          "GUI must not grant AI secret extraction");
    g_narrow_scope = true;
    SendMessageW(dialog, WM_COMMAND, 13023, 0);
    g_narrow_scope = false;
    SendMessageW(dialog, WM_COMMAND, 13011, 0);
    Check(cred::load_grants(path).grants.size() == 1, "Duplicate active permission must not be issued");
    SendDlgItemMessageW(dialog, 13006, CB_SETCURSEL, 7, 0); // seven days
    g_confirmation_result = IDCANCEL;
    SendMessageW(dialog, WM_COMMAND, 13012, 0); // renew
    Check(cred::load_grants(path).grants.size() == 1, "Canceled renewal must not append");
    g_confirmation_result = IDOK;
    SendMessageW(dialog, WM_COMMAND, 13012, 0);
    auto renewed = cred::load_grants(path);
    Check(renewed.ok && renewed.grants.size() == 2, "Renewal must create a new grant");
    const auto& new_issue = renewed.grants[renewed.grants[0].issue.id == original.id ? 1 : 0].issue;
    Check(FindGrant(renewed, original.id).issue.event_id == original.event_id && new_issue.id != original.id &&
          new_issue.expires_epoch > original.expires_epoch && new_issue.actions == original.actions &&
          new_issue.constraints.operation_ids == original.constraints.operation_ids,
          "Renewal must preserve permissions and original event while extending expiry");
    SelectGrant(dialog, renewed, original.id);
    g_confirmation_result=IDCANCEL;
    SendMessageW(dialog,WM_COMMAND,13013,0);
    Check(cred::load_grants(path).event_count==2,"Canceled revocation must not append");
    g_confirmation_result=IDOK;
    SendMessageW(dialog, WM_COMMAND, 13013, 0); // revoke selected original
    auto revoked = cred::load_grants(path);
    Check(revoked.ok && FindGrant(revoked, original.id).has_revoke && !FindGrant(revoked, new_issue.id).has_revoke && revoked.event_count == 3,
          "Revoke must append an event for only the selected grant");
    Check(SendDlgItemMessageW(dialog,13025,CB_GETCURSEL,0,0)==1&&ListView_GetItemCount(GetDlgItem(dialog,13001))==1,
        "Revoke must select its result in history without confusing the active row");
    // Simulate a different writer after the dialog's read snapshot.
    auto external = new_issue;
    external.id = "grant-external-test"; external.event_id = "ev-external-test";
    cred::GrantWriteOptions options;
    options.grants = path; options.dry_run = false; options.expected_event_id = cred::load_grants(cred::grant_partition(path,external.execution_node_id)).tail_event_id;
    Check(cred::issue_grant(options, cred::grant_event_json(external)).applied, "Concurrent writer fixture failed");
    SelectGrant(dialog, revoked, new_issue.id);
    SendMessageW(dialog, WM_COMMAND, 13013, 0);
    auto conflict = cred::load_grants(path);
    Check(conflict.ok && conflict.event_count == 4 && !FindGrant(conflict, new_issue.id).has_revoke &&
          cred::ui::controls::ReadText(GetDlgItem(dialog, 13003)).find(L"cas_conflict") != std::wstring::npos,
          "Stale UI must report CAS conflict and preserve the other writer's events");
    SendMessageW(dialog,WM_COMMAND,13015,0); // refresh CAS
    SelectGrant(dialog,conflict,new_issue.id);
    g_set_model_restriction=true;g_confirmation_result=IDCANCEL;
    std::cerr<<"Permission stage: model restriction\n";
    SendMessageW(dialog,WM_COMMAND,13018,0);
    Check(cred::load_grants(path).event_count==4,"Canceled model restriction must leave grants unchanged");
    g_confirmation_result=IDOK;
    SendMessageW(dialog,WM_COMMAND,13018,0);
    const auto narrowed=cred::load_grants(path);
    Check(narrowed.ok&&narrowed.event_count==6&&FindGrant(narrowed,new_issue.id).has_revoke,
        "Model restriction must revoke old and issue new atomically");
    const auto restricted_it=std::find_if(narrowed.grants.begin(),narrowed.grants.end(),[](const auto& grant){
        return !grant.has_revoke&&grant.issue.constraints.models==std::vector<std::string>{"demo-model"};
    });
    Check(restricted_it!=narrowed.grants.end(),"Restricted replacement must exist");
    const auto& restricted=restricted_it->issue;
    Check(restricted.constraints.models==std::vector<std::string>{"demo-model"}&&restricted.expires_at==new_issue.expires_at,
        "Model restriction must retain expiry");
    g_set_model_restriction=false;
    SetWindowTextW(GetDlgItem(dialog,13009),L"demo-player");
    g_create_human=true;g_confirmation_result=IDCANCEL;
    std::cerr<<"Permission stage: human issuance\n";
    SendMessageW(dialog,WM_COMMAND,13019,0);
    Check(cred::load_grants(path).event_count==6,"Canceled human issue must not append");
    g_confirmation_result=IDOK;
    SendMessageW(dialog,WM_COMMAND,13019,0);
    const auto human_store=cred::load_grants(path);
    Check(human_store.ok&&human_store.event_count==7,"Human form must issue through dedicated writer");
    Check(std::any_of(human_store.grants.begin(),human_store.grants.end(),[](const auto& grant){
        return grant.issue.subject_type=="human"&&grant.issue.run_id=="demo-human-run"&&grant.issue.resource_type=="credential";
    }),"Human form must preserve subject/run/node/resource scope");
    g_create_human=false;
    SelectGrant(dialog,human_store,external.id);
    SendDlgItemMessageW(dialog,13006,CB_SETCURSEL,12,0);
    g_permanent_result=IDCANCEL;
    SendMessageW(dialog,WM_COMMAND,13012,0);
    Check(g_permanent_confirmations==1&&cred::load_grants(path).event_count==7,"Permanent second-confirm cancellation must not write");
    g_permanent_result=IDOK;
    SendMessageW(dialog,WM_COMMAND,13012,0);
    const auto permanent_store=cred::load_grants(path);
    Check(g_permanent_confirmations==2&&permanent_store.event_count==8,"Permanent request must require second confirmation");
    const auto permanent=std::find_if(permanent_store.grants.begin(),permanent_store.grants.end(),[](const auto& grant){
        return grant.issue.reason.find("permanent requested; capped by binding")!=std::string::npos;
    });
    Check(permanent!=permanent_store.grants.end(),"Permanent request must be recorded in grant event history");
    const int selected=ListView_GetNextItem(GetDlgItem(dialog,13001),-1,LVNI_SELECTED);
    wchar_t selected_id[256]{};if(selected>=0)ListView_GetItemText(GetDlgItem(dialog,13001),selected,7,selected_id,256);
    Check(selected>=0&&cred::utf8_to_wide(permanent->issue.id)==selected_id,"Renewal must select the newly issued grant");
    UnhookWindowsHookEx(g_confirmation_hook); g_confirmation_hook = nullptr;
    g_permission_checked = true;
    SendMessageW(dialog, WM_COMMAND, IDCANCEL, 0);
}
bool g_scope_checked = false;
void CALLBACK CheckGrantScope(HWND, UINT, UINT_PTR timer, DWORD) {
    HWND dialog = FindUiWindow(L"CredLedgerGrantScopeDialog", nullptr);
    if (!dialog) return;
    KillTimer(nullptr, timer);
    const auto only = [&](int id, const wchar_t* keep) {
        HWND list = GetDlgItem(dialog, id);
        const int count = ListView_GetItemCount(list);
        for (int i = 0; i < count; ++i) {
            wchar_t text[256]{};
            ListView_GetItemText(list, i, 0, text, 256);
            ListView_SetCheckState(list, i, wcscmp(text, keep) == 0);
        }
    };
    only(15001, L"proxy_exec");
    only(15002, L"http.request");
    SetWindowTextW(GetDlgItem(dialog, 15003), L"gpt-6-sol");
    SendMessageW(dialog, WM_COMMAND, 15005, 0);
    g_scope_checked = true;
}
void TestGrantScope(HWND app) {
    cred::GrantEvent ceiling;
    ceiling.actions = {"read_metadata", "proxy_exec"};
    ceiling.constraints.operation_ids = {"http.request", "mock.status"};
    ceiling.constraints.models = {"gpt-6-sol", "other-model"};
    cred::GrantEvent selected = ceiling;
    const UINT_PTR timer = SetTimer(nullptr, 0, 20, CheckGrantScope);
    Check(timer != 0, "Grant scope timer failed");
    Check(cred::ui::EditGrantScope(app, ceiling, selected), "Grant scope apply failed");
    KillTimer(nullptr, timer);
    Check(g_scope_checked, "Grant scope dialog was not checked");
    Check(selected.actions == std::vector<std::string>{"proxy_exec"},
          "Grant scope must narrow actions");
    Check(selected.constraints.operation_ids == std::vector<std::string>{"http.request"},
          "Grant scope must narrow operations");
    Check(selected.constraints.models == std::vector<std::string>{"gpt-6-sol"},
          "Grant scope must narrow models");
}
// 复制虚构凭证/授权后进行签发/撤销专项；确认框自动选择只代表测试动作，不代表用户实际批准生产授权。
void TestPermissions(HWND app, const std::filesystem::path& fixture) {
    g_permission_folder = std::filesystem::current_path() / ("round22-permission-test-" + std::to_string(GetCurrentProcessId()));
    std::filesystem::create_directories(g_permission_folder);
    std::filesystem::copy(fixture, g_permission_folder, std::filesystem::copy_options::recursive | std::filesystem::copy_options::overwrite_existing);
    const auto session=reinterpret_cast<cred::ui::WorkspaceSession*>(GetPropW(app,L"CredWorkspaceSession"));
    Check(session!=nullptr,"Permission tests require an isolated store");
    auto timer = SetTimer(nullptr, 0, 20, CheckPermissions);
    Check(timer != 0, "Permissions timer failed");
    Check(cred::ui::ShowPermissionDialog(app, g_permission_folder), "Permissions changes must be reported to parent");
    Check(g_permission_checked, "Permissions dialog was not checked");
    { std::ofstream invalid(session->options.permissions_directory/L"unscoped.jsonl"); invalid << "{invalid}"; }
    g_permission_invalid = true;
    timer = SetTimer(nullptr, 0, 20, CheckPermissions);
    Check(!cred::ui::ShowPermissionDialog(app, g_permission_folder), "Invalid grants must never be modified");
    std::filesystem::remove_all(g_permission_folder);
}
bool g_gateway_invalid = false;
bool g_gateway_checked = false;
void CALLBACK CheckGateway(HWND, UINT, UINT_PTR timer, DWORD) {
    HWND dialog = FindUiWindow(L"CredLedgerGatewayDialog", nullptr);
    if (!dialog) return;
    KillTimer(nullptr, timer);
    Check(!IsWindowEnabled(GetDlgItem(dialog,13205)) && !IsWindowEnabled(GetDlgItem(dialog,13206)),
          "Gateway controls must remain disabled before managed-task verification");
    HWND routes = GetDlgItem(dialog,13202);
    Check(ListView_GetItemCount(routes) == (g_gateway_invalid ? 0 : 1), "Gateway must project valid routes only");
    if (!g_gateway_invalid) {
        wchar_t text[512]{};
        ListView_GetItemText(routes,0,0,text,512);
        Check(std::wstring(text)==L"/cred/demo", "Gateway route prefix missing");
        Check(IsWindowVisible(routes), "Route list must be visible");
        for (HWND child=GetWindow(dialog,GW_CHILD); child;child=GetWindow(child,GW_HWNDNEXT))
            Check(cred::ui::controls::ReadText(child).find(L"GATEWAY-SECRET-SENTINEL")==std::wstring::npos,
                  "Gateway must never show placeholder or upstream secrets");
    }
    g_gateway_checked=true;
    SendMessageW(dialog,WM_COMMAND,IDCANCEL,0);
}
void TestGateway(HWND app) {
    const auto config=std::filesystem::current_path() / ("round22-gateway-test-"+std::to_string(GetCurrentProcessId())+".json");
    { std::ofstream out(config); out << R"({"v":3,"id":"ui-test","rev":1,"op":"create","updated_ts":"2026-11-25T00:00:00Z","folder":"fictional-demo-only","listen":"127.0.0.1:4010","routes":[{"prefix":"/cred/demo","subject_id":"demo-ai","service_id":"demo-service","credential_id":"demo-credential","binding_id":"demo-binding","run_id":"demo-run","node":"demo-node","placeholder":"GATEWAY-SECRET-SENTINEL","upstream_placeholder":"GATEWAY-SECRET-SENTINEL","enforce_auth":true}]})"; }
    auto timer=SetTimer(nullptr,0,20,CheckGateway); Check(timer!=0,"Gateway timer failed");
    cred::ui::ShowGatewayDialog(app,config);
    Check(g_gateway_checked,"Gateway UI was not checked");
    { std::ofstream out(config); out << R"({"v":3,"id":"ui-test","rev":1,"op":"create","updated_ts":"2026-11-25T00:00:00Z","listen":"0.0.0.0:4010","routes":[]})"; }
    g_gateway_invalid=true;
    timer=SetTimer(nullptr,0,20,CheckGateway); Check(timer!=0,"Invalid gateway timer failed");
    cred::ui::ShowGatewayDialog(app,config);
    std::filesystem::remove(config);
}
}

#include <objbase.h>
void TestOpt02EnglishNavigation();
// 先建立 STA COM 与诊断/测试 hook，再按参数选最小场景；ComScope 仅在初始化成功后 CoUninitialize。
int main(int argc, char** argv) {
    // 仅抑制本测试进程的系统错误对话框；异常仍由系统终止并保留失败退出码。
    SetErrorMode(SEM_NOGPFAULTERRORBOX|SEM_FAILCRITICALERRORS);
    InstallFatalDiagnostics();
    if(argc==2&&std::string(argv[1])=="--abort-probe"){fatal_phase="synthetic abort probe";std::abort();}
    const HRESULT com=CoInitializeEx(nullptr,COINIT_APARTMENTTHREADED);
    struct ComScope {HRESULT result;~ComScope(){if(SUCCEEDED(result))CoUninitialize();}} com_scope{com};
    SetTimer(nullptr,0,20,InternalStepTimer);
    SetWindowsHookExW(WH_CBT,DraftTestHook,nullptr,GetCurrentThreadId());
    using namespace cred::ui;
    theme::EnablePerMonitorDpi();
    if(argc==3&&std::string(argv[1])=="--jsonl-editors"){
        g_focused_editors=true;
        const auto load=cred::load_folder(std::filesystem::absolute(argv[2]));
        const auto* file=cred::find_folder_file(load,"credentials.jsonl");
        Check(load.ok&&file&&!file->current_rows.empty(),"Focused editors require fictional records");
        const auto owner=CreateTestAppWindow(GetModuleHandleW(nullptr));ShowWindow(owner,SW_SHOW);
        TestRecordEditor(owner,*file);TestServiceApi(owner);DestroyWindow(owner);
        std::cout<<"JSONL record/API editors passed; no DPI matrix executed.\n";return 0;
    }
    if(argc==3&&std::string(argv[1])=="--permission-forms"){
        g_focused_editors=true;
        const auto owner=CreateTestAppWindow(GetModuleHandleW(nullptr));ShowWindow(owner,SW_SHOW);
        TestGrantScope(owner);TestPermissions(owner,std::filesystem::absolute(argv[2]));DestroyWindow(owner);
        std::cout<<"Permission forms and issuance checks passed; no DPI matrix executed.\n";return 0;
    }
    if(argc==2&&std::string(argv[1])=="--pipeline-runtime"){
        extern void TestOpt04Runtime(HWND);const auto owner=CreateTestAppWindow(GetModuleHandleW(nullptr));
        TestOpt04Runtime(owner);DestroyWindow(owner);return 0;
    }
    if(argc==2&&std::string(argv[1])=="--proxy-lifecycle"){
        extern void TestOpt04Lifecycle();TestOpt04Lifecycle();return 0;
    }
    if(argc==3&&std::string(argv[1])=="--gateway-process"){
        extern void TestOpt04Process(const std::filesystem::path&);
        TestOpt04Process(std::filesystem::absolute(argv[2]));return 0;
    }
    if(argc==2&&std::string(argv[1])=="--focus-probe"){fatal_phase="bounded isolated DPI focus probe";const auto owner=CreateTestAppWindow(GetModuleHandleW(nullptr));ShowWindow(owner,SW_SHOW);TestDynamicDpi(owner);DestroyWindow(owner);return 0;}
    if(argc==2&&std::string(argv[1])=="--paste-probe"){const auto owner=CreateTestAppWindow(GetModuleHandleW(nullptr));ShowWindow(owner,SW_SHOW);TestSecretPaste(owner);DestroyWindow(owner);return 0;}
    if(argc==2&&std::string(argv[1])=="--clipboard-probe"){const auto owner=CreateTestAppWindow(GetModuleHandleW(nullptr));TestClipboardRetry(owner);DestroyWindow(owner);return 0;}
    if(argc==2&&std::string(argv[1])=="--round31-probe"){
        const auto fixture=SyntheticWorkspaceFolder();const auto load=cred::load_folder(fixture);
        Check(load.ok&&!load.files.empty(),"Round31 synthetic fixture must load");
        fatal_phase="isolated TestRound31Ui";const auto owner=CreateTestAppWindow(GetModuleHandleW(nullptr),fixture);
        TestRound31Ui(owner,load);DestroyWindow(owner);return 0;
    }
    if(argc==2&&std::string(argv[1])=="--opt02-probe"){
        const auto fixture=SyntheticWorkspaceFolder().parent_path()/L"opt02-probe-input";
        std::filesystem::copy(std::filesystem::path(CRED_TEST_FIXTURE_DIR),fixture,std::filesystem::copy_options::recursive);
        const auto load=cred::load_folder(fixture);Check(load.ok&&!load.files.empty(),"OPT-02 synthetic fixture must load");
        fatal_phase="isolated TestOpt02";const auto owner=CreateTestAppWindow(GetModuleHandleW(nullptr));
        TestOpt02(owner,load);DestroyWindow(owner);return 0;
    }
    // 同屏双语 smoke 只检查入口/导航/状态胶囊和设置，明确跳过尺寸与 DPI 矩阵；旧 --locale-en 会继续走更大范围。
    const bool bilingual_smoke=argc==2&&std::string(argv[1])=="--bilingual-smoke";
    if(bilingual_smoke||(argc==2&&std::string(argv[1])=="--locale-en")) {
        SetEnvironmentVariableW(L"CRED_UI_LANG",L"en-US");
        Check(locale::English(),"English locale must be selectable at process startup");
        Check(locale::CatalogValid(),"Every fixed UI translation must be nonempty English text");
        Check(std::wstring(locale::Get(L"ui.cancel_1924c5f9"))==L"取消 / Cancel","Catalog must translate fixed literals");
        Check(std::wstring(locale::Get(L"demo-unregistered-id"))==L"demo-unregistered-id","Unknown IDs must remain unchanged");
        Check(locale::Text(L"ui.cancel_1924c5f9")==L"取消 / Cancel","Fixed text must contain both Chinese and English regardless of the legacy language selector");
        cred::GrantEvent grant;grant.subject_id="demo-ai";grant.resource_type="credential";
        grant.resource_id="demo-resource";grant.actions={"proxy_exec"};grant.constraints.operation_ids={"http.request"};
        const auto text=DescribePermission(grant);
        Check(text.find(L"execute through CredLedger")!=std::wstring::npos&&text.find(L"http.request")!=std::wstring::npos,
              "English grant summary must translate words and preserve operation IDs");
        Check(std::wstring(PermissionConcepts()).find(L"Resource:")!=std::wstring::npos,"English concept help must be readable");
        fatal_phase="English shell creation";HWND app=CreateTestAppWindow(GetModuleHandleW(nullptr));
        Check(app!=nullptr,"English shell must be constructible");
        Check(!IsWindowVisible(app),"Shell creation must complete before the caller shows the window");
        HWND welcome=FindWindowExW(app,nullptr,L"CredLedgerWelcomeView",nullptr);
        Check(welcome&&controls::ReadText(GetDlgItem(welcome,IDM_OPEN_CRED_FOLDER))==locale::Text(L"ui.home_credentials")+L"\n"+locale::Text(L"ui.home_credentials_copy"),
              "English credential row must expose its translated title and description");
        Check(controls::ReadText(GetDlgItem(welcome,IDM_GATEWAY))==locale::Text(L"ui.home_relay")+L"\n"+locale::Text(L"ui.home_relay_copy"),"English relay row must expose its translated title and description");
        ShowWindow(app,SW_SHOW);
        SetWindowPos(app,nullptr,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE|SWP_SHOWWINDOW);
        if(!bilingual_smoke)TestOpt02Description(app);
        ValidateRect(welcome,nullptr);ValidateRect(GetDlgItem(welcome,kProxyToggle),nullptr);
        SendMessageW(welcome,kWorkspaceRefresh,FALSE,FALSE);
        Check(!GetUpdateRect(welcome,nullptr,FALSE)&&!GetUpdateRect(GetDlgItem(welcome,kProxyToggle),nullptr,FALSE),
            "Unchanged proxy polling must not invalidate the homepage or status capsule");
        SendMessageW(welcome,kWorkspaceRefresh,TRUE,TRUE);
        Check(controls::ReadText(GetDlgItem(welcome,kProxyToggle))==locale::Text(L"ui.proxy_toggle_pending")&&!IsWindowEnabled(GetDlgItem(welcome,kProxyToggle))&&GetUpdateRect(GetDlgItem(welcome,kProxyToggle),nullptr,FALSE),
            "Changed proxy state must repaint its capsule");
        ValidateRect(welcome,nullptr);ValidateRect(GetDlgItem(welcome,kProxyToggle),nullptr);
        SendMessageW(welcome,kWorkspaceRefresh,TRUE,TRUE);
        Check(!GetUpdateRect(welcome,nullptr,FALSE)&&!GetUpdateRect(GetDlgItem(welcome,kProxyToggle),nullptr,FALSE),
            "Repeated running/pending state must not schedule another homepage repaint");
        SendMessageW(welcome,kWorkspaceRefresh,FALSE,FALSE);
        SendMessageW(app,WM_COMMAND,IDM_GIT_HELPER,0);auto git=FindWindowExW(app,nullptr,L"CredLedgerCredFolderView",nullptr);
        Check(git&&IsWindowVisible(git)&&GetDlgItem(git,kFolderTable)&&!FindWindowExW(app,nullptr,L"CredLedgerCredGitHelper",nullptr)&&controls::ReadText(GetDlgItem(app,kWorkspaceBack))==locale::Text(L"ui.back"),"Bilingual Git list and common Back navigation missing");if(!bilingual_smoke)TestWindowDpi(git);
        fatal_phase="English proxy DPI";SendMessageW(app,WM_COMMAND,IDM_GATEWAY,0);auto proxy=FindWindowExW(app,nullptr,L"CredLedgerCredFolderView",nullptr);
        Check(proxy&&IsWindowVisible(proxy)&&GetDlgItem(proxy,kFolderOverview)&&!FindWindowExW(app,nullptr,L"CredLedgerGatewayDialog",nullptr)&&controls::ReadText(GetDlgItem(app,kWorkspaceBack))==locale::Text(L"ui.back"),"Bilingual proxy details and common Back navigation missing");if(!bilingual_smoke)TestWindowDpi(proxy);
        if(bilingual_smoke){
            for(int visit=0;visit<2;++visit){
                SendMessageW(app,WM_COMMAND,IDM_OPEN_CRED_FOLDER,0);
                Check(IsWindowVisible(GetDlgItem(app,kWorkspaceBack)),"Credential workspace must retain Back navigation");
                SendMessageW(app,WM_COMMAND,kWorkspaceHome,0);
                RECT home_bounds{};GetWindowRect(welcome,&home_bounds);MapWindowPoints(HWND_DESKTOP,app,reinterpret_cast<POINT*>(&home_bounds),2);
                Check(IsWindowVisible(welcome)&&!IsWindowVisible(GetDlgItem(app,kWorkspaceBack))&&home_bounds.top==0,
                    "Home after visiting credentials must hide Back and reserve no top navigation space");
            }
            SendMessageW(app,WM_COMMAND,IDM_PERMISSIONS,0);Check(!GetDlgItem(app,15804)&&controls::ReadText(GetDlgItem(app,IDM_PERMISSIONS))==locale::Text(L"ui.permissions_management")&&GetPropW(GetDlgItem(app,IDM_PERMISSIONS),L"CredCurrent"),"Bilingual permissions navigation must identify the current feature without a duplicate title");
            SendMessageW(app,WM_COMMAND,kWorkspaceSettings,0);const auto settings=FindWindowExW(app,nullptr,L"CredLedgerUserSettings",nullptr);Check(settings&&ListView_GetItemCount(GetDlgItem(settings,15908))==2&&controls::ReadText(GetDlgItem(settings,15903)).find(L"Edit preference")!=std::wstring::npos,"Bilingual settings entry missing");
            DestroyWindow(app);std::cout<<"Bilingual UI smoke passed; no size or DPI matrix executed.\n";return 0;
        }
        fatal_phase="English dynamic DPI";fatal_phase="TestDynamicDpi(app)";std::cerr<<"UI stage: "<<fatal_phase<<"\n";TestDynamicDpi(app);
        fatal_phase="English workspace navigation";TestOpt02EnglishNavigation();fatal_phase="English shell teardown";DestroyWindow(app);fatal_phase="English process teardown";
        return 0;
    }
    // 功能与布局分开运行，保留全部断言及各自90秒截止；共用初始化只加载虚构资料。
    const bool feature_suite=argc==2&&std::string(argv[1])=="--feature-suite";
    Check(argc == 2, "Expected fictional fixture folder or --feature-suite");
    const int64_t epoch = 1794668307;
    const auto local_time = cred::format_timestamp_local(epoch);
    Check(!local_time.empty(), "Local timestamp must not be empty");
    Check(local_time == cred::format_timestamp_local(nlohmann::json(epoch)),
          "Epoch and JSON local timestamps must agree");
    Check(local_time.find(" (") != std::string::npos &&
              local_time.back() == ')',
          "Local timestamp must include a UTC offset label");
    TestRound23Core();
    // 完整UI流程会保存权限与配置，必须先复制输入，不能污染源码示例或下轮测试。
    const auto fixture = cred::ui::SyntheticWorkspaceFolder().parent_path()/L"full-suite-input";
    std::filesystem::copy(std::filesystem::absolute(feature_suite?CRED_TEST_FIXTURE_DIR:argv[1]),fixture,std::filesystem::copy_options::recursive);
    const auto load = cred::load_folder(fixture);
    Check(load.ok && !load.files.empty(), "Demo fixture must load");
    for (const auto& file : load.files) {
        if (file.contract.read_only_collection) {
            Check(file.contract.secret_fields.empty(),
                  "Read-only collections must not declare secrets");
            continue;
        }
        if (file.contract.identity == "service" || file.contract.identity == "model-service" || file.contract.identity == "execution-environment") {
            Check(file.contract.secret_fields.empty(),
                  "Services are a catalog and must not declare secrets");
            continue;
        }
        Check(!file.contract.secret_fields.empty(),
              "Every password/protocol collection must declare a secret field");
    }
    HWND app = CreateTestAppWindow(GetModuleHandleW(nullptr), fixture);
    Check(app != nullptr, "App creation failed");
    Check(GetMenuItemCount(GetMenu(app))==8,"Workspace menu needs six page destinations and explicit session residency");
    Check(GetMenuState(GetMenu(app),kWorkspaceDevelopment,MF_BYCOMMAND)!=static_cast<UINT>(-1),
          "AI workspace must have its own menu destination");
    Check(!FindWindowExW(app, nullptr, L"CredLedgerAppHeader", nullptr), "Empty header must be removed");
    for (int icon : {GCLP_HICON, GCLP_HICONSM}) {
        const auto handle = reinterpret_cast<HICON>(GetClassLongPtrW(app, icon));
        Check(handle && handle != LoadIconW(nullptr, IDI_APPLICATION), "Custom app icons missing");
    }
    HWND view=nullptr;
    WaitUi([&]{view=FindWindowExW(app,nullptr,L"CredLedgerCredFolderView",nullptr);return view!=nullptr;},"Startup background read timed out");
    Check(view != nullptr, "Folder view missing");
    Check(!GetDlgItem(view,IDM_OPEN_CRED_FOLDER),"Shared JSONL view must not own duplicate core feature actions");
    // 内容保留最小尺寸；凭证页仅为实际路径栏保留空间。
    const auto CheckViewport = [&] {
        theme::DpiScope dpi(app);RECT client{};GetClientRect(app,&client);
        const int side=theme::Px(std::min(240,std::max(180,theme::Logical(client.right)/3)));
        const auto bounds=Bounds(view,app);SCROLLINFO x{sizeof(x),SIF_POS},y{sizeof(y),SIF_POS};
        GetScrollInfo(app,SB_HORZ,&x);GetScrollInfo(app,SB_VERT,&y);
        Check(bounds.left==side-x.nPos&&bounds.top==theme::Px(60)-y.nPos&&
              bounds.right-bounds.left==std::max(client.right-side,static_cast<LONG>(theme::Px(620)))&&
              bounds.bottom-bounds.top==std::max(client.bottom-theme::Px(60),static_cast<LONG>(theme::Px(700))),
              "Workspace content must retain its exact scrollable extent below the credential path bar");
        const auto region=CreateRectRgn(0,0,0,0);Check(GetWindowRgn(view,region)!=ERROR,"Workspace must have a content clipping region");
        RECT clip{};GetRgnBox(region,&clip);DeleteObject(region);OffsetRect(&clip,bounds.left,bounds.top);
        Check(clip.left==side&&clip.top==theme::Px(60)&&clip.right==client.right&&clip.bottom==client.bottom,
              "Workspace clipping must exactly fill the client below its credential path bar");
    };
    RECT original{};GetWindowRect(app,&original);CheckViewport();
    SetWindowPos(app,nullptr,0,0,520,500,SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);CheckViewport();
    RECT small_client{};GetClientRect(app,&small_client);const auto small_bounds=Bounds(view,app);
    std::cout<<"R4 workspace constrained probe: content_bottom="<<small_bounds.bottom<<" client_bottom="<<small_client.bottom<<" old_full_height="<<(small_bounds.bottom==small_client.bottom)<<"\n";
    Check(small_bounds.bottom>small_client.bottom,"Constrained workspace must deterministically exercise the old full-height mismatch");
    SendMessageW(app,WM_VSCROLL,SB_BOTTOM,0);SendMessageW(app,WM_HSCROLL,SB_RIGHT,0);CheckViewport();
    SendMessageW(app,WM_VSCROLL,SB_TOP,0);SendMessageW(app,WM_HSCROLL,SB_LEFT,0);
    SetWindowPos(app,nullptr,0,0,original.right-original.left,original.bottom-original.top,SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);CheckViewport();
    Check(CurrentCredentialFolder(view) == load.folder, "Startup folder routing failed");
    SendMessageW(view, kFolderReloadMessage, 0, 0);
    WaitUi([=]{return IsWindowEnabled(GetDlgItem(view,kFolderSearch))!=FALSE;},"Folder reload timed out");
    Check(IsWindow(view), "Reload destroyed the folder view");
    Check(CurrentCredentialFolder(view) == load.folder,
          "Reload changed the active folder");
    Check(GetDlgItem(app, IDM_PERMISSIONS) != nullptr && !GetDlgItem(view, IDM_PERMISSIONS),
          "Permissions entry must remain available in the shared app navigator without a duplicate folder action");
    if(feature_suite) {
        fatal_phase="TestClipboardRetry(app)";TestClipboardRetry(app);
        RunUiStage("TestUiSupport(app)",[&]{TestUiSupport(app);});
        RunUiStage("TestOpt02(app,load)",[&]{TestOpt02(app,load);});
        RunUiStage("TestDynamicDpi(app)",[&]{TestDynamicDpi(app);});
        RunUiStage("TestAdditionalDpiTools(app,load)",[&]{TestAdditionalDpiTools(app,load);});
        RunUiStage("TestP2Ui(app,load)",[&]{TestP2Ui(app,load);});
        RunUiStage("TestPermissions(app, fixture)",[&]{TestPermissions(app, fixture);});
        RunUiStage("TestGrantScope(app)",[&]{TestGrantScope(app);});
        RunUiStage("TestRound23Dialogs(app,load)",[&]{TestRound23Dialogs(app,load);});
        RunUiStage("TestGateway(app)",[&]{TestGateway(app);});
        RunUiStage("TestRound29(app)",[&]{TestRound29(app);});
        RunUiStage("TestRound31Ui(app,load)",[&]{TestRound31Ui(app,load);});
        DestroyWindow(app);
        std::cout<<"UI feature regression passed: clipboard retry, runtime, DPI, permission, gateway, history and expiry.\n";
        return 0;
    }
    // 布局分支独立建立可见页面，不能依赖之前功能测试的导航副作用。
    ShowWindow(app,SW_SHOW);
    SendMessageW(app,WM_COMMAND,kWorkspaceFolder,0);
    const auto layout_started=std::chrono::steady_clock::now();
    std::cerr<<"UI begin: collection/detail/layout checks\n";
    HWND overview = GetDlgItem(view, kFolderOverview);
    HWND table = GetDlgItem(view, kFolderTable);
    Check(!GetDlgItem(view,kFolderNavigation)&&IsWindowVisible(GetDlgItem(app,15806)),"Shared workspace must own the only navigator");
    Check(ListView_GetItemCount(overview) == static_cast<int>(load.files.size()), "Overview count mismatch");
    wchar_t text[512]{};
    ListView_GetItemText(overview, 0, 0, text, 512);
    Check(text == cred::utf8_to_wide(load.files[0].contract.file), "Overview file column mismatch");
    ListView_GetItemText(overview, 0, 1, text, 512);
    Check(text == cred::utf8_to_wide(load.files[0].contract.label), "Overview label column mismatch");

    // 通过概览 Enter 和集合接口覆盖同一个集合选择路径。
    ListView_SetItemState(overview, 0, LVIS_SELECTED, LVIS_SELECTED);
    NMLVKEYDOWN enter{};
    enter.hdr.hwndFrom = overview; enter.hdr.code = LVN_KEYDOWN; enter.wVKey = VK_RETURN;
    SendMessageW(view, WM_NOTIFY, 0, reinterpret_cast<LPARAM>(&enter));
    Check(CurrentFolderCollection(view)==load.files[0].contract.file, "Enter did not open collection");
    for (size_t i = 0; i <= load.files.size(); ++i) {
        const auto file=i?load.files[i-1].contract.file:std::string{};
        Check(SelectFolderCollection(view,file)&&CurrentFolderCollection(view)==file, "Collection selection failed");
    }
    SelectFolderCollection(view,load.files[0].contract.file);
    Check(ListView_GetItemCount(table) > 0, "Demo collection is empty");
    HWND detail = GetDlgItem(view, kDetailHostBase);
    int secret_index = -1;
    for (int i = 0; GetDlgItem(detail, kDetailEditBase + i); ++i) {
        HWND copy = GetDlgItem(detail, kDetailCopyBase + i);
        Check(copy != nullptr, "Every detail field needs a Copy button");
        if (IsWindowEnabled(GetDlgItem(detail, kDetailShowBase + i)) &&
            controls::ReadText(GetDlgItem(detail, kDetailEditBase + i)) == L"••••••") {
            secret_index = i;
            Check(controls::ReadText(GetDlgItem(detail, kDetailEditBase + i)) == L"••••••", "Secret must start masked");
        }
    }
    Check(secret_index >= 0, "Fixture must exercise secret masking");
    SetWindowTextW(GetDlgItem(view, kFolderSearch), L"zz-no-such-demo-record");
    Check(ListView_GetItemCount(table) == 0, "Search did not filter records");
    Check(!IsWindowEnabled(GetDlgItem(view, kFolderEdit)), "Empty selection must disable editing");
    Check(!(GetWindowLongPtrW(detail, GWL_STYLE) & WS_VISIBLE), "Empty search must hide stale details");
    for (int i = 0; GetDlgItem(detail, kDetailEditBase + i); ++i)
        Check(controls::ReadText(GetDlgItem(detail, kDetailEditBase + i)).empty(), "Stale detail value after search");
    SetWindowTextW(GetDlgItem(view, kFolderSearch), L"");
    Check(ListView_GetItemCount(table) > 0, "Clearing search must restore records");
    Check(controls::ReadText(GetDlgItem(detail, kDetailEditBase + secret_index)) == L"••••••", "Restored secret must stay masked");
    RunUiStage("TestNetworkDialog(app)",[&]{TestNetworkDialog(app);});
    RunUiStage("TestSecretPaste(app)",[&]{TestSecretPaste(app);});
    TestServiceApi(app);
    TestRecordEditor(app, load.files.front());
    for (int width : {1440, 740}) {
        MoveWindow(view, 0, 0, theme::Px(width), theme::Px(740), FALSE);
        const auto table_rect = Bounds(table, view);
        const auto detail_rect = Bounds(detail, view);
        Check(width == 1440 ? detail_rect.left > table_rect.right : detail_rect.top > table_rect.bottom,
              "Responsive detail layout overlaps table");
    }
    // Every password/protocol collection must expose its secret as masked
    // detail; services is the catalog exception.
    for (int collection = 1;
         collection <= static_cast<int>(load.files.size()); ++collection) {
        SelectCollectionRow(view, table, load.files[collection-1].contract.file, 0);
        const auto& file = load.files[collection - 1];
        const bool has_resources = !file.current_rows.empty() &&
            !cred::resource_links(file.contract, file.current_rows[0].obj).empty();
        HWND resource = GetDlgItem(GetDlgItem(view, kDetailHostBase), kDetailOpenResources);
        Check(resource && !!(GetWindowLongPtrW(resource, GWL_STYLE) & WS_VISIBLE) == has_resources,
              "Resource action must follow the selected record's explicit URLs");
        // The visible network column is a compact summary, not serialized JSON.
        HWND header = ListView_GetHeader(table);
        for (int column = 0; column < Header_GetItemCount(header); ++column) {
            wchar_t title[128]{};
            HDITEMW item{};
            item.mask = HDI_TEXT;
            item.pszText = title;
            item.cchTextMax = 128;
            SendMessageW(header, HDM_GETITEMW, column, reinterpret_cast<LPARAM>(&item));
            if (std::wstring(title) != L"主端点(Endpoint)") continue;
            wchar_t value[1024]{};
            ListView_GetItemText(table, 0, column, value, 1024);
            Check(value == cred::utf8_to_wide(cred::network_primary_endpoint(file.current_rows[0].obj)),
                  "Main endpoint column must use priority summary");
        }
        const int masked =
            MaskedSecretCount(GetDlgItem(view, kDetailHostBase));
        bool has_secret=false;
        if(!file.current_rows.empty())for(const auto& field:file.current_rows[0].obj.items())
            has_secret|=cred::is_secret_field(file.contract,field.key())&&field.value().is_string()&&!field.value().get<std::string>().empty();
        if (!has_secret) {
            Check(masked == 0, "Catalog/read-only collection must not expose secrets");
        } else {
            Check(masked >= 1,
                  "Collection secret field must be masked in detail");
        }
    }
    SendMessageW(app, WM_COMMAND, IDM_CRED_FOLDER_BACK, 0);
    Check(FindWindowExW(app,nullptr,L"CredLedgerCredFolderView",nullptr)==view&&!(GetWindowLongPtrW(view,GWL_STYLE)&WS_VISIBLE),"Back must preserve the hidden folder page");
    HWND welcome = FindWindowExW(app, nullptr, L"CredLedgerWelcomeView", nullptr);
    Check(welcome != nullptr, "Welcome view missing after Back");
    CheckActions(welcome, app);
    std::vector<RECT> button_rects;
    std::vector<int> button_ids;
    for (HWND child = GetWindow(welcome, GW_CHILD); child;
         child = GetWindow(child, GW_HWNDNEXT)) {
        wchar_t class_name[32]{};
        GetClassNameW(child, class_name, 32);
        if (lstrcmpiW(class_name, L"BUTTON") != 0 || !IsWindowVisible(child)) continue;
        button_rects.push_back(Bounds(child, welcome));
        button_ids.push_back(GetDlgCtrlID(child));
    }
    const int button_count=static_cast<int>(button_rects.size());
    // 首页已有开发空间和分步向导；只比较当前显示的按钮，隐藏历史入口没有布局义务。
    Check(button_count >= 8 && IsWindowVisible(GetDlgItem(welcome,kWorkspaceDevelopment)) &&
          IsWindowVisible(GetDlgItem(welcome,kWorkspaceSetup)),"Welcome must expose core features, development and setup entries");
    for (int i = 0; i < button_count; ++i) {
        Check(button_rects[i].right > button_rects[i].left &&
                  button_rects[i].bottom > button_rects[i].top,
              "Welcome button must have a non-empty rectangle");
        for (int j = i + 1; j < button_count; ++j) {
            const RECT& a = button_rects[i];
            const RECT& b = button_rects[j];
            // 中转开关设计为同一入口卡片内的独立按钮，其余入口仍禁止相互重叠。
            if((button_ids[i]==kProxyToggle&&button_ids[j]==IDM_GATEWAY)||
               (button_ids[j]==kProxyToggle&&button_ids[i]==IDM_GATEWAY)) {
                const auto& toggle=button_ids[i]==kProxyToggle?a:b;
                const auto& card=button_ids[i]==IDM_GATEWAY?a:b;
                Check(toggle.left>=card.left&&toggle.right<=card.right&&toggle.top>=card.top&&toggle.bottom<=card.bottom,"Proxy toggle must stay within its gateway card");
                continue;
            }
            Check(a.right <= b.left || b.right <= a.left ||
                      a.bottom <= b.top || b.bottom <= a.top,
                  "Welcome buttons must not overlap");
        }
    }
    std::cerr<<"UI done: collection/detail/layout checks elapsed_ms="<<std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now()-layout_started).count()<<'\n';
    // 先按正常销毁关闭宿主/子树，再汇报布局入口范围；功能断言由 --feature-suite 单独覆盖。
    DestroyWindow(app);
    std::cout << "UI regression passed: compact actions, icons, routing, columns, navigation, masking, search, responsive layout.\n";
}
