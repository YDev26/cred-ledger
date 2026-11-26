// Git 功能的值对象契约：Options 描述请求目标，Plan 描述预览。
// 这些结构不执行 git、不证明 URL 或路径合法；校验和副作用由 Git 用例与适配器承担。
#pragma once
#include <filesystem>
#include <string>
#include <vector>
namespace cred {
// folder 是资料来源，repo/global 决定配置作用域；key/url 是定位输入，不能当作 shell 片段执行。
struct GitHelperOptions {
    std::filesystem::path folder,repo;
    bool global=false;
    std::string key,url;
};
// existing_values 与 conflict 用于人工确认覆盖风险；预览命令不代表已经应用。
struct GitHelperPlan {
    std::string url,helper_command,config_key;
    std::vector<std::string> existing_values,config_commands;
    bool conflict=false;
    std::string error;
};
}
