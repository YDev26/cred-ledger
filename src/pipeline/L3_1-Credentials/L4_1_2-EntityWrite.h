// CAS（比较预期版本后写入）用于拒绝过期提交；具体比较修订号还是尾事件，以本文件接口为准。
// 凭证、服务和 placement 的共享写用例，GUI/CLI 传参数，不各自拼修订行。
// 默认 apply=false：返回校验后的预览而不修改产品数据；applied 才表示本次已写入。
// expected_rev 用于拒绝过期修改，备份/重读/写后核验由实现编排。
#pragma once

#include <filesystem>
#include <string>

#include <nlohmann/json.hpp>

namespace cred {

// folder/id 定位目标；secret 是调用方从受限输入取得的明文，不能经 argv 或结果回显。
// expected_rev=-1 保留既有可选比较语义，不应宣传为所有调用都强制提供 CAS。
struct CredentialUpsertOptions {
    std::filesystem::path folder;
    std::string id;
    std::string service_id;
    std::string kind = "api_key";
    std::string category = "ai";
    std::string host;
    std::string username;
    std::string app_id;
    std::string env;
    std::string scope;
    std::string endpoint;
    std::string secret;  // 由 CLI 从受限文件/stdin 填入；绝不进 argv
    std::string origin = "hermes";
    int expected_rev = -1;
// 允许哪些写入类型是调用方显式策略；禁止创建时无记录应拒绝，不能自动切成创建。
    bool allow_create = true;
    bool allow_update = true;
    bool allow_missing_service = false;
// apply 时是否创建原文件备份；关闭备份会降低写后核验失败时的可恢复性。
    bool backup = true;
// false 返回计划/验证结果，true 才进入锁/备份/重验/追加阶段；不等于跳过业务校验。
    bool apply = false;
};

// ok 可表示有效预览，必须同时检查 applied；secret_set 只报告是否设置，不返回值。
struct CredentialUpsertResult {
    bool ok = false;
    bool applied = false;
    std::string code;
    std::string error;
    std::string id;
    std::string action;  // create|update
    int rev = 0;
    bool secret_set = false;
    std::string backup_path;  // 只有路径，不含 secret
};

// 借用 options 直到同步返回；秘密保留在输入对象/临时副本中，结果只给 ID、修订和是否设置。
CredentialUpsertResult UpsertCredential(const CredentialUpsertOptions& options);

// 服务 row 不可夹带秘密，allow_private_network 是显式能力开关，不是绕过全部 endpoint 校验。
struct ServiceUpsertOptions {
    std::filesystem::path folder;
    nlohmann::json row;  // 不含 secret
    std::string origin = "hermes";
    int expected_rev = -1;
    bool allow_private_network = false;
    bool backup = true;
    bool apply = false;
};

struct ServiceUpsertResult {
    bool ok = false;
    bool applied = false;
    std::string code;
    std::string error;
    std::string id;
    std::string action;  // create|update
    int rev = 0;
    std::string backup_path;
};

// 完整服务候选经专用 API 校验；成功预览不会自动启动/重启任何代理。
ServiceUpsertResult UpsertService(const ServiceUpsertOptions& options);

// device_id 精确定位设备；state_set 区分“未填写”和“要求改状态”，避免更新时覆盖旧值。
struct PlacementUpsertOptions {
    std::filesystem::path folder;
    std::string credential_id;
    std::string device_id;  // 精确匹配 active devices.id
    std::string state;  // present|missing；create 空=present，update 未给=保留
    bool state_set = false;
    std::string note;
    std::string origin;  // create 空=hermes-authorized；update 未给=保留
    int expected_rev = -1;
    bool allow_create = true;
    bool allow_update = true;
    bool skip_existing = true;  // 默认跳过；--update 关闭
    bool backup = true;
    bool apply = false;
};

struct PlacementUpsertResult {
    bool ok = false;
    bool applied = false;
    bool skipped = false;
    std::string code;
    std::string error;
    std::string id;
    std::string credential_id;
    std::string device_id;
    std::string action;  // create|update|skip
    int rev = 0;
    std::string backup_path;
};

// 写设备登记的资料事件，不复制秘密，也不把 present 变成实际文件探测结果。
PlacementUpsertResult UpsertPlacement(const PlacementUpsertOptions& options);

}  // namespace cred
