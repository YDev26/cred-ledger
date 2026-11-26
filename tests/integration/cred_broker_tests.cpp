// Broker 入口的合成整合测试：授权事件、HMAC/run、固定操作、审计与 Git 分支拒绝顺序。
// 真实 Git 执行被 CMake 指定的 fake_git 替代，样例 HTTPS 地址不发外网；PATH 和审计目录仅临时改到夹具。
// 成功与拒绝都检查 code/exit_code/追踪字段，敏感哨兵不得进入响应或审计。
// main 在普通结束时恢复环境并删除临时根；各组独立重建目录避免坏行污染后续用例。
// 独立测试：临时 grants/audit + 虚构 ID，不读取真实凭证。

#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <nlohmann/json.hpp>

#include "pipeline/L3_3-Proxy/L4_3_2-Broker.h"
#include "pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.h"
#include "pipeline/L2-Common/L2_1-FolderAudit.h"
#include "pipeline/L2-Common/L2_1-FolderSupport.h"

#ifndef FAKE_GIT_DIR
#define FAKE_GIT_DIR ""
#endif

namespace {

int g_failures = 0;
std::filesystem::path g_root;

#define CHECK(condition)                                                     \
    do {                                                                     \
        if (!(condition)) {                                                  \
            std::cerr << "FAIL " << __FILE__ << ":" << __LINE__ << "  "      \
                      << #condition << "\n";                                 \
            ++g_failures;                                                    \
        }                                                                    \
    } while (0)

std::wstring get_env(const wchar_t* name) {
    wchar_t buffer[4096] = {0};
    const DWORD size = GetEnvironmentVariableW(
        name, buffer, static_cast<DWORD>(std::size(buffer)));
    return size == 0 ? std::wstring() : std::wstring(buffer, size);
}

std::filesystem::path write_grants(const std::string& name,
                                   const std::vector<nlohmann::json>& rows) {
    const std::filesystem::path path = g_root / (name + ".jsonl");
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    for (const nlohmann::json& row : rows) out << row.dump() << "\n";
    return path;
}

void write_text(const std::filesystem::path& path, const std::string& text) {
    std::filesystem::create_directories(path.parent_path());
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    out << text;
}

void write_contract(const std::filesystem::path& folder,
                    const std::string& file, const std::string& label,
                    const std::string& identity,
                    const std::vector<std::string>& secrets = {},
                    const nlohmann::json& auth = nullptr) {
    nlohmann::ordered_json c;
    c["v"] = 1;
    c["kind"] = "folder-contract";
    c["file"] = file;
    c["label"] = label;
    c["identity"] = identity;
    c["key_fields"] = {"id"};
    c["secret_fields"] = secrets;
    c["hidden_fields"] = {"v", "entity", "op", "origin"};
    c["readonly_fields"] = {"created", "updated_ts", "rev"};
    if (!auth.is_null()) c["auth"] = auth;
    std::ofstream out(folder / "folder-contract.jsonl",
                      std::ios::binary | std::ios::app);
    out << c.dump() << "\n";
}

// 构造完整身份→binding→credential→service→placement 链，使用虚构 key/token 供真实校验器消费。
std::filesystem::path make_git_folder() {
    const std::filesystem::path folder = g_root / "git-folder";
    std::error_code ec;
    std::filesystem::remove_all(folder, ec);
    std::filesystem::create_directories(folder, ec);
    write_contract(folder, "services.jsonl", "Services", "service");
    write_contract(folder, "credentials.jsonl", "Credentials", "credential",
                   {"secret"},
                   {{"host_field", "host"},
                    {"username_field", "username"},
                    {"secret_field", "secret"}});
    write_contract(folder, "placements.jsonl", "Placements", "placement");
    write_contract(folder, "ai-identities.jsonl", "AI", "ai-identity",
                   {"auth_key"});
    write_contract(folder, "ai-bindings.jsonl", "Bindings", "ai-binding",
                   {"auth_key"});
    write_contract(folder, "devices.jsonl", "Devices", "device");

    const nlohmann::json service = {
        {"id", "svc-code"},
        {"name", "Code Host"},
        {"kind", "code-host"},
        {"category", "code-host"},
        {"domains", {"git.example.com"}},
        {"state", "active"},
        {"rev", 1},
        {"op", "create"}};
    const nlohmann::json credential = {
        {"id", "cred-git"},
        {"kind", "token"},
        {"host", "git.example.com"},
        {"username", "bot"},
        {"secret", "FAKE-GIT-MARKER-9137"},
        {"service_id", "svc-code"},
        {"state", "active"},
        {"rev", 1},
        {"op", "create"}};
    const nlohmann::json placement = {
        {"id", "pl-git"},
        {"credential_id", "cred-git"},
        {"device_id", "seoul-02"},
        {"usable_on", {"seoul-02"}},
        {"backup_only", nlohmann::json::array()},
        {"state", "present"},
        {"rev", 1},
        {"op", "create"}};
    const nlohmann::json identity = {
        {"id", "ai-test"},
        {"name", "AI Test"},
        {"state", "active"},
        {"allowed_devices", {"seoul-02"}},
        {"capabilities", {"proxy_exec"}},
        {"auth_key", "FAKE-AUTH-KEY-9137"},
        {"rev", 1},
        {"op", "create"}};
    const nlohmann::json binding = {
        {"id", "bind-test"},
        {"ai_id", "ai-test"},
        {"device_id", "seoul-02"},
        {"run_id", "run-1"},
        {"profile", "use_only"},
        {"scope", "explicit"},
        {"resource_ids", {"cred-git"}},
        {"operation_ids", {"git.ls_remote", "mock.status"}},
        {"expires_at", "2027-12-31T00:00:00Z"},
        {"state", "active"},
        {"rev", 1},
        {"op", "create"}};
    const nlohmann::json device = {
        {"id", "seoul-02"},
        {"name", "seoul-02"},
        {"state", "active"},
        {"rev", 1},
        {"op", "create"}};

    write_text(folder / "services.jsonl", service.dump() + "\n");
    write_text(folder / "credentials.jsonl", credential.dump() + "\n");
    write_text(folder / "placements.jsonl", placement.dump() + "\n");
    write_text(folder / "ai-identities.jsonl", identity.dump() + "\n");
    write_text(folder / "ai-bindings.jsonl", binding.dump() + "\n");
    write_text(folder / "devices.jsonl", device.dump() + "\n");
    return folder;
}

bool audit_contains(const std::string& needle) {
    std::ifstream in(cred::folder_audit_path(), std::ios::binary);
    std::string line;
    while (std::getline(in, line)) {
        if (line.find(needle) != std::string::npos) return true;
    }
    return false;
}

void set_row_field(const std::filesystem::path& folder,
                   const std::string& file, const std::string& id,
                   const std::string& field, const nlohmann::json& value) {
    std::ifstream in(folder / file, std::ios::binary);
    std::vector<nlohmann::json> rows;
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        nlohmann::json row = nlohmann::json::parse(line, nullptr, false);
        if (row.is_discarded()) continue;
        if (row.value("id", "") == id) row[field] = value;
        rows.push_back(row);
    }
    std::ofstream out(folder / file, std::ios::binary | std::ios::trunc);
    for (const auto& row : rows) out << row.dump() << "\n";
}

// 复用生产签名规范和 HMAC，但只签夹具请求；每个预期独立调用使用不同 nonce。
nlohmann::json sign_request(nlohmann::json request, const std::string& key,
                            const std::string& now,
                            const std::string& nonce =
                                "nonce-0123456789abcdef0123456789") {
    int64_t timestamp = 0;
    if (!cred::parse_utc_rfc3339(now, timestamp)) {
        CHECK(false);
        return request;
    }
    request.erase("auth");
    request["auth"] = {{"version", 1},
                       {"timestamp", timestamp},
                       {"nonce", nonce},
                       {"audience", "CredLedgerBroker"}};
    std::string proof;
    std::string error;
    if (!cred::hmac_sha256_hex(key, cred::broker_auth_message(request),
                               proof, error)) {
        CHECK(false);
        return request;
    }
    request["auth"]["proof"] = proof;
    return request;
}

nlohmann::json base_issue(const std::string& id = "g1",
                          const std::string& event = "e1") {
    return {
        {"schema_version", 1},
        {"event_id", event},
        {"id", id},
        {"rev", 1},
        {"prev_event_id", nullptr},
        {"op", "issue"},
        {"authority_id", "taishi"},
        {"authority_epoch", 1},
        {"subject_type", "ai"},
        {"subject_id", "ai-test"},
        {"run_id", "run-1"},
        {"execution_node_id", "seoul-02"},
        {"resource_type", "credential"},
        {"resource_id", "cred-1"},
        {"actions", {"proxy_exec"}},
        {"constraints",
         {
          {"operation_ids", {"mock.status", "mock.echo", "mock.other"}}}},
        {"issued_by", {{"subject_type", "human"}, {"subject_id", "idn-player"}}},
        {"issued_at", "2026-11-13T00:00:00Z"},
        {"not_before", "2026-11-13T00:00:00Z"},
        {"expires_at", "2026-11-14T00:00:00Z"},
        {"state", "active"},
        {"reason", "test reason"},
    };
}

nlohmann::json base_revoke(const nlohmann::json& issue) {
    nlohmann::json j = issue;
    j["event_id"] = "e1r";
    j["rev"] = 2;
    j["op"] = "revoke";
    j["prev_event_id"] = issue["event_id"];
    j["state"] = "revoked";
    j["revoked_at"] = "2026-11-13T01:00:00Z";
    j["revoked_by"] = {{"subject_type", "human"}, {"subject_id", "idn-player"}};
    j["revoke_reason"] = "test revoke";
    return j;
}

nlohmann::json base_request() {
    return {
        {"request_id", "req-1"},
        {"run_id", "run-1"},
        {"subject_type", "ai"},
        {"subject_id", "ai-test"},
        {"execution_node_id", "seoul-02"},
        {"resource_type", "credential"},
        {"resource_id", "cred-1"},
        {"action", "proxy_exec"},
        {"operation_id", "mock.status"},
        {"input", nlohmann::json::object()},
    };
}

cred::BrokerConfig config_for(const std::filesystem::path& grants) {
    cred::BrokerConfig config;
    config.grants = grants;
    config.authority_id = "taishi";
    config.authority_epoch = 1;
    return config;
}

nlohmann::ordered_json handle(const std::filesystem::path& grants,
                              const nlohmann::json& request,
                              const std::string& now =
                                  "2026-11-13T12:00:00Z",
                              cred::BrokerAuthState* state = nullptr) {
    cred::BrokerAuthState local;
    return cred::handle_broker_request(config_for(grants), request, now,
                                       state ? *state : local);
}

void test_allow_and_audit() {
    const auto grants = write_grants("allow", {base_issue()});
    const nlohmann::ordered_json response = handle(grants, base_request());
    CHECK(response["allow"] == true);
    CHECK(response["code"] == "allow");
    CHECK(response["exit_code"] == 0);
    CHECK(response["grant_id"] == "g1");
    CHECK(response["event_id"] == "e1");
    CHECK(response["output"]["broker"] == "ok");
    CHECK(response["output"]["operation"] == "mock.status");

    std::ifstream in(cred::folder_audit_path(), std::ios::binary);
    std::string line;
    bool found = false;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        nlohmann::json j = nlohmann::json::parse(line, nullptr, false);
        if (j.is_discarded()) continue;
        if (j.value("action", "") == "exec" &&
            j.value("caller", "") == "broker" &&
            j.value("result", "") == "ok" &&
            j.value("credential_id", "") == "cred-1") {
            found = true;
        }
    }
    CHECK(found);
}

// 默认拒绝、撤销与 epoch 改变应维持不同错误码，拒绝响应不得包含操作 output。
void test_denies() {
    const nlohmann::ordered_json empty =
        handle(write_grants("empty", {}), base_request());
    CHECK(empty["allow"] == false);
    CHECK(empty["code"] == "default_deny");
    CHECK(empty["exit_code"] == 11);
    CHECK(!empty.contains("output"));

    const nlohmann::json issue = base_issue();
    const nlohmann::ordered_json revoked =
        handle(write_grants("revoked", {issue, base_revoke(issue)}),
               base_request());
    CHECK(revoked["allow"] == false);
    CHECK(revoked["code"] == "grant_revoked");
    CHECK(revoked["exit_code"] == 12);

    cred::BrokerConfig epoch = config_for(write_grants("epoch", {base_issue()}));
    epoch.authority_epoch = 2;
    cred::BrokerAuthState epoch_state;
    const nlohmann::ordered_json epoch_response =
        cred::handle_broker_request(epoch, base_request(),
                                    "2026-11-13T12:00:00Z", epoch_state);
    CHECK(epoch_response["allow"] == false);
    CHECK(epoch_response["code"] == "authority_epoch_mismatch");
    CHECK(epoch_response["exit_code"] == 12);
}

// 即使 grant 允许某动作，Broker 自身的固定操作白名单仍限制可执行能力。
void test_action_and_operation_denies() {
    nlohmann::json read_secret_grant = base_issue();
    read_secret_grant["actions"] = {"read_secret"};
    read_secret_grant["constraints"] = nlohmann::json::object();
    const auto read_secret_path =
        write_grants("read-secret", {read_secret_grant});
    nlohmann::json read_secret_request = base_request();
    read_secret_request["action"] = "read_secret";
    read_secret_request.erase("operation_id");
    const nlohmann::ordered_json read_secret =
        handle(read_secret_path, read_secret_request);
    CHECK(read_secret["allow"] == false);
    CHECK(read_secret["code"] == "broker_action_not_supported");
    CHECK(read_secret["exit_code"] == 13);
    CHECK(!read_secret.contains("output"));

    const auto status_path = write_grants("status", {base_issue()});
    nlohmann::json wrong_operation = base_request();
    wrong_operation["operation_id"] = "mock.nope";
    const nlohmann::ordered_json operation =
        handle(status_path, wrong_operation);
    CHECK(operation["allow"] == false);
    CHECK(operation["code"] == "constraint_operation");
    CHECK(operation["exit_code"] == 13);

    nlohmann::json broker_unknown_grant = base_issue();
    broker_unknown_grant["constraints"]["operation_ids"] = {"mock.other"};
    const auto unknown_path =
        write_grants("unknown", {broker_unknown_grant});
    nlohmann::json unknown_request = base_request();
    unknown_request["operation_id"] = "mock.other";
    const nlohmann::ordered_json unknown =
        handle(unknown_path, unknown_request);
    CHECK(unknown["allow"] == false);
    CHECK(unknown["code"] == "unknown_operation");
    CHECK(unknown["exit_code"] == 13);
    CHECK(!unknown.contains("output"));
}

void test_usage_and_echo() {
    const auto grants = write_grants("usage", {base_issue()});
    nlohmann::json no_run = base_request();
    no_run.erase("run_id");
    const nlohmann::ordered_json usage = handle(grants, no_run);
    CHECK(usage["allow"] == false);
    CHECK(usage["code"] == "usage");
    CHECK(usage["exit_code"] == 2);

    nlohmann::json unknown_field = base_request();
    unknown_field["extra"] = "x";
    const nlohmann::ordered_json unknown = handle(grants, unknown_field);
    CHECK(unknown["code"] == "usage");
    CHECK(unknown["exit_code"] == 2);

    const nlohmann::ordered_json bad_object =
        handle(grants, nlohmann::json(nullptr));
    CHECK(bad_object["code"] == "usage");
    CHECK(bad_object["exit_code"] == 2);
    // 请求追踪ID只接收非空字符串；不能把非字符串转换为可用ID。
    for (const auto& value : {nlohmann::json(), nlohmann::json(7),
                             nlohmann::json(true), nlohmann::json::object(),
                             nlohmann::json::array(), nlohmann::json("")}) {
        auto malformed_id = base_request();
        malformed_id["request_id"] = value;
        const auto denied = handle(grants, malformed_id);
        CHECK(denied["allow"] == false);
        CHECK(denied["code"] == "usage");
        CHECK(denied["exit_code"] == 2);
        CHECK(denied["request_id"] == "");
    }

    nlohmann::json echo = base_request();
    echo["operation_id"] = "mock.echo";
    echo["input"] = {{"text", "hello"}};
    const nlohmann::ordered_json echo_ok = handle(grants, echo);
    CHECK(echo_ok["allow"] == true);
    CHECK(echo_ok["output"]["text"] == "hello");

    nlohmann::json too_long = echo;
    too_long["input"]["text"] = std::string(513, 'x');
    const nlohmann::ordered_json echo_bad = handle(grants, too_long);
    CHECK(echo_bad["allow"] == false);
    CHECK(echo_bad["code"] == "bad_input");
    CHECK(echo_bad["exit_code"] == 13);
    CHECK(!echo_bad.contains("output"));
}

// 无目录、非 HTTPS 与参数注入式 remote 应在真实执行之前拒绝。
void test_git_ls_remote_validation() {
    nlohmann::json issue = base_issue();
    issue["resource_id"] = "cred-git";
    issue["constraints"]["operation_ids"] = {"git.ls_remote"};
    const auto grants = write_grants("git", {issue});
    const std::filesystem::path folder = make_git_folder();
    const std::string key = "FAKE-AUTH-KEY-9137";
    const std::string now = "2026-11-13T12:00:00Z";

    nlohmann::json request = base_request();
    request["resource_id"] = "cred-git";
    request["operation_id"] = "git.ls_remote";
    request["input"] = {{"remote", "https://github.com/example/repo.git"}};

    const nlohmann::ordered_json no_folder = handle(grants, request);
    CHECK(no_folder["allow"] == false);
    CHECK(no_folder["code"] == "folder_required");
    CHECK(no_folder["exit_code"] == 13);
    CHECK(!no_folder.contains("output"));
    CHECK(no_folder.dump().find("FAKE-GIT-MARKER") == std::string::npos);

    cred::BrokerConfig config = config_for(grants);
    config.folder = g_root / "missing-folder";
    config.require_run_auth = true;
    cred::BrokerAuthState state;
    const nlohmann::ordered_json bad_folder =
        cred::handle_broker_request(config, request, now, state);
    CHECK(bad_folder["allow"] == false);
    CHECK(bad_folder["code"] == "folder_unavailable");

    cred::BrokerConfig good_config = config_for(grants);
    good_config.folder = folder;
    good_config.require_run_auth = true;

    nlohmann::json bad_url = request;
    bad_url["input"]["remote"] = "http://github.com/example/repo.git";
    bad_url = sign_request(bad_url, key, now, "nonce-validation-0001");
    cred::BrokerAuthState bad_url_state;
    const nlohmann::ordered_json bad =
        cred::handle_broker_request(good_config, bad_url, now, bad_url_state);
    CHECK(bad["allow"] == false);
    CHECK(bad["code"] == "bad_input");
    CHECK(!bad.contains("output"));

    nlohmann::json injection = request;
    injection["input"]["remote"] =
        "https://github.com/example/repo.git\" --upload-pack=calc";
    injection = sign_request(injection, key, now, "nonce-validation-0002");
    cred::BrokerAuthState injection_state;
    const nlohmann::ordered_json injected = cred::handle_broker_request(
        good_config, injection, now, injection_state);
    CHECK(injected["allow"] == false);
    CHECK(injected["code"] == "bad_input");
}

void test_git_ls_remote_success_and_host() {
    const std::filesystem::path fake_dir = FAKE_GIT_DIR;
    if (!std::filesystem::exists(fake_dir / "git.exe")) {
        CHECK(false);
        return;
    }
    const std::filesystem::path folder = make_git_folder();
    nlohmann::json issue = base_issue();
    issue["resource_id"] = "cred-git";
    issue["constraints"]["operation_ids"] = {"git.ls_remote"};
    const auto grants = write_grants("git-success", {issue});
    cred::BrokerConfig config = config_for(grants);
    config.folder = folder;
    config.require_run_auth = true;
    const std::string key = "FAKE-AUTH-KEY-9137";
    const std::string now = "2026-11-13T12:00:00Z";
    cred::BrokerAuthState state;

    nlohmann::json request = base_request();
    request["request_id"] = "req-git-success";
    request["resource_id"] = "cred-git";
    request["operation_id"] = "git.ls_remote";
    request["input"] = {{"remote", "https://git.example.com/owner/repo.git"}};
    request = sign_request(request, key, now, "nonce-git-success-0001");

// 临时把 fake_git 放在 PATH 首位，验证生产的子进程/askpass流程而不会调用真实 Git 服务。
    const std::wstring old_path = get_env(L"PATH");
    const std::wstring fake_path = fake_dir.wstring() + L";" + old_path;
    SetEnvironmentVariableW(L"PATH", fake_path.c_str());
    const nlohmann::ordered_json response =
        cred::handle_broker_request(config, request, now, state);
    // 两个方向分别超限：读取另一条短流不能清掉前一条流的截断标志。
    for (const char* suffix : {"oversized-stdout.git", "oversized-stderr.git"}) {
        auto oversized = request;
        oversized["request_id"] = std::string("req-") + suffix;
        oversized["input"]["remote"] = std::string("https://git.example.com/owner/") + suffix;
        oversized = sign_request(oversized, key, now,
            std::string(suffix) == "oversized-stdout.git" ? "nonce-large-output-0001" : "nonce-large-error-0001");
        const auto large = cred::handle_broker_request(config, oversized, now, state);
        CHECK(large.value("allow", false));
        CHECK(large["output"].value("truncated", false));
        CHECK(large["output"]["refs"].get<std::string>().size() <= 64 * 1024);
        CHECK(large.dump().find("FAKE-GIT-MARKER") == std::string::npos);
    }
    if (!old_path.empty()) {
        SetEnvironmentVariableW(L"PATH", old_path.c_str());
    } else {
        SetEnvironmentVariableW(L"PATH", nullptr);
    }

    CHECK(response["allow"] == true);
    CHECK(response["code"] == "allow");
    CHECK(response["output"]["operation"] == "git.ls_remote");
    CHECK(response["output"]["truncated"] == false);
    CHECK(response["output"]["refs"].get<std::string>().find(
              "refs/heads/main") != std::string::npos);
    CHECK(response.dump().find("FAKE-GIT-MARKER") == std::string::npos);
    CHECK(audit_contains("req-git-success"));
    CHECK(!audit_contains("FAKE-GIT-MARKER"));

    nlohmann::json bad_host = request;
    bad_host["request_id"] = "req-git-host";
    bad_host["input"]["remote"] = "https://evil.example.com/owner/repo.git";
    bad_host = sign_request(bad_host, key, now, "nonce-git-host-0001");
    const nlohmann::ordered_json host_denied =
        cred::handle_broker_request(config, bad_host, now, state);
    CHECK(host_denied["allow"] == false);
    CHECK(host_denied["code"] == "host_mismatch");
    CHECK(!host_denied.contains("output"));

    nlohmann::json bad_revision = request;
    bad_revision["request_id"] = "req-git-rev";
    bad_revision["resource_revision"] = "2";
    bad_revision = sign_request(bad_revision, key, now, "nonce-git-rev-0001");
    const nlohmann::ordered_json revision_denied =
        cred::handle_broker_request(config, bad_revision, now, state);
    CHECK(revision_denied["allow"] == false);
    CHECK(revision_denied["code"] == "revision_mismatch");
}

// 将认证错误与主机策略分开验证；已认证但操作被拒绝的请求再次使用仍必须判 replay。
void test_git_run_auth_denials() {
    const std::filesystem::path folder = make_git_folder();
    nlohmann::json issue = base_issue();
    issue["resource_id"] = "cred-git";
    issue["constraints"]["operation_ids"] = {"git.ls_remote", "mock.status"};
    const auto grants = write_grants("git-auth", {issue});
    cred::BrokerConfig config = config_for(grants);
    config.folder = folder;
    config.require_run_auth = true;
    const std::string key = "FAKE-AUTH-KEY-9137";
    const std::string now = "2026-11-13T12:00:00Z";

    nlohmann::json base = base_request();
    base["request_id"] = "req-auth-1";
    base["resource_id"] = "cred-git";
    base["operation_id"] = "git.ls_remote";
    base["input"] = {{"remote", "https://git.example.com/owner/repo.git"}};

    cred::BrokerAuthState unsigned_state;
    const nlohmann::ordered_json unsigned_response =
        cred::handle_broker_request(config, base, now, unsigned_state);
    CHECK(unsigned_response["allow"] == false);
    CHECK(unsigned_response["code"] == "auth_required");

    nlohmann::json mock = base;
    mock["request_id"] = "req-auth-mock";
    mock["resource_id"] = "cred-git";
    mock["operation_id"] = "mock.status";
    mock["input"] = nlohmann::json::object();
    cred::BrokerAuthState mock_unsigned_state;
    const nlohmann::ordered_json mock_unsigned =
        cred::handle_broker_request(config, mock, now, mock_unsigned_state);
    CHECK(mock_unsigned["allow"] == false);
    CHECK(mock_unsigned["code"] == "auth_required");

    mock = sign_request(mock, key, now, "nonce-auth-mock-0001");
    cred::BrokerAuthState mock_state;
    const nlohmann::ordered_json mock_ok =
        cred::handle_broker_request(config, mock, now, mock_state);
    CHECK(mock_ok["allow"] == true);
    CHECK(mock_ok["output"]["operation"] == "mock.status");

    nlohmann::json replay_base = base;
    replay_base["input"]["remote"] = "https://evil.example.com/owner/repo.git";
    nlohmann::json signed_request = sign_request(replay_base, key, now,
                                                 "nonce-auth-replay-0001");
    cred::BrokerAuthState replay_state;
    const nlohmann::ordered_json first =
        cred::handle_broker_request(config, signed_request, now, replay_state);
    CHECK(first["allow"] == false);
    CHECK(first["code"] == "host_mismatch");
    const nlohmann::ordered_json replay =
        cred::handle_broker_request(config, signed_request, now, replay_state);
    CHECK(replay["allow"] == false);
    CHECK(replay["code"] == "replay");

    nlohmann::json wrong_key = sign_request(base, "WRONG-AUTH-KEY-0000", now,
                                            "nonce-auth-wrongkey-01");
    cred::BrokerAuthState wrong_state;
    const nlohmann::ordered_json wrong =
        cred::handle_broker_request(config, wrong_key, now, wrong_state);
    CHECK(wrong["allow"] == false);
    CHECK(wrong["code"] == "auth_proof_invalid");

    nlohmann::json stale = sign_request(base, key, "2026-11-13T11:00:00Z",
                                        "nonce-auth-stale-0001");
    cred::BrokerAuthState stale_state;
    const nlohmann::ordered_json stale_response =
        cred::handle_broker_request(config, stale, now, stale_state);
    CHECK(stale_response["allow"] == false);
    CHECK(stale_response["code"] == "auth_timestamp_skew");

    nlohmann::json tampered =
        sign_request(base, key, now, "nonce-auth-tamper-0001");
    tampered["input"]["remote"] = "https://evil.example.com/owner/repo.git";
    cred::BrokerAuthState tampered_state;
    const nlohmann::ordered_json tampered_response =
        cred::handle_broker_request(config, tampered, now, tampered_state);
    CHECK(tampered_response["allow"] == false);
    CHECK(tampered_response["code"] == "auth_proof_invalid");

    nlohmann::json tampered_nonce =
        sign_request(base, key, now, "nonce-auth-nonce-0001");
    tampered_nonce["auth"]["nonce"] = "nonce-auth-nonce-0002";
    cred::BrokerAuthState nonce_state;
    const nlohmann::ordered_json nonce_response =
        cred::handle_broker_request(config, tampered_nonce, now, nonce_state);
    CHECK(nonce_response["allow"] == false);
    CHECK(nonce_response["code"] == "auth_proof_invalid");

    nlohmann::json tampered_time =
        sign_request(base, key, now, "nonce-auth-time-0001");
    tampered_time["auth"]["timestamp"] =
        tampered_time["auth"]["timestamp"].get<int64_t>() + 1;
    cred::BrokerAuthState time_state;
    const nlohmann::ordered_json time_response =
        cred::handle_broker_request(config, tampered_time, now, time_state);
    CHECK(time_response["allow"] == false);
    CHECK(time_response["code"] == "auth_proof_invalid");

    nlohmann::json other_device = base;
    other_device["request_id"] = "req-auth-device";
    other_device["execution_node_id"] = "jiguang-02";
    other_device = sign_request(other_device, key, now,
                                "nonce-auth-device-0001");
    cred::BrokerAuthState device_state;
    const nlohmann::ordered_json device_response =
        cred::handle_broker_request(config, other_device, now, device_state);
    CHECK(device_response["allow"] == false);
    CHECK(device_response["code"] == "device_not_allowed");
}

// 缺身份 key 或已过期 binding 均应在进入受控操作前拒绝，不回显原认证材料。
void test_git_auth_key_and_expiry_errors() {
    nlohmann::json issue = base_issue();
    issue["resource_id"] = "cred-git";
    issue["constraints"]["operation_ids"] = {"git.ls_remote"};
    const auto grants = write_grants("git-auth-errors", {issue});
    const std::string now = "2026-11-13T12:00:00Z";

    nlohmann::json request = base_request();
    request["request_id"] = "req-auth-key";
    request["resource_id"] = "cred-git";
    request["operation_id"] = "git.ls_remote";
    request["input"] = {{"remote", "https://evil.example.com/owner/repo.git"}};
    request = sign_request(request, "FAKE-AUTH-KEY-9137", now,
                           "nonce-auth-key-0001");

    const std::filesystem::path no_key_folder = make_git_folder();
    set_row_field(no_key_folder, "ai-identities.jsonl", "ai-test",
                  "auth_key", "");
    cred::BrokerConfig no_key_config = config_for(grants);
    no_key_config.folder = no_key_folder;
    no_key_config.require_run_auth = true;
    cred::BrokerAuthState no_key_state;
    const nlohmann::ordered_json no_key =
        cred::handle_broker_request(no_key_config, request, now, no_key_state);
    CHECK(no_key["allow"] == false);
    CHECK(no_key["code"] == "auth_key_missing");

    const std::filesystem::path expired_folder = make_git_folder();
    set_row_field(expired_folder, "ai-bindings.jsonl", "bind-test",
                  "expires_at", "2026-01-01T00:00:00Z");
    cred::BrokerConfig expired_config = config_for(grants);
    expired_config.folder = expired_folder;
    expired_config.require_run_auth = true;
    cred::BrokerAuthState expired_state;
    const nlohmann::ordered_json expired =
        cred::handle_broker_request(expired_config, request, now,
                                    expired_state);
    CHECK(expired["allow"] == false);
    CHECK(expired["code"] == "run_expired");
}

}  // namespace

int main() {
    g_root = std::filesystem::temp_directory_path() /
             ("cred_broker_tests_" + std::to_string(GetCurrentProcessId()));
    std::error_code ec;
    std::filesystem::remove_all(g_root, ec);
    std::filesystem::create_directories(g_root, ec);

    const std::filesystem::path audit = g_root / "audit";
    std::filesystem::create_directories(audit);
    const std::wstring old = get_env(L"CRED_AUDIT_DIR");
    SetEnvironmentVariableW(L"CRED_AUDIT_DIR", audit.wstring().c_str());

    test_allow_and_audit();
    test_denies();
    test_action_and_operation_denies();
    test_usage_and_echo();
    test_git_ls_remote_validation();
    test_git_ls_remote_success_and_host();
    test_git_run_auth_denials();
    test_git_auth_key_and_expiry_errors();

    if (!old.empty()) {
        SetEnvironmentVariableW(L"CRED_AUDIT_DIR", old.c_str());
    } else {
        SetEnvironmentVariableW(L"CRED_AUDIT_DIR", nullptr);
    }
    std::filesystem::remove_all(g_root, ec);

    if (g_failures == 0) {
        std::cout << "cred_broker_tests: all passed\n";
        return 0;
    }
    std::cerr << "cred_broker_tests: " << g_failures << " failure(s)\n";
    return 1;
}
