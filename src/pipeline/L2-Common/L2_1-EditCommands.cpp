// 把普通记录编辑与受限元数据撤销连接起来，写入仍复用 FolderModel 的 writer。
// 仅允许 name/note/tags/category 等安全字段进入撤销记录；权限、状态和秘密不会回退。
#include "pipeline/L2-Common/L2_1-EditCommands.h"
#include "pipeline/L2-Common/L2_1-FolderRepository.h"
#include "pipeline/L1-Core/L1-Text.h"
#include <algorithm>
#include <limits>

namespace cred {
namespace {
bool Writable(const FileContract& contract) {
    return !contract.read_only_collection && lower_ascii(contract.file) != "grants.jsonl";
}
bool UndoField(const FileContract& contract,const std::string& field) {
    return (field=="name"||field=="note"||field=="tags"||field=="category")&&
        !is_secret_field(contract,field)&&!is_readonly_field(contract,field)&&
        field!=contract.rev_field&&field!=contract.op_field&&field!=contract.updated_ts_field&&field!=contract.state_field&&
        std::find(contract.key_fields.begin(),contract.key_fields.end(),field)==contract.key_fields.end();
}
bool Same(const nlohmann::json& a,const nlohmann::json& b,const std::string& field) {
    return a.contains(field)==b.contains(field)&&(!a.contains(field)||a[field]==b[field]);
}
}
Result<EditApplied> EditCommands::Edit(const std::filesystem::path& folder,
    const FileContract& contract,const FolderRow& current,const nlohmann::json& updated) {
    if(!Writable(contract)||current.deleted||current.rev==std::numeric_limits<int>::max())
        return Err<EditApplied>("edit_unavailable","This record cannot be edited here");
    std::string error;
    if(!append_update(folder,contract,current,updated,error)) return Err<EditApplied>("edit_failed",error);
    Remember(folder,contract,current,updated);
    return Ok(EditApplied{contract.file,current.key,current.rev+1});
}
void EditCommands::Remember(const std::filesystem::path& folder,const FileContract& contract,const FolderRow& current,const nlohmann::json& updated){
    EditUndoEntry entry{folder,contract.file,current.key,current.rev,current.rev+1};
    entry.key_fields=contract.key_fields;entry.rev_field=contract.rev_field;
    entry.op_field=contract.op_field;entry.updated_ts_field=contract.updated_ts_field;
    // Secret key columns cannot be retained even as opaque row keys.
    const bool safe_key=std::none_of(contract.key_fields.begin(),contract.key_fields.end(),
        [&](const auto& field){return is_secret_field(contract,field);});
    if(safe_key) for(const auto* field:{"name","note","tags","category"})
        if(UndoField(contract,field)&&!Same(current.obj,updated,field)) entry.fields.push_back(field);
    if(!entry.fields.empty()) {
        if(history_.size()==20) history_.erase(history_.begin());
        history_.push_back(std::move(entry));
    }
}

// 先锁定目标再重读契约和当前修订，避免用 UI 打开时的旧快照撤销别人的更新。
Result<EditApplied> EditCommands::UndoLast() {
    if(history_.empty()) return Err<EditApplied>("undo_empty","No metadata edit to undo");
    const auto entry=history_.back();
    std::string error;
    FolderWriteSession session;
    if(!session.Acquire(entry.folder/entry.file,error)) return Err<EditApplied>("undo_locked","Record is busy; refresh and retry");
    auto load=CredFolderRepository(entry.folder).Load();
    if(!load) return Err<EditApplied>("undo_unavailable","Folder could not be revalidated");
    auto found=std::find_if(load->files.begin(),load->files.end(),[&](const auto& file){return file.contract.file==entry.file;});
    if(found==load->files.end()||!Writable(found->contract)) return Err<EditApplied>("undo_read_only","Collection is unavailable or read-only");
    const auto& contract=found->contract;
    if(contract.key_fields!=entry.key_fields||contract.rev_field!=entry.rev_field||
        contract.op_field!=entry.op_field||contract.updated_ts_field!=entry.updated_ts_field||
        std::any_of(contract.key_fields.begin(),contract.key_fields.end(),[&](const auto& field){return is_secret_field(contract,field);})||
        std::any_of(entry.fields.begin(),entry.fields.end(),[&](const auto& field){return !UndoField(contract,field);}))
        return Err<EditApplied>("undo_contract_changed","Field policy changed; metadata undo is unavailable");
    const auto current=std::find_if(found->current_rows.begin(),found->current_rows.end(),[&](const auto& row){return row.key==entry.key;});
    if(current==found->current_rows.end()||current->deleted||current->rev!=entry.expected_revision||current->rev==std::numeric_limits<int>::max())
        return Err<EditApplied>("undo_conflict","Record changed since the edit; metadata undo refused");
    const auto before=std::find_if(found->all_rows.begin(),found->all_rows.end(),[&](const auto& row){return row.key==entry.key&&row.rev==entry.before_revision;});
    if(before==found->all_rows.end()) return Err<EditApplied>("undo_history_missing","Original revision is unavailable");
    if(std::count_if(found->all_rows.begin(),found->all_rows.end(),[&](const auto& row){return row.key==entry.key&&row.rev==entry.before_revision;})!=1)
        return Err<EditApplied>("undo_history_ambiguous","Original revision is ambiguous; metadata undo refused");
// 以最新对象为底只恢复允许的字段；不能用整份历史对象覆盖最新秘密与安全配置。
    auto updated=current->obj;
    // Restore only the referenced metadata fields. Latest secrets, state,
    // authorization configuration and all other fields remain from current.
    for(const auto& field:entry.fields) {
        if(before->obj.contains(field)) updated[field]=before->obj[field];
        else updated.erase(field);
    }
    if(!append_update(entry.folder,contract,*current,updated,session,error))
        return Err<EditApplied>("undo_conflict","Record changed or could not be appended; metadata undo refused");
    const auto revision=current->rev+1;
// 只有追加成功才移除撤销项，失败不能伪装成用户已经撤销。
    history_.pop_back();
    // Chained local undos append new revisions rather than returning to an old
    // rev number. Only rebase an earlier command that directly preceded this one.
    for(auto it=history_.rbegin();it!=history_.rend();++it) if(it->folder==entry.folder&&it->file==entry.file&&it->key==entry.key) {
        if(it->expected_revision==entry.before_revision) it->expected_revision=revision;
        break;
    }
    return Ok(EditApplied{entry.file,entry.key,revision});
}
} // namespace cred
