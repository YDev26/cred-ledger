// Windows 托盘展示接口：管理器与代理使用不同 ID/消息，菜单动作交给主窗口分派。
// 托盘图标只反映会话已确认状态，不是健康探测或授权证明；本类不启动/停止进程。
// owner HWND 由调用方持有并须有效；Shell 回调只同步借用 NOTIFYICONDATA，不能保存指针。
#pragma once
#include "pipeline/L3_3-Proxy/L4_3_3-GatewayController.h"
#include "pipeline/L2-Common/L2_3-UiControls.h"
#include <shellapi.h>
#include <functional>
namespace cred::ui {
constexpr UINT kTrayMessage=WM_APP+91,kManagementTrayMessage=WM_APP+93;
enum TrayCommand { TrayOpen=15001, TrayStatus, TrayStart, TrayStop, TrayExit, TrayProxyExit, TrayManageMinimize, TrayManageOpen };
// 构造菜单值，不执行命令；busy/配置状态决定启用项，最终动作仍需业务层复查。
std::vector<controls::MenuItem> AiAccessMenu(const GatewaySnapshot& state,bool busy,bool configured);
// retained 表示仍有需保留的实例状态，菜单不自行推断所有实例已停止。
std::vector<controls::MenuItem> ProxyMenu(const std::wstring& summary,bool busy,bool retained);
// 管理菜单只提供打开/退出命令，由宿主处理窗口及实例关闭策略。
std::vector<controls::MenuItem> ManagementMenu();
// 析构尝试移除本类图标，不拥有窗口或图标资源本身。
class AiAccessTray {
public:
    explicit AiAccessTray(bool management=false):management_(management){}
    ~AiAccessTray();
    using ShellAdapter=std::function<bool(DWORD,NOTIFYICONDATAW*)>;
    ShellAdapter test_shell;
// 幂等启用/禁用；添加失败不宣称 enabled，删除失败仍清除本地启用意图。
    bool SetEnabled(HWND owner,bool enabled);
    bool Enabled()const{return enabled_;}
// Explorer 重启后可重新添加原启用图标；不改变代理运行状态。
    bool RestoreIcon(HWND owner);
private:
    HWND owner_=nullptr;bool enabled_=false,management_=false;
    bool Notify(DWORD operation,HWND owner);
};
}
