// 把实际代理记录转换成设备分组与名称/关联摘要，再叠加 runtime 状态文本。
// 路由数组含 placeholder，投影继续把 routes 标成 secret；不复制出另一份可写业务数据。
// 一份多设备路由可产生多行视图，但每行 file 都指向同一原配置，操作须用原身份定位。
#include "pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.h"
#include "pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.h"
#include "pipeline/L3_2-Permissions/L4_2_1-Grants.h"
#include "pipeline/L2-Common/L2_1-SnapshotQuery.h"
#include "pipeline/L2-Common/L2_3-WorkspaceFields.h"
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L2-Common/L2_2-Platform.h"
#include <map>
#include <set>
#include <algorithm>

namespace cred::ui {
WorkspaceAdapter ProxyWorkspaceAdapter(const std::filesystem::path& source,const std::filesystem::path& grants,ProxyRuntime& runtime){
    WorkspaceAdapter adapter;adapter.source=source;adapter.project=ProjectProxyFolder;
    adapter.present=[&runtime](auto& load){ProjectProxyStatus(load,runtime);};
    adapter.runtime=[&runtime](const auto& path){
        const auto* item=runtime.Find(path);
        return item?WorkspaceRunState{item->running,item->Busy()||item->start_requested,item->owned}:WorkspaceRunState{};
    };
    adapter.edit=[grants](HWND owner,bool create,const WorkspaceEditContext& context){
        if(!create&&(!context.row||context.row->deleted))return WorkspaceEditResult{};
        auto path=create?std::filesystem::path{}:context.directory/context.row->file;
        GatewayEditorContext editor;editor.directory=context.directory;editor.credentials=context.source;editor.grants=grants;
        if(!ShowGatewayEditor(owner,path,editor))return WorkspaceEditResult{};
        return WorkspaceEditResult{true,cred::grant_partition(context.directory,editor.saved_node).filename().u8string(),path.filename().u8string()+":"+editor.saved_id};
    };
    return adapter;
}
namespace {
struct RouteReferences {std::set<std::string> identities,credentials,bindings,modes;};
}
// 先建立有效设备空组，再按各路由 node 收集引用；缺 node 留未归属组，不猜本机。
void ProjectProxyFolder(cred::FolderLoad& load,const cred::FolderLoad& source) {
    std::map<std::string,cred::FolderFile> devices;
    const auto group=[&](const std::string& node,const cred::FileContract& contract)->cred::FolderFile& {
        auto& file=devices[node];
        if(file.contract.file.empty()){
            file.contract=WorkspaceFolderViewContract(contract,"credential_proxy");
            file.contract.file=cred::grant_partition(load.folder,node).filename().u8string();
            file.contract.label=node.empty()?"unscoped.jsonl":node+".jsonl";
            file.contract.identity="id";file.contract.key_fields={"id"};file.contract.read_only_collection=true;
            file.contract.account_field="proxy_name";
            if(std::find(file.contract.secret_fields.begin(),file.contract.secret_fields.end(),"routes")==file.contract.secret_fields.end())file.contract.secret_fields.push_back("routes");
            if(std::find(file.contract.hidden_fields.begin(),file.contract.hidden_fields.end(),"_proxy_status")==file.contract.hidden_fields.end())file.contract.hidden_fields.push_back("_proxy_status");
        }
        return file;
    };
    const auto catalog=cred::collect_folder_entity(source,"device");
    const auto fallback=load.files.empty()?cred::FileContract{}:load.files.front().contract;
    for(const auto& row:catalog.current_rows)if(!row.deleted&&cred::row_state_active(row))group(cred::field_raw(row.obj,"id"),fallback);
    for(const auto& file:load.files)for(const auto& original:file.current_rows){
        std::map<std::string,RouteReferences> references;
        const auto routes=original.obj.find("routes");
        if(routes!=original.obj.end()&&routes->is_array())for(const auto& route:*routes){
            auto& refs=references[cred::field_raw(route,"node")];
            const auto subject=cred::field_raw(route,"subject_id"),credential=cred::field_raw(route,"credential_id");
            if(!subject.empty())refs.identities.insert(subject);
            if(!credential.empty())refs.credentials.insert(credential);
            const auto binding=cred::field_raw(route,"binding_id"),mode=cred::field_raw(route,"mode");
            if(!binding.empty())refs.bindings.insert(binding);
            if(!mode.empty())refs.modes.insert(mode);
        }
        if(references.empty())references[""];
        for(const auto& refs:references){
            auto& target=group(refs.first,file.contract);auto row=original;
// 复合 key 只服务于 UI 唯一行；不能拿它代替 JSONL 中的稳定 id 或修订键。
            row.key=row.file+":"+original.key;
            const auto name=cred::field_raw(row.obj,"name");
            row.obj["proxy_name"]=name.empty()?cred::field_raw(row.obj,"id"):name;
            row.obj["use_identity"]=refs.second.identities;row.obj["bound_credentials"]=refs.second.credentials;
            row.obj["application_instances"]=refs.second.bindings;row.obj["proxy_type"]=refs.second.modes;
            row.obj["listen_address"]=cred::field_raw(row.obj,"listen");
            if(!row.obj.contains("auto_start"))row.obj["auto_start"]=false;
            if(!row.obj.contains("stop_on_app_exit"))row.obj["stop_on_app_exit"]=true;
            row.obj["runtime_status"]=cred::wide_to_utf8(locale::Text(L"ui.proxy_not_observed"));
            row.obj["config_file"]=row.file;row.obj["device_id"]=refs.first;
            for(auto it=row.obj.begin();it!=row.obj.end();++it)if(std::find(target.field_order.begin(),target.field_order.end(),it.key())==target.field_order.end())target.field_order.push_back(it.key());
            target.current_rows.push_back(std::move(row));
            target.all_rows.insert(target.all_rows.end(),file.all_rows.begin(),file.all_rows.end());
        }
    }
    if(devices.empty())group("",fallback);
    load.files.clear();for(auto& entry:devices)load.files.push_back(std::move(entry.second));
}
// 未知或尚未观察不等于 stopped；运行中保存后的 pending_restart 只提示手动重启。
void ProjectProxyStatus(cred::FolderLoad& load,const ProxyRuntime& runtime) {
    for(auto& file:load.files)for(auto& row:file.current_rows){
        const auto* item=runtime.Find(load.folder/row.file);
        const auto key=row.deleted?L"ui.deleted":!item?L"ui.proxy_not_observed":!item->known?L"ui.proxy_unknown":
            item->operation=="Start"&&item->Busy()?L"ui.proxy_starting":item->operation=="Stop"&&item->Busy()?L"ui.proxy_stopping":
            item->running?item->pending_restart?L"ui.proxy_restart_pending":L"ui.proxy_running":L"ui.proxy_stopped";
        row.obj["runtime_status"]=cred::wide_to_utf8(locale::Text(key));
        if(item&&!item->Busy()&&!item->known)row.obj["runtime_status"]=cred::wide_to_utf8(ExplainGateway(item->code));
    }
}
}
