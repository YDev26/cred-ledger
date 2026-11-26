// CAS（比较预期版本后写入）用于拒绝过期提交；具体比较修订号还是尾事件，以本文件接口为准。
// 普通 JSONL 工作区的加载与追加实现：验证契约/文件边界，重放各集合，按逻辑 key 选当前行。
// 写入先获得约定的目标锁、重读最大修订，再追加新行；历史保留，不原地修改旧行。
// 锁约定只协调遵守它的 writer，不保证任意外部编辑器或多个文件之间的原子一致性。
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include "pipeline/L1-Core/L1-Text.h"
#include "pipeline/L1-Core/L1-Events.h"
#include "pipeline/L2-Common/L2_1-JsonlReader.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <map>
#include <limits>
#include <set>

#if defined(_WIN32)
#include <windows.h>
#endif

#include "pipeline/L2-Common/L2_1-FolderSupport.h"
#include "pipeline/L2-Common/L2_2-Log.h"

namespace cred {
bool seed_config_records(const std::filesystem::path& path,const std::vector<nlohmann::json>& rows,std::string& error){
    FolderWriteSession lock;if(!lock.Acquire(path,error))return false;
    if(std::filesystem::exists(path))return true;
    FileContract contract;contract.file=path.filename().u8string();contract.identity="id";contract.key_fields={"id"};
    for(auto row:rows){row["v"]=3;if(!append_create(path.parent_path(),contract,row,lock,error))return false;}
    return true;
}
std::string json_string(const nlohmann::json& obj, const std::string& key) {
    if (!obj.is_object()) return {};
    const auto value = obj.find(key);
    return value != obj.end() && value->is_string() ? value->get<std::string>() : std::string();
}
bool json_true(const nlohmann::json& obj, const std::string& key) {
    if (!obj.is_object()) return false;
    const auto value = obj.find(key);
    return value != obj.end() && value->is_boolean() && value->get<bool>();
}
namespace {

std::string trim_copy(std::string text) {
    auto is_space = [](unsigned char c) { return std::isspace(c) != 0; };
    while (!text.empty() && is_space(text.front())) text.erase(text.begin());
    while (!text.empty() && is_space(text.back())) text.pop_back();
    return text;
}

bool ends_with_jsonl(const std::string& name) {
    if (name.size() < 6) return false;
    return lower_ascii(name.substr(name.size() - 6)) == ".jsonl";
}

bool safe_jsonl_name(const std::string& name) {
    if (name.empty() || name == "." || name == "..") return false;
    if (name.find('/') != std::string::npos ||
        name.find('\\') != std::string::npos) {
        return false;
    }
    if (name == "folder-contract.jsonl") return false;
    if(name.find('?')!=std::string::npos||name.find('*')!=name.rfind('*'))return false;
    return ends_with_jsonl(name);
}

bool string_array(const nlohmann::json& value, std::vector<std::string>& out,
                  std::string& error, const char* field, bool allow_empty) {
    if (!value.is_array() || (!allow_empty && value.empty())) {
        error = std::string("契约字段不是") +
                (allow_empty ? "数组: " : "非空数组: ") + field;
        return false;
    }
    std::set<std::string> seen;
    for (const auto& item : value) {
        if (!item.is_string() || item.get<std::string>().empty()) {
            error = std::string("契约字段包含空字符串: ") + field;
            return false;
        }
        const std::string text = item.get<std::string>();
        if (!seen.insert(text).second) {
            error = std::string("契约字段有重复项: ") + field;
            return false;
        }
        out.push_back(text);
    }
    return true;
}

bool optional_string(const nlohmann::json& j, const char* field,
                     std::string& out) {
    if (!j.contains(field) || j[field].is_null()) return true;
    if (!j[field].is_string() || j[field].get<std::string>().empty()) {
        return false;
    }
    out = j[field].get<std::string>();
    return true;
}

bool parse_contract_line(const nlohmann::json& j, FileContract& contract,
                         std::string& error) {
    if (j.is_discarded() || !j.is_object()) {
        error = "契约行不是合法 JSON 对象";
        return false;
    }
    if (!j.contains("v") || !j["v"].is_number_integer() ||
        j["v"].get<int>() != 1) {
        error = "契约 v 必须为 1";
        return false;
    }
    if (!j.contains("kind") || !j["kind"].is_string() ||
        j["kind"].get<std::string>() != "folder-contract") {
        error = "契约 kind 必须为 folder-contract";
        return false;
    }
    if (!j.contains("file") || !j["file"].is_string() ||
        !safe_jsonl_name(j["file"].get<std::string>())) {
        error = "契约 file 缺失或不安全";
        return false;
    }
    if (!j.contains("label") || !j["label"].is_string() ||
        trim_copy(j["label"].get<std::string>()).empty()) {
        error = "契约缺少 label: " + j["file"].get<std::string>();
        return false;
    }
    if (!j.contains("identity") || !j["identity"].is_string() ||
        trim_copy(j["identity"].get<std::string>()).empty()) {
        error = "契约缺少 identity: " + j["file"].get<std::string>();
        return false;
    }
    contract.v = 1;
    contract.kind = "folder-contract";
    contract.file = j["file"].get<std::string>();
    contract.label = trim_copy(j["label"].get<std::string>());
    if(j.contains("defaults")){
        if(!j["defaults"].is_object()){error="defaults 必须为对象";return false;}
        contract.defaults=j["defaults"];
    }
    if(j.contains("strict_revisions")){
        if(!j["strict_revisions"].is_boolean()){error="strict_revisions 必须为布尔值";return false;}
        contract.strict_revisions=j["strict_revisions"].get<bool>();
    }
    contract.identity = trim_copy(j["identity"].get<std::string>());
    if(j.contains("ui")){
        const auto& ui=j["ui"];
        if(!ui.is_object()){error="ui 必须为对象";return false;}
        std::vector<std::string> fields;
        if(ui.contains("columns")&&!string_array(ui["columns"],fields,error,"ui.columns",true))return false;
        if(ui.contains("append_columns_before")&&(!ui["append_columns_before"].is_string()||!ui.contains("columns")||std::find(ui["columns"].begin(),ui["columns"].end(),ui["append_columns_before"])==ui["columns"].end())){error="ui.append_columns_before 必须指向已声明的表格列";return false;}
        if(ui.contains("fit_columns")&&!ui["fit_columns"].is_boolean()){error="ui.fit_columns 必须为布尔值";return false;}
        for(const auto key:{"custom_fields","append_columns"})if(ui.contains(key)&&!ui[key].is_boolean()){error=std::string("ui.")+key+" 必须为布尔值";return false;}
        if(ui.contains("column_labels")){
            if(!ui["column_labels"].is_object()){error="ui.column_labels 必须为对象";return false;}
            for(const auto& item:ui["column_labels"].items())if(!item.value().is_string()||item.value().get<std::string>().empty()){error="ui.column_labels 标签无效";return false;}
        }
        for(const auto key:{"expand_objects","removable_fields","operations","link_fields"})if(ui.contains(key)){
            fields.clear();if(!string_array(ui[key],fields,error,key,true))return false;
            for(const auto& field:fields)if(field.empty()||(std::string(key)=="expand_objects"&&field.find_first_of("/~")!=std::string::npos)){
                error="ui 字段声明无效";return false;
            }
        }
        if(ui.contains("url_host_fields")){
            if(!ui["url_host_fields"].is_object()){error="ui.url_host_fields 必须为对象";return false;}
            for(const auto& item:ui["url_host_fields"].items())if(item.key().empty()||!item.value().is_string()||item.value().get<std::string>().empty()||item.key()==item.value().get<std::string>()){
                error="ui.url_host_fields 来源字段无效";return false;
            }
        }
        std::set<std::string> groups;
        if(ui.contains("groups")){
            if(!ui["groups"].is_array()){error="ui.groups 必须为数组";return false;}
            for(const auto& group:ui["groups"]){
                std::string id,label;fields.clear();
                if(!group.is_object()||!group.contains("id")||!group.contains("label")||
                   !optional_string(group,"id",id)||!optional_string(group,"label",label)||id.empty()||label.empty()||
                   !groups.insert(id).second||!group.contains("fields")||
                   !string_array(group["fields"],fields,error,"ui.groups.fields",true)||
                   (group.contains("collapsed")&&!group["collapsed"].is_boolean())){
                    error="ui.groups 分组声明无效";return false;
                }
            }
        }
        if(ui.contains("type_view")){
            const auto& view=ui["type_view"];std::string selector;
            if(!view.is_object()||!view.contains("selector")||!optional_string(view,"selector",selector)||selector.empty()||
               trim_copy(selector)!=selector||selector.find_first_of("/*")!=std::string::npos||
               std::any_of(selector.begin(),selector.end(),[](unsigned char c){return std::iscntrl(c)!=0;})||
               !view.contains("variants")||!view["variants"].is_object()){
                error="ui.type_view 必须声明字段 selector 与 variants 对象";return false;
            }
            for(const auto& item:view.items())if(item.key()!="selector"&&item.key()!="variants"){
                error="ui.type_view 只允许 selector 与 variants";return false;
            }
            for(const auto& item:view["variants"].items()){
                const auto& variant=item.value();std::string label;fields.clear();
                if(item.key().empty()||!variant.is_object()||!variant.contains("label")||!optional_string(variant,"label",label)||trim_copy(label).empty()||
                   !variant.contains("groups")||!string_array(variant["groups"],fields,error,"ui.type_view.variants.groups",true)){
                    error="ui.type_view 类型必须声明 label 与 groups";return false;
                }
                for(const auto& setting:variant.items())if(setting.key()!="label"&&setting.key()!="groups"){
                    error="ui.type_view 类型只允许 label 与 groups";return false;
                }
                std::set<std::string> selected;
                for(const auto& group:fields)if(!groups.count(group)||!selected.insert(group).second){
                    error="ui.type_view 分组必须存在且不重复";return false;
                }
            }
        }
        if(ui.contains("unlisted_group")&&(!ui["unlisted_group"].is_string()||!groups.count(ui["unlisted_group"].get<std::string>()))){
            error="ui.unlisted_group 必须引用已声明分组";return false;
        }
        if(ui.contains("repeatable")){
            if(!ui["repeatable"].is_array()){error="ui.repeatable 必须为数组";return false;}
            for(const auto& repeat:ui["repeatable"]){
                std::string group,label;fields.clear();
                if(!repeat.is_object()||!repeat.contains("label")||!repeat.contains("group")||
                   !optional_string(repeat,"group",group)||!optional_string(repeat,"label",label)||group.empty()||label.empty()||
                   !groups.count(group)||!repeat.contains("fields")||
                   !string_array(repeat["fields"],fields,error,"ui.repeatable.fields",false)){
                    error="ui.repeatable 重复字段声明无效";return false;
                }
            }
        }
        if(ui.contains("references")){
            if(!ui["references"].is_object()){error="ui.references 必须为对象";return false;}
            for(const auto& item:ui["references"].items()){
                std::string identity,label;
                if(item.key().empty()||!item.value().is_object()||!item.value().contains("identity")||
                   !optional_string(item.value(),"identity",identity)||identity.empty()||
                   !optional_string(item.value(),"label_field",label)||(item.value().contains("label_field")&&label.empty())){
                    error="ui.references 引用声明无效";return false;
                }
                const auto& reference=item.value();
                if(reference.contains("through")&&(!reference["through"].is_string()||reference["through"].get<std::string>().empty()||
                   reference.contains("project")||reference.contains("via")||reference.contains("recursive")||reference.contains("fallback_field"))){
                    error="ui.references through 只允许沿目标契约的一个已声明引用继续解析";return false;
                }
                for(const auto key:{"field","fallback_field"})if(reference.contains(key)&&(!reference[key].is_string()||reference[key].get<std::string>().empty())){error="ui.references 来源字段无效";return false;}
                if(reference.contains("project")){
                    const auto& project=reference["project"];std::string target,key,name;
                    if(!project.is_object()||!project.contains("identity")||!optional_string(project,"identity",target)||target.empty()||
                       !project.contains("field")||!optional_string(project,"field",key)||key.empty()||!optional_string(project,"label_field",name)||(project.contains("label_field")&&name.empty())){
                        error="ui.references project 声明无效";return false;
                    }
                }
                if(reference.contains("recursive")&&(!reference["recursive"].is_boolean()||
                   (reference["recursive"]==true&&(!reference.contains("direction")||!reference["direction"].is_string()||reference["direction"]!="inverse"||identity!=contract.identity||reference.contains("via")||reference.contains("project"))))){
                    error="ui.references recursive 仅允许同实体的直接反向关系";return false;
                }
                if(reference.contains("direction")&&(!reference["direction"].is_string()||reference["direction"]!="inverse"||
                   !reference.contains("field")||!reference["field"].is_string()||reference["field"].get<std::string>().empty())){
                    error="ui.references 反向引用声明无效";return false;
                }
                if(reference.contains("role")&&(!reference["role"].is_string()||reference["role"].get<std::string>().empty())){
                    error="ui.references 角色声明无效";return false;
                }
                if(reference.contains("via")){
                    if(!reference["via"].is_string()||reference.value("direction",std::string())!="inverse"||
                       !ui["references"].contains(reference["via"].get<std::string>())){error="ui.references via 必须引用同契约的直接反向关系";return false;}
                    const auto& via=ui["references"][reference["via"].get<std::string>()];
                    if(!via.is_object()||!via.contains("direction")||!via["direction"].is_string()||via["direction"]!="inverse"||via.contains("via")){error="ui.references via 仅允许一层直接反向关系";return false;}
                }
            }
        }
        contract.ui=ui;
        if(ui.contains("value_fields")){
            if(!ui["value_fields"].is_object()){error="ui.value_fields 必须为对象";return false;}
            for(const auto& item:ui["value_fields"].items()){
                const auto& value=item.value();std::string reference,selector;
                if(item.key().empty()||!value.is_object()||value.size()!=2||!value.contains("reference")||!value.contains("field_from")||
                   !optional_string(value,"reference",reference)||reference.empty()||!optional_string(value,"field_from",selector)||selector.empty()||
                   !ui.contains("references")||!ui["references"].contains(reference)||ui["references"].contains(item.key())||ui["value_fields"].contains(selector)){
                    error="ui.value_fields 必须声明已有引用及明确的来源字段";return false;
                }
            }
        }
        if(ui.contains("summary_fields")){
            if(!ui["summary_fields"].is_object()){error="ui.summary_fields 必须为对象";return false;}
            for(const auto& item:ui["summary_fields"].items()){
                fields.clear();if(item.key().empty()||!string_array(item.value(),fields,error,"ui.summary_fields",false))return false;
                for(const auto& key:fields)if(!ui.contains("references")||!ui["references"].contains(key)||ui["summary_fields"].contains(key)){
                    error="ui.summary_fields 只允许直接汇总已声明引用";return false;
                }
            }
        }
    }
    if (j.contains("row_version")) {
        if (!j["row_version"].is_number_integer() || j["row_version"].get<int>() < 1) {
            error = "row_version 必须为正整数: " + contract.file;
            return false;
        }
        contract.row_version = j["row_version"].get<int>();
    }

    if (!j.contains("key_fields") ||
        !string_array(j["key_fields"], contract.key_fields, error,
                      "key_fields", false)) {
        if (error.empty()) error = "契约缺少 key_fields: " + contract.file;
        return false;
    }
    if(j.contains("required_fields")){
        if(!string_array(j["required_fields"],contract.required_fields,error,"required_fields",true))return false;
        for(const auto& field:contract.required_fields)if(trim_copy(field)!=field||field.find('*')!=std::string::npos||std::any_of(field.begin(),field.end(),[](unsigned char c){return std::iscntrl(c)!=0;})){
            error="required_fields 必须为明确字段名";return false;
        }
    }
    if(contract.ui.contains("id_generator")){
        const auto& generator=contract.ui["id_generator"];
        if(!generator.is_string()||generator!="random_hex_32"||contract.key_fields!=std::vector<std::string>{"id"}||
           (contract.defaults.contains("id")&&(!contract.defaults["id"].is_string()||!contract.defaults["id"].get<std::string>().empty()))){
            error="ui.id_generator 仅支持空默认 id 的单 id 键 random_hex_32";return false;
        }
    }
    if (j.contains("secret_fields")) {
        if (!string_array(j["secret_fields"], contract.secret_fields, error,
                          "secret_fields", true)) {
            return false;
        }
    }
    if (j.contains("hidden_fields")) {
        if (!string_array(j["hidden_fields"], contract.hidden_fields, error,
                          "hidden_fields", true)) {
            return false;
        }
    }
    if (j.contains("readonly_fields")) {
        if (!string_array(j["readonly_fields"], contract.readonly_fields, error,
                          "readonly_fields", true)) {
            return false;
        }
        for (const std::string& field : contract.readonly_fields) {
            if (std::find(contract.secret_fields.begin(),
                          contract.secret_fields.end(),
                          field) != contract.secret_fields.end()) {
                error = "readonly_fields 与 secret_fields 不能相交: " + field;
                return false;
            }
        }
    }
    if (j.contains("field_labels")) {
        if (!j["field_labels"].is_object()) {
            error = "field_labels 不是对象: " + contract.file;
            return false;
        }
        for (const auto& item : j["field_labels"].items()) {
            if (item.key().empty() || !item.value().is_string() ||
                item.value().get<std::string>().empty()) {
                error = "field_labels 含空字段或非字符串: " + item.key();
                return false;
            }
            contract.field_labels[item.key()] = item.value().get<std::string>();
        }
    }
    if (!optional_string(j, "account_field", contract.account_field)) {
        error = "契约 account_field 不是非空字符串: " + contract.file;
        return false;
    }
    if (!optional_string(j, "platform_field", contract.platform_field)) {
        error = "契约 platform_field 不是非空字符串: " + contract.file;
        return false;
    }
    if (!optional_string(j, "rev_field", contract.rev_field) ||
        !optional_string(j, "updated_ts_field", contract.updated_ts_field) ||
        !optional_string(j, "op_field", contract.op_field) ||
        !optional_string(j, "state_field", contract.state_field)) {
        error = "契约修订字段不是非空字符串: " + contract.file;
        return false;
    }
    if (j.contains("read_only_collection")) {
        if (!j["read_only_collection"].is_boolean()) {
            error = "read_only_collection 必须是布尔值: " + contract.file;
            return false;
        }
        contract.read_only_collection = j["read_only_collection"].get<bool>();
    }
    if (j.contains("time_field") && !j["time_field"].is_null()) {
        if (!j["time_field"].is_string() ||
            trim_copy(j["time_field"].get<std::string>()).empty()) {
            error = "契约 time_field 不是非空字符串: " + contract.file;
            return false;
        }
        contract.time_field = trim_copy(j["time_field"].get<std::string>());
    }
    if (j.contains("auth")) {
        if (!j["auth"].is_object()) {
            error = "契约 auth 不是对象: " + contract.file;
            return false;
        }
        const nlohmann::json& auth = j["auth"];
        if (!optional_string(auth, "host_field", contract.host_field) ||
            !optional_string(auth, "username_field", contract.username_field) ||
            !optional_string(auth, "secret_field", contract.secret_field) ||
            !optional_string(auth, "ssh_key_field", contract.ssh_key_field)) {
            error = "契约 auth 字段不是非空字符串: " + contract.file;
            return false;
        }
    }
    if(contract.ui.contains("detail_omit_fields")){
        std::vector<std::string> fields;
        if(!string_array(contract.ui["detail_omit_fields"],fields,error,"ui.detail_omit_fields",true))return false;
        for(const auto& field:fields){
            bool derived=false;
            for(const auto key:{"url_host_fields","summary_fields","value_fields"})derived|=contract.ui.contains(key)&&contract.ui[key].contains(field);
            if(const auto ref=folder_field_reference(contract,field))derived|=ref->value("direction",std::string())=="inverse"||ref->contains("project")||ref->contains("through")||ref->value("field",field)!=field;
            if(!derived||is_required_field(contract,field)||field.find('*')!=std::string::npos){error="ui.detail_omit_fields 只能省略非必填的派生展示字段";return false;}
        }
    }
    return true;
}

}  // namespace
namespace detail {
bool read_folder_contracts(std::istream& in,
                    std::vector<FileContract>& contracts, std::string& error,
                    std::string& code) {
    code.clear();
    std::set<std::string> seen;
    pipeline::JsonlReader reader(in);
    pipeline::JsonlRow input;
    while (reader.Next(input)) {
        FileContract contract;
        if (!parse_contract_line(input.object, contract, error)) {
            error = "folder-contract.jsonl 第 " + std::to_string(input.line) +
                    " 行: " + error;
            code = folder_error_code::kContractInvalid;
            return false;
        }
        if (!seen.insert(contract.file).second) {
            error = "契约文件重复: " + contract.file;
            code = folder_error_code::kContractInvalid;
            return false;
        }
        contracts.push_back(std::move(contract));
    }
    if (in.bad() || (in.fail() && !in.eof())) {
        contracts.clear();
        error = "读取 folder-contract.jsonl 失败";
        code = folder_error_code::kContractInvalid;
        return false;
    }
    if (contracts.empty()) {
        error = "folder-contract.jsonl 没有契约行";
        code = folder_error_code::kContractEmpty;
        return false;
    }
    return true;
}
}  // namespace detail
namespace {
bool load_contracts(const std::filesystem::path& path,
                    std::vector<FileContract>& contracts, std::string& error,
                    std::string& code) {
    code.clear();
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        error = "缺少 folder-contract.jsonl";
        code = folder_error_code::kContractMissing;
        return false;
    }
    return detail::read_folder_contracts(in, contracts, error, code);
}

// 解析后的实际路径必须仍是所选目录直接子文件；拒绝符号链接和路径逃逸，不能只检查文件名后缀。
bool file_is_direct_child(const std::filesystem::path& folder,
                          const std::filesystem::path& file) {
    std::error_code ec;
    if (!std::filesystem::is_regular_file(file, ec) || ec) return false;
    if (std::filesystem::is_symlink(file, ec)) return false;
    const std::filesystem::path canonical_folder =
        std::filesystem::weakly_canonical(folder, ec);
    if (ec) return false;
    const std::filesystem::path canonical_file =
        std::filesystem::weakly_canonical(file, ec);
    if (ec) return false;
    return canonical_file.parent_path() == canonical_folder;
}

bool key_value(const nlohmann::json& obj, const std::string& field,
               std::string& out) {
    if (!obj.is_object() || !obj.contains(field)) return false;
    const nlohmann::json& value = obj[field];
    if (value.is_null()) return false;
    if (value.is_string()) {
        out = trim_copy(value.get<std::string>());
    } else if (value.is_boolean()) {
        out = value.get<bool>() ? "true" : "false";
    } else if (value.is_number()) {
        out = value.dump();
    } else {
        out = value.dump();
    }
    return !out.empty();
}

bool row_key(const nlohmann::json& obj, const FileContract& contract,
             std::string& key, std::string& error) {
    nlohmann::json values = nlohmann::json::array();
    for (const std::string& field : contract.key_fields) {
        std::string value;
        if (!key_value(obj, field, value)) {
            error = "缺少非空 key 字段: " + field;
            return false;
        }
        values.push_back(value);
    }
    key = values.dump();
    return true;
}

int row_rev(const nlohmann::json& obj, const FileContract& contract) {
    if (!obj.is_object() || !obj.contains(contract.rev_field)) return 1;
    const nlohmann::json& value = obj[contract.rev_field];
    if (value.is_number_integer()) {
        const int rev = value.get<int>();
        return rev > 0 ? rev : 1;
    }
    return 1;
}

bool revision_out_of_range(const nlohmann::json& obj, const FileContract& contract) {
    const auto value = obj.find(contract.rev_field);
    if (value == obj.end() || !value->is_number_integer()) return false;
    if (value->is_number_unsigned())
        return value->get<nlohmann::json::number_unsigned_t>() >
               static_cast<nlohmann::json::number_unsigned_t>(std::numeric_limits<int>::max());
    return value->get<nlohmann::json::number_integer_t>() > std::numeric_limits<int>::max();
}

// 普通投影按 rev、时间文本和物理行序决胜；严格修订集合在此之前另行拒绝坏链。
bool better_row(const FolderRow& candidate, const FolderRow& best) {
    if (candidate.rev != best.rev) return candidate.rev > best.rev;
    if (candidate.updated_ts != best.updated_ts) {
        return candidate.updated_ts > best.updated_ts;
    }
    return candidate.line > best.line;
}

}  // namespace
namespace detail {
bool read_folder_rows(std::istream& in, const FileContract& contract, FolderFile& file,
                      std::string& error, std::string& code) {
    error.clear();
    code.clear();
    file = FolderFile{};
    file.contract = contract;
    std::map<std::string,FolderRow> revisions;
    pipeline::JsonlReader reader(in);
    pipeline::JsonlRow input;
    while (reader.Next(input)) {
        auto& obj = input.object;
        if (obj.is_discarded() || !obj.is_object()) {
            error = contract.file + " 第 " + std::to_string(input.line) +
                    " 行不是 JSON 对象";
            code = folder_error_code::kFileInvalid;
            return false;
        }
        // 行版本由数据契约声明；默认仍拒绝旧凭证 envelope，不混同 UI 定义的 v1。
        if (obj.contains("v") && obj["v"].is_number_integer() && obj["v"].get<int>() < contract.row_version) {
            error = contract.file + " 含旧版 envelope；请使用当前 JSONL 数据";
            code = folder_error_code::kFileInvalid;
            return false;
        }
        const nlohmann::ordered_json ordered =
            nlohmann::ordered_json::parse(input.text, nullptr, false);
        if (!ordered.is_discarded() && ordered.is_object()) {
            for (auto it = ordered.begin(); it != ordered.end(); ++it) {
                const std::string field = it.key();
                if (std::find(file.field_order.begin(), file.field_order.end(),
                              field) == file.field_order.end()) {
                    file.field_order.push_back(field);
                }
            }
        }
        FolderRow row;
        row.file = contract.file;
        row.line = input.line;
        row.obj = std::move(obj);
        if (!row_key(row.obj, contract, row.key, error)) {
            error = contract.file + " 第 " + std::to_string(input.line) +
                    " 行 " + error;
            code = folder_error_code::kFileInvalid;
            return false;
        }
        if (!contract.account_field.empty()) {
            std::string value;
            if (!key_value(row.obj, contract.account_field, value)) {
                error = contract.file + " 第 " + std::to_string(input.line) +
                        " 行缺少非空 " + contract.account_field;
                code = folder_error_code::kFileInvalid;
                return false;
            }
        }
        if (!contract.platform_field.empty()) {
            std::string value;
            if (!key_value(row.obj, contract.platform_field, value)) {
                error = contract.file + " 第 " + std::to_string(input.line) +
                        " 行缺少非空 " + contract.platform_field;
                code = folder_error_code::kFileInvalid;
                return false;
            }
        }
        if (revision_out_of_range(row.obj, contract)) {
            file = FolderFile{};
            error = "修订号超出范围: " + contract.file;
            code = folder_error_code::kFileInvalid;
            return false;
        }
        row.rev = row_rev(row.obj, contract);
        row.updated_ts = cred::json_string(row.obj, contract.updated_ts_field);
        row.op = cred::json_string(row.obj, contract.op_field);
        if (row.op.empty()) row.op = "create";
        row.state = cred::json_string(row.obj, contract.state_field);
        if(contract.strict_revisions){
            const auto previous=revisions.find(row.key);
            const bool first=previous==revisions.end();
            const bool deleted=!first&&(previous->second.op=="delete"||previous->second.state=="deleted");
            if(!row.obj.contains("v")||row.obj["v"]!=contract.row_version||
               !row.obj.contains(contract.identity)||!row.obj[contract.identity].is_string()||row.obj[contract.identity].get<std::string>().empty()||
               !row.obj.contains(contract.op_field)||!row.obj[contract.op_field].is_string()||
               !row.obj.contains(contract.rev_field)||!row.obj[contract.rev_field].is_number_integer()||
               (!first && previous->second.rev == std::numeric_limits<int>::max())||
               row.obj[contract.rev_field]!=(first?1:previous->second.rev+1)||row.updated_ts.empty()||
               (first?row.op!="create":deleted?row.op!="restore":row.op!="update"&&row.op!="delete")){
                error="config_revision_invalid";code=folder_error_code::kFileInvalid;return false;
            }
            revisions[row.key]=row;
        }
        file.all_rows.push_back(std::move(row));
    }
    if (in.bad() || (in.fail() && !in.eof())) {
        file = FolderFile{};
        error = "读取集合失败: " + contract.file;
        code = folder_error_code::kFileInvalid;
        return false;
    }
    // 空文件是合法注册表（例如尚未登记任何 AI 身份）。
    if (file.all_rows.empty()) {
        return true;
    }

    std::map<std::string, size_t> best;
    for (size_t i = 0; i < file.all_rows.size(); ++i) {
        const FolderRow& row = file.all_rows[i];
        const auto it = best.find(row.key);
        if (it == best.end() || better_row(row, file.all_rows[it->second])) {
            best[row.key] = i;
        }
    }
    std::set<std::string> emitted;
    for (size_t i = 0; i < file.all_rows.size(); ++i) {
        const FolderRow& row = file.all_rows[i];
        if (best[row.key] != i || !emitted.insert(row.key).second) continue;
        const bool deleted = row.op == "delete" || row.state == "deleted";
        file.all_rows[i].current = true;
        file.all_rows[i].deleted = deleted;
        file.current_rows.push_back(file.all_rows[i]);
    }
    return true;
}
}  // namespace detail
namespace {
bool load_file_rows(const std::filesystem::path& folder,
                    const FileContract& contract, FolderFile& file,
                    std::string& error, std::string& code) {
    const auto path = folder / contract.file;
    if (!file_is_direct_child(folder, path)) {
        error = "契约文件不存在或不是直接子文件: " + contract.file;
        code = folder_error_code::kFileInvalid;
        return false;
    }
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        error = "无法读取契约文件: " + contract.file;
        code = folder_error_code::kFileInvalid;
        return false;
    }
    return detail::read_folder_rows(in, contract, file, error, code);
}

bool ensure_trailing_newline(const std::filesystem::path& path,
                             std::string& error) {
    std::ifstream in(path, std::ios::binary | std::ios::ate);
    if (!in) return true;
    const std::streamoff size = in.tellg();
    if (size <= 0) return true;
    in.seekg(size - 1);
    char last = 0;
    in.get(last);
    if (last == '\n') return true;
    return append_line(path, "", error);
}

bool append_json(const std::filesystem::path& path, nlohmann::json row,
                 std::string& error) {
    ScopedLogTimer timer("folder.append");
    timer.Result("failed");
    if (!row.is_object()) {
        error = "追加行不是 JSON 对象";
        return false;
    }
    if (!ensure_trailing_newline(path, error)) return false;
    const bool saved=append_line(path, row.dump(), error);
    if(saved) Changes().Publish(ChangeKind::Folder);
    timer.Result(saved?"ok":"failed");return saved;
}

std::filesystem::path contract_path(const std::filesystem::path& folder,
                                    const FileContract& contract) {
    return folder / contract.file;
}

// 追加修订时重新读文件，取该 key 的全局最大 rev。
// 这样即使文件在视图打开期间被外部改写，新行也不会输给旧行。
}  // namespace
namespace detail {
bool scan_max_revision(std::istream& in,
                     const FileContract& contract, const std::string& key,
                     int& max_rev, bool& found, std::string& error) {
    max_rev = 0;
    found = false;
    pipeline::JsonlReader reader(in);
    pipeline::JsonlRow input;
    while (reader.Next(input)) {
        const auto& obj = input.object;
        if (obj.is_discarded() || !obj.is_object()) {
            error = contract.file + " 第 " + std::to_string(input.line) +
                    " 行不是 JSON 对象";
            return false;
        }
        std::string row_key_text;
        std::string row_error;
        if (!row_key(obj, contract, row_key_text, row_error)) {
            error = contract.file + " 第 " + std::to_string(input.line) +
                    " 行 " + row_error;
            return false;
        }
        if (row_key_text != key) continue;
        if (revision_out_of_range(obj, contract)) {
            max_rev = 0;
            found = false;
            error = "修订号超出范围: " + contract.file;
            return false;
        }
        found = true;
        max_rev = std::max(max_rev, row_rev(obj, contract));
    }
    if (in.bad() || (in.fail() && !in.eof())) {
        max_rev = 0;
        found = false;
        error = "读取文件失败: " + contract.file;
        return false;
    }
    return true;
}
}  // namespace detail
namespace {
bool max_rev_for_key(const std::filesystem::path& path,
                    const FileContract& contract, const std::string& key,
                    int& max_rev, bool& found, std::string& error) {
    max_rev = 0;
    found = false;
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        std::error_code ec;
        if(!std::filesystem::exists(path,ec)&&!ec)return true;
        error = "无法读取文件: " + contract.file;
        return false;
    }
    return detail::scan_max_revision(in, contract, key, max_rev, found, error);
}
}  // namespace

namespace {

void LogFolderFailure(FolderLoad& load) {
    if (load.code.empty()) load.code = folder_error_code::kFolderInvalid;
    const std::string folder_name = load.folder.filename().u8string();
    LogWrite(LogLevel::Error, "folder.load.failed",
             {{"code", load.code},
              {"folder", folder_name},
              {"error", load.error}});
}

}  // namespace

FolderFile load_folder_file(const std::filesystem::path& path,const FileContract& contract,std::string& error){
    FolderFile file;auto source=contract;source.file=path.filename().u8string();std::string code;error.clear();
    load_file_rows(path.parent_path(),source,file,error,code);return file;
}

FolderLoad load_folder(const std::filesystem::path& folder) {
    FolderLoad load;
    load.folder = folder;
    std::error_code ec;
    if (!std::filesystem::is_directory(folder, ec) || ec) {
        load.error = "路径不是文件夹";
        load.code = folder_error_code::kFolderUnavailable;
        LogFolderFailure(load);
        return load;
    }

    std::vector<FileContract> contracts;
    if (!load_contracts(folder / "folder-contract.jsonl", contracts, load.error,
                        load.code)) {
        LogFolderFailure(load);
        return load;
    }

    std::vector<FileContract> expanded;
    std::vector<FileContract> patterns;
    std::set<std::string> contract_files;
    for (const FileContract& contract : contracts) {
        if(contract.file.find('*')!=std::string::npos){
            patterns.push_back(contract);
        }else{contract_files.insert(contract.file);expanded.push_back(contract);}
    }
    const auto fixed_count=expanded.size();
    std::filesystem::directory_iterator it(folder, ec), end;
    if (!ec) {
        for (; it != end; it.increment(ec)) {
            if (ec) break;
            const auto& entry = *it;
            const bool regular = entry.is_regular_file(ec);
            if (ec) break;
            if (!regular) continue;
            const std::string name = entry.path().filename().u8string();
            if (name == "folder-contract.jsonl" || !ends_with_jsonl(name)) continue;
            if (contract_files.find(name) == contract_files.end()) {
                const FileContract* matched=nullptr;
                for(const auto& pattern:patterns){
                    const auto star=pattern.file.find('*');
                    const auto prefix=pattern.file.substr(0,star),suffix=pattern.file.substr(star+1);
                    if(name.size()<prefix.size()+suffix.size()||name.compare(0,prefix.size(),prefix)!=0||name.compare(name.size()-suffix.size(),suffix.size(),suffix)!=0)continue;
                    if(matched){load.error="文件匹配多个通配契约: "+name;load.code=folder_error_code::kContractInvalid;LogFolderFailure(load);return load;}
                    matched=&pattern;
                }
                if(!matched){load.error="缺少契约: "+name;load.code=folder_error_code::kContractMissing;LogFolderFailure(load);return load;}
                auto actual=*matched;actual.file=name;expanded.push_back(std::move(actual));contract_files.insert(name);
            }
        }
    }
    if (ec) {
        load.error = "无法完整枚举凭证夹";
        load.code = folder_error_code::kFolderUnavailable;
        LogFolderFailure(load);
        return load;
    }

    // 通配规则只投影实际直接子文件，不伪造空设备或占位数据。
    std::sort(expanded.begin()+fixed_count,expanded.end(),[](const auto& a,const auto& b){return a.file<b.file;});
    for (const FileContract& contract : expanded) {
        FolderFile file;
        if (!load_file_rows(folder, contract, file, load.error, load.code)) {
            LogFolderFailure(load);
            return load;
        }
        load.files.push_back(std::move(file));
    }
    if (load.files.empty()) {
        load.error = "契约没有文件";
        load.code = folder_error_code::kContractEmpty;
        LogFolderFailure(load);
        return load;
    }
    load.ok = true;
    load.code.clear();
    return load;
}

bool append_create_unlocked(const std::filesystem::path& folder,
                            const FileContract& contract,
                            const nlohmann::json& row, std::string& error) {
    if (contract.read_only_collection) { error = "集合只读"; return false; }
    if (!row.is_object()) {
        error = "新增行不是 JSON 对象";
        return false;
    }
    std::string key;
    if (!row_key(row, contract, key, error)) return false;
    const std::filesystem::path path = contract_path(folder, contract);
    int max_rev = 0;
    bool found = false;
    if (!max_rev_for_key(path, contract, key, max_rev, found, error)) {
        return false;
    }
    if (found) {
        error = "key 已存在，请编辑现有记录: " + key;
        return false;
    }
    const std::string timestamp = now_iso8601_utc();
    nlohmann::json copy = row;
    if (!copy.contains("entity") && !contract.identity.empty()) {
        copy["entity"] = contract.identity;
    }
    copy[contract.rev_field] = 1;
    copy[contract.op_field] = "create";
    copy[contract.updated_ts_field] = timestamp;
    if (!copy.contains("created_ts") || !copy["created_ts"].is_string() ||
        copy["created_ts"].get<std::string>().empty()) {
        copy["created_ts"] = timestamp;
    }
    if (!copy.contains("created") || !copy["created"].is_string() ||
        copy["created"].get<std::string>().empty()) {
        copy["created"] = today_iso();
    }
    if (!copy.contains("origin") || !copy["origin"].is_string() ||
        copy["origin"].get<std::string>().empty()) {
        copy["origin"] = "manual";
    }
    if (!copy.contains(contract.state_field) ||
        !copy[contract.state_field].is_string() ||
        copy[contract.state_field].get<std::string>().empty()) {
        copy[contract.state_field] = "active";
    }
    if(!validate_required_fields(contract,copy,error))return false;
    return append_json(path, std::move(copy), error);
}

namespace {
enum class RevisionOperation { Update, Delete, Restore, HistoryRestore };

// 普通集合恢复保留历史源语义；严格集合的历史恢复单独校验当前修订并选择合法操作。
// update/delete 对比当前最大 rev；所有路径都追加 max_rev+1，不允许整数溢出。
bool append_revision_unlocked(const std::filesystem::path& folder,
                              const FileContract& contract, const FolderRow& current,
                              const nlohmann::json& updated, RevisionOperation operation,
                              std::string& error) {
    if (contract.read_only_collection) { error = "集合只读"; return false; }
    std::string key;
    if (!row_key(current.obj, contract, key, error)) return false;
    if (operation == RevisionOperation::Update) {
        std::string new_key;
        if (!row_key(updated, contract, new_key, error)) return false;
        if (key != new_key) {
            error = "编辑不能修改 key 字段";
            return false;
        }
    }
    const auto path = contract_path(folder, contract);
    int max_rev = 0;
    bool found = false;
    if (!max_rev_for_key(path, contract, key, max_rev, found, error)) return false;
    const bool restoring = operation == RevisionOperation::Restore || operation == RevisionOperation::HistoryRestore;
    if (!restoring && (!found || max_rev != current.rev)) {
        error = "记录已被其他写入者更新，请重载后再试";
        return false;
    }
    if (max_rev == std::numeric_limits<int>::max()) {
        error = "修订号已达到上限";
        return false;
    }
    // 严格配置恢复旧内容时仍遵守当前状态机：有效记录追加 update，墓碑追加 restore。
    if (restoring && contract.strict_revisions) {
        const auto latest = load_folder_file(path, contract, error);
        if (!error.empty()) return false;
        const auto row = std::find_if(latest.current_rows.begin(), latest.current_rows.end(),
            [&](const auto& candidate) { return candidate.key == key; });
        if (row == latest.current_rows.end()) { error = "恢复目标不存在"; return false; }
        if (!row->deleted && operation == RevisionOperation::Restore) {
            error = "严格集合只能恢复已删除记录";
            return false;
        }
        operation = row->deleted ? RevisionOperation::Restore : RevisionOperation::Update;
    }
    if (operation == RevisionOperation::HistoryRestore) operation = RevisionOperation::Restore;
    const auto timestamp = now_iso8601_utc();
    nlohmann::json copy = updated;
    copy[contract.rev_field] = max_rev + 1;
    copy[contract.op_field] = operation == RevisionOperation::Update ? "update" :
                              operation == RevisionOperation::Delete ? "delete" : "restore";
    copy[contract.updated_ts_field] = timestamp;
    if (restoring) copy[contract.state_field] = "active";
    if(operation==RevisionOperation::Update&&!validate_required_fields(contract,copy,error))return false;
    return append_json(path, std::move(copy), error);
}
}  // namespace

FolderWriteSession::~FolderWriteSession() {
#if defined(_WIN32)
    if (handle_) CloseHandle(static_cast<HANDLE>(handle_));
#endif
}

bool FolderWriteSession::Acquire(const std::filesystem::path& target_file,
                                 std::string& error) {
#if defined(_WIN32)
    if (handle_) return true;
    std::error_code ec;
    const std::filesystem::path parent = target_file.parent_path();
    if (!parent.empty()) {
        std::filesystem::create_directories(parent, ec);
        if (ec) {
            error = "无法创建目标文件目录";
            return false;
        }
    }
    const std::filesystem::path lock = target_file.wstring() + L".lock";
    handle_ = CreateFileW(lock.c_str(), GENERIC_READ | GENERIC_WRITE, 0,
                          nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL,
                          nullptr);
    if (handle_ == INVALID_HANDLE_VALUE) {
        handle_ = nullptr;
        error = "目标文件被其他写入者占用";
        return false;
    }
    return true;
#else
    (void)target_file;
    error = "folder 写入锁仅在 Windows 实现";
    return false;
#endif
}

bool append_create(const std::filesystem::path& folder,
                   const FileContract& contract, const nlohmann::json& row,
                   std::string& error) {
    FolderWriteSession session;
    if (!session.Acquire(contract_path(folder, contract), error)) return false;
    return append_create_unlocked(folder, contract, row, error);
}

bool append_create(const std::filesystem::path& folder,
                   const FileContract& contract, const nlohmann::json& row,
                   FolderWriteSession& session, std::string& error) {
// 这个重载以调用方已持锁为前提；session 参数本身不检查锁目标或替调用方 Acquire。
    (void)session;
    return append_create_unlocked(folder, contract, row, error);
}

bool append_update(const std::filesystem::path& folder,
                   const FileContract& contract, const FolderRow& current,
                   const nlohmann::json& updated, std::string& error) {
    FolderWriteSession session;
    if (!session.Acquire(contract_path(folder, contract), error)) return false;
    return append_revision_unlocked(folder, contract, current, updated, RevisionOperation::Update, error);
}

bool append_update(const std::filesystem::path& folder,
                   const FileContract& contract, const FolderRow& current,
                   const nlohmann::json& updated, FolderWriteSession& session,
                   std::string& error) {
    (void)session;
    return append_revision_unlocked(folder, contract, current, updated, RevisionOperation::Update, error);
}

std::string save_config_record(const std::filesystem::path& folder, const FileContract& contract,
                               const FolderRow* current, const nlohmann::json& value,
                               const std::string& occupied_create_error) {
    const auto path = folder / contract.file;
    FolderWriteSession lock;
    std::string error;
    if (!lock.Acquire(path, error)) return "config_locked";
    const auto file = load_folder_file(path, contract, error);
    if (!error.empty()) return "config_invalid";
    if (!current && !occupied_create_error.empty() && !file.current_rows.empty())
        return occupied_create_error;
    const bool saved = current ? append_update(folder, contract, *current, value, lock, error)
                               : append_create(folder, contract, value, lock, error);
    return saved ? std::string{} : error;
}

bool append_delete(const std::filesystem::path& folder,
                   const FileContract& contract, const FolderRow& current,
                   std::string& error) {
    FolderWriteSession session;
    if (!session.Acquire(contract_path(folder, contract), error)) return false;
    return append_revision_unlocked(folder, contract, current, current.obj, RevisionOperation::Delete, error);
}

bool append_delete(const std::filesystem::path& folder,
                   const FileContract& contract, const FolderRow& current,
                   FolderWriteSession& session, std::string& error) {
    (void)session;
    return append_revision_unlocked(folder, contract, current, current.obj, RevisionOperation::Delete, error);
}

bool append_restore(const std::filesystem::path& folder,
                    const FileContract& contract, const FolderRow& current,
                    std::string& error) {
    FolderWriteSession session;
    if (!session.Acquire(contract_path(folder, contract), error)) return false;
    return append_revision_unlocked(folder, contract, current, current.obj, RevisionOperation::Restore, error);
}

bool append_history_restore(const std::filesystem::path& folder,
                            const FileContract& contract, const FolderRow& historical,
                            int expected_revision, std::string& error) {
    if (contract.read_only_collection) { error = "集合只读"; return false; }
    FolderWriteSession session;
    if (!session.Acquire(contract_path(folder, contract), error)) return false;
    int revision = 0; bool found = false;
    if (!max_rev_for_key(contract_path(folder, contract), contract, historical.key, revision, found, error)) return false;
    if (contract.strict_revisions && (!found || revision != expected_revision)) {
        error = "记录已被其他写入者更新，请重载后再试";
        return false;
    }
    return append_revision_unlocked(folder, contract, historical, historical.obj,
                                    RevisionOperation::HistoryRestore, error);
}

bool append_restore(const std::filesystem::path& folder,
                    const FileContract& contract, const FolderRow& current,
                    FolderWriteSession& session, std::string& error) {
    (void)session;
    return append_revision_unlocked(folder, contract, current, current.obj, RevisionOperation::Restore, error);
}

}  // namespace cred
