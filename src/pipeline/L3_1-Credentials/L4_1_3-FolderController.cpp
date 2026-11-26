// 把用户明确操作转换为共享 writer 或辅助对话框；不在布局/绘制时写资料。
// 分组行只是投影，编辑须回到来源文件；显示/复制秘密为显式本机操作，掩码不等于加密。
#include "pipeline/L2-Common/L2_1-EditorDraft.h"
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h"
#include "pipeline/L3_1-Credentials/L4_1_3-FolderCommands.h"
#include "pipeline/L2-Common/L2_3-FolderDialogs.h"
#include "pipeline/L2-Common/L2_3-WorkspaceUi.h"
#include "pipeline/L2-Common/L2_3-WorkspaceFields.h"
#include "pipeline/L2-Common/L2_3-UiControls.h"
#include "pipeline/L3_1-Credentials/L4_1_2-EntityWrite.h"
#include "pipeline/L2-Common/L2_1-FolderAudit.h"
#include "pipeline/L2-Common/L2_1-NetworkView.h"
#include <shellapi.h>
#include <algorithm>

namespace cred::ui::folder {
using controls::SetText;
int ClipboardClearSeconds() {
    char buffer[32] = {0};
    const DWORD len = GetEnvironmentVariableA("CRED_CLIPBOARD_CLEAR_SECONDS",
                                              buffer, sizeof(buffer));
    if (len == 0 || len >= sizeof(buffer)) return 30;
    try {
        const int value = std::stoi(buffer);
        if (value >= 1 && value <= 300) return value;
    } catch (...) {
    }
    return 30;
}

// ---------------- commands ----------------

bool RejectReadOnly(HWND hwnd, FolderViewState* state) {
    cred::FolderFile* file = ActiveFile(state);
    if(state->workspace=="credential_proxy"||state->workspace=="git_assistant")return false;
    if (!file || !file->contract.read_only_collection) return false;
    MessageBoxW(hwnd,
                cred::ui::locale::Get(L"ui.this_collection_is_read_only_here_use_the_permissions_tool"),
                cred::ui::locale::Get(L"ui.read_only_collection"), MB_OK | MB_ICONINFORMATION);
    return true;
}

// 重读来源并核对 id/rev/时间后才允许编辑；屏幕上的分组行不是可直接持久化的原对象。
bool ResolveCurrentRecord(FolderViewState* state,cred::FolderFile& file,cred::FolderRow& row,bool history=false){
    const auto* active=ActiveFile(state);const int index=SelectedCurrentIndex(state);
    if(!active||index<0||static_cast<size_t>(index)>=active->current_rows.size())return false;
    row=active->current_rows[index];file=*active;
    if(row.file==file.contract.file)return true;
    // 分组投影只提供定位信息；写入及历史始终重新读取原文件。
    const auto load=cred::load_folder(state->load.folder);
    const auto original=load.ok?cred::find_folder_file(load,row.file):nullptr;
    if(original)for(const auto& candidate:history?original->all_rows:original->current_rows)
        if(cred::field_raw(candidate.obj,"id")==cred::field_raw(row.obj,"id")&&candidate.rev==row.rev&&candidate.updated_ts==row.updated_ts){
            file=*original;row=candidate;return true;
        }
    SetText(state->status,L"revision_conflict");return false;
}

// 领域动作由装配层注入；共享控制器只提供同步借用的选择、writer及撤销记录回调。
bool DispatchWorkspaceEdit(HWND hwnd,FolderViewState* state,bool create){
    if(!state->adapter.edit)return false;
    const auto* file=ActiveFile(state);const int index=SelectedCurrentIndex(state);
    WorkspaceEditContext context;context.directory=state->load.folder;context.source=state->adapter.source;
    context.collection=file;context.row=file&&index>=0&&static_cast<size_t>(index)<file->current_rows.size()?&file->current_rows[index]:nullptr;
    context.writer=state->writer;
    context.resolve=[state](auto& source,auto& row){return ResolveCurrentRecord(state,source,row);};
    context.remember=[state](const auto& contract,const auto& before,const auto& after){state->commands.Remember(state->load.folder,contract,before,after);};
    const auto result=state->adapter.edit(hwnd,create,context);
    if(result.saved)ReloadFolder(state,result.collection,result.key);
    return true;
}

void CommandAdd(HWND hwnd, FolderViewState* state) {
    if(DispatchWorkspaceEdit(hwnd,state,true))return;
    if (RejectReadOnly(hwnd, state)) return;
    cred::FolderFile* file = ActiveFile(state);
    if (!file) return;
    const std::string file_name = file->contract.file;
    const cred::FileContract contract = file->contract;
    nlohmann::json row;
    if(!ShowRecordDialog(hwnd,*file,contract,nullptr,row,[&](const auto& candidate){
        if(state->writer)return state->writer(contract,nullptr,candidate);
        std::string error;cred::append_create(state->load.folder,contract,candidate,error);return error;
    }))return;
    ReloadFolder(state, file_name, "");
}

// 按工作区选择正确流程；权限/代理/Git 不可误走普通 JSONL 通用编辑器。
void CommandEdit(HWND hwnd, FolderViewState* state) {
    if(DispatchWorkspaceEdit(hwnd,state,false))return;
    if (RejectReadOnly(hwnd, state)) return;
    cred::FolderFile* file = ActiveFile(state);
    const int index = SelectedCurrentIndex(state);
    if (!file || index < 0 ||
        static_cast<size_t>(index) >= file->current_rows.size()) {
        MessageBoxW(hwnd, cred::ui::locale::Get(L"ui.select_a_row_first"),
                    cred::ui::locale::Get(L"ui.edit"), MB_OK | MB_ICONINFORMATION);
        return;
    }
    const cred::FolderRow current = file->current_rows[index];
    if (current.deleted) {
        MessageBoxW(hwnd,
                    cred::ui::locale::Get(L"ui.restore_the_deleted_row_before_editing"),
                    cred::ui::locale::Get(L"ui.edit"), MB_OK | MB_ICONINFORMATION);
        return;
    }
    const std::string file_name = file->contract.file;
    const cred::FileContract contract = file->contract;
    nlohmann::json updated;
    cred::EditorSaveResult saved;
    if(!ShowRecordDialog(hwnd,*file,contract,&current.obj,updated,[&](const auto& candidate){
        saved=cred::submit_editor_draft({state->load.folder,contract.file,current.key},true,[]{return std::string();},[&]{
            if(state->writer)return state->writer(contract,&current,candidate);
            const auto applied=state->commands.Edit(state->load.folder,contract,current,candidate);
            return applied?std::string():applied.error().message;
        });
        return saved.error;
    }))return;
    if(saved.refresh)ReloadFolder(state,saved.object.collection,saved.object.key);
}

// 确认只覆盖安全元数据字段；真正撤销仍在 EditCommands 锁内重验，不倒退修订号。
void CommandUndo(HWND hwnd,FolderViewState* state) {
    const auto* entry=state->commands.Last();if(!entry||state->reload.Busy())return;
    std::wstring fields;
    for(const auto& field:entry->fields) {if(!fields.empty())fields+=L", ";fields+=W(field);}
    const auto preview=locale::Text(L"ui.undo_the_last_metadata_edit_collection")+W(entry->file)+
        locale::Text(L"ui.record")+W(entry->key)+locale::Text(L"ui.fields")+fields+
        locale::Text(L"ui.appends_a_new_revision_secrets_and_permission_fields_keep_their_current_");
    if(MessageBoxW(hwnd,preview.c_str(),locale::Text(L"ui.undo_metadata_edit").c_str(),controls::ConfirmWarning)!=IDOK)return;
    const auto applied=state->commands.UndoLast();
    if(!applied) {
        SetText(state->status,W(applied.error().code+" · "+applied.error().message));return;
    }
    ReloadFolder(state,state->workspace=="git_assistant"&&ActiveFile(state)?ActiveFile(state)->contract.file:applied->file,
        state->workspace=="git_assistant"?applied->file+":"+applied->key+":"+std::to_string(applied->revision):applied->key);
}

void CommandDelete(HWND hwnd, FolderViewState* state) {
    if (RejectReadOnly(hwnd, state)) return;
    cred::FolderFile source;cred::FolderRow current;
    if (!ResolveCurrentRecord(state,source,current)) {
        MessageBoxW(hwnd, cred::ui::locale::Get(L"ui.select_a_row_first"),
                    cred::ui::locale::Get(L"ui.delete"), MB_OK | MB_ICONINFORMATION);
        return;
    }
    if (current.deleted) {
        MessageBoxW(hwnd, cred::ui::locale::Get(L"ui.the_row_is_already_deleted"),
                    cred::ui::locale::Get(L"ui.delete"), MB_OK | MB_ICONINFORMATION);
        return;
    }
    if (MessageBoxW(hwnd,
                    cred::ui::locale::Get(L"ui.append_a_delete_tombstone_old_rows_stay_in_jsonl_history"),
                    cred::ui::locale::Get(L"ui.delete"), cred::ui::controls::ConfirmWarning) != IDOK) {
        return;
    }
    const std::string file_name = ActiveFile(state)->contract.file;
    const cred::FileContract contract = source.contract;
    if (contract.read_only_collection) { SetText(state->status, L"source_read_only"); return; }
    std::string error;
    if (!cred::append_delete(state->load.folder, contract, current, error)) {
        MessageBoxW(hwnd, W(error).c_str(), cred::ui::locale::Get(L"ui.delete"), MB_OK | MB_ICONERROR);
        return;
    }
    state->show_deleted = true;
    ReloadFolder(state, file_name, source.contract.file==file_name?current.key:source.contract.file+":"+current.key+(state->workspace=="git_assistant"?":"+std::to_string(current.rev+1):std::string()));
}

void CommandRestore(HWND hwnd, FolderViewState* state) {
    if (RejectReadOnly(hwnd, state)) return;
    cred::FolderFile source;cred::FolderRow current;
    if (!ResolveCurrentRecord(state,source,current))return;
    const std::string file_name = ActiveFile(state)->contract.file;
    const cred::FileContract contract = source.contract;
    if (contract.read_only_collection) { SetText(state->status, L"source_read_only"); return; }
    if (!current.deleted && current.op != "archive" &&
        current.state != "archived") {
        MessageBoxW(hwnd,
                    cred::ui::locale::Get(L"ui.the_record_is_not_archived_or_deleted"),
                    cred::ui::locale::Get(L"ui.restore"), MB_OK | MB_ICONINFORMATION);
        return;
    }
    std::string error;
    if (!cred::append_restore(state->load.folder, contract, current, error)) {
        MessageBoxW(hwnd, W(error).c_str(), cred::ui::locale::Get(L"ui.restore"), MB_OK | MB_ICONERROR);
        return;
    }
    ReloadFolder(state, file_name, source.contract.file==file_name?current.key:source.contract.file+":"+current.key+(state->workspace=="git_assistant"?":"+std::to_string(current.rev+1):std::string()));
}

void CommandRaw(HWND hwnd, FolderViewState* state) {
    cred::FolderFile* file = ActiveFile(state);
    if (!file) return;
    if(state->workspace=="credential_proxy"||state->workspace=="git_assistant"){
        cred::FolderFile source;cred::FolderRow current;if(!ResolveCurrentRecord(state,source,current,true))return;
        ShowRawText(hwnd,state->load.folder/source.contract.file,source.contract.file);return;
    }
    ShowRawText(hwnd, state->load.folder / file->contract.file,
                file->contract.file);
}

void CommandNetwork(HWND hwnd, FolderViewState* state) {
    cred::FolderFile* file = ActiveFile(state);
    const int index = SelectedCurrentIndex(state);
    if (!file || index < 0 ||
        static_cast<size_t>(index) >= file->current_rows.size()) {
        return;
    }
    const cred::FolderRow& current = file->current_rows[index];
    const auto visible = cred::network_visible_record(file->contract, current.obj);
    if (current.deleted || !cred::has_network_info(visible)) {
        MessageBoxW(hwnd, cred::ui::locale::Get(L"ui.this_record_has_no_network_information_to_display"),
                    cred::ui::locale::Get(L"ui.network"), MB_OK | MB_ICONINFORMATION);
        return;
    }
    ShowNetworkDialog(hwnd, cred::field_raw(current.obj, "id"), visible);
}

void CommandResource(HWND hwnd, FolderViewState* state) {
    const auto* file = ActiveFile(state);
    const int index = SelectedCurrentIndex(state);
    if (!file || index < 0 || file->current_rows[index].deleted) return;
    const auto links = cred::resource_links(file->contract, file->current_rows[index].obj);
    if (links.empty()) return;
    size_t selected = 0;
    if (links.size() > 1) {
        std::vector<controls::MenuItem> menu;
        for (size_t i = 0; i < links.size(); ++i) {
            menu.push_back({static_cast<UINT>(16000 + i), W(links[i].label + " — " + links[i].url)});
        }
        const UINT command = controls::PopupMenu(hwnd,
            GetDlgItem(state->detail_host, kDetailOpenResources), menu);
        if (command < 16000 || command - 16000 >= links.size()) return;
        selected = command - 16000;
    }
    if(links[selected].copy_only){
        unsigned long sequence=0;std::string error;
        const bool copied=cred::clipboard_write_text(links[selected].url,sequence,error,hwnd);
        SetText(state->status,copied?cred::ui::locale::Get(L"ui.explicit_ssh_host_copied_ready_to_paste"):cred::ui::locale::Get(L"ui.cannot_copy_ssh_host"));return;
    }
    const auto url = W(links[selected].url);
    const HINSTANCE result = ShellExecuteW(hwnd, L"open", url.c_str(), nullptr,
                                           nullptr, SW_SHOWNORMAL);
    SetText(state->status, reinterpret_cast<INT_PTR>(result) > 32
                ? cred::ui::locale::Get(L"ui.opened_in_browser")
                : cred::ui::locale::Get(L"ui.cannot_open_resource_check_the_default_browser"));
}

void CommandAiHttpAccess(HWND hwnd, FolderViewState* state) {
    if (RejectReadOnly(hwnd, state)) return;
    cred::FolderFile* file = ActiveFile(state);
    const int index = SelectedCurrentIndex(state);
    if (!file || file->contract.identity != "ai-binding" || index < 0 ||
        static_cast<size_t>(index) >= file->current_rows.size()) {
        return;
    }
    const cred::FolderRow current = file->current_rows[index];
    if (current.deleted) return;
    WorkspacePermissionRequest request{state->load.folder,cred::field_raw(current.obj,"id")};
    SendMessageW(GetAncestor(hwnd,GA_ROOT),kWorkspacePermissions,0,reinterpret_cast<LPARAM>(&request));
}

void CommandServiceApi(HWND hwnd, FolderViewState* state) {
    if (RejectReadOnly(hwnd, state)) return;
    cred::FolderFile* file = ActiveFile(state);
    const int index = SelectedCurrentIndex(state);
    if (!file || file->contract.identity != "service" || index < 0 ||
        static_cast<size_t>(index) >= file->current_rows.size()) {
        return;
    }
    const cred::FolderRow current = file->current_rows[index];
    if (current.deleted) return;
    nlohmann::json updated;
    const auto save=[&](const nlohmann::json& candidate){
    cred::ServiceUpsertOptions upsert;
    upsert.folder = state->load.folder;
    upsert.row = candidate;
    upsert.origin = "manual";
    upsert.expected_rev = current.rev;
    upsert.apply = true;
    upsert.backup = true;
    const cred::ServiceUpsertResult result=cred::UpsertService(upsert);
    return result.ok?std::string():result.code+" "+result.error;
    };
    const std::string file_name=file->contract.file;
    if(!ShowServiceApiDialog(hwnd,current,updated,save))return;
    ReloadFolder(state,file_name,current.key);
}

void CommandHistory(HWND hwnd, FolderViewState* state) {
    if (RejectReadOnly(hwnd, state)) return;
    cred::FolderFile source;cred::FolderRow current;
    if(ResolveCurrentRecord(state,source,current,true))ShowHistory(hwnd,state->load.folder,source,current.key);
}

void CommandToggleDeleted(FolderViewState* state) {
    state->show_deleted = !state->show_deleted;
    PopulateTable(state, SelectedCurrentIndex(state));
}

void AuditGuiReveal(const cred::FolderRow& row, const char* caller,
                    const char* result) {
    AuditFileReveal(row.obj,caller,result);
}

// 非秘密字段打开引用，秘密字段才做显隐/审计；显隐不改变原 JSONL 或授权。
void ToggleShow(HWND hwnd, FolderViewState* state, size_t index) {
    cred::FolderFile* file = ActiveFile(state);
    const int row = SelectedCurrentIndex(state);
    if (!file || row < 0 || index >= state->edits.size() ||
        index >= state->detail_fields.size()) {
        return;
    }
    const cred::FolderRow& current = file->current_rows[row];
    if (current.deleted) return;
    const std::string& field = state->detail_fields[index];
    if (!IsSecretDetailField(file->contract, field)) {
        if (field == "network") CommandNetwork(hwnd, state);
        else if(cred::field_is_web_link(file->contract,field))OpenFileField(hwnd,file->contract,current.obj,field);
        else if(FileReferenceTarget target;ChooseFileReference(hwnd,state->show_buttons[index],FileFieldReferences(file->contract,current.obj,field,ReferenceSource(state)),target)){
            WorkspaceReferenceRequest request{target.file,target.id,ReferenceSource(state).folder};
            SendMessageW(GetAncestor(hwnd,GA_ROOT),kWorkspaceReference,0,reinterpret_cast<LPARAM>(&request));
        }
        return;
    }

    if (field == "ssh_key_content") {
        std::string raw;
        std::string error;
        if (!ReadDetailValue(state, current, field, raw, error)) {
            AuditGuiReveal(current, "gui-show", "error");
            MessageBoxW(hwnd, W(error).c_str(), cred::ui::locale::Get(L"ui.private_key"),
                        MB_OK | MB_ICONERROR);
            return;
        }
        if (raw.empty()) return;
        AuditGuiReveal(current, "gui-show", "ok");
        ShowSecretText(hwnd, cred::ui::locale::Get(L"ui.private_key_read_only"), raw);
        SecureZeroMemory(raw.data(), raw.size());
        return;
    }

    const std::string raw = cred::field_raw(current.obj, field);
    if (raw.empty()) return;
    state->shown[index] = !state->shown[index];
    if (state->shown[index]) AuditGuiReveal(current, "gui-show", "ok");
    SetText(state->edits[index], state->shown[index] ? W(raw) : L"••••••");
    SetText(state->show_buttons[index],
            state->shown[index] ? cred::ui::locale::Get(L"ui.hide") : cred::ui::locale::Get(L"ui.show"));
}

// 成功复制后清理本地临时秘密；剪贴板副本需按版本另行跟踪，不能误清用户后来的复制。
void CopyField(HWND hwnd, FolderViewState* state, size_t index) {
    cred::FolderFile* file = ActiveFile(state);
    const int row = SelectedCurrentIndex(state);
    if (!file || row < 0 || index >= state->detail_fields.size()) {
        return;
    }
    if (file->current_rows[row].deleted) return;
    const cred::FolderRow& current = file->current_rows[row];
    const std::string& field = state->detail_fields[index];
    if (!IsSecretDetailField(file->contract, field)) {
        CopyFileField(hwnd,current.obj,W(DetailFieldLabel(file->contract,field)),FileFieldCopyValue(file->contract,current.obj,field,&ReferenceSource(state)),false);
        return;
    }
    std::string raw;
    std::string read_error;
    if (!ReadDetailValue(state, current, field, raw, read_error)) {
        AuditGuiReveal(current, "gui-copy", "error");
        MessageBoxW(hwnd, W(read_error).c_str(), cred::ui::locale::Get(L"ui.copy"),
                    MB_OK | MB_ICONERROR);
        return;
    }
    if (raw.empty()) {
        AuditGuiReveal(current, "gui-copy", "missing");
        return;
    }
    CopyFileField(hwnd,current.obj,W(DetailFieldLabel(file->contract,field)),raw,true);
    SecureZeroMemory(raw.data(), raw.size());
}

}  // namespace cred::ui::folder
