// Git helper 安装/移除的同步用例契约，将“人工确认→计划/冲突→写入”与具体进程执行分开。
// 回调由 UI/CLI 提供，输入 options 只读借用；用例不直接运行 Git 或加载秘密。
// 结果区分取消、失败阶段和已应用，不能把 cancelled 当作写入失败后重试。
#pragma once
#include "pipeline/L1-Core/L1-GitTypes.h"
#include <functional>
namespace cred {
// build 只预览；apply/remove 才产生外部 Git 配置副作用。回调须同步完成并返回错误说明。
struct GitCommandDependencies {
    std::function<bool(const GitHelperOptions&,GitHelperPlan&,std::string&)> build;
    std::function<bool(const GitHelperOptions&,bool,std::string&)> apply;
    std::function<bool(const GitHelperOptions&,std::string&)> remove;
};
// 失败时保留最后到达阶段，便于 UI 说明失败在确认、计划、冲突还是写入。
enum class GitCommandStage { Confirmation, Plan, Conflict, Write, Complete };
// applied=true 仅在依赖报告成功后置位；错误由 error 承载，取消单独用 cancelled。
struct GitCommandResult {bool applied=false,cancelled=false;GitCommandStage stage=GitCommandStage::Confirmation;std::string error;};
// 回调只借用同步确认，不能省略或默认同意；Remove 独立，不读取 key/凭证夹。
// 首次确认后生成计划；已有不同 helper 时还需冲突确认，之后把 force 传给具体实现。
GitCommandResult install_git_helper(const GitHelperOptions& options,const std::function<bool()>& confirm,
    const std::function<bool()>& confirm_conflict,const GitCommandDependencies& dependencies);
// 只做独立移除确认再调用 remove，不为卸载重新读取已删除的凭证。
GitCommandResult remove_git_helper(const GitHelperOptions& options,const std::function<bool()>& confirm,
    const GitCommandDependencies& dependencies);
}
