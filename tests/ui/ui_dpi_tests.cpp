// DPI 合成回归：发送 WM_DPICHANGED，验证字体/边距/列宽/下拉宽度及滚动、焦点、遮罩状态跨变化保留。
// 使用独立窗口模拟不同 DPI 上下文，不是真实多监视器迁移证据；失败诊断记录消息序列而不输出业务秘密。
#include "UiTestFind.h"
#include "ui_dpi_tests.h"
#include "pipeline/L2-Common/L2_3-UiTheme.h"
#include "pipeline/L2-Common/L2_3-UiControls.h"
#include "pipeline/L2-Common/L2_3-UiModal.h"
#include "pipeline/L3_1-Credentials/L4_1_3-FolderCommands.h"
#include "pipeline/L3_1-Credentials/L4_1_3-FolderUi.h"
#include "pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h"
#include "pipeline/L2-Common/L2_3-FolderDialogs.h"
#include "pipeline/L2-Common/L2_3-WorkspaceUi.h"
#include <algorithm>
#include <commctrl.h>
#include <cstdlib>
#include <iostream>
#include <vector>
namespace {
void Check(bool ok,const char* text){if(!ok){std::cerr<<text<<'\n';std::exit(1);}}
// GetWindowRect 是屏幕像素，MapWindowPoints 转到父客户区像素；与 theme::Logical/Px 的逻辑单位转换分开。
RECT Bounds(HWND child,HWND parent) {
    RECT rect{};GetWindowRect(child,&rect);MapWindowPoints(HWND_DESKTOP,parent,reinterpret_cast<POINT*>(&rect),2);return rect;
}
const char* dpi_phase="unspecified";
struct DpiEvent {UINT message;int dpi;bool updating;};
std::vector<DpiEvent> dpi_events;
LRESULT CALLBACK ObserveDpi(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp,UINT_PTR,DWORD_PTR){
    if(msg==WM_DPICHANGED||msg==cred::ui::theme::DpiChanged||msg==WM_SIZE||msg==WM_DESTROY||msg==WM_NCDESTROY){
        dpi_events.push_back({msg,cred::ui::theme::WindowDpi(hwnd),cred::ui::theme::DpiUpdating(hwnd)});
    }return DefSubclassProc(hwnd,msg,wp,lp);
}
// 临时子类采样 DPI/尺寸/销毁事件，发送完成立即卸载；系统建议矩形是像素，不再二次缩放。
void Change(HWND window,int dpi,const RECT& rect) {
    using namespace cred::ui;const int before=theme::WindowDpi(window);const bool valid=IsWindow(window),updating=theme::DpiUpdating(window);
    const auto parent=GetParent(window),root=GetAncestor(window,GA_ROOT),owner=GetWindow(window,GW_OWNER);DWORD process=0;const auto thread=GetWindowThreadProcessId(window,&process);
    wchar_t name[128]{};GetClassNameW(window,name,128);dpi_events.clear();SetWindowSubclass(window,ObserveDpi,990,0);
    SendMessageW(window,WM_DPICHANGED,MAKELONG(dpi,dpi),reinterpret_cast<LPARAM>(&rect));
    const int after=theme::WindowDpi(window);RemoveWindowSubclass(window,ObserveDpi,990);
    if(after!=dpi){std::wcerr<<L"DPI failure phase="<<dpi_phase<<L" class="<<name<<L" hwnd="<<window<<L" valid="<<valid<<L" after_valid="<<IsWindow(window)<<L" parent="<<parent<<L" root="<<root<<L" owner="<<owner<<L" thread="<<thread<<L" caller="<<GetCurrentThreadId()<<L" before="<<before<<L" target="<<dpi<<L" after="<<after<<L" updating="<<updating<<L" after_updating="<<theme::DpiUpdating(window)<<L"\n";
        for(const auto& e:dpi_events)std::cerr<<"DPI event message="<<e.message<<" dpi="<<e.dpi<<" updating="<<e.updating<<"\n";}
    Check(after==dpi,"Top-level window must handle WM_DPICHANGED");
}

// 把可见按钮矩形加回当前滚动偏移，与虚拟内容像素区比较；不仅检查真实视口内位置，否则会误判可滚动按钮。
void CheckActionLayout(HWND window) {
    using namespace cred::ui;
    theme::DpiScope scope(window);RECT client{};GetClientRect(window,&client);
    RECT content{};theme::ClientRect(window,&content);
    SCROLLINFO x{sizeof(x),SIF_POS},y{sizeof(y),SIF_POS};
    GetScrollInfo(window,SB_HORZ,&x);
    if(GetPropW(window,L"CredContentHeight"))GetScrollInfo(window,SB_VERT,&y);
    std::vector<RECT> buttons;
    for(HWND child=GetWindow(window,GW_CHILD);child;child=GetWindow(child,GW_HWNDNEXT)) {
        wchar_t name[40]{};GetClassNameW(child,name,40);
        if(wcscmp(name,L"Button")||!(GetWindowLongPtrW(child,GWL_STYLE)&WS_VISIBLE))continue;
        auto box=Bounds(child,window);OffsetRect(&box,x.nPos,y.nPos);
        if(!(box.left>=0&&box.top>=0&&box.right<=content.right&&box.bottom<=content.bottom))std::cerr<<"DPI action="<<GetDlgCtrlID(child)<<" box="<<box.left<<","<<box.top<<","<<box.right<<","<<box.bottom<<" content="<<content.right<<","<<content.bottom<<"\n";
        Check(box.left>=0&&box.top>=0&&box.right<=content.right&&box.bottom<=content.bottom,"Feature action must remain reachable within its scrollable content");
        for(const auto& other:buttons) {
            RECT overlap{};Check(!IntersectRect(&overlap,&box,&other),"Feature actions must not overlap at any DPI");
        }
        buttons.push_back(box);
    }
}
LRESULT CALLBACK Proc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp) {
    using namespace cred::ui;theme::DpiScope scope(hwnd,msg);
    switch(msg) {
    case WM_CREATE: {
        auto edit=controls::Create(hwnd,L"EDIT",L"unsaved metadata",101,WS_VISIBLE|WS_TABSTOP|WS_BORDER);
        theme::Font(edit,theme::Strong());SendMessageW(edit,EM_SETMARGINS,EC_LEFTMARGIN|EC_RIGHTMARGIN,MAKELPARAM(7,9));
        const auto list=controls::Create(hwnd,WC_LISTVIEWW,L"",102,WS_VISIBLE|LVS_REPORT|LVS_SINGLESEL);
        controls::AddColumn(list,0,137,L"ID");controls::AddRow(list,0,{L"synthetic-id"});ListView_SetItemState(list,0,LVIS_SELECTED,LVIS_SELECTED);
        const auto combo=controls::Create(hwnd,WC_COMBOBOXW,L"",103,WS_VISIBLE|CBS_DROPDOWNLIST);
        SendMessageW(combo,CB_ADDSTRING,0,reinterpret_cast<LPARAM>(L"synthetic choice"));SendMessageW(combo,CB_SETCURSEL,0,0);
        SendMessageW(combo,CB_SETDROPPEDWIDTH,333,0);controls::Button(hwnd,104,L"Cancel");controls::Button(hwnd,105,L"Far action");return 0;
    }
    case WM_SIZE:
        theme::Move(GetDlgItem(hwnd,101),16,16,300,28);theme::Move(GetDlgItem(hwnd,102),16,60,300,150);
        theme::Move(GetDlgItem(hwnd,103),16,230,300,160);theme::Move(GetDlgItem(hwnd,104),16,700,100,30);
        theme::Move(GetDlgItem(hwnd,105),440,700,100,30);return 0;
    case WM_COMMAND:if(LOWORD(wp)==IDCANCEL){DestroyWindow(hwnd);return 0;}break;
    }
    return DefWindowProcW(hwnd,msg,wp,lp);
}
bool readiness_driven=false,readiness_early=false,readiness_late=false;
void CALLBACK ReadinessTimer(HWND,UINT,UINT_PTR timer,DWORD){
    auto window=FindUiWindow(L"CredLedgerDpiReadiness",nullptr);if(!window){readiness_early=true;return;}
    const bool visible=(GetWindowLongPtrW(window,GWL_STYLE)&WS_VISIBLE)!=0;
    if(!visible){const int before=cred::ui::theme::WindowDpi(window);RECT rect{};GetWindowRect(window,&rect);
        SendMessageW(window,WM_DPICHANGED,MAKELONG(192,192),reinterpret_cast<LPARAM>(&rect));
        readiness_early=false;
        std::cout<<"R4 construction probe: visible="<<visible<<" before="<<before<<" after="<<cred::ui::theme::WindowDpi(window)<<" target=192\n";return;}
    KillTimer(nullptr,timer);dpi_phase="readiness completed";TestWindowDpi(window);readiness_late=true;DestroyWindow(window);
}
LRESULT CALLBACK ReadinessProc(HWND window,UINT msg,WPARAM wp,LPARAM lp){
    cred::ui::theme::DpiScope scope(window,msg);
    if(msg==WM_CREATE){
        // 确定性重入：驱动已到达的 timer，窗口已可枚举而 RunModal 尚未完成装配。
        MSG timer{};timer.hwnd=nullptr;timer.message=WM_TIMER;timer.wParam=991;timer.lParam=reinterpret_cast<LPARAM>(ReadinessTimer);DispatchMessageW(&timer);readiness_driven=true;return 0;
    }return DefWindowProcW(window,msg,wp,lp);
}
// 主动在 WM_CREATE 重入定时器，再等已显示窗口验证，确保查找器跳过尚未完成宿主装配的对象。
void ReadinessProbe(HWND owner){
    SetTimer(nullptr,0,20,ReadinessTimer);cred::ui::RunModal(owner, L"CredLedgerDpiReadiness", ReadinessProc, L"Synthetic DPI readiness", nullptr, cred::ui::ModalOptions{{600, 500, 0, 0}, true, 0, 0, cred::ui::ModalDraftOwner::Host, 0, IDCANCEL});
    Check(readiness_driven&&readiness_early&&readiness_late,"construction timer must skip the unready target and later validate every DPI on the ready modal");
}
bool exercised=false;
const wchar_t* tool_class=nullptr;
bool tool_checked=false;
void CALLBACK Tool(HWND,UINT,UINT_PTR timer,DWORD) {
    dpi_phase="Tool timer";const auto window=FindUiWindow(tool_class,nullptr);if(!window)return;KillTimer(nullptr,timer);
    TestWindowDpi(window);tool_checked=true;SendMessageW(window,WM_COMMAND,IDCANCEL,0);
}
// 直接渲染合成标签到内存位图；比较相同窗口在不同调用者 DPI 下的像素，不使用屏幕或磁盘 golden。
std::vector<DWORD> LabelPixels(HWND label) {
    RECT bounds{};GetClientRect(label,&bounds);
    BITMAPINFO info{};info.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth=bounds.right;info.bmiHeader.biHeight=-bounds.bottom;
    info.bmiHeader.biPlanes=1;info.bmiHeader.biBitCount=32;info.bmiHeader.biCompression=BI_RGB;
    void* bytes=nullptr;const auto bitmap=CreateDIBSection(nullptr,&info,DIB_RGB_COLORS,&bytes,nullptr,0);
    const auto dc=CreateCompatibleDC(nullptr);Check(bitmap&&dc&&bytes,"Synthetic label bitmap creation failed");
    const auto previous=SelectObject(dc,bitmap);
    SendMessageW(label,WM_PRINTCLIENT,reinterpret_cast<WPARAM>(dc),PRF_CLIENT);GdiFlush();
    const auto* pixels=static_cast<const DWORD*>(bytes);
    std::vector<DWORD> result(pixels,pixels+static_cast<size_t>(bounds.right)*bounds.bottom);
    SelectObject(dc,previous);DeleteDC(dc);DeleteObject(bitmap);return result;
}
void TestOwnedFontAndLabelDpi() {
    using namespace cred::ui;
    const auto host=CreateWindowExW(0,L"STATIC",L"Synthetic DPI owner",WS_OVERLAPPED,0,0,700,200,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
    const auto caller=CreateWindowExW(0,L"STATIC",L"Synthetic caller",WS_OVERLAPPED,0,0,100,100,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
    Check(host&&caller,"Synthetic DPI owners failed");theme::UpdateDpi(host,192);theme::UpdateDpi(caller,96);
    HWND label=nullptr;
    {theme::DpiScope scope(host);label=controls::Label(host,19101,L"Synthetic label");theme::Move(label,0,0,300,32);}
    Check(label!=nullptr,"Synthetic DPI label failed");
    std::vector<DWORD> expected,actual;
    {theme::DpiScope scope(host);expected=LabelPixels(label);}
    {theme::DpiScope scope(caller);actual=LabelPixels(label);Check(theme::Dpi()==96,"Label drawing must restore its caller DPI");}
    Check(expected==actual,"Label print must use its own DPI for line layout, independent of caller context");
    const auto first=expected.front();
    Check(std::any_of(expected.begin(),expected.end(),[&](DWORD pixel){return (pixel&0xffffff)!=(first&0xffffff);}),"Label comparison must contain rendered text, not just empty backgrounds");

    const auto font=CreateFontW(-19,0,0,0,FW_NORMAL,FALSE,FALSE,FALSE,DEFAULT_CHARSET,OUT_DEFAULT_PRECIS,CLIP_DEFAULT_PRECIS,DEFAULT_QUALITY,DEFAULT_PITCH,L"Consolas");
    Check(font!=nullptr,"Synthetic external font failed");
    {theme::DpiScope scope(host);theme::Font(label,theme::Strong());}
    Check(GetPropW(label,L"CredFontRole")!=nullptr,"Font test must start with a registered cache role");
    theme::Font(label,font);
    Check(GetPropW(label,L"CredFontRole")==nullptr,"External font must remove the previous cache role");
    theme::UpdateDpi(host,144);theme::RefreshFont(label);
    Check(reinterpret_cast<HFONT>(SendMessageW(label,WM_GETFONT,0,0))==font,"DPI refresh must preserve a caller-owned external font");
    LOGFONTW description{};Check(GetObjectW(font,sizeof(description),&description)!=0,"Theme must not delete a caller-owned font");
    DestroyWindow(host);DestroyWindow(caller);Check(DeleteObject(font)!=FALSE,"Caller must retain ownership of its font after window destruction");
}
void CALLBACK Modal(HWND,UINT,UINT_PTR timer,DWORD) {
    using namespace cred::ui;
    dpi_phase="Synthetic modal timer";const auto window=FindUiWindow(L"CredLedgerDpiSynthetic",nullptr);if(!window)return;KillTimer(nullptr,timer);
    RECT original{};GetWindowRect(window,&original);const int before=theme::WindowDpi(window);
    const auto focus=GetDlgItem(window,101);SetFocus(focus);Check(GetFocus()==focus,"Synthetic DPI focus must be established before checking preservation");SendMessageW(focus,EM_SETSEL,2,5);
    const auto list=GetDlgItem(window,102);const int column=ListView_GetColumnWidth(list,0);
    const int drop=static_cast<int>(SendDlgItemMessageW(window,103,CB_GETDROPPEDWIDTH,0,0));
    const auto margins=SendMessageW(focus,EM_GETMARGINS,0,0);
    DWORD warmed_gdi=0;
    // Visit each supported test scale repeatedly. Return from the original
    // rational sizes, including odd pixel widths that expose rounding drift.
    for(int round=0;round<3;++round) {
      for(const int value:{96,120,144,192,240,before}) {
        RECT target{original.left,original.top,original.left+600,original.top+500};Change(window,value,target);
        Check(theme::Dpi()==before,"Nested DPI dispatch must restore the caller's context");
        Check(ListView_GetColumnWidth(list,0)==MulDiv(column,value,before),"Column width must scale without cumulative rounding");
        Check(SendDlgItemMessageW(window,103,CB_GETDROPPEDWIDTH,0,0)==MulDiv(drop,value,before),"Combo dropdown width must scale from its original size");
        LOGFONTW font{};GetObjectW(reinterpret_cast<HFONT>(SendMessageW(focus,WM_GETFONT,0,0)),sizeof(font),&font);
        Check(font.lfHeight==-MulDiv(14,value,96)&&font.lfWeight==FW_SEMIBOLD,"DPI refresh must preserve the font role");
        if(controls::ReadText(focus)!=L"unsaved metadata"||GetFocus()!=focus){wchar_t actual_class[128]{};GetClassNameW(GetFocus(),actual_class,128);std::wcerr<<L"DPI focus failure round="<<round<<L" target="<<value<<L" expected="<<focus<<L" actual="<<GetFocus()<<L" actual_class="<<actual_class<<L" root="<<GetAncestor(GetFocus(),GA_ROOT)<<L" modal="<<window<<L" active="<<GetActiveWindow()<<L" foreground="<<GetForegroundWindow()<<L" enabled="<<IsWindowEnabled(window)<<L" text_preserved="<<(controls::ReadText(focus)==L"unsaved metadata")<<L"\n";}
        Check(controls::ReadText(focus)==L"unsaved metadata"&&GetFocus()==focus,"DPI refresh must preserve draft and focus");
        DWORD start=0,end=0;SendMessageW(focus,EM_GETSEL,reinterpret_cast<WPARAM>(&start),reinterpret_cast<LPARAM>(&end));
        Check(start==2&&end==5,"DPI refresh must preserve caret/selection");
        Check(ListView_GetItemCount(list)==1&&ListView_GetNextItem(list,-1,LVNI_SELECTED)==0,"DPI refresh must preserve list selection");
        Check(SendDlgItemMessageW(window,103,CB_GETCURSEL,0,0)==0,"DPI refresh must preserve combo selection");
        const auto box=Bounds(focus,window);Check(box.right-box.left==MulDiv(300,value,96),"Layout must use the window DPI");
      }
      if(round==0)warmed_gdi=GetGuiResources(GetCurrentProcess(),GR_GDIOBJECTS);
      else Check(GetGuiResources(GetCurrentProcess(),GR_GDIOBJECTS)<=warmed_gdi+2,"Repeated DPI crossings must reuse cached GDI fonts/brushes");
    }
    Check(SendMessageW(focus,EM_GETMARGINS,0,0)==margins,"Edit margins must return without drift");
    Change(window,before,original);
    SendMessageW(window,WM_VSCROLL,SB_BOTTOM,0);SCROLLINFO old{sizeof(old),SIF_POS};GetScrollInfo(window,SB_VERT,&old);
    Check(old.nPos>0,"Long modal must scroll before a DPI change");
    RECT small{original.left,original.top,original.left+500,original.top+400};Change(window,192,small);
    SCROLLINFO after{sizeof(after),SIF_POS};GetScrollInfo(window,SB_VERT,&after);
    Check(after.nPos>0,"Long modal must retain a nonzero logical scroll position");
    SendMessageW(window,WM_VSCROLL,SB_BOTTOM,0);SendMessageW(window,WM_HSCROLL,SB_RIGHT,0);
    const auto action=Bounds(GetDlgItem(window,105),window);RECT client{};GetClientRect(window,&client);
    if(!(action.left>=0&&action.right<=client.right&&action.top>=0&&action.bottom<=client.bottom))std::cerr<<"DPI constrained action="<<action.left<<","<<action.top<<","<<action.right<<","<<action.bottom<<" client="<<client.right<<","<<client.bottom<<"\n";
    Check(action.left>=0&&action.right<=client.right&&action.top>=0&&action.bottom<=client.bottom,"Constrained monitor must allow both axes to reach an action without overlapping controls");
    Change(window,before,original);
    exercised=true;SendMessageW(window,WM_COMMAND,IDCANCEL,0);
}
}
void TestAdditionalDpiTools(HWND app,const cred::FolderLoad& fixture) {
    dpi_phase="AdditionalTools";ReadinessProbe(app);
    for(const auto& file:fixture.files)if(file.contract.file=="ai-bindings.jsonl"&&!file.current_rows.empty()) {
        tool_class=L"CredLedgerAiHttpDialog";tool_checked=false;SetTimer(nullptr,0,20,Tool);std::string selected;
        Check(!cred::ui::ShowAiHttpAccessDialog(app,fixture,file.current_rows.front().obj,selected,{}),"Cancelled HTTP picker must not select a credential");
        Check(tool_checked,"HTTP picker DPI test did not run");break;
    }
}
// 记录原矩形/DPI/焦点，依次跨越多个数值后恢复；共享子页应继承顶层宿主 DPI，不能各自改进程上下文。
void TestWindowDpi(HWND window) {
    using namespace cred::ui;
    // 共享功能页是子窗口，DPI 由顶层宿主接收后向子树传播。
    const auto host=GetAncestor(window,GA_ROOT);
    RECT original{};GetWindowRect(host,&original);const int before=theme::WindowDpi(host);
    const HWND focus=GetFocus();const int caller=theme::Dpi();
    for(const int dpi:{120,144,192,240,96}) {
        RECT target{original.left,original.top,original.left+MulDiv(original.right-original.left,dpi,before),original.top+MulDiv(original.bottom-original.top,dpi,before)};
        Change(host,dpi,target);Check(theme::WindowDpi(window)==dpi,"Feature page must inherit its host DPI");Check(theme::Dpi()==caller,"Feature DPI dispatch leaked its context");
        Check(GetFocus()==focus,"Feature DPI refresh changed focus");CheckActionLayout(window);
    }
    Change(host,before,original);
}
// 第二合成窗口拥有独立 DPI；嵌套 DpiScope 退出恢复线程上下文，循环前后比较字段句柄/选择/遮罩等业务 UI 状态。
void TestDynamicDpi(HWND app) {
    dpi_phase="DynamicDpi";
    using namespace cred::ui;
    TestOwnedFontAndLabelDpi();
    SendMessageW(app,WM_COMMAND,kWorkspaceFolder,0);
    const int caller=theme::Dpi();
    HWND other=CreateWindowExW(0,L"STATIC",L"Second synthetic monitor",WS_OVERLAPPEDWINDOW,0,0,400,300,nullptr,nullptr,GetModuleHandleW(nullptr),nullptr);
    theme::UpdateDpi(other,192);
    {theme::DpiScope outer(other);Check(theme::Px(100)==200,"Second window DPI context missing");
        {theme::DpiScope inner(app);Check(theme::Dpi()==theme::WindowDpi(app),"Nested window must use its own DPI");}
        Check(theme::Px(100)==200,"Nested scope must restore the previous DPI");}
    Check(theme::Dpi()==caller,"DPI scope must restore the thread context");
    const auto view=FindWindowExW(app,nullptr,L"CredLedgerCredFolderView",nullptr);
    auto* folder=view?reinterpret_cast<folder::FolderViewState*>(GetWindowLongPtrW(view,GWLP_USERDATA)):nullptr;
    const auto original_collection=CurrentFolderCollection(view);
    if(folder) {
        for(size_t i=0;i<folder->load.files.size();++i)if(!folder->load.files[i].current_rows.empty()) {
            if(!SelectFolderCollection(view,folder->load.files[i].contract.file))continue;
            ListView_SetItemState(folder->table,0,LVIS_SELECTED|LVIS_FOCUSED,LVIS_SELECTED|LVIS_FOCUSED);
            NMLISTVIEW change{};change.hdr.hwndFrom=folder->table;change.hdr.code=LVN_ITEMCHANGED;change.iItem=0;
            SendMessageW(view,WM_NOTIFY,0,reinterpret_cast<LPARAM>(&change));break;
        }
        Check(!folder->edits.empty(),"DPI test needs an active synthetic record detail");
    }
    const auto selection=folder?folder->active_collection:0;
    const auto snapshot=folder?folder->load.folder:std::filesystem::path{};
    const auto sequence=folder?folder->clipboard_sequence:0;
    const auto edits=folder?folder->edits:std::vector<HWND>{};
    const auto shown=folder?folder->shown:std::vector<bool>{};
    const int selected=folder?ListView_GetNextItem(folder->table,-1,LVNI_SELECTED):-1;
    TestWindowDpi(app);Check(theme::WindowDpi(other)==192,"Changing the app must not change a second window DPI");DestroyWindow(other);
    if(folder)Check(IsWindow(view)&&folder->active_collection==selection&&folder->load.folder==snapshot&&folder->clipboard_sequence==sequence&&folder->edits==edits&&folder->shown==shown&&ListView_GetNextItem(folder->table,-1,LVNI_SELECTED)==selected,"DPI refresh must preserve record controls, masking, selection, folder and clipboard state");
    const int before=theme::WindowDpi(app);RECT original{};GetWindowRect(app,&original);
    RECT small{original.left,original.top,original.left+600,original.top+450};Change(app,240,small);
    SCROLLINFO x{sizeof(x),SIF_ALL},y{sizeof(y),SIF_ALL};GetScrollInfo(app,SB_HORZ,&x);GetScrollInfo(app,SB_VERT,&y);
    Check(x.nMax>=1549&&y.nMax>=1749&&x.nPage<static_cast<UINT>(x.nMax),"Small monitor must retain the credential workspace minimum while allowing both scroll axes");
    SendMessageW(app,WM_HSCROLL,SB_RIGHT,0);SendMessageW(app,WM_VSCROLL,SB_BOTTOM,0);Change(app,before,original);
    if(folder)SelectFolderCollection(view,original_collection);
    SetTimer(nullptr,0,20,Modal);
    {theme::DpiScope dpi(app);
    Check(RunModal(app, L"CredLedgerDpiSynthetic", Proc, L"Synthetic DPI", nullptr, cred::ui::ModalOptions{{theme::Px(600), theme::Px(500), 0, 0}, true, 0, 780, cred::ui::ModalDraftOwner::Host, 0, IDCANCEL})&&exercised,"Synthetic modal DPI test did not run");}
}
