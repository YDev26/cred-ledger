// 手工构造 placement 快照，验证精确 credential/device 与 present/missing 判定。
// 这些是资料策略检查，不做磁盘探测；旧 usable_on/backup_only 夹具字段不应恢复旧别名能力。
// 独立测试：手动构造 FolderLoad，不读取真实凭证。

#include <iostream>
#include <string>
#include <vector>

#include <nlohmann/json.hpp>

#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include "pipeline/L3_2-Permissions/L4_2_1-Placements.h"

namespace {

int g_failures = 0;

#define CHECK(condition)                                                     \
    do {                                                                     \
        if (!(condition)) {                                                  \
            std::cerr << "FAIL " << __FILE__ << ":" << __LINE__ << "  "      \
                      << #condition << "\n";                                 \
            ++g_failures;                                                    \
        }                                                                    \
    } while (0)

cred::FolderRow make_row(const nlohmann::json& obj) {
    cred::FolderRow row;
    row.file = "placements.jsonl";
    row.obj = obj;
    row.key = obj.value("id", "");
    row.rev = 1;
    row.op = "create";
    row.state = obj.value("state", "");
    row.current = true;
    row.deleted = false;
    return row;
}

cred::FolderLoad make_load(const std::vector<nlohmann::json>& rows) {
    cred::FolderLoad load;
    load.ok = true;
    cred::FolderFile file;
    file.contract.file = "placements.jsonl";
    file.contract.identity = "placement";
    file.contract.key_fields = {"id"};
    for (const nlohmann::json& obj : rows) {
        file.current_rows.push_back(make_row(obj));
    }
    load.files.push_back(std::move(file));
    return load;
}

nlohmann::json placement(const std::string& id, const std::string& credential,
                         const std::string& device,
                         const std::vector<std::string>& usable,
                         const std::vector<std::string>& backup,
                         const std::string& state) {
    return {{"id", id},
            {"credential_id", credential},
            {"device_id", device},
            {"usable_on", usable},
            {"backup_only", backup},
            {"state", state}};
}

// 缺少 placement 契约也必须拒绝，不因规则缺席默认放行。
void test_no_placements() {
    cred::FolderLoad load;
    load.ok = true;
    const cred::PlacementDecision d =
        cred::check_placement(load, "cred-1", "taishi");
    CHECK(d.enforce);
    CHECK(!d.allowed);
    CHECK(d.code == "no_placement");
}

void test_usable_on() {
    const cred::FolderLoad load =
        make_load({placement("p1", "cred-1", "taishi", {"taishi"}, {}, "present")});
    const cred::PlacementDecision d =
        cred::check_placement(load, "cred-1", "taishi");
    CHECK(d.enforce);
    CHECK(d.allowed);
    CHECK(d.code == "placement_usable");
    CHECK(d.placement_id == "p1");
}

// 只靠当前 device_id 和 present 就成立，测试刻意不依赖旧 usable_on 数组。
void test_device_present() {
    const cred::FolderLoad load =
        make_load({placement("p1", "cred-1", "taishi", {}, {}, "present")});
    const cred::PlacementDecision d =
        cred::check_placement(load, "cred-1", "taishi");
    CHECK(d.allowed);
    CHECK(d.code == "placement_usable");
}


// 明确 missing 要拒绝，即使夹具还带旧 usable_on 字段也不能覆盖新规则。
void test_missing() {
    const cred::FolderLoad load =
        make_load({placement("p1", "cred-1", "taishi", {"taishi"}, {}, "missing")});
    const cred::PlacementDecision d =
        cred::check_placement(load, "cred-1", "taishi");
    CHECK(!d.allowed);
    CHECK(d.code == "placement_missing");
    CHECK(d.placement_id == "p1");
}

// 其他设备的 present 不授予本设备权限。
void test_other_machine() {
    const cred::FolderLoad load =
        make_load({placement("p1", "cred-1", "jiguang", {"jiguang"}, {},
                             "present")});
    const cred::PlacementDecision d =
        cred::check_placement(load, "cred-1", "taishi");
    CHECK(!d.allowed);
    CHECK(d.code == "not_on_machine");
}

void test_no_placement_for_credential() {
    const cred::FolderLoad load =
        make_load({placement("p1", "cred-2", "taishi", {"taishi"}, {},
                             "present")});
    const cred::PlacementDecision d =
        cred::check_placement(load, "cred-1", "taishi");
    CHECK(!d.allowed);
    CHECK(d.code == "no_placement");
}

void test_empty_placements() {
    const cred::FolderLoad load = make_load({});
    const cred::PlacementDecision d =
        cred::check_placement(load, "cred-1", "taishi");
    CHECK(d.enforce);
    CHECK(!d.allowed);
    CHECK(d.code == "no_placement");
}

// 遍历找到本设备登记；函数名沿用历史命名，实际断言只依赖精确设备。
void test_any_usable_wins() {
    const cred::FolderLoad load = make_load(
        {placement("p1", "cred-1", "jiguang", {"jiguang"}, {}, "present"),
         placement("p2", "cred-1", "taishi", {"taishi"}, {}, "present")});
    const cred::PlacementDecision d =
        cred::check_placement(load, "cred-1", "taishi");
    CHECK(d.allowed);
    CHECK(d.placement_id == "p2");
}


void test_empty_credential() {
    const cred::FolderLoad load =
        make_load({placement("p1", "cred-1", "taishi", {"taishi"}, {},
                             "present")});
    const cred::PlacementDecision d =
        cred::check_placement(load, "", "taishi");
    CHECK(!d.allowed);
    CHECK(d.code == "invalid_credential");
}

}  // namespace

int main() {
    test_no_placements();
    test_usable_on();
    test_device_present();
    test_missing();
    test_other_machine();
    test_no_placement_for_credential();
    test_empty_placements();
    test_any_usable_wins();
    test_empty_credential();

    if (g_failures == 0) {
        std::cout << "cred_placements_tests: all passed\n";
        return 0;
    }
    std::cerr << "cred_placements_tests: " << g_failures << " failure(s)\n";
    return 1;
}
