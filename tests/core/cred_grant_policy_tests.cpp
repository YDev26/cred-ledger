// 纯授权判据的内存特征测试，固定事件和显式时间，不读文件或系统时钟。
// 断言同时核对 allow、code、exit、事件 ID 和诊断，避免仅返回 bool 相同但协议改变。
// 内存特征测试：固定输入与显式时间，不读取文件、系统时间或真实凭证。
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

#include "pipeline/L1-Core/L1-GrantEvaluation.h"
#include "pipeline/L1-Core/L1-Utc.h"

namespace {
int failures = 0;
#define CHECK(value) do { if (!(value)) { \
    std::cerr << "FAIL line " << __LINE__ << ": " << #value << '\n'; \
    ++failures; } } while (0)

// 构造完全已解析的合成授权，故意绕过 JSON 加载；这一组只针对 evaluator 本身。
cred::Grant MakeGrant(const std::string& id = "g-demo",
                      const std::string& event_id = "e-demo") {
    cred::Grant grant;
    auto& e = grant.issue;
    e.id = id;
    e.event_id = event_id;
    e.op = "issue";
    e.authority_id = "authority-demo";
    e.authority_epoch = 1;
    e.subject_type = "ai";
    e.subject_id = "ai-demo";
    e.run_id = "run-demo";
    e.execution_node_id = "node-demo";
    e.resource_type = "credential";
    e.resource_id = "credential-demo";
    e.actions = {"read_metadata"};
    e.constraints.metadata_fields = {"host", "username"};
    e.issued_by_type = "human";
    e.issued_by_id = "human-demo";
    e.issued_at = e.not_before = "1970-01-01T00:00:00Z";
    e.expires_at = "1970-01-01T01:00:00Z";
    e.expires_epoch = 3600;
    e.state = "active";
    return grant;
}
cred::GrantRequest MakeRequest() {
    cred::GrantRequest r;
    r.authority_id = "authority-demo";
    r.authority_epoch = 1;
    r.subject_type = "ai";
    r.subject_id = "ai-demo";
    r.run_id = "run-demo";
    r.execution_node_id = "node-demo";
    r.resource_type = "credential";
    r.resource_id = "credential-demo";
    r.action = "read_metadata";
    r.metadata_fields = {"host"};
    r.now = "1970-01-01T00:10:00Z";
    return r;
}
cred::GrantStore Store(std::vector<cred::Grant> grants) {
    cred::GrantStore store;
    store.ok = true;
    store.grants = std::move(grants);
    return store;
}
void Expect(const cred::GrantDecision& d, bool allow, const std::string& code,
            int exit_code, const std::string& id, const std::string& event,
            const std::string& message) {
    CHECK(d.allow == allow);
    CHECK(d.code == code);
    CHECK(d.exit_code == exit_code);
    CHECK(d.grant_id == id);
    CHECK(d.event_id == event);
    CHECK(d.message == message);
}
void Allow(const cred::GrantDecision& d, const std::string& id = "g-demo",
           const std::string& event = "e-demo") {
    Expect(d, true, "allow", 0, id, event, "grant matched");
}
void Deny(const cred::GrantDecision& d, const std::string& code,
          const std::string& message, int exit_code = 13) {
    Expect(d, false, code, exit_code, "g-demo", "e-demo", message);
}
// 空库、加载失败、坏请求与默认政策分开验证，不能全部降格为普通不匹配。
void TestDefaultsAndErrors() {
    const cred::GrantConstraints constraints;
    CHECK(constraints.metadata_fields.empty() && constraints.models.empty());
    const cred::GrantEvent event;
    CHECK(event.schema_version == 1 && event.rev == 1);
    CHECK(event.authority_epoch == 0 && event.issued_epoch == 0);
    const cred::GrantRequest defaults;
    CHECK(!defaults.trusted_management_entry);
    CHECK(!cred::GrantPolicy{}.allow_ai_read_secret);
    CHECK(!cred::GrantDecision{}.allow && cred::GrantDecision{}.exit_code == 11);
    auto r = MakeRequest();
    r.authority_id.clear();
    cred::GrantStore bad;
    Expect(cred::evaluate_grants(bad, r, {}), false, "grants_invalid", 10,
           "", "", "grants 不可用");
    bad.error_code = "chain_conflict";
    bad.error = "synthetic chain failure";
    Expect(cred::evaluate_grants(bad, r, {}), false, "chain_conflict", 14,
           "", "", "synthetic chain failure");
    bad.error_code = "grants_unreadable";
    Expect(cred::evaluate_grants(bad, r, {}), false, "grants_unreadable", 10,
           "", "", "synthetic chain failure");
    Expect(cred::evaluate_grants(Store({}), r, {}), false, "usage", 2,
           "", "", "缺少 authority_id");
    Expect(cred::evaluate_grants(Store({}), MakeRequest(), {}), false,
           "default_deny", 11, "", "", "没有完整匹配的 grant");
    r = MakeRequest(); r.now = "1970-01-01T00:10:00+00:00";
    Expect(cred::evaluate_grants(Store({MakeGrant()}), r, {}), false, "usage",
           2, "", "", "now 必须是 RFC3339 UTC");
}
// 在边界时刻比较生效与到期；一条可用 grant 不应被另一条拒绝错误遮蔽。
void TestSelectionAndTime() {
    auto a = MakeGrant("g-a", "e-a"), z = MakeGrant("g-z", "e-z");
    auto store = Store({z, a});
    Allow(cred::evaluate_grants(store, MakeRequest(), {}), "g-z", "e-z");
    std::reverse(store.grants.begin(), store.grants.end());
    Allow(cred::evaluate_grants(store, MakeRequest(), {}), "g-a", "e-a");
    auto g = MakeGrant(); auto r = MakeRequest();
    r.now = "1970-01-01T00:00:00Z";
    Allow(cred::evaluate_grants(Store({g}), r, {}));
    r.now = "1970-01-01T01:00:00Z";
    Deny(cred::evaluate_grants(Store({g}), r, {}), "grant_expired",
         "expires_at 授权已过期", 12);
    r = MakeRequest(); g.issue.not_before_epoch = 601;
    Deny(cred::evaluate_grants(Store({g}), r, {}), "grant_not_yet_valid",
         "授权尚未生效", 12);
    g = MakeGrant(); r.authority_epoch = 2;
    Deny(cred::evaluate_grants(Store({g}), r, {}), "authority_epoch_mismatch",
         "authority_epoch 不匹配", 12);
    r = MakeRequest(); g.has_revoke = true;
    g.revoke.event_id = "e-revoke"; g.revoke.revoked_epoch = 3000;
    Expect(cred::evaluate_grants(Store({g}), r, {}), false, "grant_revoked",
           12, "g-demo", "e-revoke", "授权已撤销");
}
// 多个拒绝候选时固定诊断优先序，方便调用者稳定解释当前真正缺少的范围。
void TestDenialOrder() {
    auto expired = MakeGrant("g-expired", "e-expired");
    expired.issue.expires_epoch = 600;
    auto revoked = MakeGrant("g-revoked", "e-revoked");
    revoked.has_revoke = true; revoked.revoke.event_id = "e-revoke";
    auto r = MakeRequest();
    // 同一签发时间按传入遍历顺序后者覆盖，不使用历史 priority 字段排序。
    Expect(cred::evaluate_grants(Store({expired, revoked}), r, {}), false,
           "grant_revoked", 12, "g-revoked", "e-revoke", "授权已撤销");
    Expect(cred::evaluate_grants(Store({revoked, expired}), r, {}), false,
           "grant_expired", 12, "g-expired", "e-expired", "expires_at 授权已过期");
    expired.issue.issued_epoch = 100;
    Expect(cred::evaluate_grants(Store({expired, revoked}), r, {}), false,
           "grant_expired", 12, "g-expired", "e-expired", "expires_at 授权已过期");
    auto current = MakeGrant(); current.issue.constraints.metadata_fields = {"username"};
    revoked.issue.issued_epoch = 200;
    Deny(cred::evaluate_grants(Store({current, revoked}), r, {}),
         "constraint_metadata_fields", "metadata 字段不在白名单");
    Deny(cred::evaluate_grants(Store({revoked, current}), r, {}),
         "constraint_metadata_fields", "metadata 字段不在白名单");
    Allow(cred::evaluate_grants(Store({revoked, MakeGrant()}), r, {}));
    current.issue.actions = {"use_credential"};
    current.issue.constraints.operation_ids = {"demo.run"};
    r.action = "proxy_exec"; r.operation_id = "demo.run";
    Expect(cred::evaluate_grants(Store({current}), r, {}), false,
           "no_active_grant_for_action", 13, "g-demo", "e-demo",
           "没有可用授权允许该动作/操作；active grant 缺少请求 action");
    current.issue.actions = {"proxy_exec"};
    r.operation_id = "demo.other";
    Deny(cred::evaluate_grants(Store({current}), r, {}), "constraint_operation",
         "operation_id 不在白名单");
}
// 逐项改变 authority/subject/run/device/resource，验证任一关键身份不匹配都不能借别人的 grant。
void TestIdentity() {
    auto g = MakeGrant(); const auto base = MakeRequest();
    for (int i = 0; i < 7; ++i) {
        auto r = base;
        switch (i) {
        case 0: r.authority_id = "other"; break;
        case 1: r.subject_type = "human"; break;
        case 2: r.subject_id = "other"; break;
        case 3: r.execution_node_id = "other"; break;
        case 4: r.resource_id = "other-resource"; break;
        case 5: r.resource_id = "other"; break;
        case 6: r.run_id = "other"; break;
        }
        const bool diagnostic = i == 3 || i == 6;
        Expect(cred::evaluate_grants(Store({g}), r, {}), false, "default_deny",
               11, diagnostic ? "g-demo" : "", diagnostic ? "e-demo" : "",
               i == 3 ? "没有完整匹配的 grant; execution_node_id 不匹配" :
               i == 6 ? "没有完整匹配的 grant; run_id 不匹配" : "没有完整匹配的 grant");
    }
    g.issue.run_id.clear(); auto r = base; r.run_id = "other";
    Allow(cred::evaluate_grants(Store({g}), r, {}));
}
// 覆盖元数据白名单、操作、模型、修订及可信管理入口，空值语义按字段分别测试。
void TestScopesAndPolicies() {
    auto g = MakeGrant(); auto r = MakeRequest();
    r.metadata_fields = {"host", "unlisted"};
    Deny(cred::evaluate_grants(Store({g}), r, {}), "constraint_metadata_fields",
         "metadata 字段不在白名单");
    auto h = MakeGrant("g-other", "e-other");
    h.issue.constraints.metadata_fields = {"unlisted"};
    Deny(cred::evaluate_grants(Store({h, g}), r, {}), "constraint_metadata_fields",
         "metadata 字段不在白名单");
    r = MakeRequest(); g.issue.actions = {"proxy_exec"};
    g.issue.constraints.operation_ids = {"demo.run"};
    r.action = "proxy_exec"; r.operation_id = "demo.run";
    g.issue.constraints.models = {"model-demo"}; r.model = "model-other";
    Deny(cred::evaluate_grants(Store({g}), r, {}), "constraint_model", "model 不在白名单");
    r.model = "model-demo";
    Allow(cred::evaluate_grants(Store({g}), r, {}));
    g.issue.constraints.resource_revision = "7";
    Deny(cred::evaluate_grants(Store({g}), r, {}), "constraint_revision", "resource_revision 不匹配");
    r.resource_revision = "7";
    Allow(cred::evaluate_grants(Store({g}), r, {}));
    g = MakeGrant(); r = MakeRequest(); g.issue.actions = {"read_secret"}; r.action = "read_secret";
    Deny(cred::evaluate_grants(Store({g}), r, {}), "policy_ai_read_secret", "AI read_secret 默认拒绝");
    cred::GrantPolicy policy; policy.allow_ai_read_secret = true;
    Allow(cred::evaluate_grants(Store({g}), r, policy));
    g = MakeGrant(); r = MakeRequest(); g.issue.actions = {"modify_grant"}; r.action = "modify_grant";
    Deny(cred::evaluate_grants(Store({g}), r, {}), "policy_modify_grant", "modify_grant 仅限可信人工入口");
    g.issue.subject_type = r.subject_type = "human";
    Deny(cred::evaluate_grants(Store({g}), r, {}), "policy_modify_grant", "modify_grant 仅限可信人工入口");
    r.trusted_management_entry = true;
    Allow(cred::evaluate_grants(Store({g}), r, {}));
}
// 用合法闰日与非法日期/偏移/小数秒反例，证明严格解析不会由 CRT 悄悄修正输入。
void TestUtc() {
    struct Valid { const char* text; int64_t epoch; };
    for (const auto& item : std::vector<Valid>{{"1970-01-01T00:00:00Z", 0},
             {"2000-02-29T00:00:00Z", 951782400},
             {"2024-02-29T23:59:59Z", 1709251199},
             {"3000-12-31T23:59:59Z", 32535215999LL},
             {"3001-01-01T00:00:00Z", 32535216000LL},
             {"3001-01-19T21:59:59Z", 32536850399LL}}) {
        int64_t result = -789;
        CHECK(cred::parse_utc_rfc3339(item.text, result)); CHECK(result == item.epoch);
    }
    for (const auto& text : std::vector<std::string>{"", "1969-12-31T23:59:59Z",
             "1900-02-29T00:00:00Z", "2100-02-29T00:00:00Z", "2024-02-30T00:00:00Z",
             "2024-00-01T00:00:00Z", "2024-13-01T00:00:00Z", "2024-01-00T00:00:00Z",
             "2024-01-01T24:00:00Z", "2024-01-01T00:60:00Z", "2024-01-01T00:00:60Z",
             "2024-01-01T00:00:00.000Z", "2024-01-01T00:00:00+00:00",
             "2024-01-01t00:00:00Z", "2024-01-01T00:00:00z", "20x4-01-01T00:00:00Z",
             "3001-01-19T22:00:00Z", "3001-01-20T00:00:00Z", "9999-12-31T23:59:59Z"}) {
        int64_t result = -789;
        const bool parsed = cred::parse_utc_rfc3339(text, result);
        if (parsed) std::cerr << "Unexpected UTC acceptance: " << text << " epoch=" << result << '\n';
        CHECK(!parsed); CHECK(result == -789);
    }
}
}  // namespace
int main() {
    TestDefaultsAndErrors(); TestSelectionAndTime(); TestDenialOrder();
    TestIdentity(); TestScopesAndPolicies(); TestUtc();
    if (failures) { std::cerr << failures << " failures\n"; return 1; }
    std::cout << "cred_grant_policy_tests: all passed\n";
    return 0;
}
