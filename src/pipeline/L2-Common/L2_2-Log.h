// 运行诊断日志 API：用于固定事件名、原因码和耗时；不替代 FolderAudit 的业务审计契约。
// 调用方绝不能传入凭证值、请求正文、认证头或完整 URL；按键名屏蔽只是补充防线。

#pragma once

// JSONL 每行一个诊断对象；业务审计的格式、失败策略和授权含义由 FolderAudit 维护。

#include <filesystem>
#include <initializer_list>
#include <string_view>
#include <chrono>
#include <string>
#include <utility>
#include <vector>

namespace cred {

enum class LogLevel { Debug, Info, Warn, Error };

const char* LogLevelName(LogLevel level) noexcept;

// 两个 string_view 都借用调用方内存，只在同步 LogWrite 调用期间使用，不会排队保存。
struct LogField {
    std::string_view key;
    std::string_view value;
};

// 空路径使用 DefaultLogPath；初始化会关闭旧流并尝试打开新目标。
// 创建父目录／打开失败返回 false，之后写日志静默忽略；不会据日志失败取消业务。
bool InitLog(const std::filesystem::path& path = {});
void ShutdownLog();
bool LogEnabled();
std::filesystem::path DefaultLogPath();

// 不向调用方抛异常，同步串行写入并 flush；保留字段不能覆盖 ts／level／event。
// 敏感键名的值替换为 [redacted]，但普通键下的秘密不会被自动识别，必须由调用方避免传入。
void LogWrite(LogLevel level, std::string_view event,
              std::initializer_list<LogField> fields = {});
void LogWrite(LogLevel level, std::string_view event,
              const std::vector<LogField>& fields);

// RAII 耗时记录：构造保存单调时钟起点，析构统一输出 duration_ms、结果及最多8个附加字段。
// 自有字符串保证活到析构；不可复制以免重复计时。日志禁用／异常时不影响业务退出。
class ScopedLogTimer final {
public:
    explicit ScopedLogTimer(std::string event, LogLevel level = LogLevel::Info);
    ~ScopedLogTimer() noexcept;
    ScopedLogTimer(const ScopedLogTimer&) = delete;
    ScopedLogTimer& operator=(const ScopedLogTimer&) = delete;
    void Field(std::string key, std::string value);
    void Result(std::string value);
private:
    std::string event_;
    std::string result_;
    LogLevel level_;
    std::chrono::steady_clock::time_point started_;
    std::vector<std::pair<std::string, std::string>> fields_;
};

}  // namespace cred
