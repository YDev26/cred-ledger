// 为二级窗口实现汇总公共依赖和 UTF-8/宽字符适配，减少重复 include 与局部别名。
// 这是实现辅助头；窗口状态及处理函数仍由各功能持有，不在这里建立共享业务状态。
#pragma once

// 功能窗口的公共声明见 L2_3-FolderDialogs.h；本头只汇总实现依赖，状态与消息处理仍留在各模块。
#include "pipeline/L2-Common/L2_3-FolderDialogs.h"
#include "pipeline/L2-Common/L2_3-UiControls.h"
#include "pipeline/L2-Common/L2_3-UiModal.h"
#include "pipeline/L2-Common/L2_3-UiTheme.h"
#include "pipeline/L2-Common/L2_2-Platform.h"
#include <algorithm>
#include <climits>
#include <vector>
#include <commctrl.h>
#include <windowsx.h>

namespace cred::ui::dialog {
inline std::wstring W(const std::string& text) { return cred::utf8_to_wide(text); }
// 保留原有空项及逗号分隔语义；只供可显示的字符串列表，不用于秘密或机器协议序列化。
inline std::wstring JoinValues(const std::vector<std::string>& values) {
    std::wstring text;
    for (const auto& value : values) {
        if (!text.empty()) text += L", ";
        text += W(value);
    }
    return text;
}
using controls::SetText;
using controls::ReadText;
using controls::AddColumn;
using controls::AddRow;
using controls::ClearList;
using theme::Font;
}
