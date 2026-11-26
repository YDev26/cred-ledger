// AI 开发空间主页面：一个选定工作区的配置修订、系统准备和两类实际会话状态。
// 配置是可重开的 JSONL 历史；运行状态只读脚本结果，页面销毁不注销账号或关闭编辑器。
#include "pipeline/L3_6-Isolation/L4_6_1-IsolationSetup.h"
#include "pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.h"
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include "pipeline/L2-Common/L2_2-Platform.h"
#include "pipeline/L2-Common/L2_3-FieldDialog.h"
#include "pipeline/L2-Common/L2_3-UiControls.h"
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L2-Common/L2_3-UiTheme.h"
#include "pipeline/L2-Common/L2_3-WorkspaceUi.h"
#include "pipeline/L3_5-Preferences/L4_5_1-UserConfig.h"
#include <commctrl.h>
#include <sddl.h>
#include <shlobj.h>
#include <fstream>
#include <algorithm>
#include <random>
#include <sstream>

namespace cred::ui {
namespace {
using nlohmann::json;
constexpr int kList=17401,kNew=17402,kEdit=17403,kMore=17404,kPreview=17405,kApply=17406;
constexpr int kWindow=17407,kAccount=17408,kRefresh=17409,kDetail=17410,kIntro=17411,kSearch=17412;
constexpr int kDelete=17413;
const char* kFile="workspaces.jsonl";
struct ModuleState {
    std::filesystem::path folder,config_root,launcher_root,plan;
    WorkspaceController controller;
    cred::FolderLoad records;
    std::string selected,operation_id,plan_id;
    int plan_rev=0;
    bool plan_ready=false;
    std::string password_action;
    json window_status={{"ok",false},{"state","unknown"},{"code","not_checked"}};
    std::wstring issue;
    ULONGLONG next_refresh=0;
    bool start_window_after_account=false;
};
std::wstring T(const wchar_t* key){return locale::Text(key);}
std::wstring W(const std::string& s){return cred::utf8_to_wide(s);}
bool SuccessfulScript(const json& j,const char* code){
    const auto exit=j.find("exit_code");return cred::json_string(j,"code")==code&&cred::json_true(j,"ok")&&
        (exit==j.end()||(exit->is_number_integer()&&exit->get<int>()==0));
}
std::string NewId(const char* prefix){
    std::random_device random;std::ostringstream out;out<<prefix<<std::hex<<GetTickCount64()<<random()<<random();return out.str();
}
std::string NewAccountName(){
    std::random_device random;std::ostringstream out;out<<"CredAI"<<std::hex<<random();
    auto value=out.str();if(value.size()>20)value.resize(20);return value;
}
std::string RouteSubject(const std::filesystem::path& config,const std::string& prefix){
    if(!config.is_absolute()||prefix.empty())return {};
    auto load=cred::load_folder(config.parent_path());if(!load.ok)return {};
    const auto* file=cred::find_folder_file(load,config.filename().u8string());if(!file)return {};
    for(const auto& row:file->current_rows){if(row.deleted||!row.obj.contains("routes")||!row.obj["routes"].is_array())continue;
        for(const auto& route:row.obj["routes"])if(route.is_object()&&cred::json_string(route,"prefix")==prefix)return cred::json_string(route,"subject_id");
    }
    return {};
}
// 独立文件夹只在首次保存时建立；现存非预期契约直接报错，不重写用户资料。
bool EnsureStore(const std::filesystem::path& root,std::string& error){
    std::error_code ec;std::filesystem::create_directories(root,ec);if(ec){error="workspace_directory_failed";return false;}
    const auto contract=root/"folder-contract.jsonl";
    if(!std::filesystem::exists(contract,ec)){
        const json line={{"v",1},{"kind","folder-contract"},{"file",kFile},{"label","AI Workspace"},
            {"identity","id"},{"key_fields",json::array({"id"})},{"row_version",3},
            {"strict_revisions",true},{"required_fields",json::array({"id","v","entity","state","name","folder"})},
            {"ui",{{"columns",json::array({"name","project","account","client","setup_state"})}}}};
        const auto h=CreateFileW(contract.c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
        if(h==INVALID_HANDLE_VALUE){error="workspace_contract_create_failed";return false;}
        const auto bytes=line.dump()+"\n";DWORD written=0;
        const bool ok=WriteFile(h,bytes.data(),static_cast<DWORD>(bytes.size()),&written,nullptr)&&written==bytes.size();
        CloseHandle(h);if(!ok){error="workspace_contract_write_failed";return false;}
    }
    const auto data=root/kFile;
    if(!std::filesystem::exists(data,ec)){
        const auto h=CreateFileW(data.c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);
        if(h==INVALID_HANDLE_VALUE){error="workspace_file_create_failed";return false;}CloseHandle(h);
    }
    auto loaded=cred::load_folder(root);
    if(!loaded.ok||!cred::find_folder_file(loaded,kFile)){error="workspace_contract_invalid";return false;}
    return true;
}
const cred::FolderFile* File(const ModuleState& s){return s.records.ok?cred::find_folder_file(s.records,kFile):nullptr;}
const cred::FolderRow* Row(const ModuleState& s){return cred::find_current_row(File(s),s.selected);}
bool Applied(const cred::FolderRow* row){return row&&cred::json_string(row->obj,"setup_state")=="applied";}
std::filesystem::path Manifest(const cred::FolderRow* row){return row?std::filesystem::u8path(cred::json_string(row->obj,"manifest")):std::filesystem::path{};}
bool ManifestValid(const ModuleState& state,const cred::FolderRow* row){
    if(!Applied(row))return false;const auto path=Manifest(row);
    if(!path.is_absolute()||!cred::path_exists_without_reparse(path.parent_path())||!cred::path_exists_without_reparse(path))return false;
    std::error_code ec;if(std::filesystem::file_size(path,ec)>65536||ec)return false;
    try{std::ifstream input(path);auto value=json::parse(input);if(!value.is_object()||!value.contains("record")||!value["record"].is_object())return false;
        const auto source=std::filesystem::u8path(cred::json_string(value["record"],"folder"));
        return std::filesystem::equivalent(source,state.folder,ec)&&!ec&&cred::json_string(value,"account")==cred::json_string(row->obj,"account");
    }catch(...){return false;}
}
std::wstring StatusText(const json& status,const char* key,const wchar_t* title){
    auto value=cred::json_string(status,key);if(value.empty())value="unknown";
    const auto label=value=="applied"?L"已应用 / Applied":value=="draft"?L"草稿 / Draft":
        value=="running"?L"已打开 / Open":value=="stopped"?L"已关闭 / Closed":
        value=="signed_in"?L"已登录 / Signed in":value=="signed_out"?L"已注销 / Signed out":
        value=="unknown"?L"未知 / Unknown":value=="closing"?L"关闭中 / Closing":
        value=="signing_out"?L"注销中 / Signing out":nullptr;
    return std::wstring(title)+L": "+(label?std::wstring(label):W(value));
}
// 列表按稳定 ID 恢复选中；配置状态从修订行读取，开关状态则独立读取脚本结果。
void PaintModule(HWND hwnd,ModuleState& state){
    const auto* file=File(state);std::vector<controls::RecordListRow> rows;
    const auto query=controls::ReadText(GetDlgItem(hwnd,kSearch));
    if(file)for(size_t i=0;i<file->current_rows.size();++i){const auto& row=file->current_rows[i];if(row.deleted)continue;
        const auto name=W(cred::json_string(row.obj,"name")),project=W(cred::json_string(row.obj,"project"));
        if(!query.empty()&&name.find(query)==std::wstring::npos&&project.find(query)==std::wstring::npos)continue;
        rows.push_back({static_cast<int>(i),{name,project,W(cred::json_string(row.obj,"account")),W(cred::json_string(row.obj,"client")),W(cred::json_string(row.obj,"setup_state"))}});
    }
    int selected=-1;if(file)for(size_t i=0;i<file->current_rows.size();++i)if(cred::json_string(file->current_rows[i].obj,"id")==state.selected)selected=static_cast<int>(i);
    controls::RenderRecordList(GetDlgItem(hwnd,kList),rows,selected);
    const auto* row=controls::SelectedRecord(GetDlgItem(hwnd,kList))>=0?Row(state):nullptr;
    const bool busy=state.controller.Busy();
    std::wstring detail;
    if(row){
        detail=W(cred::json_string(row->obj,"name"))+L"\r\n"+W(cred::json_string(row->obj,"description"))+L"\r\n\r\n";
        const std::pair<const char*,const wchar_t*> fields[]={{"project",L"项目 / Project"},{"account",L"账号 / Account"},
            {"client",L"客户端 / Client"},{"model",L"模型 / Model"},{"gateway_config",L"本地中转 / Local proxy"},
            {"route_prefix",L"路由 / Route"},{"folder",L"凭证夹 / Credential folder"},{"id",L"配置 ID / Configuration ID"},
            {"notes",L"备注 / Notes"}};
        for(const auto& field:fields){
            const auto value=cred::json_string(row->obj,field.first);if(!value.empty())detail+=field.second+std::wstring(L": ")+W(value)+L"\r\n";
        }
        detail+=L"\r\n"+StatusText(row->obj,"setup_state",T(L"ui.ai_workspace_setup_state").c_str())+L"\r\n";
        detail+=StatusText(state.window_status,"window_state",L"VS Code")+L"\r\n";
        detail+=StatusText(state.window_status,"account_state",L"ACL account")+L"\r\n";
        const auto code=cred::json_string(state.window_status,"code");if(!code.empty())detail+=L"Diagnostic: "+W(code)+L"\r\n";
        if(!state.issue.empty())detail+=L"\r\n"+state.issue;
    }else detail=T(L"ui.ai_workspace_no_configs");
    controls::SetText(GetDlgItem(hwnd,kDetail),detail);
    EnableWindow(GetDlgItem(hwnd,kList),!busy);EnableWindow(GetDlgItem(hwnd,kSearch),!busy);
    EnableWindow(GetDlgItem(hwnd,kNew),!busy);EnableWindow(GetDlgItem(hwnd,kEdit),row&&!busy);
    EnableWindow(GetDlgItem(hwnd,kMore),row&&!busy);EnableWindow(GetDlgItem(hwnd,kPreview),row&&!busy&&!Applied(row));
    EnableWindow(GetDlgItem(hwnd,kApply),row&&!busy&&state.plan_ready&&state.plan_id==state.selected&&state.plan_rev==row->rev&&state.password_action!="existing_password_missing");
    const bool valid=ManifestValid(state,row),on=cred::json_string(state.window_status,"window_state")=="running",account_on=cred::json_string(state.window_status,"account_state")=="signed_in";
    EnableWindow(GetDlgItem(hwnd,kWindow),row&&!busy&&valid&&cred::json_true(state.window_status,"ok")&&(on?cred::json_true(state.window_status,"can_close"):cred::json_true(state.window_status,"can_start")));
    EnableWindow(GetDlgItem(hwnd,kAccount),row&&!busy&&valid&&cred::json_true(state.window_status,"ok")&&(account_on?cred::json_true(state.window_status,"can_account_stop"):cred::json_true(state.window_status,"can_account_start")));
    EnableWindow(GetDlgItem(hwnd,kRefresh),row&&!busy);
    const auto window_label=busy?L"… VS Code":!valid||!cred::json_true(state.window_status,"ok")?L"? VS Code":
        on?L"ON · "+T(L"ui.ai_workspace_close_window"):L"OFF · "+T(L"ui.ai_workspace_open_window");
    const auto account_label=busy?L"… ACL account":!valid||!cred::json_true(state.window_status,"ok")?L"? ACL account":
        account_on?L"ON · "+T(L"ui.ai_workspace_sign_out"):L"OFF · "+T(L"ui.ai_workspace_sign_in");
    controls::SetText(GetDlgItem(hwnd,kWindow),window_label);
    controls::SetText(GetDlgItem(hwnd,kAccount),account_label);
    InvalidateRect(GetDlgItem(hwnd,kWindow),nullptr,FALSE);InvalidateRect(GetDlgItem(hwnd,kAccount),nullptr,FALSE);
}
void LoadModule(HWND hwnd,ModuleState& state){
    state.records={};
    std::error_code ec;if(std::filesystem::exists(state.config_root/"folder-contract.jsonl",ec))state.records=cred::load_folder(state.config_root);
    if(!state.records.ok&&!state.records.code.empty())state.issue=T(L"ui.ai_workspace_error")+L": "+W(state.records.code);
    const auto* file=File(state);if(file&&!state.selected.empty()&&!Row(state))state.selected.clear();
    if(file&&state.selected.empty())for(const auto& row:file->current_rows)if(!row.deleted){state.selected=cred::json_string(row.obj,"id");break;}
    PaintModule(hwnd,state);
}
std::vector<ContractField> FormFields(const json& draft,bool applied,const cred::FolderLoad& references){
    std::vector<ContractField> fields;
    auto add=[&](const char* key,const wchar_t* zh,const char* en,const char* type="string",bool required=false,bool readonly=false){
        auto f=MakeEditableField(key,{cred::wide_to_utf8(zh),en},type);f.required=required;f.access=readonly?"read_only":"editable";fields.push_back(std::move(f));};
    add("name",L"名称","Name","string",true);
    add("description",L"功能说明","Description");add("notes",L"备注","Notes");
    add("folder",L"凭证夹","Credential folder","path",true,true);
    add("project",L"项目目录","Project directory","path",true,applied);
    add("editor",L"VS Code 程序","VS Code executable","path",true,applied);
    add("gateway_config",L"本地中转配置","Local proxy configuration","path",true,applied);
    add("route_prefix",L"中转路由","Proxy route","string",true,applied);
    add("client",L"AI 工具","AI tool","enum",true,applied);fields.back().options={"codex","claude-code","opencode"};
    add("model",L"模型 ID","Model ID","string",true,applied);
    add("account",L"Windows 账号","Windows account","string",true,applied);
    add("credential_source",L"账号密码来源","Account credential source","enum",true,applied);fields.back().options={"CredentialFolder","Prompt"};
    add("create_account",L"不存在时创建账号","Create account if missing","boolean",false,applied);
    add("desktop_shortcut",L"创建桌面快捷方式（应用后不可修改）","Create desktop shortcut (fixed after setup)","boolean",false,applied);
    // 稳定 ID 在候选中保留；用户从现存对象选择，不能把昵称误当作引用键。
    for(const auto* key:{"device_id","ai_identity_id","account_id","account_file"}){
        const auto label=std::string(key)=="device_id"?L"本机设备（自动）":std::string(key)=="ai_identity_id"?L"AI 身份（自动）":
            std::string(key)=="account_id"?L"已有账号记录（可选）":L"账号资料集合（自动）";
        const auto english=std::string(key)=="device_id"?"Local device (automatic)":std::string(key)=="ai_identity_id"?"AI identity (automatic)":
            std::string(key)=="account_id"?"Existing account record (optional)":"Account collection (automatic)";
        add(key,label,english,"enum",false,applied);
        auto& options=fields.back().options;
        const auto chosen=cred::json_string(draft,key);if(!chosen.empty())options.push_back(chosen);
        if(references.ok)for(const auto& file:references.files){
            if(std::string(key)=="account_file"){
                if(file.contract.identity=="app"&&file.contract.key_fields==std::vector<std::string>{"id"}&&
                   std::any_of(file.contract.secret_fields.begin(),file.contract.secret_fields.end(),[](const auto& pattern){return cred::field_matches(pattern,"secret-1");})&&
                   std::find(options.begin(),options.end(),file.contract.file)==options.end())options.push_back(file.contract.file);
                continue;
            }
            const auto identity=std::string(key)=="device_id"?"device":std::string(key)=="ai_identity_id"?"ai-identity":"app";
            if(file.contract.identity!=identity)continue;
            for(const auto& row:file.current_rows){if(row.deleted||row.state!="active")continue;
                if(identity=="app"&&cred::json_string(row.obj,"kind")!="device-login")continue;
                const auto id=cred::json_string(row.obj,"id");if(!id.empty()&&std::find(options.begin(),options.end(),id)==options.end())options.push_back(id);
            }
        }
    }
    return fields;
}
// 仅自动选取有且仅有一个的现存引用；不在 GUI 猜测多对象目标。
void Defaults(ModuleState& state,json& draft){
    draft={{"v",3},{"entity","ai-workspace"},{"state","active"},{"id",NewId("aiw-")},
        {"name","AI Workspace"},{"description",""},{"notes",""},{"folder",state.folder.u8string()},
        {"project",""},{"editor",""},{"gateway_config",""},{"route_prefix","/cred/codex"},
        {"client","codex"},{"model",""},{"account",NewAccountName()},{"credential_source","CredentialFolder"},
        {"create_account",true},{"desktop_shortcut",true},{"setup_state","draft"},
        {"account_id",NewId("local-account-")}};
    auto source=cred::load_folder(state.folder);
    std::vector<std::string> devices,identities,account_files;
    if(source.ok)for(const auto& file:source.files){
        if(file.contract.identity=="app"&&file.contract.key_fields==std::vector<std::string>{"id"}&&
           std::any_of(file.contract.secret_fields.begin(),file.contract.secret_fields.end(),[](const auto& pattern){return cred::field_matches(pattern,"secret-1");}))account_files.push_back(file.contract.file);
        if(file.contract.identity=="device"||file.contract.identity=="ai-identity")for(const auto& row:file.current_rows)
            if(!row.deleted&&row.state=="active"){
                auto& target=file.contract.identity=="device"?devices:identities;
                const auto id=cred::json_string(row.obj,"id");if(!id.empty())target.push_back(id);
            }
    }
    if(std::find(account_files.begin(),account_files.end(),"L1_5-InfrastructureAccounts.jsonl")!=account_files.end())draft["account_file"]="L1_5-InfrastructureAccounts.jsonl";
    else if(account_files.size()==1)draft["account_file"]=account_files.front();
    if(devices.size()==1)draft["device_id"]=devices.front();
    if(identities.size()==1)draft["ai_identity_id"]=identities.front();
    const auto proxy=state.config_root.parent_path()/"credential_proxy";
    // 与首页共用配置来源查询；只有唯一候选才自动关联，不按目录枚举顺序猜选。
    const auto configs=cred::gateway_config_files(cred::load_folder(proxy));
    if(configs.size()==1)draft["gateway_config"]=configs.front().u8string();
    std::error_code ec;
    wchar_t local[MAX_PATH]{};if(GetEnvironmentVariableW(L"LOCALAPPDATA",local,MAX_PATH)){
        const auto editor=std::filesystem::path(local)/"Programs/Microsoft VS Code/Code.exe";
        if(std::filesystem::is_regular_file(editor,ec))draft["editor"]=editor.u8string();
    }
    if(cred::json_string(draft,"device_id").empty())draft["device_id"]=NewId("local-device-");
    const auto route_ai=RouteSubject(std::filesystem::u8path(cred::json_string(draft,"gateway_config")),cred::json_string(draft,"route_prefix"));
    if(!route_ai.empty())draft["ai_identity_id"]=route_ai;
    else if(cred::json_string(draft,"ai_identity_id").empty())draft["ai_identity_id"]=NewId("local-ai-");
}
bool SaveRow(ModuleState& state,const cred::FolderRow* current,const json& proposed,std::string& error){
    if(!EnsureStore(state.config_root,error))return false;
    auto load=cred::load_folder(state.config_root);const auto* file=cred::find_folder_file(load,kFile);
    if(!load.ok||!file){error="workspace_reload_failed";return false;}
    auto row=proposed;row["v"]=3;row["entity"]="ai-workspace";row["state"]="active";
    if(current){
        const auto* latest=cred::find_current_row(file,cred::json_string(current->obj,"id"));
        if(!latest||latest->rev!=current->rev){error="workspace_changed";return false;}
        return cred::append_update(state.config_root,file->contract,*latest,row,error);
    }
    return cred::append_create(state.config_root,file->contract,row,error);
}
void Edit(HWND hwnd,ModuleState& state,bool create){
    const auto* current=create?nullptr:Row(state);if(!create&&!current)return;
    json draft=create?json::object():current->obj;if(create)Defaults(state,draft);
    auto references=cred::load_folder(state.folder);
    const auto fields=FormFields(draft,Applied(current),references);json result;
    const auto before=current?*current:cred::FolderRow{};
    if(!ShowFieldDialog(hwnd,create?T(L"ui.ai_workspace_new"):T(L"ui.ai_workspace_edit"),fields,&draft,result,[&](const json& value){
        for(const auto* key:{"project","editor","gateway_config"})if(!std::filesystem::u8path(cred::json_string(value,key)).is_absolute())return std::string("absolute_paths_required");
        if(cred::json_string(value,"name").empty()||cred::json_string(value,"model").empty()||cred::json_string(value,"route_prefix").empty())return std::string("required_field_missing");
        // 提交时复验同一份领域字段规则，避免新增只读项只限制控件却仍可写入。
        if (!create && Applied(&before)) {
            for (const auto& field : fields) {
                if (field.access == "read_only" && value.value(field.key, json()) != before.obj.value(field.key, json()))
                    return std::string("applied_runtime_fields_read_only");
            }
        }
        auto candidate=value;
        if(create){const auto route_ai=RouteSubject(std::filesystem::u8path(cred::json_string(candidate,"gateway_config")),cred::json_string(candidate,"route_prefix"));
            if(!route_ai.empty())candidate["ai_identity_id"]=route_ai;}
        if(references.ok){
            const auto account_id=cred::json_string(candidate,"account_id");
            const auto* existing=cred::find_current_row(cred::find_entity_file(references,"app",account_id),account_id);
            if(existing&&cred::json_string(existing->obj,"kind")=="device-login"){
                const auto* file=cred::find_entity_file(references,"app",account_id);
                const auto mapping=file->contract.ui.value("desktop_account",json::object());
                auto field=[&](const char* name,const char* fallback){return mapping.is_object()?mapping.value(name,std::string(fallback)):std::string(fallback);};
                candidate["account"]=cred::json_string(existing->obj,field("account","username-1").c_str());
                candidate["device_id"]=cred::json_string(existing->obj,field("device","device_id").c_str());
                candidate["ai_identity_id"]=cred::json_string(existing->obj,field("ai_identity","ai_identity_id").c_str());
                candidate["account_file"]=file->contract.file;candidate["create_account"]=false;
            }
        }
        std::string error;return SaveRow(state,create?nullptr:&before,candidate,error)?std::string():error;
    },{},nullptr,nullptr,true,create))return;
    state.selected=cred::json_string(result,"id");state.plan_id.clear();state.plan_ready=false;state.window_status={{"ok",false},{"state","unknown"},{"code","not_checked"}};
    LoadModule(hwnd,state);
}
bool OwnerFields(json& plan){
    HANDLE token=nullptr;DWORD bytes=0;std::string sid;
    if(OpenProcessToken(GetCurrentProcess(),TOKEN_QUERY,&token)){
        GetTokenInformation(token,TokenUser,nullptr,0,&bytes);std::vector<unsigned char> data(bytes);
        if(GetTokenInformation(token,TokenUser,data.data(),bytes,&bytes)){LPWSTR value=nullptr;
            if(ConvertSidToStringSidW(reinterpret_cast<TOKEN_USER*>(data.data())->User.Sid,&value)){sid=cred::wide_to_utf8(value);LocalFree(value);}}
        CloseHandle(token);
    }
    wchar_t desktop[MAX_PATH]{},data[MAX_PATH]{};
    if(sid.empty()||FAILED(SHGetFolderPathW(nullptr,CSIDL_DESKTOPDIRECTORY|CSIDL_FLAG_DONT_VERIFY,nullptr,SHGFP_TYPE_CURRENT,desktop))||
       FAILED(SHGetFolderPathW(nullptr,CSIDL_LOCAL_APPDATA,nullptr,SHGFP_TYPE_CURRENT,data)))return false;
    plan["owner_sid"]=sid;plan["owner_desktop"]=cred::wide_to_utf8(desktop);plan["owner_data"]=cred::wide_to_utf8(data);
    return true;
}
bool BuildPlan(ModuleState& state,const cred::FolderRow& row,std::string& error){
    json plan=json::object();for(const auto* key:{"folder","device_id","account_id","account_file","ai_identity_id","credential_source","account","create_account","gateway_config","route_prefix","model","project","editor","client","desktop_shortcut"})
        if(row.obj.contains(key))plan[key]=row.obj[key];
    if(!OwnerFields(plan)){error="owner_identity_unavailable";return false;}
    plan["v"]=3;plan["id"]="isolation";
    const auto dir=state.config_root/"plans";std::error_code ec;std::filesystem::create_directories(dir,ec);
    if(ec){error="plan_directory_failed";return false;}
    state.plan=dir/("isolation-"+cred::json_string(row.obj,"id")+"-r"+std::to_string(row.rev)+"-"+NewId("")+".jsonl");
    cred::FileContract contract;contract.file=state.plan.filename().u8string();contract.identity="id";contract.key_fields={"id"};
    return cred::append_create(dir,contract,plan,error);
}
void OperationDone(HWND hwnd,ModuleState& state);
void Begin(HWND hwnd,ModuleState& state,const std::filesystem::path& file,const std::string& operation){
    if(state.controller.Busy())return;
    state.operation_id=state.selected;
    if(!state.controller.Begin(file,operation)){
        state.issue=T(L"ui.ai_workspace_error")+L": "+W(cred::json_string(state.controller.result,"code"));state.start_window_after_account=false;
    }
    state.next_refresh=GetTickCount64()+5000;
    if(state.controller.test_adapter&&!state.controller.Busy())OperationDone(hwnd,state);
    else PaintModule(hwnd,state);
}
void RuntimeStatus(HWND hwnd,ModuleState& state){
    const auto* row=Row(state);if(!ManifestValid(state,row)){
        state.window_status={{"ok",false},{"state","unknown"},{"code",Applied(row)?"manifest_unavailable":"not_applied"}};PaintModule(hwnd,state);return;
    }
    Begin(hwnd,state,Manifest(row),"Status");
}
void OperationDone(HWND hwnd,ModuleState& state){
    const auto operation=state.controller.Operation();const auto result=state.controller.result;
    if(state.operation_id!=state.selected){
        if(operation=="Apply")state.selected=state.operation_id;
        else {state.window_status={{"ok",false},{"state","unknown"},{"code","selection_changed"}};state.start_window_after_account=false;PaintModule(hwnd,state);return;}
    }
    if(operation=="Plan"){
        if(SuccessfulScript(result,"planned")){
            const auto* row=Row(state);state.plan_id=state.selected;state.plan_rev=row?row->rev:0;state.plan_ready=true;
            state.password_action=cred::json_string(result,"password_action");
            state.issue=T(L"ui.ai_workspace_plan_ready")+L"\r\n"+W(cred::json_string(result,"profile"));
            const auto action=cred::json_string(result,"password_action");if(!action.empty())state.issue+=L"\r\nPassword: "+W(action);
            if(result.contains("references")&&result["references"].is_object()){
                const auto& refs=result["references"];
                if(refs.contains("proposed")&&refs["proposed"].is_array())for(const auto& ref:refs["proposed"])
                    if(ref.is_object())state.issue+=L"\r\n"+W(cred::json_string(ref,"entity"))+L": "+W(cred::json_string(ref,"id"));
            }
        }else {state.plan_ready=false;state.issue=T(L"ui.ai_workspace_error")+L": "+W(cred::json_string(result,"code"));}
    }else if(operation=="Apply"){
        if(SuccessfulScript(result,"applied")){
            const auto* row=Row(state);if(row){auto updated=row->obj;updated["setup_state"]="applied";
                updated["manifest"]=cred::json_string(result,"manifest");updated["profile"]=cred::json_string(result,"profile");
                updated["receipt"]=cred::json_string(result,"receipt");std::string error;
                if(!SaveRow(state,row,updated,error))state.issue=T(L"ui.ai_workspace_error")+L": "+W(error);
                else {state.issue=T(L"ui.ai_workspace_applied");LoadModule(hwnd,state);}
            }
        }else{
            state.issue=T(L"ui.ai_workspace_error")+L": "+W(cred::json_string(result,"code"));
            for(const auto* key:{"stage","receipt","acl_backup","profile"}){
                const auto value=cred::json_string(result,key);if(!value.empty())state.issue+=L"\r\n"+W(key)+L": "+W(value);
            }
            if(result.contains("created_objects")&&result["created_objects"].is_array())for(const auto& item:result["created_objects"])
                if(item.is_string())state.issue+=L"\r\nCreated: "+W(item.get<std::string>());
        }
        state.plan_id.clear();state.plan_ready=false;
    }else{
        state.window_status=result;
        if(state.start_window_after_account&&operation=="AccountStart"){
            state.start_window_after_account=false;
            if(cred::json_true(result,"ok")&&cred::json_string(result,"account_state")=="signed_in"){
                const auto* row=Row(state);if(ManifestValid(state,row)){Begin(hwnd,state,Manifest(row),"WindowStart");return;}
            }
        }
        if(operation!="Status"&&!cred::json_true(result,"ok"))state.issue=T(L"ui.ai_workspace_error")+L": "+W(cred::json_string(result,"code"));
    }
    PaintModule(hwnd,state);
}
void Delete(HWND hwnd,ModuleState& state){
    const auto* row=Row(state);if(!row)return;
    if(Applied(row)&&(state.controller.Busy()||cred::json_string(state.window_status,"window_state")!="stopped"||cred::json_string(state.window_status,"account_state")!="signed_out")){
        MessageBoxW(hwnd,T(L"ui.ai_workspace_delete_blocked").c_str(),T(L"ui.ai_workspace_title").c_str(),MB_OK|MB_ICONINFORMATION);return;
    }
    if(MessageBoxW(hwnd,T(L"ui.ai_workspace_delete_confirm").c_str(),T(L"ui.ai_workspace_title").c_str(),controls::ConfirmWarning)!=IDOK)return;
    std::string error;if(!cred::append_delete(state.config_root,File(state)->contract,*row,error)){
        MessageBoxW(hwnd,W(error).c_str(),T(L"ui.ai_workspace_title").c_str(),MB_OK|MB_ICONERROR);return;
    }
    state.selected.clear();state.plan_id.clear();state.plan_ready=false;LoadModule(hwnd,state);
}
void Layout(HWND hwnd){RECT area{};theme::ClientRect(hwnd,&area);const int width=theme::Logical(area.right),height=theme::Logical(area.bottom);
    theme::Move(GetDlgItem(hwnd,kIntro),22,18,width-44,54);
    const int toolbar_x=std::max(290,width-445);
    theme::Move(GetDlgItem(hwnd,kSearch),22,82,toolbar_x-34,30);
    theme::Move(GetDlgItem(hwnd,kNew),toolbar_x,80,205,38);
    theme::Move(GetDlgItem(hwnd,kEdit),toolbar_x+211,80,105,38);
    theme::Move(GetDlgItem(hwnd,kMore),toolbar_x+322,80,100,38);
    const int actions_top=height-130,content_bottom=actions_top-14;
    const bool wide=width>=900;const int list_width=wide?(width*47/100):width-44;
    const int list_height=wide?content_bottom-122:std::max(100,(content_bottom-122-12)/2);
    const int list_control_width=wide?list_width-22:list_width;
    theme::Move(GetDlgItem(hwnd,kList),22,122,list_control_width,list_height);
    auto list=GetDlgItem(hwnd,kList);const int column_width=std::max(1,list_control_width-18);
    if(column_width<620){
        ListView_SetColumnWidth(list,0,theme::Px(130));ListView_SetColumnWidth(list,1,theme::Px(std::max(100,column_width-260)));
        ListView_SetColumnWidth(list,2,theme::Px(130));ListView_SetColumnWidth(list,3,0);ListView_SetColumnWidth(list,4,0);
    }else{
        ListView_SetColumnWidth(list,0,theme::Px(150));ListView_SetColumnWidth(list,1,theme::Px(std::max(170,column_width-460)));
        ListView_SetColumnWidth(list,2,theme::Px(120));ListView_SetColumnWidth(list,3,theme::Px(90));ListView_SetColumnWidth(list,4,theme::Px(100));
    }
    const int dx=wide?list_width+14:22,dy=wide?122:122+list_height+12,dw=wide?width-dx-22:width-44;
    theme::Move(GetDlgItem(hwnd,kDetail),dx,dy,dw,std::max(80,content_bottom-dy));
    const int gap=8,action_width=(width-44-2*gap)/3,toggle_width=(width-44-gap)/2;
    theme::Move(GetDlgItem(hwnd,kPreview),22,actions_top,action_width,48);
    theme::Move(GetDlgItem(hwnd,kApply),22+action_width+gap,actions_top,action_width,48);
    theme::Move(GetDlgItem(hwnd,kRefresh),22+2*(action_width+gap),actions_top,action_width,48);
    theme::Move(GetDlgItem(hwnd,kWindow),22,actions_top+56,toggle_width,52);
    theme::Move(GetDlgItem(hwnd,kAccount),22+toggle_width+gap,actions_top+56,toggle_width,52);
}
LRESULT CALLBACK Proc(HWND hwnd,UINT message,WPARAM wp,LPARAM lp){
    theme::DpiScope dpi(hwnd,message);auto* state=reinterpret_cast<ModuleState*>(GetWindowLongPtrW(hwnd,GWLP_USERDATA));
    switch(message){
    case WM_CREATE:{
        state=static_cast<ModuleState*>(reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams);
        SetWindowLongPtrW(hwnd,GWLP_USERDATA,reinterpret_cast<LONG_PTR>(state));
        controls::Label(hwnd,kIntro,T(L"ui.ai_workspace_intro"));
        controls::Create(hwnd,L"EDIT",L"",kSearch,WS_VISIBLE|WS_TABSTOP|WS_BORDER|ES_AUTOHSCROLL);
        auto list=controls::RecordList(hwnd,kList);
        for(int i=0;i<5;++i)controls::AddColumn(list,i,theme::Px(i==1?220:150),i==0?T(L"ui.ai_workspace_name"):i==1?T(L"ui.ai_workspace_project"):i==2?T(L"ui.ai_workspace_account_name"):i==3?T(L"ui.ai_workspace_client"):T(L"ui.ai_workspace_setup_state"));
        controls::Button(hwnd,kNew,T(L"ui.ai_workspace_new"),true);controls::Button(hwnd,kEdit,T(L"ui.ai_workspace_edit"));
        controls::Button(hwnd,kMore,T(L"ui.ai_workspace_more"));
        controls::Create(hwnd,L"EDIT",L"",kDetail,WS_VISIBLE|WS_BORDER|WS_VSCROLL|ES_MULTILINE|ES_READONLY|ES_AUTOVSCROLL);
        controls::Button(hwnd,kPreview,T(L"ui.ai_workspace_preview"));controls::Button(hwnd,kApply,T(L"ui.ai_workspace_apply"));
        auto window=controls::Button(hwnd,kWindow,T(L"ui.ai_workspace_open_window"));
        auto account=controls::Button(hwnd,kAccount,T(L"ui.ai_workspace_sign_in"));
        for(auto toggle:{window,account})SetWindowLongPtrW(toggle,GWL_STYLE,(GetWindowLongPtrW(toggle,GWL_STYLE)&~BS_TYPEMASK)|BS_OWNERDRAW);
        controls::Button(hwnd,kRefresh,T(L"ui.ai_workspace_refresh"));
        Layout(hwnd);LoadModule(hwnd,*state);SetTimer(hwnd,1,250,nullptr);return 0;
    }
    case WM_SIZE:Layout(hwnd);return 0;
    case kWorkspaceLeave:
        if(state&&state->controller.Busy()&&state->controller.Operation()=="Apply"){
            MessageBoxW(hwnd,L"系统配置正在应用，请等待实际回执。\r\nSystem setup is in progress. Wait for the actual result.",
                T(L"ui.ai_workspace_title").c_str(),MB_OK|MB_ICONINFORMATION);
            return TRUE;
        }
        return FALSE;
    case WM_TIMER:
        if(state&&state->controller.Poll()){OperationDone(hwnd,*state);state->next_refresh=GetTickCount64()+5000;}
        if(state&&!state->controller.Busy()&&!state->selected.empty()&&GetTickCount64()>=state->next_refresh){
            state->next_refresh=GetTickCount64()+10000;RuntimeStatus(hwnd,*state);
        }return 0;
    case WM_NOTIFY:{auto* notice=reinterpret_cast<NMHDR*>(lp);
        if(notice&&notice->idFrom==kList&&notice->code==LVN_ITEMCHANGED){
            const int index=controls::SelectedRecord(GetDlgItem(hwnd,kList));const auto* file=File(*state);
            if(file&&index>=0&&static_cast<size_t>(index)<file->current_rows.size()){
                const auto id=cred::json_string(file->current_rows[index].obj,"id");if(id!=state->selected){state->selected=id;state->plan_id.clear();state->plan_ready=false;state->window_status={{"ok",false},{"state","unknown"},{"code","not_checked"}};state->next_refresh=0;PaintModule(hwnd,*state);}
            }
        }break;}
    case WM_COMMAND:{
        if(LOWORD(wp)==kSearch&&HIWORD(wp)==EN_CHANGE){PaintModule(hwnd,*state);return 0;}
        if(LOWORD(wp)==kNew){Edit(hwnd,*state,true);return 0;}
        if(LOWORD(wp)==kEdit){Edit(hwnd,*state,false);return 0;}
        if(LOWORD(wp)==kMore){
            const auto command=controls::PopupMenu(hwnd,GetDlgItem(hwnd,kMore),{{kDelete,T(L"ui.ai_workspace_delete"),true}});
            if(command==kDelete)Delete(hwnd,*state);return 0;
        }
        if(LOWORD(wp)==kPreview){const auto* row=Row(*state);if(!row||state->controller.Busy())return 0;
            std::string error;if(!BuildPlan(*state,*row,error)){state->issue=W(error);PaintModule(hwnd,*state);return 0;}
            state->plan_id.clear();state->plan_ready=false;Begin(hwnd,*state,state->plan,"Plan");return 0;}
        if(LOWORD(wp)==kApply){const auto* row=Row(*state);if(row&&state->plan_ready&&state->plan_id==state->selected&&state->plan_rev==row->rev&&state->password_action!="existing_password_missing")Begin(hwnd,*state,state->plan,"Apply");return 0;}
        if(LOWORD(wp)==kRefresh){LoadModule(hwnd,*state);RuntimeStatus(hwnd,*state);return 0;}
        if(LOWORD(wp)==kWindow){const auto* row=Row(*state);if(!ManifestValid(*state,row)||state->controller.Busy()||!cred::json_true(state->window_status,"ok"))return 0;
            const auto running=cred::json_string(state->window_status,"window_state")=="running";
            if(!cred::json_true(state->window_status,running?"can_close":"can_start"))return 0;
            if(!running&&cred::json_string(state->window_status,"account_state")!="signed_in"){
                if(MessageBoxW(hwnd,T(L"ui.ai_workspace_needs_account").c_str(),T(L"ui.ai_workspace_title").c_str(),controls::ConfirmWarning)!=IDOK)return 0;
                state->start_window_after_account=true;Begin(hwnd,*state,Manifest(row),"AccountStart");
            }else Begin(hwnd,*state,Manifest(row),running?"WindowClose":"WindowStart");return 0;}
        if(LOWORD(wp)==kAccount){const auto* row=Row(*state);if(!ManifestValid(*state,row)||state->controller.Busy()||!cred::json_true(state->window_status,"ok"))return 0;
            const auto signed_in=cred::json_string(state->window_status,"account_state")=="signed_in";
            if(!cred::json_true(state->window_status,signed_in?"can_account_stop":"can_account_start"))return 0;
            if(signed_in){std::wstring text=T(L"ui.ai_workspace_signout_confirm");
                text+=L"\r\n"+T(L"ui.ai_workspace_account_name")+L": "+W(cred::json_string(row->obj,"account"));
                if(state->window_status.contains("affected_windows")&&state->window_status["affected_windows"].is_array()){
                    const auto* file=File(*state);
                    for(const auto& affected:state->window_status["affected_windows"])if(affected.is_object()){
                        const auto manifest=cred::json_string(affected,"manifest");std::wstring name=W(manifest);
                        if(file)for(const auto& config:file->current_rows)if(!config.deleted&&cred::json_string(config.obj,"manifest")==manifest){name=W(cred::json_string(config.obj,"name"));break;}
                        text+=L"\r\n• "+name;
                    }
                }
                if(MessageBoxW(hwnd,text.c_str(),T(L"ui.ai_workspace_title").c_str(),controls::ConfirmWarning)!=IDOK)return 0;}
            Begin(hwnd,*state,Manifest(row),signed_in?"AccountStop":"AccountStart");return 0;}
        break;
    }
    case WM_DRAWITEM:{auto* item=reinterpret_cast<DRAWITEMSTRUCT*>(lp);
        if(item&&item->CtlID==kWindow)return controls::DrawToggle(item,state&&cred::json_string(state->window_status,"window_state")=="running"&&cred::json_true(state->window_status,"ok"));
        if(item&&item->CtlID==kAccount)return controls::DrawToggle(item,state&&cred::json_string(state->window_status,"account_state")=="signed_in"&&cred::json_true(state->window_status,"ok"));
        if(theme::DrawButton(item))return TRUE;break;}
    case WM_CTLCOLORSTATIC:case WM_CTLCOLOREDIT:return theme::ControlColor(reinterpret_cast<HDC>(wp),reinterpret_cast<HWND>(lp));
    case WM_DESTROY:KillTimer(hwnd,1);delete state;SetWindowLongPtrW(hwnd,GWLP_USERDATA,0);return 0;
    }return DefWindowProcW(hwnd,message,wp,lp);
}
}
HWND CreateDevelopmentView(HWND parent,const std::filesystem::path& folder,const std::filesystem::path& config_root,
                           const std::filesystem::path& launcher_root,WorkspaceController::Adapter adapter){
    static const wchar_t* name=L"CredLedgerAIWorkspaceModule";static bool registered=false;
    if(!registered){WNDCLASSW cls{};cls.lpfnWndProc=Proc;cls.hInstance=GetModuleHandleW(nullptr);cls.lpszClassName=name;
        cls.hCursor=LoadCursorW(nullptr,IDC_ARROW);cls.hbrBackground=theme::BackgroundBrush();
        if(!RegisterClassW(&cls)&&GetLastError()!=ERROR_CLASS_ALREADY_EXISTS)return nullptr;registered=true;}
    auto* state=new ModuleState;state->folder=folder;state->config_root=config_root;state->launcher_root=launcher_root;state->controller.test_adapter=std::move(adapter);
    auto view=CreateWindowExW(0,name,L"",WS_CHILD|WS_CLIPCHILDREN|WS_CLIPSIBLINGS,0,0,100,100,parent,nullptr,GetModuleHandleW(nullptr),state);
    if(!view)delete state;return view;
}
void RefreshDevelopmentView(HWND view){if(!IsWindow(view))return;
    auto* state=reinterpret_cast<ModuleState*>(GetWindowLongPtrW(view,GWLP_USERDATA));
    if(state){LoadModule(view,*state);state->next_refresh=0;}
}
}
