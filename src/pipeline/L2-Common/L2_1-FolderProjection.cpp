// 把文件契约和当前 JSON 转换为字段顺序、分组、标签和编辑/显示值。
// 原资料仍在 JSON 内；JSON Pointer 只是访问路径，不建立第二份可编辑字段库。
// 隐藏/只读/秘密提示在此收紧呈现，但不替代授权与专用 writer 的业务校验。
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include "pipeline/L2-Common/L2_1-SnapshotQuery.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <ctime>
#include <tuple>
#include <set>

#if defined(_WIN32)
#include <windows.h>
#endif

namespace cred {

bool same_folder_snapshot(const FolderLoad& left, const FolderLoad& right) {
    const auto contract = [](const FileContract& c) {
        return std::tie(c.v,c.row_version,c.kind,c.file,c.label,c.identity,c.key_fields,c.required_fields,
            c.account_field,c.platform_field,c.secret_fields,c.hidden_fields,c.readonly_fields,
            c.read_only_collection,c.field_labels,c.defaults,c.ui,c.strict_revisions,c.rev_field,
            c.updated_ts_field,c.op_field,c.state_field,c.time_field,c.host_field,
            c.username_field,c.secret_field,c.ssh_key_field);
    };
    const auto rows = [](const std::vector<FolderRow>& a,const std::vector<FolderRow>& b) {
        if(a.size()!=b.size())return false;
        for(size_t i=0;i<a.size();++i) {
            const auto& x=a[i];const auto& y=b[i];
            if(std::tie(x.file,x.line,x.obj,x.key,x.rev,x.updated_ts,x.op,x.state,x.current,x.deleted)!=
               std::tie(y.file,y.line,y.obj,y.key,y.rev,y.updated_ts,y.op,y.state,y.current,y.deleted))return false;
        }
        return true;
    };
    if(std::tie(left.ok,left.folder,left.warnings,left.error,left.code)!=
       std::tie(right.ok,right.folder,right.warnings,right.error,right.code)||left.files.size()!=right.files.size())return false;
    for(size_t i=0;i<left.files.size();++i) {
        const auto& a=left.files[i];const auto& b=right.files[i];
        if(contract(a.contract)!=contract(b.contract)||a.field_order!=b.field_order||a.warnings!=b.warnings||
           !rows(a.current_rows,b.current_rows)||!rows(a.all_rows,b.all_rows))return false;
    }
    return true;
}

bool field_matches(const std::string& pattern,const std::string& field){
    if(pattern==field)return true;
    if(pattern.empty()||pattern.back()!='*'||field.size()<pattern.size())return false;
    const auto prefix=pattern.substr(0,pattern.size()-1);
    return field.compare(0,prefix.size(),prefix)==0&&field[prefix.size()]!='0'&&
        std::all_of(field.begin()+prefix.size(),field.end(),[](unsigned char c){return std::isdigit(c)!=0;});
}

bool field_or_child_matches(const std::string& pattern, const std::string& field) {
    return field_matches(pattern, field) ||
        (!field.empty() && field.front() == '/' && field.rfind("/" + pattern + "/", 0) == 0);
}

bool is_secret_field(const FileContract& contract, const std::string& field) {
    return std::any_of(contract.secret_fields.begin(),contract.secret_fields.end(),
        [&](const auto& pattern){return field_or_child_matches(pattern,field);});
}

bool is_public_label_field(const FileContract& contract,const std::string& field) {
    return !is_secret_field(contract,field)&&std::none_of(contract.hidden_fields.begin(),contract.hidden_fields.end(),
        [&](const auto& pattern){return field_or_child_matches(pattern,field);});
}

bool is_readonly_field(const FileContract& contract, const std::string& field) {
    for(const auto key:{"url_host_fields","summary_fields","value_fields"})if(contract.ui.contains(key)&&contract.ui[key].contains(field))return true;
    if(const auto reference=folder_field_reference(contract,field);reference&&(reference->value("direction",std::string())=="inverse"||reference->contains("project")||reference->contains("through")||reference->value("field",field)!=field))return true;
    return std::any_of(contract.readonly_fields.begin(),contract.readonly_fields.end(),[&](const auto& key){return field_or_child_matches(key,field);});
}

bool is_required_field(const FileContract& contract,const std::string& field){
    return std::find(contract.key_fields.begin(),contract.key_fields.end(),field)!=contract.key_fields.end()||
        std::find(contract.required_fields.begin(),contract.required_fields.end(),field)!=contract.required_fields.end();
}

bool validate_required_fields(const FileContract& contract,const nlohmann::json& row,std::string& error){
    for(const auto* fields:{&contract.key_fields,&contract.required_fields})for(const auto& field:*fields){
        const auto value=folder_field_value(row,field);
        if(!value||value->is_null()||(value->is_string()&&value->get<std::string>().empty())){error="缺少必填字段: "+field;return false;}
    }
    return true;
}

const nlohmann::json* folder_field_value(const nlohmann::json& row,const std::string& field){
    if(!row.is_object()||field.empty())return nullptr;
    if(row.contains(field))return &row[field];
    if(field.front()=='/')try{const auto pointer=nlohmann::json::json_pointer(field);return row.contains(pointer)?&row.at(pointer):nullptr;}catch(const nlohmann::json::exception&){return nullptr;}
    return nullptr;
}
void set_folder_field(nlohmann::json& row,const std::string& field,nlohmann::json value){
    if(row.contains(field))row[field]=std::move(value);
    else if(!field.empty()&&field.front()=='/')row[nlohmann::json::json_pointer(field)]=std::move(value);
    else row[field]=std::move(value);
}
void erase_folder_field(nlohmann::json& row,const std::string& field){
    if(row.contains(field))row.erase(field);
    else if(!field.empty()&&field.front()=='/'){
        const auto pointer=nlohmann::json::json_pointer(field);if(row.contains(pointer))row.at(pointer.parent_pointer()).erase(pointer.back());
    }else row.erase(field);
}
const nlohmann::json* folder_field_reference(const FileContract& contract,const std::string& field){
    if(contract.ui.contains("references"))for(const auto& item:contract.ui["references"].items())if(field_matches(item.key(),field))return &item.value();
    return nullptr;
}
std::vector<std::string> folder_record_fields(const FileContract& contract,const nlohmann::json& row){
    std::vector<std::string> fields;if(!row.is_object())return fields;
    for(const auto& item:row.items()){
        const auto expand=contract.ui.find("expand_objects");
        if(item.value().is_object()&&expand!=contract.ui.end()&&std::find(expand->begin(),expand->end(),item.key())!=expand->end()){
            for(const auto& child:item.value().items()){
                std::string escaped;for(const auto c:child.key())escaped+=c=='~'?"~0":c=='/'?"~1":std::string(1,c);
                fields.push_back("/"+item.key()+"/"+escaped);
            }
        }else fields.push_back(item.key());
    }return fields;
}

std::string field_label(const FileContract& contract, const std::string& field) {
    const auto it = contract.field_labels.find(field);
    if(it!=contract.field_labels.end())return it->second;
    for(const auto& [pattern,label]:contract.field_labels)if(pattern!=field&&field_matches(pattern,field)){
        auto result=label;const auto number=field.substr(pattern.size()-1);
        size_t marker=0;while((marker=result.find('*',marker))!=std::string::npos){result.replace(marker,1,number);marker+=number.size();}
        return result;
    }
    return field;
}

// 先消费显式分组再补未列字段，防止类型变体隐藏的字段从“其他”组重新冒出。
std::vector<FileFieldGroup> folder_field_groups(const FileContract& contract,const std::vector<std::string>& fields,const nlohmann::json* current){
    std::vector<FileFieldGroup> result;std::set<std::string> used;
    std::set<std::string> typed,active;std::string selector;
    if(current&&contract.ui.contains("type_view")){
        const auto& view=contract.ui["type_view"];selector=view["selector"];
        const auto value=folder_field_value(*current,selector);
        const auto type=value&&(value->is_string()||value->is_boolean())?field_raw(*current,selector):std::string();
        if(value&&view["variants"].contains(type)){
            for(const auto& variant:view["variants"].items())for(const auto& group:variant.value()["groups"])typed.insert(group.get<std::string>());
            for(const auto& group:view["variants"][type]["groups"])active.insert(group.get<std::string>());
        }
    }
    if(contract.ui.contains("groups"))for(const auto& group:contract.ui["groups"]){
        FileFieldGroup entry{group["id"],group["label"],{},group.value("collapsed",false)};
        const bool inactive=typed.count(entry.id)&&!active.count(entry.id);
        if(inactive)entry.collapsed=true;
        for(const auto& pattern:group["fields"])for(const auto& field:fields)
            if(field_matches(pattern.get<std::string>(),field)&&used.insert(field).second){
                // 未激活类型仅省略不存在的字段；标记已消费，不能从补充分组重新出现。
                if(!inactive||field==selector||is_required_field(contract,field)||folder_field_value(*current,field))entry.fields.push_back(field);
            }
        // 重复元组按编号相邻显示，例如登录名-1、密码-1，再到下一组。
        if(contract.ui.contains("repeatable"))for(const auto& repeat:contract.ui["repeatable"])if(repeat["group"]==entry.id){
            std::vector<size_t> positions;std::vector<std::pair<std::string,size_t>> members;
            for(size_t i=0;i<entry.fields.size();++i)for(size_t b=0;b<repeat["fields"].size();++b){
                const auto base=repeat["fields"][b].get<std::string>();
                if(field_matches(base+"-*",entry.fields[i])){positions.push_back(i);members.push_back({entry.fields[i],b});break;}
            }
            std::stable_sort(members.begin(),members.end(),[&](const auto& a,const auto& b){
                const auto suffix=[&](const auto& item){return item.first.substr(repeat["fields"][item.second].template get<std::string>().size()+1);};
                const auto x=suffix(a),y=suffix(b);return std::make_tuple(x.size(),x,a.second)<std::make_tuple(y.size(),y,b.second);
            });
            for(size_t i=0;i<positions.size();++i)entry.fields[positions[i]]=members[i].first;
        }
        if(!inactive||!entry.fields.empty())result.push_back(std::move(entry));
    }
    std::vector<std::string> remaining;for(const auto& field:fields)if(!used.count(field))remaining.push_back(field);
    if(!remaining.empty()){
        const auto unlisted=contract.ui.value("unlisted_group",std::string());
        auto extra=std::find_if(result.begin(),result.end(),[&](const auto& group){return !unlisted.empty()&&group.id==unlisted;});
        if(extra!=result.end())extra->fields.insert(extra->fields.end(),remaining.begin(),remaining.end());
        else result.push_back({{}, {},std::move(remaining),false});
    }
    return result;
}

namespace {

bool is_hidden_field(const FileContract& contract,
                     const std::string& field) {
    return std::any_of(contract.hidden_fields.begin(),contract.hidden_fields.end(),[&](const auto& key){return field_or_child_matches(key,field);});
}

bool system_field(const FileContract& contract,const std::string& field){
    for(const auto& key:{std::string("id"),std::string("v"),std::string("entity"),std::string("origin"),std::string("created"),std::string("created_ts"),std::string("updated_ts"),std::string("rev"),std::string("op"),contract.rev_field,contract.op_field,contract.updated_ts_field})
        if(key==field||(!field.empty()&&field.front()=='/'&&field.rfind("/"+key+"/",0)==0))return true;
    return false;
}

bool declared_field(const FileContract& contract,const std::string& field){
    const auto matches=[&](const auto& patterns){return std::any_of(patterns.begin(),patterns.end(),[&](const auto& key){return field_matches(key,field);});};
    if(system_field(contract,field)||is_required_field(contract,field)||is_hidden_field(contract,field)||is_secret_field(contract,field)||is_readonly_field(contract,field)||
       matches(contract.key_fields)||matches(contract.required_fields)||matches(contract.readonly_fields)||matches(contract.hidden_fields))return true;
    for(const auto& label:contract.field_labels)if(field_matches(label.first,field))return true;
    if(contract.defaults.contains(field))return true;
    for(const auto& key:{contract.account_field,contract.platform_field,contract.host_field,contract.username_field,contract.secret_field,contract.ssh_key_field,contract.state_field})if(!key.empty()&&key==field)return true;
    if(contract.time_field&&*contract.time_field==field)return true;
    for(const auto key:{"columns","expand_objects","removable_fields","link_fields"})if(contract.ui.contains(key))for(const auto& pattern:contract.ui[key])if(field_matches(pattern.get<std::string>(),field))return true;
    if(contract.ui.contains("groups"))for(const auto& group:contract.ui["groups"])for(const auto& pattern:group["fields"])if(field_matches(pattern.get<std::string>(),field))return true;
    if(contract.ui.contains("repeatable"))for(const auto& repeat:contract.ui["repeatable"])for(const auto& base:repeat["fields"])if(field_matches(base.get<std::string>()+"-*",field))return true;
    for(const auto key:{"column_labels","references","url_host_fields","summary_fields","value_fields"})if(contract.ui.contains(key))for(const auto& item:contract.ui[key].items())if(field_matches(item.key(),field))return true;
    if(contract.ui.contains("references"))for(const auto& item:contract.ui["references"].items())for(const auto key:{"field","fallback_field"})if(item.value().contains(key)&&field_matches(item.value()[key].get<std::string>(),field))return true;
    if(contract.ui.contains("url_host_fields"))for(const auto& item:contract.ui["url_host_fields"].items())if(field_matches(item.value().get<std::string>(),field))return true;
    if(contract.ui.contains("value_fields"))for(const auto& item:contract.ui["value_fields"].items())if(field_matches(item.value()["field_from"].get<std::string>(),field))return true;
    return false;
}

bool omitted_detail_field(const FileContract& contract,const std::string& field){
    return contract.ui.contains("detail_omit_fields")&&std::find(contract.ui["detail_omit_fields"].begin(),contract.ui["detail_omit_fields"].end(),field)!=contract.ui["detail_omit_fields"].end();
}

bool any_current_value(const FolderFile& file, const std::string& field) {
    for (const FolderRow& row : file.current_rows) {
        if (!field_raw(row.obj, field).empty()) return true;
    }
    return false;
}

bool any_current_field(const FolderFile& file,const std::string& field){
    return std::any_of(file.current_rows.begin(),file.current_rows.end(),[&](const auto& row){return !row.deleted&&folder_field_value(row.obj,field);});
}

std::vector<std::string> fallback_fields(const FolderFile& file) {
    std::vector<std::string> fields;
    for (const FolderRow& row : file.current_rows) {
        if (!row.obj.is_object()) continue;
        for (auto it = row.obj.begin(); it != row.obj.end(); ++it) {
            if (std::find(fields.begin(), fields.end(), it.key()) ==
                fields.end()) {
                fields.push_back(it.key());
            }
        }
    }
    std::sort(fields.begin(), fields.end());
    return fields;
}

std::vector<std::string> expanded_fields(const FolderFile& file){
    auto fields=file.field_order.empty()?fallback_fields(file):file.field_order;
    for(const auto key:{"url_host_fields","summary_fields","value_fields"})if(file.contract.ui.contains(key))for(const auto& item:file.contract.ui[key].items())fields.push_back(item.key());
    if(file.contract.ui.contains("expand_objects"))for(const auto& object:file.contract.ui["expand_objects"]){
        const auto key=object.get<std::string>();fields.erase(std::remove(fields.begin(),fields.end(),key),fields.end());
        for(const auto& row:file.current_rows)for(const auto& field:folder_record_fields(file.contract,row.obj))
            if(field.rfind("/"+key+"/",0)==0&&std::find(fields.begin(),fields.end(),field)==fields.end())fields.push_back(field);
    }
    if(file.contract.ui.contains("references"))for(const auto& item:file.contract.ui["references"].items())
        if(item.value().value("direction",std::string())=="inverse"||item.value().contains("project")||item.value().contains("through")||item.value().value("field",item.key())!=item.key())fields.push_back(item.key());
    return fields;
}

}  // namespace

bool folder_field_removable(const FileContract& contract,const std::string& field){
    return contract.ui.value("custom_fields",false)&&!contract.read_only_collection&&!is_required_field(contract,field)&&
        !is_readonly_field(contract,field)&&!is_hidden_field(contract,field)&&!system_field(contract,field);
}

bool folder_custom_field_key_valid(const FileContract& contract,const std::string& field){
    return !field.empty()&&field.find_first_of("/*") == std::string::npos&&
        !std::isspace(static_cast<unsigned char>(field.front()))&&!std::isspace(static_cast<unsigned char>(field.back()))&&
        std::none_of(field.begin(),field.end(),[](unsigned char c){return std::iscntrl(c)!=0;})&&!declared_field(contract,field);
}

std::vector<std::string> derive_table_fields(const FolderFile& file) {
    std::vector<std::string> fields;
    if(file.contract.ui.contains("columns")){
        for(const auto& value:file.contract.ui["columns"]){const auto field=value.get<std::string>();if(!is_hidden_field(file.contract,field)&&!is_secret_field(file.contract,field))fields.push_back(field);}
        if(file.contract.ui.value("append_columns",false)){
            const auto order=file.field_order.empty()?fallback_fields(file):file.field_order;
            const auto before=file.contract.ui.value("append_columns_before",std::string());
            for(const auto& field:order)if(folder_custom_field_key_valid(file.contract,field)&&any_current_field(file,field)&&std::find(fields.begin(),fields.end(),field)==fields.end())fields.insert(std::find(fields.begin(),fields.end(),before),field);
        }
        return fields;
    }
    const std::vector<std::string> fallback =
        file.field_order.empty() ? fallback_fields(file)
                                 : std::vector<std::string>();
    const std::vector<std::string>& order =
        file.field_order.empty() ? fallback : file.field_order;
    for (const std::string& field : order) {
        if (is_hidden_field(file.contract, field)) continue;
        if (is_secret_field(file.contract, field)) continue;
        if (any_current_value(file, field)) fields.push_back(field);
    }
    if (fields.empty()) {
        for (const std::string& field : order) {
            if (!is_hidden_field(file.contract, field) &&
                !is_secret_field(file.contract, field)) {
                fields.push_back(field);
            }
        }
    }
    return fields;
}

std::vector<std::string> derive_detail_fields(const FolderFile& file,const FolderRow* current) {
    std::vector<std::string> fields;
    auto order=expanded_fields(file);
    if(current)for(const auto& field:folder_record_fields(file.contract,current->obj))
        if(std::find(order.begin(),order.end(),field)==order.end())order.push_back(field);
    if(current)for(const auto* required:{&file.contract.key_fields,&file.contract.required_fields})for(const auto& field:*required)
        if(std::find(order.begin(),order.end(),field)==order.end())order.push_back(field);
    const auto selector=file.contract.ui.contains("type_view")?file.contract.ui["type_view"]["selector"].get<std::string>():std::string();
    if(!selector.empty()&&std::find(order.begin(),order.end(),selector)==order.end())order.push_back(selector);
    for (const std::string& field : order) {
        if (is_hidden_field(file.contract, field)) continue;
        if (omitted_detail_field(file.contract, field)) continue;
        bool derived=false;for(const auto key:{"url_host_fields","summary_fields","value_fields"})derived|=file.contract.ui.contains(key)&&file.contract.ui[key].contains(field);
        if(field==selector||is_required_field(file.contract,field)||folder_field_reference(file.contract,field)||derived||
           (current?folder_field_value(current->obj,field)!=nullptr:
            any_current_value(file,field)||is_readonly_field(file.contract,field)||(file.contract.ui.value("custom_fields",false)&&folder_custom_field_key_valid(file.contract,field)&&any_current_field(file,field))))fields.push_back(field);
    }
    if(!file.contract.ui.empty()){
        std::vector<std::string> ordered;for(const auto& group:folder_field_groups(file.contract,fields,current?&current->obj:nullptr))ordered.insert(ordered.end(),group.fields.begin(),group.fields.end());return ordered;
    }
    return fields;
}

std::vector<std::string> derive_edit_fields(const FolderFile& file,
                                            const FolderRow* current) {
    std::vector<std::string> fields;
    const auto add_field = [&](const std::string& field) {
        if (field.empty() || field.find('*')!=std::string::npos || is_hidden_field(file.contract, field) || omitted_detail_field(file.contract,field) ||
            (file.contract.ui.empty()&&is_readonly_field(file.contract, field))) {
            return;
        }
        if (std::find(fields.begin(), fields.end(), field) == fields.end()) {
            fields.push_back(field);
        }
    };
    const auto order=expanded_fields(file);
    for (const std::string& field : order) if(!current||declared_field(file.contract,field)||folder_field_value(current->obj,field))add_field(field);
    // 契约声明的可选字段即使尚无记录值，也能在同一个编辑器中填写。
    for (const auto& field : file.contract.field_labels) add_field(field.first);
    for (const auto& field : folder_record_fields(file.contract,file.contract.defaults)) add_field(field);
    for (const std::string& field : file.contract.key_fields) add_field(field);
    for (const std::string& field : file.contract.required_fields) add_field(field);
    for (const std::string& field : file.contract.secret_fields) add_field(field);
    if(file.contract.ui.contains("type_view"))add_field(file.contract.ui["type_view"]["selector"].get<std::string>());
    // auth 映射字段即使当前所有行都为空，也要能在编辑表单里补值。
    add_field(file.contract.host_field);
    add_field(file.contract.username_field);
    add_field(file.contract.secret_field);
    add_field(file.contract.ssh_key_field);
    if (current && current->obj.is_object()) {
        for(const auto& field:folder_record_fields(file.contract,current->obj))add_field(field);
    }
    if(!file.contract.ui.empty()){
        std::vector<std::string> ordered;for(const auto& group:folder_field_groups(file.contract,fields,current?&current->obj:nullptr))ordered.insert(ordered.end(),group.fields.begin(),group.fields.end());
        // 编辑器保留全部字段元数据；切换类型只改变分组视图，不截断草稿。
        for(const auto& field:fields)if(std::find(ordered.begin(),ordered.end(),field)==ordered.end())ordered.push_back(field);
        return ordered;
    }
    return fields;
}

std::string field_raw(const nlohmann::json& obj, const std::string& field) {
    const auto found=folder_field_value(obj,field);if(!found)return {};
    const nlohmann::json& value = *found;
    if (value.is_null()) return {};
    if (value.is_string()) return value.get<std::string>();
    if (value.is_boolean()) return value.get<bool>() ? "true" : "false";
    if (value.is_number()) return value.dump();
    return value.dump();
}

// 按原值类型解释输入，不能把对象/数组错误地降格为字符串；错误文案不回显值。
bool parse_edited_value(const nlohmann::json& current, const std::string& field,
                        const std::string& text, nlohmann::json& out,
                        std::string& error) {
    out = text;
    error.clear();
    if (field.empty()) {
        error = "字段名为空";
        return false;
    }
    const auto found=folder_field_value(current,field);if(!found)return true;
    const nlohmann::json& before = *found;
    if (before.is_string() || before.is_null()) return true;

    if (before.is_boolean()) {
        if (text == "true") {
            out = true;
            return true;
        }
        if (text == "false") {
            out = false;
            return true;
        }
        error = field + " 需要 true 或 false";
        return false;
    }

    if (before.is_number()) {
        const nlohmann::json parsed =
            nlohmann::json::parse(text, nullptr, false);
        if (parsed.is_discarded() || !parsed.is_number()) {
            error = field + " 需要数字";
            return false;
        }
        out = parsed;
        return true;
    }

    if (before.is_object() || before.is_array()) {
        const std::string expected = before.is_object() ? "对象" : "数组";
        if (text.empty()) {
            out = before.is_object() ? nlohmann::json::object()
                                     : nlohmann::json::array();
            return true;
        }
        const nlohmann::json parsed =
            nlohmann::json::parse(text, nullptr, false);
        if (parsed.is_discarded() || parsed.type() != before.type()) {
            error = field + " 需要合法 JSON " + expected;
            return false;
        }
        out = parsed;
        return true;
    }

    return true;
}

namespace {

bool is_date_only(const std::string& value) {
    return value.size() == 10 && value[4] == '-' && value[7] == '-';
}

bool parse_rfc3339_utc(const std::string& value, std::time_t& out) {
    int year = 0, month = 0, day = 0, hour = 0, minute = 0, second = 0;
    int consumed = 0;
#if defined(_WIN32)
    const int parsed_fields = sscanf_s(value.c_str(), "%d-%d-%dT%d:%d:%d%n",
                                       &year, &month, &day, &hour, &minute,
                                       &second, &consumed);
#else
    const int parsed_fields = std::sscanf(value.c_str(), "%d-%d-%dT%d:%d:%d%n",
                                          &year, &month, &day, &hour,
                                          &minute, &second, &consumed);
#endif
    if (parsed_fields != 6 || consumed <= 0 ||
        consumed > static_cast<int>(value.size())) {
        return false;
    }
    size_t pos = static_cast<size_t>(consumed);
    if (pos < value.size() && value[pos] == '.') {
        ++pos;
        while (pos < value.size() &&
               std::isdigit(static_cast<unsigned char>(value[pos]))) {
            ++pos;
        }
    }
    int offset_seconds = 0;
    if (pos < value.size() && value[pos] == 'Z' && pos + 1 == value.size()) {
        offset_seconds = 0;
    } else if (pos + 6 == value.size() &&
               (value[pos] == '+' || value[pos] == '-') &&
               value[pos + 3] == ':') {
        int oh = 0, om = 0;
#if defined(_WIN32)
        const int offset_parsed =
            sscanf_s(value.c_str() + pos + 1, "%2d:%2d", &oh, &om);
#else
        const int offset_parsed =
            std::sscanf(value.c_str() + pos + 1, "%2d:%2d", &oh, &om);
#endif
        if (offset_parsed != 2) {
            return false;
        }
        offset_seconds = (oh * 60 + om) * 60;
        if (value[pos] == '-') offset_seconds = -offset_seconds;
    } else {
        return false;
    }
    std::tm tm{};
    tm.tm_year = year - 1900;
    tm.tm_mon = month - 1;
    tm.tm_mday = day;
    tm.tm_hour = hour;
    tm.tm_min = minute;
    tm.tm_sec = second;
#if defined(_WIN32)
    const __time64_t parsed = _mkgmtime64(&tm);
    if (parsed == -1) return false;
    out = static_cast<std::time_t>(parsed);
#else
    const std::time_t parsed = timegm(&tm);
    if (parsed == static_cast<std::time_t>(-1)) return false;
    out = parsed;
#endif
    out -= offset_seconds;
    return true;
}

std::string local_offset_label(const std::tm& local) {
#if defined(_WIN32)
    TIME_ZONE_INFORMATION tzi{};
    const DWORD id = GetTimeZoneInformation(&tzi);
    if (id == TIME_ZONE_ID_INVALID) return "local";
    const LONG bias = tzi.Bias +
        (local.tm_isdst > 0 ? tzi.DaylightBias : tzi.StandardBias);
    const int offset = -static_cast<int>(bias);
#else
    char zone[16] = {0};
    std::strftime(zone, sizeof(zone), "%z", &local);
    return zone[0] ? std::string("UTC") + zone : "local";
#endif
#if defined(_WIN32)
    char buffer[32] = {0};
    const int absolute = offset < 0 ? -offset : offset;
    std::snprintf(buffer, sizeof(buffer), "UTC%c%02d:%02d",
                  offset < 0 ? '-' : '+', absolute / 60, absolute % 60);
    return buffer;
#endif
}

std::string format_local(std::time_t t) {
    std::tm local{};
#if defined(_WIN32)
    if (localtime_s(&local, &t) != 0) return {};
#else
    if (!localtime_r(&t, &local)) return {};
#endif
    char buffer[64] = {0};
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &local);
    return std::string(buffer) + " (" + local_offset_label(local) + ")";
}

}  // namespace

std::string format_timestamp_local(const nlohmann::json& value) {
    if (value.is_number()) {
        return format_local(static_cast<std::time_t>(value.get<long long>()));
    }
    if (!value.is_string()) {
        return value.dump();
    }
    const std::string raw = value.get<std::string>();
    if (raw.empty() || is_date_only(raw)) return raw;
    std::time_t t = 0;
    if (!parse_rfc3339_utc(raw, t)) return raw;
    const std::string formatted = format_local(t);
    return formatted.empty() ? raw : formatted;
}

std::string format_timestamp_local(const std::string& value) {
    return format_timestamp_local(nlohmann::json(value));
}

std::string format_timestamp_local(int64_t epoch) {
    return format_local(static_cast<std::time_t>(epoch));
}

std::string field_display(const FileContract& contract, const nlohmann::json& obj,
                          const std::string& field, bool mask_secret) {
    const std::string raw = field_raw(obj, field);
    if (is_secret_field(contract, field)) {
        if (raw.empty()) return "（空）";
        return mask_secret ? "••••••" : raw;
    }
    if (raw.empty()) return "（空）";
    const bool time_field = (contract.time_field && *contract.time_field == field) ||
        field == contract.updated_ts_field || field == "created_ts" ||
        field == "expires" || field == "expires_at" || field == "registered_at" ||
        field == "last_used_at" || field == "last_seen" || field == "issued_at" ||
        field == "rotated_at" || field == "observed_at" ||
        field == "revoked_at" || field == "not_before";
    if (time_field && obj.is_object() && obj.contains(field)) {
        return format_timestamp_local(obj[field]);
    }
    return raw;
}

std::vector<std::string> field_strings(const nlohmann::json& obj, const std::string& field) {
    std::vector<std::string> result;
    const auto value = obj.find(field);
    if (!obj.is_object() || value == obj.end() || !value->is_array()) return result;
    for (const auto& item : *value) {
        if (item.is_string() && !item.get_ref<const std::string&>().empty())
            result.push_back(item.get<std::string>());
    }
    return result;
}

const FolderFile* find_folder_file(const FolderLoad& load, const std::string& name) {
    for (const auto& file : load.files) {
        if (file.contract.file == name) return &file;
    }
    return nullptr;
}

const FolderRow* find_current_row(const FolderFile* file, const std::string& id) {
    bool ambiguous = false;
    // 保留空ID匹配及墓碑参与唯一性；这里不能改用拒绝空ID的find_unique_id。
    const auto* found = find_unique_row(file, ambiguous, [&](const FolderRow& row) {
        return field_raw(row.obj, "id") == id;
    });
    return found && !found->deleted ? found : nullptr;
}

bool has_folder_entity(const FolderLoad& load, const std::string& identity) {
    return std::any_of(load.files.begin(), load.files.end(), [&](const auto& file) {
        return file.contract.identity == identity;
    });
}

FolderFile collect_folder_entity(const FolderLoad& load, const std::string& identity) {
    FolderFile result;
    for (const auto& file : load.files) if (file.contract.identity == identity) {
        if (result.contract.identity.empty()) result.contract = file.contract;
        result.current_rows.insert(result.current_rows.end(), file.current_rows.begin(), file.current_rows.end());
        for (const auto& field : file.contract.secret_fields)
            if (!is_secret_field(result.contract, field)) result.contract.secret_fields.push_back(field);
        for (const auto& field : file.contract.hidden_fields)
            if (std::find(result.contract.hidden_fields.begin(), result.contract.hidden_fields.end(), field) == result.contract.hidden_fields.end())
                result.contract.hidden_fields.push_back(field);
    }
    result.contract.file.clear();
    result.contract.read_only_collection = true;
    return result;
}

const FolderFile* find_entity_file(const FolderLoad& load, const std::string& identity,
                                   const std::string& id) {
    const FolderFile* found = nullptr;
    for (const auto& file : load.files) if (file.contract.identity == identity) {
        if (!id.empty() && std::none_of(file.current_rows.begin(), file.current_rows.end(), [&](const auto& row) {
            return field_raw(row.obj, "id") == id || row.key == id;
        })) continue;
        if (found) return nullptr;
        found = &file;
    }
    return found;
}

}  // namespace cred
