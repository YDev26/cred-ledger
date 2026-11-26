// 工作区呈现契约加载与严格解析：检查 JSON 重复键、版本/类型/命令，再合并文件层的显示与安全限制。
// 契约定义控件和允许的呈现动作，不授予业务权限；权限 definition 从随包模板读，其余指定 ID 从 RCDATA 读。
#include "pipeline/L2-Common/L2_2-Platform.h"
#include "pipeline/L2-Common/L2_3-WorkspaceContract.h"
#include "pipeline/L2-Common/L2_1-FolderSupport.h"
#include <windows.h>
#include <sstream>
#include <fstream>
#include <stdexcept>
#include <map>
#include <algorithm>
namespace cred::ui {
ContractField MakeEditableField(std::string key, WorkspaceLabel label, std::string type) {
    ContractField field;
    field.key = std::move(key);
    field.label = std::move(label);
    field.type = std::move(type);
    field.access = "editable";
    return field;
}
std::wstring WorkspaceLabel::Text() const{if(chinese.empty())return cred::utf8_to_wide(english);if(english.empty()||english==chinese)return cred::utf8_to_wide(chinese);return cred::utf8_to_wide(chinese)+L" / "+cred::utf8_to_wide(english);}
// 解析回调为每层对象分别记录键，避免 JSON 库默认以最后一个同名成员静默覆盖前值。
nlohmann::json ParseWorkspaceJson(const std::string& bytes) {
    std::vector<std::set<std::string>> keys;
    auto callback=[&](int,nlohmann::json::parse_event_t event,nlohmann::json& value){
        using E=nlohmann::json::parse_event_t;
        if(event==E::object_start)keys.emplace_back();
        if(event==E::key&&!keys.back().insert(value.get<std::string>()).second)throw std::runtime_error("duplicate_member");
        if(event==E::object_end)keys.pop_back();return true;
    };
    return nlohmann::json::parse(bytes,callback);
}
namespace {
void Require(bool ok,const char* code){if(!ok)throw std::runtime_error(code);}
void Members(const nlohmann::json& row,const std::set<std::string>& allowed){Require(row.is_object(),"object_required");for(auto it=row.begin();it!=row.end();++it)Require(allowed.count(it.key())!=0,"unknown_member");}
std::string String(const nlohmann::json& row,const char* key){Require(row.contains(key)&&row[key].is_string()&&!row[key].get<std::string>().empty(),"nonempty_string_required");const auto value=row[key].get<std::string>();Require(value.find('\0')==std::string::npos,"embedded_nul");return value;}
WorkspaceLabel Label(const nlohmann::json& value){Members(value,{"zh-CN","en-US"});return {String(value,"zh-CN"),String(value,"en-US")};}
const std::map<std::string,std::set<std::string>> commands={
 {"credential_management",{"credential.edit","credential.refresh"}},
 {"permissions_management",{"permission.issue","permission.renew","permission.revoke","permission.refresh","permission.new","permission.models","permission.scope","permission.human","permission.http","permission.audit"}},
 {"credential_proxy",{"proxy.start","proxy.stop","proxy.save","proxy.refresh","proxy.choose","proxy.edit","proxy.create","proxy.audit","proxy.health","proxy.log"}},
 {"git_assistant",{"git.edit","git.preview","git.apply","git.remove"}},
 {"user_settings",{"settings.edit","settings.save","settings.defaults","settings.repair"}},
 {"ai_workspace",{}}};
}
// 总字节、非空行数、单行长度均有上界；失败返回来源行号，不把半解析 contract 标记为可用。
WorkspaceContractResult ParseWorkspaceContract(const std::string& bytes,const std::string& source) {
    WorkspaceContractResult out;size_t line=0,count=0;bool header=false;std::set<std::string> ids,keys,actions;
    try {
        Require(bytes.size()<=kWorkspaceMaxBytes,"file_too_large");std::istringstream input(bytes);std::string text;
        while(std::getline(input,text)){++line;Require(text.size()<=kWorkspaceMaxLineBytes,"line_too_large");if(text.find_first_not_of(" \t\r")==std::string::npos)continue;Require(++count<=kWorkspaceMaxLines,"too_many_lines");
            const auto row=ParseWorkspaceJson(text);Require(row.is_object(),"object_required");Require(row.contains("v")&&row["v"].is_number_integer()&&row["v"]==1,"unsupported_version");
            const auto kind=String(row,"kind"),id=String(row,"id");Require(ids.insert(id).second,"duplicate_id");const auto label=Label(row.at("label"));if(row.contains("description"))Label(row["description"]);
            if(kind=="object"){Members(row,{"v","kind","id","label","adapter","description"});Require(!header&&count==1,"single_header_first");header=true;out.contract.id=id;out.contract.adapter=String(row,"adapter");out.contract.label=label;Require(commands.count(out.contract.adapter)&&id==out.contract.adapter,"unknown_adapter");}
            else {Require(header,"header_required");if(kind=="field"){
                Members(row,{"v","kind","id","key","label","description","type","access","view","required","sensitive","min","max","options","group","order","generator","collection"});
                ContractField field;field.order=static_cast<int>(out.contract.fields.size());if(row.contains("description"))field.description=Label(row["description"]);field.id=id;field.key=String(row,"key");field.label=label;field.type=String(row,"type");field.access=String(row,"access");
                Require(keys.insert(field.key).second,"duplicate_field_key");Require(std::set<std::string>{"string","path","boolean","integer","enum","string_list"}.count(field.type),"unknown_type");Require(field.access=="read_only"||field.access=="editable","unknown_access");
                Require(row.contains("required")&&row["required"].is_boolean()&&row.contains("sensitive")&&row["sensitive"].is_boolean(),"boolean_required");field.required=row["required"];field.sensitive=row["sensitive"];
                Require(row.contains("view")&&row["view"].is_array()&&!row["view"].empty(),"view_required");std::set<std::string> views;
                for(const auto& value:row["view"]){Require(value.is_string(),"view_type");const auto view=value.get<std::string>();Require((view=="list"||view=="details"||view=="editor")&&views.insert(view).second,"invalid_view");field.views.push_back(view);}
                if(row.contains("generator"))field.generator=String(row,"generator");if(row.contains("collection"))field.collection=String(row,"collection");
                if(row.contains("group"))field.group=String(row,"group");if(row.contains("order")){Require(row["order"].is_number_integer(),"order_type");field.order=row["order"].get<int>();}
                if(row.contains("min")||row.contains("max")){Require(field.type=="integer"&&row.contains("min")&&row.contains("max")&&row["min"].is_number_integer()&&row["max"].is_number_integer(),"bounds_type");field.minimum=row["min"].get<int>();field.maximum=row["max"].get<int>();Require(field.minimum<=field.maximum,"bounds_order");field.bounded=true;}
                if(field.type=="enum"){Require(row.contains("options")&&row["options"].is_array()&&!row["options"].empty(),"options_required");std::set<std::string> choices;for(const auto& option:row["options"]){Require(option.is_string()&&!option.get<std::string>().empty()&&choices.insert(option.get<std::string>()).second,"invalid_option");field.options.push_back(option.get<std::string>());}}
                else Require(!row.contains("options"),"unexpected_options");out.contract.fields.push_back(std::move(field));
            }else if(kind=="action"){
                Members(row,{"v","kind","id","label","description","command","fields"});const auto command=String(row,"command");Require(commands.at(out.contract.adapter).count(command)&&actions.insert(command).second,"unknown_or_duplicate_command");
                if(row.contains("fields")){Require(row["fields"].is_array(),"references_type");for(const auto& key:row["fields"])Require(key.is_string()&&keys.count(key.get<std::string>()),"unknown_field_reference");}out.contract.actions.push_back({id,command,label});
            }else throw std::runtime_error("unknown_kind");}
        }Require(header&&!out.contract.fields.empty(),"empty_contract");std::stable_sort(out.contract.fields.begin(),out.contract.fields.end(),[](const auto& a,const auto& b){return a.order<b.order;});out.ok=true;
    }catch(const std::exception& error){out.line=line;out.error=source+":"+std::to_string(line)+": "+(dynamic_cast<const nlohmann::json::exception*>(&error)?"invalid_json_or_type":error.what());}
    return out;
}
std::filesystem::path WorkspaceTemplateFolder(const std::string& id){
    wchar_t executable[32768]{};
    const auto size=GetModuleFileNameW(nullptr,executable,32768);
    if(!size||size>=32768)throw std::runtime_error("workspace_executable_path_unavailable");
    return std::filesystem::path(executable).parent_path()/L"templates"/L"workspaces"/id;
}
bool IsWorkspaceTemplate(const std::filesystem::path& folder){
    std::error_code ec;const auto root=WorkspaceTemplateFolder("credential_proxy").parent_path().parent_path();
    const auto relative=std::filesystem::relative(folder,root,ec);
    return !ec&&!relative.empty()&&!relative.is_absolute()&&*relative.begin()!=L"..";
}
std::string WorkspaceResource(const std::string& id){
    if(id=="permissions_management"){
        auto result=cred::read_file_bytes(WorkspaceTemplateFolder(id)/L"definition.jsonl",kWorkspaceMaxBytes);
        if(result.status==cred::ByteReadStatus::ok)return std::move(result.bytes);
        if(result.status==cred::ByteReadStatus::too_large)throw std::runtime_error("workspace_resource_too_large");
        if(result.status==cred::ByteReadStatus::read_failed)throw std::runtime_error("workspace_resource_unreadable");
        throw std::runtime_error("workspace_definition_missing");
    }
    static const std::map<std::string,int> resources={{"credential_management",201},{"credential_proxy",202},{"git_assistant",203},{"user_settings",205},{"user_config",206},{"ui_text",207},{"workspace",208},{"git_templates",209},{"setup_guide",210},{"ai_workspace",211}};
    const auto found=resources.find(id);if(found==resources.end())throw std::runtime_error("unknown_workspace_resource");const auto module=GetModuleHandleW(nullptr);const auto resource=FindResourceW(module,MAKEINTRESOURCEW(found->second),RT_RCDATA);if(!resource)throw std::runtime_error("workspace_resource_missing");
    const auto size=SizeofResource(module,resource);if(size>kWorkspaceMaxBytes)throw std::runtime_error("workspace_resource_too_large");const auto loaded=LoadResource(module,resource);const auto bytes=LockResource(loaded);if(!bytes)throw std::runtime_error("workspace_resource_unreadable");return {static_cast<const char*>(bytes),size};
}
const WorkspaceContract& BuiltinWorkspaceContract(const std::string& id){static std::map<std::string,WorkspaceContract> contracts;const auto found=contracts.find(id);if(found!=contracts.end())return found->second;const auto parsed=ParseWorkspaceContract(WorkspaceResource(id),id);if(!parsed.ok)throw std::runtime_error(parsed.error);return contracts.emplace(id,parsed.contract).first->second;}
const ContractField& WorkspaceFieldFor(const WorkspaceContract& contract,const std::string& key){for(const auto& field:contract.fields)if(field.key==key)return field;throw std::runtime_error("workspace_field_missing");}
cred::FileContract WorkspaceFolderViewContract(const cred::FileContract& source,const std::string& workspace){
    auto result=source;
    // 本地显式展示声明优先；未声明的工作区复用打包契约，不改运行默认值和安全边界。
    if(!source.ui.contains("columns")){
        static const auto defaults=[] {
            std::map<std::string,cred::FolderLoad> loaded;
            for(const auto* feature:{"permissions_management","credential_proxy","git_assistant"})loaded.emplace(feature,cred::load_folder(WorkspaceTemplateFolder(feature)));
            return loaded;
        }();
        const auto found=defaults.find(workspace);
        if(found==defaults.end()||!found->second.ok||found->second.files.empty())throw std::runtime_error("workspace_folder_contract_invalid");
        const auto& fallback=found->second.files.front().contract;
        result.ui=fallback.ui;for(const auto& setting:source.ui.items())result.ui[setting.key()]=setting.value();
        result.field_labels=fallback.field_labels;for(const auto& label:source.field_labels)result.field_labels[label.first]=label.second;
        for(const auto& key:fallback.readonly_fields)if(std::find(result.readonly_fields.begin(),result.readonly_fields.end(),key)==result.readonly_fields.end())result.readonly_fields.push_back(key);
        for(const auto& key:fallback.hidden_fields)if(std::find(result.hidden_fields.begin(),result.hidden_fields.end(),key)==result.hidden_fields.end())result.hidden_fields.push_back(key);
        for(const auto& key:fallback.secret_fields)if(std::find(result.secret_fields.begin(),result.secret_fields.end(),key)==result.secret_fields.end())result.secret_fields.push_back(key);
    }
    return result;
}
const ContractAction& WorkspaceActionFor(const WorkspaceContract& contract,const std::string& command){for(const auto& action:contract.actions)if(action.command==command)return action;throw std::runtime_error("workspace_action_missing");}
// 合并安全约束只趋严：secret/required 取或，只读不会因打包显示声明而被放宽。
ContractField MergeWorkspaceField(ContractField field,const cred::FileContract& source){const auto label=cred::field_label(source,field.key);if(label!=field.key)field.label={label,""};field.sensitive=field.sensitive||cred::is_secret_field(source,field.key);field.required=field.required||cred::is_required_field(source,field.key);if(source.read_only_collection||cred::is_readonly_field(source,field.key))field.access="read_only";return field;}
std::vector<ContractField> ProjectFileFields(const WorkspaceContract& contract,const cred::FileContract& source,const std::vector<std::string>& keys){
    std::vector<ContractField> result;
    // 按 JSONL 推导顺序呈现；打包契约只补充未声明的展示提示与安全限制。
    for(const auto& key:keys){
        const auto found=std::find_if(contract.fields.begin(),contract.fields.end(),[&](const auto& field){return field.key==key&&(field.collection.empty()||field.collection==source.file);});
        ContractField field;
        if(found!=contract.fields.end())field=*found;
        else{field.id=key;field.key=key;field.type="string";field.access="editable";field.label={cred::field_label(source,key),""};field.views={"list","details","editor"};}
        result.push_back(MergeWorkspaceField(std::move(field),source));
    }return result;
}
}
