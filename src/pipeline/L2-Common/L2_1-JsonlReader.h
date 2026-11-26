// 复用的逐行读取器，只承担 BOM/行尾/空白策略和 JSON 解析。
// input_ 是借用的流，必须活得比 reader 久；reader 不关闭流、不决定坏行是否致命。
#pragma once
#include <istream>
#include <string>
#include <nlohmann/json.hpp>

namespace cred::pipeline {
enum class JsonlWhitespace { CWhitespace, JsonWhitespace };
// line 是物理行号，跳过空行也计数；text 保留本次解析文字，可能含秘密，不应写日志。
struct JsonlRow {
    int line = 0;
    std::string text;
    nlohmann::json object;
};
// 只负责流、物理行号、首行 BOM/CRLF 和解析；错误文案、I/O 判定与领域投影由调用方决定。
class JsonlReader {
public:
    explicit JsonlReader(std::istream& input,
        JsonlWhitespace whitespace = JsonlWhitespace::CWhitespace)
        : input_(input), whitespace_(whitespace) {}
// true 仅表示读到一条非空物理行，即使解析结果 discarded；调用者继续检查 object 类型。
// false 表示无法再取得行，须由调用方检查流状态区分 EOF 与 I/O 错误。
    bool Next(JsonlRow& row);
private:
    std::istream& input_;
    JsonlWhitespace whitespace_;
    int line_ = 0;
};
}
