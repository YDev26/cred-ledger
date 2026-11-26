// Broker 的入口编排：先规范请求，再按需做 run 认证、HTTP binding 限制、grant 和固定操作分派。
// HTTP 的发送/脱敏交给 BrokerHttpUseCase；Git 只允许受限的 ls-remote，不接受任意 shell。
// 目录快照和审计是实际 I/O；审计追加当前尽力执行，不将失败解释为可靠送达或自动回滚。
#include "pipeline/L2-Common/L2_1-SnapshotQuery.h"
#include "pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.h"
#include "pipeline/L3_3-Proxy/L4_3_2-BrokerProtocol.h"
#include "pipeline/L1-Core/L1-Text.h"
#include <memory>
#include <string_view>
#include <stdexcept>
#include "pipeline/L3_3-Proxy/L4_3_2-Broker.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <set>
#include <string>
#include <vector>

#if defined(_WIN32)
#include <windows.h>
#include <wil/resource.h>
#include "pipeline/L2-Common/L2_2-ChildEnvironment.h"
#endif

#include "pipeline/L3_1-Credentials/L4_1_1-AuthResolver.h"
#include "pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.h"
#include "pipeline/L2-Common/L2_1-FolderAudit.h"
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include "pipeline/L2-Common/L2_1-FolderSupport.h"
#include "pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.h"
#include "pipeline/L3_3-Proxy/L4_3_1-ServiceApi.h"
#include "pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.h"
#include "pipeline/L3_2-Permissions/L4_2_1-Grants.h"
#include "pipeline/L3_2-Permissions/L4_2_1-Placements.h"
#include "pipeline/L2-Common/L2_2-Platform.h"

namespace cred {
namespace {

using Json = nlohmann::json;
using OrderedJson = nlohmann::ordered_json;

const std::set<std::string> kRequestFields = {
    "request_id", "run_id", "subject_type", "subject_id",
    "execution_node_id", "resource_type", "resource_id", "action",
    "operation_id", "input", "metadata_fields", "resource_revision", "auth"};

bool OperationRequiresAuth(const std::string& operation_id) {
    return operation_id == "git.ls_remote" || operation_id == "http.request";
}

using cred::broker_denial;

// 只构造不含原始请求/秘密的审计事件；当前调用不把追加失败升级为执行拒绝。
void Audit(const std::string& resource_id, const std::string& result,
           const std::string& note, const std::string& request_id = {},
           const std::string& run_id = {}, const std::string& grant_id = {},
           const std::string& event_id = {}, const std::string& service_id = {},
           const std::string& http_method = {}, const std::string& http_path = {},
           int http_status = 0, size_t bytes = 0,
           long long duration_ms = 0) {
    const auto event=broker_audit_event(resource_id,result,note,request_id,run_id,grant_id,event_id,service_id,http_method,http_path,http_status,bytes,duration_ms);
    std::string error;
    append_folder_audit("", event, error);
}


bool ParseHttpsRemote(const std::string& remote, std::string& host,
                      std::string& path) {
    host.clear();
    path.clear();
    if (remote.size() <= 8 || lower_ascii(remote.substr(0, 8)) != "https://") {
        return false;
    }
    const std::string rest = remote.substr(8);
    const size_t slash = rest.find('/');
    if (slash == std::string::npos || slash == 0) return false;
    const std::string authority = rest.substr(0, slash);
    if (authority.find('@') != std::string::npos) return false;

    // 只允许普通主机名和可选端口；避免把参数注入到 git 命令行。
    const size_t colon = authority.find(':');
    const std::string host_part = authority.substr(0, colon);
    if (host_part.empty()) return false;
    for (unsigned char c : host_part) {
        if (!(std::isalnum(c) || c == '.' || c == '-')) return false;
    }
    if (colon != std::string::npos) {
        const std::string port = authority.substr(colon + 1);
        if (port.empty() || port.size() > 5) return false;
        for (unsigned char c : port) {
            if (!std::isdigit(c)) return false;
        }
    }
    for (unsigned char c : rest) {
        if (c <= 0x20 || c >= 0x7f || c == '"' || c == '\'' || c == '\\') {
            return false;
        }
    }
    host = lower_ascii(host_part);
    path = rest.substr(slash);
    return !host.empty() && path.size() > 1;
}

bool HostAllowed(const FolderLoad& load, const AuthBinding& binding,
                 const std::string& host) {
    const std::string wanted = lower_ascii(host);
    const std::string bound = lower_ascii(binding.host);
    if (!bound.empty() && bound == wanted) return true;
    const FolderFile* credentials = find_entity_file(load, "credential", binding.key);
    const FolderRow* credential = find_current_row(credentials, binding.key);
    const auto service_id = credential ? field_raw(credential->obj, "service_id") : std::string();
    const FolderRow* service = credential
        ? find_current_row(find_entity_file(load, "service", service_id), service_id) : nullptr;
    if (!service) return false;
    const nlohmann::json& obj = service->obj;
    if (obj.contains("domains") && obj["domains"].is_array()) {
        for (const auto& item : obj["domains"]) {
            if (item.is_string() && lower_ascii(item.get<std::string>()) == wanted) {
                return true;
            }
        }
    }
    if (obj.contains("network") && obj["network"].is_object()) {
        const auto& network = obj["network"];
        if (network.contains("domains") && network["domains"].is_array()) {
            for (const auto& item : network["domains"]) {
                if (item.is_string() &&
                    lower_ascii(item.get<std::string>()) == wanted) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool ServiceIsCodeHost(const FolderLoad& load, const std::string& service_id) {
    const FolderFile* services = find_entity_file(load, "service", service_id);
    const FolderRow* service = find_current_row(services, service_id);
    if (!service) return false;
    const std::string kind = lower_ascii(field_raw(service->obj, "kind"));
    const std::string category = lower_ascii(field_raw(service->obj, "category"));
    return kind == "code-host" || category == "code-host";
}

#if defined(_WIN32)
struct GitRunResult {
    bool ok = false;
    std::string output;
    std::string error;
    bool truncated = false;
    bool timed_out = false;
    int exit_code = -1;
};

std::wstring MakeTempFile() {
    wchar_t dir[MAX_PATH + 1]{};
    if (GetTempPathW(MAX_PATH, dir) == 0) return {};
    wchar_t file[MAX_PATH + 1]{};
    if (GetTempFileNameW(dir, L"cred", 0, file) == 0) return {};
    return file;
}

bool WriteTextFileW(const std::wstring& path, const std::string& text) {
    wil::unique_hfile file(CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr,
                              CREATE_ALWAYS, FILE_ATTRIBUTE_TEMPORARY,
                              nullptr));
    if (!file) return false;
    DWORD written = 0;
    const bool ok = WriteFile(file.get(), text.data(),
                              static_cast<DWORD>(text.size()), &written,
                              nullptr) != 0;
    return ok && written == text.size();
}

std::string ReadTextFileW(const std::wstring& path, size_t cap,
                          bool& truncated) {
    truncated = false;
    wil::unique_hfile file(CreateFileW(path.c_str(), GENERIC_READ,
                              FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                              OPEN_EXISTING, FILE_ATTRIBUTE_TEMPORARY,
                              nullptr));
    if (!file) return {};
    LARGE_INTEGER size{};
    if (GetFileSizeEx(file.get(), &size) && size.QuadPart > static_cast<LONGLONG>(cap)) {
        truncated = true;
    }
    std::string text;
    char buffer[4096];
    DWORD read = 0;
    while (text.size() < cap &&
           ReadFile(file.get(), buffer, sizeof(buffer), &read, nullptr) && read > 0) {
        const size_t room = cap - text.size();
        text.append(buffer, std::min<size_t>(read, room));
    }
    return text;
}

void Redact(std::string& text, const std::string& secret) {
    if (secret.empty()) return;
    size_t pos = 0;
    while ((pos = text.find(secret, pos)) != std::string::npos) {
        text.replace(pos, secret.size(), "***");
        pos += 3;
    }
}

// 通过 askpass 环境传递口令，命令行只有用户名和 remote；临时脚本不写入口令值。
// 凭证仅进入本次子进程环境，父进程环境不变。
GitRunResult RunGitLsRemote(const std::string& remote,
                            const std::string& username,
                            const std::string& secret) {
    GitRunResult result;
    const std::wstring askpass = MakeTempFile();
    const std::wstring out_file = MakeTempFile();
    const std::wstring err_file = MakeTempFile();
    auto cleanup_files=wil::scope_exit([&] {
        for(const auto* path:{&askpass,&out_file,&err_file})
            if(!path->empty())DeleteFileW(path->c_str());
    });
    if (askpass.empty() || out_file.empty() || err_file.empty()) {
        result.error = "temp file unavailable";
        return result;
    }
    if (!WriteTextFileW(askpass,
                        "@echo off\r\necho %CRED_GIT_PASSWORD%\r\n")) {
        result.error = "askpass write failed";
        return result;
    }

    SECURITY_ATTRIBUTES sa{};
    sa.nLength = sizeof(sa);
    sa.bInheritHandle = TRUE;
    wil::unique_hfile out_handle(CreateFileW(out_file.c_str(), GENERIC_WRITE | GENERIC_READ,
                                    FILE_SHARE_READ | FILE_SHARE_WRITE, &sa,
                                    CREATE_ALWAYS, FILE_ATTRIBUTE_TEMPORARY,
                                    nullptr));
    wil::unique_hfile err_handle(CreateFileW(err_file.c_str(), GENERIC_WRITE | GENERIC_READ,
                                    FILE_SHARE_READ | FILE_SHARE_WRITE, &sa,
                                    CREATE_ALWAYS, FILE_ATTRIBUTE_TEMPORARY,
                                    nullptr));
    if (!out_handle || !err_handle) {
        out_handle.reset();
        err_handle.reset();
        result.error = "output file unavailable";
        return result;
    }

    std::wstring password = utf8_to_wide(secret);
    auto wipe_password=wil::scope_exit([&] { SecureZeroMemory(password.data(),password.size()*sizeof(wchar_t)); });
    ChildEnvironment environment;
    environment.Set(L"CRED_GIT_PASSWORD",password);
    environment.Set(L"GIT_ASKPASS",askpass);
    environment.Set(L"GIT_TERMINAL_PROMPT",L"0");
    environment.Set(L"GCM_INTERACTIVE",L"never");

    const std::string authed =
        "https://" + percent_encode_query(username) + "@" + remote.substr(8);
    std::wstring command = L"git -c credential.helper= ls-remote \"" +
        utf8_to_wide(authed) + L"\"";
    std::vector<wchar_t> buffer(command.begin(), command.end());
    buffer.push_back(L'\0');

    STARTUPINFOW si{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES;
    si.hStdOutput = out_handle.get();
    si.hStdError = err_handle.get();
    si.hStdInput = GetStdHandle(STD_INPUT_HANDLE);
    wil::unique_process_information pi;
    const BOOL created = CreateProcessW(nullptr, buffer.data(), nullptr,
                                        nullptr, TRUE, CREATE_NO_WINDOW | CREATE_UNICODE_ENVIRONMENT,
                                        const_cast<wchar_t*>(environment.data()), nullptr, &si, &pi);
    out_handle.reset();
    err_handle.reset();
    if (!created) {
        result.error = "git start failed";
    } else {
        const DWORD wait = WaitForSingleObject(pi.hProcess, 15000);
        if (wait == WAIT_TIMEOUT) {
            result.timed_out = true;
            TerminateProcess(pi.hProcess, 1);
            WaitForSingleObject(pi.hProcess, 5000);
            result.error = "git timeout";
        } else {
            DWORD code = 1;
            GetExitCodeProcess(pi.hProcess, &code);
            result.exit_code = static_cast<int>(code);
        }
        pi.reset();
    }

    bool output_truncated = false, error_truncated = false;
    result.output = ReadTextFileW(out_file, 64 * 1024, output_truncated);
    result.error = result.error.empty()
        ? ReadTextFileW(err_file, 16 * 1024, error_truncated)
        : result.error;
    // stderr 读取会重置自己的标志，不能抹掉 stdout 已被截断的事实。
    result.truncated = output_truncated || error_truncated;
    Redact(result.output, secret);
    Redact(result.error, secret);
    result.ok = result.exit_code == 0 && !result.timed_out;
    if (!result.ok && result.error.empty()) result.error = "git failed";

    // 正常路径在读取/脱敏后清零临时口令，再删除临时文件；子环境随作用域销毁。
    wipe_password.reset();
    cleanup_files.reset();
    return result;
}
#endif

bool ReadString(const Json& request, const char* field, bool required,
                std::string& out, std::string& error) {
    if (!request.contains(field) || request[field].is_null()) {
        if (required) {
            error = std::string("缺少 ") + field;
            return false;
        }
        return true;
    }
    if (!request[field].is_string()) {
        error = std::string(field) + " 必须是字符串";
        return false;
    }
    out = request[field].get<std::string>();
    if (required && out.empty()) {
        error = std::string(field) + " 不能为空";
        return false;
    }
    return true;
}

bool ReadRunId(const Json& request, std::string& out, std::string& error) {
    if (!request.contains("run_id") || request["run_id"].is_null()) {
        out.clear();
        return true;
    }
    if (!request["run_id"].is_string()) {
        error = "run_id 必须是字符串或 null";
        return false;
    }
    out = request["run_id"].get<std::string>();
    return true;
}

bool ReadStringArray(const Json& request, const char* field,
                     std::vector<std::string>& out, std::string& error) {
    out.clear();
    if (!request.contains(field) || request[field].is_null()) return true;
    if (!request[field].is_array()) {
        error = std::string(field) + " 必须是数组";
        return false;
    }
    for (const auto& item : request[field]) {
        if (!item.is_string() || item.get<std::string>().empty()) {
            error = std::string(field) + " 包含空值";
            return false;
        }
        out.push_back(item.get<std::string>());
    }
    return true;
}

// grant 已通过仍须核对凭证状态、code-host 服务、修订、placement 和远端主机。
// 只把限长且脱敏后的 refs 返回；真实 Git 进程和网络副作用从该分支开始。
OrderedJson HandleGitLsRemote(const BrokerConfig& config,
                              const std::string& request_id,
                              const GrantRequest& grant_request,
                              const Json& input,
                              const GrantDecision& decision,
                              const FolderLoad* preloaded) {
    if (grant_request.resource_type != "credential") {
        Audit(grant_request.resource_id, "denied", "resource-type",
              request_id, grant_request.run_id, decision.grant_id,
              decision.event_id);
        return broker_denial(request_id, "resource_not_supported", 13,
                    "git.ls_remote 只支持 credential", decision.grant_id,
                    decision.event_id);
    }
    if (!input.contains("remote") || !input["remote"].is_string()) {
        Audit(grant_request.resource_id, "denied", "bad-input",
              request_id, grant_request.run_id, decision.grant_id,
              decision.event_id);
        return broker_denial(request_id, "bad_input", 13,
                    "git.ls_remote 需要 input.remote", decision.grant_id,
                    decision.event_id);
    }
    const std::string remote = input["remote"].get<std::string>();
    if (remote.size() > 2048) {
        Audit(grant_request.resource_id, "denied", "bad-input",
              request_id, grant_request.run_id, decision.grant_id,
              decision.event_id);
        return broker_denial(request_id, "bad_input", 13, "remote 过长",
                    decision.grant_id, decision.event_id);
    }
    std::string host;
    std::string path;
    if (!ParseHttpsRemote(remote, host, path)) {
        Audit(grant_request.resource_id, "denied", "bad-input",
              request_id, grant_request.run_id, decision.grant_id,
              decision.event_id);
        return broker_denial(request_id, "bad_input", 13,
                    "remote 必须是 https://host/path 且不含 userinfo",
                    decision.grant_id, decision.event_id);
    }
    if (config.folder.empty()) {
        Audit(grant_request.resource_id, "denied", "folder-required",
              request_id, grant_request.run_id, decision.grant_id,
              decision.event_id);
        return broker_denial(request_id, "folder_required", 13,
                    "git.ls_remote 需要 --folder", decision.grant_id,
                    decision.event_id);
    }

    FolderLoad local_load;
    const FolderLoad* load_ptr = preloaded;
    if (!load_ptr) {
        local_load = load_folder(config.folder);
        load_ptr = &local_load;
    }
    if (!load_ptr->ok) {
        Audit(grant_request.resource_id, "denied", "folder-invalid",
              request_id, grant_request.run_id, decision.grant_id,
              decision.event_id);
        return broker_denial(request_id, "folder_unavailable", 13,
                    "凭证夹不可读", decision.grant_id, decision.event_id);
    }
    const FolderLoad& load = *load_ptr;
    const FolderFile* credentials = find_entity_file(load, "credential", grant_request.resource_id);
    const FolderRow* credential =
        find_current_row(credentials, grant_request.resource_id);
    if (!credential || !row_state_active(*credential)) {
        Audit(grant_request.resource_id, "denied", "credential-inactive",
              request_id, grant_request.run_id, decision.grant_id,
              decision.event_id);
        return broker_denial(request_id, "credential_not_found", 13,
                    "credential 不存在或不是 active", decision.grant_id,
                    decision.event_id);
    }
    const std::string service_id =
        field_raw(credential->obj, "service_id");
    if (!ServiceIsCodeHost(load, service_id)) {
        Audit(grant_request.resource_id, "denied", "service-not-code-host",
              request_id, grant_request.run_id, decision.grant_id,
              decision.event_id);
        return broker_denial(request_id, "service_not_code_host", 13,
                    "credential 的 service 不是 code-host", decision.grant_id,
                    decision.event_id);
    }
    if (!grant_request.resource_revision.empty() &&
        grant_request.resource_revision != std::to_string(credential->rev)) {
        Audit(grant_request.resource_id, "denied", "revision-mismatch",
              request_id, grant_request.run_id, decision.grant_id,
              decision.event_id);
        return broker_denial(request_id, "revision_mismatch", 13,
                    "resource_revision 与 credential rev 不一致",
                    decision.grant_id, decision.event_id);
    }
    const PlacementDecision placement =
        check_placement(load, grant_request.resource_id,
                        grant_request.execution_node_id);
    if (placement.enforce && !placement.allowed) {
        Audit(grant_request.resource_id, "denied", placement.code,
              request_id, grant_request.run_id, decision.grant_id,
              decision.event_id);
        return broker_denial(request_id, "placement_denied", 13,
                    "placement 不允许当前节点", decision.grant_id,
                    decision.event_id);
    }
    const AuthResolveResult auth =
        resolve_auth(load, "", grant_request.resource_id);
    if (!auth.ok || auth.binding.secret.empty()) {
        Audit(grant_request.resource_id, "denied", "unsupported-auth",
              request_id, grant_request.run_id, decision.grant_id,
              decision.event_id);
        return broker_denial(request_id, "unsupported_auth", 13,
                    "git.ls_remote 首版只支持 secret/token",
                    decision.grant_id, decision.event_id);
    }
    if (auth.binding.username.empty() ||
        !HostAllowed(load, auth.binding, host)) {
        Audit(grant_request.resource_id, "denied", "host-mismatch",
              request_id, grant_request.run_id, decision.grant_id,
              decision.event_id);
        return broker_denial(request_id, "host_mismatch", 13,
                    "remote host 不在 credential/service 允许范围",
                    decision.grant_id, decision.event_id);
    }

#if defined(_WIN32)
    const GitRunResult run = RunGitLsRemote(remote, auth.binding.username,
                                             auth.binding.secret);
    if (!run.ok) {
        Audit(grant_request.resource_id, "error",
              run.timed_out ? "timeout" : "exec-failed", request_id,
              grant_request.run_id, decision.grant_id, decision.event_id);
        return broker_denial(request_id, run.timed_out ? "timeout" : "exec_failed", 13,
                    run.timed_out ? "git ls-remote 超时" : "git ls-remote 失败",
                    decision.grant_id, decision.event_id);
    }
    Audit(grant_request.resource_id, "ok", "broker-exec", request_id,
          grant_request.run_id, decision.grant_id, decision.event_id);
    OrderedJson output;
    output["operation"] = "git.ls_remote";
    output["refs"] = run.output;
    output["truncated"] = run.truncated;
    return broker_success(request_id, decision.grant_id, decision.event_id,
                          decision.message, std::move(output));
#else
    return broker_denial(request_id, "unsupported_platform", 13,
                "git.ls_remote 仅在 Windows broker 实现", decision.grant_id,
                decision.event_id);
#endif
}

struct BrokerHttpEvidence {HttpModelEvidence model;bool model_limited=false;};
// 复用认证时选中的同一 binding ID 和 FolderLoad，防止重新选择另一条权限更宽的记录。
OrderedJson inspect_authenticated_http(const FolderLoad& auth_load,const BrokerAuthResult& auth_result,
    const Json& input,GrantRequest& grant_request,BrokerHttpEvidence& evidence,
    const std::function<OrderedJson(const std::string&,const std::string&)>& denied){
    if(grant_request.resource_type!="credential")return denied("resource_not_supported","http.request 只支持 credential");
        try {
            // 只定位认证选中的 ID；不重读文件、不重认证、不选择更宽松行。
            const FolderRow* binding=nullptr;
            bool ambiguous=false;
            for(const auto& file:auth_load.files)if(file.contract.identity=="ai-binding")
                for(const auto& row:file.current_rows)if(!row.deleted&&field_raw(row.obj,"id")==auth_result.binding_id) {
                    if(binding)ambiguous=true;binding=&row;
                }
            if(!auth_result.ok||!binding||ambiguous||field_raw(binding->obj,"state")!="active"||
               field_raw(binding->obj,"ai_id")!=auth_result.identity_id||
               auth_result.identity_id!=grant_request.subject_id||
               field_raw(binding->obj,"run_id")!=auth_result.run_id||
               auth_result.run_id!=grant_request.run_id||
               field_raw(binding->obj,"device_id")!=auth_result.device_id)
                return denied("binding_context_invalid","HTTP binding 认证上下文无效");
            evidence.model=inspect_http_model(input);
            if(!evidence.model.ok)return denied(evidence.model.code,evidence.model.message);
            const auto limits=check_http_binding_limits(binding->obj,auth_load,
                grant_request.resource_id,auth_result.device_id,evidence.model);
            if(!limits.allow)return denied(limits.code,limits.message);
            evidence.model_limited=limits.model_limited;
            if(evidence.model.kind==HttpModelKind::Known)grant_request.model=evidence.model.model;
        } catch (...) {return denied("http_policy_error","HTTP 策略检查失败");}
    return nullptr;
}

}  // namespace

// authority 与可信管理入口标志来自本地配置，不能由请求 JSON 自行提升。
OrderedJson HandleBrokerRequestInternal(
    const BrokerConfig& config, const nlohmann::json& request,
    const std::string& now, BrokerAuthState& auth_state,
    BrokerStreamSink* stream_sink) {
    const std::string request_id = json_string(request, "request_id");
    if (!request.is_object()) {
        return broker_denial(request_id, "usage", 2, "请求必须是 JSON 对象");
    }
    for (auto it = request.begin(); it != request.end(); ++it) {
        if (kRequestFields.find(it.key()) == kRequestFields.end()) {
            return broker_denial(request_id, "usage", 2, "请求含未知字段");
        }
    }
    if (request_id.empty()) {
        return broker_denial(request_id, "usage", 2, "缺少 request_id");
    }
    if (config.authority_id.empty() || config.authority_epoch < 0) {
        return broker_denial(request_id, "usage", 2, "broker authority 配置无效");
    }

    GrantRequest grant_request;
    grant_request.authority_id = config.authority_id;
    grant_request.authority_epoch = config.authority_epoch;
    grant_request.now = now;
    grant_request.trusted_management_entry = false;

    std::string error;
    if (!ReadString(request, "subject_type", true,
                    grant_request.subject_type, error) ||
        !ReadString(request, "subject_id", true, grant_request.subject_id,
                    error) ||
        !ReadString(request, "execution_node_id", true,
                    grant_request.execution_node_id, error) ||
        !ReadString(request, "resource_type", true,
                    grant_request.resource_type, error) ||
        !ReadString(request, "resource_id", true, grant_request.resource_id,
                    error) ||
        !ReadString(request, "action", true, grant_request.action, error) ||
        !ReadString(request, "resource_revision", false,
                    grant_request.resource_revision, error) ||
        !ReadRunId(request, grant_request.run_id, error) ||
        !ReadStringArray(request, "metadata_fields",
                         grant_request.metadata_fields, error)) {
        return broker_denial(request_id, "usage", 2, error);
    }

    if (grant_request.action != "proxy_exec") {
        Audit(grant_request.resource_id, "denied", "broker-action");
        return broker_denial(request_id, "broker_action_not_supported", 13,
                    "broker 只支持 proxy_exec");
    }
    if (!ReadString(request, "operation_id", true,
                    grant_request.operation_id, error)) {
        return broker_denial(request_id, "usage", 2, error);
    }

// 真实操作强制认证；require_run_auth 还能将该要求扩展到 mock 操作。
    const bool auth_required =
        config.require_run_auth ||
        OperationRequiresAuth(grant_request.operation_id);
    FolderLoad auth_load;
    const FolderLoad* auth_load_ptr = nullptr;
    BrokerAuthResult auth_result;
    if (auth_required) {
        if (config.folder.empty()) {
            Audit(grant_request.resource_id, "denied", "folder-required",
                  request_id, grant_request.run_id);
            return broker_denial(request_id, "folder_required", 13,
                        "run 认证需要 --folder");
        }
        auth_load = load_folder(config.folder);
        if (!auth_load.ok) {
            Audit(grant_request.resource_id, "denied", "folder-invalid",
                  request_id, grant_request.run_id);
            return broker_denial(request_id, "folder_unavailable", 13,
                        "凭证夹不可读");
        }
        int64_t now_epoch = 0;
        if (!parse_utc_rfc3339(now, now_epoch) || now_epoch <= 0) {
            return broker_denial(request_id, "usage", 2, "broker 当前时间非法");
        }
        auth_result = verify_broker_auth(
            auth_load, request, now_epoch, config.broker_id,
            config.auth_skew_seconds, config.run_ttl_seconds, auth_state);
        if (!auth_result.ok) {
            Audit(grant_request.resource_id, "denied", auth_result.code,
                  request_id, grant_request.run_id);
            return broker_denial(request_id, auth_result.code, 13,
                        auth_result.message);
        }
        auth_load_ptr = &auth_load;
    }

    nlohmann::json input = nlohmann::json::object();
    if (request.contains("input") && !request["input"].is_null()) {
        if (!request["input"].is_object()) {
            return broker_denial(request_id, "usage", 2, "input 必须是对象");
        }
        input = request["input"];
    }

    BrokerHttpEvidence evidence;
    const auto policy_denied = [&](const std::string& code, const std::string& message) {
        Audit(grant_request.resource_id,"denied",code,request_id,grant_request.run_id);
        return broker_denial(request_id,code,13,message);
    };
    if(grant_request.operation_id=="http.request"){
        const auto denied=inspect_authenticated_http(auth_load,auth_result,input,grant_request,evidence,policy_denied);
        if(!denied.is_null())return denied;
    }

// 认证证明“是谁”，grant 再判“可做什么”；两者不能互相替代或跨请求缓存允许结果。
    const GrantStore store = load_grants(config.grants);
    const GrantPolicy policy;
    const GrantDecision decision =
        evaluate_grants(store, grant_request, policy);
    if (!decision.allow) {
        Audit(grant_request.resource_id, "denied", decision.code);
        return broker_denial(request_id, decision.code, decision.exit_code,
                    decision.message, decision.grant_id, decision.event_id);
    }

    if (grant_request.operation_id == "http.request") {
        if (!auth_load_ptr) {
            Audit(grant_request.resource_id, "denied", "folder-required",
                  request_id, grant_request.run_id, decision.grant_id,
                  decision.event_id);
            return broker_denial(request_id, "folder_required", 13,
                        "http.request 需要 --folder", decision.grant_id,
                        decision.event_id);
        }
        bool require_model_wire_check=evidence.model_limited;
        try {
            const Grant* selected=nullptr;
            for(const auto& grant:store.grants)
                if(grant.issue.id==decision.grant_id&&grant.issue.event_id==decision.event_id) {
                    if(selected)return policy_denied("http_policy_error","HTTP grant 上下文无效");
                    selected=&grant;
                }
            if(!selected)return policy_denied("http_policy_error","HTTP grant 上下文无效");
            require_model_wire_check=require_model_wire_check||!selected->issue.constraints.models.empty();
            // 派生副本仅补媒体类型，原 request/HMAC 与 body 字节保持。
            if(evidence.model.add_json_content_type) {
                if(!input.contains("headers")||input["headers"].is_null())input["headers"]=Json::object();
                input["headers"]["Content-Type"]="application/json";
            }
        } catch (...) {return policy_denied("http_policy_error","HTTP 策略检查失败");}
// transport 和依赖在同步 Execute 返回前有效；不会把外部 allow=true 直接暴露为发送接口。
        WinHttpTransport local_transport;
        const BrokerHttpUseCase::Environment environment{config.http_proxy,
            config.http_transport?*config.http_transport:local_transport,
            []{return GetTickCount64();},[](const FolderAuditEvent& event){std::string error;append_folder_audit("",event,error);}};
        return BrokerHttpUseCase::Execute(environment,request_id,grant_request,input,
            decision,*auth_load_ptr,stream_sink,require_model_wire_check);
    }

    if (grant_request.operation_id == "git.ls_remote") {
        return HandleGitLsRemote(config, request_id, grant_request, input,
                                 decision, auth_load_ptr);
    }

    OrderedJson output;
    if (grant_request.operation_id == "mock.status") {
        output["broker"] = "ok";
        output["operation"] = "mock.status";
    } else if (grant_request.operation_id == "mock.echo") {
        if (!input.contains("text") || !input["text"].is_string()) {
            Audit(grant_request.resource_id, "denied", "bad-input");
            return broker_denial(request_id, "bad_input", 13,
                        "mock.echo 需要 input.text");
        }
        const std::string text = input["text"].get<std::string>();
        if (text.size() > 512) {
            Audit(grant_request.resource_id, "denied", "bad-input");
            return broker_denial(request_id, "bad_input", 13,
                        "mock.echo 输入过长");
        }
        output["text"] = text;
    } else {
        Audit(grant_request.resource_id, "denied", "unknown-operation");
        return broker_denial(request_id, "unknown_operation", 13,
                    "operation_id 不在 broker 白名单");
    }

    Audit(grant_request.resource_id, "ok", "broker-exec");
    return broker_success(request_id, decision.grant_id, decision.event_id,
                          decision.message, std::move(output));
}

nlohmann::ordered_json handle_broker_request(
    const BrokerConfig& config, const nlohmann::json& request,
    const std::string& now, BrokerAuthState& auth_state) {
    return HandleBrokerRequestInternal(config, request, now, auth_state,
                                       nullptr);
}

nlohmann::ordered_json handle_broker_request_stream(
    const BrokerConfig& config, const nlohmann::json& request,
    const std::string& now, BrokerAuthState& auth_state,
    BrokerStreamSink& sink) {
    return HandleBrokerRequestInternal(config, request, now, auth_state, &sink);
}

}  // namespace cred
