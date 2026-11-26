// 服务 API 专用模态编辑器：复用字段控件/类型转换，组装候选 service.api，再用正式解析器验证。
// 只读取传入 service 与其 HTTPS endpoint；校验不发探测请求，也不读取 credential secret。
// 保存经调用方 EditorSave 回调提交修订，成功后返回完整候选；取消/失败不把草稿当已保存结果。
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L2-Common/L2_3-FolderDialogs.h"
#include "pipeline/L2-Common/L2_3-UiDialogSupport.h"
#include "pipeline/L3_3-Proxy/L4_3_1-ServiceApi.h"
#include "pipeline/L2-Common/L2_3-WorkspaceFields.h"

namespace cred::ui {
namespace {
using namespace dialog;

// ---------------- service API profile dialog ----------------

constexpr wchar_t kServiceApiClass[] = L"CredLedgerServiceApiDialog";
constexpr int kServiceApiEndpoint = 12501;
constexpr int kServiceApiAuth = 12502;
constexpr int kServiceApiHeader = 12503;
constexpr int kServiceApiScheme = 12504;
constexpr int kServiceApiQuery = 12505;
constexpr int kServiceApiPaths = 12506;
constexpr int kServiceApiHeaders = 12507;
constexpr int kServiceApiMaxRequest = 12508;
constexpr int kServiceApiMaxResponse = 12509;
constexpr int kServiceApiTimeout = 12510;
constexpr int kServiceApiPreset = 12511;
constexpr int kServiceApiValidate = 12512;
constexpr int kServiceApiSave = 12513;
constexpr int kServiceApiCancel = 12514;
constexpr int kServiceApiMethodBase = 12520;
constexpr int kServiceApiSummary = 12530;
constexpr int kServiceApiNote = 12531;

struct ServiceApiEndpoint {
    std::string id;
    std::string url;
    std::string base_path;
};

struct ApiFieldBinding {
    ContractField field;
    HWND control;
    nlohmann::json initial;
    bool auth;
};

// service 和 save_callback 仅在同步 RunModal 期间借用；result 拥有成功候选副本。
struct ServiceApiDialogState {
    EditorSave save_callback;
    const cred::FolderRow* service = nullptr;
    std::vector<ServiceApiEndpoint> endpoints;
    std::vector<ApiFieldBinding> fields;
    HWND endpoint = nullptr;
    HWND auth = nullptr;
    HWND header = nullptr;
    HWND scheme = nullptr;
    HWND query = nullptr;
    HWND paths = nullptr;
    HWND headers = nullptr;
    HWND max_request = nullptr;
    HWND max_response = nullptr;
    HWND timeout = nullptr;
    HWND summary = nullptr;
    HWND note = nullptr;
    HWND method[5] = {};
    HWND preset = nullptr;
    HWND validate = nullptr;
    HWND save = nullptr;
    HWND cancel = nullptr;
    nlohmann::json result;
    bool success = false;
};

const char* const kServiceAuthModels[] = {
    "bearer", "header", "query", "basic", "none"};
const std::vector<std::wstring> kServiceAuthLabels = {
    L"Bearer", L"Header", L"Query", L"Basic", L"None"};
const char* const kServiceMethods[] = {
    "GET", "POST", "PUT", "PATCH", "DELETE"};

std::string EndpointBasePath(const std::string& url) {
    const size_t scheme = url.find("://");
    if (scheme == std::string::npos) return {};
    const size_t slash = url.find('/', scheme + 3);
    if (slash == std::string::npos) return {};
    std::string path = url.substr(slash);
    while (!path.empty() && path.back() == '/') path.pop_back();
    return path;
}

int SelectedEndpoint(const ServiceApiDialogState* state) {
    if (!state) return -1;
    const int index = static_cast<int>(
        SendMessageW(state->endpoint, CB_GETCURSEL, 0, 0));
    return index >= 0 && static_cast<size_t>(index) < state->endpoints.size()
               ? index
               : -1;
}

void SetApiControls(ServiceApiDialogState* state, const nlohmann::json& api) {
    if (!state || !api.is_object()) return;
    const std::string endpoint_id = api.value("endpoint_id", "");
    for (size_t i = 0; i < state->endpoints.size(); ++i) {
        if (state->endpoints[i].id == endpoint_id) {
            SendMessageW(state->endpoint, CB_SETCURSEL,
                         static_cast<WPARAM>(i), 0);
            break;
        }
    }
    const nlohmann::json auth = api.value("auth", nlohmann::json::object());
    for (const auto& binding : state->fields) {
        const auto& source = binding.auth ? auth : api;
        const auto found = source.find(binding.field.key);
        SetContractFieldValue(binding.control, binding.field,
            {{binding.field.key, found == source.end() ? binding.initial : *found}});
    }
    for (int i = 0; i < 5; ++i) {
        Button_SetCheck(state->method[i], BST_UNCHECKED);
    }
    for (const auto& method : api.value("allowed_methods",
                                        nlohmann::json::array())) {
        if (!method.is_string()) continue;
        for (int i = 0; i < 5; ++i) {
            if (method.get<std::string>() == kServiceMethods[i]) {
                Button_SetCheck(state->method[i], BST_CHECKED);
            }
        }
    }
}

// 先从控件按声明类型转换，再要求 endpoint、方法及路径；这里固定禁私网，不是通用授权设置。
bool BuildServiceApi(ServiceApiDialogState* state, nlohmann::json& api,
                     std::string& error) {
    const int endpoint_index = SelectedEndpoint(state);
    if (endpoint_index < 0) {
        error = "请选择 HTTPS endpoint";
        return false;
    }
    api = nlohmann::json::object();
    api["endpoint_id"] = state->endpoints[endpoint_index].id;
    for (const auto& binding : state->fields) {
        const auto converted = ReadContractFieldValue(binding.control, binding.field, nlohmann::json::object());
        if (!converted.ok) { error = binding.field.key + ": " + converted.error; return false; }
        if (binding.field.type == "integer" && converted.value.get<long long>() <= 0) {
            error = binding.field.key + " 必须是正整数"; return false;
        }
        auto& target = binding.auth ? api["auth"] : api;
        target[binding.field.key] = converted.value;
    }
    std::vector<std::string> methods;
    for (int i = 0; i < 5; ++i) {
        if (Button_GetCheck(state->method[i]) == BST_CHECKED) {
            methods.push_back(kServiceMethods[i]);
        }
    }
    if (methods.empty()) {
        error = "至少选择一个方法";
        return false;
    }
    api["allowed_methods"] = methods;
    if (api["allowed_path_prefixes"].empty()) {
        error = "至少填写一个路径前缀";
        return false;
    }
    if (api["allowed_request_headers"].empty()) api.erase("allowed_request_headers");
    api["allow_private_network"] = false;
    return true;
}

// 布局使用逻辑尺寸再转换 DPI，内容高度交给模态滚动容器；不将像素直接写回业务配置。
void LayoutServiceApiDialog(HWND hwnd, ServiceApiDialogState* state) {
    if (!state) return;
    RECT rc{};
    theme::ClientRect(hwnd, &rc);
    const int width = std::max(1, theme::Logical(rc.right));
    RECT viewport{};GetClientRect(hwnd,&viewport);
    const int height = std::max(500, theme::Logical(viewport.bottom));
    const int margin = 12;
    int y = margin;
    theme::Move(state->summary, margin, y, width - 2 * margin, 24);
    y += 30;
    theme::Move(GetDlgItem(hwnd,kServiceApiEndpoint+100),margin,y,90,26);
    theme::Move(state->endpoint, margin + 90, y, width - 2 * margin - 90, 200);
    y += 30;
    theme::Move(GetDlgItem(hwnd,kServiceApiAuth+100),margin,y,90,26);
    theme::Move(state->auth, margin + 90, y, 180, 200);
    theme::Move(state->header, margin + 280, y, 120, 26);
    theme::Move(state->scheme, margin + 410, y, 100, 26);
    theme::Move(state->query, margin + 520, y, 120, 26);
    y += 30;
    for (int i = 0; i < 5; ++i) {
        theme::Move(state->method[i], margin + i * 82, y, 78, 26);
    }
    y += 32;
    for(const auto& binding:state->fields)if(binding.control==state->paths||binding.control==state->headers){
        WorkspaceContract row;row.fields={binding.field};
        const int id=GetDlgCtrlID(binding.control),height=binding.control==state->paths?78:58;
        const int next=LayoutContractFields(hwnd,row,{{binding.field.key,id,id+100}},margin,y,width-2*margin,56);
        RECT edit{};GetWindowRect(binding.control,&edit);MapWindowPoints(HWND_DESKTOP,hwnd,reinterpret_cast<POINT*>(&edit),2);
        theme::Move(binding.control,theme::Logical(edit.left),y,theme::Logical(edit.right-edit.left),height);
        y=std::max(next,y+height+8);
    }
    theme::Move(GetDlgItem(hwnd,kServiceApiMaxRequest+100),margin,y,90,26);
    theme::Move(state->max_request, margin + 90, y, 100, 26);
    theme::Move(state->max_response, margin + 260, y, 100, 26);
    theme::Move(state->timeout, margin + 430, y, 70, 26);
    y += 34;
    const int note_height=std::max(76,static_cast<int>(theme::MeasureText(state->note,width-2*margin).cy));
    theme::Move(state->note, margin, y, width - 2 * margin, note_height);
    const int bottom=controls::LayoutButtons(hwnd,{kServiceApiPreset,kServiceApiValidate,kServiceApiSave,kServiceApiCancel},
        margin,std::max(y+note_height+12,height-80),width-2*margin,4);
    SetModalContentHeight(hwnd,bottom+margin);
}

// 输入事件只更新草稿；验证和保存共用同一候选解析分支，区别在是否调用写入回调。
LRESULT CALLBACK ServiceApiProc(HWND hwnd, UINT msg, WPARAM wParam,
                                LPARAM lParam) {
    cred::ui::theme::DpiScope dpi(hwnd,msg);
    auto* state = reinterpret_cast<ServiceApiDialogState*>(
        GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    if (msg == WM_CREATE) {
        auto* created = reinterpret_cast<ServiceApiDialogState*>(
            reinterpret_cast<CREATESTRUCTW*>(lParam)->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA,
                          reinterpret_cast<LONG_PTR>(created));
        auto* s = created;
        auto field = [&](int id, const char* key, const char* type,
                         const nlohmann::json& initial, bool auth = false, DWORD style = 0) {
            ContractField projection;
            projection.key = key; projection.type = type;
            projection.access = "editable";
            const wchar_t* label=id==kServiceApiAuth?L"ui.authentication":id==kServiceApiPaths?L"ui.path_prefix":
                id==kServiceApiHeaders?L"ui.headers":id==kServiceApiMaxRequest?L"ui.limits_timeout":nullptr;
            if(label)projection.label.chinese=cred::wide_to_utf8(locale::Get(label));
            if (id == kServiceApiAuth) projection.options.assign(kServiceAuthModels, kServiceAuthModels + 5);
            // 共用主编辑器的控件和转换；嵌套路径与紧凑布局仍由此业务表单指定。
            CreateContractField(hwnd, projection, {key, id, id + 100}, style);
            if(!label)ShowWindow(GetDlgItem(hwnd, id + 100), SW_HIDE);
            const auto control = GetDlgItem(hwnd, id);
            auto fallback = initial;
            if (auth && id != kServiceApiAuth) fallback = "";
            if (id == kServiceApiHeaders) fallback = nlohmann::json::array();
            s->fields.push_back({projection, control, fallback, auth});
            SetContractFieldValue(control, projection, {{key, initial}});
            return control;
        };
        std::wstring summary_text =
            cred::ui::locale::Get(L"ui.service_04b81e2b") + W(cred::field_raw(s->service->obj, "id")) + L" / " +
            W(cred::field_raw(s->service->obj, "name"));
        s->summary = controls::Label(hwnd, kServiceApiSummary, summary_text);
        controls::Label(hwnd,kServiceApiEndpoint+100,locale::Get(L"ui.endpoint"));
        s->endpoint = controls::Create(hwnd, WC_COMBOBOXW, L"", kServiceApiEndpoint,
            WS_VISIBLE | WS_TABSTOP | CBS_DROPDOWNLIST | WS_VSCROLL);
        std::vector<std::wstring> endpoint_labels;
        for (const auto& endpoint : s->endpoints)
            endpoint_labels.push_back(W(endpoint.id) + L" — " + W(endpoint.url));
        controls::SetChoices(s->endpoint, endpoint_labels, s->endpoints.empty() ? -1 : 0);
        s->auth = field(kServiceApiAuth, "model", "enum", "bearer", true);
        controls::SetChoices(s->auth, kServiceAuthLabels, 0);
        s->header = field(kServiceApiHeader, "header", "string", "Authorization", true);
        s->scheme = field(kServiceApiScheme, "scheme", "string", "Bearer", true);
        s->query = field(kServiceApiQuery, "query_param", "string", "", true);
        SendMessageW(s->header, EM_SETCUEBANNER, TRUE,
                     reinterpret_cast<LPARAM>(L"Header"));
        SendMessageW(s->scheme, EM_SETCUEBANNER, TRUE,
                     reinterpret_cast<LPARAM>(L"Scheme"));
        SendMessageW(s->query, EM_SETCUEBANNER, TRUE,
                     reinterpret_cast<LPARAM>(cred::ui::locale::Get(L"ui.query_parameters")));
        for (int i = 0; i < 5; ++i) {
            s->method[i] = controls::Create(hwnd, L"BUTTON", W(kServiceMethods[i]),
                kServiceApiMethodBase + i, WS_VISIBLE | BS_AUTOCHECKBOX | WS_TABSTOP);
        }
        Button_SetCheck(s->method[0], BST_CHECKED);
        Button_SetCheck(s->method[1], BST_CHECKED);
        s->paths = field(kServiceApiPaths, "allowed_path_prefixes", "string_list", nlohmann::json::array(),
            false, ES_MULTILINE | ES_AUTOVSCROLL | ES_WANTRETURN | WS_VSCROLL);
        s->headers = field(kServiceApiHeaders, "allowed_request_headers", "string_list",
            nlohmann::json::array({"Accept", "Content-Type"}), false, ES_MULTILINE | ES_AUTOVSCROLL | WS_VSCROLL);
        s->max_request = field(kServiceApiMaxRequest, "max_request_bytes", "integer", 262144);
        s->max_response = field(kServiceApiMaxResponse, "max_response_bytes", "integer", 4194304);
        s->timeout = field(kServiceApiTimeout, "timeout_seconds", "integer", 120);
        SendMessageW(s->max_request, EM_SETCUEBANNER, TRUE,
                     reinterpret_cast<LPARAM>(cred::ui::locale::Get(L"ui.request_bytes")));
        SendMessageW(s->max_response, EM_SETCUEBANNER, TRUE,
                     reinterpret_cast<LPARAM>(cred::ui::locale::Get(L"ui.response_bytes")));
        SendMessageW(s->timeout, EM_SETCUEBANNER, TRUE,
                     reinterpret_cast<LPARAM>(cred::ui::locale::Get(L"ui.timeout_seconds")));
        s->note = controls::Label(hwnd, kServiceApiNote,
            cred::ui::locale::Get(L"ui.only_service_api_changes_no_secret_is_read_or_written_it_executes_on_the"));
        s->preset = controls::Button(hwnd, kServiceApiPreset, cred::ui::locale::Get(L"ui.openai_compatible_preset"));
        s->validate = controls::Button(hwnd, kServiceApiValidate, cred::ui::locale::Get(L"ui.validate"));
        s->save = controls::Button(hwnd, kServiceApiSave, cred::ui::locale::Get(L"ui.save"), true);
        s->cancel = controls::Button(hwnd, kServiceApiCancel, cred::ui::locale::Get(L"ui.cancel"));

        const nlohmann::json api =
            s->service->obj.value("api", nlohmann::json::object());
        if (api.is_object() && !api.empty()) {
            SetApiControls(s, api);
        } else {
            // 新 API：只给安全默认；路径让用户点预设或明确填写。
            SetText(s->header, L"Authorization");
            SetText(s->scheme, L"Bearer");
            SetText(s->paths, L"");
        }
        if (s->endpoints.empty()) {
            SetText(s->note, cred::ui::locale::Get(L"ui.this_service_has_no_https_endpoint_cannot_configure_api"));
            EnableWindow(s->save, FALSE);
            EnableWindow(s->preset, FALSE);
        }
        LayoutServiceApiDialog(hwnd, s);
        return 0;
    }
    if (msg == WM_SIZE) {
        if (state) LayoutServiceApiDialog(hwnd, state);
        return 0;
    }
    if (msg == WM_COMMAND) {
        if (!state) return 0;
        if (LOWORD(wParam) == IDOK) {
            SendMessageW(hwnd, WM_COMMAND, kServiceApiSave, 0);
            return 0;
        }
        if (LOWORD(wParam) == IDCANCEL) {
            DestroyWindow(hwnd);
            return 0;
        }
        switch (LOWORD(wParam)) {
        case kServiceApiPreset: {
            const int endpoint_index = SelectedEndpoint(state);
            if (endpoint_index < 0) return 0;
            nlohmann::json api = cred::OpenAiCompatibleApi(
                state->endpoints[endpoint_index].id,
                state->endpoints[endpoint_index].base_path);
            SetApiControls(state, api);
            return 0;
        }
        case kServiceApiValidate:
        case kServiceApiSave: {
            nlohmann::json api;
            std::string error;
            if (!BuildServiceApi(state, api, error)) {
                SetText(state->note, cred::ui::locale::Get(L"ui.please_correct") + W(error));
                return 0;
            }
            nlohmann::json candidate = state->service->obj;
            candidate["api"] = api;
// 调用生产 ServiceApi 解析器，避免 UI 维护第二套“看起来合法”的端点/认证规则。
            const cred::ServiceApiResult result =
                cred::parse_service_api(candidate, cred::FolderLoad{});
            if (!result.ok) {
                SetText(state->note, cred::ui::locale::Get(L"ui.please_correct") + W(result.code + " " + result.message));
                return 0;
            }
            if (LOWORD(wParam) == kServiceApiValidate) {
                SetText(state->note, cred::ui::locale::Get(L"ui.valid_configuration_validation_sends_no_network_request_save_to_apply"));
                return 0;
            }
            if(state->save_callback){const auto error=state->save_callback(candidate);if(!error.empty()){SetText(state->note,W(error));return 0;}}
            state->result = std::move(candidate);
            state->success = true;
            DestroyWindow(hwnd);
            return 0;
        }
        case kServiceApiCancel:
            DestroyWindow(hwnd);
            return 0;
        default:
            break;
        }
        return 0;
    }
    if (msg == WM_CLOSE) {
        DestroyWindow(hwnd);
        return 0;
    }
    if (msg == WM_DESTROY) {
        SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

}  // namespace

using dialog::W;

// service 引用须活过模态调用；updated 只在 success=true 时赋值，失败保持调用方旧对象。
bool ShowServiceApiDialog(HWND owner,const cred::FolderRow& service,nlohmann::json& updated,const EditorSave& save){
    ServiceApiDialogState state;state.save_callback=save;
    state.service = &service;
    if (service.obj.contains("network") &&
        service.obj["network"].is_object() &&
        service.obj["network"].contains("endpoints") &&
        service.obj["network"]["endpoints"].is_array()) {
        for (const auto& endpoint :
             service.obj["network"]["endpoints"]) {
            if (!endpoint.is_object()) continue;
            const std::string kind = endpoint.value("kind", "");
            const std::string url = endpoint.value("url", "");
            const std::string id = endpoint.value("id", "");
            if (kind != "url" || id.empty() ||
                url.rfind("https://", 0) != 0) {
                continue;
            }
            state.endpoints.push_back(
                {id, url, EndpointBasePath(url)});
        }
    }
    RECT rc{};
    GetWindowRect(owner, &rc);
    RunModal(owner, kServiceApiClass, ServiceApiProc, cred::ui::locale::Get(L"ui.configure_api"), &state, cred::ui::ModalOptions{{theme::Px(800), theme::Px(600), rc.left + 40, rc.top + 40}, true, 0, 500, cred::ui::ModalDraftOwner::Host, 12513, 12514});
    if (!state.success) return false;
    updated = state.result;
    return true;
}

}  // namespace cred::ui
