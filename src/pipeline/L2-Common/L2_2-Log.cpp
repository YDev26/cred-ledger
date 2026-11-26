// 诊断日志流程：清理固定元数据 → 进程内互斥 → 按需轮转 → 追加一行并 flush。
// 所有公开写入口吞掉日志异常，不能把它当作必须持久化成功的授权审计。
// mutex 只协调本进程线程；文件轮转不是跨进程事务，敏感性仍由调用方约束输入。

#include "pipeline/L2-Common/L2_2-Log.h"
#include "pipeline/L2-Common/L2_1-FolderSupport.h"

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <fstream>
#include <mutex>
#include <string>
#include <system_error>
#include <utility>

#include <nlohmann/json.hpp>

#ifdef _WIN32
#include <windows.h>
#endif

#include "pipeline/L2-Common/L2_1-FolderSupport.h"
#include "pipeline/L2-Common/L2_2-Platform.h"

namespace cred {
namespace {

constexpr std::size_t kMaxLogBytes = 1024 * 1024;
constexpr std::size_t kMaxFieldBytes = 512;
constexpr std::size_t kMaxKeyBytes = 64;

// 流、路径、enabled 在同一把锁下变化，避免当前进程内写入与关闭／轮转交错。
std::mutex g_mutex;
std::ofstream g_out;
std::filesystem::path g_path;
bool g_enabled = false;

bool IsUtf8Continuation(unsigned char c) {
    return (c & 0xC0) == 0x80;
}

// 截断时回退到 UTF-8 字符边界；不做完整 UTF-8 合法性校验，JSON 输出时另用替换策略。
std::string TruncateUtf8(std::string text, std::size_t max_bytes) {
    if (text.size() <= max_bytes) return text;
    std::size_t cut = max_bytes;
    while (cut > 0 &&
           IsUtf8Continuation(static_cast<unsigned char>(text[cut]))) {
        --cut;
    }
    text.resize(cut);
    return text;
}

std::string SanitizeText(std::string_view value) {
    std::string out;
    out.reserve(std::min<std::size_t>(value.size(), kMaxFieldBytes + 4));
    for (unsigned char c : value) {
        if (out.size() >= kMaxFieldBytes + 4) break;
        if (c == '\r' || c == '\n' || c == '\0' || c < 0x20) {
            out.push_back(' ');
        } else {
            out.push_back(static_cast<char>(c));
        }
    }
    return TruncateUtf8(std::move(out), kMaxFieldBytes);
}

std::string SanitizeName(std::string_view value) {
    std::string out;
    out.reserve(std::min<std::size_t>(value.size(), kMaxKeyBytes));
    for (unsigned char c : value) {
        if (out.size() >= kMaxKeyBytes) break;
        const unsigned char lower =
            static_cast<unsigned char>(std::tolower(c));
        if ((lower >= 'a' && lower <= 'z') ||
            (lower >= '0' && lower <= '9') ||
            lower == '.' || lower == '_' || lower == '-') {
            out.push_back(static_cast<char>(lower));
        } else {
            out.push_back('_');
        }
    }
    if (out.empty()) return "unknown";
    return out;
}

bool IsReservedKey(const std::string& key) {
    return key == "ts" || key == "level" || key == "event";
}

// 仅按键名的子串识别，无法证明字段值不含秘密；业务调用方仍须只传固定元数据。
bool IsSecretKey(const std::string& key) {
    static const char* const kDenied[] = {
        "password", "passwd", "secret", "token", "auth_key",
        "authorization", "cookie", "api_key", "apikey", "private_key",
        "access_key", "session_key", "ssh_key", "bearer"};
    for (const char* denied : kDenied) {
        if (key.find(denied) != std::string::npos) return true;
    }
    return false;
}

bool OpenLocked(const std::filesystem::path& path) {
    g_out.close();
    g_enabled = false;
    g_path = path;
    if (path.empty()) return false;

    std::error_code ec;
    const auto parent = path.parent_path();
    if (!parent.empty()) std::filesystem::create_directories(parent, ec);

    rotate_file_backup(path, kMaxLogBytes);
    g_out.open(path, std::ios::binary | std::ios::app);
    g_enabled = g_out.is_open();
    return g_enabled;
}

void MaybeRotateLocked() {
    if (!g_enabled || g_path.empty()) return;
    std::error_code ec;
    const auto size = std::filesystem::file_size(g_path, ec);
    if (ec || size <= kMaxLogBytes) return;

    g_out.close();
    rotate_file_backup(g_path, kMaxLogBytes);
    g_out.open(g_path, std::ios::binary | std::ios::app);
    g_enabled = g_out.is_open();
}

}  // namespace

const char* LogLevelName(LogLevel level) noexcept {
    switch (level) {
    case LogLevel::Debug: return "debug";
    case LogLevel::Info: return "info";
    case LogLevel::Warn: return "warn";
    case LogLevel::Error: return "error";
    }
    return "unknown";
}

std::filesystem::path DefaultLogPath() {
    return cred_audit_dir() / "cred.log.jsonl";
}

bool InitLog(const std::filesystem::path& path) {
    std::lock_guard<std::mutex> lock(g_mutex);
    try {
        return OpenLocked(path.empty() ? DefaultLogPath() : path);
    } catch (...) {
        g_enabled = false;
        g_out.close();
        return false;
    }
}

void ShutdownLog() {
    std::lock_guard<std::mutex> lock(g_mutex);
    g_enabled = false;
    g_out.close();
    g_path.clear();
}

bool LogEnabled() {
    std::lock_guard<std::mutex> lock(g_mutex);
    return g_enabled && g_out.is_open();
}

namespace {
// 同步消费借用字段并封装为自有 JSON；写流失败时禁用日志，其他异常由 catch 忽略。
// 不自动重试，且同步文件写入／flush 仍可能耗时，不能宣称日志没有延迟。
void LogWriteVector(LogLevel level, std::string_view event,
                    const std::vector<LogField>& fields) {
    std::lock_guard<std::mutex> lock(g_mutex);
    if (!g_enabled || !g_out.is_open()) return;

    try {
        MaybeRotateLocked();
        if (!g_enabled || !g_out.is_open()) return;

        nlohmann::ordered_json json;
        json["ts"] = now_iso8601_utc();
        json["level"] = LogLevelName(level);
        json["event"] = SanitizeName(event);

        nlohmann::ordered_json values =
            nlohmann::ordered_json::object();
        for (const LogField& field : fields) {
            const std::string key = SanitizeName(field.key);
            if (IsReservedKey(key)) continue;
            if (IsSecretKey(key)) {
                values[key] = "[redacted]";
            } else {
                values[key] = SanitizeText(field.value);
            }
        }
        if (!values.empty()) json["fields"] = std::move(values);

        const std::string line = json.dump(
            -1, ' ', false, nlohmann::json::error_handler_t::replace);
        g_out << line << '\n';
        g_out.flush();
        if (!g_out) {
            g_enabled = false;
            return;
        }
#ifdef _DEBUG
        OutputDebugStringA(line.c_str());
        OutputDebugStringA("\n");
#endif
    } catch (...) {
        // 诊断失败不改变调用方成功／失败语义；不能把这一策略套到要求确认写入的审计上。
    }
}
}

void LogWrite(LogLevel level, std::string_view event,
              std::initializer_list<LogField> fields) {
    try {
        const std::vector<LogField> values(fields.begin(), fields.end());
        LogWriteVector(level, event, values);
    } catch (...) {
    }
}

void LogWrite(LogLevel level, std::string_view event,
              const std::vector<LogField>& fields) {
    try { LogWriteVector(level, event, fields); } catch (...) {}
}

ScopedLogTimer::ScopedLogTimer(std::string event, LogLevel level)
    : event_(std::move(event)), level_(level), started_(std::chrono::steady_clock::now()) {}

// steady_clock 只用于耗时差，系统墙钟调整不会把一次操作算成负时长。
ScopedLogTimer::~ScopedLogTimer() noexcept {
    try {
        const auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::steady_clock::now() - started_).count();
        std::vector<LogField> fields;
        fields.reserve(fields_.size() + 2);
        std::string elapsed_text = std::to_string(std::max<int64_t>(0, elapsed));
        fields.push_back({"duration_ms", elapsed_text});
        if (!result_.empty()) fields.push_back({"result", result_});
        for (const auto& field : fields_) fields.push_back({field.first, field.second});
        LogWrite(level_, event_, fields);
    } catch (...) {
    }
}

void ScopedLogTimer::Field(std::string key, std::string value) {
    if (fields_.size() < 8) fields_.emplace_back(std::move(key), std::move(value));
}

void ScopedLogTimer::Result(std::string value) { result_ = std::move(value); }

}  // namespace cred
