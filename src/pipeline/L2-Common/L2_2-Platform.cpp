// 平台实现按“编码 → 路径来源 → 子进程 → 剪贴板”的顺序组织。
// 上层负责传入可信命令、正确的路径上下文和业务授权；这里保留 Windows API 的实际失败边界。
// 句柄／剪贴板内存的转移必须与对应成功分支成对阅读，不能仅把 API 调用当作纯函数。

#include "pipeline/L2-Common/L2_2-Platform.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>
#include <stdexcept>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <wil/resource.h>

namespace cred {
bool path_exists_without_reparse(const std::filesystem::path& path) {
    const auto attributes = GetFileAttributesW(path.c_str());
    return attributes != INVALID_FILE_ATTRIBUTES && !(attributes & FILE_ATTRIBUTE_REPARSE_POINT);
}
std::wstring quote_process_argument(const std::wstring& value) {
    std::wstring result = L"\"";
    size_t slashes = 0;
    for (auto ch : value) {
        if (ch == L'\\') { ++slashes; continue; }
        result.append(slashes * (ch == L'"' ? 2 : 1) + (ch == L'"' ? 1 : 0), L'\\');
        result += ch;
        slashes = 0;
    }
    result.append(slashes * 2, L'\\');
    return result + L'"';
}
namespace {

// 固定缓冲区：变量未设置或超过容量都按无值处理，不截断成另一个有效配置。
std::string get_env_utf8(const wchar_t* name) {
    wchar_t buffer[512] = {0};
    const DWORD len = GetEnvironmentVariableW(name, buffer,
                                              static_cast<DWORD>(std::size(buffer)));
    if (len == 0 || len >= std::size(buffer)) return std::string();
    return cred::wide_to_utf8(std::wstring(buffer));
}

}  // namespace

std::wstring utf8_to_wide(const std::string& text) {
    if (text.empty()) return std::wstring();
    const int size = MultiByteToWideChar(CP_UTF8, 0, text.c_str(), -1, nullptr, 0);
    if (size <= 1) return std::wstring();
    std::wstring out(static_cast<size_t>(size - 1), L'\0');
    MultiByteToWideChar(CP_UTF8, 0, text.c_str(), -1, out.data(), size);
    return out;
}

std::string wide_to_utf8(const std::wstring& text) {
    if (text.empty()) return std::string();
    const int size = WideCharToMultiByte(
        CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0,
        nullptr, nullptr);
    if (size <= 0) return std::string();
    std::string out(static_cast<size_t>(size), '\0');
    WideCharToMultiByte(CP_UTF8, 0, text.data(),
                        static_cast<int>(text.size()), out.data(), size,
                        nullptr, nullptr);
    return out;
}

std::string read_machine_alias(const std::filesystem::path& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return std::string();
    std::string line;
    std::getline(in, line);
    if (!line.empty() && line.back() == '\r') line.pop_back();
    return to_lower_ascii(trim_text(line));
}

std::string current_machine() {
    // 本机别名文件优先：~/.config/cred/machine 一行 taishi / jiguang / tianxuan。
    const std::string alias =
        read_machine_alias(expand_home("~/.config/cred/machine"));
    if (!alias.empty()) return alias;

    std::string value = get_env_utf8(L"CRED_MACHINE");
    if (value.empty()) value = get_env_utf8(L"COMPUTERNAME");
    if (value.empty()) return "unknown";
    return to_lower_ascii(value);
}

std::filesystem::path expand_home(const std::string& text) {
    std::string path = text;
    if (path.size() >= 2 && path[0] == '~' && (path[1] == '/' || path[1] == '\\')) {
        const std::string home = get_env_utf8(L"USERPROFILE");
        if (!home.empty()) path = home + path.substr(1);
    }
    return std::filesystem::u8path(path);
}

// 拒绝 C:relative 和仅根路径这类依赖隐含盘符上下文的写法；普通相对值绑定所属文件的父目录。
// lexically_normal 只整理 .／..，并不检查符号链接或授权边界；文件系统错误可能抛出异常。
std::filesystem::path config_path(const std::filesystem::path& file,const std::string& value){
    if(value.empty())return {};
    const auto path=std::filesystem::u8path(value);
    if(!path.is_absolute()&&path.has_root_path())throw std::runtime_error("config_path_invalid");
    return (path.is_absolute()?path:std::filesystem::absolute(file).parent_path()/path).lexically_normal();
}
std::string portable_path(const std::filesystem::path& directory,const std::filesystem::path& target){
    const auto absolute=std::filesystem::absolute(target).lexically_normal();
    const auto relative=absolute.lexically_relative(std::filesystem::absolute(directory).lexically_normal());
    return (relative.empty()?absolute:relative).generic_u8string();
}
std::filesystem::path executable_directory(){
    wchar_t file[32768]{};const auto size=GetModuleFileNameW(nullptr,file,32768);
    if(!size||size>=32768)throw std::runtime_error("executable_path_unavailable");
    return std::filesystem::path(file).parent_path();
}
std::filesystem::path runtime_resource(const std::filesystem::path& relative){
    auto directory=executable_directory();
    const auto packaged=directory/"runtime"/relative;if(std::filesystem::exists(packaged))return packaged;
    // 源码构建保留开发定位；分发包只使用相邻runtime，不要求源码树。
    for(;!directory.empty();){const auto source=directory/"src"/relative;if(std::filesystem::exists(source))return source;const auto parent=directory.parent_path();if(parent==directory)break;directory=parent;}
    return {};
}

std::filesystem::path cred_keys_dir() {
    const std::string custom = get_env_utf8(L"CRED_KEYS_DIR");
    if (!custom.empty()) return std::filesystem::u8path(custom);
    return expand_home("~/.keys");
}

static std::filesystem::path read_audit_directory(const std::filesystem::path& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return {};
    std::string line;
    std::getline(in, line);
    if (!line.empty() && line.back() == '\r') line.pop_back();
    line = trim_text(line);
    if (line.empty()) return {};
    return std::filesystem::u8path(line);
}

std::filesystem::path cred_audit_dir() {
    const std::string custom = get_env_utf8(L"CRED_AUDIT_DIR");
    if (!custom.empty()) return std::filesystem::u8path(custom);
    const std::filesystem::path configured =
        read_audit_directory(expand_home("~/.config/cred/audit-dir"));
    if (!configured.empty()) return configured;
    return cred_keys_dir();
}

ScopedSecretWipe::~ScopedSecretWipe() noexcept {
    if(!value_.empty())SecureZeroMemory(value_.data(),value_.size());
}

namespace {
CapturedCommand CaptureLine(std::wstring line) {
    CapturedCommand result;
    SECURITY_ATTRIBUTES sa{sizeof(sa),nullptr,TRUE};
    wil::unique_handle read_pipe,write_pipe;
    const auto fail=[&](CaptureStatus status){result.status=status;result.system_error=GetLastError();return std::move(result);};
    if(!CreatePipe(read_pipe.put(),write_pipe.put(),&sa,0))return fail(CaptureStatus::pipe_failed);
    if(!SetHandleInformation(read_pipe.get(),HANDLE_FLAG_INHERIT,0))return fail(CaptureStatus::inherit_failed);
    STARTUPINFOW startup{};startup.cb=sizeof(startup);startup.dwFlags=STARTF_USESTDHANDLES;
    startup.hStdOutput=write_pipe.get();startup.hStdError=write_pipe.get();startup.hStdInput=GetStdHandle(STD_INPUT_HANDLE);
    wil::unique_process_information process;
    if(!CreateProcessW(nullptr,line.data(),nullptr,nullptr,TRUE,CREATE_NO_WINDOW,nullptr,nullptr,&startup,&process))return fail(CaptureStatus::start_failed);
    write_pipe.reset();
    CaptureStatus read_status=CaptureStatus::completed;DWORD read_error=0;
    char chunk[4096];DWORD count=0;
    for(;;){
        if(!ReadFile(read_pipe.get(),chunk,sizeof(chunk),&count,nullptr)){
            read_error=GetLastError();if(read_error!=ERROR_BROKEN_PIPE)read_status=CaptureStatus::read_failed;break;
        }
        if(!count)break;
        result.output.append(chunk,count);
    }
    read_pipe.reset();
    if(WaitForSingleObject(process.hProcess,INFINITE)!=WAIT_OBJECT_0)return fail(CaptureStatus::wait_failed);
    DWORD exit_code=0;
    if(!GetExitCodeProcess(process.hProcess,&exit_code))return fail(CaptureStatus::exit_query_failed);
    result.exit_code=static_cast<int>(exit_code);result.status=read_status;
    result.system_error=read_status==CaptureStatus::completed?0:read_error;
    return result;
}
}

CapturedCommand capture_command(const std::string& command) {
    return CaptureLine(L"cmd.exe /c "+utf8_to_wide(command));
}

CapturedCommand capture_process(const std::vector<std::string>& arguments) {
    if(arguments.empty()||arguments.front().empty())return {};
    std::wstring line;
    for(const auto& argument:arguments){
        // CreateProcess 使用零结尾命令行，拒绝嵌入 NUL，不能静默截成另一个参数。
        if(argument.find('\0')!=std::string::npos)return {};
        if(!line.empty())line+=L' ';
        line+=quote_process_argument(utf8_to_wide(argument));
    }
    return CaptureLine(std::move(line));
}

bool run_command_capture(const std::string& command,std::string& output,int& exit_code) {
    auto result=capture_command(command);output=std::move(result.output);exit_code=result.exit_code;
    return result.status==CaptureStatus::completed;
}

bool should_clear_clipboard(unsigned long current, unsigned long expected) {
    return expected != 0 && current == expected;
}

bool clipboard_write_text(const std::string& utf8, unsigned long& sequence,
                          std::string& error, void* owner) {
    if (utf8.empty()) {
        error = "值为空";
        return false;
    }
    // 使用真实窗口取得所有权；系统短暂占用时只做有界重试。
    const auto window=owner?static_cast<HWND>(owner):GetActiveWindow();
    bool opened=false;
    for(int attempt=0;attempt<6&&!opened;++attempt){opened=OpenClipboard(window)!=FALSE;if(!opened&&attempt<5)Sleep(10);}
    if (!opened) {
        error = "无法打开剪贴板";
        return false;
    }
    if (!EmptyClipboard()) {
        CloseClipboard();
        error = "无法清空剪贴板";
        return false;
    }

    const std::wstring wide = utf8_to_wide(utf8);
    const SIZE_T bytes = (wide.size() + 1) * sizeof(wchar_t);
    HGLOBAL memory = GlobalAlloc(GMEM_MOVEABLE, bytes);
    if (!memory) {
        CloseClipboard();
        error = "无法分配剪贴板内存";
        return false;
    }
    void* target = GlobalLock(memory);
    if (!target) {
        GlobalFree(memory);
        CloseClipboard();
        error = "无法锁定剪贴板内存";
        return false;
    }
    std::memcpy(target, wide.c_str(), bytes);
    GlobalUnlock(memory);
    // SetClipboardData 成功才把 HGLOBAL 所有权交给系统；失败仍由本函数释放。
    if (!SetClipboardData(CF_UNICODETEXT, memory)) {
        GlobalFree(memory);
        CloseClipboard();
        error = "无法写入剪贴板";
        return false;
    }

    // 尽力阻止 Windows 剪贴板历史和云同步保留该值。
    for (const wchar_t* name :
         {L"CanIncludeInClipboardHistory", L"CanUploadToCloudClipboard",
          L"ExcludeClipboardContentFromMonitorProcessing"}) {
        const UINT format = RegisterClipboardFormatW(name);
        if (!format) continue;
        HGLOBAL flag = GlobalAlloc(GMEM_MOVEABLE, sizeof(DWORD));
        if (!flag) continue;
        DWORD* value = static_cast<DWORD*>(GlobalLock(flag));
        if (!value) {
            GlobalFree(flag);
            continue;
        }
        *value = 0;
        GlobalUnlock(flag);
        if (!SetClipboardData(format, flag)) GlobalFree(flag);
    }

    CloseClipboard();
    sequence = GetClipboardSequenceNumber();
    return true;
}

unsigned long clipboard_sequence() {
    return GetClipboardSequenceNumber();
}

bool clipboard_clear_if_sequence(unsigned long expected) {
    // 不读取剪贴板正文作比较；用系统版本号辨别是不是本次写入的内容。
    if (!should_clear_clipboard(GetClipboardSequenceNumber(), expected)) {
        return false;
    }
    if (!OpenClipboard(nullptr)) return false;
    // 初次比较仅用于快速返回；真正清理前必须在系统锁内复核，防止误删刚复制的新内容。
    const BOOL cleared = should_clear_clipboard(GetClipboardSequenceNumber(),expected) && EmptyClipboard();
    CloseClipboard();
    return cleared != FALSE;
}

}  // namespace cred
