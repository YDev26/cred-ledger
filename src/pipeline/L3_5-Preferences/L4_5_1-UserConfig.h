// 个人偏好持久化接口；expected 同时是比较基线和成功后更新的快照。
// repair 只允许明确修复损坏格式，不跳过外部字节冲突；默认路径由系统 Known Folder 获取而非当前工作目录。
#pragma once
#include "pipeline/L2-Common/L2_3-UserPreferences.h"
#include "pipeline/L2-Common/L2_3-WorkspaceContract.h"
namespace cred::ui {
UserConfigSnapshot ParseUserPreferences(const std::string& bytes,const std::string& source);
UserConfigSnapshot LoadUserConfig(const std::filesystem::path& path);
bool SaveUserConfig(const std::filesystem::path& path,UserConfigSnapshot& expected,const UserPreferences& value,std::string& error,bool repair=false);
std::filesystem::path DefaultUserConfigPath();
}
