// 加载成功之后的跨集合关系检查，不代替逐行 JSON/修订解析。
// 问题以 severity/file/id/固定说明返回，方便 CLI 统计和 UI 定位；不收集秘密正文。
#pragma once

#include <string>
#include <vector>

#include "pipeline/L2-Common/L2_1-FolderModel.h"

namespace cred {

// 定位字段用于查找问题对象；message 说明哪类引用失效，不应拼接认证材料。
struct FolderCheckIssue {
    std::string severity;  // error|warning
    std::string file;
    std::string id;
    std::string message;
};

struct FolderCheckResult {
    bool ok = false;
    size_t errors = 0;
    size_t warnings = 0;
    std::vector<FolderCheckIssue> issues;
};

// 检查跨文件引用：identity/app/device/credential/ai-binding。
// 不读取/输出 secret。
// 同步借用快照；只报告现有检查覆盖的关系，不宣称完整 schema 或实时 provider 可用。
FolderCheckResult check_folder_references(const FolderLoad& load);

}  // namespace cred
