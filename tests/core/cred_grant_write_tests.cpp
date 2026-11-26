// 授权写入与重放回归，全部使用合成事件和临时授权文件。
// CAS（比较确认时物理尾事件后写入）与锁测试证明过期提交拒绝；不代表任意外部编辑也遵守锁。
// 独立测试：临时 grants 文件 + 虚构 ID，不读取真实凭证。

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

#include "pipeline/L3_2-Permissions/L4_2_2-GrantWrite.h"
#include "pipeline/L3_2-Permissions/L4_2_1-Grants.h"
#include "pipeline/L3_2-Permissions/L4_2_1-RouteReadiness.h"
#include "pipeline/L2-Common/L2_1-FolderModel.h"

namespace {

int g_failures = 0;
std::filesystem::path g_root;
const char* const kSentinel = "WRITE-SENTINEL-9137";

#define CHECK(condition)                                                     \
    do {                                                                     \
        if (!(condition)) {                                                  \
            std::cerr << "FAIL " << __FILE__ << ":" << __LINE__ << "  "      \
                      << #condition << "\n";                                 \
            ++g_failures;                                                    \
        }                                                                    \
    } while (0)

std::filesystem::path path_for(const std::string& name) {
    return g_root / (name + ".jsonl");
}

void write_text(const std::filesystem::path& path, const std::string& text) {
    std::filesystem::create_directories(path.parent_path());
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    out << text;
}

std::string read_text(const std::filesystem::path& path) {
    std::ifstream in(path, std::ios::binary);
    return std::string(std::istreambuf_iterator<char>(in),
                       std::istreambuf_iterator<char>());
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
          {"metadata_fields", {"host"}}}},
        {"issued_by", {{"subject_type", "human"}, {"subject_id", "idn-player"}}},
        {"issued_at", "2026-11-13T00:00:00Z"},
        {"not_before", "2026-11-13T00:00:00Z"},
        {"expires_at", "2026-11-14T00:00:00Z"},
        {"state", "active"},
        {"reason", "test reason"},
    };
}

cred::GrantWriteOptions empty_options(const std::filesystem::path& path) {
    cred::GrantWriteOptions options;
    options.grants = path;
    options.dry_run = false;
    options.expect_empty = true;
    return options;
}

cred::GrantWriteOptions tail_options(const std::filesystem::path& path,
                                     const std::string& tail) {
    cred::GrantWriteOptions options;
    options.grants = path;
    options.dry_run = false;
    options.expected_event_id = tail;
    return options;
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

// dry_run 校验但不替换正式文件；真实签发后重新加载验证事件内容，不只看返回 ok。
void test_issue_first_and_dry_run() {
    const auto path = path_for("first");
    std::filesystem::remove(path);
    cred::GrantWriteOptions dry_options = empty_options(path);
    dry_options.dry_run = true;
    const cred::GrantWriteResult preview =
        cred::issue_grant(dry_options, base_issue());
    CHECK(preview.ok);
    CHECK(!preview.applied);
    CHECK(preview.code == "dry_run");
    CHECK(!std::filesystem::exists(path));

    const cred::GrantWriteResult applied =
        cred::issue_grant(empty_options(path), base_issue());
    CHECK(applied.ok);
    CHECK(applied.applied);
    CHECK(applied.code == "issued");
    CHECK(applied.id == "g1");
    CHECK(applied.event_id == "e1");
    CHECK(applied.tail_event_id == "e1");
    const cred::GrantStore store = cred::load_grants(path);
    CHECK(store.ok);
    CHECK(store.event_count == 1);
    CHECK(store.tail_event_id == "e1");
    CHECK(store.grants.size() == 1);
}

// 在确认与写入间推进物理尾，旧 expected_event_id 应失败且保持原文件。
void test_cas() {
    const auto path = path_for("cas");
    std::filesystem::remove(path);
    CHECK(cred::issue_grant(empty_options(path), base_issue()).ok);

    cred::GrantWriteResult second =
        cred::issue_grant(tail_options(path, "e1"), base_issue("g2", "e2"));
    CHECK(second.ok);
    CHECK(second.applied);
    CHECK(cred::load_grants(path).tail_event_id == "e2");

    const std::string before = read_text(path);
    cred::GrantWriteResult stale =
        cred::issue_grant(tail_options(path, "e1"), base_issue("g3", "e3"));
    CHECK(!stale.ok);
    CHECK(stale.code == "cas_conflict");
    CHECK(stale.exit_code == 15);
    CHECK(read_text(path) == before);

    cred::GrantWriteOptions expect_empty = empty_options(path);
    const cred::GrantWriteResult nonempty =
        cred::issue_grant(expect_empty, base_issue("g4", "e4"));
    CHECK(!nonempty.ok);
    CHECK(nonempty.code == "cas_conflict");
    CHECK(nonempty.exit_code == 15);
    CHECK(read_text(path) == before);

    const auto missing = path_for("cas-missing");
    std::filesystem::remove(missing);
    const cred::GrantWriteResult missing_expected =
        cred::issue_grant(tail_options(missing, "e1"), base_issue());
    CHECK(!missing_expected.ok);
    CHECK(missing_expected.code == "cas_conflict");
    CHECK(missing_expected.exit_code == 15);
}

// 重复事件/授权及坏原文件必须失败，不能为了追加新行忽略先前坏历史。
void test_duplicates_and_damage() {
    const auto path = path_for("duplicates");
    std::filesystem::remove(path);
    CHECK(cred::issue_grant(empty_options(path), base_issue()).ok);
    const std::string before = read_text(path);

    cred::GrantWriteResult duplicate_event =
        cred::issue_grant(tail_options(path, "e1"), base_issue("g2", "e1"));
    CHECK(!duplicate_event.ok);
    CHECK(duplicate_event.code == "chain_conflict");
    CHECK(duplicate_event.exit_code == 14);
    CHECK(read_text(path) == before);

    cred::GrantWriteResult duplicate_id =
        cred::issue_grant(tail_options(path, "e1"), base_issue("g1", "e2"));
    CHECK(!duplicate_id.ok);
    CHECK(duplicate_id.code == "chain_conflict");
    CHECK(duplicate_id.exit_code == 14);
    CHECK(read_text(path) == before);

    const auto bad = path_for("bad");
    write_text(bad, "{bad json}\n");
    const std::string bad_before = read_text(bad);
    cred::GrantWriteResult invalid =
        cred::issue_grant(empty_options(bad), base_issue());
    CHECK(!invalid.ok);
    CHECK(invalid.code == "grants_invalid");
    CHECK(invalid.exit_code == 10);
    CHECK(read_text(bad) == bad_before);

    const auto conflict = path_for("conflict-existing");
    write_text(conflict,
               base_issue("g1", "e1").dump() + "\n" +
                   base_issue("g1", "e2").dump() + "\n");
    const std::string conflict_before = read_text(conflict);
    cred::GrantWriteResult conflict_result =
        cred::issue_grant(empty_options(conflict), base_issue("g2", "e3"));
    CHECK(!conflict_result.ok);
    CHECK(conflict_result.code == "chain_conflict");
    CHECK(conflict_result.exit_code == 14);
    CHECK(read_text(conflict) == conflict_before);
}

// 撤销是同 grant 的第二事件；原授权内容保留，重复撤销和错误身份不能改写链。
void test_revoke() {
    const auto path = path_for("revoke");
    std::filesystem::remove(path);
    CHECK(cred::issue_grant(empty_options(path), base_issue()).ok);

    cred::GrantRevokeSpec spec;
    spec.event_id = "e1r";
    spec.revoked_at = "2026-11-13T01:00:00Z";
    spec.revoked_by_id = "idn-player";
    spec.reason = "revoke test";
    // 共用写入管线仍保留撤销的缺失文件、CAS 与预览短路；均不得追加事件。
    const auto absent_path = path_for("revoke-absent");
    std::filesystem::remove(absent_path);
    const auto absent = cred::revoke_grant(empty_options(absent_path), "g1", spec);
    CHECK(!absent.ok && absent.code == "grants_unreadable" && absent.exit_code == 10);
    CHECK(!std::filesystem::exists(absent_path));
    const std::string original = read_text(path);
    const auto stale = cred::revoke_grant(tail_options(path, "old-tail"), "missing", spec);
    CHECK(!stale.ok && stale.code == "cas_conflict" && stale.exit_code == 15);
    CHECK(stale.tail_event_id == "e1");
    CHECK(read_text(path) == original);
    auto preview_options = tail_options(path, "e1");
    preview_options.dry_run = true;
    const auto preview = cred::revoke_grant(preview_options, "g1", spec);
    CHECK(preview.ok && !preview.applied && preview.code == "dry_run");
    CHECK(preview.tail_event_id == "e1r");
    CHECK(read_text(path) == original);
    cred::GrantWriteResult revoked =
        cred::revoke_grant(tail_options(path, "e1"), "g1", spec);
    CHECK(revoked.ok);
    CHECK(revoked.applied);
    CHECK(revoked.code == "revoked");
    CHECK(revoked.tail_event_id == "e1r");

    const cred::GrantStore store = cred::load_grants(path);
    CHECK(store.ok);
    CHECK(store.event_count == 2);
    CHECK(store.grants.size() == 1);
    CHECK(store.grants[0].has_revoke);
    CHECK(store.grants[0].revoke.prev_event_id == "e1");
    const cred::GrantDecision decision =
        cred::evaluate_grants(store, base_request(), cred::GrantPolicy{});
    CHECK(!decision.allow);
    CHECK(decision.code == "grant_revoked");
    CHECK(decision.exit_code == 12);

    const std::string before = read_text(path);
    cred::GrantRevokeSpec again = spec;
    again.event_id = "e1r-2";
    cred::GrantWriteResult duplicate =
        cred::revoke_grant(tail_options(path, "e1r"), "g1", again);
    CHECK(!duplicate.ok);
    CHECK(duplicate.code == "write_conflict");
    CHECK(duplicate.exit_code == 16);
    CHECK(read_text(path) == before);

    cred::GrantWriteResult missing =
        cred::revoke_grant(tail_options(path, "e1r"), "missing", again);
    CHECK(!missing.ok);
    CHECK(missing.code == "write_conflict");
    CHECK(missing.exit_code == 16);
}

// 显式持有 .lock 模拟其他 writer；同时检查缺 CAS 与裸文件路径的真实错误/支持边界。
void test_lock_and_usage() {
    const auto path = path_for("lock");
    std::filesystem::remove(path);
    CHECK(cred::issue_grant(empty_options(path), base_issue()).ok);

    std::wstring lock_name = path.filename().wstring() + L".lock";
    const std::filesystem::path lock_path = path.parent_path() / lock_name;
    HANDLE held = CreateFileW(lock_path.wstring().c_str(),
                              GENERIC_READ | GENERIC_WRITE, 0, nullptr,
                              OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    CHECK(held != INVALID_HANDLE_VALUE);
    if (held != INVALID_HANDLE_VALUE) {
        cred::GrantWriteResult busy =
            cred::issue_grant(tail_options(path, "e1"), base_issue("g2", "e2"));
        CHECK(!busy.ok);
        CHECK(busy.code == "lock_busy");
        CHECK(busy.exit_code == 17);
        CloseHandle(held);
    }

    cred::GrantWriteOptions no_cas;
    no_cas.grants = path_for("no-cas");
    no_cas.dry_run = false;
    cred::GrantWriteResult usage = cred::issue_grant(no_cas, base_issue());
    CHECK(!usage.ok);
    CHECK(usage.code == "usage");
    CHECK(usage.exit_code == 2);

    // 裸文件名（无父目录）也要能原子写入。
    const std::filesystem::path bare = "cred_grant_write_bare.jsonl";
    std::error_code ec;
    std::filesystem::remove(bare, ec);
    std::filesystem::remove(bare.wstring() + L".lock", ec);
    const cred::GrantWriteResult bare_result =
        cred::issue_grant(empty_options(bare), base_issue("bare", "bare-e1"));
    CHECK(bare_result.ok);
    CHECK(std::filesystem::exists(bare));
    std::filesystem::remove(bare, ec);
    std::filesystem::remove(bare.wstring() + L".lock", ec);
}

// 允许资料 reason/note 保留哨兵，但返回诊断不回显；这是资料与错误输出边界测试。
void test_no_secret_leak() {
    const auto path = path_for("sentinel");
    std::filesystem::remove(path);
    nlohmann::json issue = base_issue();
    issue["reason"] = kSentinel;
    issue["note"] = kSentinel;
    const cred::GrantWriteResult result =
        cred::issue_grant(empty_options(path), issue);
    CHECK(result.ok);
    CHECK(result.error.find(kSentinel) == std::string::npos);
    CHECK(read_text(path).find(kSentinel) != std::string::npos);
}
void test_route_scope() {
    cred::GrantEvent event;event.subject_type="ai";event.subject_id="ai-test";event.run_id="run-1";
    event.execution_node_id="node-1";event.resource_type="credential";event.resource_id="cred-1";
    event.actions={"use_credential"};event.constraints.operation_ids={"http.request"};
    cred::RouteRequirement route{"/cred/codex","ai-test","run-1","node-1","cred-1",{}};
    CHECK(cred::valid_route_requirement(route));
    CHECK(cred::check_route_scope(event,{}).state==cred::RouteState::Unverified);
    auto result=cred::check_route_scope(event,route);
    CHECK(result.state==cred::RouteState::Missing&&result.missing==std::vector<std::string>{"proxy_exec"});
    event.actions.push_back("proxy_exec");
    CHECK(cred::check_route_scope(event,route).state==cred::RouteState::Ready);
    event.constraints.models={"model-a"};
    CHECK(cred::check_route_scope(event,route).state==cred::RouteState::Unverified);
    route.models={"model-b"};CHECK(cred::check_route_scope(event,route).state==cred::RouteState::Missing);
    route.models={"model-a"};CHECK(cred::check_route_scope(event,route).state==cred::RouteState::Ready);
    route.run_id="wrong-run";CHECK(cred::check_route_scope(event,route).missing.front()=="run_id");
    route.prefix="/cred/codex?token=SYNTHETIC";CHECK(!cred::valid_route_requirement(route));
    CHECK(cred::check_route_scope(event,route).state==cred::RouteState::Unverified);
}

// 分别检查设备分区、跨分区唯一性、目标分区 CAS、不相关文件保留与 store 锁。
void test_device_directory() {
    const auto directory = g_root / "permissions";
    std::filesystem::create_directories(directory);
    CHECK(cred::load_grants(directory).ok);
    auto first = base_issue("ga", "ea");
    first["execution_node_id"] = "node-a";
    auto second = base_issue("gb", "eb");
    second["execution_node_id"] = "node-b";
    second["expires_at"] = "2099-01-01T00:00:00Z";
    CHECK(cred::grant_partition(directory, "node-a").filename() == "device-6e6f64652d61.jsonl");
    CHECK(cred::grant_partition(directory, u8"机器").filename() == "device-e69cbae599a8.jsonl");
    CHECK(cred::issue_grant(empty_options(directory), first).applied);
    CHECK(cred::issue_grant(empty_options(directory), second).applied);
    auto store = cred::load_grants(directory);
    CHECK(store.ok && store.event_count == 2 && store.tail_event_id.empty());
    auto request = base_request(); request.execution_node_id = "node-b";
    CHECK(cred::evaluate_grants(store, request, cred::GrantPolicy{}).allow);
    const auto other_before = read_text(cred::grant_partition(directory, "node-b"));
    auto duplicate = second; duplicate["id"] = "ga"; duplicate["event_id"] = "new";
    CHECK(cred::issue_grant(tail_options(directory, "eb"), duplicate).exit_code == 16);
    duplicate["id"] = "gc"; duplicate["event_id"] = "ea";
    CHECK(cred::issue_grant(tail_options(directory, "eb"), duplicate).exit_code == 16);
    cred::GrantRevokeSpec revoke;
    revoke.event_id = "era"; revoke.revoked_at = "2026-11-13T01:00:00Z";
    revoke.revoked_by_id = "idn-player"; revoke.reason = "directory revoke";
    CHECK(cred::revoke_grant(tail_options(directory, "eb"), "ga", revoke).exit_code == 15);
    CHECK(cred::revoke_grant(tail_options(directory, "ea"), "ga", revoke).applied);
    CHECK(read_text(cred::grant_partition(directory, "node-b")) == other_before);
    store = cred::load_grants(directory);
    CHECK(store.ok && store.event_count == 3 && store.grants.front().has_revoke);
    revoke.event_id = "erb";
    CHECK(cred::narrow_grant_models(tail_options(directory, "eb"), "gb", {"model-a"},
        "gb-new", "eb-new", revoke).applied);
    CHECK(cred::load_grants(cred::grant_partition(directory, "node-b")).event_count == 3);
    CHECK(cred::load_grants(directory).event_count == 5);
    auto human = base_issue("gh", "eh");
    human["subject_type"] = "human"; human["run_id"] = nullptr;
    human["execution_node_id"] = "";
    CHECK(cred::issue_grant(empty_options(directory), human).applied);
    CHECK(std::filesystem::exists(directory / "unscoped.jsonl"));
    request.subject_type = "human"; request.run_id.clear(); request.execution_node_id.clear();
    CHECK(cred::evaluate_grants(cred::load_grants(directory), request, cred::GrantPolicy{}).allow);
    request.execution_node_id = "node-a";
    CHECK(!cred::evaluate_grants(cred::load_grants(directory), request, cred::GrantPolicy{}).allow);
    auto invalid = first; invalid["execution_node_id"] = "";
    CHECK(cred::issue_grant(empty_options(directory), invalid).exit_code == 10);
    invalid["execution_node_id"] = std::string(101, 'a');
    CHECK(cred::issue_grant(empty_options(directory), invalid).exit_code == 10);
    const auto wrong = directory / "device-78.jsonl";
    write_text(wrong, first.dump() + "\n");
    CHECK(cred::load_grants(directory).error_code == "chain_conflict");
    std::filesystem::remove(wrong);
    write_text(wrong, "");
    CHECK(cred::load_grants(directory).ok);
    std::filesystem::remove(wrong);
    write_text(directory / "device-XX.jsonl", "");
    CHECK(!cred::load_grants(directory).ok);
    std::filesystem::remove(directory / "device-XX.jsonl");
    const auto lock_path = directory / ".store.lock";
    HANDLE held = CreateFileW(lock_path.c_str(), GENERIC_READ | GENERIC_WRITE,
        0, nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
    CHECK(held != INVALID_HANDLE_VALUE);
    if (held != INVALID_HANDLE_VALUE) {
        CHECK(cred::issue_grant(empty_options(directory), invalid).exit_code == 10);
        CHECK(cred::issue_grant(tail_options(directory, "eb"), base_issue("new", "new")).exit_code == 17);
        CloseHandle(held);
    }
}

// 播种复制完整原事件行，不把重放后的规范化对象或部分读取当成历史转换结果。
void test_partition_seed_snapshot() {
    const auto source=g_root/"seed-source",output=g_root/"seed-output";
    std::filesystem::create_directories(source);
    cred::FolderLoad catalog;catalog.ok=true;
    cred::FolderFile history;history.contract.file="history.jsonl";history.contract.identity="grant";
    catalog.files.push_back(history);
    auto issue=base_issue("seed-grant","seed-issue");issue["execution_node_id"]="node-a";
    auto revoked=issue;revoked["event_id"]="seed-revoke";revoked["rev"]=2;revoked["op"]="revoke";
    revoked["state"]="revoked";revoked["prev_event_id"]="seed-issue";
    revoked["revoked_at"]="2026-11-13T01:00:00Z";
    revoked["revoked_by"]={{"subject_type","human"},{"subject_id","synthetic-human"}};
    revoked["revoke_reason"]="synthetic";
    const std::string first="  "+issue.dump()+"  ",second="\t"+revoked.dump()+" ";
    write_text(source/"history.jsonl",first+"\r\n\n"+second+"\r\n");
    std::string code;
    CHECK(cred::seed_grant_partitions(catalog,source,output,code));
    const auto target=cred::grant_partition(output,"node-a");
    CHECK(read_text(target)==first+"\n"+second+"\n");
    const auto seeded=cred::load_grants(output);
    CHECK(seeded.ok&&seeded.event_count==2&&seeded.grants.front().has_revoke);
    const auto before=read_text(target);
    CHECK(cred::seed_grant_partitions(catalog,source,output,code)&&read_text(target)==before);

    auto bad=catalog;history.contract.file="bad.jsonl";bad.files.push_back(history);
    write_text(source/"bad.jsonl","{broken}\n");
    const auto rejected=g_root/"seed-rejected";
    CHECK(!cred::seed_grant_partitions(bad,source,rejected,code)&&code=="source_grants_invalid");
    CHECK(!std::filesystem::exists(rejected));
    std::filesystem::remove(source/"bad.jsonl");
    CHECK(!cred::seed_grant_partitions(bad,source,rejected,code)&&code=="source_grants_unreadable");
    CHECK(!std::filesystem::exists(rejected)&&read_text(target)==before);

    // 文件独占时必须报告读取失败，不能将打不开的源当作空事件集成功播种。
    HANDLE held=CreateFileW((source/"history.jsonl").c_str(),GENERIC_READ,0,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
    CHECK(held!=INVALID_HANDLE_VALUE);
    if(held!=INVALID_HANDLE_VALUE){
        CHECK(!cred::seed_grant_partitions(catalog,source,rejected,code)&&code=="source_grants_unreadable");
        CloseHandle(held);
    }
    CHECK(!std::filesystem::exists(rejected));
}

}  // namespace

int main() {
    g_root = std::filesystem::temp_directory_path() /
             ("cred_grant_write_tests_" +
              std::to_string(GetCurrentProcessId()));
    std::error_code ec;
    std::filesystem::remove_all(g_root, ec);
    std::filesystem::create_directories(g_root, ec);

    test_issue_first_and_dry_run();
    test_cas();
    test_duplicates_and_damage();
    test_revoke();
    test_lock_and_usage();
    test_no_secret_leak();
    test_route_scope();
    test_device_directory();
    test_partition_seed_snapshot();

    std::filesystem::remove_all(g_root, ec);
    if (g_failures == 0) {
        std::cout << "cred_grant_write_tests: all passed\n";
        return 0;
    }
    std::cerr << "cred_grant_write_tests: " << g_failures << " failure(s)\n";
    return 1;
}
