// 验证手填 ID 的有限格式，再比较 grant 是否覆盖目标 http.request 与模型。
// 没有任何网络探测，也不验证绑定仍 active；显示状态不可当作正式授权决定。
#include "pipeline/L3_2-Permissions/L4_2_1-RouteReadiness.h"
#include "pipeline/L1-Core/L1-ModelPolicy.h"
#include <algorithm>
namespace cred {
namespace {
bool Identifier(const std::string& text) {
    return !text.empty()&&text.size()<=160&&std::all_of(text.begin(),text.end(),[](unsigned char c){
        return (c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||c=='-'||c=='_'||c=='.'||c==':';
    });
}
}
bool valid_route_requirement(const RouteRequirement& r) {
    return r.prefix.rfind("/cred/",0)==0&&Identifier(r.prefix.substr(6))&&
        Identifier(r.subject_id)&&Identifier(r.run_id)&&Identifier(r.node_id)&&Identifier(r.credential_id)&&
        r.models.size()<=64&&std::all_of(r.models.begin(),r.models.end(),[](const auto& model){return valid_model_id(model);});
}
// 模型未指定而 grant 有限时不能声称 Ready；空模型范围在授权语义中可能是不限。
RouteReadiness check_route_scope(const GrantEvent& event,const RouteRequirement& r) {
    if(!valid_route_requirement(r)) return {};
    RouteReadiness result;
    if(event.subject_type!="ai"||event.subject_id!=r.subject_id)result.missing.push_back("subject_id");
    if(!event.run_id.empty()&&event.run_id!=r.run_id)result.missing.push_back("run_id");
    if(event.execution_node_id!=r.node_id)result.missing.push_back("execution_node_id");
    if(event.resource_type!="credential"||event.resource_id!=r.credential_id)result.missing.push_back("resource_id");
// 复制原事件只替换需要比较的范围，复用 grant_scope_subset，避免另写一套更宽松比较。
    GrantEvent required=event;
    required.actions={"proxy_exec"};required.constraints.operation_ids={"http.request"};
    // An unspecified target model cannot claim coverage by a finite grant.
    required.constraints.models=r.models;
    std::string code;
    if(!grant_scope_subset(required,event,code)) {
        if(std::find(event.actions.begin(),event.actions.end(),"proxy_exec")==event.actions.end()) result.missing.push_back("proxy_exec");
        if(std::find(event.constraints.operation_ids.begin(),event.constraints.operation_ids.end(),"http.request")==event.constraints.operation_ids.end())result.missing.push_back("http.request");
        if(!r.models.empty()&&!grant_models_subset(r.models,event.constraints.models))result.missing.push_back("models");
    }
    result.state=!result.missing.empty()?RouteState::Missing:
        r.models.empty()&&!event.constraints.models.empty()?RouteState::Unverified:RouteState::Ready;
    return result;
}
} // namespace cred
