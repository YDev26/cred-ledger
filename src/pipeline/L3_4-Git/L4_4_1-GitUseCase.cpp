// 实现 Git helper 写入动作的确认顺序，借由依赖回调复用同一套 UI/CLI 用例。
// 未确认立即返回 cancelled；冲突允许覆盖与普通安装是两个独立确认意图。
// 所有调用同步执行，局部 plan/result 由本次调用拥有；异常不在这里统一捕获。
#include "pipeline/L3_4-Git/L4_4_1-GitUseCase.h"
namespace cred {
GitCommandResult install_git_helper(const GitHelperOptions& options,const std::function<bool()>& confirm,
    const std::function<bool()>& confirm_conflict,const GitCommandDependencies& dependencies){
    GitCommandResult result;
    if(!confirm()){result.cancelled=true;return result;}
// 先确认再生成最新计划；具体依赖可在确认与写入之间重新核对原记录快照。
    GitHelperPlan plan;result.stage=GitCommandStage::Plan;
    if(!dependencies.build(options,plan,result.error))return result;
    bool force=false;
    if(plan.conflict){result.stage=GitCommandStage::Conflict;
        if(!confirm_conflict()){result.cancelled=true;return result;}force=true;}
// 实际副作用由 apply 负责；结果成功前不提前标记 applied，也不在用例层自动重试。
    result.stage=GitCommandStage::Write;
    if(!dependencies.apply(options,force,result.error))return result;
    result.applied=true;result.stage=GitCommandStage::Complete;return result;
}
// 移除不需要 build 预览凭证；具体 remove 通过明确 URL/作用域定位已安装项。
GitCommandResult remove_git_helper(const GitHelperOptions& options,const std::function<bool()>& confirm,
    const GitCommandDependencies& dependencies){
    GitCommandResult result;
    if(!confirm()){result.cancelled=true;return result;}
    result.stage=GitCommandStage::Write;
    if(!dependencies.remove(options,result.error))return result;
    result.applied=true;result.stage=GitCommandStage::Complete;return result;
}
}
