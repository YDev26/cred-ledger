// 抽取后用例与共享状态的合成契约测试：草稿、权限、Git 命令、配置路径和代理状态。
// 用可注入回调和临时文件检验顺序/失败副作用，不启动真实代理或修改全局 Git。
#include "pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.h"
#include "pipeline/L3_4-Git/L4_4_1-GitUseCase.h"
#include "pipeline/L3_4-Git/L4_4_2-GitConfig.h"
#include "pipeline/L2-Common/L2_1-EditorDraft.h"
#include "pipeline/L1-Core/L1-ProxyState.h"
#include "pipeline/L3_3-Proxy/L4_3_1-HttpTransportPolicy.h"
#include "pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.h"
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include "pipeline/L2-Common/L2_2-Platform.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <chrono>
#include <windows.h>
#include <shellapi.h>

namespace {
int checks=0;
void check(bool condition,const char* message){++checks;if(!condition)throw std::runtime_error(message);}
void process_arguments(){
    // 用Windows解析器回读，覆盖尾部斜杠和内嵌引号；不启动子进程。
    for(const auto& value:std::vector<std::wstring>{L"",L"plain",L"two words",L"C:\\path with spaces\\",L"a\\\"b",L"\"quoted\"",L"中文路径\\"}){
        const auto command=L"fixture.exe "+cred::quote_process_argument(value);
        int count=0;auto args=CommandLineToArgvW(command.c_str(),&count);
        const bool correct=args&&count==2&&args[1]==value;if(args)LocalFree(args);
        check(correct,"Shared process argument quoting must round-trip through the Windows argv parser");
    }
}
void strict_flags_and_paths(const std::filesystem::path& root){
    using nlohmann::json;
    check(cred::json_true(json{{"ok",true}},"ok"),"Explicit true must remain true");
    for(const auto& value:{json(false),json(),json(1),json(0),json("true"),json::array(),json::object()})
        check(!cred::json_true(json{{"ok",value}},"ok"),"Only a typed boolean true may enable a capability");
    for(const auto& value:{json(),json(1),json("ok"),json::array(),json::object()})
        check(!cred::json_true(value,"ok"),"Missing flags and nonobjects must fail closed");
    const auto file=root/"plain-path.txt";{std::ofstream out(file);out<<"synthetic";}
    check(cred::path_exists_without_reparse(root)&&cred::path_exists_without_reparse(file),"Existing ordinary paths must pass the shared attribute predicate");
    check(!cred::path_exists_without_reparse(root/"missing"),"Failed attribute query must remain false");
}
// 转换失败不能返回可用半成品；取消/验证失败不调用 writer，成功刷新仍指向同一对象。
void drafts(){
    using namespace cred;
    const nlohmann::json current={{"id","synthetic"},{"secret","synthetic-secret"},{"count",2},{"models",{"a"}}};
    auto parsed=convert_editor_fields(current,{{"secret","••••••",EditorValueKind::Existing,true,true},
        {"count","3",EditorValueKind::Existing},{"models"," a, b , ,b ",EditorValueKind::StringList}});
    check(parsed.ok&&parsed.value["secret"]==current["secret"]&&parsed.value["count"]==3,"dynamic types and masked secret retained");
    check(parsed.value["models"]==nlohmann::json({"a","b","b"})&&parsed.changed_fields==std::vector<std::string>({"count","models"}),"route list conversion retains order and duplicates for original validator");
    parsed=convert_editor_fields(current,{{"count","4",EditorValueKind::Integer},{"models","invalid",EditorValueKind::Boolean}});
    check(!parsed.ok&&parsed.value.is_null()&&current["count"]==2,"conversion failure cannot leak a partially applicable draft");
    for(const auto& value:{"", "2x", "999999999999999999999"})
        check(!convert_editor_fields({},{{"width",value,EditorValueKind::Integer}}).ok,"invalid integer rejected");
    int validations=0,writes=0;
    const EditorIdentity first{"synthetic-a","credentials.jsonl","a"},second{"synthetic-b","preferences","width"};
    const auto validate=[&]{++validations;return std::string("rejected");};
    const auto write=[&]{++writes;return std::string();};
    auto saved=submit_editor_draft(first,false,validate,write);
    check(!saved.written&&!saved.refresh&&validations==0&&writes==0,"cancel cannot validate or write");
    saved=submit_editor_draft(first,true,validate,write);
    check(saved.error=="rejected"&&writes==0&&saved.object.source==first.source,"validation short circuit preserves source identity");
    saved=submit_editor_draft(second,true,[]{return std::string();},[]{return std::string("conflict");});
    check(!saved.written&&!saved.refresh&&saved.error=="conflict"&&saved.object.source==second.source,"failed write does not refresh another folder");
    saved=submit_editor_draft(second,true,[]{return std::string();},write);
    check(saved.written&&saved.refresh&&writes==1&&saved.object.key=="width","success projects precise refresh identity");
}
cred::GrantEvent event(){
    using nlohmann::json;
    json value={{"schema_version",1},{"event_id","pipeline-event"},{"id","pipeline-grant"},{"rev",1},
        {"prev_event_id",nullptr},{"op","issue"},{"authority_id","synthetic"},{"authority_epoch",1},
        {"subject_type","ai"},{"subject_id","synthetic-ai"},{"run_id","synthetic-run"},{"execution_node_id","synthetic-node"},
        {"resource_type","credential"},{"resource_id","synthetic-key"},{"actions",{"proxy_exec"}},
        {"constraints",{{"operation_ids",{"http.request"}},{"models",{"model-a","model-b"}},{"resource_revision","1"}}},
        {"issued_by",{{"subject_type","human"},{"subject_id","synthetic-human"}}},
        {"issued_at","2026-11-19T00:00:00Z"},{"not_before","2026-11-19T00:00:00Z"},
        {"expires_at","2099-01-01T00:00:00Z"},{"state","active"},{"reason","synthetic pipeline"}};
    cred::GrantEvent parsed;std::string error;check(cred::parse_grant_event(value,parsed,error),"synthetic grant fixture must parse");return parsed;
}
// 确认前取消、确认后重验失败和真实 writer 的次序分别观察，不把 UI 批准当永久有效。
void permissions(const std::filesystem::path& root){
    using namespace cred;auto proposed=event();AiPlanResult plan;plan.ok=true;plan.planned_grants.push_back(grant_event_json(proposed));
    proposed.constraints.models={"model-a"};
    check(revalidate_ai_permission(proposed,proposed.expires_epoch,plan),"fresh binding allows narrowed model subset");
    auto bad=proposed;bad.constraints.models.clear();check(!revalidate_ai_permission(bad,bad.expires_epoch,plan),"empty models cannot widen finite ceiling");
    bad=proposed;bad.run_id="another-run";check(!revalidate_ai_permission(bad,bad.expires_epoch,plan),"fresh plan cannot authorize another run");
    check(!revalidate_ai_permission(proposed,proposed.expires_epoch+1,plan),"expiry above binding rejected");
    GrantWriteOptions options;options.grants=root/"grants.jsonl";options.dry_run=false;options.expect_empty=true;
    int reads=0;
    HumanPermissionEnvironment human_environment{[&]{++reads;return FolderLoad{};},[]{throw std::runtime_error("clock must not follow invalid catalog");return int64_t(0);}};
    auto human=issue_human_permission(proposed,options,false,{},human_environment);
    check(human.write.code=="confirmation_cancelled"&&reads==0,"human cancel cannot reload catalog");
    human=issue_human_permission(proposed,options,true,{},human_environment);
    check(!human.write.applied&&human.validation_code=="catalog_invalid"&&reads==1&&!std::filesystem::exists(options.grants),"invalid human catalog short circuits clock, duplicate check and writer");
    reads=0;
    auto result=issue_reviewed_permission(proposed,options,false,[&]{++reads;return true;});
    check(result.code=="confirmation_cancelled"&&reads==0&&!std::filesystem::exists(options.grants),"cancel before independent revalidation and no file");
    result=issue_reviewed_permission(proposed,options,true,[&]{++reads;return false;});
    check(result.code=="permission_changed"&&reads==1&&!std::filesystem::exists(options.grants),"post-confirmation changed catalog cannot write");
    result=issue_reviewed_permission(proposed,options,true,[&]{++reads;return revalidate_ai_permission(proposed,proposed.expires_epoch,plan);});
    check(result.ok&&result.applied&&reads==2,"reviewed permission reaches original writer exactly after revalidation");
    const auto store=load_grants(options.grants);
    check(store.ok&&permission_already_granted(store,proposed,proposed.not_before_epoch),"duplicate detection consumes original stored grant");
    auto scheduled=store;
    scheduled.grants.front().issue.not_before_epoch=proposed.not_before_epoch+60;
    check(!permission_already_granted(scheduled,proposed,proposed.not_before_epoch),"Future permission must not block a currently effective grant as an active duplicate");
    check(permission_already_granted(scheduled,proposed,proposed.not_before_epoch+60),"Duplicate becomes active at the inclusive not-before boundary");
    check(!permission_already_granted(scheduled,proposed,proposed.expires_epoch),"Duplicate detection must exclude the exclusive expiry boundary");
    result=issue_reviewed_permission(proposed,options,true,[]{return true;});
    check(!result.ok&&!result.applied,"original grants CAS remains authoritative");
    options.grants=root/"dry.jsonl";options.dry_run=true;
    result=issue_reviewed_permission(proposed,options,true,[]{return true;});
    check(result.ok&&!result.applied&&!std::filesystem::exists(options.grants),"dry run does not become applied");
}
// 用回调次数验证计划/确认/应用的分工，而非仅比较字符串外观。
void git_commands(){
    using namespace cred;GitHelperOptions options;options.repo="synthetic-repo";options.key="synthetic-key";
    std::string order;bool conflict=true,build_ok=true,apply_ok=true,force_used=false;
    GitCommandDependencies dependencies{
        [&](const auto& value,auto& plan,auto& error){order+='b';check(value.repo==options.repo,"Git scope preserved");plan.conflict=conflict;error=build_ok?"":"invalid";return build_ok;},
        [&](const auto&,bool force,auto& error){order+='a';force_used=force;error=apply_ok?"":"conflict";return apply_ok;},
        [&](const auto& value,auto&){order+='r';check(value.key.empty()&&value.folder.empty(),"remove needs no existing credential");return true;}};
    auto confirm=[&]{order+='c';return true;};auto overwrite=[&]{order+='o';return true;};
    auto result=install_git_helper(options,[]{return false;},overwrite,dependencies);
    check(result.cancelled&&order.empty(),"cancel cannot build or apply Git plan");
    result=install_git_helper(options,confirm,[]{return false;},dependencies);
    check(result.cancelled&&order=="cb","conflict cancel cannot apply");order.clear();
    result=install_git_helper(options,confirm,overwrite,dependencies);
    check(result.applied&&order=="cboa"&&force_used,"confirm then reread plan then overwrite confirmation then apply");order.clear();
    conflict=false;apply_ok=false;result=install_git_helper(options,confirm,overwrite,dependencies);
    check(!result.applied&&result.error=="conflict"&&order=="cba"&&!force_used,"late adapter conflict remains authoritative");order.clear();
    build_ok=false;result=install_git_helper(options,confirm,overwrite,dependencies);
    check(!result.applied&&result.stage==GitCommandStage::Plan&&order=="cb","bad plan short circuits writer");order.clear();
    options.key.clear();result=remove_git_helper(options,confirm,dependencies);
    check(result.applied&&order=="cr","remove bypasses key validation and install plan");
}
std::string file_bytes(const std::filesystem::path& path){std::ifstream input(path,std::ios::binary);return {std::istreambuf_iterator<char>(input),{}};}
// 配置缺失、相对路径解析和端口边界在合成目录内核对；不据此声称真实服务可运行。
void proxy_configuration(const std::filesystem::path& root){
    using namespace cred;const auto path=root/"proxy.jsonl";
    nlohmann::json value={{"folder",(root/"credentials").u8string()},{"cred",(root/"cred.exe").u8string()},
        {"listen","127.0.0.1:4010"},{"optional",{{"nested","retained"}}},
        {"routes",nlohmann::json::array({{{"prefix","/cred/demo"},{"service_id","demo-service"},
            {"credential_id","demo-credential"},{"placeholder","SYNTHETIC-PLACEHOLDER"},{"enforce_auth",false}}})}};
    GatewayConfig empty;std::filesystem::path backup;std::string code;
    check(save_gateway_config(path,empty,value,backup,code),"proxy JSONL create must use the shared writer");
    const auto first=load_gateway_config(path);
    auto relative=first.value;relative["folder"]="../credentials";relative["grants"]="../permissions";relative["audit"]="requests.log";relative["cred"]="";
    check(validate_gateway_config(relative,code),"portable paths and adjacent CLI default must be accepted");
    const auto resolved=resolve_gateway_paths(relative,path);
    check(resolved["folder"]==config_path(path,"../credentials").u8string()&&resolved["audit"]==config_path(path,"requests.log").u8string()&&relative["folder"]=="../credentials","runtime paths must resolve from JSONL without changing stored values");
    check(first.ok&&first.value["v"]==3&&first.value["id"]=="proxy"&&first.value["rev"]==1&&first.value["op"]=="create"&&
        first.value["routes"]==value["routes"]&&first.value["optional"]==value["optional"],"proxy config must retain business fields and add revision metadata");
    value=first.value;value["listen"]="127.0.0.1:4011";
    check(save_gateway_config(path,first,value,backup,code)&&file_bytes(backup)==first.snapshot,"proxy update backup must preserve the exact previous JSONL");
    const auto second=load_gateway_config(path);
    check(second.ok&&second.value["rev"]==2&&second.value["op"]=="update"&&second.value["listen"]==value["listen"]&&
        second.snapshot.rfind(first.snapshot,0)==0,"proxy update must append and reload the newest revision");
    check(!save_gateway_config(path,first,value,backup,code)&&code=="config_conflict"&&file_bytes(path)==second.snapshot,"stale config snapshot cannot overwrite a newer revision");
    auto invalid=second.value;invalid["rev"]=4;const auto broken=root/"proxy-broken.jsonl";
    {std::ofstream output(broken,std::ios::binary);output<<first.snapshot<<invalid.dump()<<'\n';}
    check(!load_gateway_config(broken).ok,"proxy consumer must reject a skipped revision chain");
    FileContract contract;contract.file=path.filename().u8string();contract.identity="id";contract.key_fields={"id"};contract.strict_revisions=true;
    auto file=load_folder_file(path,contract,code);check(code.empty()&&file.current_rows.size()==1,"proxy consumer and shared collection must project the same current row");
    check(append_delete(root,contract,file.current_rows.front(),code)&&!load_gateway_config(path).ok,"shared delete tombstone must prevent loading a proxy instance");
    file=load_folder_file(path,contract,code);
    check(code.empty()&&file.current_rows.front().deleted&&append_restore(root,contract,file.current_rows.front(),code),"shared restore must accept the deleted configuration revision");
    const auto restored=load_gateway_config(path);
    check(restored.ok&&restored.value["rev"]==4&&restored.value["routes"]==second.value["routes"],"restored proxy configuration must retain its history and business data");
    auto another=value;another["id"]="second-proxy";
    check(append_create(root,contract,another,code)&&!load_gateway_config(path).ok,"one proxy file cannot ambiguously select between multiple identities");
}
void git_configuration(const std::filesystem::path& root){
    using namespace cred;
    FileContract contract;contract.file="helpers.jsonl";contract.identity="id";contract.key_fields={"id"};contract.strict_revisions=true;
    nlohmann::json value={{"v",3},{"id","first"},{"repo","project"},{"folder","../credentials"},
        {"key","synthetic"},{"url","https://example.invalid"},{"global",false}};
    std::string code;
    check(append_create(root,contract,value,code),"save actual Git helper config");
    value["id"]="second";value["key"]="second-key";
    check(append_create(root,contract,value,code),"same file supports multiple helper records");
    GitHelperOptions options;nlohmann::json selected;
    check(load_git_helper_config(root/contract.file,"first",options,selected,code)&&options.key=="synthetic"&&!options.global,"Git reads selected saved identity");
    check(options.repo==config_path(root/contract.file,"project")&&options.folder==config_path(root/contract.file,"../credentials")&&selected["folder"]=="../credentials","Git must resolve relative paths only for execution and retain raw JSON");
    check(load_git_helper_config(root/contract.file,"second",options,selected,code)&&options.key=="second-key","Git keeps selected records separate");
    auto file=load_folder_file(root/contract.file,contract,code);
    check(append_delete(root,contract,file.current_rows.front(),code)&&!load_git_helper_config(root/contract.file,field_raw(file.current_rows.front().obj,"id"),options,selected,code),"deleted saved config cannot execute");
    value["rev"]=7;value["op"]="update";value["updated_ts"]="synthetic";
    {std::ofstream output(root/contract.file,std::ios::app);output<<value.dump()<<'\n';}
    check(!load_git_helper_config(root/contract.file,"second",options,selected,code),"Git rejects invalid revision history");
}
// 外部/未知/自有实例分别测试，状态机不可把请求意图当已运行事实或擅停别人实例。
void proxy_events(){
    using namespace cred;ProxyState a,b;
    check(proxy_command_allowed(a,false,ProxyCommand::Start),"confirmed stopped can start");
    begin_proxy_command(a,ProxyCommand::Start);proxy_command_dispatched(a,ProxyCommand::Start,true);
    check(a.owned&&a.newly_started&&!proxy_command_allowed(a,true,ProxyCommand::Start),"busy start retains pending ownership and rejects duplicate");
    check(merge_proxy_observation(a,{true,true,true,"running"},10).empty()&&a.confirmed_at==10,"successful start confirms facts");
    merge_proxy_observation(a,{false,false,false,"timeout"},20);
    check(!a.known&&a.running&&a.owned&&a.confirmed_at==10,"unknown preserves last confirmed running state and timestamp");
    auto command=request_proxy_stop(a);check(command==ProxyCommand::Status&&a.stop_requested,"unknown stop first observes");
    begin_proxy_command(a,command);merge_proxy_observation(a,{true,true,true,"running"},30);
    check(next_proxy_command(a,false,false,false)==ProxyCommand::Stop,"stop intent survives status observation");
    begin_proxy_command(a,ProxyCommand::Stop);merge_proxy_observation(a,{true,true,true,"stop_failed"},40);
    check(a.running&&!a.stop_requested&&next_proxy_command(a,false,false,false)==ProxyCommand::None,"failed Stop cannot automatically retry");
    check(next_proxy_command(a,false,true,false)==ProxyCommand::Status,"periodic check remains read only");
    b=a;merge_proxy_observation(b,{true,false,true,"stopped"},50);
    check(a.running&&!b.running,"partial stop affects only observed instance");
    check(rollback_proxy_start(a,true)==ProxyCommand::None&&!a.newly_started,"busy rollback retains original no retry behavior");
    a.newly_started=true;check(rollback_proxy_start(a,false)==ProxyCommand::Stop,"new owned running instance rolls back");
    ProxyState external;external.known=false;external.operation="Status";
    merge_proxy_observation(external,{true,true,true,"running"},60);
    check(external.owned&&request_proxy_stop(external)==ProxyCommand::Stop,"managed observation supports takeover");
    begin_proxy_command(external,ProxyCommand::Status);external.stop_requested=false;
    check(merge_proxy_observation(external,{true,false,true,"stopped"},70)=="unexpected_stop","unexpected loss emits notice");
    ProxyState rejected;check(reject_proxy_command(rejected,ProxyCommand::Start)=="start_failed"&&rejected.known&&!rejected.owned,"worker rejection cannot invent ownership");
    rejected=a;reject_proxy_command(rejected,ProxyCommand::Stop);
    check(!rejected.known&&rejected.running&&!rejected.stop_requested,"stop scheduling failure preserves ON and clears retry intent");
}
}
int main(){
    const auto root=std::filesystem::temp_directory_path()/("cred-opt04-"+std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    try{std::filesystem::create_directories(root);process_arguments();strict_flags_and_paths(root);drafts();permissions(root);git_commands();proxy_configuration(root);git_configuration(root);proxy_events();
        std::filesystem::remove_all(root);std::cout<<checks<<" pipeline behavior checks passed\n";return 0;}
    catch(const std::exception& error){std::cerr<<"pipeline failure after "<<checks<<": "<<error.what()<<"; synthetic evidence: "<<root<<"\n";return 1;}
}
