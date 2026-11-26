// 实现托盘菜单值和 Shell_NotifyIcon 适配，复用统一应用/代理图标及本地化文本。
// 不同 tray ID 分隔管理器和代理消息；菜单项只携命令 ID，没有网络或进程副作用。
// 调用者根据运行事实决定 SetEnabled，图标存在不能作为授予权限或 provider 健康依据。
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.h"
#include "pipeline/L2-Common/L2_3-AppIcon.h"
namespace cred::ui {
std::vector<controls::MenuItem> ManagementMenu(){return {
    {TrayManageOpen,locale::Text(L"ui.open_credential_management")},
    {TrayExit,locale::Text(L"ui.exit_credential_management")}};}
std::vector<controls::MenuItem> ProxyMenu(const std::wstring& summary,bool busy,bool retained){return {
    {TrayOpen,locale::Text(L"ui.open_credential_proxy")},{TrayStatus,summary},
    {TrayStop,locale::Text(L"ui.stop_proxies"),retained&&!busy},
    {TrayProxyExit,locale::Text(L"ui.stop_and_exit_proxies"),retained&&!busy}};}
std::vector<controls::MenuItem> AiAccessMenu(const GatewaySnapshot& state,bool busy,bool configured){return ProxyMenu(ExplainGateway(state.code),busy,configured&&state.running);}
AiAccessTray::~AiAccessTray(){SetEnabled(owner_,false);}
// NOTIFYICONDATA 仅在本次调用有效，图标句柄来自共享资源，不能在这里销毁。
bool AiAccessTray::Notify(DWORD operation,HWND owner){
    NOTIFYICONDATAW data{sizeof(data)};data.hWnd=owner;data.uID=management_?1:2;
    data.uFlags=NIF_MESSAGE|NIF_ICON|NIF_TIP;data.uCallbackMessage=management_?kManagementTrayMessage:kTrayMessage;
    data.hIcon=management_?AppIcon(16):ProxyIcon(16);
    wcscpy_s(data.szTip,management_?locale::Text(L"ui.credledger_credential_management").c_str():locale::Text(L"ui.credledger_credential_proxy_local_state").c_str());
    return test_shell?test_shell(operation,&data):Shell_NotifyIconW(operation,&data)!=FALSE;
}
// 只有状态变化才调用 Shell，避免 UI 每次刷新重复添加图标。
bool AiAccessTray::SetEnabled(HWND owner,bool enabled){
    if(enabled==enabled_)return true;
    if(!Notify(enabled?NIM_ADD:NIM_DELETE,owner)&&enabled)return false;
    owner_=owner;enabled_=enabled;return true;
}
bool AiAccessTray::RestoreIcon(HWND owner){if(!enabled_)return true;enabled_=false;return SetEnabled(owner,true);}
}
