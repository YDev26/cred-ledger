// 凭证/服务 upsert 的临时文件回归，使用虚构秘密和审计目录。
// 同时检查预览无正式写入、实际追加修订、备份与错误内容；不执行真实 provider 或改客户端。
// 独立测试：Hermes credential/service upsert；临时夹 + 虚构 secret。

#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <limits>
#include <vector>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <nlohmann/json.hpp>

#include "pipeline/L3_1-Credentials/L4_1_2-EntityWrite.h"
#include "pipeline/L3_1-Credentials/L4_1_1-AuthResolver.h"
#include "pipeline/L2-Common/L2_1-FolderAudit.h"
#include "pipeline/L2-Common/L2_1-FolderModel.h"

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
                    const nlohmann::json& auth = nullptr,
                    const nlohmann::json& defaults = nullptr) {
    nlohmann::ordered_json c;
    c["v"] = 1;
    c["kind"] = "folder-contract";
    c["file"] = file;
    c["label"] = label;
    c["identity"] = identity;
    c["key_fields"] = {"id"};
    c["secret_fields"] = secrets;
    c["hidden_fields"] = {"v", "entity", "op", "origin"};
    c["readonly_fields"] = {"created", "created_ts", "updated_ts", "rev"};
    if (!auth.is_null()) c["auth"] = auth;
    if (!defaults.is_null()) c["defaults"] = defaults;
    std::ofstream out(folder / "folder-contract.jsonl",
                      std::ios::binary | std::ios::app);
    out << c.dump() << "\n";
}

std::filesystem::path make_folder() {
    const std::filesystem::path folder = g_root / "creds";
    std::error_code ec;
    std::filesystem::remove_all(folder, ec);
    std::filesystem::create_directories(folder, ec);
    write_contract(folder, "services.jsonl", "Services", "service");
    write_contract(folder, "credentials.jsonl", "Credentials", "credential",
                   {"secret"},
                   {{"host_field", "host"},
                    {"username_field", "username"},
                    {"secret_field", "secret"}});
    write_text(folder / "services.jsonl",
               R"({"id":"svc-glm","name":"GLM","kind":"ai","category":"ai","state":"active","rev":1,"op":"create"})"
               "\n");
    write_text(folder / "credentials.jsonl", "");
    return folder;
}

cred::CredentialUpsertOptions credential_options(const std::filesystem::path& folder,
                                                 const std::string& secret) {
    cred::CredentialUpsertOptions options;
    options.folder = folder;
    options.id = "cred-glm";
    options.service_id = "svc-glm";
    options.kind = "api_key";
    options.category = "ai";
    options.host = "api.example.com";
    options.username = "demo";
    options.secret = secret;
    options.origin = "hermes";
    options.backup = true;
    return options;
}

const cred::FolderRow* current_row(const std::filesystem::path& folder,
                                   const std::string& file,
                                   const std::string& id) {
    const cred::FolderLoad load = cred::load_folder(folder);
    if (!load.ok) return nullptr;
    for (const auto& f : load.files) {
        if (f.contract.file != file) continue;
        for (const auto& row : f.current_rows) {
            if (row.key == id || cred::field_raw(row.obj, "id") == id) {
                return new cred::FolderRow(row);
            }
        }
    }
    return nullptr;
}

// 先 dry run 再 apply，区分有效计划与已写入；更新后检查修订、备份和审计没有哨兵秘密。
void test_create_update_and_audit() {
    const auto folder = make_folder();
    const std::string secret1 = "FAKE-UPSERT-KEY-9137";
    const std::string secret2 = "FAKE-UPSERT-KEY-9138";

    cred::CredentialUpsertOptions dry = credential_options(folder, secret1);
    const cred::CredentialUpsertResult dry_result = cred::UpsertCredential(dry);
    CHECK(dry_result.ok);
    CHECK(!dry_result.applied);
    CHECK(dry_result.code == "dry_run");
    CHECK(dry_result.action == "create");
    CHECK(dry_result.rev == 1);
    CHECK(!std::filesystem::exists(folder / "credentials.jsonl") ||
          std::filesystem::file_size(folder / "credentials.jsonl") == 0);

    cred::CredentialUpsertOptions apply = credential_options(folder, secret1);
    apply.apply = true;
    const cred::CredentialUpsertResult created = cred::UpsertCredential(apply);
    CHECK(created.ok);
    CHECK(created.applied);
    CHECK(created.action == "create");
    CHECK(created.rev == 1);
    CHECK(created.secret_set);
    CHECK(!created.backup_path.empty());
    CHECK(std::filesystem::exists(created.backup_path));
    CHECK(created.backup_path.find("creds-snapshots") != std::string::npos);

    const cred::FolderLoad load = cred::load_folder(folder);
    CHECK(load.ok);
    const cred::FolderFile* file = nullptr;
    for (const auto& f : load.files) {
        if (f.contract.file == "credentials.jsonl") file = &f;
    }
    CHECK(file != nullptr);
    CHECK(file && file->current_rows.size() == 1);
    if (file && !file->current_rows.empty()) {
        const auto& row = file->current_rows[0].obj;
        CHECK(row.value("v", 0) == 3);
        CHECK(row.value("entity", "") == "credential");
        CHECK(row.value("rev", 0) == 1);
        CHECK(row.value("op", "") == "create");
        CHECK(row.value("origin", "") == "hermes");
        CHECK(row.value("created", "").size() == 10);
        CHECK(row.value("created_ts", "").size() == 20);
        CHECK(row.value("secret", "") == secret1);
    }
    CHECK(created.error.find(secret1) == std::string::npos);
    CHECK(created.backup_path.find(secret1) == std::string::npos);

    cred::CredentialUpsertOptions update = credential_options(folder, secret2);
    update.apply = true;
    update.expected_rev = 1;
    const cred::CredentialUpsertResult updated = cred::UpsertCredential(update);
    CHECK(updated.ok);
    CHECK(updated.action == "update");
    CHECK(updated.rev == 2);
    const cred::FolderRow* row = current_row(folder, "credentials.jsonl", "cred-glm");
    CHECK(row != nullptr);
    if (row) {
        CHECK(row->rev == 2);
        CHECK(row->obj.value("secret", "") == secret2);
        CHECK(row->obj.value("created", "").size() == 10);
        CHECK(row->obj.value("v", 0) == 3);
        delete row;
    }
    const std::string audit =
        std::filesystem::exists(cred::folder_audit_path())
            ? [&] {
                  std::ifstream in(cred::folder_audit_path(), std::ios::binary);
                  return std::string((std::istreambuf_iterator<char>(in)),
                                     std::istreambuf_iterator<char>());
              }()
            : std::string();
    CHECK(audit.find("credential_write") != std::string::npos);
    CHECK(audit.find(secret1) == std::string::npos);
    CHECK(audit.find(secret2) == std::string::npos);
}

// 非法输入、缺服务和过期 expected_rev 应明确拒绝，验证不能只覆盖成功分支。
void test_denials() {
    const auto folder = make_folder();
    {
        auto options = credential_options(folder, "");
        const auto result = cred::UpsertCredential(options);
        CHECK(!result.ok);
        CHECK(result.code == "bad_input");
    }
    {
        auto options = credential_options(folder, "FAKE-UPSERT-KEY-9137");
        options.service_id = "svc-missing";
        const auto result = cred::UpsertCredential(options);
        CHECK(!result.ok);
        CHECK(result.code == "service_not_found");
    }
    {
        auto options = credential_options(folder, "FAKE-UPSERT-KEY-9137");
        options.service_id = "";
        options.allow_missing_service = true;
        options.id = "cred-no-service";
        options.apply = true;
        const auto result = cred::UpsertCredential(options);
        CHECK(result.ok);
    }
    {
        auto options = credential_options(folder, "FAKE-UPSERT-KEY-9137");
        options.apply = true;
        options.expected_rev = 99;
        options.id = "cred-no-service";
        const auto result = cred::UpsertCredential(options);
        CHECK(!result.ok);
        CHECK(result.code == "cas_conflict");
    }
}

// 先写删除修订再 upsert；普通更新不能隐式恢复墓碑记录。
void test_deleted_credential() {
    const auto folder = make_folder();
    auto create = credential_options(folder, "FAKE-UPSERT-KEY-9137");
    create.apply = true;
    CHECK(cred::UpsertCredential(create).ok);

    const cred::FolderLoad load = cred::load_folder(folder);
    const cred::FolderFile* credentials = nullptr;
    for (const auto& file : load.files) {
        if (file.contract.file == "credentials.jsonl") credentials = &file;
    }
    CHECK(credentials != nullptr);
    if (!credentials || credentials->current_rows.empty()) return;
    std::string error;
    CHECK(cred::append_delete(folder, credentials->contract,
                              credentials->current_rows[0], error));
    auto update = credential_options(folder, "FAKE-UPSERT-KEY-9138");
    update.apply = true;
    const auto result = cred::UpsertCredential(update);
    CHECK(!result.ok);
    CHECK(result.code == "credential_deleted");
}

// 服务资料可保存 API 元数据，但嵌套秘密与不合法 API 结构必须被拒绝。
void test_service_upsert() {
    const auto folder = make_folder();
    nlohmann::json service = {
        {"id", "svc-glm"},
        {"name", "GLM"},
        {"kind", "ai"},
        {"category", "ai"},
        {"api",
         {{"endpoint_id", "ep-glm"},
          {"auth", {{"model", "bearer"}}},
          {"allowed_methods", {"POST"}},
          {"allowed_path_prefixes", {"/v1/chat"}}}},
        {"network",
         {{"endpoints",
           {{{"id", "ep-glm"},
             {"kind", "url"},
             {"url", "https://api.example.com/v1"},
             {"host", "api.example.com"},
             {"scheme", "https"},
             {"port", 443}}}}}},
        {"state", "active"}};
    cred::ServiceUpsertOptions update;
    update.folder = folder;
    update.row = service;
    update.origin = "hermes";
    update.apply = true;
    update.expected_rev = 1;
    const auto result = cred::UpsertService(update);
    CHECK(result.ok);
    CHECK(result.action == "update");
    CHECK(result.rev == 2);
    const cred::FolderRow* row = current_row(folder, "services.jsonl", "svc-glm");
    CHECK(row != nullptr);
    if (row) {
        CHECK(row->obj.value("v", 0) == 3);
        CHECK(row->obj.value("entity", "") == "service");
        CHECK(row->obj.value("origin", "") == "hermes");
        CHECK(row->obj.value("api", nlohmann::json::object()).is_object());
        delete row;
    }

    nlohmann::json with_secret = service;
    with_secret["api"]["auth"]["token"] = "bad";
    cred::ServiceUpsertOptions bad;
    bad.folder = folder;
    bad.row = with_secret;
    bad.apply = true;
    const auto bad_result = cred::UpsertService(bad);
    CHECK(!bad_result.ok);
    CHECK(bad_result.code == "service_contains_secret");

    nlohmann::json bad_api = service;
    bad_api["api"]["allowed_methods"] = nlohmann::json::array();
    cred::ServiceUpsertOptions invalid;
    invalid.folder = folder;
    invalid.row = bad_api;
    invalid.apply = true;
    const auto invalid_result = cred::UpsertService(invalid);
    CHECK(!invalid_result.ok);
    CHECK(invalid_result.code == "service_api_invalid");
}

// 编号只是显示顺序；读写依据契约角色、ID 与 kind，不依赖固定文件名。
// 编号/字段映射不同仍按 identity/kind/ID 读写；同实体跨文件重复 ID 必须拒绝且不写任一文件。
void test_numbered_split_collections() {
    const auto folder = g_root / "numbered";
    std::filesystem::create_directories(folder);
    const nlohmann::json auth = {{"host_field", "host"},
                                 {"username_field", "username"},
                                 {"secret_field", "token_value"}};
    write_contract(folder, "07-services.jsonl", "Services", "service");
    write_contract(folder, "03-api.jsonl", "API", "credential", {"token_value"},
                   auth, {{"kind", "api_key"}});
    write_contract(folder, "04-passwords.jsonl", "Passwords", "credential",
                   {"token_value"}, auth, {{"kind", "password"}});
    write_text(folder / "07-services.jsonl",
               R"({"id":"svc-glm","state":"active","rev":1,"op":"create"})" "\n");
    write_text(folder / "03-api.jsonl", "");
    write_text(folder / "04-passwords.jsonl", "");

    auto options = credential_options(folder, "DEMO1");
    options.apply = true;
    const auto created = cred::UpsertCredential(options);
    CHECK(created.ok);
    CHECK(created.rev == 1);
    CHECK(std::filesystem::file_size(folder / "04-passwords.jsonl") == 0);
    CHECK(!std::filesystem::exists(folder / "credentials.jsonl"));
    CHECK(!created.backup_path.empty());
    CHECK(std::filesystem::exists(std::filesystem::u8path(created.backup_path)));
    CHECK(std::filesystem::u8path(created.backup_path).filename() == "03-api.jsonl");
    const auto* row = current_row(folder, "03-api.jsonl", options.id);
    CHECK(row != nullptr);
    if (row) {
        CHECK(row->obj.value("token_value", "") == options.secret);
        CHECK(!row->obj.contains("secret"));
        delete row;
    }

    options.expected_rev = 1;
    options.secret = "DEMO2";
    const auto updated = cred::UpsertCredential(options);
    CHECK(updated.ok);
    CHECK(updated.rev == 2);
    const auto load = cred::load_folder(folder);
    CHECK(load.ok);
    const auto resolved = cred::resolve_auth(load, "", options.id);
    CHECK(resolved.ok);
    CHECK(resolved.binding.file == "03-api.jsonl");
    CHECK(resolved.binding.secret == options.secret);
    const auto secret = cred::resolve_credential_secret(load, "", options.id);
    CHECK(secret.ok);
    CHECK(secret.rev == 2);
    CHECK(secret.secret == options.secret);

    cred::ServiceUpsertOptions service;
    service.folder = folder;
    service.row = {{"id", "svc-glm"}, {"name", "Renamed service"}};
    service.expected_rev = 1;
    service.apply = true;
    const auto service_result = cred::UpsertService(service);
    CHECK(service_result.ok);
    CHECK(service_result.rev == 2);
    CHECK(!std::filesystem::exists(folder / "services.jsonl"));

    // 无唯一 kind 归属时拒绝创建，不挑选第一个文件。
    auto unrouted = credential_options(folder, "FAKE-UNROUTED-TOKEN");
    unrouted.id = "unrouted";
    unrouted.kind = "jwt";
    unrouted.apply = true;
    const auto denied = cred::UpsertCredential(unrouted);
    CHECK(!denied.ok);
    CHECK(denied.code == "unsupported_contract");

    // 另一集合中的同名墓碑也构成歧义，不能悄悄选择可用记录。
    write_text(folder / "04-passwords.jsonl",
               R"({"id":"cred-glm","kind":"password","state":"active","rev":1,"op":"create"})" "\n"
               R"({"id":"cred-glm","kind":"password","rev":2,"op":"delete"})" "\n");
    const auto ambiguous_load = cred::load_folder(folder);
    CHECK(ambiguous_load.ok);
    CHECK(!cred::resolve_auth(ambiguous_load, "", options.id).ok);
    CHECK(!cred::resolve_credential_secret(ambiguous_load, "", options.id).ok);
    const auto api_size = std::filesystem::file_size(folder / "03-api.jsonl");
    const auto password_size = std::filesystem::file_size(folder / "04-passwords.jsonl");
    options.expected_rev = 2;
    const auto ambiguous = cred::UpsertCredential(options);
    CHECK(!ambiguous.ok);
    CHECK(ambiguous.code == "duplicate_current");
    CHECK(std::filesystem::file_size(folder / "03-api.jsonl") == api_size);
    CHECK(std::filesystem::file_size(folder / "04-passwords.jsonl") == password_size);
}

void test_backup_uniqueness_and_revision_limit() {
    const auto folder = make_folder();
    auto options = credential_options(folder, "SYNTHETIC-BACKUP-SECRET");
    options.apply = true;
    std::vector<std::pair<std::string,std::string>> backups;
    for (int i = 0; i < 12; ++i) {
        std::ifstream before(folder / "credentials.jsonl", std::ios::binary);
        const std::string bytes((std::istreambuf_iterator<char>(before)), {});
        before.close();
        options.expected_rev = i ? i : -1;
        const auto result = cred::UpsertCredential(options);
        CHECK(result.ok && result.rev == i + 1);
        for (const auto& backup : backups) CHECK(backup.first != result.backup_path);
        backups.push_back({result.backup_path, bytes});
    }
    for (const auto& backup : backups) {
        std::ifstream input(std::filesystem::u8path(backup.first), std::ios::binary);
        const std::string bytes((std::istreambuf_iterator<char>(input)), {});
        CHECK(bytes == backup.second);
    }
    auto load = cred::load_folder(folder);
    const auto* file = cred::find_folder_file(load, "credentials.jsonl");
    CHECK(file && !file->current_rows.empty());
    if (!file || file->current_rows.empty()) return;
    auto row = file->current_rows.front().obj;
    row["rev"] = std::numeric_limits<int>::max();
    write_text(folder / "credentials.jsonl", row.dump() + "\n");
    options.apply = false; options.expected_rev = -1;
    const auto exhausted = cred::UpsertCredential(options);
    CHECK(!exhausted.ok && exhausted.code == "revision_exhausted");
}

}  // namespace

int main() {
    g_root = std::filesystem::temp_directory_path() /
             ("cred_entity_write_tests_" + std::to_string(GetCurrentProcessId()));
    std::error_code ec;
    std::filesystem::remove_all(g_root, ec);
    std::filesystem::create_directories(g_root, ec);
    const std::filesystem::path audit = g_root / "audit";
    std::filesystem::create_directories(audit);
    SetEnvironmentVariableW(L"CRED_AUDIT_DIR", audit.wstring().c_str());

    test_create_update_and_audit();
    test_denials();
    test_deleted_credential();
    test_service_upsert();
    test_numbered_split_collections();
    test_backup_uniqueness_and_revision_limit();

    std::filesystem::remove_all(g_root, ec);
    if (g_failures == 0) {
        std::cout << "cred_entity_write_tests: all passed\n";
        return 0;
    }
    std::cerr << "cred_entity_write_tests: " << g_failures << " failure(s)\n";
    return 1;
}
