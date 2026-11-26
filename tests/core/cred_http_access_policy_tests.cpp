// HTTP 模型证据和绑定边界的纯内存测试，不发网络请求。
// Known/Missing/Opaque 必须区分：无法证明模型时，有限模型权限不能被当成允许。
// 内存合成测试；不读取文件、不访问 provider。
#include <iostream>
#include <filesystem>
#include <fstream>
#include <limits>
#include <string>
#include <vector>
#include "pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.h"
#include "pipeline/L1-Core/L1-ModelPolicy.h"

namespace {
using Json=nlohmann::json;
int failures=0,checks=0;
#define CHECK(x) do {++checks;if(!(x)){++failures;std::cerr<<"FAIL "<<__LINE__<<": "<<#x<<"\n";}} while(0)
Json Input(std::string body=R"({"model":"demo-model"})") {
    return {{"method","POST"},{"path","responses"},{"body",std::move(body)}};
}
// 覆盖受支持路由/Content-Type/JSON 重复键、深度和模型格式；未知路由只得 Opaque，不猜模型。
void Inspect() {
    using cred::HttpModelKind;
    auto known=cred::inspect_http_model(Input());
    CHECK(known.ok&&known.kind==HttpModelKind::Known&&known.model=="demo-model"&&known.add_json_content_type);
    for(const auto& path:{"responses","chat/completions","completions","embeddings"}) {
        auto input=Input();input["path"]=path;input["method"]="pOsT";
        const auto result=cred::inspect_http_model(input);CHECK(result.ok&&result.kind==HttpModelKind::Known);
    }
    for(const std::string type:{"application/json"," Application/JSON ","application/json ; charset=UTF-8","application/json;  charset=utf-8 "}) {
        auto input=Input();input["headers"]={{"cOnTeNt-TyPe",type},{"Accept","application/json"}};
        const auto result=cred::inspect_http_model(input);CHECK(result.ok&&result.kind==HttpModelKind::Known&&!result.add_json_content_type);
    }
    for(const auto& body:{"","{}","{\"other\":{\"model\":\"nested\"}}"}) {
        auto result=cred::inspect_http_model(Input(body));
        CHECK(result.ok&&result.kind==HttpModelKind::Missing&&result.model.empty()&&!result.add_json_content_type);
    }
    std::vector<std::string> invalid={" ","null","[]","42","true","{",R"({"model":null})",R"({"model":42})",
        R"({"model":true})",R"({"model":{}})",R"({"model":[]})",R"({"model":""})",
        R"({"model":"demo-model","model":"demo-model"})",R"({"model":"other","model":"demo-model"})",
        R"({"mo\u0064el":"demo-model","model":"demo-model"})",
        R"({"model":"demo-model","x":{"key":1,"key":2}})",R"({"a":[{"x":1,"\u0078":2}]})"};
    invalid.push_back(std::string("{\"model\":\"")+char(0xff)+"\"}");
    invalid.push_back(std::string("{\"x\":\"")+char(0)+"\"}");
    for(const auto& body:invalid) {
        const auto result=cred::inspect_http_model(Input(body));CHECK(!result.ok&&result.code=="http_model_invalid"&&result.model.empty());
    }
    for(const auto& model:std::vector<std::string>{"bad model","bad\nmodel","*","bad?x","bad&x","bad=x",std::string(161,'x')}) {
        const auto result=cred::inspect_http_model(Input(Json{{"model",model}}.dump()));CHECK(!result.ok&&result.code=="http_model_invalid");
        CHECK(result.message.find(model)==std::string::npos);
    }
    for(const auto& model:std::vector<std::string>{"Model-A",std::string(160,'x')}) {
        const auto result=cred::inspect_http_model(Input(Json{{"model",model}}.dump()));CHECK(result.ok&&result.model==model);
    }
    const std::string deep127="{\"model\":\"demo-model\",\"x\":"+std::string(127,'[')+"0"+std::string(127,']')+"}";
    CHECK(cred::inspect_http_model(Input(deep127)).ok);
    CHECK(!cred::inspect_http_model(Input("{\"x\":"+std::string(128,'[')+"0"+std::string(128,']')+"}")).ok);
    CHECK(!cred::inspect_http_model(Input("{\"x\":"+std::string(10000,'[')+"0"+std::string(10000,']')+"}")).ok);
    for(const auto& path:{"responses/","/responses","https://example.invalid/responses","Responses","models","unknown"}) {
        auto input=Input("not JSON");input["path"]=path;
        const auto result=cred::inspect_http_model(input);CHECK(result.ok&&result.kind==HttpModelKind::Opaque&&result.model.empty());
    }
    std::vector<Json> opaque;
    auto input=Input();input["method"]="GET";opaque.push_back(input);
    input=Input();input["query"]={{"model","demo-model"}};opaque.push_back(input);
    input=Input();input["headers"]={{"X-Other","x"}};opaque.push_back(input);
    for(const auto& type:{"text/plain","application/json; charset=latin1","application/json; x=1","application/json; charset = utf-8"}) {
        input=Input();input["headers"]={{"Content-Type",type}};opaque.push_back(input);
    }
    for(auto item:opaque) {item["body"]=std::string(1,char(0xff));const auto result=cred::inspect_http_model(item);CHECK(result.ok&&result.kind==HttpModelKind::Opaque);}
    std::vector<Json> bad;
    input=Input();input.erase("method");bad.push_back(input);
    for(const auto& field:{"method","path","query","headers"}) {input=Input();input[field]=42;bad.push_back(input);}
    input=Input();input["headers"]={{"Content-Type","application/json"},{"content-type","application/json"}};bad.push_back(input);
    input=Input();input["headers"]={{"Accept",42}};bad.push_back(input);
    for(const auto& item:bad) {const auto result=cred::inspect_http_model(item);CHECK(!result.ok&&result.code=="bad_input");}
    input=Input();input["query"]=nullptr;input["headers"]=nullptr;CHECK(cred::inspect_http_model(input).ok);
    input["query"]=Json::object();CHECK(cred::inspect_http_model(input).kind==HttpModelKind::Known);
}
// 同一原始字节与 base64 形式应等价；体积上限和非法编码在解码入口拒绝。
void Decode() {
    for(const auto& body:std::vector<std::string>{"",std::string("a\0b",3),"{ \"model\" : \"demo-model\" }",std::string(1024*1024,'x')}) {
        Json raw={{"body",body}},encoded={{"body_b64",cred::base64_encode(body)}};
        const auto a=cred::decode_service_http_body(raw,1024*1024),b=cred::decode_service_http_body(encoded,1024*1024);
        CHECK(a.ok&&b.ok&&a.body==body&&b.body==body);
        if(!body.empty()) {CHECK(cred::decode_service_http_body(raw,body.size()-1).code=="request_too_large");CHECK(cred::decode_service_http_body(encoded,body.size()-1).code=="request_too_large");}
    }
    for(const auto& item:std::vector<Json>{{{"body",nullptr}},{{"body_b64",nullptr}},Json::object()})CHECK(cred::decode_service_http_body(item,0).ok);
    CHECK(cred::decode_service_http_body({{"body",nullptr},{"body_b64",nullptr}},0).code=="bad_input");
    for(const auto& item:std::vector<Json>{{{"body",42}},{{"body_b64",42}},{{"body",Json::object()}}})CHECK(cred::decode_service_http_body(item,0).code=="bad_input");
    CHECK(cred::decode_service_http_body({{"body_b64",cred::base64_encode(std::string(1024*1024+1,'x'))}},1024*1024).code=="request_too_large");
    CHECK(cred::decode_service_http_body({{"body_b64",std::string(2*1024*1024,'A')+"===="}},1).code=="bad_input");
    CHECK(cred::decode_service_http_body({{"body_b64","AAAA"}},std::numeric_limits<size_t>::max()).ok);
    // 旧 decoder 作为接受规则参考，覆盖全部字节在四个位置的组合。
    for(size_t pos=0;pos<4;++pos)for(int c=0;c<256;++c) {
        std::string text="AAAA";text[pos]=static_cast<char>(c);std::string expected;
        const bool accepted=cred::base64_decode(text,expected);
        const auto result=cred::decode_service_http_body({{"body_b64",text}},100);
        CHECK(result.ok==accepted);if(accepted)CHECK(result.body==expected);else CHECK(result.code=="bad_input");
    }
    for(const auto& text:{"AA==","AB==","AAA=","AAB=","AA=A","A===","AAAA====","AAAAAA==","AAAAAAA=",""}) {
        std::string expected;const bool accepted=cred::base64_decode(text,expected);
        const auto result=cred::decode_service_http_body({{"body_b64",text}},100);
        CHECK(result.ok==accepted);if(accepted)CHECK(result.body==expected);
    }
    auto input=Input(" { \"model\" : \"demo-model\" } ");const auto raw=cred::inspect_http_model(input);
    input["body_b64"]=cred::base64_encode(input["body"].get<std::string>());input.erase("body");
    const auto encoded=cred::inspect_http_model(input);CHECK(raw.ok&&encoded.ok&&raw.model==encoded.model);
}
cred::FolderLoad Placement() {
    cred::FolderLoad load;load.ok=true;cred::FolderFile file;file.contract.file="placements.jsonl";file.contract.identity="placement";
    cred::FolderRow row;row.obj={{"id","p"},{"credential_id","cred"},{"device_id","node"},{"state","present"}};
    file.current_rows.push_back(row);load.files.push_back(file);return load;
}
// 模型证据与 placement/explicit 资源限制组合检查，验证“有绑定”不是全资源通行。
void Binding() {
    const auto known=cred::inspect_http_model(Input()),missing=cred::inspect_http_model(Input("{}"));
    auto other=Input();other["path"]="models";const auto opaque=cred::inspect_http_model(other);
    Json binding={{"scope","explicit"},{"resource_ids",{"cred"}}};cred::FolderLoad empty;const auto present=Placement();
    const auto check=[&](const Json& b,const cred::FolderLoad& load,const cred::HttpModelEvidence& model) {return cred::check_http_binding_limits(b,load,"cred","node",model);};
    CHECK(check(binding,empty,known).code=="placement_denied");
    CHECK(check(binding,present,known).allow);CHECK(check(binding,present,missing).allow);CHECK(check(binding,present,opaque).allow);
    for(const auto& scope:std::vector<Json>{nullptr,42,"", "other"}) {auto b=binding;b["scope"]=scope;CHECK(check(b,empty,known).code=="binding_scope_invalid");}
    auto b=binding;b.erase("scope");CHECK(check(b,empty,known).code=="binding_scope_invalid");
    for(const auto& resources:std::vector<Json>{nullptr,"cred",Json::array(),Json::array({""}),Json::array({"*"}),Json::array({"cred",42}),Json::array({"cred","cred"})}) {
        b=binding;b["resource_ids"]=resources;CHECK(check(b,empty,known).code=="binding_resource_invalid");
    }
    b=binding;b.erase("resource_ids");CHECK(check(b,empty,known).code=="binding_resource_invalid");
    b=binding;b["resource_ids"]={"other"};CHECK(check(b,empty,known).code=="binding_resource_denied");
    for(const auto& models:std::vector<Json>{nullptr,"demo-model",Json::array({""}),Json::array({"*"}),Json::array({"demo-model",42}),Json::array({"demo-model","demo-model"}),Json::array({std::string(161,'x')})}) {
        b=binding;b["models"]=models;CHECK(check(b,empty,known).code=="binding_model_invalid");
    }
    b=binding;b["models"]={"demo-model"};CHECK(check(b,present,known).allow&&check(b,present,known).model_limited);
    CHECK(check(b,empty,missing).code=="binding_model_required");CHECK(check(b,empty,opaque).code=="binding_model_unverifiable");
    b["models"]={"other"};CHECK(check(b,empty,known).code=="binding_model_denied");
    b["scope"]="bad";CHECK(check(b,empty,known).code=="binding_scope_invalid");
    b=binding;b["models"]=Json::array();CHECK(check(b,present,known).allow&&!check(b,present,known).model_limited);
    auto load=Placement();CHECK(check(binding,load,known).allow);
    load.files[0].current_rows[0].obj["state"]="missing";CHECK(check(binding,load,known).code=="placement_denied");
    b=binding;b["scope"]="placed";b.erase("resource_ids");CHECK(check(b,empty,known).code=="placement_denied");
    load=Placement();CHECK(check(b,load,known).allow);
    b["resource_ids"]=Json::array();CHECK(check(b,load,known).allow);
    b["resource_ids"]={"other"};CHECK(check(b,load,known).code=="binding_resource_denied");
    b["resource_ids"]=nullptr;CHECK(check(b,load,known).code=="binding_resource_invalid");
    b=binding;load.files[0].current_rows.clear();CHECK(check(b,load,known).code=="placement_denied");
}
// 构建最终请求后再次改 body/header/method/query，必须发现与原模型证据不一致。
void WireAndBuilder() {
    cred::ServiceApiPolicy policy;policy.scheme="https";policy.host="example.invalid";policy.base_path="/v1";
    policy.auth.model="none";policy.allowed_methods={"POST"};policy.allowed_path_prefixes={"/v1/responses"};policy.allowed_request_headers={"Content-Type","Accept"};
    auto input=Input(" {\"model\":\"demo-model\"} ");input["headers"]={{"Content-Type","application/json"}};
    auto built=cred::build_service_http_request(policy,input,"FAKE","user");CHECK(built.ok&&cred::check_http_model_wire(built.request,input));
    for(const auto& header:std::vector<std::pair<std::string,std::string>>{{"Content-Type","application/json"},{"content-type","text/plain"},{"Accept-Encoding","identity"},{"X-Other","value"}}) {
        auto request=built.request;request.headers.push_back(header);CHECK(!cred::check_http_model_wire(request,input));
    }
    for(const auto& header:{"Authorization","X-Api-Key","Api-Key"}) {
        auto request=built.request;request.headers.emplace_back(header,"FAKE");CHECK(cred::check_http_model_wire(request,input));
    }
    auto request=built.request;request.body="{}";CHECK(!cred::check_http_model_wire(request,input));
    request=built.request;request.method="GET";CHECK(!cred::check_http_model_wire(request,input));
    request=built.request;request.url+="?model=other";CHECK(!cred::check_http_model_wire(request,input));
    request=built.request;request.headers={{"Content-Type","application/json"},{"Accept-Encoding","gzip"}};CHECK(!cred::check_http_model_wire(request,input));
    for(const auto& invalid_stream:std::vector<Json>{nullptr,0,1,"true",Json::array(),Json::object()}){
        auto invalid_input=input;invalid_input["stream"]=invalid_stream;
        const auto rejected=cred::build_service_http_request(policy,invalid_input,"FAKE","user");
        CHECK(!rejected.ok&&rejected.code=="bad_input"&&rejected.message=="stream 必须是布尔值");
    }
    for(bool stream:{false,true}){auto streaming=input;streaming["stream"]=stream;const auto accepted=cred::build_service_http_request(policy,streaming,"FAKE","user");CHECK(accepted.ok&&accepted.request.stream==stream);}
    policy.max_request_bytes=1;
    CHECK(cred::build_service_http_request(policy,input,"FAKE","user").code=="request_too_large");
    auto bad=input;bad["method"]="DELETE";bad["body_b64"]="!";CHECK(cred::build_service_http_request(policy,bad,"FAKE","user").code=="method_not_allowed");
    bad=input;bad["headers"]={{"Unknown","x"}};bad["body_b64"]="!";CHECK(cred::build_service_http_request(policy,bad,"FAKE","user").code=="header_not_allowed");
}
void SharedModelVectors() {
    std::ifstream file(std::filesystem::path(__FILE__).parent_path().parent_path()/"fixtures/reuse-model-vectors.json");
    Json vectors;file>>vectors;
    for(const auto& vector:vectors){
        const auto result=cred::inspect_http_model(Input(vector.at("body")));
        CHECK(result.ok==vector.at("cppOk").get<bool>());
        if(result.ok)CHECK(result.kind==(vector.at("cppKind")=="Known"?cred::HttpModelKind::Known:cred::HttpModelKind::Missing));
    }
}

}
int main() {SharedModelVectors();Inspect();Decode();Binding();WireAndBuilder();std::cout<<checks<<" checks, "<<failures<<" failures\n";return failures?1:0;}
