// AI 绑定规划的合成回归：临时目录中声明身份/设备/凭证，观察生成的 grant 草案。
// 这里验证规划与范围，不执行模型服务，不读取真实秘密，也不把草案当已签发授权。
// 独立测试：临时凭证夹 + 虚构 AI/凭证；不读取真实 secret。

#include <algorithm>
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

#include "pipeline/L3_2-Permissions/L4_2_1-AiBindings.h"

namespace {

int g_failures = 0;
std::filesystem::path g_root;
const char* const kMarker = "AI-PLAN-MARKER-9137";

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
                    const std::vector<std::string>& secrets = {}) {
    nlohmann::ordered_json c;
    c["v"] = 1;
    c["kind"] = "folder-contract";
    c["file"] = file;
    c["label"] = label;
    c["identity"] = identity;
    c["key_fields"] = {"id"};
    c["secret_fields"] = secrets;
    c["hidden_fields"] = {"v", "entity", "op", "origin"};
    c["readonly_fields"] = {"created", "updated_ts", "rev"};
    std::ofstream out(folder / "folder-contract.jsonl",
                      std::ios::binary | std::ios::app);
    out << c.dump() << "\n";
}

void write_rows(const std::filesystem::path& folder, const std::string& file,
                const std::vector<nlohmann::json>& rows) {
    std::ofstream out(folder / file, std::ios::binary | std::ios::trunc);
    for (const nlohmann::json& row : rows) out << row.dump() << "\n";
}

nlohmann::json identity(const std::string& id,
                        const std::vector<std::string>& devices,
                        const std::string& state = "active") {
    return {{"id", id},
            {"kind", "agent"},
            {"name", id},
            {"provider", "unknown"},
            {"model", "unknown"},
            {"owner_identity_id", "idn-player"},
            {"allowed_devices", devices},
            {"capabilities", {"read_metadata", "read_secret", "use_credential",
                              "proxy_exec", "modify_resource"}},
            {"scopes", nlohmann::json::array()},
            {"state", state},
            {"rev", 1},
            {"op", "create"}};
}

nlohmann::json binding(const std::string& id, const std::string& ai,
                       const std::string& device, const std::string& profile,
                       const std::string& scope,
                       const std::vector<std::string>& resources,
                       const std::string& run_id,
                       const std::vector<std::string>& operations,
                       const std::string& expires = "2027-12-31T00:00:00Z",
                       const std::string& state = "active") {
    return {{"id", id},
            {"ai_id", ai},
            {"device_id", device},
            {"profile", profile},
            {"scope", scope},
            {"resource_ids", resources},
            {"run_id", run_id},
            {"operation_ids", operations},
            {"state", state},
            {"expires_at", expires},
            {"rev", 1},
            {"op", "create"}};
}

nlohmann::json credential(const std::string& id,
                          const std::string& state = "active") {
    return {{"id", id},
            {"kind", "token"},
            {"host", "example.com"},
            {"username", "user"},
            {"secret", kMarker},
            {"state", state},
            {"rev", 1},
            {"op", "create"}};
}

nlohmann::json placement(const std::string& id, const std::string& cred,
                         const std::string& device,
                         const std::vector<std::string>& usable,
                         const std::string& state = "present") {
    return {{"id", id},
            {"credential_id", cred},
            {"device_id", device},
            {"usable_on", usable},
            {"backup_only", nlohmann::json::array()},
            {"state", state},
            {"rev", 1},
            {"op", "create"}};
}

nlohmann::json device(const std::string& id,
                      const std::string& state = "active") {
    return {{"id", id}, {"name", id}, {"state", state}, {"rev", 1},
            {"op", "create"}};
}

std::filesystem::path make_folder() {
    const std::filesystem::path folder = g_root / "folder";
    std::error_code ec;
    std::filesystem::remove_all(folder, ec);
    std::filesystem::create_directories(folder, ec);
    write_contract(folder, "ai-identities.jsonl", "AI", "ai-identity");
    write_contract(folder, "ai-bindings.jsonl", "Bindings", "ai-binding");
    write_contract(folder, "credentials.jsonl", "Credentials", "credential",
                   {"secret"});
    write_contract(folder, "placements.jsonl", "Placements", "placement");
    write_contract(folder, "devices.jsonl", "Devices", "device");

    auto limited = identity("ai-limited", {"taishi"});
    limited["capabilities"] = {"read_metadata"};
    write_rows(folder, "ai-identities.jsonl",
               {identity("ai-hermes", {"taishi", "jiguang"}),
                identity("ai-codex", {"jiguang"}),
                identity("ai-off", {"taishi"}, "archived"), limited});
    write_rows(folder, "devices.jsonl",
               {device("taishi"), device("jiguang"), device("off", "archived")});
    write_rows(folder, "credentials.jsonl",
               {credential("c1"), credential("c2"),
                credential("c3", "archived")});
    write_rows(folder, "placements.jsonl",
               {placement("p1", "c1", "taishi", {"taishi"}),
                placement("p2", "c2", "taishi", {"taishi"}),
                placement("p3", "c3", "taishi", {"taishi"}),
                placement("p4", "c1", "jiguang", {"jiguang"}),
                placement("p5", "c2", "jiguang", {"taishi"}, "missing")});

    write_rows(
        folder, "ai-bindings.jsonl",
        {binding("b-hermes-taishi", "ai-hermes", "taishi", "full", "placed",
                 {}, "hermes-taishi", {"mock.status"}),
         binding("b-codex-jiguang", "ai-codex", "jiguang", "use_only",
                 "placed", {}, "codex-jiguang", {"mock.status"}),
         binding("b-manage-explicit", "ai-hermes", "taishi", "manage",
                 "explicit", {"c1"}, "hermes-manage", {"mock.status"}),
         binding("b-explicit-denied", "ai-hermes", "jiguang", "read_only",
                 "explicit", {"c2"}, "hermes-denied", {}),
         binding("b-archived", "ai-hermes", "taishi", "full", "placed", {},
                 "archived-run", {"mock.status"}, "2027-12-31T00:00:00Z",
                 "archived"),
         binding("b-bad-profile", "ai-hermes", "taishi", "root", "placed", {},
                 "bad-profile", {"mock.status"}),
         binding("b-no-run", "ai-hermes", "taishi", "read_only", "placed", {},
                 "", {}),
         binding("b-no-expires", "ai-hermes", "taishi", "read_only", "placed",
                 {}, "no-expires", {}, ""),
         binding("b-no-ops", "ai-hermes", "taishi", "full", "placed", {},
                 "no-ops", {}),
         binding("b-unknown-ai", "ai-missing", "taishi", "read_only", "placed",
                 {}, "missing", {}),
         binding("b-unknown-device", "ai-hermes", "missing", "read_only",
                 "placed", {}, "missing-device", {}),
         binding("b-off-device", "ai-hermes", "off", "read_only", "placed", {},
                 "off-device", {}),
         binding("b-off-ai", "ai-off", "taishi", "read_only", "placed", {},
                 "off-ai", {}),
         binding("b-limited", "ai-limited", "taishi", "full", "placed", {},
                 "limited", {"mock.status"})});
    return folder;
}

const nlohmann::ordered_json* find_grant(
    const std::vector<nlohmann::ordered_json>& grants, const std::string& id) {
    for (const auto& grant : grants) {
        if (grant.value("id", "") == id) return &grant;
    }
    return nullptr;
}

bool has_warning(const cred::AiPlanResult& result, const std::string& text) {
    for (const std::string& warning : result.warnings) {
        if (warning.find(text) != std::string::npos) return true;
    }
    return false;
}

// 组合有效/失效绑定，确认坏条目产生警告而不是扩权；再检查有效草案保留主体、run、设备和动作。
void test_plan() {
    const std::filesystem::path folder = make_folder();
    cred::AiPlanOptions options;
    options.folder = folder;
    options.now = "2026-11-13T12:00:00Z";
    const cred::AiPlanResult result = cred::plan_ai_grants(options);
    CHECK(result.ok);
    if (result.grants != 4) {
        std::cerr << "grants=" << result.grants
                  << " bindings=" << result.bindings << "\n";
        for (const std::string& warning : result.warnings) {
            std::cerr << "warning: " << warning << "\n";
        }
    }
    CHECK(result.bindings == 4);
    CHECK(result.grants == 4);
    CHECK(!has_warning(result, "AI-PLAN-SECRET"));
    for (const auto& grant : result.planned_grants) {
        CHECK(grant.dump().find(kMarker) == std::string::npos);
    }
    CHECK(has_warning(result, "c3"));
    CHECK(has_warning(result, "b-bad-profile"));
    CHECK(has_warning(result, "b-no-run"));
    CHECK(has_warning(result, "b-no-expires"));
    CHECK(has_warning(result, "b-no-ops"));
    CHECK(has_warning(result, "b-unknown-ai"));
    CHECK(has_warning(result, "b-unknown-device"));
    CHECK(has_warning(result, "b-off-device"));
    CHECK(has_warning(result, "b-off-ai"));
    CHECK(has_warning(result, "b-explicit-denied"));
    CHECK(has_warning(result, "b-limited"));
    CHECK(has_warning(result, "capabilities"));

    const auto* full =
        find_grant(result.planned_grants, "grant-ai-b-hermes-taishi-c1");
    CHECK(full != nullptr);
    if (full) {
        const auto& actions = (*full)["actions"];
        CHECK(actions.is_array());
        CHECK(std::find(actions.begin(), actions.end(), "read_secret") !=
              actions.end());
        CHECK(std::find(actions.begin(), actions.end(), "modify_resource") ==
              actions.end());
        CHECK((*full)["run_id"] == "hermes-taishi");
        CHECK((*full)["execution_node_id"] == "taishi");
    }

    const auto* use_only =
        find_grant(result.planned_grants, "grant-ai-b-codex-jiguang-c1");
    CHECK(use_only != nullptr);
    if (use_only) {
        const auto& actions = (*use_only)["actions"];
        CHECK(std::find(actions.begin(), actions.end(), "read_secret") ==
              actions.end());
        CHECK(std::find(actions.begin(), actions.end(), "use_credential") !=
              actions.end());
    }

    const auto* manage = find_grant(
        result.planned_grants, "grant-ai-b-manage-explicit-c1");
    CHECK(manage != nullptr);
    if (manage) {
        const auto& actions = (*manage)["actions"];
        CHECK(std::find(actions.begin(), actions.end(), "modify_resource") !=
              actions.end());
    }

    CHECK(find_grant(result.planned_grants,
                     "grant-ai-b-explicit-denied-c2") == nullptr);
}

// 空资源集合必须产生零草案，不能因缺条件退化成“所有凭证”。
void test_empty_scope() {
    const std::filesystem::path folder = make_folder();
    write_rows(folder, "placements.jsonl", {});
    // 空 placements 文件会被 load_folder 接受；计划应只报 no placed。
    cred::AiPlanOptions options;
    options.folder = folder;
    options.now = "2026-11-13T12:00:00Z";
    const cred::AiPlanResult result = cred::plan_ai_grants(options);
    CHECK(result.ok);
    // placements 为空：placed 绑定无可展开凭证，explicit 也被 placement 拒绝。
    CHECK(result.grants == 0);
    CHECK(has_warning(result, "没有可展开的凭证"));
}

// 快捷配置只增补所需 operation/resource，保留原字段且重复调用幂等；这里不测试实际写入。
void test_add_http_permission() {
    const nlohmann::json original = {
        {"id", "bind-hermes"},
        {"ai_id", "ai-hermes"},
        {"device_id", "taishi-01"},
        {"run_id", "hermes-taishi"},
        {"scope", "placed"},
        {"resource_ids", {"cred-a"}},
        {"operation_ids", {"mock.status", "mock.echo"}},
        {"state", "active"},
        {"rev", 1},
    };
    const nlohmann::json updated =
        cred::AddAiHttpPermission(original, "cred-b");
    CHECK(updated.value("id", "") == "bind-hermes");
    CHECK(updated.value("ai_id", "") == "ai-hermes");
    CHECK(updated.value("scope", "") == "placed");
    CHECK(updated.value("rev", 0) == 1);
    const auto ops = updated["operation_ids"].get<std::vector<std::string>>();
    const auto resources = updated["resource_ids"].get<std::vector<std::string>>();
    CHECK(std::find(ops.begin(), ops.end(), "mock.status") != ops.end());
    CHECK(std::find(ops.begin(), ops.end(), "mock.echo") != ops.end());
    CHECK(std::find(ops.begin(), ops.end(), "http.request") != ops.end());
    CHECK(std::find(resources.begin(), resources.end(), "cred-a") != resources.end());
    CHECK(std::find(resources.begin(), resources.end(), "cred-b") != resources.end());
    CHECK(ops.size() == 3);
    CHECK(resources.size() == 2);

    const nlohmann::json again =
        cred::AddAiHttpPermission(updated, "cred-b");
    CHECK(again["operation_ids"].size() == 3);
    CHECK(again["resource_ids"].size() == 2);

    const nlohmann::json no_resource =
        cred::AddAiHttpPermission({{"id", "x"}}, "");
    CHECK(no_resource["operation_ids"].size() == 1);
    CHECK(!no_resource.contains("resource_ids"));
    for(const auto* key:{"operation_ids","resource_ids"}) {
        auto damaged=original;damaged[key]=nlohmann::json::array({"cred-a",42});
        std::string error;
        CHECK(cred::AddAiHttpPermission(damaged,"cred-b",&error)==damaged);
        CHECK(error=="binding_limits_invalid");
    }
}

// 有限模型配置逐一测试坏类型、重复/非法值；坏上限不能被宽松读取器解释成不限。
void test_binding_model_ceiling() {
    const auto folder=make_folder();
    auto limited=binding("models","ai-hermes","taishi","use_only","explicit",{"c1"},"models-run",{"http.request"});
    limited["models"]={"model-a","model-b"};
    write_rows(folder,"ai-bindings.jsonl",{limited});
    cred::AiPlanOptions options;options.folder=folder;options.now="2026-11-13T12:00:00Z";
    const auto valid=cred::plan_ai_grants(options);
    CHECK(valid.ok&&valid.planned_grants.size()==1);
    if(!valid.planned_grants.empty())CHECK(valid.planned_grants[0]["constraints"]["models"].dump()==limited["models"].dump());
    for(const auto& invalid:std::vector<nlohmann::json>{"model-a",{ "model-a",42},{"*"},{"model-a","model-a"},
        {""},{"model-a","bad\nmodel"},{"bad?key=value"},{std::string(161,'x')}}) {
        limited["models"]=invalid;write_rows(folder,"ai-bindings.jsonl",{limited});
        const auto rejected=cred::plan_ai_grants(options);
        CHECK(rejected.planned_grants.empty());
    }
}

// 身份上限是明确的允许列表，不能将缺失、坏类型或混合坏项按空列表放宽。
void test_identity_limits() {
    const auto folder=make_folder();
    write_rows(folder,"ai-bindings.jsonl",{binding("limit","ai-hermes","taishi","read_only","explicit",{"c1"},"limit-run",{})});
    cred::AiPlanOptions options;options.folder=folder;options.now="2026-11-13T12:00:00Z";
    const auto original=identity("ai-hermes",{"taishi"});
    const auto accepts=[&](const nlohmann::json& value){
        write_rows(folder,"ai-identities.jsonl",{value});
        return !cred::plan_ai_grants(options).planned_grants.empty();
    };
    CHECK(accepts(original));
    for(const auto* key:{"allowed_devices","capabilities"}) {
        auto missing=original;missing.erase(key);CHECK(!accepts(missing));
        const std::string allowed=std::string(key)=="allowed_devices"?"taishi":"read_metadata";
        for(const auto& invalid:std::vector<nlohmann::json>{nullptr,42,allowed,nlohmann::json::array(),
            nlohmann::json::array({allowed,42}),nlohmann::json::array({allowed,""}),
            nlohmann::json::array({allowed,allowed}),nlohmann::json::array({allowed,"*"})}) {
            auto bad=original;bad[key]=invalid;CHECK(!accepts(bad));
        }
        auto denied=original;denied[key]=nlohmann::json::array({"other"});CHECK(!accepts(denied));
    }
}

// HTTP 快捷保存后，placed 的非空资源列表必须真正规划成交集，不能继续签发所有放置资源。
void test_placed_resource_limit() {
    const auto folder=make_folder();
    auto selected=binding("placed","ai-hermes","taishi","use_only","placed",{},"placed-run",{"mock.status"});
    cred::AiPlanOptions options;options.folder=folder;options.now="2026-11-13T12:00:00Z";
    const auto plan=[&](const nlohmann::json& value){write_rows(folder,"ai-bindings.jsonl",{value});return cred::plan_ai_grants(options);};
    CHECK(plan(selected).grants==2);
    selected=cred::AddAiHttpPermission(selected,"c1");
    const auto limited=plan(selected);CHECK(limited.ok&&limited.grants==1);
    if(!limited.planned_grants.empty())CHECK(limited.planned_grants.front()["resource_id"]=="c1");
    CHECK(selected["scope"]=="placed");
    selected["resource_ids"]={"c1","not-placed"};CHECK(plan(selected).grants==1);
    selected.erase("resource_ids");CHECK(plan(selected).grants==2);
    for(const auto& invalid:std::vector<nlohmann::json>{nullptr,"c1",nlohmann::json::array({"c1",42}),
        nlohmann::json::array({"c1","c1"}),nlohmann::json::array({"c1",""}),nlohmann::json::array({"*"})}) {
        selected["resource_ids"]=invalid;CHECK(plan(selected).planned_grants.empty());
    }
    selected["scope"]="explicit";selected["resource_ids"]=nlohmann::json::array();
    CHECK(plan(selected).planned_grants.empty());
}

}  // namespace

int main() {
    g_root = std::filesystem::temp_directory_path() /
             ("cred_ai_bindings_tests_" +
              std::to_string(GetCurrentProcessId()));
    std::error_code ec;
    std::filesystem::remove_all(g_root, ec);
    std::filesystem::create_directories(g_root, ec);

    test_plan();
    test_empty_scope();
    test_add_http_permission();
    test_binding_model_ceiling();
    test_identity_limits();
    test_placed_resource_limit();

    std::filesystem::remove_all(g_root, ec);
    if (g_failures == 0) {
        std::cout << "cred_ai_bindings_tests: all passed\n";
        return 0;
    }
    std::cerr << "cred_ai_bindings_tests: " << g_failures << " failure(s)\n";
    return 1;
}
