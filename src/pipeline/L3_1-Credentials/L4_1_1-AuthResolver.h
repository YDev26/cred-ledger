// 从已加载资料中定位认证字段，返回调用方需要的凭证绑定或 HTTP 秘密。
// 解析成功不是授权成功；Git/SSH/HTTP 入口仍须检查各自身份、host、placement 和 grant。
// 结果拥有秘密字符串副本，调用方负责缩短寿命及清理，不能输出到日志。
#pragma once

#include <string>

#include "pipeline/L2-Common/L2_1-FolderModel.h"

namespace cred {

// 提取器只消费这个绑定；字段名全部来自契约 auth，不在 C++ 写死。
// file/key 标识来源，host/username/secret/ssh_key 由契约映射，不把标签当作可信字段名。
struct AuthBinding {
    std::string file;
    std::string key;
    std::string kind;
    std::string host;
    std::string username;
    std::string secret;   // 主秘密；调用方用后清零
    std::string ssh_key;  // SSH key 路径/材料定位
    std::string state;
};

struct AuthResolveResult {
    bool ok = false;
    AuthBinding binding;
    std::string error;
};

// rev 供后续资源修订检查；secret 是真实明文，不是列表里显示的掩码。
struct CredentialSecretResult {
    bool ok = false;
    std::string code;
    std::string error;
    int rev = 0;
    std::string id;
    std::string kind;
    std::string host;
    std::string username;
    std::string secret;
    std::string service_id;
};

// 显式文件按原名选择；默认认证按契约映射选择，解析 key 时跨凭证集合定位。
// 返回借用指针，只在 load 生命周期内有效；显式文件选择和默认实体定位路径不同。
const FolderFile* find_auth_file(const FolderLoad& load,
                                 const std::string& requested);

// 从已加载的凭证夹中解析一个当前行；失败只返回文件名/key/字段名。
AuthResolveResult resolve_auth(const FolderLoad& load, const std::string& file,
                               const std::string& key);

// HTTP API 用：只要求 secret（basic 还需要 username），不要求 host。
CredentialSecretResult resolve_credential_secret(
    const FolderLoad& load, const std::string& file, const std::string& key,
    bool allow_empty_secret = false);

}  // namespace cred
