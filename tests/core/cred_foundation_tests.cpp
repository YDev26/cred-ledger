// 基础设施回归：Result、诊断日志、AppContext 和一次性资料仓库加载。
// 缺失/坏契约等输入验证稳定错误，不以一次成功加载证明所有跨文件关系正确。
#include <algorithm>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <memory>
#include <sstream>
#include <string>
#include <vector>
#include <limits>
#include "pipeline/L2-Common/L2_2-ChildEnvironment.h"
#include "pipeline/L2-Common/L2_2-Platform.h"
#include <wil/resource.h>
#include <windows.h>

#include <nlohmann/json.hpp>

#include "pipeline/L2-Common/L2_2-AppContext.h"
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include "pipeline/L2-Common/L2_1-NetworkView.h"
#include "pipeline/L2-Common/L2_1-FolderRepository.h"
#include "pipeline/L2-Common/L2_1-FolderSupport.h"
#include "pipeline/L2-Common/L2_1-SnapshotQuery.h"
#include "pipeline/L2-Common/L2_2-Log.h"
#include "pipeline/L1-Core/L1-Result.h"

namespace {

int g_failures = 0;

#define CHECK(condition)                                                     \
    do {                                                                     \
        if (!(condition)) {                                                  \
            std::cerr << __FILE__ << ":" << __LINE__                         \
                      << " CHECK failed: " #condition "\n";                  \
            ++g_failures;                                                    \
        }                                                                    \
    } while (0)

// 每组通过带时间标记的临时目录隔离文件；清理只用于该测试拥有的路径。
std::filesystem::path TempRoot(const std::string& tag) {
    const auto stamp = std::chrono::steady_clock::now()
                           .time_since_epoch()
                           .count();
    const std::filesystem::path root =
        std::filesystem::temp_directory_path() /
        ("cred-foundation-" + tag + "-" + std::to_string(stamp));
    std::error_code ec;
    std::filesystem::remove_all(root, ec);
    std::filesystem::create_directories(root, ec);
    CHECK(!ec);
    return root;
}

std::string ReadFile(const std::filesystem::path& path) {
    std::ifstream in(path, std::ios::binary);
    return std::string((std::istreambuf_iterator<char>(in)),
                       std::istreambuf_iterator<char>());
}

void WriteFile(const std::filesystem::path& path, const std::string& text) {
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    out << text;
}

// 成功值/错误值分开，并覆盖 move-only 类型；调用方仍须先检查 ok 再解引用。
void TestResult() {
    const auto success = cred::Ok(42);
    CHECK(success.ok());
    CHECK(static_cast<bool>(success));
    CHECK(*success == 42);
    CHECK(success.error().empty());

    const auto failure = cred::Err<int>("bad_input", "bad value");
    CHECK(!failure.ok());
    CHECK(!static_cast<bool>(failure));
    CHECK(failure.error().code == "bad_input");
    CHECK(failure.error().message == "bad value");
    CHECK(cred::Err<int>("x", "x").value_or(9) == 9);

    auto move_only = cred::Ok(std::make_unique<int>(7));
    CHECK(move_only.ok());
    CHECK(**move_only == 7);
    auto moved = std::move(move_only);
    CHECK(moved.ok());
    CHECK(**moved == 7);
}

// 日志检查字段与脱敏，不把日志中存在内容等同安全审计可靠性。
void TestLog() {
    cred::ShutdownLog();
    const auto root = TempRoot("log");
    const auto log = root / "cred.log.jsonl";
    CHECK(cred::InitLog(log));
    CHECK(cred::LogEnabled());
    {
        cred::ScopedLogTimer timer("test.scoped_timer");
        timer.Field("phase", "foundation");
        timer.Result("ok");
    }

    const std::string sentinel = "S3NTINEL-DO-NOT-LOG";
    cred::LogWrite(cred::LogLevel::Error, "test.secret_fields",
                   {{"code", "folder_unavailable"},
                    {"password", sentinel},
                    {"api_token", sentinel},
                    {"note", "line1\r\nline2"},
                    {"event", "spoofed"}});
    std::string invalid_utf8 = "bad";
    invalid_utf8.push_back(static_cast<char>(0xFF));
    cred::LogWrite(cred::LogLevel::Info, "test.invalid_utf8",
                   {{"value", invalid_utf8}});

    // A failed folder load goes through the same logger.
    cred::load_folder(root / "missing-folder");
    cred::ShutdownLog();

    const std::string raw = ReadFile(log);
    CHECK(!raw.empty());
    CHECK(raw.find(sentinel) == std::string::npos);
    CHECK(raw.find("\r") == std::string::npos);

    bool found_folder_failure = false;
    std::size_t line_count = 0;
    std::istringstream lines(raw);
    std::string line;
    while (std::getline(lines, line)) {
        if (line.empty()) continue;
        ++line_count;
        const nlohmann::json row = nlohmann::json::parse(line, nullptr, false);
        CHECK(!row.is_discarded());
        if (row.is_discarded()) continue;
        CHECK(row.contains("ts"));
        CHECK(row.contains("level"));
        CHECK(row.contains("event"));
        if (row["event"] == "folder.load.failed") {
            found_folder_failure = true;
            CHECK(row["fields"]["code"] == "folder_unavailable");
        }
        if (row["event"] == "test.secret_fields") {
            CHECK(row["fields"]["password"] == "[redacted]");
            CHECK(row["fields"]["api_token"] == "[redacted]");
            CHECK(!row["fields"].contains("event"));
            CHECK(row["fields"]["note"].get<std::string>().find('\n') ==
                  std::string::npos);
        }
    }
    CHECK(line_count >= 3);
    CHECK(found_folder_failure);
    CHECK(raw.find("test.scoped_timer") != std::string::npos);
    CHECK(raw.find("\"duration_ms\"") != std::string::npos);

    // Rotation on InitLog: a pre-existing oversized file becomes .1.
    const auto rotated = root / "rotate.jsonl";
    {
        std::ofstream out(rotated, std::ios::binary | std::ios::trunc);
        const std::string chunk(4096, 'x');
        for (int i = 0; i < 300; ++i) out << chunk;
    }
    CHECK(cred::InitLog(rotated));
    cred::ShutdownLog();
    CHECK(std::filesystem::exists(rotated.string() + ".1"));

    // A file where the log's parent directory should be makes init fail
    // silently, and later writes must remain no-ops.
    const auto blocker = root / "blocker";
    WriteFile(blocker, "not a directory");
    CHECK(!cred::InitLog(blocker / "cred.log.jsonl"));
    CHECK(!cred::LogEnabled());
    cred::LogWrite(cred::LogLevel::Error, "no.sink", {{"code", "ignored"}});
    cred::ShutdownLog();

    std::error_code ec;
    std::filesystem::remove_all(root, ec);
}

void TestAppContext() {
    const cred::AppContext context("startup-folder", "native.json");
    CHECK(context.startup_folder == std::filesystem::path("startup-folder"));
    CHECK(context.proxy_config == std::filesystem::path("native.json"));
    CHECK(context.log_path().filename() ==
          std::filesystem::path("cred.log.jsonl"));
    CHECK(!context.audit_dir().empty());
    CHECK(context.log_path() == cred::DefaultLogPath());
}

// 用同一 demo 对比原加载器和门面，再单独制造缺路径/缺契约/坏文件，验证错误没有被包装吞掉。
void TestRepository(const std::filesystem::path& demo) {
    cred::ShutdownLog();
    const cred::FolderLoad direct = cred::load_folder(demo);
    CHECK(direct.ok);
    CHECK(direct.code.empty());
    CHECK(!direct.folder.empty());

    // 公共读取只投影非空字符串，不代替各入口的严格结构校验。
    const nlohmann::json mixed = {{"items", {"one", 3, "", false, "one", "two"}}};
    CHECK(cred::field_strings(mixed, "items") ==
          std::vector<std::string>({"one", "one", "two"}));
    CHECK(cred::field_strings(mixed, "missing").empty());
    CHECK(cred::field_strings(nlohmann::json(3), "items").empty());
    CHECK(cred::field_strings(nlohmann::json{{"items", "one"}}, "items").empty());

    cred::FolderLoad snapshot;
    snapshot.files.emplace_back();
    auto& file = snapshot.files.back();
    file.contract.file = "credentials.jsonl";
    cred::FolderRow row;
    row.obj = {{"id", "credential"}, {"state", "disabled"}};
    row.deleted = true;
    file.current_rows.push_back(row);
    row.deleted = false;
    file.current_rows.push_back(row);
    file.current_rows.push_back(row);
    CHECK(cred::find_folder_file(snapshot, "missing.jsonl") == nullptr);
    CHECK(cred::find_folder_file(snapshot, "credentials.jsonl") == &file);
    CHECK(cred::find_current_row(nullptr, "credential") == nullptr);
    CHECK(cred::find_current_row(&file, "missing") == nullptr);
    // 同一ID出现歧义时拒绝读取；唯一且未删除的记录才可返回。
    CHECK(cred::find_current_row(&file, "credential") == nullptr);
    // 墓碑仍参与唯一性，不能先过滤再误选活跃行。
    file.current_rows.resize(2);
    CHECK(cred::find_current_row(&file, "credential") == nullptr);
    file.current_rows.resize(1);
    CHECK(cred::find_current_row(&file, "credential") == nullptr);
    file.current_rows[0].deleted = false;
    CHECK(cred::find_current_row(&file, "credential") == &file.current_rows[0]);
    file.current_rows[0].obj["id"] = "";
    CHECK(cred::find_current_row(&file, "") == &file.current_rows[0]);
    file.current_rows.push_back(file.current_rows[0]);
    CHECK(cred::find_current_row(&file, "") == nullptr);

    cred::CredFolderRepository repository(demo);
    const auto loaded = repository.Load();
    CHECK(loaded.ok());
    CHECK(loaded->folder == direct.folder);
    CHECK(loaded->files.size() == direct.files.size());
    for (std::size_t i = 0; i < loaded->files.size() &&
                            i < direct.files.size();
         ++i) {
        CHECK((*loaded).files[i].contract.file ==
              direct.files[i].contract.file);
        CHECK((*loaded).files[i].current_rows.size() ==
              direct.files[i].current_rows.size());
    }

    const auto missing =
        cred::CredFolderRepository(demo / "does-not-exist").Load();
    CHECK(!missing.ok());
    CHECK(missing.error().code ==
          cred::folder_error_code::kFolderUnavailable);
    CHECK(missing.error().message == "路径不是文件夹");

    const auto root = TempRoot("repository");
    const auto empty = root / "empty";
    std::error_code ec;
    std::filesystem::create_directories(empty, ec);
    const auto empty_load = cred::CredFolderRepository(empty).Load();
    CHECK(!empty_load.ok());
    CHECK(empty_load.error().code ==
          cred::folder_error_code::kContractMissing);

    const auto invalid = root / "invalid";
    std::filesystem::create_directories(invalid, ec);
    WriteFile(invalid / "folder-contract.jsonl", "not json\n");
    const auto invalid_load = cred::CredFolderRepository(invalid).Load();
    CHECK(!invalid_load.ok());
    CHECK(invalid_load.error().code ==
          cred::folder_error_code::kContractInvalid);

    const auto copy = root / "demo-copy";
    std::filesystem::copy(demo, copy,
                          std::filesystem::copy_options::recursive, ec);
    CHECK(!ec);
    std::filesystem::remove(copy / "L0_1-Credentials.jsonl", ec);
    const auto file_load = cred::CredFolderRepository(copy).Load();
    CHECK(!file_load.ok());
    CHECK(file_load.error().code == cred::folder_error_code::kFileInvalid);

    std::filesystem::remove_all(root, ec);
}

// 匹配真值表固定当前语义，覆盖字面路径与编号通配的不同边界。
void TestFieldRestrictions() {
    struct MatchCase { const char* pattern; const char* field; bool direct; bool child; };
    const MatchCase cases[] = {
        {"", "", true, true}, {"", "/x", false, false}, {"", "//x", false, true},
        {"secret", "secret", true, true}, {"secret", "/secret/token", false, true},
        {"secret", "/secrets/token", false, false}, {"secret", "secret/token", false, false},
        {"secret", "/secret", false, false}, {"secret", "/secret/", false, true},
        {"secret-*", "secret-*", true, true}, {"secret-*", "secret-1", true, true},
        {"secret-*", "secret-12", true, true}, {"secret-*", "secret-0", false, false},
        {"secret-*", "secret-01", false, false}, {"secret-*", "secret-", false, false},
        {"secret-*", "secret-abc", false, false}, {"secret-*", "secret-1x", false, false},
        {"secret-*", "/secret-1/x", false, false}, {"secret-*", "/secret-*/x", false, true},
        {"a~1b", "/a~1b/x", false, true}, {"a~1b", "/a/b/x", false, false},
        {"a~0b", "/a~0b/x", false, true}, {"a~0b", "/a~b/x", false, false},
        {"a/b", "a/b", true, true}, {"a/b", "/a/b/x", false, true},
        {"a/b", "/a~1b/x", false, false}, {"/a", "//a/x", false, true}
    };
    for (const auto& item : cases) {
        CHECK(cred::field_matches(item.pattern, item.field) == item.direct);
        CHECK(cred::field_or_child_matches(item.pattern, item.field) == item.child);
    }

    cred::FileContract contract;
    contract.secret_fields = {"secret", "secret-*"};
    contract.hidden_fields = {"private"};
    contract.readonly_fields = {"fixed"};
    CHECK(cred::is_secret_field(contract, "/secret/token"));
    CHECK(!cred::is_secret_field(contract, "/secret-1/token"));
    CHECK(!cred::is_secret_field(contract, "/private/name"));
    CHECK(cred::is_readonly_field(contract, "/fixed/value"));
    CHECK(!cred::is_readonly_field(contract, "/secret/token"));
    contract.ui = {{"url_host_fields", {{"host", "url"}}},
                   {"summary_fields", {{"summary", nlohmann::json::array({"name"})}}},
                   {"value_fields", {{"value", {{"field_from", "selector"}}}}},
                   {"references", {{"alias", {{"field", "target"}}},
                                   {"inverse", {{"direction", "inverse"}}},
                                   {"projection", {{"project", "name"}}},
                                   {"through", {{"through", "target"}}},
                                   {"direct", {{"identity", "sample"}}}}}};
    for (const auto field : {"host", "summary", "value", "alias", "inverse", "projection", "through"})
        CHECK(cred::is_readonly_field(contract, field));
    CHECK(!cred::is_readonly_field(contract, "direct"));

    // 通过真实消费者检查隐藏与链接，不将隐藏、秘密、只读混成一个权限集合。
    cred::FolderFile file;
    file.contract = contract;
    file.field_order = {"/private/name", "public"};
    const auto fields = cred::derive_edit_fields(file, nullptr);
    CHECK(std::find(fields.begin(), fields.end(), "/private/name") == fields.end());
    CHECK(std::find(fields.begin(), fields.end(), "public") != fields.end());
    contract.ui["link_fields"] = {"/private/url", "/secret/url", "/fixed/url", "public"};
    CHECK(!cred::field_is_web_link(contract, "/private/url"));
    CHECK(!cred::field_is_web_link(contract, "/secret/url"));
    CHECK(cred::field_is_web_link(contract, "/fixed/url"));
    CHECK(cred::field_is_web_link(contract, "public"));
}

// 在合法前缀之后制造真实流badbit，避免只验证正常EOF的测试漏掉不完整扫描。
class FaultBuffer : public std::streambuf {
public:
    explicit FaultBuffer(std::string bytes) : bytes_(std::move(bytes)) {}
protected:
    int_type underflow() override {
        if (offset_ == bytes_.size()) throw std::runtime_error("synthetic read failure");
        current_ = bytes_[offset_++];
        setg(&current_, &current_, &current_ + 1);
        return traits_type::to_int_type(current_);
    }
private:
    std::string bytes_;
    size_t offset_ = 0;
    char current_ = 0;
};

void TestBoundedReadAndScan() {
    using cred::ByteReadStatus;
    using cred::ByteReadPhase;
    const auto root=TempRoot("byte-read");
    const auto file=root/"bytes.bin";
    const std::string bytes("\xEF\xBB\xBF" "a\r\n\0b",9);
    WriteFile(file,bytes);
    auto result=cred::read_file_bytes(file,bytes.size());
    CHECK(result.status==ByteReadStatus::ok&&result.phase==ByteReadPhase::complete&&result.bytes==bytes);
    CHECK(cred::read_file_bytes(file,std::numeric_limits<size_t>::max()).bytes==bytes);
    result=cred::read_file_bytes(file,bytes.size()-1);
    CHECK(result.status==ByteReadStatus::too_large&&result.phase==ByteReadPhase::size&&result.bytes.empty());
    result=cred::read_file_bytes(root/"missing",0);
    CHECK(result.status==ByteReadStatus::missing&&result.bytes.empty());
    result=cred::read_file_bytes(root,100);
    CHECK(result.status==ByteReadStatus::not_regular&&result.phase==ByteReadPhase::size);
    WriteFile(file,"");CHECK(cred::read_file_bytes(file,0).status==ByteReadStatus::ok);
    WriteFile(file,"x");CHECK(cred::read_file_bytes(file,0).status==ByteReadStatus::too_large);
    const auto locked=CreateFileW(file.c_str(),GENERIC_READ,0,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
    CHECK(locked!=INVALID_HANDLE_VALUE);
    result=cred::read_file_bytes(file,100);
    CHECK(result.status==ByteReadStatus::open_failed&&result.phase==ByteReadPhase::open&&result.bytes.empty());
    if(locked!=INVALID_HANDLE_VALUE)CloseHandle(locked);
    std::istringstream growth("12345");result=cred::detail::read_stream_bytes(growth,4);
    CHECK(result.status==ByteReadStatus::too_large&&result.phase==ByteReadPhase::read&&result.bytes.empty());
    FaultBuffer broken_bytes("prefix");std::istream broken(&broken_bytes);
    result=cred::detail::read_stream_bytes(broken,100);
    CHECK(result.status==ByteReadStatus::read_failed&&result.bytes.empty());
    const std::string contract=R"({"v":1,"kind":"folder-contract","file":"records.jsonl","label":"Fixture","identity":"sample","key_fields":["id"]})" "\n";
    std::vector<cred::FileContract> contracts;std::string error,code;
    std::istringstream complete(contract);
    CHECK(cred::detail::read_folder_contracts(complete,contracts,error,code)&&contracts.size()==1);
    contracts.clear();FaultBuffer broken_contract(contract);std::istream partial_contract(&broken_contract);
    CHECK(!cred::detail::read_folder_contracts(partial_contract,contracts,error,code)&&contracts.empty());
    CHECK(code==cred::folder_error_code::kContractInvalid&&error=="读取 folder-contract.jsonl 失败");
    cred::FileContract layout;layout.file="records.jsonl";layout.key_fields={"id"};
    const std::string row="{\"id\":\"item\",\"rev\":7}\n";int revision=0;bool found=false;
    std::istringstream complete_row(row);
    CHECK(cred::detail::scan_max_revision(complete_row,layout,"[\"item\"]",revision,found,error)&&found&&revision==7);
    FaultBuffer broken_row(row);std::istream partial_row(&broken_row);
    CHECK(!cred::detail::scan_max_revision(partial_row,layout,"[\"item\"]",revision,found,error)&&!found&&revision==0);
    CHECK(error=="读取文件失败: records.jsonl");
    WriteFile(file,"1234");WriteFile(root/"bytes.bin.1","old");
    cred::rotate_file_backup(file,4);CHECK(ReadFile(file)=="1234"&&ReadFile(root/"bytes.bin.1")=="old");
    cred::rotate_file_backup(file,3);CHECK(!std::filesystem::exists(file)&&ReadFile(root/"bytes.bin.1")=="1234");
    std::error_code ec;std::filesystem::remove_all(root,ec);
}

void TestOwnedProcessTools() {
    std::string value="synthetic";
    {cred::ScopedSecretWipe wipe(value);value.append("-resized");}
    CHECK(value.size()==17&&value.find_first_not_of('\0')==std::string::npos);
    const auto command=cred::capture_command("echo synthetic-output & exit /b 7");
    CHECK(command.status==cred::CaptureStatus::completed&&command.exit_code==7&&command.output.find("synthetic-output")!=std::string::npos);
    std::string output;int code=0;
    CHECK(cred::run_command_capture("exit /b 3",output,code)&&code==3);
    // 无程序或含 NUL 的参数必须拒绝，不能截断为另一条有效命令。
    CHECK(cred::capture_process({}).status==cred::CaptureStatus::start_failed);
    CHECK(cred::capture_process({"git",std::string("bad\0tail",8)}).status==cred::CaptureStatus::start_failed);
    const wchar_t* name=L"CRED_REUSE_CHILD_SYNTHETIC";
    const auto parent_size=GetEnvironmentVariableW(name,nullptr,0);
    cred::ChildEnvironment environment,other;
    environment.Set(name,L"isolated");other.Set(name,L"other");
    CHECK(GetEnvironmentVariableW(name,nullptr,0)==parent_size);
    environment.Set(L"cred_reuse_child_synthetic",L"isolated");
    std::wstring launch=L"cmd.exe /c if \"%CRED_REUSE_CHILD_SYNTHETIC%\"==\"isolated\" (exit /b 0) else (exit /b 1)";
    STARTUPINFOW startup{};startup.cb=sizeof(startup);wil::unique_process_information process;
    CHECK(CreateProcessW(nullptr,launch.data(),nullptr,nullptr,FALSE,CREATE_NO_WINDOW|CREATE_UNICODE_ENVIRONMENT,const_cast<wchar_t*>(environment.data()),nullptr,&startup,&process));
    CHECK(WaitForSingleObject(process.hProcess,5000)==WAIT_OBJECT_0);DWORD result=99;
    CHECK(GetExitCodeProcess(process.hProcess,&result)&&result==0);
    environment.Set(name,L"");environment.Erase(name);
    bool invalid=false;try{environment.Set(L"bad=name",L"x");}catch(const std::invalid_argument&){invalid=true;}CHECK(invalid);
    wil::unique_hfile absent(INVALID_HANDLE_VALUE);CHECK(!absent);
}

void TestPublicLabels() {
    cred::FolderLoad load;cred::FolderFile file;cred::FolderRow row;
    file.contract.identity="sample";file.contract.file="records.jsonl";
    row.obj={{"id","stable-id"},{"name","Private label"}};file.current_rows.push_back(row);load.files.push_back(file);
    CHECK(cred::folder_reference_label(load,"sample","stable-id")=="Private label (stable-id)");
    load.files[0].contract.secret_fields={"name"};
    CHECK(cred::folder_reference_label(load,"sample","stable-id")=="stable-id");
    load.files[0].contract.secret_fields.clear();load.files[0].contract.hidden_fields={"name"};
    CHECK(cred::folder_reference_label(load,"sample","stable-id")=="stable-id");
    CHECK(!cred::is_public_label_field(load.files[0].contract,"/name/nested"));
    CHECK(cred::is_public_label_field(load.files[0].contract,"other"));
}

}  // namespace

int main(int argc, char** argv) {
    if (argc < 2) {
        std::cerr << "usage: cred_foundation_tests <demo-folder>\n";
        return 2;
    }
    const std::filesystem::path demo = std::filesystem::u8path(argv[1]);

    TestResult();
    TestLog();
    TestAppContext();
    TestFieldRestrictions();
    TestBoundedReadAndScan();
    TestOwnedProcessTools();
    TestPublicLabels();
    TestRepository(demo);

    if (g_failures != 0) {
        std::cerr << g_failures << " check(s) failed\n";
        return 1;
    }
    std::cout << "cred_foundation_tests: PASS\n";
    return 0;
}
