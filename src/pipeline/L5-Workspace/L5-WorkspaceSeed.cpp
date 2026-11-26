// 生成个人工作区/独立虚构体验副本，以及从已验证凭证夹派生权限、代理和 Git 工作资料。
// 仅新建缺失文件，不覆盖已有人工资料；派生配置引用来源，不签发新授权、不启动代理也不应用 Git。
#include "pipeline/L5-Workspace/L5-WorkspaceSeed.h"
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include "pipeline/L2-Common/L2_1-FolderSupport.h"
#include "pipeline/L3_2-Permissions/L4_2_1-Grants.h"
#include "pipeline/L3_3-Proxy/L4_3_1-GatewayConfig.h"
#include "pipeline/L3_4-Git/L4_4_2-GitConfig.h"
#include "pipeline/L2-Common/L2_3-WorkspaceContract.h"
#include <fstream>
#include <stdexcept>
#include <sstream>
#include <set>
#include "pipeline/L2-Common/L2_2-Platform.h"

namespace cred::ui {
namespace {
using Json=nlohmann::json;
// 锁住目标后再判断存在性；require_new 用于拒绝覆盖，普通补齐模式保留已存在文件。
void CreateFile(const std::filesystem::path& path,const std::string& bytes,bool require_new=false){
    std::string error;
    if(!cred::seed_text_file(path,bytes,error,require_new))throw std::runtime_error(error);
}

}
bool CanCreateCredentialFolder(const std::filesystem::path& destination){
    try{
        if(!destination.is_absolute()||destination==destination.root_path())return false;
        if(!std::filesystem::exists(destination))return true;
        if(!std::filesystem::is_directory(destination))return false;
        // 同一工作区可已由程序生成演示或功能子目录；顶层凭证文件仍要求全新创建。
        for(const auto& item:std::filesystem::directory_iterator(destination)){
            const auto name=item.path().filename().u8string();
            if(!item.is_directory()||(name!="demo"&&name!="permissions_management"&&name!="credential_proxy"&&name!="git_assistant"))return false;
        }
        return true;
    }catch(...){return false;}
}
std::filesystem::path WorkspaceCredentials(const std::filesystem::path& workspace){
    std::error_code ec;
    if(std::filesystem::is_regular_file(workspace/"creds"/"folder-contract.jsonl",ec))return workspace/"creds";
    return workspace;
}
bool CanCreateWorkspace(const std::filesystem::path& workspace){
    try{
        if(!workspace.is_absolute()||workspace==workspace.root_path()||IsWorkspaceTemplate(workspace))return false;
        if(std::filesystem::exists(workspace)){
            if(!std::filesystem::is_directory(workspace))return false;
            for(const auto& item:std::filesystem::directory_iterator(workspace)){
                const auto name=item.path().filename().u8string();
                if(!item.is_directory()||(name!="creds"&&name!="RunWorkspaces"&&name!="demo"))return false;
            }
        }
        return CanCreateCredentialFolder(workspace/"creds");
    }catch(...){return false;}
}
// 先验证模板中文件名只含单个文件名，再创建空集合与契约；中途失败可能留下新建文件，不在异常分支删除用户目录。
bool CreateCredentialFolder(const std::filesystem::path& destination,const std::filesystem::path& executable_directory,std::string& code){
    code="folder_creation_failed";
    try{
        if(!destination.is_absolute()||destination==destination.root_path()){code="folder_path_invalid";return false;}
        if(!CanCreateCredentialFolder(destination)){code="folder_not_empty";return false;}
        const auto template_file=executable_directory/"templates"/"credential-folder.jsonl";
        std::ifstream input(template_file,std::ios::binary);if(!input){code="folder_template_missing";return false;}
        const std::string bytes((std::istreambuf_iterator<char>(input)),{});std::istringstream source(bytes);std::string line;
        std::set<std::string> files;
        while(std::getline(source,line))if(!line.empty()){
            const auto contract=ParseWorkspaceJson(line);const auto name=contract.at("file").get<std::string>();
            if(name.find('*')!=std::string::npos)continue;
            if(name.empty()||name=="."||name==".."||std::filesystem::u8path(name).filename().u8string()!=name){code="folder_template_invalid";return false;}
            files.insert(name);
        }
        if(files.empty()){code="folder_template_invalid";return false;}
        std::filesystem::create_directories(destination);
        // 空白集合只复制契约，不复制示例账号、秘密、设备或授权。
        for(const auto& file:files)CreateFile(destination/std::filesystem::u8path(file),"",true);
        CreateFile(destination/"folder-contract.jsonl",bytes,true);
        if(!cred::load_folder(destination).ok){code="folder_template_invalid";return false;}
        code.clear();return true;
    }catch(...){return false;}
}
bool CreateDemoFolder(const std::filesystem::path& destination,const std::filesystem::path& executable_directory,std::string& code){
    code="demo_creation_failed";
    try{
        if(!destination.is_absolute()||destination==destination.root_path()){code="folder_path_invalid";return false;}
        if(std::filesystem::exists(destination)&&!std::filesystem::is_empty(destination)){
            if(!cred::load_folder(destination).ok){code="demo_folder_invalid";return false;}
            code.clear();return true;
        }
        std::filesystem::path source=executable_directory/"templates"/"demo";
        if(!std::filesystem::is_regular_file(source/"folder-contract.jsonl"))source.clear();
        for(auto directory=executable_directory;source.empty()&&!directory.empty();){
            const auto candidate=directory/"examples"/"creds-demo";
            if(std::filesystem::is_regular_file(candidate/"folder-contract.jsonl")){source=candidate;break;}
            const auto parent=directory.parent_path();if(parent==directory)break;directory=parent;
        }
        if(source.empty()){code="demo_not_packaged";return false;}
        const auto demo=cred::load_folder(source);if(!demo.ok){code="demo_source_invalid";return false;}
        std::filesystem::create_directories(destination);
        // 只复制已校验的集合与契约，不复制keys、运行记录或额外本机文件。
        for(const auto& file:demo.files){
            std::ifstream input(source/std::filesystem::u8path(file.contract.file),std::ios::binary);
            if(!input)return false;
            CreateFile(destination/std::filesystem::u8path(file.contract.file),{std::istreambuf_iterator<char>(input),{}},true);
        }
        std::ifstream contract(source/"folder-contract.jsonl",std::ios::binary);if(!contract)return false;
        CreateFile(destination/"folder-contract.jsonl",{std::istreambuf_iterator<char>(contract),{}},true);
        if(!cred::load_folder(destination).ok)return false;
        code.clear();return true;
    }catch(...){return false;}
}
bool InitializeWorkspaceFiles(const std::filesystem::path& destination,const std::filesystem::path& executable_directory,std::string& code){
    code="workspace_generation_failed";
    try{
        const auto template_root=executable_directory/"templates";
        const auto relative=std::filesystem::relative(destination,template_root);
        if(!relative.empty()&&!relative.is_absolute()&&*relative.begin()!=L".."){code="workspace_path_is_template";return false;}
        for(const auto* feature:{"permissions_management","credential_proxy","git_assistant"}){
            const auto directory=destination/feature;std::filesystem::create_directories(directory);
            for(const auto* filename:{"folder-contract.jsonl","definition.jsonl"}){
                if(std::string(filename)=="definition.jsonl"&&std::string(feature)!="permissions_management")continue;
                const auto packaged=executable_directory/"templates"/"workspaces"/feature/filename;
                if(!std::filesystem::exists(directory/filename)){
                    if(!std::filesystem::is_regular_file(packaged)){code="workspace_template_missing";return false;}
                    std::filesystem::copy_file(packaged,directory/filename);
                }
            }
            const auto seed=std::string(feature)=="credential_proxy"?"proxy.jsonl":std::string(feature)=="git_assistant"?"helpers.jsonl":"";
            if(*seed)CreateFile(directory/seed,"");
        }
        code.clear();return true;
    }catch(...){return false;}
}
// 从来源快照生成运行配置而非复制秘密；生成过程不是跨文件事务，错误码说明失败，已有生成物保留供检查。
bool PrepareWorkspaceFiles(const std::filesystem::path& source,const std::filesystem::path& destination,
                           const std::filesystem::path& executable_directory,std::string& code){
    code="workspace_generation_failed";
    try{
        const auto load=cred::load_folder(source);if(!load.ok){code="source_folder_invalid";return false;}
        if(!InitializeWorkspaceFiles(destination,executable_directory,code))return false;
        const auto permissions=destination/"permissions_management",proxy=destination/"credential_proxy",git=destination/"git_assistant";
        if(!cred::seed_grant_partitions(load,source,permissions,code))return false;
        std::vector<Json> templates;std::istringstream input(WorkspaceResource("git_templates"));std::string line;
        while(std::getline(input,line))if(!line.empty())templates.push_back(ParseWorkspaceJson(line));
        if(!cred::seed_git_configs(load,source,git,templates)||!cred::seed_gateway_configs(load,source,proxy,permissions))return false;
        code.clear();return true;
    }catch(...){return false;}
}
}
