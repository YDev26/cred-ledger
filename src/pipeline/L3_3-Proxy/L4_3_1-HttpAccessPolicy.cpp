// 把签名 input 的模型解释成可用于限制的证据，再检查 binding 与本设备 placement。
// 原始 JSON 采用 SAX 逐层检测重复键，避免 DOM 覆盖值后认证双方理解不一致。
// 全程只读参数；任何歧义交由调用方映射为拒绝，不替调用方重选 binding。
#include "pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.h"

#include <algorithm>
#include <set>
#include <vector>
#include "pipeline/L1-Core/L1-ModelPolicy.h"
#include "pipeline/L1-Core/L1-Text.h"
#include "pipeline/L3_2-Permissions/L4_2_1-Placements.h"

namespace cred {
namespace {
using Json = nlohmann::json;
bool JsonMedia(const std::string& text) {
    const auto lower=to_lower_ascii(trim_text(text));const auto semi=lower.find(';');
    if(semi==std::string::npos)return lower=="application/json";
    return trim_text(lower.substr(0,semi))=="application/json" &&
        trim_text(lower.substr(semi+1))=="charset=utf-8";
}
HttpModelEvidence Invalid(const std::string& code) {
    HttpModelEvidence out;out.code=code;out.message="HTTP 模型请求无效";return out;
}

// SAX 逐层检查原始 JSON；key 已完成转义解码，重复键不能被 DOM 覆盖。
struct ModelSax : nlohmann::json_sax<Json> {
    struct Level { bool object; std::set<std::string> keys; std::string key; };
    std::vector<Level> levels;
    bool root_object=false,seen_model=false,valid_model=false;
    std::string model;
    bool Scalar(const std::string* value=nullptr) {
        if(levels.empty())return false;
        if(levels.size()==1&&levels.back().object&&levels.back().key=="model") {
            seen_model=true;valid_model=value&&valid_model_id(*value);
            if(valid_model)model=*value;
        }
        return true;
    }
    bool null() override {return Scalar();}
    bool boolean(bool) override {return Scalar();}
    bool number_integer(number_integer_t) override {return Scalar();}
    bool number_unsigned(number_unsigned_t) override {return Scalar();}
    bool number_float(number_float_t,const string_t&) override {return Scalar();}
    bool string(string_t& value) override {return Scalar(&value);}
    bool binary(binary_t&) override {return false;}
// 顶层必须是对象，嵌套深度有界；嵌套容器作为顶层 model 的值也会被判无效。
    bool Start(bool object) {
        if(levels.empty()) {root_object=object;if(!object)return false;}
        else Scalar();
        if(levels.size()>=128)return false;
        levels.push_back({object,{},{}});return true;
    }
    bool start_object(std::size_t) override {return Start(true);}
    bool start_array(std::size_t) override {return Start(false);}
    bool key(string_t& value) override {
        auto& level=levels.back();level.key=value;
        return level.keys.insert(value).second;
    }
    bool end_object() override {levels.pop_back();return true;}
    bool end_array() override {levels.pop_back();return true;}
    bool parse_error(std::size_t,const std::string&,const nlohmann::detail::exception&) override {return false;}
};
bool ResourceId(const std::string& text) {
    return !text.empty()&&text.find('*')==std::string::npos;
}
HttpBindingDecision Denied(const std::string& code) {
    HttpBindingDecision out;out.code=code;out.message="HTTP binding 上限不允许请求";return out;
}
}  // namespace

// 先有限解码 body/body_b64，再判请求形式；不支持的形式保持 Opaque，不猜测模型。
HttpModelEvidence inspect_http_model(const Json& input) {
    const auto body=decode_service_http_body(input,1024*1024);
    if(!body.ok) {auto out=Invalid(body.code);out.message=body.message;return out;}
    if(!input.contains("method")||!input["method"].is_string()||
       !input.contains("path")||!input["path"].is_string())return Invalid("bad_input");
    bool supported=to_lower_ascii(input["method"].get<std::string>())=="post";
    const std::set<std::string> paths={"responses","chat/completions","completions","embeddings"};
    supported=supported&&paths.count(input["path"].get<std::string>())!=0;
    if(input.contains("query")&&!input["query"].is_null()) {
        if(!input["query"].is_object())return Invalid("bad_input");
        if(!input["query"].empty())supported=false;
    }
    bool content_type=false;std::set<std::string> names;
    if(input.contains("headers")&&!input["headers"].is_null()) {
        if(!input["headers"].is_object())return Invalid("bad_input");
        for(auto it=input["headers"].begin();it!=input["headers"].end();++it) {
            const auto name=to_lower_ascii(it.key());
            if(!it.value().is_string()||!names.insert(name).second)return Invalid("bad_input");
            if(name=="content-type") {
                content_type=true;if(!JsonMedia(it.value().get<std::string>()))supported=false;
            } else if(name!="accept")supported=false;
        }
    }
    HttpModelEvidence out;out.ok=true;out.code="ok";
    if(!supported)return out;
    out.kind=HttpModelKind::Missing;
    if(body.body.empty())return out;
    ModelSax sax;
    if(!Json::sax_parse(body.body,&sax)||!sax.root_object||
        (sax.seen_model&&!sax.valid_model))return Invalid("http_model_invalid");
    if(sax.seen_model) {
        out.kind=HttpModelKind::Known;out.model=std::move(sax.model);
        out.add_json_content_type=!content_type;
    }
    return out;
}

// explicit 必须有明确资源集合；placed 还要求存在实际启用的 placement 规则。
// 资源和模型集合拒绝重复及通配，限制只可收窄，不会放宽已认证主体。
HttpBindingDecision check_http_binding_limits(const Json& binding,const FolderLoad& load,
    const std::string& credential_id,const std::string& canonical_node,const HttpModelEvidence& model) {
    if(!binding.is_object()||!binding.contains("scope")||!binding["scope"].is_string())
        return Denied("binding_scope_invalid");
    const auto scope=binding["scope"].get<std::string>();
    if(scope!="explicit"&&scope!="placed")return Denied("binding_scope_invalid");
    std::set<std::string> resources;
    if(binding.contains("resource_ids")) {
        if(!binding["resource_ids"].is_array())return Denied("binding_resource_invalid");
        for(const auto& item:binding["resource_ids"]) {
            if(!item.is_string()||!ResourceId(item.get<std::string>())||
               !resources.insert(item.get<std::string>()).second)return Denied("binding_resource_invalid");
        }
    }
    if(scope=="explicit"&&resources.empty())return Denied("binding_resource_invalid");
    if(!resources.empty()&&!resources.count(credential_id))return Denied("binding_resource_denied");
    std::set<std::string> models;
    if(binding.contains("models")) {
        if(!binding["models"].is_array())return Denied("binding_model_invalid");
        for(const auto& item:binding["models"]) {
            if(!item.is_string()||!valid_model_id(item.get<std::string>())||
               !models.insert(item.get<std::string>()).second)return Denied("binding_model_invalid");
        }
    }
    if(!model.ok)return Denied("http_policy_error");
    if(!models.empty()) {
        if(model.kind==HttpModelKind::Missing)return Denied("binding_model_required");
        if(model.kind==HttpModelKind::Opaque)return Denied("binding_model_unverifiable");
        if(!models.count(model.model))return Denied("binding_model_denied");
    }
    const auto placement=check_placement(load,credential_id,canonical_node);
    if((placement.enforce&&!placement.allowed)||(scope=="placed"&&!placement.enforce))
        return Denied("placement_denied");
    HttpBindingDecision out;out.allow=true;out.code="allow";out.model_limited=!models.empty();return out;
}

// 这里检查装配后的字节与签名 input 一致、无 query 且头部可验证。
// 只在 binding 或 grant 限定模型时由 Broker 要求执行，不是所有 HTTP 请求的通用 schema。
bool check_http_model_wire(const ServiceHttpRequest& request,const Json& signed_input) {
    const auto body=decode_service_http_body(signed_input,1024*1024);
    if(!body.ok||request.method!="POST"||request.body!=body.body||
       request.url.find('?')!=std::string::npos)return false;
    std::set<std::string> names;
    const std::set<std::string> allowed={"content-type","accept","accept-encoding","authorization","x-api-key","api-key"};
    for(const auto& header:request.headers) {
        const auto name=to_lower_ascii(header.first);
        if(!allowed.count(name)||!names.insert(name).second)return false;
        if(name=="content-type"&&!JsonMedia(header.second))return false;
        if(name=="accept-encoding"&&header.second!="identity")return false;
    }
    return names.count("content-type")==1&&names.count("accept-encoding")==1;
}
}  // namespace cred
