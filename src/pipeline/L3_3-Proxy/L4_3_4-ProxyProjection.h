// 代理工作区的纯展示投影：按设备分组配置，再叠加会话运行事实。
// load 是要替换的内存视图，source 只提供关联名称/设备；不保存 JSONL 或执行代理动作。
// 投影记录必须保留原 file/key 身份，编辑/停止仍回到真正配置和运行实例。
#pragma once
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include "pipeline/L2-Common/L2_3-WorkspaceAdapter.h"
#include "pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h"

namespace cred::ui {
// 左栏是设备文件视图；每行仍持有实际配置文件身份。
// 改变 load.files 成设备分组视图；同一实际代理可出现在多个设备组，不能逐行重复执行。
void ProjectProxyFolder(cred::FolderLoad& load,const cred::FolderLoad& source);
// 只依据 runtime 已观测状态写入展示字段；不联网、不开新状态查询，也不判断授权。
void ProjectProxyStatus(cred::FolderLoad& load,const ProxyRuntime& runtime);
WorkspaceAdapter ProxyWorkspaceAdapter(const std::filesystem::path& source,const std::filesystem::path& grants,ProxyRuntime& runtime);
}
