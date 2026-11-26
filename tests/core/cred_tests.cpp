// 早期核心综合回归：字段策略、目录修订、编辑类型、Git helper 和认证映射。
// 使用测试根目录/虚构凭证，Git 部分会在合成仓库调用实际 Git；不代表真实账号或 provider 验收。
#include "pipeline/L2-Common/L2_1-SnapshotQuery.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include <windows.h>

#include "pipeline/L3_1-Credentials/L4_1_1-AuthResolver.h"
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include "pipeline/L3_4-Git/L4_4_2-GitConfig.h"
#include "pipeline/L2-Common/L2_2-Platform.h"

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

std::filesystem::path make_folder_root() {
    const std::filesystem::path root =
        std::filesystem::temp_directory_path() /
        ("cred_folder_tests_" + std::to_string(GetCurrentProcessId()));
    std::error_code ec;
    std::filesystem::remove_all(root, ec);
    std::filesystem::create_directories(root, ec);
    return root;
}

void write_text(const std::filesystem::path& path, const std::string& text) {
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    out << text;
}

class ReviewFaultBuffer : public std::streambuf {
public:
    explicit ReviewFaultBuffer(std::string text) : text_(std::move(text)) {}
protected:
    int_type underflow() override {
        if (offset_ == text_.size()) throw std::runtime_error("synthetic_read_failure");
        next_ = text_[offset_++]; setg(&next_, &next_, &next_ + 1);
        return traits_type::to_int_type(next_);
    }
private:
    std::string text_; size_t offset_ = 0; char next_ = 0;
};

void test_review_regressions() {
    const auto root = make_folder_root();
    cred::FileContract contract; contract.file = "strict.jsonl"; contract.identity = "id";
    contract.key_fields = {"id"}; contract.strict_revisions = true;
    std::string error, code;
    CHECK(cred::append_create(root, contract, nlohmann::json{{"v",3},{"id","item"},{"name","first"}}, error));
    auto loaded = cred::load_folder_file(root / contract.file, contract, error);
    const auto first = loaded.current_rows.front();
    auto second = first.obj; second["name"] = "second";
    CHECK(cred::append_update(root, contract, first, second, error));
    CHECK(!cred::append_restore(root, contract, first, error));
    error.clear();
    CHECK(!cred::append_history_restore(root, contract, first, 1, error));
    error.clear();
    CHECK(cred::append_history_restore(root, contract, first, 2, error));
    loaded = cred::load_folder_file(root / contract.file, contract, error);
    CHECK(error.empty() && loaded.current_rows.front().rev == 3 && loaded.current_rows.front().op == "update");
    CHECK(loaded.current_rows.front().obj["name"] == "first");
    CHECK(cred::append_delete(root, contract, loaded.current_rows.front(), error));
    CHECK(cred::append_history_restore(root, contract, first, 4, error));
    loaded = cred::load_folder_file(root / contract.file, contract, error);
    CHECK(error.empty() && loaded.current_rows.front().rev == 5 && loaded.current_rows.front().op == "restore");
    auto readonly = contract; readonly.read_only_collection = true;
    const auto size = std::filesystem::file_size(root / contract.file);
    CHECK(!cred::append_delete(root, readonly, loaded.current_rows.front(), error));
    CHECK(!cred::append_history_restore(root, readonly, first, 5, error));
    CHECK(std::filesystem::file_size(root / contract.file) == size);

    contract.strict_revisions = false; contract.file = "ordinary.jsonl";
    CHECK(cred::append_create(root, contract, nlohmann::json{{"v",3},{"id","item"},{"name","ordinary"}}, error));
    loaded = cred::load_folder_file(root / contract.file, contract, error);
    CHECK(cred::append_restore(root, contract, loaded.current_rows.front(), error));
    loaded = cred::load_folder_file(root / contract.file, contract, error);
    CHECK(loaded.current_rows.front().op == "restore");
    auto exhausted = loaded.current_rows.front().obj;
    exhausted["rev"] = std::numeric_limits<int>::max();
    write_text(root / contract.file, exhausted.dump() + "\n");
    loaded = cred::load_folder_file(root / contract.file, contract, error);
    const auto exhausted_size = std::filesystem::file_size(root / contract.file);
    CHECK(!cred::append_update(root, contract, loaded.current_rows.front(), exhausted, error));
    CHECK(!cred::append_delete(root, contract, loaded.current_rows.front(), error));
    CHECK(!cred::append_restore(root, contract, loaded.current_rows.front(), error));
    CHECK(std::filesystem::file_size(root / contract.file) == exhausted_size);
    exhausted["rev"] = static_cast<long long>(std::numeric_limits<int>::max()) + 1;
    write_text(root / contract.file, exhausted.dump() + "\n");
    loaded = cred::load_folder_file(root / contract.file, contract, error);
    CHECK(!error.empty() && loaded.current_rows.empty());
    int oversized_revision = 0; bool oversized_found = false;
    std::istringstream oversized(exhausted.dump() + "\n");
    CHECK(!cred::detail::scan_max_revision(oversized, contract, first.key,
                                         oversized_revision, oversized_found, error));

    ReviewFaultBuffer buffer("{\"v\":3,\"id\":\"item\"}\n"); std::istream broken(&buffer);
    CHECK(!cred::detail::read_folder_rows(broken, contract, loaded, error, code));
    CHECK(code == cred::folder_error_code::kFileInvalid && loaded.all_rows.empty() && loaded.current_rows.empty());
    std::istringstream complete("{\"v\":3,\"id\":\"item\"}\n"); error.clear();
    CHECK(cred::detail::read_folder_rows(complete, contract, loaded, error, code));

    cred::FolderLoad source; cred::FolderFile a, b;
    a.contract.identity = b.contract.identity = "credential";
    a.contract.file = "a.jsonl"; b.contract.file = "b.jsonl";
    b.contract.hidden_fields = {"private"};
    cred::FolderRow row; row.obj = {{"id","b"},{"private","HIDDEN-SENTINEL"}}; b.current_rows.push_back(row);
    source.files = {a,b};
    const auto aggregate = cred::collect_folder_entity(source, "credential");
    CHECK(cred::folder_search_text(aggregate, row.obj).find("HIDDEN-SENTINEL") == std::string::npos);
    const auto fields = cred::derive_detail_fields(aggregate);
    CHECK(std::find(fields.begin(), fields.end(), "private") == fields.end());
}

// 检验掩码/只读/必填等契约投影，不能把 UI 限制测试当作完整授权测试。
void test_folder_field_policy() {
    const auto root=make_folder_root();
    nlohmann::json declaration={{"v",1},{"kind","folder-contract"},{"file","data.jsonl"},{"label","Data"},{"identity","record"},{"key_fields",{"id"}},
        {"required_fields",{"name","enabled","count","entity","state"}},
        {"secret_fields",{"secret-*"}},{"hidden_fields",{"internal"}},{"readonly_fields",{"stamp"}},
        {"defaults",{{"v",3}}},{"field_labels",{{"name","Name"}}},
        {"auth",{{"host_field","auth_host"}}},
        {"ui",{{"columns",{"name"}},{"custom_fields",true},{"append_columns",true},{"id_generator","random_hex_32"},
            {"groups",nlohmann::json::array({{{"id","basic"},{"label","Basic"},{"fields",{"name","declared-*"}}}})},
            {"references",{{"related",{{"identity","record"},{"field","owner"}}}}},
            {"detail_omit_fields",{"related"}}}}};
    const auto save_contract=[&](const nlohmann::json& value){write_text(root/"folder-contract.jsonl",value.dump()+"\n");};
    write_text(root/"data.jsonl","");save_contract(declaration);
    auto load=cred::load_folder(root);CHECK(load.ok);if(!load.ok)return;
    const auto contract=load.files.front().contract;
    CHECK(cred::is_required_field(contract,"id")&&cred::is_required_field(contract,"name"));
    CHECK(!cred::folder_field_removable(contract,"name")&&!cred::folder_field_removable(contract,"id"));
    CHECK(!cred::folder_field_removable(contract,"internal")&&!cred::folder_field_removable(contract,"stamp")&&!cred::folder_field_removable(contract,"rev"));
    CHECK(cred::folder_field_removable(contract,"secret-1")&&cred::folder_field_removable(contract,"custom"));
    for(const auto key:{""," space","space ","a/b","*","id","name","internal","stamp","declared-1","auth_host","related","v"})CHECK(!cred::folder_custom_field_key_valid(contract,key));
    CHECK(cred::folder_custom_field_key_valid(contract,"custom-1"));
    nlohmann::json row={{"id","first"},{"name","One"},{"enabled",false},{"count",0},{"secret-1","SYNTHETIC"},{"custom-b","B"},{"custom-a","A"},{"empty",""},{"declared-2","D"},{"auth_host","example.invalid"}};
    std::string error;
    CHECK(!cred::validate_required_fields(contract,row,error));
    CHECK(cred::append_create(root,contract,row,error));
    load=cred::load_folder(root);CHECK(load.ok);auto current=load.files.front().current_rows.front();
    CHECK(cred::validate_required_fields(contract,current.obj,error));
    auto changed=current.obj;changed.erase("name");CHECK(!cred::append_update(root,contract,current,changed,error));
    changed=current.obj;changed["name"]=nullptr;CHECK(!cred::append_update(root,contract,current,changed,error));
    changed["name"]="";CHECK(!cred::append_update(root,contract,current,changed,error));
    changed["name"]="Two";CHECK(cred::append_update(root,contract,current,changed,error));
    changed.erase("name");CHECK(!cred::append_update(root,contract,current,changed,error));CHECK(error.find("name")==std::string::npos);
    auto projected=load.files.front();projected.field_order={"name","custom-b","declared-2","secret-1","auth_host","custom-a","empty","rev"};
    CHECK(cred::derive_table_fields(projected)==std::vector<std::string>({"name","custom-b","custom-a","empty"}));
    projected.contract.ui["append_columns_before"]="name";CHECK(cred::derive_table_fields(projected)==std::vector<std::string>({"custom-b","custom-a","empty","name"}));projected.contract.ui.erase("append_columns_before");
    const auto details=cred::derive_detail_fields(projected);CHECK(std::find(details.begin(),details.end(),"related")==details.end());
    projected.field_order.push_back("other-record-only");
    const auto edit=cred::derive_edit_fields(projected,&current);CHECK(std::find(edit.begin(),edit.end(),"other-record-only")==edit.end());CHECK(std::find(edit.begin(),edit.end(),"enabled")!=edit.end());CHECK(std::find(edit.begin(),edit.end(),"related")==edit.end());
    auto stricter=contract;stricter.required_fields.push_back("new-required");load=cred::load_folder(root);current=load.files.front().current_rows.front();
    CHECK(cred::append_delete(root,stricter,current,error));load=cred::load_folder(root);current=load.files.front().current_rows.front();CHECK(cred::append_restore(root,stricter,current,error));
    auto snapshot=load;snapshot.files.front().contract.required_fields.push_back("new-required");CHECK(!cred::same_folder_snapshot(load,snapshot));
    for(const auto& required:std::vector<nlohmann::json>{42,nlohmann::json::array({"x","x"}),nlohmann::json::array({"x-*"}),nlohmann::json::array({""})}){auto bad=declaration;bad["required_fields"]=required;save_contract(bad);CHECK(!cred::load_folder(root).ok);}
    for(const auto key:{"custom_fields","append_columns","id_generator"}){auto bad=declaration;bad["ui"][key]=42;save_contract(bad);CHECK(!cred::load_folder(root).ok);}
    for(const auto& anchor:std::vector<nlohmann::json>{42,"missing"}){auto bad=declaration;bad["ui"]["append_columns_before"]=anchor;save_contract(bad);CHECK(!cred::load_folder(root).ok);}
    for(const auto& key:std::vector<nlohmann::json>{nlohmann::json::array({"other"}),nlohmann::json::array({"id","other"})}){auto bad=declaration;bad["key_fields"]=key;save_contract(bad);CHECK(!cred::load_folder(root).ok);}
    {auto bad=declaration;bad["defaults"]["id"]="fixed";save_contract(bad);CHECK(!cred::load_folder(root).ok);}
    for(const auto key:{"name","stamp","id"}){auto bad=declaration;bad["ui"]["detail_omit_fields"]={key};save_contract(bad);CHECK(!cred::load_folder(root).ok);}
    auto typed=declaration;
    typed["ui"]["groups"]=nlohmann::json::array({{{"id","basic"},{"label","Basic"},{"fields",{"name","kind"}}},{{"id","password"},{"label","Password"},{"fields",{"secret-*"}}},{{"id","ssh"},{"label","SSH"},{"fields",{"ssh_path","count"}}}});
    typed["ui"]["type_view"]={{"selector","kind"},{"variants",{{"password",{{"label","Password"},{"groups",{"password"}}}},{"ssh_key",{{"label","SSH"},{"groups",{"ssh"}}}}}}};
    save_contract(typed);load=cred::load_folder(root);CHECK(load.ok);
    const auto typed_contract=load.files.front().contract;
    auto sample=current;sample.obj={{"name","Password-1"},{"kind","password"},{"secret-1","SYNTHETIC"},{"custom-empty",nullptr}};
    const std::vector<std::string> all={"name","kind","secret-1","ssh_path","count","custom-empty"};
    auto groups=cred::folder_field_groups(typed_contract,all,&sample.obj);
    const auto group_for=[&](const std::string& id){return std::find_if(groups.begin(),groups.end(),[&](const auto& group){return group.id==id;});};
    CHECK(group_for("ssh")!=groups.end()&&group_for("ssh")->collapsed&&group_for("ssh")->fields==std::vector<std::string>({"count"}));
    CHECK(group_for("password")!=groups.end()&&!group_for("password")->collapsed);
    sample.obj["ssh_path"]="retained-path";groups=cred::folder_field_groups(typed_contract,all,&sample.obj);CHECK(group_for("ssh")->fields==std::vector<std::string>({"ssh_path","count"}));
    sample.obj["kind"]="ssh_key";groups=cred::folder_field_groups(typed_contract,all,&sample.obj);CHECK(group_for("password")->collapsed&&!group_for("ssh")->collapsed);
    sample.obj["kind"]="custom-type";groups=cred::folder_field_groups(typed_contract,all,&sample.obj);CHECK(!group_for("password")->collapsed&&!group_for("ssh")->collapsed);
    auto typed_file=projected;typed_file.contract=typed_contract;typed_file.field_order=all;typed_file.field_order.push_back("other-record-only");typed_file.current_rows[0].obj["other-record-only"]="other";
    const auto row_fields=cred::derive_detail_fields(typed_file,&sample);
    CHECK(std::find(row_fields.begin(),row_fields.end(),"other-record-only")==row_fields.end());CHECK(std::find(row_fields.begin(),row_fields.end(),"custom-empty")!=row_fields.end());
    sample.obj["kind"]="password";const auto metadata=cred::derive_edit_fields(typed_file,&sample);CHECK(std::find(metadata.begin(),metadata.end(),"ssh_path")!=metadata.end());CHECK(cred::is_secret_field(typed_contract,"secret-1"));
    for(const auto key:{"defaults","required_fields","secret_fields"}){auto bad=typed;bad["ui"]["type_view"]["variants"]["password"][key]=nlohmann::json::object();save_contract(bad);CHECK(!cred::load_folder(root).ok);}
    for(const auto& ids:std::vector<nlohmann::json>{nlohmann::json::array({"missing"}),nlohmann::json::array({"password","password"})}){auto bad=typed;bad["ui"]["type_view"]["variants"]["password"]["groups"]=ids;save_contract(bad);CHECK(!cred::load_folder(root).ok);}
    {auto bad=typed;bad["ui"]["type_view"]["selector"]="kind-*";save_contract(bad);CHECK(!cred::load_folder(root).ok);}
    save_contract(declaration);
}

void test_folder_query() {
    cred::FolderFile file;
    file.contract.secret_fields = {"secret"};
    file.contract.hidden_fields = {"internal"};
    file.field_order = {"id", "kind", "expires", "note", "secret", "internal"};
    for (const auto& value : std::vector<nlohmann::json>{
        {{"id","old"},{"kind","token"},{"expires","2026-01-01"},{"note","中文 Dynamic"},
         {"secret","SYNTHETIC-SECRET"},{"internal","SYNTHETIC-HIDDEN"}},
        {{"id","today"},{"kind","token"},{"expires","2026-11-19"}},
        {{"id","no-expiry"},{"kind","password"}},
        {{"id","deleted"},{"kind","token"},{"expires","2025-01-01"}}}) {
        cred::FolderRow row;
        row.obj = value;
        row.deleted = value["id"] == "deleted";
        file.current_rows.push_back(std::move(row));
    }
    CHECK(cred::query_folder_rows(file) == std::vector<int>({0,1,2}));
    CHECK(cred::query_folder_rows(file,{true}) == std::vector<int>({0,1,2,3}));
    CHECK(cred::query_folder_rows(file,{false,"token","2026-11-19"}) == std::vector<int>({0}));
    CHECK(cred::query_folder_rows(file,{true,"token","2026-11-19"}) == std::vector<int>({0,3}));
    CHECK(cred::query_folder_rows(file,{false,"password","2026-11-19"}).empty());
    const auto search = cred::folder_search_text(file,file.current_rows.front().obj);
    CHECK(search.find("中文 Dynamic") != std::string::npos);
    CHECK(search.find("SYNTHETIC") == std::string::npos);
    CHECK(file.current_rows.front().obj["secret"] == "SYNTHETIC-SECRET");
}

// 从契约/数据加载、投影到追加/删除/恢复，核对历史与当前行而不只看返回值。
void test_credential_folder_model() {
    const std::filesystem::path root = make_folder_root();
    const std::string contract =
        "{\"v\":1,\"kind\":\"folder-contract\",\"file\":\"data.jsonl\","
        "\"label\":\"RF\",\"identity\":\"RF\","
        "\"key_fields\":[\"UserName\",\"platform\"],"
        "\"account_field\":\"UserName\",\"platform_field\":\"platform\","
        "\"display_fields\":[\"UserName\",\"User\",\"User_ID\",\"Label\","
        "\"World\",\"Key2\",\"platform\",\"Time\"],"
        "\"secret_fields\":[\"User\",\"User_ID\",\"Key2\"],"
        "\"time_field\":\"Time\"}\n"
        "{\"v\":1,\"kind\":\"folder-contract\",\"file\":\"other.jsonl\","
        "\"label\":\"Other\",\"identity\":\"other\","
        "\"key_fields\":[\"id\"],"
        "\"display_fields\":[\"id\",\"value\"],\"secret_fields\":[]}\n";
    const std::string data =
        "{\"UserName\":\"DUMMY-USER\",\"User\":\"SENTINEL-SECRET\","
        "\"User_ID\":4,\"Label\":\"test\",\"World\":\"world\","
        "\"Key2\":0,\"platform\":\"EPIC\",\"Time\":1340203600}\n"
        "{\"UserName\":\"DUMMY-USER-2\",\"User\":\"SENTINEL-SECRET-2\","
        "\"User_ID\":\"ID-2\",\"Label\":\"test2\",\"World\":\"world2\","
        "\"Key2\":\"H2\",\"platform\":\"EPIC-2\",\"Time\":1340203600}\n";
    write_text(root / "folder-contract.jsonl", contract);
    write_text(root / "data.jsonl", data);
    write_text(root / "other.jsonl", "{\"id\":\"one\",\"value\":\"x\"}\n");

    const cred::FolderLoad load = cred::load_folder(root);
    CHECK(load.ok);
    CHECK(load.files.size() == 2);
    CHECK(load.files[0].contract.identity == "RF");
    CHECK(load.files[0].current_rows.size() == 2);
    CHECK(load.files[0].all_rows.size() == 2);
    CHECK(load.files[1].contract.label == "Other");
    CHECK(load.files[1].current_rows.size() == 1);
    CHECK(cred::is_secret_field(load.files[0].contract, "User"));
    CHECK(cred::is_secret_field(load.files[0].contract, "Key2"));
    CHECK(!cred::is_secret_field(load.files[0].contract, "World"));
    CHECK(cred::field_display(load.files[0].contract,
                             load.files[0].current_rows[0].obj, "User", true) ==
          "••••••");
    CHECK(cred::field_raw(load.files[0].current_rows[0].obj, "User") ==
          "SENTINEL-SECRET");
    CHECK(cred::field_raw(load.files[0].current_rows[0].obj, "User_ID") == "4");
    CHECK(cred::field_raw(load.files[0].current_rows[1].obj, "User_ID") ==
          "ID-2");
    const std::string legacy_time = cred::field_display(
        load.files[0].contract, load.files[0].current_rows[0].obj, "Time",
        false);
    CHECK(legacy_time.find("2012-") == 0);
    CHECK(legacy_time.find("(UTC") != std::string::npos);
    const nlohmann::json time_obj = {
        {"updated_ts", "2026-11-13T12:00:00Z"},
        {"created_ts", "2026-11-13T12:00:00Z"},
        {"created", "2026-11-13"},
    };
    const std::string updated_display = cred::field_display(
        load.files[0].contract, time_obj, "updated_ts", false);
    CHECK(updated_display.find("(UTC") != std::string::npos);
    CHECK(updated_display.find("T12:00:00Z") == std::string::npos);
    CHECK(cred::field_display(load.files[0].contract, time_obj, "created",
                              false) == "2026-11-13");
    CHECK(cred::field_display(load.files[0].contract, time_obj, "created_ts",
                              false).find("(UTC") != std::string::npos);
    CHECK(load.error.find("SENTINEL") == std::string::npos);

    // 追加 create/update/delete/restore：同 key 取最高 rev，旧行保留。
    nlohmann::json added = {
        {"UserName", "DUMMY-USER-3"}, {"User", "SENTINEL-NEW"},
        {"User_ID", 5}, {"Label", "new"}, {"World", "w3"},
        {"Key2", 1}, {"platform", "EPIC-3"}, {"Time", 1340203600}};
    std::string append_error;
    CHECK(cred::append_create(root, load.files[0].contract, added,
                              append_error));
    cred::FolderLoad after_create = cred::load_folder(root);
    CHECK(after_create.ok);
    CHECK(after_create.files[0].current_rows.size() == 3);
    CHECK(after_create.files[0].all_rows.size() == 3);
    const cred::FolderRow& created_row =
        after_create.files[0].current_rows.back();
    CHECK(!cred::field_raw(created_row.obj, "created_ts").empty());
    CHECK(cred::field_raw(created_row.obj, "created_ts").back() == 'Z');
    CHECK(cred::field_raw(created_row.obj, "created").size() == 10);
    std::string duplicate_error;
    CHECK(!cred::append_create(root, load.files[0].contract, added,
                               duplicate_error));
    CHECK(duplicate_error.find("SENTINEL") == std::string::npos);

    const cred::FolderRow& base = after_create.files[0].current_rows[0];
    nlohmann::json changed = base.obj;
    changed["User"] = "SENTINEL-UPDATED";
    CHECK(cred::append_update(root, after_create.files[0].contract, base,
                              changed, append_error));
    cred::FolderLoad after_update = cred::load_folder(root);
    CHECK(after_update.ok);
    CHECK(after_update.files[0].current_rows.size() == 3);
    CHECK(after_update.files[0].all_rows.size() == 4);
    const cred::FolderRow* updated_row = nullptr;
    for (const cred::FolderRow& row : after_update.files[0].current_rows) {
        if (row.key == base.key) {
            updated_row = &row;
            break;
        }
    }
    CHECK(updated_row != nullptr);
    if (updated_row) {
        CHECK(updated_row->rev == 2);
        CHECK(cred::field_raw(updated_row->obj, "User") ==
              "SENTINEL-UPDATED");
    }

    const cred::FolderRow edited =
        updated_row ? *updated_row : after_update.files[0].current_rows[0];
    CHECK(cred::append_delete(root, after_update.files[0].contract, edited,
                              append_error));
    cred::FolderLoad after_delete = cred::load_folder(root);
    CHECK(after_delete.ok);
    CHECK(after_delete.files[0].current_rows.size() == 3);
    CHECK(after_delete.files[0].all_rows.size() == 5);
    bool saw_deleted = false;
    for (const cred::FolderRow& row : after_delete.files[0].current_rows) {
        if (row.deleted && row.key == base.key) saw_deleted = true;
    }
    CHECK(saw_deleted);

    const cred::FolderRow& deleted =
        after_delete.files[0].all_rows.back();
    CHECK(cred::append_restore(root, after_delete.files[0].contract, deleted,
                               append_error));
    cred::FolderLoad after_restore = cred::load_folder(root);
    CHECK(after_restore.ok);
    CHECK(after_restore.files[0].current_rows.size() == 3);

    // 从旧修订恢复也必须拿到全局最大 rev + 1，不能输给当前墓碑。
    CHECK(cred::append_restore(root, after_restore.files[0].contract, base,
                               append_error));
    cred::FolderLoad after_stale_restore = cred::load_folder(root);
    CHECK(after_stale_restore.ok);
    const cred::FolderRow* stale_restored = nullptr;
    for (const cred::FolderRow& row :
         after_stale_restore.files[0].current_rows) {
        if (row.key == base.key) stale_restored = &row;
    }
    CHECK(stale_restored != nullptr);
    if (stale_restored) {
        CHECK(!stale_restored->deleted);
        CHECK(stale_restored->rev == 5);
    }

    // 坏契约/坏行/缺身份字段/路径穿越：必须报不安全，且不泄露值。
    write_text(root / "folder-contract.jsonl", "{bad json}\n");
    CHECK(!cred::load_folder(root).ok);

    write_text(root / "folder-contract.jsonl", contract);
    write_text(root / "data.jsonl",
               "{\"User\":\"SENTINEL-SECRET\",\"platform\":\"EPIC\"}\n");
    const cred::FolderLoad missing_account = cred::load_folder(root);
    CHECK(!missing_account.ok);
    CHECK(missing_account.error.find("SENTINEL") == std::string::npos);

    write_text(root / "data.jsonl",
               "{\"UserName\":\"u\",\"User\":\"SENTINEL-SECRET\","
               "\"platform\":\"\"}\n");
    const cred::FolderLoad missing_platform = cred::load_folder(root);
    CHECK(!missing_platform.ok);
    CHECK(missing_platform.error.find("SENTINEL") == std::string::npos);

    std::string traversal = contract;
    const std::string from = "\"file\":\"data.jsonl\"";
    const std::string to = "\"file\":\"../data.jsonl\"";
    traversal.replace(traversal.find(from), from.size(), to);
    write_text(root / "folder-contract.jsonl", traversal);
    CHECK(!cred::load_folder(root).ok);

    write_text(root / "folder-contract.jsonl",
               "{\"v\":1,\"kind\":\"folder-contract\",\"file\":\"data.jsonl\","
               "\"label\":\"RF\",\"identity\":\"RF\","
               "\"key_fields\":[\"UserName\"],"
               "\"display_fields\":[\"UserName\"],"
               "\"secret_fields\":[\"User\"]}\n");
    CHECK(!cred::load_folder(root).ok);

    write_text(root / "folder-contract.jsonl", contract);
    write_text(root / "data.jsonl", "");
    // 空 JSONL 是合法空注册表（v3 的 ai-identities 依赖此行为）。
    const cred::FolderLoad empty = cred::load_folder(root);
    CHECK(empty.ok);
    bool found_empty_data = false;
    for (const cred::FolderFile& file : empty.files) {
        if (file.contract.file == "data.jsonl") {
            found_empty_data = true;
            CHECK(file.current_rows.empty());
        }
    }
    CHECK(found_empty_data);

    // 旧 envelope 明确拒绝，不再隐式迁移或套用 status 别名。
    write_text(root / "data.jsonl",
               "{\"v\":2,\"UserName\":\"old\",\"platform\":\"old\",\"status\":\"active\"}\n");
    const auto old_envelope = cred::load_folder(root);
    CHECK(!old_envelope.ok);
    CHECK(old_envelope.code == cred::folder_error_code::kFileInvalid);
}

void test_folder_note_field() {
    const std::filesystem::path root = make_folder_root() / "note";
    std::error_code ec;
    std::filesystem::create_directories(root, ec);
    const std::string contract =
        "{\"v\":1,\"kind\":\"folder-contract\",\"file\":\"data.jsonl\","
        "\"label\":\"Notes\",\"identity\":\"note-test\","
        "\"key_fields\":[\"id\"],"
        "\"display_fields\":[\"id\",\"User\",\"note\"],"
        "\"secret_fields\":[\"User\"]}\n";
    write_text(root / "folder-contract.jsonl", contract);
    write_text(root / "data.jsonl",
               "{\"id\":\"a\",\"User\":\"SENTINEL-A\","
               "\"note\":\"NOTE-A\"}\n"
               "{\"id\":\"b\",\"User\":\"SENTINEL-B\","
               "\"custom_meta\":\"keep-me\"}\n");

    const cred::FolderLoad load = cred::load_folder(root);
    CHECK(load.ok);
    CHECK(load.files.size() == 1);
    if (load.files.empty()) return;
    const cred::FileContract& file_contract = load.files[0].contract;
    const std::vector<std::string>& fields = load.files[0].field_order;
    CHECK(std::find(fields.begin(), fields.end(), "note") != fields.end());
    CHECK(!cred::is_secret_field(file_contract, "note"));

    auto find_row = [](const cred::FolderFile& file,
                       const std::string& id) -> const cred::FolderRow* {
        for (const cred::FolderRow& row : file.current_rows) {
            if (cred::field_raw(row.obj, "id") == id) return &row;
        }
        return nullptr;
    };
    const cred::FolderRow* row_a = find_row(load.files[0], "a");
    const cred::FolderRow* row_b = find_row(load.files[0], "b");
    CHECK(row_a != nullptr);
    CHECK(row_b != nullptr);
    if (row_a) {
        CHECK(cred::field_raw(row_a->obj, "note") == "NOTE-A");
        CHECK(cred::field_display(file_contract, row_a->obj, "note", true) ==
              "NOTE-A");
    }
    if (row_b) {
        CHECK(cred::field_raw(row_b->obj, "note").empty());
    }

    std::string append_error;
    if (row_b) {
        nlohmann::json updated = row_b->obj;
        updated["note"] = "NOTE-B";
        CHECK(cred::append_update(root, file_contract, *row_b, updated,
                                  append_error));
    }
    cred::FolderLoad after_update = cred::load_folder(root);
    CHECK(after_update.ok);
    const cred::FolderRow* updated_b =
        after_update.files.empty() ? nullptr : find_row(after_update.files[0], "b");
    CHECK(updated_b != nullptr);
    if (updated_b) {
        CHECK(cred::field_raw(updated_b->obj, "note") == "NOTE-B");
        CHECK(cred::field_raw(updated_b->obj, "custom_meta") == "keep-me");
    }

    nlohmann::json created = {
        {"id", "c"}, {"User", "SENTINEL-C"}, {"note", "NOTE-C"}};
    CHECK(cred::append_create(root, file_contract, created, append_error));
    cred::FolderLoad after_create = cred::load_folder(root);
    CHECK(after_create.ok);
    const cred::FolderRow* created_c =
        after_create.files.empty() ? nullptr : find_row(after_create.files[0], "c");
    CHECK(created_c != nullptr);
    if (created_c) {
        CHECK(cred::field_raw(created_c->obj, "note") == "NOTE-C");
    }
}

void test_folder_contract_metadata() {
    const std::filesystem::path root = make_folder_root() / "contractmeta";
    std::error_code ec;
    std::filesystem::create_directories(root, ec);
    const std::string contract =
        "{\"v\":1,\"kind\":\"folder-contract\",\"file\":\"data.jsonl\","
        "\"label\":\"Meta\",\"identity\":\"meta\","
        "\"key_fields\":[\"id\"],"
        "\"display_fields\":[\"id\",\"value\",\"note\"],"
        "\"secret_fields\":[\"value\"],"
        "\"readonly_fields\":[\"note\"],"
        "\"field_labels\":{\"note\":\"备注\",\"value\":\"值\"}}\n";
    write_text(root / "folder-contract.jsonl", contract);
    write_text(root / "data.jsonl",
               "{\"id\":\"a\",\"value\":\"SENTINEL\",\"note\":\"n\"}\n");
    const cred::FolderLoad load = cred::load_folder(root);
    CHECK(load.ok);
    CHECK(!load.files.empty());
    if (!load.files.empty()) {
        const cred::FileContract& c = load.files[0].contract;
        CHECK(cred::is_readonly_field(c, "note"));
        CHECK(!cred::is_readonly_field(c, "value"));
        CHECK(cred::field_label(c, "note") == "备注");
        CHECK(cred::field_label(c, "missing") == "missing");
    }

    write_text(root / "folder-contract.jsonl",
               "{\"v\":1,\"kind\":\"folder-contract\",\"file\":\"data.jsonl\","
               "\"label\":\"Meta\",\"identity\":\"meta\","
               "\"key_fields\":[\"id\"],"
               "\"display_fields\":[\"id\",\"note\"],"
               "\"secret_fields\":[],"
               "\"readonly_fields\":[\"missing\"]}\n");
    CHECK(cred::load_folder(root).ok);

    write_text(root / "folder-contract.jsonl",
               "{\"v\":1,\"kind\":\"folder-contract\",\"file\":\"data.jsonl\","
               "\"label\":\"Meta\",\"identity\":\"meta\","
               "\"key_fields\":[\"id\"],"
               "\"display_fields\":[\"id\",\"note\"],"
               "\"secret_fields\":[\"note\"],"
               "\"readonly_fields\":[\"note\"]}\n");
    CHECK(!cred::load_folder(root).ok);
}

void test_game_composite_key() {
    const std::filesystem::path root = make_folder_root() / "gamekey";
    std::error_code ec;
    std::filesystem::create_directories(root, ec);
    write_text(
        root / "folder-contract.jsonl",
        "{\"v\":1,\"kind\":\"folder-contract\",\"file\":\"Game.jsonl\","
        "\"label\":\"Games\",\"identity\":\"game\","
        "\"key_fields\":[\"service\",\"username\"],"
        "\"secret_fields\":[]}\n");
    write_text(root / "Game.jsonl",
               "{\"service\":\"steam\",\"username\":\"seed\"}\n");
    const cred::FolderLoad load = cred::load_folder(root);
    CHECK(load.ok);
    CHECK(!load.files.empty());
    if (load.files.empty()) return;
    nlohmann::json row = {{"service", "steam"}, {"username", "player"}};
    std::string error;
    CHECK(cred::append_create(root, load.files[0].contract, row, error));
    const cred::FolderLoad after = cred::load_folder(root);
    CHECK(after.ok);
    bool found = false;
    for (const cred::FolderRow& current : after.files[0].current_rows) {
        if (cred::field_raw(current.obj, "service") == "steam" &&
            cred::field_raw(current.obj, "username") == "player") {
            found = true;
        }
    }
    CHECK(found);
}

// 未预声明资料字段仍可显示/保留；不意味着新增任意字段就自动有新业务能力。
void test_schema_less_fields() {
    const std::filesystem::path root = make_folder_root() / "derive";
    std::error_code ec;
    std::filesystem::create_directories(root, ec);
    write_text(
        root / "folder-contract.jsonl",
        "{\"v\":1,\"kind\":\"folder-contract\",\"file\":\"data.jsonl\","
        "\"label\":\"Derive\",\"identity\":\"derive\","
        "\"key_fields\":[\"id\"],"
        "\"display_fields\":[\"id\"],"
        "\"secret_fields\":[\"secret\"]}\n");
    write_text(root / "data.jsonl",
               "{\"id\":\"a\",\"id2\":\"x\",\"empty\":\"\","
               "\"secret\":\"SENTINEL\",\"tail\":\"t\"}\n");
    const cred::FolderLoad load = cred::load_folder(root);
    CHECK(load.ok);
    if (!load.files.empty()) {
        const cred::FolderFile& file = load.files[0];
        CHECK(file.field_order.size() == 5);
        CHECK(file.field_order[0] == "id");
        CHECK(file.field_order[1] == "id2");
        const std::vector<std::string> table = cred::derive_table_fields(file);
        CHECK(std::find(table.begin(), table.end(), "id2") != table.end());
        CHECK(std::find(table.begin(), table.end(), "empty") == table.end());
        CHECK(std::find(table.begin(), table.end(), "secret") == table.end());
        const std::vector<std::string> detail =
            cred::derive_detail_fields(file);
        CHECK(std::find(detail.begin(), detail.end(), "secret") !=
              detail.end());
        CHECK(std::find(detail.begin(), detail.end(), "empty") ==
              detail.end());
        const std::vector<std::string> edit =
            cred::derive_edit_fields(file, nullptr);
        // 新建记录时 key 字段（id）必须可填；已有行由 UI 设为只读。
        CHECK(std::find(edit.begin(), edit.end(), "id") != edit.end());
        CHECK(std::find(edit.begin(), edit.end(), "secret") != edit.end());
    }
}

void test_contract_hidden_readonly() {
    const std::filesystem::path root =
        make_folder_root() / "hidden_readonly";
    std::error_code ec;
    std::filesystem::create_directories(root, ec);
    write_text(
        root / "folder-contract.jsonl",
        "{\"v\":1,\"kind\":\"folder-contract\",\"file\":\"data.jsonl\","
        "\"label\":\"Data\",\"identity\":\"data\","
        "\"key_fields\":[\"id\"],\"secret_fields\":[],"
        "\"hidden_fields\":[\"v\",\"entity\"],"
        "\"readonly_fields\":[\"created\",\"rev\"]}\n");
    write_text(root / "data.jsonl",
               "{\"v\":3,\"entity\":\"data\",\"id\":\"a\","
               "\"created\":\"2026-01-01\",\"rev\":1,\"name\":\"n\"}\n");
    const cred::FolderLoad load = cred::load_folder(root);
    CHECK(load.ok);
    if (!load.files.empty()) {
        const cred::FolderFile& file = load.files[0];
        const std::vector<std::string> table =
            cred::derive_table_fields(file);
        CHECK(std::find(table.begin(), table.end(), "v") == table.end());
        CHECK(std::find(table.begin(), table.end(), "entity") ==
              table.end());
        CHECK(std::find(table.begin(), table.end(), "created") != table.end());
        CHECK(std::find(table.begin(), table.end(), "name") != table.end());

        const std::vector<std::string> detail =
            cred::derive_detail_fields(file);
        CHECK(std::find(detail.begin(), detail.end(), "v") == detail.end());
        CHECK(std::find(detail.begin(), detail.end(), "created") !=
              detail.end());

        const std::vector<std::string> edit =
            cred::derive_edit_fields(file, nullptr);
        CHECK(std::find(edit.begin(), edit.end(), "created") == edit.end());
        CHECK(std::find(edit.begin(), edit.end(), "rev") == edit.end());
        CHECK(std::find(edit.begin(), edit.end(), "id") != edit.end());
        CHECK(std::find(edit.begin(), edit.end(), "name") != edit.end());
    }
}

// 编辑非主键字段不应改变逻辑身份，写入仍追加修订，不覆盖旧行。
void test_update_non_key_field() {
    const std::filesystem::path root =
        make_folder_root() / "update_non_key";
    std::error_code ec;
    std::filesystem::create_directories(root, ec);
    write_text(
        root / "folder-contract.jsonl",
        "{\"v\":1,\"kind\":\"folder-contract\",\"file\":\"Game.jsonl\","
        "\"label\":\"Game\",\"identity\":\"game\","
        "\"key_fields\":[\"id\"],\"secret_fields\":[\"secret\"],"
        "\"hidden_fields\":[\"v\",\"entity\",\"op\",\"origin\"],"
        "\"readonly_fields\":[\"created\",\"updated_ts\",\"rev\"]}\n");
    write_text(root / "Game.jsonl",
               "{\"id\":\"seed\",\"service\":\"seed\",\"username\":\"seed\","
               "\"rev\":1,\"op\":\"create\",\"state\":\"active\"}\n");

    nlohmann::json row;
    row["id"] = "game-a";
    row["service"] = "S1";
    row["username"] = "user";
    row["secret"] = "SENTINEL";
    std::string error;
    CHECK(cred::append_create(root, cred::load_folder(root).files[0].contract,
                              row, error));
    const cred::FolderLoad first = cred::load_folder(root);
    CHECK(first.ok);
    CHECK(!first.files[0].current_rows.empty());
    const cred::FolderRow* current_row = nullptr;
    for (const cred::FolderRow& row2 : first.files[0].current_rows) {
        if (row2.obj.value("id", "") == "game-a") current_row = &row2;
    }
    CHECK(current_row != nullptr);
    if (current_row) {
        const cred::FolderRow& current = *current_row;
        nlohmann::json updated = current.obj;
        updated["service"] = "S2";
        CHECK(cred::append_update(root, first.files[0].contract, current,
                                  updated, error));
        const cred::FolderLoad second = cred::load_folder(root);
        CHECK(second.ok);
        const cred::FolderRow* updated_row = nullptr;
        for (const cred::FolderRow& row2 : second.files[0].current_rows) {
            if (row2.obj.value("id", "") == "game-a") updated_row = &row2;
        }
        CHECK(updated_row != nullptr);
        if (updated_row) {
            CHECK(updated_row->obj["service"] == "S2");
            CHECK(updated_row->obj["secret"] == "SENTINEL");
            CHECK(updated_row->rev == 2);
        }
    }
}

// 按原 JSON 类型转换，坏对象/数字要失败，不能静默降级成字符串。
void test_parse_edited_value() {
    const nlohmann::json current = nlohmann::json::parse(
        "{\"meta\":{\"a\":1},\"tags\":[\"x\"],\"n\":5,\"b\":true,"
        "\"s\":\"text\",\"empty\":null}");

    nlohmann::json out;
    std::string error;
    CHECK(cred::parse_edited_value(current, "meta", "{\"a\":2}", out, error));
    CHECK(out.is_object());
    CHECK(out["a"] == 2);
    CHECK(error.empty());

    CHECK(cred::parse_edited_value(current, "tags", "[\"y\"]", out, error));
    CHECK(out.is_array());
    CHECK(out[0] == "y");

    CHECK(cred::parse_edited_value(current, "n", "7", out, error));
    CHECK(out.is_number_integer());
    CHECK(out == 7);

    CHECK(cred::parse_edited_value(current, "b", "false", out, error));
    CHECK(out.is_boolean());
    CHECK(out == false);

    CHECK(cred::parse_edited_value(current, "s", "{\"a\":1}", out, error));
    CHECK(out.is_string());
    CHECK(out == "{\"a\":1}");

    CHECK(cred::parse_edited_value(current, "new_field", "plain", out, error));
    CHECK(out.is_string());

    CHECK(cred::parse_edited_value(current, "meta", "", out, error));
    CHECK(out.is_object());
    CHECK(out.empty());

    CHECK(!cred::parse_edited_value(current, "meta", "[1]", out, error));
    CHECK(!error.empty());
    CHECK(!cred::parse_edited_value(current, "n", "abc", out, error));
    CHECK(!error.empty());
    CHECK(!cred::parse_edited_value(current, "b", "yes", out, error));
    CHECK(!error.empty());
}

// 只在新建测试仓库使用 --local 配置，比较预览/应用/冲突/移除；不改真实仓库或 global。
void test_git_helper_config() {
    const std::filesystem::path root = make_folder_root() / "gith & literal %PATH% $ ! apostrophe'";
    const std::filesystem::path repo = root / "repo";
    std::error_code ec;
    std::filesystem::create_directories(repo, ec);
    write_text(
        root / "folder-contract.jsonl",
        "{\"v\":1,\"kind\":\"folder-contract\",\"file\":\"credentials.jsonl\","
        "\"label\":\"Credentials\",\"identity\":\"credential\","
        "\"key_fields\":[\"id\"],\"secret_fields\":[\"secret\"],"
        "\"auth\":{\"host_field\":\"host\",\"username_field\":\"username\","
        "\"secret_field\":\"secret\"}}\n"
        "{\"v\":1,\"kind\":\"folder-contract\",\"file\":\"placements.jsonl\","
        "\"label\":\"Placements\",\"identity\":\"placement\",\"key_fields\":[\"id\"]}\n");
    write_text(root / "credentials.jsonl",
               "{\"id\":\"gitea-test\",\"kind\":\"token\","
               "\"url\":\"http://git.example.test:3000\",\"host\":\"git.example.test:3000\",\"username\":\"player\","
               "\"secret\":\"SENTINEL\",\"state\":\"active\"}\n");

    std::string output;
    int code = -1;
    auto run=[&](std::vector<std::string> args){
        auto result=cred::capture_process(args);output=std::move(result.output);code=result.exit_code;
        return result.status==cred::CaptureStatus::completed;
    };
    CHECK(run({"git","-C",repo.u8string(),"init","-q"}));
    if (code != 0) std::cerr << "Synthetic Git init failed (" << code << "): " << output << '\n';
    CHECK(code == 0);

    cred::GitHelperOptions options;
    write_text(root / "placements.jsonl", nlohmann::json({
        {"id", "git-placement"}, {"credential_id", "gitea-test"},
        {"device_id", cred::current_machine()}, {"state", "present"}}).dump() + "\n");
    options.folder = root;
    options.repo = repo;
    options.key = "gitea-test";

    cred::GitHelperPlan plan;
    std::string error;
    const bool planned = cred::BuildGitHelperPlan(options, plan, error);
    if (!planned) std::cerr << "Synthetic Git plan failed: " << error << '\n';
    CHECK(planned);
    CHECK(plan.url == "http://git.example.test:3000");
    CHECK(plan.helper_command.find("folder-git-credential") !=
          std::string::npos);
    CHECK(plan.helper_command.find("gitea-test") != std::string::npos);
    CHECK(!plan.conflict);

    CHECK(cred::ApplyGitHelper(options, false, error));
    CHECK(run({"git","-C",repo.u8string(),"config","--local","--get-all",
        "credential.http://git.example.test:3000.helper"}));
    CHECK(code == 0);
    CHECK(output.find("folder-git-credential") != std::string::npos);

    options.url = plan.url;
    options.key.clear();
    CHECK(cred::RemoveGitHelper(options, error));
    options.key = "gitea-test";
    CHECK(run({"git","-C",repo.u8string(),"config","--local","--get-all",
        "credential.http://git.example.test:3000.helper"}));
    CHECK(code != 0);

    CHECK(run({"git","-C",repo.u8string(),"config","--local","--add",
        "credential.http://git.example.test:3000.helper","other-helper"}));
    CHECK(code == 0);
    CHECK(cred::BuildGitHelperPlan(options, plan, error));
    CHECK(plan.conflict);
    CHECK(!cred::ApplyGitHelper(options, false, error));
    CHECK(cred::ApplyGitHelper(options, true, error));
    // 损坏的配置不能当作不存在，更不能误报移除成功。
    write_text(repo / ".git" / "config", "[invalid config\n");
    CHECK(!cred::BuildGitHelperPlan(options,plan,error));
    CHECK(!cred::RemoveGitHelper(options,error));
}

// 根据契约映射解析虚构认证字段，并检验错误不回显秘密；不执行认证连接。
void test_auth_resolver() {
    const std::filesystem::path root = make_folder_root() / "authresolve";
    std::error_code ec;
    std::filesystem::create_directories(root, ec);
    write_text(
        root / "folder-contract.jsonl",
        "{\"v\":1,\"kind\":\"folder-contract\",\"file\":\"auth.jsonl\","
        "\"label\":\"Auth\",\"identity\":\"auth\",\"key_fields\":[\"id\"],"
        "\"secret_fields\":[\"secret\"],"
        "\"auth\":{\"host_field\":\"host\",\"username_field\":\"username\","
        "\"secret_field\":\"secret\",\"ssh_key_field\":\"ssh_key\"}}\n");
    write_text(root / "auth.jsonl",
               "{\"id\":\"a\",\"kind\":\"token\",\"host\":\"example.com\","
               "\"username\":\"user\",\"secret\":\"SENTINEL\","
               "\"state\":\"active\"}\n");
    const cred::FolderLoad load = cred::load_folder(root);
    CHECK(load.ok);
    CHECK(!load.files.empty());
    if (load.files.empty()) return;
    const std::string row_key = load.files[0].current_rows[0].key;
    const cred::AuthResolveResult resolved =
        cred::resolve_auth(load, "auth.jsonl", row_key);
    CHECK(resolved.ok);
    CHECK(resolved.binding.host == "example.com");
    CHECK(resolved.binding.username == "user");
    CHECK(resolved.binding.secret == "SENTINEL");
    CHECK(resolved.error.find("SENTINEL") == std::string::npos);
    CHECK(!cred::resolve_auth(load, "auth.jsonl", "missing").ok);
    // 单字段 key 也接受原始值。
    CHECK(cred::resolve_auth(load, "auth.jsonl", "a").ok);
    // auth 映射中的空字段也进入编辑表单。
    const std::vector<std::string> edit =
        cred::derive_edit_fields(load.files[0], nullptr);
    CHECK(std::find(edit.begin(), edit.end(), "ssh_key") != edit.end());
}

}  // namespace

int main(int argc,char** argv) {
    if(argc>1&&std::string(argv[1])=="--review-regressions"){test_review_regressions();return g_failures?1:0;}
    if(argc>1&&std::string(argv[1])=="--field-policy"){test_folder_field_policy();return g_failures?1:0;}
    test_review_regressions();
    test_folder_field_policy();
    test_folder_query();
    test_credential_folder_model();
    test_folder_note_field();
    test_folder_contract_metadata();
    test_game_composite_key();
    test_schema_less_fields();
    test_contract_hidden_readonly();
    test_update_non_key_field();
    test_parse_edited_value();
    test_git_helper_config();
    test_auth_resolver();
    if (g_failures == 0) { std::cout << "cred_tests: all passed\n"; return 0; }
    std::cerr << "cred_tests: " << g_failures << " failure(s)\n";
    return 1;
}
