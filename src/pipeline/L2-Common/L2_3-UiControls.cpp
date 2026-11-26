// Win32 控件的薄呈现适配：创建、主题、文字/列表填充、菜单和显式秘密粘贴。
// 控件由父窗口销毁；本模块管理临时 GDI/菜单资源，不保存领域数据或执行授权。
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L2-Common/L2_3-UiControls.h"

#include <commctrl.h>
#include <algorithm>
#include "pipeline/L2-Common/L2_3-UiTheme.h"

namespace cred::ui::controls {

void ChildLayout::Damage(const RECT& area) {
    UnionRect(&dirty_, &dirty_, &area);
}

void ChildLayout::Place(HWND child, int x, int y, int width, int height, bool visible) {
    if (!child) return;
    RECT previous{};
    GetWindowRect(child, &previous);
    MapWindowPoints(HWND_DESKTOP, parent_, reinterpret_cast<POINT*>(&previous), 2);
    const RECT next{x, y, x + width, y + height};
    const bool shown = (GetWindowLongPtrW(child, GWL_STYLE) & WS_VISIBLE) != 0;
    if (EqualRect(&previous, &next) && shown == visible) return;
    const bool resized=previous.right-previous.left!=width||previous.bottom-previous.top!=height;
    RECT region{};const bool clipped=GetWindowRgnBox(child,&region)!=ERROR;
    UINT flags = SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOREDRAW | SWP_DEFERERASE;
    // 自定义裁剪区变化后，旧片段不能平移到新区外；此类标签由无擦除 WM_PAINT 完整补绘。
    if(resized||!shown||!visible||clipped)flags|=SWP_NOCOPYBITS;
    if (previous.left == x && previous.top == y) flags |= SWP_NOMOVE;
    if (previous.right - previous.left == width && previous.bottom - previous.top == height) flags |= SWP_NOSIZE;
    if (shown != visible) flags |= visible ? SWP_SHOWWINDOW : SWP_HIDEWINDOW;
    placements_.push_back({child, next, flags, resized||shown!=visible});
    if (shown) Damage(previous);
    if (visible) Damage(next);
}

void ChildLayout::Hide(HWND child) {
    if (!child || !(GetWindowLongPtrW(child, GWL_STYLE) & WS_VISIBLE)) return;
    RECT previous{};
    GetWindowRect(child, &previous);
    MapWindowPoints(HWND_DESKTOP, parent_, reinterpret_cast<POINT*>(&previous), 2);
    Place(child, previous.left, previous.top, previous.right - previous.left, previous.bottom - previous.top, false);
}

void ChildLayout::Apply() {
    RECT client{};GetClientRect(parent_, &client);
    if (!placements_.empty()) {
        HDWP batch = BeginDeferWindowPos(static_cast<int>(placements_.size()));
        for (const auto& item : placements_) {
            if (!batch) break;
            const auto& r = item.rect;
            batch = DeferWindowPos(batch, item.child, nullptr, r.left, r.top, r.right-r.left, r.bottom-r.top, item.flags);
        }
        if (!batch || !EndDeferWindowPos(batch)) {
            for (const auto& item : placements_) {
                const auto& r = item.rect;
                SetWindowPos(item.child, nullptr, r.left, r.top, r.right-r.left, r.bottom-r.top, item.flags);
            }
        }
        for(const auto& item:placements_){
            if(!(GetWindowLongPtrW(item.child,GWL_STYLE)&WS_VISIBLE))continue;
            // 平移仍重画以修复裁剪边缘，但不在 WM_PAINT 前单独清空，保留一帧完整内容。
            RedrawWindow(item.child,nullptr,nullptr,RDW_INVALIDATE|RDW_FRAME|RDW_ALLCHILDREN|(item.repaint?RDW_ERASE:RDW_NOERASE));
        }
    }
    // 父背景只清理旧位置，不能连带擦除仍然有效的所有子控件。
    RECT visible{};
    if (IntersectRect(&visible, &client, &dirty_)) {
        RedrawWindow(parent_, &visible, nullptr, RDW_INVALIDATE | RDW_ERASE | RDW_NOCHILDREN | RDW_FRAME);
        // 页眉/页脚不参与平移，但旧行可能经过它们；无擦除补绘这些固定控件，清掉覆盖痕迹。
        for(auto child=GetWindow(parent_,GW_CHILD);child;child=GetWindow(child,GW_HWNDNEXT)){
            if(!(GetWindowLongPtrW(child,GWL_STYLE)&WS_VISIBLE)||std::any_of(placements_.begin(),placements_.end(),[&](const auto& item){return item.child==child;}))continue;
            RECT bounds{},overlap{};GetWindowRect(child,&bounds);MapWindowPoints(HWND_DESKTOP,parent_,reinterpret_cast<POINT*>(&bounds),2);
            if(IntersectRect(&overlap,&visible,&bounds))RedrawWindow(child,nullptr,nullptr,RDW_INVALIDATE|RDW_NOERASE|RDW_ALLCHILDREN);
        }
    }
    placements_.clear();
    SetRectEmpty(&dirty_);
}

int LayoutButtons(HWND parent,const std::vector<int>& ids,int x,int y,int width,int maximum_columns){
    if(ids.empty())return y;
    int natural=1;
    for(const int id:ids)natural=std::max(natural,static_cast<int>(theme::MeasureText(GetDlgItem(parent,id)).cx)+24);
    const int columns=std::max(1,std::min({maximum_columns,static_cast<int>(ids.size()),(width+12)/(natural+12)}));
    const int button_width=std::max(1,(width-(columns-1)*12)/columns);
    for(size_t start=0;start<ids.size();start+=columns){
        int height=56;
        for(size_t i=start;i<std::min(ids.size(),start+columns);++i)height=std::max(height,static_cast<int>(theme::MeasureText(GetDlgItem(parent,ids[i]),std::max(1,button_width-24)).cy)+20);
        for(size_t i=start;i<std::min(ids.size(),start+columns);++i)theme::Move(GetDlgItem(parent,ids[i]),x+static_cast<int>(i-start)*(button_width+12),y,button_width,height);
        y+=height+12;
    }return y;
}

HWND Create(HWND parent, const wchar_t* type, const std::wstring& text,
            int id, DWORD style, DWORD extended_style) {
    theme::DpiScope dpi(parent);
    HWND control = CreateWindowExW(extended_style, type, text.c_str(),
        WS_CHILD | style, 0, 0, 0, 0, parent,
        reinterpret_cast<HMENU>(static_cast<INT_PTR>(id)),
        GetModuleHandleW(nullptr), nullptr);
    theme::Font(control);
    return control;
}

namespace {
LRESULT CALLBACK LabelProc(HWND hwnd,UINT message,WPARAM wp,LPARAM lp,UINT_PTR id,DWORD_PTR) {
    theme::DpiScope dpi(hwnd);
    if(message==WM_PAINT||message==WM_PRINTCLIENT){
        PAINTSTRUCT paint{};HDC dc=message==WM_PAINT?BeginPaint(hwnd,&paint):reinterpret_cast<HDC>(wp);
        RECT area{};GetClientRect(hwnd,&area);
        // 标签沿用父页面的画刷与文字颜色，避免共享布局出现独立白色条带。
        SetTextColor(dc,theme::Ink);
        const auto brush=reinterpret_cast<HBRUSH>(SendMessageW(GetParent(hwnd),WM_CTLCOLORSTATIC,reinterpret_cast<WPARAM>(dc),reinterpret_cast<LPARAM>(hwnd)));
        FillRect(dc,&area,brush?brush:theme::SurfaceBrush());
        DWORD format=theme::Logical(area.bottom)>=48?DT_LEFT|DT_WORDBREAK|DT_NOPREFIX:DT_LEFT|DT_SINGLELINE|DT_VCENTER|DT_NOPREFIX;
        if(format&DT_SINGLELINE){
            const auto style=GetWindowLongPtrW(hwnd,GWL_STYLE);
            if((style&SS_ELLIPSISMASK)==SS_PATHELLIPSIS)format|=DT_PATH_ELLIPSIS;
            else if(style&SS_ELLIPSISMASK)format|=DT_END_ELLIPSIS;
        }
        theme::Text(dc,ReadText(hwnd),area,reinterpret_cast<HFONT>(SendMessageW(hwnd,WM_GETFONT,0,0)),GetTextColor(dc),format);
        if(message==WM_PAINT)EndPaint(hwnd,&paint);return 0;
    }
    if(message==WM_NCDESTROY)RemoveWindowSubclass(hwnd,LabelProc,id);
    return DefSubclassProc(hwnd,message,wp,lp);
}
}
HWND Label(HWND parent, int id, const std::wstring& text, DWORD style) {
    const auto label=Create(parent,L"STATIC",text,id,WS_VISIBLE|SS_LEFT|style);
    SetWindowSubclass(label,LabelProc,181,0);return label;
}

HWND Button(HWND parent, int id, const std::wstring& text, bool primary) {
    HWND button = Create(parent, L"BUTTON", text, id,
        WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON);
    theme::Button(button, primary);
    return button;
}
HWND DangerButton(HWND parent,int id,const std::wstring& text) {
    HWND button=Button(parent,id,text);theme::DangerButton(button);return button;
}

bool DrawToggle(const DRAWITEMSTRUCT* item, bool on) {
    if (!item || item->CtlType != ODT_BUTTON) return false;
    theme::DpiScope dpi(item->hwndItem);
    const bool disabled = (item->itemState & ODS_DISABLED) != 0;
    const auto track_color = disabled ? theme::Border : on ? theme::Accent : RGB(235,241,246);
    const auto ink = disabled || !on ? theme::Muted : theme::Surface;
    theme::Fill(item->hDC, item->rcItem, theme::Surface);
    auto track = item->rcItem;
    InflateRect(&track, -theme::Px(1), -theme::Px(1));
    const int diameter = static_cast<int>(track.bottom - track.top);
    HBRUSH brush = CreateSolidBrush(track_color);
    HPEN pen = CreatePen(PS_SOLID, theme::Px(1), disabled ? theme::Border : on ? theme::Accent : theme::Muted);
    const auto old_brush = SelectObject(item->hDC, brush);
    const auto old_pen = SelectObject(item->hDC, pen);
    RoundRect(item->hDC, track.left, track.top, track.right, track.bottom, diameter, diameter);
    const int inset = theme::Px(6), thumb_size = std::max(1, diameter - 2 * inset);
    const int thumb_x = on ? track.right - inset - thumb_size : track.left + inset;
    HBRUSH thumb = CreateSolidBrush(disabled ? theme::Background : theme::Surface);
    SelectObject(item->hDC, thumb);
    Ellipse(item->hDC, thumb_x, track.top + inset, thumb_x + thumb_size, track.top + inset + thumb_size);
    SelectObject(item->hDC, old_pen);SelectObject(item->hDC, old_brush);
    DeleteObject(thumb);DeleteObject(pen);DeleteObject(brush);
    auto label = track;
    if (on) label.right = thumb_x - theme::Px(2);
    else label.left = thumb_x + thumb_size + theme::Px(2);
    theme::Text(item->hDC, ReadText(item->hwndItem), label, theme::Body(), ink,
        DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
    if ((item->itemState & ODS_FOCUS) && !(item->itemState & ODS_NOFOCUSRECT)) {
        InflateRect(&track, -theme::Px(5), -theme::Px(5));DrawFocusRect(item->hDC, &track);
    }
    return true;
}

void SetText(HWND control, const std::wstring& text) {
    if (control) SetWindowTextW(control, text.c_str());
}

std::wstring ReadText(HWND control) {
    if (!control) return {};
    const int length = GetWindowTextLengthW(control);
    std::wstring text(static_cast<size_t>(length) + 1, L'\0');
    const int copied = GetWindowTextW(control, text.data(), length + 1);
    text.resize(copied);
    return text;
}

void SetChoices(HWND combo, const std::vector<std::wstring>& labels, int selected) {
    SendMessageW(combo, CB_RESETCONTENT, 0, 0);
    for (const auto& label : labels) {
        SendMessageW(combo, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(label.c_str()));
    }
    SendMessageW(combo, CB_SETCURSEL, selected, 0);
}

void AddColumn(HWND list, int index, int width, const std::wstring& text) {
    LVCOLUMNW column{};
    column.mask = LVCF_TEXT | LVCF_WIDTH | LVCF_SUBITEM;
    column.cx = width;
    column.pszText = const_cast<wchar_t*>(text.c_str());
    column.iSubItem = index;
    SendMessageW(list, LVM_INSERTCOLUMNW, index, reinterpret_cast<LPARAM>(&column));
}

void AddRow(HWND list, int row, const std::vector<std::wstring>& cells) {
    if (cells.empty()) return;
    LVITEMW item{};
    item.mask = LVIF_TEXT;
    item.iItem = row;
    item.pszText = const_cast<wchar_t*>(cells[0].c_str());
    SendMessageW(list, LVM_INSERTITEMW, 0, reinterpret_cast<LPARAM>(&item));
    for (size_t i = 1; i < cells.size(); ++i) {
        item.iSubItem = static_cast<int>(i);
        item.pszText = const_cast<wchar_t*>(cells[i].c_str());
        SendMessageW(list, LVM_SETITEMTEXTW, row, reinterpret_cast<LPARAM>(&item));
    }
}

void ClearList(HWND list) {
    if (list) SendMessageW(list, LVM_DELETEALLITEMS, 0, 0);
}

HWND RecordList(HWND parent, int id, DWORD style, DWORD extended) {
    auto list = Create(parent, WC_LISTVIEWW, L"", id,
        WS_VISIBLE | WS_TABSTOP | LVS_REPORT | LVS_SINGLESEL | style);
    ListView_SetExtendedListViewStyle(list,
        LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER | extended);
    return list;
}

int SelectedRecord(HWND list) {
    LVITEMW item{};
    item.mask = LVIF_PARAM;
    item.iItem = ListView_GetNextItem(list, -1, LVNI_SELECTED);
    return item.iItem >= 0 && SendMessageW(list, LVM_GETITEMW, 0,
        reinterpret_cast<LPARAM>(&item)) ? static_cast<int>(item.lParam) : -1;
}

bool SelectRecord(HWND list, int identity) {
    LVFINDINFOW find{};
    find.flags = LVFI_PARAM;
    find.lParam = identity;
    const int row = static_cast<int>(SendMessageW(list, LVM_FINDITEMW, -1,
        reinterpret_cast<LPARAM>(&find)));
    if (row < 0) return false;
    ListView_SetItemState(list, -1, 0, LVIS_SELECTED | LVIS_FOCUSED);
    ListView_SetItemState(list, row, LVIS_SELECTED | LVIS_FOCUSED,
        LVIS_SELECTED | LVIS_FOCUSED);
    ListView_EnsureVisible(list, row, FALSE);
    return true;
}

// 刷新期间临时关闭重绘；lParam 保存数据源 identity，排序/过滤后的可见行号不等于记录身份。
void RenderRecordList(HWND list, const std::vector<RecordListRow>& rows, int preferred) {
    SendMessageW(list, WM_SETREDRAW, FALSE, 0);
    ClearList(list);
    for (size_t row = 0; row < rows.size(); ++row) {
        AddRow(list, static_cast<int>(row), rows[row].cells);
        LVITEMW item{};
        item.mask = LVIF_PARAM;
        item.iItem = static_cast<int>(row);
        item.lParam = rows[row].identity;
        SendMessageW(list, LVM_SETITEMW, 0, reinterpret_cast<LPARAM>(&item));
    }
    if (preferred >= 0) SelectRecord(list, preferred);
    SendMessageW(list, WM_SETREDRAW, TRUE, 0);
    InvalidateRect(list, nullptr, TRUE);
}

// 先确认再读取剪贴板，限制字节数并寻找边界内的终止符；仅替换遮罩编辑框，落盘另走保存。
// 临时明文清零不意味着系统剪贴板或所有控件内部副本已被擦除。
bool PasteSecretFromClipboard(HWND owner, HWND edit) {
    if (!edit || !(GetWindowLongPtrW(edit, GWL_STYLE) & ES_PASSWORD) ||
        !IsWindowEnabled(edit)) return false;
    if (MessageBoxW(owner,
            cred::ui::locale::Get(L"ui.replace_this_secret_from_the_clipboard_changes_are_written_only_when_you"),
            cred::ui::locale::Get(L"ui.paste_secret"), cred::ui::controls::ConfirmWarning) != IDOK) {
        return false;
    }
    std::wstring value;
    bool readable = false;
    if (OpenClipboard(owner)) {
        HANDLE data = GetClipboardData(CF_UNICODETEXT);
        const SIZE_T size = data ? GlobalSize(data) : 0;
        if (size > 0 && size <= 1024 * 1024) {
            const auto* text = static_cast<const wchar_t*>(GlobalLock(data));
            if (text) {
                const size_t capacity = size / sizeof(wchar_t);
                const auto* end = std::find(text, text + capacity, L'\0');
                if (end != text + capacity && end != text) {
                    value.assign(text, end);
                    readable = true;
                }
                GlobalUnlock(data);
            }
        }
        CloseClipboard();
    }
    if (!readable) {
        MessageBoxW(owner, cred::ui::locale::Get(L"ui.clipboard_text_is_unavailable_empty_or_too_large"),
                    cred::ui::locale::Get(L"ui.paste_secret"), MB_OK | MB_ICONWARNING);
        return false;
    }
    SendMessageW(edit, EM_SETPASSWORDCHAR, 0x2022, 0);
    SetText(edit, value);
    SendMessageW(edit, EM_EMPTYUNDOBUFFER, 0, 0);
    SecureZeroMemory(value.data(), value.size() * sizeof(wchar_t));
    return true;
}

UINT PopupMenu(HWND owner, HWND anchor, const std::vector<MenuItem>& items) {
    HMENU menu = CreatePopupMenu();
    if (!menu) return 0;
    for (const auto& item : items) {
        UINT flags = item.command ? MF_STRING : MF_SEPARATOR;
        if (!item.enabled) flags |= MF_GRAYED;
        if (item.checked) flags |= MF_CHECKED;
        AppendMenuW(menu, flags, item.command, item.label.c_str());
    }
    RECT rect{};
    GetWindowRect(anchor, &rect);
    const UINT command = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTALIGN,
        rect.right, rect.bottom + theme::Px(4), 0, owner, nullptr);
    DestroyMenu(menu);
    return command;
}
}  // namespace cred::ui::controls
