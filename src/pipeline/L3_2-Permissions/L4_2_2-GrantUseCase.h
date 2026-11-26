// CAS（比较预期版本后写入）用于拒绝过期提交；具体比较修订号还是尾事件，以本文件接口为准。
// 把候选、人工确认、确认后重验和唯一 writer 连接为授权用例。
// 预览相同、范围包含、重复授权分别有不同判据；不能以显示摘要相同代替完整比较。
#pragma once
#include "pipeline/L3_2-Permissions/L4_2_1-AiBindings.h"
#include "pipeline/L3_2-Permissions/L4_2_2-GrantWrite.h"
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include <functional>

namespace cred {
// 模型比较有方向：a.models 必须是 b.models 的子集；名称虽为 same，也不是完整事件的对称相等。
bool same_permission(const GrantEvent& a,const GrantEvent& b);
// 检查是否没有超出候选上限，不负责事件时间/ID生成或持久化。
bool permission_within(const GrantEvent& event,const GrantEvent& ceiling);
// 从 plan 拷贝解析出的候选并移除 AI 敏感动作；返回拥有值，不借用 plan 的 JSON。
std::vector<GrantEvent> permission_candidates(const AiPlanResult& plan);
// fresh.ok 且存在覆盖所选事件范围和 expiry 的新候选才为 true；不读取文件，由调用者提供 fresh。
bool revalidate_ai_permission(const GrantEvent& event,int64_t expiry,const AiPlanResult& fresh);
// 只是给 UI 的重复提示，不是授权 evaluator；不能凭它返回 true 就执行请求。
bool permission_already_granted(const GrantStore& store,const GrantEvent& candidate,int64_t now);
// 仅借用当前 store；UI 同步投影重复授权标识，不跨刷新保存指针。
// 返回 store 内借用指针或 nullptr；重载/修改 store 后失效，且该提示不代替请求级全部验证。
const Grant* find_active_permission(const GrantStore& store,const GrantEvent& candidate,int64_t now);
// 确认由 UI 显式传入；确认后才重读/重验，最后调用唯一 writer。
GrantWriteResult issue_reviewed_permission(const GrantEvent& event,const GrantWriteOptions& options,
    bool confirmed,const std::function<bool()>& revalidate);
// 由装配注入最新目录读取与时间，回调同步调用；不要捕获已关闭窗口的借用状态。
struct HumanPermissionEnvironment {
    std::function<FolderLoad()> load_catalog;
    std::function<int64_t()> now;
};
struct HumanPermissionResult {
    GrantWriteResult write;
    std::string validation_code,duplicate_id;
};
// 确认后重载目录校验主体/资源；displayed_store 仅是重复项提示基线，最终并发冲突仍由 writer CAS 拒绝。
HumanPermissionResult issue_human_permission(const GrantEvent& event,const GrantWriteOptions& options,
    bool confirmed,const GrantStore& displayed_store,const HumanPermissionEnvironment& environment);
// 就地更新事件草稿并清掉旧 constraints 后设置新范围；这是纯内存操作，尚未签发。
void set_human_permission_scope(GrantEvent& event,const std::string& subject,const std::string& node,
    const std::string& run,const std::string& type,const std::string& resource,int revision,int action,
    const std::vector<std::string>& models);
}
