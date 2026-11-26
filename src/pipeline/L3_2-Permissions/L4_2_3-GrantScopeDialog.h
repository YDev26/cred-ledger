// 对规划 grant 的动作、operation 和模型做人工缩限，不允许超出候选 ceiling。
// 这是编辑候选值的 UI，不写授权文件、不判断真实路由是否可访问。
#pragma once

#include <windows.h>

#include "pipeline/L3_2-Permissions/L4_2_1-Grants.h"
#include "pipeline/L3_2-Permissions/L4_2_1-RouteReadiness.h"

namespace cred::ui {

// Edit a planned grant's actions/operations/models within the candidate ceiling.
// Returns false without changing selected when cancelled or invalid.
// ceiling 同步借用，selected 仅在确认且合法时替换；取消/错误返回 false 并保留调用者原选择。
bool EditGrantScope(HWND owner, const cred::GrantEvent& ceiling,
                    cred::GrantEvent& selected,const cred::RouteRequirement& route = {});

}  // namespace cred::ui
