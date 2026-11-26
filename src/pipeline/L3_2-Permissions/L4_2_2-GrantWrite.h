// CAS（比较预期版本后写入）用于拒绝过期提交；具体比较修订号还是尾事件，以本文件接口为准。
// 授权唯一写入口：目标锁→重读→尾事件 CAS→候选重放→一次替换。
// 默认 dry_run 不替换授权文件，但实现仍可使用锁/候选临时文件完成校验；不是完全无 I/O。
// 它不接触凭证秘密；调用入口负责批准与认证，writer 负责事件和并发一致性。
#pragma once

#include <filesystem>
#include <string>

#include <nlohmann/json.hpp>

#include "pipeline/L3_2-Permissions/L4_2_1-Grants.h"

namespace cred {

// grants 单写入口：锁内读旧内容 -> 候选校验 -> 原子替换。
// 默认 dry_run；不替换正式授权文件，不接触 credential secret。

// expected_event_id 对应目标设备分区文件的物理尾；expect_empty 与它互斥，不能传目录汇总伪尾。
struct GrantWriteOptions {
// 既可为单文件也可为授权目录；目录模式选择设备分区，CAS 仍针对最终物理文件。
    std::filesystem::path grants;
// true 只校验候选不替换正式文件；不应因为 ok=true 就报告授权已签发。
    bool dry_run = true;
    std::string expected_event_id;  // CAS：当前尾部 event_id
    bool expect_empty = false;      // 首次写入
};

// 新撤销事件的身份和操作者资料；grant_id 由函数参数另给，不要与 event_id 混用。
struct GrantRevokeSpec {
    std::string event_id;
    std::string revoked_at;       // 空=now_iso8601_utc()
    std::string revoked_by_type;  // 默认 human
    std::string revoked_by_id;
    std::string reason;
};

// ok 可表示 dry run 成功，applied 才表示持久化；code/exit_code 比单看 error 更可靠。
struct GrantWriteResult {
    bool ok = false;
    bool applied = false;
    std::string code;
// 默认构造的 0 不说明成功；必须先看 ok/code，不能仅凭 exit_code 默认值继续执行。
    int exit_code = 0;
    std::string id;
    std::string event_id;
    std::string tail_event_id;
    std::string error;  // 不含 reason/note 原文
};

// issue_json 借用；函数严格解析为 issue，冲突/锁忙/候选失败返回结果而非打印秘密。
GrantWriteResult issue_grant(const GrantWriteOptions& options,
                             const nlohmann::json& issue_json);

// 按 grant_id 定位原签发事件，构造匹配不可变字段的 revoke；不删除原 issue。
GrantWriteResult revoke_grant(const GrantWriteOptions& options,
                              const std::string& grant_id,
                              const GrantRevokeSpec& revoke);

// Empty means unrestricted, so it is not a subset of a finite limit.
// 有限上限下 proposed 为空意味着试图取消限制，因此不是合法缩限。
bool grant_models_subset(const std::vector<std::string>& proposed,
                         const std::vector<std::string>& limit);

// Validate a human-narrowed action/operation/model scope against a candidate
// ceiling. Other grant fields are compared separately by the UI writer.
// true 仅表示动作/操作/模型子集；主体/资源/时间等其他字段由用例另比，false 时 code 说明原因。
bool grant_scope_subset(const GrantEvent& proposed, const GrantEvent& ceiling,
                        std::string& code);

// Revoke old + issue restricted replacement in one locked/CAS atomic write.
// 保留主体/资源/动作和到期上限；新事件使用新 ID/签发人/签发时刻，已过去的 not_before 推进到新签发时刻。
// 旧授权撤销与新授权签发合并到同一目标文件候选中；目录其他文件不构成同一事务。
GrantWriteResult narrow_grant_models(const GrantWriteOptions& options,
    const std::string& grant_id, const std::vector<std::string>& models,
    const std::string& replacement_id, const std::string& issue_event_id,
    const GrantRevokeSpec& revoke);

}  // namespace cred
