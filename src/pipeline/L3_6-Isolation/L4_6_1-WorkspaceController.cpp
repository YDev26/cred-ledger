// 管理侧异步调用固定脚本操作；进程句柄仅用于收集结果，析构与超时都不终止外部工作。
#include "pipeline/L3_6-Isolation/L4_6_1-WorkspaceController.h"
#include "pipeline/L2-Common/L2_2-Platform.h"
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include <fstream>
#include <shellapi.h>

namespace cred::ui {
namespace {

nlohmann::json Failure(const char* code) {
    return {{"ok",false},{"state","unknown"},{"window_state","unknown"},{"account_state","unknown"},
        {"can_start",false},{"can_close",false},{"can_account_start",false},{"can_account_stop",false},{"code",code}};
}
void DisableUnverified(nlohmann::json& value) {
    // 外部操作失败后保留诊断/回执，但不能沿用先前 ON 状态或能力让用户操作未经核验的对象。
    value["ok"]=false;value["state"]="unknown";value["window_state"]="unknown";value["account_state"]="unknown";
    for(const auto* key:{"can_start","can_close","can_account_start","can_account_stop"})value[key]=false;
}
}
bool WorkspaceCanStart(const nlohmann::json& value) {
    const auto state = cred::json_string(value,"state");
    return cred::json_true(value,"ok") && cred::json_true(value,"can_start") && (state == "stopped" || state == "needs_preparation");
}
bool WorkspaceCanClose(const nlohmann::json& value) {
    if (!cred::json_true(value,"ok") || !cred::json_true(value,"can_close")) return false;
    const auto state = cred::json_string(value,"state");
    return state == "running" || state == "closing" || state == "still_running";
}
WorkspaceController::~WorkspaceController() {
    // 关闭管理窗口只解除观察，不终止配置脚本或编辑器；未完成结果文件保留供诊断。
    if (process_) process_.reset();
    else if (!output_.empty()) DeleteFileW(output_.c_str());
}
bool WorkspaceController::Begin(const std::filesystem::path& file, const std::string& operation) {
    if (Busy()) return false;
    if (operation != "Plan" && operation != "Apply" && operation != "Start" && operation != "Status" && operation != "Close" &&
        operation != "AccountStart" && operation != "AccountStop" && operation != "WindowStart" && operation != "WindowClose" && operation != "Focus") return false;
    operation_ = operation;
    if (test_adapter) {
        try { result = test_adapter(file,operation); }
        catch (...) { result = Failure("adapter_failed"); }
        return true;
    }
    if (!file.is_absolute()) { result = Failure("absolute_path_required"); return false; }
    const bool configure = operation == "Plan" || operation == "Apply";
    const auto script = cred::runtime_resource(configure
        ? "pipeline/L3_6-Isolation/L4_6_2-IsolationApply.ps1"
        : "pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1");
    if (script.empty()) { result = Failure("adapter_missing"); return false; }
    wchar_t temporary[MAX_PATH]{},output[MAX_PATH]{},system[MAX_PATH]{};
    if (!GetTempPathW(MAX_PATH,temporary) || !GetTempFileNameW(temporary,L"clw",0,output)) {
        result = Failure("result_file_failed"); return false;
    }
    output_ = output;
    GetSystemDirectoryW(system,MAX_PATH);
    const auto shell = std::filesystem::path(system)/"WindowsPowerShell/v1.0/powershell.exe";
    const auto op = std::wstring(operation.begin(),operation.end());
    auto arguments = L"-NoProfile -ExecutionPolicy Bypass -File " + cred::quote_process_argument(script.wstring()) + L" -Operation " + op +
        (configure ? L" -Config " : L" -Manifest ") + cred::quote_process_argument(file.wstring()) + L" -ResultPath " + cred::quote_process_argument(output_.wstring());
    if (configure) arguments += L" -CredPath " + cred::quote_process_argument((cred::executable_directory()/"cred.exe").wstring());
    if (operation == "Plan") arguments += L" -NonInteractive";
    if (operation == "Apply") arguments += L" -GuiConfirmed";
    if (operation == "Apply") {
        SHELLEXECUTEINFOW request{sizeof(request)};
        request.fMask = SEE_MASK_NOCLOSEPROCESS;
        request.lpVerb = L"runas";
        request.lpFile = shell.c_str();
        request.lpParameters = arguments.c_str();
        // GUI 路径只显示 UAC 与原生确认框，不要求新用户操作 PowerShell 窗口。
        request.nShow = SW_HIDE;
        if (ShellExecuteExW(&request)) process_.reset(request.hProcess);
    } else {
        auto command = cred::quote_process_argument(shell.wstring()) + L" " + arguments;
        STARTUPINFOW startup{sizeof(startup)};
        PROCESS_INFORMATION process{};
        if (CreateProcessW(shell.c_str(),command.data(),nullptr,nullptr,FALSE,CREATE_NO_WINDOW,nullptr,script.parent_path().c_str(),&startup,&process)) {
            CloseHandle(process.hThread);
            process_.reset(process.hProcess);
        }
    }
    if (!process_) {
        result = Failure(GetLastError() == ERROR_CANCELLED ? "operation_cancelled" : "operation_start_failed");
        DeleteFileW(output_.c_str()); output_.clear(); return false;
    }
    started_ = GetTickCount64();
    result = {{"ok",false},{"state","busy"},{"code","operation_pending"}};
    return true;
}
bool WorkspaceController::Poll() {
    if (!process_) return false;
    const bool done = WaitForSingleObject(process_.get(),0) == WAIT_OBJECT_0;
    // Apply 可停在人工确认／保存提示，不能超时杀进程或把窗口关闭当作完成。
    if (!done && (operation_ == "Apply" || GetTickCount64()-started_ < 45000)) return false;
    DWORD exit_code = ERROR_PROCESS_ABORTED;
    if (done && !GetExitCodeProcess(process_.get(),&exit_code)) exit_code = ERROR_PROCESS_ABORTED;
    process_.reset();
    result = Failure(done ? "result_invalid" : "operation_timeout");
    if (done) {
        std::error_code error;
        const auto size = std::filesystem::file_size(output_,error);
        if (!error && size <= 1024*1024) {
            std::ifstream input(output_,std::ios::binary);
            auto value = nlohmann::json::parse(input,nullptr,false);
            if (value.is_object() && value.contains("code") && value["code"].is_string()) {
                const bool configure = operation_ == "Plan" || operation_ == "Apply";
                bool envelope = configure || (value.contains("protocol") && (value["protocol"] == 1 || value["protocol"] == 2) &&
                    value.contains("ok") && value["ok"].is_boolean() && !cred::json_string(value,"state").empty() &&
                    value.contains("can_start") && value["can_start"].is_boolean() &&
                    value.contains("can_close") && value["can_close"].is_boolean());
                if(!configure&&envelope&&value["protocol"]==2) {
                    for(const auto* key:{"window_state","account_state"})envelope=envelope&&value.contains(key)&&value[key].is_string()&&!value[key].get<std::string>().empty();
                    for(const auto* key:{"can_account_start","can_account_stop"})envelope=envelope&&value.contains(key)&&value[key].is_boolean();
                }
                if (envelope) {
                    result = std::move(value);
                    // 文件来自子进程，不以成功样式的 JSON 覆盖真实失败；保留阶段和回执便于恢复。
                    if (exit_code != 0) {
                        if (result["code"] == "planned" || result["code"] == "applied") result["code"] = "operation_failed";
                        DisableUnverified(result);
                    } else if (configure && ((operation_ == "Plan" && result["code"] == "applied") ||
                        (operation_ == "Apply" && result["code"] == "planned"))) result = Failure("result_invalid");
                    else if(!configure&&!cred::json_true(result,"ok"))DisableUnverified(result);
                }
            }
        }
        result["exit_code"] = exit_code;
        DeleteFileW(output_.c_str()); output_.clear();
    }
    return true;
}
}
