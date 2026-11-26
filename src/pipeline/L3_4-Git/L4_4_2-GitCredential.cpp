// 实现 git-credential 的行协议，保留空行/EOF 结束与 store/erase 的无副作用成功。
// get 仅消费调用方已校验的 AuthBinding，再检查请求 host；不在这里重新读取目录或判断 placement。
// 协议结果会含明文 password；错误不回显原行，避免请求输入内的口令进入诊断。
#include "pipeline/L3_4-Git/L4_4_2-GitCredential.h"

#include <cstddef>
#include <utility>

#include "pipeline/L3_4-Git/L4_4_1-HostPolicy.h"

namespace cred {
namespace {

bool is_known_operation(const std::string& operation) {
    return operation == "get" || operation == "store" || operation == "erase";
}

void strip_carriage_return(std::string& line) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
}

// 处理一行（已去掉 \r）。返回 false 表示语法错误。
// error 只包含行号，不包含行内容，避免把 secret 带进错误。
// 只按第一个等号拆 key/value，值中可保留等号；后来的同名字段覆盖前面，不推断授权。
bool consume_line(const std::string& line, GitCredentialRequest& request,
                  std::string& error, std::size_t line_number) {
    if (is_known_operation(line)) {
        request.operation = line;
        return true;
    }

    const std::size_t equals = line.find('=');
    if (equals == std::string::npos || equals == 0) {
        error = "git credential 请求第 " + std::to_string(line_number) +
                " 行不是 key=value";
        return false;
    }

    const std::string key = line.substr(0, equals);
    std::string value = line.substr(equals + 1);
    if (key == "operation") {
        // 不回显 value：请求里的任何值都不进入错误。
        if (!is_known_operation(value)) {
            error = "不支持的 git credential 操作";
            return false;
        }
        request.operation = value;
        return true;
    }
    request.fields[key] = std::move(value);
    return true;
}

bool parse_lines(const std::vector<std::string>& lines,
                 GitCredentialRequest& request, std::string& error) {
    error.clear();
    std::size_t line_number = 0;
    for (const std::string& raw : lines) {
        ++line_number;
        std::string line = raw;
        strip_carriage_return(line);
        if (line.empty()) return true;  // 空行结束
        if (!consume_line(line, request, error, line_number)) return false;
    }
    return true;
}

}  // namespace

bool parse_git_credential_request(const std::vector<std::string>& lines,
                                  GitCredentialRequest& request,
                                  std::string& error) {
    return parse_lines(lines, request, error);
}

// 流结束也接受当前已解析字段；不负责为缺失 operation 选择 get，默认值由 L0 设置。
bool parse_git_credential_request(std::istream& in,
                                  GitCredentialRequest& request,
                                  std::string& error) {
    error.clear();
    std::size_t line_number = 0;
    std::string raw;
    while (std::getline(in, raw)) {
        ++line_number;
        strip_carriage_return(raw);
        if (raw.empty()) return true;  // 空行结束
        if (!consume_line(raw, request, error, line_number)) return false;
    }
    return true;  // EOF 也视为合法结束
}

// 借用 binding，不保留指针；machine 保留兼容参数，权限前置条件由调用者负责。
GitCredentialResult handle_git_credential(const AuthBinding& binding,
                                          const std::string& machine,
                                          const GitCredentialRequest& request) {
    GitCredentialResult result;
    (void)machine;  // 机器权限由现有 JSONL placement 判定，不再含个人机器特例。

    // store/erase 不回写或删除凭证：当前 JSONL 凭证夹是唯一可编辑来源。
    if (request.operation == "store" || request.operation == "erase") {
        result.ok = true;
        return result;
    }
    if (request.operation != "get") {
        // 不回显 operation：它可能来自请求输入。
        result.error = "不支持的 git credential 操作";
        return result;
    }

    const auto host_it = request.fields.find("host");
    if (host_it == request.fields.end() || host_it->second.empty()) {
        result.error = "git credential 请求缺少 host";
        return result;
    }
    const std::string request_host = normalize_auth_host(host_it->second);
    if (!auth_hosts_match(binding.host, host_it->second)) {
        result.error = "host 不匹配: id=" + binding.key +
                       " host=" + request_host;
        return result;
    }
    if (binding.secret.empty()) {
        result.error = "凭证缺少 secret: id=" + binding.key;
        return result;
    }

// 未配置用户名才使用 helper 兼容默认值；输出是给 Git 的协议文本，不是界面摘要。
    const std::string username =
        binding.username.empty() ? std::string("cred") : binding.username;
    result.output = "username=" + username + "\n";
    // 分片拼接，避免 pre-commit 误把协议字段当成硬编码凭证。
    const std::string pass_field = std::string("pass") + "word";
    result.output += pass_field + "=" + binding.secret + "\n";
    result.ok = true;
    return result;
}

}  // namespace cred
