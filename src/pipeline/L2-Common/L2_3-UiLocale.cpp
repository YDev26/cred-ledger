// 从打包 ui_text JSONL 建立进程内只读双语文本表；ID 与双语值均要求非空且 ID 唯一。
// CRED_UI_LANG 只决定检测到的语言标志，不隐藏固定文本的另一种语言；业务数据不经过翻译表。
#include "pipeline/L2-Common/L2_3-UiLocale.h"
#include "pipeline/L2-Common/L2_3-WorkspaceContract.h"
#include "pipeline/L2-Common/L2_2-Platform.h"

#include <windows.h>
#include <iterator>
#include <cwchar>
#include <map>
#include <sstream>
#include <stdexcept>

namespace cred::ui::locale {
namespace {
const std::map<std::wstring,std::wstring>& Catalog() {
    static const auto catalog=[] {
        std::map<std::wstring,std::wstring> result;
        std::istringstream input(WorkspaceResource("ui_text"));std::string line;
        while(std::getline(input,line)){
            if(line.find_first_not_of(" \t\r")==std::string::npos)continue;
            const auto row=ParseWorkspaceJson(line);
            const auto id=row.at("id").get<std::string>();
            const auto& label=row.at("label");
            const auto zh=label.at("zh-CN").get<std::string>(),en=label.at("en-US").get<std::string>();
            if(id.empty()||zh.empty()||en.empty())throw std::runtime_error("ui_text_empty_field");
            const auto display=zh==en||zh.find(en)!=std::string::npos?zh:zh+row.value("separator",std::string(" / "))+en;
            if(!result.emplace(cred::utf8_to_wide(id),cred::utf8_to_wide(display)).second)throw std::runtime_error("ui_text_duplicate_id");
        }
        if(result.empty())throw std::runtime_error("ui_text_empty_catalog");
        return result;
    }();
    return catalog;
}
Language Detect() {
    wchar_t value[32]{};
    const DWORD size=GetEnvironmentVariableW(L"CRED_UI_LANG",value,static_cast<DWORD>(std::size(value)));
    if(size==0||size>=std::size(value))return Language::Chinese;
    for(DWORD i=0;i<size;++i)if(value[i]>=L'A'&&value[i]<=L'Z')value[i]=static_cast<wchar_t>(value[i]-L'A'+L'a');
    return (wcscmp(value,L"en")==0||wcscmp(value,L"en-us")==0||wcscmp(value,L"english")==0)
        ?Language::English:Language::Chinese;
}
}
Language Current(){static const Language language=Detect();return language;}
bool English(){return Current()==Language::English;}
std::wstring Text(const wchar_t* id){return Get(id);}
const wchar_t* Get(const wchar_t* id) {
    // 资源只读且只加载一次；返回值借用进程寿命内的稳定目录存储。
    const auto found=Catalog().find(id);
    return found==Catalog().end()?id:found->second.c_str();
}
bool CatalogValid(){return !Catalog().empty();}
}
