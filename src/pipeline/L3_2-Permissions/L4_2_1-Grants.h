// CAS（比较预期版本后写入）用于拒绝过期提交；具体比较修订号还是尾事件，以本文件接口为准。
// 授权事件的严格解析、重放及目录聚合入口；与普通资料行的宽松投影分离。
// 加载负责结构/链一致性，不认证当前调用人，也不直接允许任何操作。
#pragma once

#include <filesystem>
#include <string>

#include <nlohmann/json.hpp>

#include "pipeline/L1-Core/L1-GrantEvaluation.h"

namespace cred {
struct FolderLoad;
// 同一流读取验证事件并保留原行，再按设备分区及补空设备文件；不签发新事件，保留目标已有文件。
// 所有源校验完成后才开始播种；多个目标文件仍非事务，写入失败可能留下已创建的分区。
bool seed_grant_partitions(const FolderLoad& load,const std::filesystem::path& source,const std::filesystem::path& directory,std::string& code);

// 文件/目录加载与 JSON/事件链编解码，统一供 GUI、CLI 和代理调用。
// 支持单文件与目录路径；结果拥有值，消费前必须检查 ok，不可把错误当空授权集合。
GrantStore load_grants(const std::filesystem::path& path);
// 目录模式按执行设备分文件；空设备明确归入 unscoped，不推断当前机器。
// 设备 ID 编码决定分区，不推断当前机器；写入 CAS 使用该物理文件尾而非目录汇总尾。
std::filesystem::path grant_partition(const std::filesystem::path& directory, const std::string& node);
std::vector<std::filesystem::path> grant_files(const std::filesystem::path& directory, std::string& error);
GrantStore load_grant_directory(const std::filesystem::path& directory);

// 严格解析单个事件对象；writer/CLI 复用，不复制 schema。
// 输入借用，成功才可使用完整 out；失败后的 out 可能已部分填入，必须丢弃。
bool parse_grant_event(const nlohmann::json& j, GrantEvent& out,
                       std::string& error);
// 序列化为当前凭证授权 schema v1 对象。
nlohmann::ordered_json grant_event_json(const GrantEvent& event);

}  // namespace cred
