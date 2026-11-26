// AppContext 是进程入口与 UI 装配的薄值对象；构造只移动路径，不访问文件。
// 运行时日志／审计路径仍委托同一个平台来源，防止 GUI 和 CLI 各自定义另一套优先级。

#include "pipeline/L2-Common/L2_2-AppContext.h"

#include <utility>

#include "pipeline/L2-Common/L2_2-Platform.h"
#include "pipeline/L2-Common/L2_2-Log.h"

namespace cred {

AppContext::AppContext(std::filesystem::path startup_folder,
                       std::filesystem::path proxy_config)
    : startup_folder(std::move(startup_folder)),
      proxy_config(std::move(proxy_config)) {}

std::filesystem::path AppContext::audit_dir() const {
    return cred_audit_dir();
}

// 运行日志与审计事件是两个文件／契约；这里只派生日志文件名，不打开或创建它。
std::filesystem::path AppContext::log_path() const {
    return DefaultLogPath();
}

}  // namespace cred
