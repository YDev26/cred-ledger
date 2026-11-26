// 服务 API 策略与请求装配接口：从已加载目录选 HTTPS endpoint，再收窄方法、路径及请求头。
// 所有函数只处理内存，不发网络请求；实际传输由 Broker 的 HttpTransport 执行。
// 请求装配结果可能含认证秘密，拥有其副本的调用方应限制生命周期，禁止记录完整 URL/headers。
#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include <nlohmann/json.hpp>

#include "pipeline/L2-Common/L2_1-FolderModel.h"

namespace cred {

// 认证描述不含秘密本身；真实 secret 只在 build 阶段由管理侧注入。
struct ServiceApiAuth {
    std::string model;  // bearer|header|query|basic|none
    std::string header;
    std::string scheme;
    std::string query_param;
};

// 校验后的值对象，持有端点与预算；不是 grant 或跨入口统一的安全策略。
struct ServiceApiPolicy {
    std::string service_id;
    std::string endpoint_id;
    std::string base_url;   // no query/fragment/userinfo
    std::string scheme;     // https
    std::string host;
    int port = 443;
    std::string base_path;  // normalized, starts with '/', no trailing '/'
    ServiceApiAuth auth;
    std::vector<std::string> allowed_methods;
    std::vector<std::string> allowed_path_prefixes;
    std::vector<std::string> allowed_request_headers;
    size_t max_request_bytes = 262144;
    size_t max_response_bytes = 4194304;
    int timeout_seconds = 120;
    bool allow_private_network = false;
};

// ok=false 时读 code/message，不得使用默认 policy 当作允许访问的结果。
struct ServiceApiResult {
    bool ok = false;
    std::string code;
    std::string message;
    ServiceApiPolicy policy;
};

// 在契约声明的 service 实体中按唯一 ID 取 api；不读取 credential secret。
ServiceApiResult load_service_api(const FolderLoad& load,
                                  const std::string& service_id);

// 校验候选 service 行（用于 service-upsert 写入前）；不写文件。
ServiceApiResult parse_service_api(const nlohmann::json& service,
                                   const FolderLoad& load);

// OpenAI-compatible 预设。base_path 是 endpoint URL 的路径（如 "" 或 "/v1"），
// 返回的 allowed_path_prefixes 已包含 base_path，匹配 broker 的最终路径。
nlohmann::json OpenAiCompatibleApi(const std::string& endpoint_id,
                                   const std::string& base_path);

// 请求拥有 URL、headers 和 body；query/basic/header 认证可能在其中产生秘密副本。
struct ServiceHttpRequest {
    std::string method;
    std::string url;
    std::vector<std::pair<std::string, std::string>> headers;
    std::string body;
    bool stream = false;
};

// 解码结果拥有 body 字节；ok=false 时不应发送可能已形成的部分内容。
struct ServiceHttpBodyResult {
    bool ok = false;
    std::string code;
    std::string message;
    std::string body;
};

// 共用字节解码；先检查编码格式与容量，再分配解码结果。
ServiceHttpBodyResult decode_service_http_body(
    const nlohmann::json& input, size_t max_bytes);

// 装配失败只消费 code/message；成功仍需上层 grant、placement 与 wire 检查。
struct ServiceHttpBuildResult {
    bool ok = false;
    std::string code;
    std::string message;
    ServiceHttpRequest request;
};

// 校验 input、拼接 URL、注入 auth。input 不允许 service_id/endpoint/url/host。
ServiceHttpBuildResult build_service_http_request(
    const ServiceApiPolicy& policy, const nlohmann::json& input,
    const std::string& secret, const std::string& username);

// 编码任意字节，无 I/O；Base64 是可逆编码，不能用作加密或脱敏。
std::string base64_encode(const std::string& bytes);
// 入口清空 bytes；false 时可能已写入前面合法块，调用方必须丢弃整个结果。
bool base64_decode(const std::string& text, std::string& bytes);
// 按字节转义查询值；调用方负责区分数据值和已有 URL 结构。
std::string percent_encode_query(const std::string& text);

}  // namespace cred
