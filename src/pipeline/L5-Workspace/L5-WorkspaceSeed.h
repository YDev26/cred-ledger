// 工作区创建能力声明：空白个人资料、独立演示副本、功能运行配置分别生成。
// CanCreate 只是当前时刻的预检，真正创建仍需锁与再次验证；失败后不能假定目录毫无变化。
#pragma once
#include <filesystem>
#include <string>

namespace cred::ui {
bool CanCreateCredentialFolder(const std::filesystem::path& destination);
bool CanCreateWorkspace(const std::filesystem::path& workspace);
std::filesystem::path WorkspaceCredentials(const std::filesystem::path& workspace);
bool InitializeWorkspaceFiles(const std::filesystem::path& destination,
                              const std::filesystem::path& executable_directory,std::string& code);
bool CreateCredentialFolder(const std::filesystem::path& destination,
                            const std::filesystem::path& executable_directory,std::string& code);
// 首次体验使用随包虚构数据的独立副本；已有体验数据不覆盖。
bool CreateDemoFolder(const std::filesystem::path& destination,
                      const std::filesystem::path& executable_directory,std::string& code);
// 从已校验凭证夹初始化独立工作区；仅生成不存在的文件，不覆盖人工修改。
bool PrepareWorkspaceFiles(const std::filesystem::path& source,
                           const std::filesystem::path& destination,
                           const std::filesystem::path& executable_directory,
                           std::string& code);
}
