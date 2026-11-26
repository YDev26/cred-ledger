// 仅创建本进程合成窗口，验证令牌/PID 身份和取消保存；绝不登录账号或调用账号注销流程。
#define wmain WorkspaceHostEntry
#include "../../src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceHost.cpp"
#undef wmain
#include <cassert>
#include <thread>
namespace {
bool cancelClose=true;
unsigned closeRequests=0;
LRESULT CALLBACK SyntheticWindow(HWND window,UINT message,WPARAM wparam,LPARAM lparam) {
    if(message==WM_CLOSE) { ++closeRequests;if(!cancelClose) DestroyWindow(window);return 0; }
    return DefWindowProcW(window,message,wparam,lparam);
}
void Pump() { MSG message;while(PeekMessageW(&message,nullptr,0,0,PM_REMOVE)){TranslateMessage(&message);DispatchMessageW(&message);} }
void Check(bool success,const char* message) { if(!success) throw std::runtime_error(message); }
}
int wmain() {
    try {
        Identity current=ProcessIdentity(GetCurrentProcess()), other=current;
        Check(SameLogon(current,current),"same_logon_rejected");
        Check(!LogonGone(current.luid),"live_logon_reported_gone");
        other.user="S-1-5-21-1-2-3-9999";Check(!SameLogon(current,other),"other_account_accepted");
        other=current;other.logon="S-1-5-5-9-9";Check(!SameLogon(current,other),"other_logon_sid_accepted");
        other=current;++other.luid.LowPart;Check(!SameLogon(current,other),"other_luid_accepted");
        auto created=Created(GetCurrentProcess());auto pid=GetCurrentProcessId();
        Check(Owned(pid,current,created),"actual_process_rejected");
        Check(!Owned(pid,current,created+1),"recycled_pid_accepted");
        Check(!Owned(pid,other,created),"wrong_logon_process_accepted");
        WNDCLASSW type{};type.lpfnWndProc=SyntheticWindow;type.hInstance=GetModuleHandleW(nullptr);type.lpszClassName=L"CredWorkspaceSyntheticClose";
        Check(RegisterClassW(&type)!=0,"register_failed");
        HWND window=CreateWindowW(type.lpszClassName,L"Synthetic save cancellation",WS_OVERLAPPEDWINDOW,0,0,200,100,nullptr,nullptr,type.hInstance,nullptr);
        Check(window!=nullptr,"window_failed");
        CloseWindows(other,{window});Pump();Check(closeRequests==0 && IsWindow(window),"foreign_window_closed");
        std::map<DWORD,ULONGLONG> recycled{{pid,created+1}};
        CloseWindows(current,{window},&recycled);Pump();Check(closeRequests==0 && IsWindow(window),"recycled_window_closed");
        CloseWindows(current,{window});Pump();Check(closeRequests==1 && IsWindow(window),"save_cancel_ignored");
        cancelClose=false;CloseWindows(current,{window});Pump();Check(closeRequests==2 && !IsWindow(window),"save_accept_not_closed");
        Check(Owned(pid,current,created),"window_close_ended_account");
        UnregisterClassW(type.lpszClassName,type.hInstance);
        // 同进程线程只连接本测试的管道，覆盖读取后模拟身份与错误管理者拒绝。
        for(bool accept:{true,false}) {
            auto name=L"\\\\.\\pipe\\CredWorkspaceSynthetic."+std::to_wstring(pid);
            wil::unique_handle server(CreateNamedPipeW(name.c_str(),PIPE_ACCESS_DUPLEX|FILE_FLAG_FIRST_PIPE_INSTANCE,PIPE_TYPE_MESSAGE|PIPE_READMODE_MESSAGE|PIPE_WAIT,1,4096,4096,0,nullptr));
            Check(server.get()!=INVALID_HANDLE_VALUE,"synthetic_pipe_failed");
            bool clientOk=false;
            std::thread client([&] {try {
                wil::unique_handle connection(CreateFileW(name.c_str(),GENERIC_READ|GENERIC_WRITE,0,nullptr,OPEN_EXISTING,SECURITY_SQOS_PRESENT|SECURITY_IDENTIFICATION,nullptr));
                Send(connection.get(),{{"operation","Status"}});Receive(connection.get());clientOk=true;
            }catch(...) {}});
            bool connected=ConnectNamedPipe(server.get(),nullptr)!=FALSE || GetLastError()==ERROR_PIPE_CONNECTED;
            bool authenticated=false;
            try {if(connected) authenticated=AuthenticatedRequest(server.get(),accept?current.user:"S-1-5-21-1-2-3-9999").at("operation")=="Status";}
            catch(const std::exception&) {}
            if(connected)Send(server.get(),Json::object());
            client.join();Check(clientOk&&authenticated==accept,"pipe_sid_authentication_failed");DisconnectNamedPipe(server.get());
        }
        std::cout<<"workspace native synthetic checks passed: 15\n";return 0;
    } catch(const std::exception& error) {std::cerr<<error.what()<<"\n";return 1;}
}
