// 用户偏好的值对象与读取快照；这里只保存导航宽度和概念提示，不混入凭证或最近路径。
// Snapshot 同时保留原始 bytes/exists 以供保存时检测外部变化，ok=false 不等于原文件可以覆盖。
#pragma once
#include <string>
namespace cred::ui {
struct UserPreferences {int navigation_width=240;bool show_concepts=true;};
struct UserConfigSnapshot {bool ok=false,exists=false;UserPreferences value;std::string bytes,error;};
}
