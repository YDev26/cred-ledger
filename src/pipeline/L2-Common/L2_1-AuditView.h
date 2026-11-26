// 审计阅读/导出的展示契约，面向有限元数据，不把原始审计 JSON 直接交给 UI。
// 读取支持多来源、筛选和有界分页；导出保存还要保护来源文件身份与目标旧快照。
#pragma once
#include <filesystem>
#include <cstdint>
#include <string>
#include <vector>

namespace cred {
// 只保留允许显示的请求元数据；没有 body、headers、query、note 或原始错误字段。
struct RequestAuditRow {
    std::string ts, subject, resource, service, action, result, model, grant, request;
    int status=0;
    long long bytes=0, duration_ms=0;
    int64_t timestamp_ms=0; // Internal sort/display value; never exported as a new field.
};
// ok 表示读取成功；truncated 说明扫描范围被截断，more 只说明还有下一页，二者不能互换。
struct RequestAuditPage {
    bool ok=false, truncated=false, more=false;
    size_t malformed=0;
    std::string code;
    std::vector<RequestAuditRow> rows;
};
// Exact fields intersect; free text matches projected metadata only.
struct RequestAuditFilter {std::string text,subject,resource,service,model,result;};
RequestAuditPage read_request_audits(const std::vector<std::filesystem::path>& paths,
    const RequestAuditFilter& filter={},size_t page=0,size_t page_size=50);
std::string export_request_audit(const std::vector<RequestAuditRow>& rows);
// 确认前观察到的目标状态，用于保存前比较；不是一个持锁的文件事务。
struct AuditExportSnapshot {bool valid=false,exists=false;std::string content;};
AuditExportSnapshot inspect_audit_export_target(const std::filesystem::path& path);
// Sources are mandatory: core protects their file identities (including link
// aliases) while saving a projected export. No source content is rewritten.
// sources 不可省略：目标即使换了路径也可能是来源的硬链接，必须按文件身份阻止覆盖。
bool save_request_audit_export(const std::filesystem::path& path,const AuditExportSnapshot& original,
    const std::vector<RequestAuditRow>& rows,const std::vector<std::filesystem::path>& sources,
    std::filesystem::path& backup,std::string& code);
// Latest first, bounded tail, allowlisted metadata only. Filters use projected
// fields, never body/headers/query/note/raw error; no network requests.
RequestAuditPage read_request_audit(const std::filesystem::path& path,
    const std::string& filter={}, const std::string& result={}, size_t page=0, size_t page_size=50);
}
