// Git credential 协议与主机规范化的内存测试，输入流、AuthBinding 和预期输出全部为合成对象。
// 覆盖空行/EOF/CRLF、operation 来源、host 精确匹配、默认用户名及 store/erase 无副作用。
// 不运行 Git、不读目录、不发网络；样例地址只作为字符串，因此不证明远端可连通。
// 成功 output 含合成口令只在内存比较，CHECK 只打印表达式和行号，不输出变量值。
// 独立测试：不依赖测试框架，main 汇总失败数。
// 安全约束：任何 CHECK 只打印表达式文本，不打印 secret 值。
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "pipeline/L3_4-Git/L4_4_2-GitCredential.h"
#include "pipeline/L3_4-Git/L4_4_1-HostPolicy.h"

namespace {

int g_failures = 0;

#define CHECK(condition)                                                     \
    do {                                                                     \
        if (!(condition)) {                                                  \
            std::cerr << "FAIL " << __FILE__ << ":" << __LINE__ << "  "      \
                      << #condition << "\n";                                 \
            ++g_failures;                                                    \
        }                                                                    \
    } while (0)

// 假值：只用于证明错误/日志不含 secret；真实凭证值绝不进入本文件。
const char kSentinelSecret[] = "SENTINEL-GIT-CREDENTIAL-VALUE";

bool has_sentinel(const std::string& text) {
    return text.find(kSentinelSecret) != std::string::npos;
}

cred::AuthBinding make_binding(const std::string& host,
                               const std::string& username,
                               const std::string& secret) {
    cred::AuthBinding binding;
    binding.file = "auth.jsonl";
    binding.key = "auth-1";
    binding.kind = "token";
    binding.host = host;
    binding.username = username;
    binding.secret = secret;
    binding.state = "active";
    return binding;
}

cred::GitCredentialRequest make_request(const std::string& operation,
                                        const std::string& host) {
    cred::GitCredentialRequest request;
    request.operation = operation;
    if (!host.empty()) request.fields["host"] = host;
    return request;
}

// 空行终止后不再读取字段，避免把下一段协议数据误合并到本次请求。
void test_parse_bare_operation_and_blank_terminator() {
    std::istringstream in(
        "get\n"
        "protocol=https\n"
        "host=100.64.10.10:3000\n"
        "username=player\n"
        "\n"
        "ignored=after-terminator\n");
    cred::GitCredentialRequest request;
    std::string error;
    CHECK(cred::parse_git_credential_request(in, request, error));
    CHECK(error.empty());
    CHECK(request.operation == "get");
    CHECK(request.fields["protocol"] == "https");
    CHECK(request.fields["host"] == "100.64.10.10:3000");
    CHECK(request.fields["username"] == "player");
    CHECK(request.fields.count("ignored") == 0);
}

void test_parse_operation_field_and_crlf() {
    const std::vector<std::string> lines = {"operation=store\r",
                                            "host=github.com\r", "\r"};
    cred::GitCredentialRequest request;
    std::string error;
    CHECK(cred::parse_git_credential_request(lines, request, error));
    CHECK(error.empty());
    CHECK(request.operation == "store");
    CHECK(request.fields["host"] == "github.com");
}

void test_parse_eof_terminates() {
    std::istringstream in("get\nhost=github.com");
    cred::GitCredentialRequest request;
    std::string error;
    CHECK(cred::parse_git_credential_request(in, request, error));
    CHECK(request.operation == "get");
    CHECK(request.fields["host"] == "github.com");
}

void test_parse_unknown_operation_rejected() {
    const std::vector<std::string> lines = {"operation=fetch", ""};
    cred::GitCredentialRequest request;
    std::string error;
    CHECK(!cred::parse_git_credential_request(lines, request, error));
    CHECK(!error.empty());
}

// 故意用哨兵构造坏行；语法拒绝消息只能说明位置，不能回显潜在秘密。
void test_parse_malformed_line_does_not_echo_content() {
    // 没有 '=' 的行：错误只能给行号，不能回显（可能含 secret）。
    const std::vector<std::string> lines = {kSentinelSecret, ""};
    cred::GitCredentialRequest request;
    std::string error;
    CHECK(!cred::parse_git_credential_request(lines, request, error));
    CHECK(!error.empty());
    CHECK(!has_sentinel(error));
}

void test_parse_empty_key_rejected() {
    const std::vector<std::string> lines = {"=value", ""};
    cred::GitCredentialRequest request;
    std::string error;
    CHECK(!cred::parse_git_credential_request(lines, request, error));
    CHECK(!error.empty());
}

void test_get_valid_token() {
    const cred::AuthBinding binding =
        make_binding("100.64.10.10:3000", "player", kSentinelSecret);
    const cred::GitCredentialResult result = cred::handle_git_credential(
        binding, "taishi", make_request("get", "100.64.10.10:3000"));
    std::string expected = "username=player\npassword=";
    expected += kSentinelSecret;
    expected += "\n";
    CHECK(result.ok);
    CHECK(result.error.empty());
    CHECK(result.output == expected);
}

void test_get_username_fallback() {
    const cred::AuthBinding binding =
        make_binding("100.64.10.10:3000", "", kSentinelSecret);
    const cred::GitCredentialResult result = cred::handle_git_credential(
        binding, "taishi", make_request("get", "100.64.10.10:3000"));
    std::string expected = "username=cred\npassword=";
    expected += kSentinelSecret;
    expected += "\n";
    CHECK(result.ok);
    CHECK(result.output == expected);
}

void test_get_normalizes_host() {
    const cred::AuthBinding binding =
        make_binding("GitHub.com:443", "player", kSentinelSecret);
    const cred::GitCredentialResult result = cred::handle_git_credential(
        binding, "jiguang", make_request("get", "github.com"));
    CHECK(result.ok);
    CHECK(!result.output.empty());
    CHECK(!has_sentinel(result.error));
}

void test_get_host_mismatch() {
    const cred::AuthBinding binding =
        make_binding("100.64.10.10:3000", "player", kSentinelSecret);
    const cred::GitCredentialResult result = cred::handle_git_credential(
        binding, "jiguang", make_request("get", "github.com"));
    CHECK(!result.ok);
    CHECK(result.output.empty());
    CHECK(!result.error.empty());
    CHECK(!has_sentinel(result.error));
}

void test_get_unmatched_host_is_denied() {
    const cred::AuthBinding binding =
        make_binding("100.64.10.10:3000", "player", kSentinelSecret);
    const cred::GitCredentialResult result = cred::handle_git_credential(
        binding, "taishi", make_request("get", "evil.example"));
    CHECK(!result.ok);
    CHECK(result.output.empty());
    CHECK(!result.error.empty());
}

// 直接处理函数不提供个人设备特例；实际 placement 由 L0 入口另行验证。
void test_get_machine_has_no_personal_exception() {
    const cred::AuthBinding binding =
        make_binding("github.com", "player", kSentinelSecret);
    const cred::GitCredentialResult result = cred::handle_git_credential(
        binding, "taishi", make_request("get", "github.com"));
    CHECK(result.ok);
    CHECK(!result.output.empty());
    CHECK(result.error.empty());
    CHECK(!has_sentinel(result.error));
}

// 从关联 service 元数据推导 origin，端口差异、子域/后缀混淆和 userinfo 都不得混作同一目标。
void test_jsonl_target_and_exact_host() {
    cred::FolderLoad load;
    cred::FolderFile credentials, services;
    credentials.contract.host_field = "host";
    services.contract.file = "services.jsonl";
    services.contract.identity = "service";
    cred::FolderRow credential, service;
    credential.obj = {{"host","git.example.test:3000"},{"service_id","source"}};
    service.obj = {{"id","source"},{"network",{{"endpoints",nlohmann::json::array({
        {{"kind","url"},{"url","http://git.example.test:3000/repositories"}}
    })}}}};
    services.current_rows.push_back(service); load.files.push_back(services);
    CHECK(cred::credential_auth_url(load,credentials,credential)=="http://git.example.test:3000");
    CHECK(cred::auth_hosts_match("Git.Example.Test:3000","git.example.test:3000"));
    CHECK(!cred::auth_hosts_match("git.example.test:3000","git.example.test:3001"));
    CHECK(!cred::auth_hosts_match("git.example.test","sub.git.example.test"));
    CHECK(!cred::auth_hosts_match("git.example.test","git.example.test.attacker"));
    CHECK(cred::auth_url_origin("https://user@git.example.test").empty());
    CHECK(cred::auth_url_origin("https://git.example.test;echo").empty());
    CHECK(cred::credential_auth_url({},credentials,credential).empty());
    credential.deleted = true;
    CHECK(cred::credential_auth_url(load,credentials,credential).empty());
}

void test_get_requires_host() {
    const cred::AuthBinding binding =
        make_binding("100.64.10.10:3000", "player", kSentinelSecret);
    const cred::GitCredentialResult result = cred::handle_git_credential(
        binding, "taishi", make_request("get", ""));
    CHECK(!result.ok);
    CHECK(!result.error.empty());
    CHECK(!has_sentinel(result.error));
}

void test_get_requires_secret() {
    const cred::AuthBinding binding =
        make_binding("100.64.10.10:3000", "player", "");
    const cred::GitCredentialResult result = cred::handle_git_credential(
        binding, "taishi", make_request("get", "100.64.10.10:3000"));
    CHECK(!result.ok);
    CHECK(result.output.empty());
    CHECK(!result.error.empty());
}

// 无用户名/秘密仍返回空成功，证明 Git 的缓存通知不会修改权威凭证存储。
void test_store_and_erase_are_noop() {
    const cred::AuthBinding binding = make_binding("github.com", "", "");
    const cred::GitCredentialResult stored = cred::handle_git_credential(
        binding, "taishi", make_request("store", "github.com"));
    CHECK(stored.ok);
    CHECK(stored.output.empty());
    CHECK(stored.error.empty());

    const cred::GitCredentialResult erased = cred::handle_git_credential(
        binding, "taishi", make_request("erase", "github.com"));
    CHECK(erased.ok);
    CHECK(erased.output.empty());
    CHECK(erased.error.empty());
}

void test_unknown_operation_rejected() {
    const cred::AuthBinding binding =
        make_binding("100.64.10.10:3000", "player", kSentinelSecret);
    const cred::GitCredentialResult result = cred::handle_git_credential(
        binding, "taishi", make_request("fill", "100.64.10.10:3000"));
    CHECK(!result.ok);
    CHECK(result.output.empty());
    CHECK(!has_sentinel(result.error));
}

}  // namespace

int main() {
    test_parse_bare_operation_and_blank_terminator();
    test_parse_operation_field_and_crlf();
    test_parse_eof_terminates();
    test_parse_unknown_operation_rejected();
    test_parse_malformed_line_does_not_echo_content();
    test_parse_empty_key_rejected();
    test_get_valid_token();
    test_get_username_fallback();
    test_get_normalizes_host();
    test_get_host_mismatch();
    test_get_unmatched_host_is_denied();
    test_get_machine_has_no_personal_exception();
    test_jsonl_target_and_exact_host();
    test_get_requires_host();
    test_get_requires_secret();
    test_store_and_erase_are_noop();
    test_unknown_operation_rejected();

    if (g_failures == 0) {
        std::cout << "cred_git_tests: all passed\n";
        return 0;
    }
    std::cerr << "cred_git_tests: " << g_failures << " failure(s)\n";
    return 1;
}
