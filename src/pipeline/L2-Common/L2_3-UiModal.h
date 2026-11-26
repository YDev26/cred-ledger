// 统一启动二级模态窗口；调用方提供窗口过程和状态，宿主负责 owner、键盘导航及滚动。
// width/height/x/y 是屏幕像素，minimum_content_height 是逻辑尺寸；返回 true 表示窗口成功运行而非业务保存成功。
#pragma once

#include <windows.h>
#include <string>

namespace cred::ui {
// 已按字段值自行判定草稿的窗口只由自身处理关闭，其余已登记编辑器沿用宿主的通知判定。
enum class ModalDraftOwner { Host, Dialog };
// 由实际布局声明逻辑内容高度；模态宿主继续负责滚动和焦点可见性。
void SetModalContentHeight(HWND window,int height);
struct ModalGeometry { int width, height, x, y; };
struct ModalOptions {
    ModalGeometry geometry;
    bool dialog_messages=true;
    DWORD extra_style=0;
    int minimum_content_height=0;
    ModalDraftOwner draft_owner=ModalDraftOwner::Host;
    int save_command=0;
    int cancel_command=IDCANCEL;
};
// 只约束屏幕像素边界，不居中、不缩放逻辑内容尺寸。
ModalGeometry ConstrainModalGeometry(ModalGeometry geometry,const RECT& work);
bool RunModal(HWND owner,const wchar_t* class_name,WNDPROC proc,
              const std::wstring& title,void* parameter,const ModalOptions& options);
}  // namespace cred::ui
