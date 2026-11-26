// CAS（比较预期版本后写入）用于拒绝过期提交；具体比较修订号还是尾事件，以本文件接口为准。
// 三类实体写入共用备份、锁内重读、追加和写后核验，领域校验仍各自保留。
// 预览与提交分别检查修订，避免确认期间的修改被覆盖；备份恢复不是跨文件事务。
#include "pipeline/L3_1-Credentials/L4_1_2-EntityWrite.h"
#include "pipeline/L2-Common/L2_1-SnapshotQuery.h"
#include "pipeline/L1-Core/L1-Text.h"

#include <algorithm>
#include <atomic>
#include <limits>
#include <cctype>
#include <fstream>
#include <set>
#include <string>
#include <vector>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include "pipeline/L2-Common/L2_1-FolderAudit.h"
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include "pipeline/L2-Common/L2_1-FolderSupport.h"
#include "pipeline/L3_2-Permissions/L4_2_1-Placements.h"
#include "pipeline/L2-Common/L2_2-Platform.h"
#include "pipeline/L3_3-Proxy/L4_3_1-ServiceApi.h"

namespace cred {
namespace {

constexpr size_t kMaxSecretBytes = 64 * 1024;

const FolderRow* FindUniqueCurrent(const FolderFile* file,
                                   const std::string& id, bool& ambiguous) {
    return find_unique_row(file, ambiguous, [&](const FolderRow& row) {
        return row.key == id || field_raw(row.obj, "id") == id;
    });
}

const FolderRow* FindEntityCurrent(const FolderLoad& load,const std::string& identity,
                                   const std::string& id,bool& ambiguous){
    const auto rows=collect_folder_entity(load,identity);
    if(!FindUniqueCurrent(&rows,id,ambiguous)||ambiguous)return nullptr;
    return FindUniqueCurrent(find_entity_file(load,identity,id),id,ambiguous);
}

// 先定位已有 ID；新记录只接受唯一集合或明确的 kind 路由。
// 已有 ID 先定位原文件；新建必须有唯一集合或明确的 kind 路由，不任选第一个同类文件。
const FolderFile* SelectWriteFile(const FolderLoad& load,const std::string& identity,
                                  const std::string& id,const std::string& kind,bool& ambiguous){
    if(FindEntityCurrent(load,identity,id,ambiguous))return find_entity_file(load,identity,id);
    if(ambiguous)return nullptr;
    if(const auto* only=find_entity_file(load,identity))return only;
    if(kind.empty())return nullptr;
    const FolderFile* selected=nullptr;
    for(const auto& file:load.files)if(file.contract.identity==identity){
        const bool matches=field_raw(file.contract.defaults,"kind")==kind||
            std::any_of(file.current_rows.begin(),file.current_rows.end(),[&](const auto& row){return field_raw(row.obj,"kind")==kind;});
        if(!matches)continue;
        if(selected)return nullptr;
        selected=&file;
    }
    return selected;
}

// 三实体预览及持锁检查共用CAS；调用点保留检查次序和专用诊断。
template<class Result>
bool CheckRevision(const FolderRow* current, int expected, const char* error, Result& result) {
    if (current && current->rev == std::numeric_limits<int>::max()) {
        result.code = "revision_exhausted";
        result.error = "修订号已达到上限";
        return false;
    }
    if (!current || expected < 0 || current->rev == expected) return true;
    result.code = "cas_conflict";
    result.error = error;
    return false;
}

template<class Result>
bool PreviewEntityWrite(const FolderRow* current, bool apply, Result& result) {
    result.action = current ? "update" : "create";
    result.rev = current ? current->rev + 1 : 1;
    if (apply) return false;
    result.ok = true;
    result.code = "dry_run";
    return true;
}

bool ValidId(const std::string& text) {
    if (text.empty() || text.size() > 128 || has_control_chars(text)) return false;
    for (unsigned char c : text) {
        if (!(std::isalnum(c) || c == '-' || c == '_' || c == '.')) {
            return false;
        }
    }
    return true;
}

bool ValidSecret(const std::string& secret, std::string& error) {
    if (secret.empty()) {
        error = "secret 不能为空";
        return false;
    }
    if (secret.size() > kMaxSecretBytes) {
        error = "secret 过长";
        return false;
    }
    for (unsigned char c : secret) {
        if (c == '\r' || c == '\n' || c == '\0') {
            error = "secret 不能包含换行或 NUL";
            return false;
        }
    }
    return true;
}

bool KnownKind(const std::string& kind) {
    static const std::set<std::string> kKinds = {
        "password", "token", "pat", "api_key", "oauth_refresh", "jwt",
        "session", "ssh_key", "certificate", "license", "wifi", "otp_seed"};
    return kKinds.find(kind) != kKinds.end();
}

bool KnownCategory(const std::string& category) {
    static const std::set<std::string> kCategories = {
        "ai", "search", "cloud", "device", "service", "code-host", "social",
        "life", "other"};
    return kCategories.find(category) != kCategories.end();
}

const FolderRow* FindService(const FolderLoad& load, const std::string& id,
                             bool& ambiguous) {
    return FindEntityCurrent(load, "service", id, ambiguous);
}

bool ValidPlacementId(const std::string& id) {
    if (id.empty() || id.size() > 192 || has_control_chars(id)) return false;
    for (unsigned char c : id) {
        if (!(std::isalnum(c) || c == '-' || c == '_' || c == '.' ||
              c == '@')) {
            return false;
        }
    }
    return true;
}

bool ValidPlacementState(const std::string& state) {
    return state == "present" || state == "missing";
}

bool ContainsSecretKey(const nlohmann::json& value, const std::string& path) {
    if (value.is_object()) {
        static const std::set<std::string> kBanned = {
            "secret", "auth_key", "password", "passwd", "token", "api_key",
            "access_key"};
        for (auto it = value.begin(); it != value.end(); ++it) {
            const std::string key = lower_ascii(it.key());
            if (kBanned.find(key) != kBanned.end()) return true;
            if (ContainsSecretKey(it.value(), path + "." + it.key())) return true;
        }
    } else if (value.is_array()) {
        for (const auto& item : value) {
            if (ContainsSecretKey(item, path)) return true;
        }
    }
    return false;
}

bool BackupFile(const std::filesystem::path& folder,
                const std::string& file_name, const std::string& tag,
                bool enabled, std::string& backup_path, std::string& error) {
    backup_path.clear();
    const std::filesystem::path source = folder / file_name;
    std::error_code ec;
    if (!std::filesystem::exists(source, ec)) return true;
    if (!enabled) return true;
    std::string stamp = now_iso8601_utc();
    for (char& c : stamp) {
        if (!std::isalnum(static_cast<unsigned char>(c))) c = '-';
    }
    stamp += "-" + std::to_string(GetCurrentProcessId());
    const auto root = folder.parent_path() / "creds-snapshots";
    std::filesystem::create_directories(root, ec);
    if (ec) {
        error = "无法创建备份目录";
        return false;
    }
    static std::atomic<unsigned long long> sequence{0};
    std::filesystem::path dir;
    bool created = false;
    for (int attempt = 0; attempt < 128 && !created; ++attempt) {
        dir = root / (stamp + "-" + tag + "-" + std::to_string(sequence.fetch_add(1)));
        created = std::filesystem::create_directory(dir, ec);
        if (ec) { error = "无法创建备份目录"; return false; }
    }
    if (!created) { error = "无法分配独立备份目录"; return false; }
    const std::filesystem::path target = dir / file_name;
    std::filesystem::copy_file(source, target,
                               std::filesystem::copy_options::none,
                               ec);
    if (ec) {
        error = "备份失败";
        return false;
    }
    backup_path = target.u8string();
    return true;
}

bool RestoreBackup(const std::filesystem::path& folder,
                   const std::string& file_name,
                   const std::string& backup_path, std::string& error) {
    if (backup_path.empty()) return false;
    std::error_code ec;
    std::filesystem::copy_file(
        std::filesystem::u8path(backup_path), folder / file_name,
        std::filesystem::copy_options::overwrite_existing, ec);
    if (ec) {
        error = "从备份恢复失败";
        return false;
    }
    return true;
}

// 共同写入准备阶段：持锁备份后重读，领域校验仍消费本次快照。
template<class Options, class Result>
// 锁覆盖备份、重读和后续追加/核验；锁内新快照替代预览指针。
bool PrepareEntityWrite(const Options& options, const FolderFile& file,
                        const std::string& tag, FolderWriteSession& session,
                        FolderLoad& locked, Result& result, std::string& error) {
    if (!session.Acquire(options.folder / file.contract.file, error)) {
        result.code = "lock_busy";
    } else if (!BackupFile(options.folder, file.contract.file, tag, options.backup,
                           result.backup_path, error)) {
        result.code = "backup_failed";
    } else {
        locked = load_folder(options.folder);
        if (locked.ok) return true;
        result.code = "folder_unavailable";
        error = "加锁后无法重新加载凭证夹";
    }
    result.error = error;
    return false;
}

template<class Result>
// 恢复可能失败或没有备份；结果必须保留差别，不能把已发生写入说成完全无副作用。
void RollbackEntityWrite(const std::filesystem::path& folder,
                         const FolderFile& file, const char* code,
                         const std::string& error, Result& result) {
    std::string restore_error;
    const bool restored = RestoreBackup(folder, file.contract.file,
                                         result.backup_path, restore_error);
    result.code = code;
    result.error = error + (restored ? "；已从备份恢复" : "；备份恢复失败");
}

// 三种实体共用追加、核验和失败回滚；校验函数只在写入成功后执行。
template<class Result, class Verify>
// 先追加后核验；核验失败尝试恢复，只有写入与核验都通过才设置 ok/applied。
bool CommitEntityWrite(const std::filesystem::path& folder, const FolderFile& file,
                       const FolderRow* current, const nlohmann::json& row,
                       FolderWriteSession& session, Result& result, Verify verify) {
    std::string error;
    const bool written = current
        ? append_update(folder, file.contract, *current, row, session, error)
        : append_create(folder, file.contract, row, session, error);
    if (!written) {
        result.code = "write_failed";
        result.error = error;
        return false;
    }
    if (!verify(error)) {
        RollbackEntityWrite(folder, file, "verify_failed", error, result);
        return false;
    }
    result.ok = result.applied = true;
    result.code = "ok";
    return true;
}

// 写后重读、唯一行与修订检查只有一个实现；调用方保有快照寿命。
const FolderRow* ReloadEntity(const std::filesystem::path& folder,
                              const char* identity, const std::string& id,
                              int expected_rev, const char* label, bool active,
                              FolderLoad& after, std::string& error) {
    after = load_folder(folder);
    if (!after.ok) {
        error = "写入后无法重新加载凭证夹";
        return nullptr;
    }
    bool ambiguous = false;
    const auto* row = FindEntityCurrent(after, identity, id, ambiguous);
    if (ambiguous || !row || row->deleted || (active && !row_state_active(*row))) {
        error = std::string("写入后找不到 ") + label;
        return nullptr;
    }
    if (expected_rev >= 0 && row->rev != expected_rev) {
        error = std::string("写入后 ") + (std::string(label) == "placement" ? "placement " : "") +
                "rev 与预期不一致";
        return nullptr;
    }
    return row;
}

bool ReloadPlacement(const std::filesystem::path& folder,
                     const std::string& id, int expected_rev,
                     const std::string& credential_id,
                     const std::string& device_id,
                     const std::string& state, std::string& error) {
    FolderLoad after;
    const auto* row = ReloadEntity(folder, "placement", id, expected_rev,
                                    "placement", false, after, error);
    if (!row) return false;
    if (field_raw(row->obj, "credential_id") != credential_id) {
        error = "写入后 credential_id 不一致";
        return false;
    }
    if (field_raw(row->obj, "device_id") != device_id) {
        error = "写入后 device_id 不一致";
        return false;
    }
    if (!state.empty() && field_raw(row->obj, "state") != state) {
        error = "写入后 state 不一致";
        return false;
    }
    return true;
}

bool FindSemanticPlacement(const FolderLoad& load,
                           const std::string& credential_id,
                           const std::string& device_id,
                           const FolderRow*& out, std::string& error) {
    out = nullptr;
    for(const auto& file:load.files)if(file.contract.identity=="placement")
    for (const FolderRow& row : file.current_rows) {
        if (row.deleted) continue;
        if (field_raw(row.obj, "credential_id") != credential_id) continue;
        if (field_raw(row.obj, "device_id") != device_id) continue;
        if (out) {
            error = "同一 credential/device 存在多个 placement";
            return false;
        }
        out = &row;
    }
    return true;
}

void AuditWrite(const std::string& id, const std::string& service_id,
                const std::string& action, const std::string& result,
                const std::string& note) {
    FolderAuditEvent event;
    event.credential_id = id;
    event.action = action;
    event.caller = "hermes-cli";
    event.result = result;
    event.note = note;
    event.service_id = service_id;
    std::string error;
    append_folder_audit("", event, error);
}

bool ReloadCredential(const std::filesystem::path& folder,
                      const std::string& id, int expected_rev,
                      const std::string& secret_field,
                      const std::string& secret, std::string& error) {
    FolderLoad after;
    const auto* row = ReloadEntity(folder, "credential", id, expected_rev,
                                    "active credential", true, after, error);
    if (!row) return false;
    if (field_raw(row->obj, secret_field) != secret) {
        error = "写入后 secret 校验失败";
        return false;
    }
    return true;
}

bool ReloadService(const std::filesystem::path& folder,
                   const std::string& id, int expected_rev,
                   std::string& error) {
    FolderLoad after;
    return ReloadEntity(folder, "service", id, expected_rev,
                         "service", false, after, error) != nullptr;
}

}  // namespace

// 凭证保留未知字段并单独处理秘密；预览成功不能作为之后无条件提交的授权。
CredentialUpsertResult UpsertCredential(const CredentialUpsertOptions& options) {
    CredentialUpsertResult result;
    result.id = options.id;
    if (options.folder.empty() || !ValidId(options.id)) {
        result.code = "bad_input";
        result.error = "folder/id 非法";
        return result;
    }
    if (!ValidSecret(options.secret, result.error)) {
        result.code = "bad_input";
        return result;
    }
    result.secret_set = true;
    if (!KnownKind(options.kind) || !KnownCategory(options.category)) {
        result.code = "bad_input";
        result.error = "kind/category 非法";
        return result;
    }
    for (const std::string& field : {options.host, options.username,
                                     options.app_id, options.env, options.scope,
                                     options.endpoint, options.origin}) {
        if (has_control_chars(field)) {
            result.code = "bad_input";
            result.error = "字段含控制字符";
            return result;
        }
    }
    const FolderLoad load = load_folder(options.folder);
    if (!load.ok) {
        result.code = "folder_unavailable";
        result.error = "凭证夹不可读";
        return result;
    }
    bool ambiguous = false;
    const FolderFile* credentials = SelectWriteFile(load, "credential", options.id, options.kind, ambiguous);
    if(ambiguous){result.code="duplicate_current";result.error="credential id 不唯一";return result;}
    if (!credentials || credentials->contract.secret_field.empty() ||
        credentials->contract.key_fields.size() != 1 ||
        credentials->contract.key_fields[0] != "id") {
        result.code = "unsupported_contract";
        result.error = "credentials 契约不支持 id/secret 映射";
        return result;
    }
    const std::string secret_field = credentials->contract.secret_field;
    if (!options.service_id.empty() && !options.allow_missing_service) {
        bool ambiguous = false;
        const FolderRow* service =
            FindService(load, options.service_id, ambiguous);
        if (ambiguous || !service || service->deleted || !row_state_active(*service)) {
            result.code = "service_not_found";
            result.error = "service 不存在或不是 active";
            return result;
        }
    } else if (options.service_id.empty() && !options.allow_missing_service) {
        result.code = "service_required";
        result.error = "需要 service_id";
        return result;
    }
    if (!options.app_id.empty()) {
        bool ambiguous = false;
        const FolderRow* app =
            FindEntityCurrent(load, "app", options.app_id,
                              ambiguous);
        if (ambiguous || !app || app->deleted || !row_state_active(*app)) {
            result.code = "app_not_found";
            result.error = "app 不存在或不是 active";
            return result;
        }
    }

    ambiguous = false;
    const FolderRow* current =
        FindUniqueCurrent(credentials, options.id, ambiguous);
    if (ambiguous) {
        result.code = "duplicate_current";
        result.error = "credential id 不唯一";
        return result;
    }
    if (current && current->deleted) {
        result.code = "credential_deleted";
        result.error = "credential 已删除；请人工恢复或使用新 id";
        return result;
    }
    if (current && !row_state_active(*current)) {
        result.code = "credential_archived";
        result.error = "credential 不是 active；请人工恢复";
        return result;
    }
    if (current && !options.allow_update) {
        result.code = "update_not_allowed";
        result.error = "已存在且禁止 update";
        return result;
    }
    if (!current && !options.allow_create) {
        result.code = "create_not_allowed";
        result.error = "不存在且禁止 create";
        return result;
    }
    if (!CheckRevision(current, options.expected_rev, "当前 rev 与 expected-rev 不一致", result)) return result;
    if (PreviewEntityWrite(current, options.apply, result)) return result;

    FolderWriteSession session;
    std::string error;
    FolderLoad locked_load;
    if (!PrepareEntityWrite(options, *credentials, "credential-upsert", session,
                             locked_load, result, error)) return result;
    const FolderFile* locked_credentials =
        SelectWriteFile(locked_load, "credential", options.id, options.kind, ambiguous);
    if(!locked_credentials||locked_credentials->contract.file!=credentials->contract.file||
       locked_credentials->contract.secret_field!=secret_field||locked_credentials->contract.key_fields!=credentials->contract.key_fields){
        result.code="cas_conflict";result.error="加锁后 credential 目标集合发生变化";return result;
    }
    ambiguous = false;
    const FolderRow* locked_current =
        FindUniqueCurrent(locked_credentials, options.id, ambiguous);
    if (ambiguous || (locked_current && locked_current->deleted)) {
        result.code = "cas_conflict";
        result.error = "加锁后当前行发生变化";
        return result;
    }
    if (!CheckRevision(locked_current, options.expected_rev, "加锁后 rev 与 expected-rev 不一致", result)) return result;
    if (!locked_current && !options.allow_create) {
        result.code = "create_not_allowed";
        result.error = "加锁后记录不存在";
        return result;
    }
    if (locked_current && !options.allow_update) {
        result.code = "update_not_allowed";
        result.error = "加锁后记录已存在";
        return result;
    }

    nlohmann::json row;
    if (!locked_current) {
        row = {{"v", 3},
               {"entity", "credential"},
               {"id", options.id},
               {"origin", options.origin}};
    } else {
        row = locked_current->obj;
        row["v"] = 3;
        if (!row.contains("entity")) row["entity"] = "credential";
    }
    // 创建与更新共用准备阶段，只有实际追加动作不同。
    row["kind"] = options.kind;
    row["category"] = options.category;
    row["state"] = "active";
    row["origin"] = options.origin;
    if (!options.service_id.empty()) row["service_id"] = options.service_id;
    if (!options.host.empty()) row["host"] = options.host;
    if (!options.username.empty()) row["username"] = options.username;
    if (!options.app_id.empty()) row["app_id"] = options.app_id;
    if (!options.env.empty()) row["env"] = options.env;
    if (!options.scope.empty()) row["scope"] = options.scope;
    if (!options.endpoint.empty()) row["endpoint"] = options.endpoint;
    row[secret_field] = options.secret;
    if (!CommitEntityWrite(options.folder, *locked_credentials, locked_current, row, session,
                            result, [&](std::string& verify_error) {
        return ReloadCredential(options.folder, options.id, result.rev, secret_field,
                                 options.secret, verify_error);
    })) return result;
    AuditWrite(options.id, options.service_id, "credential_write", "ok",
               result.action);
    return result;
}

// 服务写入检查 API 配置与引用；不可凭同名字段就假定与 Node 运行解析支持完全相同。
ServiceUpsertResult UpsertService(const ServiceUpsertOptions& options) {
    ServiceUpsertResult result;
    if (options.folder.empty() || !options.row.is_object()) {
        result.code = "bad_input";
        result.error = "folder/row 非法";
        return result;
    }
    nlohmann::json candidate = options.row;
    result.id = candidate.value("id", "");
    if (!ValidId(result.id)) {
        result.code = "bad_input";
        result.error = "service id 非法";
        return result;
    }
    if (ContainsSecretKey(candidate, "service")) {
        result.code = "service_contains_secret";
        result.error = "service 行不能包含 secret/auth_key/password/token 字段";
        return result;
    }
    candidate["v"] = 3;
    candidate["entity"] = "service";
    if (!candidate.contains("state") || !candidate["state"].is_string() ||
        candidate["state"].get<std::string>().empty()) {
        candidate["state"] = "active";
    }
    candidate["origin"] = options.origin;
    if (!options.origin.empty() && has_control_chars(options.origin)) {
        result.code = "bad_input";
        result.error = "origin 非法";
        return result;
    }
    if (!options.allow_private_network && candidate.contains("api") &&
        candidate["api"].is_object() && candidate["api"].contains("allow_private_network") &&
        candidate["api"]["allow_private_network"].is_boolean() &&
        candidate["api"]["allow_private_network"].get<bool>()) {
        result.code = "private_network_denied";
        result.error = "service-upsert 不允许开启 allow_private_network";
        return result;
    }

    const FolderLoad load = load_folder(options.folder);
    if (!load.ok) {
        result.code = "folder_unavailable";
        result.error = "凭证夹不可读";
        return result;
    }
    bool ambiguous = false;
    const FolderFile* services = SelectWriteFile(load, "service", result.id, {}, ambiguous);
    if(ambiguous){result.code="duplicate_current";result.error="service id 不唯一";return result;}
    if (!services || services->contract.key_fields.size() != 1 ||
        services->contract.key_fields[0] != "id") {
        result.code = "unsupported_contract";
        result.error = "services 契约不支持 id";
        return result;
    }
    if (candidate.contains("api") && candidate["api"].is_object()) {
        nlohmann::json active_candidate = candidate;
        active_candidate["state"] = "active";
        const ServiceApiResult api = parse_service_api(active_candidate, load);
        if (!api.ok) {
            result.code = "service_api_invalid";
            result.error = api.code + " " + api.message;
            return result;
        }
    }

    ambiguous = false;
    const FolderRow* current =
        FindUniqueCurrent(services, result.id, ambiguous);
    if (ambiguous) {
        result.code = "duplicate_current";
        result.error = "service id 不唯一";
        return result;
    }
    if (current && current->deleted) {
        result.code = "service_deleted";
        result.error = "service 已删除；请人工恢复";
        return result;
    }
    if (current && !row_state_active(*current)) {
        result.code = "service_archived";
        result.error = "service 不是 active；请人工恢复";
        return result;
    }
    const std::string candidate_state = candidate.value("state", "active");
    const std::string current_state =
        current ? field_raw(current->obj, "state") : std::string();
    if (!current && candidate_state != "active") {
        result.code = "service_state_denied";
        result.error = "新建 service 必须是 active";
        return result;
    }
    if (current && candidate_state != (current_state.empty() ? "active"
                                                             : current_state)) {
        result.code = "service_state_denied";
        result.error = "service-upsert 不能修改 state";
        return result;
    }
    if (!CheckRevision(current, options.expected_rev, "当前 rev 与 expected-rev 不一致", result)) return result;
    if (PreviewEntityWrite(current, options.apply, result)) return result;

    FolderWriteSession session;
    std::string error;
    FolderLoad locked_load;
    if (!PrepareEntityWrite(options, *services, "service-upsert", session,
                             locked_load, result, error)) return result;
    const FolderFile* locked_services =
        SelectWriteFile(locked_load, "service", result.id, {}, ambiguous);
    if(!locked_services||locked_services->contract.file!=services->contract.file||locked_services->contract.key_fields!=services->contract.key_fields){
        result.code="cas_conflict";result.error="加锁后 service 目标集合发生变化";return result;
    }
    ambiguous = false;
    const FolderRow* locked_current =
        FindUniqueCurrent(locked_services, result.id, ambiguous);
    if (ambiguous) {
        result.code = "cas_conflict";
        result.error = "加锁后 service id 不唯一";
        return result;
    }
    if (!CheckRevision(locked_current, options.expected_rev, "加锁后 rev 与 expected-rev 不一致", result)) return result;

    nlohmann::json row;
    if (!locked_current) {
        row = candidate;
    } else {
        row = locked_current->obj;
        nlohmann::json patch = candidate;
        for (const char* system :
             {"v", "entity", "rev", "op", "created", "created_ts",
              "updated_ts"}) {
            patch.erase(system);
        }
        for (auto it = patch.begin(); it != patch.end(); ++it) {
            row[it.key()] = it.value();
        }
        row["v"] = 3;
        if (!row.contains("entity")) row["entity"] = "service";
        row["origin"] = options.origin;
    }
    if (!CommitEntityWrite(options.folder, *locked_services, locked_current, row, session,
                            result, [&](std::string& verify_error) {
        return ReloadService(options.folder, result.id, result.rev, verify_error);
    })) return result;
    AuditWrite("", result.id, "service_write", "ok", result.action);
    return result;
}

// 除 ID 外还需按凭证+设备防止语义重复；skip/update 是显式选项，不能默默覆盖。
PlacementUpsertResult UpsertPlacement(const PlacementUpsertOptions& options) {
    PlacementUpsertResult result;
    result.credential_id = options.credential_id;
    result.device_id = options.device_id;
    if (options.folder.empty() || !ValidId(options.credential_id) ||
        options.device_id.empty()) {
        result.code = "bad_input";
        result.error = "folder/credential_id/device_id 非法";
        return result;
    }
    if (has_control_chars(options.origin) ||
        options.note.find('\0') != std::string::npos) {
        result.code = "bad_input";
        result.error = "origin/note 非法";
        return result;
    }

    const FolderLoad load = load_folder(options.folder);
    if (!load.ok) {
        result.code = "folder_unavailable";
        result.error = "凭证夹不可读";
        return result;
    }
    if (!has_folder_entity(load,"placement")) {
        result.code = "unsupported_contract";
        result.error = "placements 契约不支持 id";
        return result;
    }
    bool ambiguous = false;
    const FolderRow* credential =
        FindEntityCurrent(load, "credential",
                          options.credential_id, ambiguous);
    if (ambiguous || !credential || credential->deleted) {
        result.code = "credential_not_found";
        result.error = "credential 不存在";
        return result;
    }
    if (!row_state_active(*credential)) {
        result.code = "credential_archived";
        result.error = "credential 不是 active";
        return result;
    }
    const std::string service_id = field_raw(credential->obj, "service_id");

    const std::string& device = options.device_id;
    const auto* device_row = FindEntityCurrent(load, "device", device, ambiguous);
    if (ambiguous || !device_row || device_row->deleted || !row_state_active(*device_row)) {
        result.code = device_row && !device_row->deleted && !ambiguous ? "device_not_active" : "device_not_found";
        result.error = "需要唯一且 active 的 devices.id";
        return result;
    }
    result.device_id = device;
    const std::string id = options.credential_id + "@" + device;
    if (!ValidPlacementId(id)) {
        result.code = "bad_input";
        result.error = "placement id 非法";
        return result;
    }
    result.id = id;

    const FolderRow* current = nullptr;
    if (!FindSemanticPlacement(load, options.credential_id, device, current,
                               result.error)) {
        result.code = "duplicate_placement";
        return result;
    }
    bool id_ambiguous = false;
    const FolderRow* direct =
        FindEntityCurrent(load, "placement", id, id_ambiguous);
    if (id_ambiguous) {
        result.code = "duplicate_current";
        result.error = "placement id 不唯一";
        return result;
    }
    if (direct && direct->deleted) {
        result.code = "placement_deleted";
        result.error = "placement 已删除；请人工恢复";
        return result;
    }
    if (direct) current = direct;
    const std::string target_id =
        current ? field_raw(current->obj, "id") : id;
    result.id = target_id;
    const auto* placements=SelectWriteFile(load,"placement",target_id,{},id_ambiguous);
    if(!placements||placements->contract.key_fields!=std::vector<std::string>{"id"}){
        result.code="unsupported_contract";result.error="placement 目标集合不唯一或不支持 id";return result;
    }

    if (current && current->deleted) {
        result.code = "placement_deleted";
        result.error = "placement 已删除；请人工恢复";
        return result;
    }
    if (current && options.skip_existing) {
        result.ok = true;
        result.code = "skipped";
        result.skipped = true;
        result.action = "skip";
        result.rev = current->rev;
        result.id = field_raw(current->obj, "id");
        return result;
    }
    if (current && !options.allow_update) {
        result.code = "update_not_allowed";
        result.error = "placement 已存在且禁止 update";
        return result;
    }
    if (!current && !options.allow_create) {
        result.code = "create_not_allowed";
        result.error = "placement 不存在且禁止 create";
        return result;
    }
    if (!CheckRevision(current, options.expected_rev, "当前 placement rev 与 expected-rev 不一致", result)) return result;

    const std::string state = options.state_set
        ? options.state
        : (current ? field_raw(current->obj, "state") : std::string("present"));
    if (state.empty()) {
        result.code = "bad_input";
        result.error = "state 不能为空";
        return result;
    }
    if (!ValidPlacementState(state)) {
        result.code = "bad_input";
        result.error = "state 非法";
        return result;
    }
    const std::string origin = !options.origin.empty()
        ? options.origin
        : (current ? field_raw(current->obj, "origin")
                   : std::string("hermes-authorized"));
    if (origin.empty()) {
        result.code = "bad_input";
        result.error = "origin 不能为空";
        return result;
    }

    if (PreviewEntityWrite(current, options.apply, result)) return result;

    FolderWriteSession session;
    std::string error;
    FolderLoad locked_load;
    if (!PrepareEntityWrite(options, *placements, "placement-upsert", session,
                             locked_load, result, error)) return result;
    const FolderFile* locked_placements =
        SelectWriteFile(locked_load, "placement", target_id, {}, id_ambiguous);
    if(!locked_placements||locked_placements->contract.file!=placements->contract.file||locked_placements->contract.key_fields!=placements->contract.key_fields){
        result.code="cas_conflict";result.error="加锁后 placement 目标集合发生变化";return result;
    }
    const FolderRow* locked_current = nullptr;
    if (!FindSemanticPlacement(locked_load, options.credential_id, device,
                               locked_current, error)) {
        result.code = "duplicate_placement";
        result.error = error;
        return result;
    }
    id_ambiguous = false;
    const FolderRow* locked_direct =
        FindEntityCurrent(locked_load, "placement", id, id_ambiguous);
    if (id_ambiguous) {
        result.code = "cas_conflict";
        result.error = "加锁后 placement id 不唯一";
        return result;
    }
    if (locked_direct && locked_direct->deleted) {
        result.code = "placement_deleted";
        result.error = "加锁后 placement 已删除";
        return result;
    }
    if (locked_direct) locked_current = locked_direct;
    const std::string locked_id =
        locked_current ? field_raw(locked_current->obj, "id") : id;
    if(locked_id!=target_id||(locked_current&&locked_current->file!=locked_placements->contract.file)){
        result.code="cas_conflict";result.error="加锁后 placement 记录归属发生变化";return result;
    }
    if (locked_current && options.skip_existing) {
        result.ok = true;
        result.code = "skipped";
        result.skipped = true;
        result.action = "skip";
        result.rev = locked_current->rev;
        result.id = field_raw(locked_current->obj, "id");
        return result;
    }
    if (!CheckRevision(locked_current, options.expected_rev, "加锁后 rev 与 expected-rev 不一致", result)) return result;
    if (!locked_current && !options.allow_create) {
        result.code = "create_not_allowed";
        result.error = "加锁后 placement 不存在";
        return result;
    }
    if (locked_current && !options.allow_update) {
        result.code = "update_not_allowed";
        result.error = "加锁后 placement 已存在";
        return result;
    }
    result.action = locked_current ? "update" : "create";
    result.rev = locked_current ? locked_current->rev + 1 : 1;

    nlohmann::json row;
    if (!locked_current) {
        row = {{"v", 3},
               {"entity", "placement"},
               {"id", id},
               {"kind", "presence"},
               {"credential_id", options.credential_id},
               {"device_id", device},
               {"state", state},
               {"origin", origin}};
        if (!options.note.empty()) row["note"] = options.note;
    } else {
        row = locked_current->obj;
        row["v"] = 3;
        if (!row.contains("entity")) row["entity"] = "placement";
        row["device_id"] = device;
        if (options.state_set) row["state"] = state;
        if (!options.origin.empty()) row["origin"] = origin;
        if (!options.note.empty()) row["note"] = options.note;
    }
    if (!CommitEntityWrite(options.folder, *locked_placements, locked_current, row, session,
                            result, [&](std::string& verify_error) {
        return ReloadPlacement(options.folder, locked_id, result.rev,
                                options.credential_id, device, state, verify_error);
    })) return result;
    result.id = locked_id;
    result.credential_id = options.credential_id;
    result.device_id = device;
    AuditWrite(options.credential_id, service_id, "placement_write", "ok",
               "placement:" + id + " " + result.action);
    return result;
}

}  // namespace cred
