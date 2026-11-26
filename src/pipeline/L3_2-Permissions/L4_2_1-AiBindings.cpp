// 读取目录→解析 active 身份/设备/绑定→限制资源和操作/模型→生成可校验的 grant 草案。
// 不会读取实际秘密供执行，也不自动签发；单条不合适绑定记录警告后继续规划其他项。
#include "pipeline/L2-Common/L2_1-SnapshotQuery.h"
#include "pipeline/L3_2-Permissions/L4_2_1-AiBindings.h"

#include <algorithm>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include "pipeline/L2-Common/L2_1-FolderSupport.h"
#include "pipeline/L3_2-Permissions/L4_2_1-Grants.h"
#include "pipeline/L1-Core/L1-ModelPolicy.h"
#include "pipeline/L3_2-Permissions/L4_2_1-Placements.h"

namespace cred {
namespace {

bool ProfileActions(const std::string& profile,
                    std::vector<std::string>& actions) {
    actions.clear();
    if (profile == "full") {
        actions = {"read_metadata", "read_secret", "use_credential",
                   "proxy_exec"};
    } else if (profile == "manage") {
        actions = {"read_metadata", "read_secret", "use_credential",
                   "proxy_exec", "modify_resource"};
    } else if (profile == "use_only") {
        actions = {"read_metadata", "use_credential", "proxy_exec"};
    } else if (profile == "read_only") {
        actions = {"read_metadata"};
    } else {
        return false;
    }
    return true;
}

bool NeedsOperations(const std::vector<std::string>& actions) {
    return std::find(actions.begin(), actions.end(), "use_credential") !=
               actions.end() ||
           std::find(actions.begin(), actions.end(), "proxy_exec") !=
               actions.end();
}

bool HasAction(const std::vector<std::string>& actions,
               const std::string& action) {
    return std::find(actions.begin(), actions.end(), action) != actions.end();
}

std::vector<std::string> DefaultMetadataFields() {
    return {"id",          "kind",       "category",      "account_id",
            "host",        "username",   "app_id",        "identity_id",
            "owner_identity_id", "env",  "scope",         "endpoint",
            "expires",     "issued_at",  "rotated_at",    "last_used_at",
            "use_count",   "state",      "note"};
}

void AddWarning(AiPlanResult& result, const std::string& id,
                const std::string& message) {
    result.warnings.push_back(id + ": " + message);
}

// 授权上限不能借宽松展示读取器把坏类型或坏项过滤成“不限”。
bool StringLimits(const nlohmann::json& row,const char* key,bool required,
                  std::vector<std::string>& values) {
    values.clear();
    const auto found=row.find(key);
    if(found==row.end())return !required;
    if(!found->is_array()||(required&&found->empty()))return false;
    std::set<std::string> unique;
    for(const auto& value:*found) {
        if(!value.is_string())return false;
        const auto text=value.get<std::string>();
        if(text.empty()||text.find('*')!=std::string::npos||!unique.insert(text).second)return false;
        values.push_back(text);
    }
    return true;
}

std::set<std::string> PlacedCredentials(const FolderLoad& load,
                                        const FolderFile* placements,
                                        const std::string& device_id) {
    std::set<std::string> credentials;
    if (!placements) return credentials;
    const std::string& target = device_id;
    for (const FolderRow& row : placements->current_rows) {
        if (row.deleted) continue;
        const std::string credential_id =
            field_raw(row.obj, "credential_id");
        if (credential_id.empty()) continue;
        const std::string row_device =
            field_raw(row.obj, "device_id");
        const std::string state = field_raw(row.obj, "state");
        if (state == "missing" || state == "archived" ||
            state == "retired" || state == "deleted") {
            continue;
        }
        if (row_device == target && state == "present") credentials.insert(credential_id);
    }
    return credentials;
}

}  // namespace

// 增加 http.request 与明确凭证引用，避免覆盖绑定原有操作/资源；幂等不等于已经写入。
nlohmann::json AddAiHttpPermission(const nlohmann::json& binding,
                                   const std::string& credential_id,std::string* error) {
    if(error)error->clear();
    nlohmann::json updated = binding;
    if (!updated.is_object()) {if(error)*error="binding_object_required";return updated;}

    std::vector<std::string> operations,resources;
    // 快捷保存不修复/丢弃原限制中的坏项，否则一次选择会把损坏上限变成可用授权。
    if(!StringLimits(updated,"operation_ids",false,operations)||
       !StringLimits(updated,"resource_ids",false,resources)) {
        if(error)*error="binding_limits_invalid";
        return binding;
    }
    if (std::find(operations.begin(), operations.end(), "http.request") ==
        operations.end()) {
        operations.push_back("http.request");
    }
    updated["operation_ids"] = operations;

    if (!credential_id.empty()) {
        if (std::find(resources.begin(), resources.end(), credential_id) ==
            resources.end()) {
            resources.push_back(credential_id);
        }
        updated["resource_ids"] = resources;
    }
    return updated;
}

// 先核对目录和主体引用，再展开资源，最后用唯一 parse_grant_event 检验草案，避免规划器另造 schema。
AiPlanResult plan_ai_grants(const AiPlanOptions& options) {
    AiPlanResult result;
    if (options.folder.empty()) {
        result.error = "缺少凭证夹路径";
        return result;
    }
    if (options.authority_id.empty() || options.authority_epoch < 0) {
        result.error = "authority 配置无效";
        return result;
    }
    const std::string now =
        options.now.empty() ? now_iso8601_utc() : options.now;

    const FolderLoad load = load_folder(options.folder);
    if (!load.ok) {
        result.error = load.error;
        return result;
    }
    const auto identity_rows = collect_folder_entity(load, "ai-identity");
    const auto binding_rows = collect_folder_entity(load, "ai-binding");
    const auto credential_rows = collect_folder_entity(load, "credential");
    const auto placement_rows = collect_folder_entity(load, "placement");
    const auto device_rows = collect_folder_entity(load, "device");
    const auto service_rows = collect_folder_entity(load, "service");
    const auto app_rows = collect_folder_entity(load, "app");
    const FolderFile* identities = has_folder_entity(load, "ai-identity") ? &identity_rows : nullptr;
    const FolderFile* bindings = has_folder_entity(load, "ai-binding") ? &binding_rows : nullptr;
    const FolderFile* credentials = has_folder_entity(load, "credential") ? &credential_rows : nullptr;
    const FolderFile* placements = has_folder_entity(load, "placement") ? &placement_rows : nullptr;
    const FolderFile* devices = has_folder_entity(load, "device") ? &device_rows : nullptr;
    const FolderFile* services = has_folder_entity(load, "service") ? &service_rows : nullptr;
    const FolderFile* apps = has_folder_entity(load, "app") ? &app_rows : nullptr;
    if (!identities || !bindings || !credentials || !devices) {
        result.error =
            "缺少 ai-identity/ai-binding/credential/device 类型契约";
        return result;
    }

    for (const FolderRow& binding : bindings->current_rows) {
        if (binding.deleted) continue;
        const std::string binding_id = field_raw(binding.obj, "id");
        if (binding_id.empty()) {
            AddWarning(result, "(binding)", "缺少 id");
            continue;
        }
        if (!row_state_active(binding)) {
            AddWarning(result, binding_id, "binding 不是 active");
            continue;
        }
        const std::string ai_id = field_raw(binding.obj, "ai_id");
        const std::string device_id = field_raw(binding.obj, "device_id");
        const std::string profile = field_raw(binding.obj, "profile");
        const std::string scope = field_raw(binding.obj, "scope");
        const std::string run_id = field_raw(binding.obj, "run_id");
        const std::string expires_at = field_raw(binding.obj, "expires_at");
        if (ai_id.empty() || device_id.empty() || run_id.empty() ||
            expires_at.empty()) {
            AddWarning(result, binding_id,
                       "缺少 ai_id/device_id/run_id/expires_at");
            continue;
        }

        const FolderRow* ai = find_current_row(identities, ai_id);
        if (!ai || !row_state_active(*ai)) {
            AddWarning(result, binding_id, "AI 身份不存在或不是 active");
            continue;
        }
        const std::string resolved_device = device_id;
        const FolderRow* device = find_current_row(devices, resolved_device);
        if (!device || !row_state_active(*device)) {
            AddWarning(result, binding_id, "设备不存在或不是 active");
            continue;
        }
        std::vector<std::string> allowed_devices;
        if(!StringLimits(ai->obj,"allowed_devices",true,allowed_devices)) {
            AddWarning(result,binding_id,"ai-identities.allowed_devices 必须是非空唯一设备数组");
            continue;
        }
        {
            bool allowed = false;
            for (const std::string& allowed_device : allowed_devices) {
                if (allowed_device ==
                    resolved_device) {
                    allowed = true;
                    break;
                }
            }
            if (!allowed) {
                AddWarning(result, binding_id,
                           "设备不在 ai-identities.allowed_devices");
                continue;
            }
        }

        std::vector<std::string> actions;
        if (!ProfileActions(profile, actions)) {
            AddWarning(result, binding_id, "profile 非法");
            continue;
        }
        std::vector<std::string> capabilities;
        if(!StringLimits(ai->obj,"capabilities",true,capabilities)) {
            AddWarning(result,binding_id,"ai-identities.capabilities 必须是非空唯一动作数组");
            continue;
        }
        {
            bool exceeds = false;
            for (const std::string& action : actions) {
                if (std::find(capabilities.begin(), capabilities.end(),
                              action) == capabilities.end()) {
                    exceeds = true;
                    break;
                }
            }
            if (exceeds) {
                AddWarning(result, binding_id,
                           "profile 动作超出 ai-identities.capabilities");
                continue;
            }
        }
        const std::vector<std::string> operation_ids =
            field_strings(binding.obj, "operation_ids");
        if (NeedsOperations(actions) && operation_ids.empty()) {
            AddWarning(result, binding_id,
                       "use_credential/proxy_exec 需要 operation_ids");
            continue;
        }

        // Optional binding model ceiling. Malformed values must never become
        // an unrestricted grant through the permissive metadata reader.
        std::vector<std::string> models;
        if (binding.obj.contains("models")) {
            const auto& values = binding.obj["models"];
            bool valid = values.is_array();
            std::set<std::string> unique;
            if (valid) for (const auto& item : values) {
                if (!item.is_string() || !valid_model_id(item.get<std::string>()) ||
                    !unique.insert(item.get<std::string>()).second) { valid = false; break; }
                models.push_back(item.get<std::string>());
            }
            if (!valid) { AddWarning(result, binding_id, "models 必须是唯一模型名称数组"); continue; }
        }

        std::vector<std::string> resource_limit;
        if(!StringLimits(binding.obj,"resource_ids",false,resource_limit)) {
            AddWarning(result,binding_id,"resource_ids 必须是唯一凭证 ID 数组");
            continue;
        }
        std::vector<std::string> resource_ids;
        if (scope == "placed") {
            const std::set<std::string> placed =
                PlacedCredentials(load, placements, resolved_device);
            // placed 仍要求位置可用；非空资源列表是额外上限，不会加入未放置的凭证。
            for(const auto& id:placed)
                if(resource_limit.empty()||std::find(resource_limit.begin(),resource_limit.end(),id)!=resource_limit.end())
                    resource_ids.push_back(id);
        } else if (scope == "explicit") {
            resource_ids = resource_limit;
            if (resource_ids.empty()) {
                AddWarning(result, binding_id,
                           "scope=explicit 需要 resource_ids");
                continue;
            }
        } else {
            AddWarning(result, binding_id, "scope 非法");
            continue;
        }
        if (resource_ids.empty()) {
            AddWarning(result, binding_id, "没有可展开的凭证");
            continue;
        }

        ++result.bindings;
        for (const std::string& resource_id : resource_ids) {
            const FolderRow* credential =
                find_current_row(credentials, resource_id);
            if (!credential || !row_state_active(*credential)) {
                AddWarning(result, binding_id,
                           "凭证不存在或不是 active: " + resource_id);
                continue;
            }
            const std::string service_id =
                field_raw(credential->obj, "service_id");
            if (!service_id.empty() && services && !find_current_row(services, service_id)) {
                AddWarning(result, binding_id,
                           "凭证 service_id 不存在: " + service_id);
                continue;
            }
            const std::string app_id = field_raw(credential->obj, "app_id");
            if (!app_id.empty() && apps && !find_current_row(apps, app_id)) {
                AddWarning(result, binding_id,
                           "凭证 app_id 不存在: " + app_id);
                continue;
            }
            if (scope == "explicit") {
                const PlacementDecision placement =
                    check_placement(load, resource_id, resolved_device);
                if (placement.enforce && !placement.allowed) {
                    AddWarning(result, binding_id,
                               "placement 拒绝: " + resource_id);
                    continue;
                }
            }

// 草案的事件身份仍需实际签发流程处理；这里构造结果不会改变授权文件。
            nlohmann::ordered_json grant;
            grant["schema_version"] = 1;
            grant["event_id"] =
                "ev-ai-" + binding_id + "-" + resource_id;
            grant["id"] = "grant-ai-" + binding_id + "-" + resource_id;
            grant["rev"] = 1;
            grant["prev_event_id"] = nullptr;
            grant["op"] = "issue";
            grant["authority_id"] = options.authority_id;
            grant["authority_epoch"] = options.authority_epoch;
            grant["subject_type"] = "ai";
            grant["subject_id"] = ai_id;
            grant["run_id"] = run_id;
            grant["execution_node_id"] = resolved_device;
            grant["resource_type"] = "credential";
            grant["resource_id"] = resource_id;
            grant["actions"] = actions;
            nlohmann::ordered_json constraints;
            if (!models.empty()) constraints["models"] = models;
            if (credential->rev > 0) {
                constraints["resource_revision"] =
                    std::to_string(credential->rev);
            }
            if (HasAction(actions, "read_metadata")) {
                constraints["metadata_fields"] = DefaultMetadataFields();
            }
            if (!operation_ids.empty()) {
                constraints["operation_ids"] = operation_ids;
            }
            grant["constraints"] = std::move(constraints);
            grant["issued_by"] = {
                {"subject_type", options.issued_by_type},
                {"subject_id", options.issued_by_id}};
            grant["issued_at"] = now;
            grant["not_before"] = now;
            grant["expires_at"] = expires_at;
            grant["state"] = "active";
            grant["reason"] = "ai-binding " + binding_id;

            GrantEvent parsed;
            std::string parse_error;
            if (!parse_grant_event(grant, parsed, parse_error)) {
                AddWarning(result, binding_id,
                           "草案 grant 无效: " + parse_error);
                continue;
            }
            result.planned_grants.push_back(std::move(grant));
        }
    }

    result.grants = result.planned_grants.size();
    result.ok = true;
    return result;
}

}  // namespace cred
