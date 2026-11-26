// 纯内存的 API 策略解析与 HTTPS 请求构造；被 Broker、服务编辑器及 upsert 校验复用。
// 流程为唯一服务→端点→认证描述→白名单/预算→相对请求装配；真实网络 I/O 不在此文件。
// 输入不可信，所有认证和目标地址由选定服务给出；构建成功的请求仍携带秘密，不可直接日志化。
#include "pipeline/L3_3-Proxy/L4_3_1-ServiceApi.h"
#include "pipeline/L2-Common/L2_1-SnapshotQuery.h"
#include "pipeline/L1-Core/L1-Text.h"

#include <algorithm>
#include <cctype>
#include <set>
#include <string>
#include <vector>

namespace cred {
namespace {

constexpr size_t kMaxUrlBytes = 4096;
constexpr size_t kMaxPathBytes = 1024;
constexpr size_t kMaxQueryBytes = 2048;
constexpr size_t kMaxHeaderValueBytes = 8192;

const FolderRow* FindUnique(const FolderFile* file, const std::string& id) {
    bool ambiguous = false;
    return find_unique_id(file, id, ambiguous);
}

bool IsToken(const std::string& text) {
    if (text.empty()) return false;
    for (unsigned char c : text) {
        if (!(std::isalnum(c) || c == '-')) return false;
    }
    return true;
}

bool IsQueryKey(const std::string& text) {
    if (text.empty() || text.size() > 128) return false;
    for (unsigned char c : text) {
        if (!(std::isalnum(c) || c == '-' || c == '_' || c == '.')) {
            return false;
        }
    }
    return true;
}

// 仅接受当前实现支持的 HTTPS 主机名/IPv4 与可选端口，不支持 IPv6 字面量。
// 本函数拆分字符串，不进行 DNS 解析或网络连通性检查。
bool ParseHttpsUrl(const std::string& url, std::string& host, int& port,
                   std::string& path, std::string& error) {
    host.clear();
    path.clear();
    port = 443;
    if (url.size() <= 8 || url.compare(0, 8, "https://") != 0) {
        error = "endpoint 必须是 https://";
        return false;
    }
    if (url.find('?') != std::string::npos ||
        url.find('#') != std::string::npos) {
        error = "endpoint 不接受 query/fragment";
        return false;
    }
    const std::string rest = url.substr(8);
    const size_t slash = rest.find('/');
    const std::string authority =
        slash == std::string::npos ? rest : rest.substr(0, slash);
    if (authority.empty() || authority.find('@') != std::string::npos) {
        error = "endpoint authority 非法";
        return false;
    }
    const size_t colon = authority.find(':');
    const std::string host_part = authority.substr(0, colon);
    if (host_part.empty()) {
        error = "endpoint host 为空";
        return false;
    }
    for (unsigned char c : host_part) {
        if (!(std::isalnum(c) || c == '.' || c == '-')) {
            error = "endpoint host 非法";
            return false;
        }
    }
    if (colon != std::string::npos) {
        const std::string port_text = authority.substr(colon + 1);
        if (port_text.empty() || port_text.size() > 5) {
            error = "endpoint port 非法";
            return false;
        }
        for (unsigned char c : port_text) {
            if (!std::isdigit(c)) {
                error = "endpoint port 非法";
                return false;
            }
        }
        port = std::stoi(port_text);
        if (port < 1 || port > 65535) {
            error = "endpoint port 非法";
            return false;
        }
    }
    host = lower_ascii(host_part);
    path = slash == std::string::npos ? "/" : rest.substr(slash);
    if (path.find('\\') != std::string::npos || has_control_chars(path)) {
        error = "endpoint path 非法";
        return false;
    }
    if (path.size() > 1024) {
        error = "endpoint path 过长";
        return false;
    }
    return true;
}

// 这里只识别 localhost 和数字 IPv4 私网范围，不验证域名最终解析的 IP。
bool IsPrivateHost(const std::string& host) {
    if (host == "localhost" ||
        (host.size() > 10 && host.compare(host.size() - 10, 10, ".localhost") == 0)) {
        return true;
    }
    std::vector<int> parts;
    size_t start = 0;
    while (start <= host.size()) {
        const size_t dot = host.find('.', start);
        const std::string part = host.substr(
            start, dot == std::string::npos ? std::string::npos : dot - start);
        if (part.empty() || part.size() > 3) return false;
        for (unsigned char c : part) {
            if (!std::isdigit(c)) return false;
        }
        parts.push_back(std::stoi(part));
        if (dot == std::string::npos) break;
        start = dot + 1;
    }
    if (parts.size() != 4) return false;
    for (int part : parts) {
        if (part < 0 || part > 255) return false;
    }
    const int a = parts[0], b = parts[1];
    return a == 0 || a == 10 || a == 127 || (a == 169 && b == 254) ||
           (a == 172 && b >= 16 && b <= 31) ||
           (a == 192 && b == 168) || (a == 100 && b >= 64 && b <= 127);
}

bool NormalizeBasePath(const std::string& input, std::string& out,
                       std::string& error) {
    if (input.empty() || input == "/") {
        out.clear();
        return true;
    }
    if (input[0] != '/' || has_control_chars(input) ||
        input.find('\\') != std::string::npos ||
        input.find(' ') != std::string::npos ||
        input.find('"') != std::string::npos ||
        input.find('<') != std::string::npos ||
        input.find('>') != std::string::npos ||
        input.find("//") != std::string::npos) {
        error = "endpoint path 非法";
        return false;
    }
    std::string path = input;
    while (path.size() > 1 && path.back() == '/') path.pop_back();
    size_t start = 1;
    while (start <= path.size()) {
        const size_t slash = path.find('/', start);
        const std::string segment = path.substr(
            start, slash == std::string::npos ? std::string::npos
                                              : slash - start);
        if (segment.empty() || segment == "." || segment == ".." ||
            segment.find('%') != std::string::npos) {
            error = "endpoint path 含非法段";
            return false;
        }
        if (slash == std::string::npos) break;
        start = slash + 1;
    }
    out = path;
    return true;
}

// 按路径段边界匹配：允许 /a 或 /a/...，不能把 /ab 当作 /a 的后代。
bool PrefixMatches(const std::string& path, const std::string& prefix) {
    if (prefix.empty() || prefix == "/") return true;
    if (path == prefix) return true;
    if (path.size() <= prefix.size()) return false;
    if (path.compare(0, prefix.size(), prefix) != 0) return false;
    return prefix.back() == '/' || path[prefix.size()] == '/';
}

std::string PercentEncode(const std::string& text) {
    static const char kHex[] = "0123456789ABCDEF";
    std::string out;
    out.reserve(text.size());
    for (unsigned char c : text) {
        if (std::isalnum(c) || c == '-' || c == '.' || c == '_' || c == '~') {
            out.push_back(static_cast<char>(c));
        } else {
            out.push_back('%');
            out.push_back(kHex[c >> 4]);
            out.push_back(kHex[c & 0x0f]);
        }
    }
    return out;
}

// 这组头由 HTTP 栈或管理侧控制；即使被服务白名单列出，也不能让调用方覆盖。
bool ForbiddenHeader(const std::string& lower_name) {
    static const std::set<std::string> kForbidden = {
        "authorization", "cookie", "host", "content-length",
        "transfer-encoding", "connection", "proxy-authorization",
        "upgrade", "te", "trailer", "expect", "keep-alive"};
    return kForbidden.find(lower_name) != kForbidden.end();
}

}  // namespace

std::string base64_encode(const std::string& bytes) {
    static const char kTable[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string out;
    out.reserve(((bytes.size() + 2) / 3) * 4);
    size_t i = 0;
    while (i + 3 <= bytes.size()) {
        const unsigned int value =
            (static_cast<unsigned char>(bytes[i]) << 16) |
            (static_cast<unsigned char>(bytes[i + 1]) << 8) |
            static_cast<unsigned char>(bytes[i + 2]);
        out.push_back(kTable[(value >> 18) & 63]);
        out.push_back(kTable[(value >> 12) & 63]);
        out.push_back(kTable[(value >> 6) & 63]);
        out.push_back(kTable[value & 63]);
        i += 3;
    }
    if (i < bytes.size()) {
        unsigned int value = static_cast<unsigned char>(bytes[i]) << 16;
        if (i + 1 < bytes.size()) {
            value |= static_cast<unsigned char>(bytes[i + 1]) << 8;
        }
        out.push_back(kTable[(value >> 18) & 63]);
        out.push_back(kTable[(value >> 12) & 63]);
        out.push_back(i + 1 < bytes.size() ? kTable[(value >> 6) & 63] : '=');
        out.push_back('=');
    }
    return out;
}

// 按四字符组解码并检查 padding 位置；失败后调用方不能使用已累积的前缀字节。
bool base64_decode(const std::string& text, std::string& bytes) {
    bytes.clear();
    if (text.size() % 4 != 0) return false;
    auto value = [](char c) -> int {
        if (c >= 'A' && c <= 'Z') return c - 'A';
        if (c >= 'a' && c <= 'z') return c - 'a' + 26;
        if (c >= '0' && c <= '9') return c - '0' + 52;
        if (c == '+') return 62;
        if (c == '/') return 63;
        return -1;
    };
    for (size_t i = 0; i < text.size(); i += 4) {
        const int a = value(text[i]);
        const int b = value(text[i + 1]);
        const int c = text[i + 2] == '=' ? -2 : value(text[i + 2]);
        const int d = text[i + 3] == '=' ? -2 : value(text[i + 3]);
        if (a < 0 || b < 0 || c == -1 || d == -1 ||
            (c == -2 && d != -2) ||
            (c == -2 && i + 4 != text.size()) ||
            (d == -2 && i + 4 != text.size())) {
            return false;
        }
        bytes.push_back(static_cast<char>((a << 2) | (b >> 4)));
        if (c >= 0) {
            bytes.push_back(static_cast<char>(((b & 15) << 4) | (c >> 2)));
        }
        if (d >= 0) {
            bytes.push_back(static_cast<char>(((c & 3) << 6) | d));
        }
    }
    return true;
}


// body 与 body_b64 互斥；先核对编码和预计解码容量，再申请并产生完整 body。
ServiceHttpBodyResult decode_service_http_body(const nlohmann::json& input,
                                               size_t max_bytes) {
    ServiceHttpBodyResult result;
    const auto bad = [&](const char* message) {
        result.code="bad_input";result.message=message;return result;
    };
    const auto large = [&]() {
        result.code="request_too_large";result.message="请求体超过服务上限";return result;
    };
    if (!input.is_object()) return bad("input 必须是对象");
    if (input.contains("body") && input.contains("body_b64"))
        return bad("body 与 body_b64 只能二选一");
    if (input.contains("body") && !input["body"].is_null()) {
        if (!input["body"].is_string()) return bad("body 必须是字符串");
        const auto& body=input["body"].get_ref<const std::string&>();
        if (body.size()>max_bytes) return large();
        result.body=body;
    } else if (input.contains("body_b64") && !input["body_b64"].is_null()) {
        if (!input["body_b64"].is_string()) return bad("body_b64 不是合法 base64");
        const auto& text=input["body_b64"].get_ref<const std::string&>();
        if (text.size()%4) return bad("body_b64 不是合法 base64");
        // 与原 decoder 相同的字符/padding 接受规则；此处不执行第二份解码。
        for (size_t i=0;i<text.size();++i) {
            const unsigned char ch=text[i];
            const bool alphabet=(ch>='A'&&ch<='Z')||(ch>='a'&&ch<='z')||
                (ch>='0'&&ch<='9')||ch=='+'||ch=='/';
            if (!alphabet && !(ch=='=' && i>=text.size()-2 &&
                (i%4==3 || (i%4==2 && text[i+1]=='='))))
                return bad("body_b64 不是合法 base64");
        }
        const size_t groups=text.size()/4;
        // groups*3 不溢出；等价于安全检查 4*ceil(max_bytes/3) 并扣除 padding。
        const size_t padding=text.empty()?0:(text.back()=='='?1:0)+
            (text[text.size()-2]=='='?1:0);
        if (groups*3-padding>max_bytes) return large();
        if (!base64_decode(text,result.body)) return bad("body_b64 不是合法 base64");
    }
    result.ok=true;result.code="ok";return result;
}

std::string percent_encode_query(const std::string& text) {
    return PercentEncode(text);
}

// service 必须唯一且 active，endpoint_id 也必须唯一；解析失败不会尝试另一个更宽松端点。
ServiceApiResult load_service_api(const FolderLoad& load,
                                  const std::string& service_id) {
    ServiceApiResult result;
    const auto services = collect_folder_entity(load, "service");
    const FolderRow* service = FindUnique(&services, service_id);
    if (!service || !row_state_active(*service)) {
        result.code = "service_not_found";
        result.message = "service 不存在或不是 active";
        return result;
    }
    if (!service->obj.contains("api") || !service->obj["api"].is_object()) {
        result.code = "service_api_missing";
        result.message = "service 没有 api 配置";
        return result;
    }
    const nlohmann::json& api = service->obj["api"];
    const std::string endpoint_id = api.value("endpoint_id", "");
    if (endpoint_id.empty()) {
        result.code = "service_api_invalid";
        result.message = "api.endpoint_id 缺失";
        return result;
    }
    const nlohmann::json* endpoint = nullptr;
    if (service->obj.contains("network") &&
        service->obj["network"].is_object() &&
        service->obj["network"].contains("endpoints") &&
        service->obj["network"]["endpoints"].is_array()) {
        for (const auto& item : service->obj["network"]["endpoints"]) {
            if (!item.is_object() || item.value("id", "") != endpoint_id) {
                continue;
            }
            if (endpoint) {
                result.code = "service_api_invalid";
                result.message = "api.endpoint_id 不唯一";
                return result;
            }
            endpoint = &item;
        }
    }
    if (!endpoint) {
        result.code = "service_endpoint_missing";
        result.message = "api.endpoint_id 找不到 endpoint";
        return result;
    }
    if (endpoint->value("kind", "") != "url") {
        result.code = "service_api_invalid";
        result.message = "api endpoint 必须是 url";
        return result;
    }
    std::string host;
    int port = 443;
    std::string path;
    std::string error;
    if (!ParseHttpsUrl(endpoint->value("url", ""), host, port, path, error)) {
        result.code = "service_api_invalid";
        result.message = error;
        return result;
    }
    if (endpoint->contains("host") && endpoint->at("host").is_string() &&
        lower_ascii(endpoint->at("host").get<std::string>()) != host) {
        result.code = "service_api_invalid";
        result.message = "endpoint host 与 url 不一致";
        return result;
    }
    if (endpoint->contains("port") && endpoint->at("port").is_number_integer() &&
        endpoint->at("port").get<int>() != port) {
        result.code = "service_api_invalid";
        result.message = "endpoint port 与 url 不一致";
        return result;
    }
    if (endpoint->contains("scheme") && endpoint->at("scheme").is_string() &&
        lower_ascii(endpoint->at("scheme").get<std::string>()) != "https") {
        result.code = "service_api_invalid";
        result.message = "endpoint scheme 必须是 https";
        return result;
    }

    ServiceApiPolicy policy;
    policy.service_id = service_id;
    policy.endpoint_id = endpoint_id;
    policy.scheme = "https";
    policy.host = host;
    policy.port = port;
    policy.base_url = "https://" + host +
                      (port == 443 ? std::string() : ":" + std::to_string(port));
    if (!NormalizeBasePath(path, policy.base_path, error)) {
        result.code = "service_api_invalid";
        result.message = error;
        return result;
    }
    policy.allow_private_network = api.value("allow_private_network", false);
    if (!policy.allow_private_network && IsPrivateHost(host)) {
        result.code = "private_network_denied";
        result.message = "endpoint 指向私网；需要 api.allow_private_network=true";
        return result;
    }

    if (!api.contains("auth") || !api["auth"].is_object()) {
        result.code = "service_api_invalid";
        result.message = "api.auth 缺失";
        return result;
    }
    const nlohmann::json& auth = api["auth"];
    policy.auth.model = auth.value("model", "");
    if (policy.auth.model != "bearer" && policy.auth.model != "header" &&
        policy.auth.model != "query" && policy.auth.model != "basic" &&
        policy.auth.model != "none") {
        result.code = "unsupported_auth";
        result.message = "api.auth.model 不支持";
        return result;
    }
    if (policy.auth.model == "bearer") {
        policy.auth.header = auth.value("header", "Authorization");
        policy.auth.scheme = auth.value("scheme", "Bearer");
    } else if (policy.auth.model == "header") {
        policy.auth.header = auth.value("header", "x-api-key");
        policy.auth.scheme = auth.value("scheme", "");
    } else if (policy.auth.model == "query") {
        policy.auth.query_param = auth.value("query_param", "key");
    } else if (policy.auth.model == "basic") {
        policy.auth.header = auth.value("header", "Authorization");
    }
    if ((policy.auth.model == "bearer" ||
         policy.auth.model == "header" ||
         policy.auth.model == "basic") &&
        !IsToken(policy.auth.header)) {
        result.code = "service_api_invalid";
        result.message = "api.auth.header 非法";
        return result;
    }
    if ((policy.auth.model == "bearer" || policy.auth.model == "header") &&
        has_control_chars(policy.auth.scheme)) {
        result.code = "service_api_invalid";
        result.message = "api.auth.scheme 非法";
        return result;
    }
    if (policy.auth.model == "query" &&
        !IsQueryKey(policy.auth.query_param)) {
        result.code = "service_api_invalid";
        result.message = "api.auth.query_param 非法";
        return result;
    }

    policy.allowed_methods = field_strings(api, "allowed_methods");
    if (policy.allowed_methods.empty()) {
        result.code = "service_api_invalid";
        result.message = "api.allowed_methods 不能为空";
        return result;
    }
    for (std::string& method : policy.allowed_methods) {
        std::transform(method.begin(), method.end(), method.begin(),
                       [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
        if (!IsToken(method) || method.size() > 16) {
            result.code = "service_api_invalid";
            result.message = "api.allowed_methods 非法";
            return result;
        }
    }
    policy.allowed_path_prefixes = field_strings(api, "allowed_path_prefixes");
    if (policy.allowed_path_prefixes.empty()) {
        result.code = "service_api_invalid";
        result.message = "api.allowed_path_prefixes 不能为空";
        return result;
    }
    for (std::string& prefix : policy.allowed_path_prefixes) {
        while (prefix.size() > 1 && prefix.back() == '/') prefix.pop_back();
        if (prefix.empty() || prefix[0] != '/' || has_control_chars(prefix) ||
            prefix.find("..") != std::string::npos ||
            prefix.find('\\') != std::string::npos) {
            result.code = "service_api_invalid";
            result.message = "api.allowed_path_prefixes 非法";
            return result;
        }
    }
    policy.allowed_request_headers =
        field_strings(api, "allowed_request_headers");
    if (policy.allowed_request_headers.empty()) {
        policy.allowed_request_headers = {"Content-Type", "Accept"};
    }
    for (const std::string& name : policy.allowed_request_headers) {
        if (!IsToken(name) || ForbiddenHeader(lower_ascii(name))) {
            result.code = "service_api_invalid";
            result.message = "api.allowed_request_headers 非法";
            return result;
        }
    }
    if (api.contains("max_request_bytes") &&
        api["max_request_bytes"].is_number_integer()) {
        const long long value = api["max_request_bytes"].get<long long>();
        if (value > 0) policy.max_request_bytes = static_cast<size_t>(value);
    }
    if (api.contains("max_response_bytes") &&
        api["max_response_bytes"].is_number_integer()) {
        const long long value = api["max_response_bytes"].get<long long>();
        if (value > 0) policy.max_response_bytes = static_cast<size_t>(value);
    }
    if (api.contains("timeout_seconds") &&
        api["timeout_seconds"].is_number_integer()) {
        const long long value = api["timeout_seconds"].get<long long>();
        if (value > 0) policy.timeout_seconds = static_cast<int>(value);
    }
// 服务填写更大预算时仍受实现硬上限约束；这是 Broker C++ 策略，不代表 Node 入口完全一致。
    policy.max_request_bytes = std::min<size_t>(policy.max_request_bytes, 1024 * 1024);
    policy.max_response_bytes = std::min<size_t>(policy.max_response_bytes, 16 * 1024 * 1024);
    policy.timeout_seconds = std::max(1, std::min(policy.timeout_seconds, 300));

    result.ok = true;
    result.code = "ok";
    result.policy = std::move(policy);
    return result;
}

// 候选行包装为临时单集合后复用同一策略解析；load 参数目前保留接口但未参与检查。
ServiceApiResult parse_service_api(const nlohmann::json& service,
                                   const FolderLoad& load) {
    const std::string service_id = service.value("id", "");
    if (service_id.empty()) {
        ServiceApiResult result;
        result.code = "service_api_invalid";
        result.message = "service id 为空";
        return result;
    }
    FolderLoad candidate;
    candidate.ok = true;
    FolderFile file;
    file.contract.file = "services.jsonl";
    file.contract.identity = "service";
    FolderRow row;
    row.file = "services.jsonl";
    row.obj = service;
    row.key = service_id;
    row.current = true;
    file.current_rows.push_back(std::move(row));
    candidate.files.push_back(std::move(file));
    (void)load;
    return load_service_api(candidate, service_id);
}

// 只生成可编辑配置，不探测供应商是否支持模型或接口，也不授予任何权限。
nlohmann::json OpenAiCompatibleApi(const std::string& endpoint_id,
                                   const std::string& base_path) {
    std::string base = base_path;
    while (!base.empty() && base.back() == '/') base.pop_back();
    if (!base.empty() && base.front() != '/') base.insert(base.begin(), '/');
    return {
        {"endpoint_id", endpoint_id},
        {"auth",
         {{"model", "bearer"},
          {"header", "Authorization"},
          {"scheme", "Bearer"}}},
        {"allowed_methods", {"GET", "POST"}},
        {"allowed_path_prefixes",
         {base + "/models", base + "/chat/completions"}},
        {"allowed_request_headers", {"Accept", "Content-Type"}},
        {"max_request_bytes", 262144},
        {"max_response_bytes", 4194304},
        {"timeout_seconds", 120},
        {"allow_private_network", false},
    };
}

// 只接受固定 input 字段；地址和认证始终来自 policy，避免调用方任意指定目标。
ServiceHttpBuildResult build_service_http_request(
    const ServiceApiPolicy& policy, const nlohmann::json& input,
    const std::string& secret, const std::string& username) {
    ServiceHttpBuildResult result;
    if (!input.is_object()) {
        result.code = "bad_input";
        result.message = "input 必须是对象";
        return result;
    }
    static const std::set<std::string> kInputFields = {
        "method", "path", "query", "headers", "body", "body_b64", "stream"};
    for (auto it = input.begin(); it != input.end(); ++it) {
        if (kInputFields.find(it.key()) == kInputFields.end()) {
            result.code = "bad_input";
            result.message = "input 含未知字段";
            return result;
        }
    }
    if (!input.contains("method") || !input["method"].is_string() ||
        !input.contains("path") || !input["path"].is_string()) {
        result.code = "bad_input";
        result.message = "需要 input.method 和 input.path";
        return result;
    }
    ServiceHttpRequest request;
    request.method = input["method"].get<std::string>();
    std::transform(request.method.begin(), request.method.end(),
                   request.method.begin(),
                   [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
    if (request.method.size() > 16 || !IsToken(request.method) ||
        std::find(policy.allowed_methods.begin(), policy.allowed_methods.end(),
                  request.method) == policy.allowed_methods.end()) {
        result.code = "method_not_allowed";
        result.message = "method 不在服务白名单";
        return result;
    }
    const std::string relative = input["path"].get<std::string>();
    if (relative.empty() || relative.size() > kMaxPathBytes ||
        relative[0] == '/' || relative.find('?') != std::string::npos ||
        relative.find('#') != std::string::npos ||
        relative.find('\\') != std::string::npos ||
        relative.find(' ') != std::string::npos ||
        relative.find('"') != std::string::npos ||
        relative.find('<') != std::string::npos ||
        relative.find('>') != std::string::npos || has_control_chars(relative)) {
        result.code = "bad_input";
        result.message = "path 必须是相对路径";
        return result;
    }
    const std::string lower_path = lower_ascii(relative);
    if (lower_path.find("%2e") != std::string::npos ||
        lower_path.find("%2f") != std::string::npos ||
        lower_path.find("%5c") != std::string::npos) {
        result.code = "bad_input";
        result.message = "path 不允许 encoded dot/slash";
        return result;
    }
    std::string normalized_relative = relative;
    while (!normalized_relative.empty() && normalized_relative.back() == '/') {
        normalized_relative.pop_back();
    }
    size_t start = 0;
    while (start <= normalized_relative.size()) {
        const size_t slash = normalized_relative.find('/', start);
        const std::string segment = normalized_relative.substr(
            start, slash == std::string::npos ? std::string::npos
                                              : slash - start);
        if (segment.empty() || segment == "." || segment == "..") {
            result.code = "bad_input";
            result.message = "path 含非法段";
            return result;
        }
        if (slash == std::string::npos) break;
        start = slash + 1;
    }
// 白名单检查对象是 base_path 与相对路径拼接后的最终路径，避免借基础路径绕过限制。
    const std::string final_path = policy.base_path + "/" + normalized_relative;
    bool path_allowed = false;
    for (const std::string& prefix : policy.allowed_path_prefixes) {
        if (PrefixMatches(final_path, prefix)) {
            path_allowed = true;
            break;
        }
    }
    if (!path_allowed) {
        result.code = "path_not_allowed";
        result.message = "path 不在服务白名单";
        return result;
    }

    std::vector<std::pair<std::string, std::string>> headers;
    if (input.contains("headers") && !input["headers"].is_null()) {
        if (!input["headers"].is_object()) {
            result.code = "bad_input";
            result.message = "headers 必须是对象";
            return result;
        }
        for (auto it = input["headers"].begin(); it != input["headers"].end();
             ++it) {
            const std::string name = it.key();
            const std::string lower = lower_ascii(name);
            if (!IsToken(name) || ForbiddenHeader(lower) ||
                std::find_if(
                    policy.allowed_request_headers.begin(),
                    policy.allowed_request_headers.end(),
                    [&](const std::string& allowed) {
                        return lower_ascii(allowed) == lower;
                    }) == policy.allowed_request_headers.end()) {
                result.code = "header_not_allowed";
                result.message = "header 不在服务白名单: " + name;
                return result;
            }
            if (!it.value().is_string()) {
                result.code = "bad_input";
                result.message = "header 值必须是字符串: " + name;
                return result;
            }
            const std::string value = it.value().get<std::string>();
            if (has_control_chars(value) || value.size() > kMaxHeaderValueBytes) {
                result.code = "bad_input";
                result.message = "header 值非法: " + name;
                return result;
            }
            headers.emplace_back(name, value);
        }
    }

    auto decoded = decode_service_http_body(input, policy.max_request_bytes);
    if (!decoded.ok) {
        result.code = decoded.code;
        result.message = decoded.message;
        return result;
    }
    std::string body = std::move(decoded.body);

    std::string query;
// 保留认证查询参数名：用户 query 不得覆盖稍后注入的 secret。
    const std::string auth_query =
        policy.auth.model == "query" ? policy.auth.query_param : "";
    if (input.contains("query") && !input["query"].is_null()) {
        if (!input["query"].is_object()) {
            result.code = "bad_input";
            result.message = "query 必须是对象";
            return result;
        }
        for (auto it = input["query"].begin(); it != input["query"].end(); ++it) {
            if (!IsQueryKey(it.key()) || it.key() == auth_query) {
                result.code = "bad_input";
                result.message = "query 参数非法或与认证参数冲突";
                return result;
            }
            std::vector<std::string> values;
            if (it.value().is_string()) {
                values.push_back(it.value().get<std::string>());
            } else if (it.value().is_array()) {
                for (const auto& item : it.value()) {
                    if (!item.is_string()) {
                        result.code = "bad_input";
                        result.message = "query 值必须是字符串";
                        return result;
                    }
                    values.push_back(item.get<std::string>());
                }
            } else {
                result.code = "bad_input";
                result.message = "query 值必须是字符串或数组";
                return result;
            }
            for (const std::string& value : values) {
                if (!query.empty()) query += "&";
                query += PercentEncode(it.key()) + "=" + PercentEncode(value);
            }
        }
    }
    if (query.size() > kMaxQueryBytes) {
        result.code = "bad_input";
        result.message = "query 过长";
        return result;
    }

    if (input.contains("stream") && !input["stream"].is_boolean()) {
        result.code = "bad_input";
        result.message = "stream 必须是布尔值";
        return result;
    }
    const bool stream = input.value("stream", false);
    if (has_control_chars(secret)) {
        result.code = "bad_input";
        result.message = "secret 含控制字符";
        return result;
    }
// 所有非秘密输入校验后才注入认证；body 不被重序列化，保持签名模型检查的原始字节。
    if (policy.auth.model == "bearer") {
        if (secret.empty()) {
            result.code = "secret_missing";
            result.message = "bearer 需要 secret";
            return result;
        }
        const std::string value =
            policy.auth.scheme.empty() ? secret
                                       : policy.auth.scheme + " " + secret;
        headers.emplace_back(policy.auth.header, value);
    } else if (policy.auth.model == "header") {
        if (secret.empty()) {
            result.code = "secret_missing";
            result.message = "header auth 需要 secret";
            return result;
        }
        const std::string value =
            policy.auth.scheme.empty() ? secret
                                       : policy.auth.scheme + " " + secret;
        headers.emplace_back(policy.auth.header, value);
    } else if (policy.auth.model == "query") {
        if (secret.empty()) {
            result.code = "secret_missing";
            result.message = "query auth 需要 secret";
            return result;
        }
        if (!query.empty()) query += "&";
        query += PercentEncode(policy.auth.query_param) + "=" +
                 PercentEncode(secret);
    } else if (policy.auth.model == "basic") {
        if (secret.empty() || username.empty()) {
            result.code = "secret_missing";
            result.message = "basic auth 需要 username 和 secret";
            return result;
        }
        headers.emplace_back(policy.auth.header,
                             "Basic " + base64_encode(username + ":" + secret));
    }
    headers.emplace_back("Accept-Encoding", "identity");

    request.url = policy.scheme + "://" + policy.host +
                  (policy.port == 443 ? std::string()
                                      : ":" + std::to_string(policy.port)) +
                  final_path;
    if (!query.empty()) request.url += "?" + query;
    if (request.url.size() > kMaxUrlBytes) {
        result.code = "bad_input";
        result.message = "URL 过长";
        return result;
    }
    request.headers = std::move(headers);
    request.body = std::move(body);
    request.stream = stream;
    result.ok = true;
    result.code = "ok";
    result.request = std::move(request);
    return result;
}

}  // namespace cred
