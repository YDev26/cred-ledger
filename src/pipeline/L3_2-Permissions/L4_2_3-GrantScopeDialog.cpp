// CAS（比较预期版本后写入）用于拒绝过期提交；具体比较修订号还是尾事件，以本文件接口为准。
// 从 selected 复制当前候选，勾选/文本经共用子集判据后才写回调用方的 selected。
// 候选上限与路由需求都是当前快照；最终签发仍要确认后重规划和尾事件 CAS。
#include "pipeline/L3_2-Permissions/L4_2_3-GrantScopeDialog.h"
#include "pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.h"
#include "pipeline/L1-Core/L1-Text.h"

#include <algorithm>
#include <commctrl.h>
#include <utility>

#include "pipeline/L2-Common/L2_3-UiControls.h"
#include "pipeline/L2-Common/L2_3-UiDialogSupport.h"
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L2-Common/L2_3-UiModal.h"
#include "pipeline/L2-Common/L2_3-UiTheme.h"
#include "pipeline/L3_2-Permissions/L4_2_2-GrantWrite.h"
#include "pipeline/L2-Common/L2_3-FieldDialog.h"
#include "pipeline/L2-Common/L2_3-WorkspaceFields.h"

namespace cred::ui {
using namespace dialog;
namespace {
constexpr wchar_t kClass[] = L"CredLedgerGrantScopeDialog";
enum { Actions = 15001, Operations, ModelsEdit, Status, Apply, Close,
       ActionLabel, OperationLabel, ModelLabel, ModelState, EditLists };
struct State {
    const cred::GrantEvent* ceiling = nullptr;
    cred::GrantEvent* draft = nullptr;
    std::vector<std::string> actions;
    std::vector<std::string> operations;
    bool accepted = false;
    cred::RouteRequirement route;
};

std::vector<std::string> Split(const std::wstring& text) {
    std::vector<std::string> values;
    std::wstring item;
    for (wchar_t ch : text) {
        if (ch == L',' || ch == L';') {
            const auto value = trim_text(cred::wide_to_utf8(item));
            if (!value.empty()) values.push_back(value);
            item.clear();
        } else {
            item.push_back(ch);
        }
    }
    const auto value = trim_text(cred::wide_to_utf8(item));
    if (!value.empty()) values.push_back(value);
    return values;
}
bool Contains(const std::vector<std::string>& values, const std::string& value) {
    return std::find(values.begin(), values.end(), value) != values.end();
}
void AddChoices(HWND list, const std::vector<std::string>& values,
                const std::vector<std::string>& selected, const wchar_t* label) {
    ListView_SetExtendedListViewStyle(
        list, LVS_EX_CHECKBOXES | LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER);
    controls::AddColumn(list, 0, theme::Px(650), label);
    for (size_t i = 0; i < values.size(); ++i) {
        controls::AddRow(list, static_cast<int>(i), {W(values[i])});
        ListView_SetCheckState(list, static_cast<int>(i), Contains(selected, values[i]));
    }
}
void CollectChecked(HWND list, const std::vector<std::string>& values,
                    std::vector<std::string>& selected) {
    selected.clear();
    for (size_t i = 0; i < values.size(); ++i)
        if (ListView_GetCheckState(list, static_cast<int>(i)))
            selected.push_back(values[i]);
}
void Layout(HWND hwnd, const State& state) {
    RECT rc{}; theme::ClientRect(hwnd, &rc);
    const int width = theme::Logical(rc.right);
    int y = 16;
    theme::Move(GetDlgItem(hwnd, ActionLabel), 16, y, width - 32, 22);
    y += 26;
    theme::Move(GetDlgItem(hwnd, Actions), 16, y, width - 32, 100);
    y += 112;
    theme::Move(GetDlgItem(hwnd, OperationLabel), 16, y, width - 32, 22);
    y += 26;
    theme::Move(GetDlgItem(hwnd, Operations), 16, y, width - 32, 100);
    y += 112;
    theme::Move(GetDlgItem(hwnd, ModelLabel), 16, y, width - 32, 22);
    y += 26;
    theme::Move(GetDlgItem(hwnd, ModelsEdit), 16, y, width - 32, 28);
    y += 34;
    theme::Move(GetDlgItem(hwnd,ModelState),16,y,width-32,36);
    y+=42;
    theme::Move(GetDlgItem(hwnd,EditLists),16,y,width-32,36);y+=44;
    theme::Move(GetDlgItem(hwnd, Status), 16, y, width - 32, 58);
    y += 70;
    theme::Move(GetDlgItem(hwnd, Apply), width - 262, y, 138, 28);
    theme::Move(GetDlgItem(hwnd, Close), width - 114, y, 98, 28);
}
// 通用字段编辑器这里只改局部 operation/model 列表；不能写入定义文件或绕过上限校验。
void EditConstraintRows(HWND hwnd,State& state) {
    const auto layout=cred::load_folder(WorkspaceTemplateFolder("permissions_management"));
    const auto definition=cred::find_folder_file(layout,"definition.jsonl");if(!definition)return;
    auto contract=definition->contract;contract.read_only_collection=false;contract.hidden_fields.clear();
    // 临时数组草稿没有持久化记录身份；保存仍由下方原有授权范围校验约束。
    contract.key_fields.clear();contract.required_fields.clear();
    contract.ui=definition->contract.ui.value("scope_editor",nlohmann::json::object());
    contract.field_labels={{"operation-*","操作 ID-* / Operation ID-*"},{"model-*","请求模型 ID-* / Request model ID-*"}};
    nlohmann::json draft=nlohmann::json::object(),result;
    std::vector<std::string> operations;CollectChecked(GetDlgItem(hwnd,Operations),state.operations,operations);
    const auto models=Split(controls::ReadText(GetDlgItem(hwnd,ModelsEdit)));
    const auto put=[&](const char* prefix,const auto& values){for(size_t i=0;i<values.size();++i)draft[std::string(prefix)+"-"+std::to_string(i+1)]=values[i];if(values.empty())draft[std::string(prefix)+"-1"]="";};
    put("operation",operations);put("model",models);std::vector<std::string> keys;for(const auto& member:draft.items())keys.push_back(member.key());
    auto fields=ProjectFileFields(BuiltinWorkspaceContract("credential_management"),contract,keys);
    cred::GrantEvent candidate=*state.draft;
    CollectChecked(GetDlgItem(hwnd,Actions),state.actions,candidate.actions);
    if(!ShowFieldDialog(hwnd,L"约束列表草稿 / Constraint list draft",fields,&draft,result,[&](const auto& data){
        const auto collect=[&](const char* pattern){std::vector<std::string> values;for(const auto& member:data.items())if(cred::field_matches(pattern,member.key())){
            const auto value=member.value().template get<std::string>();if(!value.empty())values.push_back(value);
        }return values;};
        candidate.constraints.operation_ids=collect("operation-*");candidate.constraints.models=collect("model-*");std::string code;
        if(!cred::grant_scope_subset(candidate,*state.ceiling,code))return code;
        if(cred::check_route_scope(candidate,state.route).state==cred::RouteState::Missing)return std::string("route_scope_missing");
        return std::string();
    },{},&contract))return;
    // 编号只属于草稿控件；确认后仅更新原有数组，不持久化第二套编号字段。
    for(size_t i=0;i<state.operations.size();++i)ListView_SetCheckState(GetDlgItem(hwnd,Operations),static_cast<int>(i),Contains(candidate.constraints.operation_ids,state.operations[i]));
    controls::SetText(GetDlgItem(hwnd,ModelsEdit),dialog::JoinValues(candidate.constraints.models));
}
// 读取当前勾选再验证子集；有限模型列表清空意味着放宽为不限，必须拒绝。
void ApplyScope(HWND hwnd, State& state) {
    if (!state.ceiling || !state.draft) return;
    std::vector<std::string> actions;
    std::vector<std::string> operations;
    CollectChecked(GetDlgItem(hwnd, Actions), state.actions, actions);
    CollectChecked(GetDlgItem(hwnd, Operations), state.operations, operations);
    auto models = Split(controls::ReadText(GetDlgItem(hwnd, ModelsEdit)));
    cred::GrantEvent candidate = *state.draft;
    candidate.actions = actions;
    candidate.constraints.operation_ids = operations;
    candidate.constraints.models = models;
    std::string code;
    if (!cred::grant_scope_subset(candidate, *state.ceiling, code)) {
        std::wstring message = locale::Text(L"ui.invalid_scope");
        if (code == "actions_empty") message += L"至少选择一个动作。";
        else if (code == "action_expanded") message += L"动作超出绑定允许范围。";
        else if (code == "operation_expanded") message += L"操作超出绑定允许范围。";
        else if (code == "operation_required") message += L"使用凭证/代理执行至少需要一个操作。";
        else if (code == "models_expanded") message += L"模型必须是允许范围的子集；有限名单不能清空。";
        else message += W(code);
        controls::SetText(GetDlgItem(hwnd, Status), message);
        return;
    }
    if(cred::check_route_scope(candidate,state.route).state==cred::RouteState::Missing) {
        controls::SetText(GetDlgItem(hwnd,Status),DescribeRoute(candidate,state.route));return;
    }
    *state.draft = std::move(candidate);
    state.accepted = true;
    DestroyWindow(hwnd);
}
LRESULT CALLBACK Proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    cred::ui::theme::DpiScope dpi(hwnd,msg);
    auto* state = reinterpret_cast<State*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    switch (msg) {
    case WM_CREATE: {
        state = static_cast<State*>(reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(state));
        controls::Label(hwnd, ActionLabel, L"允许动作(Actions)：");
        controls::Create(hwnd, WC_LISTVIEWW, L"", Actions,
            WS_VISIBLE | WS_TABSTOP | WS_BORDER | LVS_REPORT | LVS_SINGLESEL);
        controls::Label(hwnd, OperationLabel, L"允许操作(Operations)：");
        controls::Create(hwnd, WC_LISTVIEWW, L"", Operations,
            WS_VISIBLE | WS_TABSTOP | WS_BORDER | LVS_REPORT | LVS_SINGLESEL);
        controls::Label(hwnd, ModelLabel, locale::Text(L"ui.models_comma_separated"));
        controls::Create(hwnd, L"EDIT", L"", ModelsEdit,
            WS_VISIBLE | WS_TABSTOP | WS_BORDER | ES_AUTOHSCROLL);
        controls::Label(hwnd,ModelState);
        controls::Create(hwnd, L"EDIT", L"", Status,
            WS_VISIBLE | ES_MULTILINE | ES_READONLY | WS_BORDER);
        AddChoices(GetDlgItem(hwnd, Actions), state->actions,
                   state->draft->actions, L"允许动作");
        AddChoices(GetDlgItem(hwnd, Operations), state->operations,
                   state->draft->constraints.operation_ids, L"允许操作");
        controls::SetText(GetDlgItem(hwnd, ModelsEdit),
                          dialog::JoinValues(state->draft->constraints.models));
        controls::SetText(GetDlgItem(hwnd,ModelState),state->draft->constraints.models.empty()?
            locale::Text(L"ui.all_models_allowed_unrestricted_enter_concrete_models_to_narrow"):
            locale::Text(L"ui.restricted_models_a_finite_ceiling_cannot_be_cleared"));
        controls::SetText(GetDlgItem(hwnd, Status),
            DescribeRoute(*state->draft,state->route));
        controls::Button(hwnd, Apply, L"应用范围", true);
        controls::Button(hwnd, Close, L"取消");
        controls::Button(hwnd,EditLists,L"逐行编辑操作与模型… / Edit operation/model rows…");
        Layout(hwnd, *state);
        return 0;
    }
    case WM_SIZE:
        if (state) Layout(hwnd, *state);
        return 0;
    case WM_COMMAND:
        if (!state) break;
        if(LOWORD(wp)==EditLists){EditConstraintRows(hwnd,*state);return 0;}
        if(LOWORD(wp)==ModelsEdit&&HIWORD(wp)==EN_CHANGE&&GetDlgItem(hwnd,ModelState)) {
            const auto models=Split(controls::ReadText(GetDlgItem(hwnd,ModelsEdit)));
            const auto text=!cred::grant_models_subset(models,state->ceiling->constraints.models)?
                locale::Text(L"ui.invalid_selection_a_finite_model_scope_cannot_be_cleared_or_expanded"):
                models.empty()?locale::Text(L"ui.all_models_allowed_unrestricted"):
                locale::Text(L"ui.restricted_models")+dialog::JoinValues(models);
            controls::SetText(GetDlgItem(hwnd,ModelState),text);return 0;
        }
        if (LOWORD(wp) == Apply || LOWORD(wp) == IDOK) { ApplyScope(hwnd, *state); return 0; }
        if (LOWORD(wp) == Close || LOWORD(wp) == IDCANCEL) { DestroyWindow(hwnd); return 0; }
        break;
    case WM_CLOSE:
        DestroyWindow(hwnd);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}
}  // namespace

// 栈上草稿及 ceiling 借用由同步 RunModal 保证寿命；仅 accepted 时回写 selected。
bool EditGrantScope(HWND owner, const cred::GrantEvent& ceiling,
                    cred::GrantEvent& selected,const cred::RouteRequirement& route) {
    State state;
    state.ceiling = &ceiling;
    state.draft = &selected;
    state.actions = ceiling.actions;
    state.operations = ceiling.constraints.operation_ids;
    state.route=route;
    RECT rc{}; GetWindowRect(owner, &rc);
    RunModal(owner, kClass, Proc, L"编辑权限范围(Scope)", &state, cred::ui::ModalOptions{{theme::Px(1040), theme::Px(800), rc.left + 32, rc.top + 32}, true, 0, 680, cred::ui::ModalDraftOwner::Host, 15005, 15006});
    return state.accepted;
}

}  // namespace cred::ui
