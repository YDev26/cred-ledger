// 共享授权判定的窄入口。输入是调用方已加载的事件快照、请求和显式策略。
// 输出为 GrantDecision；调用方必须检查 allow/exit_code，不能只检查消息是否为空。
// 本函数不认证真实用户，不获得秘密，也不替调用方锁定文件快照。
#pragma once

#include "pipeline/L1-Core/L1-GrantTypes.h"

namespace cred {

// 仅按借用输入与显式时间判定；不读文件、不取当前时间、不执行命令。
// request.now 必须显式提供；使用请求中的主体字段前，入口须已建立可信身份。
// 借用 store/request/policy 仅持续本次同步调用，返回值不含指向输入的指针。
GrantDecision evaluate_grants(const GrantStore& store,
                              const GrantRequest& request,
                              const GrantPolicy& policy);

}  // namespace cred
