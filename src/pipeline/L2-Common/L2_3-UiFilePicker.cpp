// 封装单文件打开/保存和最多 16 项多选；只选择路径，不读取或改写 JSON 内容。
// COM 对话框与 Shell 字符串分别由 ComPtr 和 WIL 持有，函数退出自动释放。
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L2-Common/L2_3-UiFilePicker.h"
#include <shobjidl.h>
#include <wrl/client.h>
#include <wil/resource.h>
namespace cred::ui {
bool PickDataFile(HWND owner,const wchar_t* title,std::filesystem::path& path,bool save,const wchar_t* extension,const wchar_t* filter_name,const wchar_t* pattern,bool include_all) {
    Microsoft::WRL::ComPtr<IFileDialog> dialog;
    if(FAILED(CoCreateInstance(save?CLSID_FileSaveDialog:CLSID_FileOpenDialog,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&dialog)))) return false;
    dialog->SetTitle(title);
    const COMDLG_FILTERSPEC filters[]={{filter_name,pattern},{L"All files",L"*.*"}};
    dialog->SetFileTypes(include_all?2:1,filters);
    if(save) dialog->SetDefaultExtension(extension);
    bool ok=false;
    if(SUCCEEDED(dialog->Show(owner))) {
        Microsoft::WRL::ComPtr<IShellItem> item;
        if(SUCCEEDED(dialog->GetResult(&item))) {
            wil::unique_cotaskmem_string text;
            if(SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH,text.put()))) { path=text.get(); ok=true; }
        }
    }
    return ok;
}
// 先收集到局部 selected，取消、空选或超限不会覆盖调用者原来的 paths；成功才整体替换。
bool PickDataFiles(HWND owner,const wchar_t* title,std::vector<std::filesystem::path>& paths){
    Microsoft::WRL::ComPtr<IFileOpenDialog> dialog;
    if(FAILED(CoCreateInstance(CLSID_FileOpenDialog,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&dialog))))return false;
    DWORD options=0;dialog->GetOptions(&options);dialog->SetOptions(options|FOS_ALLOWMULTISELECT|FOS_FILEMUSTEXIST|FOS_FORCEFILESYSTEM);
    dialog->SetTitle(title);std::vector<std::filesystem::path> selected;
    if(SUCCEEDED(dialog->Show(owner))){
        Microsoft::WRL::ComPtr<IShellItemArray> items;
        if(SUCCEEDED(dialog->GetResults(&items))){
            DWORD count=0;if(FAILED(items->GetCount(&count)))return false;
            if(count>16)MessageBoxW(owner,cred::ui::locale::Get(L"ui.select_at_most_16_files_this_selection_was_not_applied_reduce_the_number"),
                cred::ui::locale::Get(L"ui.too_many_files_selected"),MB_OK|MB_ICONINFORMATION);
            if(count<=16)for(DWORD i=0;i<count;++i){
                Microsoft::WRL::ComPtr<IShellItem> item;
                if(FAILED(items->GetItemAt(i,&item)))return false;
                wil::unique_cotaskmem_string text;
                if(FAILED(item->GetDisplayName(SIGDN_FILESYSPATH,text.put()))||!text||!*text.get())return false;
                selected.emplace_back(text.get());
            }
        }
    }
    if(selected.empty())return false;paths=std::move(selected);return true;
}
}
