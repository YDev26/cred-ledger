// 实现代理 JSONL 的严格回放、保存前校验与带锁的修订追加。
// 读取保留原字节作 CAS；执行路径解析只产生副本，写入继续复用 L2 writer。
// 这里检查配置结构和普通路由，不执行授权判定或向上游发送网络请求。
#include "pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.h"
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include "pipeline/L2-Common/L2_1-FolderSupport.h"
#include "pipeline/L2-Common/L2_1-NetworkView.h"
#include "pipeline/L2-Common/L2_1-SnapshotQuery.h"
#include "pipeline/L1-Core/L1-ModelPolicy.h"
#include "pipeline/L1-Core/L1-Utc.h"
#include "pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.h"
#include <algorithm>
#include <fstream>
#include <set>
#include <windows.h>
#include "pipeline/L2-Common/L2_2-Platform.h"

namespace cred {
bool seed_gateway_configs(const FolderLoad& load,const std::filesystem::path& source,const std::filesystem::path& directory,const std::filesystem::path& permissions){
    if(!load.ok)return false;
    const auto credentials=workspace_seed_rows(load,"credential"),placements=workspace_seed_rows(load,"placement");
    int port=4011;
    for(const auto& binding:workspace_seed_rows(load,"ai-binding")){
        const auto id=field_raw(binding,"id");const auto target=directory/("proxy-"+seed_filename_id(id)+".jsonl");
        const auto listen="127.0.0.1:"+std::to_string(port++);
        if(std::filesystem::exists(target))continue;
        auto routes=nlohmann::json::array();
        for(const auto& credential:credentials){
            if(field_raw(credential,"kind")!="api_key"||field_raw(credential,"state")!="active")continue;
            const auto key=field_raw(credential,"id");bool placed=false;
            for(const auto& placement:placements)if(field_raw(placement,"credential_id")==key&&field_raw(placement,"device_id")==field_raw(binding,"device_id")&&field_raw(placement,"state")=="present")placed=true;
            if(!placed)continue;
            const auto resources=binding.find("resource_ids");
            if(resources!=binding.end()&&resources->is_array()&&!resources->empty()&&std::find(resources->begin(),resources->end(),key)==resources->end())continue;
            std::string placeholder,error;if(!broker_random_hex(32,placeholder,error))return false;
            routes.push_back({{"prefix","/cred/"+seed_filename_id(key)},{"service_id",field_raw(credential,"service_id")},{"credential_id",key},
                {"placeholder",placeholder},{"enforce_auth",true},{"subject_id",field_raw(binding,"ai_id")},{"binding_id",id},
                {"run_id",field_raw(binding,"run_id")},{"node",field_raw(binding,"device_id")},{"mode","direct"}});
        }
        if(routes.empty())continue;
        std::string error;
        if(!seed_config_records(target,{{{"id",id},{"name",id},{"auto_start",false},{"stop_on_app_exit",true},
            {"listen",listen},{"folder",portable_path(directory,source)},{"cred",""},{"audit","requests.jsonl.log"},
            {"grants",portable_path(directory,permissions)},{"routes",routes}}},error))return false;
    }
    return true;
}
namespace {
bool Plain(const std::string& text) {
    return text.size()<=32768 && text.find_first_of("\r\n") == std::string::npos && text.find('\0')==std::string::npos;
}
bool Read(const std::filesystem::path& path,std::string& text) {
    auto result=read_file_bytes(path,1024*1024);
    text=std::move(result.bytes);
    return result.status==ByteReadStatus::ok;
}
}
// 资料选择规则集中在代理配置层；UI只负责昵称，未来调用方可复用候选而不依赖HWND。
std::vector<GatewayRouteChoice> gateway_route_choices(const FolderLoad& source,int64_t now) {
    using Json=nlohmann::json;
    std::vector<GatewayRouteChoice> result;if(!source.ok)return result;
    const auto active=[&](const std::string& entity,const std::string& id)->const FolderRow* {
        const auto* row=find_current_row(find_entity_file(source,entity,id),id);
        return row&&cred::json_string(row->obj,"state")=="active"?row:nullptr;
    };
    const auto contains=[](const Json& object,const char* key,const std::string& value){
        const auto it=object.find(key);return it!=object.end()&&it->is_array()&&std::find(it->begin(),it->end(),value)!=it->end();
    };
    for(const auto& bf:source.files)if(bf.contract.identity=="ai-binding")for(const auto& br:bf.current_rows){
        const auto& binding=br.obj;
        const auto bid=cred::json_string(binding,"id"),ai=cred::json_string(binding,"ai_id"),node=cred::json_string(binding,"device_id"),run=cred::json_string(binding,"run_id");
        const auto profile=cred::json_string(binding,"profile"),scope=cred::json_string(binding,"scope");int64_t until=0;
        if(active("ai-binding",bid)!=&br||run.empty()||!contains(binding,"operation_ids","http.request")||
           (profile!="use_only"&&profile!="manage"&&profile!="full")||(scope!="placed"&&scope!="explicit")||
           !parse_utc_rfc3339(cred::json_string(binding,"expires_at"),until)||until<=now)continue;
        const auto* identity=active("ai-identity",ai);const auto* device=active("device",node);
        if(!identity||!device||!contains(identity->obj,"allowed_devices",node)||!contains(identity->obj,"capabilities","proxy_exec"))continue;
        const auto models=binding.find("models");
        if(models!=binding.end()&&(!models->is_array()||std::any_of(models->begin(),models->end(),[](const Json& value){return !value.is_string()||!valid_model_id(value.get_ref<const std::string&>());})))continue;
        for(const auto& cf:source.files)if(cf.contract.identity=="credential")for(const auto& cr:cf.current_rows){
            const auto cid=cred::json_string(cr.obj,"id"),sid=cred::json_string(cr.obj,"service_id");
            if(active("credential",cid)!=&cr||cred::json_string(cr.obj,"kind")!="api_key")continue;
            const auto* service=active("service",sid);
            if(!service||!service->obj.contains("api")||!service->obj["api"].is_object())continue;
            bool placed=false;
            if(scope=="placed")for(const auto& pf:source.files)if(pf.contract.identity=="placement")for(const auto& pr:pf.current_rows)
                if(!pr.deleted&&cred::json_string(pr.obj,"credential_id")==cid&&cred::json_string(pr.obj,"device_id")==node&&cred::json_string(pr.obj,"state")=="present")placed=true;
            if(scope=="explicit"?!contains(binding,"resource_ids",cid):!placed)continue;
            const auto add=[&](const std::string& model,const std::string& catalog){
                GatewayRouteChoice choice;choice.key=Json::array({bid,cid,sid,ai,node,run,catalog,model}).dump();choice.model_service_id=catalog;
                choice.references={{"service_id",sid},{"credential_id",cid},{"subject_id",ai},{"binding_id",bid},{"run_id",run},{"node",node},{"mode","direct"},{"enforce_auth",true}};
                if(!model.empty())choice.references["allowed_models"]=Json::array({model});
                result.push_back(std::move(choice));
            };
            bool catalogMatch=false;const auto catalog=cred::json_string(binding,"model_id");
            for(const auto& mf:source.files)if(mf.contract.identity=="model-service")for(const auto& mr:mf.current_rows){
                const auto mid=cred::json_string(mr.obj,"id"),model=cred::json_string(mr.obj,"model_id");
                if(active("model-service",mid)!=&mr||(!catalog.empty()&&catalog!=mid)||cred::json_string(mr.obj,"credential_id")!=cid||
                   !valid_model_id(model)||model.find_first_of("<>")!=std::string::npos||(models!=binding.end()&&!models->empty()&&!contains(binding,"models",model)))continue;
                add(model,mid);catalogMatch=true;
            }
            if(!catalogMatch&&catalog.empty()){
                if(models!=binding.end()&&!models->empty())for(const auto& model:*models)add(model.get<std::string>(),{});
                else add({},{});
            }
        }
    }
    return result;
}
bool gateway_lifecycle(const nlohmann::json& value,GatewayLifecycle& policy) {
    policy={};if(!value.is_object())return false;
    for(const auto* key:{"auto_start","stop_on_app_exit"})if(value.contains(key)&&!value[key].is_boolean())return false;
    policy.auto_start=value.value("auto_start",false);policy.stop_on_app_exit=value.value("stop_on_app_exit",true);return true;
}
std::vector<std::filesystem::path> gateway_config_files(const FolderLoad& catalog) {
    std::set<std::filesystem::path> paths;
    if(catalog.ok)for(const auto& file:catalog.files)for(const auto& row:file.current_rows)
        if(!row.deleted)paths.insert(catalog.folder / row.file);
    return {paths.begin(),paths.end()};
}
// 先保留可比较的原文件字节，再按 id/连续 rev 回放；坏历史不回退旧版本。
GatewayConfig load_gateway_config(const std::filesystem::path& path) {
    GatewayConfig result;
    std::error_code ec;
    result.exists=std::filesystem::exists(path,ec);
    if(ec || !result.exists || !Read(path,result.snapshot)) { result.code="config_unreadable"; return result; }
    FileContract contract;contract.file=path.filename().u8string();contract.identity="id";contract.key_fields={"id"};contract.strict_revisions=true;
    std::string error;const auto file=load_folder_file(path,contract,error);
    if(!error.empty()||file.current_rows.size()!=1||file.current_rows.front().deleted) { result.code="config_invalid"; return result; }
    result.value=file.current_rows.front().obj;
    result.ok=true; result.code="loaded"; return result;
}
// 校验失败只写固定阶段代码，不把含占位令牌的输入附进诊断。
// 此 C++ 保存器仍要求 service_id/credential_id，不能据 Node 引用路由推断二者等价。
bool validate_gateway_config(const nlohmann::json& value,std::string& code) {
    code="config_invalid";
    if(!value.is_object()) return false;
    GatewayLifecycle lifecycle;code="lifecycle_invalid";if(!gateway_lifecycle(value,lifecycle))return false;
    const auto listen=cred::json_string(value,"listen");
    code="listen_invalid";
    if(listen.rfind("127.0.0.1:",0)!=0) return false;
    const auto port=listen.substr(10);
    if(port.empty() || port.size()>5 || port.find_first_not_of("0123456789")!=std::string::npos) return false;
    const int number=std::stoi(port);
    if(number<1 || number>65535) return false;
    code="paths_required";
    if(cred::json_string(value,"folder").empty()) return false;
    for(const char* key : {"folder","cred","audit","grants"}) {
        if(value.contains(key) && !value[key].is_string()) return false;
        if(!Plain(cred::json_string(value,key))) return false;
        const auto path=std::filesystem::u8path(cred::json_string(value,key));
        if(!path.empty()&&!path.is_absolute()&&path.has_root_path()){code="paths_invalid";return false;}
    }
    code="routes_required";
    if(!value.contains("routes") || !value["routes"].is_array() || value["routes"].empty() || value["routes"].size()>128) return false;
// 前缀去重避免同一请求匹配多个配置；强制授权路由还必须明确身份、run 和设备。
    std::set<std::string> prefixes;
    for(const auto& route:value["routes"]) {
        code="route_required_fields";
        if(!route.is_object()) return false;
        for(const char* key:{"subject_id","binding_id","run_id","node","mode","upstream","proxy","upstream_placeholder"})
            if(route.contains(key)&&(!route[key].is_string()||!Plain(cred::json_string(route,key)))) return false;
        for(const char* key:{"prefix","service_id","credential_id","placeholder"})
            if(cred::json_string(route,key).empty() || !Plain(cred::json_string(route,key))) return false;
        const auto prefix=cred::json_string(route,"prefix");
        code="route_prefix_invalid";
        if(prefix.front()!='/' || prefix=="/" || prefix.back()=='/' || prefix.find_first_of("?#\\ \t")!=std::string::npos ||
           prefix.find("..")!=std::string::npos || !prefixes.insert(prefix).second) return false;
        code="route_auth_invalid";
        if(!route.contains("enforce_auth") || !route["enforce_auth"].is_boolean()) return false;
        if(route["enforce_auth"].get<bool>()) for(const char* key:{"subject_id","binding_id","run_id","node"})
            if(cred::json_string(route,key).empty() || !Plain(cred::json_string(route,key))) return false;
        code="route_mode_invalid";
        const auto mode=cred::json_string(route,"mode");
        if(!mode.empty() && mode!="direct" && mode!="proxy") return false;
        if(mode=="proxy") {
            NetworkEndpointView endpoint; endpoint.kind="url"; endpoint.url=cred::json_string(route,"upstream"); endpoint.value=endpoint.url;
            if(!network_endpoint_openable(endpoint) || endpoint.url.rfind("https://",0)!=0) return false;
        }
        code="route_models_invalid";
        if(route.contains("allowed_models")) {
            if(!route["allowed_models"].is_array()) return false;
            for(const auto& model:route["allowed_models"])
                if(!model.is_string() || model.get<std::string>().empty() || !Plain(model.get<std::string>())) return false;
        }
    }
    code="valid"; return true;
}
// 持久化值保留可迁移相对路径，只有将要运行的副本变为绝对路径。
nlohmann::json resolve_gateway_paths(const nlohmann::json& value,const std::filesystem::path& file){
    auto result=value;
    for(const auto* key:{"folder","cred","audit","grants"}){
        const auto text=cred::json_string(value,key);
        if(!text.empty())result[key]=config_path(file,text).u8string();
    }
    if(cred::json_string(result,"cred").empty())result["cred"]=(executable_directory()/"cred.exe").u8string();
    return result;
}
bool save_gateway_config(const std::filesystem::path& path,const GatewayConfig& original,
                         const nlohmann::json& value,std::filesystem::path& backup,std::string& code) {
    backup.clear();
    if(!validate_gateway_config(value,code)) return false;
    if(path.empty() || !path.is_absolute()) { code="target_absolute_required"; return false; }
// 互斥锁覆盖“重读快照→备份→追加”，防止两个编辑窗口都基于旧版本保存。
    FolderWriteSession lock; std::string ignored;
    if(!lock.Acquire(path,ignored)) { code="lock_busy"; return false; }
    std::error_code ec;
    const bool exists=std::filesystem::exists(path,ec);
    if(ec || exists!=original.exists) { code="config_conflict"; return false; }
// 即使修订字段相同，只要文件原字节已改变也拒绝保存，要求重新载入审阅。
    if(exists) {
        std::string current;
        if(!Read(path,current) || current!=original.snapshot) { code="config_conflict"; return false; }
        // 每次保存保留独立备份，不覆盖此前恢复材料。
        backup=path.wstring()+L".bak-"+std::to_wstring(GetCurrentProcessId())+L"-"+std::to_wstring(GetTickCount64());
        if(!CopyFileW(path.c_str(),backup.c_str(),TRUE)) { backup.clear(); code="backup_failed"; return false; }
    }
    // 使用凭证编辑器同一追加写入器保留修订链与 CAS。
    FileContract contract;contract.file=path.filename().u8string();contract.identity="id";contract.key_fields={"id"};contract.strict_revisions=true;
    auto candidate=value;candidate["v"]=3;
    if(!candidate.contains("id"))candidate["id"]=original.ok?original.value["id"]:nlohmann::json(path.stem().u8string());
    if(!candidate["id"].is_string()||candidate["id"].get<std::string>().empty()){code="config_invalid";return false;}
    bool saved=false;
    if(original.exists){
        const auto file=load_folder_file(path,contract,ignored);
        if(!ignored.empty()||file.current_rows.size()>1||(!file.current_rows.empty()&&file.current_rows.front().deleted)){code="config_invalid";return false;}
        saved=file.current_rows.empty()?append_create(path.parent_path(),contract,candidate,lock,ignored):
            append_update(path.parent_path(),contract,file.current_rows.front(),candidate,lock,ignored);
    }else saved=append_create(path.parent_path(),contract,candidate,lock,ignored);
    if(!saved) { code="replace_failed_original_preserved"; return false; }
    code="saved"; return true;
}
}
