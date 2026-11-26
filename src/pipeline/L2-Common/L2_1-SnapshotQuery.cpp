// 把唯一定位、参考标签、列表筛选和安全搜索文字集中复用。
// 查到某行不等于已获访问权；默认 active、墓碑排除和模型等策略仍按调用方明确选择。
#include "pipeline/L2-Common/L2_1-SnapshotQuery.h"

namespace cred {
std::vector<nlohmann::json> workspace_seed_rows(const FolderLoad& load,const std::string& identity){
    std::vector<nlohmann::json> result;
    for(const auto& file:load.files)if(file.contract.identity==identity)for(const auto& row:file.current_rows)
        if(!row.deleted&&(row.state.empty()||row.state=="active"||row.state=="present"))result.push_back(row.obj);
    return result;
}
bool row_state_active(const FolderRow& row) {
    const auto state = field_raw(row.obj, "state");
    return state.empty() || state == "active";
}

// 先对所有当前行判断唯一，再排除墓碑，防止冲突对象因被删除而悄悄选中另一行。
const FolderRow* find_unique_id(const FolderFile* file, const std::string& id, bool& ambiguous) {
    ambiguous = false;
    if (id.empty()) return nullptr;
    const auto* row = find_unique_row(file, ambiguous, [&](const FolderRow& row) {
        return field_raw(row.obj, "id") == id;
    });
    return row && !row->deleted ? row : nullptr;
}

std::string folder_reference_label(const FolderLoad& source,const std::string& identity,const std::string& id) {
    bool ambiguous=false;const auto* file=find_entity_file(source,identity,id);
    const auto* row=find_unique_id(file,id,ambiguous);
    const auto name=row&&is_public_label_field(file->contract,"name")?field_raw(row->obj,"name"):std::string();
    return name.empty()||name==id?id:name+" ("+id+")";
}

std::vector<int> query_folder_rows(const FolderFile& file, const FolderQuery& query) {
    std::vector<int> rows;
    for (size_t i = 0; i < file.current_rows.size(); ++i) {
        const auto& row = file.current_rows[i];
        if (row.deleted && !query.include_deleted) continue;
        if (!query.kind.empty() && field_raw(row.obj, "kind") != query.kind) continue;
        if (!query.expired_before.empty()) {
            const auto expires = field_raw(row.obj, "expires");
            if (expires.empty() || expires >= query.expired_before) continue;
        }
        rows.push_back(static_cast<int>(i));
    }
    return rows;
}

// 搜索语料跳过契约标记的秘密字段；不可把完整 row.dump() 拼进搜索缓存。
std::string folder_search_text(const FolderFile& file, const nlohmann::json& row) {
    std::string text;
    for (const auto& field : derive_detail_fields(file)) {
        if (is_secret_field(file.contract, field)) continue;
        text += field_raw(row, field);
        text.push_back('\n');
    }
    return text;
}

}
