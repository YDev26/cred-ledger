// Windows 平台边界：把 UTF-8、配置路径、子进程和剪贴板能力提供给上层。
// 这些接口可能读取环境／文件或改变操作系统状态；它们本身不判定业务授权。
// 路径函数区分“配置文件所在目录”和“程序所在目录”，避免把调用者 cwd 当作部署位置。

#pragma once
#include "pipeline/L1-Core/L1-Text.h"
#include "pipeline/L2-Common/L2_2-SecretWipe.h"

#include <filesystem>
#include <string>
#include <vector>

namespace cred {

// 只做文本编码转换，不规范化路径、不校验权限；空输入或转换失败可返回空串。
std::wstring utf8_to_wide(const std::string& text);
std::string wide_to_utf8(const std::wstring& text);
// Windows进程argv单参数引用，保留空值、引号和尾部反斜杠；不是cmd/PowerShell脚本转义。
std::wstring quote_process_argument(const std::wstring& value);
// 仅查询当前路径：属性读取成功且未标记为重解析点。失败返回false，不保证父路径或ACL安全。
bool path_exists_without_reparse(const std::filesystem::path& path);

// 别名文件只读第一行并裁边／转小写。current_machine 依次读别名、环境变量，缺失为 unknown；
// 这个名称用于配置关联，不是经认证的 Windows 身份或机器证明。
std::string read_machine_alias(const std::filesystem::path& path);
std::string current_machine();
// 只展开开头的 ~/ 或 ~\，不支持任意环境变量或 ~其他用户。
std::filesystem::path expand_home(const std::string& text);
// 配置内的相对值基于所属文件父目录；file 自身若为相对路径，先按调用时 cwd 绝对化。
// 资源查找则从程序位置开始，不使用该配置的父目录。
std::filesystem::path config_path(const std::filesystem::path& file,const std::string& value);
// 尽可能保存相对 directory 的路径；跨盘等无法相对化时保留绝对路径，不移动目标。
std::string portable_path(const std::filesystem::path& directory,const std::filesystem::path& target);
std::filesystem::path executable_directory();
// 优先找 exe 旁 runtime；开发构建再逐级向上查 src，找不到返回空路径。
std::filesystem::path runtime_resource(const std::filesystem::path& relative);
// 本机密钥目录：CRED_KEYS_DIR 优先，否则 ~/.keys。
std::filesystem::path cred_keys_dir();
// 审计目录：CRED_AUDIT_DIR > ~/.config/cred/audit-dir > cred_keys_dir()。
std::filesystem::path cred_audit_dir();

enum class CaptureStatus { completed, pipe_failed, inherit_failed, start_failed, read_failed, wait_failed, exit_query_failed };
struct CapturedCommand {
    CaptureStatus status = CaptureStatus::start_failed;
    unsigned long system_error = 0;
    int exit_code = -1;
    std::string output;
};
// completed表示采集完整，不等于业务退出码0；失败前缀不能作为业务结果。
CapturedCommand capture_command(const std::string& command);
// 直接启动 argv，不经过 cmd；元字符、空值及尾反斜杠只作为参数内容。
CapturedCommand capture_process(const std::vector<std::string>& arguments);
// 经 cmd.exe /c 启动隐藏子进程，合并 stdout／stderr，等待到退出后返回。
// bool 表示是否成功创建并收集子进程，不表示子进程 exit_code==0；创建失败时 code=-1。
// command 是已经组装的 shell 命令，不是 argv 数组；调用方必须处理引号和输入信任。
bool run_command_capture(const std::string& command, std::string& output,
                         int& exit_code);

// 写 Unicode 文本，成功后把系统序列号交给调用方定时器；owner 借用 HWND，不接管窗口。
// 系统接管写入成功的内存；失败返回固定诊断。历史／云同步标志只是尽力请求，不保证秘密不留存。
bool clipboard_write_text(const std::string& utf8, unsigned long& sequence,
                          std::string& error, void* owner = nullptr);
unsigned long clipboard_sequence();
// 打开剪贴板后再次核对序号，持有系统剪贴板期间才清空；失败时由调用方保留重试信息。
bool clipboard_clear_if_sequence(unsigned long expected);
bool should_clear_clipboard(unsigned long current, unsigned long expected);

}  // namespace cred
