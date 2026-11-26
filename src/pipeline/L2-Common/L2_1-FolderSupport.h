// CAS（比较预期版本后写入）用于拒绝过期提交；具体比较修订号还是尾事件，以本文件接口为准。
// 普通文件追加、临时文件替换和本地/UTC 时间格式工具。
// 这些原语不校验 JSONL schema，不比较 revision，也不构成多文件事务；由上层在正确锁下使用。
#pragma once

#include "pipeline/L1-Core/L1-Utc.h"
#include <filesystem>
#include <istream>
#include <string>

namespace cred {

enum class ByteReadStatus { ok, missing, stat_failed, not_regular, open_failed, too_large, read_failed };
enum class ByteReadPhase { existence, size, open, read, complete };
struct ByteReadResult {
    ByteReadStatus status = ByteReadStatus::read_failed;
    ByteReadPhase phase = ByteReadPhase::read;
    std::string bytes;
};
// 完整原字节读取；失败不返回前缀。容量由调用方显式决定，不提供默认限制或原子快照保证。
ByteReadResult read_file_bytes(const std::filesystem::path& path, std::size_t max_bytes);
namespace detail {
// 同一读取循环接受借用流，供文件入口和故障注入验证；不关闭流或解析内容。
ByteReadResult read_stream_bytes(std::istream& input, std::size_t max_bytes);
}
// 尽力保留一个.1备份；调用方先关闭输出流并保持原锁，维护失败不替代业务写入结果。
void rotate_file_backup(const std::filesystem::path& path, std::uintmax_t max_bytes);

// 当前凭证夹、授权写入和审计共用的最小 I/O/时间工具；无旧后端依赖。
// 按字节追加并补行尾，返回写入结果；并发协调和事件语义不在此处实现。
bool append_line(const std::filesystem::path& path, const std::string& line,
                 std::string& error);
// 写临时文件后替换目标，只保证这条替换路径的行为；调用方负责锁、CAS 和必要备份。
bool write_text_atomic(const std::filesystem::path& path,
                       const std::string& content, std::string& error);
// 仅写缺失文件；加锁后重新检查，初始化目录与事件分区共用，不覆盖已有用户资料。
bool seed_text_file(const std::filesystem::path& path,const std::string& bytes,std::string& error,bool require_new=false);
// 保留既有初始化文件名规则：ASCII字母数字与-_原样，否则按UTF-8字节转hex。
std::string seed_filename_id(const std::string& id);
std::string today_iso();
std::string now_iso8601_utc();

}  // namespace cred
