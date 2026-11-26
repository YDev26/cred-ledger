// 复制记录/默认值→派生表单和生成 ID→通用字段编辑器→同步保存回调。
// 这里只转换输入；目标、业务校验、锁和修订由 writer 承担，关窗不等于写入成功。
#include "pipeline/L2-Common/L2_3-FolderDialogs.h"
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L2-Common/L2_3-WorkspaceSession.h"
#include "pipeline/L3_1-Credentials/L4_1_3-FolderUi.h"
#include "pipeline/L2-Common/L2_2-Platform.h"
#include "pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.h"
#include <algorithm>

namespace cred::ui {
bool ShowRecordDialog(HWND owner,const cred::FolderFile& input,const cred::FileContract& source_contract,
    const nlohmann::json* current,nlohmann::json& result,const EditorSave& save,const std::string& workspace){
// 本次模态使用独立草稿和契约副本，不直接改变主视图快照。
    auto file=input;const auto contract=workspace=="credential_management"?source_contract:WorkspaceFolderViewContract(source_contract,workspace);file.contract=contract;
    nlohmann::json draft=current?*current:contract.defaults;
    const bool generated=!current&&contract.ui.contains("id_generator");
    if(generated){std::string id,error;if(!cred::broker_random_hex(32,id,error))return false;draft["id"]=std::move(id);}
    cred::FolderRow selected;selected.obj=draft;
    auto fields=ProjectFileFields(BuiltinWorkspaceContract("credential_management"),contract,cred::derive_edit_fields(file,&selected));
// 系统字段/已有主键只由 writer 生成；其余按原 JSON 类型转换，未知未显示字段保留。
    for(auto& field:fields){
        // 普通记录保持按原 JSON 类型解析；新字段仍按字符串输入。
        field.type="existing";
        const auto value=cred::folder_field_value(draft,field.key);if(value&&value->is_boolean())field.type="boolean";
        if(contract.ui.contains("editor_formats")&&contract.ui["editor_formats"].value(field.key,std::string())=="loopback_port")field.type="loopback_port";
        if((current&&std::find(contract.key_fields.begin(),contract.key_fields.end(),field.key)!=contract.key_fields.end())||(generated&&field.key=="id"))field.access="read_only";
        for(const auto& key:{std::string("v"),std::string("entity"),std::string("origin"),std::string("created"),std::string("created_ts"),std::string("rev"),std::string("op"),std::string("updated_ts"),contract.rev_field,contract.op_field,contract.updated_ts_field})if(field.key==key)field.access="read_only";
    }
    const auto title=std::wstring(current?locale::Get(L"ui.edit_record"):locale::Get(L"ui.add_record"))+(contract.label.empty()?L"":L" · "+cred::utf8_to_wide(contract.label));
    const auto session=reinterpret_cast<WorkspaceSession*>(GetPropW(GetAncestor(owner,GA_ROOT),L"CredWorkspaceSession"));
    const auto source=cred::load_folder(workspace!="credential_management"&&session?session->folders[1]:cred::ui::CurrentCredentialFolder(owner));
// draft/source/contract 在同步模态期间存活；save 不得把借用引用留给异步任务。
    return ShowFieldDialog(owner,title,std::move(fields),&draft,result,save,
        [](const std::string& generator,std::string& value,std::string& error){
            if(generator=="random_hex_32")return cred::broker_random_hex(32,value,error);
            error="unsupported_field_generator";return false;
        },&contract,source.ok?&source:nullptr);
}

}  // namespace cred::ui
