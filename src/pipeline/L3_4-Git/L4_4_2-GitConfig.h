// Git helper 的配置读取、预览与实际安装/移除接口；JSONL 保存和 Git 外部配置是不同动作。
// 预览会读目录及运行 Git 查询，但不写 Git 配置；应用/移除才调用 git config 修改明确作用域。
// 计划不应携带 secret；helper 命令只包含将来读取凭证所需的绝对程序/目录路径和稳定 ID。
#pragma once
#include "pipeline/L1-Core/L1-GitTypes.h"

#include <filesystem>
#include <string>
#include <vector>
#include <nlohmann/json.hpp>

namespace cred {
struct FileContract;
struct FolderRow;
struct FolderLoad;
// 初始化缺失的设备草稿／代码托管记录；templates由装配层读取，不让领域层依赖UI资源。
bool seed_git_configs(const FolderLoad& load,const std::filesystem::path& source,const std::filesystem::path& directory,const std::vector<nlohmann::json>& templates);

// 执行要求比草稿更严格：凭证目录/key 必须非空，单仓库作用域还需 repo；仅检查内存字段。
bool validate_git_helper_config(const nlohmann::json& value, std::string& code);
// 允许空业务值保存草稿，但字段类型/id/global 必须正确；true 不表示可安装。
bool validate_git_helper_draft(const nlohmann::json& value, std::string& code);
// 工作区原文件允许多个 helper ID。保存草稿只追加 JSONL，不执行 git config。
std::string save_git_helper_draft(const std::filesystem::path& folder, const FileContract& contract,
                                  const FolderRow* current, const nlohmann::json& value);
// 回放 path 中严格修订并选定 id；拒绝删除记录，成功返回执行 options 与原记录 row。
// repo/folder 相对 JSONL 文件解析，不按当前进程目录；失败输出 code。
bool load_git_helper_config(const std::filesystem::path& path, const std::string& id,
                           GitHelperOptions& options, nlohmann::json& row, std::string& code);

// 校验 key/repo，生成 helper 命令和将执行的 git config 命令。
// 不写配置；secret 只用于校验，不进入 plan/error。
bool BuildGitHelperPlan(const GitHelperOptions& options, GitHelperPlan& plan,
                        std::string& error);

// 写 URL 专属 helper：空值重置 + folder helper。conflict 时需 force。
bool ApplyGitHelper(const GitHelperOptions& options, bool force,
                    std::string& error);

// 删除明确 URL 的专属 helper，不要求 key 仍存在。
bool RemoveGitHelper(const GitHelperOptions& options, std::string& error);

// 将已验证 URL 规约为 origin 专属配置键；无效 URL 返回空串，不返回全局通配键。
std::string GitHelperConfigKey(const std::string& url);

}  // namespace cred
