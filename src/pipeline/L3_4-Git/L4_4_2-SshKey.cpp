// 把 SSH 定位串限制为 keys 的直接文件，检查 Windows 保留名、重解析点和规范化边界。
// resolve 路径/身份不读私钥；只有明确调用 read_managed_key_text 才返回文本副本。
// 这些是读取前的文件系统检查，不建立跨检查/打开的原子保证，也不自动修改 ACL。
#include "pipeline/L3_4-Git/L4_4_2-SshKey.h"

#include <cctype>
#include <fstream>
#include <iterator>
#include <system_error>
#include <utility>

#include "pipeline/L3_4-Git/L4_4_1-HostPolicy.h"

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace cred {
namespace {

bool equals_ignore_case(const std::string& a, const std::string& b) {
    if (a.size() != b.size()) return false;
    for (std::size_t i = 0; i < a.size(); ++i) {
        const auto ca = static_cast<unsigned char>(a[i]);
        const auto cb = static_cast<unsigned char>(b[i]);
        if (std::tolower(ca) != std::tolower(cb)) return false;
    }
    return true;
}

bool has_bad_filename_char(const std::string& name) {
    for (const char raw : name) {
        const auto c = static_cast<unsigned char>(raw);
        if (c < 0x20 || c == 0x7f) return true;
        switch (c) {
            case '<':
            case '>':
            case ':':  // ADS / 盘符
            case '"':
            case '/':
            case '\\':
            case '|':
            case '?':
            case '*':
                return true;
            default:
                break;
        }
    }
    return false;
}

// Windows 设备名即使加扩展名仍可能指向设备，因此检查第一个点之前的主干。
bool is_reserved_dos_name(const std::string& name) {
    std::string stem = name;
    const std::string::size_type dot = stem.find('.');
    if (dot != std::string::npos) stem.resize(dot);

    std::string upper;
    upper.reserve(stem.size());
    for (const char raw : stem) {
        upper.push_back(static_cast<char>(
            std::toupper(static_cast<unsigned char>(raw))));
    }
    if (upper == "CON" || upper == "PRN" || upper == "AUX" ||
        upper == "NUL") {
        return true;
    }
    if (upper.size() == 4 &&
        (upper.compare(0, 3, "COM") == 0 || upper.compare(0, 3, "LPT") == 0) &&
        upper[3] >= '1' && upper[3] <= '9') {
        return true;
    }
    return false;
}

bool is_simple_key_filename(const std::string& name) {
    if (name.empty() || name == "." || name == "..") return false;
    // Windows 会去掉末尾的点和空格，容易产生别名冲突。
    if (name.back() == '.' || name.back() == ' ') return false;
    if (has_bad_filename_char(name)) return false;
    if (is_reserved_dos_name(name)) return false;
    return true;
}

std::string key_basename(const std::string& name) {
    const std::string::size_type slash = name.find_first_of("/\\");
    if (slash == std::string::npos) return name;
    return name.substr(slash + 1);
}

// Windows 重解析点不止符号链接，junction 等也会改路径去向，需额外检查属性。
bool is_reparse_point(const std::filesystem::path& path) {
#ifdef _WIN32
    const DWORD attributes = GetFileAttributesW(path.wstring().c_str());
    return attributes != INVALID_FILE_ATTRIBUTES &&
           (attributes & FILE_ATTRIBUTE_REPARSE_POINT) != 0;
#else
    std::error_code ec;
    return std::filesystem::is_symlink(path, ec);
#endif
}

bool validate_existing_keys_dir(const std::filesystem::path& keys_dir,
                                std::string& error) {
    std::error_code ec;
    if (!std::filesystem::exists(keys_dir, ec) || ec) {
        error = "keys 目录不存在";
        return false;
    }
    ec.clear();
    if (std::filesystem::is_symlink(keys_dir, ec)) {
        error = "keys 目录是符号链接";
        return false;
    }
    if (ec) {
        error = "无法检查 keys 目录";
        return false;
    }
    if (is_reparse_point(keys_dir)) {
        error = "keys 目录是重解析点";
        return false;
    }
    ec.clear();
    if (!std::filesystem::is_directory(keys_dir, ec) || ec) {
        error = "keys 不是目录";
        return false;
    }
    return true;
}

}  // namespace

// 兼容纯文件名或单层 keys/ 前缀；拒绝其他目录/盘符/ADS，不能把任意绝对路径当密钥。
bool is_safe_key_name(const std::string& name) {
    if (name.empty()) return false;
    const std::string::size_type slash = name.find_first_of("/\\");
    if (slash == std::string::npos) return is_simple_key_filename(name);
    if (!equals_ignore_case(name.substr(0, slash), "keys")) return false;
    const std::string rest = name.substr(slash + 1);
    // "keys/" 后必须是单一文件名，不能再有目录层级。
    if (rest.find_first_of("/\\") != std::string::npos) return false;
    return is_simple_key_filename(rest);
}

// 输出先清空；所有检查通过后只返回规范绝对路径，不打开 SSH 会话或运行 ssh.exe。
bool resolve_managed_key_path(const std::filesystem::path& folder,
                              const std::string& ssh_key,
                              std::filesystem::path& key_path,
                              std::string& error) {
    error.clear();
    key_path.clear();

    if (folder.empty()) {
        error = "凭证目录为空";
        return false;
    }
    if (ssh_key.empty()) {
        error = "缺少 ssh_key";
        return false;
    }
    if (!is_safe_key_name(ssh_key)) {
        error = "ssh_key 名称不安全";
        return false;
    }

    const std::filesystem::path keys_dir = folder / "keys";
    if (!validate_existing_keys_dir(keys_dir, error)) return false;

    const std::string name = key_basename(ssh_key);
    const std::filesystem::path candidate =
        keys_dir / std::filesystem::u8path(name);

    std::error_code ec;
    if (!std::filesystem::exists(candidate, ec) || ec) {
        error = "SSH key 不存在";
        return false;
    }
    ec.clear();
    if (std::filesystem::is_symlink(candidate, ec)) {
        error = "SSH key 是符号链接";
        return false;
    }
    if (ec) {
        error = "无法检查 SSH key";
        return false;
    }
    if (is_reparse_point(candidate)) {
        error = "SSH key 是重解析点";
        return false;
    }
    ec.clear();
    if (!std::filesystem::is_regular_file(candidate, ec) || ec) {
        error = "SSH key 不是普通文件";
        return false;
    }

    // 规范化后必须仍是 keys/ 的直接子文件，防止路径别名逃逸。
    ec.clear();
    const std::filesystem::path canonical_keys =
        std::filesystem::weakly_canonical(keys_dir, ec);
    if (ec) {
        error = "无法解析 keys 目录";
        return false;
    }
    ec.clear();
    const std::filesystem::path canonical_key =
        std::filesystem::weakly_canonical(candidate, ec);
    if (ec) {
        error = "无法解析 SSH key 路径";
        return false;
    }
    if (canonical_key.parent_path() != canonical_keys) {
        error = "SSH key 路径越界";
        return false;
    }

    key_path = canonical_key;
    return true;
}

// 检查文件大小后读入内存；调用方不能把返回 text 放日志，失败时不可使用部分结果。
bool read_managed_key_text(const std::filesystem::path& folder,
                           const std::string& ssh_key, std::string& text,
                           std::string& error) {
    text.clear();
    std::filesystem::path path;
    if (!resolve_managed_key_path(folder, ssh_key, path, error)) return false;

    std::error_code ec;
    const std::uintmax_t size = std::filesystem::file_size(path, ec);
    if (ec) {
        error = "无法读取 SSH key 大小";
        return false;
    }
    constexpr std::uintmax_t kMaxKeyBytes = 256 * 1024;
    if (size > kMaxKeyBytes) {
        error = "SSH key 文件过大";
        return false;
    }

    std::ifstream in(path, std::ios::binary);
    if (!in) {
        error = "无法读取 SSH key";
        return false;
    }
    text.assign(std::istreambuf_iterator<char>(in),
                std::istreambuf_iterator<char>());
    if (in.bad()) {
        text.clear();
        error = "无法读取 SSH key";
        return false;
    }
    return true;
}

// 借用已解析 binding，检查 host/user 与受管路径；machine 参数本身不赋予设备权限。
bool resolve_ssh_identity(const AuthBinding& binding,
                          const std::filesystem::path& folder,
                          const std::string& machine, SshIdentity& identity,
                          std::string& error) {
    error.clear();
    identity = SshIdentity{};
    (void)machine;  // 设备可用性由调用方按 JSONL placement 判定。

    if (binding.host.empty()) {
        error = "缺少 host";
        return false;
    }
    if (binding.username.empty()) {
        error = "缺少 username";
        return false;
    }
    if (normalize_auth_host(binding.host).empty()) {
        error = "host 无效";
        return false;
    }

    std::filesystem::path key_path;
    if (!resolve_managed_key_path(folder, binding.ssh_key, key_path, error)) {
        return false;
    }

    SshIdentity resolved;
    resolved.host = binding.host;
    resolved.user = binding.username;
    resolved.key_path = key_path;
    resolved.key_name = key_basename(binding.ssh_key);
    identity = std::move(resolved);
    return true;
}

// 已有目录只校验，不重建/覆盖；新建仅为普通 keys 目录，不在此生成密钥或改变授权。
bool ensure_managed_keys_dir(const std::filesystem::path& folder,
                             std::filesystem::path& keys_dir,
                             std::string& error) {
    error.clear();
    keys_dir.clear();

    if (folder.empty()) {
        error = "凭证目录为空";
        return false;
    }

    std::error_code ec;
    if (!std::filesystem::is_directory(folder, ec) || ec) {
        error = "凭证目录不存在或不是目录";
        return false;
    }

    const std::filesystem::path candidate = folder / "keys";
    ec.clear();
    if (!std::filesystem::exists(candidate, ec) || ec) {
        if (ec) {
            error = "无法检查 keys 目录";
            return false;
        }
        ec.clear();
        std::filesystem::create_directory(candidate, ec);
        if (ec) {
            error = "无法创建 keys 目录";
            return false;
        }
    }

    if (!validate_existing_keys_dir(candidate, error)) return false;

    // 当前没有设置或收紧 DACL；仅使用父目录继承权限。owner-only ACL 仍是后续设计，不能据此声明已隔离。
    keys_dir = candidate;
    return true;
}

}  // namespace cred
