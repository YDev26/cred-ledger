// 供主 UI 套件调用的 DPI 专项声明：窗口/宿主动态变化及附加模态工具。
// 检查通过消息合成 DPI 跨越，不能证明真实多屏设备、系统缩放组合或真人焦点行为已验收。
#pragma once
#include <windows.h>
#include "pipeline/L2-Common/L2_1-FolderModel.h"
void TestWindowDpi(HWND window);
void TestDynamicDpi(HWND app);
void TestAdditionalDpiTools(HWND app,const cred::FolderLoad& fixture);
