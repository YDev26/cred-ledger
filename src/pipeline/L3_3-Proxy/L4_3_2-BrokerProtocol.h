// Broker JSON 响应与审计事件的轻量构造函数；只装配值，不执行认证、授权或落盘。
// ordered_json 保留既有字段顺序；输出中的 grant/event ID 用来追溯决策，不是可复用令牌。
// message/note 由调用方提供，必须已经过信息边界审查，不能传原请求或秘密。
#pragma once
#include "pipeline/L2-Common/L2_1-FolderAudit.h"
#include <nlohmann/json.hpp>
namespace cred {
// 失败结构：空追踪 ID 省略；exit_code 由调用方选择，函数不会重判错误类别。
inline nlohmann::ordered_json broker_denial(const std::string& request_id, const std::string& code,
                 int exit_code, const std::string& message,
                 const std::string& grant_id = {},
                 const std::string& event_id = {}) {
    nlohmann::ordered_json response;
    response["request_id"] = request_id;
    response["allow"] = false;
    response["code"] = code;
    response["exit_code"] = exit_code;
    if (!grant_id.empty()) response["grant_id"] = grant_id;
    if (!event_id.empty()) response["event_id"] = event_id;
    response["message"] = message;
    return response;
}

// 将 output 移入成功响应；allow=true 只表达调用方完成的决定，不自行验证执行结果。
inline nlohmann::ordered_json broker_success(const std::string& request_id,
    const std::string& grant_id, const std::string& event_id,
    const std::string& message, nlohmann::ordered_json output) {
    nlohmann::ordered_json response;
    response["request_id"] = request_id;
    response["allow"] = true;
    response["code"] = "allow";
    response["exit_code"] = 0;
    response["grant_id"] = grant_id;
    response["event_id"] = event_id;
    response["message"] = message;
    response["output"] = std::move(output);
    return response;
}

// 返回独立事件值；HTTP 路径应不含 query，bytes/duration 口径由执行阶段确定。
inline FolderAuditEvent broker_audit_event(const std::string& resource_id,const std::string& result,
    const std::string& note,const std::string& request_id={},const std::string& run_id={},
    const std::string& grant_id={},const std::string& event_id={},const std::string& service_id={},
    const std::string& http_method={},const std::string& http_path={},int http_status=0,size_t bytes=0,long long duration_ms=0){
    FolderAuditEvent event;
    event.credential_id = resource_id;
    event.action = "exec";
    event.caller = "broker";
    event.result = result;
    event.note = note;
    event.request_id = request_id;
    event.run_id = run_id;
    event.grant_id = grant_id;
    event.event_id = event_id;
    event.service_id = service_id;
    event.http_method = http_method;
    event.http_path = http_path;
    event.http_status = http_status;
    event.bytes = bytes;
    event.duration_ms = duration_ms;
    return event;
}
}
