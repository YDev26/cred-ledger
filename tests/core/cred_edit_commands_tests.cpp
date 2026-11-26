// 元数据撤销的合成回归：撤销追加新修订，绝不回退秘密、状态或授权。
// CAS 是比较预期修订后写入；外部修改、策略变化、锁忙均必须阻止旧撤销覆盖新内容。
#include "pipeline/L2-Common/L2_1-EditCommands.h"
#include "pipeline/L2-Common/L2_1-FolderRepository.h"
#include "pipeline/L1-Core/L1-Events.h"
#include <windows.h>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <cstdlib>

namespace {
void Check(bool value,const char* message) {
    if(!value){std::cerr<<message<<'\n';std::exit(1);}
}
// 每组拥有独立临时资料；File() 返回值快照，避免把局部加载对象中的行指针带出。
struct Fixture {
    std::filesystem::path folder;
    nlohmann::json policy;
    explicit Fixture(const std::string& tag) {
        folder=std::filesystem::temp_directory_path()/("cred-edit-"+tag+"-"+std::to_string(GetCurrentProcessId()));
        std::filesystem::create_directories(folder);
        policy={{"v",1},{"kind","folder-contract"},{"file","records.jsonl"},{"label","Synthetic"},{"identity","record"},
            {"key_fields",{"id"}},{"secret_fields",{"secret"}},{"readonly_fields",{"rev","updated_ts"}}};
        Policy();
        std::ofstream(folder/"records.jsonl")<<nlohmann::json{{"id","synthetic"},{"rev",1},{"op","create"},
            {"state","active"},{"name","Original"},{"note","Before"},{"secret","SYNTHETIC-OLD-SECRET"}}.dump()<<'\n';
    }
    ~Fixture(){std::error_code ec;std::filesystem::remove_all(folder,ec);}
    void Policy(){std::ofstream(folder/"folder-contract.jsonl")<<policy.dump()<<'\n';}
    cred::FolderFile File() {
        auto load=cred::CredFolderRepository(folder).Load();
        if(!load) std::cerr<<folder.filename().string()<<": "<<load.error().code<<" "<<load.error().message<<'\n';
        Check(static_cast<bool>(load),"Synthetic load failed");
        return load->files.front();
    }
    cred::FolderRow Current(){return File().current_rows.front();}
};
// 同时改变安全元数据与秘密，撤销后只恢复元数据，借此反驳“整行回滚”的错误实现。
void TestUndo() {
    Fixture f("append");cred::EditCommands commands;
    auto before=f.Current();auto updated=before.obj;
    updated["name"]="Changed";updated["note"]=nullptr;updated["tags"]={"synthetic"};updated["secret"]="SYNTHETIC-NEW-SECRET";
    auto result=commands.Edit(f.folder,f.File().contract,before,updated);
    Check(result&&result->revision==2&&commands.Count()==1,"Successful edit must record metadata command");
    Check(commands.Last()->fields.size()==3&&commands.Last()->fields[0]=="name","History must contain only metadata references");
    result=commands.UndoLast();Check(result&&result->revision==3&&commands.Count()==0,"Undo must append a new revision and pop history");
    auto current=f.Current();
    Check(current.obj["name"]=="Original"&&current.obj["note"]=="Before"&&!current.obj.contains("tags"),"Undo must preserve absent/null distinctions");
    Check(current.obj["secret"]=="SYNTHETIC-NEW-SECRET"&&f.File().all_rows.size()==3,"Undo must retain latest secret and all history");
    Check(!commands.UndoLast()&&commands.Count()==0,"Empty undo must not write");
}
// 连续撤销仍追加更大 rev，不把当前版本号倒退到旧历史。
void TestChain() {
    Fixture f("chain");cred::EditCommands commands;
    for(const char* name:{"Second","Third"}) {
        auto current=f.Current();auto updated=current.obj;updated["name"]=name;
        Check(static_cast<bool>(commands.Edit(f.folder,f.File().contract,current,updated)),"Chain edit failed");
    }
    Check(commands.UndoLast()&&f.Current().rev==4&&f.Current().obj["name"]=="Second","First chained undo failed");
    Check(commands.UndoLast()&&f.Current().rev==5&&f.Current().obj["name"]=="Original","Second chained undo must use appended revision");
}
// 先由另一个 writer 改数据，再执行旧撤销；应失败且保留撤销项和最新秘密。
void TestConflicts() {
    Fixture f("conflict");cred::EditCommands commands;auto current=f.Current();auto updated=current.obj;updated["note"]="Edited";
    Check(static_cast<bool>(commands.Edit(f.folder,f.File().contract,current,updated)),"Conflict edit failed");
    current=f.Current();updated=current.obj;updated["secret"]="SYNTHETIC-EXTERNAL-SECRET";
    std::string error;Check(cred::append_update(f.folder,f.File().contract,current,updated,error),"External writer failed");
    const auto rows=f.File().all_rows.size();const auto result=commands.UndoLast();
    Check(!result&&result.error().code=="undo_conflict"&&commands.Count()==1,"Concurrent write must refuse undo and retain history");
    Check(f.File().all_rows.size()==rows&&f.Current().obj["secret"]=="SYNTHETIC-EXTERNAL-SECRET","Refused undo must not write or restore a secret");
    Check(!commands.Edit(f.folder,f.File().contract,current,updated)&&commands.Count()==1,"Failed edit must not create a command");
}
// 编辑后改变字段秘密/只读策略，证明撤销会重验当前契约，不沿用旧授权。
void TestPolicy() {
    Fixture f("policy");cred::EditCommands commands;auto current=f.Current();auto updated=current.obj;updated["note"]="Edited";
    auto contract=f.File().contract;contract.read_only_collection=true;
    Check(!commands.Edit(f.folder,contract,current,updated)&&f.Current().rev==1,"Read-only collection must reject commands");
    contract=f.File().contract;contract.file="Grants.jsonl";
    Check(!commands.Edit(f.folder,contract,current,updated),"Grant command must be excluded regardless of file case");
    Check(static_cast<bool>(commands.Edit(f.folder,f.File().contract,current,updated)),"Policy edit failed");
    f.policy["secret_fields"]={"secret","note"};f.Policy();
    auto result=commands.UndoLast();Check(!result&&result.error().code=="undo_contract_changed"&&f.Current().rev==2,"New secret policy must block metadata restore");
    f.policy["secret_fields"]={"secret"};f.policy["read_only_collection"]=true;f.Policy();
    result=commands.UndoLast();Check(!result&&result.error().code=="undo_read_only","Changed read-only policy must be revalidated");
}
void TestScopeAndBound() {
    Fixture f("scope");cred::EditCommands commands;auto current=f.Current();auto updated=current.obj;
    updated["secret"]="SYNTHETIC-ROTATED";updated["state"]="disabled";
    Check(commands.Edit(f.folder,f.File().contract,current,updated)&&commands.Count()==0,"Secret/state edit must not create undo history");
    for(int i=0;i<25;++i) {
        current=f.Current();updated=current.obj;updated["note"]=std::to_string(i);
        Check(static_cast<bool>(commands.Edit(f.folder,f.File().contract,current,updated)),"Bounded edit failed");
    }
    Check(commands.Count()==20,"Command history must be bounded");
    auto result=commands.UndoLast();Check(result&&f.Current().obj["state"]=="disabled"&&f.Current().obj["secret"]=="SYNTHETIC-ROTATED","Metadata undo must preserve state and secret");
}
// 成功写入只发布失效信号，回调须等 Dispatch；锁忙失败不能发布伪成功刷新。
void TestWriterEventsAndLock() {
    Fixture f("lock");cred::EditCommands commands;int notifications=0;
    auto listener=cred::Changes().Subscribe([&](auto kind){if(kind==cred::ChangeKind::Folder)++notifications;});
    auto current=f.Current();auto updated=current.obj;updated["note"]="Edited";
    Check(commands.Edit(f.folder,f.File().contract,current,updated)&&notifications==0,"Writer must defer subscriber dispatch");
    cred::Changes().Dispatch();Check(notifications==1,"Committed edit must publish invalidation");
    {
        cred::FolderWriteSession lock;std::string error;Check(lock.Acquire(f.folder/"records.jsonl",error),"Synthetic writer lock failed");
        auto result=commands.UndoLast();Check(!result&&result.error().code=="undo_locked","Undo must honor the existing writer lock");
    }
    cred::Changes().Dispatch();Check(notifications==1,"Failed undo must not publish a write event");
    Check(static_cast<bool>(commands.UndoLast()),"Undo must work after lock release");
    cred::Changes().Dispatch();Check(notifications==2,"Appended undo must publish invalidation");
}
// 缺失/重复历史以及随后删除均拒绝撤销，避免用模糊历史复活对象。
void TestHistoryAndDelete() {
    Fixture f("history");cred::EditCommands commands;
    auto before=f.Current();auto updated=before.obj;updated["note"]="Edited";
    Check(static_cast<bool>(commands.Edit(f.folder,f.File().contract,before,updated)),"History edit failed");
    auto current=f.Current();
    std::ofstream(f.folder/"records.jsonl",std::ios::trunc)<<current.obj.dump()<<'\n';
    auto result=commands.UndoLast();Check(!result&&result.error().code=="undo_history_missing"&&f.Current().rev==2,"Missing base revision must refuse undo");
    std::ofstream(f.folder/"records.jsonl",std::ios::trunc)<<before.obj.dump()<<'\n'<<before.obj.dump()<<'\n'<<current.obj.dump()<<'\n';
    result=commands.UndoLast();Check(!result&&result.error().code=="undo_history_ambiguous","Duplicate base revisions must refuse undo");
    std::string error;Check(cred::append_delete(f.folder,f.File().contract,current,error),"Synthetic delete failed");
    result=commands.UndoLast();Check(!result&&result.error().code=="undo_conflict"&&f.Current().deleted,"Undo must not revive a subsequently deleted credential");
}
}
int main() {
    TestUndo();TestChain();TestConflicts();TestPolicy();TestScopeAndBound();TestWriterEventsAndLock();TestHistoryAndDelete();
    std::cout<<"Metadata edit command tests PASS\n";
}
