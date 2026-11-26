// L0 凭证提取入口的集成回归，使用临时 JSONL、空密钥文件和内存输入输出流。
// 覆盖 Git 协议响应/无泄漏拒绝、store/erase 不读目录、SSH 路径输出及 placement 设备门控。
// 不会启动 Git/SSH 或访问样例地址；地址和用户名在夹具中仅为比对字符串。
// 每组 make_folder 重建本测试子目录，main 清理临时根；CHECK 仅打印表达式及行号。
// 凭证夹提取器集成测试：临时目录 + 占位密钥，不使用真实凭证。

#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include "pipeline/L0-Pre/L0-AuthCli.h"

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

const char* kPrimaryMark = "MARKER-9137";
const char* kSecondaryMark = "MARKER-5241";

void write_text(const std::filesystem::path& path, const std::string& text) {
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    out << text;
}

// 建立互相关联的凭证和 placement 合成行；空 SSH 文件只证明路径可解析，不证明密钥格式有效。
std::filesystem::path make_folder() {
    const std::filesystem::path folder = g_root / "folder";
    std::error_code ec;
    std::filesystem::remove_all(folder, ec);
    std::filesystem::create_directories(folder / "keys", ec);
    write_text(folder / "folder-contract.jsonl",
               "{\"v\":1,\"kind\":\"folder-contract\",\"file\":\"auth.jsonl\","
               "\"label\":\"Auth\",\"identity\":\"auth\","
               "\"key_fields\":[\"id\"],\"secret_fields\":[\"secret\"],"
               "\"auth\":{\"host_field\":\"host\","
               "\"username_field\":\"username\","
               "\"secret_field\":\"secret\","
               "\"ssh_key_field\":\"ssh_key\"}}\n");
    write_text(folder / "auth.jsonl",
               std::string("{\"id\":\"gitea-x\",\"kind\":\"token\","
                           "\"host\":\"100.64.10.10:3000\","
                           "\"username\":\"player\",\"secret\":\"") +
                   kPrimaryMark +
                   "\",\"state\":\"active\"}\n"
                   "{\"id\":\"ssh-x\",\"kind\":\"sshkey\","
                   "\"host\":\"100.64.10.10:3000\","
                   "\"username\":\"player\",\"ssh_key\":\"keys/id_test\","
                   "\"state\":\"active\"}\n"
                   "{\"id\":\"ssh-bad\",\"kind\":\"sshkey\","
                   "\"host\":\"100.64.10.10:3000\","
                   "\"username\":\"player\",\"ssh_key\":\"../outside\","
                   "\"state\":\"active\"}\n"
                   "{\"id\":\"gh-x\",\"kind\":\"pat\",\"host\":\"github.com\","
                   "\"username\":\"player\",\"secret\":\"" +
                   kSecondaryMark + "\",\"state\":\"active\"}\n");
    write_text(folder / "keys" / "id_test", "");
    {
        std::ofstream contract(folder / "folder-contract.jsonl", std::ios::app);
        contract << "{\"v\":1,\"kind\":\"folder-contract\",\"file\":\"placements.jsonl\",\"label\":\"Placement\",\"identity\":\"placement\",\"key_fields\":[\"id\"],\"secret_fields\":[]}\n";
    }
    write_text(folder / "placements.jsonl",
        "{\"id\":\"p-gitea\",\"credential_id\":\"gitea-x\",\"device_id\":\"jiguang\",\"state\":\"present\"}\n"
        "{\"id\":\"p-ssh\",\"credential_id\":\"ssh-x\",\"device_id\":\"jiguang\",\"state\":\"present\"}\n"
        "{\"id\":\"p-gh\",\"credential_id\":\"gh-x\",\"device_id\":\"jiguang\",\"state\":\"present\"}\n"
        "{\"id\":\"p-gh-other\",\"credential_id\":\"gh-x\",\"device_id\":\"taishi\",\"state\":\"present\"}\n");
    return folder;
}

std::filesystem::path make_placement_folder() {
    const std::filesystem::path folder = make_folder();
    write_text(folder / "placements.jsonl",
               "{\"id\":\"p-gitea\",\"credential_id\":\"gitea-x\","
               "\"device_id\":\"jiguang\",\"usable_on\":[\"jiguang\"],"
               "\"backup_only\":[],\"state\":\"present\",\"rev\":1,"
               "\"op\":\"create\"}\n"
               "{\"id\":\"p-ssh\",\"credential_id\":\"ssh-x\","
               "\"device_id\":\"jiguang\",\"usable_on\":[\"jiguang\"],"
               "\"backup_only\":[],\"state\":\"present\",\"rev\":1,"
               "\"op\":\"create\"}\n");
    return folder;
}

// 以字符串流调用真实 L0 函数，输出/错误分开捕获，避免打印含口令的成功结果。
int git_get(const std::string& folder, const std::string& key,
            const std::string& operation, const std::string& input,
            const std::string& machine, std::string& out, std::string& err) {
    std::istringstream in(input);
    std::ostringstream out_stream;
    std::ostringstream err_stream;
    const int code = cred::run_folder_git_credential(
        folder, "auth.jsonl", key, operation, in, out_stream, err_stream,
        machine);
    out = out_stream.str();
    err = err_stream.str();
    return code;
}

void test_git_get_valid() {
    const std::string folder = make_folder().u8string();
    std::string out;
    std::string err;
    const int code = git_get(folder, "gitea-x", "get",
                             "host=100.64.10.10:3000\n\n", "jiguang", out,
                             err);
    CHECK(code == 0);
    CHECK(err.empty());
    const std::string pass_field = std::string("pass") + "word";
    CHECK(out == "username=player\n" + pass_field + "=" + kPrimaryMark + "\n");
}

void test_git_uses_request_operation() {
    const std::string folder = make_folder().u8string();
    std::string out;
    std::string err;
    // argv 未给 operation 时，使用请求里的 operation=store。
    const int code = git_get(folder, "gitea-x", "",
                             "operation=store\nhost=example.com\n\n", "jiguang",
                             out, err);
    CHECK(code == 0);
    CHECK(out.empty());
    CHECK(err.empty());
}

// 拒绝不只需非零退出，还需无协议输出且错误不包含夹具秘密。
void test_git_wrong_host_no_leak() {
    const std::string folder = make_folder().u8string();
    std::string out;
    std::string err;
    const int code = git_get(folder, "gitea-x", "get", "host=github.com\n\n",
                             "jiguang", out, err);
    CHECK(code != 0);
    CHECK(out.empty());
    CHECK(!err.empty());
    CHECK(err.find(kPrimaryMark) == std::string::npos);
}

void test_git_machine_has_no_personal_exception() {
    const std::string folder = make_folder().u8string();
    std::string out;
    std::string err;
    const int code = git_get(folder, "gh-x", "get", "host=github.com\n\n",
                             "taishi", out, err);
    CHECK(code == 0);
    CHECK(out.find(kSecondaryMark) != std::string::npos);
    CHECK(err.find(kSecondaryMark) == std::string::npos);
}

void test_git_unmatched_host_denied() {
    const std::string folder = make_folder().u8string();
    std::string out;
    std::string err;
    const int code = git_get(folder, "gitea-x", "get",
                             "host=evil.example\n\n", "jiguang", out, err);
    CHECK(code != 0);
    CHECK(out.empty());
    CHECK(!err.empty());
}

// 传空目录和不存在 key 仍成功，证明 store/erase 没有偷偷加载或修改凭证。
void test_store_erase_never_touch_folder() {
    std::string out;
    std::string err;
    CHECK(git_get("", "missing", "store", "host=github.com\n\n", "taishi", out,
                  err) == 0);
    CHECK(out.empty());
    CHECK(err.empty());
    CHECK(git_get("", "missing", "erase", "", "taishi", out, err) == 0);
    CHECK(out.empty());
    CHECK(err.empty());
}

void test_git_missing_key_no_leak() {
    const std::string folder = make_folder().u8string();
    std::string out;
    std::string err;
    const int code = git_get(folder, "nope", "get",
                             "host=100.64.10.10:3000\n\n", "jiguang", out,
                             err);
    CHECK(code != 0);
    CHECK(out.empty());
    CHECK(!err.empty());
    CHECK(err.find(kPrimaryMark) == std::string::npos);
}

void test_ssh_prints() {
    const std::string folder = make_folder().u8string();
    std::ostringstream out;
    std::ostringstream err;
    CHECK(cred::run_folder_ssh_identity(folder, "auth.jsonl", "ssh-x", "key",
                                        out, err, "jiguang") == 0);
    CHECK(err.str().empty());
    CHECK(out.str().find("id_test") != std::string::npos);
    CHECK(out.str().find("\n") != std::string::npos);

    std::ostringstream host_out;
    std::ostringstream host_err;
    CHECK(cred::run_folder_ssh_identity(folder, "auth.jsonl", "ssh-x", "host",
                                        host_out, host_err, "jiguang") == 0);
    CHECK(host_out.str() == "100.64.10.10:3000\n");

    std::ostringstream user_out;
    std::ostringstream user_err;
    CHECK(cred::run_folder_ssh_identity(folder, "auth.jsonl", "ssh-x", "user",
                                        user_out, user_err, "jiguang") == 0);
    CHECK(user_out.str() == "player\n");
}

void test_ensure_keys() {
    const std::string folder = make_folder().u8string();
    std::ostringstream out;
    std::ostringstream err;
    CHECK(cred::run_folder_ensure_keys(folder, out, err) == 0);
    CHECK(err.str().empty());
    CHECK(out.str().find("keys") != std::string::npos);

    std::ostringstream missing_out;
    std::ostringstream missing_err;
    CHECK(cred::run_folder_ensure_keys(
              (g_root / "missing").u8string(), missing_out, missing_err) != 0);
    CHECK(missing_out.str().empty());
    CHECK(!missing_err.str().empty());
    CHECK(!std::filesystem::exists(g_root / "missing"));
}

void test_ssh_rejects() {
    const std::string folder = make_folder().u8string();

    std::ostringstream out;
    std::ostringstream err;
    CHECK(cred::run_folder_ssh_identity(folder, "auth.jsonl", "ssh-bad", "key",
                                        out, err, "jiguang") != 0);
    CHECK(out.str().empty());
    CHECK(!err.str().empty());

    std::ostringstream gh_out;
    std::ostringstream gh_err;
    CHECK(cred::run_folder_ssh_identity(folder, "auth.jsonl", "gh-x", "key",
                                        gh_out, gh_err, "taishi") != 0);
    CHECK(gh_out.str().empty());
    CHECK(!gh_err.str().empty());
}

// 同一凭证只允许夹具声明的设备；SSH 和 Git 都应在输出前执行这一检查。
void test_placement_gate() {
    const std::string folder = make_placement_folder().u8string();
    std::string out;
    std::string err;
    CHECK(git_get(folder, "gitea-x", "get",
                  "host=100.64.10.10:3000\n\n", "jiguang", out, err) == 0);
    out.clear();
    err.clear();
    CHECK(git_get(folder, "gitea-x", "get",
                  "host=100.64.10.10:3000\n\n", "taishi", out, err) != 0);
    CHECK(out.empty());
    CHECK(!err.empty());

    std::ostringstream ssh_out;
    std::ostringstream ssh_err;
    CHECK(cred::run_folder_ssh_identity(folder, "auth.jsonl", "ssh-x", "host",
                                        ssh_out, ssh_err, "jiguang") == 0);
    ssh_out.str("");
    ssh_err.str("");
    CHECK(cred::run_folder_ssh_identity(folder, "auth.jsonl", "ssh-x", "host",
                                        ssh_out, ssh_err, "taishi") != 0);
    CHECK(ssh_out.str().empty());
    CHECK(!ssh_err.str().empty());
}

}  // namespace

int main() {
    g_root = std::filesystem::temp_directory_path() /
             ("cred_auth_cli_tests_" + std::to_string(GetCurrentProcessId()));
    std::error_code ec;
    std::filesystem::remove_all(g_root, ec);
    std::filesystem::create_directories(g_root, ec);

    test_git_get_valid();
    test_git_uses_request_operation();
    test_git_wrong_host_no_leak();
    test_git_machine_has_no_personal_exception();
    test_git_unmatched_host_denied();
    test_store_erase_never_touch_folder();
    test_git_missing_key_no_leak();
    test_ssh_prints();
    test_ensure_keys();
    test_ssh_rejects();
    test_placement_gate();

    std::filesystem::remove_all(g_root, ec);

    if (g_failures == 0) {
        std::cout << "cred_auth_cli_tests: all passed\n";
        return 0;
    }
    std::cerr << "cred_auth_cli_tests: " << g_failures << " failure(s)\n";
    return 1;
}
