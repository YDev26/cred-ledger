// placement 写用例回归：临时凭证/设备资料与虚构环境值，检查 create/skip/update。
// 只验证登记，不复制真实秘密，也不证明凭证实际存在于设备上。
// 独立测试：placement-upsert；临时夹 + 虚构路径。

#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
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

std::wstring get_env(const wchar_t* name) {
    wchar_t buffer[4096] = {0};
    const DWORD size = GetEnvironmentVariableW(
        name, buffer, static_cast<DWORD>(std::size(buffer)));
    return size == 0 ? std::wstring() : std::wstring(buffer, size);
}

void write_text(const std::filesystem::path& path, const std::string& text) {
    std::filesystem::create_directories(path.parent_path());
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    out << text;
}

void write_contract(const std::filesystem::path& folder,
                    const std::string& file, const std::string& label,
                    const std::string& identity,
                    const std::vector<std::string>& secrets = {},
                    const nlohmann::json& auth = nullptr) {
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
    std::ofstream out(folder / "folder-contract.jsonl",
                      std::ios::binary | std::ios::app);
    out << c.dump() << "\n";
}

std::filesystem::path make_folder() {
    const std::filesystem::path folder = g_root / "creds";
    std::error_code ec;
    std::filesystem::remove_all(folder, ec);
    std::filesystem::create_directories(folder, ec);
    write_contract(folder, "credentials.jsonl", "Credentials", "credential",
                   {"secret"},
                   {{"host_field", "host"},
                    {"username_field", "username"},
                    {"secret_field", "secret"}});
    write_contract(folder, "devices.jsonl", "Devices", "device");
    write_contract(folder, "placements.jsonl", "Placements", "placement",
                   {"secret", "auth_key"});

    write_text(folder / "credentials.jsonl",
               R"({"v":3,"id":"cred-test","kind":"token","category":"ai","state":"active","secret":"FAKE","rev":1,"op":"create"})"
               "\n"
               R"({"v":3,"id":"cred-arch","kind":"token","category":"ai","state":"archived","secret":"ARCH","rev":1,"op":"create"})"
               "\n");
    write_text(folder / "devices.jsonl",
               R"({"v":3,"id":"node-1","name":"node-1","aliases":["node-alias"],"state":"active","rev":1,"op":"create"})"
               "\n"
               R"({"v":3,"id":"node-2","name":"node-2","state":"active","rev":1,"op":"create"})"
               "\n"
               R"({"v":3,"id":"node-off","name":"node-off","state":"archived","rev":1,"op":"create"})"
               "\n");
    write_text(folder / "placements.jsonl", "");
    return folder;
}

cred::PlacementUpsertOptions options_for(const std::filesystem::path& folder,
                                         const std::string& device =
                                             "node-1") {
    cred::PlacementUpsertOptions options;
    options.folder = folder;
    options.credential_id = "cred-test";
    options.device_id = device;
    options.apply = true;
    return options;
}

struct PlacementSnapshot {
    bool ok = false;
    cred::FileContract contract;
    std::vector<cred::FolderRow> rows;
};

PlacementSnapshot placement_rows(const std::filesystem::path& folder) {
    PlacementSnapshot snapshot;
    const cred::FolderLoad load = cred::load_folder(folder);
    snapshot.ok = load.ok;
    for (const auto& file : load.files) {
        if (file.contract.file == "placements.jsonl") {
            snapshot.contract = file.contract;
            snapshot.rows = file.current_rows;
            break;
        }
    }
    return snapshot;
}

// 首次追加、默认重复跳过、显式更新推进修订；结果和重读的行都要一致。
void test_create_skip_update() {
    const auto folder = make_folder();
    write_text(g_root / "node1.env", "FAKE");
    SetEnvironmentVariableW(L"CRED_MACHINE", L"node-1");
    cred::PlacementUpsertOptions options = options_for(folder);
    const cred::PlacementUpsertResult created = cred::UpsertPlacement(options);
    CHECK(created.ok);
    CHECK(created.applied);
    CHECK(created.action == "create");
    CHECK(created.rev == 1);
    CHECK(created.id == "cred-test@node-1");
    CHECK(!created.backup_path.empty());
    CHECK(std::filesystem::exists(created.backup_path));

    const auto snapshot = placement_rows(folder);
    const auto& rows = snapshot.rows;
    CHECK(rows.size() == 1);
    if (!rows.empty()) {
        const auto& row = rows[0].obj;
        CHECK(row.value("v", 0) == 3);
        CHECK(row.value("entity", "") == "placement");
        CHECK(row.value("id", "") == "cred-test@node-1");
        CHECK(row.value("credential_id", "") == "cred-test");
        CHECK(row.value("device_id", "") == "node-1");
        CHECK(row.value("origin", "") == "hermes-authorized");
        CHECK(row.value("state", "") == "present");
        CHECK(!row.contains("secret") || row["secret"].is_null());
    }
    CHECK(created.error.find("FAKE-PLACEMENT") == std::string::npos);

    const cred::PlacementUpsertResult skipped = cred::UpsertPlacement(options);
    CHECK(skipped.ok);
    CHECK(skipped.skipped);
    CHECK(skipped.action == "skip");
    CHECK(placement_rows(folder).rows.size() == 1);

    options.skip_existing = false;
    options.expected_rev = 1;
    options.note = "updated by test";
    const cred::PlacementUpsertResult updated = cred::UpsertPlacement(options);
    CHECK(updated.ok);
    CHECK(updated.action == "update");
    CHECK(updated.rev == 2);
    const auto after = placement_rows(folder);
    CHECK(after.rows.size() == 1);
    if (!after.rows.empty()) {
        CHECK(after.rows[0].rev == 2);
        CHECK(after.rows[0].obj.value("id", "") == "cred-test@node-1");
        CHECK(after.rows[0].obj.value("created", "").size() == 10);
        CHECK(after.rows[0].obj.value("note", "") == "updated by test");
    }
}

}  // namespace

// 测试设置的 CRED_MACHINE/路径只用于本进程合成场景；清理针对临时根。
int main() {
    g_root = std::filesystem::temp_directory_path() /
             ("cred_placement_write_tests_" +
              std::to_string(GetCurrentProcessId()));
    std::error_code ec;
    std::filesystem::remove_all(g_root, ec);
    std::filesystem::create_directories(g_root, ec);
    const std::filesystem::path audit = g_root / "audit";
    std::filesystem::create_directories(audit);
    SetEnvironmentVariableW(L"CRED_AUDIT_DIR", audit.wstring().c_str());
    const std::wstring old_profile = get_env(L"USERPROFILE");
    SetEnvironmentVariableW(L"USERPROFILE", g_root.wstring().c_str());

    test_create_skip_update();

    if (!old_profile.empty()) {
        SetEnvironmentVariableW(L"USERPROFILE", old_profile.c_str());
    } else {
        SetEnvironmentVariableW(L"USERPROFILE", nullptr);
    }
    SetEnvironmentVariableW(L"CRED_MACHINE", nullptr);
    std::filesystem::remove_all(g_root, ec);
    if (g_failures == 0) {
        std::cout << "cred_placement_write_tests: all passed\n";
        return 0;
    }
    std::cerr << "cred_placement_write_tests: " << g_failures
              << " failure(s)\n";
    return 1;
}
