// CAS（比较预期版本后写入）用于拒绝过期提交；具体比较修订号还是尾事件，以本文件接口为准。
// 签发、撤销与模型缩限都走事件候选重放再替换，不直接修改旧事件。
// 同文件锁覆盖读/CAS/写；目录模式先用 store 锁防止跨分区 ID 冲突，再进入目标文件 writer。
// 这是遵守协议 writer 间的协调，不宣称可阻止任意外部文件编辑。
#include "pipeline/L3_2-Permissions/L4_2_2-GrantWrite.h"

#include <atomic>
#include <algorithm>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iterator>
#include <string>
#include <system_error>
#include <utility>
#include <vector>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include "pipeline/L2-Common/L2_1-FolderSupport.h"
#include "pipeline/L3_2-Permissions/L4_2_1-Grants.h"

namespace cred {
namespace {

class GrantFileLock {
  public:
    GrantFileLock() = default;
    ~GrantFileLock() {
        if (handle_ != INVALID_HANDLE_VALUE) CloseHandle(handle_);
    }
    GrantFileLock(const GrantFileLock&) = delete;
    GrantFileLock& operator=(const GrantFileLock&) = delete;

    bool Acquire(const std::filesystem::path& grants, std::string& code,
                 int& exit_code, std::string& error) {
        std::error_code ec;
        const std::filesystem::path parent = grants.parent_path();
        if (!parent.empty()) {
            std::filesystem::create_directories(parent, ec);
            if (ec) {
                code = "write_failed";
                exit_code = 18;
                error = "无法创建 grants 目录";
                return false;
            }
        }
        const std::wstring name = grants.filename().wstring() + L".lock";
        const std::filesystem::path lock = parent / name;
        handle_ = CreateFileW(lock.wstring().c_str(),
                              GENERIC_READ | GENERIC_WRITE, 0, nullptr,
                              OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        if (handle_ == INVALID_HANDLE_VALUE) {
            const DWORD last = GetLastError();
            if (last == ERROR_SHARING_VIOLATION ||
                last == ERROR_LOCK_VIOLATION) {
                code = "lock_busy";
                exit_code = 17;
                error = "grants 文件被其他写入者占用";
            } else {
                code = "write_failed";
                exit_code = 18;
                error = "无法获取 grants 锁";
            }
            return false;
        }
        return true;
    }

  private:
    HANDLE handle_ = INVALID_HANDLE_VALUE;
};

GrantWriteResult Failure(const std::string& code, int exit_code,
                         const std::string& error) {
    GrantWriteResult result;
    result.ok = false;
    result.applied = false;
    result.code = code;
    result.exit_code = exit_code;
    result.error = error;
    return result;
}

GrantWriteResult FromStoreError(const GrantStore& store) {
    const int exit_code = store.error_code == "chain_conflict" ? 14 : 10;
    return Failure(store.error_code.empty() ? "grants_invalid" : store.error_code,
                   exit_code, store.error);
}

bool ValidateOptions(const GrantWriteOptions& options,
                     GrantWriteResult& result) {
    if (options.grants.empty()) {
        result = Failure("usage", 2, "缺少 grants 路径");
        return false;
    }
    if (options.expect_empty && !options.expected_event_id.empty()) {
        result = Failure("usage", 2,
                         "expect_empty 与 expected_event_id 不能同时使用");
        return false;
    }
    if (!options.expect_empty && options.expected_event_id.empty()) {
        result = Failure("usage", 2,
                         "需要 expected_event_id 或 expect_empty");
        return false;
    }
    return true;
}

bool ReadRaw(const std::filesystem::path& path, bool& exists, std::string& raw,
             std::string& error) {
    std::error_code ec;
    exists = std::filesystem::exists(path, ec);
    if (ec) {
        error = "无法检查 grants 文件";
        return false;
    }
    if (!exists) {
        raw.clear();
        return true;
    }
    if (!std::filesystem::is_regular_file(path, ec) || ec) {
        error = "grants 路径不是普通文件";
        return false;
    }
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        error = "无法读取 grants 文件";
        return false;
    }
    raw.assign(std::istreambuf_iterator<char>(in),
               std::istreambuf_iterator<char>());
    if (in.bad()) {
        error = "读取 grants 文件失败";
        return false;
    }
    return true;
}

// 比较确认时看到的物理尾，任何后来追加都使旧提交冲突；不能只比较同一 grant 的 rev。
bool CheckCas(const GrantWriteOptions& options, const GrantStore& store,
              GrantWriteResult& result) {
    if (options.expect_empty) {
        if (!store.tail_event_id.empty()) {
            result = Failure("cas_conflict", 15, "grants 文件不是空文件");
            return false;
        }
        return true;
    }
    if (store.tail_event_id != options.expected_event_id) {
        result = Failure("cas_conflict", 15, "expected_event_id 不匹配");
        return false;
    }
    return true;
}

bool BuildCandidate(const std::string& raw, bool exists,
                    const nlohmann::ordered_json& event, std::string& content,
                    std::string& error) {
    content = exists ? raw : std::string();
    if (!content.empty() && content.back() != '\n') content.push_back('\n');
    content += event.dump();
    content.push_back('\n');
    if (content.size() > 16 * 1024 * 1024) {
        error = "grants 文件过大";
        return false;
    }
    return true;
}

const Grant* FindGrant(const GrantStore& store, const std::string& id) {
    for (const Grant& grant : store.grants) {
        if (grant.issue.id == id) return &grant;
    }
    return nullptr;
}

bool ValidateCandidate(const std::string& content,
                       const std::filesystem::path& temp_path,
                       GrantStore& candidate, bool& loaded,
                       std::string& error) {
    loaded = false;
    if (!write_text_atomic(temp_path, content, error)) return false;
    candidate = load_grants(temp_path);
    std::error_code ec;
    std::filesystem::remove(temp_path, ec);
    loaded = true;
    if (!candidate.ok) {
        error = candidate.error;
        return false;
    }
    return true;
}

bool ValidateIssueCandidate(const GrantStore& candidate,
                            const GrantEvent& event,
                            GrantWriteResult& result) {
    const Grant* grant = FindGrant(candidate, event.id);
    if (!grant || grant->issue.event_id != event.event_id ||
        grant->has_revoke) {
        result = Failure("write_conflict", 16, "候选 issue 未正确写入");
        return false;
    }
    return true;
}

bool ValidateRevokeCandidate(const GrantStore& candidate,
                             const std::string& id,
                             const std::string& event_id,
                             GrantWriteResult& result) {
    const Grant* grant = FindGrant(candidate, id);
    if (!grant || !grant->has_revoke ||
        grant->revoke.event_id != event_id ||
        grant->revoke.prev_event_id != grant->issue.event_id) {
        result = Failure("write_conflict", 16, "候选 revoke 未正确写入");
        return false;
    }
    return true;
}

// dry_run 返回有效候选但不替换正式目标；applied 只能在真实替换成功后为真。
GrantWriteResult Finish(const GrantWriteOptions& options,
                        const std::string& id, const std::string& event_id,
                        const std::string& content, const char* success_code) {
    GrantWriteResult result;
    result.ok = true;
    result.applied = false;
    result.code = "dry_run";
    result.exit_code = 0;
    result.id = id;
    result.event_id = event_id;
    result.tail_event_id = event_id;
    if (options.dry_run) return result;

    std::string error;
    if (!write_text_atomic(options.grants, content, error)) {
        return Failure("write_failed", 18, error);
    }
    result.applied = true;
    result.code = success_code;
    return result;
}

std::filesystem::path CandidatePath(const std::filesystem::path& grants) {
    static std::atomic<unsigned long> counter{0};
    std::wstring name = grants.filename().wstring();
    name += L".candidate-";
    name += std::to_wstring(GetCurrentProcessId());
    name += L"-";
    name += std::to_wstring(counter.fetch_add(1));
    return grants.parent_path() / name;
}

// 签发和撤销共用文件锁、读取、CAS、候选重放及原子写入；锁覆盖整个管线。
GrantWriteResult WriteGrantEvent(const GrantWriteOptions& options,
                                 GrantEvent event, const GrantRevokeSpec* revoke) {
    GrantFileLock lock;
    std::string lock_error;
    int lock_exit = 0;
    std::string lock_code;
    if (!lock.Acquire(options.grants, lock_code, lock_exit, lock_error)) {
        return Failure(lock_code, lock_exit, lock_error);
    }

    bool exists = false;
    std::string raw;
    std::string io_error;
    if (!ReadRaw(options.grants, exists, raw, io_error)) {
        return Failure("grants_unreadable", 10, io_error);
    }
    if (!exists && revoke) return Failure("grants_unreadable", 10, "grants 文件不存在");

    GrantStore store;
    if (exists) {
        store = load_grants(options.grants);
        if (!store.ok) return FromStoreError(store);
    } else {
        store.ok = true;
    }

    GrantWriteResult result;
    if (!CheckCas(options, store, result)) {
        result.tail_event_id = store.tail_event_id;
        return result;
    }

    if (revoke) {
        const Grant* grant = FindGrant(store, event.id);
        if (!grant) return Failure("write_conflict", 16, "grant 不存在");
        if (grant->has_revoke) return Failure("write_conflict", 16, "grant 已撤销");
        event = grant->issue;
        event.event_id = revoke->event_id;
        event.rev = 2;
        event.op = "revoke";
        event.prev_event_id = grant->issue.event_id;
        event.state = "revoked";
        event.revoked_at = revoke->revoked_at.empty() ? now_iso8601_utc() : revoke->revoked_at;
        event.revoked_by_type = revoke->revoked_by_type.empty() ? "human" : revoke->revoked_by_type;
        event.revoked_by_id = revoke->revoked_by_id;
        event.revoke_reason = revoke->reason;
    }

    const nlohmann::ordered_json event_json = grant_event_json(event);
    std::string content;
    if (!BuildCandidate(raw, exists, event_json, content, io_error)) {
        return Failure("write_failed", 18, io_error);
    }

    GrantStore candidate;
    bool loaded = false;
    const std::filesystem::path temp = CandidatePath(options.grants);
    if (!ValidateCandidate(content, temp, candidate, loaded, io_error)) {
        if (loaded) return FromStoreError(candidate);
        return Failure("write_failed", 18, io_error);
    }
    const bool valid = revoke
        ? ValidateRevokeCandidate(candidate, event.id, event.event_id, result)
        : ValidateIssueCandidate(candidate, event, result);
    if (!valid) return result;

    return Finish(options, event.id, event.event_id, content, revoke ? "revoked" : "issued");
}

// 先锁目录 store，再聚合检查全局 ID，最后按 execution_node_id 定位文件；CAS 仍保持分区局部。
GrantWriteResult WritePartition(const GrantWriteOptions& options,const GrantEvent* issue,
    const std::string& id,const std::vector<std::string>& new_events,
    const std::function<GrantWriteResult(const GrantWriteOptions&)>& write){
    GrantFileLock lock;std::string code,error;int exit=0;
    if(!lock.Acquire(options.grants/L".store",code,exit,error))return Failure(code,exit,error);
    const auto store=load_grant_directory(options.grants);if(!store.ok)return FromStoreError(store);
    const auto* current=FindGrant(store,id);
    if(issue&&current)return Failure("write_conflict",16,"grant ID 已存在");
    if(!issue&&!current)return Failure("write_conflict",16,"grant 不存在");
    for(const auto& grant:store.grants)for(const auto& event:new_events)
        if(event==grant.issue.event_id||(grant.has_revoke&&event==grant.revoke.event_id))return Failure("write_conflict",16,"event ID 已存在");
    const auto& node=issue?issue->execution_node_id:current->issue.execution_node_id;
    if(node.size()>100)return Failure("usage",2,"执行设备 ID 超过100个UTF-8字节");
    auto target=options;target.grants=grant_partition(options.grants,node);
    return write(target);
}

}  // namespace

GrantWriteResult issue_grant(const GrantWriteOptions& options,
                             const nlohmann::json& issue_json) {
    GrantWriteResult result;
    if (!ValidateOptions(options, result)) return result;
    GrantEvent event;
    std::string parse_error;
    if (!parse_grant_event(issue_json, event, parse_error)) {
        return Failure("grants_invalid", 10, parse_error);
    }
    if (event.op != "issue" || event.rev != 1 ||
        !event.prev_event_id.empty() || event.state != "active") {
        return Failure("usage", 2, "issue 命令需要 op=issue 事件");
    }
    std::error_code ec;
    if(std::filesystem::is_directory(options.grants,ec))return WritePartition(options,&event,event.id,{event.event_id},
        [&](const auto& target){return issue_grant(target,issue_json);});
    return WriteGrantEvent(options, std::move(event), nullptr);
}

GrantWriteResult revoke_grant(const GrantWriteOptions& options,
                              const std::string& grant_id,
                              const GrantRevokeSpec& revoke) {
    GrantWriteResult result;
    if (!ValidateOptions(options, result)) return result;
    if (grant_id.empty()) return Failure("usage", 2, "缺少 grant id");
    if (revoke.event_id.empty()) return Failure("usage", 2, "缺少 event_id");
    if (revoke.revoked_by_id.empty()) {
        return Failure("usage", 2, "缺少 revoked_by_id");
    }
    if (revoke.reason.empty()) return Failure("usage", 2, "缺少 reason");
    const std::string revoked_by_type =
        revoke.revoked_by_type.empty() ? "human" : revoke.revoked_by_type;
    if (revoked_by_type != "human" && revoked_by_type != "ai") {
        return Failure("usage", 2, "revoked_by_type 非法");
    }

    std::error_code ec;
    if(std::filesystem::is_directory(options.grants,ec))return WritePartition(options,nullptr,grant_id,{revoke.event_id},
        [&](const auto& target){return revoke_grant(target,grant_id,revoke);});

    GrantEvent event;
    event.id = grant_id;
    return WriteGrantEvent(options, std::move(event), &revoke);
}

bool grant_models_subset(const std::vector<std::string>& proposed,
                         const std::vector<std::string>& limit) {
    if (limit.empty()) return true;
    if (proposed.empty()) return false;
    return std::all_of(proposed.begin(), proposed.end(), [&](const auto& model) {
        return std::find(limit.begin(), limit.end(), model) != limit.end();
    });
}

bool grant_scope_subset(const GrantEvent& proposed, const GrantEvent& ceiling,
                        std::string& code) {
    code.clear();
    if (proposed.actions.empty()) { code = "actions_empty"; return false; }
    for (const auto& action : proposed.actions)
        if (std::find(ceiling.actions.begin(), ceiling.actions.end(), action) ==
            ceiling.actions.end()) {
            code = "action_expanded";
            return false;
        }
    for (const auto& operation : proposed.constraints.operation_ids)
        if (std::find(ceiling.constraints.operation_ids.begin(),
                      ceiling.constraints.operation_ids.end(), operation) ==
            ceiling.constraints.operation_ids.end()) {
            code = "operation_expanded";
            return false;
        }
    const bool needs_operation =
        std::find(proposed.actions.begin(), proposed.actions.end(), "use_credential") !=
            proposed.actions.end() ||
        std::find(proposed.actions.begin(), proposed.actions.end(), "proxy_exec") !=
            proposed.actions.end();
    if (needs_operation && proposed.constraints.operation_ids.empty()) {
        code = "operation_required";
        return false;
    }
    if (!grant_models_subset(proposed.constraints.models,
                             ceiling.constraints.models)) {
        code = "models_expanded";
        return false;
    }
    return true;
}

// 缩限不是改旧事件：同一候选里撤销旧授权并签发更窄新授权，失败不能只留下其中半步。
GrantWriteResult narrow_grant_models(const GrantWriteOptions& options,
    const std::string& grant_id, const std::vector<std::string>& models,
    const std::string& replacement_id, const std::string& issue_event_id,
    const GrantRevokeSpec& revoke) {
    GrantWriteResult result;
    if (!ValidateOptions(options, result)) return result;
    if (replacement_id.empty() || issue_event_id.empty() || revoke.event_id.empty() ||
        revoke.revoked_by_id.empty() || revoke.reason.empty() || models.empty() ||
        (!revoke.revoked_by_type.empty() && revoke.revoked_by_type != "human"))
        return Failure("usage", 2, "收窄需要模型、唯一标识和人工签发人");
    std::error_code ec;
    if(std::filesystem::is_directory(options.grants,ec))return WritePartition(options,nullptr,grant_id,{revoke.event_id,issue_event_id},
        [&](const auto& target){
            const auto store=load_grants(options.grants);
            if(FindGrant(store,replacement_id))return Failure("write_conflict",16,"replacement ID 已存在");
            return narrow_grant_models(target,grant_id,models,replacement_id,issue_event_id,revoke);
        });
    GrantFileLock lock;
    std::string code, error; int exit_code = 0;
    if (!lock.Acquire(options.grants, code, exit_code, error)) return Failure(code, exit_code, error);
    bool exists = false; std::string raw;
    if (!ReadRaw(options.grants, exists, raw, error) || !exists)
        return Failure("grants_unreadable", 10, "无法读取 grants");
    const auto store = load_grants(options.grants);
    if (!store.ok) return FromStoreError(store);
    if (!CheckCas(options, store, result)) return result;
    const auto* grant = FindGrant(store, grant_id);
    if (!grant || grant->has_revoke || grant->issue.expires_epoch <= static_cast<int64_t>(std::time(nullptr)))
        return Failure("grant_inactive", 16, "授权已到期或撤销");
    if (!grant_models_subset(models, grant->issue.constraints.models))
        return Failure("models_expanded", 16, "模型范围不能扩大");
    // Do not perpetuate privileged AI grants through this UI operation.
    if (grant->issue.subject_type == "ai" &&
        (std::find(grant->issue.actions.begin(), grant->issue.actions.end(), "read_secret") != grant->issue.actions.end() ||
         std::find(grant->issue.actions.begin(), grant->issue.actions.end(), "modify_resource") != grant->issue.actions.end()))
        return Failure("ai_action_denied", 16, "AI 敏感动作不可重新签发");
    auto revoked = grant->issue;
    revoked.rev = 2; revoked.op = "revoke"; revoked.state = "revoked";
    revoked.prev_event_id = grant->issue.event_id; revoked.event_id = revoke.event_id;
    revoked.revoked_at = now_iso8601_utc(); revoked.revoked_by_type = "human";
    revoked.revoked_by_id = revoke.revoked_by_id; revoked.revoke_reason = revoke.reason;
    auto issued = grant->issue;
    issued.id = replacement_id; issued.event_id = issue_event_id;
    issued.constraints.models = models;
    issued.issued_by_type = "human"; issued.issued_by_id = revoke.revoked_by_id;
    issued.reason = "model restriction of " + grant_id;
    issued.issued_at = revoked.revoked_at;
    if (issued.not_before_epoch < static_cast<int64_t>(std::time(nullptr))) issued.not_before = issued.issued_at;
    // Preserve the expiry and any future not-before boundary.
    GrantEvent parsed;
    if (!parse_grant_event(grant_event_json(issued), parsed, error))
        return Failure("grants_invalid", 10, error);
    std::string intermediate, content;
    if (!BuildCandidate(raw, true, grant_event_json(revoked), intermediate, error) ||
        !BuildCandidate(intermediate, true, grant_event_json(issued), content, error))
        return Failure("write_failed", 18, error);
    GrantStore candidate; bool loaded = false;
    if (!ValidateCandidate(content, CandidatePath(options.grants), candidate, loaded, error))
        return loaded ? FromStoreError(candidate) : Failure("write_failed", 18, error);
    if (!ValidateIssueCandidate(candidate, issued, result) ||
        !ValidateRevokeCandidate(candidate, grant_id, revoked.event_id, result)) return result;
    return Finish(options, issued.id, issued.event_id, content, "models_narrowed");
}

}  // namespace cred
