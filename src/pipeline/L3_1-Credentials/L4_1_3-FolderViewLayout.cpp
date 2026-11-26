// 从视图状态计算控件位置和概览，布局与命令/数据重载分离。
// 不同工作区按实际工具栏扣除空间，仍复用同一列表/详情几何规则。
#include "pipeline/L3_1-Credentials/L4_1_3-FolderCommands.h"
#include "pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h"
#include "pipeline/L3_1-Credentials/L4_1_3-FolderLayout.h"
#include "pipeline/L2-Common/L2_3-UiTheme.h"
#include "pipeline/L2-Common/L2_3-UiControls.h"
#include <algorithm>

namespace cred::ui::folder {
// 从已加载文件计算计数，WM_PAINT 不读磁盘；权限有效行采用对应投影规则。
void PaintFolder(HWND hwnd, FolderViewState* state, HDC dc) {
    WorkspaceSummary summary;
    summary.overview = state->active_collection == 0;
    summary.empty = state->visible_rows.empty();
    summary.warnings = !state->load.warnings.empty();
    summary.collections = state->overview_files.size();
    for (const int index : state->overview_files) {
        const auto& file=state->load.files[index];
        summary.live += LiveRowCount(file,state->workspace=="permissions_management");
        summary.revisions += file.all_rows.size();
    }
    PaintWorkspace(hwnd, summary, dc);
}

// DpiScope 确立缩放上下文；这里移动窗口，不保存配置、不启动代理。
void LayoutFolder(HWND hwnd, FolderViewState* state) {
    theme::DpiScope dpi(hwnd);
    const auto g = Workspace(hwnd);
    const bool tools=state->workspace!="credential_management";
    const int tool_width=std::max(112,static_cast<int>(theme::MeasureText(state->tool).cx)+24);
    theme::Move(state->title, g.x, 26, g.w-(tools?tool_width+12:0), 36);
    if(tools)theme::Move(state->tool,g.x+g.w-tool_width,26,tool_width,36);
    theme::Move(state->path, g.x, 70, g.w, 24);
    theme::Move(state->status, g.x, g.height - 32, g.w, 24);
    if (state->active_collection == 0) {
        const int warning_h = state->load.warnings.empty() ? 0 : 104;
        theme::Move(state->overview, g.x, 324, g.w, std::max(40, g.height - 382 - warning_h));
        theme::Move(state->warnings, g.x, g.height - 150, g.w, 88);
        const int widths[] = {std::max(180, g.w * 36 / 100), std::max(100, g.w * 24 / 100), g.w * 20 / 100, g.w * 20 / 100 - 20};
        for (int i = 0; i < 4; ++i) ListView_SetColumnWidth(state->overview, i, theme::Px(widths[i]));
    } else {
        const auto* file=ActiveFile(state);
        const bool permission=state->workspace=="permissions_management";
        const bool proxy=state->workspace=="credential_proxy";
        const bool git=state->workspace=="git_assistant";
        const bool editable=file&&(!file->contract.read_only_collection||permission||proxy||git);
        const int more_width=std::max(98,static_cast<int>(theme::MeasureText(state->more).cx)+24);
        theme::Move(state->search, g.x, 112, g.w - (editable?232:16)-more_width, 36);
        if(editable){
            theme::Move(state->add, g.x + g.w - more_width-216, 112, 108, 36);
            theme::Move(state->edit, g.x + g.w - more_width-98, 112, 88, 36);
        }
        theme::Move(state->more, g.x + g.w - more_width, 112, more_width, 36);
        if(permission||git){
            const int history_width=std::max(180,static_cast<int>(theme::MeasureText(controls::ReadText(state->history_filter),theme::Strong()).cx)+24);
            theme::Move(state->history_filter,g.x+g.w-history_width,158,history_width,28);
        }
        if(git){
            theme::Move(state->scope_filter,g.x+110,158,std::max(120,g.w-330),220);
            const int undo=std::max(92,static_cast<int>(theme::MeasureText(controls::ReadText(state->git_undo),theme::Strong()).cx)+24);
            theme::Move(state->search,g.x,112,std::max(80,g.w-more_width-232-undo-8),36);
            theme::Move(state->git_undo,g.x+g.w-more_width-undo-8,112,undo,36);
            theme::Move(state->add,g.x+g.w-more_width-undo-232,112,108,36);
            theme::Move(state->edit,g.x+g.w-more_width-undo-114,112,98,36);
            const int action=(g.table_w-16)/3;
            theme::Move(state->git_preview,g.x,g.table_y,action,30);
            theme::Move(state->git_apply,g.x+action+8,g.table_y,action,30);
            theme::Move(state->git_remove,g.x+(action+8)*2,g.table_y,action,30);
        }
        if(proxy){
            theme::Move(state->proxy_start,g.x+g.w-150,154,150,36);
        }
        theme::Move(state->results, g.x, 162, git?104:permission||proxy?std::max(80,g.table_w-240):g.table_w, 24);
        theme::Move(state->table, g.x, g.table_y+(git?42:0), g.table_w, g.table_h-(git?42:0));
        if(file&&file->contract.ui.value("fit_columns",false))AutoSizeColumns(state);
        theme::Move(state->detail_title, g.detail_x + 16, g.detail_y + 36, g.detail_w - 32, 26);
        if (state->detail_host) {
            theme::Move(state->detail_host, g.detail_x + 4, g.detail_y + 72, g.detail_w - 8, g.detail_h - 78);
            LayoutDetailChildren(state);
        }
    }
    InvalidateRect(hwnd, nullptr, TRUE);
}

}  // namespace cred::ui::folder
