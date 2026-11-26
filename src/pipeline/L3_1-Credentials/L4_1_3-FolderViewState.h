// 视图、布局和控制器的私有 UI 线程状态；load/references 拥有快照。
// 控件与列表下标随重建失效，不能给后台任务持有；后台只返回值，由 PollReload 接收。
#pragma once
// Private collaboration contract between the folder view, layout and commands.
#include <windows.h>
#include <commctrl.h>
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include "pipeline/L2-Common/L2_2-Platform.h"
#include "pipeline/L1-Core/L1-Events.h"
#include "pipeline/L2-Common/L2_1-EditCommands.h"
#include "pipeline/L2-Common/L2_3-UiReadTask.h"
#include "pipeline/L3_1-Credentials/L4_1_3-FolderUi.h"

namespace cred::ui::folder {
// 业务快照与参考目录分开拥有，避免把显示引用的来源误当写目标。
struct FolderReadSnapshot {cred::FolderLoad load, references;};
struct FolderViewState {
// 当前工作区拥有的数据快照；references 是另一路参考资料，不能混用为写目标。
    cred::FolderLoad load;
    cred::FolderLoad references;
    cred::EditCommands commands;
    FolderRecordWriter writer;
    WorkspaceAdapter adapter;
// 后台读取结果在 UI 线程 Take；reload_file/key 是完成后恢复选择的稳定定位，不是借用行指针。
    ReadTask<FolderReadSnapshot> reload;
    std::string reload_file, reload_key;
    bool quiet_reload=false;
    std::wstring reload_status;
// 功能归属决定展示/命令路径，不能仅按集合名字推断权限、代理或 Git。
    std::string workspace = "credential_management";
// 失效信号合并重复刷新；忙时只记录重读意图，不并发改变 state.load。
    bool invalidated=false;
    cred::ChangeBus::Subscription changes;
    HWND search = nullptr;
    HWND table = nullptr;
    HWND overview = nullptr;
    HWND status = nullptr;
    HWND add = nullptr;
    HWND edit = nullptr;
    HWND more = nullptr;
    HWND history_filter = nullptr;
    HWND scope_filter=nullptr;
    HWND git_undo=nullptr,git_preview=nullptr,git_apply=nullptr,git_remove=nullptr;
    int git_scope=0;
    HWND proxy_start=nullptr;
    HWND tool = nullptr;
    HWND title = nullptr;
    HWND path = nullptr;
    HWND results = nullptr;
    HWND detail_title = nullptr;
    HWND warnings = nullptr;
    HIMAGELIST row_height = nullptr;
// 控件重建期间屏蔽程序自身引发的选择消息，避免重入 ShowDetail/更新索引。
    bool populating_table = false;
    bool show_deleted = false;
    bool can_delete = false;
    bool can_restore = false;
    bool can_history = false;
    bool can_network = false;
    bool can_ai_http = false;
    bool can_service_api = false;
    bool can_resource = false;
    HWND detail_host = nullptr;
    int detail_scroll = 0;
    int detail_content_h = 0;
    bool detail_laying_out = false;
    std::vector<HWND> labels;
    std::vector<HWND> edits;
    std::vector<HWND> show_buttons;
    std::vector<HWND> copy_buttons;
// 每个字段的显隐仅为本窗口呈现；换记录/重建后重新掩码，不把显示意图持久化。
    std::vector<bool> shown;
    std::vector<cred::FileFieldGroup> detail_groups;
    std::vector<HWND> group_buttons;
    std::vector<bool> group_collapsed;
// 这些数组并行映射控件、字段和行；切换集合或重建详情时要一起更新，防止点错对象。
    std::vector<std::string> visible_fields;  // table: hide all-empty columns
    std::vector<std::string> detail_fields;   // detail panel field set
    std::vector<int> visible_rows;  // table row -> current_rows index
    std::wstring filter;
    bool updating_search = false;
    std::vector<std::string> collections{"*"};
    std::vector<int> overview_files;
// 0 表示概览，1..N 为当前可见集合槽位；不是 load.files 的永久下标。
    int active_collection = 0;  // 0 overview, 1..N files
// 只追踪本视图的敏感剪贴板版本；用户后来的内容不属于本视图清理范围。
    unsigned long clipboard_sequence = 0;
    int clipboard_remaining = 0;
};


inline constexpr UINT kClipboardTimer = 1;
inline constexpr UINT kReadTimer = 2;
int ClipboardClearSeconds();
inline std::wstring W(const std::string& text) { return cred::utf8_to_wide(text); }
// 返回指针借用 state.load；重载或换集合后重新定位，不缓存跨消息循环裸指针。
cred::FolderFile* ActiveFile(FolderViewState* state);
const cred::FolderFile* ActiveFile(const FolderViewState* state);
inline const cred::FolderLoad& ReferenceSource(const FolderViewState* state) {return state->workspace=="credential_management"?state->load:state->references;}
int SelectedCurrentIndex(const FolderViewState* state);
size_t LiveRowCount(const cred::FolderFile& file, bool permissions=false);
bool IsSecretDetailField(const cred::FileContract& contract, const std::string& field);
std::string DetailFieldLabel(const cred::FileContract& contract, const std::string& field);
bool ReadDetailValue(const FolderViewState* state, const cred::FolderRow& row,
                     const std::string& field, std::string& value, std::string& error);
void PopulateTable(FolderViewState* state, int preferred_current);
void AutoSizeColumns(FolderViewState* state);
void UpdateActionButtons(FolderViewState* state);
void LayoutDetailChildren(FolderViewState* state);
void PaintFolder(HWND hwnd, FolderViewState* state, HDC dc);
void LayoutFolder(HWND hwnd, FolderViewState* state);
void ReloadFolder(FolderViewState* state, std::string file_name, const std::string& key, bool quiet=false);
void CommandAdd(HWND hwnd, FolderViewState* state);
void CommandEdit(HWND hwnd, FolderViewState* state);
void CommandUndo(HWND hwnd, FolderViewState* state);
void CommandDelete(HWND hwnd, FolderViewState* state);
void CommandRestore(HWND hwnd, FolderViewState* state);
void CommandRaw(HWND hwnd, FolderViewState* state);
void CommandNetwork(HWND hwnd, FolderViewState* state);
void CommandResource(HWND hwnd, FolderViewState* state);
void CommandAiHttpAccess(HWND hwnd, FolderViewState* state);
void CommandServiceApi(HWND hwnd, FolderViewState* state);
void CommandHistory(HWND hwnd, FolderViewState* state);
void CommandToggleDeleted(FolderViewState* state);
void ToggleShow(HWND hwnd, FolderViewState* state, size_t index);
void CopyField(HWND hwnd, FolderViewState* state, size_t index);
}
