// R29 审计与运行控制回归：精确过滤/分页/脱敏导出及源文件别名保护，任务控制使用可注入观察结果。
// 文件内容与日志是临时虚构数据；硬链接/可用时符号链接只在测试树建立，真实任务或 provider 不由本套件验证。
#include "pipeline/L3_3-Proxy/L4_3_4-AiAccessTray.h"
#include "pipeline/L3_3-Proxy/L4_3_4-GatewayDialog.h"
#include "pipeline/L2-Common/L2_3-UiControls.h"
#include "pipeline/L2-Common/L2_3-AuditDialog.h"
#include "UiTestWait.h"
#include "ui_dpi_tests.h"
#include "pipeline/L2-Common/L2_1-AuditView.h"
#include <commctrl.h>
#include <stdexcept>
#include <fstream>
#include <iostream>
namespace {
void Check(bool value,const char* message){if(!value)throw std::runtime_error(message);}
bool checked=false;
bool audit_checked=false;
// 定时器先等模态窗口出现再停止自身；过滤刷新后 WaitAudit 等后台完成，再检查列表和导出按钮状态。
void CALLBACK InspectAudit(HWND,UINT,UINT_PTR timer,DWORD){
    HWND window=FindWindowW(L"CredLedgerRequestAuditDialog",nullptr);if(!window)return;KillTimer(nullptr,timer);
    TestWindowDpi(window);
    SetWindowTextW(GetDlgItem(window,13511),L"ai-a");SetWindowTextW(GetDlgItem(window,13514),L"model-a");
    SendMessageW(window,WM_COMMAND,IDOK,0);
    WaitAudit(window);
    Check(ListView_GetItemCount(GetDlgItem(window,13504))==1,"Audit exact AND UI filters must apply");
    Check(IsWindowEnabled(GetDlgItem(window,13515)),"Projected page must be exportable");
    SetWindowTextW(GetDlgItem(window,13512),L"wrong");SendMessageW(window,WM_COMMAND,IDOK,0);
    WaitAudit(window);
    Check(ListView_GetItemCount(GetDlgItem(window,13504))==0&&!IsWindowEnabled(GetDlgItem(window,13515)),"Empty page must disable export");
    audit_checked=true;SendMessageW(window,WM_COMMAND,IDCANCEL,0);
}
// 跨文件时间排序与秘密哨兵由固定 JSON 构造；导出目标冲突/被占用时应保留旧字节，不靠 UI 提示代替存储检查。
void TestAudit(HWND owner){
    const auto root=std::filesystem::temp_directory_path()/("round29-audit-"+std::to_string(GetCurrentProcessId()));
    std::filesystem::create_directories(root);
    nlohmann::json a={{"ts","2026-11-15T00:00:00Z"},{"action","gateway_http"},{"subject_id","ai-a"},{"credential_id","res-a"},
        {"service_id","svc-a"},{"model","model-a"},{"result","ok"},{"body","SYNTHETIC-HIDDEN"},{"headers",{{"Authorization","SYNTHETIC-HIDDEN"}}}};
    auto b=a;b["ts"]="2026-11-15T00:00:00.100Z";b["subject_id"]="ai-b";
    auto c=a;c["ts"]="2026-11-14T23:59:59.999Z";
    std::ofstream(root/"audit.jsonl")<<a.dump()<<'\n'<<b.dump()<<'\n';
    std::ofstream(root/"audit.jsonl.1")<<c.dump()<<'\n';
    auto page=cred::read_request_audits({root/"audit.jsonl.1",root/"audit.jsonl"},{},0,2);
    Check(page.ok&&page.more&&page.rows.size()==2&&page.rows[0].subject=="ai-b","Cross-file timestamp ordering must respect milliseconds");
    Check(cred::read_request_audits({root/"audit.jsonl",root/"audit.jsonl"}).rows.size()==2,"Repeated selections must not duplicate source rows");
    cred::RequestAuditFilter filters;filters.subject="ai-a";filters.resource="res-a";filters.service="svc-a";filters.model="model-a";filters.result="ok";
    Check(cred::read_request_audits({root/"audit.jsonl"},filters).rows.size()==1,"All exact audit filters must intersect");
    filters.text="SYNTHETIC-HIDDEN";Check(cred::read_request_audits({root/"audit.jsonl"},filters).rows.empty(),"Hidden audit payload cannot be searched");
    Check(!cred::read_request_audits({root/"audit.jsonl",root/"missing"}).ok,"Unreadable selected rotation must fail visibly");
    const auto target=root/"export.jsonl";auto original=cred::inspect_audit_export_target(target);std::filesystem::path backup;std::string code;
    const std::vector<std::filesystem::path> sources={root/"audit.jsonl",root/"audit.jsonl.1"};
    const auto source_snapshot=cred::inspect_audit_export_target(sources[0]);
    Check(!cred::save_request_audit_export(sources[0],source_snapshot,page.rows,sources,backup,code)&&
        code=="source_protected"&&backup.empty(),"Core must reject direct source overwrite");
    const auto lexical=root/"."/"audit.jsonl";
    Check(!cred::save_request_audit_export(lexical,source_snapshot,page.rows,sources,backup,code)&&code=="source_protected",
        "Core must reject alternate spelling of the source path");
    const auto missing_target=root/"missing-export.jsonl";
    Check(!cred::save_request_audit_export(missing_target,cred::inspect_audit_export_target(missing_target),page.rows,{root/"missing-source"},backup,code)&&
        code=="source_unavailable"&&!std::filesystem::exists(missing_target),"Unavailable source context must fail closed");
    const auto hard=root/"hardlink.jsonl";
    Check(CreateHardLinkW(hard.c_str(),sources[0].c_str(),nullptr)!=FALSE,"Synthetic hardlink fixture failed");
    Check(!cred::save_request_audit_export(hard,cred::inspect_audit_export_target(hard),page.rows,sources,backup,code)&&code=="source_protected",
        "Core must reject a hardlink alias of the audit source");
    // 符号链接夹具可能缺系统权限：只对明确的权限拒绝记录 SKIP，其余失败仍断言，不能把未执行当已通过。
    const auto symbolic=root/"symlink.jsonl";
    const bool symlink=CreateSymbolicLinkW(symbolic.c_str(),sources[0].c_str(),SYMBOLIC_LINK_FLAG_ALLOW_UNPRIVILEGED_CREATE)!=FALSE;
    if(symlink)Check(!cred::save_request_audit_export(symbolic,cred::inspect_audit_export_target(symbolic),page.rows,sources,backup,code)&&code=="source_protected",
        "Core must reject a symlink alias of the audit source");
    else {
        Check(GetLastError()==ERROR_PRIVILEGE_NOT_HELD||GetLastError()==ERROR_ACCESS_DENIED,"Unexpected symlink fixture failure");
        std::cout<<"SKIP audit symlink fixture: Windows symlink privilege unavailable\n";
    }
    Check(cred::inspect_audit_export_target(sources[0]).content==source_snapshot.content,"Rejected aliases must preserve source bytes");
    Check(!cred::save_request_audit_export(target,original,page.rows,{},backup,code)&&code=="sources_required","Core must require source context");
    Check(cred::save_request_audit_export(target,original,page.rows,sources,backup,code),"New redacted export failed");
    const auto first=cred::inspect_audit_export_target(target);
    Check(first.content.find("SYNTHETIC-HIDDEN")==std::string::npos&&first.content.find("headers")==std::string::npos&&first.content.find("body")==std::string::npos,"Export must use fixed metadata projection");
    Check(!cred::save_request_audit_export(target,original,page.rows,sources,backup,code)&&code=="export_conflict","Stale export must reject overwrite");
    Check(cred::save_request_audit_export(target,first,{page.rows[0]},sources,backup,code)&&cred::inspect_audit_export_target(backup).content==first.content,"Replacing export must back up original");
    const auto current=cred::inspect_audit_export_target(target);
    HANDLE locked=CreateFileW(target.c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
    Check(locked!=INVALID_HANDLE_VALUE,"Export lock fixture failed");
    Check(!cred::save_request_audit_export(target,current,page.rows,sources,backup,code),"Blocked replacement must fail");CloseHandle(locked);
    Check(cred::inspect_audit_export_target(target).content==current.content,"Failed export must preserve original");
    auto offset=a;offset["ts"]="2026-11-15T08:00:00.101+08:00";offset["subject_id"]="offset";
    auto lower=a;lower["ts"]="2026-11-15T00:00:00.102z";lower["subject_id"]="lower";
    auto negative=a;negative["ts"]="2026-11-14T17:00:00.103-07:00";negative["subject_id"]="negative";
    std::ofstream(root/"offset.jsonl")<<offset.dump()<<'\n'<<lower.dump()<<'\n'<<negative.dump()<<'\n';
    const auto offset_page=cred::read_request_audits({root/"offset.jsonl",root/"audit.jsonl"});
    Check(offset_page.ok&&offset_page.malformed==0&&offset_page.rows.size()==5&&offset_page.rows[0].subject=="negative"&&
        offset_page.rows[1].subject=="lower"&&offset_page.rows[2].subject=="offset","Audit offsets/lowercase z must sort by UTC milliseconds");
    for(const auto* bad:{"2026-11-15T00:00:00+24:00","2026-11-15T00:00:00+08:99","2026-11-15T00:00:00.Z","2026-11-15T00:00:00junkZ"}) {
        auto invalid=a;invalid["ts"]=bad;std::ofstream(root/"bad.jsonl")<<invalid.dump()<<'\n';
        Check(cred::read_request_audit(root/"bad.jsonl").malformed==1,"Malformed offset must remain rejected");
    }
    SetTimer(nullptr,0,20,InspectAudit);cred::ui::ShowRequestAuditDialog(owner,root/"audit.jsonl");Check(audit_checked,"Audit UI regression not exercised");
    std::filesystem::remove_all(root);
}
void CALLBACK Inspect(HWND,UINT,UINT_PTR timer,DWORD){
    HWND window=FindWindowW(L"CredLedgerGatewayDialog",nullptr);if(!window)return;KillTimer(nullptr,timer);
    TestWindowDpi(window);
    SendMessageW(window,WM_COMMAND,13207,0);
    Check(IsWindowEnabled(GetDlgItem(window,13205)),"Stopped managed task must allow start");
    SendMessageW(window,WM_COMMAND,13205,0);
    Check(IsWindowEnabled(GetDlgItem(window,13206))&&!IsWindowEnabled(GetDlgItem(window,13205)),"Started task must allow stop only");
    SendMessageW(window,WM_COMMAND,13207,0);
    Check(cred::ui::controls::ReadText(GetDlgItem(window,13201)).find(L"冲突")!=std::wstring::npos,"Conflict must have fixed readable error");
    Check(!IsWindowEnabled(GetDlgItem(window,13205))&&!IsWindowEnabled(GetDlgItem(window,13206)),"Conflict must disable control");
    Check(!GetDlgItem(window,13215),"Proxy tray must follow runtime, without a checkbox");
    checked=true;SendMessageW(window,WM_COMMAND,IDCANCEL,0);
}
}
// test_adapter 提供 stopped/running/conflict 固定观察，验证按钮启用和错误投影；不会实际启动/停止计划任务。
void TestRound29(HWND owner){
    using namespace cred::ui;
    GatewayController controller;int statuses=0;
    controller.test_adapter=[&](const auto&,const std::string& operation){
        if(operation=="Start")return GatewaySnapshot{"running",true,true};
        return ++statuses==1?GatewaySnapshot{"stopped",false,true}:GatewaySnapshot{"port_conflict",false,false};
    };
    Check(!controller.Begin({},"Status")&&controller.snapshot.code=="config_required","No implicit config allowed");
    Check(!controller.Begin(L"demo","Start"),"Unverified task cannot start");
    controller.snapshot={"running",true,true};
    bool stopped=false;controller.test_adapter=[&](const auto&,const std::string& operation){stopped=operation=="Stop";return GatewaySnapshot{"stopped",false,true};};
    Check(controller.Begin(L"demo","Stop")&&stopped&&!controller.snapshot.CanStop(),"Controller must stop a verified running task");
    controller.test_adapter=[&](const auto&,const std::string& operation){
        if(operation=="Start")return GatewaySnapshot{"running",true,true};
        return ++statuses==1?GatewaySnapshot{"stopped",false,true}:GatewaySnapshot{"port_conflict",false,false};
    };
    auto menu=AiAccessMenu({"stopped",false,true},false,true);
    Check(!menu[2].enabled&&!menu[3].enabled,"Stopped proxy menu must not start a service");
    Check(AiAccessMenu({"running",true,true},false,true)[3].enabled,"Running managed tray task must allow stop");
    Check(!AiAccessMenu({"running",true,true},true,true)[3].enabled,"Busy tray must disable stop");
    Check(!AiAccessMenu({"running",true,true},false,false)[3].enabled,"Unconfigured tray must disable stop");
    Check(!ParseGatewaySnapshot({{"code","running"},{"running","wrong"},{"managed",true}}).CanStop(),"Malformed state must fail closed");
    auto path=std::filesystem::temp_directory_path()/("round29-ui-"+std::to_string(GetCurrentProcessId())+".json");
    std::ofstream(path)<<nlohmann::json{{"v",3},{"id","round29-ui"},{"rev",1},{"op","create"},{"updated_ts","2026-11-25T00:00:00Z"},{"folder","synthetic"},{"listen","127.0.0.1:4010"},{"routes",{{{"prefix","/cred/demo"},
        {"service_id","demo"},{"credential_id","demo"},{"placeholder","cred-local-demo"},{"enforce_auth",false}}}}}.dump();
    bool tray=false;SetTimer(nullptr,0,20,Inspect);ShowAiAccessDialog(owner,path,controller,tray);
    Check(checked&&!tray,"Status dialog must not expose a tray checkbox");std::filesystem::remove(path);
    TestAudit(owner);
}
