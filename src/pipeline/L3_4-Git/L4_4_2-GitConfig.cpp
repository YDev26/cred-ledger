// 读取同一 JSONL 的选定 helper 配置，解析路径，预览 Git URL 专属设置并显式应用/移除。
// 执行前检查仓库、凭证、placement 和 host；真实秘密只用于验证，不写入计划或 Git 命令。
// 应用包含多条 git config 命令，失败可能已有部分修改；读回验证不等于原子事务或自动回滚。
#include "pipeline/L3_4-Git/L4_4_2-GitConfig.h"
#include "pipeline/L1-Core/L1-Text.h"

#include <algorithm>
#include <iterator>
#include <sstream>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include "pipeline/L3_1-Credentials/L4_1_1-AuthResolver.h"
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include "pipeline/L2-Common/L2_1-FolderSupport.h"
#include "pipeline/L2-Common/L2_1-SnapshotQuery.h"
#include "pipeline/L3_4-Git/L4_4_1-HostPolicy.h"
#include "pipeline/L3_2-Permissions/L4_2_1-Placements.h"
#include "pipeline/L2-Common/L2_2-Platform.h"

namespace cred {
bool seed_git_configs(const FolderLoad& load,const std::filesystem::path& source,const std::filesystem::path& directory,const std::vector<nlohmann::json>& templates){
    if(!load.ok)return false;
    std::string error;
    for(const auto& device:workspace_seed_rows(load,"device")){
        const auto id=field_raw(device,"id");const auto target=directory/("helpers-device-"+seed_filename_id(id)+".jsonl");
        if(std::filesystem::exists(target))continue;
        auto records=templates;
        for(auto& draft:records){draft["device_id"]=id;draft["folder"]=portable_path(directory,source);}
        if(!seed_config_records(target,records,error))return false;
    }
    const auto services=workspace_seed_rows(load,"service");
    for(const auto& file:load.files)if(file.contract.identity=="credential")for(const auto& row:file.current_rows){
        if(row.deleted||field_raw(row.obj,"state")!="active")continue;
        for(const auto& service:services)if(field_raw(service,"id")==field_raw(row.obj,"service_id")&&field_raw(service,"kind")=="code-host"){
            const auto url=credential_auth_url(load,file,row);if(url.empty())continue;
            const auto id=field_raw(row.obj,"id");
            if(!seed_config_records(directory/("helpers-"+seed_filename_id(id)+".jsonl"),{{{"id","git-"+id},
                {"name",field_raw(service,"name")},{"repo",""},{"folder",portable_path(directory,source)},
                {"key",id},{"url",url},{"global",false}}},error))return false;
        }
    }
    return true;
}
// 草稿合法仅代表可保存元数据；未填 folder/key/repo 的条目还不能实际应用。
bool validate_git_helper_draft(const nlohmann::json& value,std::string& code){
    code="git_config_invalid";
    if(!value.is_object())return false;
    for(const char* key:{"id","repo","folder","key","url"})
        if(!value.contains(key)||!value[key].is_string())return false;
    if(value["id"].get<std::string>().empty()||!value.contains("global")||!value["global"].is_boolean()||
       (value.contains("device_id")&&!value["device_id"].is_string()))return false;
    code.clear();return true;
}
std::string save_git_helper_draft(const std::filesystem::path& folder, const FileContract& contract,
                                  const FolderRow* current, const nlohmann::json& value) {
    std::string error;
    if (!validate_git_helper_draft(value, error)) return error;
    return save_config_record(folder, contract, current, value);
}
bool validate_git_helper_config(const nlohmann::json& value,std::string& code){
    if(!validate_git_helper_draft(value,code))return false;
    code="git_config_invalid";
    if(
       value["folder"].get<std::string>().empty()||value["key"].get<std::string>().empty()||
       (!value["global"].get<bool>()&&value["repo"].get<std::string>().empty()))return false;
    code.clear();return true;
}
// 按原文件+id 定位最新未删除行，避免从分组 UI 的派生 key 选择另一条记录。
bool load_git_helper_config(const std::filesystem::path& path,const std::string& id,
                           GitHelperOptions& options,nlohmann::json& row,std::string& code){
    options={};row=nullptr;code="git_config_invalid";
    FileContract contract;contract.file=path.filename().u8string();contract.identity="id";contract.key_fields={"id"};contract.strict_revisions=true;
    std::string error;const auto file=load_folder_file(path,contract,error);
    if(!error.empty())return false;
    for(const auto& candidate:file.current_rows)if(field_raw(candidate.obj,"id")==id){
        if(candidate.deleted){code="git_config_unavailable";return false;}
        if(!validate_git_helper_config(candidate.obj,code))return false;
        row=candidate.obj;
        try{options.repo=config_path(path,field_raw(row,"repo"));options.folder=config_path(path,field_raw(row,"folder"));}
        catch(...){code="git_config_path_invalid";return false;}
        options.key=field_raw(row,"key");options.url=field_raw(row,"url");options.global=row["global"].get<bool>();return true;
    }
    code="git_config_unavailable";return false;
}
namespace {

std::string SlashPath(const std::filesystem::path& path) {
    std::string text = path.u8string();
    std::replace(text.begin(), text.end(), '\\', '/');
    return text;
}

// 仅用于展示 Windows argv；真实 Git 调用直接传参数数组，不交给 cmd 解释。
std::string Quote(const std::string& text) {
    return wide_to_utf8(quote_process_argument(utf8_to_wide(text)));
}
// Git 的 !helper 由 POSIX shell 执行，使用单引号保留 $, &, %, 空格等原始字符。
std::string HelperQuote(const std::string& text) {
    std::string out="'";
    for(char ch:text)out+=ch=='\''?"'\\''":std::string(1,ch);
    out+='\'';
    return out;
}

bool RunGit(std::vector<std::string> arguments,std::string& output,int& code) {
    arguments.insert(arguments.begin(),"git");
    auto result=capture_process(arguments);output=std::move(result.output);code=result.exit_code;
    return result.status==CaptureStatus::completed;
}
bool RunConfig(const GitHelperOptions& options,std::initializer_list<std::string> tail,
               std::string& output,int& code) {
    std::vector<std::string> args;
    if(!options.global)args={"-C",SlashPath(options.repo)};
    args.push_back("config");args.push_back(options.global?"--global":"--local");
    args.insert(args.end(),tail);return RunGit(std::move(args),output,code);
}

// global 影响当前 Windows 用户配置，local 仅影响明确仓库；不会自动替用户选择作用域。
std::string ConfigPrefix(const GitHelperOptions& options) {
    std::string prefix = "git ";
    if (!options.global) {
        prefix += "-C " + Quote(SlashPath(options.repo)) + " ";
    }
    prefix += "config ";
    prefix += options.global ? "--global " : "--local ";
    return prefix;
}

bool FindCredExe(std::filesystem::path& exe, std::string& error) {
    wchar_t buffer[4096] = {0};
    const DWORD size =
        GetModuleFileNameW(nullptr, buffer, static_cast<DWORD>(std::size(buffer)));
    if (size == 0 || size >= std::size(buffer)) {
        error = "无法定位当前程序路径";
        return false;
    }
    exe = std::filesystem::path(std::wstring(buffer, size)).parent_path() /
          "cred.exe";
    std::error_code ec;
    if (!std::filesystem::is_regular_file(exe, ec) || ec) {
        error = "找不到 cred.exe（应与 cred/CredLedger 同目录）";
        return false;
    }
    return true;
}

bool ValidateRepo(const GitHelperOptions& options, std::string& error) {
    if (options.global) return true;
    if (options.repo.empty()) {
        error = "repo scope 需要 --repo";
        return false;
    }
    std::string output;
    int code = -1;
    if (!RunGit({"-C",SlashPath(options.repo),"rev-parse","--show-toplevel"}, output, code)) {
        error = "无法运行 git";
        return false;
    }
    if (code != 0) {
        const std::string detail = trim_text(output);
        error = detail.empty() ? "不是 git 仓库" : "不是 git 仓库: " + detail;
        return false;
    }
    return true;
}

// git --get-all 只有退出1表示键不存在；其他错误必须阻止预览和写后校验。
bool ReadExistingValues(const GitHelperOptions& options,
                        const std::string& config_key,
                        std::vector<std::string>& values, std::string& error) {
    values.clear();
    std::string output;
    int code = -1;
    if (!RunConfig(options,{"--get-all",config_key},output,code)) {
        error = "无法运行 git";
        return false;
    }
    if(code==1)return true;
    if(code!=0){error="读取 git config 失败: "+trim_text(output);return false;}
    std::istringstream stream(output);
    std::string line;
    while (std::getline(stream, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        values.push_back(line);
    }
    return true;
}

bool ClearSecret(AuthResolveResult& resolved) {
    if (!resolved.binding.secret.empty()) {
        SecureZeroMemory(resolved.binding.secret.data(),
                         resolved.binding.secret.size());
        resolved.binding.secret.clear();
    }
    return true;
}

}  // namespace

std::string GitHelperConfigKey(const std::string& url) {
    const auto origin = auth_url_origin(url);
    return origin.empty() ? std::string() : "credential." + origin + ".helper";
}

// 可执行预览仍会读取凭证目录和 Git 配置；不修改 Git，但不能当作完全无 I/O 的纯函数。
bool BuildGitHelperPlan(const GitHelperOptions& options, GitHelperPlan& plan,
                        std::string& error) {
    plan = GitHelperPlan{};
    error.clear();

    if (options.folder.empty()) {
        error = "缺少凭证夹";
        return false;
    }
    if (options.key.empty()) {
        error = "缺少 --key";
        return false;
    }
    if (!ValidateRepo(options, error)) return false;

    const FolderLoad load = load_folder(options.folder);
    if (!load.ok) {
        error = load.error;
        return false;
    }
    const PlacementDecision placement =
        check_placement(load, options.key, current_machine());
    if (placement.enforce && !placement.allowed) {
        error = placement.message;
        return false;
    }
    AuthResolveResult resolved = resolve_auth(load, "",
                                              options.key);
    if (!resolved.ok) {
        error = resolved.error;
        return false;
    }
    const std::string auth_file = resolved.binding.file;
    const std::string host = resolved.binding.host;
// 取得非秘密定位信息后清理该解析结果的 secret 副本；load 中的原 JSON 仍由快照持有。
    ClearSecret(resolved);
    const auto* file = find_auth_file(load, auth_file);
    if (file) for (const auto& row : file->current_rows)
        if (row.key == options.key || (file->contract.key_fields.size() == 1 &&
            field_raw(row.obj, file->contract.key_fields.front()) == options.key))
            plan.url = credential_auth_url(load, *file, row);
    if (!options.url.empty()) plan.url = auth_url_origin(options.url);
    const auto separator = plan.url.find("://");
    if (separator == std::string::npos || !auth_hosts_match(host, plan.url.substr(separator + 3))) {
        error = "凭证没有匹配的 HTTP(S) URL: " + options.key;
        return false;
    }
    plan.config_key = GitHelperConfigKey(plan.url);

    std::filesystem::path exe;
    if (!FindCredExe(exe, error)) return false;

    std::error_code ec;
    const std::filesystem::path folder =
        std::filesystem::absolute(options.folder, ec);
    if (ec) {
        error = "无法解析凭证夹路径";
        return false;
    }

// Git 可从任意工作目录调用 helper，所以安装的程序与 folder 都必须是明确绝对路径。
    plan.helper_command =
        "!" + HelperQuote(SlashPath(exe)) + " folder-git-credential --folder " +
        HelperQuote(SlashPath(folder)) + " --file " + HelperQuote(auth_file) + " --key " +
        HelperQuote(options.key);

    if (!ReadExistingValues(options, plan.config_key, plan.existing_values, error)) {
        return false;
    }
    for (const std::string& value : plan.existing_values) {
        if (!value.empty() && value != plan.helper_command) {
            plan.conflict = true;
            break;
        }
    }

    const std::string prefix = ConfigPrefix(options);
    plan.config_commands.push_back(prefix + "--unset-all " +
                                   Quote(plan.config_key));
    plan.config_commands.push_back(prefix + "--add " + Quote(plan.config_key) +
                                   " \"\"");
    plan.config_commands.push_back(prefix + "--add " + Quote(plan.config_key) +
                                   " " + Quote(plan.helper_command));
    return true;
}

// 实际写入前重新生成计划；force 只允许覆盖已提示的 URL helper 冲突，不跳过凭证/主机检查。
bool ApplyGitHelper(const GitHelperOptions& options, bool force,
                    std::string& error) {
    GitHelperPlan plan;
    if (!BuildGitHelperPlan(options, plan, error)) return false;
    if (plan.conflict && !force) {
        error = "已存在不同的 URL helper 配置；确认后用 --force 覆盖";
        return false;
    }

    std::string output;
    int code = -1;
    if(!RunConfig(options,{"--unset-all",plan.config_key},output,code)||
       (code!=0&&code!=5)){
        error="清理 git config 失败: "+trim_text(output);return false;
    }

    auto add = [&](const std::string& value) -> bool {
        std::string add_output;
        int add_code = -1;
        if (!RunConfig(options,{"--add",plan.config_key,value},add_output,add_code)) {
            error = "无法运行 git";
            return false;
        }
        if (add_code != 0) {
            error = "写入 git config 失败: " + trim_text(add_output);
            return false;
        }
        return true;
    };

// 先写空 helper 值清除 Git 从其他配置层继承的 helper 链，再添加本目录 helper。
    if (!add("")) return false;
    if (!add(plan.helper_command)) return false;

    std::vector<std::string> values;
    if (!ReadExistingValues(options, plan.config_key, values, error)) return false;
    if (values != std::vector<std::string>{"",plan.helper_command}) {
        error = "写入后校验失败";
        return false;
    }
    return true;
}

// 以明确 URL 和 repo/global 作用域卸载，不要求凭证仍存在；不会删除业务 JSONL。
bool RemoveGitHelper(const GitHelperOptions& options, std::string& error) {
    error.clear();
    const auto config_key = GitHelperConfigKey(options.url);
    if (config_key.empty()) {
        error = "移除需要明确的 HTTP(S) URL";
        return false;
    }
    if (!ValidateRepo(options, error)) return false;

    std::string output;
    int code = -1;
    if (!RunConfig(options,{"--unset-all",config_key},output,code)) {
        error = "无法运行 git";
        return false;
    }
    if(code!=0&&code!=5){error="移除 git config 失败: "+trim_text(output);return false;}

    std::vector<std::string> values;
    if (!ReadExistingValues(options, config_key, values, error)) return false;
    if (!values.empty()) {
        error = "URL helper 配置仍然存在";
        return false;
    }
    return true;
}

}  // namespace cred
