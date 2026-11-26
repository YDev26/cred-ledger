// 凭证夹视图的布局几何与绘制摘要，不持有凭证或执行命令。
// 尺寸采用主题逻辑像素；HWND/HDC 由当前 UI 调用借用。
#pragma once

#include <windows.h>
#include <cstddef>

namespace cred::ui {
// 共同布局返回列表/详情矩形，不能把逻辑尺寸直接当设备像素。
struct WorkspaceLayout {
    int width, height, sidebar, x, w, table_y, table_w, table_h;
    int detail_x, detail_y, detail_w, detail_h;
};

// 传计数与状态给画图函数，不传整份含秘密快照，避免绘制重复读取业务数据。
struct WorkspaceSummary {
    bool overview = true;
    bool empty = false;
    bool warnings = false;
    size_t collections = 0, live = 0, revisions = 0;
};

WorkspaceLayout Workspace(HWND hwnd);
void PaintWorkspace(HWND hwnd, const WorkspaceSummary& summary, HDC dc);
}  // namespace cred::ui
