// 审计浏览器只显示有限页元数据：明确选文件 → 后台读取 → UI 定时取结果 → 过滤/翻页/脱敏导出。
// State 在 RunModal 调用栈存活，窗口借用其指针；关闭取消结果，不等待磁盘线程。
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L2-Common/L2_3-AuditDialog.h"
#include "pipeline/L2-Common/L2_3-UiDialogSupport.h"
#include "pipeline/L2-Common/L2_3-UiFilePicker.h"
#include "pipeline/L2-Common/L2_1-AuditView.h"
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include "pipeline/L1-Core/L1-Events.h"
#include "pipeline/L2-Common/L2_3-UiReadTask.h"
namespace cred::ui {
namespace {
using namespace dialog;
enum {Path=13501,Query,Result,List,Note,Choose,Apply,Prev,Next,Close,Subject,Resource,Service,Model,Export};
// rendered 是导出所用的已显示页；read 是唯一后台槽，pending 合并读取期间出现的新筛选或审计事件。
struct State {
    std::vector<std::filesystem::path> paths;
    std::string filter;
    size_t page=0;
    cred::RequestAuditPage rendered;
    ReadTask<cred::RequestAuditPage> read;
    bool pending=false;
    cred::ChangeBus::Subscription changes;
};
void Refresh(HWND hwnd,State& state) {
    EnableWindow(GetDlgItem(hwnd,Apply),FALSE);
    for(int id:{Prev,Next,Export}) EnableWindow(GetDlgItem(hwnd,id),FALSE);
    SetText(GetDlgItem(hwnd,Note),locale::Text(L"ui.reading_in_background"));
    if(state.read.Busy()) {state.pending=true;return;}
    const int result=static_cast<int>(SendDlgItemMessageW(hwnd,Result,CB_GETCURSEL,0,0));
    const char* results[]={"","ok","denied","error"};
    cred::RequestAuditFilter filters;filters.text=cred::wide_to_utf8(ReadText(GetDlgItem(hwnd,Query)));filters.result=results[result>=0&&result<4?result:0];
    filters.subject=cred::wide_to_utf8(ReadText(GetDlgItem(hwnd,Subject)));filters.resource=cred::wide_to_utf8(ReadText(GetDlgItem(hwnd,Resource)));
    filters.service=cred::wide_to_utf8(ReadText(GetDlgItem(hwnd,Service)));filters.model=cred::wide_to_utf8(ReadText(GetDlgItem(hwnd,Model)));
    const auto paths=state.paths;const auto page=state.page;
    if(!state.read.Start([paths,filters,page]{return cred::Ok(cred::read_request_audits(paths,filters,page));})) {
        SetText(GetDlgItem(hwnd,Note),locale::Text(L"ui.cannot_start_background_read"));
        EnableWindow(GetDlgItem(hwnd,Apply),TRUE);
    }
}
// 新请求已排队时丢弃旧页显示并立即重读，避免把旧筛选的结果贴到新界面；工作线程不接触 HWND。
void Poll(HWND hwnd,State& state) {
    auto completed=state.read.Take();if(!completed)return;
    if(state.pending) {state.pending=false;Refresh(hwnd,state);return;}
    const auto page=*completed?std::move(**completed):cred::RequestAuditPage{};state.rendered=page;
    EnableWindow(GetDlgItem(hwnd,Apply),TRUE);
    std::wstring names;for(const auto& path:state.paths){if(!names.empty())names+=L" · ";names+=path.filename().wstring();}
    SetText(GetDlgItem(hwnd,Path),state.paths.empty()?cred::ui::locale::Get(L"ui.select_audit_rotation_files_up_to_16_no_automatic_scan"):std::to_wstring(state.paths.size())+cred::ui::locale::Get(L"ui.files")+names);
    std::vector<controls::RecordListRow> rows; int row=0;
    for(const auto& entry:page.rows) rows.push_back({row++,{W(cred::format_timestamp_local(entry.timestamp_ms/1000)),W(entry.subject),W(entry.resource),W(entry.service),
        W(entry.action),W(entry.result),std::to_wstring(entry.status),W(entry.model),W(entry.grant),W(entry.request),
        std::to_wstring(entry.bytes),std::to_wstring(entry.duration_ms)}});
    controls::RenderRecordList(GetDlgItem(hwnd,List),rows);
    SetText(GetDlgItem(hwnd,Note),!page.ok?cred::ui::locale::Get(L"ui.audit_unavailable_choose_a_file"):
        cred::ui::locale::Get(L"ui.page")+std::to_wstring(state.page+1)+cred::ui::locale::Get(L"ui.pages_newest_first")+std::to_wstring(row)+cred::ui::locale::Get(L"ui.items_invalid_rows_skipped")+std::to_wstring(page.malformed)+
        (page.truncated?cred::ui::locale::Get(L"ui.bounded_read_last_4_mib_per_file_latest_20000_matches"):L"")+cred::ui::locale::Get(L"ui.exact_fields_use_and_metadata_only"));
    EnableWindow(GetDlgItem(hwnd,Prev),state.page>0);
    EnableWindow(GetDlgItem(hwnd,Next),page.more);
    EnableWindow(GetDlgItem(hwnd,Export),page.ok&&!page.rows.empty());
}
// 只导出已完成的当前页；先检查目标快照并展示预览，底层负责拒绝覆盖选中的审计源及其别名。
void ExportPage(HWND hwnd,State& state){
    if(state.read.Busy()||!state.rendered.ok||state.rendered.rows.empty())return;
    std::filesystem::path path;if(!PickDataFile(hwnd,cred::ui::locale::Get(L"ui.export_redacted_metadata_jsonl_for_this_page"),path,true,L"jsonl"))return;
    const auto original=cred::inspect_audit_export_target(path);
    if(!original.valid){SetText(GetDlgItem(hwnd,Note),cred::ui::locale::Get(L"ui.export_target_is_unreadable_or_too_large_not_saved"));return;}
    const auto preview=cred::ui::locale::Get(L"ui.export_current_page")+std::to_wstring(state.rendered.rows.size())+cred::ui::locale::Get(L"ui.metadata_rows_to")+path.wstring()+
        cred::ui::locale::Get(L"ui.only_time_client_resource_service_action_result_model_grant_request_http");
    if(MessageBoxW(hwnd,preview.c_str(),cred::ui::locale::Get(L"ui.redacted_export_preview"),MB_OKCANCEL|MB_ICONQUESTION)!=IDOK)return;
    std::filesystem::path backup;std::string code;
    const bool saved=cred::save_request_audit_export(path,original,state.rendered.rows,state.paths,backup,code);
    SetText(GetDlgItem(hwnd,Note),saved?cred::ui::locale::Get(L"ui.redacted_metadata_for_this_page_exported_an_existing_target_was_backed_u"):
        code=="source_protected"?cred::ui::locale::Get(L"ui.cannot_overwrite_a_selected_audit_source_or_its_alias_choose_another_exp"):cred::ui::locale::Get(L"ui.unsaved")+W(code));
}
void Layout(HWND hwnd) {
    RECT rc{}; theme::ClientRect(hwnd,&rc); int w=theme::Logical(rc.right),h=theme::Logical(rc.bottom);
    theme::Move(GetDlgItem(hwnd,Path),16,16,w-190,36); theme::Move(GetDlgItem(hwnd,Choose),w-166,16,150,30);
    theme::Move(GetDlgItem(hwnd,Query),16,62,w-400,30); theme::Move(GetDlgItem(hwnd,Result),w-372,62,190,180);
    theme::Move(GetDlgItem(hwnd,Apply),w-166,62,150,30);
    int field_x=16;for(int id:{Subject,Resource,Service,Model}){theme::Move(GetDlgItem(hwnd,id),field_x,102,(w-56)/4,28);field_x+=(w-56)/4+8;}
    theme::Move(GetDlgItem(hwnd,List),16,146,w-32,h-256); theme::Move(GetDlgItem(hwnd,Note),16,h-100,w-32,48);
    theme::Move(GetDlgItem(hwnd,Export),16,h-42,180,28);
    int x=w-340; for(int id:{Prev,Next,Close}) { theme::Move(GetDlgItem(hwnd,id),x,h-42,100,28); x+=108; }
}
LRESULT CALLBACK Proc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp) {
    cred::ui::theme::DpiScope dpi(hwnd,msg);
    auto* state=reinterpret_cast<State*>(GetWindowLongPtrW(hwnd,GWLP_USERDATA));
    switch(msg) {
    case WM_CREATE: {
        state=static_cast<State*>(reinterpret_cast<CREATESTRUCTW*>(lp)->lpCreateParams);
        SetWindowLongPtrW(hwnd,GWLP_USERDATA,reinterpret_cast<LONG_PTR>(state));
        controls::Label(hwnd,Path); controls::Label(hwnd,Note);
        auto edit=controls::Create(hwnd,L"EDIT",W(state->filter),Query,WS_VISIBLE|WS_TABSTOP|WS_BORDER|ES_AUTOHSCROLL);
        SendMessageW(edit,EM_SETCUEBANNER,FALSE,reinterpret_cast<LPARAM>(cred::ui::locale::Get(L"ui.client_resource_service_model_request_id")));
        const wchar_t* cues[]={cred::ui::locale::Get(L"ui.client_exact"),cred::ui::locale::Get(L"ui.resource_exact"),cred::ui::locale::Get(L"ui.service_exact"),cred::ui::locale::Get(L"ui.model_exact")};int cue=0;
        for(int id:{Subject,Resource,Service,Model}){auto field=controls::Create(hwnd,L"EDIT",L"",id,WS_VISIBLE|WS_TABSTOP|WS_BORDER|ES_AUTOHSCROLL);
            SendMessageW(field,EM_SETCUEBANNER,FALSE,reinterpret_cast<LPARAM>(cues[cue++]));SendMessageW(field,EM_SETLIMITTEXT,160,0);}
        auto result=controls::Create(hwnd,WC_COMBOBOXW,L"",Result,WS_VISIBLE|WS_TABSTOP|CBS_DROPDOWNLIST);
        controls::SetChoices(result,{locale::Get(L"ui.all_results"),locale::Get(L"ui.success_ok"),locale::Get(L"ui.denied"),locale::Get(L"ui.error")},0);
        const auto list=controls::RecordList(hwnd,List,WS_BORDER);
        const wchar_t* columns[]={cred::ui::locale::Get(L"ui.time_local"),cred::ui::locale::Get(L"ui.client"),cred::ui::locale::Get(L"ui.resource"),cred::ui::locale::Get(L"ui.service"),cred::ui::locale::Get(L"ui.action"),cred::ui::locale::Get(L"ui.result"),L"HTTP",cred::ui::locale::Get(L"ui.model"),L"Grant",L"Request",cred::ui::locale::Get(L"ui.bytes"),cred::ui::locale::Get(L"ui.duration_ms")};
        for(int i=0;i<12;++i) AddColumn(list,i,theme::Px(i==0?180:125),columns[i]);
        controls::Button(hwnd,Choose,cred::ui::locale::Get(L"ui.choose_multiple_files")); controls::Button(hwnd,Apply,cred::ui::locale::Get(L"ui.filter_refresh"),true);controls::Button(hwnd,Export,cred::ui::locale::Get(L"ui.export_redacted_page"));
        controls::Button(hwnd,Prev,cred::ui::locale::Get(L"ui.previous_page")); controls::Button(hwnd,Next,cred::ui::locale::Get(L"ui.next_page")); controls::Button(hwnd,Close,cred::ui::locale::Get(L"ui.close"));
        state->changes=cred::Changes().Subscribe([state](cred::ChangeKind kind){
            if(kind==cred::ChangeKind::Audit) state->pending=true;
        });
        SetTimer(hwnd,1,75,nullptr);
        Layout(hwnd); Refresh(hwnd,*state); return 0;
    }
    case WM_SIZE: Layout(hwnd); return 0;
    case WM_TIMER:
        if(state&&IsWindowEnabled(hwnd)) {
            cred::Changes().Dispatch();Poll(hwnd,*state);
            if(state->pending&&!state->read.Busy()) {state->pending=false;Refresh(hwnd,*state);}
        }return 0;
    case WM_COMMAND:
        if(!state) break;
        switch(LOWORD(wp)) {
        case Choose: if(PickDataFiles(hwnd,cred::ui::locale::Get(L"ui.select_audit_and_rotation_files_ctrl_select_up_to_16"),state->paths)) {state->page=0;Refresh(hwnd,*state);} return 0;
        case Export:ExportPage(hwnd,*state);return 0;
        case Apply: case IDOK: state->page=0;Refresh(hwnd,*state);return 0;
        case Prev: if(state->page) --state->page;Refresh(hwnd,*state);return 0;
        case Next: if(IsWindowEnabled(GetDlgItem(hwnd,Next))) ++state->page;Refresh(hwnd,*state);return 0;
        case Close: case IDCANCEL: DestroyWindow(hwnd);return 0;
        } break;
    case WM_CLOSE: DestroyWindow(hwnd);return 0;
    // 先退订事件、取消结果，再返回模态调用方；后台持有独立邮箱，不借用即将离开的 State。
    case WM_DESTROY:
        KillTimer(hwnd,1);
        if(state){state->changes.reset();state->read.Cancel();}
        return 0;
    }
    return DefWindowProcW(hwnd,msg,wp,lp);
}
}
void ShowRequestAuditDialog(HWND owner,const std::filesystem::path& path,const std::string& filter) {
    State state;if(!path.empty())state.paths.push_back(path);state.filter=filter;
    RECT rc{};GetWindowRect(owner,&rc);
    RunModal(owner, L"CredLedgerRequestAuditDialog", Proc, cred::ui::locale::Get(L"ui.request_audit"), &state, cred::ui::ModalOptions{{theme::Px(1080), theme::Px(640), rc.left+24, rc.top+24}, true, 0, 400, cred::ui::ModalDraftOwner::Host, 0, IDCANCEL});
}
}
