// 桌面账号资料适配的合成测试：只创建临时 JSONL，保存/显式读取虚构密码并检查元数据。
// 不是 Windows 账号创建或 ACL 应用验收；读写审计和错误路径也不应泄漏哨兵值。
#include "pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.h"
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include <windows.h>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <cstdlib>

namespace {
using nlohmann::json;
int checks=0;
void check(bool condition,const char* message) { ++checks; if(!condition) throw std::runtime_error(message); }
// 作用域结束自动清理临时目录并恢复审计环境变量；测试数据不写进用户真实凭证夹。
struct Fixture {
    std::filesystem::path folder=std::filesystem::temp_directory_path()/("cred-desktop-account-"+std::to_string(GetCurrentProcessId()));
    json app={{"v",1},{"kind","folder-contract"},{"file","accounts.jsonl"},{"label","Synthetic accounts"},
        {"identity","app"},{"key_fields",{"id"}},{"secret_fields",{"secret-*","password"}},
        {"required_fields",{"id","v","entity","state"}},{"defaults",{{"v",3},{"entity","app"},{"state","active"}}}};
    std::wstring old_audit;
    Fixture() {
        std::filesystem::create_directories(folder); policy();
        const auto* previous=_wgetenv(L"CRED_AUDIT_DIR"); if(previous) old_audit=previous;
        std::filesystem::create_directories(folder/"audit");
        SetEnvironmentVariableW(L"CRED_AUDIT_DIR",(folder/"audit").wstring().c_str());
        std::ofstream(folder/"accounts.jsonl");
        std::ofstream(folder/"devices.jsonl")<<json{{"id","Host-1"},{"state","active"}}.dump()<<'\n'
            <<json{{"id","Laptop-1"},{"state","active"}}.dump()<<'\n';
        std::ofstream(folder/"assistants.jsonl")<<json{{"id","AI-1"},{"state","active"}}.dump()<<'\n';
    }
    ~Fixture() {
        SetEnvironmentVariableW(L"CRED_AUDIT_DIR",old_audit.empty()?nullptr:old_audit.c_str());
        std::error_code ec; std::filesystem::remove_all(folder,ec);
    }
    void policy() {
        std::ofstream out(folder/"folder-contract.jsonl"); out<<app.dump()<<'\n';
        for(const auto& entry:{std::make_pair("devices.jsonl","device"),{"assistants.jsonl","ai-identity"}})
            out<<json{{"v",1},{"kind","folder-contract"},{"file",entry.first},{"label",entry.first},
                {"identity",entry.second},{"key_fields",{"id"}}}.dump()<<'\n';
    }
};
// 从缺失记录、显式保存/读取、绑定不符推进到锁/CAS 和契约映射，覆盖成功与拒绝路径。
void run() {
    Fixture f; cred::DesktopAccountRequest request;
    request.folder=f.folder; request.id="local-account-1"; request.device="Host-1";
    auto result=cred::desktop_account(request);
    check(!result["ok"].get<bool>() && result["code"]=="account_record_missing","Missing metadata must not create an account");
    request.store_secret=true; request.password="SYNTHETIC-password-1";
    request.file="accounts.jsonl"; request.account="CredLedgerAI"; request.ai_id="AI-1";
    result=cred::desktop_account(request);
    check(result.value("ok",false) && result["revision"]==1 && result["has_password"]==true && !result.contains("password"),"Create must use revision writer and return metadata only");
    request.store_secret=false; request.password.clear(); request.file.clear(); request.account.clear(); request.ai_id.clear();
    result=cred::desktop_account(request);
    check(result.value("ok",false) && result["account"]=="CredLedgerAI" && result["ai_identity_id"]=="AI-1" && !result.contains("password"),"Metadata must resolve the contract and conceal password");
    request.read_secret=true; result=cred::desktop_account(request);
    check(result.value("ok",false) && result["password"]=="SYNTHETIC-password-1","Only explicit read may return the password");
    request.device="Laptop-1"; result=cred::desktop_account(request);
    check(result["code"]=="account_binding_mismatch" && !result.contains("password"),"Existing account cannot be reassigned across devices");
    request.device="Host-1"; request.account="OtherAccount";
    check(cred::desktop_account(request)["code"]=="account_binding_mismatch","Existing username must match"); request.account.clear();
    request.ai_id="OtherAI";
    check(cred::desktop_account(request)["code"]=="account_binding_mismatch","Existing AI must match"); request.ai_id.clear();
    request.read_secret=false; request.store_secret=true; request.password="SYNTHETIC-password-2";
    result=cred::desktop_account(request);
    check(result.value("ok",false) && result["revision"]==2 && !result.contains("password"),"Update must append a revision and conceal the new password");
    auto load=cred::load_folder(f.folder); const auto* file=cred::find_folder_file(load,"accounts.jsonl");
    check(load.ok && file && file->all_rows.size()==2 && file->current_rows.front().obj["secret-1"]==request.password,"Revision history must preserve the old entry");
    std::string error; const auto stale=file->current_rows.front(); auto changed=stale.obj; changed["note"]="external";
    check(cred::append_update(f.folder,file->contract,stale,changed,error),"External synthetic update failed");
    check(!cred::append_update(f.folder,file->contract,stale,changed,error),"Reused writer must reject stale CAS snapshots");
    load=cred::load_folder(f.folder); file=cred::find_folder_file(load,"accounts.jsonl");
    auto referenced=file->current_rows.front().obj; referenced["credential_id"]="shared-key";
    check(cred::append_update(f.folder,file->contract,file->current_rows.front(),referenced,error),"Synthetic shared-reference write failed");
    check(cred::desktop_account(request)["code"]=="account_secret_reference_conflict","Existing shared-secret reference must not acquire a duplicate local password");
    load=cred::load_folder(f.folder); file=cred::find_folder_file(load,"accounts.jsonl");
    referenced=file->current_rows.front().obj; referenced.erase("credential_id");
    check(cred::append_update(f.folder,file->contract,file->current_rows.front(),referenced,error),"Synthetic reference removal failed");
    {
        cred::FolderWriteSession lock; check(lock.Acquire(f.folder/"accounts.jsonl",error),"Synthetic account lock failed");
        check(cred::desktop_account(request)["code"]=="account_locked","Password update must honor existing cross-process lock");
    }
// 先改变契约再调用，证明 writer 读取现行只读策略，而非沿用上次成功缓存。
    f.app["read_only_collection"]=true; f.policy();
    check(cred::desktop_account(request)["code"]=="account_read_only","Read-only collection cannot be changed");
    f.app["read_only_collection"]=false; f.policy();
    request.id="new-id"; request.file="accounts.jsonl";
    check(cred::desktop_account(request)["code"]=="account_creation_fields_missing","Creation requires explicit account and AI binding");
    request.account="AnotherAI"; request.ai_id="missing";
    check(cred::desktop_account(request)["code"]=="account_ai_invalid","Creation must resolve an active AI record");
    request.ai_id="AI-1"; request.device="missing";
    check(cred::desktop_account(request)["code"]=="account_device_invalid","Creation must resolve an active device record");
    request.device="Host-1"; request.id="mapped-account";
    f.app["ui"]["desktop_account"]={{"account","login"},{"password","password"},{"device","host_id"},{"ai_identity","assistant_id"}}; f.policy();
    result=cred::desktop_account(request);
    check(result.value("ok",false) && !result.contains("password"),"Contract role mapping must support alternate field names");
    request.store_secret=false; request.read_secret=true;
    check(cred::desktop_account(request)["password"]=="SYNTHETIC-password-2","Mapped password must use the same explicit read path");
    f.app["ui"]["desktop_account"]["password"]="note"; f.policy();
    check(cred::desktop_account(request)["code"]=="account_contract_invalid","Mapping must not expose a field outside the secret policy");
    std::ifstream audit(f.folder/"audit"/"audit.jsonl");
    const std::string bytes={std::istreambuf_iterator<char>(audit),{}};
    check(bytes.find("desktop_account_write")!=std::string::npos && bytes.find("desktop_account_read")!=std::string::npos &&
        bytes.find("SYNTHETIC-password")==std::string::npos,"Read/write audit must record fixed actions without password values");
}
// 元数据准备与系统账号操作分离；计划不得写文件，重复应用复用原修订，冲突不得恢复墓碑。
void references() {
    Fixture f;
    const auto before=std::filesystem::file_size(f.folder/"devices.jsonl");
    auto result=cred::prepare_desktop_references(f.folder,"Host-2","AI-2",false);
    check(result.value("ok",false)&&result["proposed"].size()==2&&result["created"].empty(),"Reference plan must propose two metadata records");
    check(std::filesystem::file_size(f.folder/"devices.jsonl")==before,"Reference plan must not append records");
    result=cred::prepare_desktop_references(f.folder,"Host-2","AI-2",true);
    check(result.value("ok",false)&&result["created"].size()==2,"Reference apply must create both missing records");
    auto load=cred::load_folder(f.folder);const auto* devices=cred::find_folder_file(load,"devices.jsonl");
    const auto rows=devices->all_rows.size();
    result=cred::prepare_desktop_references(f.folder,"Host-2","AI-2",true);
    check(result.value("ok",false)&&result["created"].empty()&&result["reused"].size()==2,"Repeated apply must reuse both identities");
    load=cred::load_folder(f.folder);devices=cred::find_folder_file(load,"devices.jsonl");
    check(devices->all_rows.size()==rows,"Repeated apply must not append duplicate revisions");
    check(cred::prepare_desktop_references(f.folder,"AI-2","AI-3",true)["code"]=="reference_identity_mismatch","Wrong entity ID must not be rebound");
    check(cred::prepare_desktop_references(f.folder,"same","same",true)["code"]=="reference_request_invalid","Device and AI IDs must differ");
    std::ofstream(f.folder/"devices.jsonl",std::ios::app)<<json{{"id","Host-2"},{"v",3},{"entity","device"},{"op","delete"},{"rev",2}}.dump()<<'\n';
    check(cred::prepare_desktop_references(f.folder,"Host-2","AI-2",true)["code"]=="reference_inactive","Reference apply must not restore a deleted device");
    // 后一个集合要求额外字段时必须在预览中拒绝，不能先写前一个集合再遇到必填错误。
    std::ofstream contract(f.folder/"folder-contract.jsonl");contract<<f.app.dump()<<'\n';
    contract<<json{{"v",1},{"kind","folder-contract"},{"file","devices.jsonl"},{"label","Devices"},{"identity","device"},{"key_fields",{"id"}},{"required_fields",{"id","required_site"}}}.dump()<<'\n';
    contract<<json{{"v",1},{"kind","folder-contract"},{"file","assistants.jsonl"},{"label","AI"},{"identity","ai-identity"},{"key_fields",{"id"}}}.dump()<<'\n';contract.close();
    const auto assistants=std::filesystem::file_size(f.folder/"assistants.jsonl");
    result=cred::prepare_desktop_references(f.folder,"Host-3","AI-3",false);
    check(!result.value("ok",false),"Reference plan must reject unsatisfied custom required fields");
    result=cred::prepare_desktop_references(f.folder,"Host-3","AI-3",true);
    check(!result.value("ok",false)&&std::filesystem::file_size(f.folder/"assistants.jsonl")==assistants,"Required field failure must not partially append metadata");
}
}
int main() {
    try { run(); references(); std::cout<<checks<<" desktop account checks passed\n"; return 0; }
    catch(const std::exception& error) { std::cerr<<error.what()<<'\n'; return 1; }
}
