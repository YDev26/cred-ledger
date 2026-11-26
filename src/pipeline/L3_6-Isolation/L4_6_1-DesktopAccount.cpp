// 受信任管理侧的桌面账号记录适配：校验集合映射、设备/AI 绑定，再选择元数据、显式读秘密或存秘密。
// 此模块管理 JSONL 记录，不创建 Windows 账号或设置 ACL；调用权限与系统隔离仍由管理侧入口保障。
#include "pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.h"
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include "pipeline/L2-Common/L2_1-FolderAudit.h"
#include "pipeline/L2-Common/L2_1-SnapshotQuery.h"
#include <algorithm>
#include <cctype>
#include <set>
#include <memory>

namespace cred {
namespace {
using nlohmann::json;
json failure(const char* code) { return {{"ok", false}, {"code", code}}; }
struct Fields { std::string account="username-1", password="secret-1", device="device_id", ai="ai_identity_id"; };
// 只接受 app/id 契约及不重复的可写平面字段；密码字段必须标为 secret，账号/设备/AI 字段不得伪装秘密映射。
bool mappings(const FileContract& contract, Fields& fields) {
    if (contract.identity!="app" || contract.key_fields!=std::vector<std::string>{"id"}) return false;
    if (contract.ui.contains("desktop_account")) {
        const auto& map=contract.ui["desktop_account"];
        if (!map.is_object() || map.size()!=4) return false;
        for (const auto& entry: {std::make_pair("account",&fields.account), {"password",&fields.password},
                                {"device",&fields.device}, {"ai_identity",&fields.ai}}) {
            if (!map.contains(entry.first) || !map[entry.first].is_string()) return false;
            *entry.second=map[entry.first].get<std::string>();
        }
    }
    std::set<std::string> names;
    for (const auto& field:{fields.account,fields.password,fields.device,fields.ai}) {
        if (field.empty() || field.find_first_of("/*")!=std::string::npos ||
            std::any_of(field.begin(),field.end(),[](unsigned char c){return std::isspace(c)||std::iscntrl(c);}) ||
            field=="id" || field=="v" || field=="entity" || field=="state" || field=="kind" || field=="origin" ||
            field==contract.rev_field || field==contract.op_field || field==contract.updated_ts_field ||
            !names.insert(field).second ||
            is_readonly_field(contract,field)) return false;
    }
    return is_secret_field(contract,fields.password) && !is_secret_field(contract,fields.account) &&
        !is_secret_field(contract,fields.device) && !is_secret_field(contract,fields.ai);
}
bool active_reference(const FolderLoad& load,const std::string& entity,const std::string& id) {
    const auto* row=find_current_row(find_entity_file(load,entity,id),id);
    return row && row_state_active(*row);
}
bool valid_account(const std::string& value) {
    const auto letter=[](unsigned char c){return (c>='A' && c<='Z') || (c>='a' && c<='z');};
    if(value.empty() || value.size()>20 || !letter(value.front()) || value.back()=='.') return false;
    for(unsigned char c:value) if(!letter(c) && !(c>='0' && c<='9') && c!='_' && c!='.' && c!='-') return false;
    return true;
}
json resolve(const DesktopAccountRequest& request,const FolderLoad& load,
             const FolderFile*& file,const FolderRow*& row,Fields& fields) {
    file=find_entity_file(load,"app",request.id);
    // 跨集合的相同 ID（包括墓碑）拒绝；新建必须明确指定已有契约集合。
    size_t matches=0;
    for(const auto& candidate:load.files) for(const auto& item:candidate.current_rows)
        if(field_raw(item.obj,"id")==request.id) ++matches;
    if(matches>1) return failure("account_ambiguous");
    if(!file && matches) return failure("account_entity_mismatch");
    if(!file && !request.file.empty()) file=find_folder_file(load,request.file);
    if(!file) return failure("account_record_missing");
    if((!request.file.empty() && request.file!=file->contract.file) || !mappings(file->contract,fields))
        return failure("account_contract_invalid");
    row=nullptr;
    for(const auto& item:file->current_rows) if(field_raw(item.obj,"id")==request.id) row=&item;
    if(row && (row->deleted || !row_state_active(*row))) return failure("account_inactive");
    if(request.store_secret && !field_raw(row?row->obj:file->contract.defaults,"credential_id").empty())
        return failure("account_secret_reference_conflict");
    if(row) for(const auto& field:{fields.account,fields.password,fields.device,fields.ai})
        if(row->obj.contains(field) && !row->obj[field].is_string()) return failure("account_fields_invalid");
    if(!row && !request.store_secret) return failure("account_record_missing");
    if(!row && (request.file.empty() || request.account.empty() || request.ai_id.empty()))
        return failure("account_creation_fields_missing");
    if(!active_reference(load,"device",request.device)) return failure("account_device_invalid");
    const auto account=row?field_raw(row->obj,fields.account):request.account;
    const auto ai=row?field_raw(row->obj,fields.ai):request.ai_id;
    if(!valid_account(account) || (row && field_raw(row->obj,fields.device)!=request.device) ||
       (!request.account.empty() && account!=request.account) || (!request.ai_id.empty() && ai!=request.ai_id))
        return failure("account_binding_mismatch");
    if(!active_reference(load,"ai-identity",ai)) return failure("account_ai_invalid");
    json result={{"ok",true},{"code","ok"},{"id",request.id},{"account",account},
        {"device_id",request.device},{"ai_identity_id",ai},{"has_password",row&&!field_raw(row->obj,fields.password).empty()},
        {"revision",row?row->rev:0},{"file",file->contract.file}};
    if(request.read_secret) {
        if(!result["has_password"].get<bool>()) return failure("account_password_missing");
        result["password"]=field_raw(row->obj,fields.password);
    }
    return result;
}
// 写操作先解析候选，再持目标文件锁重读引用与修订；不把锁前 resolve 返回的裸指针跨重加载继续使用。
json execute(const DesktopAccountRequest& request) {
    if(request.folder.empty() || request.id.empty() || request.device.empty() ||
       (request.read_secret && request.store_secret) ||
       (request.store_secret && (request.password.empty() || request.password.size()>256 || request.password.find('\0')!=std::string::npos)))
        return failure("account_request_invalid");
    auto load=load_folder(request.folder);
    if(!load.ok) return failure("account_folder_invalid");
    const FolderFile* file=nullptr; const FolderRow* row=nullptr; Fields fields;
    auto result=resolve(request,load,file,row,fields);
    if(!result.value("ok",false) || !request.store_secret) return result;
    if(file->contract.read_only_collection) return failure("account_read_only");
    const auto filename=file->contract.file; const auto revision=row?row->rev:0; const auto before=fields;
    FolderWriteSession session; std::string error;
    if(!session.Acquire(request.folder/filename,error)) return failure("account_locked");
    // 锁后重新解析契约、引用与修订，不让陈旧预览覆盖外部写入。
    load=load_folder(request.folder); fields=Fields{};
    if(!load.ok) return failure("account_folder_invalid");
    result=resolve(request,load,file,row,fields);
    if(!result.value("ok",false) || file->contract.file!=filename || (row?row->rev:0)!=revision || file->contract.read_only_collection ||
       before.account!=fields.account || before.password!=fields.password || before.device!=fields.device || before.ai!=fields.ai)
        return failure("account_changed");
    json value=row?row->obj:file->contract.defaults;
    value["id"]=request.id; value["v"]=file->contract.row_version; value["entity"]="app";
    value[file->contract.state_field]="active"; value["origin"]="desktop-setup";
    if(!row) value["kind"]="device-login";
    value[fields.account]=result["account"]; value[fields.device]=request.device;
    value[fields.ai]=result["ai_identity_id"]; value[fields.password]=request.password;
    if(!row && (!value.contains("name") || field_raw(value,"name").empty())) value["name"]=result["account"];
    if(!(row?append_update(request.folder,file->contract,*row,value,session,error):
             append_create(request.folder,file->contract,value,session,error))) return failure("account_write_failed");
    result["has_password"]=true; result["revision"]=revision+1;
    return result;
}
}
// 秘密读写尝试追加审计元数据，不记录密码；当前 append 的错误不改变已执行结果，不能声称审计失败会回滚写入。
json desktop_account(const DesktopAccountRequest& request) {
    auto result=execute(request);
    if(request.read_secret || request.store_secret) {
        FolderAuditEvent event;
        event.credential_id=request.id; event.ai_id=result.value("ai_identity_id",std::string());
        event.action=request.store_secret?"desktop_account_write":"desktop_account_read";
        event.caller="desktop-setup"; event.result=result.value("ok",false)?"ok":"error";
        event.note=result.value("code",std::string("account_operation_failed"));
        std::string error; append_folder_audit(request.device,event,error);
    }
    return result;
}

// 两个集合先全部校验、按文件名持锁并重读，再追加缺失引用；部分写入失败会保留实际 created 列表。
// 已有对象只允许复用活动且身份正确的记录，绝不恢复墓碑、改绑或补写授权。
json prepare_desktop_references(const std::filesystem::path& folder,const std::string& device,const std::string& ai,bool apply) {
    const auto valid=[](const std::string& id){return !id.empty()&&id.size()<=256&&
        std::none_of(id.begin(),id.end(),[](unsigned char c){return c<32||c==127;});};
    if(folder.empty()||!valid(device)||!valid(ai)||device==ai)return failure("reference_request_invalid");
    auto load=load_folder(folder);
    if(!load.ok)return failure("reference_folder_invalid");
    json result={{"ok",true},{"code",apply?"applied":"planned"},{"proposed",json::array()},
        {"created",json::array()},{"reused",json::array()}};
    std::vector<std::pair<std::string,std::string>> targets;
    const auto inspect=[&]()->const char* {
        targets.clear();result["proposed"]=json::array();result["reused"]=json::array();
        for(const auto& ref:{std::make_pair("device",device),std::make_pair("ai-identity",ai)}) {
            const FolderFile* existing=nullptr;const FolderRow* row=nullptr;int matches=0;
            for(const auto& file:load.files)for(const auto& candidate:file.current_rows)
                if(field_raw(candidate.obj,"id")==ref.second){existing=&file;row=&candidate;++matches;}
            if(matches>1)return "reference_ambiguous";
            if(existing){
                if(existing->contract.identity!=ref.first||existing->contract.key_fields!=std::vector<std::string>{"id"}||
                   (row->obj.contains("entity")&&field_raw(row->obj,"entity")!=ref.first))return "reference_identity_mismatch";
                if(row->deleted||!row_state_active(*row))return "reference_inactive";
                result["reused"].push_back(ref.second);continue;
            }
            const FolderFile* target=nullptr;
            for(const auto& file:load.files)if(file.contract.identity==ref.first&&file.contract.key_fields==std::vector<std::string>{"id"}){
                if(target)return "reference_collection_ambiguous";target=&file;
            }
            if(!target)return "reference_contract_missing";
            if(target->contract.read_only_collection)return "reference_read_only";
            auto candidate=target->contract.defaults;
            candidate["id"]=ref.second;candidate["v"]=target->contract.row_version;candidate["entity"]=ref.first;
            candidate[target->contract.state_field]="active";candidate["name"]=ref.second;candidate["origin"]="desktop-setup";
            // writer 自动添加的修订/时间字段也参与预检，避免要求这些字段的合法契约被误拒。
            candidate[target->contract.rev_field]=1;candidate[target->contract.op_field]="create";
            candidate[target->contract.updated_ts_field]="2000-01-01T00:00:00Z";
            candidate["created_ts"]="2000-01-01T00:00:00Z";candidate["created"]="2000-01-01";
            std::string validation;
            if(!validate_required_fields(target->contract,candidate,validation))return "reference_fields_missing";
            targets.emplace_back(target->contract.file,ref.second);
            result["proposed"].push_back({{"id",ref.second},{"entity",ref.first},{"file",target->contract.file}});
        }
        return nullptr;
    };
    if(const auto error=inspect())return failure(error);
    if(!apply)return result;
    const auto planned=targets;std::vector<std::unique_ptr<FolderWriteSession>> locks;
    auto sorted=targets;std::sort(sorted.begin(),sorted.end());std::string error;
    for(const auto& target:sorted){auto lock=std::make_unique<FolderWriteSession>();
        if(!lock->Acquire(folder/target.first,error))return failure("reference_locked");locks.push_back(std::move(lock));}
    load=load_folder(folder);if(!load.ok)return failure("reference_folder_invalid");
    if(const auto code=inspect())return failure(code);
    if(targets!=planned)return failure("reference_changed");
    for(size_t i=0;i<sorted.size();++i){
        const auto* file=find_folder_file(load,sorted[i].first);auto value=file->contract.defaults;
        value["id"]=sorted[i].second;value["v"]=file->contract.row_version;value["entity"]=file->contract.identity;
        value[file->contract.state_field]="active";value["name"]=sorted[i].second;value["origin"]="desktop-setup";
        if(!append_create(folder,file->contract,value,*locks[i],error)){
            result["ok"]=false;result["code"]="reference_write_failed";return result;
        }
        result["created"].push_back(sorted[i].second);
    }
    FolderAuditEvent event;event.ai_id=ai;event.action="desktop_reference_prepare";event.caller="desktop-setup";
    event.result="ok";event.note="reference_metadata_only";append_folder_audit(device,event,error);
    return result;
}
}
