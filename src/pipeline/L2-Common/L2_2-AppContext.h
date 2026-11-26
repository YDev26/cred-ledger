// 进程装配时传递的路径上下文：只保存启动选择，不持有凭证数据或窗口。
// audit_dir／log_path 每次查询配置来源，避免在这里再保存一份可失效的目录缓存。

#pragma once

#include <filesystem>
#include <string>

namespace cred {

// 进程实际使用的启动路径。
struct AppContext {
    // 用户显式提供的初始凭证夹／代理配置；空值由上层导航和初始化流程解释。
    std::filesystem::path startup_folder;
    std::filesystem::path proxy_config;

    AppContext() = default;
    AppContext(std::filesystem::path startup_folder,
               std::filesystem::path proxy_config = {});

    // 读取 Platform 的现行环境／文件优先级；返回路径不代表已创建或已有写权限。
    std::filesystem::path audit_dir() const;
    std::filesystem::path log_path() const;
};

}  // namespace cred
