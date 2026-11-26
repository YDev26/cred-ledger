// Windows 文件原语：创建父目录，追加行或写临时文件再替换，最后提供时间文本。
// “原子替换”不等于读取比较也原子；也不意味着数据和审计可一起提交。
#include "pipeline/L2-Common/L2_1-FolderSupport.h"
#include "pipeline/L2-Common/L2_1-FolderModel.h"

#include <ctime>
#include <array>
#include <algorithm>
#include <fstream>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace cred {
ByteReadResult detail::read_stream_bytes(std::istream& input, std::size_t max_bytes) {
    std::string bytes;
    std::array<char, 8192> buffer;
    for (;;) {
        const auto remaining = max_bytes - bytes.size();
        const auto count = static_cast<std::streamsize>(std::min(remaining, buffer.size()));
        // 达到限额时只读一个探测字节，避免max_bytes+1溢出或按文件大小预分配。
        input.read(buffer.data(), count ? count : 1);
        const auto received = input.gcount();
        if (input.bad() || (input.fail() && !input.eof())) return {};
        if (!count && received) return {ByteReadStatus::too_large, ByteReadPhase::read, {}};
        bytes.append(buffer.data(), static_cast<std::size_t>(received));
        if (input.eof()) return {ByteReadStatus::ok, ByteReadPhase::complete, std::move(bytes)};
    }
}

ByteReadResult read_file_bytes(const std::filesystem::path& path, std::size_t max_bytes) {
    std::error_code ec;
    const bool exists = std::filesystem::exists(path, ec);
    if (ec) return {ByteReadStatus::stat_failed, ByteReadPhase::existence, {}};
    if (!exists) return {ByteReadStatus::missing, ByteReadPhase::existence, {}};
    const bool regular = std::filesystem::is_regular_file(path, ec);
    if (ec) return {ByteReadStatus::stat_failed, ByteReadPhase::size, {}};
    if (!regular) return {ByteReadStatus::not_regular, ByteReadPhase::size, {}};
    const auto size = std::filesystem::file_size(path, ec);
    if (ec) return {ByteReadStatus::stat_failed, ByteReadPhase::size, {}};
    if (size > max_bytes) return {ByteReadStatus::too_large, ByteReadPhase::size, {}};
    std::ifstream input(path, std::ios::binary);
    if (!input) return {ByteReadStatus::open_failed, ByteReadPhase::open, {}};
    return detail::read_stream_bytes(input, max_bytes);
}

void rotate_file_backup(const std::filesystem::path& path, std::uintmax_t max_bytes) {
    std::error_code ec;
    if (!std::filesystem::exists(path, ec) || ec) return;
    const auto size = std::filesystem::file_size(path, ec);
    if (ec || size <= max_bytes) return;
    const std::filesystem::path old = path.wstring() + L".1";
    std::filesystem::remove(old, ec);
    std::filesystem::rename(path, old, ec);
}

std::string seed_filename_id(const std::string& id){
    if(!id.empty()&&id.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_")==std::string::npos)return id;
    static constexpr char hex[]="0123456789abcdef";std::string result;
    for(unsigned char c:id){result+=hex[c>>4];result+=hex[c&15];}return result;
}
bool seed_text_file(const std::filesystem::path& path,const std::string& bytes,std::string& error,bool require_new){
    FolderWriteSession lock;if(!lock.Acquire(path,error)){error="workspace_locked";return false;}
    if(std::filesystem::exists(path)){if(require_new){error="folder_not_empty";return false;}return true;}
    if(!write_text_atomic(path,bytes,error)){error="workspace_write_failed";return false;}return true;
}

bool append_line(const std::filesystem::path& path, const std::string& line,
                 std::string& error) {
    std::error_code ec;
    const std::filesystem::path parent = path.parent_path();
    if (!parent.empty()) {
        std::filesystem::create_directories(parent, ec);
        if (ec) {
            error = "无法创建目录 " + parent.u8string() + ": " + ec.message();
            return false;
        }
    }

    const std::wstring wide_path = path.wstring();
    HANDLE handle = CreateFileW(wide_path.c_str(), FILE_APPEND_DATA,
                                FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                                OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (handle == INVALID_HANDLE_VALUE) {
        error = "无法写入 " + path.u8string() + " (GetLastError=" +
                std::to_string(GetLastError()) + ")";
        return false;
    }

    std::string payload = line;
    if (payload.empty() || payload.back() != '\n') payload.push_back('\n');
    DWORD written = 0;
    const BOOL ok = WriteFile(handle, payload.data(),
                              static_cast<DWORD>(payload.size()), &written,
                              nullptr);
    if (!ok || written != payload.size()) {
        error = "写入失败: " + path.u8string();
        CloseHandle(handle);
        return false;
    }
    FlushFileBuffers(handle);
    CloseHandle(handle);
    return true;
}

// 临时名含进程号但不是跨线程唯一名，依赖调用方正确串行化同目标写入。
// 文件写入或替换失败会返回错误并尝试删除临时文件，不自动恢复业务备份。
bool write_text_atomic(const std::filesystem::path& path,
                       const std::string& content, std::string& error) {
    std::error_code ec;
    const std::filesystem::path parent = path.parent_path();
    if (!parent.empty()) {
        std::filesystem::create_directories(parent, ec);
        if (ec) {
            error = "无法创建目录 " + parent.u8string() + ": " + ec.message();
            return false;
        }
    }

    const std::filesystem::path temp =
        parent / (path.filename().u8string() + ".tmp-" +
                  std::to_string(GetCurrentProcessId()));
    const std::wstring wide_temp = temp.wstring();
    HANDLE handle = CreateFileW(wide_temp.c_str(), GENERIC_WRITE, 0, nullptr,
                                CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    if (handle == INVALID_HANDLE_VALUE) {
        error = "无法创建临时文件 " + temp.u8string();
        return false;
    }
    DWORD written = 0;
    const BOOL ok = WriteFile(handle, content.data(),
                              static_cast<DWORD>(content.size()), &written,
                              nullptr);
    if (!ok || written != content.size()) {
        error = "写入临时文件失败: " + temp.u8string();
        CloseHandle(handle);
        std::filesystem::remove(temp, ec);
        return false;
    }
    FlushFileBuffers(handle);
    CloseHandle(handle);

    const std::wstring wide_path = path.wstring();
    if (!MoveFileExW(wide_temp.c_str(), wide_path.c_str(),
                     MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH)) {
        error = "替换文件失败: " + path.u8string() +
                " (GetLastError=" + std::to_string(GetLastError()) + ")";
        std::filesystem::remove(temp, ec);
        return false;
    }
    return true;
}

// 日期使用本地时区，适合资料日期；授权时间应使用下面的 UTC 秒格式。
std::string today_iso() {
    std::time_t now = std::time(nullptr);
    std::tm local{};
#if defined(_MSC_VER)
    localtime_s(&local, &now);
#else
    localtime_r(&now, &local);
#endif
    char buffer[16] = {0};
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d", &local);
    return std::string(buffer);
}

std::string now_iso8601_utc() {
    std::time_t now = std::time(nullptr);
    std::tm utc{};
#if defined(_MSC_VER)
    gmtime_s(&utc, &now);
#else
    gmtime_r(&now, &utc);
#endif
    char buffer[24] = {0};
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%dT%H:%M:%SZ", &utc);
    return std::string(buffer);
}

}  // namespace cred
