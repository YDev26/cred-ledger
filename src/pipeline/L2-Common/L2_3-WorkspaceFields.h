// 声明契约呈现和显式字段动作；binding 连接字段键/命令与控件 ID，不复制业务规则。
// Execute 回调在当前 UI 调用期间同步执行；引用目标以 file/id 稳定定位，label 仅供人识别。
#pragma once
#include "pipeline/L2-Common/L2_3-WorkspaceContract.h"
#include "pipeline/L2-Common/L2_1-EditorDraft.h"
#include <windows.h>
#include <functional>
namespace cred::ui {
// 只选 view 与 group 同时匹配的声明并保留原顺序；不解析记录，也不授予字段读取权限。
std::vector<ContractField> ContractViewFields(const WorkspaceContract& contract,const std::string& view,const std::string& group={});
// 创建列表列；宽度由此处转成当前 DPI 像素，调用者不要再对结果缩放。
void ContractViewColumns(HWND list,const WorkspaceContract& contract,const std::string& group={});
// 对同组 list 字段生成显示单元格，敏感值遮罩；用于展示，不能回写成原 JSON 数据。
std::vector<std::wstring> ContractViewCells(const WorkspaceContract& contract,const nlohmann::json& data,const std::string& group={});
// 把稳定 command 对到页面控件 ID 和同步 execute；回调捕获的页面/状态必须在分派期间存活。
struct ContractActionBinding {
    const char* command;
    int control;
    std::function<void()> execute = {};
    bool primary = false;
};
// 只为契约中声明且绑定匹配的动作创建按钮，声明或绑定缺一不会自动补业务实现。
void CreateContractActions(HWND parent,const WorkspaceContract& contract,const std::vector<ContractActionBinding>& bindings);
// control 匹配且契约允许该 command 时同步调用回调并返回 true；false 表示本绑定未消费该命令。
bool DispatchContractAction(const WorkspaceContract& contract,const std::vector<ContractActionBinding>& bindings,int control);
// key 连接字段声明，control/label 是同页 HWND 子控件 ID；不保存记录值或窗口所有权。
struct WorkspaceControlBinding {std::string key;int control,label;};
// 按 type 创建枚举/布尔选择器或文本控件；read_only/sensitive 影响控件样式，仍需业务层重新校验写入。
void CreateContractField(HWND parent,const ContractField& field,const WorkspaceControlBinding& binding,DWORD edit_style=0);
// 从 current 显示现有字段；敏感值以占位符显示，不能据显示文字推断真实秘密已被抹除。
void SetContractFieldValue(HWND control,const ContractField& field,const nlohmann::json& current);
// 将控件值转换为候选 JSON：ok=false 是转换错误，skipped=true 表示保留旧值（如只读或未改秘密）。
// 不在此落盘；成功转换也不代表记录引用、授权或 revision 校验已通过。
cred::EditorValueResult ReadContractFieldValue(HWND control,const ContractField& field,const nlohmann::json& current);
// 仅创建 bindings 明确列出的字段，未绑定字段不会被自动删除或填成空值。
void CreateContractFields(HWND parent,const WorkspaceContract& contract,const std::vector<WorkspaceControlBinding>& bindings);
// x/y/width/row_height 使用逻辑单位；返回下一块内容的逻辑 y，内部 Move 统一转换 DPI。
int LayoutContractFields(HWND parent,const WorkspaceContract& contract,const std::vector<WorkspaceControlBinding>& bindings,int x,int y,int width,int row_height=64);
// 以 details 视图顺序拼接存在字段的展示文本，敏感值仍遮罩；结果不是可执行或可回写的 JSON。
std::wstring ContractDetails(const WorkspaceContract& contract,const nlohmann::json& data);
// 优先本地 column_labels，再投影共享契约标签；标签可变化，调用方仍应按稳定字段键操作。
std::wstring FileFieldLabel(const cred::FileContract& contract,const std::string& field);
// 引用目标由 file/id 唯一定位，label 仅供选择器识别，不允许反向用 label 查找记录。
struct FileReferenceTarget {std::string file,id;std::wstring label;};
// 仅比较同一来源快照内的file/id，昵称变化不改变身份。
bool same_file_reference(const FileReferenceTarget& left,const FileReferenceTarget& right);
// 仅在已加载 source 快照中解析声明的关联，跳过秘密/隐藏引用并处理循环；不自动读取仓外目录。
std::vector<FileReferenceTarget> FileFieldReferences(const cred::FileContract& contract,const nlohmann::json& row,const std::string& field,const cred::FolderLoad& source);
// 无目标或用户取消返回 false 且不构成编辑；多目标弹菜单，选中才复制稳定 file/id 到 selected。
bool ChooseFileReference(HWND owner,HWND anchor,const std::vector<FileReferenceTarget>& targets,FileReferenceTarget& selected);
// 尝试记录 gui_reveal 元数据；当前失败不抛回调用方，void 返回不能作为“审计已成功”的证明。
void AuditFileReveal(const nlohmann::json& row,const char* caller,const char* result);
// 敏感字段先明确确认，写系统剪贴板后将序列号同步交给宿主倒计时；false 表示取消/空值/写失败。
// value 为本函数副本，会清零该副本；不承诺所有调用方/系统剪贴板副本安全擦除。
bool CopyFileField(HWND owner,const nlohmann::json& row,const std::wstring& label,std::string value,bool sensitive);
// 只接受契约投影得到的 Web URL，再交 ShellExecute 打开；true 只代表系统已接受打开请求。
bool OpenFileField(HWND owner,const cred::FileContract& contract,const nlohmann::json& row,const std::string& field);
// 按声明投影复制值/引用 ID；可能返回真实值，仅用于显式动作，不能将其当普通日志输出。
std::string FileFieldCopyValue(const cred::FileContract& contract,const nlohmann::json& row,const std::string& field,const cred::FolderLoad* source=nullptr);
// 只读显示投影，处理布尔双语、关联标签、汇总和遮罩；显示结果不应替代原始稳定 ID 或保存候选。
std::wstring FileFieldValue(const cred::FileContract& contract,const nlohmann::json& row,const std::string& field,const cred::FolderLoad* source=nullptr);
}
