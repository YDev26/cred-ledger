// 每个工作区拥有的一小段非持久化元数据撤销历史。
// 记录旧/新修订号和字段名，撤销时回磁盘重新找旧值，而不是在内存保留旧秘密副本。
#pragma once
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include "pipeline/L1-Core/L1-Result.h"

namespace cred {
// expected_revision 是下一次撤销允许看到的当前修订；before_revision 是读取旧元数据的历史定位。
struct EditUndoEntry {
    std::filesystem::path folder;
    std::string file, key;
    int before_revision=0, expected_revision=0;
    std::vector<std::string> fields;
    std::vector<std::string> key_fields;
    std::string rev_field,op_field,updated_ts_field;
};
struct EditApplied {std::string file,key;int revision=0;};

// Per-workspace, bounded, nonpersistent command history. Entries contain only
// revision references and metadata field names, never old/new JSON or secrets.
class EditCommands {
public:
    Result<EditApplied> Edit(const std::filesystem::path& folder,
        const FileContract& contract,const FolderRow& current,const nlohmann::json& updated);
// 撤销会追加新修订，不会删除历史或把 rev 倒退；锁忙/冲突时保留撤销项供用户处理。
    Result<EditApplied> UndoLast();
    void Remember(const std::filesystem::path& folder,const FileContract& contract,const FolderRow& current,const nlohmann::json& updated);
    const EditUndoEntry* Last() const {return history_.empty()?nullptr:&history_.back();}
    size_t Count() const {return history_.size();}
private:
    std::vector<EditUndoEntry> history_;
};
} // namespace cred
