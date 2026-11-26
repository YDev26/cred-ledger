// 受管 SSH 密钥的名称/路径校验及显式读取接口；默认解析身份只返回路径，不传输私钥。
// 目录边界检查包括普通文件、重解析点和规范化直接子项；这里不设置 Windows ACL 或签发权限。
// 调用方先按 placement 确认本机可用；显式读取文本的调用方拥有秘密副本并负责清理。
#pragma once

#include <filesystem>
#include <string>

#include "pipeline/L3_1-Credentials/L4_1_1-AuthResolver.h"

namespace cred {

// 一个已解析、已验证的受管 SSH 身份。
// key_path 是 keys/ 下文件的规范化绝对路径；key_name 是纯文件名
// （不含可选的 "keys/" 前缀）。身份解析不读取内容；显式 read_managed_key_text 会读取私钥。
struct SshIdentity {
    std::string host;
    std::string user;
    std::filesystem::path key_path;
    std::string key_name;
};

// 校验 ssh_key 定位串：
//   - 接受简单文件名，如 "id_ed25519"；
//   - 接受 "keys/<简单文件名>"（分隔符 / 或 \，前缀不区分大小写）。
// 拒绝空串、"."/".."、路径分隔符、盘符、冒号/ADS、绝对/UNC 路径、
// 多级子目录、Windows 设备名、尾部点/空格。此函数只做字符串校验；
// 符号链接/重解析点逃逸由 resolve_ssh_identity/ensure_managed_keys_dir 检查。
bool is_safe_key_name(const std::string& name);

// 解析受管 keys/ 下的密钥路径；不检查 host/username/白名单。
// 校验名称安全、keys/ 目录、普通文件、非符号链接/重解析点，并确认
// 规范化后仍是 keys/ 的直接子文件。不读取文件内容。
bool resolve_managed_key_path(const std::filesystem::path& folder,
                              const std::string& ssh_key,
                              std::filesystem::path& key_path,
                              std::string& error);

// 读取受管私钥文本（上限 256 KiB）。仅供显式“显示/复制”使用；
// 调用方负责清空返回的 text。不记录、不打印内容。
// 读取前复用同一路径检查；大小先检查再打开，不能据此宣称消除了并发替换/增长竞态。
bool read_managed_key_text(const std::filesystem::path& folder,
                           const std::string& ssh_key, std::string& text,
                           std::string& error);

// 从 AuthBinding 解析受管 SSH 身份：
//   - 要求 host/username/ssh_key 非空；
//   - host 来自已选凭证，机器可用性由调用方的 JSONL placement 检查；
//   - ssh_key 必须通过 is_safe_key_name，并解析到 folder/keys/ 下；
//   - keys/ 与密钥文件都必须是普通目录/文件，且不是符号链接/重解析点；
//   - 规范化后必须仍是 keys/ 的直接子文件。
// 失败时返回 false 并写 error；identity 被清空。不读取密钥内容。
bool resolve_ssh_identity(const AuthBinding& binding,
                          const std::filesystem::path& folder,
                          const std::string& machine, SshIdentity& identity,
                          std::string& error);

// 确保 folder/keys 存在且是安全目录（非符号链接/重解析点）。
// folder 必须已存在；已在则做幂等校验。失败时 keys_dir 清空。
// 当前不修改 DACL，仅依赖父目录继承；owner-only ACL 是后续独立设计，不能当作已提供的保护。
bool ensure_managed_keys_dir(const std::filesystem::path& folder,
                             std::filesystem::path& keys_dir,
                             std::string& error);

}  // namespace cred
