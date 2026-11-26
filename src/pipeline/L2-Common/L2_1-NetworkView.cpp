// 把 row.network 声明投影成网络概览、端点和资源链接，保留来源与观察时间。
// 链接打开限 HTTP(S)；SSH 只复制明确声明的安全 host，不从端口或 URL 猜测 SSH 命令。
#include "pipeline/L2-Common/L2_1-NetworkView.h"

#include <algorithm>
#include <cctype>
#include <string>
#include <vector>
#include <optional>

#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <winhttp.h>

#include "pipeline/L2-Common/L2_2-Platform.h"
#include "pipeline/L2-Common/L2_1-FolderModel.h"

namespace cred {
namespace {

bool SafeSshHost(const std::string& host) {
    if(host.empty()||host.size()>253||host.front()=='-')return false;
    // Ports belong in the endpoint's port field; host is a hostname or a
    // complete IP literal, never an option or a host:port expression.
    auto literal=host;
    if(host.front()=='[') {
        if(host.back()!=']')return false;
        literal=host.substr(1,host.size()-2);
        IN6_ADDR address{};return InetPtonA(AF_INET6,literal.c_str(),&address)==1;
    }
    if(host.find(':')!=std::string::npos) {
        IN6_ADDR address{};return InetPtonA(AF_INET6,host.c_str(),&address)==1;
    }
    if(host.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.-")!=std::string::npos)return false;
    size_t begin=0;
    while(begin<host.size()) {
        const auto end=host.find('.',begin);const auto label=host.substr(begin,end==std::string::npos?end:end-begin);
        if(label.empty()||label.size()>63||label.front()=='-'||label.back()=='-')return false;
        if(end==std::string::npos)return true;
        begin=end+1;
    }
    return true; // A single final dot is a valid absolute DNS name.
}

int GetPort(const nlohmann::json& obj) {
    if (!obj.is_object() || !obj.contains("port")) return 0;
    if (obj["port"].is_number_integer()) {
        const auto& port = obj["port"];
        if (port < 1 || port > 65535) return 0;
        return port.get<int>();
    }
    if (obj["port"].is_string()) {
        try {
            const std::string value = obj["port"].get<std::string>();
            size_t end = 0;
            const int port = std::stoi(value, &end);
            return end == value.size() && port > 0 && port <= 65535 ? port : 0;
        } catch (...) {
            return 0;
        }
    }
    return 0;
}

bool StartsWithLower(const std::string& text, const std::string& prefix) {
    if (text.size() < prefix.size()) return false;
    for (size_t i = 0; i < prefix.size(); ++i) {
        if (static_cast<char>(std::tolower(
                static_cast<unsigned char>(text[i]))) != prefix[i]) {
            return false;
        }
    }
    return true;
}

std::string ValueFor(const NetworkEndpointView& endpoint) {
    if (endpoint.kind == "address" && !endpoint.value.empty()) {
        return endpoint.value;
    }
    if (!endpoint.url.empty()) return endpoint.url;
    if (!endpoint.value.empty()) return endpoint.value;
    if (!endpoint.host.empty() && endpoint.port > 0) {
        return endpoint.host + ":" + std::to_string(endpoint.port);
    }
    if (!endpoint.host.empty()) return endpoint.host;
    return {};
}

}  // namespace

nlohmann::json network_visible_record(const FileContract& contract, const nlohmann::json& row) {
    const auto escape = [](const std::string& key) {
        std::string result;
        for (const char c : key) result += c == '~' ? "~0" : c == '/' ? "~1" : std::string(1, c);
        return result;
    };
    const auto visit = [&](const auto& self, const nlohmann::json& value,
                           const std::string& pointer, const std::string& field) -> std::optional<nlohmann::json> {
        if (!pointer.empty() && (!is_public_label_field(contract, pointer) ||
            (!field.empty() && !is_public_label_field(contract, field)))) return std::nullopt;
        if (value.is_object()) {
            auto result = nlohmann::json::object();
            for (const auto& item : value.items()) {
                auto child = self(self, item.value(), pointer + "/" + escape(item.key()), pointer.empty() ? item.key() : std::string());
                if (child) result[item.key()] = std::move(*child);
            }
            return result;
        }
        if (value.is_array()) {
            auto result = nlohmann::json::array();
            for (size_t i = 0; i < value.size(); ++i) {
                auto child = self(self, value[i], pointer + "/" + std::to_string(i), std::string());
                result.push_back(child ? std::move(*child) : nlohmann::json());
            }
            return result;
        }
        return value;
    };
    return *visit(visit, row, {}, {});
}

NetworkOverview network_overview(const nlohmann::json& row) {
    NetworkOverview result;
    if (!row.is_object() || !row.contains("network") ||
        !row["network"].is_object()) return result;
    const auto& network = row["network"];
    result.hostname = cred::json_string(network, "hostname");
    result.source = cred::json_string(network, "source");
    result.observed_at = cred::json_string(network, "observed_at");
    if (network.contains("domains") && network["domains"].is_array()) {
        for (const auto& domain : network["domains"]) {
            if (domain.is_string() && !domain.get<std::string>().empty()) {
                result.domains.push_back(domain.get<std::string>());
            }
        }
    }
    for(const auto& item:network.items())if(field_matches("domain-*",item.key())&&item.value().is_string()&&!item.value().get<std::string>().empty())
        result.domains.push_back(item.value().get<std::string>());
    return result;
}

bool has_network_info(const nlohmann::json& row) {
    const auto overview = network_overview(row);
    return !overview.hostname.empty() || !overview.domains.empty() ||
           !overview.source.empty() || !overview.observed_at.empty() ||
           !network_endpoints(row).empty();
}

// 先按契约排除秘密/隐藏字段，再过滤可打开 URL；这里构建选择项，不执行 Shell 或请求。
std::vector<ResourceLink> resource_links(const FileContract& contract,
                                        const nlohmann::json& row) {
    const auto visible_row = network_visible_record(contract, row);
    std::vector<ResourceLink> result;
    const auto visible = [&](const std::string& field) {
        return !is_secret_field(contract, field) &&
               std::find(contract.hidden_fields.begin(), contract.hidden_fields.end(), field) == contract.hidden_fields.end();
    };
    const auto add = [&](const std::string& label, const std::string& url) {
        NetworkEndpointView endpoint;
        endpoint.url = url;
        if (!network_endpoint_openable(endpoint)) return;
        if (std::any_of(result.begin(), result.end(), [&](const ResourceLink& link) {
                return link.url == url;
            })) return;
        result.push_back({label.empty() ? url : label, url});
    };
    if (visible("url")) {
        add("官网(Website)", cred::json_string(visible_row, "url"));
    }
    if (visible("network")) {
        for (const auto& endpoint : network_endpoints(visible_row)) {
            add(endpoint.label, endpoint.url);
            // An explicit SSH service and host are required. Do not infer a
            // host from a URL, domain, IP, overview or port 22 alone.
            if(endpoint.kind=="service"&&endpoint.service=="ssh"&&SafeSshHost(endpoint.host)&&
               std::none_of(result.begin(),result.end(),[&](const ResourceLink& item){return item.copy_only&&item.url==endpoint.host;}))
                result.push_back({"复制 SSH host · "+(endpoint.label.empty()?endpoint.host:endpoint.label),endpoint.host,true});
        }
    }
    return result;
}

std::vector<NetworkEndpointView> network_endpoints(
    const nlohmann::json& row) {
    std::vector<NetworkEndpointView> result;
    if (!row.is_object() || !row.contains("network") ||
        !row["network"].is_object()) {
        return result;
    }
    const nlohmann::json& network = row["network"];
    if (!network.contains("endpoints") || !network["endpoints"].is_array()) {
        return result;
    }

    for (const nlohmann::json& item : network["endpoints"]) {
        if (!item.is_object()) continue;
        NetworkEndpointView endpoint;
        endpoint.kind = cred::json_string(item, "kind");
        endpoint.label = cred::json_string(item, "label");
        endpoint.scope = cred::json_string(item, "scope");
        endpoint.exposure = cred::json_string(item, "exposure");
        endpoint.url = cred::json_string(item, "url");
        endpoint.host = cred::json_string(item, "host");
        endpoint.port = GetPort(item);
        endpoint.address = cred::json_string(item, "address");
        endpoint.domain = cred::json_string(item, "domain");
        endpoint.service = cred::json_string(item, "service");
        endpoint.source = item.contains("source") ? cred::json_string(item, "source")
                                                  : cred::json_string(network, "source");
        endpoint.observed_at = item.contains("observed_at")
                                   ? cred::json_string(item, "observed_at")
                                   : cred::json_string(network, "observed_at");
        // Project documented network fields; unknown objects and secret fields
        // must not be surfaced by the structured details view.
        for (const char* key : {"id", "kind", "label", "address", "family",
                 "domain", "service", "url", "host", "scheme", "protocol",
                 "path", "scope", "exposure", "cidr", "gateway", "vlan_id",
                 "provider", "region", "state", "port", "note"}) {
            if (item.contains(key) && (item[key].is_string() ||
                                      item[key].is_number())) {
                endpoint.details[key] = item[key];
            }
        }
        endpoint.details["source"] = endpoint.source;
        endpoint.details["observed_at"] = endpoint.observed_at;

        const std::string address = cred::json_string(item, "address");
        const std::string domain = cred::json_string(item, "domain");
        const std::string service = cred::json_string(item, "service");
        if (endpoint.kind == "address") {
            endpoint.value = address;
        } else if (endpoint.kind == "domain") {
            endpoint.value = domain;
        } else if (endpoint.kind == "url") {
            endpoint.value = endpoint.url;
        } else {
            endpoint.value = !endpoint.url.empty()
                                 ? endpoint.url
                                 : (!address.empty()
                                        ? address
                                        : (!domain.empty()
                                               ? domain
                                               : (!endpoint.host.empty() &&
                                                          endpoint.port > 0
                                                      ? endpoint.host + ":" +
                                                            std::to_string(
                                                                endpoint.port)
                                                      : service)));
        }
        if (!endpoint.url.empty()) {
            endpoint.value = endpoint.url;
        }
        if (endpoint.value.empty()) endpoint.value = ValueFor(endpoint);
        if (endpoint.value.empty()) endpoint.value = cred::json_string(item, "cidr");
        if (endpoint.value.empty() && endpoint.port > 0) {
            endpoint.value = std::to_string(endpoint.port);
        }
        if (endpoint.value.empty()) continue;
        result.push_back(std::move(endpoint));
    }
    return result;
}

std::string network_primary_endpoint(const nlohmann::json& row) {
    const auto endpoints = network_endpoints(row);
    for (const auto& endpoint : endpoints) {
        if (!endpoint.url.empty()) return endpoint.url;
    }
    for (const auto& endpoint : endpoints) {
        if (!endpoint.address.empty()) return endpoint.address;
    }
    for (const auto& endpoint : endpoints) {
        if (!endpoint.domain.empty()) return endpoint.domain;
    }
    if (!endpoints.empty()) return endpoints.front().value;
    const auto overview = network_overview(row);
    if (!overview.hostname.empty()) return overview.hostname;
    return overview.domains.empty() ? std::string() : overview.domains.front();
}

bool network_endpoint_matches(const NetworkEndpointView& endpoint,
                              const std::string& query,
                              const std::string& field,
                              const std::string& kind) {
    if (!kind.empty() && endpoint.kind != kind) return false;
    const auto lower = [](const std::string& text) {
        std::wstring wide = utf8_to_wide(text);
        if (!wide.empty()) CharLowerBuffW(wide.data(), static_cast<DWORD>(wide.size()));
        return wide;
    };
    const auto needle = lower(query);
    if (needle.empty()) return true;
    if (field.empty()) {
        for (const auto& value : endpoint.details.items()) {
            const std::string text = value.value().is_string()
                                         ? value.value().get<std::string>()
                                         : value.value().dump();
            if (lower(text).find(needle) != std::wstring::npos) return true;
        }
        return lower(endpoint.value).find(needle) != std::wstring::npos;
    }
    if (field == "value") return lower(endpoint.value).find(needle) != std::wstring::npos;
    if (!endpoint.details.contains(field)) return false;
    const auto& value = endpoint.details[field];
    const std::string text = value.is_string() ? value.get<std::string>() : value.dump();
    return lower(text).find(needle) != std::wstring::npos;
}

// URL 只做本地解析校验，不触网；网络地址合法与业务允许访问仍是两类判定。
bool network_endpoint_openable(const NetworkEndpointView& endpoint) {
    const std::string& url = endpoint.url;
    if (!StartsWithLower(url, "http://") &&
        !StartsWithLower(url, "https://")) {
        return false;
    }
    // ShellExecute receives this URL directly. Reject whitespace, control
    // characters and backslashes before asking Windows to parse it.
    for (unsigned char ch : url) {
        if (ch <= ' ' || ch == 0x7f || ch == '\\') return false;
    }
    const size_t authority_start = url.find("://") + 3;
    const size_t authority_end = url.find_first_of("/?#", authority_start);
    const std::string authority = url.substr(
        authority_start, authority_end - authority_start);
    if (authority.empty() || authority.find('@') != std::string::npos) {
        return false;
    }
    const std::wstring wide_url = utf8_to_wide(url);
    if (wide_url.empty()) return false;
    URL_COMPONENTSW parts{};
    parts.dwStructSize = sizeof(parts);
    parts.dwHostNameLength = static_cast<DWORD>(-1);
    return WinHttpCrackUrl(wide_url.c_str(), 0, 0, &parts) &&
           (parts.nScheme == INTERNET_SCHEME_HTTP ||
            parts.nScheme == INTERNET_SCHEME_HTTPS) &&
           parts.dwHostNameLength > 0;
}

std::string web_url_authority(const std::string& url){
    NetworkEndpointView endpoint;endpoint.url=url;if(!network_endpoint_openable(endpoint))return {};
    const auto start=url.find("://")+3;return url.substr(start,url.find_first_of("/?#",start)-start);
}
bool field_is_web_link(const FileContract& contract,const std::string& field){
    if(is_secret_field(contract,field))return false;
    for(const auto& hidden:contract.hidden_fields)if(field_or_child_matches(hidden,field))return false;
    if(contract.ui.contains("link_fields"))for(const auto& pattern:contract.ui["link_fields"])if(field_matches(pattern.get<std::string>(),field))return true;
    return false;
}
std::string field_web_url(const FileContract& contract,const nlohmann::json& row,const std::string& field){
    if(!field_is_web_link(contract,field))return {};const auto url=field_raw(row,field);
    return web_url_authority(url).empty()?std::string():url;
}

}  // namespace cred
