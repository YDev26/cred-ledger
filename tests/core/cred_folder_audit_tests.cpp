// 本地审计投影的合成检查：路径重定向到临时目录，字段白名单和模型格式都有反例。
// 测试只证明本地追加/路径优先级，不证明远端送达、并发轮转或掉电持久性。
// 独立测试：CRED_KEYS_DIR 指向临时目录，不写真实审计。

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

#include "pipeline/L2-Common/L2_1-FolderAudit.h"
#include "pipeline/L2-Common/L2_2-Platform.h"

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

std::vector<nlohmann::json> read_events(const std::filesystem::path& path) {
    std::vector<nlohmann::json> events;
    std::ifstream in(path, std::ios::binary);
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        nlohmann::json j = nlohmann::json::parse(line, nullptr, false);
        if (!j.is_discarded() && j.is_object()) events.push_back(j);
    }
    return events;
}

// 读取生成的审计 JSON 而非只信返回值；确认设备/动作、时间及换行裁剪。
void test_audit() {
    const std::filesystem::path keys = g_root / "keys";
    const std::filesystem::path audit = g_root / "audit";
    std::filesystem::create_directories(keys);
    std::filesystem::create_directories(audit);
    const std::wstring old_keys = get_env(L"CRED_KEYS_DIR");
    const std::wstring old_audit = get_env(L"CRED_AUDIT_DIR");
    SetEnvironmentVariableW(L"CRED_KEYS_DIR", keys.wstring().c_str());
    SetEnvironmentVariableW(L"CRED_AUDIT_DIR", audit.wstring().c_str());

    CHECK(cred::cred_keys_dir() == keys);
    CHECK(cred::folder_audit_path() == audit / "audit.jsonl");

    cred::FolderAuditEvent first;
    first.credential_id = "cred-1";
    first.action = "extract";
    first.caller = "git-helper";
    first.result = "ok";
    first.note = "helper-ok";
    std::string error;
    CHECK(cred::append_folder_audit("taishi", first, error));
    CHECK(error.empty());

    cred::FolderAuditEvent second;
    second.credential_id = "cred-2";
    second.action = "gui_reveal";
    second.caller = "gui-copy";
    second.result = "ok";
    second.note = std::string("line1\nline2") + std::string(300, 'x');
    error.clear();
    CHECK(cred::append_folder_audit("", second, error));
    CHECK(error.empty());

    const std::vector<nlohmann::json> events =
        read_events(audit / "audit.jsonl");
    CHECK(events.size() == 2);
    if (events.size() == 2) {
        CHECK(events[0]["device"] == "taishi");
        CHECK(events[0]["credential_id"] == "cred-1");
        CHECK(events[0]["action"] == "extract");
        CHECK(events[0]["caller"] == "git-helper");
        CHECK(events[0]["result"] == "ok");
        CHECK(events[0]["ts"].is_string());

        CHECK(events[1]["device"].is_string());
        CHECK(!events[1]["device"].get<std::string>().empty());
        CHECK(events[1]["credential_id"] == "cred-2");
        CHECK(events[1]["action"] == "gui_reveal");
        CHECK(events[1]["caller"] == "gui-copy");
        CHECK(events[1]["result"] == "ok");
        const std::string note = events[1]["note"].get<std::string>();
        CHECK(note.find('\n') == std::string::npos);
        CHECK(note.size() <= 200);
    }

    if (!old_keys.empty()) {
        SetEnvironmentVariableW(L"CRED_KEYS_DIR", old_keys.c_str());
    } else {
        SetEnvironmentVariableW(L"CRED_KEYS_DIR", nullptr);
    }
    if (!old_audit.empty()) {
        SetEnvironmentVariableW(L"CRED_AUDIT_DIR", old_audit.c_str());
    } else {
        SetEnvironmentVariableW(L"CRED_AUDIT_DIR", nullptr);
    }
}

// 坏模型 ID 不应进入审计，防止查询串或任意长文本污染元数据。
void test_model_audit_bounds() {
    const auto path=g_root/"model-audit.jsonl";std::string error;
    for(const auto& model:std::vector<std::string>{"demo-model",std::string(161,'x'),"bad\nmodel","bad?key=value","bad&model","*"}) {
        cred::FolderAuditEvent event;event.action="native_http";event.result="denied";event.model=model;
        CHECK(cred::append_folder_audit_to(path,"demo-device",event,error));
    }
    const auto events=read_events(path);CHECK(events.size()==6);
    if(events.size()==6) {
        CHECK(events[0]["model"]=="demo-model");
        for(size_t i=1;i<events.size();++i)CHECK(!events[i].contains("model"));
    }
}

// 逐级覆盖环境/配置路径并核对实际位置；后续清理只针对本测试路径。
void test_audit_dir_precedence() {
    const std::filesystem::path keys = g_root / "precedence-keys";
    const std::filesystem::path profile = g_root / "precedence-profile";
    const std::filesystem::path configured = g_root / "configured-audit";
    std::filesystem::create_directories(keys);
    std::filesystem::create_directories(
        profile / ".config" / "cred");
    const std::wstring old_keys = get_env(L"CRED_KEYS_DIR");
    const std::wstring old_audit = get_env(L"CRED_AUDIT_DIR");
    const std::wstring old_profile = get_env(L"USERPROFILE");
    SetEnvironmentVariableW(L"CRED_KEYS_DIR", keys.wstring().c_str());
    SetEnvironmentVariableW(L"CRED_AUDIT_DIR", nullptr);
    SetEnvironmentVariableW(L"USERPROFILE", profile.wstring().c_str());

    CHECK(cred::cred_audit_dir() == keys);

    {
        std::ofstream out(profile / ".config" / "cred" / "audit-dir",
                          std::ios::binary | std::ios::trunc);
        out << configured.u8string();
    }
    CHECK(cred::cred_audit_dir() == configured);

    const std::filesystem::path env_override = g_root / "env-audit";
    SetEnvironmentVariableW(L"CRED_AUDIT_DIR",
                            env_override.wstring().c_str());
    CHECK(cred::cred_audit_dir() == env_override);

    if (!old_keys.empty()) {
        SetEnvironmentVariableW(L"CRED_KEYS_DIR", old_keys.c_str());
    } else {
        SetEnvironmentVariableW(L"CRED_KEYS_DIR", nullptr);
    }
    if (!old_audit.empty()) {
        SetEnvironmentVariableW(L"CRED_AUDIT_DIR", old_audit.c_str());
    } else {
        SetEnvironmentVariableW(L"CRED_AUDIT_DIR", nullptr);
    }
    if (!old_profile.empty()) {
        SetEnvironmentVariableW(L"USERPROFILE", old_profile.c_str());
    } else {
        SetEnvironmentVariableW(L"USERPROFILE", nullptr);
    }
}

}  // namespace

int main() {
    g_root = std::filesystem::temp_directory_path() /
             ("cred_folder_audit_tests_" +
              std::to_string(GetCurrentProcessId()));
    std::error_code ec;
    std::filesystem::remove_all(g_root, ec);
    std::filesystem::create_directories(g_root, ec);

    test_audit();
    test_model_audit_bounds();
    test_audit_dir_precedence();

    std::filesystem::remove_all(g_root, ec);
    if (g_failures == 0) {
        std::cout << "cred_folder_audit_tests: all passed\n";
        return 0;
    }
    std::cerr << "cred_folder_audit_tests: " << g_failures << " failure(s)\n";
    return 1;
}
