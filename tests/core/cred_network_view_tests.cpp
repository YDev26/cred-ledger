// 网络资料只读投影/链接校验回归；不会真的打开浏览器或探测 URL。
// 合成哨兵验证结构化详情和搜索不泄漏未允许字段。
// 独立测试：只解析合成 JSON，不读取真实凭证。

#include <iostream>
#include <string>
#include <vector>

#include <nlohmann/json.hpp>

#include "pipeline/L2-Common/L2_1-NetworkView.h"
#include "pipeline/L2-Common/L2_1-FolderModel.h"

namespace {

int g_failures = 0;
const char* const kMarker = "NETWORK-VIEW-MARKER-9137";

#define CHECK(condition)                                                     \
    do {                                                                     \
        if (!(condition)) {                                                  \
            std::cerr << "FAIL " << __FILE__ << ":" << __LINE__ << "  "      \
                      << #condition << "\n";                                 \
            ++g_failures;                                                    \
        }                                                                    \
    } while (0)

// 确认字段投影、来源和类型；原 JSON 中多余秘密字段不能进入详情。
void test_parse() {
    const nlohmann::json row = {
        {"id", "dev1"},
        {"secret", kMarker},
        {"network",
         {{"hostname", "dev1"},
          {"endpoints",
           {{{"id", "e1"},
             {"kind", "address"},
             {"address", "119.28.153.179"},
             {"scope", "public"},
             {"exposure", "public"}},
            {{"id", "e2"},
             {"kind", "domain"},
             {"domain", "playerfree.art"},
             {"scope", "public"}},
            {{"id", "e3"},
             {"kind", "url"},
             {"url", "https://github.com"},
             {"host", "github.com"},
             {"port", 443}},
            {{"id", "e4"},
             {"kind", "service"},
             {"service", "gitea"},
             {"host", "100.64.10.10"},
             {"port", 3000},
             {"scope", "tailscale"}},
            {{"id", "e5"},
             {"kind", "service"},
             {"service", "ssh"},
             {"url", "ssh://example.com:22"}}}}}}};

    const std::vector<cred::NetworkEndpointView> endpoints =
        cred::network_endpoints(row);
    CHECK(endpoints.size() == 5);
    if (endpoints.size() == 5) {
        CHECK(endpoints[0].value == "119.28.153.179");
        CHECK(endpoints[0].scope == "public");
        CHECK(endpoints[1].value == "playerfree.art");
        CHECK(endpoints[2].value == "https://github.com");
        CHECK(cred::network_endpoint_openable(endpoints[2]));
        CHECK(endpoints[3].value == "100.64.10.10:3000");
        CHECK(endpoints[3].scope == "tailscale");
        CHECK(endpoints[4].value == "ssh://example.com:22");
        CHECK(!cred::network_endpoint_openable(endpoints[4]));
        for (const auto& endpoint : endpoints) {
            CHECK(endpoint.value.find(kMarker) == std::string::npos);
        }
    }
}

void test_empty_and_bad() {
    CHECK(cred::network_endpoints(nlohmann::json(nullptr)).empty());
    CHECK(cred::network_endpoints(nlohmann::json::object()).empty());
    CHECK(cred::network_endpoints(
              nlohmann::json{{"network", {{"endpoints", "bad"}}}})
              .empty());
    CHECK(cred::network_endpoints(
              nlohmann::json{{"network", {{"endpoints", nlohmann::json::array()}}}})
              .empty());
    CHECK(cred::network_endpoints(
              nlohmann::json{{"network", {{"endpoints", {1, 2, 3}}}}})
              .empty());
}

// 只验证 HTTP(S) 地址格式；接受结果不说明站点可信/可达，拒绝 userinfo、控制字符和 file 协议。
void test_openable() {
    cred::NetworkEndpointView endpoint;
    endpoint.url = "https://example.com";
    CHECK(cred::network_endpoint_openable(endpoint));
    endpoint.url = "HTTP://example.com";
    CHECK(cred::network_endpoint_openable(endpoint));
    endpoint.url = "http://127.0.0.1:3000/path";
    CHECK(cred::network_endpoint_openable(endpoint));
    endpoint.url = "https://[2001:db8::1]/";
    CHECK(cred::network_endpoint_openable(endpoint));
    endpoint.url = "https://";
    CHECK(!cred::network_endpoint_openable(endpoint));
    endpoint.url = "https:///path";
    CHECK(!cred::network_endpoint_openable(endpoint));
    endpoint.url = "https://user@example.com";
    CHECK(!cred::network_endpoint_openable(endpoint));
    endpoint.url = "https://example.com\\@bad.test";
    CHECK(!cred::network_endpoint_openable(endpoint));
    endpoint.url = "https://example.com/\r\nfile:///bad";
    CHECK(!cred::network_endpoint_openable(endpoint));
    endpoint.url = "https://example.com/path with spaces";
    CHECK(!cred::network_endpoint_openable(endpoint));
    endpoint.url = "ssh://example.com";
    CHECK(!cred::network_endpoint_openable(endpoint));
    endpoint.url = "file:///etc/passwd";
    CHECK(!cred::network_endpoint_openable(endpoint));
    endpoint.url.clear();
    CHECK(!cred::network_endpoint_openable(endpoint));
}

// 检查同一资料在概览、主端点和筛选下语义一致，不把缺端点当实时网络故障。
void test_overview_summary_and_filters() {
    nlohmann::json row = {{"network", {
        {"hostname", "demo-node"}, {"domains", {"demo.example", "other.example", 42, ""}},
        {"source", "demo-import"}, {"observed_at", "2026-11-15T04:00:00Z"},
        {"endpoints", {
            {{"kind", "domain"}, {"domain", "demo.example"}},
            {{"kind", "address"}, {"address", "192.0.2.2"}},
            {{"kind", "service"}, {"host", "demo.example"}, {"port", "8443"},
             {"service", "web"}, {"label", "测试 Website"}},
            {{"kind", "url"}, {"url", "https://demo.example/path"},
             {"source", "endpoint-import"}, {"observed_at", "2026-11-15T05:00:00Z"},
             {"secret", kMarker}, {"meta", {{"auth_key", kMarker}}}}
        }}
    }}};
    const auto overview = cred::network_overview(row);
    CHECK(overview.hostname == "demo-node");
    CHECK(overview.domains.size() == 2);
    CHECK(cred::has_network_info(row));
    CHECK(cred::network_primary_endpoint(row) == "https://demo.example/path");
    auto endpoints = cred::network_endpoints(row);
    CHECK(endpoints.size() == 4);
    CHECK(endpoints[0].source == "demo-import");
    CHECK(endpoints[0].observed_at == "2026-11-15T04:00:00Z");
    CHECK(endpoints[3].source == "endpoint-import");
    CHECK(endpoints[3].observed_at == "2026-11-15T05:00:00Z");
    CHECK(endpoints[3].details.dump().find(kMarker) == std::string::npos);
    CHECK(!cred::network_endpoint_matches(endpoints[3], kMarker));
    CHECK(cred::network_endpoint_matches(endpoints[2], "WEBSITE", "label", "service"));
    CHECK(cred::network_endpoint_matches(endpoints[2], "测试", "label"));
    CHECK(cred::network_endpoint_matches(endpoints[2], "8443", "port"));
    CHECK(cred::network_endpoint_matches(endpoints[2], "demo.example", "host"));
    CHECK(cred::network_endpoint_matches(endpoints[2], "WEB", "service"));
    CHECK(!cred::network_endpoint_matches(endpoints[2], "demo.example", "address"));
    CHECK(!cred::network_endpoint_matches(endpoints[2], "", "", "url"));
    CHECK(cred::network_endpoint_matches(endpoints[0], "demo.example", "domain"));
    CHECK(cred::network_endpoint_matches(endpoints[1], "192.0.2.2", "address"));
    CHECK(cred::network_endpoint_matches(endpoints[3], "/path", "url"));
    CHECK(cred::network_endpoint_matches(endpoints[3], "endpoint-import", "source"));
    CHECK(cred::network_endpoint_matches(endpoints[3], "05:00", "observed_at"));
    row["network"]["endpoints"].erase(3);
    CHECK(cred::network_primary_endpoint(row) == "192.0.2.2");
    row["network"]["endpoints"].erase(1);
    CHECK(cred::network_primary_endpoint(row) == "demo.example");
    row["network"]["endpoints"].erase(0);
    CHECK(cred::network_primary_endpoint(row) == "demo.example:8443");
    row["network"].erase("endpoints");
    CHECK(cred::has_network_info(row));
    CHECK(cred::network_primary_endpoint(row) == "demo-node");
    row["network"].erase("hostname");
    CHECK(cred::network_primary_endpoint(row) == "demo.example");
    CHECK(!cred::has_network_info(nlohmann::json::object()));
    CHECK(cred::network_primary_endpoint(nlohmann::json::object()).empty());
}

// HTTP 链接去重；SSH 只复制明确安全 host，端口22和 URL 不应推导可执行 SSH 命令。
void test_resource_links() {
    cred::FileContract contract;
    // Build the rejected userinfo URL at runtime so the repository's secret
    // scanner does not treat this negative test as a credential literal.
    const std::string userinfo_url =
        std::string("https://user") + ":" + "password@example.com";
    const nlohmann::json row = {
        {"url", "https://example.com"}, {"secret", kMarker},
        {"network", {{"endpoints", {
            {{"kind", "url"}, {"url", "https://example.com"}},
            {{"kind", "url"}, {"label", "Support"}, {"url", "https://example.com/support"}},
            {{"kind", "url"}, {"url", "file:///bad"}},
            {{"kind", "url"}, {"url", userinfo_url}}
        }}}}
    };
    auto links = cred::resource_links(contract, row);
    CHECK(links.size() == 2);
    CHECK(links[0].url == "https://example.com");
    CHECK(links[1].label == "Support");
    contract.secret_fields = {"url", "network"};
    CHECK(cred::resource_links(contract, row).empty());
    CHECK(cred::resource_links(cred::FileContract{}, nlohmann::json::object()).empty());
    auto ssh=row;ssh["network"]["endpoints"].push_back({{"kind","service"},{"service","ssh"},{"host","demo.example"},{"port",22}});
    ssh["network"]["endpoints"].push_back({{"kind","service"},{"service","ssh"},{"url","ssh://guess.example"}});
    ssh["network"]["endpoints"].push_back({{"kind","service"},{"service","ssh"},{"host","bad host;command"}});
    ssh["network"]["endpoints"].push_back({{"kind","service"},{"service","web"},{"host","guess.example"},{"port",22}});
    const auto actions=cred::resource_links(cred::FileContract{},ssh);
    CHECK(actions.size()==3&&actions.back().copy_only&&actions.back().url=="demo.example");
    CHECK(cred::resource_links(contract,ssh).empty());
    for(const auto* host:{"-oProxyCommand=demo","-demo","demo:22","[demo]","[::1]:22","[::1","::bad::host","demo..example","demo-.example"}) {
        const nlohmann::json rejected={{"network",{{"endpoints",{{{"kind","service"},{"service","ssh"},{"host",host}}}}}}};
        CHECK(cred::resource_links(cred::FileContract{},rejected).empty());
    }
    for(const auto* host:{"demo.example","192.0.2.1","::1","[2001:db8::1]","demo.example."}) {
        const nlohmann::json accepted={{"network",{{"endpoints",{{{"kind","service"},{"service","ssh"},{"host",host},{"port",2222}}}}}}};
        const auto copied=cred::resource_links(cred::FileContract{},accepted);
        CHECK(copied.size()==1&&copied[0].copy_only&&copied[0].url==host);
    }
}

void test_nested_network_policy() {
    using nlohmann::json;
    const json original = {{"network", {{"hostname","PRIVATE-HOST"}, {"endpoints", json::array({
        {{"kind","url"},{"url","https://example.invalid/private"},{"label","PRIVATE-LABEL"}},
        {{"kind","url"},{"url","https://example.invalid/public"},{"label","Public"}},
        {{"kind","service"},{"service","ssh"},{"host","private.example.invalid"}}
    })}}}};
    cred::FileContract policy;
    policy.secret_fields = {"/network/endpoints/0/url", "/network/endpoints/2/host"};
    policy.hidden_fields = {"/network/hostname", "/network/endpoints/0/label"};
    const auto visible = cred::network_visible_record(policy, original);
    CHECK(original["network"]["hostname"] == "PRIVATE-HOST");
    CHECK(!visible["network"].contains("hostname"));
    CHECK(visible.dump().find("PRIVATE-") == std::string::npos);
    const auto links = cred::resource_links(policy, original);
    CHECK(links.size() == 1 && links[0].url == "https://example.invalid/public");
    const auto endpoints = cred::network_endpoints(visible);
    for (const auto& endpoint : endpoints) {
        CHECK(endpoint.url != "https://example.invalid/private");
        CHECK(endpoint.host != "private.example.invalid");
    }
    policy.hidden_fields = {"network"};
    CHECK(!cred::has_network_info(cred::network_visible_record(policy, original)));
    CHECK(cred::resource_links(policy, original).empty());
}

}  // namespace

int main() {
    test_parse();
    test_empty_and_bad();
    test_openable();
    test_overview_summary_and_filters();
    test_resource_links();
    test_nested_network_policy();

    if (g_failures == 0) {
        std::cout << "cred_network_view_tests: all passed\n";
        return 0;
    }
    std::cerr << "cred_network_view_tests: " << g_failures << " failure(s)\n";
    return 1;
}
