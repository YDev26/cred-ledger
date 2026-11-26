// 基础输入转换的唯一实现：整数保留各命令默认／范围，JSON 保留对象级读取契约。
// 这里有文件 I/O 和 stderr 输出，但不签发授权、不写业务记录，也不读取默认凭证夹。

#include "pipeline/L2-Common/L2_2-CliSupport.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>

namespace cred {
// 保留各命令的默认值、范围和诊断；只合并整数解析本身。
bool parse_integer_option(const CliOptions& options, const char* name, int& value,
                          int minimum, int maximum, const char* range_error,
                          const char* parse_error) {
    // 不在这里补默认值：不同命令的超时、epoch 和 revision 有各自默认语义。
    const auto text = options.value(name);
    if (text.empty()) return true;
    try {
        std::size_t used = 0;
        // used 要等于全部长度，防止 123abc 被接受为 123；异常分支沿用命令自己的诊断。
        value = std::stoi(text, &used);
        if (used == text.size() && value >= minimum && value <= maximum) return true;
        std::cerr << range_error << "\n";
    } catch (...) {
        std::cerr << (parse_error ? parse_error : range_error) << "\n";
    }
    return false;
}

bool read_json_object_file(const std::string& path, nlohmann::json& out,
                           std::string& error) {
    std::ifstream in(std::filesystem::u8path(path), std::ios::binary);
    if (!in) {
        error = "无法读取 JSON 文件";
        return false;
    }
    // 读取整个文件后解析；这是普通 JSON 对象入口，不是逐行 JSONL reader，亦没有文件大小上限。
    std::string text((std::istreambuf_iterator<char>(in)),
                     std::istreambuf_iterator<char>());
    if (text.size() >= 3 &&
        static_cast<unsigned char>(text[0]) == 0xEF &&
        static_cast<unsigned char>(text[1]) == 0xBB &&
        static_cast<unsigned char>(text[2]) == 0xBF) {
        text.erase(0, 3);
    }
    // 关闭解析异常，用 discarded／对象类型走固定错误；详细字段由下一层专用命令验证。
    out = nlohmann::json::parse(text, nullptr, false);
    if (out.is_discarded() || !out.is_object()) {
        error = "JSON 文件不是对象";
        return false;
    }
    return true;
}

}
