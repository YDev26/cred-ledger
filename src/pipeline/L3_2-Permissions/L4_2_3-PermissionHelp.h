// 权限术语、摘要和 tooltip 的呈现辅助，不实施授权规则。
// 人能读懂的标签不能取代机器的 action/operation 等稳定值。
#pragma once
#include "pipeline/L3_2-Permissions/L4_2_1-Grants.h"
#include <windows.h>
#include <list>
#include <string>

namespace cred::ui {
std::wstring PermissionActionsText(const std::vector<std::string>& actions);
const wchar_t* PermissionConcepts();
// 返回不含秘密的范围说明；真实判定仍需完整 grant/请求/时间和入口策略。
std::wstring DescribePermission(const cred::GrantEvent& event);
void ShowPermissionConcepts(HWND owner);

// Tooltip text stays alive for as long as its owning feature dialog.
// tooltip 控件借用文本地址，list 持有稳定字符串直到所属对话框/tooltip 销毁；不可复制拥有者。
class PermissionTooltips {
public:
    void Add(HWND owner, HWND control, const wchar_t* text);
    ~PermissionTooltips();
    PermissionTooltips() = default;
    PermissionTooltips(const PermissionTooltips&) = delete;
    PermissionTooltips& operator=(const PermissionTooltips&) = delete;
private:
    HWND window_ = nullptr;
    std::list<std::wstring> text_;
};
}
