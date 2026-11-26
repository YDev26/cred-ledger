// 主窗口装配层：会话/导航、功能子页、只读后台加载、代理运行控制和双托盘在此协作。
// 领域验证留在功能用例；窗口状态只由 UI 线程改动，工作线程用拥有参数的邮箱返回结果。
#include "pipeline/L3_5-Preferences/L4_5_1-UserConfig.h"
#include "pipeline/L3_4-Git/L4_4_2-GitConfig.h"
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L5-Workspace/L5-AppWindow.h"
#include "pipeline/L2-Common/L2_3-UiLayers.h"
#include "pipeline/L2-Common/L2_3-UiReadTask.h"
#include "pipeline/L1-Core/L1-Events.h"

#include <algorithm>
#include <commctrl.h>

#include "pipeline/L2-Common/L2_3-AppCommands.h"
#include "pipeline/L2-Common/L2_3-AppActions.h"
#include "pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.h"
#include "pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h"
#include "pipeline/L2-Common/L2_3-WorkspaceUi.h"
#include "pipeline/L3_5-Preferences/L4_5_2-UserSettingsPage.h"
#include "pipeline/L2-Common/L2_3-WorkspaceContract.h"
#include <array>
#include <optional>
#include "pipeline/L2-Common/L2_1-FolderRepository.h"
#include "pipeline/L2-Common/L2_2-Log.h"
#include "pipeline/L2-Common/L2_3-AppIcon.h"
#include "pipeline/L2-Common/L2_3-FolderDialogs.h"
#include "pipeline/L3_1-Credentials/L4_1_3-FolderCommands.h"
#include "pipeline/L2-Common/L2_3-FolderPicker.h"
#include "pipeline/L3_1-Credentials/L4_1_3-FolderUi.h"
#include "pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.h"
#include "pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.h"
#include "pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.h"
#include "pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.h"
#include "pipeline/L3_4-Git/L4_4_3-GitProjection.h"
#include "pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.h"
#include "pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.h"
#include "pipeline/L3_4-Git/L4_4_3-GitHelperUi.h"
#include "pipeline/L2-Common/L2_3-UiTheme.h"
#include "pipeline/L5-Workspace/L5-WelcomeUi.h"
#include "pipeline/L5-Workspace/L5-InitializationGuide.h"
#include "pipeline/L5-Workspace/L5-WorkspaceSeed.h"
#include "pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.h"
#include "pipeline/L2-Common/L2_2-Platform.h"

namespace cred::ui {
namespace {
constexpr wchar_t kAppClass[] = L"CredLedgerCredentialApp";

struct AppCreate {cred::AppContext context;WorkspaceOptions options;};
// WM_CREATE 分配、WM_NCDESTROY 释放。缓存页面属于主窗口子树，runtime/tray 是宿主成员，须比其借用者活得更久。
struct AppState : WorkspaceSession {
    cred::AppContext context;
    PageLayer page;
    ReadTask<cred::FolderLoad> folder_read;
    std::filesystem::path read_path,read_workspace_directory,demo_root,personal_workspace,pending_workspace;
    std::filesystem::path development_source,development_root;
    ProxyRuntime runtime;
    AiAccessTray tray,management_tray{true};
    HWND back=nullptr,navigation=nullptr,path=nullptr,choose=nullptr;
    HWND demo_tips=nullptr,continue_guide=nullptr;
    bool demo_tutorial=false;
    int demo_content_top=196;
    bool management_open=true,icon_error=false,running_before=false;
    bool laying_out=false,creating=true;
    int layout_sidebar=0,read_feature=1;
    std::vector<std::string> navigation_files;
    std::optional<NavigationEntry> transition;
};

int ContentTop(const AppState& state){return state.active==0?0:theme::Px(state.demo_tutorial?state.demo_content_top:state.feature==1?60:0);}
bool Navigate(HWND hwnd,AppState& state,int index,bool back=false,bool approved=false,int feature=0,bool collections=false);
NavigationEntry CurrentEntry(const AppState& state){
    return {state.active,state.feature>=1&&state.feature<=4?state.folders[state.feature]:std::filesystem::path{},state.object,state.feature,state.collections};
}
WorkspaceAdapter AdapterFor(AppState& state,int feature,const std::filesystem::path& source,const std::filesystem::path& permissions){
    if(feature==2)return GitWorkspaceAdapter(source);
    if(feature==3)return ProxyWorkspaceAdapter(source,permissions,state.runtime);
    if(feature==4)return PermissionWorkspaceAdapter(source);
    return {};
}
WorkspaceAdapter AdapterFor(AppState& state,int feature){return AdapterFor(state,feature,state.folders[1],state.options.permissions_directory);}
bool SetWorkspaceFolder(HWND hwnd,AppState& state,const cred::FolderLoad& folder,int feature=0);
void RefreshNavigation(AppState& state);
void LayoutApp(HWND hwnd,AppState& state);
bool OpenFeatureTool(HWND hwnd,AppState& state,int action=0);
bool ApplyGuide(HWND hwnd,AppState& state,const GuideResult& result);
bool EnsureCoreWorkspace(HWND hwnd,AppState& state,int feature);
bool RunGuide(HWND hwnd,AppState& state,int requested);
void RecordGuide(HWND hwnd,AppState& state,const std::string& status,const std::string& note="");
void OpenAiAccess(HWND hwnd,AppState& state){if(Navigate(hwnd,state,3))OpenFeatureTool(hwnd,state);}
void ShowTrayMenu(HWND hwnd,AppState& state,bool management=false){
    if(!IsWindowEnabled(hwnd))return;
    HMENU menu=CreatePopupMenu();
    for(const auto& item:management?ManagementMenu():ProxyMenu(state.runtime.Summary(),state.runtime.Busy(),state.runtime.RetainHost()))
        AppendMenuW(menu,MF_STRING|(item.enabled?0:MF_GRAYED),item.command,item.label.c_str());
    POINT point{};GetCursorPos(&point);SetForegroundWindow(hwnd);
    const auto command=TrackPopupMenu(menu,TPM_RETURNCMD|TPM_RIGHTBUTTON,point.x,point.y,0,hwnd,nullptr);
    DestroyMenu(menu);PostMessageW(hwnd,WM_NULL,0,0);if(command)PostMessageW(hwnd,WM_COMMAND,command,0);
}
void SyncRuntime(HWND hwnd,AppState& state){
    const bool can_navigate=IsWindowEnabled(hwnd)&&ToolLayer::Depth()==0;
    // 模态编辑期间继续同步服务；通知保留到可交互时再切换页面。
    if(!state.runtime.notice.empty()&&can_navigate){
        const bool unexpected=state.runtime.notice=="unexpected_stop",selection_failed=state.runtime.notice=="selection_failed",startup_failed=state.runtime.notice=="startup_failed";state.runtime.notice.clear();
        state.management_open=true;ShowWindow(hwnd,SW_SHOW);Navigate(hwnd,state,3);
        if(startup_failed)MessageBoxW(hwnd,locale::Text(L"ui.proxy_startup_failed").c_str(),L"CredLedger",MB_OK|MB_ICONERROR);
        SetWindowTextW(hwnd,selection_failed?locale::Text(L"ui.credential_proxy_config_path_is_invalid_no_instance_was_started_select_a").c_str():unexpected?locale::Text(L"ui.credential_proxy_stopped_unexpectedly_check_the_selected_instance_and_ba").c_str():locale::Text(L"ui.credential_proxy_start_failed_check_configuration_and_instance_state").c_str());
        if(!unexpected&&!selection_failed&&!startup_failed)SetWindowTextW(hwnd,(locale::Text(L"ui.credential_proxy_start_failed_check_configuration_and_instance_state")+L" · "+ExplainGateway(state.runtime.last_code)).c_str());
    }
    const bool key=state.runtime.Running();
    if(!state.tray.SetEnabled(hwnd,key)&&!state.icon_error){
        state.icon_error=true;state.management_open=true;ShowWindow(hwnd,SW_SHOW);
        state.runtime.RollbackNewStarts();
        SetWindowTextW(hwnd,locale::Text(L"ui.proxy_tray_failed_attempting_to_stop_newly_started_instances_check_crede").c_str());
        if(can_navigate)Navigate(hwnd,state,3);
    }
    if(!key)state.icon_error=false;
    for(const auto& pair:state.runtime.Instances())if(!pair.second->Busy())pair.second->newly_started=false;
    if(state.pages[0]) {
        const auto selected=state.runtime.Selected();
        SendMessageW(state.pages[0],kWorkspaceRefresh,selected&&selected->running,state.runtime.Busy()||(selected&&!selected->known));
    }
    if(state.pages[1]&&state.feature==3)SendMessageW(state.pages[1],kWorkspaceRefresh,0,0);

    state.running_before=state.runtime.Running();
    if(!state.management_open&&!state.management_tray.Enabled()&&!state.runtime.RetainHost()&&!state.folder_read.Busy())DestroyWindow(hwnd);
}

int NavigationWidth(const AppState& state,const RECT& client){return std::min(state.preferences.value.navigation_width,std::max(180,theme::Logical(client.right)/3));}
// 导航只在隐藏或最小化时显示主窗，保留已显示窗口的最大化、尺寸与位置。
void RevealManagementWindow(HWND hwnd){
    if(IsIconic(hwnd))ShowWindow(hwnd,SW_RESTORE);
    else if(!IsWindowVisible(hwnd))ShowWindow(hwnd,IsZoomed(hwnd)?SW_SHOWMAXIMIZED:SW_SHOW);
}

void LayoutApp(HWND hwnd, AppState& state) {
    if(state.laying_out)return;
    state.laying_out=true;
    for(int pass=0;pass<2;++pass) {
        RECT client{};GetClientRect(hwnd,&client);const int side=state.active==0?0:theme::Px(NavigationWidth(state,client));
        const int left=theme::Logical(side)+24,logical_width=theme::Logical(client.right);
        const bool tips_beside=logical_width-left>=660;
        const int tips_width=std::max(1,logical_width-left-(tips_beside?272:24));
        const int tips_height=std::max(72,static_cast<int>(theme::MeasureText(locale::Text(L"ui.onboarding_demo_tips"),theme::Body(),tips_width).cy)+8);
        const int continue_y=tips_beside?64:72+tips_height;
        state.demo_content_top=tips_beside?76+std::max(tips_height,72):continue_y+84;
        const int top=ContentTop(state),available=std::max(1,static_cast<int>(client.bottom)-top);
        if(side!=state.layout_sidebar){
            // 侧栏边界改变时，侧栏文字折行及旧边界背景都必须重画。
            RECT changed{0,0,std::max(side,state.layout_sidebar),client.bottom};InvalidateRect(hwnd,&changed,TRUE);state.layout_sidebar=side;
        }
        const int width=std::max(static_cast<int>(client.right)-side,theme::Px(state.active==1?620:360));
        const int height=state.active==0?std::max(available,theme::Px(WelcomeContentHeight(theme::Logical(width)))):std::max(available,theme::Px(state.active==1?700:680));
        state.scroll_x=std::clamp(state.scroll_x,0,std::max(0,width-std::max(1,static_cast<int>(client.right)-side)));
        state.scroll_y=std::clamp(state.scroll_y,0,std::max(0,height-available));
        SCROLLINFO x{sizeof(x),SIF_RANGE|SIF_PAGE|SIF_POS};x.nMax=width-1;x.nPage=std::max(1,static_cast<int>(client.right)-side);x.nPos=state.scroll_x;
        SCROLLINFO y{sizeof(y),SIF_RANGE|SIF_PAGE|SIF_POS};y.nMax=height-1;y.nPage=available;y.nPos=state.scroll_y;
        SetScrollInfo(hwnd,SB_HORZ,&x,TRUE);SetScrollInfo(hwnd,SB_VERT,&y,TRUE);
        if(const auto page=state.page.Window()){
            RECT previous{};GetWindowRect(page,&previous);MapWindowPoints(HWND_DESKTOP,hwnd,reinterpret_cast<POINT*>(&previous),2);
            const RECT next{side-state.scroll_x,top-state.scroll_y,side-state.scroll_x+width,top-state.scroll_y+height};
            const bool moved=!EqualRect(&previous,&next);
            SetWindowPos(page,HWND_BOTTOM,next.left,next.top,width,height,SWP_NOACTIVATE|SWP_NOCOPYBITS|SWP_NOREDRAW);
            // 功能页为实际路径栏保留裁剪空间；首页始终从客户区顶部开始。
            const RECT clip{state.scroll_x,state.scroll_y,state.scroll_x+std::max(1,static_cast<int>(client.right)-side),state.scroll_y+available};
            RECT previous_clip{};const bool clip_changed=GetWindowRgnBox(page,&previous_clip)==ERROR||!EqualRect(&previous_clip,&clip);
            if(clip_changed)SetWindowRgn(page,CreateRectRgn(clip.left,clip.top,clip.right,clip.bottom),FALSE);
            if(moved||clip_changed){
                // 半屏伸缩可能只改变裁剪范围；页面尺寸不变时，新露出的子控件仍必须重画。
                RECT viewport{side,top,client.right,client.bottom};InvalidateRect(hwnd,&viewport,TRUE);
                RedrawWindow(page,nullptr,nullptr,RDW_INVALIDATE|RDW_ERASE|RDW_ALLCHILDREN);
            }
        }
        theme::Move(state.demo_tips,left,64,tips_width,tips_height);
        theme::Move(state.continue_guide,tips_beside?logical_width-248:left,continue_y,std::min(224,std::max(1,logical_width-left-24)),72);
        ShowWindow(state.demo_tips,state.demo_tutorial&&state.active!=0?SW_SHOW:SW_HIDE);ShowWindow(state.continue_guide,state.demo_tutorial&&state.active!=0?SW_SHOW:SW_HIDE);
        theme::Move(state.path,left,12,std::max(1,theme::Logical(client.right)-left-224),36);
        theme::Move(state.choose,std::max(16,theme::Logical(client.right)-208),10,192,44);
        const int height_logical=theme::Logical(client.bottom),row_height=height_logical<620?44:52;
        int count=0;for(const auto& feature:AppFeatures())if(feature.core||feature.page==6)++count;
        const int actions_top=height_logical-60-count*row_height,nav_top=112;
        theme::Move(state.navigation,12,nav_top,std::max(156,theme::Logical(side)-24),std::max(40,actions_top-nav_top-12));
        int action_y=actions_top;
        for(const auto& feature:AppFeatures())if(feature.core||feature.page==6){
            const auto button=GetDlgItem(hwnd,feature.command);
            theme::Move(button,16,action_y,std::max(148,theme::Logical(side)-32),row_height-4);action_y+=row_height;
            ShowWindow(button,state.active==0?SW_HIDE:SW_SHOW);
        }
        ShowWindow(state.navigation,state.active==0?SW_HIDE:SW_SHOW);
        ShowWindow(state.path,state.feature==1?SW_SHOW:SW_HIDE);ShowWindow(state.choose,state.feature==1?SW_SHOW:SW_HIDE);
        if(state.active){
            theme::Move(state.back,16,height_logical-54,std::max(148,theme::Logical(side)-32),44);
            ShowWindow(state.back,SW_SHOW);
            SetWindowPos(state.back,HWND_TOP,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOACTIVATE);
        }else ShowWindow(state.back,SW_HIDE);
    }
    state.laying_out=false;
}

void ScrollApp(HWND hwnd,AppState& state,int bar,WPARAM request) {
    SCROLLINFO info{sizeof(info),SIF_ALL};GetScrollInfo(hwnd,bar,&info);
    int& position=bar==SB_HORZ?state.scroll_x:state.scroll_y;
    switch(LOWORD(request)) {
    case SB_TOP:position=0;break;case SB_BOTTOM:position=info.nMax;break;
    case SB_LINEUP:position-=theme::Px(32);break;case SB_LINEDOWN:position+=theme::Px(32);break;
    case SB_PAGEUP:position-=info.nPage;break;case SB_PAGEDOWN:position+=info.nPage;break;
    case SB_THUMBPOSITION:case SB_THUMBTRACK:position=info.nTrackPos;break;
    }LayoutApp(hwnd,state);
}
void RevealFocus(HWND hwnd,HWND focus) {
    auto* state=reinterpret_cast<AppState*>(GetWindowLongPtrW(hwnd,GWLP_USERDATA));
    if(!state||!IsChild(state->page.Window(),focus))return;
    theme::DpiScope dpi(hwnd);RECT bounds{},client{};
    GetWindowRect(focus,&bounds);MapWindowPoints(HWND_DESKTOP,hwnd,reinterpret_cast<POINT*>(&bounds),2);GetClientRect(hwnd,&client);
    const int left=state->active==0?0:theme::Px(NavigationWidth(*state,client));
    const int dx=bounds.left<left?bounds.left-left-theme::Px(8):bounds.right>client.right?bounds.right-client.right+theme::Px(8):0;
    const int top=ContentTop(*state);
    const int dy=bounds.top<top?bounds.top-top-theme::Px(8):bounds.bottom>client.bottom?bounds.bottom-client.bottom+theme::Px(8):0;
    if(dx||dy){state->scroll_x+=dx;state->scroll_y+=dy;LayoutApp(hwnd,*state);}
}

// Ask the current view to clear a clipboard value it wrote. A failed clear is
// a warning, not silent success: the user can cancel a view change/exit.
bool ConfirmClipboardClear(HWND hwnd, AppState& state) {
    const auto folder=state.pages[1];
    if (!folder) return true;
    const LRESULT result =
        SendMessageW(folder, kFolderClearClipboardMessage, 0, 0);
    if (result >= 0) return true;
    return MessageBoxW(
        hwnd,
        cred::ui::locale::Get(L"ui.clipboard_may_contain_sensitive_data_and_could_not_be_cleared_or_was_cha"),
        cred::ui::locale::Get(L"ui.clipboard"), cred::ui::controls::ConfirmWarning) == IDOK;
}

void ShowFolderFailure(HWND hwnd,const AppState& state,const std::filesystem::path& path,const std::string& code){
    const wchar_t* reason=L"ui.folder_data_invalid";
    if(code==cred::folder_error_code::kFolderUnavailable)reason=L"ui.folder_unavailable";
    if(code==cred::folder_error_code::kContractMissing)reason=L"ui.folder_contract_missing";
    if(code==cred::folder_error_code::kContractInvalid||code==cred::folder_error_code::kContractEmpty)reason=L"ui.folder_contract_invalid";
    if(code=="folder_is_template")reason=L"ui.folder_is_template";
    std::error_code ec;
    if(code==cred::folder_error_code::kContractMissing&&std::filesystem::is_regular_file(path/"ui-contract.jsonl",ec))reason=L"ui.folder_legacy_format";
    // 只展示固定原因与用户所选路径，不把解析异常或凭证内容拼入弹窗。
    const auto message=locale::Text(L"ui.folder_open_failed_detail")+L"\n\n"+
        locale::Text(reason)+L"\n\n"+path.wstring()+L"\n\n"+locale::Text(L"ui.folder_open_help");
    if(state.options.show_folder_error)state.options.show_folder_error(hwnd,message);
    else MessageBoxW(hwnd,message.c_str(),L"CredLedger",MB_OK|MB_ICONERROR);
}
bool Navigate(HWND hwnd,AppState& state,int index,bool back,bool approved,int feature,bool collections){
    if(!feature)feature=index;
    if(feature>=1&&feature<=4)index=1;
    if(!IsWindowEnabled(hwnd)||ToolLayer::Depth()!=0)return false;
    if(index<0||index>=static_cast<int>(state.pages.size()))return false;
    if(index==6&&state.folders[1].empty()){
        if(!RunGuide(hwnd,state,1)||state.folders[1].empty())return false;
    }
    if(feature>=1&&feature<=4&&state.options.select_workspace&&!state.options.proxy_only&&!state.creating&&!approved&&!EnsureCoreWorkspace(hwnd,state,feature))return false;
    if(feature>=1&&feature<=4){
        auto selected=state.folders[feature];
        if(selected.empty()&&feature!=1)selected=feature==4&&!state.options.permissions_directory.empty()?state.options.permissions_directory:
            !state.options.workspace_root.empty()?state.options.workspace_root/FeatureForPage(feature).id:std::filesystem::path{};
        if(selected.empty()&&feature!=1)return false;
        if(selected.empty()&&feature==1)selected=state.options.credential_directory;
        if(selected.empty()&&feature==1){
            if(!(state.options.choose_folder?state.options.choose_folder(hwnd,selected):PickCredentialFolder(hwnd,selected)))return false;
            return ApplyGuide(hwnd,state,GuideResult{1,selected});
        }
        if(feature==1&&!selected.empty()&&WorkspaceCredentials(selected)!=selected)return ApplyGuide(hwnd,state,GuideResult{1,selected});
        if(!selected.empty()&&selected!=state.folder){
            const auto loaded=cred::load_folder(selected);
            if(!loaded.ok){ShowFolderFailure(hwnd,state,selected,loaded.code);return false;}
            if(!SetWorkspaceFolder(hwnd,state,loaded,feature))return false;
        }else if(!selected.empty())state.folders[feature]=selected;
    }
    const bool different=index!=state.active||feature!=state.feature||collections!=state.collections||state.transition.has_value();
    if(!different&&state.pages[index]&&state.page.Window()==state.pages[index]){state.management_open=true;LayoutApp(hwnd,state);if(!state.creating)RevealManagementWindow(hwnd);return true;}
    const auto previous_entry=state.transition?*state.transition:CurrentEntry(state);
    if(!approved&&different&&state.page.Window()&&SendMessageW(state.page.Window(),kWorkspaceLeave,0,0))return false;
    if(!approved&&!ConfirmClipboardClear(hwnd,state))return false;
    if(index==6){
        const auto root=state.options.workspace_root.empty()?state.folders[1].parent_path()/"RunWorkspaces":state.options.workspace_root;
        // 配置页面绑定明确的凭证来源；切换工作区后不能沿用旧来源的管理动作。
        if(state.pages[6]&&(state.development_source!=state.folders[1]||state.development_root!=root)){
            DestroyWindow(state.pages[6]);state.pages[6]=nullptr;state.focus[6]=nullptr;
        }
        state.development_source=state.folders[1];state.development_root=root;
    }
    HWND candidate=state.pages[index];
    if(!candidate){
        if(index==0)candidate=CreateWelcomeView(hwnd);
        if(index==5)candidate=CreateUserSettingsPage(hwnd,state);
        if(index==6){
            const auto root=state.options.workspace_root.empty()?state.folders[1].parent_path()/"RunWorkspaces":state.options.workspace_root;
            candidate=CreateDevelopmentView(hwnd,state.folders[1],root/"ai_workspace",
                state.options.user_config_path.parent_path()/"isolated-launchers");
        }
        if(!candidate)return false;state.pages[index]=candidate;
    }
    if(different){state.positions[state.active]={state.scroll_x,state.scroll_y};state.focus[state.active]=GetFocus();}
    SetWindowLongPtrW(candidate,GWL_STYLE,GetWindowLongPtrW(candidate,GWL_STYLE)|WS_CLIPSIBLINGS);
    if(!state.page.Replace(candidate,true,false))return false;
    if(different&&!back&&state.page.Window())state.history.push_back(previous_entry);
    state.transition.reset();state.active=index;state.feature=feature;state.collections=collections;
    if(index==1){
        SetFolderWorkspace(candidate,FeatureForPage(feature).id,AdapterFor(state,feature));
        SetFolderCollections(candidate,FeatureForPage(feature).collections);
        if(!collections)SelectFolderCollection(candidate,{});
        state.object=CurrentFolderCollection(candidate);if(!state.object.empty())state.collections=true;
    }
    state.scroll_x=state.positions[index].x;state.scroll_y=state.positions[index].y;
    RefreshNavigation(state);
    // 页面先完成尺寸、裁剪和导航布局；WM_CREATE 不提前显示顶层窗口。
    state.management_open=true;LayoutApp(hwnd,state);ShowWindow(candidate,SW_SHOW);
    // 普通导航保留最大化状态；只有最小化窗口才需要还原。
    if(!state.creating)RevealManagementWindow(hwnd);
    InvalidateRect(hwnd,nullptr,FALSE);
    RedrawWindow(candidate,nullptr,nullptr,RDW_INVALIDATE|RDW_ALLCHILDREN);
    auto first=state.focus[index];if(!IsWindow(first)||!IsChild(candidate,first)||!IsWindowVisible(first))first=GetNextDlgTabItem(candidate,nullptr,FALSE);SetFocus(first?first:candidate);return true;
}
bool CanLeave(HWND hwnd,AppState& state){
    return IsWindowEnabled(hwnd)&&ToolLayer::Depth()==0&&(!state.page.Window()||!SendMessageW(state.page.Window(),kWorkspaceLeave,0,0))&&ConfirmClipboardClear(hwnd,state);
}
bool OpenCollection(HWND hwnd,AppState& state,std::string file){
    if(!CanLeave(hwnd,state))return false;
    const auto previous=CurrentEntry(state);const int feature=state.feature;
    // 同一页面只更换集合，保留侧栏焦点、视口和现有页面布局。
    if(state.active!=1){
        if(!Navigate(hwnd,state,1,true,true,feature,true))return false;
    }else if(state.collections&&CurrentFolderCollection(state.pages[1])==file)return true;
    if(!SelectFolderCollection(state.pages[1],file))return false;
    state.collections=true;state.object=file;
    if(previous.index!=1||!previous.collections||previous.feature!=feature||previous.binding!=file)state.history.push_back(previous);
    RefreshNavigation(state);return true;
}
void Back(HWND hwnd,AppState& state){
    const bool history=!state.history.empty();const NavigationEntry target=history?state.history.back():NavigationEntry{0,{},{}};
    if(!CanLeave(hwnd,state))return;
    if(target.feature>=1&&target.feature<=4)state.folders[target.feature]=target.folder;
    if(!target.folder.empty()&&target.folder!=state.folder){const auto loaded=cred::load_folder(target.folder);if(!loaded.ok||!SetWorkspaceFolder(hwnd,state,loaded,target.feature))return;}
    if(Navigate(hwnd,state,target.index,true,true,target.feature,target.collections)){
        if(history)state.history.pop_back();
        if(target.index==1){SelectFolderCollection(state.pages[1],target.binding);state.object=target.binding;RefreshNavigation(state);}
    }
    LayoutApp(hwnd,state);
}
bool OpenPermissions(HWND hwnd,AppState& state,const std::filesystem::path& folder,const std::string& binding={}){
    if(!CanLeave(hwnd,state))return false;
    ShowPermissionDialog(hwnd,folder,binding);return true;
}
bool OpenFeatureTool(HWND hwnd,AppState& state,int action){
    if(!CanLeave(hwnd,state))return false;
    // 元数据工作区不是凭证来源；二级工具仅使用明确选择的凭证夹。
    switch(state.feature){
    case 2:{
        const auto row=CurrentFolderRow(state.pages[1]);
          if(!row||row->deleted||!row->current){MessageBoxW(hwnd,locale::Text(L"ui.select_a_row_first").c_str(),L"CredLedger",MB_OK|MB_ICONINFORMATION);return false;}
          ShowGitHelperDialog(hwnd,state.folder/row->file,cred::field_raw(row->obj,"id"),action);return true;
    }
    case 3:{
        const auto row=CurrentFolderRow(state.pages[1]);
        if(row&&row->deleted){MessageBoxW(hwnd,locale::Text(L"ui.select_a_row_first").c_str(),L"CredLedger",MB_OK|MB_ICONINFORMATION);return false;}
        if(row)state.runtime.Select(state.folder/row->file);
        ShowCredentialProxyDialog(hwnd,state.runtime,state.folders[1]);return true;
    }
    case 4:ShowPermissionDialog(hwnd,state.folders[1]);return true;
    default:return false;
    }
}
void RefreshNavigation(AppState& state){
    std::vector<std::wstring> labels;
    std::vector<std::string> files;
    int selected=-1;
    if(state.feature){
        if(FeatureForPage(state.feature).core)labels.push_back(locale::Text(L"ui.overview"));
        if(state.pages[1]&&state.feature<=4&&!state.folders[state.feature].empty()&&state.folder==state.folders[state.feature]){
            SetFolderCollections(state.pages[1],FeatureForPage(state.feature).collections);
            files=FolderCollections(state.pages[1]);
            for(const auto& file:files)labels.push_back(FolderCollectionLabel(state.pages[1],file));
        }
        selected=FeatureForPage(state.feature).core?0:-1;
        if(!state.object.empty())for(size_t i=0;i<files.size();++i)if(files[i]==state.object)selected=static_cast<int>(i)+1;
    }
    bool changed=SendMessageW(state.navigation,LB_GETCOUNT,0,0)!=static_cast<LRESULT>(labels.size());
    for(size_t i=0;!changed&&i<labels.size();++i){
        const auto length=SendMessageW(state.navigation,LB_GETTEXTLEN,i,0);
        std::wstring text(static_cast<size_t>(length)+1,L'\0');
        SendMessageW(state.navigation,LB_GETTEXT,i,reinterpret_cast<LPARAM>(text.data()));text.resize(length);
        changed=text!=labels[i];
    }
    const bool same_files=files==state.navigation_files;
    state.navigation_files=std::move(files);
    if(changed||SendMessageW(state.navigation,LB_GETCURSEL,0,0)!=selected){
        const auto top=SendMessageW(state.navigation,LB_GETTOPINDEX,0,0);
        const bool visible=IsWindowVisible(state.navigation)!=FALSE;
        if(visible)SendMessageW(state.navigation,WM_SETREDRAW,FALSE,0);
        if(changed){
            SendMessageW(state.navigation,LB_RESETCONTENT,0,0);
            for(const auto& label:labels)SendMessageW(state.navigation,LB_ADDSTRING,0,reinterpret_cast<LPARAM>(label.c_str()));
        }
        SendMessageW(state.navigation,LB_SETCURSEL,selected,0);
        if(same_files&&top!=LB_ERR)SendMessageW(state.navigation,LB_SETTOPINDEX,top,0);
        if(visible){
            SendMessageW(state.navigation,WM_SETREDRAW,TRUE,0);
            RedrawWindow(state.navigation,nullptr,nullptr,RDW_INVALIDATE|RDW_FRAME);
        }
    }
    const auto root=GetParent(state.navigation);
    for(const auto& feature:AppFeatures())if(feature.core||feature.page==6){
        const auto button=GetDlgItem(root,feature.command);
        const bool current=state.feature==feature.page;
        if(current!=(GetPropW(button,L"CredCurrent")!=nullptr)){
            if(current)SetPropW(button,L"CredCurrent",reinterpret_cast<HANDLE>(1));else RemovePropW(button,L"CredCurrent");
            InvalidateRect(button,nullptr,FALSE);
        }
    }
    const auto folder=state.feature>=1&&state.feature<=4?state.folders[state.feature]:std::filesystem::path{};
    const auto displayed=state.feature==1&&state.demo_tutorial?state.demo_root:state.feature==1&&!state.options.workspace_directory.empty()?state.options.workspace_directory:folder;
    controls::SetText(state.path,displayed.empty()?locale::Text(L"ui.no_folder_association_held_instances_can_still_be_viewed_or_stopped"):displayed.wstring());
}
// 候选页只借用宿主 runtime；来源显式传入，使准备新工作区时不必先改写当前会话。
HWND CreateWorkspaceFolder(HWND hwnd,AppState& state,const cred::FolderLoad& folder,int feature,const std::filesystem::path& source,const std::filesystem::path& permissions){
    auto candidate=CreateFolderView(hwnd,folder);if(!candidate)return nullptr;
    SetFolderWorkspace(candidate,FeatureForPage(feature).id,AdapterFor(state,feature,source,permissions));
    if (feature == 2) {
        SetFolderRecordWriter(candidate, [source = folder.folder](const auto& contract, const auto* current, const auto& value) {
            return cred::save_git_helper_draft(source, contract, current, value);
        });
    } else if (feature == 3) {
        SetFolderRecordWriter(candidate, [source = folder.folder, &runtime = state.runtime](const auto& contract, const auto* current, const auto& value) {
            return SaveGatewayWorkspaceRecord(source, contract, current, value, runtime);
        });
    }
    return candidate;
}
// 先创建可用候选页，再替换旧页；候选创建失败时保留旧页面。记录 writer 捕获 state，只能在主窗口状态存活时执行。
bool SetWorkspaceFolder(HWND hwnd,AppState& state,const cred::FolderLoad& folder,int feature){
    if(IsWorkspaceTemplate(folder.folder)){ShowFolderFailure(hwnd,state,folder.folder,"folder_is_template");return false;}
    if(!feature)feature=state.feature>=1&&state.feature<=4?state.feature:1;
    if(!CanLeave(hwnd,state))return false;
    const auto previous_entry=CurrentEntry(state);
    auto candidate=CreateWorkspaceFolder(hwnd,state,folder,feature,state.folders[1],state.options.permissions_directory);if(!candidate)return false;
    const auto previous=state.pages[1];state.pages[1]=candidate;if(state.folder!=folder.folder)state.transition=previous_entry;state.folder=folder.folder;state.folders[feature]=folder.folder;state.object.clear();state.focus[1]=nullptr;state.positions[1]={};
    if(state.active==1)state.page.Replace(candidate,true,false);
    if(IsWindow(previous))DestroyWindow(previous);RefreshNavigation(state);return true;
}
bool ReplaceView(HWND hwnd,AppState& state,const cred::FolderLoad* folder=nullptr){
    if(!folder)return Navigate(hwnd,state,0);
    return SetWorkspaceFolder(hwnd,state,*folder,state.read_feature)&&Navigate(hwnd,state,state.read_feature,false,true);
}
// 关管理窗口与结束宿主分开：先处理草稿/剪贴板，取消显示结果，再按代理留驻策略隐藏或销毁宿主。
void CloseManagement(HWND hwnd,AppState& state){
    if(state.page.Window()&&SendMessageW(state.page.Window(),kWorkspaceLeave,0,0))return;
    if(!ConfirmClipboardClear(hwnd,state))return;
    state.folder_read.Cancel();
    state.runtime.CloseManagement();
    state.management_open=false;state.management_tray.SetEnabled(hwnd,false);ShowWindow(hwnd,SW_HIDE);
    SyncRuntime(hwnd,state);
}

// 只读任务闭包复制 credentials 路径，不携带 HWND；Busy 时不叠加新任务，最终显示由定时器 PollFolder 完成。
void OpenFolder(HWND hwnd, AppState& state, const std::filesystem::path& path) {
    if(state.folder_read.Busy()) return;
    state.read_feature=1;
    state.read_path=path;
    state.read_workspace_directory=path;const auto credentials=WorkspaceCredentials(path);
    if(state.folder_read.Start([credentials]{return cred::CredFolderRepository(credentials).Load();}))
        SetWindowTextW(hwnd,locale::Text(L"ui.credledger_reading_in_background").c_str());
    else
        MessageBoxW(hwnd,L"无法启动后台读取 / Cannot start background read",L"CredLedger",MB_OK|MB_ICONERROR);
}

// 只在可交互的 UI 时机取结果；取消的邮箱不会携带成功快照，加载失败也不替换原会话目录。
void PollFolder(HWND hwnd,AppState& state) {
    auto completed=state.folder_read.Take();
    if(!completed) return;
    SetWindowTextW(hwnd,locale::Get(L"ui.credledger"));
    auto& folder=*completed;
    if (!folder) {
        ShowFolderFailure(hwnd,state,state.read_path,folder.error().code);
        return;
    }
    const auto previous=state.options.workspace_directory;
    if(state.options.select_workspace)state.options.workspace_directory=state.read_workspace_directory;
    if(!ApplyGuide(hwnd,state,GuideResult{1,folder->folder}))state.options.workspace_directory=previous;
    else if(state.options.select_workspace)RecordGuide(hwnd,state,"existing_selected");
}

RECT WorkArea(HWND hwnd = nullptr) {
    MONITORINFO monitor{sizeof(monitor)};
    GetMonitorInfoW(MonitorFromWindow(hwnd, MONITOR_DEFAULTTOPRIMARY), &monitor);
    return monitor.rcWork;
}

std::filesystem::path OnboardingPath(const AppState& state){return state.options.user_config_path.parent_path()/"onboarding.jsonl";}
void RecordGuide(HWND hwnd,AppState& state,const std::string& status,const std::string& note){
    if(!SaveOnboardingState(OnboardingPath(state),status,note))
        MessageBoxW(hwnd,(locale::Text(L"ui.onboarding_record_failed")+L"\n\n"+OnboardingPath(state).wstring()).c_str(),L"CredLedger",MB_OK|MB_ICONWARNING);
}
bool ApplyGuide(HWND hwnd,AppState& state,const GuideResult& result){
    if(result.feature<1||result.feature>4||result.folder.empty()||!CanLeave(hwnd,state))return false;
    const auto credentials=WorkspaceCredentials(result.folder);
    const auto loaded=cred::load_folder(credentials);if(!loaded.ok){ShowFolderFailure(hwnd,state,result.folder,loaded.code);return false;}
    if(IsWorkspaceTemplate(credentials)){ShowFolderFailure(hwnd,state,credentials,"folder_is_template");return false;}
    auto directory=!result.workspace.empty()?result.workspace:credentials!=result.folder?result.folder:state.options.workspace_directory.empty()?std::filesystem::path{}:
        credentials==state.options.workspace_directory/"creds"?state.options.workspace_directory:credentials;
    if(!directory.empty()&&credentials.filename()=="creds"&&std::filesystem::is_directory(credentials.parent_path()/"RunWorkspaces"))directory=credentials.parent_path();
    const auto root=directory.empty()?credentials:directory/"RunWorkspaces";std::string code;
    if(!PrepareWorkspaceFiles(credentials,root,cred::executable_directory(),code)){
        MessageBoxW(hwnd,(locale::Text(L"ui.onboarding_setup_failed")+L"\n\n"+root.wstring()+L"\n"+cred::utf8_to_wide(code)).c_str(),L"CredLedger",MB_OK|MB_ICONERROR);return false;
    }
    // 直接准备最终功能页；不能先销毁旧页，再让 Navigate 加载可能损坏的第二个目录。
    const auto target=result.feature==1?loaded:cred::load_folder(root/FeatureForPage(result.feature).id);
    if(!target.ok){ShowFolderFailure(hwnd,state,target.folder,target.code);return false;}
    if(IsWorkspaceTemplate(target.folder)){ShowFolderFailure(hwnd,state,target.folder,"folder_is_template");return false;}
    const auto candidate=CreateWorkspaceFolder(hwnd,state,target,result.feature,credentials,root/"permissions_management");if(!candidate)return false;
    const WorkspaceSession previous=state;const auto previous_entry=CurrentEntry(state);const auto transition=state.transition;
    state.options.workspace_root=root;state.options.permissions_directory=root/"permissions_management";
    state.options.workspace_directory=directory;state.options.credential_directory=credentials;
    state.folders[1]=credentials;for(int feature=2;feature<=4;++feature)state.folders[feature]=root/FeatureForPage(feature).id;
    state.pages[1]=candidate;state.folder=target.folder;state.object.clear();state.focus[1]=nullptr;state.positions[1]={};
    if(previous.folder!=target.folder||previous.feature!=result.feature)state.transition=previous_entry;
    // 原 HWND 保留到导航提交；快照只恢复借用句柄和值，不复制或转移窗口所有权。
    if(!Navigate(hwnd,state,result.feature,false,true)){
        static_cast<WorkspaceSession&>(state)=previous;state.transition=transition;DestroyWindow(candidate);return false;
    }
    if(IsWindow(previous.pages[1]))DestroyWindow(previous.pages[1]);
    if(state.personal_workspace!=root)state.demo_root.clear();state.personal_workspace=root;
    state.demo_tutorial=false;LayoutApp(hwnd,state);return true;
}
bool WorkspaceReady(const AppState& state){return !state.options.credential_directory.empty()&&!state.options.workspace_root.empty();}
bool RunGuide(HWND hwnd,AppState& state,int requested=1){
    if(!CanLeave(hwnd,state)||state.folder_read.Busy())return false;
    const bool unfinished=OnboardingNeedsGuide(OnboardingPath(state));
    if(unfinished)RecordGuide(hwnd,state,"pending");
    const auto suggested=!state.pending_workspace.empty()?state.pending_workspace:!state.options.workspace_directory.empty()?state.options.workspace_directory:
        state.demo_tutorial?std::filesystem::path{}:state.folders[1];
    auto result=ShowInitializationGuide(hwnd,suggested,false,state.options.choose_folder);
    if(result.skipped){RecordGuide(hwnd,state,"skipped");return false;}
    if(result.demo){
        if(unfinished)RecordGuide(hwnd,state,"pending","仅体验虚构示例，个人配置教学尚未完成 / Demo exploration only; personal setup guide unfinished.");
        SendMessageW(hwnd,WM_COMMAND,kWorkspaceDemo,0);
        if(state.demo_tutorial)return Navigate(hwnd,state,requested,false,true);
        if(unfinished)RecordGuide(hwnd,state,"record_failed","体验副本未能打开，教学未完成 / Demo copy could not open; guide unfinished.");
        return false;
    }
    if(result.feature&&!result.folder.empty()){
        state.pending_workspace=result.workspace;result.feature=requested;
        if(ApplyGuide(hwnd,state,result)){state.pending_workspace.clear();RecordGuide(hwnd,state,result.existing_selected?"existing_selected":"completed");return true;}
    }
    if(unfinished)RecordGuide(hwnd,state,"record_failed",result.note);
    return false;
}
bool EnsureCoreWorkspace(HWND hwnd,AppState& state,int feature){
    // 演示会话允许浏览各功能；未完成记录保留到下一次启动或用户主动继续。
    if(state.demo_tutorial)return true;
    if(OnboardingNeedsGuide(OnboardingPath(state)))return RunGuide(hwnd,state,feature);
    if(WorkspaceReady(state))return true;
    std::filesystem::path workspace;
    if(!(state.options.choose_folder?state.options.choose_folder(hwnd,workspace):PickFolder(hwnd,locale::Get(L"ui.single_workspace_pick"),workspace)))return false;
    const auto credentials=WorkspaceCredentials(workspace);std::string code;
    const bool existing=!IsWorkspaceTemplate(workspace)&&cred::load_folder(credentials).ok;
    GuideResult result{feature,existing?credentials:workspace/"creds",!existing,false,false,workspace,existing,{}};
    if(!existing&&(!CanCreateWorkspace(workspace)||!CreateCredentialFolder(result.folder,cred::executable_directory(),code))){ShowFolderFailure(hwnd,state,workspace,code);return false;}
    if(!ApplyGuide(hwnd,state,result))return false;
    RecordGuide(hwnd,state,existing?"existing_selected":"completed");return true;
}

LRESULT CALLBACK AppProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    theme::DpiScope dpi(hwnd,msg);
    auto* state = reinterpret_cast<AppState*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    static const UINT taskbar_created=RegisterWindowMessageW(L"TaskbarCreated");
    if(msg==taskbar_created&&state){
        const bool ok=state->tray.RestoreIcon(hwnd)&state->management_tray.RestoreIcon(hwnd);
        if(!ok){state->management_open=true;ShowWindow(hwnd,SW_SHOW);SetWindowTextW(hwnd,locale::Text(L"ui.tray_restore_failed_check_runtime_state_on_the_proxy_page").c_str());}
        SyncRuntime(hwnd,*state);return 0;
    }
    switch (msg) {
    case WM_DPICHANGED:theme::UpdateDpi(hwnd,HIWORD(wp),reinterpret_cast<const RECT*>(lp));return 0;
    case theme::DpiChanged:
        if(state)SendMessageW(state->navigation,LB_SETITEMHEIGHT,0,theme::Px(64));
        if(state&&wp){state->scroll_x=MulDiv(state->scroll_x,static_cast<int>(lp),static_cast<int>(wp));state->scroll_y=MulDiv(state->scroll_y,static_cast<int>(lp),static_cast<int>(wp));for(auto& point:state->positions){point.x=MulDiv(point.x,static_cast<int>(lp),static_cast<int>(wp));point.y=MulDiv(point.y,static_cast<int>(lp),static_cast<int>(wp));}}return 0;
    case WM_HSCROLL:if(state)ScrollApp(hwnd,*state,SB_HORZ,wp);return 0;
    case WM_VSCROLL:if(state)ScrollApp(hwnd,*state,SB_VERT,wp);return 0;
    case WM_APP+92:
        if(state&&lp){
            if(state->runtime.Select(*reinterpret_cast<const std::filesystem::path*>(lp)))state->runtime.StartSelected();
            else {state->runtime.notice="selection_failed";SyncRuntime(hwnd,*state);}
        }return 0;
    case kWorkspaceObject:
        if(state&&lp&&reinterpret_cast<HWND>(wp)==state->pages[1]){state->object=*reinterpret_cast<const std::string*>(lp);if(state->active==1&&!state->object.empty())state->collections=true;RefreshNavigation(*state);}return 0;
    case kWorkspaceReference:
        if(state&&lp){const auto request=*reinterpret_cast<const WorkspaceReferenceRequest*>(lp);
            if(!request.folder.empty()&&request.folder!=state->folder){
                if(request.folder!=state->folders[1]||!CanLeave(hwnd,*state))return 0;
                const auto previous=CurrentEntry(*state);
                if(!Navigate(hwnd,*state,1,true,true,1,true)||!SelectFolderCollection(state->pages[1],request.file))return 0;
                state->object=request.file;state->collections=true;state->history.push_back(previous);RefreshNavigation(*state);
                return SelectFolderRecord(state->pages[1],request.id);
            }
            if(OpenCollection(hwnd,*state,request.file))return SelectFolderRecord(state->pages[1],request.id);
        }return 0;
    case kWorkspaceClipboard:
        if(state&&lp){const auto& request=*reinterpret_cast<const WorkspaceClipboardRequest*>(lp);
            TrackFolderClipboard(state->pages[1],request.sequence,request.sensitive,request.label);
        }return 0;
    case kWorkspacePreferencesChanged:if(state)LayoutApp(hwnd,*state);return 0;
    case kProxyToggle:
        if(state&&IsWindowEnabled(hwnd)&&ToolLayer::Depth()==0&&!state->runtime.Busy()){
            const auto selected=state->runtime.Selected();
            if(!selected){
                if(state->folders[1].empty()){SendMessageW(hwnd,WM_COMMAND,kWorkspaceSetup,0);return 0;}
                if(state->options.workspace_root.empty()&&state->folders[3].empty()){RunGuide(hwnd,*state,3);return 0;}
                const auto directory=state->folders[3].empty()?state->options.workspace_root/"credential_proxy":state->folders[3];
                const auto candidates=cred::gateway_config_files(cred::load_folder(directory));
                if(candidates.size()!=1){Navigate(hwnd,*state,3);MessageBoxW(hwnd,locale::Text(L"ui.home_proxy_choose").c_str(),L"CredLedger",MB_OK|MB_ICONINFORMATION);return 0;}
                const auto configured=cred::load_gateway_config(candidates.front());std::string code;
                if(!configured.ok||!cred::validate_gateway_config(configured.value,code)){MessageBoxW(hwnd,locale::Text(L"ui.proxy_configuration_incomplete").c_str(),L"CredLedger",MB_OK|MB_ICONINFORMATION);return 0;}
                state->runtime.Select(candidates.front());state->runtime.StartSelected();
            }
            else if(selected->running){
                if(MessageBoxW(hwnd,locale::Text(L"ui.stop_managed_proxies_in_flight_requests_follow_existing_backend_terminat").c_str(),L"Credential Proxy",controls::ConfirmWarning)==IDOK)state->runtime.StopSelected();
            }else state->runtime.StartSelected();
            SyncRuntime(hwnd,*state);
        }return 0;
    case kWorkspacePermissions:if(state&&lp){const auto& request=*reinterpret_cast<const WorkspacePermissionRequest*>(lp);return OpenPermissions(hwnd,*state,request.folder,request.binding);}return 0;
    case kWorkspaceProxyCommand:
        if(state&&state->feature==3&&CanLeave(hwnd,*state)){
            const auto row=CurrentFolderRow(state->pages[1]);if(!row)return 0;
            const auto config=state->folder/row->file;
            if(wp){
                const auto loaded=cred::load_gateway_config(config);std::string code;
                if(row->deleted||!loaded.ok||cred::field_raw(loaded.value,"id")!=cred::field_raw(row->obj,"id")||
                   loaded.value.value("rev",0)!=row->rev||!cred::validate_gateway_config(loaded.value,code)){
                    MessageBoxW(hwnd,locale::Text(L"ui.proxy_configuration_incomplete").c_str(),L"CredLedger",MB_OK|MB_ICONINFORMATION);return 0;
                }
                state->runtime.Select(config);state->runtime.StartSelected();
            }else if(const auto item=state->runtime.Find(config);item&&item->owned){
                state->runtime.Select(config);state->runtime.StopSelected();
            }
            SendMessageW(state->pages[1],kFolderReloadMessage,1,0);
        }return 0;
      case kWorkspaceTool:if(state)return OpenFeatureTool(hwnd,*state,static_cast<int>(wp));return 0;
    case kWorkspacePermissionChanged:
        if(state&&lp){const auto& folder=*reinterpret_cast<const std::filesystem::path*>(lp);
            if(state->pages[1]&&CurrentCredentialFolder(state->pages[1])==folder)PostMessageW(state->pages[1],kFolderReloadMessage,0,0);}
        return 0;
    case kTrayMessage:case kManagementTrayMessage:
        if(state&&lp==WM_RBUTTONUP)ShowTrayMenu(hwnd,*state,msg==kManagementTrayMessage);
        if(state&&lp==WM_LBUTTONDBLCLK)Navigate(hwnd,*state,msg==kManagementTrayMessage?state->feature:3);
        return 0;
    case WM_TIMER:
        if(state&&wp==92){
            // 服务轮询独立于页面可见性及模态 owner 是否禁用。
            state->runtime.Tick();SyncRuntime(hwnd,*state);
            if(IsWindow(hwnd)&&!theme::DpiUpdating(hwnd)&&IsWindowEnabled(hwnd)&&ToolLayer::Depth()==0){cred::Changes().Dispatch();PollFolder(hwnd,*state);}
            if(IsWindow(hwnd)&&state->feature>=1&&state->feature<=4&&state->pages[1]&&state->folder==state->folders[state->feature]&&FolderCollections(state->pages[1])!=state->navigation_files)
                RefreshNavigation(*state);
        }return 0;
    case WM_GETMINMAXINFO: {
        auto* info = reinterpret_cast<MINMAXINFO*>(lp);
        const auto area = WorkArea(hwnd);
        info->ptMinTrackSize = {
            std::min(theme::Px(440), static_cast<int>(area.right - area.left)),
            std::min(theme::Px(480), static_cast<int>(area.bottom - area.top))};
        return 0;
    }
    case WM_CREATE: {
        state = new AppState();
        const auto* creation = static_cast<const AppCreate*>(reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams);
        if(creation){state->context=creation->context;state->options=creation->options;}
        state->personal_workspace=state->options.workspace_root;
        try {AppFeatures();state->preferences=LoadUserConfig(state->options.user_config_path);}
        catch(const std::exception& error){delete state;MessageBoxW(hwnd,cred::utf8_to_wide(std::string("工作区配置错误 / Workspace configuration error: ")+error.what()).c_str(),L"CredLedger",MB_OK|MB_ICONERROR);return -1;}
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(state));
        SetPropW(hwnd,L"CredWorkspaceSession",static_cast<WorkspaceSession*>(state));
        SetPropW(hwnd,L"CredProxyRuntime",&state->runtime);
        SetPropW(hwnd,L"CredProxyTray",&state->tray);
        SetPropW(hwnd,L"CredManagementTray",&state->management_tray);
        state->folders[1]=state->options.credential_directory;
        state->back=controls::Button(hwnd,kWorkspaceBack,locale::Text(L"ui.back"));theme::Button(state->back,false,true);
        CreateAppActions(hwnd,true);
        state->navigation=controls::Create(hwnd,L"LISTBOX",L"",15806,WS_VISIBLE|WS_TABSTOP|LBS_NOTIFY|LBS_NOINTEGRALHEIGHT|LBS_OWNERDRAWFIXED|LBS_HASSTRINGS|WS_VSCROLL);
        SendMessageW(state->navigation,LB_SETITEMHEIGHT,0,theme::Px(64));
        state->path=controls::Create(hwnd,L"EDIT",L"",15807,WS_VISIBLE|WS_TABSTOP|ES_READONLY|ES_AUTOHSCROLL);
        state->choose=controls::Button(hwnd,kWorkspaceChooseFolder,locale::Text(L"ui.change_workspace"));
        state->demo_tips=controls::Label(hwnd,15814,locale::Text(L"ui.onboarding_demo_tips"));
        state->continue_guide=controls::Button(hwnd,kWorkspaceContinueGuide,locale::Text(L"ui.single_guide_continue"),true);
        HMENU menu=CreateMenu();
        AppendMenuW(menu,MF_STRING,kWorkspaceHome,locale::Text(L"ui.home").c_str());
        for(const auto& feature:AppFeatures())AppendMenuW(menu,MF_STRING,feature.command,feature.Contract().label.Text().c_str());
        AppendMenuW(menu,MF_STRING,TrayManageMinimize,locale::Text(L"ui.minimize_to_management_tray").c_str());SetMenu(hwnd,menu);
        if(!state->preferences.ok)SetWindowTextW(hwnd,locale::Text(L"ui.user_configuration_error_original_retained_open_user_settings").c_str());
        ReplaceView(hwnd,*state);
        SetTimer(hwnd,92,75,nullptr);
        if (!state->context.startup_folder.empty()&&!state->options.select_workspace)
            OpenFolder(hwnd, *state, state->context.startup_folder);
        state->creating=false;
        return state->page.Window() ? 0 : -1;
    }
    case WM_SIZE:
        if (state) LayoutApp(hwnd, *state);
        return 0;
    case WM_SETFOCUS:
        if(state&&!state->creating){
            const auto page=state->page.Window();auto focus=state->focus[state->active];
            if(!IsWindow(focus)||!IsChild(page,focus)||!IsWindowVisible(focus))focus=GetNextDlgTabItem(page,nullptr,FALSE);
            if(focus)SetFocus(focus);
        }
        return 0;
    case WM_DRAWITEM:
        if(auto* item=reinterpret_cast<DRAWITEMSTRUCT*>(lp);item&&item->CtlType==ODT_LISTBOX&&item->itemID!=static_cast<UINT>(-1)){const auto length=SendMessageW(item->hwndItem,LB_GETTEXTLEN,item->itemID,0);std::wstring text(static_cast<size_t>(length)+1,L'\0');SendMessageW(item->hwndItem,LB_GETTEXT,item->itemID,reinterpret_cast<LPARAM>(text.data()));text.resize(length);theme::Fill(item->hDC,item->rcItem,item->itemState&ODS_SELECTED?theme::SidebarSelected:theme::Sidebar);if(item->itemState&ODS_SELECTED){auto stripe=item->rcItem;stripe.right=stripe.left+theme::Px(3);theme::Fill(item->hDC,stripe,theme::Accent);}auto box=item->rcItem;InflateRect(&box,-theme::Px(8),0);PaintNavigationLabel(item->hDC,text,box,theme::Surface);if(item->itemState&ODS_FOCUS)DrawFocusRect(item->hDC,&box);return TRUE;}
        if(theme::DrawButton(reinterpret_cast<DRAWITEMSTRUCT*>(lp)))return TRUE;break;
    case WM_CTLCOLORLISTBOX:if(state&&reinterpret_cast<HWND>(lp)==state->navigation){SetTextColor(reinterpret_cast<HDC>(wp),theme::Surface);SetBkColor(reinterpret_cast<HDC>(wp),theme::Sidebar);return reinterpret_cast<LRESULT>(theme::SidebarBrush());}break;
    case WM_PAINT:{PAINTSTRUCT paint{};auto dc=BeginPaint(hwnd,&paint);RECT area{};GetClientRect(hwnd,&area);theme::Fill(dc,area,theme::Background);if(state&&state->active)PaintWorkspaceNavigation(dc,NavigationWidth(*state,area),theme::Logical(area.bottom),FeatureForPage(state->feature).Contract().label.Text());EndPaint(hwnd,&paint);return 0;}
    case WM_CTLCOLORSTATIC:return theme::ControlColor(reinterpret_cast<HDC>(wp),reinterpret_cast<HWND>(lp));
    case WM_ERASEBKGND: {
        RECT rc{};
        GetClientRect(hwnd, &rc);
        FillRect(reinterpret_cast<HDC>(wp), &rc, theme::BackgroundBrush());
        if(state&&state->active)PaintWorkspaceNavigation(reinterpret_cast<HDC>(wp),NavigationWidth(*state,rc),theme::Logical(rc.bottom),FeatureForPage(state->feature).Contract().label.Text());
        return 1;
    }
    case WM_COMMAND:
        if (!state) break;
        if(LOWORD(wp)==15806&&HIWORD(wp)==LBN_SELCHANGE){
            const int selected=static_cast<int>(SendMessageW(state->navigation,LB_GETCURSEL,0,0));
            bool changed=false;
            if(selected==0&&FeatureForPage(state->feature).core)changed=OpenCollection(hwnd,*state,{});
            else if(selected>=1&&selected-1<static_cast<int>(state->navigation_files.size()))changed=OpenCollection(hwnd,*state,state->navigation_files[selected-1]);
            if(!changed)RefreshNavigation(*state);return 0;
        }
        if(const auto feature=FeatureForCommand(LOWORD(wp))){
            Navigate(hwnd,*state,feature->page);
            return 0;
        }
        switch (LOWORD(wp)) {
        case kWorkspaceDemo:{
            if(!CanLeave(hwnd,*state)||state->folder_read.Busy())return 0;
            const auto root=state->demo_root.empty()?state->options.user_config_path.parent_path()/"demo":state->demo_root;
            const auto folder=root/"creds",workspaces=root/"RunWorkspaces";
            std::string code;const auto executable=cred::executable_directory();
            if(!CreateDemoFolder(folder,executable,code)||!PrepareWorkspaceFiles(folder,workspaces,executable,code)){
                MessageBoxW(hwnd,locale::Text(L"ui.demo_open_failed").c_str(),L"CredLedger",MB_OK|MB_ICONERROR);return 0;
            }
            const auto loaded=cred::load_folder(folder);
            if(!loaded.ok){ShowFolderFailure(hwnd,*state,folder,loaded.code);return 0;}
            if(!SetWorkspaceFolder(hwnd,*state,loaded,1))return 0;
            state->demo_root=root;
            state->demo_tutorial=true;
            state->options.workspace_root=workspaces;state->options.permissions_directory=workspaces/"permissions_management";
            state->options.credential_directory=folder;
            for(int feature=2;feature<=4;++feature)state->folders[feature]=workspaces/FeatureForPage(feature).id;
            Navigate(hwnd,*state,1,false,true);return 0;
        }
        case kWorkspaceDevelopment:
            if(!CanLeave(hwnd,*state)||state->folder_read.Busy())return 0;
            if(state->folders[1].empty()){SendMessageW(hwnd,WM_COMMAND,kWorkspaceSetup,0);return 0;}
            Navigate(hwnd,*state,6);return 0;
        case kWorkspaceFirstGuide:case kWorkspaceContinueGuide:case kWorkspaceSetup:case kWorkspaceQuickGuide:
            RunGuide(hwnd,*state,state->feature>=1&&state->feature<=4?state->feature:1);return 0;
        case IDOK:{
            // 一级页面不是对话框资源；Enter 仅激活有焦点的导航按钮。
            const auto focus=GetFocus();
            if(focus==state->back||focus==state->choose||FeatureForCommand(GetDlgCtrlID(focus))||(state->active==0&&GetParent(focus)==state->pages[0]&&SendMessageW(focus,WM_GETDLGCODE,0,0)&DLGC_BUTTON))SendMessageW(focus,BM_CLICK,0,0);
            return 0;
        }
        case kWorkspaceBack:Back(hwnd,*state);return 0;
        case kWorkspaceFolder:
            if(state->pages[1]){Navigate(hwnd,*state,1);return 0;}
            [[fallthrough]];
        case kWorkspaceChooseFolder: {
            if(state->feature!=1){Navigate(hwnd,*state,1);return 0;}
            std::filesystem::path path;
            if (state->options.choose_folder?state->options.choose_folder(hwnd,path):PickCredentialFolder(hwnd, path)) OpenFolder(hwnd, *state, path);
            return 0;
        }
        case kWorkspaceHome:
        case IDM_CRED_FOLDER_BACK:
            state->folder_read.Cancel();
            SetWindowTextW(hwnd,locale::Get(L"ui.credledger"));
            (void)ReplaceView(hwnd, *state);
            return 0;
        case TrayStatus:MessageBoxW(hwnd,state->runtime.Summary().c_str(),locale::Text(L"ui.credential_proxy_runtime_summary").c_str(),MB_OK|MB_ICONINFORMATION);return 0;
        case TrayManageOpen:Navigate(hwnd,*state,state->feature);return 0;
        case TrayOpen:Navigate(hwnd,*state,3);return 0;
        case TrayManageMinimize:
            if(state->management_tray.SetEnabled(hwnd,true)){state->management_open=false;ShowWindow(hwnd,SW_HIDE);}
            else MessageBoxW(hwnd,locale::Text(L"ui.management_tray_failed_window_remains_open").c_str(),L"CredLedger",MB_OK|MB_ICONERROR);
            return 0;
        case TrayStop:case TrayProxyExit:
            if(MessageBoxW(hwnd,locale::Text(L"ui.stop_managed_proxies_in_flight_requests_follow_existing_backend_terminat").c_str(),L"Credential Proxy",controls::ConfirmWarning)==IDOK)state->runtime.StopAll();return 0;
        case TrayExit:case IDM_EXIT:CloseManagement(hwnd,*state);return 0;
        }
        break;
    case WM_CLOSE:if(state)CloseManagement(hwnd,*state);return 0;
    case WM_DESTROY:
        KillTimer(hwnd,92);
        if(state) state->folder_read.Cancel();
        PostQuitMessage(0);
        return 0;
    // 最终销毁阶段移除对外借用属性并释放 AppState；页面切换不是释放整个会话的时机。
    case WM_NCDESTROY:
        RemovePropW(hwnd,L"CredWorkspaceSession");RemovePropW(hwnd,L"CredProxyRuntime");RemovePropW(hwnd,L"CredProxyTray");RemovePropW(hwnd,L"CredManagementTray");
        delete state;
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
        break;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}
}  // namespace

HWND CreateAppWindow(HINSTANCE instance, const cred::AppContext& context,const WorkspaceOptions& options) {
    cred::ScopedLogTimer timer("application.window_startup");
    INITCOMMONCONTROLSEX controls{sizeof(controls), ICC_LISTVIEW_CLASSES | ICC_STANDARD_CLASSES | ICC_WIN95_CLASSES};
    InitCommonControlsEx(&controls);
    static const bool registered = [instance] {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = AppProc;
        wc.hInstance = instance;
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.hbrBackground = theme::BackgroundBrush();
        wc.lpszClassName = kAppClass;
        SetAppIcons(wc);
        return RegisterClassExW(&wc) != 0;
    }();
    if (!registered) return nullptr;
    const auto area = WorkArea();
    AppCreate creation{context,options};
    return CreateWindowExW(WS_EX_CONTROLPARENT, kAppClass, cred::ui::locale::Get(L"ui.credledger"),
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, CW_USEDEFAULT, CW_USEDEFAULT,
        std::min(theme::Px(1440), static_cast<int>(area.right - area.left) - 24),
        std::min(theme::Px(960), static_cast<int>(area.bottom - area.top) - 24),
        nullptr, nullptr, instance, &creation);
}

HWND CreateAppWindow(HINSTANCE instance, const cred::AppContext& context){WorkspaceOptions options;options.user_config_path=DefaultUserConfigPath();return CreateAppWindow(instance,context,options);}

HWND CreateAppWindow(HINSTANCE instance, const std::filesystem::path& startup_folder) {
    return CreateAppWindow(instance, cred::AppContext(startup_folder));
}

int RunApplication(HINSTANCE instance, int show, const cred::AppContext& context, const WorkspaceOptions& supplied) {
    auto options=supplied;if(options.user_config_path.empty())options.user_config_path=DefaultUserConfigPath();
    bool open_selected=false;
    if(options.select_workspace&&!options.proxy_only){
        if(options.credential_directory.empty()&&!context.startup_folder.empty())options.credential_directory=WorkspaceCredentials(context.startup_folder);
        if(options.credential_directory.empty()&&!options.workspace_root.empty()&&cred::load_folder(WorkspaceCredentials(options.workspace_root)).ok){
            options.workspace_directory=options.workspace_root;options.credential_directory=WorkspaceCredentials(options.workspace_directory);options.workspace_root=options.workspace_directory/"RunWorkspaces";
        }
        if(!options.credential_directory.empty()){
            if(options.workspace_directory.empty())options.workspace_directory=context.startup_folder.empty()?options.credential_directory:context.startup_folder;
            if(options.workspace_root.empty())options.workspace_root=options.workspace_directory/"RunWorkspaces";
            std::string code;if(!PrepareWorkspaceFiles(options.credential_directory,options.workspace_root,cred::executable_directory(),code)){
                MessageBoxW(nullptr,(locale::Text(L"ui.onboarding_setup_failed")+L"\n\n"+options.workspace_directory.wstring()).c_str(),L"CredLedger",MB_OK|MB_ICONERROR);return -1;
            }
            options.permissions_directory=options.workspace_root/"permissions_management";open_selected=true;
        }else if(!options.workspace_root.empty()&&options.workspace_directory.empty())options.workspace_directory=options.workspace_root;
    }
    HWND window = CreateAppWindow(instance, context, options);
    if (!window) {
        MessageBoxW(nullptr, cred::ui::locale::Get(L"ui.cannot_create_the_application_window"),
                    L"CredLedger", MB_OK | MB_ICONERROR);
        return -1;
    }
    if(options.proxy_only){auto* state=reinterpret_cast<AppState*>(GetWindowLongPtrW(window,GWLP_USERDATA));state->management_open=false;}
    ShowWindow(window, options.proxy_only?SW_HIDE:show);
    if(!context.proxy_config.empty())SendMessageW(window,WM_APP+92,0,reinterpret_cast<LPARAM>(&context.proxy_config));
    UpdateWindow(window);
    if(open_selected){auto* state=reinterpret_cast<AppState*>(GetWindowLongPtrW(window,GWLP_USERDATA));if(Navigate(window,*state,1,false,true))RecordGuide(window,*state,"existing_selected");}
    ACCEL shortcuts[] = {{FVIRTKEY | FCONTROL, 'O', kWorkspaceChooseFolder}};
    HACCEL accelerators = CreateAcceleratorTableW(shortcuts, 1);
    MSG msg{};
    int result;
    // 最外层消息泵保留加速键与对话框式 Tab 导航；GetMessage 的 -1 是错误，0 才是 WM_QUIT。
    while ((result = GetMessageW(&msg, nullptr, 0, 0)) > 0) {
        const auto previous_focus=GetFocus();
        if (!TranslateAcceleratorW(window, accelerators, &msg) && !IsDialogMessageW(window, &msg)) {
            TranslateMessage(&msg);DispatchMessageW(&msg);
        }
        if(GetFocus()!=previous_focus)RevealFocus(window,GetFocus());
    }
    DestroyAcceleratorTable(accelerators);
    return result == -1 ? -1 : static_cast<int>(msg.wParam);
}

int RunApplication(HINSTANCE instance, int show,
                   const std::filesystem::path& startup_folder,
                   const std::filesystem::path& proxy_config) {
    return RunApplication(instance, show,
                          cred::AppContext(startup_folder, proxy_config));
}
}  // namespace cred::ui
