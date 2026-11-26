// CAS（比较预期版本后写入）用于拒绝过期提交；具体比较修订号还是尾事件，以本文件接口为准。
// 把原事件、重放状态与目录昵称组合成共享主表/详情；投影行不是授权 writer 的输入。
// 展示资料另写 presentation，正式事件保持只读；主体/绑定关联只作资料关联，不证明运行身份。
#include "pipeline/L3_2-Permissions/L4_2_3-PermissionProjection.h"
#include "pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.h"
#include "pipeline/L3_2-Permissions/L4_2_1-Grants.h"
#include "pipeline/L2-Common/L2_1-SnapshotQuery.h"
#include "pipeline/L2-Common/L2_3-WorkspaceFields.h"
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L2-Common/L2_2-Platform.h"
#include "pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h"
#include "pipeline/L2-Common/L2_3-FolderDialogs.h"
#include "pipeline/L2-Common/L2_1-FolderSupport.h"
#include <algorithm>
#include <ctime>

namespace cred::ui {
WorkspaceAdapter PermissionWorkspaceAdapter(const std::filesystem::path& source){
    WorkspaceAdapter adapter;adapter.source=source;
    adapter.visible=[](const FolderRow& row,const WorkspaceViewFilter& filter){return filter.include_history||row.obj.value("_permission_effective",false);};
    adapter.project=[](auto& load,const auto& catalog){ProjectPermissionFolder(load,cred::load_grants(load.folder),catalog,static_cast<int64_t>(std::time(nullptr)));};
    adapter.edit=[](HWND owner,bool create,const WorkspaceEditContext& context){
        const auto id=!create&&context.row?cred::field_raw(context.row->obj,"id"):std::string();
        const auto file=context.collection?context.collection->contract.file:std::string();
        return WorkspaceEditResult{ShowPermissionDialog(owner,context.source,{},id,file),file,{}};
    };
    return adapter;
}
// 按撤销优先，再到期和生效时间给显示状态；grant 判定还包括其他约束。
std::string PermissionState(const cred::Grant& grant, int64_t now) {
    if (grant.has_revoke) return "revoked";
    if (grant.issue.expires_epoch <= now) return "expired";
    if (grant.issue.not_before_epoch > now) return "pending";
    return "active";
}
std::wstring PermissionStatus(const cred::Grant& grant, int64_t now) {
    const auto state=PermissionState(grant,now);
    return locale::Text(state=="revoked"?L"ui.revoked":state=="expired"?L"ui.expired":
        state=="pending"?L"ui.pending_cd1dacf4":grant.issue.expires_epoch-now<=72*3600?
        L"ui.expiring_soon_72h":L"ui.active_402c0317");
}
namespace {
bool Restricted(const cred::FileContract& contract,const std::string& field) {
    return cred::is_secret_field(contract,field)||std::any_of(contract.hidden_fields.begin(),contract.hidden_fields.end(),[&](const auto& key){return cred::field_matches(key,field);});
}
std::string ReferenceLabel(const cred::FileContract& contract,const nlohmann::json& row,const std::string& field,const cred::FolderLoad& source) {
    std::string result;
    for(const auto& target:FileFieldReferences(contract,row,field,source)){if(!result.empty())result+="; ";result+=cred::wide_to_utf8(target.label)+" ("+target.id+")";}
    return result;
}
std::string DeviceLabel(const std::filesystem::path& folder,const std::string& file) {
    if(file=="unscoped.jsonl")return cred::wide_to_utf8(locale::Text(L"ui.permissions_unscoped"));
    if(file.rfind("device-",0)!=0||file.size()<15)return file;
    const auto hex=file.substr(7,file.size()-13);std::string node;
    if(hex.size()%2)return file;
    const auto digit=[](char c){return c>='0'&&c<='9'?c-'0':c>='a'&&c<='f'?c-'a'+10:-1;};
    for(size_t i=0;i<hex.size();i+=2){const int a=digit(hex[i]),b=digit(hex[i+1]);if(a<0||b<0)return file;node+=static_cast<char>(a*16+b);}
    return cred::grant_partition(folder,node).filename().u8string()==file?node+".jsonl":file;
}
}
// 将只读授权事件扩为展示字段；all_rows 保留来源证据，当前显示行不能反向覆盖原事件。
void ProjectPermissionFolder(cred::FolderLoad& load,const cred::GrantStore& grants,
                             const cred::FolderLoad& source,int64_t now) {
    const auto& contract=BuiltinWorkspaceContract("permissions_management");
    const auto notes_path=load.folder/"presentation";
    const auto notes=std::filesystem::exists(notes_path)?cred::load_folder(notes_path):cred::FolderLoad{};
    if(std::filesystem::exists(notes_path)&&!notes.ok)load.warnings.push_back("permission_presentation_unavailable");
    const auto definition=cred::find_folder_file(load,"definition.jsonl");
    const auto presentation=definition?WorkspaceFolderViewContract(definition->contract,"permissions_management"):WorkspaceFolderViewContract(cred::FileContract{},"permissions_management");
    load.files.erase(std::remove_if(load.files.begin(),load.files.end(),[](const auto& file){return file.contract.file=="definition.jsonl";}),load.files.end());
    for(auto& file:load.files){
        auto display=file.contract;if(!display.ui.contains("columns")){display.ui=presentation.ui;for(const auto& label:presentation.field_labels)display.field_labels.try_emplace(label.first,label.second);}
        file.contract=WorkspaceFolderViewContract(display,"permissions_management");
        for(const auto& key:presentation.hidden_fields)if(std::find(file.contract.hidden_fields.begin(),file.contract.hidden_fields.end(),key)==file.contract.hidden_fields.end())file.contract.hidden_fields.push_back(key);
        for(const auto& key:presentation.readonly_fields)if(std::find(file.contract.readonly_fields.begin(),file.contract.readonly_fields.end(),key)==file.contract.readonly_fields.end())file.contract.readonly_fields.push_back(key);
        file.contract.label=DeviceLabel(load.folder,file.contract.file);
        file.contract.read_only_collection=true;
        file.contract.account_field="use_identity";
        const auto raw_fields=file.field_order;file.field_order.clear();
        for(const auto& field:contract.fields)file.contract.field_labels.try_emplace(field.key,cred::wide_to_utf8(field.label.Text()));
        for(const auto& field:contract.fields)if(field.group=="workspace"||field.group=="main_details"){
            file.field_order.push_back(field.key);
            file.contract.field_labels.try_emplace(field.key,cred::wide_to_utf8(field.label.Text()));
        }
        for(const auto& key:raw_fields)if(std::find(file.field_order.begin(),file.field_order.end(),key)==file.field_order.end())file.field_order.push_back(key);
        file.current_rows=file.all_rows;
        for(auto& row:file.current_rows){
            row.obj["_permission_effective"]=false;
            const auto found=std::find_if(grants.grants.begin(),grants.grants.end(),[&](const auto& grant){return grant.issue.id==cred::field_raw(row.obj,"id");});
            const bool valid=grants.ok&&found!=grants.grants.end();
            const bool issue=valid&&cred::field_raw(row.obj,"event_id")==found->issue.event_id;
            const auto& event=row.obj;
            // 仅显示原主体类型，不向授权事件写入新字段。
            row.obj["permission_type"]=cred::field_raw(event,"subject_type");
            const auto subject=cred::field_raw(event,"subject_id"),node=cred::field_raw(event,"execution_node_id"),run=cred::field_raw(event,"run_id");
            row.obj[cred::field_raw(event,"subject_type")=="ai"?"ai_subject":"human_subject"]=subject;
            row.obj["application"]=cred::wide_to_utf8(locale::Text(L"ui.permissions_unassigned"));
            std::vector<std::string> binding_ids;
            if(cred::field_raw(event,"subject_type")=="ai"&&!subject.empty()&&!node.empty()&&!run.empty())
                for(const auto& collection:source.files)if(collection.contract.identity=="ai-binding")
                    for(const auto& binding:collection.current_rows){
                        if(binding.deleted||Restricted(collection.contract,"ai_id")||Restricted(collection.contract,"device_id")||Restricted(collection.contract,"run_id"))continue;
                        const auto id=cred::field_raw(binding.obj,"id");
                        if(cred::find_entity_file(source,"ai-binding",id)!=&collection)continue;
                        if(cred::field_raw(binding.obj,"ai_id")==subject&&cred::field_raw(binding.obj,"device_id")==node&&cred::field_raw(binding.obj,"run_id")==run&&std::find(binding_ids.begin(),binding_ids.end(),id)==binding_ids.end()){
                            binding_ids.push_back(id);row.obj["application-"+std::to_string(binding_ids.size())]=id;
                        }
                    }
            const auto applications=ReferenceLabel(file.contract,row.obj,"application",source);
            if(!applications.empty())row.obj["application"]=applications;
            row.obj["association_status"]=binding_ids.empty()?"未关联 / Unassigned":binding_ids.size()>1?"多个精确匹配；仅配置关联 / Multiple exact matches; inventory only":"精确匹配；仅配置关联 / Exact match; inventory only";
            row.obj["use_identity"]=ReferenceLabel(file.contract,row.obj,cred::field_raw(event,"subject_type")=="ai"?"ai_subject":"human_subject",source);
            if(cred::field_raw(row.obj,"use_identity").empty())row.obj["use_identity"]=subject+" (未解析 / Unresolved)";
            auto credential=ReferenceLabel(file.contract,row.obj,"credential_reference",source);
            if(credential.empty())credential=cred::field_raw(event,"resource_id")+" (未解析 / Unresolved)";
            row.obj["available_credentials"]=valid&&issue&&PermissionState(*found,now)=="active"?credential:std::string();
            row.obj["credential_reference"]=credential;
            row.obj["prerequisites"]=cred::field_raw(row.obj,"use_identity");
            const auto device=ReferenceLabel(file.contract,row.obj,"execution_node_id",source);
            if(!device.empty())row.obj["prerequisites"]=cred::field_raw(row.obj,"prerequisites")+"; "+device;
            row.obj["downstream"]=credential;
            row.obj["permission_status"]=cred::wide_to_utf8(valid?PermissionStatus(*found,now):locale::Text(L"ui.permissions_invalid"));
            row.obj["allowed_actions"]=valid?cred::wide_to_utf8(PermissionActionsText(found->issue.actions)):cred::field_raw(event,"actions");
            row.obj["scope_description"]=valid?cred::wide_to_utf8(DescribePermission(found->issue)):std::string();
            row.obj["configured_models"]=ReferenceLabel(file.contract,row.obj,"configured_models",source);
            row.obj["credential_account"]=ReferenceLabel(file.contract,row.obj,"credential_account",source);
            row.obj["credential_provider"]=ReferenceLabel(file.contract,row.obj,"credential_provider",source);
            if(notes.ok){const auto metadata=cred::find_entity_file(notes,"grant-presentation",cred::field_raw(row.obj,"id"));
                if(const auto record=metadata?cred::find_current_row(metadata,cred::field_raw(row.obj,"id")):nullptr;record&&!record->deleted)
                    for(const auto& member:record->obj.items())if(member.key()=="name"||cred::field_matches("note-*",member.key())||cred::field_matches("documentation_url-*",member.key())){
                        row.obj[member.key()]=member.value();if(std::find(file.field_order.begin(),file.field_order.end(),member.key())==file.field_order.end())file.field_order.push_back(member.key());
                    }
            }
            if(issue&&PermissionState(*found,now)=="active")row.obj["_permission_effective"]=true;
        }
    }
    if(!grants.ok)load.warnings.push_back(grants.error_code+": "+grants.error);
}
// 这里只允许 name/note/documentation_url 等补充说明；仍使用普通资料修订/CAS，不改变权限。
bool EditPermissionPresentation(HWND owner,const std::filesystem::path& directory,const std::string& grant_id) {
    const auto path=directory/"presentation";const auto layout=cred::load_folder(WorkspaceTemplateFolder("permissions_management"));
    const auto definition=cred::find_folder_file(layout,"definition.jsonl");if(!definition||grant_id.empty())return false;
    auto file=*definition;auto& contract=file.contract;contract.file="GrantNotes.jsonl";contract.identity="grant-presentation";contract.row_version=3;contract.read_only_collection=false;
    contract.label="补充展示资料（不改变授权） / Supplemental presentation (no permission change)";contract.key_fields={"id"};
    contract.defaults={{"v",3},{"id",grant_id},{"name",""},{"note-1",""},{"documentation_url-1",""}};
    contract.hidden_fields={"v","entity","op","origin","created","created_ts","updated_ts","rev","state"};contract.readonly_fields={"id"};
    contract.field_labels={{"id","授权标识 / Grant ID"},{"name","自定义昵称 / Custom nickname"},{"note-*","补充备注-* / Supplemental note-*"},{"documentation_url-*","文档链接-* / Documentation link-*"}};
    contract.ui=definition->contract.ui.value("presentation_editor",nlohmann::json::object());
    std::optional<cred::FolderRow> current;
    if(std::filesystem::exists(path)){
        const auto loaded=cred::load_folder(path);if(!loaded.ok)return false;
        if(const auto existing=cred::find_entity_file(loaded,"grant-presentation",grant_id))if(const auto row=cred::find_current_row(existing,grant_id))current=*row;
    }
    file.current_rows.clear();file.all_rows.clear();file.field_order={"id","name","note-1","documentation_url-1"};
    if(current){file.current_rows.push_back(*current);for(const auto& member:current->obj.items())if(std::find(file.field_order.begin(),file.field_order.end(),member.key())==file.field_order.end())file.field_order.push_back(member.key());}
    nlohmann::json result;
    auto fields=ProjectFileFields(BuiltinWorkspaceContract("credential_management"),contract,cred::derive_edit_fields(file,nullptr));
    for(auto& field:fields){field.type="existing";if(field.key=="id")field.access="read_only";}
    return ShowFieldDialog(owner,cred::utf8_to_wide(contract.label),std::move(fields),current?&current->obj:&contract.defaults,result,[&](const auto& candidate){
        // 资料修订沿用普通 JSONL CAS，不写授权事件或约束。
        const auto grants=cred::load_grants(directory);if(!grants.ok||std::none_of(grants.grants.begin(),grants.grants.end(),[&](const auto& grant){return grant.issue.id==grant_id;}))return std::string("grant_unavailable");
        std::string error;std::error_code ec;std::filesystem::create_directories(path,ec);if(ec)return std::string("presentation_directory_unavailable");
        const auto contract_path=path/"folder-contract.jsonl";
        if(!std::filesystem::exists(contract_path)){
            nlohmann::json declaration={{"v",1},{"kind","folder-contract"},{"file",contract.file},{"identity",contract.identity},{"label",contract.label},{"key_fields",contract.key_fields},{"row_version",3},{"hidden_fields",contract.hidden_fields},{"readonly_fields",contract.readonly_fields},{"defaults",contract.defaults},{"field_labels",contract.field_labels},{"ui",contract.ui}};
            if(!cred::write_text_atomic(contract_path,declaration.dump()+"\n",error))return error;
        }
        const bool ok=current?cred::append_update(path,contract,*current,candidate,error):cred::append_create(path,contract,candidate,error);return ok?std::string():error;
    },{},&contract);
}
}
