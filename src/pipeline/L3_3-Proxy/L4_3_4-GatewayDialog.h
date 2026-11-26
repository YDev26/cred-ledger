// 代理运行工具的模态窗口入口；主要页面可借用会话 ProxyRuntime 查看同一批实例。
// 窗口只管理展示和明确按钮动作，不因为打开/关闭就自动启停代理，也不自动签发授权。
// 传入的 runtime/controller/config 引用由调用方持有，必须活过同步模态调用。
#pragma once
#include <windows.h>
#include <filesystem>

namespace cred::ui {
// 可传配置用于预览/测试；空路径只显示待选择状态，再由用户显式选择。
void ShowGatewayDialog(HWND owner, const std::filesystem::path& config = {});
class ProxyRuntime;
// 复用 runtime 的已选实例；credential_source 用于显示来源关系，不覆盖运行配置的 folder。
void ShowCredentialProxyDialog(HWND owner,ProxyRuntime& runtime,const std::filesystem::path& credential_source);
class GatewayController;
// 借用 controller 并把选择的配置写回 config；调用期间不能并行销毁这些状态。
void ShowAiAccessDialog(HWND owner, std::filesystem::path& config,
                        GatewayController& controller, bool& tray_enabled);
}
