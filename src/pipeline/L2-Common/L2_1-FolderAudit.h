// 本地操作审计的字段白名单契约；调用方只传事件元数据，不传秘密或完整请求。
// 此层写入是否失败由 bool/error 返回，是否阻止业务执行由各上层流程明确决定。
#pragma once

#include <cstddef>
#include <filesystem>
#include <string>

namespace cred {

// 凭证夹/提取器/GUI 的本地审计；不写 secret。
// note 只允许固定短语；字符串类型不会自动判断其内容是否含敏感信息。
struct FolderAuditEvent {
    std::string credential_id;
    std::string action;  // extract|exec|gui_reveal|credential_write|service_write|placement_write|ai_auth_key_write
    std::string caller;  // git-helper|ssh-helper|gui-show|gui-copy|cred-cli
    std::string result;  // ok|denied|error|missing
    std::string note;    // 固定短语；绝不写值
    // 可选关联字段；不含 secret。
    std::string ai_id;
    std::string request_id;
    std::string run_id;
    std::string grant_id;
    std::string event_id;
    // HTTP RPC 可选字段；不含 body/query/secret。
    std::string service_id;
    std::string model; // Existing request-audit metadata, same as Node gateway.
    std::string http_method;
    std::string http_path;
    int http_status = 0;
    size_t bytes = 0;
    long long duration_ms = 0;
};

std::filesystem::path folder_audit_path();

bool append_folder_audit(const std::string& machine,
                         const FolderAuditEvent& event, std::string& error);
// 显式目标用于受控调用方和测试；不表示仍保留已删除的 Native 后端。
// 显式目标供受控实例和测试注入，采用与默认审计相同的投影；不自动升级为可靠投递。
bool append_folder_audit_to(const std::filesystem::path& path,const std::string& machine,
                            const FolderAuditEvent& event,std::string& error);

}  // namespace cred
