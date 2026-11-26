// Git 工作区的设备分组展示接口，只改变内存 load，不执行 Git 或写 JSONL。
// source 提供凭证/设备引用名称；每个视图行保留真实 file、id 与修订用于后续重读。
// 历史/草稿/就绪是配置展示状态，不能用“就绪”替代本机执行校验或已安装证明。
#pragma once
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include "pipeline/L2-Common/L2_3-WorkspaceAdapter.h"
namespace cred::ui {
// 按显式 device_id 分组，并为有效设备保留空组；缺设备不猜测归属，原 source 只读借用。
void ProjectGitFolder(cred::FolderLoad& load,const cred::FolderLoad& source);
WorkspaceAdapter GitWorkspaceAdapter(const std::filesystem::path& source);
}
