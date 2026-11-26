// Windows 的同步 HTTPS 传输实现；输入必须由服务策略层完成目标和权限校验。
// Send 依序产生响应头和字节回调，回调的内存只在调用期间有效，不能保存裸指针。
// 错误写 error 并返回 false；true 仍须检查 truncated，不能把超限前缀当完整响应。
#pragma once

#include "pipeline/L1-Core/L1-HttpTransport.h"

namespace cred {

// 生产实现：WinHTTP，HTTPS-only、禁重定向、显式代理、TLS 1.2+；读取阶段另设截止时刻。
class WinHttpTransport : public HttpTransport {
public:
// 不跟随重定向、不使用系统代理/自动认证/cookie；代理仅取 request.proxy。
    bool Send(const HttpRequestSpec& request, const HttpHeadSink& head_sink,
              const HttpChunkSink& chunk_sink, HttpResponseHead& head,
              HttpTransportError& error, bool& truncated) override;
};

}  // namespace cred
