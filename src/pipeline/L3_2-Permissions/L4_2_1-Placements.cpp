// 聚合 placement 资料，按凭证和目标设备寻找 present/missing 状态。
// 不迁移或复制秘密，不把其他设备上的登记视作当前设备可用，也不探测真实磁盘。
#include "pipeline/L3_2-Permissions/L4_2_1-Placements.h"
#include "pipeline/L2-Common/L2_2-Platform.h"

namespace cred {
PlacementDecision check_placement(const FolderLoad& load,
                                  const std::string& credential_id,
                                  const std::string& machine) {
    const auto placement_rows = collect_folder_entity(load, "placement");
    const auto* placements = has_folder_entity(load, "placement") ? &placement_rows : nullptr;
    if (!placements) return {true, false, "no_placement", "", "缺少 placement 类型契约"};
    if (credential_id.empty()) return {true, false, "invalid_credential", "", "缺少 credential_id"};
// 调用方未显式给设备时才使用本机名；远程请求应由可信入口传明确设备，不能让请求自行扩大范围。
    const auto device = machine.empty() ? current_machine() : machine;
    bool found = false;
    for (const auto& row : placements->current_rows) {
        if (row.deleted || field_raw(row.obj, "credential_id") != credential_id) continue;
        found = true;
        if (field_raw(row.obj, "device_id") != device) continue;
        const auto state = field_raw(row.obj, "state");
// 只对精确设备的明确状态作结果；未知状态不能按成功处理。
        if (state == "present")
            return {true, true, "placement_usable", field_raw(row.obj, "id"), "凭证在当前设备可用"};
        if (state == "missing")
            return {true, false, "placement_missing", field_raw(row.obj, "id"), "凭证在当前设备缺失"};
    }
    return {true, false, found ? "not_on_machine" : "no_placement", "", "凭证未登记到当前设备"};
}
}  // namespace cred
