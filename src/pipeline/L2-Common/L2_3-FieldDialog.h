// 声明共享字段编辑入口；字段描述负责呈现，业务层通过 save/generate 注入确定性实现。
// EditorSave 以空串表示成功，非空串是保留草稿并显示的错误；result 仅在返回 true 时代表确认后的候选。
#pragma once
#include <windows.h>
#include <functional>
#include "pipeline/L2-Common/L2_3-WorkspaceContract.h"

namespace cred::ui {
// 同步保存回调接收完整候选；空字符串为成功，错误字符串留在界面，回调须自行完成真实业务校验。
using EditorSave=std::function<std::string(const nlohmann::json&)>;
// 生成规则来自字段配置；业务方提供唯一实现，共享呈现层不依赖具体功能。
using FieldGenerator=std::function<bool(const std::string&,std::string&,std::string&)>;
// 分步表单同步借用领域提供的展示和校验函数。fields/advanced_fields 引用传入的字段键。
// description 只返回可以展示的说明；validate 返回用户可读错误，空表示可继续。
struct FieldDialogStep {
    std::wstring title;
    std::vector<std::string> fields, advanced_fields;
    std::function<std::wstring(const nlohmann::json&)> description, validate;
};
struct FieldDialogGuide {
    std::vector<FieldDialogStep> steps;
    std::wstring save_label;
};
// fields 按值进入编辑器，current/layout/source 复制到模态状态；函数返回后不再借用这些输入指针。
// false 包含取消/创建失败/未成功保存，true 时 result 可用；没有 save 时仅返回候选，不声称已写到磁盘。
bool ShowFieldDialog(HWND owner,const std::wstring& title,std::vector<ContractField> fields,
    const nlohmann::json* current,nlohmann::json& result,const EditorSave& save,const FieldGenerator& generate={},const cred::FileContract* layout=nullptr,const cred::FolderLoad* source=nullptr,
    bool confirm_dirty_close=false,bool prompt_on_close_even_clean=false,const FieldDialogGuide* guide=nullptr);
}
