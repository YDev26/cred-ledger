// 先验证定长格式和日历范围，再调用 MSVC UTC 转换，避免非法日期被 CRT 自动归一化。
// 只支持 1970 年起、秒精度、大写 Z，拒绝偏移、闰秒和小数秒；不读系统时钟。
#include "pipeline/L1-Core/L1-Utc.h"

#include <cctype>
#include <ctime>

namespace cred {
namespace {

bool all_digits(const std::string& text) {
    if (text.empty()) return false;
    for (unsigned char c : text) {
        if (!std::isdigit(c)) return false;
    }
    return true;
}

}  // namespace

bool parse_utc_rfc3339(const std::string& text, int64_t& epoch) {
    if (text.size() != 20 || text[4] != '-' || text[7] != '-' ||
        text[10] != 'T' || text[13] != ':' || text[16] != ':' ||
        text[19] != 'Z') {
        return false;
    }
    if (!all_digits(text.substr(0, 4)) || !all_digits(text.substr(5, 2)) ||
        !all_digits(text.substr(8, 2)) || !all_digits(text.substr(11, 2)) ||
        !all_digits(text.substr(14, 2)) || !all_digits(text.substr(17, 2))) {
        return false;
    }
    const int year = std::stoi(text.substr(0, 4));
    const int month = std::stoi(text.substr(5, 2));
    const int day = std::stoi(text.substr(8, 2));
    const int hour = std::stoi(text.substr(11, 2));
    const int minute = std::stoi(text.substr(14, 2));
    const int second = std::stoi(text.substr(17, 2));
    if (year < 1970 || month < 1 || month > 12 || day < 1 || hour > 23 ||
        minute > 59 || second > 59) {
        return false;
    }
// 必须先核对真实月天数，再交 CRT；否则 2 月 30 日可能悄悄变成 3 月。
    static const int kDays[] = {31, 28, 31, 30, 31, 30,
                                31, 31, 30, 31, 30, 31};
    const bool leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
    const int max_day = kDays[month - 1] + (month == 2 && leap ? 1 : 0);
    if (day > max_day) return false;

    std::tm tm{};
    tm.tm_year = year - 1900;
    tm.tm_mon = month - 1;
    tm.tm_mday = day;
    tm.tm_hour = hour;
    tm.tm_min = minute;
    tm.tm_sec = second;
    const time_t value = _mkgmtime64(&tm);
    if (value == static_cast<time_t>(-1)) return false;
// 前面所有验证成功后才写出结果，因此 false 保证原输出值未被修改。
    epoch = static_cast<int64_t>(value);
    return true;
}

}  // namespace cred
