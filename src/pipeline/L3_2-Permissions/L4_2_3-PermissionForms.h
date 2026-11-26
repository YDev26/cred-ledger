// CAS（比较预期版本后写入）用于拒绝过期提交；具体比较修订号还是尾事件，以本文件接口为准。
// 权限模型列表和人类授权草案表单的外部接口，实际写入由可注入 submit 回调决定。
// 编辑草案与写入授权分开，便于先解释清楚主体、设备、动作、范围和期限。
#pragma once
#include <windows.h>
#include <functional>
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include "pipeline/L3_2-Permissions/L4_2_1-Grants.h"
namespace cred::ui {
// 有限 ceiling 下只能取子集；取消不覆盖 models，空列表在不限语义下不能当作“选零项”。
bool EditGrantModels(HWND owner, const std::vector<std::string>& ceiling,
                     std::vector<std::string>& models);
// 同步回调可补事件 ID 并提交；返回非空错误使表单保留，不把失败输入丢掉。
using HumanGrantSubmit=std::function<std::string(cred::GrantEvent&)>;
// load 在模态期间借用；event 仅在成功接受后交回，最终提交还应重读目录并 CAS。
bool CreateHumanGrantWithSubmit(HWND owner,const cred::FolderLoad& load,const std::string& authority,int epoch,
    const std::string& issuer,cred::GrantEvent& event,const HumanGrantSubmit& submit);
bool CreateHumanGrant(HWND owner, const cred::FolderLoad& load,
                       const std::string& authority, int epoch,
                       const std::string& issuer, cred::GrantEvent& event);
}
