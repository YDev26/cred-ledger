// 从模板/本地契约生成同一共享编辑器，以原文件快照和 CAS 追加代理修订。
// 只允许空白默认文件建立首条记录；其他坏历史拒绝覆盖，保留用户恢复材料。
// 保存成功后通知会话 runtime 同步登录入口、标记 pending_restart，当前 Node 配置不会热替换。
#include "pipeline/L3_3-Proxy/L4_3_4-GatewayEditor.h"
#include "pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.h"
#include "pipeline/L2-Common/L2_3-FolderDialogs.h"
#include "pipeline/L2-Common/L2_3-UiFilePicker.h"
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h"
#include "pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.h"
#include "pipeline/L2-Common/L2_2-Platform.h"
#include "pipeline/L2-Common/L2_1-SnapshotQuery.h"
#include "pipeline/L1-Core/L1-ModelPolicy.h"
#include "pipeline/L1-Core/L1-Utc.h"
#include <algorithm>
#include <ctime>
#include <map>
#include <set>

namespace cred::ui {
namespace {
using Json=nlohmann::json;
struct RouteChoice {
    Json references;
    std::wstring label, summary;
};
using Choices=std::map<std::string,RouteChoice>;
std::wstring Nick(const FolderFile* file,const Json& row){
    const auto name=file&&is_public_label_field(file->contract,"name")?cred::json_string(row,"name"):std::string{};
    return utf8_to_wide(name.empty()?cred::json_string(row,"id"):name);
}
// 只把领域层给出的稳定引用转换成可读说明，不在界面重复匹配或授权规则。
Choices BuildChoices(const FolderLoad& source){
    Choices result;
    for(const auto& option:gateway_route_choices(source,static_cast<int64_t>(std::time(nullptr)))){
        const auto label=[&](const char* entity,const std::string& id){
            const auto* file=find_entity_file(source,entity,id);const auto* row=find_current_row(file,id);
            return row?Nick(file,row->obj):utf8_to_wide(id);
        };
        const auto& refs=option.references;
        const auto service=label("service",cred::json_string(refs,"service_id")),credential=label("credential",cred::json_string(refs,"credential_id"));
        const auto ai=label("ai-identity",cred::json_string(refs,"subject_id")),device=label("device",cred::json_string(refs,"node")),binding=label("ai-binding",cred::json_string(refs,"binding_id"));
        const auto display=option.model_service_id.empty()?service:label("model-service",option.model_service_id);
        const auto model=refs.contains("allowed_models")?refs["allowed_models"].front().get<std::string>():std::string{};
        RouteChoice choice;choice.references=refs;choice.label=display+L" · "+credential+L" · "+ai+L" @ "+device+L" · "+binding;
        choice.summary=L"服务 / Service: "+service+L"    凭证 / Credential: "+credential+L"\r\n模型 / Model: "+
            (model.empty()?L"依绑定与请求确定 / From binding and request":display+L" ("+utf8_to_wide(model)+L")")+
            L"\r\nAI: "+ai+L"    设备 / Device: "+device+L"\r\n使用环境 / Binding: "+binding;
        result.emplace(option.key,std::move(choice));
    }
    return result;
}
// 多路由、桥接、非强制授权、未知路由参数和额外业务字段留给原完整编辑器。
bool Simple(const Json& value){
    static const std::set<std::string> fields={"v","entity","origin","created","created_ts","state","rev","op","updated_ts","id","name","listen","folder","cred","audit","grants","routes","auto_start","stop_on_app_exit","function_description","note"};
    static const std::set<std::string> routeFields={"mode","enforce_auth","service_id","credential_id","subject_id","binding_id","run_id","node","allowed_models","prefix","placeholder"};
    for(const auto& e:value.items())if(!fields.count(e.key()))return false;
    const auto routes=value.find("routes");if(routes==value.end()||!routes->is_array()||routes->size()!=1)return false;
    const auto& route=routes->front();if(!route.is_object()||route.value("enforce_auth",Json{})!=true)return false;
    if(route.contains("mode")&&cred::json_string(route,"mode")!="direct"&&cred::json_string(route,"mode")!="")return false;
    for(const auto& e:route.items())if(!routeFields.count(e.key()))return false;
    if(route.contains("allowed_models")&&(!route["allowed_models"].is_array()||route["allowed_models"].size()>1))return false;
    std::string code;return validate_gateway_config(value,code);
}
std::string MatchRoute(const Choices& choices,const Json& route){
    for(const auto& [key,c]:choices){
        bool match=true;
        for(const auto* field:{"service_id","credential_id","binding_id","subject_id","node","run_id"})
            if(cred::json_string(route,field)!=cred::json_string(c.references,field))match=false;
        if(match&&route.value("allowed_models",Json::array())==c.references.value("allowed_models",Json::array()))return key;
    }
    return {};
}
bool Guided(HWND owner,const Json& base,const Choices& choices,const std::string& chosen,
            const std::filesystem::path& source,bool editing,const EditorSave& save){
    const auto& initial=base.at("routes").front();
    // 仅把非秘密表单值交给通用控件；占位令牌和修订快照一直留在原记录中。
    Json draft={{"name",cred::json_string(base,"name")},{"choice",chosen},{"prefix",cred::json_string(initial,"prefix")},
        {"listen",cred::json_string(base,"listen")},{"function_description",cred::json_string(base,"function_description")},{"note",cred::json_string(base,"note")},
        {"auto_start",base.value("auto_start",false)},{"stop_on_app_exit",base.value("stop_on_app_exit",true)},
        {"grants",cred::json_string(base,"grants")},{"audit",cred::json_string(base,"audit")},{"cred",cred::json_string(base,"cred")}};
    std::vector<ContractField> fields;
    auto add=[&](const char* key,const char* zh,const char* en,const char* type="string"){
        fields.push_back(MakeEditableField(key,{zh,en},type));
    };
    add("name","配置昵称","Name");add("choice","模型、凭证与使用环境","Model, credential and binding","enum");
    auto& choice=fields.back();choice.options.push_back("");choice.option_labels[""]=L"请选择 / Choose";
    for(const auto& [key,c]:choices){choice.options.push_back(key);choice.option_labels[key]=c.label;}
    add("listen","监听端口","Loopback port","loopback_port");add("prefix","路由前缀","Route prefix");
    add("function_description","功能说明","Description");add("note","备注","Notes");
    add("grants","授权目录","Grants directory");add("audit","审计路径","Audit path");add("cred","凭证工具","Credential CLI");
    add("auto_start","登录时自动启动","Start at login","boolean");add("stop_on_app_exit","退出管理器时停止","Stop on manager exit","boolean");
    const std::wstring missing=L"请在凭证管理中登记有效的服务、API 凭证、AI 身份和设备，并在使用环境中关联凭证及 HTTP 请求操作。\r\nRegister matching active records and an HTTP request binding in Credentials.";
    FieldDialogGuide guide;
    guide.save_label=L"保存配置 / Save";
    guide.steps.push_back({L"基本信息 / Basics",{"name"},{},[&](const Json&){
        return L"凭证资料来源 / Credential folder: "+source.wstring();
    },[](const Json& d){return cred::json_string(d,"name").find_first_not_of(" \t\r\n")==std::string::npos?L"请填写配置昵称 / Enter a name":L"";}});
    guide.steps.push_back({L"选择资料 / Choose records",{"choice"},{},[&](const Json& d){
        const auto it=choices.find(cred::json_string(d,"choice"));if(it!=choices.end())return it->second.summary;
        return choices.empty()?missing:std::wstring(L"选择本地资料中已有的组合。 / Select a combination from your credential folder.");
    },[&](const Json& d){return choices.count(cred::json_string(d,"choice"))?std::wstring{}:choices.empty()?missing:std::wstring(L"请选择一项 / Select a record");}});
    guide.steps.push_back({L"确认保存 / Review",{},{"listen","prefix","function_description","note","grants","audit","cred","auto_start","stop_on_app_exit"},[&](const Json& d){
        const auto it=choices.find(cred::json_string(d,"choice"));
        return utf8_to_wide(cred::json_string(d,"name"))+L"\r\n"+(it==choices.end()?std::wstring{}:it->second.summary)+L"\r\n"+
            utf8_to_wide(cred::json_string(d,"listen")+cred::json_string(d,"prefix"))+L"\r\n保存后需单独启动；每次请求仍检查授权。 / Start separately; authorization is checked per request.";
    },{}});
    Json result;
    return ShowFieldDialog(owner,editing?L"编辑本地 API 中转 / Edit local API proxy":L"新建本地 API 中转 / New local API proxy",
        std::move(fields),&draft,result,[&](const Json& d){
            const auto it=choices.find(cred::json_string(d,"choice"));if(it==choices.end())return std::string("route_selection_required");
            auto candidate=base;
            for(const auto* key:{"name","listen","function_description","note","cred","audit","grants","auto_start","stop_on_app_exit"})
                if(d.contains(key)&&(base.contains(key)||d.at(key)!=draft.at(key)))candidate[key]=d.at(key);
            auto& route=candidate["routes"].front();route["prefix"]=cred::json_string(d,"prefix");
            if(!editing||it->first!=chosen){
                route.erase("allowed_models");route.update(it->second.references);
            }
            return save(candidate);
        },{},nullptr,nullptr,true,false,&guide);
}
}
std::string SaveGatewayWorkspaceRecord(const std::filesystem::path& folder, const FileContract& contract,
                                       const FolderRow* current, const nlohmann::json& value,
                                       ProxyRuntime& runtime) {
    const auto id = value.find("id");
    if (id == value.end() || !id->is_string() || id->get_ref<const std::string&>().empty())
        return "config_invalid";
    std::string error;
    if (!validate_gateway_config(value, error)) return error;
    error = save_config_record(folder, contract, current, value, "one_proxy_per_file");
    if (!error.empty()) return error;
    const auto path = folder / contract.file;
    for (const auto& item : runtime.Instances()) {
        if (item.second->config == path && item.second->running) item.second->pending_restart = true;
    }
    return {};
}
// 本地文件契约优先，打包默认仅补缺字段；不能为方便编辑抹掉自定义契约。
bool ShowGatewayEditor(HWND owner,std::filesystem::path& path,GatewayEditorContext& context){
    auto target=path;
    const bool workspace=!context.directory.empty(),creating=path.empty()&&workspace;
    std::string randomId,error;
    if(creating){
        if(!broker_random_hex(16,randomId,error)){MessageBoxW(owner,L"无法生成配置 ID / Could not generate config ID",L"CredLedger",MB_OK|MB_ICONERROR);return false;}
        target=context.directory/("proxy-"+randomId+".jsonl");
    }
    if(target.empty()&&!PickDataFile(owner,locale::Get(L"ui.choose_config_save_location"),target,true,L"jsonl"))return false;
    auto original=cred::load_gateway_config(target);
    if(creating&&original.exists){MessageBoxW(owner,L"配置文件已存在，请重试 / Config file exists; retry",L"CredLedger",MB_OK|MB_ICONERROR);return false;}
    if(original.exists&&!original.ok&&original.snapshot.find_first_not_of(" \r\n\t")==std::string::npos){
        // 空白默认文件可创建第一条修订；其他无效历史保持拒绝。
    }else if(original.exists&&!original.ok){MessageBoxW(owner,L"config_invalid",L"CredLedger",MB_OK|MB_ICONERROR);return false;}
    // 外部文件和主表格共用同一字段编辑窗口，不再维护路由专用表单。
    auto load=cred::load_folder(WorkspaceTemplateFolder("credential_proxy"));
    if(!load.ok||load.files.empty())return false;
    auto file=load.files.front();file.contract.file=target.filename().u8string();
    bool standard=true;
    const auto local=cred::load_folder(target.parent_path());
    if(local.ok)if(const auto declared=cred::find_folder_file(local,file.contract.file)){
        const auto defaults=file.contract;file=*declared;
        standard=file.contract.read_only_collection==defaults.read_only_collection&&file.contract.readonly_fields==defaults.readonly_fields&&
            file.contract.secret_fields==defaults.secret_fields&&file.contract.required_fields==defaults.required_fields&&file.contract.hidden_fields==defaults.hidden_fields&&
            file.contract.key_fields==defaults.key_fields&&file.contract.ui==defaults.ui&&file.contract.defaults==defaults.defaults;
        for(const auto& entry:defaults.defaults.items())if(!file.contract.defaults.contains(entry.key()))file.contract.defaults[entry.key()]=entry.value();
        for(const auto& label:defaults.field_labels)if(!file.contract.field_labels.count(label.first))file.contract.field_labels[label.first]=label.second;
        if(!file.contract.ui.contains("editor_formats"))file.contract.ui["editor_formats"]=defaults.ui.at("editor_formats");
    }
    auto current=original.value;
    // 老记录未声明的可选项采用契约默认值，保存后仍只保留同一份配置。
    if(original.ok)for(const auto& entry:file.contract.defaults.items())if(!current.contains(entry.key()))current[entry.key()]=entry.value();
    if(file.contract.read_only_collection){MessageBoxW(owner,L"集合只读 / Read-only collection",L"CredLedger",MB_OK|MB_ICONINFORMATION);return false;}
    Json result;
    const EditorSave save=[&](const Json& candidate){
        std::filesystem::path backup;std::string code;
        if(!cred::save_gateway_config(target,original,candidate,backup,code))return code;
        context.saved_id=cred::json_string(candidate,"id");context.saved_node=cred::json_string(candidate.at("routes").front(),"node");return std::string{};
    };
    bool useGuide=workspace&&standard&&(!original.ok||Simple(original.value));
    Choices choices;std::string selected;std::filesystem::path source;
    if(useGuide){
        source=original.ok?config_path(target,cred::json_string(current,"folder")):context.credentials;
        if(!source.empty())choices=BuildChoices(load_folder(source));
        if(original.ok){
            selected=MatchRoute(choices,current.at("routes").front());
            useGuide=!selected.empty();
        }else{
            std::string placeholder;
            if(!broker_random_hex(32,placeholder,error)){MessageBoxW(owner,L"无法生成客户端令牌 / Could not generate client token",L"CredLedger",MB_OK|MB_ICONERROR);return false;}
            current=file.contract.defaults;current["id"]=creating?"proxy-"+randomId:target.stem().u8string();
            current["folder"]=source.empty()?"":portable_path(target.parent_path(),source);
            if(!context.grants.empty())current["grants"]=portable_path(target.parent_path(),context.grants);
            current["routes"]=Json::array({{{"prefix","/cred/"+cred::json_string(current,"id")},{"placeholder",placeholder}}});
        }
    }
    const bool saved=useGuide?Guided(owner,current,choices,selected,source,original.ok,save):
        ShowRecordDialog(owner,file,file.contract,original.ok?&current:nullptr,result,save,"credential_proxy");
    if(!saved)return false;
// GetProp 获取借用的会话运行时；其生命周期由宿主负责，编辑器不释放该指针。
    if(const auto runtime=reinterpret_cast<ProxyRuntime*>(GetPropW(GetAncestor(owner,GA_ROOTOWNER),L"CredProxyRuntime"))){
        runtime->ConfigureStartup(target);
        for(const auto& entry:runtime->Instances())if(entry.second.get()==runtime->Find(target)&&entry.second->running)entry.second->pending_restart=true;
    }
    path=target;return true;
}
bool ShowGatewayEditor(HWND owner,std::filesystem::path& path){
    GatewayEditorContext external;return ShowGatewayEditor(owner,path,external);
}
}
