// 开发空间的异步脚本适配：配置预览／明确应用和会话操作共享结果回收，不持有窗口。
#pragma once
#include <filesystem>
#include <functional>
#include <string>
#include <windows.h>
#include <wil/resource.h>
#include <nlohmann/json.hpp>

namespace cred::ui {
class WorkspaceController {
public:
    using Adapter = std::function<nlohmann::json(const std::filesystem::path&, const std::string&)>;
    Adapter test_adapter;
    nlohmann::json result = {{"ok",false},{"state","unknown"},{"code","not_checked"}};
    WorkspaceController() = default;
    WorkspaceController(const WorkspaceController&) = delete;
    WorkspaceController& operator=(const WorkspaceController&) = delete;
    ~WorkspaceController();
    // Plan/Apply 接受计划文件，其余操作接受管理清单；Apply 提权后显示原生人工确认，不以参数替代确认。
    bool Begin(const std::filesystem::path& file, const std::string& operation);
    bool Poll();
    bool Busy() const { return bool(process_); }
    const std::string& Operation() const { return operation_; }
private:
    wil::unique_handle process_;
    ULONGLONG started_ = 0;
    std::filesystem::path output_;
    std::string operation_;
};
// 只接受显式布尔能力；缺少／损坏状态一律不可启动或关闭。
bool WorkspaceCanStart(const nlohmann::json& result);
bool WorkspaceCanClose(const nlohmann::json& result);
}
