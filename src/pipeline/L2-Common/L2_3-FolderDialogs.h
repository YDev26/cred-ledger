// 集中声明凭证夹相关二级窗口；详细消息状态仍留在各实现文件。
// save 回调负责最终校验与写入；只读窗口的文本来自调用方快照，不自动取得额外访问权限。
#pragma once

#include <windows.h>

#include <filesystem>
#include <string>
#include <functional>

#include <nlohmann/json.hpp>

#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include "pipeline/L2-Common/L2_3-FieldDialog.h"

namespace cred {
namespace ui {

// 模态对话框关闭后，向凭证夹视图投递的内部重载消息。
constexpr UINT kFolderReloadMessage = WM_APP + 41;

bool ShowRecordDialog(HWND owner,const cred::FolderFile& file,const cred::FileContract& contract,
    const nlohmann::json* current,nlohmann::json& result,const EditorSave& save,const std::string& workspace="credential_management");
bool ShowServiceApiDialog(HWND owner,const cred::FolderRow& service,nlohmann::json& updated,const EditorSave& save);
void ShowHistory(HWND owner, const std::filesystem::path& folder,
                 const cred::FolderFile& file, const std::string& key);
void ShowRawText(HWND owner, const std::filesystem::path& path,
                 const std::string& file_name);
// 只读显示敏感文本（如受管私钥内容）；关闭后调用方负责清除原文。
void ShowSecretText(HWND owner, const std::wstring& title,
                    const std::string& text);
// 只读 network.endpoints[] 列表；普通字段复制不写 gui_reveal audit。
void ShowNetworkDialog(HWND owner, const std::string& owner_id,
                       const nlohmann::json& row);

// 快速授权：给 ai-binding 追加 http.request + 一个 active AI 凭证。
// 全部 AI 凭证都会列出；未配置 service.api 的会先警告。
// 选择结果返回 credential id；保存时调用注入的 save 回调，实际校验与写入由该回调实现。
using HttpBindingSave=std::function<std::string(const std::string&)>;
bool ShowAiHttpAccessDialog(HWND owner,const cred::FolderLoad& load,const nlohmann::json& binding,
    std::string& credential_id,const HttpBindingSave& save);

}  // namespace ui
}  // namespace cred
