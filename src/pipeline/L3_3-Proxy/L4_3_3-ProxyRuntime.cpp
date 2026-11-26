// 把纯状态规则接到 UI 会话持有的后端实例；每份配置路径对应一个稳定 ProxyInstance。
// 异步读取只捕获独立适配器和路径，不借用页面 HWND；结果在 UI Tick 中合并。
// unknown 保留最后事实，不能当成 stopped；开始/关闭/停止的意图按排队顺序收敛。
#include "pipeline/L3_3-Proxy/L4_3_3-ProxyRuntime.h"
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.h"
#include <cwctype>
#include <algorithm>
namespace cred::ui {
namespace {
// 规范路径并忽略 Windows 大小写以去重；规范失败才退回词法路径，不据此证明文件身份安全。
std::wstring Key(const std::filesystem::path& config){
    std::error_code error;auto path=std::filesystem::weakly_canonical(config,error);
    if(error)path=config.lexically_normal();auto key=path.wstring();
    for(auto& ch:key)ch=static_cast<wchar_t>(std::towlower(ch));
    return key;
}
ProxyObservation NodeState(const GatewaySnapshot& state){
    const bool known=state.code=="stopped"||state.code=="running";
    return {known,state.running,state.managed,state.code};
}
}
ProxyInstance* ProxyRuntime::Select(const std::filesystem::path& config){
    // 显式文件路径按调用时工作目录解析，之后不再依赖进程工作目录。
    if(config.empty()){selected_.clear();last_code="config_required";return nullptr;}
    std::error_code error;auto resolved=std::filesystem::absolute(config,error);
    if(error||!resolved.is_absolute()){selected_.clear();last_code="config_path_invalid";return nullptr;}
    resolved=resolved.lexically_normal();
    selected_=Key(resolved);auto& slot=instances_[selected_];
    if(!slot){slot=std::make_unique<ProxyInstance>();slot->config=resolved;
        slot->known=false;Begin(*slot,"Status");}
    return slot.get();
}
ProxyInstance* ProxyRuntime::Selected(){const auto found=instances_.find(selected_);return found==instances_.end()?nullptr:found->second.get();}
const ProxyInstance* ProxyRuntime::Find(const std::filesystem::path& config)const{
    const auto found=instances_.find(Key(config));return found==instances_.end()?nullptr:found->second.get();
}
void ProxyRuntime::Observe(ProxyInstance& item,const ProxyObservation& value){
    const auto message=cred::merge_proxy_observation(item,value,value.known?GetTickCount64():0);
    if(!message.empty())notice=message;last_code=item.code;
}
// 先由 L1 规则检查动作，再派发；失败回到明确错误态，而非假装已启动或已停。
bool ProxyRuntime::Begin(ProxyInstance& item,const std::string& operation){
    const auto command=operation=="Start"?cred::ProxyCommand::Start:operation=="Stop"?cred::ProxyCommand::Stop:cred::ProxyCommand::Status;
    if(!cred::proxy_command_allowed(item,item.Busy(),command))return false;
    cred::begin_proxy_command(item,command);
    const auto rejected=[&]{const auto message=cred::reject_proxy_command(item,command);
        last_code=item.code;if(!message.empty())notice=message;return false;};
    if(test_adapter){const auto adapter=test_adapter;const auto path=item.config;
        if(!item.task.Start([adapter,path,operation]{return cred::Ok(adapter(path,operation));}))return rejected();
    }else{
        if(!item.gateway.Begin(item.config,operation)){Observe(item,NodeState(item.gateway.snapshot));return false;}
        if(!item.gateway.Busy())Observe(item,NodeState(item.gateway.snapshot));
    }
    cred::proxy_command_dispatched(item,command,item.Busy());
    return true;
}
bool ProxyRuntime::StartSelected(){auto* item=Selected();if(!item){last_code="config_required";return false;}item->close_requested=false;
    if(!item->known&&!item->Busy()&&item->code=="worker_busy")return false;
    // Node 状态查询完成后再执行明确的启动意图，不把未知误当成已停止。
    if(!item->known&&!item->running&&!item->stop_requested){
        if(item->start_requested)return false;
        if(!item->Busy()&&!Begin(*item,"Status"))return false;
        item->start_requested=true;return true;
    }
    return Begin(*item,"Start");}
bool ProxyRuntime::StopSelected(){auto* item=Selected();if(!item)return false;
    item->start_requested=false;
    const auto command=cred::request_proxy_stop(*item);return command!=cred::ProxyCommand::None&&Begin(*item,cred::proxy_command_name(command));}
void ProxyRuntime::StopAll(){for(auto& pair:instances_){auto& item=*pair.second;item.start_requested=false;if(item.owned&&(item.running||!item.known)){const auto command=cred::request_proxy_stop(item);if(!item.Busy())Begin(item,cred::proxy_command_name(command));}}}
// 配置无法读取时仍采用默认 stop_on_app_exit=true；仅标记，实际停止在 Tick 中执行。
void ProxyRuntime::CloseManagement(){for(auto& pair:instances_){auto& item=*pair.second;
    const auto config=cred::load_gateway_config(item.config);cred::GatewayLifecycle policy;
    if(config.ok&&!cred::gateway_lifecycle(config.value,policy))policy={};
    if(policy.stop_on_app_exit){item.start_requested=false;item.close_requested=true;}
}}
void ProxyRuntime::ConfigureStartup(const std::filesystem::path& config){
    auto* item=Select(config);if(item)item->startup_requested=true;
}
void ProxyRuntime::RollbackNewStarts(){for(auto& pair:instances_){auto& item=*pair.second;
    const auto command=cred::rollback_proxy_start(item,item.Busy());if(command!=cred::ProxyCommand::None)Begin(item,cred::proxy_command_name(command));}}
// 先处理完成的观察，再派发等待中的动作；避免上一命令仍忙时发出相冲突的新命令。
bool ProxyRuntime::Tick(){
    bool changed=false;const auto now=GetTickCount64();const bool refresh=now>=next_poll_;if(refresh)next_poll_=now+1000;
    for(auto& pair:instances_){auto& item=*pair.second;
        if(auto result=item.task.Take()){Observe(item,*result?**result:ProxyObservation{});changed=true;}
        if(item.gateway.Poll()){Observe(item,NodeState(item.gateway.snapshot));changed=true;}
        if(item.startup.Poll()){if(item.startup.snapshot.code!="startup_configured")notice="startup_failed";changed=true;}
// Startup 与运行控制串行，避免同一配置同时修改登录入口并启动。
        if(item.startup_requested&&!item.task.Busy()&&!item.gateway.Busy()&&!item.startup.Busy()){
            item.startup_requested=false;if(!item.startup.Begin(item.config,"Startup"))notice="startup_failed";changed=true;
        }
        // 关闭发生在启动途中时，等待已派发操作结束后停止，不遗留刚启动的进程。
        if(item.close_requested&&!item.Busy()&&item.owned&&(item.running||!item.known)){
            item.close_requested=false;const auto stop=cred::request_proxy_stop(item);if(stop!=cred::ProxyCommand::None)Begin(item,cred::proxy_command_name(stop));changed=true;
        }
        if(item.start_requested&&!item.known&&!item.Busy()){item.start_requested=false;notice="start_failed";changed=true;}
        if(item.start_requested&&item.known&&!item.Busy()){item.start_requested=false;if(!item.running)Begin(item,"Start");changed=true;}
        const auto command=cred::next_proxy_command(item,item.Busy(),refresh,&item==Selected());
        if(command!=cred::ProxyCommand::None){
            if(command==cred::ProxyCommand::Stop)item.stop_requested=false;
            Begin(item,cred::proxy_command_name(command));changed=true;
        }
    }return changed;
}
// 只数 owned 且最后已确认运行的实例；unknown 的保留策略另由 Unknown/RetainHost 处理。
size_t ProxyRuntime::RunningCount()const{size_t n=0;for(const auto& p:instances_)if(p.second->owned&&p.second->running)++n;return n;}
bool ProxyRuntime::Running()const{return RunningCount()!=0;}
bool ProxyRuntime::Unknown()const{for(const auto& p:instances_)if(p.second->owned&&!p.second->known)return true;return false;}
bool ProxyRuntime::Busy()const{for(const auto& p:instances_)if(p.second->Busy())return true;return false;}
std::wstring ProxyRuntime::Summary()const{
    if(Unknown()||std::any_of(instances_.begin(),instances_.end(),[](const auto& p){return !p.second->known;}))return locale::Text(L"ui.state_pending_retaining_the_last_confirmed_state_and_checking_again");
    if(Busy())return locale::Text(L"ui.starting_stopping_checking");
    return Running()?locale::Text(L"ui.on_managed_instances")+std::to_wstring(RunningCount()):L"OFF";
}
} // namespace cred::ui
