// 目录选择优先使用现代 COM 文件对话框；组件不可用时再回退旧 Shell 浏览器。
// 这里只返回路径，契约、目录安全与业务合法性由后续加载器验证；Shell 返回内存按其分配器释放。
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L2-Common/L2_3-FolderPicker.h"

#include <shlobj.h>
#include <shobjidl.h>

namespace cred {
namespace ui {
namespace {

bool PickWithFileDialog(HWND owner, const wchar_t* title,
                        std::filesystem::path& out, bool& cancelled) {
    cancelled = false;
    IFileOpenDialog* dialog = nullptr;
    HRESULT hr = CoCreateInstance(CLSID_FileOpenDialog, nullptr,
                                  CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&dialog));
    if (FAILED(hr) || !dialog) return false;

    if (title && *title) dialog->SetTitle(title);
    DWORD options = 0;
    if (FAILED(dialog->GetOptions(&options))) {
        dialog->Release();
        return false;
    }
    dialog->SetOptions(options | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM |
                       FOS_PATHMUSTEXIST);
    hr = dialog->Show(owner);
    if (hr == HRESULT_FROM_WIN32(ERROR_CANCELLED)) {
        cancelled = true;
        dialog->Release();
        return false;
    }
    if (FAILED(hr)) {
        dialog->Release();
        return false;
    }

    IShellItem* item = nullptr;
    if (FAILED(dialog->GetResult(&item)) || !item) {
        dialog->Release();
        return false;
    }
    PWSTR path = nullptr;
    const bool ok = SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &path)) &&
                    path != nullptr;
    if (ok) out = std::filesystem::path(path);
    if (path) CoTaskMemFree(path);
    item->Release();
    dialog->Release();
    return ok;
}

bool PickWithBrowse(HWND owner, const wchar_t* title,
                    std::filesystem::path& out) {
    BROWSEINFOW info{};
    info.hwndOwner = owner;
    info.lpszTitle = title ? title : cred::ui::locale::Get(L"ui.select_folder");
    info.ulFlags = BIF_RETURNONLYFSDIRS;
    PIDLIST_ABSOLUTE idlist = SHBrowseForFolderW(&info);
    if (!idlist) return false;
    wchar_t path[MAX_PATH] = {0};
    const bool ok = SHGetPathFromIDListW(idlist, path) != FALSE;
    CoTaskMemFree(idlist);
    if (ok) out = std::filesystem::path(path);
    return ok;
}

}  // namespace

bool PickFolder(HWND owner, const wchar_t* title,
                std::filesystem::path& out) {
    out.clear();
    bool cancelled = false;
    if (PickWithFileDialog(owner, title, out, cancelled)) return true;
    // 用户明确取消时直接结束，不能把取消当作组件故障再弹一次旧选择器。
    if (cancelled) return false;
    return PickWithBrowse(owner, title, out);
}

bool PickCredentialFolder(HWND owner, std::filesystem::path& out) {
    return PickFolder(owner,
                      cred::ui::locale::Get(L"ui.choose_credential_folder_ui_contract_jsonl_required"),
                      out);
}

}  // namespace ui
}  // namespace cred
