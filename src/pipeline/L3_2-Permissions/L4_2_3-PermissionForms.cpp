// 把选择项与文本转换为人类 grant 草案，或在候选模型上限内编辑子集。
// 列表来自借用目录快照，不等于提交时仍有效；真正提交由父级回调重新验证。
#include "pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.h"
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L3_2-Permissions/L4_2_3-PermissionForms.h"
#include "pipeline/L3_2-Permissions/L4_2_3-PermissionDuration.h"
#include "pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h"
#include "pipeline/L2-Common/L2_3-UiDialogSupport.h"
#include "pipeline/L2-Common/L2_3-WorkspaceFields.h"
#include "pipeline/L3_2-Permissions/L4_2_2-HumanGrant.h"
#include "pipeline/L3_2-Permissions/L4_2_2-GrantWrite.h"
#include <ctime>

namespace cred::ui {
namespace {
using namespace dialog;
enum {Subject=13801,Node,Run,Type,Resource,Action,Operations,Models,Hours,Note,Save,Close,
      ModelChoices,AllModels,NoModels,CustomModel,AddModel,ModelStatus,CustomDuration,Help,Preview};
struct Choice {std::string id; int rev;};
ContractField FormField(int id) {
    static const char* keys[]={"subject_id","execution_node_id","run_id","resource_type","resource_id","action","operation_ids","models","duration"};
    ContractField field;field.key=id==CustomModel?"models":keys[id-Subject];field.access="editable";
    field.type=id==Operations||id==Models||id==CustomModel?"string_list":id==Run?"string":"enum";
    return field;
}
struct State {
    bool model_only=false, accepted=false;
    const cred::FolderLoad* load=nullptr;
    cred::GrantEvent event;
    std::vector<std::string> ceiling, models;
    std::vector<Choice> subjects,nodes,resources;
    std::vector<std::string> choices;
    bool syncing=false;
    PermissionTooltips tips;
    HumanGrantSubmit submit;
    WorkspaceContract form;
    std::vector<WorkspaceControlBinding> fields;
};
// 预览只解释当前输入，不写事件；选择或文本一变就重新呈现，避免确认旧范围。
void UpdatePreview(HWND hwnd,const State& state);
bool Tokens(HWND hwnd,int id,std::vector<std::string>& values) {
    const auto converted=ReadContractFieldValue(GetDlgItem(hwnd,id),FormField(id),nlohmann::json::object());
    values.clear();if(!converted.ok)return false;
    for(const auto& item:converted.value) {
        const auto token=item.get<std::string>();
        if(token.size()>160||token.find_first_of("*\r\n")!=std::string::npos||
            std::find(values.begin(),values.end(),token)!=values.end())return false;
        values.push_back(token);
    }return true;
}
void ModelStatusText(HWND hwnd,State& state) {
    std::vector<std::string> models;
    const bool valid=Tokens(hwnd,Models,models)&&cred::grant_models_subset(models,state.ceiling);
    SetText(GetDlgItem(hwnd,ModelStatus),!valid?cred::ui::locale::Get(L"ui.invalid_selection_a_finite_allowed_scope_requires_a_non_empty_subset"):
        models.empty()?cred::ui::locale::Get(L"ui.current_unrestricted_blank_allows_all_models"):cred::ui::locale::Get(L"ui.current_restricted")+dialog::JoinValues(models));
    InvalidateRect(GetDlgItem(hwnd,ModelChoices),nullptr,TRUE);
}
void ModelsFromText(HWND hwnd,State& state) {
    if(state.syncing)return;
    std::vector<std::string> models;if(!Tokens(hwnd,Models,models)) {ModelStatusText(hwnd,state);UpdatePreview(hwnd,state);return;}
    state.syncing=true;
    for(const auto& model:models)if(std::find(state.choices.begin(),state.choices.end(),model)==state.choices.end()&&
        (state.ceiling.empty()||std::find(state.ceiling.begin(),state.ceiling.end(),model)!=state.ceiling.end())) {
        controls::AddRow(GetDlgItem(hwnd,ModelChoices),static_cast<int>(state.choices.size()),{W(model)});state.choices.push_back(model);
    }
    for(size_t i=0;i<state.choices.size();++i)ListView_SetCheckState(GetDlgItem(hwnd,ModelChoices),static_cast<int>(i),
        std::find(models.begin(),models.end(),state.choices[i])!=models.end());
    state.syncing=false;ModelStatusText(hwnd,state);UpdatePreview(hwnd,state);
}
void ModelsFromChecks(HWND hwnd,State& state) {
    if(state.syncing)return;
    std::vector<std::string> models;
    for(size_t i=0;i<state.choices.size();++i)if(ListView_GetCheckState(GetDlgItem(hwnd,ModelChoices),static_cast<int>(i)))models.push_back(state.choices[i]);
    state.syncing=true;SetContractFieldValue(GetDlgItem(hwnd,Models),FormField(Models),{{"models",models}});state.syncing=false;ModelStatusText(hwnd,state);UpdatePreview(hwnd,state);
}
int Selected(HWND hwnd,int id) {return static_cast<int>(SendDlgItemMessageW(hwnd,id,CB_GETCURSEL,0,0));}
void UpdatePreview(HWND hwnd,const State& state) {
    if(state.model_only||state.syncing||!GetDlgItem(hwnd,Preview))return;
    const int subject=Selected(hwnd,Subject),node=Selected(hwnd,Node),resource=Selected(hwnd,Resource),action=Selected(hwnd,Action);
    if(subject<0||node<0||resource<0||static_cast<size_t>(subject)>=state.subjects.size()||
       static_cast<size_t>(node)>=state.nodes.size()||
       static_cast<size_t>(resource)>=state.resources.size()) {
        SetText(GetDlgItem(hwnd,Preview),cred::ui::locale::Get(L"ui.draft_summary_not_issued_select_a_human_subject_node_and_resource"));return;
    }
    cred::GrantEvent draft;
    draft.subject_id=state.subjects[subject].id;draft.execution_node_id=state.nodes[node].id;
    draft.run_id=cred::wide_to_utf8(ReadText(GetDlgItem(hwnd,Run)));
    draft.resource_type="credential";draft.resource_id=state.resources[resource].id;
    draft.actions={action==1?"use_credential":action==2?"proxy_exec":"read_metadata"};
    if(!Tokens(hwnd,Models,draft.constraints.models)||
       (action!=0&&(!Tokens(hwnd,Operations,draft.constraints.operation_ids)||draft.constraints.operation_ids.empty()))) {
        SetText(GetDlgItem(hwnd,Preview),cred::ui::locale::Get(L"ui.draft_not_issued_check_operation_ids_and_models_use_comma_separated_ids_"));return;
    }
    SetText(GetDlgItem(hwnd,Preview),cred::ui::locale::Get(L"ui.draft_not_issued_validation_and_confirmation_required")+
        DescribePermission(draft)+L" · node="+W(draft.execution_node_id)+
        L" · run="+(draft.run_id.empty()?cred::ui::locale::Get(L"ui.any"):W(draft.run_id)));
}
void Populate(HWND hwnd,int control,const cred::FolderLoad& load,const std::string& identity,
              std::vector<Choice>& choices,bool people=false) {
    choices.clear();SendDlgItemMessageW(hwnd,control,CB_RESETCONTENT,0,0);
    for(const auto& collection:load.files) if(collection.contract.identity==identity)
        for(const auto& row:collection.current_rows) {
            const auto kind=cred::field_raw(row.obj,"kind");
            if(row.deleted||cred::field_raw(row.obj,"state")!="active"||(people&&kind!="person"&&kind!="persona"))continue;
            const auto id=cred::field_raw(row.obj,"id");
            auto label=W(id);const auto name=cred::field_raw(row.obj,"name");if(!name.empty())label+=L" · "+W(name);
            SendDlgItemMessageW(hwnd,control,CB_ADDSTRING,0,reinterpret_cast<LPARAM>(label.c_str()));choices.push_back({id,row.rev});
        }
    if(!choices.empty())SendDlgItemMessageW(hwnd,control,CB_SETCURSEL,0,0);
}
void Resources(HWND hwnd,State& state) {
    Populate(hwnd,Resource,*state.load,"credential",state.resources);
}
// 先验证模型/身份/设备/资源与期限，后调用 submit；错误停留在窗口，不把半成品事件报告成功。
bool Accept(HWND hwnd,State& state) {
    if(!Tokens(hwnd,Models,state.models)) {SetText(GetDlgItem(hwnd,Note),cred::ui::locale::Get(L"ui.model_names_must_be_unique_and_comma_separated_wildcards_are_unsupported"));return false;}
    if(state.model_only) {
        if(!cred::grant_models_subset(state.models,state.ceiling)) {SetText(GetDlgItem(hwnd,Note),cred::ui::locale::Get(L"ui.models_must_be_a_subset_of_the_allowed_scope_a_finite_list_cannot_be_emp"));return false;}
    } else {
        const int subject=Selected(hwnd,Subject),node=Selected(hwnd,Node),resource=Selected(hwnd,Resource);
        if(subject<0||node<0||resource<0||static_cast<size_t>(subject)>=state.subjects.size()||
           static_cast<size_t>(node)>=state.nodes.size()||static_cast<size_t>(resource)>=state.resources.size()) {
            SetText(GetDlgItem(hwnd,Note),cred::ui::locale::Get(L"ui.select_an_active_human_identity_execution_node_and_resource"));return false;
        }
        auto& event=state.event;const int action=Selected(hwnd,Action);
        cred::set_human_permission_scope(event,state.subjects[subject].id,state.nodes[node].id,
            cred::wide_to_utf8(ReadText(GetDlgItem(hwnd,Run))),"credential",state.resources[resource].id,
            state.resources[resource].rev,action,state.models);
        if(action!=0&&!Tokens(hwnd,Operations,event.constraints.operation_ids)) {
            SetText(GetDlgItem(hwnd,Note),cred::ui::locale::Get(L"ui.invalid_operation_id_enter_a_concrete_operation_such_as_http_request"));return false;
        }
        const int64_t now=static_cast<int64_t>(std::time(nullptr));
        int64_t expiry=0;bool permanent=false;
        // Year 3000 is the CRT's supported timestamp ceiling. No schema change.
        constexpr int64_t maximum=32535215999LL;
        if(!permission_duration::Expiry(hwnd,Hours,CustomDuration,now,maximum,expiry,permanent)) {
            SetText(GetDlgItem(hwnd,Note),cred::ui::locale::Get(L"ui.invalid_validity_custom_hours_days_must_be_a_positive_integer"));return false;
        }
        event.issued_at=event.not_before=permission_duration::FormatUtc(now);event.expires_at=permission_duration::FormatUtc(expiry);
        event.op="issue";event.state="active";event.reason="gui human permission";
        if(permanent) {
            if(!permission_duration::ConfirmPermanent(hwnd,false))return false;
            event.reason+="; permanent requested; timestamp ceiling year 3000";
        }
        event.id="draft-human";event.event_id="draft-event";
        std::string code;
        if(!cred::validate_human_grant(*state.load,event,code)) {SetText(GetDlgItem(hwnd,Note),cred::ui::locale::Get(L"ui.check_form")+W(code));return false;}
    }
// 回调可能执行 writer；必须成功返回空错误才设置 accepted 并关窗，防止保存失败丢输入。
    if(state.submit){const auto error=state.submit(state.event);if(!error.empty()){SetText(GetDlgItem(hwnd,Note),W(error));return false;}}
    state.accepted=true;DestroyWindow(hwnd);return true;
}
void Layout(HWND hwnd,const State& state) {
    RECT rc{};theme::ClientRect(hwnd,&rc);const int width=theme::Logical(rc.right);
    int y=LayoutContractFields(hwnd,state.form,state.fields,16,16,width-32,56);
    if(!state.model_only) {
        RECT duration{};GetWindowRect(GetDlgItem(hwnd,Hours),&duration);MapWindowPoints(HWND_DESKTOP,hwnd,reinterpret_cast<POINT*>(&duration),2);
        const int x=theme::Logical(duration.left),top=theme::Logical(duration.top);
        theme::Move(GetDlgItem(hwnd,Hours),x,top,std::max(100,width-x-124),400);
        theme::Move(GetDlgItem(hwnd,CustomDuration),width-108,top,92,44);
    }
    theme::Move(GetDlgItem(hwnd,ModelChoices),16,y+4,width-32,138);
    y=controls::LayoutButtons(hwnd,{AllModels,NoModels,AddModel},16,y+150,width-32,3);
    theme::Move(GetDlgItem(hwnd,CustomModel),16,y,width-32,44);y+=52;
    const int status=std::max(46,static_cast<int>(theme::MeasureText(GetDlgItem(hwnd,ModelStatus),width-32).cy));
    theme::Move(GetDlgItem(hwnd,ModelStatus),16,y,width-32,status);y+=status+8;
    if(!state.model_only) {
        theme::Move(GetDlgItem(hwnd,Preview),16,y+4,width-32,58);y+=66;
    }
    const int note=std::max(92,static_cast<int>(theme::MeasureText(GetDlgItem(hwnd,Note),width-32).cy));
    theme::Move(GetDlgItem(hwnd,Note),16,y+8,width-32,note);
    SetModalContentHeight(hwnd,controls::LayoutButtons(hwnd,{Help,Save,Close},16,y+note+22,width-32,3)+4);
}
LRESULT CALLBACK Proc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp) {
    cred::ui::theme::DpiScope dpi(hwnd,msg);
    auto* state=reinterpret_cast<State*>(GetWindowLongPtrW(hwnd,GWLP_USERDATA));
    switch(msg) {
    case WM_CREATE:{
        state=static_cast<State*>(reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams);
        SetWindowLongPtrW(hwnd,GWLP_USERDATA,reinterpret_cast<LONG_PTR>(state));
        const wchar_t* labels[]={cred::ui::locale::Get(L"ui.human_subject"),cred::ui::locale::Get(L"ui.execution_node"),cred::ui::locale::Get(L"ui.run_optional"),cred::ui::locale::Get(L"ui.resource_type"),cred::ui::locale::Get(L"ui.resource"),cred::ui::locale::Get(L"ui.allowed_action"),cred::ui::locale::Get(L"ui.operation_ids_comma_separated"),cred::ui::locale::Get(L"ui.advanced_model_text_commas"),cred::ui::locale::Get(L"ui.validity")};
        for(int id=Subject;id<=Hours;++id) {
            if(state->model_only&&id!=Models)continue;
            const int i=id-Subject;auto field=FormField(id);field.label.chinese=cred::wide_to_utf8(labels[i]);
            state->form.fields.push_back(field);state->fields.push_back({field.key,id,13900+i});
            CreateContractField(hwnd,field,state->fields.back());
        }
        const auto choices=controls::Create(hwnd,WC_LISTVIEWW,L"",ModelChoices,WS_VISIBLE|WS_TABSTOP|WS_BORDER|LVS_REPORT|LVS_SINGLESEL);
        ListView_SetExtendedListViewStyle(choices,LVS_EX_CHECKBOXES|LVS_EX_FULLROWSELECT|LVS_EX_DOUBLEBUFFER);
        controls::AddColumn(choices,0,theme::Px(560),cred::ui::locale::Get(L"ui.allowed_models_check_models_to_issue"));
        state->choices=state->ceiling;
        for(size_t i=0;i<state->choices.size();++i)controls::AddRow(choices,static_cast<int>(i),{W(state->choices[i])});
        controls::Button(hwnd,AllModels,cred::ui::locale::Get(L"ui.select_all"));controls::Button(hwnd,NoModels,cred::ui::locale::Get(L"ui.select_none"));
        controls::Create(hwnd,L"EDIT",L"",CustomModel,WS_VISIBLE|WS_TABSTOP|WS_BORDER|ES_AUTOHSCROLL);
        controls::Button(hwnd,AddModel,cred::ui::locale::Get(L"ui.add_model"));controls::Label(hwnd,ModelStatus);
        if(state->model_only)SetContractFieldValue(GetDlgItem(hwnd,Models),FormField(Models),{{"models",state->models}});
        else {
            Populate(hwnd,Subject,*state->load,"identity",state->subjects,true);
            Populate(hwnd,Node,*state->load,"device",state->nodes);
            controls::SetChoices(GetDlgItem(hwnd,Type),{locale::Get(L"ui.credential")},0);
            controls::SetChoices(GetDlgItem(hwnd,Action),{locale::Get(L"ui.read_metadata"),locale::Get(L"ui.use_credential"),locale::Get(L"ui.execute_through_proxy")},0);
            Resources(hwnd,*state);SetText(GetDlgItem(hwnd,Operations),L"http.request");
            permission_duration::Populate(hwnd,Hours,false);
            controls::Create(hwnd,L"EDIT",L"24",CustomDuration,WS_VISIBLE|WS_TABSTOP|WS_BORDER|ES_NUMBER);
            permission_duration::Update(hwnd,Hours,CustomDuration);
        }
        ModelsFromText(hwnd,*state);
        if(!state->model_only)controls::Create(hwnd,L"EDIT",L"",Preview,
            WS_VISIBLE|WS_TABSTOP|WS_VSCROLL|ES_MULTILINE|ES_READONLY);
        controls::Label(hwnd,Note,state->model_only?
            cred::ui::locale::Get(L"ui.allowed_scope")+(state->ceiling.empty()?cred::ui::locale::Get(L"ui.unrestricted_blank_retains_this_setting"):dialog::JoinValues(state->ceiling)+cred::ui::locale::Get(L"ui.blank_cannot_remove_restrictions")):
            cred::ui::locale::Get(L"ui.select_active_catalog_objects_only_blank_models_means_unrestricted_blank")+W(state->event.issued_by_id));
        controls::Button(hwnd,Save,state->model_only?cred::ui::locale::Get(L"ui.apply_selection"):cred::ui::locale::Get(L"ui.check_and_continue"),true);controls::Button(hwnd,Close,cred::ui::locale::Get(L"ui.cancel_1924c5f9"));
        controls::Button(hwnd,Help,cred::ui::locale::Get(L"ui.permission_concepts_f1"));
        state->tips.Add(hwnd,GetDlgItem(hwnd,Resource),cred::ui::locale::Get(L"ui.resource_the_object_this_permission_applies_to_resource_type_determines_"));
        state->tips.Add(hwnd,GetDlgItem(hwnd,Action),cred::ui::locale::Get(L"ui.action_what_is_allowed_proxy_exec_means_credledger_executes_the_request"));
        state->tips.Add(hwnd,GetDlgItem(hwnd,Operations),cred::ui::locale::Get(L"ui.operation_enter_concrete_ids_such_as_http_request_separated_by_commas_do"));
        state->tips.Add(hwnd,GetDlgItem(hwnd,Models),cred::ui::locale::Get(L"ui.model_a_comma_separated_allow_list_a_finite_scope_requires_a_non_empty_s"));
        state->tips.Add(hwnd,GetDlgItem(hwnd,ModelChoices),cred::ui::locale::Get(L"ui.select_the_models_to_allow_select_none_cannot_remove_a_finite_list_restr"));
        Layout(hwnd,*state);UpdatePreview(hwnd,*state);return 0;
    }
    case WM_SIZE:if(state)Layout(hwnd,*state);return 0;
    case WM_HELP:ShowPermissionConcepts(hwnd);return TRUE;
    case WM_NOTIFY:
        if(state&&reinterpret_cast<NMHDR*>(lp)->idFrom==ModelChoices&&reinterpret_cast<NMHDR*>(lp)->code==LVN_GETEMPTYMARKUP) {
            auto* markup=reinterpret_cast<NMLVEMPTYMARKUP*>(lp);markup->dwFlags=EMF_CENTERED;
            wcscpy_s(markup->szMarkup,locale::Text(L"ui.all_models_allowed_unrestricted_add_concrete_models_below_to_narrow_the_").c_str());return TRUE;
        }
        if(state&&reinterpret_cast<NMHDR*>(lp)->idFrom==ModelChoices&&reinterpret_cast<NMHDR*>(lp)->code==LVN_ITEMCHANGED) {
            const auto* change=reinterpret_cast<NMLISTVIEW*>(lp);
            if((change->uNewState^change->uOldState)&LVIS_STATEIMAGEMASK)ModelsFromChecks(hwnd,*state);
        }
        break;
    case WM_COMMAND:if(!state)break;switch(LOWORD(wp)) {
        case Help:ShowPermissionConcepts(hwnd);return 0;
        case Type:if(HIWORD(wp)==CBN_SELCHANGE){Resources(hwnd,*state);UpdatePreview(hwnd,*state);}return 0;
        case Subject:case Node:case Resource:case Action:
            if(HIWORD(wp)==CBN_SELCHANGE)UpdatePreview(hwnd,*state);return 0;
        case Run:case Operations:if(HIWORD(wp)==EN_CHANGE)UpdatePreview(hwnd,*state);return 0;
        case Models:if(HIWORD(wp)==EN_CHANGE&&GetDlgItem(hwnd,ModelStatus))ModelsFromText(hwnd,*state);return 0;
        case AllModels:case NoModels:
            state->syncing=true;
            for(size_t i=0;i<state->choices.size();++i)ListView_SetCheckState(GetDlgItem(hwnd,ModelChoices),static_cast<int>(i),LOWORD(wp)==AllModels);
            state->syncing=false;ModelsFromChecks(hwnd,*state);return 0;
        case AddModel: {
            std::vector<std::string> added;
            if(!Tokens(hwnd,CustomModel,added)||added.empty()||!cred::grant_models_subset(added,state->ceiling)) {
                SetText(GetDlgItem(hwnd,Note),cred::ui::locale::Get(L"ui.added_models_must_be_unique_and_within_the_allowed_scope"));return 0;
            }
            std::vector<std::string> current;
            if(!Tokens(hwnd,Models,current))return 0;
            for(const auto& model:added)if(std::find(current.begin(),current.end(),model)==current.end())current.push_back(model);
            SetContractFieldValue(GetDlgItem(hwnd,Models),FormField(Models),{{"models",current}});SetText(GetDlgItem(hwnd,CustomModel),L"");return 0;
        }
        case Hours:permission_duration::Update(hwnd,Hours,CustomDuration);return 0;
        case Save:case IDOK:Accept(hwnd,*state);return 0;
        case Close:case IDCANCEL:DestroyWindow(hwnd);return 0;
    }break;
    case WM_CLOSE:DestroyWindow(hwnd);return 0;
    }return DefWindowProcW(hwnd,msg,wp,lp);
}
void Show(HWND owner,State& state) {
    RECT rc{};GetWindowRect(owner,&rc);
    RunModal(owner, L"CredLedgerPermissionForm", Proc, state.model_only?cred::ui::locale::Get(L"ui.model_restrictions"):cred::ui::locale::Get(L"ui.human_permission"), &state, cred::ui::ModalOptions{{theme::Px(760), theme::Px(state.model_only?500:876), rc.left+32, rc.top+32}, true, 0, state.model_only?475:846, cred::ui::ModalDraftOwner::Host, 13811, 13812});
}
}
bool EditGrantModels(HWND owner,const std::vector<std::string>& ceiling,std::vector<std::string>& models) {
    State state;state.model_only=true;state.ceiling=ceiling;state.models=models.empty()?ceiling:models;Show(owner,state);
    if(state.accepted)models=state.models;return state.accepted;
}
bool CreateHumanGrant(HWND owner,const cred::FolderLoad& load,const std::string& authority,int epoch,
                       const std::string& issuer,cred::GrantEvent& event) {
    return CreateHumanGrantWithSubmit(owner,load,authority,epoch,issuer,event,{});
}
// 输入快照仅同步借用；表单内的 draft IDs 是临时身份，父级提交时建立真正事件 ID。
bool CreateHumanGrantWithSubmit(HWND owner,const cred::FolderLoad& load,const std::string& authority,int epoch,
    const std::string& issuer,cred::GrantEvent& event,const HumanGrantSubmit& submit){
    State state;state.submit=submit;state.load=&load;state.event.authority_id=authority;state.event.authority_epoch=epoch;
    state.event.issued_by_type="human";state.event.issued_by_id=issuer;Show(owner,state);
    if(state.accepted)event=state.event;return state.accepted;
}
}
