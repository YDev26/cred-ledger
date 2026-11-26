// 创建控件→契约投影→选择/消息处理→异步重载后替换快照，是共享主表/详情的呈现层。
// 写入委托控制器或 writer；筛选只读快照，秘密默认掩码；UI 状态归消息线程独占。
#include "pipeline/L2-Common/L2_1-SnapshotQuery.h"
#include "pipeline/L2-Common/L2_3-WorkspaceUi.h"
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L2-Common/L2_3-UiLayers.h"
#include "pipeline/L3_1-Credentials/L4_1_3-FolderUi.h"
#include "pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h"

#include <algorithm>
#include <climits>
#include <cstdlib>
#include <cwctype>
#include <string>
#include <vector>

#include <commctrl.h>
#include <shellapi.h>
#include <windowsx.h>
#include <uxtheme.h>
#include <nlohmann/json.hpp>

#include "pipeline/L2-Common/L2_3-FolderDialogs.h"
#include "pipeline/L2-Common/L2_3-WorkspaceContract.h"
#include "pipeline/L2-Common/L2_3-WorkspaceFields.h"
#include "pipeline/L2-Common/L2_3-WorkspaceSession.h"
#include <ctime>
#include "pipeline/L2-Common/L2_1-FolderRepository.h"
#include "pipeline/L2-Common/L2_3-UiControls.h"
#include "pipeline/L3_1-Credentials/L4_1_3-FolderLayout.h"
#include "pipeline/L3_1-Credentials/L4_1_3-FolderCommands.h"
#include "pipeline/L2-Common/L2_3-AppCommands.h"
#include "pipeline/L2-Common/L2_3-UiTheme.h"
#include "pipeline/L3_1-Credentials/L4_1_2-EntityWrite.h"
#include "pipeline/L2-Common/L2_1-FolderAudit.h"
#include "pipeline/L2-Common/L2_1-NetworkView.h"
#include "pipeline/L2-Common/L2_2-Platform.h"
#include "pipeline/L3_4-Git/L4_4_2-SshKey.h"

#pragma comment(lib, "comctl32.lib")

namespace cred {
namespace ui {
namespace folder {

constexpr wchar_t kFolderClass[] = L"CredLedgerCredFolderView";
constexpr wchar_t kDetailHostClass[] = L"CredLedgerCredDetailHost";
constexpr int kColumnMinWidth = 52;
constexpr int kColumnMaxWidth = 320;
constexpr int kColumnPadding = 24;
constexpr size_t kColumnMeasureCap = 256;



using controls::SetText;
using controls::ReadText;
using controls::AddColumn;
using controls::AddRow;
using controls::ClearList;
using theme::Font;

std::wstring LowerCopy(std::wstring text) {
    std::transform(text.begin(), text.end(), text.begin(), [](wchar_t c) {
        return static_cast<wchar_t>(std::towlower(c));
    });
    return text;
}

cred::FolderFile* ActiveFile(FolderViewState* state) {
    if (!state || state->active_collection <= 0) return nullptr;
    const int index = state->active_collection - 1;
    if (index < 0 || static_cast<size_t>(index) >= state->load.files.size()) {
        return nullptr;
    }
    return &state->load.files[static_cast<size_t>(index)];
}

const cred::FolderFile* ActiveFile(const FolderViewState* state) {
    return ActiveFile(const_cast<FolderViewState*>(state));
}

size_t LiveRowCount(const cred::FolderFile& file, bool permissions) {
    return static_cast<size_t>(std::count_if(
        file.current_rows.begin(), file.current_rows.end(),
        [permissions](const cred::FolderRow& row) { return permissions?row.obj.value("_permission_effective",false):row.obj.value("_git_current",!row.deleted); }));
}

bool IsSecretDetailField(const cred::FileContract& contract,
                         const std::string& field) {
    return field == "ssh_key_content" || ProjectFileFields(BuiltinWorkspaceContract("credential_management"),contract,{field}).front().sensitive;
}

std::string DetailFieldLabel(const cred::FileContract& contract,
                             const std::string& field) {
    if (field == "ssh_key_content") return "私钥内容(Private Key)";
    return cred::wide_to_utf8(FileFieldLabel(contract,field));
}

bool ManagedKeyAvailable(const FolderViewState* state,
                         const cred::FolderRow& row) {
    const cred::FolderFile* file = ActiveFile(state);
    if (!file || file->contract.ssh_key_field.empty()) return false;
    const std::string key =
        cred::field_raw(row.obj, file->contract.ssh_key_field);
    if (key.empty()) return false;
    std::filesystem::path path;
    std::string error;
    return cred::resolve_managed_key_path(state->load.folder, key, path,
                                          error);
}

bool ReadDetailValue(const FolderViewState* state, const cred::FolderRow& row,
                     const std::string& field, std::string& value,
                     std::string& error) {
    value.clear();
    error.clear();
    const cred::FolderFile* file = ActiveFile(state);
    if (!file) {
        error = "没有选中文件";
        return false;
    }
    if (field == "ssh_key_content") {
        const std::string key =
            cred::field_raw(row.obj, file->contract.ssh_key_field);
        if (key.empty()) {
            error = "没有 ssh_key";
            return false;
        }
        return cred::read_managed_key_text(state->load.folder, key, value,
                                           error);
    }
    value = cred::field_raw(row.obj, field);
    return true;
}

std::vector<std::string> ComputeVisibleDetailFields(const cred::FolderFile& file,const cred::FolderRow* current=nullptr) {
    auto fields=cred::derive_detail_fields(file,current);
    // 托管私钥内容是文件适配值，跟随 JSONL 中的路径字段，仍受同一秘密呈现规则约束。
    const auto key=std::find(fields.begin(),fields.end(),file.contract.ssh_key_field);
    if(key!=fields.end())fields.insert(key+1,"ssh_key_content");
    return fields;
}

int SelectedCurrentIndex(const FolderViewState* state) {
    return controls::SelectedRecord(state->table);
}

// 按表头和当前可见内容收紧列宽，并限制在上下限内；`meta` 等长 JSON
// 只会撑到上限，不会把整张表拉出屏幕。
void AutoSizeColumns(FolderViewState* state) {
    if (!state || !state->table) return;
    const cred::FolderFile* file = ActiveFile(state);
    if (!file) return;
    HFONT font = reinterpret_cast<HFONT>(
        SendMessageW(state->table, WM_GETFONT, 0, 0));
    std::vector<int> widths;
    for (size_t i = 0; i < state->visible_fields.size(); ++i) {
        const std::string& field = state->visible_fields[i];
        int width =
            theme::Px(static_cast<int>(theme::MeasureText(FileFieldLabel(file->contract, field),font).cx));
        for (int row_index : state->visible_rows) {
            if (row_index < 0 ||
                static_cast<size_t>(row_index) >= file->current_rows.size()) {
                continue;
            }
            const cred::FolderRow& row =
                file->current_rows[static_cast<size_t>(row_index)];
            std::wstring text =
                FileFieldValue(file->contract, row.obj, field,&ReferenceSource(state));
            if (text.size() > kColumnMeasureCap) {
                text.resize(kColumnMeasureCap);
            }
            width = std::max(width, theme::Px(static_cast<int>(theme::MeasureText(text,font).cx)));
        }
        width = std::clamp(width + theme::Px(kColumnPadding), theme::Px(kColumnMinWidth),
                           theme::Px(kColumnMaxWidth));
        widths.push_back(width);
    }
    if(file->contract.ui.value("fit_columns",false)&&!state->visible_fields.empty()){
        RECT area{};GetClientRect(state->table,&area);const int count=static_cast<int>(state->visible_fields.size()),minimum=theme::Px(kColumnMinWidth),available=area.right-1;
        int total=0;for(const int width:widths)total+=width;
        if(total>available&&available>=count*minimum){const int flexible=total-count*minimum,remaining=available-count*minimum;int used=0;
            for(int i=0;i<count;++i){const int width=i==count-1?available-used:minimum+MulDiv(widths[i]-minimum,remaining,std::max(1,flexible));widths[i]=width;used+=width;}
        }
    }
    // 先在内存中算出最终列宽，避免每次布局都先展开再压缩，造成表头左右晃动。
    bool changed=false;
    for(size_t i=0;i<widths.size();++i)changed|=ListView_GetColumnWidth(state->table,static_cast<int>(i))!=widths[i];
    if(!changed)return;
    const bool redraw=IsWindowVisible(state->table)!=FALSE;
    if(redraw)SendMessageW(state->table,WM_SETREDRAW,FALSE,0);
    for(size_t i=0;i<widths.size();++i)if(ListView_GetColumnWidth(state->table,static_cast<int>(i))!=widths[i])ListView_SetColumnWidth(state->table,static_cast<int>(i),widths[i]);
    if(redraw){SendMessageW(state->table,WM_SETREDRAW,TRUE,0);RedrawWindow(state->table,nullptr,nullptr,RDW_INVALIDATE|RDW_ALLCHILDREN);}
}

bool MatchesFilter(const FolderViewState* state, const cred::FolderFile& file,
                   const nlohmann::json& obj) {
    if (state->filter.empty()) return true;
    const std::wstring needle = LowerCopy(state->filter);
    const std::wstring haystack = W(cred::folder_search_text(file, obj));
    return LowerCopy(haystack).find(needle) != std::wstring::npos;
}

// Clear only the clipboard write this view made. Returns 0 when nothing is
// pending, 1 when cleared, and -1 when the clipboard changed or could not be
// opened. Callers must not report a failed clear as success.
// 清理失败且内容仍属于本页时保留追踪；内容已被替换才放弃，避免误清后来复制的数据。
int ClearClipboard(HWND hwnd, FolderViewState* state, bool update_status) {
    if (!state || state->clipboard_sequence == 0) return 0;
    const unsigned long sequence = state->clipboard_sequence;
    const bool cleared = cred::clipboard_clear_if_sequence(sequence);
    const bool replaced=cred::clipboard_sequence()!=sequence;
    if(cleared||replaced){
        KillTimer(hwnd,kClipboardTimer);state->clipboard_sequence=0;state->clipboard_remaining=0;
    }else{
        // 到期或离开时遇到系统占用，下一个 tick 继续；取消离开后仍能重试。
        state->clipboard_remaining=1;SetTimer(hwnd,kClipboardTimer,1000,nullptr);
    }
    if (update_status) {
        SetText(state->status,
                cleared ? cred::ui::locale::Get(L"ui.clipboard_cleared")
                        : cred::ui::locale::Get(L"ui.clipboard_changed_or_unavailable_not_cleared"));
    }
    return cleared ? 1 : replaced ? 0 : -1;
}


void DestroyDetail(FolderViewState* state) {
    // host 销毁时子控件一起销毁；不要留下悬空 HWND。
    if (state->detail_host) {
        DestroyWindow(state->detail_host);
        state->detail_host = nullptr;
    }
    state->labels.clear();
    state->edits.clear();
    state->show_buttons.clear();
    state->copy_buttons.clear();
    state->shown.clear();
    state->detail_groups.clear();state->group_buttons.clear();state->group_collapsed.clear();
    state->detail_scroll = 0;
    state->detail_content_h = 0;
}

void LayoutDetailChildren(FolderViewState* state) {
    if (!state || !state->detail_host || state->edits.empty() || state->detail_laying_out) return;
    state->detail_laying_out = true;
    RECT rc{};
    GetClientRect(state->detail_host, &rc);
    const int height = std::max(1, static_cast<int>(rc.bottom));
    const int pad = theme::Px(12);
    const int button_w = theme::Px(88);
    const int gap = theme::Px(6);
    controls::ChildLayout layout(state->detail_host);
    const int row_h = theme::Px(108);
    const int resource_h = state->can_resource ? theme::Px(54) : 0;
    state->detail_content_h=pad+resource_h;
    for(size_t g=0;g<state->detail_groups.size();++g){
        if(state->group_buttons[g])state->detail_content_h+=theme::Px(46);
        if(!state->group_collapsed[g])state->detail_content_h+=static_cast<int>(state->detail_groups[g].fields.size())*row_h;
    }
    state->detail_scroll = std::clamp(state->detail_scroll, 0,
                                     std::max(0, state->detail_content_h - height));
    // 滚动条会改变客户区宽度；先确定范围，再按最终宽度布局，避免重入与中间帧。
    SCROLLINFO info{sizeof(info), SIF_RANGE | SIF_PAGE | SIF_POS};
    info.nMax = std::max(0, state->detail_content_h - 1);
    info.nPage = static_cast<UINT>(height);
    info.nPos = state->detail_scroll;
    SetScrollInfo(state->detail_host, SB_VERT, &info, TRUE);
    GetClientRect(state->detail_host, &rc);
    const int width = std::max(1, static_cast<int>(rc.right));
    const int show_x = width - pad - button_w * 2 - gap;
    int y = pad - state->detail_scroll;
    if (state->can_resource) {
        layout.Place(GetDlgItem(state->detail_host, kDetailOpenResources), pad, y,
              width - pad * 2, theme::Px(48));
        y += resource_h;
    }
    for(size_t g=0;g<state->detail_groups.size();++g){
      if(state->group_buttons[g]){layout.Place(state->group_buttons[g],pad,y,width-pad*2,theme::Px(40));y+=theme::Px(46);}
      for(const auto& field:state->detail_groups[g].fields){
        const auto i=static_cast<size_t>(std::find(state->detail_fields.begin(),state->detail_fields.end(),field)-state->detail_fields.begin());
        if(state->group_collapsed[g]){
            for(auto control:{state->labels[i],state->edits[i],state->show_buttons[i],state->copy_buttons[i]})
                layout.Hide(control);
            continue;
        }
        layout.Place(state->labels[i], pad, y, width - pad * 2, theme::Px(44));
        const int copy_x = width - pad - button_w;
        const int edit_w = (state->show_buttons[i] ? show_x : copy_x) - pad - gap;
        layout.Place(state->edits[i], pad, y + theme::Px(48), std::max(theme::Px(40), edit_w), theme::Px(48));
        if (state->show_buttons[i]) {
            layout.Place(state->show_buttons[i], show_x, y + theme::Px(42), button_w, theme::Px(44));
        }
        layout.Place(state->copy_buttons[i], copy_x, y + theme::Px(42), button_w, theme::Px(44));
        y += row_h;
      }
    }
    layout.Apply();
    state->detail_laying_out = false;
}

void ScrollDetail(FolderViewState* state, int position) {
    if (!state || !state->detail_host) return;
    RECT rc{};
    GetClientRect(state->detail_host, &rc);
    const int height = std::max(1, static_cast<int>(rc.bottom));
    const int max_scroll = std::max(0, state->detail_content_h - height);
    const int next = std::min(std::max(0, position), max_scroll);
    if(next==state->detail_scroll)return;
    state->detail_scroll = next;
    LayoutDetailChildren(state);
}

LRESULT CALLBACK DetailHostProc(HWND hwnd, UINT msg, WPARAM wParam,
                                LPARAM lParam) {
    theme::DpiScope dpi(hwnd,msg);
    auto* state = reinterpret_cast<FolderViewState*>(
        GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    switch (msg) {
    case WM_CREATE: {
        auto* created = reinterpret_cast<FolderViewState*>(
            reinterpret_cast<CREATESTRUCTW*>(lParam)->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA,
                          reinterpret_cast<LONG_PTR>(created));
        return 0;
    }
    case theme::DpiChanged:
        if(state&&wParam)state->detail_scroll=MulDiv(state->detail_scroll,static_cast<int>(lParam),static_cast<int>(wParam));
        return 0;
    case WM_SIZE:
        if (state) LayoutDetailChildren(state);
        return 0;
    case WM_ERASEBKGND: {
        RECT rc{};
        GetClientRect(hwnd, &rc);
        FillRect(reinterpret_cast<HDC>(wParam), &rc, theme::SurfaceBrush());
        return 1;
    }
    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLOREDIT:
        return theme::ControlColor(reinterpret_cast<HDC>(wParam), reinterpret_cast<HWND>(lParam));
    case WM_DRAWITEM:
        if (theme::DrawButton(reinterpret_cast<DRAWITEMSTRUCT*>(lParam))) return TRUE;
        break;
    case WM_VSCROLL: {
        if (!state) break;
        SCROLLINFO info{};
        info.cbSize = sizeof(info);
        info.fMask = SIF_ALL;
        GetScrollInfo(hwnd, SB_VERT, &info);
        int position = info.nPos;
        const int page = std::max(1, static_cast<int>(info.nPage));
        switch (LOWORD(wParam)) {
        case SB_TOP: position = 0; break;
        case SB_BOTTOM: position = INT_MAX; break;
        case SB_LINEUP: position -= theme::Px(26); break;
        case SB_LINEDOWN: position += theme::Px(26); break;
        case SB_PAGEUP: position -= page; break;
        case SB_PAGEDOWN: position += page; break;
        case SB_THUMBPOSITION:
        case SB_THUMBTRACK: position = info.nTrackPos; break;
        default: return 0;
        }
        ScrollDetail(state, position);
        return 0;
    }
    case WM_MOUSEWHEEL: {
        if (!state) break;
        const int delta = GET_WHEEL_DELTA_WPARAM(wParam);
        ScrollDetail(state, state->detail_scroll - (delta / WHEEL_DELTA) * theme::Px(78));
        return 0;
    }
    case WM_COMMAND: {
        if(state)for(size_t g=0;g<state->group_buttons.size();++g)if(state->group_buttons[g]&&reinterpret_cast<HWND>(lParam)==state->group_buttons[g]){
            state->group_collapsed[g]=!state->group_collapsed[g];
            SetText(state->group_buttons[g],W(std::string(state->group_collapsed[g]?"▶ ":"▼ ")+state->detail_groups[g].label));
            LayoutDetailChildren(state);return 0;
        }
        HWND parent = GetParent(hwnd);
        if (parent) SendMessageW(parent, WM_COMMAND, wParam, lParam);
        return 0;
    }
    default:
        break;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

void UpdateActionButtons(FolderViewState* state) {
    cred::FolderFile* file = ActiveFile(state);
    const int index = SelectedCurrentIndex(state);
    const bool has_row = file && index >= 0 &&
                         static_cast<size_t>(index) < file->current_rows.size();
    const bool deleted =
        has_row && file->current_rows[index].deleted;
    const bool archived =
        has_row && (file->current_rows[index].op == "archive" ||
                    file->current_rows[index].state == "archived");
    const bool read_only = file && file->contract.read_only_collection;
    const bool permission=state->workspace=="permissions_management";
    const bool proxy=state->workspace=="credential_proxy";
    const bool git=state->workspace=="git_assistant";
    const bool latest=!git||(has_row&&file->current_rows[index].current);
    const bool editable = file && (!read_only||permission||proxy||git) && state->active_collection != 0;
    ShowWindow(state->add, editable ? SW_SHOW : SW_HIDE);
    ShowWindow(state->edit, editable ? SW_SHOW : SW_HIDE);
    if (state->add) EnableWindow(state->add, editable ? TRUE : FALSE);
    if (state->edit) {
        EnableWindow(state->edit, has_row && latest && (permission||(!deleted&&(!read_only||proxy||git))) ? TRUE : FALSE);
    }
    state->can_delete = has_row && latest && !deleted && (!read_only||proxy||git);
    state->can_restore = has_row && latest && (deleted || archived) && (!read_only||proxy||git);
    state->can_history = has_row && (!read_only||proxy||git);
    state->can_network = has_row && !deleted &&
        cred::has_network_info(cred::network_visible_record(file->contract,file->current_rows[index].obj));
    state->can_ai_http = has_row && !deleted && !read_only &&
        file->contract.identity == "ai-binding";
    state->can_service_api = has_row && !deleted && !read_only &&
        file->contract.identity == "service";
    state->can_resource = has_row && !deleted &&
        !cred::resource_links(file->contract, file->current_rows[index].obj).empty();
    ShowWindow(state->history_filter,(permission||git)&&file?SW_SHOW:SW_HIDE);
    ShowWindow(state->scope_filter,git&&file?SW_SHOW:SW_HIDE);
    ShowWindow(state->git_undo,git&&file?SW_SHOW:SW_HIDE);EnableWindow(state->git_undo,state->commands.Last()!=nullptr&&!state->reload.Busy());
    for(auto button:{state->git_preview,state->git_apply,state->git_remove}){ShowWindow(button,git&&file?SW_SHOW:SW_HIDE);EnableWindow(button,git&&has_row&&latest&&!deleted&&file->current_rows[index].obj.value("_git_ready",false));}
    ShowWindow(state->proxy_start,proxy&&file?SW_SHOW:SW_HIDE);
    const auto instance=proxy&&has_row&&state->adapter.runtime?state->adapter.runtime(state->load.folder/file->current_rows[index].file):WorkspaceRunState{};
    const bool running=instance.running,pending=instance.pending;
    SetText(state->proxy_start,locale::Text(pending?L"ui.proxy_toggle_pending":running?L"ui.proxy_toggle_on":L"ui.proxy_toggle_off"));
    SetPropW(state->proxy_start,L"CredToggleOn",reinterpret_cast<HANDLE>(static_cast<INT_PTR>(running)));
    EnableWindow(state->proxy_start,proxy&&has_row&&!deleted&&latest&&!pending&&(!running||instance.owned));
    SetText(state->edit,WorkspaceActionFor(BuiltinWorkspaceContract("credential_management"),"credential.edit").label.Text());
    if (state->detail_host) {
        HWND resources = GetDlgItem(state->detail_host, kDetailOpenResources);
        ShowWindow(resources, state->can_resource ? SW_SHOW : SW_HIDE);
        EnableWindow(resources, state->can_resource);
    }
}

void RebuildDetail(FolderViewState* state,const cred::FolderRow* current=nullptr);

// 选中对象用于显示，字段显隐和引用不改变资料修订或 grant。
void ShowDetail(FolderViewState* state, int current_index) {
    cred::FolderFile* file = ActiveFile(state);
    if (!file || current_index < 0 ||
        static_cast<size_t>(current_index) >= file->current_rows.size()) {
        return;
    }
    const cred::FolderRow& current = file->current_rows[current_index];
    const nlohmann::json& obj = current.obj;
    const auto fields=ComputeVisibleDetailFields(*file,&current);
    const auto groups=cred::folder_field_groups(file->contract,fields,&obj);
    bool different=fields!=state->detail_fields||groups.size()!=state->detail_groups.size();
    for(size_t i=0;!different&&i<groups.size();++i)different=groups[i].id!=state->detail_groups[i].id||groups[i].fields!=state->detail_groups[i].fields||groups[i].collapsed!=state->detail_groups[i].collapsed;
    if(different){state->detail_fields=fields;RebuildDetail(state,&current);LayoutFolder(GetParent(state->table),state);}
    for (size_t i = 0; i < state->edits.size(); ++i) {
        const std::string& field = state->detail_fields[i];
        if (IsSecretDetailField(file->contract, field)) {
            bool usable = false;
            bool has_value = false;
            if (field == "ssh_key_content") {
                const std::string key =
                    cred::field_raw(obj, file->contract.ssh_key_field);
                has_value = !key.empty();
                usable = has_value && !current.deleted &&
                         ManagedKeyAvailable(state, current);
            } else {
                has_value = !cred::field_raw(obj, field).empty();
                usable = has_value && !current.deleted;
            }
            state->shown[i] = false;
            if (!has_value) {
                SetText(state->edits[i], cred::ui::locale::Get(L"ui.empty"));
            } else if (usable) {
                SetText(state->edits[i], L"••••••");
            } else {
                SetText(state->edits[i], cred::ui::locale::Get(L"ui.unreadable"));
            }
            SetText(state->show_buttons[i], cred::ui::locale::Get(L"ui.show"));
            EnableWindow(state->show_buttons[i], usable ? TRUE : FALSE);
            EnableWindow(state->copy_buttons[i], usable ? TRUE : FALSE);
        } else {
            SetText(state->edits[i],FileFieldValue(file->contract,obj,field,&ReferenceSource(state)));
            EnableWindow(state->copy_buttons[i],
                         !current.deleted && !FileFieldCopyValue(file->contract,obj,field,&ReferenceSource(state)).empty());
            if (field == "network" && state->show_buttons[i]) {
                EnableWindow(state->show_buttons[i],
                             !current.deleted && cred::has_network_info(cred::network_visible_record(file->contract,obj)));
            }else if(cred::field_is_web_link(file->contract,field)&&state->show_buttons[i]){
                EnableWindow(state->show_buttons[i],!current.deleted&&!cred::field_web_url(file->contract,obj,field).empty());
            }else if(state->show_buttons[i]){
                EnableWindow(state->show_buttons[i],!current.deleted&&!FileFieldReferences(file->contract,obj,field,ReferenceSource(state)).empty());
            }
        }
    }
    const std::string account =
        file->contract.account_field.empty()
            ? std::string()
            : cred::field_raw(obj, file->contract.account_field);
    const std::string platform =
        file->contract.platform_field.empty()
            ? std::string()
            : cred::field_raw(obj, file->contract.platform_field);
    std::wstring status = cred::ui::locale::Get(L"ui.selected") + W(account);
    if (!platform.empty()) status += L" / " + W(platform);
    if (current.deleted) status += cred::ui::locale::Get(L"ui.deleted");
    SetText(state->status, status);
    std::wstring detail_name = W(account.empty() ? cred::field_raw(obj, "id") : account);
    SetText(state->detail_title, detail_name.empty() ? cred::ui::locale::Get(L"ui.record_details") : detail_name);
    // 切换选中行时回到详情顶部，避免上次滚动位置让用户看不到新行。
    state->detail_scroll = 0;
    UpdateActionButtons(state);
    LayoutDetailChildren(state);
}

// 显式映射视觉行与 current_rows；筛选/排序后不可直接用视觉下标修改资料。
void PopulateTable(FolderViewState* state, int preferred_current = -1) {
    cred::FolderFile* file = ActiveFile(state);
    if (!file || !state->table) return;
    state->populating_table = true;
    state->visible_rows.clear();
    std::vector<controls::RecordListRow> rows;
    for (const int i : cred::query_folder_rows(*file, {state->show_deleted})) {
        const cred::FolderRow& current = file->current_rows[i];
        const nlohmann::json& obj = current.obj;
        if(state->adapter.visible&&!state->adapter.visible(current,{state->show_deleted,state->git_scope}))continue;
        if (!MatchesFilter(state, *file, obj)) continue;
        state->visible_rows.push_back(static_cast<int>(i));
        std::vector<std::wstring> cells;
        for (const std::string& field : state->visible_fields) {
            cells.push_back(FileFieldValue(file->contract, obj, field,&ReferenceSource(state)));
        }
        rows.push_back({static_cast<int>(i),std::move(cells)});
    }
    const auto preferred = std::find(state->visible_rows.begin(), state->visible_rows.end(), preferred_current);
    const int selected = rows.empty() ? -1 : preferred == state->visible_rows.end() ? rows.front().identity : preferred_current;
    controls::RenderRecordList(state->table, rows, selected);
    state->populating_table = false;
    SetText(state->results, cred::ui::locale::Get(L"ui.records") + std::to_wstring(state->visible_rows.size()) +
            L" / " + std::to_wstring(file->current_rows.size()));
    ShowWindow(state->detail_host, state->visible_rows.empty() ? SW_HIDE : SW_SHOW);
    if (state->visible_rows.empty()) {
        for (size_t i = 0; i < state->edits.size(); ++i) {
            SetText(state->edits[i], L"");
            state->shown[i] = false;
            if (state->show_buttons[i]) {
                EnableWindow(state->show_buttons[i], FALSE);
            }
            EnableWindow(state->copy_buttons[i], FALSE);
        }
        SetText(state->detail_title, cred::ui::locale::Get(L"ui.no_selection"));
        InvalidateRect(GetParent(state->table), nullptr, TRUE);
        AutoSizeColumns(state);
        SetText(state->status, cred::ui::locale::Get(L"ui.no_matches"));
        UpdateActionButtons(state);
        return;
    }
    ShowDetail(state, selected);
    AutoSizeColumns(state);
}

void RebuildColumns(FolderViewState* state) {
    HWND header = ListView_GetHeader(state->table);
    if (header) {
        while (Header_GetItemCount(header) > 0) {
            SendMessageW(state->table, LVM_DELETECOLUMN, 0, 0);
        }
    }
    const cred::FolderFile* file = ActiveFile(state);
    for (size_t i = 0; i < state->visible_fields.size(); ++i) {
        const std::string& field = state->visible_fields[i];
        AddColumn(state->table, static_cast<int>(i), kColumnMinWidth,
                  file ? FileFieldLabel(file->contract, field) : W(field));
    }
}

void RebuildDetail(FolderViewState* state,const cred::FolderRow* current) {
    DestroyDetail(state);
    const cred::FolderFile* file = ActiveFile(state);
    if (!file) return;
    const HINSTANCE instance = GetModuleHandleW(nullptr);
    HWND parent = state->table ? GetParent(state->table) : nullptr;
    if (!parent) return;
    state->detail_host = CreateWindowExW(
        WS_EX_CONTROLPARENT, kDetailHostClass, cred::ui::locale::Get(L"ui.record_details"),
        WS_CHILD | WS_VISIBLE | WS_VSCROLL | WS_CLIPCHILDREN |
            WS_CLIPSIBLINGS,
        0, 0,
        0, 0, parent,
        reinterpret_cast<HMENU>(static_cast<INT_PTR>(kDetailHostBase)), instance,
        state);
    if (!state->detail_host) return;
    const HFONT font = theme::Body();
    const DWORD static_style = WS_CHILD | WS_VISIBLE | SS_LEFT;
    const DWORD button_style = WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON;
    const int count = static_cast<int>(state->detail_fields.size());
    state->labels.assign(count, nullptr);
    state->edits.assign(count, nullptr);
    state->show_buttons.assign(count, nullptr);
    state->copy_buttons.assign(count, nullptr);
    state->shown.assign(count, false);
    controls::Button(state->detail_host, kDetailOpenResources, cred::ui::locale::Get(L"ui.website_ssh_host_actions"));
    state->detail_groups=cred::folder_field_groups(file->contract,state->detail_fields,current?&current->obj:nullptr);
    for(const auto& group:state->detail_groups){
        state->group_collapsed.push_back(group.collapsed);
        state->group_buttons.push_back(group.label.empty()?nullptr:controls::Button(state->detail_host,0,W(std::string(group.collapsed?"▶ ":"▼ ")+group.label)));
    }
    for (int i = 0; i < count; ++i) {
        const std::string& field = state->detail_fields[i];
        const bool secret = IsSecretDetailField(file->contract, field);
        state->labels[i] = CreateWindowExW(
            0, L"STATIC",
            W(DetailFieldLabel(file->contract, field)).c_str(), static_style, 0,
            0, 0, 0,
            state->detail_host,
            reinterpret_cast<HMENU>(static_cast<INT_PTR>(i<64?kDetailLabelBase+i:20000+i*4)),
            instance, nullptr);
        state->edits[i] = CreateWindowExW(
            0, L"EDIT", L"",
            WS_CHILD | WS_VISIBLE | WS_TABSTOP | WS_BORDER | ES_READONLY | ES_AUTOHSCROLL,
            0, 0, 0, 0, state->detail_host,
            reinterpret_cast<HMENU>(static_cast<INT_PTR>(i<64?kDetailEditBase+i:20001+i*4)),
            instance, nullptr);
        Font(state->labels[i], font);
        Font(state->edits[i], font);
        SendMessageW(state->edits[i], EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN, MAKELPARAM(theme::Px(6), theme::Px(6)));
        if (secret || field == "network" || cred::folder_field_reference(file->contract,field) || cred::field_is_web_link(file->contract,field)) {
            state->show_buttons[i] = CreateWindowExW(
                0, L"BUTTON", secret ? cred::ui::locale::Get(L"ui.show") : cred::ui::locale::Get(cred::field_is_web_link(file->contract,field)?L"ui.open_link":field=="network"?L"ui.view_network":L"ui.view_reference"), button_style, 0, 0, 0, 0,
                state->detail_host,
                reinterpret_cast<HMENU>(
                    static_cast<INT_PTR>(i<64?kDetailShowBase+i:20002+i*4)),
                instance, nullptr);
            theme::Button(state->show_buttons[i]);
        }
        state->copy_buttons[i] = CreateWindowExW(
                0, L"BUTTON", cred::ui::locale::Get(L"ui.copy"), button_style, 0, 0, 0, 0,
                state->detail_host,
                reinterpret_cast<HMENU>(
                    static_cast<INT_PTR>(i<64?kDetailCopyBase+i:20003+i*4)),
                instance, nullptr);
        theme::Button(state->copy_buttons[i]);
    }
}

std::vector<int> CollectionIndices(const FolderViewState* state) {
    std::vector<int> indices;
    for(const auto& requested:state->collections)for(size_t i=0;i<state->load.files.size();++i)
        if((requested=="*"||requested==state->load.files[i].contract.file)&&
           std::find(indices.begin(),indices.end(),static_cast<int>(i))==indices.end())indices.push_back(static_cast<int>(i));
    if(state->workspace=="credential_management")std::stable_sort(indices.begin(),indices.end(),[&](int a,int b){return state->load.files[a].contract.file<state->load.files[b].contract.file;});
    return indices;
}

void ShowOverview(FolderViewState* state) {
    ClearList(state->overview);
    int row = 0;
    for (const int index : state->overview_files) {
        const auto& file=state->load.files[index];
        AddRow(state->overview, row++, {state->workspace!="credential_management"?W(file.contract.label):W(file.contract.file), W(file.contract.label),
            std::to_wstring(LiveRowCount(file,state->workspace=="permissions_management")), std::to_wstring(file.all_rows.size())});
    }
    std::wstring status = cred::ui::locale::Get(L"ui.double_click_or_press_enter_to_open_a_collection");
    std::wstring warnings = cred::ui::locale::Get(L"ui.warnings");
    for (const std::string& warning : state->load.warnings) warnings += W(warning) + L"\r\n";
    SetText(state->warnings, warnings);
    if (!state->load.warnings.empty()) status = std::to_wstring(state->load.warnings.size()) + cred::ui::locale::Get(L"ui.warnings_see_details_below");
    SetText(state->status, status);
}

void ActivateCollection(HWND hwnd, FolderViewState* state, int tab) {
    if (tab < 0 || static_cast<size_t>(tab) > state->load.files.size()) tab = 0;
    state->overview_files=CollectionIndices(state);
    state->active_collection = tab;
    const std::string object=tab>0?state->load.files[tab-1].contract.file:std::string{};
    SendMessageW(GetParent(hwnd),kWorkspaceObject,reinterpret_cast<WPARAM>(hwnd),reinterpret_cast<LPARAM>(&object));
    DestroyDetail(state);
    const bool overview = tab == 0;
    ShowWindow(state->overview, overview ? SW_SHOW : SW_HIDE);
    ShowWindow(state->warnings, overview && !state->load.warnings.empty() ? SW_SHOW : SW_HIDE);
    for (HWND control :
         {state->search, state->table, state->add, state->edit, state->more,
          state->results, state->detail_title}) {
        if (control) ShowWindow(control, overview ? SW_HIDE : SW_SHOW);
    }
    state->filter.clear();
    state->updating_search = true;
    SetText(state->search, L"");
    state->updating_search = false;
    SetText(state->title, overview ? cred::ui::locale::Get(L"ui.workspace_overview") : FolderCollectionLabel(hwnd,state->load.files[tab - 1].contract.file));
    SetText(state->path, overview ? L"" : W(state->load.files[tab - 1].contract.label));
    ShowWindow(state->tool, state->workspace == "credential_management" ? SW_HIDE : SW_SHOW);
    if (overview) {
        ShowWindow(state->history_filter,SW_HIDE);
        ShowWindow(state->scope_filter,SW_HIDE);
        for(auto button:{state->git_undo,state->git_preview,state->git_apply,state->git_remove})ShowWindow(button,SW_HIDE);
        ShowWindow(state->proxy_start,SW_HIDE);
        ShowWindow(state->add, SW_HIDE);ShowWindow(state->edit, SW_HIDE);
        ShowOverview(state);
        LayoutFolder(hwnd, state);
        return;
    }
    const cred::FolderFile* file = ActiveFile(state);
    if (!file) return;
    state->visible_fields = cred::derive_table_fields(*file);
    state->detail_fields = ComputeVisibleDetailFields(*file);
    RebuildColumns(state);
    RebuildDetail(state);
    PopulateTable(state);
    LayoutFolder(hwnd, state);
}

LRESULT CALLBACK CollectionListProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp,
                                    UINT_PTR id, DWORD_PTR) {
    if (msg == WM_GETDLGCODE && wp == VK_RETURN)
        return DefSubclassProc(hwnd, msg, wp, lp) | DLGC_WANTMESSAGE;
    if (msg == WM_NCDESTROY) RemoveWindowSubclass(hwnd, CollectionListProc, id);
    return DefSubclassProc(hwnd, msg, wp, lp);
}

void CreateControls(HWND hwnd, FolderViewState* state) {
    static bool detail_class_registered = false;
    if (!detail_class_registered) {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = DetailHostProc;
        wc.hInstance = GetModuleHandleW(nullptr);
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.hbrBackground =
            reinterpret_cast<HBRUSH>(static_cast<INT_PTR>(COLOR_WINDOW + 1));
        wc.lpszClassName = kDetailHostClass;
        RegisterClassExW(&wc);
        detail_class_registered = true;
    }
    state->overview = controls::RecordList(hwnd,kFolderOverview,LVS_SHOWSELALWAYS,LVS_EX_LABELTIP);
    SetText(state->overview,cred::ui::locale::Get(L"ui.collections"));
    state->search = controls::Create(hwnd, L"EDIT", L"", kFolderSearch,
        WS_VISIBLE | WS_TABSTOP | WS_BORDER | ES_AUTOHSCROLL);
    state->table = controls::RecordList(hwnd,kFolderTable,LVS_SHOWSELALWAYS,LVS_EX_LABELTIP);
    SetText(state->table,cred::ui::locale::Get(L"ui.records_3ca862f4"));
    state->status = controls::Label(hwnd, kFolderStatus, L"", SS_ENDELLIPSIS);
    state->add = controls::Button(hwnd, kFolderAdd, cred::ui::locale::Get(L"ui.add"), true);
    state->edit = controls::Button(hwnd,kFolderEdit,WorkspaceActionFor(BuiltinWorkspaceContract("credential_management"),"credential.edit").label.Text());
    state->more = controls::Button(hwnd, kFolderMore, cred::ui::locale::Get(L"ui.more"));
    state->history_filter=controls::Button(hwnd,kFolderShowHistory,locale::Text(L"ui.permissions_show_history"));
    ShowWindow(state->history_filter,SW_HIDE);
    state->scope_filter=controls::Create(hwnd,L"COMBOBOX",L"",kFolderGitScope,WS_TABSTOP|CBS_DROPDOWNLIST|WS_VSCROLL);
    controls::SetChoices(state->scope_filter,{locale::Text(L"ui.git_scope_all"),locale::Text(L"ui.git_user_global"),locale::Text(L"ui.git_single_repository")},0);
    ShowWindow(state->scope_filter,SW_HIDE);
    state->git_undo=controls::Button(hwnd,kFolderUndo,locale::Text(L"ui.git_undo"));
    state->git_preview=controls::Button(hwnd,kFolderGitPreview,WorkspaceActionFor(BuiltinWorkspaceContract("git_assistant"),"git.preview").label.Text());
    state->git_apply=controls::Button(hwnd,kFolderGitApply,WorkspaceActionFor(BuiltinWorkspaceContract("git_assistant"),"git.apply").label.Text());
    state->git_remove=controls::Button(hwnd,kFolderGitRemove,WorkspaceActionFor(BuiltinWorkspaceContract("git_assistant"),"git.remove").label.Text());
    for(auto button:{state->git_undo,state->git_preview,state->git_apply,state->git_remove})ShowWindow(button,SW_HIDE);
    state->proxy_start=controls::Button(hwnd,kFolderProxyStart,WorkspaceActionFor(BuiltinWorkspaceContract("credential_proxy"),"proxy.start").label.Text());
    ShowWindow(state->proxy_start,SW_HIDE);
    state->tool = controls::Button(hwnd, kFolderTool, locale::Text(L"ui.tools"), true);
    state->title = controls::Label(hwnd, kFolderTitle, L"", SS_ENDELLIPSIS);
    state->path = controls::Label(hwnd, kFolderPath, L"", SS_PATHELLIPSIS);
    state->results = controls::Label(hwnd, kFolderResults);
    state->detail_title = controls::Label(hwnd, kFolderDetailTitle, L"", SS_ENDELLIPSIS);
    state->warnings = controls::Create(hwnd, L"EDIT", cred::ui::locale::Get(L"ui.warnings_34de4bfb"), 0,
        WS_TABSTOP | WS_VSCROLL | ES_MULTILINE | ES_READONLY);
    state->row_height = ImageList_Create(1, theme::Px(36), ILC_COLOR32, 1, 1);
    for (HWND list : {state->table, state->overview}) {
        ListView_SetBkColor(list, theme::Surface);
        ListView_SetTextBkColor(list, CLR_NONE);
        ListView_SetTextColor(list, theme::Ink);
        SetWindowTheme(list, L"Explorer", nullptr);
        ListView_SetImageList(list, state->row_height, LVSIL_SMALL);
    }
    AddColumn(state->overview, 0, theme::Px(300), cred::ui::locale::Get(L"ui.file"));
    AddColumn(state->overview, 1, theme::Px(180), cred::ui::locale::Get(L"ui.label"));
    AddColumn(state->overview, 2, theme::Px(160), cred::ui::locale::Get(L"ui.active"));
    AddColumn(state->overview, 3, theme::Px(160), cred::ui::locale::Get(L"ui.history"));
    SetWindowSubclass(state->overview, CollectionListProc, 1, 0);
    SendMessageW(state->search, EM_SETCUEBANNER, TRUE, reinterpret_cast<LPARAM>(cred::ui::locale::Get(L"ui.search_records")));
    SendMessageW(state->search, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN, MAKELPARAM(theme::Px(10), theme::Px(10)));
    Font(state->title, theme::Heading());
    Font(state->path, theme::Small());
    Font(state->status, theme::Small());
    Font(state->detail_title, theme::Strong());
    for (HWND list : {state->table, state->overview}) {
        if (HWND header = ListView_GetHeader(list)) Font(header, theme::Strong());
    }

    ActivateCollection(hwnd, state, 0);
}

// 后台 lambda 按值捕获路径和标志，不捕获 state/窗口，避免页面销毁后悬空访问。
void ReloadFolder(FolderViewState* state, std::string file_name,
                  const std::string& key, bool quiet) {
    if(state->reload.Busy()) { state->invalidated=true; return; }
    const auto path=state->load.folder;
    const auto source=state->adapter.source;const auto project=state->adapter.project;
    if(!state->reload.Start([path,source,project]() -> cred::Result<FolderReadSnapshot> {
        auto result=cred::CredFolderRepository(path).Load();
        if(!result)return result.error();
        cred::FolderLoad catalog;
        if(project){
            catalog=source.empty()?cred::FolderLoad{}:cred::load_folder(source);
            project(*result,catalog);
        }
        return FolderReadSnapshot{std::move(*result),std::move(catalog)};
    })) {
        SetText(state->status,locale::Text(L"ui.cannot_start_background_read"));return;
    }
    state->invalidated=false;
    state->reload_file=std::move(file_name);state->reload_key=key;
    state->quiet_reload=quiet;
    if(!quiet){
        state->reload_status=ReadText(state->status);
        EnableWindow(state->search,FALSE);
        EnableWindow(state->add,FALSE);EnableWindow(state->edit,FALSE);
        SetText(state->status,locale::Text(L"ui.reading_in_background"));
    }
}

// 失败保留旧视图；相同内容避免重建，成功变化后按稳定 key 恢复选择。
void PollReload(FolderViewState* state) {
    auto completed=state->reload.Take();
    if(!completed) return;
    if(!state->quiet_reload)EnableWindow(state->search,TRUE);
    if (!*completed) {
        SetText(state->status,locale::Text(L"ui.reload_failed_current_view_retained")+W(completed->error().message));
        UpdateActionButtons(state);
        return;
    }
    auto* load=&(**completed).load;
    state->references=std::move((**completed).references);
    if(state->adapter.present)state->adapter.present(*load);
    if(cred::same_folder_snapshot(state->load,*load)){
        if(!state->quiet_reload){SetText(state->status,state->reload_status);UpdateActionButtons(state);}
        return;
    }
    const std::wstring saved_filter = state->filter;
    if(state->quiet_reload){
        const auto* selected=ActiveFile(state);const int index=SelectedCurrentIndex(state);
        state->reload_file=selected?selected->contract.file:std::string();
        state->reload_key=selected&&index>=0&&static_cast<size_t>(index)<selected->current_rows.size()?selected->current_rows[index].key:std::string();
    }
    state->load = std::move(*load);
    const auto view=GetParent(state->table);
    if(!SelectFolderCollection(view,state->reload_file))SelectFolderCollection(view,{});
    if (state->active_collection > 0) {
        state->filter = saved_filter;
        state->updating_search = true;
        SetText(state->search, saved_filter);
        state->updating_search = false;
        int preferred = -1;
        cred::FolderFile* file = ActiveFile(state);
        if (file && !state->reload_key.empty()) {
            for (size_t i = 0; i < file->current_rows.size(); ++i) {
                if (file->current_rows[i].key == state->reload_key) {
                    preferred = static_cast<int>(i);
                    break;
                }
            }
        }
        PopulateTable(state, preferred);
        UpdateActionButtons(state);
    }
}

LRESULT CALLBACK FolderProc(HWND hwnd, UINT msg, WPARAM wParam,
                            LPARAM lParam) {
    theme::DpiScope dpi(hwnd,msg);
    auto* state = reinterpret_cast<FolderViewState*>(
        GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    switch (msg) {
    case kWorkspaceRefresh:if(state&&state->workspace=="credential_proxy"){
        const auto row=CurrentFolderRow(hwnd);const auto instance=row&&state->adapter.runtime?state->adapter.runtime(state->load.folder/row->file):WorkspaceRunState{};
        const bool running=instance.running,pending=instance.pending;
        const auto label=locale::Text(pending?L"ui.proxy_toggle_pending":running?L"ui.proxy_toggle_on":L"ui.proxy_toggle_off");
        if(ReadText(state->proxy_start)!=label)UpdateActionButtons(state);
    }return 0;
    case WM_ERASEBKGND: return 1;
    case WM_PAINT: {
        PAINTSTRUCT ps{}; HDC dc = BeginPaint(hwnd, &ps);
        if (state) PaintFolder(hwnd, state, dc);
        EndPaint(hwnd, &ps); return 0;
    }
    case WM_PRINTCLIENT:
        if (state) PaintFolder(hwnd, state, reinterpret_cast<HDC>(wParam));
        return 0;
    case WM_CTLCOLOREDIT:
        return theme::ControlColor(reinterpret_cast<HDC>(wParam), reinterpret_cast<HWND>(lParam));
    case WM_CTLCOLORSTATIC: {
        HDC dc = reinterpret_cast<HDC>(wParam);
        HWND control = reinterpret_cast<HWND>(lParam);
        if (state && control == state->detail_title)
            return theme::ControlColor(dc, control);
        SetBkMode(dc, TRANSPARENT);
        SetTextColor(dc, state && control == state->title ? theme::Ink : theme::Muted);
        return reinterpret_cast<LRESULT>(theme::BackgroundBrush());
    }
    case WM_DRAWITEM: {
        auto* item = reinterpret_cast<DRAWITEMSTRUCT*>(lParam);
        if(item&&item->CtlID==kFolderProxyStart)return controls::DrawToggle(item,GetPropW(item->hwndItem,L"CredToggleOn")!=nullptr);
        if (theme::DrawButton(item)) return TRUE;
        break;
    }
    case WM_CREATE: {
        auto* created = reinterpret_cast<FolderViewState*>(
            reinterpret_cast<CREATESTRUCTW*>(lParam)->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA,
                          reinterpret_cast<LONG_PTR>(created));
        state = created;
        CreateControls(hwnd, state);
        state->changes=cred::Changes().Subscribe([state](cred::ChangeKind kind){
            if(kind==cred::ChangeKind::Folder) state->invalidated=true;
        });
        SetTimer(hwnd,kReadTimer,75,nullptr);
        return 0;
    }
    case theme::DpiChanged:
        if(state) {
            // The image list is shared by table/overview, so resize it once.
            if(state->row_height)ImageList_SetIconSize(state->row_height,1,theme::Px(36));
            for(const auto list:{state->table,state->overview})ListView_SetImageList(list,state->row_height,LVSIL_SMALL);
        }return 0;
    case WM_SIZE:
        if (state) LayoutFolder(hwnd, state);
        return 0;
    case kFolderReloadMessage:
        if (state) {
            cred::FolderFile* file = ActiveFile(state);
            std::string file_name = file ? file->contract.file : "";
            std::string key;
            const int index = SelectedCurrentIndex(state);
            if (file && index >= 0 &&
                static_cast<size_t>(index) < file->current_rows.size()) {
                key = file->current_rows[index].key;
            }
            ReloadFolder(state, file_name, key,wParam!=0);
        }
        return 0;
    case WM_TIMER:
        if(state&&wParam==3&&state->workspace!="credential_management"&&!state->reload.Busy()&&IsWindowEnabled(GetAncestor(hwnd,GA_ROOT))&&ToolLayer::Depth()==0)
            SendMessageW(hwnd,kFolderReloadMessage,1,0);
        if(state&&wParam==kReadTimer&&!theme::DpiUpdating(hwnd)&&IsWindowEnabled(hwnd)&&
           IsWindowEnabled(GetAncestor(hwnd,GA_ROOT))&&ToolLayer::Depth()==0) {
            cred::Changes().Dispatch();
            PollReload(state);
            if(state->invalidated&&!state->reload.Busy())
                SendMessageW(hwnd,kFolderReloadMessage,0,0);
        }
        if (state && wParam == kClipboardTimer) {
            if (state->clipboard_remaining > 0) --state->clipboard_remaining;
            if (state->clipboard_remaining <= 0) {
                ClearClipboard(hwnd, state, true);
            } else {
                SetText(state->status,
                        cred::ui::locale::Get(L"ui.clipboard_clears_in") +
                            std::to_wstring(state->clipboard_remaining) +
                            cred::ui::locale::Get(L"ui.seconds"));
            }
        }
        return 0;
    case kFolderClearClipboardMessage:
        return static_cast<LRESULT>(ClearClipboard(hwnd, state, false));
    case WM_NOTIFY: {
        auto* header = reinterpret_cast<NMHDR*>(lParam);
        if (state && header && header->hwndFrom == state->table && header->code == LVN_GETEMPTYMARKUP) {
            auto* markup = reinterpret_cast<NMLVEMPTYMARKUP*>(lParam);
            markup->dwFlags = EMF_CENTERED;
            wcscpy_s(markup->szMarkup, state->filter.empty() ? cred::ui::locale::Get(L"ui.no_records_yet_use_add_to_create_a_record") :
                cred::ui::locale::Get(L"ui.no_matching_records_try_another_search"));
            return TRUE;
        }
        if (state && header && (header->hwndFrom == state->table || header->hwndFrom == state->overview) && header->code == NM_CUSTOMDRAW) {
            auto* draw = reinterpret_cast<NMLVCUSTOMDRAW*>(lParam);
            if (draw->nmcd.dwDrawStage == CDDS_PREPAINT) return CDRF_NOTIFYITEMDRAW;
            if (draw->nmcd.dwDrawStage == CDDS_ITEMPREPAINT) {
                draw->clrText = theme::Ink;
                draw->clrTextBk = draw->nmcd.dwItemSpec % 2 ? RGB(247, 250, 252) : theme::Surface;
                return CDRF_NEWFONT;
            }
        } else if (state && header && header->hwndFrom == state->overview &&
                   (header->code == NM_DBLCLK || header->code == LVN_KEYDOWN)) {
            if (header->code == LVN_KEYDOWN && reinterpret_cast<NMLVKEYDOWN*>(lParam)->wVKey != VK_RETURN) return 0;
            const int row = ListView_GetNextItem(state->overview, -1, LVNI_SELECTED);
            if (row >= 0 && static_cast<size_t>(row)<state->overview_files.size())ActivateCollection(hwnd,state,state->overview_files[row]+1);
        } else if (state && !state->populating_table && header && header->hwndFrom == state->table &&
                   header->code == LVN_ITEMCHANGED) {
            const int row = SelectedCurrentIndex(state);
            if (row >= 0) ShowDetail(state, row);
        }
        return 0;
    }
    case WM_COMMAND:
        if (!state) break;
        if (LOWORD(wParam) == kFolderSearch &&
            HIWORD(wParam) == EN_CHANGE && !state->updating_search) {
            state->filter = ReadText(state->search);
            PopulateTable(state, SelectedCurrentIndex(state));
            return 0;
        }
        switch (LOWORD(wParam)) {
        case kFolderGitPreview:case kFolderGitApply:case kFolderGitRemove:
            SendMessageW(GetAncestor(hwnd,GA_ROOT),kWorkspaceTool,LOWORD(wParam)-kFolderGitPreview+1,0);return 0;
        case kFolderGitScope:
            if(HIWORD(wParam)==CBN_SELCHANGE){state->git_scope=static_cast<int>(SendMessageW(state->scope_filter,CB_GETCURSEL,0,0));PopulateTable(state,SelectedCurrentIndex(state));}return 0;
        case kFolderProxyStart:
            SendMessageW(GetAncestor(hwnd,GA_ROOT),kWorkspaceProxyCommand,!GetPropW(state->proxy_start,L"CredToggleOn"),0);return 0;
        case kFolderShowHistory:
            state->show_deleted=!state->show_deleted;
            SetText(state->history_filter,(state->show_deleted?L"✓ ":L"")+locale::Text(L"ui.permissions_show_history"));
            PopulateTable(state,SelectedCurrentIndex(state));LayoutFolder(hwnd,state);return 0;
        case kFolderTool:
            PostMessageW(GetAncestor(hwnd,GA_ROOT),kWorkspaceTool,0,0);
            return 0;
        case kFolderMore: {
            if(state->workspace=="credential_proxy"){
                const UINT command=controls::PopupMenu(hwnd,state->more,{
                    {kFolderTool,locale::Text(L"ui.tools")},{kFolderHistory,locale::Text(L"ui.history"),state->can_history},
                    {kFolderDelete,locale::Text(L"ui.delete"),state->can_delete},{kFolderRestore,locale::Text(L"ui.restore"),state->can_restore},
                    {kFolderShowDeleted,locale::Text(L"ui.show_deleted"),true,state->show_deleted},
                    {kFolderRaw,locale::Text(L"ui.raw_text"),SelectedCurrentIndex(state)>=0},{kFolderReload,locale::Text(L"ui.reload")}});
                if(command)PostMessageW(hwnd,WM_COMMAND,command,0);return 0;
            }
            if(state->workspace=="permissions_management"){
                const UINT command=controls::PopupMenu(hwnd,state->more,{
                    {kFolderEdit,locale::Text(L"ui.manage_this_binding_s_permissions"),SelectedCurrentIndex(state)>=0},
                    {kFolderReload,locale::Text(L"ui.reload")},{kFolderRaw,locale::Text(L"ui.raw_text")}});
                if(command)PostMessageW(hwnd,WM_COMMAND,command,0);return 0;
            }
            const UINT command = controls::PopupMenu(hwnd, state->more, {
                {kFolderHistory, cred::ui::locale::Get(L"ui.history"), state->can_history},
                {kFolderNetwork, cred::ui::locale::Get(L"ui.network"), state->can_network},
                {kFolderResource, cred::ui::locale::Get(L"ui.website_ssh_host_actions"), state->can_resource},
                {kFolderAiHttpAccess, cred::ui::locale::Get(L"ui.manage_this_binding_s_permissions"), state->can_ai_http},
                {kFolderServiceApi, cred::ui::locale::Get(L"ui.configure_api"), state->can_service_api},
                {0, L""},
                {kFolderRestore, cred::ui::locale::Get(L"ui.restore"), state->can_restore},
                {kFolderDelete, cred::ui::locale::Get(L"ui.delete"), state->can_delete},
                {kFolderUndo,locale::Text(L"ui.undo_metadata_edit_f4100b9e"),state->commands.Last()!=nullptr&&!state->reload.Busy()},
                {0, L""},
                {kFolderShowDeleted, cred::ui::locale::Get(L"ui.show_deleted"), true, state->show_deleted},
                {kFolderReload, cred::ui::locale::Get(L"ui.reload")},
                {kFolderRaw, cred::ui::locale::Get(L"ui.raw_text")},
            });
            if (command) PostMessageW(hwnd, WM_COMMAND, MAKEWPARAM(command, 0), 0);
            return 0;
        }
        case kFolderAdd:
            if(state->reload.Busy()) return 0;
            CommandAdd(hwnd, state);
            return 0;
        case kFolderEdit:
            if(state->reload.Busy()) return 0;
            CommandEdit(hwnd, state);
            return 0;
        case kFolderUndo:
            CommandUndo(hwnd,state);
            return 0;
        case kFolderDelete:
            if(state->reload.Busy()) return 0;
            CommandDelete(hwnd, state);
            return 0;
        case kFolderRestore:
            if(state->reload.Busy()) return 0;
            CommandRestore(hwnd, state);
            return 0;
        case kFolderHistory:
            if(state->reload.Busy()) return 0;
            CommandHistory(hwnd, state);
            return 0;
        case kFolderRaw:
            CommandRaw(hwnd, state);
            return 0;
        case kFolderNetwork:
            CommandNetwork(hwnd, state);
            return 0;
        case kFolderResource:
        case kDetailOpenResources:
            CommandResource(hwnd, state);
            return 0;
        case kFolderAiHttpAccess:
            if(state->reload.Busy()) return 0;
            CommandAiHttpAccess(hwnd, state);
            return 0;
        case kFolderServiceApi:
            if(state->reload.Busy()) return 0;
            CommandServiceApi(hwnd, state);
            return 0;
        case kFolderShowDeleted:
            CommandToggleDeleted(state);
            return 0;
        case kFolderReload:
            PostMessageW(hwnd, kFolderReloadMessage, 0, 0);
            return 0;
        default:
            break;
        }
        for (size_t i = 0; i < state->show_buttons.size()&&i<state->copy_buttons.size(); ++i) {
            if (state->show_buttons[i]&&(reinterpret_cast<HWND>(lParam)==state->show_buttons[i]||(!lParam&&i<64&&LOWORD(wParam)==kDetailShowBase+i))) {
                ToggleShow(hwnd, state, static_cast<size_t>(i));
                return 0;
            }
            if (state->copy_buttons[i]&&(reinterpret_cast<HWND>(lParam)==state->copy_buttons[i]||(!lParam&&i<64&&LOWORD(wParam)==kDetailCopyBase+i))) {
                CopyField(hwnd, state, static_cast<size_t>(i));
                return 0;
            }
        }
        break;
// 销毁时停止定时器、取消异步结果投递并释放自有资源，后台不能再访问页面状态。
    case WM_DESTROY:
        if (state) {
            ClearClipboard(hwnd, state, false);
            KillTimer(hwnd, kClipboardTimer);
            KillTimer(hwnd,kReadTimer);
            state->changes.reset();state->reload.Cancel();
            if (state->row_height) {
                ListView_SetImageList(state->table, nullptr, LVSIL_SMALL);
                ListView_SetImageList(state->overview, nullptr, LVSIL_SMALL);
                ImageList_Destroy(state->row_height);
            }
            delete state;
            SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
        }
        return 0;
    default:
        break;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

}  // namespace folder

using namespace folder;

HWND CreateFolderView(HWND parent, const cred::FolderLoad& load) {
    static bool registered = false;
    if (!registered) {
        WNDCLASSEXW wc{};
        wc.cbSize = sizeof(wc);
        wc.lpfnWndProc = FolderProc;
        wc.hInstance = GetModuleHandleW(nullptr);
        wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        wc.hbrBackground = theme::BackgroundBrush();
        wc.lpszClassName = kFolderClass;
        if (!RegisterClassExW(&wc)) {
            MessageBoxW(parent, cred::ui::locale::Get(L"ui.cannot_create_the_credential_folder_view"), cred::ui::locale::Get(L"ui.credledger"),
                        MB_OK | MB_ICONERROR);
            return nullptr;
        }
        registered = true;
    }
    auto* state = new FolderViewState();
    state->load = load;
    HWND view = CreateWindowExW(
        WS_EX_CONTROLPARENT, kFolderClass, cred::ui::locale::Get(L"ui.credential_workspace"), WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, 0, 0,
        0, 0, parent, nullptr, GetModuleHandleW(nullptr), state);
    if (!view) {
        delete state;
        MessageBoxW(parent, cred::ui::locale::Get(L"ui.cannot_create_the_credential_folder_view"), cred::ui::locale::Get(L"ui.credledger"),
                    MB_OK | MB_ICONERROR);
    }
    return view;
}

std::filesystem::path CurrentCredentialFolder(HWND folder_view) {
    // 只有凭证夹视图持有 FolderViewState；主窗口与欢迎页的 user data 属于其他状态类型。
    wchar_t class_name[64]{};
    if (!folder_view || !GetClassNameW(folder_view, class_name, 64) ||
        wcscmp(class_name, kFolderClass) != 0) return {};
    auto* state = reinterpret_cast<FolderViewState*>(
        GetWindowLongPtrW(folder_view, GWLP_USERDATA));
    if (!state) return {};
    return state->load.folder;
}

std::vector<std::string> FolderCollections(HWND view) {
    auto* state=reinterpret_cast<FolderViewState*>(GetWindowLongPtrW(view,GWLP_USERDATA));
    std::vector<std::string> files;
    if(state)for(const int index:CollectionIndices(state))files.push_back(state->load.files[index].contract.file);
    return files;
}
std::wstring FolderCollectionLabel(HWND view,const std::string& name){
    const auto* state=reinterpret_cast<FolderViewState*>(GetWindowLongPtrW(view,GWLP_USERDATA));
    if(state&&state->workspace!="credential_management")for(const auto& file:state->load.files)if(file.contract.file==name)return W(file.contract.label);
    return W(name);
}

void SetFolderWorkspace(HWND view,const std::string& feature_id,WorkspaceAdapter adapter) {
    auto* state=reinterpret_cast<FolderViewState*>(GetWindowLongPtrW(view,GWLP_USERDATA));
    if(!state)return;
    if(state->workspace==feature_id)return;
    state->workspace=feature_id;state->adapter=std::move(adapter);
    if(state->adapter.project){
        state->references=state->adapter.source.empty()?cred::FolderLoad{}:cred::load_folder(state->adapter.source);
        state->adapter.project(state->load,state->references);
        if(state->adapter.present)state->adapter.present(state->load);
        SetTimer(view,3,1000,nullptr);
    }else KillTimer(view,3);
    ShowWindow(state->tool,feature_id=="credential_management"?SW_HIDE:SW_SHOW);
    UpdateActionButtons(state);
    LayoutFolder(view,state);
}

void SetFolderRecordWriter(HWND view,FolderRecordWriter writer){
    if(auto* state=reinterpret_cast<FolderViewState*>(GetWindowLongPtrW(view,GWLP_USERDATA)))state->writer=std::move(writer);
}
std::optional<cred::FolderRow> CurrentFolderRow(HWND view){
    const auto* state=reinterpret_cast<FolderViewState*>(GetWindowLongPtrW(view,GWLP_USERDATA));
    if(!state)return {};const auto* file=ActiveFile(state);const auto index=SelectedCurrentIndex(state);
    if(!file||index<0||static_cast<size_t>(index)>=file->current_rows.size())return {};
    return file->current_rows[index];
}

std::string CurrentFolderCollection(HWND view) {
    auto* state=reinterpret_cast<FolderViewState*>(GetWindowLongPtrW(view,GWLP_USERDATA));
    const auto* file=ActiveFile(state);
    return file?file->contract.file:std::string{};
}

bool SelectFolderCollection(HWND view,const std::string& file) {
    auto* state=reinterpret_cast<FolderViewState*>(GetWindowLongPtrW(view,GWLP_USERDATA));
    if(!state)return false;
    int selected=0;
    if(!file.empty()){
        const auto indices=CollectionIndices(state);
        const auto found=std::find_if(indices.begin(),indices.end(),[&](int i){return state->load.files[i].contract.file==file;});
        if(found==indices.end())return false;
        selected=*found+1;
    }
    ActivateCollection(view,state,selected);
    return true;
}

bool SelectFolderRecord(HWND view,const std::string& id){
    auto* state=reinterpret_cast<FolderViewState*>(GetWindowLongPtrW(view,GWLP_USERDATA));
    const auto file=state?ActiveFile(state):nullptr;if(!file)return false;
    for(const auto index:state->visible_rows)if(cred::field_raw(file->current_rows[index].obj,"id")==id){
        controls::SelectRecord(state->table,index);ShowDetail(state,index);return true;
    }return false;
}

void TrackFolderClipboard(HWND view,unsigned long sequence,bool sensitive,const std::wstring& label){
    auto* state=reinterpret_cast<FolderViewState*>(GetWindowLongPtrW(view,GWLP_USERDATA));if(!state)return;
    KillTimer(view,kClipboardTimer);state->clipboard_sequence=sensitive?sequence:0;state->clipboard_remaining=sensitive?ClipboardClearSeconds():0;
    if(sensitive)SetTimer(view,kClipboardTimer,1000,nullptr);
    SetText(state->status,locale::Text(L"ui.copied_field")+label+(sensitive?L"；"+std::to_wstring(state->clipboard_remaining)+locale::Text(L"ui.seconds_until_auto_clear"):L""));
}

void SetFolderCollections(HWND view,const std::vector<std::string>& files) {
    auto* state=reinterpret_cast<FolderViewState*>(GetWindowLongPtrW(view,GWLP_USERDATA));
    if(!state||state->collections==files)return;
    const auto selected=CurrentFolderCollection(view);
    state->collections=files;
    if(!SelectFolderCollection(view,selected))SelectFolderCollection(view,{});
}

}  // namespace ui
}  // namespace cred
