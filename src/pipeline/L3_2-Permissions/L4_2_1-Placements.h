// 检查某凭证在目标设备的登记状态，不检查真实文件是否存在或秘密是否可用。
// 当前实现缺少 placement 契约/登记均拒绝；该结果只是完整授权管线的一项前置条件。
#pragma once

#include <string>

#include "pipeline/L2-Common/L2_1-FolderModel.h"

namespace cred {

// enforce/allowed 是本项策略结果，code 定位原因；allowed=true 不等于 grant 已允许。
struct PlacementDecision {
    bool enforce = false;
    bool allowed = true;
    std::string code;
    std::string placement_id;
    std::string message;
};

// 按传入设备（空时取当前机器）与 present/missing 状态判断，缺少登记不放行。
// machine 非空时精确匹配，空时按实现取当前机器名；借用快照，不写登记。
PlacementDecision check_placement(const FolderLoad& load,
                                  const std::string& credential_id,
                                  const std::string& machine);

}  // namespace cred
