// CAS（比较预期版本后写入）用于拒绝过期提交；具体比较修订号还是尾事件，以本文件接口为准。
// 字段编辑器与不同 writer 之间的窄协议：先把文字转换为草稿，再确认、校验、提交。
// 转换本身不写文件；具体 writer 保持各自锁/CAS/原子替换语义。
#pragma once
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include <functional>

namespace cred {
enum class EditorValueKind { Existing, String, Boolean, Integer, StringList };
// kind 决定转换规则；preserve_empty/preserve_mask 表示保留旧值，不是把显示掩码写成新秘密。
struct EditorFieldInput {
    std::string key,text;
    EditorValueKind kind=EditorValueKind::Existing;
// 表单特殊保留策略：留空可表示不更新，显示掩码可表示沿用原秘密，不等于用户输入空串。
    bool preserve_empty=false,preserve_mask=false;
};
// 只有 ok=true 才能消费 value；失败不把半转换草稿交给调用方保存。
struct EditorDraftResult {
    bool ok=false;
    nlohmann::json value;
    std::string error;
    std::vector<std::string> changed_fields;
};
// ok=false 是转换错误；skipped=true 表示保留原值，不能把默认 value(null) 写回。
struct EditorValueResult {bool ok=false,skipped=false;nlohmann::json value;std::string error;};
// 单字段转换同步借用输入，不延长秘密文本寿命；FileContract 限制由调用者传入。
EditorValueResult convert_editor_value(const nlohmann::json& current,const EditorFieldInput& field);
// 纯转换：失败不暴露部分草稿，调用方继续保有输入控件与原快照。
EditorDraftResult convert_editor_fields(const nlohmann::json& current,const std::vector<EditorFieldInput>& fields);
// source/collection/key 标识本次保存的对象；刷新后不能只按旧表格行号猜测目标。
struct EditorIdentity {std::filesystem::path source;std::string collection,key;};
// written 表示 writer 回调成功，refresh 由此派生；object 帮 UI 按稳定身份回到记录。
struct EditorSaveResult {
    EditorIdentity object;
    bool written=false,refresh=false;
    std::string error;
};
// 窄保存协议：取消、校验失败均不调用 writer；各 writer 仍拥有锁/CAS/替换语义。
EditorSaveResult submit_editor_draft(const EditorIdentity& object,bool confirmed,
    const std::function<std::string()>& validate,const std::function<std::string()>& write);
}
