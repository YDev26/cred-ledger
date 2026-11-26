// 从已有元数据中寻找与凭证主机精确匹配的 URL，供安装 Git URL 专属 helper 使用。
// 规范化只处理词法和默认端口，不发 DNS 请求，不验证上游服务存在或 TLS 状态。
// 优先明确凭证 URL，再找关联服务/设备；无匹配时返回空值，不自行从 host 拼协议。
#include "pipeline/L3_4-Git/L4_4_1-HostPolicy.h"
#include "pipeline/L1-Core/L1-Text.h"

#include "pipeline/L2-Common/L2_1-NetworkView.h"

namespace cred {
namespace {

bool ends_with(const std::string& text, const std::string& suffix) {
    return text.size() >= suffix.size() &&
           text.compare(text.size() - suffix.size(), suffix.size(), suffix) == 0;
}

}  // namespace

// 保留当前兼容语义：末尾 :80/:443 都剥离；调用方比较协议时应使用完整 origin。
std::string normalize_auth_host(const std::string& host) {
    if (host.empty() || host.front() == '-' || host.front() == ':' || host.find_first_not_of(
            "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.-:[]") != std::string::npos)
        return {};
    std::string lower = lower_ascii(host);
    if (lower.size() > 4 && ends_with(lower, ":443")) lower.resize(lower.size() - 4);
    if (lower.size() > 3 && ends_with(lower, ":80")) lower.resize(lower.size() - 3);
    return lower;
}

bool auth_hosts_match(const std::string& expected, const std::string& requested) {
    const auto host = normalize_auth_host(expected);
    return !host.empty() && host == normalize_auth_host(requested);
}

// 先用共享网络视图确认 HTTP(S) URL，再只取 scheme://authority，不把路径装进配置键。
std::string auth_url_origin(const std::string& url) {
    NetworkEndpointView endpoint; endpoint.url = url;
    if (!network_endpoint_openable(endpoint)) return {};
    const auto separator = url.find("://");
    if (separator == std::string::npos) return {};
    const auto end = url.find_first_of("/?#", separator + 3);
    const auto origin = url.substr(0, end);
    const auto authority = origin.substr(separator + 3);
    if (normalize_auth_host(authority).empty()) return {};
    return lower_ascii(origin);
}

// 只从未删除/有效状态记录提取 URL；查到匹配就返回，缺失不意味着可以访问任意主机。
std::string credential_auth_url(const FolderLoad& load, const FolderFile& file,
                                 const FolderRow& credential) {
    if (credential.deleted || (!credential.state.empty() && credential.state != "active")) return {};
    const auto host = field_raw(credential.obj, file.contract.host_field);
    if (normalize_auth_host(host).empty()) return {};
    const auto from = [&](const nlohmann::json& row) {
        auto urls = network_endpoints(row);
        NetworkEndpointView direct; direct.url = field_raw(row, "url"); urls.push_back(std::move(direct));
        for (const auto& endpoint : urls) {
            const auto origin = auth_url_origin(endpoint.url);
            const auto separator = origin.find("://");
            if (separator != std::string::npos && auth_hosts_match(host, origin.substr(separator + 3)))
                return origin;
        }
        return std::string();
    };
    if (const auto url = from(credential.obj); !url.empty()) return url;
    for (const auto& link : {std::pair{"service", "service_id"},
                            std::pair{"device", "device_id"}}) {
        const auto id = field_raw(credential.obj, link.second);
        if (id.empty()) continue;
        if (const auto* collection = find_entity_file(load, link.first, id))
            for (const auto& row : collection->current_rows)
                if (!row.deleted && (row.state.empty() || row.state == "active") &&
                    field_raw(row.obj, "id") == id)
                    if (const auto url = from(row.obj); !url.empty()) return url;
    }
    // 未配置 URL 时不猜测协议，避免把 HTTP 与 HTTPS 错配为同一安装目标。
    return {};
}

}  // namespace cred
