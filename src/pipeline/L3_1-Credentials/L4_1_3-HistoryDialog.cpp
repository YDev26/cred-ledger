// 按逻辑 key 展示修订，确认后用旧内容追加新修订，不删除或倒退历史。
// 模态期间借用 file 快照，调用方须保持它存活；模态结束后借用终止。
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L2-Common/L2_3-UiDialogSupport.h"
#include "pipeline/L2-Common/L2_3-WorkspaceFields.h"
#include <algorithm>

namespace cred::ui {
namespace {
using namespace dialog;

// ---------------- history dialog ----------------

struct HistoryDialogState {
    HWND list = nullptr;
    HWND owner = nullptr;
    const cred::FolderFile* file = nullptr;
    std::filesystem::path folder;
    std::string key;
};

constexpr wchar_t kHistoryClass[] = L"CredLedgerCredHistoryDialog";
constexpr int kHistoryRestore = 13001;
constexpr int kHistoryClose = 13002;

LRESULT CALLBACK HistoryProc(HWND hwnd, UINT msg, WPARAM wParam,
                             LPARAM lParam) {
    cred::ui::theme::DpiScope dpi(hwnd,msg);
    auto* state = reinterpret_cast<HistoryDialogState*>(
        GetWindowLongPtrW(hwnd, GWLP_USERDATA));
    switch (msg) {
    case WM_CREATE: {
        auto* created = reinterpret_cast<HistoryDialogState*>(
            reinterpret_cast<CREATESTRUCTW*>(lParam)->lpCreateParams);
        SetWindowLongPtrW(hwnd, GWLP_USERDATA,
                          reinterpret_cast<LONG_PTR>(created));
        state = created;
        state->list = controls::RecordList(hwnd,0,WS_BORDER,LVS_EX_GRIDLINES);
        AddColumn(state->list, 0, theme::Px(50), L"REV");
        AddColumn(state->list, 1, theme::Px(80), L"OP");
        AddColumn(state->list, 2, theme::Px(140), L"UPDATED_TS");
        const std::vector<std::string> history_fields =
            cred::derive_detail_fields(*state->file);
        for (size_t i = 0; i < history_fields.size(); ++i) {
            const std::string& field = history_fields[i];
            AddColumn(state->list, static_cast<int>(i) + 3, theme::Px(120),
                      FileFieldLabel(state->file->contract,field));
        }
        std::vector<controls::RecordListRow> rows;
        for (size_t index = 0; index < state->file->all_rows.size(); ++index) {
            const cred::FolderRow& item = state->file->all_rows[index];
            if (item.key != state->key) continue;
            std::vector<std::wstring> cells = {
                std::to_wstring(item.rev), W(item.op),
                W(cred::format_timestamp_local(item.updated_ts))};
            for (const std::string& field : history_fields) {
                cells.push_back(FileFieldValue(state->file->contract,item.obj,field));
            }
            rows.push_back({static_cast<int>(index),std::move(cells)});
        }
        controls::RenderRecordList(state->list,rows);
        HWND restore = controls::Button(hwnd,kHistoryRestore,cred::ui::locale::Get(L"ui.restore_selected"));
        controls::Button(hwnd,kHistoryClose,cred::ui::locale::Get(L"ui.close_05751c61"));
        const HFONT font = theme::Body();
        Font(state->list, font);
        Font(restore, font);
        if (HWND header = ListView_GetHeader(state->list)) Font(header, font);
        return 0;
    }
    case WM_SIZE: {
        if (state && state->list) {
            RECT rc{};
            theme::ClientRect(hwnd, &rc);
            const int w=theme::Logical(rc.right),h=theme::Logical(rc.bottom);
            theme::Move(state->list,16,16,w-32,h-72);
            theme::Move(GetDlgItem(hwnd,kHistoryRestore),16,h-40,220,28);
            theme::Move(GetDlgItem(hwnd,kHistoryClose),w-116,h-40,100,28);
        }
        return 0;
    }
    case WM_COMMAND:
        if(LOWORD(wParam)==kHistoryClose||LOWORD(wParam)==IDCANCEL) {DestroyWindow(hwnd);return 0;}
        if (state && (LOWORD(wParam) == kHistoryRestore || LOWORD(wParam) == IDOK)) {
            const int selected = controls::SelectedRecord(state->list);
            if (selected >= 0 &&
                static_cast<size_t>(selected) < state->file->all_rows.size()) {
// 列表身份是 all_rows 索引，先检查范围再取，不按屏幕排序位置猜版本。
                const cred::FolderRow& row =
                    state->file->all_rows[selected];
                if(MessageBoxW(hwnd,cred::ui::locale::Get(L"ui.restore_the_selected_revision_as_current_this_appends_a_restore_event"),
                    cred::ui::locale::Get(L"ui.confirm_restore"),cred::ui::controls::ConfirmWarning)!=IDOK)return 0;
                std::string error;
                if (state->file->contract.read_only_collection) return 0;
                int expected = 0;
                for (const auto& entry : state->file->all_rows)
                    if (entry.key == row.key) expected = std::max(expected, entry.rev);
                if (!cred::append_history_restore(state->folder, state->file->contract,
                                           row, expected, error)) {
                    MessageBoxW(hwnd, W(error).c_str(), cred::ui::locale::Get(L"ui.restore"),
                                MB_OK | MB_ICONERROR);
                    return 0;
                }
                if (state->owner) {
                    PostMessageW(state->owner, kFolderReloadMessage, 0, 0);
                }
                DestroyWindow(hwnd);
            }
            return 0;
        }
        break;
    case WM_CLOSE:
        DestroyWindow(hwnd);
        return 0;
    case WM_DESTROY:
        if (state) SetWindowLongPtrW(hwnd, GWLP_USERDATA, 0);
        return 0;
    default:
        break;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

}  // namespace

using dialog::W;

// 栈上 State/file 只在 RunModal 内有效；窗口不能在模态返回后继续保留这些引用。
void ShowHistory(HWND owner, const std::filesystem::path& folder,
                 const cred::FolderFile& file, const std::string& key) {
    HistoryDialogState state;
    state.owner = owner;
    state.file = &file;
    state.folder = folder;
    state.key = key;
    RECT rc{};
    GetWindowRect(owner, &rc);
    RunModal(owner, kHistoryClass, HistoryProc, cred::ui::locale::Get(L"ui.revision_history"), &state, cred::ui::ModalOptions{{theme::Px(900), theme::Px(560), rc.left + 40, rc.top + 40}, true, 0, 320, cred::ui::ModalDraftOwner::Host, 0, IDCANCEL});
}

}  // namespace cred::ui
