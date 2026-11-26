// 应用宿主创建和主消息循环入口；Context 提供运行路径，Options 提供显式工作区选择与测试替身。
// Create 只返回窗口句柄；RunApplication 承接显示/消息循环与退出码，真实业务仍由子模块执行。
#pragma once

#include <windows.h>
#include <filesystem>

#include "pipeline/L2-Common/L2_2-AppContext.h"
#include "pipeline/L2-Common/L2_3-WorkspaceSession.h"

namespace cred::ui {
HWND CreateAppWindow(HINSTANCE instance, const cred::AppContext& context);
HWND CreateAppWindow(HINSTANCE instance, const cred::AppContext& context,
                     const WorkspaceOptions& options);
// Compatibility wrapper for existing callers/tests; builds a path-only context.
HWND CreateAppWindow(HINSTANCE instance,
                     const std::filesystem::path& startup_folder = {});
int RunApplication(HINSTANCE instance, int show,
                   const cred::AppContext& context, const WorkspaceOptions& options = {});
int RunApplication(HINSTANCE instance, int show,
                   const std::filesystem::path& startup_folder,
                   const std::filesystem::path& proxy_config = {});
}  // namespace cred::ui
