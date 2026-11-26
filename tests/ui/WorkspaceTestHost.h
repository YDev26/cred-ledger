// 为 UI 套件创建独立合成宿主：复制虚构凭证夹，注入临时用户偏好/运行资料/权限目录与选夹回调。
// 这些路径不使用真实用户 home 或 live 凭证；返回的 HWND 仍必须由测试按正常窗口生命周期销毁。
#pragma once
#include <winsock2.h>
#include <ws2tcpip.h>
#include "pipeline/L5-Workspace/L5-AppWindow.h"
#include "pipeline/L2-Common/L2_3-WorkspaceContract.h"
#include <atomic>
namespace cred::ui {
// 进程内只初始化一次；PID加单调时钟避免重用旧测试的授权目录，失败残留仍保留供诊断。
inline std::filesystem::path SyntheticWorkspaceFolder(){static const auto root=[] {auto root=std::filesystem::temp_directory_path()/(L"cred-r67-ui-"+std::to_wstring(GetCurrentProcessId())+L"-"+std::to_wstring(GetTickCount64()));std::filesystem::create_directories(root);auto folder=root/L"folder";std::filesystem::copy(std::filesystem::path(CRED_TEST_FIXTURE_DIR),folder,std::filesystem::copy_options::recursive|std::filesystem::copy_options::overwrite_existing);return root;}();return root/L"folder";}
// 每次创建用自增编号分开配置，模板仅复制到测试树；选择目录的回调直接返回合成源，避免弹真实文件选择器。
inline HWND CreateTestAppWindow(HINSTANCE instance,const cred::AppContext& context){
    static unsigned number=0;WorkspaceOptions options;
    options.user_config_path=SyntheticWorkspaceFolder().parent_path()/(L"settings-"+std::to_wstring(++number)+L".jsonl");
    options.workspace_root=SyntheticWorkspaceFolder().parent_path()/(L"workspaces-"+std::to_wstring(number));
    std::filesystem::create_directories(options.workspace_root);
    for(const auto* feature:{"credential_proxy","git_assistant"})
        std::filesystem::copy(WorkspaceTemplateFolder(feature),options.workspace_root/feature,std::filesystem::copy_options::recursive|std::filesystem::copy_options::overwrite_existing);
    options.permissions_directory=SyntheticWorkspaceFolder().parent_path()/(L"permissions-"+std::to_wstring(number));
    std::filesystem::create_directories(options.permissions_directory);
    for(const auto* file:{L"definition.jsonl",L"folder-contract.jsonl"})
        std::filesystem::copy_file(WorkspaceTemplateFolder("permissions_management")/file,options.permissions_directory/file,std::filesystem::copy_options::overwrite_existing);
    options.choose_folder=[](HWND,std::filesystem::path& path){path=SyntheticWorkspaceFolder();return true;};
    return CreateAppWindow(instance,context,options);
}
inline HWND CreateTestAppWindow(HINSTANCE instance,const std::filesystem::path& folder={}){return CreateTestAppWindow(instance,cred::AppContext(folder));}
}
