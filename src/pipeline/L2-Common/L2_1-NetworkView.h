// 网络资料的只读投影与可打开链接规则，不探测设备或发网络请求。
// NetworkEndpointView 是记录中的观察资料，不代表当前网络事实；复制和打开要由 UI 显式触发。
#pragma once

#include <string>
#include <vector>

#include <nlohmann/json.hpp>

namespace cred {

struct FileContract;
// 生成受契约保护的网络展示副本；按 JSON Pointer 过滤嵌套秘密/隐藏字段，保留数组位置。
nlohmann::json network_visible_record(const FileContract& contract, const nlohmann::json& row);
// copy_only 表示仅复制文本（如 SSH host），不可把这类值当 URL 直接打开。
struct ResourceLink {
    std::string label;
    std::string url;
    bool copy_only=false;
};
// Explicit record URL + network URLs, respecting the contract's secret fields.
std::vector<ResourceLink> resource_links(const FileContract& contract,
                                        const nlohmann::json& row);

// details 只放允许显示的字段；source/observed_at 描述记录来源和观察时间，不是本次实时探测。
struct NetworkEndpointView {
    std::string kind;
    std::string label;
    std::string value;
    std::string scope;
    std::string exposure;
    std::string url;
    std::string host;
    std::string address;
    std::string domain;
    std::string service;
    std::string source;
    std::string observed_at;
    nlohmann::json details = nlohmann::json::object();
    int port = 0;
};

struct NetworkOverview {
    std::string hostname;
    std::vector<std::string> domains;
    std::string source;
    std::string observed_at;
};

NetworkOverview network_overview(const nlohmann::json& row);
bool has_network_info(const nlohmann::json& row);
// Stable priority: URL, address, domain, host:port/service, overview fallback.
std::string network_primary_endpoint(const nlohmann::json& row);
// Empty field searches all supported fields; kind is an exact filter.
bool network_endpoint_matches(const NetworkEndpointView& endpoint,
                              const std::string& query,
                              const std::string& field = {},
                              const std::string& kind = {});

// 只读解析 row.network.endpoints[]；不读取 secret。
std::vector<NetworkEndpointView> network_endpoints(const nlohmann::json& row);


// Only explicit HTTP(S) URLs with a valid host can be opened in a browser.
// 只确认显式 HTTP(S) URL 的形式和 host，不能据此断言站点可信或当前可达。
bool network_endpoint_openable(const NetworkEndpointView& endpoint);
// 复用浏览器 URL 校验，派生主机及端口；不建立第二份可编辑地址。
std::string web_url_authority(const std::string& url);
bool field_is_web_link(const FileContract& contract,const std::string& field);
std::string field_web_url(const FileContract& contract,const nlohmann::json& row,const std::string& field);

}  // namespace cred
