// Git／SSH helper 适配流程：解析协议 → 加载所选凭证夹 → 检查设备放置 → 按契约解析凭证 → 输出。
// stdout 必须只包含 Git／SSH 消费者所需的数据，诊断走 stderr；不要加调试信息污染机器协议。
// 这些显式人工 helper 与 AI Broker 有不同入口契约，不把本机 machine 名称当作已认证 AI 身份。

#include "pipeline/L0-Pre/L0-AuthCli.h"

#include <filesystem>
#include <istream>
#include <ostream>
#include <string>

#include "pipeline/L3_1-Credentials/L4_1_1-AuthResolver.h"
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include "pipeline/L3_4-Git/L4_4_2-GitCredential.h"
#include "pipeline/L3_2-Permissions/L4_2_1-Placements.h"
#include "pipeline/L2-Common/L2_2-Platform.h"
#include "pipeline/L3_4-Git/L4_4_2-SshKey.h"

namespace cred {
namespace {

void write_error(std::ostream& err, const std::string& message) {
    err << message << "\n";
}

std::string machine_or_current(const std::string& machine) {
    return machine.empty() ? current_machine() : machine;
}

// 失败即停止，不使用半加载快照或回退旧值库；错误内容来自领域加载器的安全诊断。
bool load_for_auth(const std::string& folder, FolderLoad& load,
                   std::ostream& err) {
    if (folder.empty()) {
        write_error(err, "缺少 --folder");
        return false;
    }
    load = load_folder(std::filesystem::u8path(folder));
    if (!load.ok) {
        write_error(err, load.error);
        return false;
    }
    return true;
}

}  // namespace

// 协议默认 get；store／erase 保留成功无输出，避免 Git 回调把秘密另存成第二套数据源。
int run_folder_git_credential(const std::string& folder,
                              const std::string& file, const std::string& key,
                              const std::string& operation, std::istream& in,
                              std::ostream& out, std::ostream& err,
                              const std::string& machine) {
    GitCredentialRequest request;
    std::string parse_error;
    if (!parse_git_credential_request(in, request, parse_error)) {
        write_error(err, parse_error);
        return 1;
    }
    if (!operation.empty()) request.operation = operation;
    if (request.operation.empty()) request.operation = "get";

    // store/erase 不解析凭证夹：git 在认证失败时也会调用 store。
    if (request.operation == "store" || request.operation == "erase") {
        return 0;
    }

    FolderLoad load;
    if (!load_for_auth(folder, load, err)) return 1;

    const std::string target_machine = machine_or_current(machine);
    // 先限制当前设备能否使用，再解析可能含秘密的 binding；设备放置仍不等于 AI grant。
    const PlacementDecision placement =
        check_placement(load, key, target_machine);
    if (placement.enforce && !placement.allowed) {
        write_error(err, placement.message);
        return 1;
    }

    const AuthResolveResult resolved = resolve_auth(load, file, key);
    if (!resolved.ok) {
        write_error(err, resolved.error);
        return 1;
    }

    const GitCredentialResult result =
        handle_git_credential(resolved.binding, target_machine, request);
    if (!result.ok) {
        write_error(err, result.error);
        return 1;
    }
    // 这里可能输出 password，故禁止同时输出原始记录、日志或额外说明。
    if (!result.output.empty()) {
        out << result.output;
        out.flush();
    }
    return 0;
}

// SSH 只输出选定的身份信息／密钥路径，不启动 SSH、不读取私钥正文。
int run_folder_ssh_identity(const std::string& folder, const std::string& file,
                            const std::string& key, const std::string& print,
                            std::ostream& out, std::ostream& err,
                            const std::string& machine) {
    FolderLoad load;
    if (!load_for_auth(folder, load, err)) return 1;

    const std::string target_machine = machine_or_current(machine);
    const PlacementDecision placement =
        check_placement(load, key, target_machine);
    if (placement.enforce && !placement.allowed) {
        write_error(err, placement.message);
        return 1;
    }

    const AuthResolveResult resolved = resolve_auth(load, file, key);
    if (!resolved.ok) {
        write_error(err, resolved.error);
        return 1;
    }

    SshIdentity identity;
    std::string error;
    if (!resolve_ssh_identity(resolved.binding,
                              std::filesystem::u8path(folder),
                              target_machine, identity, error)) {
        write_error(err, error);
        return 1;
    }

    // print 的选择只影响输出投影，host／user／key 都必须在上面的完整校验成功后才能返回。
    if (print == "host") {
        out << identity.host << "\n";
    } else if (print == "user") {
        out << identity.user << "\n";
    } else {
        out << identity.key_path.u8string() << "\n";
    }
    out.flush();
    return 0;
}

int run_folder_ensure_keys(const std::string& folder, std::ostream& out,
                           std::ostream& err) {
    if (folder.empty()) {
        write_error(err, "缺少 --folder");
        return 1;
    }
    std::filesystem::path keys_dir;
    std::string error;
    if (!ensure_managed_keys_dir(std::filesystem::u8path(folder), keys_dir,
                                 error)) {
        write_error(err, error);
        return 1;
    }
    out << keys_dir.u8string() << "\n";
    out.flush();
    return 0;
}

}  // namespace cred
