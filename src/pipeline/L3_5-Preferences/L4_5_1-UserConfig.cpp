// 用户偏好读取/保存：从打包默认值起步，保留原文件字节快照，用两次比较防止常见外部覆盖。
// 此处不是原子 CAS：最终比较与 ReplaceFile/MoveFileEx 之间仍有窗口；不可读或过大文件不会被强制修复。
#include "pipeline/L3_5-Preferences/L4_5_1-UserConfig.h"
#include "pipeline/L2-Common/L2_1-FolderSupport.h"
#include <windows.h>
#include <shlobj.h>
#include <sstream>
#include <fstream>
namespace cred::ui {
namespace {
bool Read(const std::filesystem::path& path,std::string& bytes,bool& exists,std::string& error){
    if(path.empty()||!path.is_absolute()){error="user_config_path_unavailable";return false;}
    auto result=cred::read_file_bytes(path,kWorkspaceMaxBytes);bytes.clear();exists=result.status!=cred::ByteReadStatus::missing;
    if(!exists)return true;
    if(result.status==cred::ByteReadStatus::ok){bytes=std::move(result.bytes);return true;}
    error=result.phase==cred::ByteReadPhase::existence?"user_config_stat_failed":
        result.phase==cred::ByteReadPhase::size?"user_config_size":"user_config_read_failed";
    return false;
}
}
UserConfigSnapshot ParseUserPreferences(const std::string& bytes,const std::string& source){
    UserConfigSnapshot result;result.bytes=bytes;result.exists=true;size_t line=0,count=0;std::set<std::string> keys;
    try{if(bytes.size()>kWorkspaceMaxBytes)throw std::runtime_error("file_too_large");std::istringstream input(bytes);std::string text;
        while(std::getline(input,text)){++line;if(text.size()>kWorkspaceMaxLineBytes)throw std::runtime_error("line_too_large");if(text.find_first_not_of(" \r\t")==std::string::npos)continue;if(++count>kWorkspaceMaxLines)throw std::runtime_error("too_many_lines");const auto row=ParseWorkspaceJson(text);
            if(!row.is_object()||row.size()!=3||!row.contains("v")||!row["v"].is_number_integer()||row["v"]!=1||!row.contains("key")||!row["key"].is_string()||!row.contains("value"))throw std::runtime_error("invalid_preference");
            const auto key=row["key"].get<std::string>();if(!keys.insert(key).second)throw std::runtime_error("duplicate_key");
            if(key=="workspace.navigation_width"){if(!row["value"].is_number_integer()||row["value"]<180||row["value"]>360)throw std::runtime_error("width_type");const auto width=row["value"].get<int>();if(width<180||width>360)throw std::runtime_error("width_range");result.value.navigation_width=width;}
            else if(key=="permissions.show_concepts"){if(!row["value"].is_boolean())throw std::runtime_error("concepts_type");result.value.show_concepts=row["value"].get<bool>();}
            else throw std::runtime_error("unknown_preference");
        }if(keys.size()!=2)throw std::runtime_error("incomplete_preferences");result.ok=true;
    }catch(const std::exception& error){result.error=source+":"+std::to_string(line)+": "+(dynamic_cast<const nlohmann::json::exception*>(&error)?"invalid_json_or_type":error.what());}return result;
}
// 损坏文件可回退会话默认值供界面显示，但 ok 仍为 false，原 bytes/exists 用于明确修复时的冲突检测。
UserConfigSnapshot LoadUserConfig(const std::filesystem::path& path){
    auto result=ParseUserPreferences(WorkspaceResource("user_config"),"packaged_defaults");if(!result.ok)return result;
    std::string bytes,error;bool exists=false;if(!Read(path,bytes,exists,error)){result.ok=false;result.error=error;return result;}
    if(exists){auto stored=ParseUserPreferences(bytes,"user_config");if(!stored.ok)stored.value=result.value;return stored;}result.exists=false;result.bytes.clear();return result;
}
// 先验证完整两项候选，再与已读快照比较；CREATE_NEW 临时文件写入并 Flush 后再次比对，失败只清理自身临时文件。
bool SaveUserConfig(const std::filesystem::path& path,UserConfigSnapshot& expected,const UserPreferences& value,std::string& error,bool repair){
    error.clear();
    if(!expected.ok&&!repair){error="user_config_requires_repair";return false;}
    const std::string bytes=nlohmann::json{{"v",1},{"key","workspace.navigation_width"},{"value",value.navigation_width}}.dump()+"\n"+
        nlohmann::json{{"v",1},{"key","permissions.show_concepts"},{"value",value.show_concepts}}.dump()+"\n";
    if(!ParseUserPreferences(bytes,"draft").ok){error="user_config_invalid_draft";return false;}
    std::string current;bool exists=false;if(!Read(path,current,exists,error))return false;
    if(exists!=expected.exists||current!=expected.bytes){error="user_config_conflict";return false;}
    std::error_code ec;std::filesystem::create_directories(path.parent_path(),ec);if(ec){error="user_config_directory_failed";return false;}
    const auto temporary=path.wstring()+L".tmp-"+std::to_wstring(GetCurrentProcessId())+L"-"+std::to_wstring(GetTickCount64());
    HANDLE file=CreateFileW(temporary.c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);if(file==INVALID_HANDLE_VALUE){error="user_config_temp_failed";return false;}
    DWORD written=0;const bool wrote=WriteFile(file,bytes.data(),static_cast<DWORD>(bytes.size()),&written,nullptr)&&written==bytes.size()&&FlushFileBuffers(file);CloseHandle(file);
    current.clear();bool before_replace=false;const bool unchanged=Read(path,current,before_replace,error)&&before_replace==expected.exists&&current==expected.bytes;
    const bool replaced=wrote&&unchanged&&(exists?ReplaceFileW(path.c_str(),temporary.c_str(),nullptr,REPLACEFILE_IGNORE_MERGE_ERRORS,nullptr,nullptr):MoveFileExW(temporary.c_str(),path.c_str(),MOVEFILE_WRITE_THROUGH));
    if(!replaced){DeleteFileW(temporary.c_str());if(error.empty())error=!unchanged?"user_config_conflict":"user_config_replace_failed";return false;}
    expected=ParseUserPreferences(bytes,"user_config");return true;
}
std::filesystem::path DefaultUserConfigPath(){PWSTR local=nullptr;if(FAILED(SHGetKnownFolderPath(FOLDERID_LocalAppData,KF_FLAG_DONT_VERIFY,nullptr,&local)))return {};std::filesystem::path result=std::filesystem::path(local)/L"CredLedger"/L"user_config.jsonl";CoTaskMemFree(local);return result;}
}
