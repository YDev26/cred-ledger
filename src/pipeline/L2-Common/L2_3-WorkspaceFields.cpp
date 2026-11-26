// 把契约字段投影为控件、列表、详情与引用标签，再将编辑值转换回带类型的候选 JSON。
// 遮罩/只读规则在呈现层执行，实际授权与写入校验仍由业务层负责；复制与打开链接是显式动作。
#include "pipeline/L2-Common/L2_2-Platform.h"
#include "pipeline/L2-Common/L2_3-WorkspaceFields.h"
#include "pipeline/L2-Common/L2_3-UiControls.h"
#include "pipeline/L2-Common/L2_3-UiTheme.h"
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L2-Common/L2_1-NetworkView.h"
#include "pipeline/L2-Common/L2_1-FolderAudit.h"
#include "pipeline/L2-Common/L2_3-WorkspaceUi.h"
#include <commctrl.h>
#include <algorithm>
#include <sstream>
#include <set>
#include <tuple>
#include <shellapi.h>
namespace cred::ui {
bool same_file_reference(const FileReferenceTarget& left,const FileReferenceTarget& right){return left.file==right.file&&left.id==right.id;}
namespace {
bool Restricted(const cred::FileContract& layout,const std::string& key){return cred::is_secret_field(layout,key)||std::any_of(layout.hidden_fields.begin(),layout.hidden_fields.end(),[&](const auto& pattern){return cred::field_or_child_matches(pattern,key);});}
std::wstring DisplayValue(const ContractField& field,const nlohmann::json& value){
    if(field.sensitive)return L"••••••";
    if(value.is_boolean())return locale::Text(value.get<bool>()?L"ui.yes":L"ui.no");
    return cred::utf8_to_wide(value.is_string()?value.get<std::string>():value.dump());
}
}
std::vector<ContractField> ContractViewFields(const WorkspaceContract& contract,const std::string& view,const std::string& group){std::vector<ContractField> result;for(const auto& field:contract.fields)if(std::find(field.views.begin(),field.views.end(),view)!=field.views.end()&&field.group==group)result.push_back(field);return result;}
void ContractViewColumns(HWND list,const WorkspaceContract& contract,const std::string& group){int index=0;for(const auto& field:ContractViewFields(contract,"list",group))controls::AddColumn(list,index++,theme::Px(220),field.label.Text());}
std::vector<std::wstring> ContractViewCells(const WorkspaceContract& contract,const nlohmann::json& data,const std::string& group){std::vector<std::wstring> cells;for(const auto& field:ContractViewFields(contract,"list",group)){const auto found=data.find(field.key);cells.push_back(found==data.end()?L"":DisplayValue(field,*found));}return cells;}
void CreateContractActions(HWND parent,const WorkspaceContract& contract,const std::vector<ContractActionBinding>& bindings){
    for(const auto& action:contract.actions)for(const auto& binding:bindings)
        if(action.command==binding.command)controls::Button(parent,binding.control,action.label.Text(),binding.primary);
}
bool DispatchContractAction(const WorkspaceContract& contract,const std::vector<ContractActionBinding>& bindings,int control){
    for(const auto& binding:bindings)if(binding.control==control&&binding.execute)
        for(const auto& action:contract.actions)if(action.command==binding.command){binding.execute();return true;}
    return false;
}
void CreateContractField(HWND parent,const ContractField& field,const WorkspaceControlBinding& binding,DWORD edit_style){
    controls::Label(parent,binding.label,field.label.Text()+(field.description.chinese.empty()?L"":L"\n"+field.description.Text()));
        if(field.type=="boolean"||field.type=="enum"){
            auto combo=controls::Create(parent,WC_COMBOBOXW,L"",binding.control,WS_VISIBLE|WS_TABSTOP|CBS_DROPDOWNLIST|WS_VSCROLL);
            std::vector<std::wstring> labels;
            if(field.type=="boolean")labels={locale::Text(L"ui.yes"),locale::Text(L"ui.no")};
            else for(const auto& option:field.options){
                const auto label=field.option_labels.find(option);
                labels.push_back(label==field.option_labels.end()?cred::utf8_to_wide(option):label->second);
            }
            controls::SetChoices(combo,labels);
        }else {
            const auto edit=controls::Create(parent,L"EDIT",L"",binding.control,WS_VISIBLE|WS_TABSTOP|WS_BORDER|(edit_style?edit_style:ES_AUTOHSCROLL)|(field.sensitive?ES_PASSWORD:0)|(field.access=="read_only"?ES_READONLY:0));
            if(field.sensitive)SendMessageW(edit,EM_SETPASSWORDCHAR,0x2022,0);
        }
    if(field.access=="read_only"&&(field.type=="boolean"||field.type=="enum"))EnableWindow(GetDlgItem(parent,binding.control),FALSE);
}
void SetContractFieldValue(HWND control,const ContractField& field,const nlohmann::json& current){
    const auto found=cred::folder_field_value(current,field.key);
    const auto text=found?cred::field_raw(current,field.key):std::string();
    if(field.type=="boolean"||field.type=="enum"){
        const auto options=field.type=="boolean"?std::vector<std::string>{"true","false"}:field.options;
        const auto choice=std::find(options.begin(),options.end(),text);
        SendMessageW(control,CB_SETCURSEL,choice==options.end()?-1:static_cast<int>(choice-options.begin()),0);
    }else if(field.type=="loopback_port")controls::SetText(control,cred::utf8_to_wide(text.rfind("127.0.0.1:",0)==0?text.substr(10):text));
    else if(field.sensitive)controls::SetText(control,text.empty()?L"":L"••••••");
    else if(field.type=="string_list"&&found&&found->is_array()){
        std::wstring joined;const auto separator=(GetWindowLongPtrW(control,GWL_STYLE)&ES_MULTILINE)?L"\r\n":L", ";
        for(const auto& item:*found)if(item.is_string()){if(!joined.empty())joined+=separator;joined+=cred::utf8_to_wide(item.get<std::string>());}controls::SetText(control,joined);
    }else controls::SetText(control,cred::utf8_to_wide(text));
}
// 只读返回 skipped；敏感占位符保留旧值。列表的逐行/逗号语义按控件类型决定，不统一改写原数据类型。
cred::EditorValueResult ReadContractFieldValue(HWND control,const ContractField& field,const nlohmann::json& current){
    if(field.access=="read_only")return {true,true};
    auto text=cred::wide_to_utf8(controls::ReadText(control));
    if(field.type=="loopback_port"){
        if(text.empty()||text.size()>5||text.find_first_not_of("0123456789")!=std::string::npos||std::stoi(text)<1||std::stoi(text)>65535)return {false,false,{},"listen_invalid"};
        return {true,false,"127.0.0.1:"+text,{}};
    }
    if(field.type=="existing"){const auto value=cred::folder_field_value(current,field.key);if(value&&value->is_null()&&text.empty())return {true,true};}
    if(field.type=="boolean"||field.type=="enum"){
        const auto options=field.type=="boolean"?std::vector<std::string>{"true","false"}:field.options;
        const auto choice=SendMessageW(control,CB_GETCURSEL,0,0);
        if(choice<0||static_cast<size_t>(choice)>=options.size())return {false,false,{},field.key+": selection_required"};
        text=options[choice];
    }
    const auto kind=field.type=="existing"?cred::EditorValueKind::Existing:field.type=="integer"?cred::EditorValueKind::Integer:field.type=="boolean"?cred::EditorValueKind::Boolean:field.type=="string_list"?cred::EditorValueKind::StringList:cred::EditorValueKind::String;
    // 多行列表沿用逐行语义；单行路由字段沿用逗号分隔。
    if(field.type=="string_list"&&(GetWindowLongPtrW(control,GWL_STYLE)&ES_MULTILINE)){
        nlohmann::json values=nlohmann::json::array();std::istringstream input(text);std::string line;
        while(std::getline(input,line)){const auto first=line.find_first_not_of(" \t\r");if(first!=std::string::npos)values.push_back(line.substr(first,line.find_last_not_of(" \t\r")-first+1));}
        return {true,false,std::move(values),{}};
    }
    const bool preserve=field.sensitive&&cred::folder_field_value(current,field.key);
    auto result=cred::convert_editor_value(current,{field.key,text,kind,preserve,preserve});
    if(result.ok&&!result.skipped&&field.bounded&&(result.value<field.minimum||result.value>field.maximum)){result.ok=false;result.error=field.key+": out_of_range";}
    return result;
}
void CreateContractFields(HWND parent,const WorkspaceContract& contract,const std::vector<WorkspaceControlBinding>& bindings){
    for(const auto& field:contract.fields)for(const auto& binding:bindings)if(field.key==binding.key)CreateContractField(parent,field,binding);
}

int LayoutContractFields(HWND parent,const WorkspaceContract& contract,const std::vector<WorkspaceControlBinding>& bindings,int x,int y,int width,int row_height){
    int label_width=0;
    for(const auto& binding:bindings){
        const auto label=GetDlgItem(parent,binding.label);
        theme::Font(label,theme::Small());
        label_width=std::max(label_width,static_cast<int>(theme::MeasureText(label).cx));
    }
    label_width=std::max(1,std::min(label_width,std::min(250,width/3)));
    for(const auto& field:contract.fields)for(const auto& binding:bindings)if(field.key==binding.key){
        const auto label=GetDlgItem(parent,binding.label);
        const int height=std::max(44,static_cast<int>(theme::MeasureText(label,label_width).cy));
        theme::Move(label,x,y,label_width,height);
        theme::Move(GetDlgItem(parent,binding.control),x+label_width+12,y,width-label_width-12,field.type=="boolean"||field.type=="enum"?200:44);
        y+=std::max(row_height,height+12);
    }
    return y;
}

std::wstring ContractDetails(const WorkspaceContract& contract,const nlohmann::json& data){std::wstring result;for(const auto& field:contract.fields)if(std::find(field.views.begin(),field.views.end(),"details")!=field.views.end()&&data.contains(field.key)){if(!result.empty())result+=L"\r\n";result+=field.label.Text()+(field.description.chinese.empty()?L"":L" ("+field.description.Text()+L")")+L": "+DisplayValue(field,data[field.key]);}return result;}
std::wstring FileFieldLabel(const cred::FileContract& contract,const std::string& field){
    if(contract.ui.contains("column_labels")&&contract.ui["column_labels"].contains(field))return cred::utf8_to_wide(contract.ui["column_labels"][field].get<std::string>());
    return ProjectFileFields(BuiltinWorkspaceContract("credential_management"),contract,{field}).front().label.Text();
}
namespace {
using ReferenceVisits=std::set<std::tuple<std::string,std::string,std::string>>;
std::vector<FileReferenceTarget> ResolveReferences(const cred::FileContract& contract,const nlohmann::json& row,const std::string& field,const cred::FolderLoad& source,ReferenceVisits& active){
    std::vector<FileReferenceTarget> result;const auto reference=cred::folder_field_reference(contract,field);
    const auto restricted=Restricted;
    if(!reference||restricted(contract,field))return result;
    if(reference->contains("via")){
        // 只读关联最多经一层中间记录，标签明确保留各自归属，不合并成继承关系。
        const auto via=reference->value("via",std::string());const auto intermediate=cred::folder_field_reference(contract,via);
        if(!intermediate||intermediate->contains("via"))return result;
        auto direct=contract;direct.ui["references"][field].erase("via");
        for(const auto& parent:ResolveReferences(contract,row,via,source,active)){
            const auto file=cred::find_folder_file(source,parent.file);const auto child=file?cred::find_current_row(file,parent.id):nullptr;
            if(child)for(auto target:ResolveReferences(direct,child->obj,field,source,active)){target.label=parent.label+L" → "+target.label;result.push_back(std::move(target));}
        }return result;
    }
    if(reference->value("recursive",false)){
        // 以实际已加载记录为边界迭代，不设会静默截断的层数；物理身份去重使循环自然结束。
        auto direct=contract;direct.ui["references"][field].erase("recursive");
        std::set<std::pair<std::string,std::string>> visited{{contract.file,cred::field_raw(row,"id")}};
        std::vector<nlohmann::json> pending{row};
        for(size_t i=0;i<pending.size();++i)for(const auto& target:ResolveReferences(direct,pending[i],field,source,active))if(visited.insert({target.file,target.id}).second){
            const auto file=cred::find_folder_file(source,target.file);const auto child=file?cred::find_current_row(file,target.id):nullptr;
            if(child){result.push_back(target);pending.push_back(child->obj);}
        }return result;
    }
    const auto add=[&](const cred::FolderFile& file,const cred::FolderRow& target){
        const auto id=cred::field_raw(target.obj,"id");if(target.deleted||cred::find_entity_file(source,file.contract.identity,id)!=&file)return;
        if(reference->contains("through")){
            // 沿目标契约已有的引用继续解析；记录与字段去重使循环终止，不接受表达式。
            const auto next=reference->value("through",std::string());const auto visit=std::make_tuple(file.contract.file,id,next);
            if(!active.insert(visit).second)return;
            for(auto related:ResolveReferences(file.contract,target.obj,next,source,active))
                if(std::none_of(result.begin(),result.end(),[&](const auto& existing){return same_file_reference(existing,related);}))result.push_back(std::move(related));
            active.erase(visit);return;
        }
        const cred::FolderFile* final_file=&file;const cred::FolderRow* final_row=&target;
        const auto project=reference->find("project");
        if(project!=reference->end()){
            const auto key=project->value("field",std::string());if(restricted(file.contract,key))return;
            const auto projected_id=cred::field_raw(target.obj,key);final_file=cred::find_entity_file(source,(*project)["identity"],projected_id);
            final_row=final_file?cred::find_current_row(final_file,projected_id):nullptr;if(!final_row||final_row->deleted)return;
        }
        const auto final_id=cred::field_raw(final_row->obj,"id"),label=(project==reference->end()?*reference:*project).value("label_field",std::string("name"));
        const auto name=cred::is_public_label_field(final_file->contract,label)?cred::field_raw(final_row->obj,label):final_id;
        if(std::none_of(result.begin(),result.end(),[&](const auto& existing){return existing.file==final_file->contract.file&&existing.id==final_id;}))result.push_back({final_file->contract.file,final_id,cred::utf8_to_wide(name.empty()?final_id:name)});
    };
    if(reference->value("direction",std::string())=="inverse"){
        const auto id=cred::field_raw(row,"id"),match=reference->value("field",std::string());
        if(!id.empty())for(const auto& file:source.files)if(file.contract.identity==(*reference)["identity"]&&!restricted(file.contract,match))
            for(const auto& target:file.current_rows){
                const auto fields=cred::folder_record_fields(file.contract,target.obj);
                if(std::any_of(fields.begin(),fields.end(),[&](const auto& key){return cred::field_matches(match,key)&&!restricted(file.contract,key)&&cred::field_raw(target.obj,key)==id;}))add(file,target);
            }
    }else{
        const auto key=reference->value("field",field);if(restricted(contract,key))return result;
        if(key.find('*')!=std::string::npos){
            for(const auto& member:cred::folder_record_fields(contract,row))if(cred::field_matches(key,member)){
                if(restricted(contract,member))return {};
                const auto id=cred::field_raw(row,member);if(id.empty())continue;const auto file=cred::find_entity_file(source,(*reference)["identity"],id);
                const auto target=file?cred::find_current_row(file,id):nullptr;if(!target||target->deleted)return {};add(*file,*target);
            }return result;
        }
        if(const auto values=cred::folder_field_value(row,key);values&&values->is_array()){
            for(const auto& value:*values){
                if(!value.is_string())return {};auto scalar=row;cred::set_folder_field(scalar,key,value);
                const auto targets=ResolveReferences(contract,scalar,field,source,active);if(targets.empty())return {};
                for(const auto& target:targets)if(std::none_of(result.begin(),result.end(),[&](const auto& existing){return same_file_reference(existing,target);}))result.push_back(target);
            }return result;
        }
        const auto id=cred::field_raw(row,key);const auto file=cred::find_entity_file(source,(*reference)["identity"],id);
        if(const auto target=file?cred::find_current_row(file,id):nullptr)add(*file,*target);
        else if(id.empty()&&reference->contains("project")&&reference->contains("fallback_field")){
            auto fallback=contract;const auto fallback_key=reference->value("fallback_field",std::string());
            fallback.ui["references"][field]=(*reference)["project"];fallback.ui["references"][field]["field"]=fallback_key;
            return ResolveReferences(fallback,row,field,source,active);
        }
    }return result;
}
}
std::vector<FileReferenceTarget> FileFieldReferences(const cred::FileContract& contract,const nlohmann::json& row,const std::string& field,const cred::FolderLoad& source){
    ReferenceVisits active;return ResolveReferences(contract,row,field,source,active);
}
bool ChooseFileReference(HWND owner,HWND anchor,const std::vector<FileReferenceTarget>& targets,FileReferenceTarget& selected){
    if(targets.empty())return false;size_t index=0;
    if(targets.size()>1){std::vector<controls::MenuItem> items;
        for(size_t i=0;i<targets.size();++i)items.push_back({static_cast<UINT>(17000+i),targets[i].label+L" · "+cred::utf8_to_wide(targets[i].file)});
        const auto command=controls::PopupMenu(owner,anchor,items);if(command<17000||command-17000>=targets.size())return false;index=command-17000;
    }selected=targets[index];return true;
}
// 这里只尝试追加元数据审计；当前实现忽略审计错误，不应在注释或 UI 推断“审计必成功”。
void AuditFileReveal(const nlohmann::json& row,const char* caller,const char* result){
    cred::FolderAuditEvent event;event.credential_id=cred::field_raw(row,"id");event.action="gui_reveal";event.caller=caller;event.result=result;
    std::string error;cred::append_folder_audit(cred::current_machine(),event,error);
}
// value 按值持有以便清零；同步 SendMessage 借用栈上 request，宿主须在返回前复制所需字段。
bool CopyFileField(HWND owner,const nlohmann::json& row,const std::wstring& label,std::string value,bool sensitive){
    if(value.empty())return false;
    if(sensitive){const auto message=locale::Text(L"ui.copy_field")+label+locale::Text(L"ui.to_the_system_clipboard_it_clears_automatically_after_the_countdown");
        if(MessageBoxW(owner,message.c_str(),locale::Get(L"ui.copy"),controls::ConfirmWarning)!=IDOK){SecureZeroMemory(value.data(),value.size());return false;}
    }
    WorkspaceClipboardRequest request;request.sensitive=sensitive;request.label=label;std::string error;
    const bool copied=cred::clipboard_write_text(value,request.sequence,error,owner);SecureZeroMemory(value.data(),value.size());
    if(sensitive)AuditFileReveal(row,"gui-copy",copied?"ok":"error");
    if(!copied){MessageBoxW(owner,cred::utf8_to_wide(error).c_str(),locale::Get(L"ui.copy"),MB_OK|MB_ICONERROR);return false;}
    SendMessageW(GetAncestor(owner,GA_ROOTOWNER),kWorkspaceClipboard,0,reinterpret_cast<LPARAM>(&request));return true;
}
std::string FileFieldCopyValue(const cred::FileContract& contract,const nlohmann::json& row,const std::string& field,const cred::FolderLoad* source){
    for(const auto key:{"url_host_fields","summary_fields","value_fields"})if(contract.ui.contains(key)&&contract.ui[key].contains(field))return cred::wide_to_utf8(FileFieldValue(contract,row,field,source));
    const auto raw=cred::field_raw(row,field);if(!raw.empty()||!source)return raw;
    std::string ids;for(const auto& target:FileFieldReferences(contract,row,field,*source)){if(!ids.empty())ids+="\n";ids+=target.id;}return ids;
}
std::wstring FileFieldValue(const cred::FileContract& contract,const nlohmann::json& row,const std::string& field,const cred::FolderLoad* source){
    if(ProjectFileFields(BuiltinWorkspaceContract("credential_management"),contract,{field}).front().sensitive)return L"••••••";
    if(contract.ui.contains("value_fields")&&contract.ui["value_fields"].contains(field)){
        // 只读投影只读取明确指定的一个目标字段，多设备或缺失值不猜测。
        const auto& value=contract.ui["value_fields"][field];const auto selector=value.value("field_from",std::string());
        if(!source||Restricted(contract,field)||Restricted(contract,selector))return {};
        const auto selected=cred::field_raw(row,selector);const auto targets=FileFieldReferences(contract,row,value.value("reference",std::string()),*source);
        if(selected.empty()||targets.size()!=1)return {};
        const auto file=cred::find_folder_file(*source,targets.front().file);const auto record=file?cred::find_current_row(file,targets.front().id):nullptr;
        const auto scalar=record&&!Restricted(file->contract,selected)?cred::folder_field_value(record->obj,selected):nullptr;
        return scalar&&scalar->is_string()?cred::utf8_to_wide(scalar->get<std::string>()):std::wstring();
    }
    if(contract.ui.contains("url_host_fields")&&contract.ui["url_host_fields"].contains(field))return cred::utf8_to_wide(cred::web_url_authority(cred::field_web_url(contract,row,contract.ui["url_host_fields"][field].get<std::string>())));
    if(contract.ui.contains("summary_fields")&&contract.ui["summary_fields"].contains(field)){
        std::wstring value;if(source)for(const auto& key:contract.ui["summary_fields"][field])for(const auto& target:FileFieldReferences(contract,row,key.get<std::string>(),*source)){if(!value.empty())value+=L"; ";value+=target.label;}return value;
    }
    if(field.find('*')!=std::string::npos){std::wstring joined;
        for(const auto& key:cred::folder_record_fields(contract,row))if(cred::field_matches(field,key)&&!cred::is_secret_field(contract,key)){
            const auto value=FileFieldValue(contract,row,key,source);if(!value.empty()){if(!joined.empty())joined+=L"; ";joined+=value;}
        }return joined;
    }
    if(source&&cred::folder_field_reference(contract,field)){
        std::wstring joined;for(const auto& target:FileFieldReferences(contract,row,field,*source)){if(!joined.empty())joined+=L"; ";joined+=target.label;}
        if(!joined.empty())return joined;
    }
    const auto values=cred::folder_field_value(row,field);
    if(values&&values->is_boolean())return locale::Text(values->get<bool>()?L"ui.yes":L"ui.no");
    if(values&&values->is_array()&&std::all_of(values->begin(),values->end(),[](const auto& value){return value.is_string();})){
        std::wstring joined;for(const auto& value:*values){if(!joined.empty())joined+=L"; ";joined+=cred::utf8_to_wide(value.template get<std::string>());}return joined;
    }
    return cred::utf8_to_wide(field=="network"?cred::network_primary_endpoint(cred::network_visible_record(contract,row)):cred::field_display(contract,row,field,true));
}
bool OpenFileField(HWND owner,const cred::FileContract& contract,const nlohmann::json& row,const std::string& field){
    const auto url=cred::field_web_url(contract,row,field);if(url.empty())return false;
    return reinterpret_cast<INT_PTR>(ShellExecuteW(owner,L"open",cred::utf8_to_wide(url).c_str(),nullptr,nullptr,SW_SHOWNORMAL))>32;
}
}
