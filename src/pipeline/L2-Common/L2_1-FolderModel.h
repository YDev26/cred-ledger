// 目录模型共享契约：文件声明→历史行/当前投影→字段呈现→追加修订。
// FolderLoad 包含完整 JSON，可能有明文秘密；不能因为类型名是“模型”就随意记录或导出。
// 读取快照不是跨文件事务；返回的借用指针仅在所属快照和容器不变时有效。
#pragma once

#include <cstdint>
#include <filesystem>
#include <istream>
#include <map>
#include <optional>
#include <string>
#include <vector>

#include <nlohmann/json.hpp>

namespace cred {

struct FileFieldGroup {
    std::string id, label;
    std::vector<std::string> fields;
    bool collapsed = false;
};

// 声明资料身份、字段和 UI 提示；secret/readonly 控制呈现，不等同业务授权。
// strict_revisions 决定该集合是否要求严格历史，普通资料投影与授权事件校验不是同一个 schema。
struct FileContract {
// 契约自身 v=1，与资料 row_version（通常 v3）分开；kind 区分声明类型。
    int v = 0;
    int row_version = 3;
    std::string kind;
// 实际集合文件名，可由声明展开；label 仅面向人，identity 是跨物理集合聚合的逻辑实体。
    std::string file;
    std::string label;
    std::string identity;
// 这些 JSON 字段共同决定逻辑 key，不能为空/重复；更换它们会改变修订归属。
    std::vector<std::string> key_fields;
// 写入时必填约束；不自动要求全部 UI 已声明字段都有值。
    std::vector<std::string> required_fields;
// 用于列表/详情的账号与平台列映射，是字段名，不是账号值或权限主体。
    std::string account_field;
    std::string platform_field;
// 指定哪些字段应掩码/禁止进入搜索；不是对静态文件加密，读取快照仍可能含原值。
    std::vector<std::string> secret_fields;
    // 系统字段：不进入表格/详情/编辑表单（如 v/entity/op/origin）。
    std::vector<std::string> hidden_fields;
    // 机器生成字段：显示可见，编辑表单不提交。
    std::vector<std::string> readonly_fields;
    // 整个集合只读（如 grants.jsonl）：GUI 禁用写操作。
    bool read_only_collection = false;
    // 仅影响 UI 表头/标签；JSON 键名不变。
    std::map<std::string, std::string> field_labels;
// 新记录草稿默认值，与实际旧记录数据分开；ui 描述字段顺序/分组/引用等呈现。
    nlohmann::json defaults = nlohmann::json::object();
    nlohmann::json ui = nlohmann::json::object();
// 为 true 时加载器拒绝重复修订/非法历史；普通集合的“最佳行”投影不等于严格事件链。
    bool strict_revisions = false;
// 下面是 JSON 键名映射，不是具体记录值；允许不同集合沿用自己的修订/操作/状态字段。
    std::string rev_field = "rev";
    std::string updated_ts_field = "updated_ts";
    std::string op_field = "op";
    std::string state_field = "state";
// 可选资料时间字段；显示本地时间不改变保存的 UTC 值。
    std::optional<std::string> time_field;
    // 认证映射由 AuthResolver/Git/SSH 消费者使用；字段名取自契约，不能假定为固定 JSON 键。
    std::string host_field;
    std::string username_field;
    std::string secret_field;
    std::string ssh_key_field;
};

// UI 可展开声明的内嵌对象；JSON Pointer 指向原记录，不建立第二份字段值。
// field 可是普通键或 JSON Pointer；不存在/无效路径返回 nullptr，结果借用 row，修改 row 后重新取。
const nlohmann::json* folder_field_value(const nlohmann::json& row,const std::string& field);
// 直接修改调用方 row 的字段/指针目标；这是内存变更，不持久化、不自动做业务授权。
void set_folder_field(nlohmann::json& row,const std::string& field,nlohmann::json value);
void erase_folder_field(nlohmann::json& row,const std::string& field);
std::vector<std::string> folder_record_fields(const FileContract& contract,const nlohmann::json& row);
// 返回契约 ui.references 中的借用说明或 nullptr，不执行引用加载。
const nlohmann::json* folder_field_reference(const FileContract& contract,const std::string& field);

// file/line 定位物理来源，key 标识逻辑对象，rev 标识修订；current/deleted 是加载后投影事实。
struct FolderRow {
    std::string file;
    int line = 0;
    nlohmann::json obj;
    std::string key;
    int rev = 1;
    std::string updated_ts;
    std::string op = "create";
    std::string state;
    bool current = false;
    bool deleted = false;
};

// all_rows 保留历史，current_rows 是另一个拥有值的投影，不应拿列表下标作为跨刷新身份。
struct FolderFile {
    FileContract contract;
    std::vector<FolderRow> all_rows;
    std::vector<FolderRow> current_rows;
    // JSONL 中字段首次出现的顺序（union，去重）。
    std::vector<std::string> field_order;
    std::vector<std::string> warnings;
};

namespace folder_error_code {
inline constexpr char kFolderUnavailable[] = "folder_unavailable";
inline constexpr char kContractMissing[] = "contract_missing";
inline constexpr char kContractEmpty[] = "contract_empty";
inline constexpr char kContractInvalid[] = "contract_invalid";
inline constexpr char kFileInvalid[] = "file_invalid";
inline constexpr char kFolderInvalid[] = "folder_invalid";
}  // namespace folder_error_code

// ok 为假时 files 可能只有部分加载内容，不能继续按正常授权或编辑快照使用。
// warnings 不等于 error；调用者可以选择把警告当严格检查失败，但加载器不隐含该策略。
struct FolderLoad {
    bool ok = false;
    std::filesystem::path folder;
    std::vector<FolderFile> files;
    std::vector<std::string> warnings;
    std::string error;
    // Stable diagnostic code for failures; empty on success; never contains
    // credential values or free-form user input.
    std::string code;
};

// 扫描契约及对应文件并返回拥有的快照；不自动校验所有跨集合引用，也不持有 writer 锁。
FolderLoad load_folder(const std::filesystem::path& folder);
// 包含契约、历史与呈现投影；相同快照不触发控件重建。
bool same_folder_snapshot(const FolderLoad& left, const FolderLoad& right);
// 单文件消费者与目录视图共用同一解析和当前修订投影。
// 单集合解析复用同一规则；调用者须检查 error，不能仅看返回对象是否有默认 contract。
FolderFile load_folder_file(const std::filesystem::path& path, const FileContract& contract, std::string& error);

// 只查询调用方持有的快照；不读取文件，不隐含 active 或唯一性判定。
// 查询只借用 load；容器替换、移动或重载后必须重新定位，不能缓存裸指针到下一次刷新。
const FolderFile* find_folder_file(const FolderLoad& load, const std::string& name);
// 按 id 找唯一非墓碑行；无匹配/重复/墓碑均返回 nullptr，不额外要求 state=active。
const FolderRow* find_current_row(const FolderFile* file, const std::string& id);
// 实体查询与物理文件名解耦；聚合仅供读取，写入必须定位原始文件。
bool has_folder_entity(const FolderLoad& load, const std::string& identity);
// 返回聚合副本，保留 row.file 原来源；只适合读取，不能把聚合 contract 当真实写目标。
FolderFile collect_folder_entity(const FolderLoad& load, const std::string& identity);
// id 非空时包含墓碑以拒绝跨文件歧义；空 id 仅接受唯一集合。
// 无目标或多集合命中返回 nullptr；id 非空时墓碑也参与歧义判断，避免误选另一文件。
const FolderFile* find_entity_file(const FolderLoad& load, const std::string& identity,
                                   const std::string& id = {});

namespace detail {
// 流解析与文件打开分离；借用输入，完整性失败不返回部分契约或最大修订。
bool read_folder_contracts(std::istream& input, std::vector<FileContract>& contracts,
                           std::string& error, std::string& code);
bool scan_max_revision(std::istream& input, const FileContract& contract, const std::string& key,
                       int& max_rev, bool& found, std::string& error);
// 流读取失败时清空部分集合，不能把有效前缀当成完整快照。
bool read_folder_rows(std::istream& input, const FileContract& contract, FolderFile& file,
                      std::string& error, std::string& code);
}
// 公开标签的可读性，不替代显式秘密复制或业务授权。
bool is_public_label_field(const FileContract& contract,const std::string& field);
bool is_secret_field(const FileContract& contract, const std::string& field);
// 数字后缀字段由同一契约模式分组，例如 email-* 匹配 email-1。
bool field_matches(const std::string& pattern, const std::string& field);
// 在既有字段匹配之外接受字面的 /pattern/ 子路径；不解码转义、不扩展子路径中的星号。
bool field_or_child_matches(const std::string& pattern, const std::string& field);
std::vector<FileFieldGroup> folder_field_groups(const FileContract& contract,
                                               const std::vector<std::string>& fields,
                                               const nlohmann::json* current = nullptr);
bool is_readonly_field(const FileContract& contract, const std::string& field);
bool is_required_field(const FileContract& contract, const std::string& field);
// 只检查当前契约必填项，不代替 service/placement/grant 的专用校验；false 时检查 error。
bool validate_required_fields(const FileContract& contract, const nlohmann::json& row,
                              std::string& error);
// 只对契约允许移除的字段返回 true；主键/系统/必填等不能靠通用“删字段”绕过。
bool folder_field_removable(const FileContract& contract, const std::string& field);
// 检查自定义字段名与已有声明的冲突，不给新字段自动赋予业务功能。
bool folder_custom_field_key_valid(const FileContract& contract, const std::string& field);
std::string field_label(const FileContract& contract, const std::string& field);
// 字段自举：从 JSONL 行推导表格/详情/编辑器字段。
// 列表字段按契约和实际行推导，可能省略全空列；不改变原对象内容。
std::vector<std::string> derive_table_fields(const FolderFile& file);
std::vector<std::string> derive_detail_fields(const FolderFile& file,
                                              const FolderRow* current = nullptr);
// 给表单的字段集合，保留只读/隐藏/主键策略；专用 writer 仍在提交时再次验证。
std::vector<std::string> derive_edit_fields(const FolderFile& file,
                                            const FolderRow* current);
// 取值转成文本，不按契约脱敏；调用者只有用于明确安全展示时才选择 field_display。
std::string field_raw(const nlohmann::json& obj, const std::string& field);
// 仅读取顶层原始字符串；缺失、非对象或其他JSON类型返回空串。
// 与field_raw不同，不转换数字／对象，也不解析JSON Pointer；调用方仍负责敏感值处理。
std::string json_string(const nlohmann::json& obj, const std::string& key);
// 仅对象中明确的布尔true成立；缺失、null或其它类型均false，不代替领域能力判定。
bool json_true(const nlohmann::json& obj, const std::string& key);
// 只保留非空字符串，沿用原顺序和重复值；结构是否合法由业务校验判定。
std::vector<std::string> field_strings(const nlohmann::json& obj, const std::string& field);
// 编辑表单的值按当前行的 JSON 类型写回：object/array 解析 JSON，
// number/boolean 保持原类型；字段不存在或原值为 string/null 时写 string。
// 失败时 error 只含字段名和期望类型，不含值。
bool parse_edited_value(const nlohmann::json& current, const std::string& field,
                        const std::string& text, nlohmann::json& out,
                        std::string& error);
// mask_secret=true 时按契约掩码；返回字符串是呈现副本，不应回写替代原值。
std::string field_display(const FileContract& contract, const nlohmann::json& obj,
                          const std::string& field, bool mask_secret);
// Display-only local time for an epoch/RFC3339 value. Storage stays UTC.
std::string format_timestamp_local(const nlohmann::json& value);
std::string format_timestamp_local(const std::string& value);
std::string format_timestamp_local(int64_t epoch);

// 普通 folder 写入的跨进程锁；同一时间只允许一个 writer 修改目标文件。
// 锁对象析构释放句柄，不可复制；一份 session 只用于首次 Acquire 的目标，不能改指向另一文件。
class FolderWriteSession {
public:
    FolderWriteSession() = default;
    ~FolderWriteSession();
    FolderWriteSession(const FolderWriteSession&) = delete;
    FolderWriteSession& operator=(const FolderWriteSession&) = delete;
// 非等待地尝试取得目标 .lock；false 时调用者保留草稿并报忙，不循环重试或偷偷换目标。
    bool Acquire(const std::filesystem::path& target_file,
                 std::string& error);

private:
    void* handle_ = nullptr;
};

// 追加修订。update/delete/restore 都以 current 为基础复制，写 rev+1。
// 三参数版本自动加锁；传入 session 的版本由调用方持有锁。
bool append_create(const std::filesystem::path& folder,
                   const FileContract& contract, const nlohmann::json& row,
                   std::string& error);
bool append_create(const std::filesystem::path& folder,
                   const FileContract& contract, const nlohmann::json& row,
                   FolderWriteSession& session, std::string& error);
bool append_update(const std::filesystem::path& folder,
                   const FileContract& contract, const FolderRow& current,
                   const nlohmann::json& updated, std::string& error);
bool append_update(const std::filesystem::path& folder,
                   const FileContract& contract, const FolderRow& current,
                   const nlohmann::json& updated, FolderWriteSession& session,
                   std::string& error);
// 配置主表保存：持同一文件锁重读历史，再以编辑前 current 修订追加；nullptr 表示新建。
// 单记录集合可指定已占用时的领域错误码；墓碑也占用该文件。空返回值表示保存成功。
std::string save_config_record(const std::filesystem::path& folder, const FileContract& contract,
                               const FolderRow* current, const nlohmann::json& value,
                               const std::string& occupied_create_error = {});
// 工作区初始化：在同一文件锁内只创建缺失文件，已有内容原样保留；多行失败不承诺事务回滚。
bool seed_config_records(const std::filesystem::path& path,const std::vector<nlohmann::json>& rows,std::string& error);
bool append_delete(const std::filesystem::path& folder,
                   const FileContract& contract, const FolderRow& current,
                   std::string& error);
bool append_delete(const std::filesystem::path& folder,
                   const FileContract& contract, const FolderRow& current,
                   FolderWriteSession& session, std::string& error);
// 恢复按指定历史内容追加一个更大的新修订；与 update/delete 的当前修订比较规则不同。
bool append_restore(const std::filesystem::path& folder,
                    const FileContract& contract, const FolderRow& current,
                    std::string& error);
bool append_restore(const std::filesystem::path& folder,
                    const FileContract& contract, const FolderRow& current,
                    FolderWriteSession& session, std::string& error);
// 历史窗口恢复选中内容；严格集合按锁内最新状态选择 update/restore，不倒退修订。
bool append_history_restore(const std::filesystem::path& folder,
                            const FileContract& contract, const FolderRow& historical,
                            int expected_revision, std::string& error);

}  // namespace cred
