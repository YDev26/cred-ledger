// 代理运行控制的内存状态和纯转换接口，供 ProxyRuntime 驱动实际工作线程。
// known/running 是观测事实，owned 是本程序可管理的所有权，停止意图另存。
// 这里返回下一条命令而不执行进程操作，便于区分“已请求”和“已确认”。
#pragma once
#include <cstdint>
#include <string>
namespace cred {
enum class ProxyCommand { None, Start, Stop, Status };
// 外部观测可能失败；known=false 不能被解释为“确定已停止”。
struct ProxyObservation {bool known=false,running=false,managed=false;std::string code="unknown";};
// confirmed_at 由调用方传入时间；pending_restart/stop_requested 是意图，不是成功结果。
struct ProxyState {
    bool known=true,running=false,owned=false,stop_requested=false,newly_started=false;
    std::string code="stopped",operation;
    uint64_t confirmed_at=0;
    bool pending_restart=false,started_here=false;
};
// 忙碌时拒绝并行命令；未拥有的实例不因界面可见就允许停止。
bool proxy_command_allowed(const ProxyState& state,bool busy,ProxyCommand command);
void begin_proxy_command(ProxyState& state,ProxyCommand command);
std::string merge_proxy_observation(ProxyState& state,const ProxyObservation& observation,uint64_t now);
std::string reject_proxy_command(ProxyState& state,ProxyCommand command);
void proxy_command_dispatched(ProxyState& state,ProxyCommand command,bool busy);
ProxyCommand next_proxy_command(const ProxyState& state,bool busy,bool refresh,bool selected);
ProxyCommand request_proxy_stop(ProxyState& state);
ProxyCommand rollback_proxy_start(ProxyState& state,bool busy);
const char* proxy_command_name(ProxyCommand command);
}
