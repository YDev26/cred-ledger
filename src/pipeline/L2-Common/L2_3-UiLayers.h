// 区分可缓存的页面层与临时模态工具层；这是窗口所有权/焦点规则，不是业务授权。
// ToolLayer 栈为 UI 线程局部状态，按嵌套顺序关闭；owner 原本禁用时不擅自重新启用。
#pragma once
#include <windows.h>
#include <vector>

namespace cred::ui {
// Build the replacement before releasing the old page: creation failure leaves
// a usable view. The parent owns the child HWND's final destruction.
// Replace 先接收已创建的新页面再处理旧页面；preserve 仅隐藏缓存页，最终父窗口销毁子窗口。
class PageLayer {
    HWND window_=nullptr;
public:
    HWND Window() const { return window_; }
    bool Replace(HWND candidate, bool preserve=false, bool show=true) {
        if(!candidate) return false;
        if(candidate==window_) return true;
        const HWND previous=window_;window_=candidate;
        if(IsWindow(previous)) {if(preserve)ShowWindow(previous,SW_HIDE);else DestroyWindow(previous);}
        if(show)ShowWindow(candidate,SW_SHOW);
        return true;
    }
    void Layout(HWND parent) {
        RECT rect{};GetClientRect(parent,&rect);
        if(IsWindow(window_)) MoveWindow(window_,0,0,rect.right,rect.bottom,TRUE);
    }
};
// RAII 范围负责关闭工具、还原原有 owner 启用状态及仍有效的焦点；禁止跨线程操作此栈。
class ToolLayer {
    HWND owner_, focus_, window_=nullptr;
    bool enabled_;
    inline static thread_local std::vector<HWND> stack_;
public:
    explicit ToolLayer(HWND owner,bool embedded=false):owner_(owner),focus_(GetFocus()),
        enabled_(!embedded&&owner&&IsWindowEnabled(owner)) {
        if(enabled_) EnableWindow(owner,FALSE);
    }
    ToolLayer(const ToolLayer&)=delete;
    ~ToolLayer() {
        Close();
        if(enabled_&&IsWindow(owner_)) {
            EnableWindow(owner_,TRUE);SetActiveWindow(owner_);
        }
        if(IsWindow(focus_)&&IsWindowEnabled(focus_)&&IsWindowVisible(focus_)&&
            (focus_==owner_||IsChild(owner_,focus_)))SetFocus(focus_);
    }
    void Attach(HWND window) { window_=window;stack_.push_back(window); }
    void Close() {
        if(!window_) return;
        if(IsWindow(window_)) DestroyWindow(window_);
        if(!stack_.empty()&&stack_.back()==window_) stack_.pop_back();
        window_=nullptr;
    }
    static size_t Depth() { return stack_.size(); }
    static HWND Current() {return stack_.empty()?nullptr:stack_.back();}
};
} // namespace cred::ui
