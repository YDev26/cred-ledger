// CAS（比较预期版本后写入）用于拒绝过期提交；具体比较修订号还是尾事件，以本文件接口为准。
// 严格解析 schema v1，检查签发/撤销链不可变字段，再重放为 GrantStore。
// 目录聚合额外拒绝分区错误与跨文件重复 ID；不从文件名或排序推导不存在的全局事件尾。
#include "pipeline/L3_2-Permissions/L4_2_1-Grants.h"
#include "pipeline/L1-Core/L1-GrantVocabulary.h"
#include "pipeline/L2-Common/L2_1-JsonlReader.h"
#include "pipeline/L2-Common/L2_1-SnapshotQuery.h"

#include <algorithm>
#include <cctype>
#include <climits>
#include <ctime>
#include <fstream>
#include <map>
#include <set>
#include <string>
#include <vector>

#include <nlohmann/json.hpp>

#include "pipeline/L2-Common/L2_1-FolderSupport.h"

namespace cred {
namespace {
// 同一次流读取同时生成已验证事件与原行；播种不重新打开可能已改变的源文件。
using GrantSourceRows=std::vector<std::pair<std::string,std::string>>;
GrantStore LoadGrantStream(std::istream& input,GrantSourceRows* rows=nullptr);
}
bool seed_grant_partitions(const FolderLoad& load,const std::filesystem::path& source,const std::filesystem::path& directory,std::string& code){
    code.clear();
    if(!load.ok){code="source_catalog_invalid";return false;}
    std::map<std::filesystem::path,std::string> partitions;
    for(const auto& device:workspace_seed_rows(load,"device"))partitions[grant_partition(directory,field_raw(device,"id"))];
    for(const auto& file:load.files)if(file.contract.identity=="grant"){
        std::ifstream input(source/file.contract.file,std::ios::binary);
        if(!input){code="source_grants_unreadable";return false;}
        GrantSourceRows rows;
        const auto grants=LoadGrantStream(input,&rows);if(!grants.ok){code="source_grants_invalid";return false;}
        std::map<std::string,std::string> nodes;
        for(const auto& grant:grants.grants)nodes[grant.issue.id]=grant.issue.execution_node_id;
        for(const auto& row:rows)partitions[grant_partition(directory,nodes.at(row.first))]+=row.second+"\n";
    }
    std::string error;
    for(const auto& partition:partitions)if(!seed_text_file(partition.first,partition.second,error)){code="grant_partition_seed_failed";return false;}
    return true;
}
namespace {

using Json = nlohmann::json;

const std::set<std::string> kTopFields = {
    "schema_version", "event_id", "id", "rev", "prev_event_id", "op",
    "authority_id", "authority_epoch", "subject_type", "subject_id",
    "run_id", "execution_node_id", "resource_type", "resource_id",
    "actions", "constraints", "issued_by", "issued_at", "not_before",
    "expires_at", "state", "reason", "note", "revoked_at", "revoked_by",
    "revoke_reason"};
using grant_detail::kActions;
using grant_detail::kResourceTypes;
const std::set<std::string> kConstraintFields = {
    "metadata_fields", "operation_ids", "models", "resource_revision"};

bool ReadString(const Json& j, const std::string& key, bool required,
                bool allow_empty, std::string& out, std::string& error) {
    if (!j.contains(key) || j[key].is_null()) {
        out.clear();
        if (required) {
            error = "缺少 " + key;
            return false;
        }
        return true;
    }
    if (!j[key].is_string()) {
        error = key + " 必须是字符串";
        return false;
    }
    out = j[key].get<std::string>();
    if (!allow_empty && out.empty()) {
        error = key + " 不能为空";
        return false;
    }
    return true;
}

bool ReadInt(const Json& j, const std::string& key, bool required, int& out,
             std::string& error) {
    if (!j.contains(key) || j[key].is_null()) {
        if (required) {
            error = "缺少 " + key;
            return false;
        }
        return true;
    }
    if (!j[key].is_number_integer()) {
        error = key + " 必须是整数";
        return false;
    }
    try {
        const int64_t value = j[key].get<int64_t>();
        if (value < INT_MIN || value > INT_MAX) {
            error = key + " 超出范围";
            return false;
        }
        out = static_cast<int>(value);
    } catch (...) {
        error = key + " 超出范围";
        return false;
    }
    return true;
}

bool ReadStringArray(const Json& j, const std::string& key, bool required,
                     std::vector<std::string>& out, std::string& error) {
    out.clear();
    if (!j.contains(key) || j[key].is_null()) {
        if (required) {
            error = "缺少 " + key;
            return false;
        }
        return true;
    }
    if (!j[key].is_array() || j[key].empty()) {
        error = key + " 必须是非空字符串数组";
        return false;
    }
    std::set<std::string> seen;
    for (const auto& item : j[key]) {
        if (!item.is_string() || item.get<std::string>().empty()) {
            error = key + " 包含空值";
            return false;
        }
        const std::string value = item.get<std::string>();
        if (value.find('*') != std::string::npos) {
            error = key + " 不允许通配符";
            return false;
        }
        if (!seen.insert(value).second) {
            error = key + " 包含重复项";
            return false;
        }
        out.push_back(value);
    }
    return true;
}

bool ParseIssuer(const Json& j, const std::string& key, bool required,
                 std::string& type, std::string& id, std::string& error) {
    type.clear();
    id.clear();
    if (!j.contains(key) || j[key].is_null()) {
        if (required) {
            error = "缺少 " + key;
            return false;
        }
        return true;
    }
    if (!j[key].is_object()) {
        error = key + " 必须是对象";
        return false;
    }
    const Json& obj = j[key];
    for (auto it = obj.begin(); it != obj.end(); ++it) {
        if (it.key() != "subject_type" && it.key() != "subject_id") {
            error = key + " 含未知字段";
            return false;
        }
    }
    if (!ReadString(obj, "subject_type", true, false, type, error) ||
        !ReadString(obj, "subject_id", true, false, id, error)) {
        return false;
    }
    if (type != "human" && type != "ai") {
        error = key + ".subject_type 非法";
        return false;
    }
    return true;
}

bool ParseConstraints(const Json& j, const std::vector<std::string>& actions,
                      GrantConstraints& out, std::string& error) {
    if (!j.contains("constraints") || !j["constraints"].is_object()) {
        error = "constraints 必须是对象";
        return false;
    }
    const Json& c = j["constraints"];
    for (auto it = c.begin(); it != c.end(); ++it) {
        if (kConstraintFields.find(it.key()) == kConstraintFields.end()) {
            error = "constraints 含未知字段";
            return false;
        }
    }
    if (!ReadStringArray(c, "metadata_fields", false, out.metadata_fields,
                         error) ||
        !ReadStringArray(c, "operation_ids", false, out.operation_ids,
                         error) ||
        !ReadStringArray(c, "models", false, out.models, error)) {
        return false;
    }
    if (!ReadString(c, "resource_revision", false, false,
                    out.resource_revision, error)) {
        return false;
    }

    const bool needs_metadata =
        std::find(actions.begin(), actions.end(), "read_metadata") !=
        actions.end();
    const bool needs_operation =
        std::find(actions.begin(), actions.end(), "proxy_exec") !=
            actions.end() ||
        std::find(actions.begin(), actions.end(), "use_credential") !=
            actions.end();
    if (needs_metadata && out.metadata_fields.empty()) {
        error = "read_metadata 必须提供 metadata_fields";
        return false;
    }
    if (needs_operation && out.operation_ids.empty()) {
        error = "proxy_exec/use_credential 必须提供 operation_ids";
        return false;
    }
    return true;
}

bool ParseEvent(const Json& j, GrantEvent& out, std::string& error) {
    if (!j.is_object()) {
        error = "不是 JSON 对象";
        return false;
    }
    for (auto it = j.begin(); it != j.end(); ++it) {
        if (kTopFields.find(it.key()) == kTopFields.end()) {
            error = "含未知字段";  // 不写字段外的值。
            return false;
        }
    }

    if (!ReadInt(j, "schema_version", true, out.schema_version, error) ||
        out.schema_version != 1) {
        if (error.empty()) error = "schema_version 必须为 1";
        return false;
    }
    if (!ReadString(j, "event_id", true, false, out.event_id, error) ||
        !ReadString(j, "id", true, false, out.id, error) ||
        !ReadInt(j, "rev", true, out.rev, error) ||
        !ReadString(j, "op", true, false, out.op, error)) {
        return false;
    }
    if (out.op != "issue" && out.op != "revoke") {
        error = "op 非法";
        return false;
    }
    if ((out.op == "issue" && out.rev != 1) ||
        (out.op == "revoke" && out.rev != 2)) {
        error = "rev 与 op 不一致";
        return false;
    }

    if (out.op == "issue") {
        if (!j.contains("prev_event_id") || !j["prev_event_id"].is_null()) {
            error = "issue 的 prev_event_id 必须为 null";
            return false;
        }
    } else {
        if (!ReadString(j, "prev_event_id", true, false, out.prev_event_id,
                        error)) {
            return false;
        }
    }

    if (!ReadString(j, "authority_id", true, false, out.authority_id, error) ||
        !ReadInt(j, "authority_epoch", true, out.authority_epoch, error) ||
        !ReadString(j, "subject_type", true, false, out.subject_type, error) ||
        !ReadString(j, "subject_id", true, false, out.subject_id, error) ||
        !ReadString(j, "execution_node_id", true, true,
                    out.execution_node_id, error) ||
        !ReadString(j, "resource_type", true, false, out.resource_type, error) ||
        !ReadString(j, "resource_id", true, false, out.resource_id, error)) {
        return false;
    }
    if (out.authority_epoch < 0) {
        error = "authority_epoch 不能为负";
        return false;
    }
    if (out.subject_type != "human" && out.subject_type != "ai") {
        error = "subject_type 非法";
        return false;
    }
    if ((out.subject_type == "ai" && out.execution_node_id.empty()) ||
        out.execution_node_id.size() > 100) {
        error = "AI 必须指定执行设备；设备 ID 不得超过 100 个 UTF-8 字节";
        return false;
    }
    if (kResourceTypes.find(out.resource_type) == kResourceTypes.end()) {
        error = "resource_type 非法";
        return false;
    }
    if (out.execution_node_id.find('*') != std::string::npos ||
        out.resource_id.find('*') != std::string::npos) {
        error = "节点/资源 ID 不允许通配符";
        return false;
    }

    if (!j.contains("run_id")) {
        error = "缺少 run_id";
        return false;
    }
    if (j["run_id"].is_null()) {
        out.run_id.clear();
    } else if (j["run_id"].is_string()) {
        out.run_id = j["run_id"].get<std::string>();
    } else {
        error = "run_id 必须是字符串或 null";
        return false;
    }
    if (out.subject_type == "ai" && out.run_id.empty()) {
        error = "AI grant 必须提供 run_id";
        return false;
    }

    if (!ReadStringArray(j, "actions", true, out.actions, error)) return false;
    for (const std::string& action : out.actions) {
        if (kActions.find(action) == kActions.end()) {
            error = "actions 含未知动作";
            return false;
        }
    }
    if (!ParseConstraints(j, out.actions, out.constraints, error)) {
        return false;
    }
    if (!ParseIssuer(j, "issued_by", true, out.issued_by_type,
                     out.issued_by_id, error)) {
        return false;
    }

    if (!ReadString(j, "issued_at", true, false, out.issued_at, error) ||
        !ReadString(j, "expires_at", true, false, out.expires_at, error)) {
        return false;
    }
    if (!j.contains("not_before") || j["not_before"].is_null()) {
        out.not_before = out.issued_at;
    } else if (!ReadString(j, "not_before", true, false, out.not_before,
                           error)) {
        return false;
    }
    if (!parse_utc_rfc3339(out.issued_at, out.issued_epoch) ||
        !parse_utc_rfc3339(out.not_before, out.not_before_epoch) ||
        !parse_utc_rfc3339(out.expires_at, out.expires_epoch)) {
        error = "时间必须是 RFC3339 UTC";
        return false;
    }
    if (out.not_before_epoch < out.issued_epoch) {
        error = "not_before 早于 issued_at";
        return false;
    }
    if (out.expires_epoch <= out.issued_epoch ||
        out.expires_epoch <= out.not_before_epoch) {
        error = "expires_at 必须晚于生效时间";
        return false;
    }

    if (!ReadString(j, "state", true, false, out.state, error)) return false;
    if (out.op == "issue" && out.state != "active") {
        error = "issue 的 state 必须为 active";
        return false;
    }
    if (out.op == "revoke" && out.state != "revoked") {
        error = "revoke 的 state 必须为 revoked";
        return false;
    }

    if (!ReadString(j, "reason", true, false, out.reason, error)) return false;
    if (!ReadString(j, "note", false, true, out.note, error)) return false;

    if (out.op == "issue") {
        for (const char* field : {"revoked_at", "revoked_by", "revoke_reason"}) {
            if (j.contains(field) && !j[field].is_null()) {
                error = std::string("issue 不应包含 ") + field;
                return false;
            }
        }
    } else {
        if (!ReadString(j, "revoked_at", true, false, out.revoked_at, error) ||
            !ReadString(j, "revoke_reason", true, false, out.revoke_reason,
                        error)) {
            return false;
        }
        if (!parse_utc_rfc3339(out.revoked_at, out.revoked_epoch)) {
            error = "revoked_at 必须是 RFC3339 UTC";
            return false;
        }
        if (!ParseIssuer(j, "revoked_by", true, out.revoked_by_type,
                         out.revoked_by_id, error)) {
            return false;
        }
    }

    return true;
}

bool SameImmutable(const GrantEvent& a, const GrantEvent& b) {
    if (a.authority_id != b.authority_id ||
        a.authority_epoch != b.authority_epoch ||
        a.subject_type != b.subject_type || a.subject_id != b.subject_id ||
        a.run_id != b.run_id ||
        a.execution_node_id != b.execution_node_id ||
        a.resource_type != b.resource_type ||
        a.resource_id != b.resource_id || a.actions != b.actions ||
        a.issued_by_type != b.issued_by_type ||
        a.issued_by_id != b.issued_by_id || a.issued_at != b.issued_at ||
        a.not_before != b.not_before || a.expires_at != b.expires_at ||
        a.reason != b.reason) {
        return false;
    }
    if (a.constraints.metadata_fields != b.constraints.metadata_fields ||
        a.constraints.operation_ids != b.constraints.operation_ids ||
        a.constraints.models != b.constraints.models ||
        a.constraints.resource_revision != b.constraints.resource_revision) {
        return false;
    }
    return true;
}

// 先按 grant ID 汇集事件，再验证签发/撤销关系；仅排序不能修复坏链或重复事件。
bool BuildGrants(std::vector<GrantEvent>& events, std::vector<Grant>& grants,
                 std::string& error) {
    std::set<std::string> event_ids;
    for (const GrantEvent& event : events) {
        if (!event_ids.insert(event.event_id).second) {
            error = "event_id 重复";
            return false;
        }
    }

    std::map<std::string, std::vector<const GrantEvent*>> by_id;
    for (const GrantEvent& event : events) by_id[event.id].push_back(&event);

    grants.clear();
    for (const auto& item : by_id) {
        const GrantEvent* issue = nullptr;
        const GrantEvent* revoke = nullptr;
        for (const GrantEvent* event : item.second) {
            if (event->op == "issue") {
                if (issue) {
                    error = "grant 有多个 issue: " + item.first;
                    return false;
                }
                issue = event;
            } else if (event->op == "revoke") {
                if (revoke) {
                    error = "grant 有多个 revoke: " + item.first;
                    return false;
                }
                revoke = event;
            }
        }
        if (!issue) {
            error = "revoke 缺少 issue: " + item.first;
            return false;
        }
        if (revoke) {
            if (revoke->prev_event_id != issue->event_id) {
                error = "revoke 的 prev_event_id 不匹配: " + item.first;
                return false;
            }
            if (!SameImmutable(*issue, *revoke)) {
                error = "issue/revoke 的不可变字段不一致: " + item.first;
                return false;
            }
            if (revoke->revoked_epoch < issue->issued_epoch) {
                error = "revoke 时间早于 issue: " + item.first;
                return false;
            }
        }
        Grant grant;
        grant.issue = *issue;
        if (revoke) {
            grant.has_revoke = true;
            grant.revoke = *revoke;
        }
        grants.push_back(std::move(grant));
    }

    std::sort(grants.begin(), grants.end(),
              [](const Grant& a, const Grant& b) {
                  return a.issue.id < b.issue.id;
              });
    return true;
}

}  // namespace

bool parse_grant_event(const nlohmann::json& j, GrantEvent& out,
                       std::string& error) {
    out = GrantEvent{};
    return ParseEvent(j, out, error);
}

nlohmann::ordered_json grant_event_json(const GrantEvent& event) {
    nlohmann::ordered_json j;
    j["schema_version"] = event.schema_version;
    j["event_id"] = event.event_id;
    j["id"] = event.id;
    j["rev"] = event.rev;
    if (event.prev_event_id.empty()) {
        j["prev_event_id"] = nullptr;
    } else {
        j["prev_event_id"] = event.prev_event_id;
    }
    j["op"] = event.op;
    j["authority_id"] = event.authority_id;
    j["authority_epoch"] = event.authority_epoch;
    j["subject_type"] = event.subject_type;
    j["subject_id"] = event.subject_id;
    if (event.run_id.empty()) {
        j["run_id"] = nullptr;
    } else {
        j["run_id"] = event.run_id;
    }
    j["execution_node_id"] = event.execution_node_id;
    j["resource_type"] = event.resource_type;
    j["resource_id"] = event.resource_id;
    j["actions"] = event.actions;

    nlohmann::ordered_json constraints = nlohmann::ordered_json::object();
    if (!event.constraints.metadata_fields.empty()) {
        constraints["metadata_fields"] = event.constraints.metadata_fields;
    }
    if (!event.constraints.operation_ids.empty()) {
        constraints["operation_ids"] = event.constraints.operation_ids;
    }
    if (!event.constraints.models.empty()) {
        constraints["models"] = event.constraints.models;
    }
    if (!event.constraints.resource_revision.empty()) {
        constraints["resource_revision"] = event.constraints.resource_revision;
    }
    j["constraints"] = std::move(constraints);

    j["issued_by"] = {{"subject_type", event.issued_by_type},
                      {"subject_id", event.issued_by_id}};
    j["issued_at"] = event.issued_at;
    j["not_before"] = event.not_before.empty() ? event.issued_at
                                               : event.not_before;
    j["expires_at"] = event.expires_at;
    j["state"] = event.state;
    j["reason"] = event.reason;
    if (!event.note.empty()) j["note"] = event.note;
    if (event.op == "revoke") {
        j["revoked_at"] = event.revoked_at;
        j["revoked_by"] = {{"subject_type", event.revoked_by_type},
                           {"subject_id", event.revoked_by_id}};
        j["revoke_reason"] = event.revoke_reason;
    }
    return j;
}

// 坏 JSON/非法事件/坏链分别导致失败，不静默跳过，否则撤销可能被意外忽略。
GrantStore load_grants(const std::filesystem::path& path) {
    std::error_code type_error;
    if (std::filesystem::is_directory(path, type_error)) return load_grant_directory(path);
    GrantStore store;
    if (path.empty()) {
        store.error_code = "grants_unreadable";
        store.error = "缺少 grants 文件";
        return store;
    }
    std::error_code ec;
    if (!std::filesystem::exists(path, ec) ||
        !std::filesystem::is_regular_file(path, ec) || ec) {
        store.error_code = "grants_unreadable";
        store.error = "无法读取 grants 文件";
        return store;
    }

    std::ifstream in(path, std::ios::binary);
    if (!in) {
        store.error_code = "grants_unreadable";
        store.error = "无法打开 grants 文件";
        return store;
    }

    return LoadGrantStream(in);
}

namespace {
GrantStore LoadGrantStream(std::istream& in,GrantSourceRows* rows) {
    GrantStore store;
    GrantSourceRows captured;
    std::vector<GrantEvent> events;
    pipeline::JsonlReader reader(in, rows?pipeline::JsonlWhitespace::CWhitespace:pipeline::JsonlWhitespace::JsonWhitespace);
    pipeline::JsonlRow input;
    while (reader.Next(input)) {
        const auto& j = input.object;
        if (j.is_discarded() || !j.is_object()) {
            store.error_code = "grants_invalid";
            store.error = "grant 第 " + std::to_string(input.line) +
                          " 行不是 JSON 对象";
            return store;
        }
        GrantEvent event;
        std::string error;
        if (!ParseEvent(j, event, error)) {
            store.error_code = "grants_invalid";
            store.error = "grant 第 " + std::to_string(input.line) +
                          " 行: " + error;
            return store;
        }
        if(rows)captured.emplace_back(event.id,input.text);
        events.push_back(std::move(event));
    }
    if (in.bad() || (!in.eof() && in.fail())) {
        store.error_code = "grants_unreadable";
        store.error = "读取 grants 文件失败";
        return store;
    }

    std::string error;
    if (!BuildGrants(events, store.grants, error)) {
        store.error_code = "chain_conflict";
        store.error = "grant 事件链冲突: " + error;
        return store;
    }
    store.event_count = events.size();
    if (!events.empty()) store.tail_event_id = events.back().event_id;
    if(rows)*rows=std::move(captured);
    store.ok = true;
    return store;
}
} // namespace

std::filesystem::path grant_partition(const std::filesystem::path& directory,
                                      const std::string& node) {
    if (node.empty()) return directory / L"unscoped.jsonl";
    static constexpr char hex[] = "0123456789abcdef";
    std::string name = "device-";
    for (unsigned char c : node) {
        name += hex[c >> 4];
        name += hex[c & 15];
    }
    return directory / (name + ".jsonl");
}
std::vector<std::filesystem::path> grant_files(const std::filesystem::path& directory,
                                               std::string& error) {
    error.clear();
    std::vector<std::filesystem::path> files;
    std::error_code ec;
    if (!std::filesystem::is_directory(directory, ec) || ec) {
        error = "授权目录不存在或不可读";
        return files;
    }
    for (std::filesystem::directory_iterator it(directory, ec), end;
         !ec && it != end; it.increment(ec)) {
        const auto name = it->path().filename().u8string();
        if (name == "definition.jsonl" || name == "folder-contract.jsonl" ||
            it->path().extension() != L".jsonl") continue;
        const auto status = it->symlink_status(ec);
        if (ec || status.type() != std::filesystem::file_type::regular) {
            error = "授权集合必须是普通文件";
            return {};
        }
        if (name != "unscoped.jsonl") {
            const auto bytes = name.size() >= 13 ? name.size() - 13 : 0;
            const bool canonical = name.rfind("device-", 0) == 0 &&
                bytes >= 2 && bytes <= 200 && bytes % 2 == 0 &&
                std::all_of(name.begin() + 7, name.end() - 6, [](char c) {
                    return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f');
                });
            if (!canonical) {
                error = "授权文件名不符合设备分区契约";
                return {};
            }
        }
        files.push_back(it->path());
    }
    if (ec) { error = "无法枚举授权目录"; return {}; }
    std::sort(files.begin(), files.end());
    return files;
}
// 每个分区先独立重放，再核对设备归属与全目录唯一性；一次聚合并不是跨文件原子快照。
GrantStore load_grant_directory(const std::filesystem::path& directory) {
    GrantStore out;
    std::string error;
    const auto files = grant_files(directory, error);
    if (!error.empty()) {
        out.error_code = "grants_unreadable"; out.error = error;
        return out;
    }
    std::set<std::string> ids, events;
    for (const auto& file : files) {
        auto part = load_grants(file);
        if (!part.ok) return part;
        for (auto& grant : part.grants) {
            if (grant_partition(directory, grant.issue.execution_node_id) != file ||
                !ids.insert(grant.issue.id).second || !events.insert(grant.issue.event_id).second ||
                (grant.has_revoke && !events.insert(grant.revoke.event_id).second)) {
                out.error_code = "chain_conflict";
                out.error = "授权分区、grant ID 或 event ID 冲突";
                return out;
            }
            out.grants.push_back(std::move(grant));
        }
        out.event_count += part.event_count;
    }
    std::sort(out.grants.begin(), out.grants.end(), [](const auto& a, const auto& b) {
        return a.issue.id < b.issue.id;
    });
    // 目录没有虚构的全局物理尾；CAS 始终使用目标设备文件的尾事件。
    out.ok = true;
    return out;
}

}  // namespace cred
