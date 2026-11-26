// 小型字节文本工具：裁边、大小写和控制字符检测。
// 不是 Unicode 文本规范化，也不是通用输入消毒；不同协议仍保留自己的空白/大小写规则。
#pragma once
#include <algorithm>
#include <cctype>
#include <string>
namespace cred {
// 沿用 C locale 的字节大小写转换；协议限定 ASCII 时使用 to_lower_ascii。
inline std::string lower_ascii(std::string text) {
    std::transform(text.begin(), text.end(), text.begin(),
        [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return text;
}
// 只检查 ASCII 控制区；返回 false 并不能证明文本可作为 URL、ID 或命令参数。
inline bool has_control_chars(const std::string& text) {
    for (unsigned char c : text) {
        if (c < 0x20 || c == 0x7f) return true;
    }
    return false;
}
inline std::string to_lower_ascii(const std::string& text) {
    std::string out = text;
    for (char& c : out) {
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    }
    return out;
}
// 不扩大调用方的空白范围；例如 HTTP/Git 使用默认四字符，isspace 规则仍由专用调用保留。
// whitespace 由调用者决定，避免共用函数无意扩大协议接受的输入集合。
inline std::string trim_text(const std::string& text, const char* whitespace = " \t\r\n") {
    const auto first = text.find_first_not_of(whitespace);
    if (first == std::string::npos) return {};
    return text.substr(first, text.find_last_not_of(whitespace) - first + 1);
}
}
