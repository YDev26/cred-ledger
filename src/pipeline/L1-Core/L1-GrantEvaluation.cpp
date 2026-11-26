// 把授权事件和请求转换为确定的允许或拒绝结果；规则供 CLI/Broker 等入口复用。
// 顺序上先拒绝不可用授权库，再校验请求格式，随后筛选约束匹配的授权并返回原因码。
// 没有 I/O 和当前时钟读取，因此“判定通过”不等于请求已执行或完成审计。
#include "pipeline/L1-Core/L1-GrantEvaluation.h"

#include <algorithm>
#include <set>
#include <string>
#include <vector>

#include "pipeline/L1-Core/L1-GrantVocabulary.h"
#include "pipeline/L1-Core/L1-Utc.h"

namespace cred {
namespace {
using grant_detail::kActions;
using grant_detail::kResourceTypes;

bool HasAction(const GrantEvent& event, const std::string& action) {
    return std::find(event.actions.begin(), event.actions.end(), action) !=
           event.actions.end();
}

struct Denial {
    std::string code;
    int exit_code = 13;
    int priority = 4;
    std::string message;
    std::string grant_id;
    std::string event_id;
};

GrantDecision Deny(const Denial& denial) {
    GrantDecision decision;
    decision.allow = false;
    decision.code = denial.code;
    decision.exit_code = denial.exit_code;
    decision.grant_id = denial.grant_id;
    decision.event_id = denial.event_id;
    decision.message = denial.message;
    return decision;
}

GrantDecision LoadFailure(const GrantStore& store) {
    GrantDecision decision;
    decision.allow = false;
    decision.code = store.error_code.empty() ? "grants_invalid"
                                             : store.error_code;
    decision.exit_code = decision.code == "chain_conflict" ? 14 : 10;
    decision.message = store.error.empty() ? "grants 不可用" : store.error;
    return decision;
}

// 先校验请求结构，防止空主体、未知动作或无效时间被当作正常“不匹配”。
bool ValidateRequest(const GrantRequest& request, int64_t& now,
                     std::string& error) {
    if (request.authority_id.empty()) {
        error = "缺少 authority_id";
        return false;
    }
    if (request.authority_epoch < 0) {
        error = "authority_epoch 不能为负";
        return false;
    }
    if (request.subject_type != "human" && request.subject_type != "ai") {
        error = "subject_type 非法";
        return false;
    }
    if (request.subject_id.empty()) {
        error = "缺少 subject_id";
        return false;
    }
    if (request.subject_type == "ai" && request.run_id.empty()) {
        error = "AI request 必须提供 run_id";
        return false;
    }
    if ((request.subject_type == "ai" && request.execution_node_id.empty()) ||
        request.execution_node_id.size() > 100) {
        error = "AI 必须指定 execution_node_id；设备 ID 不得超过 100 个 UTF-8 字节";
        return false;
    }
    if (kResourceTypes.find(request.resource_type) == kResourceTypes.end()) {
        error = "resource_type 非法";
        return false;
    }
    if (request.resource_id.empty()) {
        error = "缺少 resource_id";
        return false;
    }
    if (request.resource_id.find('*') != std::string::npos ||
        request.execution_node_id.find('*') != std::string::npos) {
        error = "节点/资源 ID 不允许通配符";
        return false;
    }
    if (kActions.find(request.action) == kActions.end()) {
        error = "action 非法";
        return false;
    }
    if (!parse_utc_rfc3339(request.now, now)) {
        error = "now 必须是 RFC3339 UTC";
        return false;
    }
    std::set<std::string> fields;
    for (const std::string& field : request.metadata_fields) {
        if (field.empty() || field.find('*') != std::string::npos ||
            !fields.insert(field).second) {
            error = "metadata_fields 含空值/通配符/重复项";
            return false;
        }
    }
    if (request.operation_id.find('*') != std::string::npos) {
        error = "operation_id 不允许通配符";
        return false;
    }
    return true;
}

bool IdentityMatch(const GrantEvent& event, const GrantRequest& request) {
    if (event.authority_id != request.authority_id ||
        event.subject_type != request.subject_type ||
        event.subject_id != request.subject_id ||
        event.execution_node_id != request.execution_node_id ||
        event.resource_type != request.resource_type ||
        event.resource_id != request.resource_id) {
        return false;
    }
    if (!event.run_id.empty() && event.run_id != request.run_id) return false;
    return true;
}
bool StaticMatch(const GrantEvent& event,const GrantRequest& request) {
    return IdentityMatch(event,request)&&HasAction(event,request.action);
}

bool CheckPolicy(const GrantEvent& event, const GrantRequest& request,
                 const GrantPolicy& policy, Denial& denial) {
    if (request.action == "read_secret" && request.subject_type == "ai" &&
        !policy.allow_ai_read_secret) {
        denial = {"policy_ai_read_secret", 13, 4,
                  "AI read_secret 默认拒绝", event.id, event.event_id};
        return false;
    }
    if (request.action == "modify_grant" &&
        (request.subject_type != "human" ||
         !request.trusted_management_entry)) {
        denial = {"policy_modify_grant", 13, 4,
                  "modify_grant 仅限可信人工入口", event.id, event.event_id};
        return false;
    }
    return true;
}

bool CheckConstraints(const GrantEvent& event, const GrantRequest& request,
                      Denial& denial) {
    const GrantConstraints& c = event.constraints;
    if (request.action == "read_metadata") {
        if (c.metadata_fields.empty() || request.metadata_fields.empty()) {
            denial = {"constraint_metadata_fields", 13, 4,
                      "metadata 字段不在白名单", event.id, event.event_id};
            return false;
        }
        for (const std::string& field : request.metadata_fields) {
            if (std::find(c.metadata_fields.begin(), c.metadata_fields.end(),
                          field) == c.metadata_fields.end()) {
                denial = {"constraint_metadata_fields", 13, 4,
                          "metadata 字段不在白名单", event.id, event.event_id};
                return false;
            }
        }
    }
    if (request.action == "proxy_exec" ||
        request.action == "use_credential") {
        if (request.operation_id.empty() ||
            std::find(c.operation_ids.begin(), c.operation_ids.end(),
                      request.operation_id) == c.operation_ids.end()) {
            denial = {"constraint_operation", 13, 4,
                      "operation_id 不在白名单", event.id, event.event_id};
            return false;
        }
        if (!c.models.empty() &&
            (request.model.empty() ||
             std::find(c.models.begin(), c.models.end(), request.model) ==
                 c.models.end())) {
            denial = {"constraint_model", 13, 4,
                      "model 不在白名单", event.id, event.event_id};
            return false;
        }
    }
    if (!c.resource_revision.empty() &&
        c.resource_revision != request.resource_revision) {
        denial = {"constraint_revision", 13, 4, "resource_revision 不匹配",
                  event.id, event.event_id};
        return false;
    }
    return true;
}

}  // namespace

// store.ok 为假时保留加载失败类别；不可把坏授权库退化成空库后继续放行。
// 请求时间取自显式 now，外层负责其可信性和执行前的最新状态检查。
GrantDecision evaluate_grants(const GrantStore& store,
                              const GrantRequest& request,
                              const GrantPolicy& policy) {
    if (!store.ok) return LoadFailure(store);

    int64_t now = 0;
    std::string request_error;
    if (!ValidateRequest(request, now, request_error)) {
        GrantDecision decision;
        decision.allow = false;
        decision.code = "usage";
        decision.exit_code = 2;
        decision.message = request_error;
        return decision;
    }

    bool static_found = false;
    bool has_denial = false;
    Denial best;
    int64_t best_issued = 0;
    bool best_current=false, current_action_found=false;
    const GrantEvent* wrong_action=nullptr;
    // Prefer current matching denials, then the newest issuance within each
    // group. Any usable grant still authorizes regardless of denied grants.
    const auto consider = [&](const GrantEvent& event, const Denial& denial,bool current=false) {
        if (!has_denial || (current&&!best_current) || (current==best_current&&event.issued_epoch >= best_issued)) {
            best = denial;
            best_issued = event.issued_epoch;
            best_current=current;
        }
        has_denial = true;
    };

    for (const Grant& grant : store.grants) {
        const GrantEvent& event = grant.issue;
        // Diagnostic candidates broaden only across action, never across
        // subject/run/node/resource. This path cannot authorize a request.
        const bool current=!grant.has_revoke&&now<event.expires_epoch&&now>=event.not_before_epoch&&
            event.authority_epoch==request.authority_epoch;
        if(current&&IdentityMatch(event,request)) {
            if(HasAction(event,request.action)) current_action_found=true;
            else if(!wrong_action||event.issued_epoch>=wrong_action->issued_epoch) wrong_action=&event;
        }
        if (!StaticMatch(event, request)) continue;
        static_found = true;

        if (grant.has_revoke) {
            Denial denial{"grant_revoked", 12, 1, "授权已撤销", event.id,
                          grant.revoke.event_id};
            consider(event, denial);
            continue;
        }
        if (now >= event.expires_epoch) {
            Denial denial{"grant_expired", 12, 0, "expires_at 授权已过期", event.id,
                          event.event_id};
            consider(event, denial);
            continue;
        }
        if (now < event.not_before_epoch) {
            Denial denial{"grant_not_yet_valid", 12, 2, "授权尚未生效",
                          event.id, event.event_id};
            consider(event, denial);
            continue;
        }
        if (event.authority_epoch != request.authority_epoch) {
            Denial denial{"authority_epoch_mismatch", 12, 3,
                          "authority_epoch 不匹配", event.id,
                          event.event_id};
            consider(event, denial);
            continue;
        }

        Denial denial;
        if (!CheckPolicy(event, request, policy, denial) ||
            !CheckConstraints(event, request, denial)) {
            consider(event, denial,true);
            continue;
        }

        GrantDecision decision;
        decision.allow = true;
        decision.code = "allow";
        decision.exit_code = 0;
        decision.grant_id = event.id;
        decision.event_id = event.event_id;
        decision.message = "grant matched";
        return decision;
    }

    if(wrong_action&&!current_action_found) return Deny(Denial{
        "no_active_grant_for_action",13,4,
        "没有可用授权允许该动作/操作；active grant 缺少请求 action",wrong_action->id,wrong_action->event_id});
    if (!static_found) {
        GrantDecision decision;
        decision.allow = false;
        decision.code = "default_deny";
        decision.exit_code = 11;
        decision.message = "没有完整匹配的 grant";
        const GrantEvent* closest = nullptr;
        for (const auto& grant : store.grants) {
            const auto& e = grant.issue;
            if (e.authority_id == request.authority_id && e.subject_type == request.subject_type &&
                e.subject_id == request.subject_id && e.resource_type == request.resource_type &&
                e.resource_id == request.resource_id &&
                (!closest || e.issued_epoch >= closest->issued_epoch)) closest = &e;
        }
        if (closest) {
            decision.grant_id = closest->id;
            decision.event_id = closest->event_id;
            if (closest->execution_node_id != request.execution_node_id) decision.message += "; execution_node_id 不匹配";
            if (!closest->run_id.empty() && closest->run_id != request.run_id) decision.message += "; run_id 不匹配";
            if (!HasAction(*closest, request.action)) decision.message += "; action 不匹配";
            if ((request.action == "proxy_exec" || request.action == "use_credential") &&
                std::find(closest->constraints.operation_ids.begin(), closest->constraints.operation_ids.end(), request.operation_id) == closest->constraints.operation_ids.end())
                decision.message += "; operation_id 不匹配";
        }
        return decision;
    }
    if (has_denial) {
        // Explain scope errors as well as time/revocation, without changing the
        // decision or exposing caller-supplied values in a diagnostic message.
        for (const auto& grant : store.grants) if (grant.issue.id == best.grant_id) {
            const auto& c = grant.issue.constraints;
            if ((request.action == "proxy_exec" || request.action == "use_credential") &&
                std::find(c.operation_ids.begin(), c.operation_ids.end(), request.operation_id) == c.operation_ids.end() &&
                best.message.find("operation_id") == std::string::npos) best.message += "; operation_id 不匹配";
            if (!c.models.empty() && std::find(c.models.begin(), c.models.end(), request.model) == c.models.end() &&
                best.message.find("model") == std::string::npos) best.message += "; model 不匹配";
            break;
        }
        return Deny(best);
    }

    GrantDecision decision;
    decision.allow = false;
    decision.code = "default_deny";
    decision.exit_code = 11;
    decision.message = "没有完整匹配的 grant";
    return decision;
}

}  // namespace cred
