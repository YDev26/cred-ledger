// 新授权入口的显式主体选择；选择 AI 或人后，调用者进入不同表单/重验流程。
// 主体类型是操作分流，不是对真实身份的认证。
#pragma once
#include <windows.h>
namespace cred::ui {
// None 同时表示尚未选择或取消；调用者不能把它默认转换为上次的主体。
enum class IssuanceSubject { None, Ai, Human };
// 同步模态返回当前明确选择；关闭窗口返回 None，没有写入副作用。
IssuanceSubject ChooseIssuanceSubject(HWND owner);
}
