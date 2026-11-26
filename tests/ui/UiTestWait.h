// UI 合成回归共用的有限等待：反复检查条件，同时派发当前线程消息，让定时器/后台结果能够完成。
// 此辅助不提供真实 I/O 超时保证，也不替代产品消息泵；失败直接结束测试进程。
#pragma once
#include <windows.h>
#include <cstdlib>
#include <iostream>
// GetTickCount64 是单调进程时钟，不受时区/墙钟调整影响；五秒截止用于避免挂死，条件本身不得永久阻塞。
template<class Ready> void WaitUi(Ready ready,const char* message) {
    const auto deadline=GetTickCount64()+5000;
    while(!ready()) {
        if(GetTickCount64()>=deadline) {std::cerr<<message<<'\n';std::exit(1);}
        MSG msg{};
        // 排空消息前先识别 WM_QUIT；重新投递退出码后结束失败测试，不能吞掉退出请求后继续等“成功”。
        while(PeekMessageW(&msg,nullptr,0,0,PM_REMOVE)) {
            if(msg.message==WM_QUIT) {PostQuitMessage(static_cast<int>(msg.wParam));std::exit(1);}
            TranslateMessage(&msg);DispatchMessageW(&msg);
        }
        MsgWaitForMultipleObjects(0,nullptr,FALSE,10,QS_ALLINPUT);
    }
}
// 以过滤/刷新按钮重新启用为读取结束标志；这只是此审计 UI 的协议，不能泛化为所有窗口后台任务完成。
inline void WaitAudit(HWND hwnd) {
    WaitUi([=]{return IsWindowEnabled(GetDlgItem(hwnd,13507))!=FALSE;},"Audit background read timed out");
}
