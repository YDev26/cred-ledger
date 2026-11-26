// CLI 与功能适配器共享的输入容器和基础转换；不是第二个命令行解析器。
// L0 填充 CliOptions，业务命令解释各选项的含义；Broker 等功能只消费已经分词的输入。

#pragma once
#include <map>
#include <set>
#include <string>
#include <vector>
#include <nlohmann/json.hpp>

namespace cred {
// 只承载已解析输入；命令行分词和分派仍由 L0 统一负责。
struct CliOptions {
    // 普通具值选项每名保留一个值；flags 是无值开关。两者存在不表示该命令支持这个名字。
    std::map<std::string, std::string> values;
    std::set<std::string> flags;
    // --repo 可以重复，因此单独保留顺序；positional 保存非选项和 -- 之后的原始参数。
    std::vector<std::string> repos;
    std::vector<std::string> positional;

    bool has_flag(const std::string& name) const {
        return flags.find(name) != flags.end();
    }
    std::string value(const std::string& name,
                      const std::string& fallback = "") const {
        const auto it = values.find(name);
        return it == values.end() ? fallback : it->second;
    }
};


// 缺值／空值保持 value 的调用方默认值并返回 true；存在文本时必须完整解析且在闭区间内。
// 失败写 stderr 并返回 false，value 可能已被转换改写，调用方不能继续使用失败结果。
// range_error／parse_error 借用诊断字面值；函数不决定业务退出码。
bool parse_integer_option(const CliOptions& options, const char* name, int& value,
    int minimum, int maximum, const char* range_error,
    const char* parse_error = nullptr);
// 以 UTF-8 路径一次读取对象文件，容忍文件开头 BOM；不做对象字段的业务 schema 校验。
// 打不开或非 JSON 对象返回 false；out 可能已被替换，调用方必须先看 bool，再消费对象。
bool read_json_object_file(const std::string& path, nlohmann::json& out,
    std::string& error);
}
