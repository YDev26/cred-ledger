// cred.exe 的机器入口：Unicode argv → 统一选项容器 → 命令表 → 共享用例 → 协议结果／退出码。
// 按“查询、授权事件、实体写入、外部工具适配、main 分派”阅读；这里不再实现 Broker 管道协议。
// stdout 可能是 JSON，也可能是 Git／SSH／流式正文，不能统一追加日志或成功提示。
// 缺少 --apply 的业务写命令通常只预览，但 ai-plan 会写计划文件，helper 也有各自副作用契约。

#include "pipeline/L2-Common/L2_1-SnapshotQuery.h"
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <limits>
#include <map>
#include <set>
#include <string>
#include <type_traits>
#include <vector>

#include <nlohmann/json.hpp>

#include <windows.h>
#include <shellapi.h>

#pragma comment(lib, "shell32.lib")

#include "pipeline/L3_2-Permissions/L4_2_1-AiBindings.h"
#include "pipeline/L0-Pre/L0-AuthCli.h"
#include "pipeline/L3_3-Proxy/L4_3_2-BrokerCli.h"
#include "pipeline/L3_1-Credentials/L4_1_2-EntityWrite.h"
#include "pipeline/L2-Common/L2_1-FolderAudit.h"
#include "pipeline/L3_3-Proxy/L4_3_1-ServiceApi.h"
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include "pipeline/L2-Common/L2_1-FolderRepository.h"
#include "pipeline/L2-Common/L2_1-FolderSupport.h"
#include "pipeline/L3_1-Credentials/L4_1_1-FolderValidation.h"
#include "pipeline/L3_2-Permissions/L4_2_2-GrantWrite.h"
#include "pipeline/L3_2-Permissions/L4_2_1-Grants.h"
#include "pipeline/L3_4-Git/L4_4_2-GitConfig.h"
#include "pipeline/L3_2-Permissions/L4_2_1-Placements.h"
#include "pipeline/L2-Common/L2_2-Platform.h"
#include "pipeline/L3_6-Isolation/L4_6_1-DesktopAccount.h"

namespace {

// 帮助文本是命令的可用参数索引；具体必填、组合限制、默认值和退出码仍由各命令执行。
const char* kUsage =
    "cred - JSONL 凭证夹工具（结果默认 JSON）\n\n"
    "  cred desktop-reference-prepare --folder DIR --device DEVICE --ai-id AI [--apply]\n"
    "  cred desktop-account --folder DIR --id ID --device DEVICE\n"
    "              [--file FILE] [--account NAME] [--ai-id AI]\n"
    "              [--read-secret | --store-secret]（写入从 stdin JSON 读取）\n"
    "  cred list --folder DIR [--file F] [--kind K] [--expired]\n"
    "              [--filter TEXT] [--json]\n"
    "  cred folder-git-credential --folder DIR [--file F] --key K\n"
    "              [--machine M] <get|store|erase>\n"
    "  cred folder-ssh --folder DIR [--file F] --key K [--machine M]\n"
    "              [--print key|host|user]\n"
    "  cred folder-keys --folder DIR\n"
    "  cred folder-check --folder DIR [--strict] [--json]\n"
    "  cred folder-git-config --folder DIR [--key ID]\n"
    "              [--url HTTP_ORIGIN]（移除时必填）\n"
    "              (--scope repo --repo DIR | --scope global)\n"
    "              [--apply] [--remove] [--force]\n"
    "  cred grant-list --grants DIR_OR_FILE [--node ID] [--json]\n"
    "              目录按执行设备分区；--node= 选择无设备人工授权\n"
    "  cred grant-check --grants DIR_OR_FILE --authority-id ID --authority-epoch N\n"
    "              --subject-type human|ai --subject-id ID [--run-id ID]\n"
    "              --node ID --resource-type T --resource-id ID --action A\n"
    "              [--now T]\n"
    "              [--metadata-fields a,b] [--operation-id ID] [--model M]\n"
    "              [--resource-revision R]\n"
    "              [--trusted-management-entry] [--json]\n"
    "  cred grant-issue --grants DIR_OR_FILE --json-file EVENT.json\n"
    "              (--expected-event-id ID | --expect-empty)\n"
    "              [--apply] [--json]\n"
    "  cred grant-revoke --grants DIR_OR_FILE --id GRANT --event-id NEW_EVENT\n"
    "              --expected-event-id TAIL --revoked-by-id ID\n"
    "              [--revoked-by-type human] [--revoked-at T] --reason TEXT\n"
    "              [--apply] [--json]\n"
    "  cred placement-check --folder DIR --credential ID\n"
    "              [--machine M] [--json]\n"
    "  cred credential-upsert --folder DIR --id ID --service-id SVC\n"
    "              (--secret-file FILE | --secret-stdin)\n"
    "              [--kind api_key] [--category ai] [--host H] [--username U]\n"
    "              [--app-id A] [--env E] [--scope S] [--endpoint URL]\n"
    "              [--origin hermes] [--expected-rev N]\n"
    "              [--allow-create] [--update-only] [--allow-missing-service]\n"
    "              [--no-backup] [--apply] [--json]\n"
    "  cred service-upsert --folder DIR --json-file SERVICE.json\n"
    "              [--origin hermes] [--expected-rev N] [--no-backup]\n"
    "              [--allow-private-network] [--apply] [--json]\n"
    "  cred placement-upsert --folder DIR --credential-id ID --device-id DEV\n"
    "              [--state present] [--note TEXT] [--origin hermes-authorized]\n"
    "              [--expected-rev N] [--update | --update-only | --create-only]\n"
    "              [--skip-existing] [--no-backup] [--apply] [--json]\n"
    "  cred broker-serve --grants DIR_OR_FILE --authority-id ID --authority-epoch N\n"
    "              [--folder DIR] [--run-auth] [--run-ttl-seconds N]\n"
    "              [--auth-skew-seconds N] [--broker-id ID]\n"
    "              [--http-proxy HOST:PORT]\n"
    "              [--pipe NAME] [--once] [--max-requests N]\n"
    "  cred broker-sign --folder DIR --request FILE [--out FILE]\n"
    "              [--broker-id ID] [--timestamp N] [--nonce HEX]\n"
    "  cred broker-call --pipe NAME --request FILE [--timeout-ms N]\n"
    "              [--stream] [--frames]\n"
    "  cred ai-plan --folder DIR [--out FILE] [--authority-id ID]\n"
    "              [--authority-epoch N] [--issued-by ID] [--now T] [--json]\n"
    "\n";

using Options = cred::CliOptions;
using cred::parse_integer_option;
using cred::read_json_object_file;

// 此表只区分“无值开关”和“后接值”，不是所有命令共用的授权或参数白名单。
bool is_known_flag(const std::string& name) {
    static const std::set<std::string> flags = {
        "help",   "version", "strict", "json",     "dry-run",
        "apply", "read-secret", "store-secret",
        "trusted-management-entry", "expect-empty",
        "once", "run-auth", "stream", "frames", "secret-stdin",
        "allow-create", "update-only", "allow-missing-service", "no-backup",
        "allow-private-network", "update", "create-only", "skip-existing",
    };
    return flags.find(name) != flags.end();
}

// 只负责分词：普通值按名称覆盖、--repo 允许重复、-- 后全部作为位置参数。
// 不在这里检验业务字段；部分历史命令较宽松，只有调用 CheckAllowedOptions 的命令拒绝未知项。
Options parse_options(const std::vector<std::string>& args) {
    Options options;
    for (size_t i = 0; i < args.size(); ++i) {
        const std::string& arg = args[i];
        if (arg == "--") {
            for (++i; i < args.size(); ++i) options.positional.push_back(args[i]);
            break;
        }
        if (arg.size() < 2 || arg[0] != '-' || arg[1] != '-') {
            options.positional.push_back(arg);
            continue;
        }
        std::string name = arg.substr(2);
        std::string inline_value;
        const size_t equals = name.find('=');
        if (equals != std::string::npos) {
            inline_value = name.substr(equals + 1);
            name = name.substr(0, equals);
        }
        // repo 保留全部出现顺序，后面的 Git 命令再要求唯一目标，不能悄悄用最后一个。
        if (name == "repo") {
            if (!inline_value.empty()) {
                options.repos.push_back(inline_value);
            } else if (i + 1 < args.size()) {
                options.repos.push_back(args[++i]);
            }
            continue;
        }
        // 这里沿用“非空 inline 值”规则；--name= 会继续走 flag／后接值分支，不是通用空串赋值器。
        if (!inline_value.empty()) {
            options.values[name] = inline_value;
            continue;
        }
        if (is_known_flag(name)) {
            options.flags.insert(name);
            continue;
        }
        if (i + 1 < args.size() && !(args[i + 1].size() >= 2 &&
                                     args[i + 1][0] == '-' &&
                                     args[i + 1][1] == '-')) {
            options.values[name] = args[++i];
        } else {
            options.flags.insert(name);
        }
    }
    return options;
}

bool matches_filter(const std::string& text, const std::string& filter) {
    if (filter.empty()) return true;
    return cred::to_lower_ascii(text).find(cred::to_lower_ascii(filter)) !=
           std::string::npos;
}

// 查询调用方新加载的快照，默认聚合 credential 实体；可显式选择一个契约文件。
// 过滤和字段投影复用模型规则，秘密只输出掩码；JSON 中的字符串是显示投影，不能原样回写。
int command_list_folder(const Options& options) {
    const std::string folder_text = options.value("folder");
    const std::string file_name = options.value("file");
    const cred::FolderLoad load =
        cred::load_folder(std::filesystem::u8path(folder_text));
    if (!load.ok) {
        std::cerr << load.error << "\n";
        return 1;
    }
    const auto credentials = cred::collect_folder_entity(load, "credential");
    const cred::FolderFile* file = file_name.empty()
        ? (cred::has_folder_entity(load,"credential") ? &credentials : nullptr)
        : cred::find_folder_file(load, file_name);
    if (!file) {
        std::cerr << "没有契约文件: " << file_name << "\n";
        return 1;
    }

    const std::string filter = options.value("filter");
    const auto fields = cred::derive_detail_fields(*file);
    std::vector<const cred::FolderRow*> rows;
    const cred::FolderQuery query{false, options.value("kind"),
        options.has_flag("expired") ? cred::today_iso() : std::string()};
    for (const int index : cred::query_folder_rows(*file, query)) {
        const auto& row = file->current_rows[index];
        if (!filter.empty() && !matches_filter(cred::folder_search_text(*file, row.obj), filter)) continue;
        rows.push_back(&row);
    }

    nlohmann::ordered_json out;
    out["folder"] = folder_text;
    out["file"] = file_name;
    out["items"] = nlohmann::ordered_json::array();
    for (const cred::FolderRow* row : rows) {
        nlohmann::ordered_json item;
        for (const auto& field : fields) {
            if (!cred::field_raw(row->obj, field).empty()) {
                // 机器接口保留原始时间/JSON 文本，不采用 UI 的本地时区格式。
                item[field] = cred::is_secret_field(file->contract,field)?"••••••":cred::field_raw(row->obj,field);
            }
        }
        out["items"].push_back(std::move(item));
    }
    std::cout << out.dump(2) << "\n";
    return 0;
}

// metadata-fields 的轻量列表拆分：忽略空片段并裁空格／Tab，不支持引号转义的完整 CSV。
std::vector<std::string> split_csv(const std::string& text) {
    std::vector<std::string> out;
    if (text.empty()) return out;
    const auto push = [&](std::string item) {
        const std::string::size_type first = item.find_first_not_of(" \t");
        if (first == std::string::npos) return;
        const std::string::size_type last = item.find_last_not_of(" \t");
        out.push_back(item.substr(first, last - first + 1));
    };
    std::string item;
    for (char c : text) {
        if (c == ',') {
            push(item);
            item.clear();
        } else {
            item.push_back(c);
        }
    }
    push(item);
    return out;
}

// 先校验整个授权来源，再输出选定分区／全部分区的重放结果与尾事件 ID。
// --node= 的存在与 node 的空字符串分开判断，才能表达“无设备的人工授权分区”。
int command_grant_list(const Options& options) {
    const auto source = std::filesystem::u8path(options.value("grants"));
    const bool selected = options.values.count("node") || options.has_flag("node");
    const auto node = options.value("node");
    if (source.empty() || node.size() > 100 || node.find('*') != std::string::npos) {
        std::cerr << "需要 --grants DIR_OR_FILE；设备 ID 最多 100 个 UTF-8 字节且不含通配符\n";
        return 2;
    }
    auto store = cred::load_grants(source);
    nlohmann::ordered_json out = {{"ok",store.ok},{"items",nlohmann::ordered_json::array()},
        {"partitions",nlohmann::ordered_json::array()}};
    const auto fail = [&](const cred::GrantStore& failure) {
        out["items"]=nlohmann::ordered_json::array();out["partitions"]=nlohmann::ordered_json::array();
        out["ok"]=false;out["code"]=failure.error_code;out["error"]=failure.error;
        std::cout << out.dump() << "\n";
        return failure.error_code == "chain_conflict" ? 14 : 10;
    };
    // 不能只读一个看似正常的分区绕过整个授权目录的格式／事件链错误。
    if (!store.ok) return fail(store);
    std::error_code ec;
    const bool directory = std::filesystem::is_directory(source,ec);
    std::vector<std::filesystem::path> files;
    if (directory && selected) files.push_back(cred::grant_partition(source,node));
    else if (directory) {
        std::string error;files=cred::grant_files(source,error);
        if (!error.empty()) {store.ok=false;store.error_code="grants_unreadable";store.error=error;return fail(store);}
    } else files.push_back(source);
    for (const auto& file:files) {
        cred::GrantStore part;
        if (directory && selected && !std::filesystem::exists(file,ec) && !ec) part.ok=true;
        else part=cred::load_grants(file);
        if (!part.ok) return fail(part);
        nlohmann::ordered_json partition={{"path",file.u8string()},{"tail_event_id",part.tail_event_id}};
        if (selected) partition["node"]=node;
        else if (!part.grants.empty()) partition["node"]=part.grants.front().issue.execution_node_id;
        out["partitions"].push_back(std::move(partition));
        for (const auto& grant:part.grants) {
            if (selected && grant.issue.execution_node_id!=node) continue;
            nlohmann::ordered_json item={{"issue",cred::grant_event_json(grant.issue)}};
            if (grant.has_revoke) item["revoke"]=cred::grant_event_json(grant.revoke);
            out["items"].push_back(std::move(item));
        }
    }
    std::cout << out.dump() << "\n";
    return 0;
}

// 本地离线判定工具：把显式参数和当前授权来源交给唯一纯判定器，不执行被授权操作。
// trusted-management-entry 是本地管理者的显式判定上下文，不是任意远程调用者身份的证明。
int command_grant_check(const Options& options) {
    const std::string grants_path = options.value("grants");
    if (grants_path.empty()) {
        std::cerr << "缺少 --grants DIR_OR_FILE\n";
        return 2;
    }
    const char* required[] = {
        "authority-id", "authority-epoch", "subject-type", "subject-id",
        "node",         "resource-type",   "resource-id",  "action"};
    for (const char* name : required) {
        if (options.value(name).empty()) {
            std::cerr << "缺少 --" << name << "\n";
            return 2;
        }
    }

    int authority_epoch = 0;
    if (!parse_integer_option(options, "authority-epoch", authority_epoch, 0,
        std::numeric_limits<int>::max(), "authority-epoch 必须是非负整数")) return 2;

    cred::GrantRequest request;
    request.authority_id = options.value("authority-id");
    request.authority_epoch = authority_epoch;
    request.subject_type = options.value("subject-type");
    request.subject_id = options.value("subject-id");
    request.run_id = options.value("run-id");
    request.execution_node_id = options.value("node");
    request.resource_type = options.value("resource-type");
    request.resource_id = options.value("resource-id");
    request.action = options.value("action");
    request.operation_id = options.value("operation-id");
    request.model = options.value("model");
    request.resource_revision = options.value("resource-revision");
    request.metadata_fields = split_csv(options.value("metadata-fields"));
    request.now = options.value("now");
    if (request.now.empty()) request.now = cred::now_iso8601_utc();
    request.trusted_management_entry =
        options.has_flag("trusted-management-entry");

    const cred::GrantStore store =
        cred::load_grants(std::filesystem::u8path(grants_path));
    const cred::GrantDecision decision =
        cred::evaluate_grants(store, request, cred::GrantPolicy{});

    nlohmann::ordered_json j;
    j["allow"] = decision.allow;
    j["code"] = decision.code;
    j["exit_code"] = decision.exit_code;
    if (!decision.grant_id.empty()) j["grant_id"] = decision.grant_id;
    if (!decision.event_id.empty()) j["event_id"] = decision.event_id;
    j["message"] = decision.message;
    std::cout << j.dump() << "\n";

    return decision.exit_code;
}

// 统一事件写入的机器输出；applied 区分“预览有效”和“已经落盘”，不要只看 ok。
void print_grant_write_result(const cred::GrantWriteResult& result) {
    nlohmann::ordered_json j;
    j["ok"] = result.ok;
    j["applied"] = result.applied;
    j["code"] = result.code;
    j["exit_code"] = result.exit_code;
    if (!result.id.empty()) j["id"] = result.id;
    if (!result.event_id.empty()) j["event_id"] = result.event_id;
    if (!result.tail_event_id.empty()) {
        j["tail_event_id"] = result.tail_event_id;
    }
    if (!result.error.empty()) j["error"] = result.error;
    std::cout << j.dump() << "\n";
}

// 签发必须声明“预期为空”或“预期尾事件”之一，避免用无版本候选覆盖并发变化。
// issue_grant 继续负责持锁重读、事件校验和写入；入口只转换参数和投影结果。
int command_grant_issue(const Options& options) {
    const std::string grants = options.value("grants");
    const std::string json_file = options.value("json-file");
    if (grants.empty() || json_file.empty()) {
        std::cerr << "需要 --grants DIR_OR_FILE 和 --json-file EVENT.json\n";
        return 2;
    }
    const bool expect_empty = options.has_flag("expect-empty");
    const std::string expected = options.value("expected-event-id");
    if ((expect_empty && !expected.empty()) ||
        (!expect_empty && expected.empty())) {
        std::cerr << "必须二选一：--expected-event-id ID 或 --expect-empty\n";
        return 2;
    }

    nlohmann::json issue_json;
    std::string read_error;
    if (!read_json_object_file(json_file, issue_json, read_error)) {
        std::cerr << read_error << "\n";
        return 2;
    }

    cred::GrantWriteOptions write;
    write.grants = std::filesystem::u8path(grants);
    write.dry_run = !options.has_flag("apply");
    write.expected_event_id = expected;
    write.expect_empty = expect_empty;
    const cred::GrantWriteResult result =
        cred::issue_grant(write, issue_json);
    print_grant_write_result(result);
    return result.exit_code;
}

// 撤销是带新 event_id 的追加事件，不删除原 issue；默认 dry-run，--apply 才交 writer 落盘。
int command_grant_revoke(const Options& options) {
    const std::string grants = options.value("grants");
    const std::string id = options.value("id");
    const std::string event_id = options.value("event-id");
    const std::string expected = options.value("expected-event-id");
    const std::string revoked_by_id = options.value("revoked-by-id");
    const std::string reason = options.value("reason");
    if (grants.empty() || id.empty() || event_id.empty() ||
        expected.empty() || revoked_by_id.empty() || reason.empty()) {
        std::cerr << "grant-revoke 缺少必填参数\n";
        return 2;
    }

    cred::GrantWriteOptions write;
    write.grants = std::filesystem::u8path(grants);
    write.dry_run = !options.has_flag("apply");
    write.expected_event_id = expected;

    cred::GrantRevokeSpec revoke;
    revoke.event_id = event_id;
    revoke.revoked_at = options.value("revoked-at");
    revoke.revoked_by_type = options.value("revoked-by-type", "human");
    revoke.revoked_by_id = revoked_by_id;
    revoke.reason = reason;

    const cred::GrantWriteResult result =
        cred::revoke_grant(write, id, revoke);
    print_grant_write_result(result);
    return result.exit_code;
}

// helper 的尽力审计只含标识／动作／结果，不写输出秘密。当前忽略追加失败，
// 不能将它描述为“审计写入失败即阻断 helper”；其他 Broker 审计有自己的契约。
void write_folder_audit(const std::string& machine,
                        const std::string& credential_id,
                        const char* action, const char* caller,
                        const char* result) {
    cred::FolderAuditEvent event;
    event.credential_id = credential_id;
    event.action = action;
    event.caller = caller;
    event.result = result;
    std::string error;
    cred::append_folder_audit(machine, event, error);
}

// 查询“凭证是否登记在该设备可用”；不是 grant 授权，不读取或使用凭证值。
// 使用 allowed 决定退出0／11，enforce 另行告知调用者这次检查是否实际启用。
int command_placement_check(const Options& options) {
    const std::string folder = options.value("folder");
    const std::string credential = options.value("credential");
    if (folder.empty() || credential.empty()) {
        std::cerr << "需要 --folder DIR 和 --credential ID\n";
        return 2;
    }
    const cred::FolderLoad load =
        cred::load_folder(std::filesystem::u8path(folder));
    if (!load.ok) {
        std::cerr << load.error << "\n";
        return 10;
    }
    const std::string machine = options.value("machine").empty()
                                    ? cred::current_machine()
                                    : options.value("machine");
    const cred::PlacementDecision decision =
        cred::check_placement(load, credential, machine);

    nlohmann::ordered_json j;
    j["enforce"] = decision.enforce;
    j["allowed"] = decision.allowed;
    j["code"] = decision.code;
    if (!decision.placement_id.empty()) {
        j["placement_id"] = decision.placement_id;
    }
    j["machine"] = machine;
    j["message"] = decision.message;
    std::cout << j.dump() << "\n";

    return decision.allowed ? 0 : 11;
}

// 专用写命令调用的白名单：拒绝未知名、位置参数和 repo 以减少拼写错误被静默忽略。
// 不返回原参数值，调用者可据错误码保持秘密不回显。
bool CheckAllowedOptions(const Options& options,
                         const std::set<std::string>& values,
                         const std::set<std::string>& flags,
                         std::string& error) {
    for (const auto& item : options.values) {
        if (values.find(item.first) == values.end()) {
            error = "不支持的参数: --" + item.first;
            return false;
        }
    }
    for (const std::string& flag : options.flags) {
        if (flags.find(flag) == flags.end()) {
            error = "不支持的参数: --" + flag;
            return false;
        }
    }
    if (!options.positional.empty() || !options.repos.empty()) {
        error = "不支持位置参数";
        return false;
    }
    return true;
}

// 后续 V2 的账号资料入口：默认仅元数据，read／store 必须显式选择且不能同时使用。
// 不在此创建 Windows 账号或应用 ACL；秘密只接受固定结构 stdin，失败输出固定码。
int command_desktop_account(const Options& options) {
    std::string error;
    const auto reject=[](const char* code) {
        std::cout<<nlohmann::json{{"ok",false},{"code",code}}.dump()<<'\n'; return 1;
    };
    if(!CheckAllowedOptions(options,{"folder","id","device","file","account","ai-id"},
                            {"read-secret","store-secret","json"},error)) return reject("account_request_invalid");
    cred::DesktopAccountRequest request;
    request.folder=std::filesystem::u8path(options.value("folder")); request.id=options.value("id");
    request.device=options.value("device"); request.file=options.value("file");
    request.account=options.value("account"); request.ai_id=options.value("ai-id");
    request.read_secret=options.has_flag("read-secret"); request.store_secret=options.has_flag("store-secret");
    if(request.read_secret && request.store_secret) return reject("account_request_invalid");
    if(request.store_secret) {
        // 秘密只接受有界标准输入；解析失败不回显输入、异常或参数。
        std::string input; char value;
        while(input.size()<4097 && std::cin.get(value)) input.push_back(value);
        if(input.size()>4096) return reject("account_secret_input_invalid");
        auto parsed=nlohmann::json::parse(input,nullptr,false);
        if(!parsed.is_object() || parsed.size()!=1 || !parsed.contains("password") || !parsed["password"].is_string())
            return reject("account_secret_input_invalid");
        request.password=parsed["password"].get<std::string>();
    }
    try {
        auto result=cred::desktop_account(request);
        std::cout<<result.dump()<<'\n'; return result.value("ok",false)?0:1;
    } catch(...) { return reject("account_operation_failed"); }
}

int command_desktop_reference_prepare(const Options& options) {
    std::string error;
    nlohmann::json result;
    if(!CheckAllowedOptions(options,{"folder","device","ai-id"},{"apply","json"},error))
        result={{"ok",false},{"code","reference_request_invalid"}};
    else try {
        result=cred::prepare_desktop_references(std::filesystem::u8path(options.value("folder")),
            options.value("device"),options.value("ai-id"),options.has_flag("apply"));
    }catch(...){result={{"ok",false},{"code","reference_operation_failed"}};}
    std::cout<<result.dump()<<'\n';return result.value("ok",false)?0:1;
}

// secret-file 与 secret-stdin 必须二选一；禁止把源秘密文件放在所选凭证夹内。
// 读完整输入后再移除 BOM／末尾 CRLF，并限制值格式与64 KiB；不是有界流式读取。
// 返回的秘密只供当前写用例使用，调用者负责尽快清零自有缓冲区，不写日志。
bool read_secret_source(const Options& options,
                        const std::filesystem::path& folder,
                        std::string& secret, std::string& error) {
    secret.clear();
    const std::string file = options.value("secret-file");
    const bool from_stdin = options.has_flag("secret-stdin");
    if (!file.empty() == from_stdin) {
        error = "需要且只能指定 --secret-file 或 --secret-stdin 之一";
        return false;
    }
    if (!file.empty()) {
        std::error_code ec;
        const std::filesystem::path secret_path =
            std::filesystem::weakly_canonical(std::filesystem::u8path(file), ec);
        const std::filesystem::path folder_path =
            std::filesystem::weakly_canonical(folder, ec);
        if (!secret_path.empty() && !folder_path.empty()) {
            const std::filesystem::path relative =
                std::filesystem::relative(secret_path, folder_path, ec);
            if (!ec && !relative.empty() && relative.native().rfind(L"..", 0) != 0) {
                error = "secret 文件不能放在凭证夹内";
                return false;
            }
        }
        std::ifstream in(std::filesystem::u8path(file), std::ios::binary);
        if (!in) {
            error = "无法读取 secret 文件";
            return false;
        }
        secret.assign(std::istreambuf_iterator<char>(in),
                      std::istreambuf_iterator<char>());
    } else {
        std::cin >> std::noskipws;
        secret.assign(std::istreambuf_iterator<char>(std::cin),
                      std::istreambuf_iterator<char>());
    }
    if (secret.size() >= 3 &&
        static_cast<unsigned char>(secret[0]) == 0xEF &&
        static_cast<unsigned char>(secret[1]) == 0xBB &&
        static_cast<unsigned char>(secret[2]) == 0xBF) {
        secret.erase(0, 3);
    }
    while (!secret.empty() &&
           (secret.back() == '\n' || secret.back() == '\r')) {
        secret.pop_back();
    }
    if (secret.empty()) {
        error = "secret 为空";
        return false;
    }
    if (secret.size() > 64 * 1024) {
        error = "secret 过长";
        return false;
    }
    for (unsigned char c : secret) {
        if (c == '\r' || c == '\n' || c == '\0') {
            error = "secret 不能包含换行或 NUL";
            secret.clear();
            return false;
        }
    }
    return true;
}

// 三个专用命令复用结果投影，业务写入和退出码仍由各入口决定。
template<class Result>
void print_entity_upsert(const Result& result) {
    constexpr bool credential = std::is_same_v<Result, cred::CredentialUpsertResult>;
    constexpr bool placement = std::is_same_v<Result, cred::PlacementUpsertResult>;
    nlohmann::ordered_json j;
    j["ok"] = result.ok;
    j["applied"] = result.applied;
    if constexpr (placement) j["skipped"] = result.skipped;
    j["code"] = result.code;
    if (!result.id.empty()) j["id"] = result.id;
    if constexpr (placement) {
        if (!result.credential_id.empty()) j["credential_id"] = result.credential_id;
        if (!result.device_id.empty()) j["device_id"] = result.device_id;
    }
    if (!result.action.empty()) j["action"] = result.action;
    if (result.rev > 0) j["rev"] = result.rev;
    if constexpr (credential) j["secret_set"] = result.secret_set;
    if (!result.backup_path.empty()) j["backup"] = result.backup_path;
    if (!result.error.empty()) j["error"] = result.error;
    std::cout << j.dump() << "\n";
}

// 未指定时保留调用方的哨兵默认；显式指定必须为正整数，CAS 规则由 writer 决定。
bool parse_expected_revision(const Options& options, int& revision) {
    return parse_integer_option(options, "expected-rev", revision, 1,
        std::numeric_limits<int>::max(), "expected-rev 必须是正整数", "expected-rev 必须是整数");
}

// 凭证专用入口：先验证选项／必填与秘密来源，再构造候选交共享 EntityWrite。
// --apply 控制落盘；结果只暴露 secret_set，不回显值。清零减少当前缓冲区停留，不保证所有复制被擦除。
int command_credential_upsert(const Options& options) {
    static const std::set<std::string> kValues = {
        "folder", "id", "service-id", "kind", "category", "host",
        "username", "app-id", "env", "scope", "endpoint", "origin",
        "expected-rev", "secret-file"};
    static const std::set<std::string> kFlags = {
        "apply", "json", "secret-stdin", "allow-create", "update-only",
        "allow-missing-service", "no-backup"};
    std::string option_error;
    if (!CheckAllowedOptions(options, kValues, kFlags, option_error)) {
        std::cerr << option_error << "\n";
        return 2;
    }
    if (options.value("folder").empty() || options.value("id").empty() ||
        options.value("service-id").empty()) {
        std::cerr << "需要 --folder、--id 和 --service-id\n";
        return 2;
    }
    cred::CredentialUpsertOptions upsert;
    upsert.folder = std::filesystem::u8path(options.value("folder"));
    upsert.id = options.value("id");
    upsert.service_id = options.value("service-id");
    upsert.kind = options.value("kind", "api_key");
    upsert.category = options.value("category", "ai");
    upsert.host = options.value("host");
    upsert.username = options.value("username");
    upsert.app_id = options.value("app-id");
    upsert.env = options.value("env");
    upsert.scope = options.value("scope");
    upsert.endpoint = options.value("endpoint");
    upsert.origin = options.value("origin", "hermes");
    upsert.apply = options.has_flag("apply");
    upsert.allow_create = !options.has_flag("update-only");
    upsert.allow_update = true;
    upsert.allow_missing_service = options.has_flag("allow-missing-service");
    upsert.backup = !options.has_flag("no-backup");
    if (!parse_expected_revision(options, upsert.expected_rev)) return 2;
    std::string secret;
    std::string error;
    if (!read_secret_source(options, upsert.folder, secret, error)) {
        std::cerr << error << "\n";
        return 2;
    }
    // RAII 保证本地 secret 在正常返回／异常展开时清零；upsert.secret 是另一份拷贝，稍后也单独擦除。
    cred::ScopedSecretWipe zero{secret};
    upsert.secret = secret;
    const cred::CredentialUpsertResult result =
        cred::UpsertCredential(upsert);
    if (!upsert.secret.empty()) {
        SecureZeroMemory(upsert.secret.data(), upsert.secret.size());
    }
    print_entity_upsert(result);
    if (!result.ok) return result.code == "dry_run" ? 0 : 1;
    return 0;
}

// service 读取完整 JSON 对象作为候选；特定端点／网络允许范围留在 ServiceApi 专用校验。
int command_service_upsert(const Options& options) {
    static const std::set<std::string> kValues = {
        "folder", "json-file", "origin", "expected-rev"};
    static const std::set<std::string> kFlags = {
        "apply", "json", "no-backup", "allow-private-network"};
    std::string option_error;
    if (!CheckAllowedOptions(options, kValues, kFlags, option_error)) {
        std::cerr << option_error << "\n";
        return 2;
    }
    if (options.value("folder").empty() || options.value("json-file").empty()) {
        std::cerr << "需要 --folder 和 --json-file\n";
        return 2;
    }
    nlohmann::json row;
    std::string error;
    if (!read_json_object_file(options.value("json-file"), row, error)) {
        std::cerr << error << "\n";
        return 2;
    }
    cred::ServiceUpsertOptions upsert;
    upsert.folder = std::filesystem::u8path(options.value("folder"));
    upsert.row = std::move(row);
    upsert.origin = options.value("origin", "hermes");
    upsert.apply = options.has_flag("apply");
    upsert.backup = !options.has_flag("no-backup");
    upsert.allow_private_network = options.has_flag("allow-private-network");
    if (!parse_expected_revision(options, upsert.expected_rev)) return 2;
    const cred::ServiceUpsertResult result = cred::UpsertService(upsert);
    print_entity_upsert(result);
    if (!result.ok) return 1;
    return 0;
}

// placement 关联 credential 与 device，不复制秘密；先消除互斥模式再交共享 writer。
// 默认“已存在则跳过”，更新／仅创建等模式必须显式选择；保留冲突15、锁忙17等可区分退出码。
int command_placement_upsert(const Options& options) {
    static const std::set<std::string> kValues = {
        "folder", "credential-id", "device-id", "state", "note", "origin", "expected-rev"};
    static const std::set<std::string> kFlags = {
        "apply", "json", "update", "update-only", "create-only",
        "skip-existing", "no-backup"};
    std::string option_error;
    if (!CheckAllowedOptions(options, kValues, kFlags, option_error)) {
        std::cerr << option_error << "\n";
        return 2;
    }
    const bool update = options.has_flag("update");
    const bool update_only = options.has_flag("update-only");
    const bool create_only = options.has_flag("create-only");
    const bool skip = options.has_flag("skip-existing");
    if ((update && skip) || (update_only && skip) || (create_only && skip) ||
        (update_only && create_only)) {
        std::cerr << "--update/--update-only/--create-only/--skip-existing 冲突\n";
        return 2;
    }
    if (options.value("folder").empty() ||
        options.value("credential-id").empty() ||
        options.value("device-id").empty()) {
        std::cerr << "需要 --folder、--credential-id、--device-id\n";
        return 2;
    }

    cred::PlacementUpsertOptions upsert;
    upsert.folder = std::filesystem::u8path(options.value("folder"));
    upsert.credential_id = options.value("credential-id");
    upsert.device_id = options.value("device-id");
    upsert.note = options.value("note");
    upsert.origin = options.value("origin");
    upsert.state = options.value("state");
    upsert.apply = options.has_flag("apply");
    upsert.backup = !options.has_flag("no-backup");
    upsert.skip_existing = !(update || update_only || create_only);
    upsert.allow_create = !update_only;
    upsert.allow_update = !create_only;
    if (options.values.find("state") != options.values.end()) {
        upsert.state_set = true;
    }
    if (!parse_expected_revision(options, upsert.expected_rev)) return 2;

    const cred::PlacementUpsertResult result = cred::UpsertPlacement(upsert);
    print_entity_upsert(result);
    if (result.ok) return 0;
    if (result.code == "bad_input" || result.code == "usage") return 2;
    if (result.code == "cas_conflict") return 15;
    if (result.code == "lock_busy") return 17;
    return 1;
}

// 生成可检查的授权候选计划并原子替换输出文件，不直接签发 grant。
// 这是会写计划文件的命令，不要把所有“未带 --apply”的 CLI 都理解成完全无文件副作用。
int command_ai_plan(const Options& options) {
    const std::string folder = options.value("folder");
    if (folder.empty()) {
        std::cerr << "需要 --folder DIR\n";
        return 2;
    }
    cred::AiPlanOptions plan;
    plan.folder = std::filesystem::u8path(folder);
    if (!options.value("authority-id").empty()) {
        plan.authority_id = options.value("authority-id");
    }
    if (!parse_integer_option(options, "authority-epoch", plan.authority_epoch, 0,
        std::numeric_limits<int>::max(), "authority-epoch 必须是非负整数")) return 2;
    if (!options.value("issued-by").empty()) {
        plan.issued_by_id = options.value("issued-by");
    }
    plan.now = options.value("now");

    const cred::AiPlanResult result = cred::plan_ai_grants(plan);
    if (!result.ok) {
        std::cerr << result.error << "\n";
        return 1;
    }

    const std::string out = options.value("out", "build\\ai-plan.jsonl");
    std::string content;
    for (const nlohmann::ordered_json& grant : result.planned_grants) {
        content += grant.dump();
        content.push_back('\n');
    }
    std::string write_error;
    if (!cred::write_text_atomic(std::filesystem::u8path(out), content,
                                 write_error)) {
        std::cerr << write_error << "\n";
        return 1;
    }

    nlohmann::ordered_json summary;
    summary["ok"] = true;
    summary["bindings"] = result.bindings;
    summary["grants"] = result.grants;
    summary["out"] = out;
    summary["warnings"] = result.warnings;
    std::cout << summary.dump() << "\n";

    return 0;
}

// 只读验证当前快照中的关系；--strict 只是把警告也作为失败，不是额外开启全字段 schema。
int command_folder_check(const Options& options) {
    const std::string folder = options.value("folder");
    if (folder.empty()) {
        std::cerr << "需要 --folder DIR\n";
        return 2;
    }
    cred::CredFolderRepository repository(std::filesystem::u8path(folder));
    const cred::Result<cred::FolderLoad> loaded = repository.Load();
    if (!loaded) {
        std::cerr << loaded.error().message << "\n";
        return 1;
    }
    const cred::FolderCheckResult result =
        cred::check_folder_references(*loaded);
    const bool strict = options.has_flag("strict");
    nlohmann::ordered_json out;
    out["ok"] = result.ok;
    out["errors"] = result.errors;
    out["warnings"] = result.warnings;
    out["issues"] = nlohmann::ordered_json::array();
    for (const cred::FolderCheckIssue& issue : result.issues) {
        out["issues"].push_back(
            {{"severity", issue.severity},
             {"file", issue.file},
             {"id", issue.id},
             {"message", issue.message}});
    }
    std::cout << out.dump(2) << "\n";

    if (!result.ok) return 1;
    if (strict && result.warnings > 0) return 1;
    return 0;
}

// Git stdin/stdout 协议适配；get 的结果可能是秘密，不能再包一层通用 JSON 或日志。
// store／erase 为既定 no-op，避免对它们追加本次读取审计。
int command_folder_git_credential(const Options& options) {
    const std::string key = options.value("key");
    if (key.empty()) {
        std::cerr << "folder-git-credential 必须指定 --key\n";
        return 1;
    }
    const std::string operation =
        options.positional.empty() ? "get" : options.positional[0];
    const int code = cred::run_folder_git_credential(
        options.value("folder"), options.value("file"), key, operation,
        std::cin, std::cout, std::cerr, options.value("machine"));
    if (operation != "store" && operation != "erase") {
        const std::string machine = options.value("machine").empty()
                                        ? cred::current_machine()
                                        : options.value("machine");
        write_folder_audit(machine, key, "extract", "git-helper",
                           code == 0 ? "ok" : "denied");
    }
    return code;
}

// 解析并输出受管 key 路径／host／user，不启动 SSH。审计描述读取结果而不记录私钥正文。
int command_folder_ssh(const Options& options) {
    const std::string key = options.value("key");
    if (key.empty()) {
        std::cerr << "folder-ssh 必须指定 --key\n";
        return 1;
    }
    const int code = cred::run_folder_ssh_identity(
        options.value("folder"), options.value("file"), key,
        options.value("print", "key"), std::cout, std::cerr,
        options.value("machine"));
    const std::string machine = options.value("machine").empty()
                                    ? cred::current_machine()
                                    : options.value("machine");
    write_folder_audit(machine, key, "extract", "ssh-helper",
                       code == 0 ? "ok" : "denied");
    return code;
}

// 此入口可能创建受管 keys 目录；仅目录管理，不代表私钥已生成或设备已授权。
int command_folder_keys(const Options& options) {
    return cred::run_folder_ensure_keys(options.value("folder"), std::cout,
                                        std::cerr);
}

// 先限制明确 scope／repo，再展示精确 URL 的配置计划；--apply 才调用真实 Git 写配置。
// remove 只依赖 URL 和作用域，故即使原凭证已删除仍能卸载对应 helper。
int command_folder_git_config(const Options& options) {
    cred::GitHelperOptions config;
    config.folder = std::filesystem::u8path(options.value("folder"));
    config.key = options.value("key");
    config.url = options.value("url");

    const std::string scope = options.value("scope", "repo");
    if (scope == "global") {
        config.global = true;
    } else if (scope == "repo") {
        config.global = false;
        if (options.repos.size() != 1) {
            std::cerr << "repo scope 需要且只能有一个 --repo DIR\n";
            return 1;
        }
        config.repo = std::filesystem::u8path(options.repos.front());
    } else {
        std::cerr << "--scope 必须是 repo 或 global\n";
        return 1;
    }

    if (options.has_flag("remove")) {
        const std::string config_key = cred::GitHelperConfigKey(config.url);
        if (config_key.empty()) {
            std::cerr << "移除需要 --url HTTP(S)_ORIGIN\n";
            return 1;
        }
        if (!options.has_flag("apply")) {
            std::cout << "git "
                      << (config.global ? "--global" : "-C <repo> --local")
                      << " config --unset-all " << config_key
                      << "\n（dry-run；加 --apply 执行）\n";
            return 0;
        }
        std::string error;
        if (!cred::RemoveGitHelper(config, error)) {
            std::cerr << error << "\n";
            return 1;
        }
        std::cout << "removed credential helper (" << scope << ")\n";
        return 0;
    }

    cred::GitHelperPlan plan;
    std::string error;
    if (!cred::BuildGitHelperPlan(config, plan, error)) {
        std::cerr << error << "\n";
        return 1;
    }
    std::cout << "scope=" << scope << " url=" << plan.url << "\n";
    std::cout << "helper=" << plan.helper_command << "\n";
    if (!plan.existing_values.empty()) {
        std::cout << "existing=" << plan.existing_values.size() << "\n";
        for (const std::string& value : plan.existing_values) {
            std::cout << "  " << (value.empty() ? "(empty)" : value) << "\n";
        }
    }
    if (plan.conflict) {
        std::cout << "conflict=yes (需要 --force 覆盖)\n";
    }
    for (const std::string& command : plan.config_commands) {
        std::cout << "  " << command << "\n";
    }
    if (!options.has_flag("apply")) {
        std::cout << "（dry-run；加 --apply 执行）\n";
        return 0;
    }
    if (!cred::ApplyGitHelper(config, options.has_flag("force"), error)) {
        std::cerr << error << "\n";
        return 1;
    }
    std::cout << "installed credential helper (" << scope << ")\n";
    return 0;
}

}  // namespace

// 原生宽字符命令行转换一次为 UTF-8，保留中文路径；命令表是唯一分派入口。
// 错误处理沿各协议保留既有退出码，不能把任何非零都改为同一种“失败1”。
int main(int argc, char** argv) {
    (void)argc;
    (void)argv;
    SetConsoleOutputCP(CP_UTF8);

    std::vector<std::string> args;
    int wide_argc = 0;
    LPWSTR* wide_argv = CommandLineToArgvW(GetCommandLineW(), &wide_argc);
    if (wide_argv) {
        for (int i = 1; i < wide_argc; ++i) {
            args.push_back(cred::wide_to_utf8(std::wstring(wide_argv[i])));
        }
        LocalFree(wide_argv);
    }

    if (args.empty() || args[0] == "--help" || args[0] == "-h") {
        std::cout << kUsage;
        return args.empty() ? 1 : 0;
    }
    if (args[0] == "--version") {
        std::cout << "cred " << CRED_VERSION_TEXT << "\n";
        return 0;
    }

    const std::string command = args[0];
    std::vector<std::string> rest(args.begin() + 1, args.end());
    const Options options = parse_options(rest);

    // 函数指针只路由已解析选项；Broker 的传输适配留在功能分支，共享业务判据不在表中复制。
    static const std::pair<const char*, int (*)(const Options&)> commands[] = {
        {"desktop-account", command_desktop_account},
        {"desktop-reference-prepare", command_desktop_reference_prepare},
        {"grant-list", command_grant_list},
        {"grant-check", command_grant_check},
        {"grant-issue", command_grant_issue},
        {"grant-revoke", command_grant_revoke},
        {"placement-check", command_placement_check},
        {"credential-upsert", command_credential_upsert},
        {"service-upsert", command_service_upsert},
        {"placement-upsert", command_placement_upsert},
        {"broker-serve", cred::broker_cli_serve},
        {"broker-sign", cred::broker_cli_sign},
        {"broker-call", cred::broker_cli_call},
        {"ai-plan", command_ai_plan},
        {"folder-git-credential", command_folder_git_credential},
        {"folder-ssh", command_folder_ssh},
        {"folder-keys", command_folder_keys},
        {"folder-check", command_folder_check},
        {"folder-git-config", command_folder_git_config},
        {"list", command_list_folder},
    };
    for (const auto& entry : commands) {
        if (command == entry.first && (command != "list" || !options.value("folder").empty()))
            return entry.second(options);
    }

    std::cerr << "未知命令: " << command << "\n\n" << kUsage;
    return 1;
}
