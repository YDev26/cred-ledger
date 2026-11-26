// 按显式字段组装一行本地审计，追加成功后发布 Audit 刷新信号。
// 轮转是容量控制，通知是 UI 提示；两者都不代表跨进程事务或持久性确认。
#include "pipeline/L2-Common/L2_1-FolderAudit.h"
#include "pipeline/L1-Core/L1-Events.h"

#include <string>
#include <system_error>

#include <nlohmann/json.hpp>

#include "pipeline/L2-Common/L2_1-FolderSupport.h"
#include "pipeline/L2-Common/L2_2-Platform.h"
#include "pipeline/L1-Core/L1-ModelPolicy.h"

namespace cred {
namespace {

// 只移除换行/空字符并限长，不能识别任意秘密；调用方仍须只传固定安全短语。
std::string SanitizeNote(std::string note) {
    for (char& c : note) {
        if (c == '\r' || c == '\n' || c == '\0') c = ' ';
    }
    if (note.size() > 200) note.resize(200);
    return note;
}

}  // namespace

std::filesystem::path folder_audit_path() {
    return cred_audit_dir() / "audit.jsonl";
}

bool append_folder_audit(const std::string& machine,
                         const FolderAuditEvent& event, std::string& error) {
    return append_folder_audit_to(folder_audit_path(),machine,event,error);
}
bool append_folder_audit_to(const std::filesystem::path& path,const std::string& machine,
                            const FolderAuditEvent& event,std::string& error) {
// 先尝试轮转再追加；轮转错误未单独传播，追加结果才是本函数返回依据。
    rotate_file_backup(path, 1024 * 1024);

    nlohmann::json j;
    j["ts"] = now_iso8601_utc();
    j["device"] = machine.empty() ? current_machine() : machine;
    if (!event.credential_id.empty()) j["credential_id"] = event.credential_id;
    if (!event.ai_id.empty()) j["ai_id"] = event.ai_id;
    j["action"] = event.action;
    j["caller"] = event.caller;
    j["result"] = event.result;
    if (!event.request_id.empty()) j["request_id"] = event.request_id;
    if (!event.run_id.empty()) j["run_id"] = event.run_id;
    if (!event.grant_id.empty()) j["grant_id"] = event.grant_id;
    if (!event.event_id.empty()) j["event_id"] = event.event_id;
    if (!event.service_id.empty()) j["service_id"] = event.service_id;
    if (valid_model_id(event.model)) j["model"] = event.model;
    if (!event.http_method.empty()) j["http_method"] = event.http_method;
    if (!event.http_path.empty()) j["http_path"] = event.http_path;
    if (event.http_status > 0) j["http_status"] = event.http_status;
    if (event.bytes > 0) j["bytes"] = event.bytes;
    if (event.duration_ms > 0) j["duration_ms"] = event.duration_ms;
    const std::string note = SanitizeNote(event.note);
    if (!note.empty()) j["note"] = note;
// 先追加成功再通知，避免 UI 在写入失败时把不存在的新事件当作已保存。
    const bool saved=append_line(path, j.dump(), error);
    if(saved) Changes().Publish(ChangeKind::Audit);
    return saved;
}

}  // namespace cred
