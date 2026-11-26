// CAS（比较预期版本后写入）用于拒绝过期提交；具体比较修订号还是尾事件，以本文件接口为准。
// 验证 GUI 人类授权候选与当前目录关系：主体、签发人、设备、凭证修订和 placement。
// 不读取秘密、不产生事件；通过验证后仍须确认流程和 writer CAS。
#pragma once
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include "pipeline/L3_2-Permissions/L4_2_1-Grants.h"

namespace cred {
// Validate a GUI human grant against current catalog data. No secret retrieval.
// 同步借用 load/event；false 时 code 指向失败类别，调用者不能继续提交部分通过的候选。
bool validate_human_grant(const FolderLoad& load, const GrantEvent& event,
                           std::string& code);
}
