// 代理工具的 UI 编排：载入脱敏路由视图、运行观察、显式控制，以及审计/授权工具入口。
// State 在模态调用栈上，窗口消息借用它；会话模式不拥有 ProxyRuntime，关窗口不停止实例。
// 路由 grant 数只做历史候选展示，不执行完整授权判定；保存、启动及停止是不同动作。
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.h"
#include "pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.h"
#include "pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.h"
#include "pipeline/L2-Common/L2_3-AuditDialog.h"
#include "pipeline/L3_3-Proxy/L4_3_3-GatewayController.h"
#include "pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h"
#include "pipeline/L2-Common/L2_3-WorkspaceUi.h"
#include "pipeline/L2-Common/L2_3-WorkspaceFields.h"
#include "pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.h"
#include "pipeline/L2-Common/L2_3-UiFilePicker.h"
#include "pipeline/L2-Common/L2_3-UiDialogSupport.h"
#include "pipeline/L2-Common/L2_1-AuditView.h"
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include "pipeline/L3_2-Permissions/L4_2_1-Grants.h"
#include <shobjidl.h>
#include <fstream>

namespace cred::ui {
namespace {
using namespace dialog;
constexpr wchar_t kClass[] = L"CredLedgerGatewayDialog";
enum Id { Summary=13201, Routes, Note, Choose, Start, Stop, Refresh, Log, Close, Edit, Create, Health, Audit, Target, Tray, Permissions, Instances=13221 };
// 既可使用本地 controller，也可借用会话 runtime；所有 HWND 更新仍在 UI 消息线程。
struct State {
    ProxyRuntime* runtime=nullptr;
    std::filesystem::path config;
    GatewayController local_controller;
    GatewayController* controller = &local_controller;
    bool* tray_enabled = nullptr;
    std::filesystem::path* selected_config = nullptr;
    std::filesystem::path folder,workspace_folder,grants_source;
    std::vector<nlohmann::json> rows;
    bool valid = false;
    int port = 0;
    std::filesystem::path audit;
};
void ProxyRow(HWND,State& state,const nlohmann::json& row){state.rows.push_back(row);}
void ConfigRow(HWND hwnd,State& state,const std::string& listen){
    if(state.runtime)ProxyRow(hwnd,state,{{"object_name",state.config.filename().u8string()},{"config_path",state.config.u8string()},{"listen",listen},{"folder",state.folder.u8string()}});
}
// 作用域退出时重新渲染列表并恢复选中项/滚动位置，避免刷新导致用户丢失阅读位置。
struct ProjectionSelection {
    HWND list;State& state;std::string name;int top;
    ProjectionSelection(HWND hwnd,State& value):list(GetDlgItem(hwnd,Routes)),state(value),top(ListView_GetTopIndex(list)){
        const auto selected=controls::SelectedRecord(list);if(selected>=0&&static_cast<size_t>(selected)<state.rows.size())name=cred::json_string(state.rows[selected],"object_name");
    }
    ~ProjectionSelection(){
        std::vector<controls::RecordListRow> rows;int index=0,selected=0;
        for(const auto& row:state.rows){if(cred::json_string(row,"object_name")==name)selected=index;rows.push_back({index++,ContractViewCells(BuiltinWorkspaceContract("credential_proxy"),row,"route")});}
        controls::RenderRecordList(list,rows,state.runtime&&!rows.empty()?selected:-1);
        if(!state.runtime||rows.empty())return;
        RECT row{};if(ListView_GetItemRect(list,0,&row,LVIR_BOUNDS))ListView_Scroll(list,0,(std::max(0,std::min(top,static_cast<int>(state.rows.size())-1))-ListView_GetTopIndex(list))*(row.bottom-row.top));
    }
};
// 载入只投影明确允许展示的字段；包含 placeholder 的原 JSON 不直接送入列表或错误提示。
void Load(HWND hwnd, State& state) {
    ProjectionSelection selection(hwnd,state);
    state.rows.clear();state.valid = false; state.port = 0; state.folder.clear();state.grants_source.clear();
    if(!state.runtime&&!state.controller->Busy())state.controller->snapshot={};
    if(state.selected_config)*state.selected_config=state.config;
    state.audit.clear();
    SetText(GetDlgItem(hwnd,Target),state.config.empty()?cred::ui::locale::Get(L"ui.no_config_file_selected"):state.config.wstring());
    SetText(GetDlgItem(hwnd, Summary), cred::ui::locale::Get(L"ui.choose_a_credential_proxy_configuration"));
    EnableWindow(GetDlgItem(hwnd, Start), FALSE); EnableWindow(GetDlgItem(hwnd, Stop), FALSE);
    if (state.config.empty()) return;
    try {
        const auto loaded=cred::load_gateway_config(state.config);if(!loaded.ok)throw 0;
        const auto config=cred::resolve_gateway_paths(loaded.value,state.config);
        state.folder=std::filesystem::u8path(cred::json_string(config,"folder"));
        state.audit=std::filesystem::u8path(cred::json_string(config,"audit"));
        const auto listen = cred::json_string(config, "listen");
        if (listen.rfind("127.0.0.1:", 0) != 0) throw 0;
        const auto port = listen.substr(10);
        if (port.empty() || port.find_first_not_of("0123456789") != std::string::npos) throw 0;
        state.port = std::stoi(port);
        if (state.port < 1 || state.port > 65535 || !config.contains("routes") || !config["routes"].is_array()) throw 0;
        ConfigRow(hwnd,state,listen);
        int row=0;
        cred::GrantStore grants;
        const auto grants_path=cred::json_string(config,"grants").empty()?state.folder/L"permissions":std::filesystem::u8path(cred::json_string(config,"grants"));state.grants_source=grants_path;
        if(grants_path.is_absolute())grants=cred::load_grants(grants_path);
        bool complete=!cred::json_string(config,"folder").empty();
        for (const auto& route : config["routes"]) {
            // Explicit allowlist projection: no placeholder, auth, upstream or raw JSON.
            if (!route.is_object()) continue;
            const bool enforce = route.value("enforce_auth", false);
            const bool route_complete=!cred::json_string(route,"prefix").empty() && !cred::json_string(route,"service_id").empty() &&
                !cred::json_string(route,"credential_id").empty() && !cred::json_string(route,"placeholder").empty() &&
                (cred::json_string(route,"mode")!="proxy" || !cred::json_string(route,"upstream").empty()) &&
                (!enforce || (!cred::json_string(route,"subject_id").empty() && !cred::json_string(route,"binding_id").empty() &&
                    !cred::json_string(route,"run_id").empty() && !cred::json_string(route,"node").empty()));
            complete=complete && route_complete;
            size_t candidates=0;std::string models;
// 这里只数维度匹配且未撤销的候选，尚未核对所有时间/约束，数量不是当前可执行权限。
            if(grants.ok)for(const auto& grant:grants.grants){
                const auto& issue=grant.issue;
                if(grant.has_revoke||issue.subject_id!=cred::json_string(route,"subject_id")||issue.resource_id!=cred::json_string(route,"credential_id")||
                   issue.run_id!=cred::json_string(route,"run_id")||issue.execution_node_id!=cred::json_string(route,"node"))continue;
                ++candidates;
                if(issue.constraints.models.empty())models="未限定";
                else if(models!="未限定")for(const auto& model:issue.constraints.models){if(models.size()<240)models+=(models.empty()?"":", ")+model;}
            }
            ++row;ProxyRow(hwnd,state,{
                {"object_name",cred::json_string(route,"prefix")},{"prefix",cred::json_string(route,"prefix")},{"subject_id",cred::json_string(route,"subject_id")},{"service_id",cred::json_string(route,"service_id")},{"credential_id",cred::json_string(route,"credential_id")},{"binding_id",cred::json_string(route,"binding_id")},
                {"mode",cred::json_string(route,"mode")},{"enforce_auth",enforce},{"allowed_models",grants.ok?std::to_string(candidates)+" · "+models:"grants unavailable"}});
        }
        state.valid = row > 0 && complete;
        SetText(GetDlgItem(hwnd, Summary), L"127.0.0.1:" + std::to_wstring(state.port) + cred::ui::locale::Get(L"ui.configuration_loaded_refresh_running_status"));
        SetText(GetDlgItem(hwnd, Note), !row ? cred::ui::locale::Get(L"ui.no_routes_configured_complete_configuration_first") : !complete
            ? cred::ui::locale::Get(L"ui.folder_or_required_route_fields_are_missing_task_controls_are_disabled")
            : cred::ui::locale::Get(L"ui.refresh_to_inspect_the_task_the_count_includes_matching_unrevoked_grants"));
    } catch (...) {
        state.rows.clear();
        SetText(GetDlgItem(hwnd, Summary), cred::ui::locale::Get(L"ui.configuration_missing_or_invalid_local_address_valid_port_and_routes_are"));
        SetText(GetDlgItem(hwnd, Note), cred::ui::locale::Get(L"ui.raw_parsing_errors_and_configuration_are_not_displayed"));
    }
}
// 按钮依据最后观测事实及 busy 状态启用；unknown 不能显示成确认已停。
void RenderStatus(HWND hwnd, State& state) {
    const auto relationship=state.workspace_folder.empty()?locale::Text(L"ui.workspace_folder_unassociated_choose_explicitly"):state.folder==state.workspace_folder?locale::Text(L"ui.configured_source_matches_workspace"):locale::Text(L"ui.configured_source_differs_or_a_relative_source_is_unresolved_configurati");
    std::wstring selected_details;const auto selection=controls::SelectedRecord(GetDlgItem(hwnd,Routes));if(selection>=0&&static_cast<size_t>(selection)<state.rows.size())selected_details=ContractDetails(BuiltinWorkspaceContract("credential_proxy"),state.rows[selection])+L"\r\n\r\n";
    SetText(GetDlgItem(hwnd,13230),selected_details+ContractDetails(BuiltinWorkspaceContract("credential_proxy"),{{"config_path",state.config.u8string()},{"folder_source",state.folder.u8string()},{"grants_source",state.grants_source.u8string()},{"status",cred::wide_to_utf8((state.runtime?state.runtime->Summary():controls::ReadText(GetDlgItem(hwnd,Summary)))+L"\r\n"+relationship)}}));
    if(state.runtime){
        auto& runtime=*state.runtime;auto* item=runtime.Selected();
        WorkspaceFeedback(hwnd,Summary,runtime.Summary());
        std::wstring text;for(const auto& pair:runtime.Instances()){
            const auto& instance=*pair.second;
            const auto applied=!instance.running?L"":instance.pending_restart?locale::Text(L"ui.config_saved_manual_restart_pending"):
                instance.started_here?locale::Text(L"ui.instance_started_in_this_session"):
                locale::Text(L"ui.adopted_instance_active_config_contents_unverified");
            text+=instance.config.wstring()+L" · "+
                (instance.known?(instance.running?L"ON":L"OFF"):locale::Text(L"ui.state_pending"))+L" · "+W(instance.code)+
                locale::Text(L"ui.last_confirmed")+std::to_wstring(instance.confirmed_at?(GetTickCount64()-instance.confirmed_at)/1000:0)+L"s"+
                (instance.known?L"":locale::Text(L"ui.retained_state")+(instance.running?L"ON":L"OFF"))+applied+L"\r\n";
        }
        SetText(GetDlgItem(hwnd,Instances),text);
        EnableWindow(GetDlgItem(hwnd,Start),state.valid&&item&&item->known&&!item->running&&!item->Busy());
        EnableWindow(GetDlgItem(hwnd,Stop),item&&item->owned&&item->running&&!item->Busy());
        SetText(GetDlgItem(hwnd,Note),locale::Text(L"ui.saving_does_not_apply_or_restart_running_instances_retain_their_startup_"));
        return;
    }
    const auto& snapshot=state.controller->snapshot;
    SetText(GetDlgItem(hwnd,Summary),ExplainGateway(snapshot.code)+L" · 127.0.0.1:"+std::to_wstring(state.port)+
        (snapshot.automatic?cred::ui::locale::Get(L"ui.automatic_triggers_present"):cred::ui::locale::Get(L"ui.start_on_demand")));
    SetText(GetDlgItem(hwnd,Note),cred::ui::locale::Get(L"ui.last_task_result")+std::to_wstring(snapshot.last_result)+
        cred::ui::locale::Get(L"ui.see_route_bindings_check_grants_models_in_permissions_port_readiness_onl"));
    EnableWindow(GetDlgItem(hwnd,Start),state.valid&&snapshot.CanStart());
    EnableWindow(GetDlgItem(hwnd,Stop),state.valid&&snapshot.CanStop());
}
// Start 依赖当前配置可用，Stop 依赖持有实例身份；不因 JSONL 被修改就失去停止旧实例能力。
void Control(HWND hwnd, State& state, const wchar_t* operation) {
    if(state.runtime){
        // 停止只使用已持有的实例身份；磁盘配置校验仅约束启动。
        if(std::wstring(operation)==L"Start"&&!state.valid)return;
        if(std::wstring(operation)==L"Start")state.runtime->StartSelected();
        else if(std::wstring(operation)==L"Stop")state.runtime->StopSelected();
        RenderStatus(hwnd,state);return;
    }
    if(!state.valid||state.controller->Busy())return;
    state.controller->Begin(state.config,cred::wide_to_utf8(operation));
    if(!state.controller->Busy()){RenderStatus(hwnd,state);return;}
    for(int id:{Choose,Start,Stop,Refresh,Close,Edit,Create,Health,Audit,Permissions})EnableWindow(GetDlgItem(hwnd,id),FALSE);
    SetText(GetDlgItem(hwnd,Note),ExplainGateway("busy"));SetTimer(hwnd,1,100,nullptr);
}
void Poll(HWND hwnd, State& state) {
    if(!state.controller->Poll())return;
    KillTimer(hwnd,1);
    for(int id:{Choose,Refresh,Close,Edit,Create,Health,Audit,Permissions})EnableWindow(GetDlgItem(hwnd,id),TRUE);
    RenderStatus(hwnd,state);
}
void ChooseConfig(HWND hwnd, State& state) {
    auto path=state.config;
    if(PickDataFile(hwnd,locale::Get(L"ui.choose_credential_proxy_config"),path,false,L"jsonl",L"Credential Proxy JSONL",L"*.jsonl",false)){
        state.config=std::move(path);Load(hwnd,state);
        if(state.runtime){state.runtime->Select(state.config);RenderStatus(hwnd,state);}
    }
}
void Layout(HWND hwnd) {
    auto* state=reinterpret_cast<State*>(GetWindowLongPtrW(hwnd,GWLP_USERDATA));
    RECT rc{};theme::ClientRect(hwnd,&rc);const int w=theme::Logical(rc.right),h=std::max(820,theme::Logical(rc.bottom));
    theme::Move(GetDlgItem(hwnd,Summary),16,16,w-32,52);theme::Move(GetDlgItem(hwnd,Target),16,76,w-32,36);
    theme::Move(GetDlgItem(hwnd,13230),16,120,w-32,156);theme::Move(GetDlgItem(hwnd,Routes),16,288,w-32,std::max(120,h-660));
    int x=16;for(int id:{Edit,Create,Health,Audit,Permissions}){theme::Move(GetDlgItem(hwnd,id),x,h-248,(w-64)/5,60);x+=(w-64)/5+8;}
    theme::Move(GetDlgItem(hwnd,Instances),16,h-176,w-32,40);
    const bool runtime=state&&state->runtime;
    theme::Move(GetDlgItem(hwnd,Note),16,h-(runtime?132:176),w-32,runtime?48:92);x=16;
    for(int id:{Choose,Start,Stop,Refresh,Log,Close}){theme::Move(GetDlgItem(hwnd,id),x,h-72,(w-72)/6,56);x+=(w-72)/6+8;}

}
std::vector<ContractActionBinding> ProxyActions(HWND hwnd,State& state){
    return {
        {"proxy.start",Start,[&state,hwnd]{Control(hwnd,state,L"Start");}},
        {"proxy.stop",Stop,[&state,hwnd]{
            if(MessageBoxW(hwnd,cred::ui::locale::Get(L"ui.stop_the_verified_gateway_task_in_flight_requests_will_be_interrupted"),cred::ui::locale::Get(L"ui.stop_credential_proxy"),cred::ui::controls::ConfirmWarning)==IDOK)Control(hwnd,state,L"Stop");
        }},
        {"proxy.refresh",Refresh,[&state,hwnd]{if(!state.controller->Busy()){Load(hwnd,state);if(!state.runtime)Control(hwnd,state,L"Status");RenderStatus(hwnd,state);}}},
        {"proxy.choose",Choose,[&state,hwnd]{if(!state.controller->Busy())ChooseConfig(hwnd,state);}},
        {"proxy.edit",Edit,[&state,hwnd]{
            if(!state.controller->Busy()&&ShowGatewayEditor(hwnd,state.config)){
                if(state.runtime)if(auto* item=state.runtime->Selected();item&&item->running)item->pending_restart=true;
                Load(hwnd,state);
            }
        }},
        {"proxy.create",Create,[&state,hwnd]{
            if(!state.controller->Busy()){
                std::filesystem::path path;
                if(ShowGatewayEditor(hwnd,path)){state.config=path;if(state.runtime)state.runtime->Select(path);Load(hwnd,state);}
            }
        }},
        {"proxy.audit",Audit,[&state,hwnd]{if(!state.controller->Busy())ShowRequestAuditDialog(hwnd,state.audit);}},
        {"proxy.health",Health,[&state,hwnd]{
            if(!state.controller->Busy()){
                const auto page=cred::read_request_audit(state.audit,"","",0,1);
                if(!page.ok||page.rows.empty())SetText(GetDlgItem(hwnd,Note),cred::ui::locale::Get(L"ui.no_readable_recent_audit_authorization_health_is_unknown_configure_audit"));
                else{const auto& entry=page.rows.front();SetText(GetDlgItem(hwnd,Note),cred::ui::locale::Get(L"ui.latest_request")+W(cred::format_timestamp_local(entry.ts))+L" · "+W(entry.subject)+L" · "+W(entry.resource)+
                    L" · "+W(entry.result)+L" · HTTP "+std::to_wstring(entry.status)+cred::ui::locale::Get(L"ui.historical_observation_only_current_access_is_not_proven"));}
            }
        }},
        {"proxy.log",Log,[hwnd]{
            MessageBoxW(hwnd,cred::ui::locale::Get(L"ui.task_scheduler_credledger_gateway_history_default_redacted_log_d_secure_"),
                cred::ui::locale::Get(L"ui.credential_proxy_diagnostics"),MB_OK|MB_ICONINFORMATION);
        }}
    };
}
// WM_TIMER 只回读/呈现状态；窗口销毁清计时器和借用指针，不释放会话 runtime。
LRESULT CALLBACK Proc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp) {
    cred::ui::theme::DpiScope dpi(hwnd,msg);
    auto* state=reinterpret_cast<State*>(GetWindowLongPtrW(hwnd,GWLP_USERDATA));
    switch(msg) {
    case WM_CREATE:
        state=static_cast<State*>(reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams);
        SetWindowLongPtrW(hwnd,GWLP_USERDATA,reinterpret_cast<LONG_PTR>(state));
        SetPropW(hwnd,L"CredContentHeight",reinterpret_cast<HANDLE>(820));
        controls::Create(hwnd,L"EDIT",L"",13230,WS_VISIBLE|WS_TABSTOP|ES_READONLY|ES_MULTILINE|WS_VSCROLL|WS_HSCROLL|ES_AUTOHSCROLL);
        controls::Label(hwnd,Summary); controls::Label(hwnd,Note);controls::Label(hwnd,Target);
        {
            const auto list=controls::RecordList(hwnd,Routes,WS_BORDER|WS_VSCROLL|WS_HSCROLL,LVS_EX_LABELTIP);
            ContractViewColumns(list,BuiltinWorkspaceContract("credential_proxy"),"route");
        }
        CreateContractActions(hwnd,BuiltinWorkspaceContract("credential_proxy"),ProxyActions(hwnd,*state));
        theme::DangerButton(GetDlgItem(hwnd,Stop));
        controls::Button(hwnd,Close,cred::ui::locale::Get(L"ui.close"));
        controls::Button(hwnd,Permissions,locale::Text(L"ui.permissions_management").c_str());
        if(state->runtime)controls::Create(hwnd,L"EDIT",L"",Instances,WS_VISIBLE|WS_TABSTOP|ES_MULTILINE|ES_READONLY|WS_VSCROLL);
        Layout(hwnd); Load(hwnd,*state);
        if(state->runtime)RenderStatus(hwnd,*state);
        if(state->runtime||state->controller->Busy())SetTimer(hwnd,1,100,nullptr); return 0;
    case kWorkspacePermissionChanged:
        if(state&&lp&&(state->folder==*reinterpret_cast<const std::filesystem::path*>(lp)||state->grants_source==*reinterpret_cast<const std::filesystem::path*>(lp))){Load(hwnd,*state);RenderStatus(hwnd,*state);}return 0;
    case WM_NOTIFY:if(state&&reinterpret_cast<NMHDR*>(lp)->idFrom==Routes&&reinterpret_cast<NMHDR*>(lp)->code==LVN_ITEMCHANGED)RenderStatus(hwnd,*state);return 0;
    case WM_SIZE: Layout(hwnd); return 0;
    case WM_TIMER:if(state&&wp==1){if(state->runtime)RenderStatus(hwnd,*state);else Poll(hwnd,*state);}return 0;
    case WM_COMMAND:
        if(!state) break;
        if(DispatchContractAction(BuiltinWorkspaceContract("credential_proxy"),ProxyActions(hwnd,*state),LOWORD(wp)==IDOK?Refresh:LOWORD(wp)))return 0;
        switch(LOWORD(wp)) {
        case Permissions:if(!state->controller->Busy()){ShowPermissionDialog(hwnd,state->folder);Load(hwnd,*state);RenderStatus(hwnd,*state);}return 0;
        case Close: case IDCANCEL:
            if(!state->controller->Busy())DestroyWindow(hwnd);return 0;
        } break;
    case WM_CLOSE:if(!state||!state->controller->Busy())DestroyWindow(hwnd);return 0;
    case WM_NCDESTROY:KillTimer(hwnd,1);SetWindowLongPtrW(hwnd,GWLP_USERDATA,0);break;
    }
    return DefWindowProcW(hwnd,msg,wp,lp);
}
}
// runtime 由宿主拥有，RunModal 返回后仍可托盘运行；不把工具窗口寿命绑定到 Node。
void ShowCredentialProxyDialog(HWND owner,ProxyRuntime& runtime,const std::filesystem::path& credential_source){
    State state;state.runtime=&runtime;state.workspace_folder=credential_source;
    if(const auto item=runtime.Selected())state.config=item->config;
    RECT area{};GetWindowRect(owner,&area);
    RunModal(owner, kClass, Proc, locale::Text(L"ui.credential_proxy_status_and_controls"), &state, cred::ui::ModalOptions{{theme::Px(1060), theme::Px(760), area.left+24, area.top+24}, true, 0, 820, cred::ui::ModalDraftOwner::Host, 0, IDCANCEL});
}
void ShowGatewayDialog(HWND owner,const std::filesystem::path& config) {
    State state; state.config=config;
    RECT rc{}; GetWindowRect(owner,&rc);
    RunModal(owner, kClass, Proc, cred::ui::locale::Get(L"ui.credential_proxy_e2938e70"), &state, cred::ui::ModalOptions{{theme::Px(1060), theme::Px(600), rc.left+30, rc.top+30}, true, 0, 820, cred::ui::ModalDraftOwner::Host, 0, IDCANCEL});
}
void ShowAiAccessDialog(HWND owner,std::filesystem::path& config,GatewayController& controller,bool& tray_enabled){
    State state;state.config=config;state.controller=&controller;state.selected_config=&config;state.tray_enabled=&tray_enabled;
    RECT rc{};GetWindowRect(owner,&rc);
    RunModal(owner, kClass, Proc, cred::ui::locale::Get(L"ui.credential_proxy_status_and_controls"), &state, cred::ui::ModalOptions{{theme::Px(1060), theme::Px(600), rc.left+30, rc.top+30}, true, 0, 820, cred::ui::ModalDraftOwner::Host, 0, IDCANCEL});
}
}
