// CAS（比较预期版本后写入）用于拒绝过期提交；具体比较修订号还是尾事件，以本文件接口为准。
// 权限页面编排：读取目录/分区→规划候选/展示现有授权→明确动作→确认后重验→唯一 writer。
// UI 持有显示快照和每分区尾事件；快照帮助解释，CAS 才防止覆盖并发追加。
// 续签、撤销、模型缩限和绑定编辑是不同副作用，不能只凭按钮文案共用一条盲写路径。
#include "pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.h"
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.h"
#include "pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.h"
#include "pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.h"
#include "pipeline/L2-Common/L2_3-AuditDialog.h"
#include "pipeline/L3_2-Permissions/L4_2_3-PermissionForms.h"
#include "pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.h"
#include "pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.h"
#include "pipeline/L3_2-Permissions/L4_2_3-PermissionDuration.h"
#include "pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h"
#include "pipeline/L3_2-Permissions/L4_2_2-HumanGrant.h"
#include "pipeline/L2-Common/L2_3-UiDialogSupport.h"
#include "pipeline/L3_2-Permissions/L4_2_1-AiBindings.h"
#include "pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.h"
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include "pipeline/L2-Common/L2_1-FolderSupport.h"
#include "pipeline/L3_2-Permissions/L4_2_2-GrantWrite.h"
#include <ctime>
#include <array>
#include <map>
#include "pipeline/L2-Common/L2_3-WorkspaceUi.h"
#include "pipeline/L2-Common/L2_3-WorkspaceFields.h"
#include "pipeline/L2-Common/L2_3-WorkspaceSession.h"
#include "pipeline/L2-Common/L2_3-AppCommands.h"

namespace cred::ui {
namespace {
using namespace dialog;
constexpr wchar_t kClass[] = L"CredLedgerPermissionDialog";

enum Id { List = 13001, Summary, Note, Bindings, Candidates, Duration,
          Authority, Epoch, Issuer, Http, Issue, Renew, Revoke, Audit, Refresh, Close, Requests, Models, Human, CustomDuration, Help, Concepts, ScopeButton, RouteButton, GrantFilter, NewGrant, Presentation };
struct State {
    bool show_concepts=true;
    std::filesystem::path folder;
    std::filesystem::path grants_directory;
    std::map<std::string,std::string> partition_tails;
    std::string preferred;
    std::string candidate_key;
    std::string selected_grant_id;
    std::string partition;
    std::string scope_key;
    cred::GrantEvent scoped_event;
    bool scope_selected = false;
    cred::FolderLoad load;
    cred::GrantStore store;
    std::vector<cred::GrantEvent> candidates;
    std::vector<cred::FolderRow> bindings;
    bool changed = false;
    bool writable = false;
    PermissionTooltips tips;
    cred::RouteRequirement route;
    std::vector<size_t> visible_grants;
    bool rendering=false;
};

ContractField IssuanceField(int id) {
    ContractField field;field.key=id==Authority?"authority_id":id==Epoch?"authority_epoch":"issued_by_id";
    field.type=id==Epoch?"integer":"string";field.access="editable";return field;
}
bool ReadEpoch(HWND hwnd,int& epoch) {
    const auto value=ReadContractFieldValue(GetDlgItem(hwnd,Epoch),IssuanceField(Epoch),nlohmann::json::object());
    if(!value.ok)return false;
    const auto number=value.value.get<long long>();
    if(number<INT_MIN||number>INT_MAX)return false;
    epoch=static_cast<int>(number);return true;
}

std::wstring Actions(const std::vector<std::string>& values) {
    return PermissionActionsText(values);
}
std::wstring Operations(const std::vector<std::string>& values) {
    std::vector<std::string> labels;
    for (const auto& value : values)
        labels.push_back(value == "http.request" ? "HTTP 请求 / HTTP request" : value);
    return dialog::JoinValues(labels);
}
std::string BindingId(const cred::GrantEvent& event) {
    constexpr char prefix[]="ai-binding ";
    if(event.reason.rfind(prefix,0)!=0)return {};
    const auto end=event.reason.find(';');
    return event.reason.substr(sizeof(prefix)-1,end==std::string::npos?end:end-(sizeof(prefix)-1));
}
std::wstring Scope(const cred::GrantEvent& event,const std::string& binding) {
    return (event.subject_type=="human"?L"human_id="+W(event.subject_id):L"binding_id="+W(binding)+L" · ai_id="+W(event.subject_id))+
        L" · run_id="+W(event.run_id)+L" · device_id="+W(event.execution_node_id)+
        L"\nresource="+W(event.resource_id)+L" · actions="+dialog::JoinValues(event.actions)+
        L" · operations="+dialog::JoinValues(event.constraints.operation_ids)+
        L" · models="+(event.constraints.models.empty()?cred::ui::locale::Get(L"ui.unrestricted"):cred::ui::locale::Get(L"ui.restricted")+dialog::JoinValues(event.constraints.models));
}
std::wstring CandidateLabel(const cred::GrantEvent& event) {
    auto label=Scope(event,BindingId(event));std::replace(label.begin(),label.end(),L'\n',L' ');return label;
}
void SetNote(HWND hwnd,const std::wstring& text) {
    std::wstring lines;
    for(const auto ch:text) {if(ch==L'\n')lines+=L'\r';lines+=ch;}
    SetText(GetDlgItem(hwnd,Note),lines);
}
std::wstring IssuanceSummary(const cred::GrantEvent& event) {
    return locale::Text(L"ui.subject_type")+W(event.subject_type)+
        locale::Text(L"ui.human_issuer")+W(event.issued_by_id)+
        locale::Text(L"ui.grants_access_to_subject")+W(event.subject_id)+L"\n"+
        DescribePermission(event)+L"\n"+Scope(event,BindingId(event))+
        locale::Text(L"ui.expires_local")+W(cred::format_timestamp_local(event.expires_at));
}
void CandidateSummary(HWND hwnd,const State& state) {
    const int index=static_cast<int>(SendDlgItemMessageW(hwnd,Candidates,CB_GETCURSEL,0,0));
    if(index>=0&&static_cast<size_t>(index)<state.candidates.size()) {
        const auto& ceiling=state.candidates[index];
        const auto& event=(state.scope_selected&&state.scope_key==state.candidate_key)?
            state.scoped_event:ceiling;
        SetNote(hwnd,cred::ui::locale::Get(L"ui.planned_permission")+DescribePermission(event)+cred::ui::locale::Get(L"ui.explicit_selection")+Scope(event,BindingId(ceiling))+
            cred::ui::locale::Get(L"ui.binding_expiry_limit")+W(cred::format_timestamp_local(ceiling.expires_at))+L"\n"+DescribeRoute(event,state.route));
    }else SetText(GetDlgItem(hwnd,Note),cred::ui::locale::Get(L"ui.select_a_planned_permission_and_check_binding_run_device_operations_no_c"));
}
std::wstring Status(const cred::Grant& grant, int64_t now) {
    return PermissionStatus(grant,now);
}
int Selection(HWND hwnd, int id) {
    return static_cast<int>(SendDlgItemMessageW(hwnd, id, CB_GETCURSEL, 0, 0));
}
const cred::Grant* Selected(HWND hwnd, const State& state) {
    const int index = controls::SelectedRecord(GetDlgItem(hwnd, List));
    return index >= 0 && static_cast<size_t>(index) < state.store.grants.size()
        ? &state.store.grants[index] : nullptr;
}
void SelectedSummary(HWND hwnd,State& state) {
    if(const auto* grant=Selected(hwnd,state)) {
        state.selected_grant_id=grant->issue.id;
        SetNote(hwnd,cred::ui::locale::Get(L"ui.selected_grant_check_its_status_for_current_availability")+DescribePermission(grant->issue)+
            L"\ngrant_id="+W(grant->issue.id)+L"\n"+Scope(grant->issue,BindingId(grant->issue))+
            cred::ui::locale::Get(L"ui.expires_local")+W(cred::format_timestamp_local(grant->issue.expires_at))+L"\n"+DescribeRoute(grant->issue,state.route));
    }
}
const cred::GrantEvent* RenewalPlan(const State& state, const cred::Grant& grant) {
    if (grant.has_revoke) return nullptr;
    for (const auto& candidate : state.candidates)
        if (cred::permission_within(grant.issue, candidate) &&
            (BindingId(grant.issue).empty()||BindingId(grant.issue)==BindingId(candidate))) return &candidate;
    return nullptr;
}
bool AlreadyGranted(const State& state, const cred::GrantEvent& candidate) {
    const int64_t now = static_cast<int64_t>(std::time(nullptr));
    return cred::permission_already_granted(state.store,candidate,now);
}
int BindingIndexForId(const State& state, const std::string& id) {
    for (size_t i=0;i<state.bindings.size();++i)
        if (cred::field_raw(state.bindings[i].obj,"id")==id) return static_cast<int>(i);
    return -1;
}
int CandidateIndexForBinding(const State& state, const std::string& binding) {
    for (size_t i=0;i<state.candidates.size();++i)
        if (BindingId(state.candidates[i])==binding) return static_cast<int>(i);
    return -1;
}
void SelectCandidateForBinding(HWND hwnd, State& state) {
    const int index=CandidateIndexForBinding(state,state.preferred);
    if(index<0) return;
    SendDlgItemMessageW(hwnd,Candidates,CB_SETCURSEL,index,0);
    state.candidate_key=cred::wide_to_utf8(CandidateLabel(state.candidates[index]));
}
void Buttons(HWND hwnd, const State& state) {
    const auto* grant = Selected(hwnd, state);
    const int candidate = Selection(hwnd, Candidates);
    EnableWindow(GetDlgItem(hwnd, Issue), state.writable && candidate >= 0 &&
        static_cast<size_t>(candidate) < state.candidates.size());
    EnableWindow(GetDlgItem(hwnd, Renew), state.writable && grant && RenewalPlan(state, *grant));
    EnableWindow(GetDlgItem(hwnd, Revoke), state.writable && grant && !grant->has_revoke);
    EnableWindow(GetDlgItem(hwnd, Audit), grant != nullptr);
    EnableWindow(GetDlgItem(hwnd, Http), state.writable && Selection(hwnd, Bindings) >= 0);
    EnableWindow(GetDlgItem(hwnd, Human),state.writable);
    EnableWindow(GetDlgItem(hwnd, NewGrant),state.writable);
    EnableWindow(GetDlgItem(hwnd, Models),state.writable && grant && !grant->has_revoke &&
        grant->issue.expires_epoch > static_cast<int64_t>(std::time(nullptr)));
    EnableWindow(GetDlgItem(hwnd, ScopeButton),state.writable && candidate >= 0 &&
        static_cast<size_t>(candidate) < state.candidates.size());
}
// 按当前 authority/issuer/epoch 重建候选，旧选中范围不能在来源已变后无条件保留。
void Replan(HWND hwnd, State& state) {
    // The candidate ceiling may change with authority/binding edits; discard
    // any scope selected against the previous plan.
    state.scope_selected = false;
    state.scope_key.clear();
    state.candidates.clear();
    SendDlgItemMessageW(hwnd, Candidates, CB_RESETCONTENT, 0, 0);
    if(state.folder.empty()){Buttons(hwnd,state);return;}
    cred::AiPlanOptions options;
    options.folder = state.folder;
    options.authority_id = cred::wide_to_utf8(ReadText(GetDlgItem(hwnd, Authority)));
    options.issued_by_id = cred::wide_to_utf8(ReadText(GetDlgItem(hwnd, Issuer)));
    if(!ReadEpoch(hwnd,options.authority_epoch)) { SetText(GetDlgItem(hwnd, Note), cred::ui::locale::Get(L"ui.authority_epoch_must_be_an_integer")); Buttons(hwnd, state); return; }
    if (options.issued_by_id.empty()) {
        SetText(GetDlgItem(hwnd, Note), cred::ui::locale::Get(L"ui.set_the_issuing_human_identity")); Buttons(hwnd, state); return;
    }
    const auto plan = cred::plan_ai_grants(options);
    for (auto candidate : cred::permission_candidates(plan)) {
        if(!state.partition.empty()&&cred::grant_partition(state.grants_directory,candidate.execution_node_id).filename().u8string()!=state.partition)continue;
        const auto label = CandidateLabel(candidate);
        SendDlgItemMessageW(hwnd, Candidates, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(label.c_str()));
        state.candidates.push_back(std::move(candidate));
    }
    int selected=-1;
    for(size_t i=0;i<state.candidates.size();++i)
        if(!state.candidate_key.empty()&&CandidateLabel(state.candidates[i])==W(state.candidate_key)) {
            selected=static_cast<int>(i); break;
        }
    if(selected<0&&!state.preferred.empty())
        selected=CandidateIndexForBinding(state,state.preferred);
    if(selected>=0) {
        SendDlgItemMessageW(hwnd,Candidates,CB_SETCURSEL,selected,0);
        state.candidate_key=cred::wide_to_utf8(CandidateLabel(state.candidates[selected]));
    }
    if (!plan.ok || state.candidates.empty()) SetText(GetDlgItem(hwnd, Note),
        cred::ui::locale::Get(L"ui.no_planned_permissions_check_active_ai_identities_bindings_devices_resou"));
    else CandidateSummary(hwnd,state);
    Buttons(hwnd, state);
}
void RenderGrants(HWND hwnd,State& state) {
    state.rendering=true;
    state.visible_grants.clear();
    std::vector<controls::RecordListRow> rows;
    int soon = 0, active=0, history=0, pending=0;
    const int64_t now = static_cast<int64_t>(std::time(nullptr));
    const int filter=Selection(hwnd,GrantFilter);
    for (size_t index=0;index<state.store.grants.size();++index) {
        const auto& grant=state.store.grants[index];
        const auto& e = grant.issue;
        if(!state.partition.empty()&&cred::grant_partition(state.grants_directory,e.execution_node_id).filename().u8string()!=state.partition)continue;
        const auto effective=PermissionState(grant,now);
        const bool old=effective=="revoked"||effective=="expired";
        const bool future=effective=="pending";
        if(old)++history;else if(future)++pending;else ++active;
        const auto status = Status(grant, now);
        if (!old&&!future&&e.expires_epoch - now <= 72 * 3600) ++soon;
        if((filter==0&&(old||future))||(filter==1&&!old)||(filter==2&&!future))continue;
        state.visible_grants.push_back(index);
        std::string service;
        for (const auto& file : state.load.files) if (file.contract.identity == "credential")
            for (const auto& item : file.current_rows) if (!item.deleted && cred::field_raw(item.obj, "id") == e.resource_id)
                service = cred::field_raw(item.obj, "service_id");
        rows.push_back({static_cast<int>(index),ContractViewCells(BuiltinWorkspaceContract("permissions_management"),{
            {"subject_id",e.subject_id+(e.subject_type=="ai"?" (AI)":" (Human)")},{"service_id",service},{"resource_id",e.resource_id},
            {"actions",cred::wide_to_utf8(Actions(e.actions)+L" · "+Operations(e.constraints.operation_ids))},
            {"models",cred::wide_to_utf8(e.constraints.models.empty()?locale::Get(L"ui.unrestricted"):dialog::JoinValues(e.constraints.models))},
            {"expires_at",cred::format_timestamp_local(e.expires_at)},{"state",cred::wide_to_utf8(status)},{"grant_id",e.id},{"run_id",e.run_id},{"node_id",e.execution_node_id}})});

    }
    int selected_row=-1;
    if(!state.selected_grant_id.empty()) {
        for(size_t i=0;i<state.visible_grants.size();++i)
            if(state.store.grants[state.visible_grants[i]].issue.id==state.selected_grant_id) {
                selected_row=static_cast<int>(i); break;
            }
    }
    if(selected_row<0&&!state.visible_grants.empty()) {
        int64_t newest=-1;
        for(size_t i=0;i<state.visible_grants.size();++i)
            if(state.store.grants[state.visible_grants[i]].issue.issued_epoch>=newest) {
                newest=state.store.grants[state.visible_grants[i]].issue.issued_epoch;
                selected_row=static_cast<int>(i);
            }
    }
    controls::RenderRecordList(GetDlgItem(hwnd,List),rows,selected_row>=0?rows[selected_row].identity:-1);
    if(selected_row>=0) {
        state.selected_grant_id=state.store.grants[state.visible_grants[selected_row]].issue.id;
    }
    SetText(GetDlgItem(hwnd, Summary), state.store.ok
        ? locale::Text(L"ui.active_b185de06")+std::to_wstring(active)+locale::Text(L"ui.history_b120cae9")+std::to_wstring(history)+
            locale::Text(L"ui.pending")+std::to_wstring(pending)+locale::Text(L"ui.expiring_soon")+std::to_wstring(soon)
        : cred::ui::locale::Get(L"ui.grants_unavailable_or_unreadable_writes_disabled"));
    state.rendering=false;
}
// 目录资料与授权分区分别加载；保存每个目标分区的物理尾，不能造一个目录全局尾。
void Reload(HWND hwnd, State& state) {
    if(state.grants_directory.empty()&&!state.folder.empty())state.grants_directory=state.folder/"permissions_management";
    state.load=state.folder.empty()?cred::FolderLoad{}:cred::load_folder(state.folder);
    state.store=cred::load_grants(state.grants_directory);state.partition_tails.clear();
    if(state.store.ok){
        std::string error;
        for(const auto& file:cred::grant_files(state.grants_directory,error)){
            const auto partition=cred::load_grants(file);
            if(!partition.ok){state.store=partition;break;}
            state.partition_tails[file.filename().u8string()]=partition.tail_event_id;
        }
        if(!error.empty()){state.store.ok=false;state.store.error=error;}
    }
    state.writable = state.load.ok && state.store.ok;
    if(!state.selected_grant_id.empty())for(const auto& grant:state.store.grants)if(grant.issue.id==state.selected_grant_id)
        SendDlgItemMessageW(hwnd,GrantFilter,CB_SETCURSEL,PermissionState(grant,static_cast<int64_t>(std::time(nullptr)))=="active"?0:3,0);
    RenderGrants(hwnd,state);
    state.bindings.clear();
    SendDlgItemMessageW(hwnd, Bindings, CB_RESETCONTENT, 0, 0);
    int selected = -1;
    for (const auto& file : state.load.files) if (file.contract.identity == "ai-binding") {
        if (file.contract.read_only_collection) state.writable = false;
        for (const auto& item : file.current_rows) if (!item.deleted && cred::field_raw(item.obj, "state") == "active") {
            const std::string id = cred::field_raw(item.obj, "id");
            if (id == state.preferred) selected = static_cast<int>(state.bindings.size());
            const auto label = W(cred::field_raw(item.obj, "ai_id") + " · " + id);
            SendDlgItemMessageW(hwnd, Bindings, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(label.c_str()));
            state.bindings.push_back(item);
        }
    }
    if (!state.bindings.empty()) SendDlgItemMessageW(hwnd, Bindings, CB_SETCURSEL, selected, 0);
    Replan(hwnd, state);
}
// 真正提交显式 dry_run=false，并带确认时看到的目标分区尾；空分区用 expect_empty。
cred::GrantWriteOptions WriteOptions(const State& state,const std::string& node) {
    cred::GrantWriteOptions options;
    options.grants = state.grants_directory;
    options.dry_run = false;
    const auto tail=state.partition_tails.find(cred::grant_partition(state.grants_directory,node).filename().u8string());
    if(tail!=state.partition_tails.end())options.expected_event_id=tail->second;
    options.expect_empty = options.expected_event_id.empty();
    return options;
}
void Report(HWND hwnd, State& state, const cred::GrantWriteResult& result) {
    if (result.ok && result.applied) {
        state.selected_grant_id=result.id;
        state.changed = true;Reload(hwnd, state);
        SendMessageW(GetAncestor(hwnd,GA_ROOTOWNER),kWorkspacePermissionChanged,0,reinterpret_cast<LPARAM>(&state.folder));
        SendMessageW(GetAncestor(hwnd,GA_ROOTOWNER),kWorkspacePermissionChanged,0,reinterpret_cast<LPARAM>(&state.grants_directory));
        for (size_t i=0;i<state.store.grants.size();++i) if (state.store.grants[i].issue.id == result.id) {
            const auto& grant=state.store.grants[i];const auto now=static_cast<int64_t>(std::time(nullptr));
            SendDlgItemMessageW(hwnd,GrantFilter,CB_SETCURSEL,grant.has_revoke||grant.issue.expires_epoch<=now?1:grant.issue.not_before_epoch>now?2:0,0);
            state.selected_grant_id=result.id;RenderGrants(hwnd,state);Buttons(hwnd,state);
            break;
        }
    }
    std::wstring message=result.ok?cred::ui::locale::Get(L"ui.saved_to_grant_history_grant_id")+W(result.id)
        :cred::ui::locale::Get(L"ui.save_failed")+W(result.code)+cred::ui::locale::Get(L"ui.refresh_and_retry_the_original_grant_was_not_overwritten");
    if(result.ok)for(const auto& grant:state.store.grants)if(grant.issue.id==result.id) {
        const auto* plan=RenewalPlan(state,grant);
        message+=L"\n"+Scope(grant.issue,plan?BindingId(*plan):"不适用 / 当前绑定已不匹配")+
            cred::ui::locale::Get(L"ui.expires_local")+W(cred::format_timestamp_local(grant.issue.expires_at));
        if(plan)message+=cred::ui::locale::Get(L"ui.binding_limit")+W(cred::format_timestamp_local(plan->expires_at));
        message+=L"\n"+DescribeRoute(grant.issue,state.route);
    }
    SetNote(hwnd,message);
}
bool RandomId(std::string& id) {
    std::string error;
    return cred::broker_random_hex(16, id, error);
}
void ChooseScope(HWND hwnd, State& state) {
    const int index = Selection(hwnd, Candidates);
    if (index < 0 || static_cast<size_t>(index) >= state.candidates.size()) {
        SetText(GetDlgItem(hwnd, Note), cred::ui::locale::Get(L"ui.select_a_planned_permission_before_choosing_allowed_actions"));
        return;
    }
    const auto& candidate = state.candidates[index];
    cred::GrantEvent selected = (state.scope_selected &&
        state.scope_key == state.candidate_key) ? state.scoped_event : candidate;
    if (!EditGrantScope(hwnd, candidate, selected,state.route)) return;
    state.scoped_event = std::move(selected);
    state.scope_key = cred::wide_to_utf8(CandidateLabel(candidate));
    state.scope_selected = true;
    CandidateSummary(hwnd, state);
    Buttons(hwnd, state);
}
// 先选候选/期限/缩限并展示确认，再重新规划核对，最后 writer 做独立 CAS；确认不能取代重验。
void IssueGrant(HWND hwnd, State& state, bool renewal) {
    if (!state.writable) return;
    const auto* previous = renewal ? Selected(hwnd, state) : nullptr;
    const int index = Selection(hwnd, Candidates);
    const auto* plan = renewal ? (previous ? RenewalPlan(state, *previous) : nullptr)
        : (index >= 0 && static_cast<size_t>(index) < state.candidates.size() ? &state.candidates[index] : nullptr);
    if (!plan) return;
    const int64_t now = static_cast<int64_t>(std::time(nullptr));
    int64_t expiry=0;bool permanent=false;
    if(!permission_duration::Expiry(hwnd,Duration,CustomDuration,now,plan->expires_epoch,expiry,permanent)) {
        SetText(GetDlgItem(hwnd,Note),cred::ui::locale::Get(L"ui.invalid_validity_custom_hours_days_must_be_a_positive_integer_and_the_bi"));return;
    }
    if (expiry <= now || (previous && expiry <= previous->issue.expires_epoch)) {
        SetText(GetDlgItem(hwnd, Note), cred::ui::locale::Get(L"ui.new_expiry_must_exceed_the_current_grant_s_expiry_and_stay_within_the_ac"));
        return;
    }
    cred::GrantEvent event = previous ? previous->issue : *plan;
    // Renewal preserves restrictions. A new grant uses the scope selected in
    // the main window; the scope dialog is only opened from 选择允许动作… .
    if (!previous) {
        const auto key = cred::wide_to_utf8(CandidateLabel(*plan));
        if (state.scope_selected && state.scope_key == key) event = state.scoped_event;
    }
    if (!previous && AlreadyGranted(state,event)) {
        SetText(GetDlgItem(hwnd, Note), cred::ui::locale::Get(L"ui.an_active_permission_with_the_same_scope_already_exists_select_it_to_ren"));
        return;
    }
    if(cred::check_route_scope(event,state.route).state==cred::RouteState::Missing) {
        SetNote(hwnd,DescribeRoute(event,state.route)+locale::Text(L"ui.not_issued_adjust_scope_or_review_route_requirements"));return;
    }
    std::string random;
    if (!RandomId(random)) { SetText(GetDlgItem(hwnd, Note), cred::ui::locale::Get(L"ui.id_generation_failed_no_write")); return; }
    event.id = "grant-ui-" + random; event.event_id = "ev-ui-" + random;
    event.issued_at = event.not_before = permission_duration::FormatUtc(now); event.expires_at = permission_duration::FormatUtc(expiry);
    if(previous&&previous->issue.not_before_epoch>now)event.not_before=previous->issue.not_before;
    event.issued_by_type = "human";
    event.issued_by_id = cred::wide_to_utf8(ReadText(GetDlgItem(hwnd, Issuer)));
    event.reason = "ai-binding "+BindingId(*plan)+"; "+
        (previous ? "gui renewal of " + previous->issue.id : "gui binding permission");
    if(permanent)event.reason+="; permanent requested; capped by binding";
    const auto write_options = WriteOptions(state,event.execution_node_id);
    const auto prompt = IssuanceSummary(event)+L"\n"+DescribeRoute(event,state.route)+locale::Text(L"ui.continuing_acknowledges_this_route_check_status")+L"grant_id="+W(event.id)+
        cred::ui::locale::Get(L"ui.binding_expiry_limit_f98d79c9")+W(cred::format_timestamp_local(plan->expires_at))+
        (renewal ? cred::ui::locale::Get(L"ui.create_a_new_grant_with_the_same_permissions_the_original_keeps_its_expi") : cred::ui::locale::Get(L"ui.issue_this_permission"));
    if (MessageBoxW(hwnd, prompt.c_str(), renewal ? cred::ui::locale::Get(L"ui.confirm_renewal") : cred::ui::locale::Get(L"ui.confirm_issue"),
                    cred::ui::controls::ConfirmWarning) != IDOK) return;
    if(permanent&&!permission_duration::ConfirmPermanent(hwnd))return;
    // Recheck the binding after human review. The grants tail CAS independently
    // protects against another grant writer while the confirmation was open.
    cred::AiPlanOptions options;
    options.folder = state.folder; options.authority_id = event.authority_id;
    options.authority_epoch = event.authority_epoch; options.issued_by_id = event.issued_by_id;
    const auto result=cred::issue_reviewed_permission(event,write_options,true,[&]{
        return cred::revalidate_ai_permission(event,expiry,cred::plan_ai_grants(options));
    });
    if(result.code=="permission_changed"){
        SetText(GetDlgItem(hwnd, Note), cred::ui::locale::Get(L"ui.binding_or_resource_changed_not_issued_refresh_and_check_again"));return;
    }
    Report(hwnd,state,result);
}
// 人类表单不复用 AI 绑定假设；提交回调重新加载资料并校验当前人/设备/凭证修订。
void HumanGrant(HWND hwnd, State& state) {
    if (!state.writable) return;
    int epoch = 0;
    if(!ReadEpoch(hwnd,epoch))return;
    cred::GrantEvent event;
    CreateHumanGrantWithSubmit(hwnd,state.load,cred::wide_to_utf8(ReadText(GetDlgItem(hwnd,Authority))),epoch,
        cred::wide_to_utf8(ReadText(GetDlgItem(hwnd,Issuer))),event,[&](cred::GrantEvent& event)->std::string{
    if(!state.partition.empty()&&cred::grant_partition(state.grants_directory,event.execution_node_id).filename().u8string()!=state.partition)return std::string("execution_device_mismatch");
    std::string random; if (!RandomId(random)) return std::string("random_failed");
    event.id="grant-human-ui-"+random;event.event_id="ev-human-ui-"+random;
    const auto options=WriteOptions(state,event.execution_node_id);
    const auto prompt=IssuanceSummary(event)+locale::Text(L"ui.ai_route_check_not_applicable_to_a_human_subject")+
        L"\ngrant_id="+W(event.id)+cred::ui::locale::Get(L"ui.issue");
    if (MessageBoxW(hwnd,prompt.c_str(),cred::ui::locale::Get(L"ui.confirm_human_permission"),cred::ui::controls::ConfirmWarning)!=IDOK) return std::string("confirmation_cancelled");
    const auto submitted=cred::issue_human_permission(event,options,true,state.store,{
        [&]{return cred::load_folder(state.folder);},[]{return static_cast<int64_t>(std::time(nullptr));}});
    if(!submitted.validation_code.empty()){
        SetText(GetDlgItem(hwnd,Note),cred::ui::locale::Get(L"ui.catalog_changed_or_authorization_is_invalid")+W(submitted.validation_code)+cred::ui::locale::Get(L"ui.please_refresh"));
        return std::string("validation_failed: ")+submitted.validation_code;
    }
    if(!submitted.duplicate_id.empty()){
        SetText(GetDlgItem(hwnd,Note),cred::ui::locale::Get(L"ui.an_equivalent_active_human_grant_already_exists")+W(submitted.duplicate_id)+
            cred::ui::locale::Get(L"ui.select_and_revoke_the_old_grant_first_or_avoid_issuing_a_duplicate"));
        return std::string("duplicate_grant");
    }
    const auto& result=submitted.write;Report(hwnd,state,result);
    return result.applied?std::string():std::string("grant_save_failed: ")+result.code;
    });
}
void NewAuthorization(HWND hwnd,State& state) {
    if(!state.writable)return;
    const auto subject=ChooseIssuanceSubject(hwnd);
    if(subject==IssuanceSubject::None)return;
    // No draft crosses subject types. Human form state is local to its modal;
    // AI candidate/scope must be explicitly chosen again after navigation.
    state.scoped_event={};state.scope_selected=false;state.scope_key.clear();
    state.candidate_key.clear();state.preferred.clear();state.route={};
    SendDlgItemMessageW(hwnd,Candidates,CB_SETCURSEL,-1,0);
    SendDlgItemMessageW(hwnd,Bindings,CB_SETCURSEL,-1,0);Buttons(hwnd,state);
    if(subject==IssuanceSubject::Human) {
        SetNote(hwnd,locale::Text(L"ui.grant_access_to_human_the_ai_draft_was_cleared_review_the_human_subject_"));
        HumanGrant(hwnd,state);
    }
    else {
        SetNote(hwnd,locale::Text(L"ui.grant_access_to_ai_explicitly_choose_a_binding_candidate_then_check_acti"));
        SetFocus(GetDlgItem(hwnd,Bindings));
    }
}
// 缩限不是原地改 grant：确认后原子写入旧撤销+新签发，有限模型不能借清空升级为不限。
void NarrowModels(HWND hwnd, State& state) {
    const auto* selected=Selected(hwnd,state);
    if(!state.writable||!selected||selected->has_revoke)return;
    const auto grant=*selected;
    auto ceiling=grant.issue.constraints.models;
    if(grant.issue.subject_type=="ai") {
        const cred::GrantEvent* plan=nullptr;
        for(const auto& candidate:state.candidates) {
            auto old_scope=grant.issue,new_scope=candidate;
            old_scope.constraints.models.clear();new_scope.constraints.models.clear();
            if(cred::permission_within(old_scope,new_scope)) {plan=&candidate;break;}
        }
        if(!plan) {SetText(GetDlgItem(hwnd,Note),cred::ui::locale::Get(L"ui.the_current_binding_no_longer_allows_this_grant_revoke_it_and_plan_again"));return;}
        if(ceiling.empty())ceiling=plan->constraints.models;
        else if(!plan->constraints.models.empty()) {
            ceiling.erase(std::remove_if(ceiling.begin(),ceiling.end(),[&](const auto& model){
                return std::find(plan->constraints.models.begin(),plan->constraints.models.end(),model)==plan->constraints.models.end();
            }),ceiling.end());
            if(ceiling.empty()) {SetText(GetDlgItem(hwnd,Note),cred::ui::locale::Get(L"ui.the_grant_and_binding_have_no_models_in_common_revoke_the_old_grant"));return;}
        }
    }
    auto models=grant.issue.constraints.models;
    if(!EditGrantModels(hwnd,ceiling,models))return;
    if(models.empty()||models==grant.issue.constraints.models) {SetText(GetDlgItem(hwnd,Note),cred::ui::locale::Get(L"ui.models_were_not_narrowed_no_write"));return;}
    const auto options=WriteOptions(state,grant.issue.execution_node_id);
    if(MessageBoxW(hwnd,(cred::ui::locale::Get(L"ui.narrow_to")+dialog::JoinValues(models)+cred::ui::locale::Get(L"ui.revoke_the_selected_grant_and_create_a_narrower_one_with_the_same_expiry")).c_str(),
        cred::ui::locale::Get(L"ui.narrow_models_ba61c232"),cred::ui::controls::ConfirmWarning)!=IDOK)return;
    // Re-evaluate the current binding ceiling after the human review.
    if(grant.issue.subject_type=="ai") {
        cred::AiPlanOptions plan;plan.folder=state.folder;plan.authority_id=grant.issue.authority_id;
        plan.authority_epoch=grant.issue.authority_epoch;plan.issued_by_id=grant.issue.issued_by_id;
        auto proposed=grant.issue;proposed.constraints.models=models;
        const bool allowed=cred::revalidate_ai_permission(proposed,grant.issue.expires_epoch,cred::plan_ai_grants(plan));
        if(!allowed) {SetText(GetDlgItem(hwnd,Note),cred::ui::locale::Get(L"ui.binding_scope_or_expiry_changed_no_write_refresh"));return;}
    }
    std::string random;if(!RandomId(random))return;
    cred::GrantRevokeSpec revoke;revoke.event_id="ev-model-revoke-"+random;
    revoke.revoked_by_id=cred::wide_to_utf8(ReadText(GetDlgItem(hwnd,Issuer)));revoke.reason="gui model narrowing";
    Report(hwnd,state,cred::narrow_grant_models(options,grant.issue.id,models,"grant-model-"+random,"ev-model-"+random,revoke));
}
// 撤销针对明确选中授权和当前分区尾；失败保留状态并报告，不在 UI 里直接删历史行。
void RevokeGrant(HWND hwnd, State& state) {
    const auto* grant = Selected(hwnd, state);
    if (!state.writable || !grant || grant->has_revoke) return;
    const auto prompt = W(grant->issue.subject_id + " → " + grant->issue.resource_id) +
        cred::ui::locale::Get(L"ui.revoke_this_grant_this_action_cannot_be_undone");
    if (MessageBoxW(hwnd, prompt.c_str(), cred::ui::locale::Get(L"ui.revoke"), cred::ui::controls::ConfirmWarning) != IDOK) return;
    cred::GrantRevokeSpec spec;
    std::string random;
    if (!RandomId(random)) return;
    spec.event_id = "ev-revoke-ui-" + random;
    spec.revoked_by_type = "human";
    spec.revoked_by_id = cred::wide_to_utf8(ReadText(GetDlgItem(hwnd, Issuer)));
    spec.reason = "gui explicit revoke";
    Report(hwnd, state, cred::revoke_grant(WriteOptions(state,grant->issue.execution_node_id), grant->issue.id, spec));
}
void HttpBinding(HWND hwnd, State& state) {
    const int index = Selection(hwnd, Bindings);
    if (!state.writable || index < 0 || static_cast<size_t>(index) >= state.bindings.size()) return;
    const auto current = state.bindings[index];
    std::string credential;
    ShowAiHttpAccessDialog(hwnd,state.load,current.obj,credential,[&](const std::string& selected)->std::string{
        std::string limits_error;
        const auto updated=cred::AddAiHttpPermission(current.obj,selected,&limits_error);
        if(!limits_error.empty())return limits_error;
        const auto* file=cred::find_entity_file(state.load,"ai-binding",cred::field_raw(current.obj,"id"));
        if(file&&file->contract.file==current.file){
            std::string error;
            if(!cred::append_update(state.folder,file->contract,current,updated,error))return std::string("binding_save_failed: ")+error;
            state.changed=true;Reload(hwnd,state);
            SendMessageW(GetAncestor(hwnd,GA_ROOTOWNER),kWorkspacePermissionChanged,0,reinterpret_cast<LPARAM>(&state.folder));
            SetText(GetDlgItem(hwnd,Note),locale::Get(L"ui.http_resource_linked_select_the_planned_permission_and_confirm_issuing_a"));return {};
        }return std::string("binding_contract_missing");
    });
}
void Layout(HWND hwnd) {
    RECT rect{},viewport{};theme::ClientRect(hwnd,&rect);GetClientRect(hwnd,&viewport);
    const int w=theme::Logical(rect.right),h=std::max(1180,theme::Logical(viewport.bottom)),m=16;
    auto* state=reinterpret_cast<State*>(GetWindowLongPtrW(hwnd,GWLP_USERDATA));if(!state)return;
    const int offset=0;
    theme::Move(GetDlgItem(hwnd,Summary),m,16+offset,w-2*m-490,52);theme::Move(GetDlgItem(hwnd,GrantFilter),w-490,16+offset,240,220);theme::Move(GetDlgItem(hwnd,Help),w-238,16+offset,222,52);
    ShowWindow(GetDlgItem(hwnd,Concepts),state->show_concepts?SW_SHOW:SW_HIDE);theme::Move(GetDlgItem(hwnd,Concepts),m,80+offset,w-2*m,240);
    const int list_top=(state->show_concepts?332:80)+offset,form=h-396;
    theme::Move(GetDlgItem(hwnd,List),m,list_top,w-2*m,std::max(100,form-172-list_top));theme::Move(GetDlgItem(hwnd,Note),m,form-160,w-2*m,148);
    const int label=200;for(int i=0;i<5;++i){const int y=form+i*64;theme::Move(GetDlgItem(hwnd,13100+i),m,y,label-12,52);if(i<2)theme::Move(GetDlgItem(hwnd,i==0?Bindings:Candidates),m+label,y,w-2*m-label-220,220);}
    theme::Move(GetDlgItem(hwnd,Http),w-m-208,form,208,52);
    theme::Move(GetDlgItem(hwnd,Duration),m+label,form+128,210,400);theme::Move(GetDlgItem(hwnd,CustomDuration),m+label+218,form+128,62,44);
    theme::Move(GetDlgItem(hwnd,Authority),m+label,form+192,180,44);theme::Move(GetDlgItem(hwnd,Epoch),m+label+188,form+192,60,44);
    theme::Move(GetDlgItem(hwnd,Issuer),m+label,form+256,250,44);theme::Move(GetDlgItem(hwnd,RouteButton),w-m-390,form+192,390,52);
    theme::Move(GetDlgItem(hwnd,Requests),w-m-190,form+256,190,52);theme::Move(GetDlgItem(hwnd,NewGrant),w-m-390,form+256,190,52);
    const int actions=controls::LayoutButtons(hwnd,{ScopeButton,Models,Human,Presentation},m,form+320,w-2*m,4);
    SetModalContentHeight(hwnd,controls::LayoutButtons(hwnd,{Issue,Renew,Revoke,Audit,Refresh,Close},m,actions,w-2*m,6)+16);
}
std::vector<ContractActionBinding> PermissionActions(HWND hwnd,State& state){
    return {
        {"permission.issue",Issue,[&state,hwnd]{IssueGrant(hwnd,state,false);}},
        {"permission.renew",Renew,[&state,hwnd]{IssueGrant(hwnd,state,true);}},
        {"permission.revoke",Revoke,[&state,hwnd]{RevokeGrant(hwnd,state);}},
        {"permission.refresh",Refresh,[&state,hwnd]{Reload(hwnd,state);}},
        {"permission.new",NewGrant,[&state,hwnd]{NewAuthorization(hwnd,state);}},
        {"permission.models",Models,[&state,hwnd]{NarrowModels(hwnd,state);}},
        {"permission.scope",ScopeButton,[&state,hwnd]{ChooseScope(hwnd,state);}},
        {"permission.human",Human,[&state,hwnd]{HumanGrant(hwnd,state);}},
        {"permission.http",Http,[&state,hwnd]{HttpBinding(hwnd,state);}},
        {"permission.audit",Audit,[&state,hwnd]{
            const auto* grant=Selected(hwnd,state);
            if(grant){
                // 仅投影已知事件元数据，保留原先不展示 note/reason 或原始 JSON 的边界。
                auto text=cred::ui::locale::Get(L"ui.issue_event")+W(grant->issue.event_id)+cred::ui::locale::Get(L"ui.issued_by")+W(grant->issue.issued_by_id)+
                    cred::ui::locale::Get(L"ui.issued_at")+W(cred::format_timestamp_local(grant->issue.issued_at))+cred::ui::locale::Get(L"ui.grant")+W(grant->issue.id);
                if(grant->has_revoke)text+=cred::ui::locale::Get(L"ui.revocation_event")+W(grant->revoke.event_id)+
                    cred::ui::locale::Get(L"ui.revoked_by")+W(grant->revoke.revoked_by_id)+cred::ui::locale::Get(L"ui.revoked_at")+W(cred::format_timestamp_local(grant->revoke.revoked_at));
                MessageBoxW(hwnd,text.c_str(),cred::ui::locale::Get(L"ui.grant_audit"),MB_OK|MB_ICONINFORMATION);
            }
        }}
    };
}
LRESULT CALLBACK Proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    cred::ui::theme::DpiScope dpi(hwnd,msg);
    auto* state = reinterpret_cast<State*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    switch (msg) {
    case WM_CREATE: {
        state = static_cast<State*>(reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(state));
        controls::Label(hwnd, Summary);
        controls::Create(hwnd,WC_COMBOBOXW,L"",GrantFilter,WS_VISIBLE|WS_TABSTOP|CBS_DROPDOWNLIST);
        controls::SetChoices(GetDlgItem(hwnd,GrantFilter),{locale::Text(L"ui.active_grants"),locale::Text(L"ui.history_revoked_expired"),locale::Text(L"ui.pending_c946b8ca"),locale::Text(L"ui.all_grants")},0);
        controls::Button(hwnd,Help,state->show_concepts?locale::Text(L"ui.collapse_concepts_this_page").c_str():cred::ui::locale::Get(L"ui.permission_concepts_f1"));
        controls::Create(hwnd,L"EDIT",PermissionConcepts(),Concepts,
            WS_VISIBLE|WS_TABSTOP|WS_VSCROLL|ES_MULTILINE|ES_READONLY);
        controls::Create(hwnd,L"EDIT",L"",Note,WS_VISIBLE|WS_TABSTOP|WS_VSCROLL|ES_MULTILINE|ES_READONLY);
        const wchar_t* labels[] = {cred::ui::locale::Get(L"ui.http_binding"), cred::ui::locale::Get(L"ui.planned_permission_3141e577"), cred::ui::locale::Get(L"ui.duration"), cred::ui::locale::Get(L"ui.authority_version"), cred::ui::locale::Get(L"ui.issuer")};
        for (int i=0;i<5;++i) controls::Label(hwnd, 13100+i, labels[i]);
        const auto list = controls::RecordList(hwnd,List,WS_BORDER,LVS_EX_LABELTIP|LVS_EX_INFOTIP);
        ContractViewColumns(list,BuiltinWorkspaceContract("permissions_management"));
        for (int id : {Bindings, Candidates, Duration}) controls::Create(hwnd, WC_COMBOBOXW, L"", id,
            WS_VISIBLE | WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWNLIST);
        SendDlgItemMessageW(hwnd,Candidates,CB_SETDROPPEDWIDTH,theme::Px(900),0);
        permission_duration::Populate(hwnd,Duration);
        controls::Create(hwnd,L"EDIT",L"24",CustomDuration,WS_VISIBLE|WS_TABSTOP|WS_BORDER|ES_NUMBER);
        permission_duration::Update(hwnd,Duration,CustomDuration);
        for(const auto& entry:std::vector<std::pair<int,nlohmann::json>>{{Authority,"taishi"},{Epoch,1},{Issuer,"idn-player"}}){
            const auto field=IssuanceField(entry.first);
            CreateContractField(hwnd,field,{field.key,entry.first,entry.first+200},entry.first==Epoch?ES_NUMBER:0);
            ShowWindow(GetDlgItem(hwnd,entry.first+200),SW_HIDE);
            SetContractFieldValue(GetDlgItem(hwnd,entry.first),field,{{field.key,entry.second}});
        }
        CreateContractActions(hwnd,BuiltinWorkspaceContract("permissions_management"),PermissionActions(hwnd,*state));
        theme::DangerButton(GetDlgItem(hwnd,Revoke));
        controls::Button(hwnd, Close, cred::ui::locale::Get(L"ui.close"));
        controls::Button(hwnd,Requests,cred::ui::locale::Get(L"ui.request_audit_be8888c7"));
        controls::Button(hwnd,RouteButton,locale::Text(L"ui.route_requirements_metadata_only"));
        controls::Button(hwnd,Presentation,L"编辑补充资料… / Edit supplemental notes…");
        state->tips.Add(hwnd,GetDlgItem(hwnd,Candidates),cred::ui::locale::Get(L"ui.resource_identifies_the_object_action_defines_what_is_allowed_operation_"));
        state->tips.Add(hwnd,GetDlgItem(hwnd,Bindings),cred::ui::locale::Get(L"ui.selecting_a_binding_selects_its_matching_planned_permission_both_must_ag"));
        state->tips.Add(hwnd,GetDlgItem(hwnd,Models),cred::ui::locale::Get(L"ui.models_are_a_call_time_allow_list_narrowing_must_stay_within_the_current"));
        state->tips.Add(hwnd,GetDlgItem(hwnd,ScopeButton),cred::ui::locale::Get(L"ui.after_selecting_a_candidate_choose_actions_operations_and_models_within_"));
        state->tips.Add(hwnd,GetDlgItem(hwnd,Human),cred::ui::locale::Get(L"ui.human_issuance_creates_a_human_subject_grant_for_codex_select_an_ai_cand"));
        state->tips.Add(hwnd,GetDlgItem(hwnd,Revoke),cred::ui::locale::Get(L"ui.select_a_grant_in_the_list_before_revoking_it_the_human_issuance_editor_"));
        state->tips.Add(hwnd,GetDlgItem(hwnd,Help),cred::ui::locale::Get(L"ui.toggle_permission_concepts_help"));
        Layout(hwnd); Reload(hwnd, *state);SetTimer(hwnd, 1, 60000, nullptr);
        return 0;
    }
    case WM_SIZE: Layout(hwnd); return 0;
    case WM_TIMER:
        if (state&&!theme::DpiUpdating(hwnd)&&IsWindowEnabled(hwnd)) {
            // Preserve a visible selection and the CAS snapshot. If expiry
            // moves it out of this group, keep the summary with the new row.
            const auto* previous=Selected(hwnd,*state);
            const auto previous_id=previous?previous->issue.id:std::string{};
            RenderGrants(hwnd,*state);Buttons(hwnd,*state);
            const auto* selected=Selected(hwnd,*state);
            if(selected&&selected->issue.id!=previous_id)SelectedSummary(hwnd,*state);
            else if(previous&&!selected)SetNote(hwnd,locale::Text(L"ui.the_selected_grant_has_left_this_group_check_history_or_all_grants"));
        }
        return 0;
    case WM_HELP:
        state->show_concepts=true;SetText(GetDlgItem(hwnd,Help),locale::Text(L"ui.collapse_concepts_this_page").c_str());SendMessageW(hwnd,WM_SIZE,0,0);
        SetFocus(GetDlgItem(hwnd,Concepts));return TRUE;
    case WM_NOTIFY:
        if(state&&!state->rendering) {
            const auto* header=reinterpret_cast<NMHDR*>(lp);
            if(header->idFrom==List&&header->code==LVN_GETINFOTIPW) {
                auto* tip=reinterpret_cast<NMLVGETINFOTIPW*>(lp);
                if(tip->iItem>=0&&static_cast<size_t>(tip->iItem)<state->visible_grants.size()) {
                    const auto text=DescribePermission(state->store.grants[state->visible_grants[tip->iItem]].issue);
                    if(tip->pszText&&tip->cchTextMax>0)wcsncpy_s(tip->pszText,tip->cchTextMax,text.c_str(),_TRUNCATE);
                }
            }
            if(header->idFrom==List&&header->code==LVN_ITEMCHANGED) {
                const auto* change=reinterpret_cast<NMLISTVIEW*>(lp);
                if((change->uChanged&LVIF_STATE)&&(change->uNewState&LVIS_SELECTED)&&!(change->uOldState&LVIS_SELECTED))SelectedSummary(hwnd,*state);
            }
            if(header->idFrom==List&&(header->code==NM_CLICK||header->code==NM_SETFOCUS))SelectedSummary(hwnd,*state);
            Buttons(hwnd,*state);
        }
        return 0;
    case WM_COMMAND:
        if (!state) break;
        if ((LOWORD(wp) == Authority || LOWORD(wp) == Epoch || LOWORD(wp) == Issuer) && HIWORD(wp) == EN_CHANGE) {
            // These controls are fully available only after WM_CREATE.
            if (GetDlgItem(hwnd, Close)) Replan(hwnd, *state);
            return 0;
        }
        if(DispatchContractAction(BuiltinWorkspaceContract("permissions_management"),PermissionActions(hwnd,*state),LOWORD(wp)==IDOK?Audit:LOWORD(wp)))return 0;
        switch (LOWORD(wp)) {
        case Presentation:
            if(const auto grant=Selected(hwnd,*state))if(EditPermissionPresentation(hwnd,state->grants_directory,grant->issue.id)){
                state->changed=true;
                SendMessageW(GetAncestor(hwnd,GA_ROOTOWNER),kWorkspacePermissionChanged,0,reinterpret_cast<LPARAM>(&state->grants_directory));
                SetNote(hwnd,L"补充展示资料已保存；授权事件未改变。 / Presentation saved; grant events unchanged.");
            }return 0;
        case GrantFilter:
            if(HIWORD(wp)==CBN_SELCHANGE) {
                RenderGrants(hwnd,*state);Buttons(hwnd,*state);
                if(Selected(hwnd,*state))SelectedSummary(hwnd,*state);
                else SetNote(hwnd,locale::Text(L"ui.no_grants_in_this_group_filtering_does_not_read_files_or_change_permissi"));
            }return 0;
        case RouteButton:
            if(EditRouteRequirement(hwnd,state->route))CandidateSummary(hwnd,*state);
            return 0;
        case Help:
            state->show_concepts=!state->show_concepts;
            if(!state->show_concepts&&GetFocus()==GetDlgItem(hwnd,Concepts))SetFocus(GetDlgItem(hwnd,Help));
            SetText(GetDlgItem(hwnd,Help),state->show_concepts?locale::Text(L"ui.collapse_concepts_this_page").c_str():cred::ui::locale::Get(L"ui.permission_concepts_f1"));SendMessageW(hwnd,WM_SIZE,0,0);return 0;
        case Candidates:
            if(HIWORD(wp)==CBN_SELCHANGE) {
                state->scope_selected=false; state->scope_key.clear();
                const int index=Selection(hwnd,Candidates);
                if(index>=0&&static_cast<size_t>(index)<state->candidates.size()) {
                    const auto& candidate=state->candidates[index];
                    state->candidate_key=cred::wide_to_utf8(CandidateLabel(candidate));
                    state->preferred=BindingId(candidate);
                    const int binding=BindingIndexForId(*state,state->preferred);
                    if(binding>=0)SendDlgItemMessageW(hwnd,Bindings,CB_SETCURSEL,binding,0);
                }
                CandidateSummary(hwnd,*state);
            }
            Buttons(hwnd,*state);return 0;
        case Bindings:
            if(HIWORD(wp)==CBN_SELCHANGE) {
                state->scope_selected=false; state->scope_key.clear();
                const int index=Selection(hwnd,Bindings);
                if(index>=0&&static_cast<size_t>(index)<state->bindings.size()) {
                    state->preferred=cred::field_raw(state->bindings[index].obj,"id");
                    SelectCandidateForBinding(hwnd,*state);
                    CandidateSummary(hwnd,*state);
                }
            }
            Buttons(hwnd,*state);return 0;
        case Duration:permission_duration::Update(hwnd,Duration,CustomDuration);return 0;
        case Requests:ShowRequestAuditDialog(hwnd);return 0;
        case Close: case IDCANCEL:DestroyWindow(hwnd);return 0;
        }
        break;
    case WM_CLOSE:DestroyWindow(hwnd);return 0;
    case WM_NCDESTROY:KillTimer(hwnd,1);SetWindowLongPtrW(hwnd,GWLP_USERDATA,0);break;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}
}
std::filesystem::path PermissionDialogFolder(HWND dialog){auto* state=reinterpret_cast<State*>(GetWindowLongPtrW(dialog,GWLP_USERDATA));return state?state->folder:std::filesystem::path{};}
// 栈上 State 在同步模态内存活；返回 changed 描述实际变更，不等于所有显示授权可执行。
bool ShowPermissionDialog(HWND owner, const std::filesystem::path& folder, const std::string& binding_id,const std::string& grant_id,const std::string& partition) {
    if (folder.empty()) {
        MessageBoxW(owner, cred::ui::locale::Get(L"ui.open_a_credential_folder_first"), cred::ui::locale::Get(L"ui.permissions"), MB_OK | MB_ICONINFORMATION);
        return false;
    }
    State state; state.folder = folder; state.preferred = binding_id;
    state.selected_grant_id=grant_id;state.partition=partition;
    if(const auto session=reinterpret_cast<WorkspaceSession*>(GetPropW(GetAncestor(owner,GA_ROOTOWNER),L"CredWorkspaceSession"))){
        state.grants_directory=session->folders[4].empty()?session->options.permissions_directory:session->folders[4];
        state.show_concepts=session->preferences.value.show_concepts;
    }
    RECT rect{}; GetWindowRect(owner, &rect);
    RunModal(owner, kClass, Proc, cred::ui::locale::Get(L"ui.permissions"), &state, cred::ui::ModalOptions{{theme::Px(1060), theme::Px(760), rect.left + 30, rect.top + 30}, true, 0, 1180, cred::ui::ModalDraftOwner::Host, 0, IDCANCEL});
    return state.changed;
}
}
