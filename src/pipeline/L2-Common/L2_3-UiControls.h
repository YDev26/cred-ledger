// 共享控件 API；调用方提供真实状态、选项顺序和记录身份，控件层只负责呈现。
// 布局函数使用逻辑尺寸，AddColumn 的宽度由调用者决定是否 Px 转换；不要重复缩放。
#pragma once

#include <windows.h>
#include <string>
#include <vector>

namespace cred::ui::controls {
// 坐标均为父客户区像素。批量移动保留控件像素，平移后不单独擦除内容，改尺寸时完整补绘。
class ChildLayout {
public:
    explicit ChildLayout(HWND parent) : parent_(parent) {}
    void Place(HWND child, int x, int y, int width, int height, bool visible = true);
    void Hide(HWND child);
    void Damage(const RECT& area);
    void Apply();
private:
    struct Placement { HWND child; RECT rect; UINT flags; bool repaint; };
    HWND parent_;
    RECT dirty_{};
    std::vector<Placement> placements_;
};

// Warnings always start on Cancel; Enter alone must not confirm a mutation.
inline constexpr UINT ConfirmWarning = MB_OKCANCEL | MB_ICONWARNING | MB_DEFBUTTON2;

// 在 parent 下创建子控件并设共享字体；返回空 HWND 表示系统创建失败，父窗口树负责最终销毁。
HWND Create(HWND parent, const wchar_t* type, const std::wstring& text,
            int id, DWORD style, DWORD extended_style = 0);
HWND Label(HWND parent, int id, const std::wstring& text = L"",
           DWORD style = 0);
HWND Button(HWND parent, int id, const std::wstring& text, bool primary = false);
HWND DangerButton(HWND parent, int id, const std::wstring& text);
// 状态由调用方提供；轨道与滑块不从显示文字推断运行事实。
bool DrawToggle(const DRAWITEMSTRUCT* item, bool on);
// 空句柄安全忽略；只改显示文字，不触发业务持久化，EN_CHANGE 可能同步到父窗口。
void SetText(HWND control, const std::wstring& text);
// 返回自有字符串，缓冲按控件当前长度分配并以实际复制长度收缩；空句柄返回空串。
std::wstring ReadText(HWND control);
// 只更新显示选项；默认不选择，由调用者保留原有的选择规则。
void SetChoices(HWND combo, const std::vector<std::wstring>& labels, int selected = -1);
// width 是控件所需像素宽度，调用方通常先 theme::Px；文本仅在同步消息调用期间借用。
void AddColumn(HWND list, int index, int width, const std::wstring& text);
// cells 至少一项才插入，第一项为主列；只操作显示，不替调用方附带稳定记录 identity。
void AddRow(HWND list, int row, const std::vector<std::wstring>& cells);
void ClearList(HWND list);
HWND RecordList(HWND parent, int id, DWORD style = 0, DWORD extended = 0);
// identity 来自数据源，cells 是显示字符串；选择/刷新使用 identity 以免筛选后写错原记录。
struct RecordListRow { int identity; std::vector<std::wstring> cells; };
// 身份由数据源索引给出；筛选、排序与刷新不把可见行号误当成记录身份。
void RenderRecordList(HWND list, const std::vector<RecordListRow>& rows, int preferred = -1);
// 取选中项 lParam 身份；没有有效选择返回 -1，调用者不能直接作无符号数组下标。
int SelectedRecord(HWND list);
// 按 lParam 找目标并确保可见；不存在返回 false，不按当前显示行号猜测。
bool SelectRecord(HWND list, int identity);
// 按文字自然宽度选择列数，再按换行高度排布；返回后续内容的起点。
int LayoutButtons(HWND parent,const std::vector<int>& ids,int x,int y,int width,int maximum_columns);
// Confirm before reading clipboard text; keep the target masked. Save is separate.
bool PasteSecretFromClipboard(HWND owner, HWND edit);

struct MenuItem {
    UINT command;
    std::wstring label;
    bool enabled = true;
    bool checked = false;
};
// A zero command inserts a separator. Returns zero when dismissed.
// 菜单只在当前调用中存在并销毁；弹出结果是 command，调用方再决定执行，关闭返回 0。
UINT PopupMenu(HWND owner, HWND anchor, const std::vector<MenuItem>& items);

}  // namespace cred::ui::controls
