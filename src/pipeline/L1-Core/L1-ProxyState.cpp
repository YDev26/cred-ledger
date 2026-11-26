// 代理命令的状态机：检查可执行性，记录意图，再合并异步观测并挑选后续命令。
// 所有函数只更新传入值或给出命令/提示；实际启动和停止在 ProxyRuntime。
// 尤其保留未知状态与非本程序实例的边界，避免一次状态查询失败就误停外部代理。
#include "pipeline/L1-Core/L1-ProxyState.h"
namespace cred {
const char* proxy_command_name(ProxyCommand command){
    switch(command){case ProxyCommand::Start:return "Start";case ProxyCommand::Stop:return "Stop";
    case ProxyCommand::Status:return "Status";default:return "";}
}
bool proxy_command_allowed(const ProxyState& state,bool busy,ProxyCommand command){
    if(busy||command==ProxyCommand::None)return false;
    if(command==ProxyCommand::Stop&&!state.owned)return false;
    if(command==ProxyCommand::Start&&(!state.known||state.running))return false;
    return true;
}
void begin_proxy_command(ProxyState& state,ProxyCommand command){
    state.operation=proxy_command_name(command);if(command==ProxyCommand::Stop)state.stop_requested=false;
}
// 观测可信时才更新 running/confirmed_at；失败只改变已知性和诊断，不凭空确定停止。
std::string merge_proxy_observation(ProxyState& state,const ProxyObservation& value,uint64_t now){
    std::string notice;
    if(state.owned&&state.running&&value.known&&!value.running&&state.operation=="Status"&&!state.stop_requested)notice="unexpected_stop";
    if(state.operation=="Start"&&(!value.known||!value.running))notice="start_failed";
    state.code=value.code;state.known=value.known;
    if(value.known){state.running=value.running;state.confirmed_at=now;
        if(value.running&&value.managed)state.owned=true;
        if(!value.running)state.stop_requested=false;}
    return notice;
}
std::string reject_proxy_command(ProxyState& state,ProxyCommand command){
    state.code="worker_busy";state.stop_requested=false;
    if(command==ProxyCommand::Start)return "start_failed";
    state.known=false;return {};
}
void proxy_command_dispatched(ProxyState& state,ProxyCommand command,bool busy){
    if(command==ProxyCommand::Start){state.newly_started=true;state.pending_restart=false;state.started_here=true;if(busy)state.owned=true;}
}
ProxyCommand next_proxy_command(const ProxyState& state,bool busy,bool refresh,bool selected){
    if(busy)return ProxyCommand::None;
    if(state.stop_requested&&state.known&&state.running&&state.operation=="Status")return ProxyCommand::Stop;
    if(refresh&&((state.owned&&(state.running||!state.known))||selected))return ProxyCommand::Status;
    return ProxyCommand::None;
}
// 未知状态先安排 Status，确认后再停；没有 owned 所有权则不产生停止命令。
ProxyCommand request_proxy_stop(ProxyState& state){
    if(!state.owned)return ProxyCommand::None;
    state.stop_requested=true;return state.known?ProxyCommand::Stop:ProxyCommand::Status;
}
// 回滚只针对本轮新启动且仍归本程序管理的运行实例，不能清理其他实例。
ProxyCommand rollback_proxy_start(ProxyState& state,bool busy){
    const bool stop=state.newly_started&&state.owned&&state.running&&!busy;
    state.newly_started=false;if(stop){state.stop_requested=true;return ProxyCommand::Stop;}return ProxyCommand::None;
}
}
