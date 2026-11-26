// 手工构造 FolderLoad 验证跨集合引用，不依赖文件加载或真实凭证。
// 分别检查警告、硬错误和秘密哨兵不出现在问题消息中；不冒充完整 JSON schema 验收。
// 独立测试：手动构造 FolderLoad，不读取真实凭证。

#include <iostream>
#include <string>
#include <vector>

#include <nlohmann/json.hpp>

#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include "pipeline/L3_1-Credentials/L4_1_1-FolderValidation.h"

namespace {

int g_failures = 0;
const char* const kMarker = "VALIDATION-MARKER-9137";

#define CHECK(condition)                                                     \
    do {                                                                     \
        if (!(condition)) {                                                  \
            std::cerr << "FAIL " << __FILE__ << ":" << __LINE__ << "  "      \
                      << #condition << "\n";                                 \
            ++g_failures;                                                    \
        }                                                                    \
    } while (0)

cred::FolderFile make_file(const std::string& name,
                           const std::vector<nlohmann::json>& rows) {
    cred::FolderFile file;
    file.contract.file = name;
    const std::map<std::string,std::string> roles={{"credentials.jsonl","credential"},{"services.jsonl","service"},{"apps.jsonl","app"},{"Game.jsonl","game"},{"identities.jsonl","identity"},{"devices.jsonl","device"},{"ai-identities.jsonl","ai-identity"},{"ai-bindings.jsonl","ai-binding"},{"placements.jsonl","placement"}};
    file.contract.identity = roles.count(name)?roles.at(name):name;
    file.contract.key_fields = {"id"};
    for (const nlohmann::json& obj : rows) {
        cred::FolderRow row;
        row.file = name;
        row.obj = obj;
        row.key = obj.value("id", "");
        row.rev = 1;
        row.op = "create";
        row.state = obj.value("state", "");
        row.current = true;
        row.deleted = false;
        file.current_rows.push_back(row);
    }
    return file;
}

cred::FolderLoad base_load() {
    cred::FolderLoad load;
    load.ok = true;
    load.files.push_back(make_file(
        "identities.jsonl",
        {{{"id", "idn-player"}, {"kind", "person"}, {"state", "active"}},
         {{"id", "idn-personal"}, {"kind", "persona"}, {"state", "active"}}}));
    load.files.push_back(make_file(
        "ai-identities.jsonl",
        {{{"id", "ai-hermes"}, {"kind", "agent"}, {"state", "active"}}}));
    load.files.push_back(make_file(
        "apps.jsonl",
        {{{"id", "app-gitea"}, {"state", "active"}}}));
    load.files.push_back(make_file(
        "devices.jsonl",
        {{{"id", "dev1"}, {"state", "active"},
          {"owner_identity_id", "idn-player"},
          {"allowed_identity_ids", {"idn-player"}}}}));
    load.files.push_back(make_file(
        "credentials.jsonl",
        {{{"id", "c1"}, {"state", "active"},
          {"identity_id", "idn-personal"},
          {"owner_identity_id", "idn-player"},
          {"app_id", "app-gitea"}, {"secret", kMarker}},
         {{"id", "c2"}, {"state", "archived"}}}));
    load.files.push_back(make_file(
        "placements.jsonl",
        {{{"id", "p1"}, {"credential_id", "c1"}, {"device_id", "dev1"}},
         {{"id", "p2"}, {"credential_id", "c2"}, {"device_id", "dev1"}}}));
    load.files.push_back(make_file(
        "ai-bindings.jsonl",
        {{{"id", "b1"}, {"ai_id", "ai-hermes"}, {"device_id", "dev1"},
          {"profile", "use_only"}, {"scope", "placed"},
          {"run_id", "run-1"},
          {"expires_at", "2027-12-31T00:00:00Z"},
          {"operation_ids", {"mock.status"}}}}));
    return load;
}

bool has_issue(const cred::FolderCheckResult& result,
               const std::string& severity, const std::string& text) {
    for (const cred::FolderCheckIssue& issue : result.issues) {
        if (issue.severity == severity &&
            issue.message.find(text) != std::string::npos) {
            return true;
        }
    }
    return false;
}

// 警告仍可 ok，先固定“警告不等于错误”的口径，避免严格模式误传到普通加载。
void test_valid_with_warning() {
    const cred::FolderCheckResult result =
        cred::check_folder_references(base_load());
    CHECK(result.ok);
    CHECK(result.errors == 0);
    CHECK(result.warnings == 1);  // p2 -> archived c2
    CHECK(has_issue(result, "warning", "archived credential"));
    CHECK(!has_issue(result, "error", "c1"));
    for (const auto& issue : result.issues) {
        CHECK(issue.message.find(kMarker) == std::string::npos);
    }
}

// 同时制造多类悬空引用，要求对应原因出现；不是只检查“总有一个失败”。
void test_dangling_refs() {
    cred::FolderLoad load = base_load();
    // credentials: bad identity/app
    load.files[4].current_rows[0].obj["identity_id"] = "missing";
    load.files[4].current_rows[0].obj["app_id"] = "missing-app";
    // placement: bad credential/device
    load.files[5].current_rows[0].obj["credential_id"] = "missing-cred";
    load.files[5].current_rows[0].obj["device_id"] = "missing-dev";
    // binding: bad ai/device/profile/scope/run/expires/ops
    load.files[6].current_rows[0].obj["ai_id"] = "missing-ai";
    load.files[6].current_rows[0].obj["device_id"] = "missing-dev";
    load.files[6].current_rows[0].obj["profile"] = "root";
    load.files[6].current_rows[0].obj["scope"] = "all";
    load.files[6].current_rows[0].obj["run_id"] = "";
    load.files[6].current_rows[0].obj["expires_at"] = "";
    load.files[6].current_rows[0].obj["operation_ids"] =
        nlohmann::json::array();
    {
        cred::FolderRow row;
        row.file = "ai-bindings.jsonl";
        row.obj = {{"id", "b2"},
                   {"ai_id", "ai-hermes"},
                   {"device_id", "dev1"},
                   {"profile", "full"},
                   {"scope", "placed"},
                   {"run_id", "run-2"},
                   {"expires_at", "2027-12-31T00:00:00Z"},
                   {"operation_ids", nlohmann::json::array()}};
        row.key = "b2";
        row.rev = 1;
        row.op = "create";
        row.current = true;
        load.files[6].current_rows.push_back(row);
    }
    // device: bad owner
    load.files[3].current_rows[0].obj["owner_identity_id"] = "missing-owner";

    const cred::FolderCheckResult result =
        cred::check_folder_references(load);
    CHECK(!result.ok);
    CHECK(result.errors >= 10);
    CHECK(has_issue(result, "error", "identity_id 不存在"));
    CHECK(has_issue(result, "error", "app_id 不存在"));
    CHECK(has_issue(result, "error", "credential_id 不存在"));
    CHECK(has_issue(result, "error", "device_id 不存在"));
    CHECK(has_issue(result, "error", "ai_id 不存在"));
    CHECK(has_issue(result, "error", "profile 非法"));
    CHECK(has_issue(result, "error", "scope 非法"));
    CHECK(has_issue(result, "error", "缺少 run_id"));
    CHECK(has_issue(result, "error", "缺少 expires_at"));
    CHECK(has_issue(result, "error", "operation_ids"));
    CHECK(has_issue(result, "error", "owner_identity_id 不存在"));
}

// 同 grant 的多事件复用 id 是合法链，不该被普通单行资料的 ID 唯一性规则误伤。
void test_grants_revisions_do_not_trigger_id_uniqueness() {
    cred::FolderLoad load = base_load();
    cred::FolderFile grants = make_file(
        "grants.jsonl",
        {{{"id", "grant-shared"}, {"event_id", "ev-issue"},
          {"state", "active"}},
         {{"id", "grant-shared"}, {"event_id", "ev-revoke"},
          {"state", "revoked"}}});
    grants.contract.identity = "grant";
    grants.contract.key_fields = {"event_id"};
    grants.current_rows[0].rev = 1;
    grants.current_rows[0].op = "issue";
    grants.current_rows[1].rev = 2;
    grants.current_rows[1].op = "revoke";
    load.files.push_back(grants);

    const cred::FolderCheckResult result =
        cred::check_folder_references(load);
    CHECK(result.errors == 0);
    CHECK(!has_issue(result, "error", "同实体 ID 不唯一"));
}

// 普通 id-keyed 实体仍必须全局唯一，避免为修正 grant 特例而放宽所有集合。
void test_id_keyed_duplicate_still_errors() {
    cred::FolderLoad load = base_load();
    load.files.push_back(make_file(
        "services.jsonl",
        {{{"id", "svc-duplicate"}, {"state", "active"}},
         {{"id", "svc-duplicate"}, {"state", "active"}}}));

    const cred::FolderCheckResult result =
        cred::check_folder_references(load);
    CHECK(result.errors == 1);
    CHECK(has_issue(result, "error", "同实体 ID 不唯一"));
}

void test_meta_mismatch() {
    cred::FolderLoad load = base_load();
    load.files[4].current_rows[0].obj["meta"] =
        {{"identity_id", "idn-player"}, {"app_id", "other-app"}};
    const cred::FolderCheckResult result =
        cred::check_folder_references(load);
    CHECK(result.ok);
    CHECK(has_issue(result, "warning", "meta.identity_id"));
    CHECK(has_issue(result, "warning", "meta.app_id"));
}

}  // namespace

int main() {
    // 顶层字符串读取不可悄悄获得field_raw的类型转换或JSON Pointer语义。
    const nlohmann::json strings={{"text","exact"},{"number",42},{"flag",true},{"empty",nullptr},{"nested",{{"text","inside"}}}};
    CHECK(cred::json_string(strings,"text")=="exact");
    for(const auto* key:{"number","flag","empty","nested","missing","/nested/text"})CHECK(cred::json_string(strings,key).empty());
    for(const auto& value:{nlohmann::json(),nlohmann::json(42),nlohmann::json::array({"text"})})CHECK(cred::json_string(value,"text").empty());
    test_valid_with_warning();
    test_dangling_refs();
    test_grants_revisions_do_not_trigger_id_uniqueness();
    test_id_keyed_duplicate_still_errors();
    test_meta_mismatch();

    if (g_failures == 0) {
        std::cout << "cred_folder_validation_tests: all passed\n";
        return 0;
    }
    std::cerr << "cred_folder_validation_tests: " << g_failures
              << " failure(s)\n";
    return 1;
}
