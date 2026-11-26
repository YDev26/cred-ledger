// R31 授权界面回归：统一签发导航、路由动作/模型/范围、人类签发、撤销和历史/到期分组。
// 使用临时凭证副本与合成 grant 链，确认框由当前线程 hook 回答；对时钟敏感的到期测试读取真实系统时间而非虚拟钟。
#include "UiTestFind.h"
#include "pipeline/L3_2-Permissions/L4_2_3-PermissionDialog.h"
#include "pipeline/L3_2-Permissions/L4_2_3-RouteRequirementDialog.h"
#include "pipeline/L3_2-Permissions/L4_2_3-PermissionForms.h"
#include "pipeline/L3_2-Permissions/L4_2_3-IssuanceNavigation.h"
#include "ui_dpi_tests.h"
#include "pipeline/L2-Common/L2_3-UiControls.h"
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L3_2-Permissions/L4_2_1-AiBindings.h"
#include "pipeline/L3_2-Permissions/L4_2_2-GrantWrite.h"
#include "pipeline/L2-Common/L2_1-FolderRepository.h"
#include "pipeline/L2-Common/L2_2-Platform.h"
#include "pipeline/L2-Common/L2_3-WorkspaceSession.h"
#include "pipeline/L2-Common/L2_3-WorkspaceContract.h"
#include <commctrl.h>
#include <ctime>
#include <fstream>
#include <iostream>
namespace {
void Check(bool value,const char* message){if(!value){std::cerr<<message<<'\n';std::exit(1);}}
cred::GrantEvent candidate;
std::filesystem::path root, grants_root;
bool good_scope=false,checked=false;
bool wrong_node=false;
bool groups_checked=false;
bool expiry_checked=false;
std::time_t expires_at=0;
cred::ui::IssuanceSubject next_subject=cred::ui::IssuanceSubject::None;
bool accept_human=false,concurrent_human=false;
void CALLBACK CancelHuman(HWND,UINT,UINT_PTR timer,DWORD) {
    const auto dialog=FindUiWindow(L"CredLedgerPermissionForm",nullptr);if(!dialog)return;KillTimer(nullptr,timer);
    TestWindowDpi(dialog);
    Check(GetDlgItem(dialog,13801)!=nullptr,"Human navigation must open the Human form");
    if(!accept_human){SendMessageW(dialog,WM_COMMAND,IDCANCEL,0);return;}
    SendDlgItemMessageW(dialog,13804,CB_SETCURSEL,0,0); // 当前表单仅支持凭证资源。
    SendMessageW(dialog,WM_COMMAND,MAKEWPARAM(13804,CBN_SELCHANGE),0);
    const int resources=static_cast<int>(SendDlgItemMessageW(dialog,13805,CB_GETCOUNT,0,0));
    int resource=-1;
    for(int i=0;i<resources;++i){wchar_t label[4096]{};SendDlgItemMessageW(dialog,13805,CB_GETLBTEXT,i,reinterpret_cast<LPARAM>(label));if(std::wstring(label).find(cred::utf8_to_wide(candidate.resource_id))!=std::wstring::npos)resource=i;}
    Check(resource>=0,"Human fixture requires a credential placed on the candidate device");
    SendDlgItemMessageW(dialog,13805,CB_SETCURSEL,resource,0);
    SendMessageW(dialog,WM_COMMAND,MAKEWPARAM(13805,CBN_SELCHANGE),0);
    SetWindowTextW(GetDlgItem(dialog,13803),concurrent_human?L"round31-human-concurrent":L"round31-human");
    const int nodes=static_cast<int>(SendDlgItemMessageW(dialog,13802,CB_GETCOUNT,0,0));
    int node=-1;
    for(int i=0;i<nodes;++i){wchar_t label[4096]{};SendDlgItemMessageW(dialog,13802,CB_GETLBTEXT,i,reinterpret_cast<LPARAM>(label));if(std::wstring(label).find(cred::utf8_to_wide(candidate.execution_node_id))!=std::wstring::npos)node=i;}
    Check(node>=0,"Human fixture requires the candidate device partition");
    SendDlgItemMessageW(dialog,13802,CB_SETCURSEL,node,0);
    SendMessageW(dialog,WM_COMMAND,MAKEWPARAM(13802,CBN_SELCHANGE),0);
    TestWindowDpi(dialog);
    SendMessageW(dialog,WM_COMMAND,IDOK,0);
    if(concurrent_human){
        Check(IsWindow(dialog)&&cred::ui::controls::ReadText(GetDlgItem(dialog,13810)).find(L"grant_save_failed")!=std::wstring::npos,"Human CAS failure must keep the internal form and input");
        SendMessageW(dialog,WM_COMMAND,IDCANCEL,0);
    }else {
        if(IsWindow(dialog))std::cerr<<"Round31 Human state: "<<cred::wide_to_utf8(cred::ui::controls::ReadText(GetDlgItem(dialog,13810)))<<'\n';
        Check(!IsWindow(dialog),"Valid Human metadata draft must pass its existing validator");
    }
}
void CALLBACK Navigation(HWND,UINT,UINT_PTR timer,DWORD) {
    const auto dialog=FindUiWindow(L"CredLedgerIssuanceNavigation",nullptr);if(!dialog)return;KillTimer(nullptr,timer);
    Check(SendDlgItemMessageW(dialog,15202,CB_GETCURSEL,0,0)==CB_ERR&&!IsWindowEnabled(GetDlgItem(dialog,IDOK)),"New navigation must not default a subject type");
    SendMessageW(dialog,WM_COMMAND,IDOK,0);Check(IsWindow(dialog),"Unselected navigation must not continue");
    TestWindowDpi(dialog);
    if(next_subject==cred::ui::IssuanceSubject::None){SendMessageW(dialog,WM_COMMAND,IDCANCEL,0);return;}
    const int choice=next_subject==cred::ui::IssuanceSubject::Ai?0:1;
    SendDlgItemMessageW(dialog,15202,CB_SETCURSEL,1-choice,0);
    SendMessageW(dialog,WM_COMMAND,MAKEWPARAM(15202,CBN_SELCHANGE),0);
    SendDlgItemMessageW(dialog,15202,CB_SETCURSEL,choice,0);
    SendMessageW(dialog,WM_COMMAND,MAKEWPARAM(15202,CBN_SELCHANGE),0);
    Check(IsWindowEnabled(GetDlgItem(dialog,IDOK)),"Explicit subject choice must enable Continue");
    if(choice==1)SetTimer(nullptr,0,20,CancelHuman);
    SendMessageW(dialog,WM_COMMAND,IDOK,0);
}
// 等待合成授权的短到期时间再观察分组/动作状态，定时器驱动界面刷新；此证据不保证任意机器负载下计时性能。
void CALLBACK Expiry(HWND,UINT,UINT_PTR timer,DWORD) {
    const auto dialog=FindUiWindow(L"CredLedgerPermissionDialog",nullptr);if(!dialog)return;KillTimer(nullptr,timer);
    const HWND list=GetDlgItem(dialog,13001);int row=-1;
    for(int i=0;i<ListView_GetItemCount(list);++i) {
        wchar_t id[256]{};ListView_GetItemText(list,i,7,id,256);if(std::wstring(id)==L"round31-expiring")row=i;
    }
    Check(row>=0,"Expiring fixture must initially be active");
    ListView_SetItemState(list,-1,0,LVIS_SELECTED);
    ListView_SetItemState(list,row,LVIS_SELECTED|LVIS_FOCUSED,LVIS_SELECTED|LVIS_FOCUSED);
    Check(cred::ui::controls::ReadText(GetDlgItem(dialog,13003)).find(L"round31-expiring")!=std::wstring::npos,"Expiry test must select its grant");
    const auto deadline=GetTickCount64()+5000;
    while(std::time(nullptr)<expires_at&&GetTickCount64()<deadline)Sleep(10);
    Check(std::time(nullptr)>=expires_at,"Synthetic expiry deadline was not reached");
    SendMessageW(dialog,WM_TIMER,1,0);
    Check(ListView_GetItemCount(list)==1,"Expired grant must leave the active group");
    const auto selected=ListView_GetNextItem(list,-1,LVNI_SELECTED);wchar_t id[256]{};
    Check(selected>=0,"Remaining active grant must be selected");ListView_GetItemText(list,selected,7,id,256);
    Check(cred::ui::controls::ReadText(GetDlgItem(dialog,13003)).find(id)!=std::wstring::npos,"Expiry fallback summary must describe the newly selected ID");
    Check(cred::load_grants(grants_root).event_count==6,"Expiry must not append a grant event");
    expiry_checked=true;SendMessageW(dialog,WM_COMMAND,IDCANCEL,0);
}
void CALLBACK Groups(HWND,UINT,UINT_PTR timer,DWORD) {
    const auto dialog=FindUiWindow(L"CredLedgerPermissionDialog",nullptr);if(!dialog)return;KillTimer(nullptr,timer);
    const HWND list=GetDlgItem(dialog,13001);
    Check(SendDlgItemMessageW(dialog,13025,CB_GETCURSEL,0,0)==0&&ListView_GetItemCount(list)==1,"Default filter must show only active grants");
    const auto summary=cred::ui::controls::ReadText(GetDlgItem(dialog,13002));
    Check(summary.find(cred::ui::locale::Text(L"ui.active_b185de06")+L"1")!=std::wstring::npos&&summary.find(cred::ui::locale::Text(L"ui.history_b120cae9")+L"2")!=std::wstring::npos&&summary.find(cred::ui::locale::Text(L"ui.pending")+L"1")!=std::wstring::npos,"Grant counts must include all groups");
    for(const auto [filter,count]:{std::pair<int,int>{1,2},{2,1},{3,4},{0,1}}) {
        SendDlgItemMessageW(dialog,13025,CB_SETCURSEL,filter,0);SendMessageW(dialog,WM_COMMAND,MAKEWPARAM(13025,CBN_SELCHANGE),0);
        Check(ListView_GetItemCount(list)==count,"Grant filter count mismatch");
        if(filter==1) {
            for(int i=0;i<count;++i){wchar_t id[256]{};ListView_GetItemText(list,i,7,id,256);Check(std::wstring(id)==L"round31-expired"||std::wstring(id)==L"round31-revoked","History must preserve grant IDs");}
        }
    }
    SendMessageW(dialog,WM_TIMER,1,0);
    Check(ListView_GetItemCount(list)==1,"Expiry timer must preserve active filter without disk refresh");
    Check(cred::load_grants(grants_root).event_count==5,"Filtering and timer must not write grant events");
    groups_checked=true;SendMessageW(dialog,WM_COMMAND,IDCANCEL,0);
}
void CALLBACK Models(HWND,UINT,UINT_PTR timer,DWORD) {
    const auto dialog=FindUiWindow(L"CredLedgerPermissionForm",nullptr);if(!dialog)return;KillTimer(nullptr,timer);
    TestWindowDpi(dialog);
    const HWND choices=GetDlgItem(dialog,13813);
    Check(ListView_GetItemCount(choices)==0,"Unrestricted models must not invent checked model IDs");
    NMLVEMPTYMARKUP markup{};markup.hdr.hwndFrom=choices;markup.hdr.idFrom=13813;markup.hdr.code=LVN_GETEMPTYMARKUP;
    Check(SendMessageW(dialog,WM_NOTIFY,13813,reinterpret_cast<LPARAM>(&markup))&&
        std::wstring(markup.szMarkup).find(L"允许所有模型")!=std::wstring::npos,"Unrestricted model list must explain its empty state");
    SetWindowTextW(GetDlgItem(dialog,13816),L"synthetic-model");SendMessageW(dialog,WM_COMMAND,13817,0);
    Check(ListView_GetItemCount(choices)==1&&ListView_GetCheckState(choices,0),"Unrestricted list must support explicit narrowing");
    SendMessageW(dialog,WM_COMMAND,13815,0);
    Check(cred::ui::controls::ReadText(GetDlgItem(dialog,13818)).find(L"允许所有模型")!=std::wstring::npos,"Clearing unrestricted choices must explain all-model semantics");
    SendMessageW(dialog,WM_COMMAND,IDCANCEL,0);
}
void CALLBACK FillRoute(HWND,UINT,UINT_PTR timer,DWORD) {
    const auto dialog=FindUiWindow(L"CredLedgerRouteRequirementDialog",nullptr);if(!dialog)return;KillTimer(nullptr,timer);
    TestWindowDpi(dialog);
    const std::string values[]={"/cred/codex",candidate.subject_id,candidate.run_id,wrong_node?"round31-other-node":candidate.execution_node_id,candidate.resource_id,""};
    for(int i=0;i<6;++i)SetWindowTextW(GetDlgItem(dialog,15101+i),cred::utf8_to_wide(values[i]).c_str());
    SendMessageW(dialog,WM_COMMAND,IDOK,0);
}
void CALLBACK Scope(HWND,UINT,UINT_PTR timer,DWORD) {
    const auto dialog=FindUiWindow(L"CredLedgerGrantScopeDialog",nullptr);if(!dialog)return;KillTimer(nullptr,timer);
    TestWindowDpi(dialog);
    const HWND actions=GetDlgItem(dialog,15001);
    for(int i=0;i<ListView_GetItemCount(actions);++i) {
        wchar_t text[128]{};ListView_GetItemText(actions,i,0,text,128);
        ListView_SetCheckState(actions,i,wcscmp(text,good_scope?L"proxy_exec":L"use_credential")==0);
    }
    SendMessageW(dialog,WM_COMMAND,15005,0);
    if(!good_scope) {
        Check(IsWindow(dialog)&&cred::ui::controls::ReadText(GetDlgItem(dialog,15004)).find(L"proxy_exec")!=std::wstring::npos,
            "Scope editor must reject a missing required route action");
        SendMessageW(dialog,WM_COMMAND,IDCANCEL,0);
    }
}
HHOOK hook=nullptr;
LRESULT CALLBACK Confirm(int code,WPARAM wp,LPARAM lp) {
    if(code==HCBT_ACTIVATE){wchar_t title[128]{};GetWindowTextW(reinterpret_cast<HWND>(wp),title,128);
        const bool human=std::wstring(title)==cred::ui::locale::Get(L"ui.confirm_human_permission");
        if(human&&concurrent_human) {
            auto event=candidate;event.id="round31-concurrent";event.event_id="round31-concurrent-event";
            cred::GrantWriteOptions options;options.grants=grants_root;options.dry_run=false;
            options.expected_event_id=cred::load_grants(cred::grant_partition(grants_root,event.execution_node_id)).tail_event_id;options.expect_empty=options.expected_event_id.empty();
            Check(cred::issue_grant(options,cred::grant_event_json(event)).applied,"Synthetic concurrent writer failed");
        }
        if(human||std::wstring(title).find(L"确认签发")!=std::wstring::npos)PostMessageW(reinterpret_cast<HWND>(wp),WM_COMMAND,IDOK,0);}
    return CallNextHookEx(hook,code,wp,lp);
}
// 在已显示权限窗口中选择候选并驱动范围/确认；checked 标志保证子场景真正执行，不能仅凭窗口返回值判通过。
void CALLBACK Permissions(HWND,UINT,UINT_PTR timer,DWORD) {
    const auto dialog=FindUiWindow(L"CredLedgerPermissionDialog",nullptr);if(!dialog)return;KillTimer(nullptr,timer);
    const int count=static_cast<int>(SendDlgItemMessageW(dialog,13005,CB_GETCOUNT,0,0));int choice=-1;
    for(int i=0;i<count;++i){wchar_t text[4096]{};SendDlgItemMessageW(dialog,13005,CB_GETLBTEXT,i,reinterpret_cast<LPARAM>(text));
        const auto label=std::wstring(text);
        if(label.find(L"ai_id="+cred::utf8_to_wide(candidate.subject_id)+L" ·")!=std::wstring::npos&&
            label.find(L"resource="+cred::utf8_to_wide(candidate.resource_id)+L" ·")!=std::wstring::npos)choice=i;
    }
    Check(choice>=0,"Synthetic HTTP candidate missing");
    TestWindowDpi(dialog);
    next_subject=cred::ui::IssuanceSubject::Human;SetTimer(nullptr,0,20,Navigation);SendMessageW(dialog,WM_COMMAND,13026,0);
    Check(cred::load_grants(grants_root).event_count==0,"Cancelling Human navigation must not write");
    next_subject=cred::ui::IssuanceSubject::Ai;SetTimer(nullptr,0,20,Navigation);SendMessageW(dialog,WM_COMMAND,13026,0);
    Check(SendDlgItemMessageW(dialog,13005,CB_GETCURSEL,0,0)==CB_ERR&&!IsWindowEnabled(GetDlgItem(dialog,13011)),"AI navigation must require a fresh candidate and clear previous drafts");
    Check(IsWindowEnabled(GetDlgItem(dialog,13019)),"Human direct entry must remain available");
    SendDlgItemMessageW(dialog,13005,CB_SETCURSEL,choice,0);SendMessageW(dialog,WM_COMMAND,MAKEWPARAM(13005,CBN_SELCHANGE),0);
    Check(cred::ui::controls::ReadText(GetDlgItem(dialog,13003)).find(L"未验证 route")!=std::wstring::npos,"No requirement must show route unverified");
    SetTimer(nullptr,0,20,FillRoute);SendMessageW(dialog,WM_COMMAND,13024,0);
    const auto route_note=cred::ui::controls::ReadText(GetDlgItem(dialog,13003));
    if(route_note.find(cred::ui::locale::Text(L"ui.scope_fits"))==std::wstring::npos)std::cerr<<"Round31 route state: "<<cred::wide_to_utf8(route_note)<<'\n';
    Check(route_note.find((cred::ui::locale::Text(L"ui.scope_fits")+L"/cred/codex"))!=std::wstring::npos,"Explicit valid requirement must show scope ready");
    good_scope=false;SetTimer(nullptr,0,20,Scope);SendMessageW(dialog,WM_COMMAND,13023,0);
    Check(cred::load_grants(grants_root).grants.empty(),"Rejected scope must not issue");
    good_scope=true;SetTimer(nullptr,0,20,Scope);SendMessageW(dialog,WM_COMMAND,13023,0);
    TestWindowDpi(dialog);
    Check(cred::ui::controls::ReadText(GetDlgItem(dialog,13003)).find((cred::ui::locale::Text(L"ui.scope_fits")+L"/cred/codex"))!=std::wstring::npos,"DPI refresh must preserve candidate/scope/route draft");
    wrong_node=true;SetTimer(nullptr,0,20,FillRoute);SendMessageW(dialog,WM_COMMAND,13024,0);
    SendMessageW(dialog,WM_COMMAND,13011,0);
    const auto denied=cred::ui::controls::ReadText(GetDlgItem(dialog,13003));
    Check(denied.find(L"execution_node_id")!=std::wstring::npos&&denied.find(L"未签发")!=std::wstring::npos,
        "Issue must explain a route node mismatch before confirmation");
    Check(cred::load_grants(grants_root).event_count==0,"Route mismatch at Issue must not append an event");
    wrong_node=false;SetTimer(nullptr,0,20,FillRoute);SendMessageW(dialog,WM_COMMAND,13024,0);
    hook=SetWindowsHookExW(WH_CBT,Confirm,nullptr,GetCurrentThreadId());Check(hook!=nullptr,"Route confirmation hook failed");
    SendMessageW(dialog,WM_COMMAND,13011,0);UnhookWindowsHookEx(hook);hook=nullptr;
    Check(cred::load_grants(grants_root).grants.size()==1,"Valid route scope must issue via existing writer");
    const auto issued=cred::load_grants(grants_root).grants.front().issue;
    Check(issued.subject_type=="ai"&&issued.issued_by_type=="human","Unified navigation must keep AI subject separate from human issuer");
    Check(cred::ui::controls::ReadText(GetDlgItem(dialog,13003)).find((cred::ui::locale::Text(L"ui.scope_fits")+L"/cred/codex"))!=std::wstring::npos,"Success must include the same scope-readiness result");
    checked=true;SendMessageW(dialog,WM_COMMAND,IDCANCEL,0);
}
void CALLBACK HumanIssuance(HWND,UINT,UINT_PTR timer,DWORD) {
    const auto dialog=FindUiWindow(L"CredLedgerPermissionDialog",nullptr);if(!dialog)return;KillTimer(nullptr,timer);
    SetWindowTextW(GetDlgItem(dialog,13009),L"demo-player"); // active fictional Human issuer
    next_subject=cred::ui::IssuanceSubject::Human;accept_human=true;
    const auto before=cred::load_grants(grants_root).event_count;
    hook=SetWindowsHookExW(WH_CBT,Confirm,nullptr,GetCurrentThreadId());Check(hook!=nullptr,"Human confirmation hook failed");
    concurrent_human=false;SetTimer(nullptr,0,20,Navigation);SendMessageW(dialog,WM_COMMAND,13026,0);
    auto store=cred::load_grants(grants_root);
    const auto issued=std::find_if(store.grants.begin(),store.grants.end(),[&](const auto& grant){return grant.issue.subject_type=="human"&&grant.issue.run_id=="round31-human";});
    Check(store.event_count==before+1&&issued!=store.grants.end()&&issued->issue.subject_type=="human"&&issued->issue.issued_by_type=="human", "Unified Human navigation must issue through the existing writer");
    const auto id=issued->issue.id;
    const auto result=cred::ui::controls::ReadText(GetDlgItem(dialog,13003));
    Check(result.find(cred::utf8_to_wide(id))!=std::wstring::npos&&result.find(L"不适用于 Human")!=std::wstring::npos,"Human result must select its exact ID and mark AI route not applicable");
    concurrent_human=true;SetTimer(nullptr,0,20,Navigation);SendMessageW(dialog,WM_COMMAND,13026,0);
    store=cred::load_grants(grants_root);
    Check(store.event_count==before+2&&cred::load_grants(cred::grant_partition(grants_root,candidate.execution_node_id)).tail_event_id=="round31-concurrent-event","Concurrent tail update must block the Human write without retry");
    Check(cred::ui::controls::ReadText(GetDlgItem(dialog,13003)).find(L"保存失败")!=std::wstring::npos,"Human CAS conflict must be visible");
    UnhookWindowsHookEx(hook);hook=nullptr;accept_human=concurrent_human=false;
    SendMessageW(dialog,WM_COMMAND,IDCANCEL,0);
}
}
// 复制 fixture 后才变更 ai-binding/授予事件；所有追加使用实际 writer/CAS，历史状态分组应只读不追加新 grant。
void TestRound31Ui(HWND owner,const cred::FolderLoad& fixture) {
    std::cerr<<"Round31 begin: navigation\n";
    next_subject=cred::ui::IssuanceSubject::None;SetTimer(nullptr,0,20,Navigation);
    Check(cred::ui::ChooseIssuanceSubject(owner)==cred::ui::IssuanceSubject::None,"Cancel navigation must not select a subject");
    std::cerr<<"Round31 begin: models\n";
    std::vector<std::string> unrestricted;
    SetTimer(nullptr,0,20,Models);
    Check(!cred::ui::EditGrantModels(owner,{},unrestricted)&&unrestricted.empty(),"Cancelled model form must preserve unrestricted scope");
    std::cerr<<"Round31 begin: fixture\n";
    root=std::filesystem::temp_directory_path()/("cred-round31-ui-"+std::to_string(GetCurrentProcessId()));
    std::filesystem::create_directories(root);
    std::filesystem::copy(fixture.folder,root,std::filesystem::copy_options::recursive|std::filesystem::copy_options::overwrite_existing);
    // 权限事件使用独立分区目录；不能在凭证夹创建未登记的旧版 grants.jsonl。
    const auto session=reinterpret_cast<cred::ui::WorkspaceSession*>(GetPropW(GetAncestor(owner,GA_ROOTOWNER),L"CredWorkspaceSession"));
    Check(session!=nullptr,"Round31 requires an isolated workspace session");
    const auto previous_permissions=session->options.permissions_directory;
    const auto previous_selected=session->folders[4];
    grants_root=root.parent_path()/(root.filename().wstring()+L"-permissions");
    std::filesystem::create_directories(grants_root);
    for(const auto* file:{L"definition.jsonl",L"folder-contract.jsonl"})
        std::filesystem::copy_file(cred::ui::WorkspaceTemplateFolder("permissions_management")/file,grants_root/file,std::filesystem::copy_options::overwrite_existing);
    session->options.permissions_directory=grants_root;session->folders[4]=grants_root;
    auto load=cred::CredFolderRepository(root).Load();Check(static_cast<bool>(load),"Round31 fixture failed");
    for(const auto& file:load->files)if(file.contract.identity=="ai-binding")for(const auto& row:file.current_rows) {
        auto obj=row.obj;obj["operation_ids"]={"http.request"};std::string error;Check(cred::append_update(root,file.contract,row,obj,error),"Synthetic binding update failed");
    }
    cred::AiPlanOptions options;options.folder=root;options.authority_id="taishi";options.authority_epoch=1;options.issued_by_id="idn-player";
    const auto plan=cred::plan_ai_grants(options);bool found=false;
    for(const auto& obj:plan.planned_grants){cred::GrantEvent event;std::string error;if(!cred::parse_grant_event(obj,event,error))continue;
        if(std::find(event.actions.begin(),event.actions.end(),"proxy_exec")!=event.actions.end()&&std::find(event.actions.begin(),event.actions.end(),"use_credential")!=event.actions.end()){candidate=event;found=true;break;}}
    Check(found,"Need a synthetic route with use and proxy ceiling");
    std::cerr<<"Round31 begin: route permissions\n";
    SetTimer(nullptr,0,20,Permissions);Check(cred::ui::ShowPermissionDialog(owner,root),"Route UI must report issuance");Check(checked,"Route UI test did not run");
    auto missing=candidate;missing.actions={"use_credential"};
    cred::RouteRequirement r{"/cred/codex",candidate.subject_id,candidate.run_id,candidate.execution_node_id,candidate.resource_id,{}};
    Check(cred::ui::DescribeRoute(missing,r).find(L"proxy_exec")!=std::wstring::npos,"Missing-state result must identify the required action");
    auto store=cred::load_grants(grants_root);
    const auto append=[&](cred::GrantEvent event) {
        cred::GrantWriteOptions write;write.grants=grants_root;write.dry_run=false;write.expected_event_id=cred::load_grants(cred::grant_partition(grants_root,candidate.execution_node_id)).tail_event_id;write.expect_empty=write.expected_event_id.empty();
        Check(cred::issue_grant(write,cred::grant_event_json(event)).applied,"History fixture issue failed");store=cred::load_grants(write.grants);
    };
    auto old=store.grants.front().issue;old.id="round31-expired";old.event_id="round31-expired-event";
    old.issued_at=old.not_before="2020-01-01T00:00:00Z";old.expires_at="2020-01-02T00:00:00Z";append(old);
    auto future=store.grants.front().issue;future.id="round31-pending";future.event_id="round31-pending-event";
    future.issued_at=future.not_before="2030-01-01T00:00:00Z";future.expires_at="2030-01-02T00:00:00Z";append(future);
    auto revoked=candidate;revoked.id="round31-revoked";revoked.event_id="round31-revoked-event";
    revoked.issued_at=revoked.not_before="2020-01-01T00:00:00Z";revoked.expires_at="2030-01-02T00:00:00Z";append(revoked);
    cred::GrantWriteOptions write;write.grants=grants_root;write.dry_run=false;write.expected_event_id=cred::load_grants(cred::grant_partition(grants_root,candidate.execution_node_id)).tail_event_id;write.expect_empty=write.expected_event_id.empty();
    cred::GrantRevokeSpec revoke;revoke.event_id="round31-revoke";revoke.revoked_by_id="idn-player";revoke.reason="synthetic";
    Check(cred::revoke_grant(write,revoked.id,revoke).applied,"History fixture revoke failed");
    std::cerr<<"Round31 begin: groups\n";
    SetTimer(nullptr,0,20,Groups);Check(!cred::ui::ShowPermissionDialog(owner,root)&&groups_checked,"History filtering must not change grants");
    store=cred::load_grants(grants_root);
    auto expiring=old;expiring.id="round31-expiring";expiring.event_id="round31-expiring-event";
    // 短期到期场景依赖当前 UTC 秒数；其余固定过去/未来事件只用于状态分类，不宣称适用于任意日期永不过期。
    expires_at=std::time(nullptr)+3;std::tm utc{};gmtime_s(&utc,&expires_at);char timestamp[32]{};
    std::strftime(timestamp,sizeof(timestamp),"%Y-%m-%dT%H:%M:%SZ",&utc);expiring.expires_at=timestamp;append(expiring);
    std::cerr<<"Round31 begin: expiry\n";
    SetTimer(nullptr,0,20,Expiry);Check(!cred::ui::ShowPermissionDialog(owner,root)&&expiry_checked,"Expiry filtering must not write grants");
    std::cerr<<"Round31 begin: human issuance\n";
    SetTimer(nullptr,0,20,HumanIssuance);Check(cred::ui::ShowPermissionDialog(owner,root),"Unified Human issuance must report a change");
    std::cerr<<"Round31 begin: cleanup\n";
    session->options.permissions_directory=previous_permissions;session->folders[4]=previous_selected;
    std::filesystem::remove_all(root);std::filesystem::remove_all(grants_root);
}
