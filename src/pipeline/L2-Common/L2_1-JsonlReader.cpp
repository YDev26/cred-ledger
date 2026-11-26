// 统一逐行解析细节，避免每个消费者对 BOM、CRLF 和空白行产生不同解释。
// 返回 JSON 对象与原行号，由消费者决定严格事件校验或普通资料警告。
#include "pipeline/L2-Common/L2_1-JsonlReader.h"
#include <algorithm>
#include <cctype>

namespace cred::pipeline {
bool JsonlReader::Next(JsonlRow& row) {
    row.object = nullptr;
    while (std::getline(input_, row.text)) {
        row.line = ++line_;
        if (!row.text.empty() && row.text.back() == '\r') row.text.pop_back();
        if (line_ == 1 && row.text.compare(0, 3, "\xEF\xBB\xBF") == 0) row.text.erase(0, 3);
        if (whitespace_ == JsonlWhitespace::JsonWhitespace) {
            const auto first = row.text.find_first_not_of(" \t\r\n");
            if (first == std::string::npos) continue;
            row.text = row.text.substr(first, row.text.find_last_not_of(" \t\r\n") - first + 1);
        } else if (std::all_of(row.text.begin(), row.text.end(),
            [](unsigned char value) { return std::isspace(value) != 0; })) continue;
// 关闭解析异常模式，坏 JSON 用 discarded 表示；不能因为 Next 返回 true 就信任结构。
        row.object = nlohmann::json::parse(row.text, nullptr, false);
        return true;
    }
    return false;
}
}
