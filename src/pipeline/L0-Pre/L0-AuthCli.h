// Git／SSH 的进程协议适配声明：消费输入流，调用凭证解析和设备放置规则，输出协议结果。
// 接口显式接收 folder／machine 和标准流，测试可注入虚构目录；此层不实现独立授权判据。

#pragma once

#include <iosfwd>
#include <string>

namespace cred {

// 凭证夹提取器入口（供 cred.exe 的子命令调用）。
// 数据只来自 --folder 指向的凭证夹；不读旧 ~/.keys 值库。

// 成功返回0，解析／加载／放置／凭证拒绝返回1；out 可能含协议要求的秘密，只交给受信任消费者。
// git credential helper：读取 stdin 的 git credential 请求，按契约 auth
// 解析 --file/--key（file 为空时按契约和 key 定位凭证集合），
// 把 username/password 写 stdout。store/erase 一律
// no-op（success, no output）。错误不包含 secret。
int run_folder_git_credential(const std::string& folder,
                              const std::string& file,
                              const std::string& key,
                              const std::string& operation, std::istream& in,
                              std::ostream& out, std::ostream& err,
                              const std::string& machine);

// SSH 身份解析：校验 host/白名单/D4/受管 keys/ 路径。
// print 为空或 "key" 时输出规范化 key 路径；"host"/"user" 输出对应值。
// 不读取、不输出私钥内容。
int run_folder_ssh_identity(const std::string& folder, const std::string& file,
                            const std::string& key, const std::string& print,
                            std::ostream& out, std::ostream& err,
                            const std::string& machine);

// 创建／校验受管 keys/ 目录，成功输出路径；这是可能写文件系统的操作，不是纯查询。
// 不生成或打印私钥；错误写 err，目录创建／校验的具体限制由 SshKey 实现负责。
int run_folder_ensure_keys(const std::string& folder, std::ostream& out,
                           std::ostream& err);

}  // namespace cred
