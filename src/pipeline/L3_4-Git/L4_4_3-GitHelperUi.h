// 选定 Git 配置记录的模态工具：查看计划、确认应用、确认移除，复用正式用例与 GitConfig。
// config_file/record_id 指向实际原记录，不能传设备分组视图的派生键。
// 调用同步完成，不保留外部引用；action=0 只打开，1/2/3 在创建后派发预览/应用/移除。
#pragma once

#include <windows.h>
#include <filesystem>
#include <string>

namespace cred::ui {
// owner 须为有效 UI 窗口；工具会读取配置，实际应用/移除仍显示确认，并在写入前重查修订。
void ShowGitHelperDialog(HWND owner, const std::filesystem::path& config_file, const std::string& record_id,int action=0);
}  // namespace cred::ui
