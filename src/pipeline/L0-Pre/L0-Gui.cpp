// Windows GUI 进程入口，按“DPI／COM → 参数上下文 → 日志 → 工作区 → 后台读取收尾”装配。
// 本文件只选择启动模式；业务规则、JSONL 写入、代理执行分别委托所属模块。
// --startup 是已配置登录启动的再次校验入口，不会因存在旧快捷方式就忽略最新 auto_start 设置。

#include "pipeline/L5-Workspace/L5-AppWindow.h"
#include "pipeline/L5-Workspace/L5-WorkspaceSeed.h"
#include "pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.h"
#include "pipeline/L2-Common/L2_3-UiReadTask.h"
#include "pipeline/L2-Common/L2_3-UiTheme.h"
#include "pipeline/L2-Common/L2_3-UiLocale.h"

#include <objbase.h>
#include <shellapi.h>
#include <cwchar>

#include "pipeline/L2-Common/L2_2-AppContext.h"
#include "pipeline/L2-Common/L2_2-Log.h"
#include "pipeline/L2-Common/L2_2-Platform.h"
#include "pipeline/L3_5-Preferences/L4_5_1-UserConfig.h"

namespace {
// 从 Windows Unicode 命令行按完整选项名取首个匹配；开关用非空哨兵路径表示。
// 返回值是原始输入，不在解析器里创建目录；CommandLineToArgvW 的内存由 LocalFree 配对释放。
std::filesystem::path StartupArgument(const wchar_t* option,bool flag=false) {
    int argc = 0;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);
    std::filesystem::path folder;
    if (argv) {
        for (int i = 1; i < argc; ++i) {
            if (wcscmp(argv[i], option) == 0) {
                if(flag)folder=L"1";else if(i+1<argc)folder = argv[i + 1];
                break;
            }
        }
        LocalFree(argv);
    }
    return folder;
}
}  // namespace

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, LPWSTR, int show) {
    // DPI 必须先于窗口和字体创建；COM 的成功初始化稍后用同线程 CoUninitialize 配对。
    cred::ui::theme::EnablePerMonitorDpi();
    const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    const cred::AppContext context(StartupArgument(L"--folder"),
                                   StartupArgument(L"--proxy-config"));
    cred::InitLog(context.log_path());
    cred::ui::WorkspaceOptions options;
    options.workspace_root=StartupArgument(L"--workspace");
    if(!options.workspace_root.empty())options.workspace_root=std::filesystem::absolute(options.workspace_root).lexically_normal();
    // proxy-only 不进入首次向导／选夹，普通 GUI 则由共享工作区决定导航和首次体验。
    options.proxy_only=!StartupArgument(L"--proxy-only",true).empty();
    options.first_run_guide=!options.proxy_only;
    if(!StartupArgument(L"--startup",true).empty()){
        const auto config=cred::load_gateway_config(context.proxy_config);cred::GatewayLifecycle policy;
        // 已取消的开机配置即使留有旧快捷方式也不启动代理。
        if(!config.ok||!cred::gateway_lifecycle(config.value,policy)||!policy.auto_start){
            cred::ShutdownLog();if(SUCCEEDED(com))CoUninitialize();return 0;
        }
    }
    options.select_workspace=!options.proxy_only;
    int result = 0;
    {
        cred::ScopedLogTimer startup("application.run");
        result = cred::ui::RunApplication(instance, show, context, options);
        startup.Result(result == 0 ? "ok" : "failed");
    }
    // UI 退出后先等读取工作线程结束，再关闭它们可能使用的日志和 COM 上下文。
    cred::ui::ReadWorkers::Instance().Drain();
    cred::ShutdownLog();
    if (SUCCEEDED(com)) CoUninitialize();
    return result;
}
