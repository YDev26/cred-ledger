// 把 workspace 资源中的功能声明转换为导航按钮与命令映射。
// 启动时一次校验 ID、页面号和命令号唯一性；转发仅传递命令，不在呈现层执行业务。
#include "pipeline/L2-Common/L2_3-AppActions.h"
#include "pipeline/L2-Common/L2_3-UiControls.h"
#include "pipeline/L2-Common/L2_3-UiTheme.h"
#include <sstream>
#include <stdexcept>

namespace cred::ui {
const WorkspaceContract& AppFeature::Contract() const { return BuiltinWorkspaceContract(id); }
// 静态表首次调用时构建；返回引用在进程内稳定，后续页面共享同一份声明。无效契约以异常阻止继续装配。
const std::vector<AppFeature>& AppFeatures() {
    static const auto features=[] {
        std::vector<AppFeature> result;
        std::set<std::string> ids;std::set<int> pages,commands;
        std::istringstream input(WorkspaceResource("workspace"));std::string line;
        while(std::getline(input,line)) {
            if(line.find_first_not_of(" \t\r")==std::string::npos)continue;
            const auto row=ParseWorkspaceJson(line);
            AppFeature feature{row.at("id").get<std::string>(),row.at("page").get<int>(),row.at("command").get<int>(),
                row.at("core").get<bool>(),row.at("home").get<bool>(),row.at("collections").get<std::vector<std::string>>()};
            if(feature.page<1||feature.page>6||feature.command<1||feature.command>65535||
                !ids.insert(feature.id).second||!pages.insert(feature.page).second||!commands.insert(feature.command).second)
                throw std::runtime_error("invalid_workspace_feature");
            feature.Contract();result.push_back(std::move(feature));
        }
        if(result.size()!=6)throw std::runtime_error("incomplete_workspace_features");
        return result;
    }();
    return features;
}
const AppFeature& FeatureForPage(int page) {
    for(const auto& feature:AppFeatures())if(feature.page==page)return feature;
    throw std::runtime_error("unknown_workspace_page");
}
const AppFeature* FeatureForCommand(int command) {
    for(const auto& feature:AppFeatures())if(feature.command==command)return &feature;
    return nullptr;
}
void CreateAppActions(HWND parent,bool sidebar) {
    for(const auto& feature:AppFeatures())if(sidebar?(feature.core||feature.page==6):feature.home) {
        const auto button=controls::Button(parent,feature.command,feature.Contract().label.Text());
        if(sidebar)theme::Button(button,false,true);
    }
}
// 只识别登记过的命令；异步投给父窗口，由宿主负责导航、草稿确认和执行边界。
bool ForwardAppAction(HWND view,WPARAM command) {
    if(!FeatureForCommand(LOWORD(command)))return false;
    PostMessageW(GetParent(view),WM_COMMAND,command,0);return true;
}
}
