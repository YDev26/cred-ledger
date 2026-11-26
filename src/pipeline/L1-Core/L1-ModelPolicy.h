// 模型标识的字节级格式检查，不做模型权限、存在性或网络可达性判断。
// 限制长度与特殊字符能减少任意文本进入审计/路径的风险；授权仍须另查 grant。
#pragma once
#include <algorithm>
#include <string>

namespace cred {
// Model names are bounded public identifiers, never arbitrary request text.
// Node 侧对应 L3_3-Proxy/L4_3_2-GatewayModelPolicy.mjs；跨语言实现需核对相同格式边界。
// 只接受 1..160 字节可见 ASCII，排除查询分隔符与通配符；不做 Unicode 规范化。
inline bool valid_model_id(const std::string& model) {
    return !model.empty() && model.size() <= 160 &&
        std::all_of(model.begin(), model.end(), [](unsigned char ch) {
            return ch >= 33 && ch <= 126 && ch != '?' && ch != '=' && ch != '&' && ch != '*';
        });
}
}
