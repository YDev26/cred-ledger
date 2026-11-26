// git-credential 文本协议的解析/响应接口，用于 Git 调用本地凭证 helper。
// 解析不读文件；处理函数借用已解析 AuthBinding，placement 由 L0 调用方先行检查。
// get 成功输出包含明文口令，调用方只能送给 Git 协议 stdout，不能作为普通日志保存。
#pragma once

#include <istream>
#include <map>
#include <string>
#include <vector>

#include "pipeline/L3_1-Credentials/L4_1_1-AuthResolver.h"

namespace cred {

// git-credential 协议请求：stdin 逐行 key=value，空行结束。
// operation 由调用方给出，或由请求中的裸操作行/operation=... 行给出。
struct GitCredentialRequest {
    std::string operation;
    std::map<std::string, std::string> fields;
};

// output 可能含 secret，ok=false 时只消费 error；对象拥有输出字符串副本。
struct GitCredentialResult {
    bool ok = false;
    std::string output;
    std::string error;
};

// 解析 git-credential 请求。语法错误返回 false；error 只含行号/字段名，
// 绝不回显行内容（行内可能含 secret）。
// 支持两种结束方式：空行或流结束。
// request 不在入口重置，可保留调用方提供的 operation；同字段后写覆盖前写。
bool parse_git_credential_request(std::istream& in,
                                  GitCredentialRequest& request,
                                  std::string& error);

// 同上，便于测试/内存调用。遇到空字符串行即视为结束。
bool parse_git_credential_request(const std::vector<std::string>& lines,
                                  GitCredentialRequest& request,
                                  std::string& error);

// 依据绑定生成 git credential helper 输出。
// store/erase：no-op 成功。
// get：校验请求 host 与绑定精确匹配、secret 非空；placement 由调用方在解析绑定前检查。
//      成功时 output 为 "username=...\npassword=...\n"。
// 失败时 error 只含固定说明及主机/凭证 ID，不含 secret；此函数不查 grant 或全局主机白名单。
GitCredentialResult handle_git_credential(const AuthBinding& binding,
                                          const std::string& machine,
                                          const GitCredentialRequest& request);

}  // namespace cred
