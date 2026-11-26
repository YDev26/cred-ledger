// R23 回归覆盖授权概念/表单帮助、到期和模型范围、审计隐私投影及历史恢复取消路径。
// 定时器与 CBT hook 自动驱动当前线程合成窗口；目录/事件均为虚构测试材料，不等价真实授权审批或 provider 验收。
#include "UiTestFind.h"
#include "pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.h"
#include "pipeline/L2-Common/L2_1-AuditView.h"
#include "pipeline/L3_2-Permissions/L4_2_2-GrantWrite.h"
#include "pipeline/L3_2-Permissions/L4_2_2-HumanGrant.h"
#include "pipeline/L2-Common/L2_1-FolderSupport.h"
#include "pipeline/L2-Common/L2_3-AuditDialog.h"
#include "UiTestWait.h"
#include "ui_dpi_tests.h"
#include "pipeline/L3_2-Permissions/L4_2_3-PermissionForms.h"
#include "pipeline/L3_2-Permissions/L4_2_3-PermissionHelp.h"
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L2-Common/L2_3-FolderDialogs.h"
#include "pipeline/L2-Common/L2_3-UiControls.h"
#include <commctrl.h>
#include <windows.h>
#include <fstream>
#include <iostream>
#include <cstdlib>

namespace {
void Check(bool value,const char* message){if(!value){std::cerr<<message<<'\n';std::exit(1);}}
void Write(const std::filesystem::path& path,const std::string& text){std::ofstream out(path,std::ios::binary);out<<text;}
}

namespace {
std::filesystem::path ui_root;
int ui_mode=0;
bool ui_checked=false;
const cred::FolderLoad* ui_catalog=nullptr;
HHOOK save_hook=nullptr;
bool help_checked=false;
void CALLBACK ClosePermissionHelp(HWND,UINT,UINT_PTR timer,DWORD) {
    HWND hwnd=FindUiWindow(L"CredLedgerPermissionHelp",nullptr);if(!hwnd)return;
    KillTimer(nullptr,timer);
    TestWindowDpi(hwnd);
    const auto text=cred::ui::controls::ReadText(GetDlgItem(hwnd,14101));
    Check(text.find(L"proxy_exec")!=std::wstring::npos&&text.find(L"http.request")!=std::wstring::npos,
        "Concept help must explain action and operation identifiers");
    SendMessageW(hwnd,WM_HELP,0,0);
    Check(GetFocus()==GetDlgItem(hwnd,14101),"F1 inside help must focus its text instead of opening nested help");
    help_checked=true;SendMessageW(hwnd,WM_COMMAND,IDCANCEL,0);
}
// 先保存草稿和校验提示，再打开/关闭帮助；回到同窗口后必须保留原值和 owner 可交互状态。
void CheckFormHelp(HWND hwnd,bool f1) {
    const auto models=cred::ui::controls::ReadText(GetDlgItem(hwnd,13808));
    const auto note=cred::ui::controls::ReadText(GetDlgItem(hwnd,13810));
    help_checked=false;
    Check(SetTimer(nullptr,0,20,ClosePermissionHelp)!=0,"Concept help timer failed");
    SendMessageW(hwnd,f1?WM_HELP:WM_COMMAND,f1?0:13820,0);
    Check(help_checked&&IsWindow(hwnd)&&IsWindowEnabled(hwnd)&&
        cred::ui::controls::ReadText(GetDlgItem(hwnd,13808))==models&&
        cred::ui::controls::ReadText(GetDlgItem(hwnd,13810))==note,
        "Returning from concept help must preserve draft values and validation messages");
}
LRESULT CALLBACK ConfirmSave(int code,WPARAM wp,LPARAM lp) {
    if(code==HCBT_ACTIVATE) {
        wchar_t title[128]{};GetWindowTextW(reinterpret_cast<HWND>(wp),title,128);
        if(std::wstring(title)==cred::ui::locale::Get(L"ui.confirm_restore"))PostMessageW(reinterpret_cast<HWND>(wp),WM_COMMAND,IDCANCEL,0);
    }return CallNextHookEx(save_hook,code,wp,lp);
}
// ui_mode 选择一条已准备好的模态场景，找到已显示目标才停 timer；DPI 检查后再执行本场景动作。
void CALLBACK CheckRound23Dialog(HWND,UINT,UINT_PTR timer,DWORD) {
    const wchar_t* classes[]={nullptr,L"CredLedgerRequestAuditDialog",L"CredLedgerPermissionForm",
        L"CredLedgerPermissionForm",L"CredLedgerCredHistoryDialog",L"CredLedgerCredRawDialog"};
    HWND hwnd=FindUiWindow(classes[ui_mode],nullptr);if(!hwnd)return;
    KillTimer(nullptr,timer);ui_checked=true;
    std::cerr<<"Round23 dialog mode: "<<ui_mode<<" before DPI\n";
    TestWindowDpi(hwnd);
    std::cerr<<"Round23 dialog mode: "<<ui_mode<<" after DPI\n";
    if(ui_mode==1) {
        WaitAudit(hwnd);
        Check(ListView_GetItemCount(GetDlgItem(hwnd,13504))==50,"Audit dialog must page latest entries");
        SendMessageW(hwnd,WM_COMMAND,13509,0);
        WaitAudit(hwnd);
        Check(ListView_GetItemCount(GetDlgItem(hwnd,13504))==10,"Audit next page failed");
        SetWindowTextW(GetDlgItem(hwnd,13502),L"SYNTHETIC-HIDDEN-SECRET");
        SendMessageW(hwnd,WM_COMMAND,IDOK,0);
        WaitAudit(hwnd);
        Check(ListView_GetItemCount(GetDlgItem(hwnd,13504))==0,"Audit UI must not search hidden body");
        SetWindowTextW(GetDlgItem(hwnd,13502),L"demo-ai");
        SendMessageW(hwnd,WM_COMMAND,IDOK,0);
        WaitAudit(hwnd);
        Check(ListView_GetItemCount(GetDlgItem(hwnd,13504))==50,"Audit text filter must reset page");
    } else if(ui_mode==2) {
        const HWND choices=GetDlgItem(hwnd,13813);
        Check(choices&&ListView_GetItemCount(choices)==1&&ListView_GetCheckState(choices,0),"Model ceiling must produce checked choices");
        SendMessageW(hwnd,WM_COMMAND,13815,0); // none
        Check(!ListView_GetCheckState(choices,0)&&cred::ui::controls::ReadText(GetDlgItem(hwnd,13808)).empty(),"None must synchronize advanced text");
        SendMessageW(hwnd,WM_COMMAND,13814,0); // all
        Check(ListView_GetCheckState(choices,0)&&cred::ui::controls::ReadText(GetDlgItem(hwnd,13808))==L"demo-model","All must restore allowed models");
        SetWindowTextW(GetDlgItem(hwnd,13816),L"outside-ceiling");SendMessageW(hwnd,WM_COMMAND,13817,0);
        Check(ListView_GetItemCount(choices)==1,"Custom append must not exceed model ceiling");
        SetWindowTextW(GetDlgItem(hwnd,13808),L"");
        SendMessageW(hwnd,WM_COMMAND,IDOK,0);
        Check(IsWindow(hwnd),"Clearing a finite model list must keep form open");
        Check(cred::ui::controls::ReadText(GetDlgItem(hwnd,13810)).find(L"子集")!=std::wstring::npos,"Model validation must be readable");
        CheckFormHelp(hwnd,false);
    } else if(ui_mode==3) {
        SetWindowTextW(GetDlgItem(hwnd,13816),L"demo-custom");SendMessageW(hwnd,WM_COMMAND,13817,0);
        Check(cred::ui::controls::ReadText(GetDlgItem(hwnd,13808))==L"demo-custom"&&
            ListView_GetCheckState(GetDlgItem(hwnd,13813),0),"Unrestricted model picker must support custom checked additions");
        size_t credentials=0;for(const auto& file:ui_catalog->files)if(file.contract.identity=="credential")
            for(const auto& row:file.current_rows)if(!row.deleted&&cred::field_raw(row.obj,"state")=="active")++credentials;
        Check(credentials>0&&SendDlgItemMessageW(hwnd,13804,CB_GETCOUNT,0,0)==1&&
              SendDlgItemMessageW(hwnd,13805,CB_GETCOUNT,0,0)==credentials,
              "Human resources must use the contract-selected credential collections");
        SendDlgItemMessageW(hwnd,13806,CB_SETCURSEL,2,0);
        SendMessageW(hwnd,WM_COMMAND,MAKEWPARAM(13806,CBN_SELCHANGE),0);
        const auto preview=cred::ui::controls::ReadText(GetDlgItem(hwnd,13821));
        Check(preview.find(L"尚未签发")!=std::wstring::npos&&preview.find(L"http.request")!=std::wstring::npos&&
            preview.find(L"demo-custom")!=std::wstring::npos,"Proxy draft must explain operation and selected models");
        SetWindowTextW(GetDlgItem(hwnd,13807),L"");
        Check(cred::ui::controls::ReadText(GetDlgItem(hwnd,13821)).find(L"请检查")!=std::wstring::npos,
            "Missing proxy operation must not be described as an unrestricted permission");
        SetWindowTextW(GetDlgItem(hwnd,13807),L"http.request");
        SetWindowTextW(GetDlgItem(hwnd,13808),L"*");
        Check(cred::ui::controls::ReadText(GetDlgItem(hwnd,13821)).find(L"请检查")!=std::wstring::npos,
            "Invalid model text must replace the previous draft summary");
        SetWindowTextW(GetDlgItem(hwnd,13808),L"demo-custom");
        CheckFormHelp(hwnd,true);
        Check(cred::ui::controls::ReadText(GetDlgItem(hwnd,13821))==preview,"Help must preserve human draft preview");
    } else if(ui_mode==4) {
        Check(GetDlgItem(hwnd,13002)&&IsWindowVisible(GetDlgItem(hwnd,13002)),"History must expose a visible Close button");
        Check(SendMessageW(GetDlgItem(hwnd,13002),WM_GETFONT,0,0)!=0,"History must use theme font");
        HWND list=FindWindowExW(hwnd,nullptr,WC_LISTVIEWW,nullptr);
        Check(list&&ListView_GetItemCount(list)>0,"History fixture must have rows");
        ListView_SetItemState(list,0,LVIS_SELECTED,LVIS_SELECTED);
        save_hook=SetWindowsHookExW(WH_CBT,ConfirmSave,nullptr,GetCurrentThreadId());
        Check(save_hook!=nullptr,"Restore cancellation hook failed");
        SendMessageW(hwnd,WM_COMMAND,IDOK,0);
        UnhookWindowsHookEx(save_hook);save_hook=nullptr;
        Check(IsWindow(hwnd),"Canceled restore must preserve history dialog");
    } else {
        Check((GetWindowLongPtrW(GetDlgItem(hwnd,13102),GWL_STYLE)&WS_TABSTOP)!=0,"Raw viewer must support keyboard navigation");
    }
    SendMessageW(hwnd,WM_COMMAND,IDCANCEL,0);
}
}
// 固定秘密哨兵放入自由文本/body，再核对仅已知元数据可显示/搜索；取消模型/表单编辑不得改变调用者原值。
void TestRound23Dialogs(HWND owner,const cred::FolderLoad& catalog) {
    Check(cred::ui::locale::Text(L"ui.english")==L"中文 / English","Default interface must show Chinese and English together");
    cred::GrantEvent projection;
    projection.subject_id="demo-person";projection.resource_type="credential";projection.resource_id="demo-resource";
    projection.actions={"proxy_exec"};projection.constraints.operation_ids={"http.request"};
    projection.reason=projection.note="SYNTHETIC-HIDDEN-SECRET";
    const auto description=cred::ui::DescribePermission(projection);
    Check(description.find(L"SYNTHETIC-HIDDEN-SECRET")==std::wstring::npos&&description.find(L"http.request")!=std::wstring::npos,
        "Permission help must project known metadata without free text reason or note");
    ui_catalog=&catalog;
    ui_root=std::filesystem::current_path()/("round23-ui-"+std::to_string(GetCurrentProcessId()));
    std::filesystem::create_directories(ui_root);
    std::ofstream out(ui_root/"audit.jsonl");
    for(int i=0;i<60;++i)out<<nlohmann::json{{"ts","2026-11-15T00:00:00Z"},{"action","gateway_http"},
        {"subject_id","demo-ai"},{"result","ok"},{"body","SYNTHETIC-HIDDEN-SECRET"}}.dump()<<'\n';out.close();
    ui_mode=1;ui_checked=false;SetTimer(nullptr,0,20,CheckRound23Dialog);
    cred::ui::ShowRequestAuditDialog(owner,ui_root/"audit.jsonl");Check(ui_checked,"Audit dialog not checked");
    ui_mode=2;ui_checked=false;SetTimer(nullptr,0,20,CheckRound23Dialog);std::vector<std::string> models={"demo-model"};
    Check(!cred::ui::EditGrantModels(owner,models,models)&&models==std::vector<std::string>{"demo-model"}&&ui_checked,
        "Canceling model edit must preserve original values");
    ui_mode=3;ui_checked=false;SetTimer(nullptr,0,20,CheckRound23Dialog);cred::GrantEvent event;
    Check(!cred::ui::CreateHumanGrant(owner,catalog,"demo",1,"demo-player",event)&&ui_checked,"Canceling human form must not issue");
    for(const auto& file:catalog.files)if(file.contract.identity=="credential"&&!file.current_rows.empty()) {
        ui_mode=4;ui_checked=false;SetTimer(nullptr,0,20,CheckRound23Dialog);
        cred::ui::ShowHistory(owner,catalog.folder,file,file.current_rows.front().key);Check(ui_checked,"History not checked");
        ui_mode=5;ui_checked=false;SetTimer(nullptr,0,20,CheckRound23Dialog);
        cred::ui::ShowRawText(owner,catalog.folder/file.contract.file,file.contract.file);Check(ui_checked,"Raw not checked");
        break;
    }
    std::filesystem::remove_all(ui_root);
}
// 核心侧用合成事件/配置验证失败与脱敏；本文件不把 UI 可见性当作授权判定的证明。
void TestRound23Core(){
    const auto root=std::filesystem::current_path()/("round23-core-"+std::to_string(GetCurrentProcessId()));
    std::filesystem::create_directories(root);
    const auto path=root/"gateway.jsonl";
    nlohmann::json value={{"folder",(root/"demo").u8string()},{"cred",(root/"demo-cred.exe").u8string()},{"listen","127.0.0.1:4010"},
        {"unknown_preserved",{{"secret","SYNTHETIC-SECRET"}}},{"routes",{{{"prefix","/cred/demo"},{"service_id","demo-svc"},
        {"credential_id","demo-cred"},{"placeholder","SYNTHETIC-SECRET"},{"enforce_auth",false}}}}};
    std::string code;std::filesystem::path backup;cred::GatewayConfig empty;
    Check(cred::save_gateway_config(path,empty,value,backup,code),"New gateway config save failed");
    const auto original=cred::load_gateway_config(path);
    Check(original.ok&&original.value["unknown_preserved"]==value["unknown_preserved"]&&original.value["routes"]==value["routes"]&&original.value["v"]==3&&original.value["rev"]==1,"Gateway JSONL must preserve business fields and add revision metadata");
    value=original.value;
    value["listen"]="127.0.0.1:4011";
    Check(cred::save_gateway_config(path,original,value,backup,code)&&std::filesystem::exists(backup),"Existing config must be backed up");
    Check(cred::load_gateway_config(backup).value==original.value,"Backup must retain original content");
    Check(!cred::save_gateway_config(path,original,value,backup,code)&&code=="config_conflict","Stale config must not overwrite newer writes");
    auto invalid=value;invalid["listen"]="0.0.0.0:4010";
    Check(!cred::validate_gateway_config(invalid,code),"Non-loopback must be rejected");
    invalid=value;invalid["routes"].push_back(invalid["routes"][0]);Check(!cred::validate_gateway_config(invalid,code),"Duplicate prefixes must fail");
    invalid=value;invalid["routes"][0]["enforce_auth"]=true;Check(!cred::validate_gateway_config(invalid,code),"Authenticated route must require subject/run/node/binding");
    auto current=cred::load_gateway_config(path);
    HANDLE busy=CreateFileW(path.c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
    Check(busy!=INVALID_HANDLE_VALUE,"Cannot establish replacement failure fixture");
    value["listen"]="127.0.0.1:4012";
    Check(!cred::save_gateway_config(path,current,value,backup,code),"Blocked replace must fail");
    CloseHandle(busy);Check(cred::load_gateway_config(path).snapshot==current.snapshot,"Failed replace must leave original unchanged");
    const auto audit=root/"audit.jsonl";
    std::ofstream out(audit);
    for(int i=0;i<125;++i)out<<nlohmann::json{{"ts","2026-11-15T00:00:00Z"},{"action","gateway_http"},{"subject_id","demo-ai"},
        {"credential_id","demo-"+std::to_string(i)},{"result",i%2?"ok":"denied"},{"status",i%2?200:403},
        {"body","SYNTHETIC-SECRET"},{"note","SYNTHETIC-SECRET"},{"path","/secret?key=SYNTHETIC-SECRET"}}.dump()<<'\n';
    out<<"{invalid}\n";out.close();
    auto page=cred::read_request_audit(audit);
    Check(page.ok&&page.rows.size()==50&&page.more&&page.malformed==1&&page.rows.front().resource=="demo-124","Audit latest-first bounded pagination failed");
    auto next=cred::read_request_audit(audit,"","",1);Check(next.rows.size()==50&&next.rows.front().resource=="demo-74","Second audit page incorrect");
    auto filtered=cred::read_request_audit(audit,"demo-ai","denied");Check(filtered.ok&&filtered.rows.size()==50&&filtered.rows[0].status==403,"Audit filters failed");
    Check(cred::read_request_audit(audit,"SYNTHETIC-SECRET").rows.empty(),"Hidden fields must not be searchable");
    Check(!cred::read_request_audit(root/"missing.jsonl").ok,"Missing audit must remain unknown");
    Check(cred::grant_models_subset({"a"},{"a","b"})&&!cred::grant_models_subset({},{"a"})&&
        !cred::grant_models_subset({"c"},{"a"})&&cred::grant_models_subset({"a"},{}),"Model ceiling semantics failed");
    cred::FolderLoad catalog;catalog.ok=true;
    for(const auto& pair:std::vector<std::pair<std::string,std::string>>{{"identities.jsonl","person"},{"devices.jsonl","dev"},{"credentials.jsonl","token"}}) {
        cred::FolderFile file;file.contract.file=pair.first;
        file.contract.identity=pair.first=="identities.jsonl"?"identity":pair.first=="devices.jsonl"?"device":"credential";
        cred::FolderRow row;row.rev=1;
        row.obj={{"id",pair.second},{"kind",pair.second},{"state","active"}};file.current_rows.push_back(row);catalog.files.push_back(file);
    }
    cred::FolderFile placements;placements.contract.file="placements.jsonl";placements.contract.identity="placement";
    cred::FolderRow placement;placement.obj={{"id","placement"},{"credential_id","token"},{"device_id","dev"},{"state","present"}};
    placements.current_rows.push_back(placement);catalog.files.push_back(placements);
    cred::GrantEvent human;human.id="human";human.event_id="human-event";human.op="issue";human.state="active";
    human.authority_id="demo";human.authority_epoch=1;human.subject_type="human";human.subject_id="person";
    human.execution_node_id="dev";human.resource_type="credential";human.resource_id="token";
    human.actions={"use_credential"};human.constraints.operation_ids={"http.request"};human.constraints.resource_revision="1";
    human.constraints.models={"a","b"};human.issued_by_type="human";human.issued_by_id="person";
    human.issued_at=human.not_before="2026-11-15T00:00:00Z";human.expires_at="2099-11-15T00:00:00Z";human.reason="synthetic";
    Check(cred::validate_human_grant(catalog,human,code),"Valid catalog human grant rejected");
    auto unplaced=catalog;unplaced.files.back().current_rows.clear();
    Check(!cred::validate_human_grant(unplaced,human,code)&&code=="placement_denied","Missing placement must deny human issuance");
    auto denied=human;denied.subject_type="ai";Check(!cred::validate_human_grant(catalog,denied,code),"Human workflow must reject AI");
    denied=human;denied.actions={"read_secret"};Check(!cred::validate_human_grant(catalog,denied,code),"Human GUI must not expose secret extraction");
    denied=human;denied.constraints.resource_revision="2";Check(!cred::validate_human_grant(catalog,denied,code),"Changed resource must reject issuance");
    auto changed=catalog;changed.files[0].current_rows[0].obj["state"]="archived";
    Check(!cred::validate_human_grant(changed,human,code),"Archived identity must reject issuance");
    const auto grants=root/"grants.jsonl";
    cred::GrantWriteOptions opts;opts.grants=grants;opts.dry_run=false;opts.expect_empty=true;
    Check(cred::issue_grant(opts,cred::grant_event_json(human)).applied,"Human grant writer failed");
    opts.expect_empty=false;opts.expected_event_id=human.event_id;
    cred::GrantRevokeSpec spec;spec.event_id="narrow-revoke";spec.revoked_by_id="person";spec.reason="synthetic narrowing";
    auto Narrow=[&](std::vector<std::string> models){return cred::narrow_grant_models(opts,human.id,models,"narrowed","narrow-issue",spec);};
    Check(!Narrow({}).ok&&!Narrow({"c"}).ok,"Clear/expanded model restriction must fail");
    opts.dry_run=true;Check(Narrow({"a"}).ok&&cred::load_grants(grants).event_count==1,"Dry restriction must not revoke original");
    opts.dry_run=false;
    HANDLE locked=CreateFileW(grants.c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
    Check(locked!=INVALID_HANDLE_VALUE,"Cannot set grant replace failure fixture");
    Check(!Narrow({"a"}).ok,"Blocked atomic grant replacement should fail");CloseHandle(locked);
    Check(!cred::load_grants(grants).grants.front().has_revoke,"Failed narrow must preserve old active grant");
    Check(Narrow({"a"}).applied,"Atomic model narrowing failed");
    auto store=cred::load_grants(grants);
    Check(store.ok&&store.event_count==3&&store.grants.size()==2&&store.grants[0].has_revoke&&
        store.grants[1].issue.constraints.models==std::vector<std::string>{"a"}&&store.grants[1].issue.expires_at==human.expires_at,
        "Narrow must revoke broad grant and preserve replacement lifetime");
    cred::GrantRequest request;request.authority_id=human.authority_id;request.authority_epoch=human.authority_epoch;
    request.subject_type="human";request.subject_id=human.subject_id;request.execution_node_id=human.execution_node_id;
    request.resource_type="credential";request.resource_id=human.resource_id;request.action="use_credential";
    request.operation_id="http.request";request.resource_revision="1";request.model="a";request.now=cred::now_iso8601_utc();
    Check(cred::evaluate_grants(store,request,{}).allow,"Narrowed model must remain usable");
    request.model="b";Check(!cred::evaluate_grants(store,request,{}).allow,"Revoked broad grant must not allow excluded models");
    request.model="a";request.now=human.expires_at;
    Check(!cred::evaluate_grants(store,request,{}).allow,"Expiry boundary must be exclusive");
    Check(Narrow({"a"}).code=="cas_conflict","Stale model update must reject");
    opts.expected_event_id=store.tail_event_id;Check(Narrow({"a"}).code=="grant_inactive","Revoked grant must not be narrowed");
    human.id="expired";human.event_id="expired-event";human.expires_at="2026-11-15T00:00:01Z";
    Check(cred::issue_grant(opts,cred::grant_event_json(human)).applied,"Expired fixture issue failed");
    opts.expected_event_id=human.event_id;
    Check(Narrow({"a"}).code=="grant_inactive","Expired grant must not be narrowed");
    std::filesystem::remove_all(root);
}
