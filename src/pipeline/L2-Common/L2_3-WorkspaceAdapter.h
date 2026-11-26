// 共享主表与具体领域的窄接口：后台投影只持有路径和快照；编辑／运行状态只在UI线程调用。
// 回调按值保存，领域不可缓存编辑上下文中的借用指针，也不可让后台投影捕获窗口或runtime。
#pragma once
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include <windows.h>
#include <functional>

namespace cred::ui {
using WorkspaceRecordWriter=std::function<std::string(const FileContract&,const FolderRow*,const nlohmann::json&)>;
struct WorkspaceEditContext {
    std::filesystem::path directory,source;
    const FolderFile* collection=nullptr;
    const FolderRow* row=nullptr;
    WorkspaceRecordWriter writer;
    std::function<bool(FolderFile&,FolderRow&)> resolve;
    std::function<void(const FileContract&,const FolderRow&,const nlohmann::json&)> remember;
};
struct WorkspaceEditResult {bool saved=false;std::string collection,key;};
struct WorkspaceRunState {bool running=false,pending=false,owned=false;};
struct WorkspaceViewFilter {bool include_history=false;int scope_selection=0;};
struct WorkspaceAdapter {
    std::function<bool(const FolderRow&,const WorkspaceViewFilter&)> visible;
    std::filesystem::path source;
    std::function<void(FolderLoad&,const FolderLoad&)> project;
    std::function<void(FolderLoad&)> present;
    std::function<WorkspaceRunState(const std::filesystem::path&)> runtime;
    std::function<WorkspaceEditResult(HWND,bool,const WorkspaceEditContext&)> edit;
};
}
