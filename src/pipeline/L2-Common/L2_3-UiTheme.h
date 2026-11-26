// 共享主题与 DPI API；Px/Logical 以当前 DpiScope 连接 96-DPI 逻辑单位与实际像素。
// Body 等字体和 Brush 返回缓存借用句柄，不由控件销毁；Box/Move 接收逻辑单位，Text/Fill 的 RECT 已是像素。
#pragma once

#include <windows.h>
#include <string>

namespace cred::ui::theme {

inline constexpr COLORREF Background = RGB(244, 247, 250);
inline constexpr COLORREF Surface = RGB(255, 255, 255);
inline constexpr COLORREF Ink = RGB(27, 42, 58);
inline constexpr COLORREF Muted = RGB(91, 108, 125);
inline constexpr COLORREF Border = RGB(219, 227, 234);
inline constexpr COLORREF Accent = RGB(17, 112, 99);
inline constexpr COLORREF AccentSoft = RGB(229, 244, 239);
inline constexpr COLORREF DangerInk = RGB(163, 38, 38);
inline constexpr COLORREF DangerSoft = RGB(255, 235, 235);
inline constexpr COLORREF Sidebar = RGB(23, 38, 54);
inline constexpr COLORREF SidebarMuted = RGB(173, 191, 207);
inline constexpr COLORREF SidebarSelected = RGB(42, 65, 83);

// 逻辑→像素；使用当前线程 DPI 上下文，调用窗口处理/绘制前用 DpiScope 选对窗口。
int Px(int value);
// 像素→逻辑，用于客户区尺寸参与布局计算；不要把已是逻辑单位的数字再转换。
int Logical(int value);
// Context is restored across nested synchronous messages and modal windows.
int Dpi();
int WindowDpi(HWND window);
// 作用域建立窗口 DPI，保存之前线程上下文；嵌套 SendMessage/模态窗口返回后恢复，禁止拷贝避免重复恢复。
class DpiScope {
public:
    explicit DpiScope(HWND window, UINT message = 0);
    ~DpiScope();
    DpiScope(const DpiScope&) = delete;
    DpiScope& operator=(const DpiScope&) = delete;
private:
    int previous_;
    HWND cleanup_;
};
inline constexpr UINT DpiChanged = WM_APP + 153;
// 尝试启用每监视器模式；已有 awareness 时不降级。返回 false 不一定意味着窗口完全不感知 DPI。
bool EnablePerMonitorDpi();
// 响应 WM_DPICHANGED，刷新子控件度量并安排布局/重绘；suggested 是系统给出的屏幕像素矩形。
void UpdateDpi(HWND window, int dpi, const RECT* suggested = nullptr);
bool DpiUpdating(HWND window);
// Feature layouts use a virtual client when the monitor cannot fit a form.
// RunModal supplies scrollbars so controls retain their minimum logical size.
// 与 GetClientRect 不同：可能扩大为内容声明的虚拟像素客户区，超出真实视口部分由模态宿主滚动。
void ClientRect(HWND window, RECT* rect);
// 仅更新登记过的字体角色；不接管任意外部 HFONT 的释放，也不更换未登记字体。
void RefreshFont(HWND control);
// 以下字体/画刷均借用按 DPI 缓存，调用方只选入 DC，不能 DeleteObject。
HFONT Body();
HFONT Small();
HFONT Heading();
HFONT Hero();
HFONT Metric();
HFONT Strong();
HBRUSH BackgroundBrush();
HBRUSH SurfaceBrush();
HBRUSH SidebarBrush();
void Font(HWND control, HFONT font = nullptr);
// 布局输入全部为逻辑尺寸；最小实际宽高保持正值，窗口不激活且不改变 Z 序。
void Move(HWND control, int x, int y, int width, int height);
// 返回当前 DPI 下的逻辑尺寸；width > 0 时按可用宽度换行，0 测量自然宽度。
SIZE MeasureText(const std::wstring& text, HFONT font, int width = 0);
SIZE MeasureText(HWND control, int width = 0);
RECT Box(int x, int y, int width, int height);
void Fill(HDC dc, RECT rect, COLORREF color);
void Card(HDC dc, RECT rect, COLORREF color = Surface, COLORREF border = Border,int radius = 6,int pen_width = 1);
// rect 使用实际像素，font 由调用者/缓存借用；必要时换行，绘制结束恢复原 DC 字体。
void Text(HDC dc, const std::wstring& text, RECT rect, HFONT font,
          COLORREF color = Ink, UINT flags = DT_LEFT | DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS);
void Button(HWND button, bool primary = false, bool sidebar = false);
void DangerButton(HWND button);
// 只消费按钮的 DRAWITEMSTRUCT，其他类型返回 false 供调用方继续路由；禁用/焦点来自系统 itemState。
bool DrawButton(const DRAWITEMSTRUCT* item);
LRESULT ControlColor(HDC dc, HWND control);

}  // namespace cred::ui::theme
