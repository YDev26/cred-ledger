#include "pipeline/L2-Common/L2_2-Platform.h"
// 实现认证字段校验、HMAC 验证、唯一 binding 选择及 run/nonce/request 防重放。
// 文件快照由调用方传入；仅密码学随机数和 HMAC 使用 Windows BCrypt，不做目录写入。
// 先验证签名与有效身份，再持锁检查/登记重放状态；状态不持久化，进程重启会清空。
#include "pipeline/L1-Core/L1-Text.h"
#include "pipeline/L2-Common/L2_1-SnapshotQuery.h"
#include "pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cstring>
#include <set>
#include <string>
#include <vector>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#if defined(_WIN32)
#include <windows.h>
#include <bcrypt.h>
#pragma comment(lib, "bcrypt.lib")
#endif

#include "pipeline/L2-Common/L2_1-FolderSupport.h"
#include "pipeline/L3_2-Permissions/L4_2_1-Placements.h"

namespace cred {
namespace {

using Json = nlohmann::json;

constexpr size_t kMaxAuthKeyBytes = 4096;
constexpr size_t kMaxAuthMessageBytes = 1024 * 1024;
constexpr size_t kMaxRuns = 1024;
constexpr size_t kMaxSeen = 8192;
constexpr int kMaxSkewSeconds = 300;
constexpr int kMaxRunTtlSeconds = 86400;

bool Contains(const std::vector<std::string>& values,
              const std::string& wanted) {
    return std::find(values.begin(), values.end(), wanted) != values.end();
}

bool HasProxyExecCapability(const nlohmann::json& identity) {
    const std::vector<std::string> capabilities =
        field_strings(identity, "capabilities");
    return Contains(capabilities, "proxy_exec");
}

bool ProfileAllowsProxyExec(const std::string& profile) {
    return profile == "full" || profile == "manage" || profile == "use_only";
}

BrokerAuthResult Failure(const std::string& code, const std::string& message) {
    BrokerAuthResult result;
    result.code = code;
    result.message = message;
    return result;
}

bool IsHex(char c) {
    return std::isxdigit(static_cast<unsigned char>(c)) != 0;
}

bool DecodeHex32(const std::string& text, std::array<unsigned char, 32>& out) {
    if (text.size() != 64) return false;
    auto nibble = [](char c) -> int {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'a' && c <= 'f') return c - 'a' + 10;
        if (c >= 'A' && c <= 'F') return c - 'A' + 10;
        return -1;
    };
    for (size_t i = 0; i < 32; ++i) {
        const int hi = nibble(text[i * 2]);
        const int lo = nibble(text[i * 2 + 1]);
        if (hi < 0 || lo < 0) return false;
        out[i] = static_cast<unsigned char>((hi << 4) | lo);
    }
    return true;
}

// 对固定 32 字节摘要遍历全部字节后统一判断，避免因首个不匹配位置提前返回。
bool ConstantTimeEqual(const std::array<unsigned char, 32>& a,
                       const std::array<unsigned char, 32>& b) {
    unsigned char diff = 0;
    for (size_t i = 0; i < a.size(); ++i) diff |= a[i] ^ b[i];
    return diff == 0;
}

bool IsValidNonce(const std::string& nonce) {
    if (nonce.size() < 16 || nonce.size() > 64) return false;
    for (unsigned char c : nonce) {
        if (!(std::isalnum(c) || c == '_' || c == '-')) return false;
    }
    return true;
}

struct AuthClaims {
    int version = 0;
    int64_t timestamp = 0;
    std::string nonce;
    std::string audience;
    std::string proof;
};

bool ParseAuthClaims(const nlohmann::json& request, AuthClaims& claims,
                     BrokerAuthResult& failure) {
    if (!request.contains("auth") || request["auth"].is_null()) {
        failure = Failure("auth_required", "缺少 auth");
        return false;
    }
    const nlohmann::json& auth = request["auth"];
    if (!auth.is_object()) {
        failure = Failure("auth_bad_input", "auth 必须是对象");
        return false;
    }
    static const std::set<std::string> kFields = {
        "version", "timestamp", "nonce", "audience", "proof"};
    for (auto it = auth.begin(); it != auth.end(); ++it) {
        if (kFields.find(it.key()) == kFields.end()) {
            failure = Failure("auth_bad_input", "auth 含未知字段");
            return false;
        }
    }
    if (!auth.contains("version") || !auth["version"].is_number_integer()) {
        failure = Failure("auth_bad_input", "auth.version 非法");
        return false;
    }
    try {
        claims.version = auth["version"].get<int>();
    } catch (...) {
        failure = Failure("auth_bad_input", "auth.version 非法");
        return false;
    }
    if (claims.version != 1) {
        failure = Failure("auth_bad_input", "auth.version 不支持");
        return false;
    }
    if (!auth.contains("timestamp") ||
        !auth["timestamp"].is_number_integer() ||
        auth["timestamp"].is_number_float()) {
        failure = Failure("auth_bad_input", "auth.timestamp 非法");
        return false;
    }
    try {
        claims.timestamp = auth["timestamp"].get<int64_t>();
    } catch (...) {
        failure = Failure("auth_bad_input", "auth.timestamp 非法");
        return false;
    }
    if (claims.timestamp <= 0) {
        failure = Failure("auth_bad_input", "auth.timestamp 非法");
        return false;
    }
    if (!auth.contains("nonce") || !auth["nonce"].is_string()) {
        failure = Failure("auth_bad_input", "auth.nonce 非法");
        return false;
    }
    claims.nonce = auth["nonce"].get<std::string>();
    if (!IsValidNonce(claims.nonce)) {
        failure = Failure("auth_bad_input", "auth.nonce 非法");
        return false;
    }
    if (!auth.contains("audience") || !auth["audience"].is_string()) {
        failure = Failure("auth_bad_input", "缺少 auth.audience");
        return false;
    }
    claims.audience = auth["audience"].get<std::string>();
    if (claims.audience.empty() || claims.audience.size() > 128) {
        failure = Failure("auth_bad_input", "auth.audience 非法");
        return false;
    }
    if (!auth.contains("proof") || !auth["proof"].is_string()) {
        failure = Failure("auth_bad_input", "缺少 auth.proof");
        return false;
    }
    claims.proof = auth["proof"].get<std::string>();
    if (claims.proof.size() != 64) {
        failure = Failure("auth_bad_input", "auth.proof 长度非法");
        return false;
    }
    for (char c : claims.proof) {
        if (!IsHex(c)) {
            failure = Failure("auth_bad_input", "auth.proof 不是 hex");
            return false;
        }
    }
    return true;
}

// 遍历同主体候选，要求 run/设备/期限/操作同时匹配；匹配多条时拒绝，而非取第一条。
bool FindBinding(const FolderLoad& load, const FolderFile& bindings, const std::string& subject_id,
                 const std::string& run_id, const std::string& node,
                 const std::string& operation_id, const std::string& resource_id,
                 int64_t now_epoch, const FolderRow*& out,
                 BrokerAuthResult& failure) {
    if (!has_folder_entity(load, "ai-binding")) {
        failure = Failure("auth_binding_missing", "凭证夹没有 ai-binding 集合");
        return false;
    }
    std::vector<const FolderRow*> candidates;
    for (const FolderRow& row : bindings.current_rows) {
        if (row.deleted) continue;
        if (field_raw(row.obj, "ai_id") != subject_id) continue;
        candidates.push_back(&row);
    }
    if (candidates.empty()) {
        failure = Failure("auth_binding_missing", "没有对应 ai-binding");
        return false;
    }

    const FolderRow* match = nullptr;
    BrokerAuthResult last = Failure("auth_binding_inactive",
                                    "binding 不满足 run/设备/操作条件");
    for (const FolderRow* row : candidates) {
        if (field_raw(row->obj, "run_id") != run_id) {
            last = Failure("run_mismatch", "run_id 与 binding 不一致");
            continue;
        }
        const std::vector<std::string> resources =
            field_strings(row->obj, "resource_ids");
        if (!resources.empty() && !Contains(resources, resource_id)) {
            last = Failure("binding_resource_denied",
                           "资源不在 binding.resource_ids");
            continue;
        }
        if (!row_state_active(*row)) {
            last = Failure("auth_binding_inactive", "binding 不是 active");
            continue;
        }
        const std::string binding_device =
            field_raw(row->obj, "device_id");
        if (binding_device != node) {
            last = Failure("device_not_allowed", "binding 设备与请求不一致");
            continue;
        }
        const std::string expires_at = field_raw(row->obj, "expires_at");
        int64_t expires_epoch = 0;
        if (!parse_utc_rfc3339(expires_at, expires_epoch)) {
            last = Failure("auth_binding_inactive", "binding expires_at 非法");
            continue;
        }
        if (expires_epoch <= now_epoch) {
            last = Failure("run_expired", "binding 已过期");
            continue;
        }
        const std::vector<std::string> operations =
            field_strings(row->obj, "operation_ids");
        if (!Contains(operations, operation_id)) {
            last = Failure("operation_not_allowed",
                           "binding operation_ids 不含该操作");
            continue;
        }
        if (!ProfileAllowsProxyExec(field_raw(row->obj, "profile"))) {
            last = Failure("capability_denied",
                           "binding profile 不允许 proxy_exec");
            continue;
        }
        if (match) {
            failure = Failure("auth_ambiguous", "多个 binding 同时匹配");
            return false;
        }
        match = row;
    }
    if (!match) {
        failure = std::move(last);
        return false;
    }
    out = match;
    return true;
}

// 时间相加采用饱和结果，防止恶意大时间值使 TTL 上限整数回绕。
int64_t SafeAdd(int64_t a, int64_t b) {
    if (b > 0 && a > INT64_MAX - b) return INT64_MAX;
    if (b < 0 && a < INT64_MIN - b) return INT64_MIN;
    return a + b;
}

}  // namespace

// 去掉 proof 但保留所有其他字段并加协议域前缀；签名方和验签方必须使用同一规范。
std::string broker_auth_message(const nlohmann::json& request) {
    nlohmann::json payload = request;
    if (payload.contains("auth") && payload["auth"].is_object()) {
        payload["auth"].erase("proof");
    }
    return "cred-broker-auth-v1\n" + payload.dump();
}

// 有界 key/message，失败清空输出并给出固定诊断；BCrypt 句柄在各返回分支关闭。
bool hmac_sha256_hex(const std::string& key, const std::string& message,
                     std::string& out_hex, std::string& error) {
    out_hex.clear();
    error.clear();
    if (key.empty()) {
        error = "auth_key 为空";
        return false;
    }
    if (key.size() > kMaxAuthKeyBytes) {
        error = "auth_key 过长";
        return false;
    }
    if (message.size() > kMaxAuthMessageBytes) {
        error = "签名原文过长";
        return false;
    }
#if defined(_WIN32)
    BCRYPT_ALG_HANDLE alg = nullptr;
    BCRYPT_HASH_HANDLE hash = nullptr;
    NTSTATUS status = BCryptOpenAlgorithmProvider(
        &alg, BCRYPT_SHA256_ALGORITHM, nullptr,
        BCRYPT_ALG_HANDLE_HMAC_FLAG);
    if (status < 0 || !alg) {
        error = "BCrypt 打开算法失败";
        return false;
    }
    ULONG object_len = 0;
    ULONG written = 0;
    status = BCryptGetProperty(alg, BCRYPT_OBJECT_LENGTH,
                               reinterpret_cast<PUCHAR>(&object_len),
                               sizeof(object_len), &written, 0);
    if (status < 0 || object_len == 0) {
        BCryptCloseAlgorithmProvider(alg, 0);
        error = "BCrypt 获取对象长度失败";
        return false;
    }
    std::vector<unsigned char> object(object_len);
    status = BCryptCreateHash(
        alg, &hash, object.data(), object_len,
        reinterpret_cast<PUCHAR>(const_cast<char*>(key.data())),
        static_cast<ULONG>(key.size()), 0);
    if (status < 0 || !hash) {
        BCryptCloseAlgorithmProvider(alg, 0);
        error = "BCrypt 创建 HMAC 失败";
        return false;
    }
    status = BCryptHashData(
        hash, reinterpret_cast<PUCHAR>(const_cast<char*>(message.data())),
        static_cast<ULONG>(message.size()), 0);
    std::array<unsigned char, 32> digest{};
    if (status >= 0) {
        status = BCryptFinishHash(hash, digest.data(),
                                  static_cast<ULONG>(digest.size()), 0);
    }
    BCryptDestroyHash(hash);
    BCryptCloseAlgorithmProvider(alg, 0);
    if (status < 0) {
        error = "BCrypt HMAC 计算失败";
        return false;
    }
    static const char kHex[] = "0123456789abcdef";
    out_hex.reserve(64);
    for (unsigned char byte : digest) {
        out_hex.push_back(kHex[byte >> 4]);
        out_hex.push_back(kHex[byte & 0x0f]);
    }
    return true;
#else
    error = "HMAC 仅在 Windows 实现";
    return false;
#endif
}

// 随机字节来自系统 RNG，输出 hex 是可逆表示；得到的随机值是否秘密由用途决定。
bool broker_random_hex(size_t bytes, std::string& out_hex,
                       std::string& error) {
    out_hex.clear();
    error.clear();
    if (bytes == 0 || bytes > kMaxAuthKeyBytes) {
        error = "随机字节数非法";
        return false;
    }
#if defined(_WIN32)
    std::vector<unsigned char> random_bytes(bytes);
    const NTSTATUS status = BCryptGenRandom(
        nullptr, random_bytes.data(), static_cast<ULONG>(random_bytes.size()),
        BCRYPT_USE_SYSTEM_PREFERRED_RNG);
    if (status < 0) {
        error = "BCryptGenRandom 失败";
        return false;
    }
    static const char kHex[] = "0123456789abcdef";
    out_hex.reserve(bytes * 2);
    for (unsigned char byte : random_bytes) {
        out_hex.push_back(kHex[byte >> 4]);
        out_hex.push_back(kHex[byte & 0x0f]);
    }
    return true;
#else
    error = "随机数仅在 Windows 实现";
    return false;
#endif
}

bool broker_random_nonce(std::string& out_hex, std::string& error) {
    return broker_random_hex(16, out_hex, error);
}

// 先确认唯一 active 身份，再返回 key 副本；调用方负责尽快清理，不在此处校验设备或 binding。
bool find_ai_auth_key(const FolderLoad& load, const std::string& subject_id,
                      std::string& key, std::string& code,
                      std::string& message) {
    key.clear();
    code.clear();
    message.clear();
    const auto identities = collect_folder_entity(load, "ai-identity");
    if (!has_folder_entity(load, "ai-identity")) {
        code = "auth_unknown_subject";
        message = "凭证夹没有 ai-identity 集合";
        return false;
    }
    bool ambiguous = false;
    const FolderRow* identity =
        find_unique_id(&identities, subject_id, ambiguous);
    if (ambiguous) {
        code = "auth_ambiguous";
        message = "AI 身份 ID 不唯一";
        return false;
    }
    if (!identity || !row_state_active(*identity)) {
        code = "auth_unknown_subject";
        message = "找不到 active AI 身份";
        return false;
    }
    const std::string auth_key = field_raw(identity->obj, "auth_key");
    if (auth_key.empty()) {
        code = "auth_key_missing";
        message = "AI 身份没有 auth_key";
        return false;
    }
    if (auth_key.size() > kMaxAuthKeyBytes) {
        code = "auth_key_invalid";
        message = "auth_key 过长";
        return false;
    }
    key = auth_key;
    return true;
}

// 验证 load 与 request 的一致性；now_epoch/受众 ID 来自管理端，不从请求提取可信时间。
BrokerAuthResult verify_broker_auth(const FolderLoad& load,
                                    const nlohmann::json& request,
                                    int64_t now_epoch,
                                    const std::string& broker_id,
                                    int skew_seconds, int run_ttl_seconds,
                                    BrokerAuthState& state) {
    AuthClaims claims;
    BrokerAuthResult failure;
    if (!ParseAuthClaims(request, claims, failure)) return failure;

    if (json_string(request, "subject_type") != "ai") {
        return Failure("auth_subject_not_ai", "real operation 只接受 AI 主体");
    }
    if (claims.audience != broker_id) {
        return Failure("auth_audience_mismatch", "auth.audience 与 broker 不一致");
    }

    if (skew_seconds < 1 || skew_seconds > kMaxSkewSeconds) {
        skew_seconds = kMaxSkewSeconds;
    }
    if (run_ttl_seconds < 1 || run_ttl_seconds > kMaxRunTtlSeconds) {
        run_ttl_seconds = 3600;
    }
    if (now_epoch <= 0) {
        return Failure("auth_bad_input", "broker 当前时间非法");
    }
    if (claims.timestamp < now_epoch - skew_seconds ||
        claims.timestamp > now_epoch + skew_seconds) {
        return Failure("auth_timestamp_skew", "auth.timestamp 超出允许偏差");
    }

    const std::string subject_id = json_string(request, "subject_id");
    const std::string run_id = json_string(request, "run_id");
    const std::string node = json_string(request, "execution_node_id");
    const std::string operation_id = json_string(request, "operation_id");
    if (subject_id.empty() || run_id.empty() || node.empty() ||
        operation_id.empty()) {
        return Failure("auth_bad_input", "认证所需请求字段缺失");
    }
    const std::string request_id = json_string(request, "request_id");
    if (subject_id.size() > 128 || run_id.size() > 128 ||
        node.size() > 128 || request_id.size() > 128) {
        return Failure("auth_bad_input", "认证字段过长");
    }
    if (has_control_chars(subject_id) || has_control_chars(run_id) ||
        has_control_chars(node) || has_control_chars(request_id)) {
        return Failure("auth_bad_input", "认证字段含控制字符");
    }

    std::string key;
    std::string key_code;
    std::string key_message;
    if (!find_ai_auth_key(load, subject_id, key, key_code, key_message)) {
        return Failure(key_code, key_message);
    }
    cred::ScopedSecretWipe key_zero{key};

    const std::string message = broker_auth_message(request);
    std::string expected_hex;
    std::string hmac_error;
    if (!hmac_sha256_hex(key, message, expected_hex, hmac_error)) {
        return Failure("auth_key_invalid", hmac_error);
    }
    std::array<unsigned char, 32> expected{};
    std::array<unsigned char, 32> supplied{};
    if (!DecodeHex32(expected_hex, expected) ||
        !DecodeHex32(claims.proof, supplied) ||
        !ConstantTimeEqual(expected, supplied)) {
        return Failure("auth_proof_invalid", "auth.proof 校验失败");
    }

    const std::string resolved_node = node;
    const auto devices = collect_folder_entity(load, "device");
    bool device_ambiguous = false;
    const FolderRow* device =
        find_unique_id(&devices, resolved_node, device_ambiguous);
    if (device_ambiguous || !device || !row_state_active(*device)) {
        return Failure("device_not_allowed", "执行节点不是 active 设备");
    }

    bool identity_ambiguous = false;
    const auto identities = collect_folder_entity(load, "ai-identity");
    const FolderRow* identity =
        find_unique_id(&identities, subject_id, identity_ambiguous);
    if (identity_ambiguous || !identity) {
        return Failure("auth_unknown_subject", "找不到 AI 身份");
    }
    const std::vector<std::string> allowed =
        field_strings(identity->obj, "allowed_devices");
    bool device_ok = false;
    for (const std::string& item : allowed) {
        if (item == resolved_node) {
            device_ok = true;
            break;
        }
    }
    if (!device_ok) {
        return Failure("device_not_allowed",
                       "执行节点不在 ai-identities.allowed_devices");
    }
    if (!HasProxyExecCapability(identity->obj)) {
        return Failure("capability_denied",
                       "AI 身份 capabilities 不含 proxy_exec");
    }

    const FolderRow* binding = nullptr;
    const auto bindings = collect_folder_entity(load, "ai-binding");
    if (!FindBinding(load, bindings, subject_id, run_id, resolved_node, operation_id,
                     json_string(request, "resource_id"), now_epoch, binding,
                     failure)) {
        return failure;
    }
    const std::string binding_id = field_raw(binding->obj, "id");
    int64_t binding_expires = 0;
    parse_utc_rfc3339(field_raw(binding->obj, "expires_at"), binding_expires);

    const std::string run_key = subject_id + "\n" + run_id;
    const std::string nonce_key = run_key + "\n" + claims.nonce;
    const std::string request_key = run_key + "\n" + request_id;
    const int64_t seen_until =
        SafeAdd(std::max(now_epoch, claims.timestamp), skew_seconds + 60);
    const int64_t run_until =
        std::min(binding_expires, SafeAdd(now_epoch, run_ttl_seconds));

// 检查旧 run、重放标记和写入新标记必须在同一临界区，防止两个并发请求同时通过。
    std::lock_guard<std::mutex> lock(state.mutex);
    for (auto it = state.seen.begin(); it != state.seen.end();) {
        if (it->second <= now_epoch) {
            it = state.seen.erase(it);
        } else {
            ++it;
        }
    }
    for (auto it = state.runs.begin(); it != state.runs.end();) {
        if (SafeAdd(it->second.expires_epoch, 86400) < now_epoch) {
            it = state.runs.erase(it);
        } else {
            ++it;
        }
    }
    const auto run_it = state.runs.find(run_key);
    if (run_it != state.runs.end()) {
        if (run_it->second.binding_id != binding_id ||
            run_it->second.subject_id != subject_id ||
            run_it->second.device_id != resolved_node) {
            return Failure("run_mismatch", "run_id 已绑定到其他身份/设备");
        }
        if (run_it->second.expires_epoch <= now_epoch) {
            return Failure("run_expired", "run 已过期，请使用新的 run_id");
        }
    }
    if (state.seen.find(nonce_key) != state.seen.end() ||
        state.seen.find(request_key) != state.seen.end()) {
        return Failure("replay", "nonce 或 request_id 已使用");
    }
    if ((run_it == state.runs.end() && state.runs.size() + 1 > kMaxRuns) ||
        state.seen.size() + 2 > kMaxSeen) {
        return Failure("auth_state_full", "认证状态达到容量上限");
    }

    if (run_it == state.runs.end()) {
        BrokerAuthRun run;
        run.binding_id = binding_id;
        run.subject_id = subject_id;
        run.device_id = resolved_node;
        run.expires_epoch = run_until;
        state.runs[run_key] = run;
    }
// 认证成功即占用 nonce/request ID，后续业务被 grant 拒绝也不能用同一签名重放。
    state.seen[nonce_key] = seen_until;
    state.seen[request_key] = seen_until;

    BrokerAuthResult result;
    result.ok = true;
    result.code = "allow";
    result.identity_id = subject_id;
    result.binding_id = binding_id;
    result.run_id = run_id;
    result.device_id = resolved_node;
    result.expires_epoch = run_until;
    return result;
}

}  // namespace cred
