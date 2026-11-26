// 将 Git 配置历史组织为设备视图，并填名称、作用域、凭证名称及草稿状态。
// 复合 row.key 只保证 UI 不同原文件/修订不冲突；真实写入仍定位原记录。
// _ready 只检配置字段，函数不检查真实 Git 安装、凭证授权或仓库存在，不产生外部副作用。
#include "pipeline/L3_4-Git/L4_4_3-GitProjection.h"
#include "pipeline/L2-Common/L2_3-FolderDialogs.h"
#include "pipeline/L3_4-Git/L4_4_2-GitConfig.h"
#include "pipeline/L2-Common/L2_1-SnapshotQuery.h"
#include "pipeline/L2-Common/L2_3-WorkspaceFields.h"
#include "pipeline/L2-Common/L2_3-WorkspaceContract.h"
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L2-Common/L2_2-Platform.h"
#include "pipeline/L3_2-Permissions/L4_2_1-Grants.h"
#include <map>
#include <algorithm>
namespace cred::ui {
WorkspaceAdapter GitWorkspaceAdapter(const std::filesystem::path& source){
    WorkspaceAdapter adapter;adapter.source=source;adapter.project=ProjectGitFolder;
    adapter.visible=[](const FolderRow& row,const WorkspaceViewFilter& filter){
        if(!filter.include_history&&!row.obj.value("_git_current",false))return false;
        return filter.scope_selection==0||row.obj.value("_git_global",false)==(filter.scope_selection==1);
    };
    adapter.edit=[](HWND owner,bool create,const WorkspaceEditContext& context){
        const auto* active=context.collection;if(!active)return WorkspaceEditResult{};
        cred::FolderFile file;cred::FolderRow before;
        if(create){
            const auto load=cred::load_folder(context.directory);if(!load.ok||load.files.empty())return WorkspaceEditResult{};
            file=load.files.front();file.contract.file="helpers-"+active->contract.file;
            if(!active->current_rows.empty())if(const auto* existing=cred::find_folder_file(load,active->current_rows.front().file))file=*existing;
            file.contract.defaults["device_id"]=active->contract.defaults.value("device_id",std::string());
            file.contract.readonly_fields.push_back("device_id");
        }else if(!context.row||!context.row->current||!context.resolve||!context.resolve(file,before)||before.deleted)return WorkspaceEditResult{};
        nlohmann::json result;
        const bool saved=ShowRecordDialog(owner,file,file.contract,create?nullptr:&before.obj,result,[&](const auto& value){
            const auto error=context.writer?context.writer(file.contract,create?nullptr:&before,value):std::string("writer_unavailable");
            if(error.empty()&&!create&&context.remember)context.remember(file.contract,before,value);
            return error;
        },"git_assistant");
        return saved?WorkspaceEditResult{true,active->contract.file,create?std::string():before.file+":"+before.key+":"+std::to_string(before.rev+1)}:WorkspaceEditResult{};
    };
    return adapter;
}
// 按记录明确 device_id 建组，历史也可显示；设备目录仅补空组，不把无归属记录移到当前机。
void ProjectGitFolder(cred::FolderLoad& load,const cred::FolderLoad& source){
    std::map<std::string,cred::FolderFile> devices;
    const auto group=[&](const std::string& device,const cred::FileContract& declaration)->cred::FolderFile&{
        auto& file=devices[device];if(file.contract.file.empty()){
            file.contract=WorkspaceFolderViewContract(declaration,"git_assistant");
            file.contract.file=cred::grant_partition(load.folder,device).filename().u8string();
            file.contract.label=device.empty()?"unscoped.jsonl":device+".jsonl";
            file.contract.identity="id";file.contract.key_fields={"id"};file.contract.read_only_collection=true;
            file.contract.account_field="git_name";
            for(const auto& field:{"_git_current","_git_global","_git_ready"})if(std::find(file.contract.hidden_fields.begin(),file.contract.hidden_fields.end(),field)==file.contract.hidden_fields.end())file.contract.hidden_fields.push_back(field);
            file.contract.defaults["device_id"]=device;
            file.field_order=cred::derive_table_fields(file);
        }return file;
    };
    for(const auto& file:load.files)for(const auto& original:file.all_rows){
        auto row=original;auto& target=group(cred::field_raw(row.obj,"device_id"),file.contract);
// 把 file+原 key+rev 编成视图定位键；不改变持久化 JSONL 的原 id 和修订。
        row.key=row.file+":"+original.key+":"+std::to_string(row.rev);
        const auto name=cred::field_raw(row.obj,"name");row.obj["git_name"]=name.empty()?cred::field_raw(row.obj,"id"):name;
        const auto scope=row.obj.find("global");const bool global=scope!=row.obj.end()&&scope->is_boolean()&&scope->get<bool>();
// ready 是保存配置的静态执行字段完整性，仍须在用户点击应用时重新读取和验证凭证/仓库。
        row.obj["_git_global"]=global;std::string error;row.obj["_git_ready"]=cred::validate_git_helper_config(original.obj,error);
        row.obj["git_scope"]=cred::wide_to_utf8(locale::Text(scope==row.obj.end()||!scope->is_boolean()?L"ui.git_invalid_scope":global?L"ui.git_user_global":L"ui.git_single_repository"));
        row.obj["git_repository"]=global?"—":cred::field_raw(row.obj,"repo");
        row.obj["git_credential"]=cred::folder_reference_label(source,"credential",cred::field_raw(row.obj,"key"));
        row.obj["prerequisites"]=cred::field_raw(row.obj,"git_credential");
        const auto device=cred::field_raw(row.obj,"device_id");
        if(!device.empty())row.obj["prerequisites"]=cred::field_raw(row.obj,"prerequisites")+(cred::field_raw(row.obj,"prerequisites").empty()?"":"; ")+cred::folder_reference_label(source,"device",device);
        row.obj["downstream"]=global?std::string():cred::field_raw(row.obj,"repo");
        row.obj["git_status"]=cred::wide_to_utf8(locale::Text(row.deleted?L"ui.deleted":!row.current?L"ui.git_configuration_history":row.obj["_git_ready"].get<bool>()?L"ui.git_configuration_ready":L"ui.git_configuration_draft"));
        row.obj["_git_current"]=row.current&&!row.deleted&&cred::row_state_active(row);
        for(auto it=row.obj.begin();it!=row.obj.end();++it)if(std::find(target.field_order.begin(),target.field_order.end(),it.key())==target.field_order.end())target.field_order.push_back(it.key());
        target.current_rows.push_back(std::move(row));target.all_rows.push_back(original);
    }
    const auto declaration=load.files.empty()?cred::FileContract{}:load.files.front().contract;
    const auto catalog=cred::collect_folder_entity(source,"device");
    for(const auto& row:catalog.current_rows)if(!row.deleted&&cred::row_state_active(row))group(cred::field_raw(row.obj,"id"),declaration);
    if(devices.empty())group("",declaration);load.files.clear();for(auto& item:devices)load.files.push_back(std::move(item.second));
}
}
