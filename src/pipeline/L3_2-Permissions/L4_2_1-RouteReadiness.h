// 用户手填的路由需求与 grant 范围的静态对照，不加载网关配置或令牌。
// Ready 只表示主体/设备/资源/操作/模型范围符合；认证、有效期和运行配置仍须实际请求检查。
#pragma once
#include "pipeline/L3_2-Permissions/L4_2_2-GrantWrite.h"

namespace cred {
// User-supplied metadata contract, never a gateway configuration or secret.
// Readiness covers scope only. It is not an evaluator, network probe or allow.
// prefix 是供人对照的路由标签，ID/模型来自用户意图，不能用它证明线上配置相同。
struct RouteRequirement {
    std::string prefix, subject_id, run_id, node_id, credential_id;
    std::vector<std::string> models; // Concrete model(s) the user intends to call.
};
// Unverified 表示信息不完整，Missing 表示发现不匹配，Ready 也不是运行时 allow。
enum class RouteState { Ready, Missing, Unverified };
struct RouteReadiness {
    RouteState state=RouteState::Unverified;
    std::vector<std::string> missing;
};
bool valid_route_requirement(const RouteRequirement& requirement);
RouteReadiness check_route_scope(const GrantEvent& event,const RouteRequirement& requirement);
} // namespace cred
