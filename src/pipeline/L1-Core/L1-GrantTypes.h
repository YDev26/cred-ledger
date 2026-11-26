// CAS（比较预期版本后写入）用于拒绝过期提交；具体比较修订号还是尾事件，以本文件接口为准。
// 授权层共用的数据结构，不引入 JSON 解析、磁盘或 Windows API。
// GrantEvent 是一个事件，Grant 是签发加可选撤销的重放结果；二者不能混为可覆盖的当前行。
// 字段中主体/设备/资源 ID 只是声明，是否可信由接入层认证及目录关系检查决定。
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace cred {

// 凭证授权数据与默认值；不引入加载器、JSON 或平台依赖。
// 四项限制的空值含义不同，以下逐项说明；不能把所有空集合统一成“全部允许”。
// resource_revision 将允许绑定到特定凭证修订，不能只比较 resource_id。
struct GrantConstraints {
    // read_metadata 的允许字段白名单；授权或请求这一列表为空都拒绝，不表示不限。
    std::vector<std::string> metadata_fields;
    // use_credential/proxy_exec 必需的具体操作白名单，如 http.request；空列表不允许执行操作。
    std::vector<std::string> operation_ids;
    // 空列表表示没有模型限制；非空时请求必须带确切 model，且在列表内，无通配符。
    std::vector<std::string> models;
    // 空表示本约束不绑定修订；非空则必须等于请求提供的资源修订，修订真实性由执行入口核对。
    std::string resource_revision;
};

// id 标识一项授权；event_id 标识一次事件。rev 是该授权内的 1/2，非文件行号。
// revoke.prev_event_id 必须指向同一授权的 issue.event_id；不是物理文件前一行的 event_id。
struct GrantEvent {
    // 协议格式版本，目前只接受 1；与普通资料行 v3、单授权 rev 分开。
    int schema_version = 1;
    // 本事件唯一 ID；目录加载还检查不同分区不得重复，不能以 grant id 代替。
    std::string event_id;
    // 授权的稳定 ID；同一 ID 最多一个 issue 和一个 revoke，续签用新的授权 ID。
    std::string id;
    // issue 固定 rev=1、revoke 固定 rev=2；不是可无限增加的一般资料修订。
    int rev = 1;
    std::string prev_event_id;
    std::string op;  // issue|revoke
    // authority_id 选择授权域；authority_epoch 表示该域的版本代次，执行请求必须精确相等。
    std::string authority_id;
    int authority_epoch = 0;
    // 接收权限的主体（human/ai）与签发人不同；subject_id 必须由可信入口关联真实身份。
    std::string subject_type;  // human|ai
    std::string subject_id;
    // 非空时绑定具体运行；AI 事件/请求要求运行 ID，human 可不绑定 run。
    std::string run_id;
    // 权限发生在哪台设备，按精确 ID 匹配；AI 必填，不从 subject 或机器昵称推断。
    std::string execution_node_id;
    // 授权资源目前仅 credential；resource_id 是凭证 ID，不是 service/app 的隐式通行证。
    std::string resource_type;  // credential
    std::string resource_id;
    // 动作是能力类别，执行还须 operation_ids 匹配；有 proxy_exec 不等于可跑任意命令。
    std::vector<std::string> actions;
    GrantConstraints constraints;
    // 谁签发与授权给谁分别保存；这里记录身份声明，解析器不替入口验证真实操作者。
    std::string issued_by_type;
    std::string issued_by_id;
    // 事件签发时间；not_before 是生效下界（含），expires_at 是截止上界（不含），文本均严格 UTC。
    std::string issued_at;
    std::string not_before;
    std::string expires_at;
    // issue 对应 active，revoke 对应 revoked；有效性还受时间/撤销/epoch/约束影响。
    std::string state;  // active|revoked
    // 人工原因/备注是事件资料，不应包含秘密，也不参与允许范围匹配。
    std::string reason;
    std::string note;
    // 仅撤销事件填写：撤销时刻、撤销者和原因；重放后由 has_revoke 拒绝该授权。
    std::string revoked_at;
    std::string revoked_by_type;
    std::string revoked_by_id;
    std::string revoke_reason;

    // 解析时算好的 UTC 秒；仅用于比较。
    int64_t issued_epoch = 0;
    int64_t not_before_epoch = 0;
    int64_t expires_epoch = 0;
    int64_t revoked_epoch = 0;
};

struct Grant {
    // 拥有签发事件副本；没有额外指向解析缓冲区的借用引用。
    GrantEvent issue;
    // 只有 true 时 revoke 才有意义；不能凭默认 revoke.state/时间推断撤销。
    bool has_revoke = false;
    GrantEvent revoke;
};

// ok=false 的快照不可参与正常授权；tail_event_id 是单文件物理尾，用于写入 CAS。
struct GrantStore {
    bool ok = false;
    // 重放后的授权集合，不按物理文件行序执行；加载失败时不可消费不完整集合。
    std::vector<Grant> grants;
    // 物理有效事件数，与 grants.size() 不同（一项 grant 可有 issue+revoke 两行）。
    size_t event_count = 0;
    // 仅单文件有实际物理尾；目录汇总刻意为空，写入必须取得目标设备分区的尾 CAS。
    std::string tail_event_id;  // 文件物理行序的最后一条事件
    std::string error_code;     // grants_unreadable|grants_invalid|chain_conflict
    std::string error;          // 不含行内容/secret
};

// now 是判定时间，不在纯规则内部取时钟；trusted_management_entry 只能由可信入口设置。
struct GrantRequest {
    // 与事件授权域和 epoch 精确匹配；请求不能自行挑一个旧 epoch 继续用已失效授权。
    std::string authority_id;
    int authority_epoch = 0;
    // 身份是可信入口建立后填入的上下文；纯 evaluator 不认证请求字符串中的自称。
    std::string subject_type;
    std::string subject_id;
    // AI 请求必须非空，事件 run 非空时还需相等；execution_node_id 同样精确匹配。
    std::string run_id;
    std::string execution_node_id;
    // 明确请求哪一个 credential；不自动沿 service/app 引用扩大到其他凭证。
    std::string resource_type;
    std::string resource_id;
    // action 是类别，operation_id 是实际操作，两者分开检查；model 为公开模型 ID。
    std::string action;
    std::string operation_id;
    std::string model;
    // 执行入口读取到的凭证修订；grant 有修订限制时不能为空且需精确相等。
    std::string resource_revision;
    // read_metadata 实际想读取的字段，不能为空；每一项都要包含在授权白名单。
    std::vector<std::string> metadata_fields;
    std::string now;  // RFC3339 UTC，必填
    // 默认 false，只影响 modify_grant 的人工入口政策；不能从 AI 请求体直接信任。
    // CLI grant-check 的 --trusted-management-entry 是本机调用者声明，不构成 OS 身份认证；Broker 需由认证流程建立。
    bool trusted_management_entry = false;
};

struct GrantPolicy {
    // 保守默认：AI 不得 read_secret；首版 CLI 不暴露放行参数。
    bool allow_ai_read_secret = false;
};

// 默认拒绝；code/exit_code 用于机器分支，message 只用于安全诊断，不应拼接秘密值。
struct GrantDecision {
    bool allow = false;
    std::string code;
    int exit_code = 11;
    std::string grant_id;
    std::string event_id;
    std::string message;  // 不含 request/grant 的 secret 值
};

}  // namespace cred
