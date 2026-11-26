// 已认证 Broker HTTP 的内部执行边界；入口完成 binding/grant 后才可调用私有 Execute。
// Environment 同步借用代理、transport、时钟和审计回调，调用期间都必须有效。
// 这里没有公开的“跳过认证发送”函数；friend 仅为 Broker 入口保留原顺序。
#pragma once
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include "pipeline/L2-Common/L2_1-FolderAudit.h"
#include "pipeline/L1-Core/L1-GrantTypes.h"
#include "pipeline/L1-Core/L1-HttpTransport.h"
#include <cstdint>
#include <functional>
namespace cred {
struct BrokerConfig;
struct BrokerAuthState;
class BrokerStreamSink;
// 仅适配层可构造并执行；不能由外部传入 allow=true 调用发送阶段。
// 原请求认证、binding/grant 证据与发送前检查都由 friend 中的原序列绑定。
class BrokerHttpUseCase {
// transport 不转移所有权；ticks 返回单调毫秒用于耗时，不参与 UTC 授权期限。
    struct Environment {
        const std::string& proxy;
        HttpTransport& transport;
        std::function<uint64_t()> ticks;
        std::function<void(const FolderAuditEvent&)> append_audit;
    };
// 借用 load/decision/input；返回普通响应或 streamed 标记，失败使用原 Broker 拒绝结构。
// 可能进行秘密解析、传输与审计；调用者不得用伪造 decision 绕开入口序列。
    static nlohmann::ordered_json Execute(const Environment& environment,const std::string& request_id,
        const GrantRequest& request,const nlohmann::json& input,const GrantDecision& decision,
        const FolderLoad& load,BrokerStreamSink* stream_sink,bool require_model_wire_check);
    friend nlohmann::ordered_json HandleBrokerRequestInternal(const BrokerConfig&,const nlohmann::json&,
        const std::string&,BrokerAuthState&,BrokerStreamSink*);
};
}
