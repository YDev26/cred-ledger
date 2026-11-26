// 展示资料内的网络观察、筛选和复制，并由用户明确打开 HTTP(S) URL。
// 不实时探测端口，source/observed_at 属于资料自身，不是本次连通性保证。
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L2-Common/L2_3-UiDialogSupport.h"
#include "pipeline/L2-Common/L2_1-NetworkView.h"
#include <shellapi.h>
#include <utility>

namespace cred::ui {
namespace {
using namespace dialog;

// ---------------- network dialog ----------------

constexpr wchar_t kNetworkClass[] = L"CredLedgerNetworkDialog";
constexpr int kNetworkList = 12001;
constexpr int kNetworkCopy = 12002;
constexpr int kNetworkCopyAll = 12003;
constexpr int kNetworkClose = 12004;
constexpr int kNetworkStatus = 12005;
constexpr int kNetworkOpen = 12006;
constexpr int kNetworkQuery = 12007;
constexpr int kNetworkField = 12008;
constexpr int kNetworkKind = 12009;
constexpr int kNetworkHostname = 12010;
constexpr int kNetworkDomains = 12011;
constexpr int kNetworkCopyHostname = 12012;
constexpr int kNetworkCopyDomains = 12013;
constexpr int kNetworkMetadata = 12014;
constexpr int kNetworkDetails = 12015;
constexpr int kNetworkToggle = 12016;

const std::vector<std::string> kNetworkSearchFields = {
    "", "address", "host", "domain", "url", "port", "service", "label",
    "source", "observed_at"};

struct NetworkDialogState {
    std::string owner_id;
    std::vector<cred::NetworkEndpointView> endpoints;
    cred::NetworkOverview overview;
    std::vector<int> visible;
    std::vector<std::string> kinds;
    bool populating = false;
    bool expanded = true;
    HWND list = nullptr;
    HWND status = nullptr;
    HWND copy = nullptr;
    HWND copy_all = nullptr;
    HWND open = nullptr;
    HWND close = nullptr;
};

void NetworkSetStatus(NetworkDialogState* state, const std::wstring& text) {
    if (state) SetText(state->status, text);
}

int NetworkSelectedIndex(const NetworkDialogState* state) {
    return state ? controls::SelectedRecord(state->list) : -1;
}

void NetworkUpdateActions(NetworkDialogState* state) {
    if (!state) return;
    const int index = NetworkSelectedIndex(state);
    if (state->copy) EnableWindow(state->copy, index >= 0);
    if (state->list) {
        HWND dialog = GetParent(state->list);
        std::wstring details;
        if (index >= 0) {
            for (wchar_t ch : W(state->endpoints[index].details.dump(2))) {
                if (ch == L'\n') details += L'\r';
                details += ch;
            }
        }
        SetText(GetDlgItem(dialog, kNetworkDetails), index >= 0
                    ? details : L"");
    }
    if (state->open) {
        EnableWindow(state->open, index >= 0 &&
                                      cred::network_endpoint_openable(
                                          state->endpoints[index]));
    }
}

// 保留原端点索引为列表身份；过滤后的第 N 行未必对应 endpoints[N]。
void NetworkPopulate(HWND hwnd, NetworkDialogState* state) {
    if (!state || !state->list) return;
    const int old = NetworkSelectedIndex(state);
    const int field = static_cast<int>(SendDlgItemMessageW(hwnd, kNetworkField, CB_GETCURSEL, 0, 0));
    const int kind = static_cast<int>(SendDlgItemMessageW(hwnd, kNetworkKind, CB_GETCURSEL, 0, 0));
    const std::string query = cred::wide_to_utf8(ReadText(GetDlgItem(hwnd, kNetworkQuery)));
    state->populating = true;
    state->visible.clear();
    std::vector<controls::RecordListRow> rows;
    for (size_t i = 0; i < state->endpoints.size(); ++i) {
        const auto& endpoint = state->endpoints[i];
        if (!cred::network_endpoint_matches(endpoint, query,
                field >= 0 && static_cast<size_t>(field) < kNetworkSearchFields.size()
                    ? kNetworkSearchFields[field] : "",
                kind > 0 && static_cast<size_t>(kind) < state->kinds.size()
                    ? state->kinds[kind] : "")) continue;
        state->visible.push_back(static_cast<int>(i));
        rows.push_back({static_cast<int>(i), {W(endpoint.kind), W(endpoint.label),
            W(endpoint.value), W(endpoint.scope), W(endpoint.exposure),
            W(endpoint.source), W(cred::format_timestamp_local(endpoint.observed_at))}});
    }
    controls::RenderRecordList(state->list, rows, rows.empty() ? -1 :
        std::find(state->visible.begin(),state->visible.end(),old)!=state->visible.end() ? old : rows.front().identity);
    state->populating = false;
    if (state->copy_all) EnableWindow(state->copy_all, !state->visible.empty());
    NetworkUpdateActions(state);
    NetworkSetStatus(state, std::to_wstring(state->visible.size()) + L" / " +
        std::to_wstring(state->endpoints.size()) +
        cred::ui::locale::Get(L"ui.endpoints_recorded_values_not_a_live_probe"));
}

void NetworkCopy(NetworkDialogState* state, bool all) {
    if (!state) return;
    if (state->visible.empty()) return;
    std::wstring text;
    if (all) {
        for (int index : state->visible) {
            const auto& endpoint = state->endpoints[index];
            if (!text.empty()) text += L"\r\n";
            text += W(endpoint.value);
        }
    } else {
        const int index = NetworkSelectedIndex(state);
        if (index < 0) {
            NetworkSetStatus(state, cred::ui::locale::Get(L"ui.select_an_endpoint_first"));
            return;
        }
        text = W(state->endpoints[static_cast<size_t>(index)].value);
    }
    unsigned long sequence = 0;
    std::string error;
    if (!cred::clipboard_write_text(cred::wide_to_utf8(text), sequence,
                                    error)) {
        MessageBoxW(state->list, W(error).c_str(), cred::ui::locale::Get(L"ui.copy"),
                    MB_OK | MB_ICONERROR);
        return;
    }
    NetworkSetStatus(state, all ? cred::ui::locale::Get(L"ui.copied_all")
                                : cred::ui::locale::Get(L"ui.copied"));
}

// 打开前重新验证显式 URL，不只依赖按钮旧状态；ShellExecute 失败只报告。
void NetworkOpen(HWND hwnd, NetworkDialogState* state) {
    const int index = NetworkSelectedIndex(state);
    if (index < 0 ||
        !cred::network_endpoint_openable(state->endpoints[index])) {
        NetworkSetStatus(state, cred::ui::locale::Get(L"ui.select_an_http_s_url"));
        return;
    }
    const std::wstring url = W(state->endpoints[index].url);
    const HINSTANCE result = ShellExecuteW(hwnd, L"open", url.c_str(),
                                           nullptr, nullptr, SW_SHOWNORMAL);
    if (reinterpret_cast<INT_PTR>(result) <= 32) {
        NetworkSetStatus(state, cred::ui::locale::Get(L"ui.open_failed_copy_url"));
    } else {
        NetworkSetStatus(state, cred::ui::locale::Get(L"ui.opened_in_browser"));
    }
}

LRESULT CALLBACK NetworkProc(HWND hwnd, UINT msg, WPARAM wParam,
                             LPARAM lParam) {
    cred::ui::theme::DpiScope dpi(hwnd,msg);
    auto* state = reinterpret_cast<NetworkDialogState*>(
        GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    switch (msg) {
        case WM_CREATE: {
            auto* created = reinterpret_cast<NetworkDialogState*>(
                reinterpret_cast<CREATESTRUCTW*>(lParam)->lpCreateParams);
            SetWindowLongPtrW(hwnd, GWLP_USERDATA,
                              reinterpret_cast<LONG_PTR>(created));
            state = created;
            const auto create = [&](const wchar_t* type, const std::wstring& text,
                                    int id, DWORD style) {
                return controls::Create(hwnd, type, text, id, WS_VISIBLE | style);
            };
            create(L"EDIT", W(state->overview.hostname), kNetworkHostname,
                   WS_TABSTOP | WS_BORDER | ES_READONLY | ES_AUTOHSCROLL);
            SendDlgItemMessageW(hwnd, kNetworkHostname, EM_SETCUEBANNER, TRUE,
                               reinterpret_cast<LPARAM>(cred::ui::locale::Get(L"ui.hostname_empty")));
            std::string domains;
            for (const auto& domain : state->overview.domains) {
                if (!domains.empty()) domains += "\r\n";
                domains += domain;
            }
            create(L"EDIT", W(domains), kNetworkDomains,
                   WS_TABSTOP | WS_BORDER | ES_READONLY | ES_MULTILINE | WS_VSCROLL);
            SendDlgItemMessageW(hwnd, kNetworkDomains, EM_SETLIMITTEXT, 0, 0);
            create(L"BUTTON", cred::ui::locale::Get(L"ui.copy_hostname"), kNetworkCopyHostname, WS_TABSTOP | BS_PUSHBUTTON);
            create(L"BUTTON", cred::ui::locale::Get(L"ui.copy_domains"), kNetworkCopyDomains, WS_TABSTOP | BS_PUSHBUTTON);
            EnableWindow(GetDlgItem(hwnd, kNetworkCopyHostname), !state->overview.hostname.empty());
            EnableWindow(GetDlgItem(hwnd, kNetworkCopyDomains), !domains.empty());
            create(L"STATIC", cred::ui::locale::Get(L"ui.source") + W(state->overview.source) +
                cred::ui::locale::Get(L"ui.observed") + W(cred::format_timestamp_local(state->overview.observed_at)),
                kNetworkMetadata, SS_LEFT);
            HWND query = create(L"EDIT", L"", kNetworkQuery,
                                WS_TABSTOP | WS_BORDER | ES_AUTOHSCROLL);
            SendMessageW(query, EM_SETCUEBANNER, TRUE,
                         reinterpret_cast<LPARAM>(cred::ui::locale::Get(L"ui.search_endpoints")));
            HWND field = create(L"COMBOBOX", L"", kNetworkField,
                                WS_TABSTOP | CBS_DROPDOWNLIST | WS_VSCROLL);
            std::vector<std::wstring> labels;
            for (const auto& name : kNetworkSearchFields)
                labels.push_back(name.empty() ? locale::Get(L"ui.all_fields") : W(name));
            controls::SetChoices(field, labels, 0);
            HWND kind = create(L"COMBOBOX", L"", kNetworkKind,
                               WS_TABSTOP | CBS_DROPDOWNLIST | WS_VSCROLL);
            state->kinds.push_back("");
            for (const auto& endpoint : state->endpoints) {
                if (!endpoint.kind.empty() && std::find(state->kinds.begin(), state->kinds.end(), endpoint.kind) == state->kinds.end()) {
                    state->kinds.push_back(endpoint.kind);
                }
            }
            labels.clear();
            for (const auto& name : state->kinds)
                labels.push_back(name.empty() ? locale::Get(L"ui.all_kinds") : W(name));
            controls::SetChoices(kind, labels, 0);
            create(L"EDIT", L"", kNetworkDetails,
                   WS_TABSTOP | WS_BORDER | ES_READONLY | ES_MULTILINE | WS_VSCROLL | WS_HSCROLL);
            SendDlgItemMessageW(hwnd, kNetworkDetails, EM_SETLIMITTEXT, 0, 0);
            create(L"BUTTON", cred::ui::locale::Get(L"ui.collapse"), kNetworkToggle, WS_TABSTOP | BS_PUSHBUTTON);
            state->list = controls::RecordList(hwnd,kNetworkList,WS_BORDER,LVS_EX_GRIDLINES);
            AddColumn(state->list, 0, theme::Px(90), L"KIND");
            AddColumn(state->list, 1, theme::Px(140), L"LABEL");
            AddColumn(state->list, 2, theme::Px(300), L"VALUE");
            AddColumn(state->list, 3, theme::Px(110), L"SCOPE");
            AddColumn(state->list, 4, theme::Px(100), L"EXPOSURE");
            AddColumn(state->list, 5, theme::Px(150), L"SOURCE");
            AddColumn(state->list, 6, theme::Px(230), L"OBSERVED AT");
            state->status = controls::Label(hwnd,kNetworkStatus);
            state->copy = controls::Button(hwnd,kNetworkCopy,cred::ui::locale::Get(L"ui.copy"));
            state->copy_all = controls::Button(hwnd,kNetworkCopyAll,cred::ui::locale::Get(L"ui.copy_all"));
            state->open = controls::Button(hwnd,kNetworkOpen,cred::ui::locale::Get(L"ui.open_url"));
            state->close = controls::Button(hwnd,kNetworkClose,cred::ui::locale::Get(L"ui.close_05751c61"));
            for (HWND child = GetWindow(hwnd, GW_CHILD); child;
                 child = GetWindow(child, GW_HWNDNEXT)) {
                Font(child);
            }
            NetworkPopulate(hwnd, state);
            SetFocus(state->list);
            return 0;
        }
        case WM_SIZE: {
            if (!state) break;
            RECT rc{};
            theme::ClientRect(hwnd, &rc);
            const int width = std::max(1, static_cast<int>(rc.right));
            const int height = std::max(1, static_cast<int>(rc.bottom));
            const int margin = theme::Px(8);
            const int button_h = theme::Px(30);
            const int status_h = theme::Px(22);
            const int button_y = height - margin - button_h;
            const int status_y = button_y - status_h - 2;
            const auto move = [&](int id, int x, int y, int w, int h) {
                MoveWindow(GetDlgItem(hwnd, id), x, y, std::max(1, w), h, TRUE);
            };
            const int copy_w = theme::Px(150);
            move(kNetworkHostname, margin, margin, width - margin * 3 - copy_w, button_h);
            move(kNetworkCopyHostname, width - margin - copy_w, margin, copy_w, button_h);
            move(kNetworkDomains, margin, margin + theme::Px(36), width - margin * 3 - copy_w, theme::Px(50));
            move(kNetworkCopyDomains, width - margin - copy_w, margin + theme::Px(36), copy_w, button_h);
            move(kNetworkMetadata, margin, theme::Px(100), width - margin * 2, status_h);
            const int filter_w = theme::Px(175);
            move(kNetworkQuery, margin, theme::Px(130), width - margin * 4 - filter_w * 2, button_h);
            move(kNetworkField, width - margin * 2 - filter_w * 2, theme::Px(130), filter_w, theme::Px(300));
            move(kNetworkKind, width - margin - filter_w, theme::Px(130), filter_w, theme::Px(300));
            const int detail_h = state->expanded ? theme::Px(130) : 0;
            const int toggle_y = status_y - detail_h - theme::Px(36);
            const int list_y = theme::Px(170);
            MoveWindow(state->list, margin, list_y, width - 2 * margin,
                       std::max(1, toggle_y - list_y - margin), TRUE);
            move(kNetworkToggle, margin, toggle_y, theme::Px(180), button_h);
            ShowWindow(GetDlgItem(hwnd, kNetworkDetails), state->expanded ? SW_SHOW : SW_HIDE);
            move(kNetworkDetails, margin, toggle_y + theme::Px(34), width - margin * 2, std::max(1, detail_h - margin));
            MoveWindow(state->status, margin, status_y,
                       width - 2 * margin, status_h, TRUE);
            int x = width - margin;
            for (const auto& action : {
                     std::pair<HWND, int>{state->close, 92},
                     {state->open, 148},
                     {state->copy_all, 150},
                     {state->copy, 112}}) {
                const HWND button = action.first;
                const int w = theme::Px(action.second);
                x -= w;
                MoveWindow(button, x, button_y, w, button_h, TRUE);
                x -= 6;
            }
            return 0;
        }
        case WM_NOTIFY: {
            if (state && reinterpret_cast<NMHDR*>(lParam)->hwndFrom ==
                             state->list &&
                reinterpret_cast<NMHDR*>(lParam)->code == LVN_ITEMCHANGED) {
                if (!state->populating) NetworkUpdateActions(state);
                return 0;
            }
            break;
        }
        case WM_COMMAND: {
            if (!state) break;
            if ((LOWORD(wParam) == kNetworkQuery && HIWORD(wParam) == EN_CHANGE) ||
                ((LOWORD(wParam) == kNetworkField || LOWORD(wParam) == kNetworkKind) &&
                 HIWORD(wParam) == CBN_SELCHANGE)) {
                NetworkPopulate(hwnd, state);
                return 0;
            }
            switch (LOWORD(wParam)) {
                case IDOK:
                    NetworkPopulate(hwnd,state);
                    return 0;
                case kNetworkCopyHostname:
                case kNetworkCopyDomains: {
                    const int id = LOWORD(wParam) == kNetworkCopyHostname ? kNetworkHostname : kNetworkDomains;
                    const std::string text = cred::wide_to_utf8(ReadText(GetDlgItem(hwnd, id)));
                    if (text.empty()) return 0;
                    unsigned long sequence = 0;
                    std::string error;
                    NetworkSetStatus(state, cred::clipboard_write_text(text, sequence, error)
                        ? cred::ui::locale::Get(L"ui.copied") : W(error));
                    return 0;
                }
                case kNetworkToggle:
                    state->expanded = !state->expanded;
                    SetText(GetDlgItem(hwnd, kNetworkToggle), state->expanded ? cred::ui::locale::Get(L"ui.collapse") : cred::ui::locale::Get(L"ui.expand"));
                    SendMessageW(hwnd, WM_SIZE, 0, 0);
                    return 0;
                case kNetworkCopy:
                    NetworkCopy(state, false);
                    return 0;
                case kNetworkCopyAll:
                    NetworkCopy(state, true);
                    return 0;
                case kNetworkOpen:
                    NetworkOpen(hwnd, state);
                    return 0;
                case kNetworkClose:
                case IDCANCEL:
                    DestroyWindow(hwnd);
                    return 0;
                default:
                    break;
            }
            break;
        }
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

void ShowNetworkDialog(HWND owner, const std::string& owner_id,
                       const nlohmann::json& row) {
    NetworkDialogState state;
    state.owner_id = owner_id;
    state.endpoints = cred::network_endpoints(row);
    state.overview = cred::network_overview(row);
    RECT rc{};
    GetWindowRect(owner, &rc);
    std::wstring title = cred::ui::locale::Get(L"ui.network");
    if (!owner_id.empty()) title += L" - " + W(owner_id);
    // RunModal clamps to the owner's monitor while retaining the intended
    // content width for scrolling; do not clamp against the primary monitor.
    RunModal(owner, kNetworkClass, NetworkProc, title, &state, cred::ui::ModalOptions{{theme::Px(1040), theme::Px(720), rc.left+40, rc.top+30}, true, 0, 540, cred::ui::ModalDraftOwner::Host, 0, IDCANCEL});
}

}  // namespace cred::ui
