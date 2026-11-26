// 消息驱动的重绘/滚动专项：取正常 WM_PAINT 后画面，再强制全失效取参考图，检查旧像素和无谓同步绘制。
// 截取当前客户区 GDI 字节只证明本次合成场景一致，不能证明所有桌面合成器、多屏、DPI 或真人连续拖动环境。
#include "WorkspaceTestHost.h"
#include "pipeline/L2-Common/L2_2-Platform.h"
#include "pipeline/L2-Common/L2_3-AppCommands.h"
#include "pipeline/L2-Common/L2_3-FieldDialog.h"
#include "pipeline/L3_2-Permissions/L4_2_1-Grants.h"
#include "pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.h"
#include "pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h"
#include "pipeline/L5-Workspace/L5-WorkspaceSeed.h"
#include "pipeline/L2-Common/L2_3-UiControls.h"
#include "pipeline/L2-Common/L2_3-UiTheme.h"
#include "pipeline/L2-Common/L2_3-UiModal.h"
#include "pipeline/L2-Common/L2_3-WorkspaceUi.h"
#include "pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.h"
#include "pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h"
#include "pipeline/L3_1-Credentials/L4_1_3-FolderCommands.h"
#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <crtdbg.h>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <thread>
#include <vector>

namespace {
// 只供独立 probe 排空当前线程消息并 GdiFlush，不充当产品消息泵；退出消息在此被跳过，调用方必须控制测试寿命。
void PumpFrames(){MSG message{};while(PeekMessageW(&message,nullptr,0,0,PM_REMOVE))if(message.message!=WM_QUIT){TranslateMessage(&message);DispatchMessageW(&message);}GdiFlush();}
struct Frame {int width,height;std::vector<unsigned char> pixels;};
// 客户区像素以 top-down 32 位 DIB 保存；选入位图前保存旧对象，复制完恢复后再 DeleteObject/DeleteDC/ReleaseDC。
Frame Capture(HWND window,const std::filesystem::path& path,bool include_children=false){
    RECT area{};
    if(!GetClientRect(window,&area)||area.right<=0||area.bottom<=0)throw std::runtime_error("Cannot capture an empty client area");
    Frame frame{area.right,area.bottom,{}};frame.pixels.resize(static_cast<size_t>(frame.width)*frame.height*4);
    // 详情宿主有 WS_CLIPCHILDREN；采集最终画面时显式使用包含子控件的客户区 DC。
    // 仍然取这个窗口的可见像素，不读取桌面或调用 PrintWindow 生成一张不同的图。
    auto dc=include_children?GetDCEx(window,nullptr,DCX_CACHE):GetDC(window);
    auto memory=CreateCompatibleDC(dc);BITMAPINFO info{};info.bmiHeader.biSize=sizeof(BITMAPINFOHEADER);info.bmiHeader.biWidth=frame.width;info.bmiHeader.biHeight=-frame.height;info.bmiHeader.biPlanes=1;info.bmiHeader.biBitCount=32;void* bits=nullptr;
    const auto bitmap=CreateDIBSection(dc,&info,DIB_RGB_COLORS,&bits,nullptr,0);const auto old=bitmap&&memory?SelectObject(memory,bitmap):nullptr;
    if(!dc||!old||old==HGDI_ERROR||!bits||!BitBlt(memory,0,0,frame.width,frame.height,dc,0,0,SRCCOPY)){
        if(old&&old!=HGDI_ERROR)SelectObject(memory,old);
        if(bitmap)DeleteObject(bitmap);if(memory)DeleteDC(memory);if(dc)ReleaseDC(window,dc);
        throw std::runtime_error("Cannot capture client pixels with BitBlt");
    }
    GdiFlush();memcpy(frame.pixels.data(),bits,frame.pixels.size());
    if(!path.empty()){BITMAPFILEHEADER file{};file.bfType=0x4d42;file.bfOffBits=sizeof(file)+sizeof(info.bmiHeader);file.bfSize=static_cast<DWORD>(file.bfOffBits+frame.pixels.size());std::ofstream out(path,std::ios::binary);out.write(reinterpret_cast<char*>(&file),sizeof(file));out.write(reinterpret_cast<char*>(&info.bmiHeader),sizeof(info.bmiHeader));out.write(reinterpret_cast<char*>(frame.pixels.data()),frame.pixels.size());}
    SelectObject(memory,old);DeleteObject(bitmap);DeleteDC(memory);ReleaseDC(window,dc);return frame;
}
}

// 显式临时偏好路径，关宿主轮询以隔离画面变化；strict 才把像素差/意外偏好写入转成失败码。
int RunWorkspaceRepaintProbe(bool strict){
    using namespace cred::ui;
    const auto folder=std::filesystem::temp_directory_path()/(L"cred-r8-repaint-"+std::to_wstring(GetCurrentProcessId()));WorkspaceOptions options;options.user_config_path=folder/L"user_config.jsonl";
    auto app=CreateAppWindow(GetModuleHandleW(nullptr),cred::AppContext{},options);if(!app)return 1;ShowWindow(app,SW_SHOW);KillTimer(app,92);SendMessageW(app,WM_COMMAND,kWorkspaceSettings,0);SetWindowPos(app,HWND_TOP,0,0,1000,540,SWP_SHOWWINDOW);SetFocus(GetDlgItem(app,15806));PumpFrames();
    wchar_t destination[32768]{};GetEnvironmentVariableW(L"CRED_UI_PREVIEW_DIR",destination,32768);std::filesystem::path output=destination;if(!output.empty())std::filesystem::create_directories(output);
    auto path=[&](const std::wstring& name){return output.empty()?std::filesystem::path{}:output/name;};
    size_t differences=0;int frame_id=0;
    auto compare=[&](const std::wstring& step){
        PumpFrames();const auto prefix=std::to_wstring(++frame_id)+L"-"+step;const auto normal=Capture(app,path(prefix+L"-normal.bmp"));
        // 对照帧只用于查出缺失的无效区域；被测帧来自正常 WM_PAINT，不用 PrintWindow。
        RedrawWindow(app,nullptr,nullptr,RDW_INVALIDATE|RDW_ERASE|RDW_ALLCHILDREN);PumpFrames();const auto clean=Capture(app,path(prefix+L"-reference.bmp"));size_t changed=0;
        for(size_t offset=0;offset<normal.pixels.size();offset+=4)if(memcmp(normal.pixels.data()+offset,clean.pixels.data()+offset,3))++changed;
        differences+=changed;SCROLLINFO scroll{sizeof(scroll),SIF_ALL};GetScrollInfo(app,SB_VERT,&scroll);std::cout<<"R8 repaint frame "<<frame_id<<" changed_pixels="<<changed<<" size="<<normal.width<<"x"<<normal.height<<" scroll="<<scroll.nPos<<"/"<<scroll.nMax<<" page="<<scroll.nPage<<"\n";
    };
    compare(L"initial");SetWindowPos(app,nullptr,0,0,740,600,SWP_NOMOVE|SWP_NOZORDER);compare(L"scroll-viewport");for(int repeat=0;repeat<2;++repeat){SendMessageW(app,WM_VSCROLL,SB_PAGEDOWN,0);compare(L"down");SendMessageW(app,WM_VSCROLL,SB_TOP,0);compare(L"up");}
    SCROLLINFO info{sizeof(info),SIF_POS};info.nPos=100;SetScrollInfo(app,SB_VERT,&info,FALSE);SendMessageW(app,WM_VSCROLL,SB_THUMBTRACK,0);compare(L"thumb");
    auto* session=reinterpret_cast<WorkspaceSession*>(GetPropW(app,L"CredWorkspaceSession"));session->preferences.value.navigation_width=180;SendMessageW(app,kWorkspacePreferencesChanged,0,0);compare(L"navigation-width");
    SetWindowPos(app,nullptr,0,0,740,600,SWP_NOMOVE|SWP_NOZORDER);compare(L"resize");
    RECT viewport{0,0,1110,760};SendMessageW(app,WM_DPICHANGED,MAKELONG(144,144),reinterpret_cast<LPARAM>(&viewport));compare(L"dpi");
    SendMessageW(app,WM_COMMAND,kWorkspaceHome,0);SendMessageW(app,WM_COMMAND,kWorkspaceBack,0);compare(L"return");
    const bool no_write=!std::filesystem::exists(options.user_config_path);DestroyWindow(app);PumpFrames();std::cout<<"R8 normal repaint differences="<<differences<<"; preference_file_absent="<<no_write<<"\n";return strict&&(differences||!no_write)?1:0;
}

// 固定半屏宽度仅改变高度并穿插滚动；不是通用尺寸矩阵，检查正常图与全重绘图逐像素一致。
int RunHomepageResizeProbe(){
    using namespace cred::ui;
    WorkspaceOptions options;options.user_config_path=std::filesystem::temp_directory_path()/(L"cred-home-resize-"+std::to_wstring(GetCurrentProcessId()))/L"settings.jsonl";
    const auto app=CreateAppWindow(GetModuleHandleW(nullptr),cred::AppContext{},options);if(!app)return 1;
    KillTimer(app,92);theme::UpdateDpi(app,96);ShowWindow(app,SW_SHOWNOACTIVATE);SetFocus(app);
    wchar_t destination[32768]{};GetEnvironmentVariableW(L"CRED_UI_PREVIEW_DIR",destination,32768);const std::filesystem::path output=destination;
    if(!output.empty())std::filesystem::create_directories(output);
    size_t differences=0;int frame_id=0;
    const auto compare=[&](const wchar_t* step){
        PumpFrames();const auto prefix=L"resize-"+std::to_wstring(++frame_id)+L"-"+step;
        const auto path=[&](const wchar_t* suffix){return output.empty()?std::filesystem::path{}:output/(prefix+suffix);};
        const auto normal=Capture(app,path(L"-normal.bmp"));
        // 先取正常拖动后的客户区，再强制重绘；逐像素对照用于捕获残留旧帧。
        RedrawWindow(app,nullptr,nullptr,RDW_INVALIDATE|RDW_ERASE|RDW_ALLCHILDREN);PumpFrames();const auto reference=Capture(app,path(L"-reference.bmp"));
        size_t changed=0;for(size_t offset=0;offset<normal.pixels.size();offset+=4)if(memcmp(normal.pixels.data()+offset,reference.pixels.data()+offset,3))++changed;
        differences+=changed;std::cout<<"Homepage resize frame "<<frame_id<<" changed_pixels="<<changed<<" size="<<normal.width<<"x"<<normal.height<<"\n";
    };
    // 固定半屏宽度，仅上下改变高度，并穿插滚动；不扩展为尺寸或DPI矩阵。
    SetWindowPos(app,HWND_TOP,0,0,800,600,SWP_NOACTIVATE);compare(L"initial");
    SetWindowPos(app,nullptr,0,0,800,740,SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);compare(L"grow");
    SendMessageW(app,WM_VSCROLL,SB_PAGEDOWN,0);compare(L"down");
    SetWindowPos(app,nullptr,0,0,800,560,SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);compare(L"shrink");
    SetWindowPos(app,nullptr,0,0,800,680,SWP_NOMOVE|SWP_NOZORDER|SWP_NOACTIVATE);compare(L"regrow");
    SendMessageW(app,WM_VSCROLL,SB_TOP,0);compare(L"top");
    const bool untouched=!std::filesystem::exists(options.user_config_path);DestroyWindow(app);PumpFrames();
    std::cout<<"Homepage resize differences="<<differences<<"; preference_file_absent="<<untouched<<"\n";return differences||!untouched?1:0;
}

namespace {
// 子类计数仅在同步滚动消息派发期间生效，区分异步正常重绘与不应发生的同步 WM_PAINT/边界移动。
struct ScrollTrace {
    bool dispatching=false;
    int synchronous_paints=0, moves=0;
};
LRESULT CALLBACK TraceScrollPaint(HWND hwnd,UINT message,WPARAM wp,LPARAM lp,UINT_PTR,DWORD_PTR data){
    auto& trace=*reinterpret_cast<ScrollTrace*>(data);
    if(trace.dispatching&&message==WM_PAINT)++trace.synchronous_paints;
    if(trace.dispatching&&message==WM_WINDOWPOSCHANGED){const auto position=reinterpret_cast<WINDOWPOS*>(lp);if(!(position->flags&SWP_NOMOVE)||!(position->flags&SWP_NOSIZE))++trace.moves;}
    return DefSubclassProc(hwnd,message,wp,lp);
}
std::vector<HWND> ScrollChildren(HWND parent){
    std::vector<HWND> children;
    EnumChildWindows(parent,[](HWND child,LPARAM value)->BOOL{reinterpret_cast<std::vector<HWND>*>(value)->push_back(child);return TRUE;},reinterpret_cast<LPARAM>(&children));
    return children;
}
struct ScrollControls {
    std::vector<HWND> handles;
    std::vector<std::wstring> values;
};
ScrollControls RememberScrollControls(HWND parent){
    ScrollControls result;result.handles=ScrollChildren(parent);
    for(const auto child:result.handles)result.values.push_back(cred::ui::controls::ReadText(child));
    return result;
}
bool SameScrollControls(HWND parent,const ScrollControls& before){
    if(ScrollChildren(parent)!=before.handles)return false;
    for(size_t i=0;i<before.handles.size();++i)if(!IsWindow(before.handles[i])||cred::ui::controls::ReadText(before.handles[i])!=before.values[i])return false;
    return true;
}
RECT ProbeWorkArea(HWND window){
    MONITORINFO monitor{sizeof(monitor)};
    if(!GetMonitorInfoW(MonitorFromWindow(window,MONITOR_DEFAULTTONEAREST),&monitor))
        throw std::runtime_error("Monitor work area unavailable");
    return monitor.rcWork;
}
void FitProbeWindow(HWND window,int wanted_width,int wanted_height){
    const auto work=ProbeWorkArea(window);
    const LONG width=std::min<LONG>(wanted_width,work.right-work.left);
    const LONG height=std::min<LONG>(wanted_height,work.bottom-work.top);
    if(!SetWindowPos(window,HWND_TOP,work.left+(work.right-work.left-width)/2,work.top+(work.bottom-work.top-height)/2,width,height,SWP_SHOWWINDOW))
        throw std::runtime_error("Cannot place fixture window within monitor work area");
}
bool EntireClientVisible(HWND window){
    RECT client{}, intersection{};GetClientRect(window,&client);
    MapWindowPoints(window,HWND_DESKTOP,reinterpret_cast<POINT*>(&client),2);
    const auto work=ProbeWorkArea(window);
    bool visible=IsWindowVisible(window)&&IntersectRect(&intersection,&client,&work)&&EqualRect(&client,&intersection);
    // 既检查底部工具栏/页面裁剪，也能识别另一个顶层窗口遮住了目标。
    for(const auto x:{client.left,(client.left+client.right)/2,client.right-1})
        for(const auto y:{client.top,(client.top+client.bottom)/2,client.bottom-1}){
            const auto hit=WindowFromPoint({x,y});
            if(hit!=window&&!IsChild(window,hit))visible=false;
        }
    if(!visible)std::cerr<<"partial client: screen="<<client.left<<","<<client.top<<","<<client.right<<","<<client.bottom
        <<" work="<<work.left<<","<<work.top<<","<<work.right<<","<<work.bottom<<"\n";
    return visible;
}
bool PaintedScrollFrame(const Frame& frame){
    // 当前合成页面及字段控件使用浅色主题。每一行都应有背景/描边，不应含整行、整列读取为黑的无效带。
    bool varied=false;
    std::vector<bool> columns(frame.width);
    for(int y=0;y<frame.height;++y){
        bool painted_row=false;
        for(int x=0;x<frame.width;++x){
            const auto* pixel=frame.pixels.data()+(static_cast<size_t>(y)*frame.width+x)*4;
            if(pixel[0]||pixel[1]||pixel[2]){painted_row=true;columns[x]=true;}
            if(memcmp(pixel,frame.pixels.data(),3))varied=true;
        }
        if(!painted_row)return false;
    }
    return varied&&std::all_of(columns.begin(),columns.end(),[](bool painted){return painted;});
}
struct FolderScrollProbe {
    int failures=0, checks=0, frame=0;
    bool editor_seen=false;
    std::wstring editor_label;
    std::filesystem::path output;
    void Check(bool condition,const char* message){++checks;if(!condition){++failures;std::cerr<<"folder scroll failure: "<<message<<"\n";}}
    void Compare(HWND window,const std::wstring& name){
        PumpFrames();const auto prefix=L"scroll-"+std::to_wstring(++frame)+L"-"+name;
        const auto path=[&](const wchar_t* suffix){return output.empty()?std::filesystem::path{}:output/(prefix+suffix);};
        if(!EntireClientVisible(window)){Check(false,"Entire scroll viewport must be visible before capture");return;}
        const auto normal=Capture(window,path(L"-normal.bmp"),true);
        Check(PaintedScrollFrame(normal),"Normal scroll frame must include content and painted rows and columns");
        // 正常消息绘制之后才取参考帧，比较范围是客户区，不使用 PrintWindow。
        RedrawWindow(window,nullptr,nullptr,RDW_INVALIDATE|RDW_ERASE|RDW_ALLCHILDREN);PumpFrames();
        const auto reference=Capture(window,path(L"-reference.bmp"),true);size_t changed=0;
        Check(PaintedScrollFrame(reference),"Reference scroll frame must include content and painted rows and columns");
        Check(normal.width==reference.width&&normal.height==reference.height,"Reference frame dimensions must remain stable");
        if(normal.pixels.size()==reference.pixels.size())for(size_t offset=0;offset<normal.pixels.size();offset+=4)if(memcmp(normal.pixels.data()+offset,reference.pixels.data()+offset,3))++changed;
        std::cout<<"folder scroll frame "<<frame<<" changed_pixels="<<changed<<" size="<<normal.width<<"x"<<normal.height<<"\n";
        Check(changed==0,"Normal scroll paint must match a full invalidation without stale pixels");
    }
    // 保存所有字段句柄与显示值，再挂临时跟踪子类；滚动后应保持同一控件与值，最后移除子类以免栈上 trace 悬挂。
    void Exercise(HWND window,const std::wstring& label){
        SetFocus(window);PumpFrames();const auto before=RememberScrollControls(window);
        ScrollTrace trace;auto traced=before.handles;traced.push_back(window);for(const auto child:traced)SetWindowSubclass(child,TraceScrollPaint,71,reinterpret_cast<DWORD_PTR>(&trace));
        const auto dispatch=[&](int command){trace.dispatching=true;SendMessageW(window,WM_VSCROLL,command,0);trace.dispatching=false;};
        Compare(window,label+L"-initial");
        SCROLLINFO info{sizeof(info),SIF_ALL};GetScrollInfo(window,SB_VERT,&info);Check(info.nMax>=static_cast<int>(info.nPage),"Probe must exercise scrollable content");
        dispatch(SB_TOP);
        RECT footer_before{}, footer_after{};
        const auto footer=GetDlgItem(window,12002);
        if(footer)GetWindowRect(footer,&footer_before);
        const auto wheel=[&](int amount){
            trace.dispatching=true;SendMessageW(window,WM_MOUSEWHEEL,MAKEWPARAM(0,amount),0);trace.dispatching=false;
        };
        // 同一消息批次连续滚动、反向，避免每次输入之间强制全刷掩盖上一帧损伤。
        wheel(-WHEEL_DELTA);wheel(-WHEEL_DELTA);wheel(WHEEL_DELTA);
        GetScrollInfo(window,SB_VERT,&info);Check(info.nPos>0,"Wheel burst must move the scrolling viewport");
        Compare(window,label+L"-wheel-reversal");
        if(footer){GetWindowRect(footer,&footer_after);Check(EqualRect(&footer_before,&footer_after),"Field editor footer must stay fixed");}
        dispatch(SB_TOP);
        for(int repeat=0;repeat<2;++repeat){dispatch(SB_PAGEDOWN);Compare(window,label+L"-down");dispatch(SB_PAGEUP);Compare(window,label+L"-up");Check(SameScrollControls(window,before),"Scrolling must preserve field control handles and values");}
        dispatch(SB_TOP);PumpFrames();trace.moves=0;dispatch(SB_TOP);dispatch(SB_TOP);Check(trace.moves==0,"Repeated top boundary must not move child controls");
        dispatch(SB_BOTTOM);PumpFrames();trace.moves=0;dispatch(SB_BOTTOM);dispatch(SB_BOTTOM);Check(trace.moves==0,"Repeated bottom boundary must not move child controls");
        Compare(window,label+L"-bottom");dispatch(SB_TOP);Compare(window,label+L"-top");
        Check(trace.synchronous_paints==0,"Scroll dispatch must not force synchronous WM_PAINT");Check(SameScrollControls(window,before),"Boundary scrolling must preserve fields");
        for(const auto child:traced)RemoveWindowSubclass(child,TraceScrollPaint,71);
    }
};
FolderScrollProbe* active_scroll_probe=nullptr;
HWND ProbeEditor(){
    HWND found=nullptr;
    EnumThreadWindows(GetCurrentThreadId(),[](HWND hwnd,LPARAM value)->BOOL{
        wchar_t name[64]{};GetClassNameW(hwnd,name,64);
        if(IsWindowVisible(hwnd)&&wcscmp(name,L"CredLedgerCredRecordDialog")==0){
            *reinterpret_cast<HWND*>(value)=hwnd;return FALSE;
        }
        return TRUE;
    },reinterpret_cast<LPARAM>(&found));
    return found;
}
void CALLBACK InspectScrollEditor(HWND,UINT,UINT_PTR timer,DWORD){
    const auto editor=ProbeEditor();if(!editor)return;
    KillTimer(nullptr,timer);auto& probe=*active_scroll_probe;probe.editor_seen=true;
    // 展开已有组后再记录句柄；被测滚动过程不能重建字段控件。
    const auto children=ScrollChildren(editor);
    for(const auto child:children)if(cred::ui::controls::ReadText(child).rfind(L"▶ ",0)==0)SendMessageW(editor,WM_COMMAND,MAKEWPARAM(GetDlgCtrlID(child),BN_CLICKED),reinterpret_cast<LPARAM>(child));
    FitProbeWindow(editor,980,650);PumpFrames();probe.Exercise(editor,probe.editor_label);SendMessageW(editor,WM_COMMAND,12002,0);
}

int close_prompts=0;
HWND dirty_editor=nullptr;
LRESULT CALLBACK DiscardDraft(int code,WPARAM wp,LPARAM lp){
    const auto hwnd=reinterpret_cast<HWND>(wp);
    if(code==HCBT_ACTIVATE&&dirty_editor&&GetWindow(hwnd,GW_OWNER)==dirty_editor&&GetDlgItem(hwnd,IDNO)){
        ++close_prompts;PostMessageW(hwnd,WM_COMMAND,IDNO,0);
    }
    return CallNextHookEx(nullptr,code,wp,lp);
}
void CALLBACK CloseChangedField(HWND,UINT,UINT_PTR timer,DWORD){
    dirty_editor=ProbeEditor();if(!dirty_editor)return;
    KillTimer(nullptr,timer);
    SetWindowTextW(GetDlgItem(dirty_editor,12200),L"Changed fixture");
    SendMessageW(dirty_editor,WM_COMMAND,12002,0);
    dirty_editor=nullptr;
}
}

// 在虚构凭证副本展开详情/编辑器后测滚动；同一文档布局仅初次测量，边界重复滚动不应重建字段或强制同步绘制。
namespace {
std::atomic<const char*> scroll_stage{"entry"};
void ScrollStage(const char* stage){
    scroll_stage.store(stage);
    std::cerr<<"folder scroll stage: "<<stage<<std::endl;
}
int ExerciseFolderScroll(){
    using namespace cred::ui;
    ScrollStage("create and copy synthetic credential fixture");
    FolderScrollProbe probe;const auto root=std::filesystem::temp_directory_path()/(L"cred-folder-scroll-"+std::to_wstring(GetCurrentProcessId())+L"-"+std::to_wstring(GetTickCount64()));
    std::filesystem::create_directories(root);
    const auto source=root/L"source";std::filesystem::copy(std::filesystem::path(CRED_TEST_FIXTURE_DIR),source,std::filesystem::copy_options::recursive);
    const auto contract_path=source/L"folder-contract.jsonl";std::ifstream input(contract_path,std::ios::binary);std::string contracts,line;
    if(!input)throw std::runtime_error("Cannot open the copied folder contract");
    while(std::getline(input,line)){if(line.empty())continue;auto declaration=nlohmann::json::parse(line);if(declaration["file"]=="L0_2-ServiceKeys.jsonl")declaration["field_labels"]["name"]="Long bilingual service-key field label for scroll repaint / 服务密钥滚动重绘长字段标签";contracts+=declaration.dump()+"\n";}input.close();{std::ofstream output(contract_path,std::ios::binary|std::ios::trunc);output<<contracts;}
    WorkspaceOptions options;options.credential_directory=source;options.workspace_root=root/L"workspaces";options.permissions_directory=options.workspace_root/L"permissions_management";options.user_config_path=root/L"settings.jsonl";
    ScrollStage("seed synthetic workspaces");
    std::string error;
    if(!PrepareWorkspaceFiles(source,options.workspace_root,cred::executable_directory(),error)){
        std::cerr<<"folder scroll fixture creation failed: "<<error<<"\n";return 1;
    }
    ScrollStage("create workspace host");
    const auto app=CreateAppWindow(GetModuleHandleW(nullptr),cred::AppContext{},options);probe.Check(app!=nullptr,"Folder scroll application must create");if(!app)return 1;
    ScrollStage("select credential workspace and detail");
    KillTimer(app,92);FitProbeWindow(app,1500,900);SendMessageW(app,WM_COMMAND,kWorkspaceFolder,0);
    auto* session=reinterpret_cast<WorkspaceSession*>(GetPropW(app,L"CredWorkspaceSession"));
    if(!session||!IsWindow(session->pages[1]))throw std::runtime_error("Credential workspace page unavailable");
    const auto page=session->pages[1];
    reinterpret_cast<ProxyRuntime*>(GetPropW(app,L"CredProxyRuntime"))->test_adapter=[](const auto&,const auto&){return ProxyObservation{true,false,true,"stopped"};};
    probe.Check(SelectFolderCollection(page,"L0_2-ServiceKeys.jsonl")&&SelectFolderRecord(page,"demo-key-openai-1"),"Service-key record must select");
    auto* state=reinterpret_cast<folder::FolderViewState*>(GetWindowLongPtrW(page,GWLP_USERDATA));
    if(!state||!state->detail_host){DestroyWindow(app);return 1;}
    SendMessageW(app,WM_VSCROLL,SB_BOTTOM,0);PumpFrames();
    wchar_t destination[32768]{};if(GetEnvironmentVariableW(L"CRED_UI_PREVIEW_DIR",destination,32768)){probe.output=destination;std::filesystem::create_directories(probe.output);}
    for(size_t g=0;g<state->group_buttons.size();++g)if(state->group_buttons[g]&&state->group_collapsed[g])SendMessageW(state->detail_host,WM_COMMAND,MAKEWPARAM(GetDlgCtrlID(state->group_buttons[g]),BN_CLICKED),reinterpret_cast<LPARAM>(state->group_buttons[g]));
    PumpFrames();const auto group=std::find_if(state->group_buttons.begin(),state->group_buttons.end(),[](HWND button){return button!=nullptr;});
    if(group!=state->group_buttons.end()){const auto toggle=[&]{SendMessageW(state->detail_host,WM_COMMAND,MAKEWPARAM(GetDlgCtrlID(*group),BN_CLICKED),reinterpret_cast<LPARAM>(*group));};toggle();probe.Compare(state->detail_host,L"detail-collapsed");toggle();probe.Compare(state->detail_host,L"detail-expanded");}
    probe.Exercise(state->detail_host,L"detail");
    const auto data_path=source/L"L0_2-ServiceKeys.jsonl";std::ifstream before_input(data_path,std::ios::binary);const std::string before{std::istreambuf_iterator<char>(before_input),{}};before_input.close();
    const auto exercise_editor=[&](HWND owner,const std::wstring& label){
        probe.editor_label=label;probe.editor_seen=false;active_scroll_probe=&probe;
        const auto timer=SetTimer(nullptr,0,20,InspectScrollEditor);SendMessageW(owner,WM_COMMAND,kFolderEdit,0);
        KillTimer(nullptr,timer);active_scroll_probe=nullptr;probe.Check(probe.editor_seen,"Secondary editor scroll probe must run");
    };
    ScrollStage("credential record editor");
    exercise_editor(page,L"credential-editor");
    std::ifstream after_input(data_path,std::ios::binary);const std::string after{std::istreambuf_iterator<char>(after_input),{}};probe.Check(before==after,"Cancelled editor scrolling must not append a revision");
    ScrollStage("select local API relay detail");
    const auto config=options.workspace_root/"credential_proxy"/"proxy-demo-bind-hermes-host-1.jsonl";
    const auto original=cred::load_gateway_config(config);
    SendMessageW(app,WM_COMMAND,IDM_GATEWAY,0);
    const auto relay=session->pages[1];
    const auto device=cred::grant_partition(config.parent_path(),"Host-1").filename().u8string();
    const bool selected=original.ok&&SelectFolderCollection(relay,device)&&SelectFolderRecord(relay,original.value.value("id",std::string()));
    probe.Check(selected,"Actual local API relay record must select");
    if(selected){
        auto* relay_state=reinterpret_cast<folder::FolderViewState*>(GetWindowLongPtrW(relay,GWLP_USERDATA));
        SendMessageW(app,WM_VSCROLL,SB_BOTTOM,0);PumpFrames();
        for(size_t g=0;g<relay_state->group_buttons.size();++g)if(relay_state->group_buttons[g]&&relay_state->group_collapsed[g])
            SendMessageW(relay_state->detail_host,WM_COMMAND,MAKEWPARAM(GetDlgCtrlID(relay_state->group_buttons[g]),BN_CLICKED),reinterpret_cast<LPARAM>(relay_state->group_buttons[g]));
        probe.Exercise(relay_state->detail_host,L"relay-detail");
        ScrollStage("local API relay editor");
        exercise_editor(relay,L"relay-editor");
        probe.Check(cred::load_gateway_config(config).snapshot==original.snapshot,"Scrolling and cancelling must preserve the relay revision");
    }
    // 带字段级草稿判定的使用者关闭一次只收到一个保存选择，放弃不能进入保存回调。
    ScrollStage("discard changed field once");
    ContractField field;field.key="name";field.label={"名称","Name"};field.type="string";field.access="editable";
    const nlohmann::json initial={{"name","Initial"}};nlohmann::json result;int saves=0;
    close_prompts=0;
    const auto hook=SetWindowsHookExW(WH_CBT,DiscardDraft,nullptr,GetCurrentThreadId());
    probe.Check(hook!=nullptr,"Draft prompt hook must install on the synthetic thread");
    if(hook){
        const auto timer=SetTimer(nullptr,0,20,CloseChangedField);
        if(timer)ShowFieldDialog(app,L"Fixture editor",{field},&initial,result,[&](const auto&){++saves;return std::string();},{},nullptr,nullptr,true);
        KillTimer(nullptr,timer);UnhookWindowsHookEx(hook);
        probe.Check(close_prompts==1&&saves==0,"Discard must prompt once and keep the field draft unwritten");
    }
    DestroyWindow(app);PumpFrames();std::cout<<"folder scroll checks="<<probe.checks<<" failures="<<probe.failures<<"\n";return probe.failures?1:0;
}
}

int RunFolderScrollProbe(){
    // 此入口是独立测试进程；原生异常和超时应打印阶段并退出失败，不能等待桌面弹窗。
    SetErrorMode(GetErrorMode()|SEM_FAILCRITICALERRORS|SEM_NOGPFAULTERRORBOX);
    _set_abort_behavior(0,_WRITE_ABORT_MSG|_CALL_REPORTFAULT);
#ifdef _DEBUG
    for(int kind:{_CRT_WARN,_CRT_ERROR,_CRT_ASSERT}){_CrtSetReportMode(kind,_CRTDBG_MODE_FILE);_CrtSetReportFile(kind,_CRTDBG_FILE_STDERR);}
#endif
    std::set_terminate([]{
        std::fprintf(stderr,"folder scroll terminated in %s\n",scroll_stage.load());std::fflush(stderr);std::_Exit(134);
    });
    const HANDLE finished=CreateEventW(nullptr,TRUE,FALSE,nullptr);
    if(!finished){std::cerr<<"Cannot create folder scroll watchdog event\n";return 1;}
    std::thread watchdog([finished]{
        if(WaitForSingleObject(finished,75000)!=WAIT_OBJECT_0){
            std::fprintf(stderr,"folder scroll timeout in %s\n",scroll_stage.load());std::fflush(stderr);std::_Exit(124);
        }
    });
    int status=1;
    try {status=ExerciseFolderScroll();}
    catch(const std::exception& e){std::cerr<<"folder scroll error in "<<scroll_stage.load()<<": "<<e.what()<<std::endl;}
    catch(...){std::cerr<<"folder scroll unknown error in "<<scroll_stage.load()<<std::endl;}
    SetEvent(finished);watchdog.join();CloseHandle(finished);return status;
}

namespace {
// 纯平移应保留控件像素，不经过先擦白再补绘；显式失效作为计数器的正向校验。
// 原生显示动画可能在首次状态命中后继续投递窗口位置消息；稳定250ms后才开始下一次转换。
// 总截止仍为1秒；若隐藏窗口被重新显示或最大化丢失，则持续状态断言仍失败。
template<class Ready> bool WaitPresentation(HWND window,Ready ready){
    const auto deadline=GetTickCount64()+1000;
    ULONGLONG stable_since=0;
    do {
        PumpFrames();
        const auto now=GetTickCount64();
        if(ready()) {
            if(!stable_since)stable_since=now;
            if(now-stable_since>=250)return true;
        }else stable_since=0;
        MsgWaitForMultipleObjects(0,nullptr,FALSE,10,QS_ALLINPUT);
    }while(GetTickCount64()<deadline);
    WINDOWPLACEMENT placement{sizeof(placement)};GetWindowPlacement(window,&placement);
    std::cout<<"presentation state timeout visible="<<IsWindowVisible(window)<<" iconic="<<IsIconic(window)
        <<" zoomed="<<IsZoomed(window)<<" show_cmd="<<placement.showCmd<<"\n";
    return false;
}
struct PresentationTrace {int erases=0;};
LRESULT CALLBACK PresentationPaint(HWND hwnd,UINT message,WPARAM wp,LPARAM lp,UINT_PTR,DWORD_PTR data){
    if(message==WM_ERASEBKGND)++reinterpret_cast<PresentationTrace*>(data)->erases;
    return DefSubclassProc(hwnd,message,wp,lp);
}
bool CheckTranslationPaint(HWND parent,bool scroll){
    using namespace cred::ui;
    const auto label=controls::Label(parent,18991,L"Synthetic scroll content / 合成滚动内容");
    SetWindowPos(label,HWND_TOP,40,180,280,80,SWP_SHOWWINDOW);
    PumpFrames();PresentationTrace trace;
    SetWindowSubclass(label,PresentationPaint,190,reinterpret_cast<DWORD_PTR>(&trace));
    RedrawWindow(label,nullptr,nullptr,RDW_INVALIDATE|RDW_ERASE);PumpFrames();const bool observed=trace.erases>0;trace.erases=0;
    if(scroll)SendMessageW(parent,WM_VSCROLL,SB_LINEDOWN,0);
    else {controls::ChildLayout layout(parent);layout.Place(label,60,180,280,80);layout.Apply();}
    PumpFrames();
    std::cout<<"presentation translation "<<(scroll?"modal":"primary")<<" background_erases="<<trace.erases<<" counter_verified="<<observed<<"\n";
    const bool ok=observed&&trace.erases==0;
    RemoveWindowSubclass(label,PresentationPaint,190);DestroyWindow(label);return ok;
}
bool modal_transition=false;
LRESULT CALLBACK PresentationModal(HWND hwnd,UINT message,WPARAM wp,LPARAM lp){
    if(message==WM_CREATE){SetTimer(hwnd,1,60,nullptr);return 0;}
    if(message==WM_TIMER){KillTimer(hwnd,1);modal_transition=CheckTranslationPaint(hwnd,true);DestroyWindow(hwnd);return 0;}
    if(message==WM_CLOSE){DestroyWindow(hwnd);return 0;}
    return DefWindowProcW(hwnd,message,wp,lp);
}
}
// 同一入口覆盖切页、重复点击、最小化恢复和共享平移路径，资料均来自合成宿主。
int RunWindowPresentationProbe(){
    using namespace cred::ui;int failures=0;
    const auto check=[&](bool ok,const char* name){std::cout<<"presentation "<<name<<"="<<ok<<"\n";if(!ok)++failures;};
    const auto app=CreateTestAppWindow(GetModuleHandleW(nullptr));if(!app)return 1;
    KillTimer(app,92);ShowWindow(app,SW_SHOW);PumpFrames();ShowWindow(app,SW_SHOWMAXIMIZED);
    const auto shown_maximized=[&]{return IsZoomed(app)&&!IsIconic(app)&&IsWindowVisible(app);};
    check(WaitPresentation(app,shown_maximized),"maximized-precondition");
    SendMessageW(app,WM_COMMAND,kWorkspaceSettings,0);check(WaitPresentation(app,shown_maximized),"navigate-preserves-maximized");
    ShowWindow(app,SW_SHOWMAXIMIZED);check(WaitPresentation(app,shown_maximized),"repeat-maximized-precondition");
    SendMessageW(app,WM_COMMAND,kWorkspaceSettings,0);check(WaitPresentation(app,shown_maximized),"repeat-preserves-maximized");
    ShowWindow(app,SW_MINIMIZE);check(WaitPresentation(app,[&]{return IsIconic(app)!=FALSE;}),"minimized-precondition");
    SendMessageW(app,WM_COMMAND,kWorkspaceSettings,0);check(WaitPresentation(app,[&]{return !IsIconic(app)&&IsWindowVisible(app);}),"restore-minimized");
    ShowWindow(app,SW_SHOWMAXIMIZED);check(WaitPresentation(app,shown_maximized),"hide-maximized-precondition");
    ShowWindow(app,SW_HIDE);check(WaitPresentation(app,[&]{return IsZoomed(app)&&!IsWindowVisible(app);}),"hidden-maximized-precondition");
    SendMessageW(app,WM_COMMAND,kWorkspaceSettings,0);check(WaitPresentation(app,shown_maximized),"show-preserves-maximized");
    ShowWindow(app,SW_RESTORE);FitProbeWindow(app,900,650);PumpFrames();check(CheckTranslationPaint(app,false),"primary-preserves-content");
    modal_transition=false;RECT area{};GetWindowRect(app,&area);
    RunModal(app,L"CredSyntheticPresentationModal",PresentationModal,L"Synthetic scroll",nullptr,ModalOptions{{550,600,area.left+30,area.top+20},false,0,900});
    check(modal_transition,"modal-preserves-content");DestroyWindow(app);PumpFrames();return failures?1:0;
}
