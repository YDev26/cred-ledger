#include "pipeline/L2-Common/L2_2-SecretWipe.h"
// 从 Broker 已验证上下文执行 HTTP：解析秘密→服务/placement/修订检查→构建→wire gate→传输→脱敏。
// 流式路径把传输头和字节变成 start/chunk/end/error 帧；普通路径收集有界响应后一次返回。
// 秘密副本在本次同步调用内使用；显式清零只覆盖指定字符串，不承诺清除全部 JSON/请求副本。
#include "pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.h"
#include "pipeline/L3_3-Proxy/L4_3_2-BrokerProtocol.h"
#include "pipeline/L3_3-Proxy/L4_3_2-BrokerStream.h"
#include "pipeline/L3_3-Proxy/L4_3_1-HttpTransportPolicy.h"
#include "pipeline/L3_1-Credentials/L4_1_1-AuthResolver.h"
#include "pipeline/L3_3-Proxy/L4_3_1-ServiceApi.h"
#include "pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.h"
#include "pipeline/L3_2-Permissions/L4_2_1-Placements.h"
#include "pipeline/L1-Core/L1-StreamRedactor.h"
#include "pipeline/L1-Core/L1-Text.h"
#include <memory>
#include <stdexcept>
namespace cred {
namespace {
using Json=nlohmann::json;using OrderedJson=nlohmann::ordered_json;
// 私有阶段环境与入口环境同构，仅同步借用，不产生秘密副本。
struct BrokerHttpEnvironment {
    const std::string& proxy;HttpTransport& transport;
    const std::function<uint64_t()>& ticks;
    const std::function<void(const FolderAuditEvent&)>& append_audit;
};
void audit_http(const BrokerHttpEnvironment& environment,const std::string& resource_id,const std::string& result,
    const std::string& note,const std::string& request_id={},const std::string& run_id={},const std::string& grant_id={},
    const std::string& event_id={},const std::string& service_id={},const std::string& http_method={},
    const std::string& http_path={},int http_status=0,size_t bytes=0,long long duration_ms=0){
    environment.append_audit(broker_audit_event(resource_id,result,note,request_id,run_id,grant_id,event_id,service_id,http_method,http_path,http_status,bytes,duration_ms));
}
void ReplaceAll(std::string& text, const std::string& from,
                const std::string& to) {
    if (from.empty()) return;
    size_t pos = 0;
    while ((pos = text.find(from, pos)) != std::string::npos) {
        text.replace(pos, from.size(), to);
        pos += to.size();
    }
}

// 原始值优先，随后是实际认证编码；非流式沿用原替换次序。
// 需要拦截原 secret 与实际认证编码；流式先限制模式总量，避免脱敏器分配失控。
std::vector<std::string> HttpSecretPatterns(const CredentialSecretResult& credential,
                                          const ServiceApiPolicy& policy,bool limited=false){
    constexpr size_t cap=64*1024;
    std::vector<std::string> patterns;
    if(credential.secret.empty())return patterns;
    if(limited&&credential.secret.size()>cap)throw std::length_error("redaction patterns");
    patterns.push_back(credential.secret);
    std::string encoded;
    if(policy.auth.model=="basic"){
        if(limited){
            if(credential.username.size()>cap||credential.secret.size()>cap-credential.username.size()||
                credential.username.size()+credential.secret.size()>=cap)throw std::length_error("redaction patterns");
            const size_t bytes=credential.username.size()+1+credential.secret.size();
            if(((bytes+2)/3)*4>cap)throw std::length_error("redaction patterns");
        }
        encoded=base64_encode(credential.username+":"+credential.secret);
    }else if(policy.auth.model=="query"){
        if(limited){
            size_t size=0;
            for(unsigned char c:credential.secret){
                const bool unreserved=(c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='-'||c=='_'||c=='.'||c=='~';
                const size_t add=unreserved?1:3;if(add>cap-size)throw std::length_error("redaction patterns");size+=add;
            }
        }
        encoded=percent_encode_query(credential.secret);
    }
    if(!encoded.empty()&&encoded!=patterns.front()){
        if(limited&&encoded.size()>cap-patterns.front().size())throw std::length_error("redaction patterns");
        patterns.push_back(std::move(encoded));
    }
    return patterns;
}
void RedactHttpSecret(std::string& text,const CredentialSecretResult& credential,
                      const ServiceApiPolicy& policy){
    for(const auto& pattern:HttpSecretPatterns(credential,policy))ReplaceAll(text,pattern,"***");
}

bool ResponseHeaderAllowed(const std::string& lower_name) {
    return lower_name == "content-type" || lower_name == "request-id" ||
           lower_name == "x-request-id" || lower_name == "retry-after" ||
           lower_name.rfind("x-ratelimit-", 0) == 0 ||
           lower_name.rfind("openai-", 0) == 0;
}

// 日志只取 path，丢弃可能含 query 认证秘密的查询串。
std::string UrlPathForAudit(const std::string& url) {
    const size_t scheme = url.find("://");
    const size_t slash =
        scheme == std::string::npos ? std::string::npos : url.find('/', scheme + 3);
    if (slash == std::string::npos) return "/";
    const size_t query = url.find('?', slash);
    return url.substr(slash, query == std::string::npos ? std::string::npos
                                                        : query - slash);
}

nlohmann::ordered_json FilterResponseHeaders(
    const std::vector<std::pair<std::string, std::string>>& headers,
    const CredentialSecretResult& credential, const ServiceApiPolicy& policy) {
    nlohmann::ordered_json out = nlohmann::ordered_json::object();
    for (const auto& header : headers) {
        const std::string lower = lower_ascii(header.first);
        if (!ResponseHeaderAllowed(lower)) continue;
        std::string value = header.second;
        RedactHttpSecret(value, credential, policy);
        out[header.first] = value;
    }
    return out;
}

// 流式失败仅使用静态代码与固定消息，不信任 transport 返回的任意文本。
std::string StreamFailureCode(const std::string& code){
    for(const char* allowed:{"timeout","http_failed","bad_input","request_too_large","redirect_denied","stream_aborted"})
        if(code==allowed)return code;
    return "http_failed";
}
const char* StreamFailureMessage(const std::string& code){
    if(code=="timeout")return "HTTP 流超时";
    if(code=="bad_input")return "HTTP 流输入无效";
    if(code=="request_too_large")return "HTTP 请求体过大";
    if(code=="redirect_denied")return "拒绝 HTTP 重定向";
    if(code=="stream_aborted")return "HTTP 流已终止";
    if(code=="response_too_large")return "HTTP 流响应超过上限";
    return "HTTP 流失败";
}
// 同步回调共享本次局部状态；任何 sink 拒绝/异常后停止写帧，不重试可能已发生的外部动作。
OrderedJson HandleHttpStream(const BrokerHttpEnvironment& environment,const std::string& request_id,
    const GrantRequest& request,const GrantDecision& decision,const CredentialSecretResult& credential,
    const ServiceApiPolicy& policy,const HttpRequestSpec& spec,BrokerStreamSink& sink,
    const std::string& service_id,uint64_t started){
    std::unique_ptr<StreamRedactor> redactor;
    try{redactor=std::make_unique<StreamRedactor>(HttpSecretPatterns(credential,policy,true));}
    catch(...){return broker_denial(request_id,"redaction_unavailable",13,"无法初始化 HTTP 流脱敏",decision.grant_id,decision.event_id);}
    bool sink_failed=false,head_accepted=false,callback_error=false,over_limit=false,exception=false;
    bool truncated=false,sent=false;size_t body_bytes=0,seq=0;
    const size_t cap=spec.max_response_bytes?spec.max_response_bytes:4*1024*1024;
    HttpResponseHead head;HttpTransportError error;
// 只有 sink 明确接受帧才推进状态；写失败立即丢弃脱敏器待定尾部，避免原文泄漏。
    const auto write_frame=[&](const OrderedJson& frame){
        if(sink_failed)return false;
        try{if(sink.Write(frame))return true;}catch(...){}
        sink_failed=true;redactor->Abort();return false;
    };
    const auto stopped=[&]{return sink_failed||callback_error||over_limit||exception;};
    const StreamRedactor::Sink emit=[&](std::string_view bytes){
        if(stopped())return false;
        OrderedJson frame;frame["type"]="chunk";frame["request_id"]=request_id;
        frame["seq"]=seq;frame["encoding"]="base64";frame["data"]=base64_encode(std::string(bytes));
        if(!write_frame(frame))return false;++seq;return true;
    };
    const HttpHeadSink on_head=[&](const HttpResponseHead& value){
        if(stopped())return false;
        try{
        if(head_accepted){callback_error=true;return false;}
        head=value;
        OrderedJson frame;frame["type"]="start";frame["protocol"]="cred-http-stream-v1";
        frame["request_id"]=request_id;frame["allow"]=true;frame["status"]=value.status;
        frame["headers"]=FilterResponseHeaders(value.headers,credential,policy);
        head_accepted=write_frame(frame);return head_accepted;
        }catch(...){exception=true;redactor->Abort();return false;}
    };
// 先要求 start 被接收，再累计原始字节并脱敏；容量统计不是脱敏后字节数。
    const HttpChunkSink on_chunk=[&](const char* data,size_t size){
        if(stopped())return false;
        try{
        if(!head_accepted){callback_error=true;return false;}
        if(size>cap-body_bytes){over_limit=true;return false;}
        body_bytes+=size;
        const bool accepted=redactor->Push(std::string_view(data,size),emit);
        if(!accepted&&!sink_failed)exception=true;return accepted;
        }catch(...){exception=true;redactor->Abort();return false;}
    };
    auto* transport=&environment.transport;
    try{sent=transport->Send(spec,on_head,on_chunk,head,error,truncated);}
    catch(...){exception=true;}
    if(sent&&!head_accepted&&!sink_failed)callback_error=true;
// transport 成功还不够：未截断、回调成功、Finish 尾部送达及 end 被接受才算完整。
    bool complete=sent&&!stopped()&&!truncated;
    if(complete){
        try{complete=redactor->Finish(emit);if(!complete&&!sink_failed)exception=true;}
        catch(...){exception=true;complete=false;}
    }
    std::string code;
    if(complete){
        try{
            OrderedJson frame;frame["type"]="end";frame["request_id"]=request_id;
            frame["bytes"]=body_bytes;frame["truncated"]=false;complete=write_frame(frame);
        }catch(...){exception=true;complete=false;}
    }
    if(!complete){
        redactor->Abort();
        code=sink_failed?"stream_aborted":over_limit||truncated?"response_too_large":
            callback_error||exception?"http_failed":StreamFailureCode(error.code);
        if(!sink_failed){
            try{
                OrderedJson frame;frame["type"]="error";frame["request_id"]=request_id;frame["allow"]=false;
                frame["code"]=code;frame["exit_code"]=13;frame["message"]=StreamFailureMessage(code);
                write_frame(frame);
            }catch(...){sink_failed=true;}
        }
        if(sink_failed)code="stream_aborted";
    }
    // 统计为 cap 内已接受原始输入字节，并不代表远端已经消费的字节数。
    audit_http(environment,request.resource_id,complete?"ok":"error",complete?"http-stream":code,request_id,
        request.run_id,decision.grant_id,decision.event_id,service_id,spec.method,
        UrlPathForAudit(spec.url),head.status,body_bytes,static_cast<long long>(environment.ticks()-started));
    OrderedJson result;result["streamed"]=true;result["allow"]=complete;
    result["code"]=complete?"stream_ok":code;result["exit_code"]=complete?0:13;return result;
}

// 非流式先完整接收至预算，再替换秘密与过滤响应头；HTTP 非 2xx 本身仍是上游正常响应。
OrderedJson execute_buffered_http(const BrokerHttpEnvironment& environment,const std::string& request_id,
    const GrantRequest& grant_request,const GrantDecision& decision,const CredentialSecretResult& credential,
    const ServiceApiPolicy& policy,const ServiceHttpBuildResult& built,const HttpRequestSpec& spec,
    const std::string& service_id,uint64_t started){
    HttpTransport* transport=&environment.transport;
    HttpTransportError transport_error;
    HttpResponseHead head;
    bool truncated = false;
    std::string body;
    size_t body_bytes = 0;
    HttpHeadSink head_sink;
    HttpChunkSink chunk_sink = [&](const char* data,size_t size){
        body.append(data,size);body_bytes+=size;return true;
    };

    bool sent = false;
    try {
        sent = transport->Send(spec, head_sink, chunk_sink, head,
                               transport_error, truncated);
    } catch (...) {
        transport_error = {"http_failed", "HTTP transport 异常"};
    }

    if (!sent) {
        audit_http(environment,grant_request.resource_id, "error",
              transport_error.code.empty() ? "http-failed"
                                           : transport_error.code,
              request_id, grant_request.run_id, decision.grant_id,
              decision.event_id, service_id, built.request.method,
              UrlPathForAudit(built.request.url), head.status, body_bytes,
              static_cast<long long>(environment.ticks() - started));
        return broker_denial(request_id,
                    transport_error.code.empty() ? "http_failed"
                                                 : transport_error.code,
                    13,
                    transport_error.message.empty() ? "HTTP 请求失败"
                                                    : transport_error.message,
                    decision.grant_id, decision.event_id);
    }
    if (truncated) {
        audit_http(environment,grant_request.resource_id, "error", "response-too-large",
              request_id, grant_request.run_id, decision.grant_id,
              decision.event_id, service_id, built.request.method,
              UrlPathForAudit(built.request.url), head.status, body_bytes,
              static_cast<long long>(environment.ticks() - started));
        return broker_denial(request_id, "response_too_large", 13,
                    "响应超过非流式上限，请使用 stream=true",
                    decision.grant_id, decision.event_id);
    }

    std::string response_body = body;
    RedactHttpSecret(response_body, credential, policy);
    audit_http(environment,grant_request.resource_id, "ok", "http-request", request_id,
          grant_request.run_id, decision.grant_id, decision.event_id,
          service_id, built.request.method,
          UrlPathForAudit(built.request.url), head.status, body_bytes,
          static_cast<long long>(environment.ticks() - started));
    OrderedJson output;
    output["operation"] = "http.request";
    output["status"] = head.status;
    output["headers"] = FilterResponseHeaders(head.headers, credential, policy);
    output["body"] = response_body;
    output["truncated"] = false;
    return broker_success(request_id, decision.grant_id, decision.event_id,
                          decision.message, std::move(output));
}

// grant 决策绑定资源后，还须检查本次凭证对应服务、host、placement 和可选修订。
OrderedJson validate_http_resource(const BrokerHttpEnvironment& environment,const std::string& request_id,const GrantRequest& grant_request,
    const GrantDecision& decision,const FolderLoad& load,const CredentialSecretResult& credential,ServiceApiResult& service){
    const std::string service_id = credential.service_id;
    if (service_id.empty()) {
        audit_http(environment,grant_request.resource_id, "denied", "service-missing",
              request_id, grant_request.run_id, decision.grant_id,
              decision.event_id);
        return broker_denial(request_id, "service_not_found", 13,
                    "credential 没有 service_id", decision.grant_id,
                    decision.event_id);
    }
    service = load_service_api(load, service_id);
    if (!service.ok) {
        audit_http(environment,grant_request.resource_id, "denied", service.code,
              request_id, grant_request.run_id, decision.grant_id,
              decision.event_id);
        return broker_denial(request_id, service.code, 13, service.message,
                    decision.grant_id, decision.event_id);
    }
    const ServiceApiPolicy& policy = service.policy;
    if (credential.secret.empty() && policy.auth.model != "none") {
        audit_http(environment,grant_request.resource_id, "denied", "secret-missing",
              request_id, grant_request.run_id, decision.grant_id,
              decision.event_id);
        return broker_denial(request_id, "secret_missing", 13,
                    "credential 没有 secret", decision.grant_id,
                    decision.event_id);
    }
    if (!credential.host.empty() &&
        lower_ascii(credential.host) != policy.host) {
        audit_http(environment,grant_request.resource_id, "denied", "host-mismatch",
              request_id, grant_request.run_id, decision.grant_id,
              decision.event_id);
        return broker_denial(request_id, "host_mismatch", 13,
                    "credential host 与 service endpoint 不一致",
                    decision.grant_id, decision.event_id);
    }
    const PlacementDecision placement =
        check_placement(load, grant_request.resource_id,
                        grant_request.execution_node_id);
    if (placement.enforce && !placement.allowed) {
        audit_http(environment,grant_request.resource_id, "denied", placement.code,
              request_id, grant_request.run_id, decision.grant_id,
              decision.event_id);
        return broker_denial(request_id, "placement_denied", 13,
                    "placement 不允许当前节点", decision.grant_id,
                    decision.event_id);
    }
    if (!grant_request.resource_revision.empty() &&
        grant_request.resource_revision != std::to_string(credential.rev)) {
        audit_http(environment,grant_request.resource_id, "denied", "revision-mismatch",
              request_id, grant_request.run_id, decision.grant_id,
              decision.event_id);
        return broker_denial(request_id, "revision_mismatch", 13,
                    "resource_revision 与 credential rev 不一致",
                    decision.grant_id, decision.event_id);
    }

    return nullptr;
}

// 模型受限时检查最终发送形态；有 stream=true 却无 sink 时拒绝，不能静默改成普通响应。
OrderedJson validate_http_send(const BrokerHttpEnvironment& environment,const std::string& request_id,const GrantRequest& grant_request,
    const GrantDecision& decision,const Json& input,const ServiceHttpBuildResult& built,
    bool require_model_wire_check,BrokerStreamSink* stream_sink){
    if (require_model_wire_check) {
        std::string code;
        try {
            if (!check_http_model_wire(built.request, input)) code="http_model_unverifiable";
        } catch (...) { code="http_policy_error"; }
        if (!code.empty()) {
            audit_http(environment,grant_request.resource_id, "denied", code, request_id,
                  grant_request.run_id, decision.grant_id, decision.event_id);
            return broker_denial(request_id, code, 13, "HTTP 模型发送形式不可验证",
                        decision.grant_id, decision.event_id);
        }
    }
    if (built.request.stream && !stream_sink) {
        audit_http(environment,grant_request.resource_id, "denied", "stream-not-supported",
              request_id, grant_request.run_id, decision.grant_id,
              decision.event_id);
        return broker_denial(request_id, "stream_not_supported", 13,
                    "流式请求需要 stream 入口", decision.grant_id,
                    decision.event_id);
    }

    return nullptr;
}

} // namespace

// 执行不重新选择权限来源；所有阶段都消费入口传入的同一目录快照和 grant 决定。
OrderedJson BrokerHttpUseCase::Execute(const Environment& dependencies,
                              const std::string& request_id,
                              const GrantRequest& grant_request,
                              const Json& input,
                              const GrantDecision& decision,
                              const FolderLoad& load,
                              BrokerStreamSink* stream_sink,
                              bool require_model_wire_check) {
    const BrokerHttpEnvironment environment{dependencies.proxy,dependencies.transport,dependencies.ticks,dependencies.append_audit};
    const uint64_t started = environment.ticks();
    if (grant_request.resource_type != "credential") {
        audit_http(environment,grant_request.resource_id, "denied", "resource-type",
              request_id, grant_request.run_id, decision.grant_id,
              decision.event_id);
        return broker_denial(request_id, "resource_not_supported", 13,
                    "http.request 只支持 credential", decision.grant_id,
                    decision.event_id);
    }
    CredentialSecretResult credential = resolve_credential_secret(
        load, "", grant_request.resource_id, true);
    if (!credential.ok) {
        audit_http(environment,grant_request.resource_id, "denied", credential.code,
              request_id, grant_request.run_id, decision.grant_id,
              decision.event_id);
        return broker_denial(request_id, credential.code, 13, credential.error,
                    decision.grant_id, decision.event_id);
    }
    cred::ScopedSecretWipe zero{credential.secret};

    ServiceApiResult service;
    const auto invalid=validate_http_resource(environment,request_id,grant_request,decision,load,credential,service);
    if(!invalid.is_null())return invalid;
    const auto& policy=service.policy;const auto& service_id=credential.service_id;
    const ServiceHttpBuildResult built = build_service_http_request(
        policy, input, credential.secret, credential.username);
    if (!built.ok) {
        audit_http(environment,grant_request.resource_id, "denied", built.code, request_id,
              grant_request.run_id, decision.grant_id, decision.event_id);
        return broker_denial(request_id, built.code, 13, built.message,
                    decision.grant_id, decision.event_id);
    }
    const auto send_denied=validate_http_send(environment,request_id,grant_request,decision,input,built,require_model_wire_check,stream_sink);
    if(!send_denied.is_null())return send_denied;

    HttpRequestSpec spec;
    spec.method = built.request.method;
    spec.url = built.request.url;
    spec.headers = built.request.headers;
    spec.body = built.request.body;
    spec.stream = built.request.stream;
    configure_http_transport(spec,policy,environment.proxy,policy.timeout_seconds,30,
        spec.stream?policy.max_response_bytes:512*1024);

    if(built.request.stream)return HandleHttpStream(environment,request_id,grant_request,decision,
        credential,policy,spec,*stream_sink,service_id,started);
    return execute_buffered_http(environment,request_id,grant_request,decision,credential,policy,built,spec,service_id,started);
}


}
