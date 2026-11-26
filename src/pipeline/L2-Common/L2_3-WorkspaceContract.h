// 工作区 JSONL 的内存模型与加载边界；双语标签、字段视图、动作只描述呈现。
// Result.ok 为真才使用 contract；Builtin 返回缓存借用引用，调用者不修改其生命周期。
#pragma once
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include <map>
#include <set>
namespace cred::ui {
// 同屏双语标签值：两文相同或缺一时不重复；Text 返回独立 wstring，转换失败由调用链处理。
struct WorkspaceLabel {std::string chinese,english;std::wstring Text() const;};
// 字段声明：id 是契约内声明身份，key 是记录键，collection 可把提示限制到指定集合；二者不能混为记录 ID。
// type/access/views 决定控件和可见位置，group/order 决定排布；required/sensitive 只加强呈现约束，不授予业务访问。
// generator 只选择注入的生成规则，options 供枚举，bounded/minimum/maximum 仅适用于声明了范围的整数。
struct ContractField {
    std::string id,key,type,access,group,generator,collection;WorkspaceLabel label,description;bool required=false,sensitive=false;
    int order=0;
    std::vector<std::string> views,options;int minimum=0,maximum=0;bool bounded=false;
    // 运行时选择器可显示昵称。下拉顺序与保存值仍取自 options；不改变 JSONL 契约。
    std::map<std::string,std::wstring> option_labels;
};
// 仅初始化手写表单共有的键、双语标签、类型和可编辑标志；必填/只读/选项仍由领域设置。
ContractField MakeEditableField(std::string key, WorkspaceLabel label, std::string type = "string");
// 动作声明把双语标签连接到已登记 command；command 不是任意代码或自动注册的新业务能力。
struct ContractAction {std::string id,command;WorkspaceLabel label;};
// 一个工作区的完整对象声明及有序 fields/actions；adapter 必须是解析器认识的功能，不能动态加载任意实现。
struct WorkspaceContract {std::string id,adapter;WorkspaceLabel label;std::vector<ContractField> fields;std::vector<ContractAction> actions;};
// 解析结果始终携带来源错误/行号；仅 ok=true 时 contract 完整可用，失败时不得继续使用部分字段。
struct WorkspaceContractResult {bool ok=false;WorkspaceContract contract;std::string error;size_t line=0;};
// 资源上界用于拒绝过大文件/单行和过多非空行；不是业务资料总容量或授权数量上限。
inline constexpr size_t kWorkspaceMaxBytes=1024*1024,kWorkspaceMaxLines=4096,kWorkspaceMaxLineBytes=64*1024;
// 严格 JSON 对象成员解析，发现重复键抛异常；与下面捕获错误并返回 Result 的契约解析入口区别使用。
nlohmann::json ParseWorkspaceJson(const std::string& bytes);
// 逐行解析 v1 工作区对象/字段/动作并检查类型、引用和唯一性；普通非法输入转成错误结果而非静默降级。
WorkspaceContractResult ParseWorkspaceContract(const std::string& bytes,const std::string& source);
// 按白名单 ID 读取打包资源，permissions_management 例外从随包 definition 文件读；缺失/过大/未知 ID 抛异常。
std::string WorkspaceResource(const std::string& id);
// 由当前 EXE 位置生成 templates/workspaces/id；不依赖 cwd，也不意味着目标文件必然存在。
std::filesystem::path WorkspaceTemplateFolder(const std::string& id);
// 用于拒绝把程序模板树当作可写个人资料；这是路径归属判断，不替代完整文件系统 ACL 验证。
bool IsWorkspaceTemplate(const std::filesystem::path& folder);
// 按 ID 首次加载并缓存，返回借用引用；加载/契约校验失败抛异常，界面装配应中止并给出诊断。
const WorkspaceContract& BuiltinWorkspaceContract(const std::string& id);
// 精确匹配 key，未找到抛异常；调用方不应凭显示标签定位字段或自行猜一个默认声明。
const ContractField& WorkspaceFieldFor(const WorkspaceContract& contract,const std::string& key);
// 精确匹配登记的 command，未找到抛异常；防止 UI 绑定到声明中没有的动作。
const ContractAction& WorkspaceActionFor(const WorkspaceContract& contract,const std::string& command);
// 沿调用方给定 keys 顺序补齐显示提示，再合并文件契约安全限制；不复制业务数据，也不重排原 JSONL 历史。
std::vector<ContractField> ProjectFileFields(const WorkspaceContract& contract,const cred::FileContract& source,const std::vector<std::string>& keys);
// 按值返回新字段，required/secret 只加严，源集合/字段只读会强制 read_only；不修改传入 FileContract。
ContractField MergeWorkspaceField(ContractField field,const cred::FileContract& source);
// 本地显式 UI 声明优先，缺 columns 时借随包默认补呈现；原只读/hidden/secret 限制保留并趋严，运行默认值不由此重写。
cred::FileContract WorkspaceFolderViewContract(const cred::FileContract& source,const std::string& workspace);
}
