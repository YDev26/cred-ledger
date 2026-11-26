// Git/SSH 共享的主机和 HTTP(S) origin 词法策略，不做网络解析、连接或文件写入。
// 主机匹配以规范化后精确相等为准；不能用后缀匹配把其他域名当作凭证目标。
// 返回空串表示无法确认，调用方应拒绝或要求明确 URL，不能猜测协议。
#pragma once

#include <string>
#include "pipeline/L2-Common/L2_1-FolderModel.h"

namespace cred {

// 允许受限主机字符、转小写并去掉尾部默认 80/443；不是通用 URL 或端口合法性解析器。
std::string normalize_auth_host(const std::string& host);
// 任一规范化结果为空即不匹配；本函数只比较 host，不决定 credential/grant 是否可用。
bool auth_hosts_match(const std::string& expected, const std::string& requested);
// 仅返回无路径的 HTTP(S) origin；凭证 host 必须精确匹配所选 JSONL 的 URL。
std::string auth_url_origin(const std::string& url);
// 按凭证本身→关联 service→device 的顺序找 host 匹配的 origin，借用已加载记录，不读 secret。
std::string credential_auth_url(const FolderLoad& load, const FolderFile& file,
                                 const FolderRow& credential);

}  // namespace cred
