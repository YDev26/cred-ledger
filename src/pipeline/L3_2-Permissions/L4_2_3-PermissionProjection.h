// 把授权重放结果投影到共享资料视图，不把 UI 状态变成请求级授权。
// 补充昵称/说明单独持久化在 presentation 资料，不能修改 grant 的动作、约束或签发事件。
#pragma once
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include "pipeline/L2-Common/L2_3-WorkspaceAdapter.h"
#include "pipeline/L1-Core/L1-GrantTypes.h"
#include <windows.h>

namespace cred::ui {
// 只投影借用快照；不写事件，不把展示状态当成请求授权结果。
// 由撤销/到期/尚未生效生成显示状态；active 仍不证明特定请求满足动作/模型等限制。
std::string PermissionState(const cred::Grant& grant, int64_t now);
std::wstring PermissionStatus(const cred::Grant& grant, int64_t now);
bool EditPermissionPresentation(HWND owner,const std::filesystem::path& directory,const std::string& grant_id);
// 修改传入 load 的显示副本并借用 grants/source；不要把新增展示字段回写授权文件。
void ProjectPermissionFolder(cred::FolderLoad& load, const cred::GrantStore& grants,
                             const cred::FolderLoad& source, int64_t now);
WorkspaceAdapter PermissionWorkspaceAdapter(const std::filesystem::path& source);
}
