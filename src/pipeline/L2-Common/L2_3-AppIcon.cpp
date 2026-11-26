// 加载主程序和代理托盘的共享图标，并用 GDI 绘制首页品牌图形。
// LoadImage 的 LR_SHARED 使图标句柄由系统共享；临时画刷/画笔必须恢复到 DC 后再释放。
#include "pipeline/L2-Common/L2_3-AppIcon.h"

#include "resource.h"
#include <iterator>

namespace cred::ui {
namespace {
HICON SharedIcon(int resource,int size) {
    return reinterpret_cast<HICON>(LoadImageW(GetModuleHandleW(nullptr),MAKEINTRESOURCEW(resource),IMAGE_ICON,size,size,LR_SHARED));
}
}
HICON ProxyIcon(int size) {return SharedIcon(IDI_CREDLEDGER_PROXY,size);}
HICON AppIcon(int size) {return SharedIcon(IDI_CREDLEDGER,size);}

void SetAppIcons(WNDCLASSEXW& wc) {
    wc.hIcon = AppIcon(GetSystemMetrics(SM_CXICON));
    wc.hIconSm = AppIcon(GetSystemMetrics(SM_CXSMICON));
}

// rect 使用目标 DC 的像素坐标；x/y 把固定设计坐标映射到该矩形，避免再叠加一次 DPI 缩放。
void DrawAppIcon(HDC dc, RECT rect) {
    // 首页与系统 ICO 共用透明盾牌和凭证页造型，不绘制深色外框。
    const auto x=[&](int value){return rect.left+MulDiv(value-12,rect.right-rect.left,40);};
    const auto y=[&](int value){return rect.top+MulDiv(value-8,rect.bottom-rect.top,50);};
    const auto green=CreateSolidBrush(RGB(17,112,99)),white=CreateSolidBrush(RGB(255,255,255));
    const auto old_pen=SelectObject(dc,GetStockObject(NULL_PEN)),old_brush=SelectObject(dc,green);
    const POINT shield[]={{x(32),y(10)},{x(50),y(17)},{x(50),y(34)},{x(49),y(40)},{x(45),y(46)},{x(39),y(51)},{x(32),y(56)},{x(25),y(51)},{x(19),y(46)},{x(15),y(40)},{x(14),y(34)},{x(14),y(17)}};
    Polygon(dc,shield,static_cast<int>(std::size(shield)));SelectObject(dc,white);
    RoundRect(dc,x(23),y(19),x(41),y(45),x(6)-x(0),y(6)-y(0));SelectObject(dc,green);
    Rectangle(dc,x(27),y(24),x(37),y(26));Rectangle(dc,x(27),y(28),x(33),y(30));
    Ellipse(dc,x(29),y(32),x(35),y(38));Rectangle(dc,x(31),y(36),x(33),y(42));
    SelectObject(dc,old_pen);SelectObject(dc,old_brush);DeleteObject(green);DeleteObject(white);
}
}  // namespace cred::ui
