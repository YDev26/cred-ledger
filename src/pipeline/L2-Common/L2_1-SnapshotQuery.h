// 面向已加载快照的只读定位和列表过滤，不做额外磁盘读取。
// 返回行指针和下标均借用输入的容器布局，重载后必须重新按稳定 ID 查询。
#pragma once
#include "pipeline/L2-Common/L2_1-FolderModel.h"

namespace cred {
// 沿用行对象中的 state 语义；墓碑策略由调用方单独处理。
bool row_state_active(const FolderRow& row);
// 只匹配非墓碑的 id 字段；空 id 拒绝，歧义显式返回。
const FolderRow* find_unique_id(const FolderFile* file, const std::string& id, bool& ambiguous);
std::string folder_reference_label(const FolderLoad& source,const std::string& identity,const std::string& id);

struct FolderQuery {
    bool include_deleted = false;
    std::string kind, expired_before;
};
// 只投影调用方持有的快照；索引/指针不延长快照寿命。
std::vector<int> query_folder_rows(const FolderFile& file, const FolderQuery& query = {});
std::string folder_search_text(const FolderFile& file, const nlohmann::json& row);
// 初始化模板保留既有状态策略：非墓碑且空状态／active／present；不代表可执行授权。
std::vector<nlohmann::json> workspace_seed_rows(const FolderLoad& load,const std::string& identity);

// 唯一性扫描共用；匹配字段、墓碑和状态策略仍由具体用例决定。
// 唯一匹配是基础能力；墓碑/state 的含义由 Matches 或调用者决定，不能偷偷统一成一套规则。
template<class Matches>
const FolderRow* find_unique_row(const FolderFile* file, bool& ambiguous, Matches matches) {
    ambiguous = false;
    const FolderRow* found = nullptr;
    if (file) for (const auto& row : file->current_rows) {
        if (!matches(row)) continue;
        if (found) { ambiguous = true; return nullptr; }
        found = &row;
    }
    return found;
}
}
