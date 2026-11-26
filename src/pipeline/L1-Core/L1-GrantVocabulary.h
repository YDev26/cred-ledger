// 单一动作/资源词表供事件解析和请求验证共同使用。
// 增加枚举字符串只是扩展可识别范围，不能自动授予权限或实现新的执行操作。
#pragma once

#include <set>
#include <string>

// 解析与请求校验共用唯一词表；这是内部实现细节，不扩充公共 API。
namespace cred::grant_detail {
// 动作描述授权能力，operation_ids 才约束具体执行命令；二者需同时匹配。
inline const std::set<std::string> kActions = {
    "read_metadata", "read_secret", "use_credential", "proxy_exec",
    "modify_resource", "modify_grant"};
inline const std::set<std::string> kResourceTypes = {
    "credential"};
}  // namespace cred::grant_detail
