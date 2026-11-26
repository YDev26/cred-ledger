// 聚合相同实体的物理集合，建立 ID 集合后检查凭证、服务、应用、设备、绑定等引用。
// 错误/警告区分不兼容与可疑资料；只读核对，不修复数据、不写授权、不发真实请求。
#include "pipeline/L3_1-Credentials/L4_1_1-FolderValidation.h"

#include <map>
#include <set>
#include <string>
#include <vector>

#include "pipeline/L3_2-Permissions/L4_2_1-Placements.h"
#include "pipeline/L3_3-Proxy/L4_3_1-ServiceApi.h"

namespace cred {
namespace {

void Add(FolderCheckResult& result, const std::string& severity,
         const std::string& file, const std::string& id,
         const std::string& message) {
    result.issues.push_back({severity, file, id, message});
    if (severity == "error") {
        ++result.errors;
    } else {
        ++result.warnings;
    }
}

std::set<std::string> Ids(const FolderFile* file) {
    std::set<std::string> ids;
    if (!file) return ids;
    for (const FolderRow& row : file->current_rows) {
        if (row.deleted) continue;
        const std::string id = field_raw(row.obj, "id");
        if (!id.empty()) ids.insert(id);
    }
    return ids;
}

void CheckMetaMismatch(FolderCheckResult& result, const FolderRow& row,
                       const char* field) {
    const std::string top = field_raw(row.obj, field);
    if (top.empty() || !row.obj.contains("meta") ||
        !row.obj["meta"].is_object()) {
        return;
    }
    const std::string meta = cred::json_string(row.obj["meta"], field);
    if (!meta.empty() && meta != top) {
        Add(result, "warning", row.file,
            field_raw(row.obj, "id"),
            std::string("meta.") + field + " 与顶层不一致");
    }
}

}  // namespace

// 先检查同实体 ID 冲突，后续引用即使碰巧找到一个对象也不能掩盖歧义。
FolderCheckResult check_folder_references(const FolderLoad& load) {
    FolderCheckResult result;
    const auto identities_data = collect_folder_entity(load, "identity");
    const FolderFile* identities = has_folder_entity(load, "identity") ? &identities_data : nullptr;
    const auto ai_identities_data = collect_folder_entity(load, "ai-identity");
    const FolderFile* ai_identities = has_folder_entity(load, "ai-identity") ? &ai_identities_data : nullptr;
    const auto services_data = collect_folder_entity(load, "service");
    const FolderFile* services = has_folder_entity(load, "service") ? &services_data : nullptr;
    const auto apps_data = collect_folder_entity(load, "app");
    const FolderFile* apps = has_folder_entity(load, "app") ? &apps_data : nullptr;
    const auto devices_data = collect_folder_entity(load, "device");
    const FolderFile* devices = has_folder_entity(load, "device") ? &devices_data : nullptr;
    const auto credentials_data = collect_folder_entity(load, "credential");
    const FolderFile* credentials = has_folder_entity(load, "credential") ? &credentials_data : nullptr;
    const auto placements_data = collect_folder_entity(load, "placement");
    const FolderFile* placements = has_folder_entity(load, "placement") ? &placements_data : nullptr;
    const auto bindings_data = collect_folder_entity(load, "ai-binding");
    const FolderFile* bindings = has_folder_entity(load, "ai-binding") ? &bindings_data : nullptr;
    const auto games_data = collect_folder_entity(load, "game");
    const FolderFile* games = has_folder_entity(load, "game") ? &games_data : nullptr;

    std::map<std::string,std::set<std::string>> seen;
    for(const auto& file:load.files)for(const auto& row:file.current_rows){
        if(file.contract.key_fields!=std::vector<std::string>{"id"})continue;
        const auto id=field_raw(row.obj,"id");
        if(!id.empty()&&!seen[file.contract.identity].insert(id).second)
            Add(result,"error",row.file,id,"同实体 ID 不唯一: "+id);
    }
    std::set<std::string> identity_ids = Ids(identities);
    const std::set<std::string> ai_ids = Ids(ai_identities);
    identity_ids.insert(ai_ids.begin(), ai_ids.end());
    const std::set<std::string> service_ids = Ids(services);
    const std::set<std::string> app_ids = Ids(apps);
    const std::set<std::string> device_ids = Ids(devices);
    const std::set<std::string> credential_ids = Ids(credentials);

// 这里只核对引用关系和公开元数据；凭证是否允许被某个主体使用仍须独立授权判定。
    if (credentials) {
        for (const FolderRow& row : credentials->current_rows) {
            if (row.deleted) continue;
            const std::string id = field_raw(row.obj, "id");
            const std::string state = field_raw(row.obj, "state");
            const std::string identity_id =
                field_raw(row.obj, "identity_id");
            if (!identity_id.empty() &&
                identity_ids.find(identity_id) == identity_ids.end()) {
                Add(result, "error", row.file, id,
                    "identity_id 不存在: " + identity_id);
            }
            const std::string owner = field_raw(row.obj, "owner_identity_id");
            if (!owner.empty() &&
                identity_ids.find(owner) == identity_ids.end()) {
                Add(result, "error", row.file, id,
                    "owner_identity_id 不存在: " + owner);
            }
            const std::string service_id =
                field_raw(row.obj, "service_id");
            if (!service_id.empty()) {
                const bool ok = service_ids.find(service_id) != service_ids.end() ||
                    (!services && app_ids.find(service_id) != app_ids.end());
                if (!ok) {
                    Add(result, "error", row.file, id,
                        "service_id 不存在: " + service_id);
                }
            }
            const std::string app_id = field_raw(row.obj, "app_id");
            if (!app_id.empty() && app_ids.find(app_id) == app_ids.end()) {
                Add(result, "error", row.file, id,
                    "app_id 不存在: " + app_id);
            }
            CheckMetaMismatch(result, row, "identity_id");
            CheckMetaMismatch(result, row, "service_id");
            CheckMetaMismatch(result, row, "app_id");
            (void)state;
        }
    }

    if (apps) {
        for (const FolderRow& row : apps->current_rows) {
            if (row.deleted) continue;
            const std::string id = field_raw(row.obj, "id");
            const std::string service_id =
                field_raw(row.obj, "service_id");
            if (!service_id.empty() && services &&
                service_ids.find(service_id) == service_ids.end()) {
                Add(result, "error", row.file, id,
                    "service_id 不存在: " + service_id);
            }
            const std::string owner =
                field_raw(row.obj, "owner_identity_id");
            if (!owner.empty() &&
                identity_ids.find(owner) == identity_ids.end()) {
                Add(result, "error", row.file, id,
                    "owner_identity_id 不存在: " + owner);
            }
        }
    }

    if(apps)for(const auto& row:apps->current_rows){
        if(row.deleted)continue;
        const auto credential=field_raw(row.obj,"credential_id");
        if(!credential.empty()&&!credential_ids.count(credential))
            Add(result,"error",row.file,field_raw(row.obj,"id"),"credential_id 不存在: "+credential);
    }

    if (placements) {
        for (const FolderRow& row : placements->current_rows) {
            if (row.deleted) continue;
            const std::string id = field_raw(row.obj, "id");
            const std::string credential_id =
                field_raw(row.obj, "credential_id");
            const std::string device_id = field_raw(row.obj, "device_id");
            if (credential_id.empty() ||
                credential_ids.find(credential_id) == credential_ids.end()) {
                Add(result, "error", row.file, id,
                    "credential_id 不存在: " + credential_id);
            } else {
                const FolderRow* credential = nullptr;
                for (const FolderRow& c : credentials->current_rows) {
                    if (!c.deleted &&
                        field_raw(c.obj, "id") == credential_id) {
                        credential = &c;
                        break;
                    }
                }
                if (credential &&
                    field_raw(credential->obj, "state") == "archived") {
                    Add(result, "warning", row.file, id,
                        "placement 指向 archived credential: " + credential_id);
                }
            }
            if (device_id.empty() ||
                device_ids.find(device_id) == device_ids.end()) {
                Add(result, "error", row.file, id,
                    "device_id 不存在: " + device_id);
            }
            const std::string state = field_raw(row.obj, "state");
            static const std::set<std::string> kStates = {
                "present", "missing", "registered", "archived"};
            if (!state.empty() && kStates.find(state) == kStates.end()) {
                Add(result, "warning", row.file, id,
                    "placement state 未知: " + state);
            }

        }
    }

    if (bindings) {
        for (const FolderRow& row : bindings->current_rows) {
            if (row.deleted) continue;
            const std::string id = field_raw(row.obj, "id");
            const std::string ai_id = field_raw(row.obj, "ai_id");
            const std::string device_id = field_raw(row.obj, "device_id");
            const std::string profile = field_raw(row.obj, "profile");
            const std::string scope = field_raw(row.obj, "scope");
            const std::string run_id = field_raw(row.obj, "run_id");
            const std::string expires_at = field_raw(row.obj, "expires_at");
            if (ai_id.empty() || ai_ids.find(ai_id) == ai_ids.end()) {
                Add(result, "error", row.file, id,
                    "ai_id 不存在: " + ai_id);
            }
            if (device_id.empty() ||
                device_ids.find(device_id) == device_ids.end()) {
                Add(result, "error", row.file, id,
                    "device_id 不存在: " + device_id);
            }
            if (profile != "full" && profile != "manage" &&
                profile != "use_only" && profile != "read_only") {
                Add(result, "error", row.file, id,
                    "profile 非法");
            }
            if (scope != "placed" && scope != "explicit") {
                Add(result, "error", row.file, id,
                    "scope 非法");
            }
            if (run_id.empty()) {
                Add(result, "error", row.file, id, "缺少 run_id");
            }
            if (expires_at.empty()) {
                Add(result, "error", row.file, id,
                    "缺少 expires_at");
            }
            const bool needs_ops =
                profile == "full" || profile == "manage" ||
                profile == "use_only";
            if (needs_ops) {
                const auto it = row.obj.find("operation_ids");
                if (it == row.obj.end() || !it->is_array() ||
                    it->empty()) {
                    Add(result, "error", row.file, id,
                        "profile 需要 operation_ids");
                }
            }
            if (scope == "explicit") {
                const auto it = row.obj.find("resource_ids");
                if (it == row.obj.end() || !it->is_array() || it->empty()) {
                    Add(result, "error", row.file, id,
                        "scope=explicit 需要 resource_ids");
                } else {
                    for (const auto& item : *it) {
                        if (!item.is_string()) continue;
                        const std::string resource = item.get<std::string>();
                        if (credential_ids.find(resource) ==
                            credential_ids.end()) {
                            Add(result, "error", row.file, id,
                                "resource_id 不存在: " + resource);
                        }
                    }
                }
            }
        }
    }

    if (devices) {
        for (const FolderRow& row : devices->current_rows) {
            if (row.deleted) continue;
            const std::string id = field_raw(row.obj, "id");
            const std::string owner = field_raw(row.obj, "owner_identity_id");
            if (!owner.empty() &&
                identity_ids.find(owner) == identity_ids.end()) {
                Add(result, "error", row.file, id,
                    "owner_identity_id 不存在: " + owner);
            }
            const auto it = row.obj.find("allowed_identity_ids");
            if (it != row.obj.end() && it->is_array()) {
                for (const auto& item : *it) {
                    if (!item.is_string()) continue;
                    const std::string identity = item.get<std::string>();
                    if (identity_ids.find(identity) == identity_ids.end()) {
                        Add(result, "warning", row.file, id,
                            "allowed_identity_id 不存在: " + identity);
                    }
                }
            }
        }
    }

    if (games) {
        for (const FolderRow& row : games->current_rows) {
            if (row.deleted) continue;
            const std::string id = field_raw(row.obj, "id");
            const std::string owner =
                field_raw(row.obj, "owner_identity_id");
            if (!owner.empty() &&
                identity_ids.find(owner) == identity_ids.end()) {
                Add(result, "error", row.file, id,
                    "owner_identity_id 不存在: " + owner);
            }
            const std::string service_id =
                field_raw(row.obj, "service_id");
            if (!service_id.empty() && services &&
                service_ids.find(service_id) == service_ids.end()) {
                Add(result, "error", row.file, id,
                    "service_id 不存在: " + service_id);
            }
        }
    }

    if (services) {
        for (const FolderRow& row : services->current_rows) {
            if (row.deleted) continue;
            const std::string id = field_raw(row.obj, "id");
            const std::string state = field_raw(row.obj, "state");
            if (id.empty() || (!state.empty() && state != "active") ||
                !row.obj.contains("api") ||
                !row.obj["api"].is_object()) {
                continue;
            }
            const ServiceApiResult api = load_service_api(load, id);
            if (!api.ok) {
                Add(result, "error", row.file, id,
                    "api 配置无效: " + api.code + " " + api.message);
            }
        }
    }

    result.ok = result.errors == 0;
    return result;
}

}  // namespace cred
