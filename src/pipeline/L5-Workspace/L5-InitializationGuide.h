// 向导的值结果与完成记录接口；feature/folder 表示后续要进入的位置，created/demo/skipped 区分操作事实。
// 显示窗口本身不代表配置已应用；调用者核对结果并成功打开工作区后再持久化完成状态。
#pragma once
#include <windows.h>
#include <filesystem>
#include <functional>
#include <string>
namespace cred::ui {
struct GuideResult {
    int feature=0;
    std::filesystem::path folder;
    bool created=false,demo=false,skipped=false;
    std::filesystem::path workspace;
    bool existing_selected=false;
    std::string note;
};
// 所有自动与手动入口共用同一个向导窗口；quick仅保留调用方参数，不产生另一套界面。
GuideResult ShowInitializationGuide(HWND owner,const std::filesystem::path& folder,bool quick=false,
    const std::function<bool(HWND,std::filesystem::path&)>& choose={});
bool OnboardingNeedsGuide(const std::filesystem::path& path);
bool SaveOnboardingState(const std::filesystem::path& path,const std::string& status,const std::string& note="");
}
