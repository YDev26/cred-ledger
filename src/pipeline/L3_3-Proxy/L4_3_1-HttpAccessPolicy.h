// HTTP 请求的模型证据及 binding 上限：只检查传入快照，不访问网络或写文件。
// 区分模型已知、缺失与不可验证；有限模型授权不能把“无法识别”当成“不受限制”。
// 发送前还需核对真实 wire 形态，避免校验的内容与实际注入认证后的请求不同。
#pragma once

#include <string>
#include <nlohmann/json.hpp>
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include "pipeline/L3_3-Proxy/L4_3_1-ServiceApi.h"

namespace cred {
// Known 表示允许的 JSON 请求形式中读到了有效 model；Missing 与 Opaque 是不同拒绝理由。
enum class HttpModelKind { Known, Missing, Opaque };
// ok 只说明检查过程有效；kind 决定能否证明模型，model 不代表访问已获授权。
struct HttpModelEvidence {
    bool ok = false;
    std::string code;
    std::string message;
    HttpModelKind kind = HttpModelKind::Opaque;
    std::string model;
    bool add_json_content_type = false;
};
// 只解析有限 POST 路径与 JSON 媒体类型；输出稳定错误码及是否应补 Content-Type。
HttpModelEvidence inspect_http_model(const nlohmann::json& input);

// allow 是 binding/placement 这一层的结论，仍须通过独立 grant 和服务白名单。
struct HttpBindingDecision {
    bool allow = false;
    std::string code;
    std::string message;
    bool model_limited = false;
};
// binding 必须来自认证选中 ID 的同次 FolderLoad，不另选授权、不读取文件。
HttpBindingDecision check_http_binding_limits(
    const nlohmann::json& binding, const FolderLoad& load,
    const std::string& credential_id, const std::string& canonical_node,
    const HttpModelEvidence& model);

// 服务认证注入之后的有限模型发送形式检查；不修改待发请求。
bool check_http_model_wire(const ServiceHttpRequest& request,
                           const nlohmann::json& signed_input);
}  // namespace cred
