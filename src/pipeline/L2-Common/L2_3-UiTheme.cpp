// 共享颜色、按 DPI 缓存的 GDI 资源与自绘按钮实现；业务状态由调用方传入或窗口属性表达。
// 缓存拥有字体/画刷，绘图函数只借用；临时选入 DC 的对象先还原再删除，避免悬挂 GDI 句柄。
#include "pipeline/L2-Common/L2_3-UiTheme.h"

#include <algorithm>
#include <commctrl.h>
#include <map>
#include <memory>

namespace cred::ui::theme {
namespace {
struct Resources {
    int dpi = 96;
    HFONT body{}, small{}, heading{}, hero{}, metric{}, strong{};
    HBRUSH background{}, surface{}, sidebar{};
    explicit Resources(int value) : dpi(value) {
        auto font = [this](int height, int weight) {
            return CreateFontW(-MulDiv(height, dpi, 96), 0, 0, 0, weight,
                FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH,
                L"Microsoft YaHei UI");
        };
        body = font(14, FW_NORMAL); small = font(12, FW_NORMAL);
        strong = font(14, FW_SEMIBOLD); heading = font(25, FW_SEMIBOLD);
        hero = font(36, FW_SEMIBOLD); metric = font(30, FW_SEMIBOLD);
        background = CreateSolidBrush(Background);
        surface = CreateSolidBrush(Surface); sidebar = CreateSolidBrush(Sidebar);
    }
    ~Resources() {
        for (HFONT font : {body, small, strong, heading, hero, metric}) DeleteObject(font);
        DeleteObject(background); DeleteObject(surface); DeleteObject(sidebar);
    }
};
int SystemDpi() {
    static const int dpi=[] { HDC dc=GetDC(nullptr);const int value=dc?GetDeviceCaps(dc,LOGPIXELSX):96;
        if(dc)ReleaseDC(nullptr,dc);return value>0?value:96;}();return dpi;
}
thread_local int current_dpi=0;
std::map<int,std::unique_ptr<Resources>>& Cache() {
    static std::map<int,std::unique_ptr<Resources>> cache;return cache;
}
Resources& R() {
    const int dpi=Dpi();auto& resource=Cache()[dpi];if(!resource)resource=std::make_unique<Resources>(dpi);return *resource;
}
enum class FontRole { Body=1,Small,Heading,Hero,Metric,Strong };
HFONT RoleFont(FontRole role) {
    switch(role){case FontRole::Small:return Small();case FontRole::Heading:return Heading();
    case FontRole::Hero:return Hero();case FontRole::Metric:return Metric();case FontRole::Strong:return Strong();default:return Body();}
}

SIZE Measure(HDC dc, const std::wstring& text, HFONT font, int width = 0) {
    const auto previous = SelectObject(dc, font);
    RECT area{0, 0, width > 0 ? width : 32767, 0};
    DrawTextW(dc, text.c_str(), static_cast<int>(text.size()), &area,
        DT_CALCRECT | DT_NOPREFIX | (width > 0 ? DT_WORDBREAK : 0));
    SelectObject(dc, previous);
    return {area.right - area.left, area.bottom - area.top};
}

LRESULT CALLBACK ButtonProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp,
                            UINT_PTR id, DWORD_PTR) {
    if(msg==BM_SETSTYLE) {
        // 对话框导航只刷新自绘外观，不恢复原生按钮或先擦出浅色背景。
        if(lp)InvalidateRect(hwnd,nullptr,FALSE);
        return 0;
    }
    if(msg==WM_ERASEBKGND){
        RECT area{};GetClientRect(hwnd,&area);
        FillRect(reinterpret_cast<HDC>(wp),&area,GetPropW(hwnd,L"CredSidebar")?SidebarBrush():BackgroundBrush());
        return 1;
    }
    if(msg==WM_GETDLGCODE)return DLGC_BUTTON |
        (GetPropW(hwnd,L"CredPrimary")?DLGC_DEFPUSHBUTTON:DLGC_UNDEFPUSHBUTTON);
    if (msg == WM_MOUSEMOVE) {
        if (!GetPropW(hwnd, L"CredHover")) {
            SetPropW(hwnd, L"CredHover", reinterpret_cast<HANDLE>(1));
            TRACKMOUSEEVENT track{sizeof(track), TME_LEAVE, hwnd, 0};
            TrackMouseEvent(&track); InvalidateRect(hwnd, nullptr, FALSE);
        }
    } else if (msg == WM_MOUSELEAVE) {
        RemovePropW(hwnd, L"CredHover"); InvalidateRect(hwnd, nullptr, FALSE);
    } else if (msg == WM_NCDESTROY) {
        RemovePropW(hwnd, L"CredHover"); RemovePropW(hwnd, L"CredPrimary");
        RemovePropW(hwnd, L"CredSidebar");
            RemovePropW(hwnd, L"CredDanger"); RemovePropW(hwnd, L"CredCurrent");
        RemoveWindowSubclass(hwnd, ButtonProc, id);
    }
    return DefSubclassProc(hwnd, msg, wp, lp);
}
}  // namespace

int Dpi() {return current_dpi?current_dpi:SystemDpi();}
int WindowDpi(HWND window) {
    for(HWND item=window;item;item=(GetWindowLongPtrW(item,GWL_STYLE)&WS_CHILD)?GetParent(item):nullptr)
        if(const auto dpi=reinterpret_cast<INT_PTR>(GetPropW(item,L"CredWindowDpi")))return static_cast<int>(dpi);
    using GetDpi=UINT(WINAPI*)(HWND);
    static const auto get=reinterpret_cast<GetDpi>(GetProcAddress(GetModuleHandleW(L"user32.dll"),"GetDpiForWindow"));
    const auto dpi=get&&window?get(window):0;return dpi?static_cast<int>(dpi):Dpi();
}
// 同步窗口消息可嵌套，线程局部 DPI 必须按作用域恢复；WM_NCDESTROY 顺便移除该窗口的 DPI 属性。
DpiScope::DpiScope(HWND window,UINT message):previous_(current_dpi),cleanup_(message==WM_NCDESTROY?window:nullptr) {
    current_dpi=WindowDpi(window);
    // GetDpiForWindow already reports the NEW value during WM_DPICHANGED.
    // Record the initial value while creating the top-level window so the
    // first real crossing still has the previous DPI for control metrics.
    if(window&&!(GetWindowLongPtrW(window,GWL_STYLE)&WS_CHILD)&&message!=WM_NCDESTROY&&
       !GetPropW(window,L"CredWindowDpi"))
        SetPropW(window,L"CredWindowDpi",reinterpret_cast<HANDLE>(static_cast<INT_PTR>(current_dpi)));
}
DpiScope::~DpiScope(){if(cleanup_)RemovePropW(cleanup_,L"CredWindowDpi");current_dpi=previous_;}
int Px(int value) { return MulDiv(value, Dpi(), 96); }
int Logical(int value) { return MulDiv(value, 96, Dpi()); }
HFONT Body() { return R().body; }
HFONT Small() { return R().small; }
HFONT Heading() { return R().heading; }
HFONT Hero() { return R().hero; }
HFONT Metric() { return R().metric; }
HFONT Strong() { return R().strong; }
HBRUSH BackgroundBrush() { return R().background; }
HBRUSH SurfaceBrush() { return R().surface; }
HBRUSH SidebarBrush() { return R().sidebar; }
// 记录字体角色而非固定 HFONT，让跨屏后按新 DPI 换同角色字体；外部自有字体不被缓存接管。
void Font(HWND control, HFONT font) {
    if(!control)return;
    DpiScope dpi(control);
    font=font?font:Body();
    int role=0;
    for(const auto& entry:Cache()) {
        const auto& r=*entry.second;
        const HFONT fonts[]={r.body,r.small,r.heading,r.hero,r.metric,r.strong};
        for(int i=0;i<6;++i)if(font==fonts[i])role=i+1;
    }
    if(role){SetPropW(control,L"CredFontRole",reinterpret_cast<HANDLE>(static_cast<INT_PTR>(role)));font=RoleFont(static_cast<FontRole>(role));}
    else RemovePropW(control,L"CredFontRole");
    SendMessageW(control,WM_SETFONT,reinterpret_cast<WPARAM>(font),TRUE);
}
void RefreshFont(HWND control) {
    DpiScope dpi(control);
    const auto role=reinterpret_cast<INT_PTR>(GetPropW(control,L"CredFontRole"));
    if(role)SendMessageW(control,WM_SETFONT,reinterpret_cast<WPARAM>(RoleFont(static_cast<FontRole>(role))),FALSE);
}
// 输入是逻辑坐标，内部统一转像素并和父客户区坐标比较；矩形未变不触发额外重绘。
void Move(HWND control, int x, int y, int width, int height) {
    if (!control) return;
    const int left=Px(x),top=Px(y),w=Px(std::max(1,width)),h=Px(std::max(1,height));
    RECT previous{};const RECT next{left,top,left+w,top+h};
    if(GetWindowRect(control,&previous)){
        if(GetWindowLongPtrW(control,GWL_STYLE)&WS_CHILD)
            MapWindowPoints(HWND_DESKTOP,GetParent(control),reinterpret_cast<POINT*>(&previous),2);
        if(EqualRect(&previous,&next))return;
    }
    // 位置未变时不制造重绘；实际移动仍禁用旧客户区像素复制。
    SetWindowPos(control, nullptr, left, top, w, h,
                 SWP_NOZORDER | SWP_NOACTIVATE | SWP_NOCOPYBITS);
}
SIZE MeasureText(const std::wstring& text, HFONT font, int width) {
    const auto dc = GetDC(nullptr);
    if (!dc) return {};
    const auto size = Measure(dc, text, font ? font : Body(), width > 0 ? Px(width) : 0);
    ReleaseDC(nullptr, dc);
    return {(size.cx * 96 + Dpi() - 1) / Dpi(), (size.cy * 96 + Dpi() - 1) / Dpi()};
}
SIZE MeasureText(HWND control, int width) {
    if (!control) return {};
    DpiScope dpi(control);
    std::wstring text(static_cast<size_t>(GetWindowTextLengthW(control)) + 1, L'\0');
    text.resize(GetWindowTextW(control, text.data(), static_cast<int>(text.size())));
    return MeasureText(text, reinterpret_cast<HFONT>(SendMessageW(control, WM_GETFONT, 0, 0)), width);
}
RECT Box(int x, int y, int width, int height) {
    return {Px(x), Px(y), Px(x + width), Px(y + height)};
}
void Fill(HDC dc, RECT rect, COLORREF color) {
    HBRUSH brush = CreateSolidBrush(color); FillRect(dc, &rect, brush); DeleteObject(brush);
}
void Card(HDC dc, RECT rect, COLORREF color, COLORREF border,int radius,int pen_width) {
    HBRUSH brush = CreateSolidBrush(color);
    HPEN pen = CreatePen(PS_SOLID, pen_width, border);
    auto old_brush = SelectObject(dc, brush); auto old_pen = SelectObject(dc, pen);
    RoundRect(dc, rect.left, rect.top, rect.right, rect.bottom, Px(radius*2), Px(radius*2));
    SelectObject(dc, old_brush); SelectObject(dc, old_pen);
    DeleteObject(brush); DeleteObject(pen);
}
void Text(HDC dc,const std::wstring& text,RECT rect,HFONT font,COLORREF color,UINT flags){
    auto old=SelectObject(dc,font);SetBkMode(dc,TRANSPARENT);SetTextColor(dc,color);
    const auto width=std::max(1,static_cast<int>(rect.right-rect.left));
    if(text.find(L'\n')!=std::wstring::npos||((flags&DT_SINGLELINE)&&Measure(dc,text,font).cx>width)){
        const auto height=Measure(dc,text,font,width).cy;
        if((flags&DT_VCENTER)&&height<rect.bottom-rect.top)rect.top+=(rect.bottom-rect.top-height)/2;
        flags=(flags&~(DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS))|DT_WORDBREAK;
    }
    DrawTextW(dc,text.c_str(),-1,&rect,flags);
    SelectObject(dc,old);
}
void Button(HWND button, bool primary, bool sidebar) {
    if (!button) return;
    LONG_PTR style = GetWindowLongPtrW(button, GWL_STYLE);
    SetWindowLongPtrW(button, GWL_STYLE, (style & ~BS_TYPEMASK) | BS_OWNERDRAW | WS_TABSTOP);
    if (primary) SetPropW(button, L"CredPrimary", reinterpret_cast<HANDLE>(1));
    if (sidebar) SetPropW(button, L"CredSidebar", reinterpret_cast<HANDLE>(1));
    // The control was created as BS_PUSHBUTTON. Ask Windows to recalculate the
    // button frame now so the first paint uses owner-draw, not the standard
    // button's stale background/label.
    SetWindowPos(button, nullptr, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE |
                     SWP_FRAMECHANGED);
    InvalidateRect(button, nullptr, TRUE);
    SetWindowSubclass(button, ButtonProc, 1, 0); Font(button);
}
void DangerButton(HWND button) {
    if(!button)return;
    SetPropW(button,L"CredDanger",reinterpret_cast<HANDLE>(1));
    InvalidateRect(button,nullptr,TRUE);
}
bool DrawButton(const DRAWITEMSTRUCT* item) {
    if (!item || item->CtlType != ODT_BUTTON) return false;
    DpiScope dpi(item->hwndItem);
    const bool primary = GetPropW(item->hwndItem, L"CredPrimary") != nullptr;
    const bool sidebar = GetPropW(item->hwndItem, L"CredSidebar") != nullptr;
    const bool danger = GetPropW(item->hwndItem, L"CredDanger") != nullptr;
    const bool hover = GetPropW(item->hwndItem, L"CredHover") != nullptr;
    const bool disabled = (item->itemState & ODS_DISABLED) != 0;
    const bool pressed = (item->itemState & ODS_SELECTED) != 0;
    COLORREF bg = disabled ? Background : primary ? Accent : Surface;
    if (!disabled && (hover || pressed)) bg = primary ? RGB(10, 87, 78) : AccentSoft;
    if (sidebar) bg = hover || pressed || GetPropW(item->hwndItem,L"CredCurrent") ? SidebarSelected : Sidebar;
    if(danger&&!disabled)bg=hover||pressed?DangerSoft:Surface;
    HIGHCONTRASTW contrast{sizeof(contrast)};
    const bool high_contrast=SystemParametersInfoW(SPI_GETHIGHCONTRAST,sizeof(contrast),&contrast,0)&&
        (contrast.dwFlags&HCF_HIGHCONTRASTON);
    if(high_contrast)bg=GetSysColor(pressed?COLOR_HIGHLIGHT:COLOR_BTNFACE);
    Fill(item->hDC, item->rcItem, sidebar ? Sidebar : Background);
    RECT rect = item->rcItem;
    Card(item->hDC, rect, bg, high_contrast?GetSysColor(COLOR_BTNTEXT):danger&&!disabled?DangerInk:sidebar?SidebarSelected:Border);
    wchar_t label[256]{}; GetWindowTextW(item->hwndItem, label, 256);
    const auto ink=high_contrast?GetSysColor(disabled?COLOR_GRAYTEXT:pressed?COLOR_HIGHLIGHTTEXT:COLOR_BTNTEXT):
        disabled?Muted:danger?DangerInk:primary||sidebar?Surface:Ink;
    InflateRect(&rect,-Px(4),0);
    Text(item->hDC, label, rect, Strong(), ink,
         sidebar ? DT_CENTER | DT_WORDBREAK | DT_NOPREFIX : DT_CENTER | DT_SINGLELINE | DT_VCENTER);
    if ((item->itemState & ODS_FOCUS) && !(item->itemState & ODS_NOFOCUSRECT)) {
        InflateRect(&rect, -Px(4), -Px(4)); DrawFocusRect(item->hDC, &rect);
    }
    return true;
}
LRESULT ControlColor(HDC dc, HWND control) {
    SetTextColor(dc, IsWindowEnabled(control) ? Ink : Muted);
    SetBkColor(dc, Surface); SetBkMode(dc, OPAQUE);
    return reinterpret_cast<LRESULT>(SurfaceBrush());
}
}  // namespace cred::ui::theme
