// Broker 请求入口契约：把认证、binding、grant、固定操作和审计按顺序串联。
// 同用户命名管道是通信适配，不能代替 Windows 账号/ACL 隔离；config 由管理端装配。
// 响应不应包含认证秘密；调用方拥有 auth_state 和可选 transport，须活过本次同步调用。
#pragma once
#include "pipeline/L3_3-Proxy/L4_3_2-BrokerStream.h"

#include <filesystem>
#include <string>

#include <nlohmann/json.hpp>

namespace cred {

struct BrokerAuthState;
class HttpTransport;

// Broker v0：同用户、命名管道；不是安全边界。
struct BrokerConfig {
    std::filesystem::path grants;
    // git.ls_remote / run 认证需要；mock 操作可留空。
    std::filesystem::path folder;
    std::string authority_id;
    int authority_epoch = 1;
    // B2：real operation 强制认证；开启后 mock 也要求认证。
    bool require_run_auth = false;
    int run_ttl_seconds = 3600;
    int auth_skew_seconds = 300;
    std::string broker_id = "CredLedgerBroker";
    // 显式 HTTP 代理（host:port）；空=直连，不读取系统代理。
    std::string http_proxy;
    // 测试注入；空则使用 WinHTTP。
// 借用指针，不转移所有权；为空时入口在栈上创建 WinHTTP 实现。
    HttpTransport* http_transport = nullptr;
};

// 请求 JSON -> 可选 run 认证 -> grants 判定 -> 固定操作 -> audit。
// 返回响应 JSON，预期拒绝以 code/exit_code 表达；不是对所有畸形 JSON 的 noexcept 保证。
// 不输出 credential secret 或 auth_key，外层仍需处理运行时异常。
// auth_state 由 broker-serve 进程持有；测试每次传入本地状态。
// now 是调用方传入的 UTC 时刻；函数按普通 JSON 响应映射拒绝，不写 stdout。
nlohmann::ordered_json handle_broker_request(
    const BrokerConfig& config, const nlohmann::json& request,
    const std::string& now, BrokerAuthState& auth_state);

// 流式入口：非流式请求仍返回普通响应；流式请求通过 sink 发送
// start/chunk/end/error；chunk 脱敏后再编码，块数可变。仅 end 被接受才成功，
// 截断发 error，sink 失败后不再写帧，并返回 {"streamed":true,...}。
nlohmann::ordered_json handle_broker_request_stream(
    const BrokerConfig& config, const nlohmann::json& request,
    const std::string& now, BrokerAuthState& auth_state,
    BrokerStreamSink& sink);

}  // namespace cred
