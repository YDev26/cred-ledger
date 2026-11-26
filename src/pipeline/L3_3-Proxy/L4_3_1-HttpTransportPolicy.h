// 集中收窄传输时限及响应容量；不承担 URL、认证、授权或请求体构建。
// policy 与入口硬上限取较小值，因此复用此函数不会放宽各入口原来的预算。
// 引用 spec 原地更新，无 I/O；调用方负责提供有效且适当的正数预算。
#pragma once
#include "pipeline/L1-Core/L1-HttpTransport.h"
#include "pipeline/L3_3-Proxy/L4_3_1-ServiceApi.h"
#include <algorithm>
#include <limits>

namespace cred {
// 仅设置传输限制；请求内容由各入口按原复制/移动语义装配，不接收授权凭据。
// proxy 显式传入；idle 不超过实际总参数，响应容量不超过入口和服务两侧约束。
inline void configure_http_transport(HttpRequestSpec& spec,const ServiceApiPolicy& policy,
    const std::string& proxy,int timeout_cap,int idle_cap,size_t response_cap){
    spec.proxy=proxy;
    spec.timeout_seconds=std::min(timeout_cap,policy.timeout_seconds);
    spec.idle_timeout_seconds=std::min(idle_cap,spec.timeout_seconds);
    spec.max_response_bytes=std::min(response_cap,policy.max_response_bytes);
}
}
