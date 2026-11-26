// 代理配置的本机读写契约：记录快照、业务校验和追加修订在此对外声明。
// 加载不等于可启动；保存不启动进程，也不自动同步登录入口，后两步由 UI/runtime 调度。
// value/snapshot 可能包含路由占位令牌，调用方不得直接展示或记录。
#pragma once
#include <filesystem>
#include <string>
#include <vector>
#include <cstdint>
#include <nlohmann/json.hpp>

namespace cred {
struct FolderLoad;
// 可复用的路由资料候选，仅含稳定引用和模型约束，不含秘密或界面昵称。
// now 由调用者提供UTC秒；结果只表示资料可供编辑，不表示运行授权或端口可用。
struct GatewayRouteChoice {
    std::string key, model_service_id;
    nlohmann::json references;
};
std::vector<GatewayRouteChoice> gateway_route_choices(const FolderLoad& source,int64_t now);
// 只列有效目录快照中的非墓碑配置来源，按路径去重；不猜选、不启动、不验证运行授权。
std::vector<std::filesystem::path> gateway_config_files(const FolderLoad& catalog);
// 从凭证快照派生缺失的多路由初始化配置；不复用新手单路由的更严格候选筛选。
bool seed_gateway_configs(const FolderLoad& load,const std::filesystem::path& source,const std::filesystem::path& directory,const std::filesystem::path& permissions);
// 生命周期默认值只作用于缺失字段；错误类型返回失败，不能把字符串当作布尔值。
struct GatewayLifecycle {
    bool auto_start=false;
    bool stop_on_app_exit=true;
};
// 读取 value 到 policy；入口先重置 policy，成功才可将其当作有效策略。
bool gateway_lifecycle(const nlohmann::json& value,GatewayLifecycle& policy);
// exists 与 ok 分开：文件存在但内容无效仍需保全，不能当作新文件覆盖。
struct GatewayConfig {
    bool ok = false;
    bool exists = false;
    nlohmann::json value;
    std::string snapshot; // Internal CAS bytes; never display or log.
    std::string code;
};
// 读至多 1 MiB，回放严格修订，要求恰好一条未删除当前记录；失败用 code 表示。
GatewayConfig load_gateway_config(const std::filesystem::path& path);
// 返回执行副本：相对路径以 file 所在目录为基准；cred 缺省定位程序旁的 CLI。
// 不回写原记录；配置路径转换的异常由上层处理。
nlohmann::json resolve_gateway_paths(const nlohmann::json& value,const std::filesystem::path& file);
// Fixed error codes only; never includes input values/parse exceptions.
bool validate_gateway_config(const nlohmann::json& value, std::string& code);
// path 须绝对；original 是编辑前原始字节快照。锁定后复查快照、备份并追加修订。
// 成功填 backup/code；失败返回 false，已有备份可能保留供恢复，不作事务回滚承诺。
bool save_gateway_config(const std::filesystem::path& path, const GatewayConfig& original,
                         const nlohmann::json& value, std::filesystem::path& backup, std::string& code);
}
