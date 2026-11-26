// AI HTTP 快捷配置的呈现适配：列出凭证/API 状态，明确选择后回调保存绑定。
// 只扩展资料中配置的能力，不在这里签发 grant、启动代理或调用 provider。
// 选项中的行指针借用传入快照，只在同步模态期间有效。
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L2-Common/L2_3-FolderDialogs.h"
#include "pipeline/L2-Common/L2_3-UiDialogSupport.h"
#include "pipeline/L3_3-Proxy/L4_3_1-ServiceApi.h"
#include "pipeline/L2-Common/L2_3-WorkspaceFields.h"

namespace cred::ui {
namespace {
using namespace dialog;

// ---------------- AI HTTP access dialog ----------------

constexpr wchar_t kAiHttpClass[] = L"CredLedgerAiHttpDialog";
constexpr int kAiHttpList = 12401;
constexpr int kAiHttpSave = 12402;
constexpr int kAiHttpCancel = 12403;
constexpr int kAiHttpSummary = 12404;
constexpr int kAiHttpWarning = 12405;
constexpr int kAiHttpNote = 12406;

struct AiHttpCredential {
    const cred::FolderRow* row;
    bool api_configured = false;
    std::string api_status;
};

struct AiHttpDialogState {
    HttpBindingSave save_callback;
    const cred::FileContract* contract = nullptr;
    std::vector<AiHttpCredential> options;
    std::string selected;
    std::string preferred_id;
    std::string ai_id;
    std::string device_id;
    std::string run_id;
    bool success = false;
    bool narrow_warning = false;
    HWND list = nullptr;
    HWND save = nullptr;
    HWND cancel = nullptr;
    HWND summary = nullptr;
    HWND warning = nullptr;
    HWND note = nullptr;
};

// 列表选择可用凭证与服务 API 配置状态；API 未配置只是明确提示，不能据此伪造执行成功。
std::vector<AiHttpCredential> ListHttpCredentials(
    const cred::FolderLoad& load) {
    std::vector<AiHttpCredential> result;
    const auto service_rows = cred::collect_folder_entity(load, "service");
    const auto* services = cred::has_folder_entity(load, "service") ? &service_rows : nullptr;
    // 候选借用原快照的物理行，模态窗口期间不引用临时聚合对象。
    for (const auto& file : load.files) if (file.contract.identity == "credential")
    for (const cred::FolderRow& row : file.current_rows) {
        if (row.deleted) continue;
        const std::string state = cred::field_raw(row.obj, "state");
        if (!state.empty() && state != "active") continue;
        const std::string service_id = cred::field_raw(row.obj, "service_id");
        if (service_id.empty()) continue;

        const auto* service = cred::find_current_row(services, service_id);
        if (!service) continue;
        const std::string kind = cred::field_raw(service->obj, "kind");
        const std::string category = cred::field_raw(service->obj, "category");
        if (kind != "ai-provider" && category != "ai") continue;

        AiHttpCredential option;
        option.row = &row;
        const cred::ServiceApiResult api = cred::load_service_api(load, service_id);
        option.api_configured = api.ok;
        option.api_status = api.ok ? "API 已配置" : "API 未配置: " + api.code;
        if (!cred::field_raw(row.obj, "id").empty()) result.push_back(std::move(option));
    }
    return result;
}

void LayoutAiHttpDialog(HWND hwnd, AiHttpDialogState* state) {
    if (!state) return;
    RECT rc{};
    theme::ClientRect(hwnd, &rc);
    const int width = std::max(1, theme::Logical(rc.right));
    const int height = std::max(380, theme::Logical(rc.bottom));
    const int margin = 12;
    const int button_h = 28;
    const int button_y = height - margin - button_h;
    int y = margin;
    theme::Move(state->summary, margin, y, width - 2 * margin, 24);
    y += 28;
    theme::Move(state->warning, margin, y, width - 2 * margin, 38);
    y += 44;
    theme::Move(state->note, margin, y, width - 2 * margin, 38);
    y += 44;
    theme::Move(state->list, margin, y, width - 2 * margin, std::max(80, button_y - y - 8));
    theme::Move(state->save, width - margin - 214, button_y, 104, button_h);
    theme::Move(state->cancel, width - margin - 100, button_y, 100, button_h);
}

LRESULT CALLBACK AiHttpProc(HWND hwnd, UINT msg, WPARAM wParam,
                            LPARAM lParam) {
    cred::ui::theme::DpiScope dpi(hwnd,msg);
    auto* state = reinterpret_cast<AiHttpDialogState*>(
        GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    switch (msg) {
    case WM_CREATE: {
        auto* created = reinterpret_cast<AiHttpDialogState*>(
            reinterpret_cast<CREATESTRUCTW*>(lParam)->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA,
                          reinterpret_cast<LONG_PTR>(created));
        state = created;
        state->summary = controls::Label(hwnd,kAiHttpSummary);
        state->warning = controls::Label(hwnd,kAiHttpWarning);
        state->note = controls::Label(hwnd,kAiHttpNote,
            cred::ui::locale::Get(L"ui.only_adds_http_request_and_the_selected_credential_no_grant_is_issued_is"));
        state->list = controls::RecordList(hwnd,kAiHttpList,WS_BORDER|WS_VSCROLL,LVS_EX_GRIDLINES);
        int column_index = 0;
        for (const auto& column : std::vector<std::pair<std::string, int>>{{"id",180},{"service_id",150},{"host",220}})
            AddColumn(state->list, column_index++, theme::Px(column.second),
                FileFieldLabel(*state->contract, column.first));
        AddColumn(state->list, 3, theme::Px(190), cred::ui::locale::Get(L"ui.api_status"));
        AddColumn(state->list, 4, theme::Px(90), FileFieldLabel(*state->contract, "state"));
        std::vector<controls::RecordListRow> rows;int row = 0;
        for (const auto& option : state->options) {
            std::vector<std::wstring> cells;
            for (const auto* key : {"id", "service_id", "host"})
                cells.push_back(FileFieldValue(*state->contract, option.row->obj, key));
            cells.push_back(W(option.api_status));
            cells.push_back(cred::field_raw(option.row->obj, "state").empty()
                ? L"active" : FileFieldValue(*state->contract, option.row->obj, "state"));
            rows.push_back({row++, std::move(cells)});
        }
        int selected = -1;
        if (!state->options.empty()) {
            selected = 0;
            if (!state->preferred_id.empty()) {
                for (size_t i = 0; i < state->options.size(); ++i) {
                    if (cred::field_raw(state->options[i].row->obj, "id") == state->preferred_id) {
                        selected = static_cast<int>(i);
                        break;
                    }
                }
            }

        }
        controls::RenderRecordList(state->list,rows,selected);
        state->save = controls::Button(hwnd,kAiHttpSave,cred::ui::locale::Get(L"ui.save"),true);
        state->cancel = controls::Button(hwnd,kAiHttpCancel,cred::ui::locale::Get(L"ui.cancel"));
        std::wstring summary = L"AI: " + W(state->ai_id) +
                               cred::ui::locale::Get(L"ui.device") + W(state->device_id) +
                               cred::ui::locale::Get(L"ui.run") + W(state->run_id);
        SetText(state->summary, summary);
        if (state->options.empty()) {
            SetText(state->warning,
                    cred::ui::locale::Get(L"ui.no_active_ai_credential"));
            EnableWindow(state->save, FALSE);
        } else if (state->narrow_warning) {
            SetText(state->warning,
                    cred::ui::locale::Get(L"ui.this_binding_has_no_credential_restriction_saving_narrows_access_to_the_"));
        }
        LayoutAiHttpDialog(hwnd, state);
        return 0;
    }
    case WM_SIZE:
        if (state) LayoutAiHttpDialog(hwnd, state);
        return 0;
    case WM_COMMAND:
        if (!state) break;
        if (LOWORD(wParam) == kAiHttpSave || LOWORD(wParam) == IDOK) {
            if (state->options.empty()) return 0;
            const int selected = controls::SelectedRecord(state->list);
            if (selected < 0 ||
                static_cast<size_t>(selected) >= state->options.size()) {
                SetText(state->note,locale::Get(L"ui.select_a_credential_first"));
                return 0;
            }
            if (!state->options[selected].api_configured &&
                MessageBoxW(
                    hwnd,
                    cred::ui::locale::Get(L"ui.no_valid_service_api_exists_the_binding_can_be_saved_but_broker_calls_wi"),
                    cred::ui::locale::Get(L"ui.api_not_configured"),
                    cred::ui::controls::ConfirmWarning) != IDOK) {
                return 0;
            }
            if (state->narrow_warning &&
                MessageBoxW(
                    hwnd,
                    cred::ui::locale::Get(L"ui.this_binding_has_no_credential_restriction_saving_limits_http_request_to"),
                    cred::ui::locale::Get(L"ui.narrow_access"),
                    cred::ui::controls::ConfirmWarning) != IDOK) {
                return 0;
            }
// 先完成缺 API/范围变更确认，再交同步 save_callback；回调报错保留窗口和选择，不设置 success。
            const auto credential = cred::field_raw(state->options[selected].row->obj, "id");
            if(state->save_callback){const auto error=state->save_callback(credential);if(!error.empty()){SetText(state->note,W(error));return 0;}}
            state->selected = credential;
            state->success = true;
            DestroyWindow(hwnd);
            return 0;
        }
        if (LOWORD(wParam) == kAiHttpCancel || LOWORD(wParam) == IDCANCEL) {
            DestroyWindow(hwnd);
            return 0;
        }
        break;
    case WM_CLOSE:
        DestroyWindow(hwnd);
        return 0;
    case WM_DESTROY:
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
        return 0;
    default:
        break;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

}  // namespace

using dialog::W;

// load/binding 借用持续 RunModal；返回成功只表示选择/保存回调完成，运行授权另查。
bool ShowAiHttpAccessDialog(HWND owner,const cred::FolderLoad& load,const nlohmann::json& binding,
    std::string& credential_id,const HttpBindingSave& save){
    credential_id.clear();AiHttpDialogState state;state.save_callback=save;
    const auto credential_rows = cred::collect_folder_entity(load, "credential");
    const auto* credentials = cred::has_folder_entity(load, "credential") ? &credential_rows : nullptr;
    const cred::FileContract empty_contract;
    state.contract = credentials ? &credentials->contract : &empty_contract;
    state.options = ListHttpCredentials(load);
    state.ai_id = cred::field_raw(binding, "ai_id");
    state.device_id = cred::field_raw(binding, "device_id");
    state.run_id = cred::field_raw(binding, "run_id");

    const auto resources = cred::field_strings(binding,"resource_ids");
    state.narrow_warning =
        cred::field_raw(binding, "scope") == "placed" && resources.empty();
    for (const std::string& resource : resources) {
        for (const auto& option : state.options) {
            if (cred::field_raw(option.row->obj, "id") == resource) {
                state.preferred_id = resource;
                break;
            }
        }
        if (!state.preferred_id.empty()) break;
    }

    RECT rc{};
    GetWindowRect(owner, &rc);
    RunModal(owner, kAiHttpClass, AiHttpProc, cred::ui::locale::Get(L"ui.authorize_http_credential"), &state, cred::ui::ModalOptions{{theme::Px(760), theme::Px(560), rc.left + 40, rc.top + 40}, true, 0, 380, cred::ui::ModalDraftOwner::Host, 12402, 12403});
    if (!state.success) return false;
    credential_id = state.selected;
    return !credential_id.empty();
}

}  // namespace cred::ui
