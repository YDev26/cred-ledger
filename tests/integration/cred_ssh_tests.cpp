// 受管 SSH 名称/路径的真实文件系统测试，全部文件与目录位于本进程临时根。
// 覆盖普通名称、路径穿越/ADS/Windows 设备名、显式文本读取、目录幂等以及重解析点拒绝。
// 不启动 SSH 或读真实私钥；新建链接若受环境权限限制会明确 skip，而非把未运行分支当通过。
// main 正常结束清理夹具；junction/symlink 目标仍在测试树内，不验证或改变真实账号 ACL。
// 独立测试：只使用临时目录和空的占位密钥文件，绝不读取任何真实密钥。

#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include "pipeline/L3_4-Git/L4_4_2-SshKey.h"

#ifndef SYMBOLIC_LINK_FLAG_ALLOW_UNPRIVILEGED_CREATE
#define SYMBOLIC_LINK_FLAG_ALLOW_UNPRIVILEGED_CREATE 0x2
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

std::filesystem::path test_dir(const std::string& name) {
    const std::filesystem::path dir = g_root / name;
    std::error_code ec;
    std::filesystem::remove_all(dir, ec);
    std::filesystem::create_directories(dir, ec);
    return dir;
}

void write_empty(const std::filesystem::path& path) {
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    out.close();
}

void write_text(const std::filesystem::path& path, const std::string& text) {
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    out << text;
}

// 只创建测试内链接；权限不足交由用例显示 skip，禁止为测试改系统安全设置。
bool try_create_symlink(const std::filesystem::path& target,
                        const std::filesystem::path& link, bool directory) {
    DWORD flags = SYMBOLIC_LINK_FLAG_ALLOW_UNPRIVILEGED_CREATE;
    if (directory) flags |= SYMBOLIC_LINK_FLAG_DIRECTORY;
    return CreateSymbolicLinkW(link.wstring().c_str(), target.wstring().c_str(),
                               flags) != 0;
}

// 非管理员环境下文件符号链接可能被拒绝；目录 junction 通常无需提权，
// 可作为重解析点测试的兜底。
bool try_create_junction(const std::filesystem::path& target,
                         const std::filesystem::path& link) {
    std::wstring command = L"cmd /c mklink /J \"" + link.wstring() + L"\" \"" +
                           target.wstring() + L"\" >nul 2>&1";
    STARTUPINFOW startup{};
    startup.cb = sizeof(startup);
    PROCESS_INFORMATION process{};
    if (!CreateProcessW(nullptr, command.data(), nullptr, nullptr, FALSE, 0,
                        nullptr, nullptr, &startup, &process)) {
        return false;
    }
    WaitForSingleObject(process.hProcess, 10000);
    DWORD exit_code = 1;
    GetExitCodeProcess(process.hProcess, &exit_code);
    CloseHandle(process.hProcess);
    CloseHandle(process.hThread);
    std::error_code ec;
    return exit_code == 0 && std::filesystem::exists(link, ec);
}

cred::AuthBinding gitea_binding() {
    cred::AuthBinding binding;
    binding.host = "100.64.10.10:3000";
    binding.username = "player";
    binding.ssh_key = "keys/id_test";
    return binding;
}

// 词法阶段先拒绝可能被 Windows 解释成其他路径/设备的名称，后续文件存在性不是替代。
void test_safe_names() {
    CHECK(cred::is_safe_key_name("id_ed25519"));
    CHECK(cred::is_safe_key_name("id_ed25519.pub"));
    CHECK(cred::is_safe_key_name("a.b_c-d"));
    CHECK(cred::is_safe_key_name("keys/id_ed25519"));
    CHECK(cred::is_safe_key_name("keys\\id_ed25519"));
    CHECK(cred::is_safe_key_name("Keys/id_ed25519"));

    CHECK(!cred::is_safe_key_name(""));
    CHECK(!cred::is_safe_key_name("."));
    CHECK(!cred::is_safe_key_name(".."));
    CHECK(!cred::is_safe_key_name("../outside.key"));
    CHECK(!cred::is_safe_key_name("..\\outside.key"));
    CHECK(!cred::is_safe_key_name("keys/../outside.key"));
    CHECK(!cred::is_safe_key_name("keys/../../outside.key"));
    CHECK(!cred::is_safe_key_name("keys/./id"));
    CHECK(!cred::is_safe_key_name("/absolute"));
    CHECK(!cred::is_safe_key_name("\\absolute"));
    CHECK(!cred::is_safe_key_name("C:\\absolute"));
    CHECK(!cred::is_safe_key_name("C:/absolute"));
    CHECK(!cred::is_safe_key_name("C:id"));
    CHECK(!cred::is_safe_key_name("keys/C:/id"));
    CHECK(!cred::is_safe_key_name("name:stream"));
    CHECK(!cred::is_safe_key_name("keys/name:stream"));
    CHECK(!cred::is_safe_key_name("keys/"));
    CHECK(!cred::is_safe_key_name("keys/a/b"));
    CHECK(!cred::is_safe_key_name("keys//a"));
    CHECK(!cred::is_safe_key_name("bad/name"));
    CHECK(!cred::is_safe_key_name("con"));
    CHECK(!cred::is_safe_key_name("NUL.txt"));
    CHECK(!cred::is_safe_key_name("com1"));
    CHECK(!cred::is_safe_key_name("trailing."));
    CHECK(!cred::is_safe_key_name("trailing "));
    CHECK(!cred::is_safe_key_name("a*b"));
    CHECK(!cred::is_safe_key_name("a?b"));
}

void test_resolve_valid() {
    const std::filesystem::path folder = test_dir("resolve_valid");
    std::filesystem::create_directories(folder / "keys");
    write_empty(folder / "keys" / "id_test");

    cred::AuthBinding binding = gitea_binding();
    cred::SshIdentity identity;
    std::string error;

    CHECK(cred::resolve_ssh_identity(binding, folder, "taishi", identity,
                                     error));
    CHECK(error.empty());
    CHECK(identity.host == binding.host);
    CHECK(identity.user == binding.username);
    CHECK(identity.key_name == "id_test");
    CHECK(identity.key_path.filename() ==
          std::filesystem::path("id_test"));
    CHECK(identity.key_path.parent_path().filename() ==
          std::filesystem::path("keys"));
    CHECK(std::filesystem::equivalent(identity.key_path,
                                      folder / "keys" / "id_test"));

    // 简单文件名形式与 keys/ 前缀形式等价。
    binding.ssh_key = "id_test";
    CHECK(cred::resolve_ssh_identity(binding, folder, "taishi", identity,
                                     error));
    CHECK(identity.key_name == "id_test");
    CHECK(std::filesystem::equivalent(identity.key_path,
                                      folder / "keys" / "id_test"));
}

// 只有显式读取函数返回夹具文本；失败须清空旧 text，防止调用者误用上次结果。
void test_read_managed_key() {
    const std::filesystem::path folder = test_dir("read_key");
    std::filesystem::create_directories(folder / "keys");
    write_text(folder / "keys" / "id_test", "KEY-MARKER-9137");
    write_text(folder / "outside", "OUTSIDE-MARKER");

    std::string text;
    std::string error;
    CHECK(cred::read_managed_key_text(folder, "keys/id_test", text, error));
    CHECK(error.empty());
    CHECK(text == "KEY-MARKER-9137");

    text = "stale";
    error.clear();
    CHECK(!cred::read_managed_key_text(folder, "keys/missing", text, error));
    CHECK(text.empty());
    CHECK(!error.empty());

    text = "stale";
    error.clear();
    CHECK(!cred::read_managed_key_text(folder, "../outside", text, error));
    CHECK(text.empty());
    CHECK(!error.empty());
}

void test_resolve_rejects() {
    const std::filesystem::path folder = test_dir("resolve_rejects");
    std::filesystem::create_directories(folder / "keys");
    std::filesystem::create_directories(folder / "keys" / "adir");
    write_empty(folder / "keys" / "good");
    write_empty(folder / "outside.key");

    const auto expect_fail = [&](const cred::AuthBinding& binding,
                                 const std::string& machine) {
        cred::SshIdentity identity;
        std::string error;
        const bool ok =
            cred::resolve_ssh_identity(binding, folder, machine, identity,
                                       error);
        CHECK(!ok);
        CHECK(!error.empty());
    };

    cred::AuthBinding binding = gitea_binding();

    binding.host.clear();
    expect_fail(binding, "taishi");

    binding = gitea_binding();
    binding.username.clear();
    expect_fail(binding, "taishi");

    binding = gitea_binding();
    binding.ssh_key.clear();
    expect_fail(binding, "taishi");

    binding = gitea_binding();
    binding.host = "bad host";
    expect_fail(binding, "taishi");

    binding = gitea_binding();
    binding.ssh_key = "keys/missing";
    expect_fail(binding, "taishi");

    binding = gitea_binding();
    binding.ssh_key = "keys/adir";
    expect_fail(binding, "taishi");

    binding = gitea_binding();
    binding.ssh_key = "../outside.key";
    expect_fail(binding, "taishi");

    binding = gitea_binding();
    binding.ssh_key = "keys/../outside.key";
    expect_fail(binding, "taishi");

    // host 不能成为命令选项。
    binding = gitea_binding();
    binding.host = "-oProxyCommand=invalid";
    binding.ssh_key = "keys/good";
    expect_fail(binding, "taishi");

    // 空 folder 不能被解释成相对路径 "keys"。
    cred::SshIdentity identity;
    std::string error;
    CHECK(!cred::resolve_ssh_identity(gitea_binding(),
                                      std::filesystem::path(), "taishi",
                                      identity, error));
    CHECK(!error.empty());
}

// 这里仅验证 host 原样解析，不代表任意设备已获使用权限，真实 placement 在上层。
void test_jsonl_hosts_without_personal_exceptions() {
    const std::filesystem::path folder = test_dir("d4");
    std::filesystem::create_directories(folder / "keys");
    write_empty(folder / "keys" / "good");

    cred::AuthBinding binding = gitea_binding();
    binding.host = "github.com";
    binding.ssh_key = "keys/good";

    cred::SshIdentity identity;
    std::string error;

    CHECK(cred::resolve_ssh_identity(binding, folder, "taishi", identity,
                                      error));
    CHECK(cred::resolve_ssh_identity(binding, folder, "jiguang", identity,
                                     error));
    CHECK(identity.host == "github.com");
    CHECK(cred::resolve_ssh_identity(binding, folder, "tianxuan", identity,
                                     error));

    // host 原样保留，不从源码白名单推断可用性。
    binding.host = "github.com:443";
    CHECK(cred::resolve_ssh_identity(binding, folder, "jiguang", identity,
                                     error));
    CHECK(identity.host == "github.com:443");

    // 已选凭证在任意机器名下使用相同解析规则。
    binding = gitea_binding();
    binding.ssh_key = "keys/good";
    CHECK(cred::resolve_ssh_identity(binding, folder, "taishi", identity,
                                     error));

    // 新增 JSONL host 不需要改源码。
    for (const char* host :
         {"ssh.example.test", "192.0.2.4", "[2001:db8::1]"}) {
        binding = gitea_binding();
        binding.host = host;
        binding.ssh_key = "keys/good";
        error.clear();
        CHECK(cred::resolve_ssh_identity(binding, folder, "taishi", identity,
                                         error));
        CHECK(identity.host == host);
    }
}

void test_ensure_managed_keys_dir() {
    const std::filesystem::path folder = test_dir("ensure");
    std::filesystem::path keys_dir;
    std::string error;

    CHECK(cred::ensure_managed_keys_dir(folder, keys_dir, error));
    CHECK(error.empty());
    CHECK(std::filesystem::is_directory(keys_dir));
    CHECK(keys_dir.filename() == std::filesystem::path("keys"));
    CHECK(keys_dir.parent_path() == folder);

    // 幂等。
    std::filesystem::path again;
    CHECK(cred::ensure_managed_keys_dir(folder, again, error));
    CHECK(again == keys_dir);

    // folder 不存在：不创建。
    std::filesystem::path missing_keys = std::filesystem::path("stale");
    error.clear();
    CHECK(!cred::ensure_managed_keys_dir(folder / "missing", missing_keys,
                                         error));
    CHECK(!error.empty());
    CHECK(missing_keys.empty());
    CHECK(!std::filesystem::exists(folder / "missing"));

    // folder 为空。
    error.clear();
    CHECK(!cred::ensure_managed_keys_dir(std::filesystem::path(), missing_keys,
                                         error));
    CHECK(!error.empty());

    // keys 已存在但是普通文件。
    const std::filesystem::path file_folder = test_dir("ensure_file");
    write_empty(file_folder / "keys");
    error.clear();
    CHECK(!cred::ensure_managed_keys_dir(file_folder, missing_keys, error));
    CHECK(!error.empty());
    CHECK(missing_keys.empty());
}

// 文件与 keys 目录两个方向分别制造重解析点；任一无法构造都如实报告环境跳过。
void test_symlink_rejection() {
    // 密钥文件的符号链接或重解析点。
    const std::filesystem::path file_folder = test_dir("symlink_file");
    std::filesystem::create_directories(file_folder / "keys");
    write_empty(file_folder / "target.key");
    std::filesystem::create_directories(file_folder / "target_dir");
    bool file_link = try_create_symlink(file_folder / "target.key",
                                        file_folder / "keys" / "link.key",
                                        false);
    if (!file_link) {
        file_link = try_create_junction(file_folder / "target_dir",
                                        file_folder / "keys" / "link.key");
    }
    if (file_link) {
        cred::AuthBinding binding = gitea_binding();
        binding.ssh_key = "keys/link.key";
        cred::SshIdentity identity;
        std::string error;
        CHECK(!cred::resolve_ssh_identity(binding, file_folder, "taishi",
                                          identity, error));
        CHECK(!error.empty());
    } else {
        std::cout << "skip: cannot create file reparse point\n";
    }

    // keys 目录本身是符号链接/重解析点。
    const std::filesystem::path dir_folder = test_dir("symlink_dir");
    std::filesystem::create_directories(dir_folder / "outside");
    bool dir_link = try_create_symlink(dir_folder / "outside",
                                       dir_folder / "keys", true);
    if (!dir_link) {
        dir_link = try_create_junction(dir_folder / "outside",
                                       dir_folder / "keys");
    }
    if (dir_link) {
        cred::AuthBinding binding = gitea_binding();
        binding.ssh_key = "keys/whatever";
        cred::SshIdentity identity;
        std::string error;
        CHECK(!cred::resolve_ssh_identity(binding, dir_folder, "taishi",
                                          identity, error));
        CHECK(!error.empty());

        std::filesystem::path keys_dir;
        std::string ensure_error;
        CHECK(!cred::ensure_managed_keys_dir(dir_folder, keys_dir,
                                             ensure_error));
        CHECK(!ensure_error.empty());
    } else {
        std::cout << "skip: cannot create directory reparse point\n";
    }
}

}  // namespace

int main() {
    g_root = std::filesystem::temp_directory_path() /
             ("cred_ssh_tests_" + std::to_string(GetCurrentProcessId()));
    std::error_code ec;
    std::filesystem::remove_all(g_root, ec);
    std::filesystem::create_directories(g_root, ec);

    test_safe_names();
    test_resolve_valid();
    test_read_managed_key();
    test_resolve_rejects();
    test_jsonl_hosts_without_personal_exceptions();
    test_ensure_managed_keys_dir();
    test_symlink_rejection();

    std::filesystem::remove_all(g_root, ec);

    if (g_failures == 0) {
        std::cout << "cred_ssh_tests: all passed\n";
        return 0;
    }
    std::cerr << "cred_ssh_tests: " << g_failures << " failure(s)\n";
    return 1;
}
