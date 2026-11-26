// 代理配置编辑的模态入口，使用共享字段控件和原修订写入器。
// 主列表提供工作区目录，新建时在那里生成唯一文件；旧外部工具仍可选择保存位置。
// 保存会排队同步登录启动配置并标记待重启，不自动停止或重启正在运行的实例。
#pragma once
#include <windows.h>
#include <filesystem>
#include "pipeline/L2-Common/L2_1-FolderModel.h"
namespace cred::ui {
class ProxyRuntime;
// 主表按原记录修订保存；每文件只接收一条代理配置，成功后提示同路径运行实例待重启。
std::string SaveGatewayWorkspaceRecord(const std::filesystem::path& folder, const FileContract& contract,
                                       const FolderRow* current, const nlohmann::json& value,
                                       ProxyRuntime& runtime);
// owner 为有效 UI 窗口；path 是输入/输出引用，调用同步完成后不保留它。
bool ShowGatewayEditor(HWND owner,std::filesystem::path& path);
struct GatewayEditorContext {
    std::filesystem::path directory, credentials, grants;
    std::string saved_node, saved_id;
};
bool ShowGatewayEditor(HWND owner,std::filesystem::path& path,GatewayEditorContext& context);
}
