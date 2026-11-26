// 将 GUI 操作转换成隐藏 PowerShell 任务，并以临时 JSON 文件收回运行事实。
// Begin 不等待脚本结束，Poll 由 UI 计时器调用；固定超时避免界面无限等待控制适配。
// 结果只含状态，不携带秘密；析构清理的是未完成控制脚本，真实代理所有权由脚本记录验证。
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L3_3-Proxy/L4_3_3-GatewayController.h"
#include <fstream>
#include "pipeline/L2-Common/L2_2-Platform.h"
namespace cred::ui {
namespace {
// 按 Windows argv 的反斜杠/双引号规则引用路径，不能用简单包引号代替尾部转义。

std::filesystem::path Adapter(){
    return cred::runtime_resource("pipeline/L3_3-Proxy/L4_3_3-GatewayProcess.ps1");
}
}
// 不接受未知 code 为可操作状态；字段类型异常统一丢弃该结果。
GatewaySnapshot ParseGatewaySnapshot(const nlohmann::json& value){
    GatewaySnapshot out;out.code="status_invalid";
    if(!value.is_object())return out;
    try{
        const auto code=value.at("code").get<std::string>();
        for(const char* known:{"running","stopped","port_conflict","task_missing_or_mismatch","start_failed","node_missing","stop_incomplete","stop_failed","config_invalid","startup_configured","startup_failed"})
            if(code==known)out.code=code;
        out.running=value.value("running",false);out.managed=value.value("managed",false);
        out.automatic=value.value("automatic",false);out.last_result=value.value("last_result",0LL);
    }catch(...){out={};out.code="status_invalid";}return out;
}
std::wstring ExplainGateway(const std::string& code){
    if(code=="running")return cred::ui::locale::Get(L"ui.running");if(code=="stopped")return cred::ui::locale::Get(L"ui.stopped");
    if(code=="port_conflict")return cred::ui::locale::Get(L"ui.port_conflict_the_listener_does_not_match_this_configuration");
    if(code=="task_missing_or_mismatch")return cred::ui::locale::Get(L"ui.task_missing_or_mismatched_player_must_install_the_matching_task");
    if(code=="node_missing")return cred::ui::locale::Get(L"ui.the_task_s_node_executable_does_not_exist");
    if(code=="start_failed")return cred::ui::locale::Get(L"ui.start_failed_check_node_config_and_task_logs");
    if(code=="stop_incomplete")return cred::ui::locale::Get(L"ui.stop_requested_but_the_port_is_still_listening");
    if(code=="stop_failed")return cred::ui::locale::Get(L"ui.stop_failed_check_task_permissions");
    if(code=="busy")return cred::ui::locale::Get(L"ui.checking_task_and_port");
    if(code=="timeout")return cred::ui::locale::Get(L"ui.task_inspection_timed_out");
    if(code=="config_required")return cred::ui::locale::Get(L"ui.choose_a_credential_proxy_config_first");
    if(code=="config_invalid")return locale::Text(L"ui.proxy_configuration_incomplete");
    if(code=="startup_configured")return locale::Text(L"ui.proxy_startup_configured");
    if(code=="startup_failed")return locale::Text(L"ui.proxy_startup_failed");
    return cred::ui::locale::Get(L"ui.status_unknown_or_inspection_failed_refresh");
}
// 防止遗留控制脚本及结果文件；这不是向 Node 发停止命令。
GatewayController::~GatewayController(){
    if(process_){TerminateProcess(process_.get(),2);process_.reset();}
    if(!result_.empty())DeleteFileW(result_.c_str());
}
// 只接受固定操作词，不让外部输入拼成任意 PowerShell 命令。
bool GatewayController::Begin(const std::filesystem::path& config,const std::string& operation){
    if(Busy())return false;
    if(config.empty()){snapshot.code="config_required";return false;}
    if(operation!="Status"&&operation!="Start"&&operation!="Stop"&&operation!="Startup")return false;
    if(operation=="Start"&&!snapshot.CanStart())return false;
    if(operation=="Stop"&&!snapshot.CanStop())return false;
    if(test_adapter){snapshot=test_adapter(config,operation);return true;}
    auto adapter=Adapter();if(adapter.empty()){snapshot.code="adapter_missing";return false;}
    wchar_t temp[MAX_PATH]{},result[MAX_PATH]{},system[MAX_PATH]{};
    if(!GetTempPathW(MAX_PATH,temp)||!GetTempFileNameW(temp,L"clg",0,result)){snapshot.code="status_invalid";return false;}
    result_=result;GetSystemDirectoryW(system,MAX_PATH);
    const auto exe=std::filesystem::path(system)/"WindowsPowerShell"/"v1.0"/"powershell.exe";
    std::wstring op(operation.begin(),operation.end());
    auto command=cred::quote_process_argument(exe.wstring())+L" -NoProfile -ExecutionPolicy Bypass -WindowStyle Hidden -File "+cred::quote_process_argument(adapter.wstring())+
        L" -Operation "+op+L" -Config "+cred::quote_process_argument(config.wstring())+L" -Result "+cred::quote_process_argument(result_.wstring());
    if(operation=="Start")command+=L" -CredPath "+cred::quote_process_argument((cred::executable_directory()/"cred.exe").wstring());
    if(operation=="Startup"){wchar_t host[32768]{};GetModuleFileNameW(nullptr,host,32768);command+=L" -HostPath "+cred::quote_process_argument(host);}
    STARTUPINFOW startup{sizeof(startup)};PROCESS_INFORMATION process{};
    if(!CreateProcessW(exe.c_str(),command.data(),nullptr,nullptr,FALSE,CREATE_NO_WINDOW,nullptr,adapter.parent_path().c_str(),&startup,&process)){
        DeleteFileW(result_.c_str());result_.clear();snapshot.code="start_failed";return false;
    }
// 线程句柄不再需要立即关闭；进程句柄留给 Poll 查询并回收。
    CloseHandle(process.hThread);process_.reset(process.hProcess);started_=GetTickCount64();snapshot.code="busy";return true;
}
// WaitForSingleObject(...,0) 不阻塞 UI；只有完成后才解析结果文件。
bool GatewayController::Poll(){
    if(!process_)return false;
    const bool done=WaitForSingleObject(process_.get(),0)==WAIT_OBJECT_0;
    if(!done&&GetTickCount64()-started_<20000)return false;
    if(!done)TerminateProcess(process_.get(),2);process_.reset();
    snapshot={};snapshot.code=done?"status_invalid":"timeout";
    if(done){std::ifstream in(result_);auto value=nlohmann::json::parse(in,nullptr,false);snapshot=ParseGatewaySnapshot(value);}
    DeleteFileW(result_.c_str());result_.clear();return true;
}
}
