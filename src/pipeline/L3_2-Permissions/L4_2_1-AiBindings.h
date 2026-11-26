// CAS（比较预期版本后写入）用于拒绝过期提交；具体比较修订号还是尾事件，以本文件接口为准。
// 把 AI 身份、绑定、设备与 placement 解析成待审授权草案，不写真实 grant。
// 草案表示“目录配置能提出什么范围”，不是已授权或已执行；最终签发还须确认后重验和 CAS。
#pragma once

#include <filesystem>
#include <string>
#include <vector>

#include <nlohmann/json.hpp>

namespace cred {

// authority/issuer 默认值是当前工具的历史配置，不证明真实操作者身份；调用入口应显式提供适用值。
struct AiPlanOptions {
    std::filesystem::path folder;
    std::string authority_id = "taishi";
    int authority_epoch = 1;
    std::string issued_by_type = "human";
    std::string issued_by_id = "idn-player";
    std::string now;  // 空=当前 UTC
};

// ok 表示规划过程完成，warnings 记录被跳过的绑定/资源；planned_grants 仍需逐项解析和人工选择。
struct AiPlanResult {
    bool ok = false;
    size_t bindings = 0;
    size_t grants = 0;
    std::vector<nlohmann::ordered_json> planned_grants;
    std::vector<std::string> warnings;
    std::string error;
};

// 只读：把 ai-identities + ai-bindings + placements 展开为草案 grants。
// 不写 live grants；不读取/输出 secret。
AiPlanResult plan_ai_grants(const AiPlanOptions& options);

// GUI 快捷授权：追加 http.request 和 credential_id，保留其他字段/操作/资源。
// 幂等；credential_id 为空时不改 resource_ids。
// 只构造 binding 的新 JSON 值，保留未知字段；调用方负责实际提交及修订冲突。
// 原 operation/resource 列表损坏时保持输入不变，并通过可选 error 输出原因；GUI 必须检查后再保存。
nlohmann::json AddAiHttpPermission(const nlohmann::json& binding,
                                   const std::string& credential_id,std::string* error=nullptr);

}  // namespace cred
