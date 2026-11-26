// 声明应用功能的只读导航模型；id 关联工作区契约，page/command 分别对应页面槽和 Win32 命令。
// 返回的功能引用或指针借用静态功能表；未知页面抛异常，未知命令返回空指针。
#pragma once
#include <windows.h>
#include "pipeline/L2-Common/L2_3-WorkspaceContract.h"

namespace cred::ui {
struct AppFeature {
    std::string id;
    int page,command;
    bool core,home;
    std::vector<std::string> collections;
    const WorkspaceContract& Contract() const;
};
const std::vector<AppFeature>& AppFeatures();
const AppFeature& FeatureForPage(int page);
const AppFeature* FeatureForCommand(int command);
void CreateAppActions(HWND parent, bool sidebar = false);
bool ForwardAppAction(HWND view, WPARAM command);
}  // namespace cred::ui
