// 由主窗口持有的一次运行会话：功能目录、页面/焦点/滚动缓存、导航历史与用户偏好快照。
// HWND 为父子窗口树内的借用句柄，不能从会话复制推断窗口所有权；Options 的路径/回调用于显式输入和测试注入。
#pragma once
#include "pipeline/L2-Common/L2_3-UserPreferences.h"
#include <windows.h>
#include <array>
#include <filesystem>
#include <map>
#include <vector>
#include <functional>
namespace cred::ui {
// 显式启动选项：workspace_directory 为用户选中的总目录，credential_directory 为实际凭证源，workspace_root 为运行资料。
// choose_folder/show_folder_error 可注入测试替身；空回调由宿主走真实系统 UI，不默认猜真实用户目录。
struct WorkspaceOptions {
    bool proxy_only=false;
    bool first_run_guide=false;
    bool select_workspace=false,force_guide=false;
    std::filesystem::path user_config_path;
    std::filesystem::path permissions_directory;
    std::filesystem::path workspace_root;
    std::filesystem::path workspace_directory;
    std::filesystem::path credential_directory;
    std::function<bool(HWND,std::filesystem::path&)> choose_folder;
    std::function<void(HWND,const std::wstring&)> show_folder_error;
};
// 导航历史的值快照：index 是页面槽，feature 是功能号，binding/collections 保存集合上下文；不拥有 HWND。
struct NavigationEntry {int index;std::filesystem::path folder;std::string binding;int feature=0;bool collections=false;std::filesystem::path source;};
// 主窗口拥有会话，功能页面只能借用。folders/pages/focus/positions 以固定页面槽索引，不以可见行号索引。
// folder 是当前视图来源；options 的凭证源与其他功能元数据目录可能不同，不能拿当前 folder 自动当 secrets 来源。
struct WorkspaceSession {
    std::filesystem::path folder;
    std::array<std::filesystem::path,6> folders{};
    // 页面可隐藏缓存以保留草稿，focus 可能已销毁，恢复焦点前必须 IsWindow/父子关系检查。
    std::array<HWND,7> pages{},focus{};
    std::array<POINT,7> positions{};
    std::vector<NavigationEntry> history;
    std::string object;
    int active=0,feature=0,scroll_x=0,scroll_y=0;
    bool collections=false;
    WorkspaceOptions options;
    // 保留读取偏好的原始字节与存在性，编辑成功才更新；session 默认值不代表已写个人配置。
    UserConfigSnapshot preferences;
};
// 仅记录已捕获的字段文字供比较/恢复；没有文件写入，也不代表业务 CAS 快照。
class WorkspaceDraft {
    std::map<std::string,std::wstring> saved_;
public:
    void Capture(const std::map<std::string,std::wstring>& values){saved_=values;}
    const std::wstring& Saved(const std::string& key)const{static const std::wstring empty;const auto it=saved_.find(key);return it==saved_.end()?empty:it->second;}
};
}
