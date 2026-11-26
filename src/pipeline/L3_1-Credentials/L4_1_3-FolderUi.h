// 共享列表/详情的外部 UI 接口，装配层注入工作区归属及记录 writer。
// 改变视图不等于授权；真实写入仍由共享用例和 writer 保证约束。
#pragma once

#include <windows.h>

#include <filesystem>
#include <functional>

#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include "pipeline/L2-Common/L2_3-WorkspaceAdapter.h"

namespace cred {
namespace ui {

HWND CreateFolderView(HWND parent, const cred::FolderLoad& load);
// 文件名是稳定身份；空文件名选择概览，过滤仅影响显示，不裁剪写入快照。
std::vector<std::string> FolderCollections(HWND view);
std::wstring FolderCollectionLabel(HWND view, const std::string& file);
void SetFolderCollections(HWND view, const std::vector<std::string>& files);
// 装配层注入领域投影／动作；后台只复制project与来源路径，编辑上下文不跨异步边界。
void SetFolderWorkspace(HWND view, const std::string& feature_id, WorkspaceAdapter adapter = {});
// 同步借用输入的保存回调；空错误才算成功，捕获状态必须在回调期间有效。
using FolderRecordWriter=WorkspaceRecordWriter;
void SetFolderRecordWriter(HWND view, FolderRecordWriter writer);
// 返回当前行副本而非借用控件内存；副本仍是旧快照，提交前不能跳过重验。
std::optional<cred::FolderRow> CurrentFolderRow(HWND view);
bool SelectFolderCollection(HWND view, const std::string& file);
bool SelectFolderRecord(HWND view, const std::string& id);
// sequence 是成功写入的剪贴板版本，不是秘密本身；用于避免清空他人的新内容。
void TrackFolderClipboard(HWND view,unsigned long sequence,bool sensitive,const std::wstring& label);
std::string CurrentFolderCollection(HWND view);

// 请求凭证夹视图安全清理它写入的剪贴板内容。
// 返回 0=没有待清理内容，1=已清理，-1=仍有待清理内容但未能清空。
constexpr UINT kFolderClearClipboardMessage = WM_APP + 42;

// 当前打开的凭证夹路径；欢迎页/无效句柄返回空。
std::filesystem::path CurrentCredentialFolder(HWND folder_view);

}  // namespace ui
}  // namespace cred
