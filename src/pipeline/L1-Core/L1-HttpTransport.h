// HTTP 用例依赖的传输端口：规则层声明请求，具体实现执行网络并回送数据。
// 请求可能已包含注入后的认证头和正文，禁止把整个规格直接写日志。
// 响应回调为同步借用；协议、授权及脱敏由用例承担，端口不自带这些安全保证。
#pragma once

#include <cstddef>
#include <functional>
#include <string>
#include <utility>
#include <vector>

namespace cred {

// 限制值是交给适配器执行的契约，不是仅靠结构体就能生效的保护。
// proxy 为空明确表示直连；不自动继承机器系统代理。
struct HttpRequestSpec {
// method/url 是准备后实际发送的请求；用例须先完成允许方法/路径和凭证注入检查。
    std::string method;
    std::string url;
// 头字段可含认证秘密；适配器不应把规格整体写日志，响应头也需用例按协议投影。
    std::vector<std::pair<std::string, std::string>> headers;
    std::string body;
    // Explicit proxy as host:port; empty means direct (no system proxy).
    std::string proxy;
// 总超时与空闲超时是不同上限，具体计时由实现执行，不能把等待连接的超时当整个请求期限。
    int timeout_seconds = 120;
    int idle_timeout_seconds = 30;
    size_t max_response_bytes = 4 * 1024 * 1024;
    bool stream = false;
};

// status 是 HTTP 状态，不是本地授权/进程退出码；完成的 4xx/5xx 仍可能是成功传输。
struct HttpResponseHead {
    int status = 0;
    std::vector<std::pair<std::string, std::string>> headers;
};

// code 供稳定分支，message 仅为安全摘要；不得包含完整请求或上游带秘密的原始报错。
struct HttpTransportError {
    std::string code;
    std::string message;
};

// 返回 false 表示客户端不再接收，transport 应终止。
// data 指向传输拥有的缓冲区，只能在回调内读取；需要保留时由接收者明确复制。
using HttpChunkSink = std::function<bool(const char* data, size_t size)>;
// 收到响应头后、读取 body 前调用；返回 false 终止。
using HttpHeadSink = std::function<bool(const HttpResponseHead& head)>;

class HttpTransport {
public:
    virtual ~HttpTransport() = default;
// false 表示传输未正常完成，error/truncated/head 需联合解释；上游 HTTP 非 2xx 不必然等于传输失败。
    virtual bool Send(const HttpRequestSpec& request,
                      const HttpHeadSink& head_sink,
                      const HttpChunkSink& chunk_sink, HttpResponseHead& head,
                      HttpTransportError& error, bool& truncated) = 0;
};

}  // namespace cred
