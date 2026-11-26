// 受管账号宿主：凭据登录由管理侧完成，本进程持有真实 Windows 登录令牌，子进程继承同一登录 SID。
// 这里的登录会话不是独立 WTS 桌面；绝不注销共享的桌面 SessionId。最后一个令牌释放才结束 LSA 会话。
// 命名管道仅接受原管理者 SID；每次窗口操作再次核验 PID 的账号、登录 SID、创建时间。
#define SECURITY_WIN32
#include <windows.h>
#include <wil/resource.h>
#include "../L2-Common/L2_2-ChildEnvironment.h"
#include <sddl.h>
#include <tlhelp32.h>
#include <security.h>
#include <ntsecapi.h>
#include <shellapi.h>
#include <wtsapi32.h>
#include <aclapi.h>
#include <nlohmann/json.hpp>
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>
#include <cwctype>
#include <iterator>
using Json = nlohmann::json;
namespace fs = std::filesystem;
namespace {
void Require(bool ok, const char* code) { if (!ok) throw std::runtime_error(code); }
const char* ErrorCode(const std::exception& error) {
    const char* message=error.what();
    for(const char* p=message;*p;++p) if((*p<'a'||*p>'z')&&*p!='_') return "native_runtime_unavailable";
    return message;
}
std::wstring Wide(const std::string& value) {
    int count = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, value.data(), (int)value.size(), nullptr, 0);
    Require(count || value.empty(), "invalid_utf8");
    std::wstring result(count, 0);
    MultiByteToWideChar(CP_UTF8, 0, value.data(), (int)value.size(), result.data(), count);
    return result;
}
std::string Utf8(const std::wstring& value) {
    int count = WideCharToMultiByte(CP_UTF8, 0, value.data(), (int)value.size(), nullptr, 0, nullptr, nullptr);
    std::string result(count, 0);
    WideCharToMultiByte(CP_UTF8, 0, value.data(), (int)value.size(), result.data(), count, nullptr, nullptr);
    return result;
}
std::string Sid(PSID sid) {
    LPWSTR value = nullptr;
    Require(ConvertSidToStringSidW(sid, &value) != FALSE, "sid_unavailable");
    std::string result = Utf8(value); LocalFree(value); return result;
}
std::vector<BYTE> TokenInfo(HANDLE token, TOKEN_INFORMATION_CLASS type) {
    DWORD length = 0; GetTokenInformation(token, type, nullptr, 0, &length);
    std::vector<BYTE> bytes(length);
    Require(length && GetTokenInformation(token, type, bytes.data(), length, &length), "token_unavailable");
    return bytes;
}
struct Identity { std::string user, logon; LUID luid{}; };
Identity TokenIdentity(HANDLE token) {
    Identity result;
    auto user = TokenInfo(token, TokenUser); result.user = Sid(reinterpret_cast<TOKEN_USER*>(user.data())->User.Sid);
    auto groups = TokenInfo(token, TokenGroups); auto group = reinterpret_cast<TOKEN_GROUPS*>(groups.data());
    for (DWORD i = 0; i < group->GroupCount; ++i)
        if ((group->Groups[i].Attributes & SE_GROUP_LOGON_ID) == SE_GROUP_LOGON_ID) result.logon = Sid(group->Groups[i].Sid);
    auto stats = TokenInfo(token, TokenStatistics); result.luid = reinterpret_cast<TOKEN_STATISTICS*>(stats.data())->AuthenticationId;
    Require(!result.logon.empty(), "logon_identity_missing"); return result;
}
Identity ProcessIdentity(HANDLE process) {
    wil::unique_handle token; Require(OpenProcessToken(process, TOKEN_QUERY, token.put()), "token_unavailable"); return TokenIdentity(token.get());
}
bool SameLogon(const Identity& a, const Identity& b) {
    return a.user == b.user && a.logon == b.logon && a.luid.LowPart == b.luid.LowPart && a.luid.HighPart == b.luid.HighPart;
}
fs::path Path(const std::string& text) {
    fs::path path(Wide(text)); Require(path.is_absolute(), "absolute_path_required");
    path = path.lexically_normal();
    for (fs::path part = path; !part.empty(); part = part.parent_path()) {
        DWORD attrs = GetFileAttributesW(part.c_str());
        Require(attrs == INVALID_FILE_ATTRIBUTES || !(attrs & FILE_ATTRIBUTE_REPARSE_POINT), "reparse_point_unsupported");
        if (part == part.parent_path()) break;
    }
    return path;
}
Json ReadJson(const fs::path& path) {
    std::ifstream input(path, std::ios::binary); Require(input.good(), "config_unavailable");
    return Json::parse(input);
}
std::wstring Image(HANDLE process) {
    std::wstring name(32768, 0); DWORD length = (DWORD)name.size();
    Require(QueryFullProcessImageNameW(process, 0, name.data(), &length), "image_unavailable"); name.resize(length); return name;
}
bool SameBinary(const std::wstring& first, const std::wstring& second) {
    if (_wcsicmp(first.c_str(), second.c_str()) == 0) return true;
    std::ifstream a(fs::path(first), std::ios::binary), b(fs::path(second), std::ios::binary);
    if (!a || !b) return false;
    return std::equal(std::istreambuf_iterator<char>(a), std::istreambuf_iterator<char>(), std::istreambuf_iterator<char>(b), std::istreambuf_iterator<char>());
}
Json Manager(const fs::path& path) {
    Json result = ReadJson(path);
    Require(result.value("credential_source", "") == "CredentialFolder", "query_requires_login");
    Require(result.value("sid", "") != result.value("owner_sid", ""), "account_identity_invalid");
    // 名称被删除重建后 SID 会改变，不能沿用旧清单。
    auto account = Wide(".\\" + result.at("account").get<std::string>());
    BYTE sid[SECURITY_MAX_SID_SIZE]; DWORD sidSize = sizeof(sid), domainSize = 256; wchar_t domain[256]; SID_NAME_USE use;
    Require(LookupAccountNameW(nullptr, account.c_str(), sid, &sidSize, domain, &domainSize, &use), "account_unavailable");
    Require(Sid(sid) == result.at("sid"), "account_sid_changed");
    return result;
}
std::wstring PipeName(const Json& manager) {
    DWORD session = 0; Require(ProcessIdToSessionId(GetCurrentProcessId(), &session), "desktop_session_unavailable");
    return L"\\\\.\\pipe\\CredLedger.Workspace.2." + Wide(manager.at("owner_sid")) + L"." + Wide(manager.at("sid")) + L"." + std::to_wstring(session);
}
Json Result(const fs::path& manifest, const char* account, const char* window, const char* code, bool ok = true) {
    return {{"protocol",2},{"ok",ok},{"manifest",Utf8(manifest.wstring())},{"session_kind","managed_logon"},
        {"account_state",account},{"window_state",window},{"state",window},{"code",code},
        {"can_start",std::string(window)=="stopped"},{"can_close",std::string(window)=="running"},
        {"can_account_start",std::string(account)=="signed_out"},{"can_account_stop",std::string(account)=="signed_in"}, {"affected_windows",Json::array()}};
}
bool OtherLogonProcesses(const std::string& user, const Identity* managed) {
    PWTS_PROCESS_INFOW rows = nullptr; DWORD count = 0;
    Require(WTSEnumerateProcessesW(WTS_CURRENT_SERVER_HANDLE,0,1,&rows,&count),"account_processes_unavailable");
    bool other = false;
    try {
        for (DWORD i=0;i<count;++i) {
            if (!rows[i].pUserSid || Sid(rows[i].pUserSid)!=user) continue;
            if (!managed) { other=true; break; }
            wil::unique_handle process(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,FALSE,rows[i].ProcessId));
            if (!process.get() || !SameLogon(ProcessIdentity(process.get()),*managed)) { other=true; break; }
        }
    } catch (...) { WTSFreeMemory(rows); throw; }
    WTSFreeMemory(rows); return other;
}
struct Process { DWORD pid; ULONGLONG created; };
ULONGLONG Created(HANDLE process) {
    FILETIME creation{}, exit{}, kernel{}, user{};
    Require(GetProcessTimes(process, &creation, &exit, &kernel, &user), "process_time_unavailable");
    ULARGE_INTEGER time{}; time.LowPart = creation.dwLowDateTime; time.HighPart = creation.dwHighDateTime; return time.QuadPart;
}
bool Owned(DWORD pid, const Identity& owner, ULONGLONG created = 0) {
    wil::unique_handle process(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION | SYNCHRONIZE, FALSE, pid));
    if (!process.get() || WaitForSingleObject(process.get(), 0) == WAIT_OBJECT_0) return false;
    try { return SameLogon(ProcessIdentity(process.get()), owner) && (!created || Created(process.get()) == created); }
    catch (...) { return false; }
}
std::vector<Process> Processes(const Identity& owner) {
    PWTS_PROCESS_INFOW rows=nullptr; DWORD count=0;
    Require(WTSEnumerateProcessesW(WTS_CURRENT_SERVER_HANDLE,0,1,&rows,&count),"account_processes_unavailable");
    std::vector<Process> result;
    try { for(DWORD i=0;i<count;++i) {
        if(rows[i].ProcessId==GetCurrentProcessId() || !rows[i].pUserSid || Sid(rows[i].pUserSid)!=owner.user) continue;
        wil::unique_handle process(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION|SYNCHRONIZE,FALSE,rows[i].ProcessId));
        if(!process.get() && GetLastError()==ERROR_INVALID_PARAMETER) continue;
        Require(process.get()!=nullptr,"account_process_unreadable");
        if(WaitForSingleObject(process.get(),0)!=WAIT_OBJECT_0 && SameLogon(ProcessIdentity(process.get()),owner)) result.push_back({rows[i].ProcessId,Created(process.get())});
    }} catch(...) { WTSFreeMemory(rows); throw; }
    WTSFreeMemory(rows);
    return result;
}
struct Windows { const Identity* owner; const std::set<DWORD>* pids; std::vector<HWND> values; };
BOOL CALLBACK CollectWindow(HWND window, LPARAM parameter) {
    auto& data = *reinterpret_cast<Windows*>(parameter); DWORD pid = 0; GetWindowThreadProcessId(window, &pid);
    if (IsWindowVisible(window) && (!data.pids || data.pids->count(pid)) && Owned(pid, *data.owner)) data.values.push_back(window);
    return TRUE;
}
std::vector<HWND> WindowList(const Identity& owner, const std::set<DWORD>* pids = nullptr) {
    Windows data{&owner,pids,{}}; EnumWindows(CollectWindow, reinterpret_cast<LPARAM>(&data)); return data.values;
}
void CloseWindows(const Identity& owner, const std::vector<HWND>& windows,const std::map<DWORD,ULONGLONG>* expected=nullptr) {
    for (HWND window : windows) {
        DWORD pid = 0; GetWindowThreadProcessId(window, &pid);
        // 持有句柄阻止 PID 重用；发送前再查窗口归属。仅 WM_CLOSE，不调用强制结束接口。
        wil::unique_handle process(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION | SYNCHRONIZE, FALSE, pid));
        if (!process.get() || !SameLogon(ProcessIdentity(process.get()), owner)) continue;
        if(expected) { const auto found=expected->find(pid);if(found==expected->end() || Created(process.get())!=found->second) continue; }
        DWORD current = 0; GetWindowThreadProcessId(window, &current);
        if (current == pid) PostMessageW(window, WM_CLOSE, 0, 0);
    }
}
struct Workspace { fs::path manifest; Process root{}; std::map<DWORD,ULONGLONG> tracked; std::set<DWORD> pids; bool observed=false; ULONGLONG started=GetTickCount64(); };
void Refresh(Workspace& workspace, const Identity& owner) {
    for(auto it=workspace.tracked.begin();it!=workspace.tracked.end();)
        if(!Owned(it->first,owner,it->second)) it=workspace.tracked.erase(it); else ++it;
    workspace.pids.clear(); for(const auto& entry:workspace.tracked) workspace.pids.insert(entry.first);
    wil::unique_hfile snapshot(CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0)); PROCESSENTRY32W entry{}; entry.dwSize = sizeof(entry);
    // 记录后代用于 Electron 的窗口进程；不按窗口标题或进程名认领其他 profile。
    bool changed = true;
    while (changed) {
        changed = false;
        for (BOOL more = Process32FirstW(snapshot.get(), &entry); more; more = Process32NextW(snapshot.get(), &entry))
            if (workspace.pids.count(entry.th32ParentProcessID) && !workspace.pids.count(entry.th32ProcessID) && Owned(entry.th32ProcessID, owner)) {
                wil::unique_handle process(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,FALSE,entry.th32ProcessID));
                if(process.get()) { workspace.tracked[entry.th32ProcessID]=Created(process.get()); workspace.pids.insert(entry.th32ProcessID); changed=true; }
            }
    }
    for (auto it = workspace.pids.begin(); it != workspace.pids.end();)
        if (!Owned(*it, owner)) it = workspace.pids.erase(it); else ++it;
}
std::wstring Quote(const std::wstring& value) {
    Require(value.find_first_of(L"\"\r\n") == std::wstring::npos, "client_path_invalid");
    std::wstring result = value;
    while (!result.empty() && result.back() == L'\\') result.pop_back();
    return L"\"" + result + L"\"";
}
Workspace StartWindow(const fs::path& manifest, const Json& manager, const Identity& owner) {
    fs::path profile = Path(manager.at("profile")); Json config = ReadJson(profile / "launch.json");
    Require(config.at("sid") == owner.user && config.at("account") == manager.at("account") && Path(config.at("profile")) == profile, "client_identity_mismatch");
    fs::path editor = Path(config.at("editor")), project = Path(config.at("project"));
    Require(fs::is_regular_file(editor) && fs::is_directory(project), "client_path_unavailable");
    std::wstring command = Quote(editor.wstring()) + L" --new-window --user-data-dir " + Quote((profile / "vscode").wstring()) + L" --extensions-dir " + Quote((profile / "extensions").wstring()) + L" " + Quote(project.wstring());
    // 每次启动持有独立环境块，不修改宿主环境或其他并发启动的配置。
    cred::ChildEnvironment environment;
    for (auto it = config.at("environment").begin(); it != config.at("environment").end(); ++it) {
        const auto name=Wide(it.key()), value=Wide(it.value().get<std::string>());
        Require(!name.empty() && name.find_first_of(L"=\0",0,2)==std::wstring::npos && value.find(L'\0')==std::wstring::npos,"environment_invalid");
        environment.Set(name,value);
    }
    STARTUPINFOW startup{}; startup.cb = sizeof(startup); PROCESS_INFORMATION info{};
    BOOL created = CreateProcessW(editor.c_str(), command.data(), nullptr, nullptr, FALSE, CREATE_UNICODE_ENVIRONMENT,
                                 const_cast<wchar_t*>(environment.data()), project.c_str(), &startup, &info);
    Require(created, "editor_start_failed"); wil::unique_handle process(info.hProcess), thread(info.hThread);
    Require(SameLogon(ProcessIdentity(process.get()), owner), "editor_identity_mismatch");
    ULONGLONG createdAt=Created(process.get());
    return Workspace{manifest,{info.dwProcessId,createdAt},{{info.dwProcessId,createdAt}},{info.dwProcessId}};
}
void Send(HANDLE pipe, const Json& result) {
    std::string bytes = result.dump(); DWORD written = 0;
    Require(WriteFile(pipe, bytes.data(), (DWORD)bytes.size(), &written, nullptr) && written == bytes.size(), "pipe_write_failed");
}
Json Receive(HANDLE pipe) {
    std::vector<char> bytes(128*1024); DWORD read = 0;
    Require(ReadFile(pipe, bytes.data(), (DWORD)bytes.size(), &read, nullptr) && read, "pipe_read_failed");
    return Json::parse(bytes.data(), bytes.data()+read);
}
Json AuthenticatedRequest(HANDLE pipe,const std::string& manager) {
    // Windows 从最后一次读取消息取得客户端安全上下文；必须先有界读取，再模拟并核对 SID。
    Json request=Receive(pipe);
    Require(ImpersonateNamedPipeClient(pipe),"caller_unavailable");
    wil::unique_handle token;bool opened=OpenThreadToken(GetCurrentThread(),TOKEN_QUERY,TRUE,token.put())!=FALSE;
    Identity caller;
    try {Require(opened,"caller_unavailable");caller=TokenIdentity(token.get());}
    catch(...) {RevertToSelf();throw;}
    RevertToSelf();Require(caller.user==manager,"management_user_required");return request;
}
void GrantQuery(HANDLE object, const std::string& manager, DWORD rights) {
    // 管理者仅获查询/等待本宿主的权限，不能复制令牌或终止进程；保留原 DACL。
    PSECURITY_DESCRIPTOR descriptor=nullptr; PACL oldAcl=nullptr,newAcl=nullptr; PSID sid=nullptr;
    Require(ConvertStringSidToSidW(Wide(manager).c_str(),&sid),"manager_sid_invalid");
    DWORD error=GetSecurityInfo(object,SE_KERNEL_OBJECT,DACL_SECURITY_INFORMATION,nullptr,nullptr,&oldAcl,nullptr,&descriptor);
    if(error==ERROR_SUCCESS) {
        EXPLICIT_ACCESSW access{}; access.grfAccessPermissions=rights; access.grfAccessMode=GRANT_ACCESS;
        access.Trustee.TrusteeForm=TRUSTEE_IS_SID; access.Trustee.ptstrName=reinterpret_cast<LPWSTR>(sid);
        error=SetEntriesInAclW(1,&access,oldAcl,&newAcl);
        if(error==ERROR_SUCCESS) error=SetSecurityInfo(object,SE_KERNEL_OBJECT,DACL_SECURITY_INFORMATION,nullptr,nullptr,newAcl,nullptr);
    }
    if(newAcl) LocalFree(newAcl); if(descriptor) LocalFree(descriptor); LocalFree(sid);
    Require(error==ERROR_SUCCESS,"host_query_permission_failed");
}
void Host(const fs::path& initial) {
    Json manager = Manager(initial); Identity owner = ProcessIdentity(GetCurrentProcess());
    Require(owner.user == manager.at("sid"), "client_identity_mismatch");
    FreeConsole();
    GrantQuery(GetCurrentProcess(),manager.at("owner_sid"),PROCESS_QUERY_LIMITED_INFORMATION|SYNCHRONIZE);
    { wil::unique_handle token; Require(OpenProcessToken(GetCurrentProcess(),TOKEN_QUERY|READ_CONTROL|WRITE_DAC,token.put()),"host_token_unavailable"); GrantQuery(token.get(),manager.at("owner_sid"),TOKEN_QUERY); }
    PSECURITY_DESCRIPTOR descriptor = nullptr;
    std::wstring sddl = L"D:P(A;;GA;;;" + Wide(manager.at("owner_sid")) + L")(A;;GA;;;" + Wide(owner.user) + L")";
    Require(ConvertStringSecurityDescriptorToSecurityDescriptorW(sddl.c_str(), SDDL_REVISION_1, &descriptor, nullptr), "pipe_security_failed");
    SECURITY_ATTRIBUTES security{sizeof(security),descriptor,FALSE};
    wil::unique_hfile pipe(CreateNamedPipeW(PipeName(manager).c_str(), PIPE_ACCESS_DUPLEX | FILE_FLAG_FIRST_PIPE_INSTANCE,
        PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_WAIT | PIPE_REJECT_REMOTE_CLIENTS, 1, 128*1024,128*1024,0,&security));
    LocalFree(descriptor); Require(pipe.get() != INVALID_HANDLE_VALUE, "account_already_started");
    std::map<std::wstring,Workspace> workspaces;
    bool stop = false;
    while (!stop) {
        if (!ConnectNamedPipe(pipe.get(),nullptr) && GetLastError()!=ERROR_PIPE_CONNECTED) break;
        fs::path manifest = initial;
        try {
            Json request=AuthenticatedRequest(pipe.get(),manager.at("owner_sid"));manifest=Path(request.at("manifest"));Json current=Manager(manifest);
            Require(current.at("sid") == owner.user && current.at("owner_sid") == manager.at("owner_sid"), "account_identity_mismatch");
            auto profile = Path(current.at("profile")).wstring(); std::transform(profile.begin(),profile.end(),profile.begin(),towlower);
            std::string action = request.at("operation");
            Require(action=="Status" || action=="AccountStart" || action=="AccountStop" || action=="WindowStart" || action=="WindowClose" || action=="Focus", "operation_invalid");
            Require(!OtherLogonProcesses(owner.user,&owner),"unmanaged_account_logon");
            for (auto& entry : workspaces) Refresh(entry.second,owner);
            std::set<DWORD> known;
            for(const auto& entry:workspaces) known.insert(entry.second.pids.begin(),entry.second.pids.end());
            for(HWND window:WindowList(owner)) { DWORD pid=0;GetWindowThreadProcessId(window,&pid);Require(known.count(pid)!=0,"untracked_account_window"); }
            auto selected = workspaces.find(profile);
            if(selected!=workspaces.end() && !WindowList(owner,&selected->second.pids).empty()) selected->second.observed=true;
            if(action=="WindowStart" && selected!=workspaces.end() && !selected->second.observed && !selected->second.pids.empty()) throw std::runtime_error("editor_start_unconfirmed");
            if (action=="WindowStart" && (selected==workspaces.end() || WindowList(owner,&selected->second.pids).empty())) {
                Workspace opened=StartWindow(manifest,current,owner);
                if(selected!=workspaces.end()) { opened.tracked.insert(selected->second.tracked.begin(),selected->second.tracked.end());opened.pids.insert(selected->second.pids.begin(),selected->second.pids.end()); }
                workspaces[profile]=std::move(opened);selected=workspaces.find(profile);
                for (int i=0;i<50;++i) { Refresh(selected->second,owner); if(!WindowList(owner,&selected->second.pids).empty()) break; Sleep(100); }
            }
            auto windows = selected==workspaces.end() ? std::vector<HWND>{} : WindowList(owner,&selected->second.pids);
            if ((action=="WindowStart" || action=="Focus") && !windows.empty()) {
                ShowWindowAsync(windows.front(),SW_RESTORE); SetForegroundWindow(windows.front());
            }
            if(action=="WindowClose" && selected!=workspaces.end()) CloseWindows(owner,windows,&selected->second.tracked);
            if(action=="AccountStop") CloseWindows(owner,WindowList(owner));
            if(action=="AccountStop" || action=="WindowClose") {
                for(int i=0;i<30;++i) {
                    if(action=="AccountStop" ? Processes(owner).empty() : WindowList(owner,selected==workspaces.end()?nullptr:&selected->second.pids).empty()) break;
                    Sleep(100);
                }
            }
            if(selected!=workspaces.end()) { Refresh(selected->second,owner); windows=WindowList(owner,&selected->second.pids); }
            if(selected!=workspaces.end() && !windows.empty()) selected->second.observed=true;
            const char* window = windows.empty() ? "stopped" : "running";
            if(windows.empty() && selected!=workspaces.end() && !selected->second.observed && !selected->second.pids.empty()) window=GetTickCount64()-selected->second.started<15000?"starting":"unknown";
            Json result=Result(manifest,"signed_in",window,"session_verified");
            if(action=="WindowStart" || action=="Focus") result["focus_state"]=!windows.empty() && GetForegroundWindow()==windows.front()?"foreground":"not_foreground";
            if(action=="WindowStart" && windows.empty()) { result["ok"]=false; result["code"]="editor_window_unconfirmed"; result["window_state"]="unknown"; result["state"]="unknown"; result["can_start"]=false;result["can_close"]=false;result["can_account_start"]=false;result["can_account_stop"]=false; }
            if(action=="WindowClose" && !windows.empty()) result["code"]="close_cancelled_or_pending";
            if(action=="AccountStop") {
                stop=Processes(owner).empty(); result["account_state"]=stop?"signing_out":"signed_in";
                result["code"]=stop?"logon_releasing":"signout_cancelled_or_pending";
                result["can_account_stop"]=!stop;
            }
            result["account_sid"]=owner.user; result["logon_sid"]=owner.logon;
            result["logon_low"]=owner.luid.LowPart; result["logon_high"]=owner.luid.HighPart;
            for(auto& entry : workspaces) { auto list=WindowList(owner,&entry.second.pids); if(!list.empty()) result["affected_windows"].push_back({{"manifest",Utf8(entry.second.manifest.wstring())},{"count",list.size()}}); }
            result["account_window_count"]=WindowList(owner).size(); Send(pipe.get(),result);
        } catch(const std::exception& error) { try { Send(pipe.get(),Result(manifest,"unknown","unknown",ErrorCode(error),false)); } catch(...) {} }
        FlushFileBuffers(pipe.get()); DisconnectNamedPipe(pipe.get());
    }
}
fs::path LogonRecord(const fs::path& manifest,const Json& manager) {
    // 多个 profile 共享同账号记录；只存认证后观察到的 LUID，绝不保存密码或令牌句柄。
    return Path(Utf8((manifest.parent_path().parent_path()/(L"managed-logon-"+Wide(manager.at("sid"))+L".json")).wstring()));
}
bool LogonGone(LUID luid) {
    PSECURITY_LOGON_SESSION_DATA data=nullptr;NTSTATUS status=LsaGetLogonSessionData(&luid,&data);
    if(data)LsaFreeReturnBuffer(data);
    return status==static_cast<NTSTATUS>(0xC000005F);
}
void RememberLogon(const fs::path& manifest,const Json& manager,const Identity& identity) {
    auto destination=LogonRecord(manifest,manager);
    auto temporary=destination;temporary+=L"."+std::to_wstring(GetCurrentProcessId())+L".tmp";
    temporary=Path(Utf8(temporary.wstring()));
    Json record={{"sid",identity.user},{"owner_sid",manager.at("owner_sid")},{"low",identity.luid.LowPart},{"high",identity.luid.HighPart}};
    { std::ofstream out(temporary,std::ios::binary|std::ios::trunc);Require(out.good(),"logon_record_failed");out<<record.dump();out.flush();Require(out.good(),"logon_record_failed"); }
    Require(MoveFileExW(temporary.c_str(),destination.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH),"logon_record_failed");
}
Json Client(const fs::path& manifest,const std::string& action) {
    Require(action=="Status" || action=="AccountStart" || action=="AccountStop" || action=="WindowStart" || action=="WindowClose" || action=="Focus","operation_invalid");
    Json manager=Manager(manifest); Require(ProcessIdentity(GetCurrentProcess()).user==manager.at("owner_sid"),"management_user_required");
    wil::unique_hfile pipe(CreateFileW(PipeName(manager).c_str(),GENERIC_READ|GENERIC_WRITE,0,nullptr,OPEN_EXISTING,SECURITY_SQOS_PRESENT|SECURITY_IDENTIFICATION,nullptr));
    if(pipe.get()==INVALID_HANDLE_VALUE) {
        DWORD error=GetLastError();
        if(error==ERROR_FILE_NOT_FOUND) {
            if(OtherLogonProcesses(manager.at("sid"),nullptr)) return Result(manifest,"unknown","unknown","unmanaged_account_logon",false);
            auto recordPath=LogonRecord(manifest,manager);
            if(fs::exists(recordPath)) {
                Json record=ReadJson(recordPath);Require(record.at("sid")==manager.at("sid") && record.at("owner_sid")==manager.at("owner_sid"),"logon_record_invalid");
                LUID previous{record.at("low").get<DWORD>(),record.at("high").get<LONG>()};
                if(!LogonGone(previous)) return Result(manifest,"unknown","unknown","logon_release_unconfirmed",false);
            }
            return Result(manifest,"signed_out","stopped","no_managed_logon");
        }
        throw std::runtime_error(error==ERROR_PIPE_BUSY?"account_busy":"account_pipe_unavailable");
    }
    DWORD mode=PIPE_READMODE_MESSAGE; Require(SetNamedPipeHandleState(pipe.get(),&mode,nullptr,nullptr),"pipe_mode_failed");
    ULONG pid=0; Require(GetNamedPipeServerProcessId(pipe.get(),&pid),"host_identity_unavailable");
    wil::unique_handle host(OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION|SYNCHRONIZE,FALSE,pid)); Require(host.get()!=nullptr,"host_identity_unavailable");
    Identity identity=ProcessIdentity(host.get());
    Require(identity.user==manager.at("sid") && SameBinary(Image(host.get()),Image(GetCurrentProcess())),"host_identity_mismatch");
    RememberLogon(manifest,manager,identity);
    AllowSetForegroundWindow(pid);
    Send(pipe.get(),{{"manifest",Utf8(manifest.wstring())},{"operation",action}}); Json result=Receive(pipe.get());
    if(result.value("code","")=="logon_releasing") {
        Require(WaitForSingleObject(host.get(),5000)==WAIT_OBJECT_0,"logon_release_pending");
        host.reset();
        if(LogonGone(identity.luid)) { result["account_state"]="signed_out"; result["code"]="logon_released"; result["can_account_start"]=true;result["can_account_stop"]=false; }
        else { result["account_state"]="unknown"; result["ok"]=false; result["code"]="logon_release_unconfirmed";result["can_start"]=false;result["can_close"]=false;result["can_account_start"]=false;result["can_account_stop"]=false; }
    }
    return result;
}
}
int wmain(int argc,wchar_t** argv) {
    fs::path manifest;
    try {
        Require(argc==4,"arguments_invalid"); manifest=Path(Utf8(argv[3]));
        std::string action=Utf8(argv[2]);
        if(std::wstring(argv[1])==L"--host") { Require(action=="AccountStart","operation_invalid");Host(manifest); return 0; }
        Require(std::wstring(argv[1])==L"--operation","arguments_invalid");
        Json result=Client(manifest,action); std::cout<<result.dump()<<std::endl; return result.value("ok",false)?0:2;
    } catch(const std::exception& error) {
        std::cout<<Result(manifest,"unknown","unknown",ErrorCode(error),false).dump()<<std::endl; return 2;
    }
}
