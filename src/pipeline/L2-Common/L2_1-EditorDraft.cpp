// 把控件文字转换为 JSON 值并形成完整草稿，不在此处决定业务权限或持久化。
// submit_editor_draft 只编排确认/验证/writer；空错误表示成功，失败保留调用方原输入。
#include "pipeline/L2-Common/L2_1-EditorDraft.h"
#include <sstream>

namespace cred {
EditorValueResult convert_editor_value(const nlohmann::json& current,const EditorFieldInput& field){
        EditorValueResult result;
        if((field.preserve_empty&&field.text.empty())||(field.preserve_mask&&field.text=="••••••")){
            result.ok=result.skipped=true;return result;
        }
        auto& value=result.value;
        if(field.kind==EditorValueKind::Existing){
            if(!parse_edited_value(current,field.key,field.text,value,result.error))return result;
        }else if(field.kind==EditorValueKind::String)value=field.text;
        else if(field.kind==EditorValueKind::Boolean){
            if(field.text!="true"&&field.text!="false"){result.error="boolean_invalid";return result;}
            value=field.text=="true";
        }else if(field.kind==EditorValueKind::Integer){
            try{size_t end=0;const auto number=std::stoll(field.text,&end);if(end!=field.text.size())throw 0;value=number;}
            catch(...){result.error="integer_invalid";return result;}
        }else{
            value=nlohmann::json::array();std::istringstream input(field.text);std::string token;
            while(std::getline(input,token,',')){
                const auto first=token.find_first_not_of(" \t");if(first==std::string::npos)continue;
                value.push_back(token.substr(first,token.find_last_not_of(" \t")-first+1));
            }
        }
        result.ok=true;return result;
}
// 从 current 复制完整对象再覆盖所提交字段，避免无关/未知字段在编辑时丢失。
EditorDraftResult convert_editor_fields(const nlohmann::json& current,const std::vector<EditorFieldInput>& fields){
    EditorDraftResult result;auto draft=current;
    for(const auto& field:fields){
        auto converted=convert_editor_value(current,field);
        if(!converted.ok){result.error=std::move(converted.error);return result;}
        if(converted.skipped)continue;
        if(!current.contains(field.key)||current[field.key]!=converted.value)result.changed_fields.push_back(field.key);
        draft[field.key]=std::move(converted.value);
    }
    result.ok=true;result.value=std::move(draft);return result;
}
EditorSaveResult submit_editor_draft(const EditorIdentity& object,bool confirmed,
    const std::function<std::string()>& validate,const std::function<std::string()>& write){
    EditorSaveResult result;result.object=object;
    if(!confirmed)return result;
// 验证先于 writer；取消或验证失败不会调用 write，因此不会产生“失败但已写入”的假象。
    result.error=validate();if(!result.error.empty())return result;
    result.error=write();result.written=result.error.empty();result.refresh=result.written;return result;
}
}
