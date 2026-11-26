// 客户区→逻辑几何→共享 PrimaryPanel→背景和概览绘制。
// 只表达已有摘要，不加载目录、不改变选择、不执行 writer。
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L3_1-Credentials/L4_1_3-FolderLayout.h"

#include <algorithm>
#include <string>
#include "pipeline/L2-Common/L2_3-UiTheme.h"
#include "pipeline/L2-Common/L2_3-WorkspaceUi.h"

namespace cred::ui {
using theme::Box;

// 先统一转换逻辑像素，再计算列表与详情，缩放责任保持一处。
WorkspaceLayout Workspace(HWND hwnd) {
    RECT rc{}; GetClientRect(hwnd, &rc);
    WorkspaceLayout g{};
    g.width = theme::Logical(rc.right); g.height = theme::Logical(rc.bottom);
    g.sidebar = 0;
    g.x = g.sidebar + 28; g.w = std::max(1, g.width - g.x - 28);
    g.table_y = 194;
    const auto panels=PrimaryPanel(g.width,g.height,g.x,g.table_y,58);
    g.table_w=panels.list.right-panels.list.left;g.table_h=panels.list.bottom-panels.list.top;
    g.detail_x=panels.details.left;g.detail_y=panels.details.top;g.detail_w=panels.details.right-panels.details.left;g.detail_h=panels.details.bottom-panels.details.top;
    return g;
}

// 绘制可反复发生；不能把重绘次数解释成读取或保存次数。
void PaintWorkspace(HWND hwnd, const WorkspaceSummary& summary, HDC dc) {
    const auto g = Workspace(hwnd);
    theme::Fill(dc, Box(0, 0, g.width, g.height), theme::Background);
    if (summary.overview) {
        const std::wstring values[] = {std::to_wstring(summary.collections), std::to_wstring(summary.live), std::to_wstring(summary.revisions)};
        const wchar_t* labels[] = {cred::ui::locale::Get(L"ui.collections"), cred::ui::locale::Get(L"ui.active_records"), cred::ui::locale::Get(L"ui.revisions")};
        int card_w = (g.w - 32) / 3;
        for (int i = 0; i < 3; ++i) {
            int x = g.x + i * (card_w + 16);
            theme::Card(dc, Box(x, 112, card_w, 110));
            theme::Text(dc, labels[i], Box(x + 20, 128, card_w - 40, 24), theme::Small(), theme::Muted);
            theme::Text(dc, values[i], Box(x + 20, 162, card_w - 40, 42), theme::Metric(), i == 1 ? theme::Accent : theme::Ink);
        }
        theme::Text(dc, cred::ui::locale::Get(L"ui.collections_aca8b2a1"), Box(g.x, 250, g.w, 32), theme::Strong());
        theme::Text(dc, cred::ui::locale::Get(L"ui.select_a_collection_to_explore_its_records"), Box(g.x, 282, g.w, 24), theme::Small(), theme::Muted);
        const int warning_h = !summary.warnings ? 0 : 104;
        theme::Card(dc, Box(g.x - 1, 323, g.w + 2, std::max(40, g.height - 381 - warning_h)));
    } else {
        theme::Card(dc, Box(g.x - 1, g.table_y - 1, g.table_w + 2, g.table_h + 2));
        theme::Card(dc, Box(g.detail_x, g.detail_y, g.detail_w, g.detail_h));
        theme::Text(dc, cred::ui::locale::Get(L"ui.record_details"), Box(g.detail_x + 16, g.detail_y + 10, g.detail_w - 32, 22), theme::Small(), theme::Muted);
        if (summary.empty) {
            theme::Text(dc, cred::ui::locale::Get(L"ui.select_a_record_to_view_details"), Box(g.detail_x + 16, g.detail_y + 88, g.detail_w - 32, 24), theme::Body(), theme::Muted);
        }
    }
    theme::Fill(dc, Box(g.x, g.height - 42, g.w, 1), theme::Border);
}

}  // namespace cred::ui
