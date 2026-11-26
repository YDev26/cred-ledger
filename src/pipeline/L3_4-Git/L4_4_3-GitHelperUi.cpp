// Git helper 的二级运行工具：从文件/id 重读配置，检查本机设备，再预览或确认写入 Git。
// 显示元数据与计划，不显示 secret；同一修订在确认与写入之间变化时要求重新审阅。
// State 在模态栈上，窗口借用它；具体配置副作用交给 GitUseCase/GitConfig，不复制另一套安装逻辑。
#include "pipeline/L3_4-Git/L4_4_3-GitHelperUi.h"
#include "pipeline/L3_4-Git/L4_4_1-GitUseCase.h"
#include "pipeline/L3_4-Git/L4_4_2-GitConfig.h"
#include "pipeline/L2-Common/L2_3-UiDialogSupport.h"
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L2-Common/L2_3-WorkspaceFields.h"
#include "pipeline/L2-Common/L2_2-Platform.h"
#include "pipeline/L1-Core/L1-Text.h"

namespace cred::ui {
namespace {
using namespace dialog;
constexpr wchar_t kClass[]=L"CredLedgerCredGitHelper";
enum { Preview=14106, PreviewButton, Apply, Remove, Close, Details=14114 };
struct State {std::filesystem::path file;std::string id;int action=0;};

bool LoadOptions(const State& state,cred::GitHelperOptions& options,nlohmann::json& row,std::string& code){
    return cred::load_git_helper_config(state.file,state.id,options,row,code);
}
// 按完整当前对象与审阅对象比较，外部修改/删除不能被 UI 的旧 options 静默覆盖。
bool SameConfig(const State& state,const nlohmann::json& reviewed,std::string& code){
    cred::GitHelperOptions options;nlohmann::json current;
    if(!LoadOptions(state,options,current,code))return false;
    if(current!=reviewed){code="git_config_changed";return false;}return true;
}
// 带 device_id 的配置只允许当前设备操作；缺设备保留未归属兼容语义，不自动补成本机。
bool LocalDevice(HWND hwnd,const nlohmann::json& row){
    const auto device=cred::field_raw(row,"device_id");
    if(device.empty()||cred::lower_ascii(device)==cred::lower_ascii(cred::current_machine()))return true;
    SetText(GetDlgItem(hwnd,Preview),L"git_device_not_local");return false;
}
bool Read(HWND hwnd,const State& state,cred::GitHelperOptions& options,nlohmann::json& row){
    std::string code;if(!LoadOptions(state,options,row,code)){SetText(GetDlgItem(hwnd,Preview),W(code));return false;}
    const nlohmann::json display={{"repo",options.repo.u8string()},{"folder",options.folder.u8string()},{"key",options.key},{"scope",options.global?"global":"repo"}};
    SetText(GetDlgItem(hwnd,Details),state.file.wstring()+L"\r\n"+W(state.id)+L"\r\n\r\n"+ContractDetails(BuiltinWorkspaceContract("git_assistant"),display));return true;
}
// 预览可读 Git 和目录但不修改配置；显示命令不代表命令已执行或授权已验收。
void ShowPlan(HWND hwnd,const State& state){
    cred::GitHelperOptions options;nlohmann::json row;if(!Read(hwnd,state,options,row))return;
    if(!LocalDevice(hwnd,row))return;
    cred::GitHelperPlan plan;std::string error;
    if(!cred::BuildGitHelperPlan(options,plan,error)){SetText(GetDlgItem(hwnd,Preview),L"git_preview_failed");return;}
    std::string text="scope="+std::string(options.global?"global":"repo")+"\nurl="+plan.url+"\nhelper="+plan.helper_command+"\nexisting="+std::to_string(plan.existing_values.size())+"\n";
    if(plan.conflict)text+="conflict=yes\n";
    for(const auto& command:plan.config_commands)text+=command+"\n";
    SetText(GetDlgItem(hwnd,Preview),W(text));
}
// 回调借用 State/row，只用于当前同步用例；build/apply/remove 每次都重新核对同一记录。
cred::GitCommandDependencies Dependencies(const State& state,const nlohmann::json& row){
    // 确认与实际写入之间再次读取同一修订；配置改变或删除时要求用户重新审阅。
    return {
        [&state,&row](const auto& options,auto& plan,auto& error){
            if(!SameConfig(state,row,error))return false;
            if(cred::BuildGitHelperPlan(options,plan,error))return true;error="git_preview_failed";return false;
        },
        [&state,&row](const auto& options,bool force,auto& error){
            if(!SameConfig(state,row,error))return false;
            if(cred::ApplyGitHelper(options,force,error))return true;error="git_apply_failed";return false;
        },
        [&state,&row](const auto& options,auto& error){
            if(!SameConfig(state,row,error))return false;
            if(cred::RemoveGitHelper(options,error))return true;error="git_remove_failed";return false;
        }
    };
}
void Install(HWND hwnd,const State& state){
    cred::GitHelperOptions options;nlohmann::json row;if(!Read(hwnd,state,options,row))return;
    if(!LocalDevice(hwnd,row))return;
    const auto result=cred::install_git_helper(options,[&]{return MessageBoxW(hwnd,locale::Text(L"ui.point_this_url_s_git_helper_at_the_selected_credential_only_affects").c_str(),locale::Text(L"ui.install_git_helper").c_str(),MB_OKCANCEL|MB_ICONQUESTION)==IDOK;},
        [&]{return MessageBoxW(hwnd,locale::Text(L"ui.a_different_helper_exists_overwrite_it").c_str(),locale::Text(L"ui.overwrite").c_str(),controls::ConfirmWarning)==IDOK;},Dependencies(state,row));
    if(result.cancelled)return;
    if(!result.applied){SetText(GetDlgItem(hwnd,Preview),W(result.error));return;}
    ShowPlan(hwnd,state);SetText(GetDlgItem(hwnd,Preview),locale::Text(L"ui.url_helper_installed")+ReadText(GetDlgItem(hwnd,Preview)));
}
// 明确 URL 可让凭证移除后仍卸载；不保留 key/folder 作为卸载依赖，也不删 JSONL 记录。
void Uninstall(HWND hwnd,const State& state){
    cred::GitHelperOptions options;nlohmann::json row;if(!Read(hwnd,state,options,row))return;
    if(!LocalDevice(hwnd,row))return;
    // 明确保存 URL 时不依赖原凭证；省略 URL 时复用现有计划解析默认来源。
    if(options.url.empty()){
        cred::GitHelperPlan plan;std::string error;
        if(!cred::BuildGitHelperPlan(options,plan,error)){SetText(GetDlgItem(hwnd,Preview),L"git_remove_url_required");return;}
        options.url=plan.url;
    }
    options.folder.clear();options.key.clear();
    const auto result=cred::remove_git_helper(options,[&]{return MessageBoxW(hwnd,locale::Text(L"ui.remove_this_url_s_credential_folder_helper_and_use_system_helpers").c_str(),locale::Text(L"ui.remove_git_helper").c_str(),MB_OKCANCEL|MB_ICONQUESTION)==IDOK;},Dependencies(state,row));
    if(!result.cancelled)SetText(GetDlgItem(hwnd,Preview),result.applied?locale::Text(L"ui.url_helper_removed"):W(result.error));
}
void Layout(HWND hwnd){
    RECT area{};theme::ClientRect(hwnd,&area);const int width=theme::Logical(area.right),height=std::max(640,theme::Logical(area.bottom));
    SetModalContentHeight(hwnd,height);theme::Move(GetDlgItem(hwnd,Details),24,24,width-48,192);theme::Move(GetDlgItem(hwnd,Preview),24,232,width-48,height-336);
    controls::LayoutButtons(hwnd,{PreviewButton,Apply,Remove,Close},24,height-80,width-48,4);
}
std::vector<ContractActionBinding> Actions(HWND hwnd,const State& state){return {
    {"git.preview",PreviewButton,[&state,hwnd]{ShowPlan(hwnd,state);}},
    {"git.apply",Apply,[&state,hwnd]{Install(hwnd,state);}},
    {"git.remove",Remove,[&state,hwnd]{Uninstall(hwnd,state);}}
};}
// WM_CREATE 后 PostMessage 才派发初始 action，确保控件和状态已就绪；副作用仍走确认回调。
LRESULT CALLBACK Proc(HWND hwnd,UINT message,WPARAM wp,LPARAM lp){
    theme::DpiScope dpi(hwnd,message);auto* state=reinterpret_cast<State*>(GetWindowLongPtrW(hwnd,GWLP_USERDATA));
    switch(message){
    case WM_CREATE:{
        state=static_cast<State*>(reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams);SetWindowLongPtrW(hwnd,GWLP_USERDATA,reinterpret_cast<LONG_PTR>(state));
        for(int id:{Details,Preview})controls::Create(hwnd,L"EDIT",L"",id,WS_VISIBLE|WS_TABSTOP|WS_BORDER|ES_MULTILINE|ES_READONLY|WS_VSCROLL|ES_AUTOVSCROLL);
        CreateContractActions(hwnd,BuiltinWorkspaceContract("git_assistant"),Actions(hwnd,*state));controls::Button(hwnd,Close,locale::Text(L"ui.close"));theme::DangerButton(GetDlgItem(hwnd,Remove));
        cred::GitHelperOptions options;nlohmann::json row;Read(hwnd,*state,options,row);Layout(hwnd);
        if(state->action>=1&&state->action<=3)PostMessageW(hwnd,WM_COMMAND,PreviewButton+state->action-1,0);return 0;
    }
    case WM_SIZE:Layout(hwnd);return 0;
    case WM_DRAWITEM:if(theme::DrawButton(reinterpret_cast<DRAWITEMSTRUCT*>(lp)))return TRUE;break;
    case WM_CTLCOLORSTATIC:case WM_CTLCOLOREDIT:case WM_CTLCOLORBTN:
        return theme::ControlColor(reinterpret_cast<HDC>(wp),reinterpret_cast<HWND>(lp));
    case WM_COMMAND:
        if(state&&DispatchContractAction(BuiltinWorkspaceContract("git_assistant"),Actions(hwnd,*state),LOWORD(wp)==IDOK?PreviewButton:LOWORD(wp)))return 0;
        if(LOWORD(wp)==Close||LOWORD(wp)==IDCANCEL){DestroyWindow(hwnd);return 0;}break;
    case WM_CLOSE:DestroyWindow(hwnd);return 0;
    case WM_NCDESTROY:SetWindowLongPtrW(hwnd,GWLP_USERDATA,0);break;
    }
    return DefWindowProcW(hwnd,message,wp,lp);
}
}
void ShowGitHelperDialog(HWND owner,const std::filesystem::path& config_file,const std::string& record_id,int action){
    State state{config_file,record_id,action};RECT area{};GetWindowRect(owner,&area);
    RunModal(owner, kClass, Proc, locale::Text(L"ui.git_helper"), &state, cred::ui::ModalOptions{{theme::Px(900), theme::Px(680), area.left+24, area.top+24}, true, 0, 640, cred::ui::ModalDraftOwner::Host, 0, IDCANCEL});
}
}
