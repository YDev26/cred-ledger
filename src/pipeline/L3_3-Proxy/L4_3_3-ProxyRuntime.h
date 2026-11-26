// 会话级多代理实例协调器：选择配置、排队启动/停止/登录入口操作并合并后端事实。
// ProxyState 是状态规则，GatewayController 是进程适配，Runtime 负责时序和实例生命周期。
// 返回的实例指针由 Runtime 内部 map 持有；页面借用它，关闭页面不能释放会话运行时。
#include "pipeline/L1-Core/L1-ProxyState.h"
#pragma once
#include "pipeline/L3_3-Proxy/L4_3_3-GatewayController.h"
#include "pipeline/L2-Common/L2_3-UiReadTask.h"
#include <map>
#include <memory>

namespace cred::ui {
using ProxyObservation=cred::ProxyObservation;
// 运行事实与未完成意图同存一实例；Busy 包括工作邮箱、控制脚本和待排队的登录入口操作。
struct ProxyInstance : cred::ProxyState {
    std::filesystem::path config;
    bool start_requested=false;
    GatewayController gateway;
    GatewayController startup;
    bool close_requested=false,startup_requested=false;
    ReadTask<ProxyObservation> task;
    bool Busy()const{return task.Busy()||gateway.Busy()||startup.Busy()||startup_requested;}
};
// 会话持有运行实例；异步工作只持有独立邮箱／后端，不持有 HWND 或页面指针。
class ProxyRuntime {
public:
    using Adapter=std::function<ProxyObservation(const std::filesystem::path&,const std::string&)>;
    Adapter test_adapter;
// 将显式路径固定为绝对路径并去重；首次创建只查询状态，不自动启动。
    ProxyInstance* Select(const std::filesystem::path& config);
// 返回当前实例的借用指针，未选中为 nullptr；Find 不改变选中项。
    ProxyInstance* Selected();
    const ProxyInstance* Find(const std::filesystem::path& config) const;
    const std::map<std::wstring,std::unique_ptr<ProxyInstance>>& Instances()const{return instances_;}
// 启动/停止只提交意图，最终成功以 Tick 合并的后端观察为准。
    bool StartSelected();
    bool StopSelected();
// 仅请求停止本会话识别为 owned 的实例，不接管占端口的其他进程。
    void StopAll();
// 按各文件 stop_on_app_exit 设延迟关闭意图；启动中也等其完成后再停。
    void CloseManagement();
// 排队同步用户登录入口；不是启动 Node，失败通过 notice 呈现。
    void ConfigureStartup(const std::filesystem::path& config);
// 回滚本次启动相关状态的停止意图，实际进程仍走同一后端所有权检查。
    void RollbackNewStarts();
// UI 定时调用：取异步结果→执行排队动作→按节奏查询；true 表示显示可能变化。
    bool Tick();
// 这些查询仅汇总已观测状态；RetainHost 把 unknown/busy 也算保留条件，避免早退丢失受管实例。
    bool Running()const;
    bool Unknown()const;
    bool Busy()const;
    bool RetainHost()const{return Running()||Unknown()||Busy();}
    size_t RunningCount()const;
    std::wstring Summary()const;
    std::string last_code="stopped",notice;
private:
    std::map<std::wstring,std::unique_ptr<ProxyInstance>> instances_;
    std::wstring selected_;
    ULONGLONG next_poll_=0;
    bool Begin(ProxyInstance& item,const std::string& operation);
    void Observe(ProxyInstance& item,const ProxyObservation& observation);
};
} // namespace cred::ui
