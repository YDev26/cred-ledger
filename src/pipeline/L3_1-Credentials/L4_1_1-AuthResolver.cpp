// 先定位契约集合和唯一当前记录，再检查 active/墓碑，最后提取认证字段。
// 这种顺序避免先读出秘密再发现对象失效；HTTP 与 Git/SSH 的必填字段有意不同。
#include "pipeline/L3_1-Credentials/L4_1_1-AuthResolver.h"
#include "pipeline/L2-Common/L2_1-SnapshotQuery.h"

#include <algorithm>

namespace cred {
namespace {

bool HasAuthMapping(const FileContract& contract) {
    return !contract.host_field.empty() &&
           !contract.username_field.empty() &&
           (!contract.secret_field.empty() ||
            !contract.ssh_key_field.empty());
}

}  // namespace

const FolderFile* find_auth_file(const FolderLoad& load,
                                 const std::string& requested) {
    if (!requested.empty()) return find_folder_file(load, requested);
    if (const FolderFile* credentials = find_entity_file(load, "credential")) {
        if (HasAuthMapping(credentials->contract)) return credentials;
    }
    for (const FolderFile& candidate : load.files) {
        if (HasAuthMapping(candidate.contract)) return &candidate;
    }
    return nullptr;
}

// Git/SSH 需要完整 auth 映射，且 key 必须唯一；结果不执行网络或打开密钥文件。
AuthResolveResult resolve_auth(const FolderLoad& load, const std::string& file,
                               const std::string& key) {
    AuthResolveResult result;
    const FolderFile* target = file.empty() ? find_entity_file(load, "credential", key) : find_auth_file(load, file);
    if (!target) {
        result.error = "没有契约文件: " +
                       (file.empty() ? std::string("(默认认证文件)") : file);
        return result;
    }
    const FileContract& contract = target->contract;
    if (contract.host_field.empty() || contract.username_field.empty() ||
        (contract.secret_field.empty() && contract.ssh_key_field.empty())) {
        result.error = "契约没有完整 auth 映射: " + file;
        return result;
    }
    // key 可以是分组 key 的 JSON 字符串，也可以是单字段 key 的原始值
    // （例如 --key credential-id）。多行同时命中视为有歧义。
    bool ambiguous = false;
    const FolderRow* row = find_unique_row(target, ambiguous, [&](const FolderRow& current) {
        return current.key == key || (contract.key_fields.size() == 1 &&
            field_raw(current.obj, contract.key_fields[0]) == key);
    });
    if (ambiguous) {
        result.error = "key 不唯一: " + key;
        return result;
    }
    if (!row) {
        result.error = "没有当前记录: " + key;
        return result;
    }
    if (row->deleted || (!row->state.empty() && row->state != "active")) {
        result.error = "记录不是 active: " + key;
        return result;
    }
    AuthBinding binding;
    binding.file = contract.file;
    binding.key = key;
    binding.kind = field_raw(row->obj, "kind");
    binding.host = field_raw(row->obj, contract.host_field);
    binding.username = field_raw(row->obj, contract.username_field);
    binding.secret = contract.secret_field.empty()
                         ? std::string()
                         : field_raw(row->obj, contract.secret_field);
    binding.ssh_key = contract.ssh_key_field.empty()
                          ? std::string()
                          : field_raw(row->obj, contract.ssh_key_field);
    binding.state = row->state;
    if (binding.host.empty()) {
        result.error = "记录缺少 host 字段: " + key;
        return result;
    }
    if (binding.username.empty()) {
        result.error = "记录缺少 username 字段: " + key;
        return result;
    }
    if (binding.secret.empty() && binding.ssh_key.empty()) {
        result.error = "记录没有 secret/ssh_key: " + key;
        return result;
    }
    result.ok = true;
    result.binding = std::move(binding);
    return result;
}

// HTTP 只要求可注入的秘密，不在这里强制 host；允许空秘密由调用方显式传入。
CredentialSecretResult resolve_credential_secret(
    const FolderLoad& load, const std::string& file, const std::string& key,
    bool allow_empty_secret) {
    CredentialSecretResult result;
    const FolderFile* target = file.empty() ? find_entity_file(load, "credential", key) : find_folder_file(load, file);
    if (!target) {
        result.code = "credential_not_found";
        result.error = "没有契约文件";
        return result;
    }
    const FileContract& contract = target->contract;
    if (contract.secret_field.empty()) {
        result.code = "unsupported_auth";
        result.error = "契约没有 secret_field";
        return result;
    }
    const FolderRow* row = nullptr;
    for (const FolderRow& current : target->current_rows) {
        bool matches = current.key == key;
        if (!matches && contract.key_fields.size() == 1) {
            matches = field_raw(current.obj, contract.key_fields[0]) == key;
        }
        if (!matches) continue;
        if (row) {
            result.code = "credential_not_found";
            result.error = "credential key 不唯一";
            return result;
        }
        row = &current;
    }
    if (!row) {
        result.code = "credential_not_found";
        result.error = "没有当前记录";
        return result;
    }
    if (row->deleted || (!row->state.empty() && row->state != "active")) {
        result.code = "credential_inactive";
        result.error = "credential 不是 active";
        return result;
    }
    const std::string secret = field_raw(row->obj, contract.secret_field);
    if (secret.empty() && !allow_empty_secret) {
        result.code = "secret_missing";
        result.error = "credential 没有 secret";
        return result;
    }
    result.ok = true;
    result.code = "ok";
    result.rev = row->rev;
    result.id = key;
    result.kind = field_raw(row->obj, "kind");
    result.host = contract.host_field.empty()
                      ? std::string()
                      : field_raw(row->obj, contract.host_field);
    result.username = contract.username_field.empty()
                          ? std::string()
                          : field_raw(row->obj, contract.username_field);
    result.secret = secret;
    result.service_id = field_raw(row->obj, "service_id");
    return result;
}

}  // namespace cred
