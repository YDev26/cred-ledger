// CAS（比较预期版本后写入）用于拒绝过期提交；具体比较修订号还是尾事件，以本文件接口为准。
// 复用 grant 序列化和子集判据进行候选比较，然后按确认→重验→writer 的顺序提交。
// 纯比较不写文件；用途是减少 GUI/CLI 重复业务规则，不能绕过入口认证。
#include "pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.h"
#include "pipeline/L3_2-Permissions/L4_2_2-HumanGrant.h"
#include <algorithm>
namespace cred {
namespace {
// 比较绑定时排除事件身份和时间；模型范围仍由各比较入口显式判定。
nlohmann::json permission_binding(const GrantEvent& event) {
    auto binding = grant_event_json(event);
    for (const char* field : {"event_id", "id", "issued_at", "not_before", "expires_at",
                              "issued_by", "reason", "note"}) {
        binding.erase(field);
    }
    binding["constraints"].erase("models");
    return binding;
}
}
// 这里比较绑定和模型子集，不是严格的对称相等；调用方用它判断现有授权是否落在候选模型范围内。
bool same_permission(const cred::GrantEvent& a, const cred::GrantEvent& b) {
    // 续签只延长时间；资源修订、在线策略、操作和模型限制仍须匹配新规划的绑定。
    const auto left = permission_binding(a), right = permission_binding(b);
    return left == right && cred::grant_models_subset(a.constraints.models,b.constraints.models);
}
bool permission_within(const cred::GrantEvent& event, const cred::GrantEvent& ceiling) {
    auto left = permission_binding(event), right = permission_binding(ceiling);
    left.erase("actions"); right.erase("actions");
    if (left.contains("constraints") && right.contains("constraints")) {
        left["constraints"].erase("operation_ids");
        right["constraints"].erase("operation_ids");
    }
    if (left != right) return false;
    std::string code;
    return cred::grant_scope_subset(event, ceiling, code);
}

std::vector<GrantEvent> permission_candidates(const AiPlanResult& plan){
    std::vector<GrantEvent> result;if(!plan.ok)return result;
    for(const auto& obj:plan.planned_grants){GrantEvent candidate;std::string error;
        if(!parse_grant_event(obj,candidate,error))continue;
        auto& actions=candidate.actions;
        actions.erase(std::remove(actions.begin(),actions.end(),"read_secret"),actions.end());
        actions.erase(std::remove(actions.begin(),actions.end(),"modify_resource"),actions.end());
        result.push_back(std::move(candidate));
    }return result;
}
// 确认后重新规划的候选必须仍包含所选范围并覆盖到期时间；旧计划存在不够。
bool revalidate_ai_permission(const GrantEvent& event,int64_t expiry,const AiPlanResult& fresh){
    bool allowed=false;
    for(const auto& candidate:permission_candidates(fresh))
        if(permission_within(event,candidate)&&candidate.expires_epoch>=expiry)allowed=true;
    return fresh.ok&&allowed;
}
bool permission_already_granted(const GrantStore& store,const GrantEvent& candidate,int64_t now){
    return find_active_permission(store,candidate,now)!=nullptr;
}
const Grant* find_active_permission(const GrantStore& store,const GrantEvent& candidate,int64_t now){
    for(const auto& grant:store.grants)
        if(!grant.has_revoke&&grant.issue.not_before_epoch<=now&&grant.issue.expires_epoch>now&&
           same_permission(grant.issue,candidate))return &grant;
    return nullptr;
}
// 取消不调用 revalidate/writer；重验失败不写授权。最终 writer 仍独立检查事件链与尾 CAS。
GrantWriteResult issue_reviewed_permission(const GrantEvent& event,const GrantWriteOptions& options,
    bool confirmed,const std::function<bool()>& revalidate){
    GrantWriteResult result;
    if(!confirmed){result.code="confirmation_cancelled";return result;}
    if(!revalidate()){result.code="permission_changed";return result;}
    return issue_grant(options,grant_event_json(event));
}
// 目录重验在提交前重新读取；重复扫描沿用显示 store，不可宣传为全局原子“查重+写入”。
HumanPermissionResult issue_human_permission(const GrantEvent& event,const GrantWriteOptions& options,
    bool confirmed,const GrantStore& displayed_store,const HumanPermissionEnvironment& environment){
    HumanPermissionResult result;
    result.write=issue_reviewed_permission(event,options,confirmed,[&]{
        if(!validate_human_grant(environment.load_catalog(),event,result.validation_code))return false;
        if(const auto* duplicate=find_active_permission(displayed_store,event,environment.now())){
            result.duplicate_id=duplicate->issue.id;return false;
        }
        return true;
    });
    return result;
}
void set_human_permission_scope(GrantEvent& event,const std::string& subject,const std::string& node,
    const std::string& run,const std::string& type,const std::string& resource,int revision,int action,
    const std::vector<std::string>& models){
    event.subject_type="human";event.subject_id=subject;event.execution_node_id=node;event.run_id=run;
    event.resource_type=type;event.resource_id=resource;
    event.actions={action==1?"use_credential":action==2?"proxy_exec":"read_metadata"};
    event.constraints={};event.constraints.models=models;event.constraints.resource_revision=std::to_string(revision);
    if(action==0)event.constraints.metadata_fields={"id","kind","name","state","service_id"};
}
}
