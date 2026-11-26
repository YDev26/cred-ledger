// 保留 GUI 路由使用的命令编号；编号由 WM_COMMAND 的 LOWORD 传递。
// 枚举只描述入口，不能把收到命令本身当作授权或已完成业务操作。
#pragma once

namespace cred::ui {
enum AppCommand : int {
    IDM_EXIT = 5,
    IDM_OPEN_CRED_FOLDER = 10,
    IDM_CRED_FOLDER_BACK = 11,
    IDM_GIT_HELPER = 12,
    IDM_PERMISSIONS = 13,
    IDM_GATEWAY = 14,
};
}  // namespace cred::ui
