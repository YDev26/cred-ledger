// Broker run 认证：HMAC 证明请求完整性，身份/设备/binding 再限定可执行上下文。
// run 与防重放表属于进程内可变状态；调用方共享同一实例，函数在关键更新时加锁。
// 认证成功尚不等于 grant 允许，结果 ID 供后续同快照策略核对，不能作为永久授权缓存。
#pragma once

#include <cstdint>
#include <map>
#include <mutex>
#include <string>

#include <nlohmann/json.hpp>

#include "pipeline/L2-Common/L2_1-FolderModel.h"

namespace cred {

// 进程内 run 注册与防重放状态。单个 broker-serve 进程一份；
// 重启会清空，这是 B2 的已知限制，4b 再考虑持久化/跨进程状态。
// 一条注册 run 固定到 binding/主体/设备；过期后需新 run_id，而非沿用旧标识续期。
struct BrokerAuthRun {
    std::string binding_id;
    std::string subject_id;
    std::string device_id;
    int64_t expires_epoch = 0;
};

// mutex 保护 runs/seen 的检查与占位；不要绕过函数直接把表项当作当前权限。
struct BrokerAuthState {
    std::mutex mutex;
    std::map<std::string, BrokerAuthRun> runs;  // subject\nrun
    std::map<std::string, int64_t> seen;        // subject\nrun\nnonce|request
};

// ok=false 时只读 code/message；成功的 expires_epoch 也不替代每请求重查身份和 grant。
struct BrokerAuthResult {
    bool ok = false;
    std::string code;
    std::string message;
    std::string identity_id;
    std::string binding_id;
    std::string run_id;
    std::string device_id;
    int64_t expires_epoch = 0;
};

// 规范签名原文。去掉 auth.proof，但保留 version/timestamp/nonce/audience，
// 因此修改这些认证字段同样会使 proof 失效。
std::string broker_auth_message(const nlohmann::json& request);

// HMAC-SHA256，返回 64 位小写 hex。失败时 error 不含 key/原文。
bool hmac_sha256_hex(const std::string& key, const std::string& message,
                     std::string& out_hex, std::string& error);

// N 字节系统随机数的 hex（2N 字符）；不记录/打印值。
bool broker_random_hex(size_t bytes, std::string& out_hex, std::string& error);

// 16 字节系统随机数的 hex（32 字符）。
bool broker_random_nonce(std::string& out_hex, std::string& error);

// 只读取 ai-identities.auth_key；不校验 device/binding。
bool find_ai_auth_key(const FolderLoad& load, const std::string& subject_id,
                      std::string& key, std::string& code,
                      std::string& message);

// 校验 auth 结构、时间、HMAC、身份、设备、binding、run 和重放。
// load 由入口每次重新加载后传入；本函数不读文件。state 保存 run 绑定、TTL 和已用 nonce/request。
BrokerAuthResult verify_broker_auth(const FolderLoad& load,
                                    const nlohmann::json& request,
                                    int64_t now_epoch,
                                    const std::string& broker_id,
                                    int skew_seconds, int run_ttl_seconds,
                                    BrokerAuthState& state);

}  // namespace cred
