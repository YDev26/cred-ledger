// 用 WinHTTP 把已装配请求同步发出；策略层负责 grant 和服务白名单，此层负责传输限制。
// RAII 持有 session/connection/request；头和块回调在函数返回前完成，不跨线程保留参数。
// 返回成功不保证响应完整：达到容量会设置 truncated，协议层必须将其映射为失败。
#include "pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.h"

#include <algorithm>
#include <cctype>
#include <string>
#include <vector>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <winhttp.h>
#include <wil/resource.h>

#pragma comment(lib, "winhttp.lib")

#include "pipeline/L2-Common/L2_2-Platform.h"

namespace cred {
namespace {

constexpr size_t kMaxResponseHeaderBytes = 64 * 1024;

bool ParseResponseHeaders(const std::string& raw,
                          std::vector<std::pair<std::string, std::string>>& out) {
    out.clear();
    size_t start = 0;
    bool first = true;
    while (start < raw.size()) {
        const size_t end = raw.find("\r\n", start);
        const std::string line =
            raw.substr(start, end == std::string::npos ? std::string::npos
                                                       : end - start);
        if (first) {
            first = false;
        } else if (!line.empty()) {
            const size_t colon = line.find(':');
            if (colon != std::string::npos) {
                std::string name = line.substr(0, colon);
                std::string value = line.substr(colon + 1);
                while (!value.empty() && (value.front() == ' ' ||
                                          value.front() == '\t')) {
                    value.erase(value.begin());
                }
                while (!value.empty() && (value.back() == ' ' ||
                                          value.back() == '\t')) {
                    value.pop_back();
                }
                if (!name.empty()) out.emplace_back(std::move(name),
                                                    std::move(value));
            }
        }
        if (end == std::string::npos) break;
        start = end + 2;
    }
    return true;
}

// 先查询所需大小并限制头部预算；获取失败时调用方可能只有 status，不能假定所有头都已读取。
bool QueryRawHeaders(HINTERNET request, std::string& raw) {
    DWORD size = 0;
    WinHttpQueryHeaders(request, WINHTTP_QUERY_RAW_HEADERS_CRLF,
                        WINHTTP_HEADER_NAME_BY_INDEX, nullptr, &size,
                        WINHTTP_NO_HEADER_INDEX);
    if (GetLastError() != ERROR_INSUFFICIENT_BUFFER || size == 0 ||
        size > kMaxResponseHeaderBytes) {
        return false;
    }
    std::vector<wchar_t> buffer(size / sizeof(wchar_t) + 1, L'\0');
    if (!WinHttpQueryHeaders(request, WINHTTP_QUERY_RAW_HEADERS_CRLF,
                             WINHTTP_HEADER_NAME_BY_INDEX, buffer.data(),
                             &size, WINHTTP_NO_HEADER_INDEX)) {
        return false;
    }
    raw = wide_to_utf8(buffer.data());
    return true;
}

}  // namespace

// 入口重置输出；非 HTTPS、过大请求体或坏头在发送前拒绝，不执行自动重试。
bool WinHttpTransport::Send(const HttpRequestSpec& spec,
                            const HttpHeadSink& head_sink,
                            const HttpChunkSink& chunk_sink,
                            HttpResponseHead& head,
                            HttpTransportError& error, bool& truncated) {
    head = HttpResponseHead{};
    error = {};
    truncated = false;
    if (spec.url.size() < 8 ||
        spec.url.compare(0, 8, "https://") != 0) {
        error = {"http_failed", "只允许 HTTPS"};
        return false;
    }
    if (spec.method.empty() || spec.method.size() > 16) {
        error = {"bad_input", "method 非法"};
        return false;
    }
    if (spec.body.size() > 1024 * 1024) {
        error = {"request_too_large", "请求体过大"};
        return false;
    }

    const std::wstring wide_url = utf8_to_wide(spec.url);
    URL_COMPONENTS components{};
    components.dwStructSize = sizeof(components);
    components.dwSchemeLength = static_cast<DWORD>(-1);
    components.dwHostNameLength = static_cast<DWORD>(-1);
    components.dwUrlPathLength = static_cast<DWORD>(-1);
    components.dwExtraInfoLength = static_cast<DWORD>(-1);
    if (!WinHttpCrackUrl(wide_url.c_str(), 0, 0, &components) ||
        components.nScheme != INTERNET_SCHEME_HTTPS) {
        error = {"bad_input", "URL 非法"};
        return false;
    }
    const std::wstring host(components.lpszHostName,
                            components.dwHostNameLength);
    std::wstring path(components.lpszUrlPath, components.dwUrlPathLength);
    if (components.dwExtraInfoLength > 0) {
        path.append(components.lpszExtraInfo, components.dwExtraInfoLength);
    }
    if (host.empty() || path.empty()) {
        error = {"bad_input", "URL 缺少 host/path"};
        return false;
    }

    const std::wstring proxy = spec.proxy.empty()
                                   ? std::wstring()
                                   : utf8_to_wide(spec.proxy);
    wil::unique_winhttp_hinternet session(WinHttpOpen(
        L"CredLedger/0.1",
        proxy.empty() ? WINHTTP_ACCESS_TYPE_NO_PROXY
                      : WINHTTP_ACCESS_TYPE_NAMED_PROXY,
        proxy.empty() ? WINHTTP_NO_PROXY_NAME : proxy.c_str(),
        WINHTTP_NO_PROXY_BYPASS, 0));
    if (!session) {
        error = {"http_failed", "WinHttpOpen 失败"};
        return false;
    }
    const int timeout_ms = std::max(1, std::min(spec.timeout_seconds, 300)) *
                           1000;
    const int idle_ms = std::max(1, std::min(spec.idle_timeout_seconds, 120)) *
                        1000;
    WinHttpSetTimeouts(session.get(), 10000, 10000, idle_ms, timeout_ms);

    const INTERNET_PORT port = components.nPort == 0
                                   ? static_cast<INTERNET_PORT>(443)
                                   : components.nPort;
    wil::unique_winhttp_hinternet connection(
        WinHttpConnect(session.get(), host.c_str(), port, 0));
    if (!connection) {
        error = {"http_failed", "WinHttpConnect 失败"};
        return false;
    }
    const std::wstring method = utf8_to_wide(spec.method);
    wil::unique_winhttp_hinternet request(WinHttpOpenRequest(
        connection.get(), method.c_str(), path.c_str(), nullptr,
        WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES,
        WINHTTP_FLAG_SECURE));
    if (!request) {
        error = {"http_failed", "WinHttpOpenRequest 失败"};
        return false;
    }

// 禁止自动跳转/认证/cookie，防止 HTTP 栈携秘密访问未经配置的其他目标。
// 这些选项不替代系统的证书验证，也不在此关闭证书检查。
    DWORD redirect_policy = WINHTTP_OPTION_REDIRECT_POLICY_NEVER;
    WinHttpSetOption(request.get(), WINHTTP_OPTION_REDIRECT_POLICY,
                     &redirect_policy, sizeof(redirect_policy));
    DWORD disable = WINHTTP_DISABLE_REDIRECTS | WINHTTP_DISABLE_AUTHENTICATION |
                    WINHTTP_DISABLE_COOKIES;
    WinHttpSetOption(request.get(), WINHTTP_OPTION_DISABLE_FEATURE, &disable,
                     sizeof(disable));
    DWORD protocols = WINHTTP_FLAG_SECURE_PROTOCOL_TLS1_2;
#if defined(WINHTTP_FLAG_SECURE_PROTOCOL_TLS1_3)
    protocols |= WINHTTP_FLAG_SECURE_PROTOCOL_TLS1_3;
#endif
    WinHttpSetOption(request.get(), WINHTTP_OPTION_SECURE_PROTOCOLS, &protocols,
                     sizeof(protocols));

    std::wstring headers;
    for (const auto& header : spec.headers) {
        if (header.first.empty() ||
            header.first.find('\r') != std::string::npos ||
            header.first.find('\n') != std::string::npos ||
            header.second.find('\r') != std::string::npos ||
            header.second.find('\n') != std::string::npos) {
            error = {"bad_input", "header 非法"};
            return false;
        }
        headers += utf8_to_wide(header.first + ": " + header.second + "\r\n");
    }

    const BOOL sent = WinHttpSendRequest(
        request.get(),
        headers.empty() ? WINHTTP_NO_ADDITIONAL_HEADERS : headers.c_str(),
        headers.empty() ? 0 : static_cast<DWORD>(-1),
        spec.body.empty() ? nullptr : const_cast<char*>(spec.body.data()),
        static_cast<DWORD>(spec.body.size()),
        static_cast<DWORD>(spec.body.size()), 0);
    if (!sent || !WinHttpReceiveResponse(request.get(), nullptr)) {
        const DWORD last = GetLastError();
        error = {last == ERROR_WINHTTP_TIMEOUT ? "timeout" : "http_failed",
                 last == ERROR_WINHTTP_TIMEOUT ? "HTTP 超时" : "HTTP 请求失败"};
        return false;
    }

    DWORD status = 0;
    DWORD status_size = sizeof(status);
    if (!WinHttpQueryHeaders(
            request.get(), WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
            WINHTTP_HEADER_NAME_BY_INDEX, &status, &status_size,
            WINHTTP_NO_HEADER_INDEX)) {
        error = {"http_failed", "读取 HTTP status 失败"};
        return false;
    }
    head.status = static_cast<int>(status);
    if (head.status >= 300 && head.status < 400) {
        error = {"redirect_denied", "拒绝 HTTP 重定向"};
        return false;
    }
    std::string raw_headers;
    if (QueryRawHeaders(request.get(), raw_headers)) {
        ParseResponseHeaders(raw_headers, head.headers);
    }
// 回调拒收立即失败；不能继续读 body 并宣称流成功。
    if (head_sink && !head_sink(head)) {
        error = {"stream_aborted", "客户端终止流"};
        return false;
    }

    const size_t cap = spec.max_response_bytes == 0
                           ? 4 * 1024 * 1024
                           : spec.max_response_bytes;
// 该截止从响应头完成后开始，约束后续 body 循环；连接/发送另由 WinHTTP 超时参数限制。
    const ULONGLONG deadline =
        GetTickCount64() + static_cast<ULONGLONG>(timeout_ms);
    size_t total = 0;
    char buffer[16 * 1024];
    while (true) {
        if (GetTickCount64() > deadline) {
            error = {"timeout", "HTTP 读取超时"};
            return false;
        }
        DWORD read = 0;
        if (!WinHttpReadData(request.get(), buffer, sizeof(buffer), &read)) {
            const DWORD last = GetLastError();
            error = {last == ERROR_WINHTTP_TIMEOUT ? "timeout" : "http_failed",
                     last == ERROR_WINHTTP_TIMEOUT ? "HTTP 读取超时"
                                                   : "HTTP 读取失败"};
            return false;
        }
        if (read == 0) break;
        const size_t remaining = cap > total ? cap - total : 0;
        const size_t take = std::min<size_t>(read, remaining);
        if (take > 0 && chunk_sink && !chunk_sink(buffer, take)) {
            error = {"stream_aborted", "客户端终止流"};
            return false;
        }
        total += take;
// 当前实现恰好达到 cap 也标记 truncated，不为探测 EOF 多读；上层据此保守拒绝完整性。
        if (take < read || total >= cap) {
            truncated = true;
            break;
        }
    }
    return true;
}

}  // namespace cred
