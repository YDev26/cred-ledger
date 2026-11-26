// 授权等模块共用的严格 UTC 秒解析声明，不负责获取“现在”。
// 接受的实际格式为完整秒加大写 Z；不是覆盖所有 RFC3339 变体的通用库。
#pragma once

#include <cstdint>
#include <string>

namespace cred {
// 严格解析 UTC 秒；保持现有 MSVC CRT 日期范围，失败不改输出。
// 成功才修改 epoch；失败时调用方不可使用上次残留值作为新输入的时间。
bool parse_utc_rfc3339(const std::string& text, int64_t& epoch);
}  // namespace cred
