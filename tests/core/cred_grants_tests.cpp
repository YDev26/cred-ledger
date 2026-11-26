// 从临时 JSONL 加载到纯判定的贯通回归，覆盖严格事件链与不同拒绝原因。
// 基线事件和请求是合成数据；没有网络、provider 或真实授权签发。
// 独立测试：临时 grants 文件 + 虚构 ID + 假时钟，不读取真实凭证。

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

#include "pipeline/L3_2-Permissions/L4_2_1-Grants.h"

namespace {

int g_failures = 0;
std::filesystem::path g_root;
const char* const kSentinel = "GRANT-SENTINEL-9137";

#define CHECK(condition)                                                     \
    do {                                                                     \
        if (!(condition)) {                                                  \
            std::cerr << "FAIL " << __FILE__ << ":" << __LINE__ << "  "      \
                      << #condition << "\n";                                 \
            ++g_failures;                                                    \
        }                                                                    \
    } while (0)

std::filesystem::path grant_file(const std::string& name) {
    return g_root / (name + ".jsonl");
}

void write_lines(const std::filesystem::path& path,
                 const std::vector<nlohmann::json>& rows) {
    std::filesystem::create_directories(path.parent_path());
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    for (const nlohmann::json& row : rows) out << row.dump() << "\n";
}

nlohmann::json base_issue(const std::string& id = "g1",
                          const std::string& event = "e1") {
    return {
        {"schema_version", 1},
        {"event_id", event},
        {"id", id},
        {"rev", 1},
        {"prev_event_id", nullptr},
        {"op", "issue"},
        {"authority_id", "taishi"},
        {"authority_epoch", 1},
        {"subject_type", "ai"},
        {"subject_id", "ai-test"},
        {"run_id", "run-1"},
        {"execution_node_id", "seoul-02"},
        {"resource_type", "credential"},
        {"resource_id", "cred-1"},
        {"actions", {"read_metadata"}},
        {"constraints",
         {
          {"metadata_fields", {"host", "username"}}}},
        {"issued_by", {{"subject_type", "human"}, {"subject_id", "idn-player"}}},
        {"issued_at", "2026-11-13T00:00:00Z"},
        {"not_before", "2026-11-13T00:00:00Z"},
        {"expires_at", "2026-11-14T00:00:00Z"},
        {"state", "active"},
        {"reason", "test reason"},
        {"note", "test note"},
    };
}

nlohmann::json base_revoke(const nlohmann::json& issue,
                           const std::string& event = "e1r") {
    nlohmann::json j = issue;
    j["event_id"] = event;
    j["rev"] = 2;
    j["op"] = "revoke";
    j["prev_event_id"] = issue["event_id"];
    j["state"] = "revoked";
    j["revoked_at"] = "2026-11-13T01:00:00Z";
    j["revoked_by"] = {{"subject_type", "human"}, {"subject_id", "idn-player"}};
    j["revoke_reason"] = "revoked for test";
    return j;
}

cred::GrantRequest base_request() {
    cred::GrantRequest request;
    request.authority_id = "taishi";
    request.authority_epoch = 1;
    request.subject_type = "ai";
    request.subject_id = "ai-test";
    request.run_id = "run-1";
    request.execution_node_id = "seoul-02";
    request.resource_type = "credential";
    request.resource_id = "cred-1";
    request.action = "read_metadata";
    request.metadata_fields = {"host"};
    request.now = "2026-11-13T12:00:00Z";
    return request;
}

cred::GrantDecision evaluate(const std::filesystem::path& path,
                             const cred::GrantRequest& request,
                             const cred::GrantPolicy& policy = {}) {
    return cred::evaluate_grants(cred::load_grants(path), request, policy);
}

void expect(const cred::GrantDecision& decision, bool allow,
            const std::string& code, int exit_code) {
    CHECK(decision.allow == allow);
    CHECK(decision.code == code);
    CHECK(decision.exit_code == exit_code);
}

void test_allow() {
    const auto path = grant_file("allow");
    write_lines(path, {base_issue()});
    const cred::GrantDecision d = evaluate(path, base_request());
    expect(d, true, "allow", 0);
    CHECK(d.grant_id == "g1");
    CHECK(d.event_id == "e1");
}

void test_unreadable_and_empty() {
    const cred::GrantDecision missing =
        evaluate(grant_file("does-not-exist"), base_request());
    expect(missing, false, "grants_unreadable", 10);

    const auto path = grant_file("empty");
    write_lines(path, {});
    const cred::GrantDecision empty = evaluate(path, base_request());
    expect(empty, false, "default_deny", 11);
}

void test_static_mismatch() {
    const auto path = grant_file("mismatch");
    write_lines(path, {base_issue()});

    cred::GrantRequest request = base_request();
    request.subject_id = "ai-other";
    expect(evaluate(path, request), false, "default_deny", 11);

    request = base_request();
    request.run_id = "run-other";
    expect(evaluate(path, request), false, "default_deny", 11);
    CHECK(evaluate(path,request).message.find("run_id")!=std::string::npos);

    request = base_request();
    request.execution_node_id = "jiguang";
    expect(evaluate(path, request), false, "default_deny", 11);
    CHECK(evaluate(path,request).message.find("execution_node_id")!=std::string::npos);

    request = base_request();
    request.resource_id = "cred-other";
    expect(evaluate(path, request), false, "default_deny", 11);

    request = base_request();
    request.resource_type = "device";
    expect(evaluate(path, request), false, "usage", 2);

    request = base_request();
    request.action = "read_secret";
    expect(evaluate(path, request), false, "no_active_grant_for_action", 13);

    request = base_request();
    request.authority_id = "other-authority";
    expect(evaluate(path, request), false, "default_deny", 11);
}

void test_revoke() {
    const auto path = grant_file("revoke");
    const nlohmann::json issue = base_issue();
    write_lines(path, {issue, base_revoke(issue)});
    const cred::GrantDecision d = evaluate(path, base_request());
    expect(d, false, "grant_revoked", 12);

    const auto reordered = grant_file("revoke-reordered");
    write_lines(reordered, {base_revoke(issue), issue});
    expect(evaluate(reordered, base_request()), false, "grant_revoked", 12);
}

// 坏 prev_event_id、重复 issue/revoke 或不变字段变化应阻止整库参与正常授权。
void test_chain_conflicts() {
    // 只有 revoke。
    const auto orphan = grant_file("orphan-revoke");
    write_lines(orphan, {base_revoke(base_issue())});
    expect(evaluate(orphan, base_request()), false, "chain_conflict", 14);

    // prev_event_id 错误。
    const auto wrong_prev = grant_file("wrong-prev");
    nlohmann::json issue = base_issue();
    nlohmann::json revoke = base_revoke(issue);
    revoke["prev_event_id"] = "wrong";
    write_lines(wrong_prev, {issue, revoke});
    expect(evaluate(wrong_prev, base_request()), false, "chain_conflict", 14);

    // event_id 重复。
    const auto duplicate_event = grant_file("duplicate-event");
    write_lines(duplicate_event,
                {base_issue("g1", "same"), base_issue("g2", "same")});
    expect(evaluate(duplicate_event, base_request()), false, "chain_conflict",
           14);

    // 同 id 多个 issue。
    const auto duplicate_issue = grant_file("duplicate-issue");
    write_lines(duplicate_issue,
                {base_issue("g1", "e1"), base_issue("g1", "e2")});
    expect(evaluate(duplicate_issue, base_request()), false, "chain_conflict",
           14);

    // issue/revoke 不可变字段不一致。
    const auto changed = grant_file("changed-revoke");
    nlohmann::json changed_revoke = base_revoke(issue);
    changed_revoke["subject_id"] = "ai-other";
    write_lines(changed, {issue, changed_revoke});
    expect(evaluate(changed, base_request()), false, "chain_conflict", 14);

    // 多个 revoke。
    const auto double_revoke = grant_file("double-revoke");
    write_lines(double_revoke,
                {issue, base_revoke(issue, "r1"), base_revoke(issue, "r2")});
    expect(evaluate(double_revoke, base_request()), false, "chain_conflict",
           14);

    // revoke 时间早于 issue。
    const auto early_revoke = grant_file("early-revoke");
    nlohmann::json early = base_revoke(issue);
    early["revoked_at"] = "2026-11-12T00:00:00Z";
    write_lines(early_revoke, {issue, early});
    expect(evaluate(early_revoke, base_request()), false, "chain_conflict", 14);
}

// 逐类错字段/类型/时间测试严格 schema，不能让解析器宽松地丢掉关键限制。
void test_invalid_schema() {
    const auto expect_invalid = [](const std::string& name,
                                   const nlohmann::json& row) {
        const auto path = grant_file(name);
        write_lines(path, {row});
        expect(evaluate(path, base_request()), false, "grants_invalid", 10);
    };

    expect_invalid("unknown-field", [] {
        nlohmann::json j = base_issue();
        j["extra"] = 1;
        return j;
    }());
    expect_invalid("unknown-action", [] {
        nlohmann::json j = base_issue();
        j["actions"] = {"delete"};
        return j;
    }());
    expect_invalid("unknown-constraint", [] {
        nlohmann::json j = base_issue();
        j["constraints"]["foo"] = 1;
        return j;
    }());
    expect_invalid("bad-time", [] {
        nlohmann::json j = base_issue();
        j["issued_at"] = "2026-13-01T00:00:00Z";
        return j;
    }());
    expect_invalid("ai-no-run", [] {
        nlohmann::json j = base_issue();
        j["run_id"] = nullptr;
        return j;
    }());
    expect_invalid("expires-not-later", [] {
        nlohmann::json j = base_issue();
        j["expires_at"] = j["issued_at"];
        return j;
    }());
    expect_invalid("bad-resource-type", [] {
        nlohmann::json j = base_issue();
        j["resource_type"] = "grant";
        return j;
    }());
    expect_invalid("wildcard-resource", [] {
        nlohmann::json j = base_issue();
        j["resource_id"] = "*";
        return j;
    }());
    expect_invalid("metadata-missing", [] {
        nlohmann::json j = base_issue();
        j["constraints"].erase("metadata_fields");
        return j;
    }());
    expect_invalid("operation-missing", [] {
        nlohmann::json j = base_issue();
        j["actions"] = {"proxy_exec"};
        j["constraints"] = nlohmann::json::object();
        return j;
    }());
    expect_invalid("online-with-ttl", [] {
        nlohmann::json j = base_issue();
        j["constraints"]["offline_ttl_seconds"] = 1;
        return j;
    }());
    expect_invalid("bad-proof", [] {
        nlohmann::json j = base_issue();
        j["proof"] = {{"alg", "ed25519"}};
        return j;
    }());
    expect_invalid("duplicate-actions", [] {
        nlohmann::json j = base_issue();
        j["actions"] = {"read_metadata", "read_metadata"};
        return j;
    }());
    expect_invalid("bad-subject-type", [] {
        nlohmann::json j = base_issue();
        j["subject_type"] = "robot";
        return j;
    }());
    expect_invalid("empty-reason", [] {
        nlohmann::json j = base_issue();
        j["reason"] = "";
        return j;
    }());

    const auto bad_json = grant_file("bad-json");
    {
        std::ofstream out(bad_json, std::ios::binary | std::ios::trunc);
        out << "{bad json}\n";
    }
    expect(evaluate(bad_json, base_request()), false, "grants_invalid", 10);
}

// 生效/到期与 authority epoch 是不同失效原因，需要分别固定诊断。
void test_time_and_epoch() {
    const auto not_yet_path = grant_file("not-yet");
    nlohmann::json not_yet = base_issue();
    not_yet["not_before"] = "2026-11-13T13:00:00Z";
    not_yet["expires_at"] = "2026-11-14T00:00:00Z";
    write_lines(not_yet_path, {not_yet});
    expect(evaluate(not_yet_path, base_request()), false,
           "grant_not_yet_valid", 12);

    const auto expired_path = grant_file("expired");
    nlohmann::json expired = base_issue();
    expired["issued_at"] = "2026-11-12T00:00:00Z";
    expired["not_before"] = "2026-11-12T00:00:00Z";
    expired["expires_at"] = "2026-11-13T12:00:00Z";
    write_lines(expired_path, {expired});
    expect(evaluate(expired_path, base_request()), false, "grant_expired", 12);

    // The latest matching issuance determines the diagnostic, independent of
    // physical ordering or a hard-coded expired/revoked priority.
    const auto mixed_path = grant_file("revoked-and-expired");
    nlohmann::json revoked_issue = base_issue("g-revoked", "e-revoked");
    nlohmann::json expired_issue = base_issue("g-expired", "e-expired");
    expired_issue["issued_at"] = "2026-11-12T00:00:00Z";
    expired_issue["not_before"] = "2026-11-12T00:00:00Z";
    expired_issue["expires_at"] = "2026-11-13T12:00:00Z";
    write_lines(mixed_path,
                {revoked_issue, base_revoke(revoked_issue, "e-revoked-r"),
                 expired_issue});
    const cred::GrantDecision mixed = evaluate(mixed_path, base_request());
    expect(mixed, false, "grant_revoked", 12);
    CHECK(mixed.grant_id == "g-revoked");
    CHECK(mixed.event_id == "e-revoked-r");
    auto usable=base_issue("g-usable","e-usable");
    usable["issued_at"]="2026-11-12T00:00:00Z";usable["not_before"]="2026-11-12T00:00:00Z";
    write_lines(mixed_path,{revoked_issue,base_revoke(revoked_issue,"e-revoked-r"),usable});
    expect(evaluate(mixed_path,base_request()),true,"allow",0);
    auto newer_expired=expired_issue;newer_expired["id"]="g-expired-new";newer_expired["event_id"]="e-expired-new";
    newer_expired["issued_at"]="2026-11-12T12:00:00Z";newer_expired["not_before"]="2026-11-12T12:00:00Z";
    write_lines(mixed_path,{newer_expired,expired_issue});
    const auto newest=evaluate(mixed_path,base_request());expect(newest,false,"grant_expired",12);CHECK(newest.grant_id=="g-expired-new");
    auto boundary=base_request();boundary.now="2026-11-13T12:00:00Z";
    CHECK(evaluate(expired_path,boundary).code=="grant_expired");

    const auto epoch_path = grant_file("epoch");
    write_lines(epoch_path, {base_issue()});
    cred::GrantRequest request = base_request();
    request.authority_epoch = 2;
    expect(evaluate(epoch_path, request), false,
           "authority_epoch_mismatch", 12);
}

// 元数据、operation、model、resource_revision 每项独立拒绝，防止用一个宽泛匹配代替限制。
void test_constraints() {
    const auto metadata_path = grant_file("metadata");
    write_lines(metadata_path, {base_issue()});
    cred::GrantRequest request = base_request();
    request.metadata_fields = {"host", "password"};
    expect(evaluate(metadata_path, request), false,
           "constraint_metadata_fields", 13);

    const auto operation_path = grant_file("operation");
    nlohmann::json operation = base_issue();
    operation["actions"] = {"proxy_exec"};
    operation["constraints"] = {
        {"operation_ids", {"deploy"}},
        {"models", {"deepseek-flash", "deepseek-v4-pro"}}};
    write_lines(operation_path, {operation});
    request = base_request();
    request.action = "proxy_exec";
    request.operation_id = "deploy";
    request.model = "deepseek-flash";
    expect(evaluate(operation_path, request), true, "allow", 0);
    request.model = "other-model";
    expect(evaluate(operation_path, request), false, "constraint_model", 13);
    request.model.clear();
    expect(evaluate(operation_path, request), false, "constraint_model", 13);
    request.model = "deepseek-flash";
    request.operation_id = "other";
    expect(evaluate(operation_path, request), false, "constraint_operation",
           13);

    const auto revision_path = grant_file("revision");
    nlohmann::json revision = base_issue();
    revision["constraints"]["resource_revision"] = "rev-7";
    write_lines(revision_path, {revision});
    request = base_request();
    request.resource_revision = "rev-7";
    expect(evaluate(revision_path, request), true, "allow", 0);
    request.resource_revision = "rev-8";
    expect(evaluate(revision_path, request), false, "constraint_revision", 13);

}

void test_ai_policy() {
    const auto path = grant_file("ai-secret");
    nlohmann::json grant = base_issue();
    grant["actions"] = {"read_secret"};
    grant["constraints"] = nlohmann::json::object();
    write_lines(path, {grant});

    cred::GrantRequest request = base_request();
    request.action = "read_secret";
    request.metadata_fields.clear();
    expect(evaluate(path, request), false, "policy_ai_read_secret", 13);

    cred::GrantPolicy policy;
    policy.allow_ai_read_secret = true;
    expect(evaluate(path, request, policy), true, "allow", 0);
}

void test_modify_grant_policy() {
    const auto ai_path = grant_file("modify-ai");
    nlohmann::json ai = base_issue();
    ai["actions"] = {"modify_grant"};
    ai["constraints"] = nlohmann::json::object();
    write_lines(ai_path, {ai});
    cred::GrantRequest request = base_request();
    request.action = "modify_grant";
    request.metadata_fields.clear();
    expect(evaluate(ai_path, request), false, "policy_modify_grant", 13);

    const auto human_path = grant_file("modify-human");
    nlohmann::json human = base_issue();
    human["subject_type"] = "human";
    human["run_id"] = nullptr;
    human["actions"] = {"modify_grant"};
    human["constraints"] = nlohmann::json::object();
    write_lines(human_path, {human});
    request = base_request();
    request.subject_type = "human";
    request.run_id.clear();
    request.action = "modify_grant";
    request.metadata_fields.clear();
    expect(evaluate(human_path, request), false, "policy_modify_grant", 13);
    request.trusted_management_entry = true;
    expect(evaluate(human_path, request), true, "allow", 0);
}

// 两条各允许一个字段的 grant 不可拼成一次允许多个字段的授权；必须有单条完整覆盖请求。
void test_no_concatenation() {
    const auto path = grant_file("no-concat");
    nlohmann::json a = base_issue("g1", "e1");
    a["constraints"]["metadata_fields"] = {"host"};
    nlohmann::json b = base_issue("g2", "e2");
    b["constraints"]["metadata_fields"] = {"username"};
    write_lines(path, {a, b});

    cred::GrantRequest request = base_request();
    request.metadata_fields = {"host", "username"};
    expect(evaluate(path, request), false, "constraint_metadata_fields", 13);

    nlohmann::json c = base_issue("g3", "e3");
    write_lines(path, {a, b, c});
    request.metadata_fields = {"host", "username"};
    expect(evaluate(path, request), true, "allow", 0);
}

void test_no_secret_leak() {
    const auto allow_path = grant_file("sentinel-allow");
    nlohmann::json grant = base_issue();
    grant["reason"] = kSentinel;
    grant["note"] = kSentinel;
    write_lines(allow_path, {grant});
    const cred::GrantDecision allow = evaluate(allow_path, base_request());
    CHECK(allow.allow);
    CHECK(allow.message.find(kSentinel) == std::string::npos);

    const auto deny_path = grant_file("sentinel-deny");
    nlohmann::json deny = grant;
    deny["constraints"]["metadata_fields"] = {"host"};
    write_lines(deny_path, {deny});
    cred::GrantRequest request = base_request();
    request.metadata_fields = {"username"};
    const cred::GrantDecision denied = evaluate(deny_path, request);
    CHECK(!denied.allow);
    CHECK(denied.message.find(kSentinel) == std::string::npos);

    const auto invalid_path = grant_file("sentinel-invalid");
    nlohmann::json invalid = base_issue();
    invalid["reason"] = kSentinel;
    invalid["extra"] = kSentinel;
    write_lines(invalid_path, {invalid});
    const cred::GrantStore store = cred::load_grants(invalid_path);
    CHECK(!store.ok);
    CHECK(store.error.find(kSentinel) == std::string::npos);
}
void test_current_scope_diagnostic() {
    const auto path=grant_file("current-scope-diagnostic");
    auto old=base_issue("old-proxy","old-event");old["actions"]={"proxy_exec"};old["constraints"]["operation_ids"]={"http.request"};
    auto active=base_issue("active-use","active-event");active["actions"]={"use_credential"};active["constraints"]["operation_ids"]={"http.request"};
    active["issued_at"]=active["not_before"]="2026-11-13T02:00:00Z";
    auto request=base_request();request.action="proxy_exec";request.operation_id="http.request";
    write_lines(path,{old,base_revoke(old),active});
    auto decision=evaluate(path,request);
    expect(decision,false,"no_active_grant_for_action",13);CHECK(decision.grant_id=="active-use"&&decision.event_id=="active-event");
    // Physical order and a more recently issued revoked grant cannot hide the
    // presently usable identity's action/operation mismatch.
    old["issued_at"]=old["not_before"]="2026-11-13T03:00:00Z";
    auto revoked=base_revoke(old);revoked["revoked_at"]="2026-11-13T04:00:00Z";
    write_lines(path,{active,old,revoked});expect(evaluate(path,request),false,"no_active_grant_for_action",13);
    active["actions"]={"proxy_exec"};active["constraints"]["operation_ids"]={"mock.status"};
    write_lines(path,{active,old,revoked});
    decision=evaluate(path,request);expect(decision,false,"constraint_operation",13);CHECK(decision.grant_id=="active-use");
    active["constraints"]["operation_ids"]={"http.request"};
    write_lines(path,{active,old,revoked});expect(evaluate(path,request),true,"allow",0);
    active["expires_at"]="2026-11-13T05:00:00Z";
    write_lines(path,{active,old,revoked});expect(evaluate(path,request),false,"grant_revoked",12);
    active["expires_at"]="2026-11-14T00:00:00Z";active["actions"]={"use_credential"};active["execution_node_id"]="other-node";
    write_lines(path,{active,old,revoked});expect(evaluate(path,request),false,"grant_revoked",12);
}


// 固定加载器 ID 排序、物理尾事件及判定的六字段输出，提取前即运行。
// 区分逻辑 grant 排序和物理尾 CAS；换文件行序可以改尾但不应改变已定义的候选排序。
void test_loader_order_contract() {
    const auto path = grant_file("order-contract");
    auto a = base_issue("g-a", "e-a"), z = base_issue("g-z", "e-z");
    write_lines(path, {z, a});
    auto store = cred::load_grants(path);
    CHECK(store.ok && store.grants.size() == 2 && store.event_count == 2);
    CHECK(store.tail_event_id == "e-a");
    CHECK(store.grants[0].issue.id == "g-a" && store.grants[1].issue.id == "g-z");
    auto result = cred::evaluate_grants(store, base_request(), {});
    expect(result, true, "allow", 0);
    CHECK(result.grant_id == "g-a" && result.event_id == "e-a");
    CHECK(result.message == "grant matched");
    write_lines(path, {a, z});
    store = cred::load_grants(path);
    CHECK(store.tail_event_id == "e-z");
    result = cred::evaluate_grants(store, base_request(), {});
    CHECK(result.grant_id == "g-a" && result.event_id == "e-a");
    a["constraints"]["metadata_fields"] = {"username"};
    z["constraints"]["metadata_fields"] = {"username"};
    write_lines(path, {z, a});
    result = evaluate(path, base_request());
    expect(result, false, "constraint_metadata_fields", 13);
    CHECK(result.grant_id == "g-z" && result.event_id == "e-z");
    CHECK(result.message == "metadata 字段不在白名单");
}

}  // namespace

int main() {
    g_root = std::filesystem::temp_directory_path() /
             ("cred_grants_tests_" + std::to_string(GetCurrentProcessId()));
    std::error_code ec;
    std::filesystem::remove_all(g_root, ec);
    std::filesystem::create_directories(g_root, ec);

    test_loader_order_contract();
    test_allow();
    test_unreadable_and_empty();
    test_static_mismatch();
    test_revoke();
    test_chain_conflicts();
    test_invalid_schema();
    test_time_and_epoch();
    test_constraints();
    test_ai_policy();
    test_modify_grant_policy();
    test_no_concatenation();
    test_no_secret_leak();
    test_current_scope_diagnostic();

    std::filesystem::remove_all(g_root, ec);
    if (g_failures == 0) {
        std::cout << "cred_grants_tests: all passed\n";
        return 0;
    }
    std::cerr << "cred_grants_tests: " << g_failures << " failure(s)\n";
    return 1;
}
