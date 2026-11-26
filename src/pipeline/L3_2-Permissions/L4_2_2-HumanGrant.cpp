// 按当前目录验证人类 grant；“human”字段本身不证明真实操作者身份。
// 先核对引用和修订，再检查动作/字段白名单及 placement，最后走唯一事件解析与到期检查。
#include "pipeline/L3_2-Permissions/L4_2_2-HumanGrant.h"
#include "pipeline/L2-Common/L2_1-FolderSupport.h"
#include "pipeline/L3_2-Permissions/L4_2_1-Placements.h"
#include <algorithm>
#include <ctime>

namespace cred {
namespace {
const FolderRow* ActiveRow(const FolderLoad& load, const std::string& identity, const std::string& id) {
    const auto* collection = find_entity_file(load, identity, id);
    const auto* row = find_current_row(collection, id);
    return row && field_raw(row->obj,"state") == "active" ? row : nullptr;
}
}
// 只有 person/persona 的 active 身份可作本表单主体/签发人；资源修订必须与候选一致。
bool validate_human_grant(const FolderLoad& load, const GrantEvent& event, std::string& code) {
    code = "catalog_invalid";
    if (!load.ok) return false;
    code = "human_subject_required";
    const auto* subject = ActiveRow(load,"identity",event.subject_id);
    if (event.subject_type != "human" || !subject) return false;
    const auto kind = field_raw(subject->obj,"kind");
    if (kind != "person" && kind != "persona") return false;
    code = "node_inactive";
    if (!ActiveRow(load,"device",event.execution_node_id)) return false;
    code = "issuer_inactive";
    const auto* issuer = ActiveRow(load,"identity",event.issued_by_id);
    if (event.issued_by_type != "human" || !issuer ||
        (field_raw(issuer->obj,"kind") != "person" && field_raw(issuer->obj,"kind") != "persona")) return false;
    code = "resource_inactive";
    if (event.resource_type != "credential") return false;
    const auto* resource = ActiveRow(load, "credential", event.resource_id);
    if (!resource) return false;
    code = "resource_changed";
    if (event.constraints.resource_revision != std::to_string(resource->rev)) return false;
    code = "action_denied";
    for (const auto& action : event.actions) {
        if (action != "read_metadata" && action != "use_credential" && action != "proxy_exec") return false;
    }
    code = "metadata_denied";
    for (const auto& field : event.constraints.metadata_fields)
        if (field != "id" && field != "kind" && field != "name" && field != "state" && field != "service_id") return false;
    code = "placement_denied";
    if (event.resource_type == "credential") {
        const auto placement = check_placement(load,event.resource_id,event.execution_node_id);
        if (placement.enforce && !placement.allowed) return false;
    }
    code = "grant_invalid";
    GrantEvent parsed; std::string error;
// 重用严格事件 schema，防止 UI 校验通过而底层 writer 解释不同；此函数仍不写事件。
    if (!parse_grant_event(grant_event_json(event),parsed,error)) return false;
    if (parsed.expires_epoch <= static_cast<int64_t>(std::time(nullptr))) {code="grant_expired";return false;}
    code.clear(); return true;
}
}
