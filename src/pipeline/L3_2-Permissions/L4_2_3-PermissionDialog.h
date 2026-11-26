// 权限工作区的模态操作入口，可定位绑定/授权/设备分区并执行显式签发或撤销。
// “窗口打开”不授予权限；每次动作仍按确认、重验和现有 writer 提交。
#pragma once
#include <windows.h>
#include <filesystem>
#include <string>

namespace cred::ui {
// Returns whether a binding or grant was changed. All writes use existing writers.
// 只返回该权限对话框当前目录；无关联状态时为空，不能用空值推断默认业务目录。
std::filesystem::path PermissionDialogFolder(HWND dialog);
// true 表示本轮有实际绑定或授权变化，false 包含取消/无变化；输入 ID 是定位提示，非认证凭据。
bool ShowPermissionDialog(HWND owner, const std::filesystem::path& folder,
                          const std::string& binding_id = {},
                          const std::string& grant_id = {},
                          const std::string& partition = {});
}
