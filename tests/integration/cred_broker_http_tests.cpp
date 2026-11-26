// Broker HTTP 的 F1/F2 合成集成：真实入口/签名/目录策略配合 FakeTransport 与 FakeSink。
// F2 覆盖模型证据、重复键、binding 资源/scope、grant 及最终 wire gate；F1 覆盖流脱敏和终态失败。
// 传输替身记录请求且不会连接 HTTPS；main 当前没有调用末尾 SocketRequest 辅助，不代表真实网络验收。
// 审计写本测试临时根，main 正常结束清理；所有协议秘密均为夹具哨兵，断言不应回显其内容。
// 通用 http.request 以 fake transport 测试；夹具全为虚构凭证，当前 main 不发真实 HTTP 请求。

#include <filesystem>
#include <functional>
#include <stdexcept>
#include <fstream>
#include <iostream>
#include <string>
#include <sstream>
#include <vector>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>
#include <windows.h>

#include <nlohmann/json.hpp>

#include "pipeline/L3_3-Proxy/L4_3_2-Broker.h"
#include "pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.h"
#include "pipeline/L2-Common/L2_1-FolderSupport.h"
#include "pipeline/L3_3-Proxy/L4_3_2-WinHttpTransport.h"
#include "pipeline/L3_3-Proxy/L4_3_1-ServiceApi.h"
#include "pipeline/L3_2-Permissions/L4_2_1-Grants.h"
#include "pipeline/L2-Common/L2_1-AuditView.h"

namespace {

int g_failures = 0;
std::filesystem::path g_root;

#define CHECK(condition)                                                     \
    do {                                                                     \
        if (!(condition)) {                                                  \
            std::cerr << "FAIL " << __FILE__ << ":" << __LINE__ << "  "      \
                      << #condition << "\n";                                 \
            ++g_failures;                                                    \
        }                                                                    \
    } while (0)

void write_text(const std::filesystem::path& path, const std::string& text) {
    std::filesystem::create_directories(path.parent_path());
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    out << text;
}

void write_contract(const std::filesystem::path& folder,
                    const std::string& file, const std::string& label,
                    const std::string& identity,
                    const std::vector<std::string>& secrets = {},
                    const nlohmann::json& auth = nullptr) {
    nlohmann::ordered_json c;
    c["v"] = 1;
    c["kind"] = "folder-contract";
    c["file"] = file;
    c["label"] = label;
    c["identity"] = identity;
    c["key_fields"] = {"id"};
    c["secret_fields"] = secrets;
    c["hidden_fields"] = {"v", "entity", "op", "origin"};
    c["readonly_fields"] = {"created", "updated_ts", "rev"};
    if (!auth.is_null()) c["auth"] = auth;
    std::ofstream out(folder / "folder-contract.jsonl",
                      std::ios::binary | std::ios::app);
    out << c.dump() << "\n";
}

// 每组重建当前 auth_model 的目录，关联身份/binding/placement 确保测试到达目标阶段而非早期配置失败。
std::filesystem::path make_folder(const std::string& auth_model,
                                  const std::string& auth_header,
                                  const std::string& auth_scheme,
                                  const std::string& query_param,
                                  const std::string& username,
                                  const std::string& path_prefix,
                                  const std::string& secret) {
    const std::filesystem::path folder = g_root / ("http-" + auth_model);
    std::error_code ec;
    std::filesystem::remove_all(folder, ec);
    std::filesystem::create_directories(folder, ec);
    write_contract(folder, "services.jsonl", "Services", "service");
    write_contract(folder, "credentials.jsonl", "Credentials", "credential",
                   {"secret"},
                   {{"host_field", "host"},
                    {"username_field", "username"},
                    {"secret_field", "secret"}});
    write_contract(folder, "placements.jsonl", "Placements", "placement");
    write_contract(folder, "ai-identities.jsonl", "AI", "ai-identity",
                   {"auth_key"});
    write_contract(folder, "ai-bindings.jsonl", "Bindings", "ai-binding",
                   {"auth_key"});
    write_contract(folder, "devices.jsonl", "Devices", "device");

    nlohmann::json api;
    api["endpoint_id"] = "ep-glm";
    api["auth"] = {{"model", auth_model}};
    if (!auth_header.empty()) api["auth"]["header"] = auth_header;
    if (!auth_scheme.empty()) api["auth"]["scheme"] = auth_scheme;
    if (!query_param.empty()) api["auth"]["query_param"] = query_param;
    api["allowed_methods"] = {"POST", "GET"};
    api["allowed_path_prefixes"] = {path_prefix};
    api["allowed_request_headers"] = {"Content-Type", "Accept"};
    api["max_request_bytes"] = 1024;
    api["max_response_bytes"] = 4096;
    api["timeout_seconds"] = 5;

    nlohmann::json service = {
        {"id", "svc-glm"},
        {"name", "GLM"},
        {"kind", "ai"},
        {"category", "ai"},
        {"api", api},
        {"network",
         {{"endpoints",
           {{{"id", "ep-glm"},
             {"kind", "url"},
             {"label", "API"},
             {"url", "https://api.example.com/v1"},
             {"host", "api.example.com"},
             {"scheme", "https"},
             {"port", 443}}}}}},
        {"state", "active"},
        {"rev", 1},
        {"op", "create"}};
    nlohmann::json credential = {
        {"id", "cred-glm"},
        {"kind", "api_key"},
        {"service_id", "svc-glm"},
        {"host", "api.example.com"},
        {"username", username},
        {"secret", secret},
        {"state", "active"},
        {"rev", 1},
        {"op", "create"}};
    nlohmann::json placement = {
        {"id", "pl-glm"},
        {"credential_id", "cred-glm"},
        {"device_id", "node-1"},
        {"usable_on", {"node-1"}},
        {"backup_only", nlohmann::json::array()},
        {"state", "present"},
        {"rev", 1},
        {"op", "create"}};
    nlohmann::json identity = {
        {"id", "ai-glm"},
        {"name", "AI GLM"},
        {"state", "active"},
        {"allowed_devices", {"node-1"}},
        {"capabilities", {"proxy_exec"}},
        {"auth_key", "FAKE-AUTH-KEY-9137"},
        {"rev", 1},
        {"op", "create"}};
    nlohmann::json binding = {
        {"id", "bind-glm"},
        {"ai_id", "ai-glm"},
        {"device_id", "node-1"},
        {"run_id", "glm-run-1"},
        {"profile", "use_only"},
        {"scope", "explicit"},
        {"resource_ids", {"cred-glm"}},
        {"operation_ids", {"http.request"}},
        {"expires_at", "2027-12-31T00:00:00Z"},
        {"state", "active"},
        {"rev", 1},
        {"op", "create"}};
    nlohmann::json device = {
        {"id", "node-1"}, {"name", "node-1"}, {"state", "active"},
        {"rev", 1}, {"op", "create"}};

    write_text(folder / "services.jsonl", service.dump() + "\n");
    write_text(folder / "credentials.jsonl", credential.dump() + "\n");
    write_text(folder / "placements.jsonl", placement.dump() + "\n");
    write_text(folder / "ai-identities.jsonl", identity.dump() + "\n");
    write_text(folder / "ai-bindings.jsonl", binding.dump() + "\n");
    write_text(folder / "devices.jsonl", device.dump() + "\n");
    return folder;
}

nlohmann::json make_grant() {
    return nlohmann::json{
        {"schema_version", 1},
        {"event_id", "e1"},
        {"id", "g1"},
        {"rev", 1},
        {"prev_event_id", nullptr},
        {"op", "issue"},
        {"authority_id", "taishi"},
        {"authority_epoch", 1},
        {"subject_type", "ai"},
        {"subject_id", "ai-glm"},
        {"run_id", "glm-run-1"},
        {"execution_node_id", "node-1"},
        {"resource_type", "credential"},
        {"resource_id", "cred-glm"},
        {"actions", {"proxy_exec"}},
        {"constraints",
         {
          {"operation_ids", {"http.request"}}}},
        {"issued_by", {{"subject_type", "human"}, {"subject_id", "idn-player"}}},
        {"issued_at", "2026-11-13T00:00:00Z"},
        {"not_before", "2026-11-13T00:00:00Z"},
        {"expires_at", "2027-12-31T00:00:00Z"},
        {"state", "active"},
        {"reason", "http test"}};
}

nlohmann::json base_request(const std::string& request_id = "req-http-1") {
    return {
        {"request_id", request_id},
        {"run_id", "glm-run-1"},
        {"subject_type", "ai"},
        {"subject_id", "ai-glm"},
        {"execution_node_id", "node-1"},
        {"resource_type", "credential"},
        {"resource_id", "cred-glm"},
        {"action", "proxy_exec"},
        {"operation_id", "http.request"},
        {"resource_revision", "1"},
        {"input", nlohmann::json::object()}};
}

nlohmann::json sign_request(nlohmann::json request, const std::string& nonce) {
    int64_t timestamp = 0;
    CHECK(cred::parse_utc_rfc3339("2026-11-13T12:00:00Z", timestamp));
    request["auth"] = {{"version", 1},
                       {"timestamp", timestamp},
                       {"nonce", nonce},
                       {"audience", "CredLedgerBroker"}};
    std::string proof;
    std::string error;
    CHECK(cred::hmac_sha256_hex("FAKE-AUTH-KEY-9137",
                                cred::broker_auth_message(request), proof,
                                error));
    request["auth"]["proof"] = proof;
    return request;
}

// 同步模拟响应头/块/异常/超限并记录 sends；拒绝路径必须 sends=0，不能只检查返回码。
class FakeTransport : public cred::HttpTransport {
public:
    cred::HttpRequestSpec request;
    int sends = 0;
    int status = 200;
    std::vector<std::pair<std::string, std::string>> headers = {
        {"Content-Type", "application/json"}, {"X-Request-Id", "rid-1"}};
    std::vector<std::string> chunks = {"{\"ok\":true}"};
    bool fail = false;
    bool truncated = false;
    cred::HttpTransportError failure;
    std::function<bool(const cred::HttpHeadSink&,const cred::HttpChunkSink&,cred::HttpResponseHead&,cred::HttpTransportError&,bool&)> script;

    bool Send(const cred::HttpRequestSpec& spec,
              const cred::HttpHeadSink& head_sink,
              const cred::HttpChunkSink& chunk_sink,
              cred::HttpResponseHead& head, cred::HttpTransportError& error,
              bool& was_truncated) override {
        ++sends;
        request = spec;
        head.status = status;
        head.headers = headers;
        if(script)return script(head_sink,chunk_sink,head,error,was_truncated);
        if (head_sink && !head_sink(head)) return false;
        for (const std::string& chunk : chunks) {
            if (!chunk_sink(chunk.data(), chunk.size())) return false;
        }
        was_truncated = truncated;
        if (fail) {
            error = failure;
            return false;
        }
        return true;
    }
};

// 保存已接受帧并记录所有尝试，支持指定阶段 false/抛错，观察失败后是否错误重试。
class FakeSink : public cred::BrokerStreamSink {
public:
    std::vector<nlohmann::ordered_json> frames;
    std::string fail_type;int fail_chunk=1,seen_chunks=0,attempts=0,after_failure=0;
    bool throw_failure=false,failed=false;
    std::vector<nlohmann::ordered_json> attempted;
    bool Write(const nlohmann::ordered_json& message) override {
        ++attempts;if(failed)++after_failure;attempted.push_back(message);
        const auto type=message.value("type","");if(type=="chunk")++seen_chunks;
        if(type==fail_type&&(type!="chunk"||seen_chunks==fail_chunk)){
            failed=true;if(throw_failure)throw std::runtime_error("SYNTHETIC-SINK-ERROR");return false;
        }
        frames.push_back(message);
        return true;
    }
};

nlohmann::ordered_json handle_http(const std::filesystem::path& folder,
                                   FakeTransport& transport,
                                   nlohmann::json request,
                                   cred::BrokerAuthState& state,
                                   const std::string& now =
                                       "2026-11-13T12:00:00Z") {
    const std::filesystem::path grants =
        folder.parent_path() / (folder.filename().string() + ".grants.jsonl");
    std::ofstream out(grants, std::ios::binary | std::ios::trunc);
    out << make_grant().dump() << "\n";
    out.close();
    cred::BrokerConfig config;
    config.grants = grants;
    config.folder = folder;
    config.authority_id = "taishi";
    config.authority_epoch = 1;
    config.require_run_auth = true;
    config.http_transport = &transport;
    return cred::handle_broker_request(config, request, now, state);
}

nlohmann::ordered_json handle_http_stream(const std::filesystem::path& folder,
                                          FakeTransport& transport,
                                          nlohmann::json request,
                                          cred::BrokerAuthState& state,
                                          FakeSink& sink,
                                          const std::string& now =
                                              "2026-11-13T12:00:00Z") {
    const std::filesystem::path grants =
        folder.parent_path() / (folder.filename().string() + ".grants.jsonl");
    std::ofstream out(grants, std::ios::binary | std::ios::trunc);
    out << make_grant().dump() << "\n";
    out.close();
    cred::BrokerConfig config;
    config.grants = grants;
    config.folder = folder;
    config.authority_id = "taishi";
    config.authority_epoch = 1;
    config.require_run_auth = true;
    config.http_transport = &transport;
    return cred::handle_broker_request_stream(config, request, now, state, sink);
}

bool HasHeader(const cred::HttpRequestSpec& request, const std::string& name,
               const std::string& value) {
    for (const auto& header : request.headers) {
        if (header.first == name && header.second == value) return true;
    }
    return false;
}


nlohmann::json read_row(const std::filesystem::path& path) {
    std::ifstream in(path); nlohmann::json row; in >> row; return row;
}

nlohmann::ordered_json call_f2(const std::filesystem::path& folder,
    FakeTransport& transport, nlohmann::json request, cred::BrokerAuthState& state,
    const std::vector<nlohmann::json>& grants, FakeSink& sink, bool broken_grants=false) {
    const auto path=folder.parent_path()/"synthetic-f2-grants.jsonl";
    std::string text;for(const auto& grant:grants)text+=grant.dump()+"\n";
    write_text(path,broken_grants?"INVALID-SYNTHETIC-GRANTS\n":text);
    cred::BrokerConfig config;config.folder=folder;config.grants=path;
    config.authority_id="taishi";config.require_run_auth=true;config.http_transport=&transport;
    return cred::handle_broker_request_stream(config,request,"2026-11-13T12:00:00Z",state,sink);
}

// 保留提取前的固定语义：正常请求 body 字节不变，模型/资源上限拒绝不能进入传输。
void test_f2_original_regressions() {
    for(int scenario=0;scenario<3;++scenario) {
        const auto folder=make_folder("bearer","","","","","/v1/chat/completions","FAKE-API-KEY-9137");
        auto binding=read_row(folder/"ai-bindings.jsonl");auto grant=make_grant();
        if(scenario==0)grant["constraints"]["models"]={"demo-model"};
        if(scenario==1)binding["models"]={"other-model"};
        if(scenario==2)binding["resource_ids"]=nlohmann::json::array();
        write_text(folder/"ai-bindings.jsonl",binding.dump()+"\n");
        auto request=base_request();request["input"]={{"method","POST"},{"path","chat/completions"},{"body","{ \"model\": \"demo-model\" }"}};
        request=sign_request(request,"nonce-f2-original-0001");const auto original=request.dump();
        FakeTransport transport;FakeSink sink;cred::BrokerAuthState state;
        const auto response=call_f2(folder,transport,request,state,{grant},sink);
        std::cout<<"F2 original "<<scenario<<": code="<<response.value("code","")<<" sends="<<transport.sends<<"\n";
        CHECK(request.dump()==original);
        if(scenario==0) {
            CHECK(response.value("allow",false));CHECK(transport.sends==1);
            CHECK(transport.request.body==request["input"]["body"]);
            CHECK(HasHeader(transport.request,"Content-Type","application/json"));
        } else {
            CHECK(response.value("code","")==(scenario==1?"binding_model_denied":"binding_resource_invalid"));
            CHECK(transport.sends==0);CHECK(sink.frames.empty());
            CHECK(!response.contains("grant_id"));CHECK(!response.contains("event_id"));
        }
    }
}


// 每个变异重写 binding/service 并用唯一 request/nonce 签名；bad_input、策略拒绝和 grant 拒绝不可混为一类。
void test_f2_contract() {
    using Json=nlohmann::json;
    const auto folder=make_folder("bearer","","","","","/v1","FAKE-API-KEY-9137");
    const auto binding=read_row(folder/"ai-bindings.jsonl");
    const auto service=read_row(folder/"services.jsonl");
    const auto device=read_row(folder/"devices.jsonl");
    const auto placement=read_row(folder/"placements.jsonl");
    const Json good_input={{"method","POST"},{"path","responses"},{"body"," { \"model\" : \"demo-model\" } "}};
    int sequence=0;
    auto test=[&](Json input,Json selected_binding,std::vector<Json> grants,const std::string& expected,
                  Json selected_service, bool broken=false,bool tamper=false,
                  const std::string& extra_binding="",const std::string& node="node-1") {
        write_text(folder/"ai-bindings.jsonl",selected_binding.dump()+"\n"+extra_binding);
        write_text(folder/"services.jsonl",selected_service.dump()+"\n");
        auto request=base_request("req-f2-"+std::to_string(++sequence));request["input"]=input;request["execution_node_id"]=node;
        request=sign_request(request,"nonce-f2-contract-"+std::to_string(sequence));
        if(tamper)request["input"]["body"]="{\"model\":\"tampered\"}";
        const auto signed_before=request.dump();
        FakeTransport transport;FakeSink sink;cred::BrokerAuthState state;
        const auto result=call_f2(folder,transport,request,state,grants,sink,broken);
        if(result.value("code","")!=expected)std::cerr<<"F2 case "<<sequence<<" expected "<<expected<<" got "<<result.value("code","")<<"\n";
        CHECK(result.value("code","")==expected);CHECK(request.dump()==signed_before);
        CHECK(result.value("exit_code",-1)==(expected=="allow"?0:(expected=="default_deny"?11:13)));
        CHECK(transport.sends==(expected=="allow"?1:0));CHECK(sink.frames.empty());
        CHECK(result.dump().find("MODEL-SENTINEL") == std::string::npos);
        if(expected=="allow") {
            auto body=cred::decode_service_http_body(input,1024*1024);CHECK(body.ok&&transport.request.body==body.body);
            CHECK(result.value("grant_id","")=="g1"||result.value("grant_id","")=="g2");
        } else if(expected.rfind("binding_",0)==0||expected=="http_model_invalid"||expected=="placement_denied") {
            CHECK(!result.contains("grant_id"));CHECK(!result.contains("event_id"));
        }
        // 策略拒绝已经消费 nonce/request；重试必须由原认证层识别重放。
        if(expected=="binding_model_denied"||expected=="binding_resource_invalid"||expected=="http_model_invalid"||expected=="http_model_unverifiable") {
            const auto replay=call_f2(folder,transport,request,state,grants,sink,broken);
            CHECK(replay.value("code","")=="replay");CHECK(transport.sends==0);
        }
        return result;
    };
    auto grant=make_grant();auto limited=grant;limited["constraints"]["models"]={"demo-model"};
    auto b=binding;b["models"]={"demo-model"};
    test(good_input,b,{limited},"allow",service);
    auto input=good_input;input["body_b64"]=cred::base64_encode(input["body"].get<std::string>());input.erase("body");
    test(input,b,{limited},"allow",service);
    input["body"]="{}";test(input,b,{limited},"bad_input",service);
    input=good_input;input["body_b64"]="AAAA!";input.erase("body");test(input,b,{limited},"bad_input",service);
    input=good_input;input["body"]=42;test(input,b,{limited},"bad_input",service);
    input=good_input;input["body"]=nullptr;test(input,b,{limited},"binding_model_required",service);
    for(const auto& path:{"responses","chat/completions","completions","embeddings"}) {
        input=good_input;input["path"]=path;input["method"]="post";
        test(input,b,{limited},"allow",service);
    }
    input=good_input;input["headers"]={{"content-TYPE"," Application/JSON ; charset=UTF-8 "}};
    test(input,b,{limited},"allow",service);
    test(good_input,b,{limited},"auth_proof_invalid",service,false,true);
    b["models"]={"other-model"};test(good_input,b,{grant},"binding_model_denied",service);
    b["scope"]="bad";test(good_input,b,{grant},"binding_scope_invalid",service);
    b=binding;b["models"]={"demo-model"};input=good_input;input["body"]="{}";
    test(input,b,{grant},"binding_model_required",service);
    test(input,binding,{limited},"constraint_model",service);
    test(input,binding,{grant},"allow",service);
    for(const auto& body:std::vector<std::string>{"{MODEL-SENTINEL",R"({"model":null})",R"({"model":""})",R"({"model":"MODEL-SENTINEL?"})",
        R"({"model":"demo-model","model":"demo-model"})",R"({"model":"demo-model","x":{"a":1,"a":2}})",
        R"({"model":"demo-model","mo\u0064el":"demo-model"})","null","[]",std::string("{\"x\":\"")+char(0xff)+"\"}"}) {
        input=good_input;input.erase("body");input["body_b64"]=cred::base64_encode(body);test(input,binding,{grant},"http_model_invalid",service);
    }
    input=good_input;input["body"]="{MODEL-SENTINEL";
    test(input,binding,{grant},"http_model_invalid",service,true);
    input=good_input;input["headers"]={{"Content-Type","application/json"},{"content-type","application/json"}};
    test(input,b,{grant},"bad_input",service);
    input=good_input;input["headers"]={{"Accept",42}};test(input,b,{grant},"bad_input",service);
    for(const auto& path:{"responses/","models","unknown"}) {
        input=good_input;input["path"]=path;
        test(input,b,{grant},"binding_model_unverifiable",service);
        test(input,binding,{limited},"constraint_model",service);
        test(input,binding,{grant},"allow",service);
    }
// 不透明请求只有在没有模型限制时才能按通用 API 能力处理；有限模型必须可从请求字节验证。
    std::vector<Json> opaque;
    input=good_input;input["method"]="GET";input["path"]="models";input["body"]="";opaque.push_back(input);
    input=good_input;input["headers"]={{"Content-Type","application/octet-stream"}};input["body"]=std::string("a\0b",3);opaque.push_back(input);
    input=good_input;input["query"]={{"model","other"}};opaque.push_back(input);
    for(const auto& item:opaque) {
        test(item,b,{grant},"binding_model_unverifiable",service);
        test(item,binding,{limited},"constraint_model",service);
        test(item,binding,{grant},"allow",service);
    }
    auto second=grant;second["id"]="g2";second["event_id"]="e2";
    auto result=test(opaque[0],binding,{limited,second},"allow",service);CHECK(result.value("grant_id","")=="g2"&&result.value("event_id","")=="e2");
    auto wrong_model=limited;wrong_model["constraints"]["models"]={"other"};
    second=limited;second["id"]="g2";second["event_id"]="e2";second["constraints"]["operation_ids"]={"mock.status"};
    result=test(good_input,binding,{wrong_model,second},"constraint_operation",service);CHECK(result.value("grant_id","")=="g2"&&result.value("event_id","")=="e2");
    input=good_input;input["model"]="demo-model";test(input,binding,{grant},"bad_input",service);
    auto custom_service=service;custom_service["api"]["allowed_request_headers"].push_back("X-Other");
    input=good_input;input["headers"]={{"X-Other","value"}};
    test(input,b,{grant},"binding_model_unverifiable",custom_service);
    test(input,binding,{limited},"constraint_model",custom_service);
    test(input,binding,{grant},"allow",custom_service);
    // 任一模型上限都要求最终 wire gate；不限模型保留通用认证能力。
    for(const Json auth:std::vector<Json>{
        {{"model","query"},{"query_param","model"}},
        {{"model","header"},{"header","Content-Type"},{"scheme",""}},
        {{"model","header"},{"header","content-type"},{"scheme",""}},
        {{"model","header"},{"header","Accept-Encoding"},{"scheme",""}},
        {{"model","header"},{"header","X-Custom-Auth"},{"scheme",""}}}) {
        auto svc=service;svc["api"]["auth"]=auth;
        test(good_input,b,{grant},"http_model_unverifiable",svc);
        test(good_input,binding,{limited},"http_model_unverifiable",svc);
        test(good_input,binding,{grant},"allow",svc);
    }
    for(const Json auth:std::vector<Json>{{{"model","bearer"}},{{"model","header"},{"header","x-api-key"}},
        {{"model","header"},{"header","Api-Key"}},{{"model","basic"},{"header","Authorization"}}}) {
        auto svc=service;svc["api"]["auth"]=auth;
        auto credential=read_row(folder/"credentials.jsonl");credential["username"]="synthetic-user";
        write_text(folder/"credentials.jsonl",credential.dump()+"\n");
        test(good_input,b,{limited},"allow",svc);
    }
    auto small=service;small["api"]["max_request_bytes"]=1;
    test(good_input,b,{limited},"request_too_large",small);
    auto no_header=service;no_header["api"]["allowed_request_headers"]={"Accept"};
    test(good_input,b,{limited},"header_not_allowed",no_header);
    // malformed/缺省 scope 与资源元素；认证层更早拒绝的仍保留原 code。
    for(const auto& scope:std::vector<Json>{nullptr,42,"other"}) {auto bad=binding;bad["scope"]=scope;test(good_input,bad,{grant},"binding_scope_invalid",service);}
    auto bad=binding;bad.erase("scope");test(good_input,bad,{grant},"binding_scope_invalid",service);
    for(const auto& ids:std::vector<Json>{nullptr,42,Json::array(),Json::array({""}),Json::array({"cred-glm",42}),Json::array({"cred-glm","cred-glm"})}) {
        bad=binding;bad["resource_ids"]=ids;test(good_input,bad,{grant},"binding_resource_invalid",service);
    }
    bad=binding;bad.erase("resource_ids");test(good_input,bad,{grant},"binding_resource_invalid",service);
    bad=binding;bad["resource_ids"]={"other"};test(good_input,bad,{grant},"binding_resource_denied",service);
    bad=binding;bad["resource_ids"]={"*"};test(good_input,bad,{grant},"binding_resource_denied",service);
    for(const auto& models:std::vector<Json>{nullptr,42,Json::array({"*"}),Json::array({"demo-model","demo-model"}),Json::array({"demo-model",42})}) {
        bad=binding;bad["models"]=models;test(good_input,bad,{grant},"binding_model_invalid",service);
    }
    bad=binding;bad["scope"]="placed";bad.erase("resource_ids");test(good_input,bad,{grant},"allow",service);
    bad["resource_ids"]={"other"};test(good_input,bad,{grant},"binding_resource_denied",service);
    bad.erase("resource_ids");auto denied_placement=placement;denied_placement["state"]="missing";
    write_text(folder/"placements.jsonl",denied_placement.dump()+"\n");test(good_input,bad,{grant},"placement_denied",service);
    write_text(folder/"placements.jsonl",placement.dump()+"\n");
    // 缺少 placement 文件/契约时拒绝执行；不再保留旧数据兼容旁路。
    std::ifstream contracts(folder/"folder-contract.jsonl");std::string line,without_placement;
    while(std::getline(contracts,line))if(Json::parse(line).value("file","")!="placements.jsonl")without_placement+=line+"\n";
    contracts.close();std::ifstream original_contracts(folder/"folder-contract.jsonl");std::string all_contracts((std::istreambuf_iterator<char>(original_contracts)),{});original_contracts.close();
    std::filesystem::remove(folder/"placements.jsonl");write_text(folder/"folder-contract.jsonl",without_placement);
    test(good_input,bad,{grant},"placement_denied",service);test(good_input,binding,{grant},"placement_denied",service);
    write_text(folder/"folder-contract.jsonl",all_contracts);write_text(folder/"placements.jsonl",placement.dump()+"\n");
    // 已选 binding 之外的宽松但不匹配 run 行不得成为后备。
    auto loose=binding;loose["id"]="loose";loose["run_id"]="other-run";bad=binding;bad["models"]={"other"};
    test(good_input,bad,{grant},"binding_model_denied",service,false,false,loose.dump()+"\n");
    loose=binding;loose["id"]="duplicate";
    test(good_input,binding,{grant},"auth_ambiguous",service,false,false,loose.dump()+"\n");
    bad=binding;bad["state"]="inactive";test(good_input,bad,{grant},"auth_binding_inactive",service);
    bad=binding;bad["expires_at"]="2020-01-01T00:00:00Z";test(good_input,bad,{grant},"run_expired",service);
    bad=binding;bad["run_id"]="other";test(good_input,bad,{grant},"run_mismatch",service);
    bad=binding;bad["device_id"]="other";test(good_input,bad,{grant},"device_not_allowed",service);
    bad=binding;bad["ai_id"]="other";test(good_input,bad,{grant},"auth_binding_missing",service);
    // 顺序：认证失败先于模型，模型语法先于 scope，scope 先于 grant 文件。
    input=good_input;input["body"]="{MODEL-SENTINEL";
    test(input,binding,{grant},"auth_proof_invalid",service,false,true);
    bad=binding;bad["scope"]="bad";
    test(input,bad,{grant},"http_model_invalid",service,true);
    test(good_input,bad,{grant},"binding_scope_invalid",service,true);
    // HTTP resource 类型提前拒绝；认证成功后仍保留 replay state。
    write_text(folder/"ai-bindings.jsonl",binding.dump()+"\n");
    write_text(folder/"services.jsonl",service.dump()+"\n");
    auto unsupported=base_request("req-f2-unsupported");unsupported["resource_type"]="app";unsupported["input"]=good_input;
    unsupported=sign_request(unsupported,"nonce-f2-unsupported-01");
    FakeTransport unused_transport;FakeSink unused_sink;cred::BrokerAuthState unsupported_state;
    auto rejected=call_f2(folder,unused_transport,unsupported,unsupported_state,{grant},unused_sink,true);
    CHECK(rejected.value("code","")=="resource_not_supported"&&unused_transport.sends==0&&unused_sink.frames.empty());
    CHECK(!rejected.contains("grant_id"));
    CHECK(call_f2(folder,unused_transport,unsupported,unsupported_state,{grant},unused_sink,true).value("code","")=="replay");
    // 身份签名消息上限保持 1 MiB；该边界早于 body 预检，不能假报集成已到达。
    // 顶层 model 不属于线协议，不能替代签名正文。
    auto extra_field=base_request("req-f2-extra-model");extra_field["input"]=good_input;extra_field["model"]="demo-model";
    extra_field=sign_request(extra_field,"nonce-f2-extra-model");cred::BrokerAuthState extra_state;
    CHECK(call_f2(folder,unused_transport,extra_field,extra_state,{grant},unused_sink).value("code","")=="usage");
    CHECK(unused_transport.sends==0&&unused_sink.frames.empty());
    // 有限模型流在 wire gate 之前不写帧，成功路径继续使用 F1 脱敏。
    auto query_service=service;query_service["api"]["auth"]={{"model","query"},{"query_param","model"}};
    write_text(folder/"services.jsonl",query_service.dump()+"\n");
    auto stream=base_request("req-f2-stream-wire");stream["input"]=good_input;stream["input"]["stream"]=true;
    stream=sign_request(stream,"nonce-f2-stream-wire");cred::BrokerAuthState stream_state;
    auto stream_result=call_f2(folder,unused_transport,stream,stream_state,{limited},unused_sink);
    CHECK(stream_result.value("code","")=="http_model_unverifiable"&&unused_transport.sends==0&&unused_sink.frames.empty());
    write_text(folder/"services.jsonl",service.dump()+"\n");
    stream["request_id"]="req-f2-stream-good";stream=sign_request(stream,"nonce-f2-stream-good");
    unused_transport.chunks={"prefix FAKE-API-","KEY-9137 suffix"};
    stream_result=call_f2(folder,unused_transport,stream,stream_state,{limited},unused_sink);
    CHECK(stream_result.value("code","")=="stream_ok"&&unused_transport.sends==1);
    CHECK(!unused_sink.frames.empty()&&unused_sink.frames.front().value("type","")=="start"&&unused_sink.frames.back().value("type","")=="end");
    std::string decoded_stream;
    for(const auto& frame:unused_sink.frames)if(frame.value("type","")=="chunk") {
        std::string bytes;CHECK(cred::base64_decode(frame.value("data",""),bytes));decoded_stream+=bytes;
    }
    CHECK(decoded_stream=="prefix *** suffix");
    auto huge=base_request("req-f2-large");huge["input"]=good_input;huge["input"]["body"]=std::string(1024*1024,'x');
    int64_t timestamp=0;CHECK(cred::parse_utc_rfc3339("2026-11-13T12:00:00Z",timestamp));
    huge["auth"]={{"version",1},{"timestamp",timestamp},{"nonce","nonce-f2-large-0001"},{"audience","CredLedgerBroker"}};
    std::string proof,sign_error;CHECK(!cred::hmac_sha256_hex("FAKE-AUTH-KEY-9137",cred::broker_auth_message(huge),proof,sign_error));
    std::cout<<"F2 contract scenarios: "<<sequence<<"\n";
    // 新策略错误不应将未验证 model 正文写入合成审计。
    for(const auto& entry:std::filesystem::recursive_directory_iterator(g_root/"audit"))if(entry.is_regular_file()) {
        std::ifstream in(entry.path(),std::ios::binary);const std::string text((std::istreambuf_iterator<char>(in)),{});
        CHECK(text.find("MODEL-SENTINEL")==std::string::npos);
    }
}

void test_bearer_and_path() {
    const auto folder = make_folder("bearer", "", "", "", "", "/v1/chat/completions",
                                    "FAKE-API-KEY-9137");
    FakeTransport transport;
    cred::BrokerAuthState state;
    nlohmann::json request = base_request();
    request["input"] = {{"method", "POST"},
                        {"path", "chat/completions"},
                        {"headers", {{"Content-Type", "application/json"}}},
                        {"body", "{\"x\":1}"}};
    request = sign_request(request, "nonce-http-bearer-0001");
    const nlohmann::ordered_json response =
        handle_http(folder, transport, request, state);
    CHECK(response["allow"] == true);
    CHECK(response["output"]["status"] == 200);
    CHECK(transport.request.url ==
          "https://api.example.com/v1/chat/completions");
    CHECK(HasHeader(transport.request, "Authorization",
                    "Bearer FAKE-API-KEY-9137"));
    CHECK(transport.request.body == "{\"x\":1}");
    CHECK(response.dump().find("FAKE-API-KEY-9137") == std::string::npos);
}

// 分别核对 bearer/header/query/basic 的实际发送字段，不能只看策略 parse 成功。
void test_auth_models() {
    {
        const auto folder = make_folder("header", "x-api-key", "", "", "",
                                        "/v1/models", "FAKE-API-KEY-9137");
        FakeTransport transport;
        cred::BrokerAuthState state;
        nlohmann::json request = base_request("req-http-header");
        request["input"] = {{"method", "GET"}, {"path", "models"}};
        request = sign_request(request, "nonce-http-header-0001");
        const auto response = handle_http(folder, transport, request, state);
        CHECK(response["allow"] == true);
        CHECK(HasHeader(transport.request, "x-api-key", "FAKE-API-KEY-9137"));
    }
    {
        const auto folder = make_folder("query", "", "", "key", "",
                                        "/v1/models", "FAKE-API-KEY-9137");
        FakeTransport transport;
        cred::BrokerAuthState state;
        nlohmann::json request = base_request("req-http-query");
        request["input"] = {{"method", "GET"}, {"path", "models"}};
        request = sign_request(request, "nonce-http-query-0001");
        const auto response = handle_http(folder, transport, request, state);
        CHECK(response["allow"] == true);
        CHECK(transport.request.url.find("key=FAKE-API-KEY-9137") !=
              std::string::npos);
    }
    {
        const auto folder = make_folder("basic", "", "", "", "demo-user",
                                        "/v1/models", "FAKE-API-KEY-9137");
        FakeTransport transport;
        cred::BrokerAuthState state;
        nlohmann::json request = base_request("req-http-basic");
        request["input"] = {{"method", "GET"}, {"path", "models"}};
        request = sign_request(request, "nonce-http-basic-0001");
        const auto response = handle_http(folder, transport, request, state);
        CHECK(response["allow"] == true);
        CHECK(HasHeader(transport.request, "Authorization",
                        "Basic ZGVtby11c2VyOkZBS0UtQVBJLUtFWS05MTM3"));
    }
}

void test_validation_and_redaction() {
    const auto folder = make_folder("bearer", "", "", "", "",
                                    "/v1/chat/completions", "FAKE-API-KEY-9137");
    {
        FakeTransport transport;
        cred::BrokerAuthState state;
        nlohmann::json request = base_request("req-http-path");
        request["input"] = {{"method", "POST"}, {"path", "../chat/completions"}};
        request = sign_request(request, "nonce-http-path-0001");
        const auto response = handle_http(folder, transport, request, state);
        CHECK(response["allow"] == false);
        CHECK(response["code"] == "bad_input");
    }
    {
        FakeTransport transport;
        cred::BrokerAuthState state;
        nlohmann::json request = base_request("req-http-method");
        request["input"] = {{"method", "DELETE"}, {"path", "chat/completions"}};
        request = sign_request(request, "nonce-http-method-0001");
        const auto response = handle_http(folder, transport, request, state);
        CHECK(response["allow"] == false);
        CHECK(response["code"] == "method_not_allowed");
    }
    {
        FakeTransport transport;
        cred::BrokerAuthState state;
        nlohmann::json request = base_request("req-http-header");
        request["input"] = {{"method", "POST"},
                            {"path", "chat/completions"},
                            {"headers", {{"Authorization", "x"}}}};
        request = sign_request(request, "nonce-http-header-0002");
        const auto response = handle_http(folder, transport, request, state);
        CHECK(response["allow"] == false);
        CHECK(response["code"] == "header_not_allowed");
    }
    {
        FakeTransport transport;
        cred::BrokerAuthState state;
        nlohmann::json request = base_request("req-http-unknown");
        request["input"] = {{"method", "POST"},
                            {"path", "chat/completions"},
                            {"service_id", "svc-other"}};
        request = sign_request(request, "nonce-http-unknown-0001");
        const auto response = handle_http(folder, transport, request, state);
        CHECK(response["allow"] == false);
        CHECK(response["code"] == "bad_input");
    }
    {
        FakeTransport transport;
        transport.chunks = {"echo FAKE-API-KEY-9137"};
        cred::BrokerAuthState state;
        nlohmann::json request = base_request("req-http-redact");
        request["input"] = {{"method", "POST"}, {"path", "chat/completions"}};
        request = sign_request(request, "nonce-http-redact-0001");
        const auto response = handle_http(folder, transport, request, state);
        CHECK(response["allow"] == true);
        CHECK(response["output"]["body"].get<std::string>().find(
                  "FAKE-API-KEY-9137") == std::string::npos);
    }
}


// 逐帧解码，避免只看汇总结果而漏掉响应秘密。
std::string decoded_chunks(const FakeSink& sink){
    std::string body;int seq=0;
    for(const auto& frame:sink.frames)if(frame.value("type","")=="chunk"){
        CHECK(frame.value("seq",-1)==seq++);CHECK(frame.value("encoding","")=="base64");
        std::string part;CHECK(cred::base64_decode(frame["data"].get<std::string>(),part));
        CHECK(!part.empty());body+=part;
    }
    return body;
}
// 同时向响应头和跨块 body 回显认证编码，验证脱敏发生在向客户端交付之前。
void test_stream_auth_redaction(){
    for(const std::string auth:{"bearer","basic","query"})for(const bool split:{false,true}){
        const std::string secret=auth=="query"?"SYNTHETIC+/= F1-9137":"SYNTHETIC-F1-9137";
        const auto folder=make_folder(auth,"","",auth=="query"?"key":"",auth=="basic"?"synthetic-user":"","/v1/chat/completions",secret);
        const auto encoded=auth=="basic"?cred::base64_encode("synthetic-user:"+secret):auth=="query"?cred::percent_encode_query(secret):secret;
        FakeTransport transport;const auto echo="echo:"+encoded+":end";
        transport.chunks=split?std::vector<std::string>{echo.substr(0,8),echo.substr(8,5),echo.substr(13)}:std::vector<std::string>{echo};
        transport.headers={{"Content-Type","text/event-stream"},{"X-Request-Id",encoded}};
        auto request=base_request();request["input"]={{"method","POST"},{"path","chat/completions"},{"body","{}"},{"stream",true}};
        request=sign_request(request,"nonce-f1-redaction-0001");cred::BrokerAuthState state;FakeSink sink;
        const auto result=handle_http_stream(folder,transport,request,state,sink);
        CHECK(result.value("code","")=="stream_ok"&&result.value("allow",false));
        CHECK(transport.sends==1);CHECK(!sink.frames.empty()&&sink.frames.back().value("type","")=="end");
        CHECK(decoded_chunks(sink)=="echo:***:end");
        for(const auto& frame:sink.frames)CHECK(frame.dump().find(encoded)==std::string::npos);
        CHECK(result.dump().find(secret)==std::string::npos);
        request["input"]["stream"]=false;request.erase("auth");request=sign_request(request,"nonce-f1-control-0001");
        cred::BrokerAuthState control;const auto nonstream=handle_http(folder,transport,request,control);
        CHECK(nonstream.value("allow",false));CHECK(nonstream["output"]["body"]=="echo:***:end");
    }
}

// 失败与终态测试均使用假上游；审计环境由 main 重定向至本测试临时目录。
// 故意让 transport/sink 失序、超限、抛异常；失败后不允许 end 或任何追加尝试，并核对审计。
void test_stream_states(){
    const std::string fixture_value="SYNTHETIC-F1-STATE-9137";
    const auto folder=make_folder("bearer","","","","","/v1/chat/completions",fixture_value);
    const auto invoke=[&](FakeTransport& transport,FakeSink& sink){
        auto request=base_request();request["input"]={{"method","POST"},{"path","chat/completions"},{"body","{}"},{"stream",true}};
        request=sign_request(request,"nonce-f1-state-0001");cred::BrokerAuthState state;
        return handle_http_stream(folder,transport,request,state,sink);
    };
    const auto audit_last=[&]{std::ifstream in(g_root/"audit"/"audit.jsonl");std::string line,last;while(std::getline(in,line))if(!line.empty())last=line;CHECK(!last.empty());return nlohmann::json::parse(last);};
    const auto verify_failure=[&](const auto& result,const FakeSink& sink,const std::string& code){
        CHECK(!result.value("allow",true)&&result.value("code","")==code&&result.value("exit_code",0)==13);
        for(const auto& frame:sink.frames)CHECK(frame.value("type","")!="end");
        CHECK(sink.after_failure==0);CHECK(result.dump().find(fixture_value)==std::string::npos);
        for(const auto& frame:sink.attempted)CHECK(frame.dump().find(fixture_value)==std::string::npos);
        CHECK(decoded_chunks(sink).find(fixture_value)==std::string::npos);
        const auto audit=audit_last();CHECK(audit.value("result","")=="error");CHECK(audit.value("note","")==code);CHECK(audit.dump().find(fixture_value)==std::string::npos);
    };
    // 普通尾部、完整秘密 EOF、真前缀、空 body；bytes 始终是原始输入数。
    for(const auto& body:std::vector<std::string>{"", "short", fixture_value, fixture_value.substr(0,8),"x"+fixture_value+"y"}){
        FakeTransport transport;transport.chunks={body};transport.status=503;FakeSink sink;
        const auto result=invoke(transport,sink);CHECK(result.value("code","")=="stream_ok");
        CHECK(sink.frames.front()["status"]==503);CHECK(sink.frames.back()["type"]=="end"&&!sink.frames.back().value("truncated",true));
        CHECK(sink.frames.back().value("bytes",size_t(999))==body.size());
        const std::string expected=body==fixture_value?"***":body=="x"+fixture_value+"y"?"x***y":body;
        CHECK(decoded_chunks(sink)==expected);CHECK(audit_last().value("bytes",size_t(0))==body.size());
    }
    // 完整/部分秘密进入未决尾部后失败，不能 Finish 输出尾部。
    for(const std::string body:{fixture_value,fixture_value.substr(0,8)})for(int mode=0;mode<4;++mode){
        FakeTransport transport;FakeSink sink;
        transport.script=[&](const auto& hs,const auto& cs,auto& head,auto& error,bool& truncated){
            CHECK(hs(head));CHECK(cs(body.data(),body.size()));
            if(mode==0){error={"timeout",fixture_value};return false;}
            if(mode==1){error={fixture_value,fixture_value};return false;}
            if(mode==2)throw std::runtime_error(fixture_value);
            truncated=true;return true;
        };
        const auto result=invoke(transport,sink);verify_failure(result,sink,mode==0?"timeout":mode==3?"response_too_large":"http_failed");
        CHECK(sink.frames.back()["type"]=="error");CHECK(decoded_chunks(sink)==(body==fixture_value?"***":""));
    }
    // sink 在 start、普通 chunk、Finish chunk、end、error 拒绝或抛错，零重试。
    for(const std::string stage:{"start","chunk","finish","end","error"})for(bool throwing:{false,true}){
        FakeTransport transport;FakeSink sink;sink.fail_type=stage=="finish"?"chunk":stage;sink.throw_failure=throwing;
        transport.chunks={stage=="chunk"?std::string(90,'x'):"tail"};
        if(stage=="error"){transport.fail=true;transport.failure={"timeout",fixture_value};}
        const auto result=invoke(transport,sink);verify_failure(result,sink,"stream_aborted");CHECK(sink.failed);
        CHECK(sink.attempts==(stage=="start"?1:stage=="end"?3:2));
    }
    // 非法顺序、超限后坏 transport 仍回调，都必须继续返回 false 且不输出。
    for(int mode=0;mode<5;++mode){
        FakeTransport transport;FakeSink sink;
        transport.script=[&](const auto& hs,const auto& cs,auto& head,auto&,bool&){
            if(mode==0){CHECK(!cs("x",1));CHECK(!hs(head));}
            if(mode==1){CHECK(hs(head));CHECK(!hs(head));CHECK(!cs("x",1));}
            if(mode==2)return true;
            if(mode==3){CHECK(hs(head));const std::string oversized(4097,'x');CHECK(!cs(oversized.data(),oversized.size()));CHECK(!cs("x",1));CHECK(!hs(head));}
            if(mode==4){CHECK(!cs("x",1));throw std::runtime_error(fixture_value);}
            return true;
        };
        const auto result=invoke(transport,sink);verify_failure(result,sink,mode==3?"response_too_large":"http_failed");CHECK(decoded_chunks(sink).empty());
    }
    for(const char* code:{"timeout","http_failed","bad_input","request_too_large","redirect_denied","stream_aborted","unknown",""}){
        FakeTransport transport;transport.fail=true;transport.failure={code,fixture_value};transport.chunks={};FakeSink sink;
        const auto result=invoke(transport,sink);const std::string expected=std::string(code).empty()||std::string(code)=="unknown"?"http_failed":code;
        verify_failure(result,sink,expected);CHECK(sink.frames.back()["message"].get<std::string>().find(fixture_value)==std::string::npos);
    }
    // cap 边界接受，下一块整体拒绝；计数不包含被拒绝的块。
    {FakeTransport transport;transport.chunks={std::string(4096,'x')};FakeSink sink;const auto r=invoke(transport,sink);CHECK(r.value("allow",false));CHECK(decoded_chunks(sink)==std::string(4096,'x'));CHECK(sink.frames.back()["bytes"]==4096);}
    {FakeTransport transport;transport.chunks={std::string(4096,'x'),"y"};FakeSink sink;const auto r=invoke(transport,sink);verify_failure(r,sink,"response_too_large");CHECK(audit_last()["bytes"]==4096);}
    // 零上限沿用 4 MiB 默认；不分配全响应副本。
    {auto row=nlohmann::json::parse(std::ifstream(folder/"services.jsonl"));row["api"]["max_response_bytes"]=0;write_text(folder/"services.jsonl",row.dump()+"\n");
        FakeTransport transport;transport.chunks={std::string(6000,'x')};FakeSink sink;const auto r=invoke(transport,sink);CHECK(r.value("allow",false));CHECK(decoded_chunks(sink)==std::string(6000,'x'));
        transport={};transport.chunks={std::string(4*1024*1024+1,'x')};FakeSink failed;const auto denied=invoke(transport,failed);verify_failure(denied,failed,"response_too_large");}

    // 即使假 transport 忽略 callback=false，sink 首次失败后也不得重试。
    for(bool throwing:{false,true}){
        FakeTransport transport;FakeSink sink;sink.fail_type="start";sink.throw_failure=throwing;
        transport.script=[&](const auto& hs,const auto& cs,auto& head,auto&,bool&){
            CHECK(!hs(head));CHECK(!hs(head));CHECK(!cs("ignored",7));return true;
        };
        const auto result=invoke(transport,sink);verify_failure(result,sink,"stream_aborted");CHECK(sink.attempts==1);
    }
    // 无 fixture_value 时没有匹配模式，仍按有界批次透传；空 fixture_value 不人为构造 Basic/query 模式。
    {const auto empty_folder=make_folder("none","","","","","/v1/chat/completions","");
        FakeTransport transport;transport.chunks={std::string(4000,'x')};FakeSink sink;auto request=base_request();
        request["input"]={{"method","POST"},{"path","chat/completions"},{"stream",true}};request=sign_request(request,"nonce-f1-empty-fixture_value");
        cred::BrokerAuthState state;const auto r=handle_http_stream(empty_folder,transport,request,state,sink);CHECK(r.value("allow",false));CHECK(decoded_chunks(sink)==std::string(4000,'x'));}

}
// 容量边界区分“脱敏器不能建立”与更早 URL 上限；不能放宽产品限制只为了让测试到目标阶段。
void test_stream_pattern_limits(){
    for(const std::string auth:{"bearer","basic"})for(bool over:{false,true}){
        // query 的非保留表示与原值去重；basic 额外覆盖编码长度及总量边界。
        const size_t count=auth=="basic"?(over?28085:28084):65536+(over?1:0);
        const std::string secret(count,'s');const auto folder=make_folder(auth,"","",auth=="query"?"key":"",auth=="basic"?"u":"","/v1/chat/completions",secret);
        FakeTransport transport;transport.chunks={"ok"};FakeSink sink;
        auto request=base_request();request["input"]={{"method","POST"},{"path","chat/completions"},{"stream",true}};
        request=sign_request(request,"nonce-f1-limit-0001");cred::BrokerAuthState state;
        const auto result=handle_http_stream(folder,transport,request,state,sink);
        if(over){CHECK(result.value("code","")=="redaction_unavailable"&&result.value("exit_code",0)==13);CHECK(transport.sends==0&&sink.frames.empty());}
        else {CHECK(result.value("code","")=="stream_ok"&&transport.sends==1);CHECK(decoded_chunks(sink)=="ok");}
        // 非流式没有新容量拒绝，即使本批流式保护无法初始化。
        if(over){request["input"]["stream"]=false;request.erase("auth");request=sign_request(request,"nonce-f1-large-control");cred::BrokerAuthState control;CHECK(handle_http(folder,transport,request,control).value("allow",false));}
    }
    // query 的 4096 URL 上限先于模式初始化；保留原 bad_input，不为容量测试放宽规则。
    for(size_t size:{size_t(16384),size_t(16385)}){
        const auto folder=make_folder("query","","","key","","/v1/chat/completions",std::string(size,'+'));
        FakeTransport transport;transport.chunks={"ok"};FakeSink sink;auto request=base_request();request["input"]={{"method","POST"},{"path","chat/completions"},{"stream",true}};
        request=sign_request(request,"nonce-f1-query-limit");cred::BrokerAuthState state;const auto r=handle_http_stream(folder,transport,request,state,sink);
        CHECK(r.value("code","")=="bad_input"&&transport.sends==0&&sink.frames.empty());
    }
}

void test_stream() {
    const auto folder = make_folder("bearer", "", "", "", "",
                                    "/v1/chat/completions", "FAKE-API-KEY-9137");
    FakeTransport transport;
    transport.chunks = {"data: one\n\n", "data: two\n\n"};
    transport.headers = {{"Content-Type", "text/event-stream"}};
    cred::BrokerAuthState state;
    nlohmann::json request = base_request("req-http-stream");
    request["input"] = {{"method", "POST"},
                        {"path", "chat/completions"},
                        {"body", "{}"},
                        {"stream", true}};
    request = sign_request(request, "nonce-http-stream-0001");
    FakeSink sink;
    const nlohmann::ordered_json response =
        handle_http_stream(folder, transport, request, state, sink);
    CHECK(response["streamed"] == true);
    CHECK(response["allow"] == true);
    CHECK(sink.frames.front()["type"]=="start"&&sink.frames.front()["status"]==200);
    CHECK(sink.frames.back()["type"]=="end");
    CHECK(decoded_chunks(sink)=="data: one\n\ndata: two\n\n");
    CHECK(response.dump().find("FAKE-API-KEY-9137") == std::string::npos);
}

void test_http_requires_auth_and_folder() {
    const auto folder = make_folder("bearer", "", "", "", "",
                                    "/v1/chat/completions", "FAKE-API-KEY-9137");
    FakeTransport transport;
    cred::BrokerAuthState state;
    nlohmann::json request = base_request("req-http-noauth");
    request["input"] = {{"method", "POST"}, {"path", "chat/completions"}};
    const auto unsigned_response = handle_http(folder, transport, request, state);
    CHECK(unsigned_response["allow"] == false);
    CHECK(unsigned_response["code"] == "auth_required");

    nlohmann::json signed_request = base_request("req-http-nofolder");
    signed_request["input"] = {{"method", "POST"}, {"path", "chat/completions"}};
    signed_request = sign_request(signed_request, "nonce-http-nofolder-01");
    cred::BrokerConfig config;
    config.grants = folder.parent_path() / "nofolder-grants.jsonl";
    config.authority_id = "taishi";
    config.authority_epoch = 1;
    config.require_run_auth = true;
    config.http_transport = &transport;
    std::ofstream out(config.grants, std::ios::binary | std::ios::trunc);
    out << make_grant().dump() << "\n";
    out.close();
    cred::BrokerAuthState nofolder_state;
    const auto nofolder_response = cred::handle_broker_request(
        config, signed_request, "2026-11-13T12:00:00Z", nofolder_state);
    CHECK(nofolder_response["allow"] == false);
    CHECK(nofolder_response["code"] == "folder_required");
}

void test_binding_resource_denied() {
    const auto folder = make_folder("bearer", "", "", "", "",
                                    "/v1/chat/completions", "FAKE-API-KEY-9137");
    FakeTransport transport;
    cred::BrokerAuthState state;
    nlohmann::json request = base_request("req-http-resource");
    request["resource_id"] = "cred-other";
    request["input"] = {{"method", "POST"}, {"path", "chat/completions"}};
    request = sign_request(request, "nonce-http-resource-0001");
    const auto response = handle_http(folder, transport, request, state);
    CHECK(response["allow"] == false);
    CHECK(response["code"] == "binding_resource_denied");
}

void test_openai_compatible_preset() {
    const nlohmann::json api =
        cred::OpenAiCompatibleApi("ep-test", "/v1");
    CHECK(api.value("endpoint_id", "") == "ep-test");
    CHECK(api["auth"].value("model", "") == "bearer");
    CHECK(api["auth"].value("scheme", "") == "Bearer");
    const auto methods =
        api["allowed_methods"].get<std::vector<std::string>>();
    const auto paths =
        api["allowed_path_prefixes"].get<std::vector<std::string>>();
    CHECK(std::find(methods.begin(), methods.end(), "GET") != methods.end());
    CHECK(std::find(methods.begin(), methods.end(), "POST") != methods.end());
    CHECK(std::find(paths.begin(), paths.end(), "/v1/models") != paths.end());
    CHECK(std::find(paths.begin(), paths.end(), "/v1/chat/completions") !=
          paths.end());
    CHECK(api.value("allow_private_network", true) == false);

    nlohmann::json service = {
        {"id", "svc-test"},
        {"state", "active"},
        {"network",
         {{"endpoints",
           {{{"id", "ep-test"},
             {"kind", "url"},
             {"url", "https://api.example.com/v1"},
             {"host", "api.example.com"},
             {"scheme", "https"},
             {"port", 443}}}}}},
        {"api", api},
    };
    const cred::ServiceApiResult parsed =
        cred::parse_service_api(service, cred::FolderLoad{});
    CHECK(parsed.ok);
    CHECK(parsed.policy.base_path == "/v1");
}

// 当前 main 未调用的历史回环辅助；保留代码不构成当前测试执行了 socket 覆盖的证据。
std::string SocketRequest(int port,const std::string& request){
    SOCKET socket=::socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);
    sockaddr_in address{};address.sin_family=AF_INET;address.sin_port=htons(static_cast<u_short>(port));address.sin_addr.s_addr=htonl(INADDR_LOOPBACK);
    DWORD timeout=5000;setsockopt(socket,SOL_SOCKET,SO_RCVTIMEO,reinterpret_cast<const char*>(&timeout),sizeof(timeout));
    CHECK(connect(socket,reinterpret_cast<sockaddr*>(&address),sizeof(address))==0);
    CHECK(send(socket,request.data(),static_cast<int>(request.size()),0)==static_cast<int>(request.size()));
    std::string response;char buffer[4096];int count=0;while((count=recv(socket,buffer,sizeof(buffer),0))>0)response.append(buffer,count);
    closesocket(socket);return response;
}

// 历史原生入口辅助仍保留在上方；当前主程序仅调用下列 Broker/F1/F2 测试组。

}  // namespace

int main() try {
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;
    g_root = std::filesystem::temp_directory_path() /
             ("cred_broker_http_tests_" + std::to_string(GetCurrentProcessId()));
    std::error_code ec;
    std::filesystem::remove_all(g_root, ec);
    std::filesystem::create_directories(g_root, ec);
    const std::filesystem::path audit = g_root / "audit";
    std::filesystem::create_directories(audit);
    SetEnvironmentVariableW(L"CRED_AUDIT_DIR", audit.wstring().c_str());

    test_f2_original_regressions();
    test_f2_contract();
    test_bearer_and_path();
    test_auth_models();
    test_validation_and_redaction();
    test_stream_auth_redaction();
    test_stream_states();
    test_stream_pattern_limits();
    test_stream();
    test_http_requires_auth_and_folder();
    test_binding_resource_denied();
    test_openai_compatible_preset();

    std::filesystem::remove_all(g_root, ec);
    if (g_failures == 0) {
        std::cout << "cred_broker_http_tests: all passed\n";
        return 0;
    }
    std::cerr << "cred_broker_http_tests: " << g_failures << " failure(s)\n";
    return 1;
} catch(const std::exception& error) { std::cerr << "Synthetic test exception: " << error.what() << "\n";return 1; }
