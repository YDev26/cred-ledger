// 提供请求审计的模态只读入口；path/filter 是初始选择，不自动扫描整机日志。
// 浏览和脱敏导出由实现管理，调用者无需持有对话框状态。
#pragma once
#include <windows.h>
#include <filesystem>
#include <string>
namespace cred::ui {
void ShowRequestAuditDialog(HWND owner,const std::filesystem::path& path={},const std::string& filter={});
}
