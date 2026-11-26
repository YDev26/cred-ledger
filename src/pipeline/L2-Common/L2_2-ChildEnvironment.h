// 私有子进程环境：继承当前变量再覆盖，始终不改父进程；data借用至下一次Set/Erase。
#pragma once
#include <windows.h>
#include <map>
#include <string>
#include <vector>
#include <stdexcept>
namespace cred {
class ChildEnvironment final {
    struct Less {
        bool operator()(const std::wstring& a,const std::wstring& b) const {
            return CompareStringOrdinal(a.data(),static_cast<int>(a.size()),b.data(),static_cast<int>(b.size()),TRUE)==CSTR_LESS_THAN;
        }
    };
    std::map<std::wstring,std::wstring,Less> values_;
    std::vector<wchar_t> block_;
    static void Wipe(std::wstring& value) noexcept {if(!value.empty())SecureZeroMemory(value.data(),value.size()*sizeof(wchar_t));}
    void Rebuild() {
        std::vector<wchar_t> next;
        for(const auto& pair:values_){next.insert(next.end(),pair.first.begin(),pair.first.end());next.push_back(L'=');next.insert(next.end(),pair.second.begin(),pair.second.end());next.push_back(0);}
        next.push_back(0);if(next.size()==1)next.push_back(0);
        if(!block_.empty())SecureZeroMemory(block_.data(),block_.size()*sizeof(wchar_t));
        block_.swap(next);
    }
    static void Validate(const std::wstring& name) {
        if(name.empty()||name.find_first_of(L"=\0",0,2)!=std::wstring::npos)throw std::invalid_argument("environment_invalid");
    }
public:
    ChildEnvironment() {
        wchar_t* raw=GetEnvironmentStringsW();if(!raw)throw std::runtime_error("environment_failed");
        try {
            for(auto p=raw;*p;p+=wcslen(p)+1){std::wstring entry(p);auto equal=entry.find(L'=',entry.front()==L'='?1:0);
                if(equal!=std::wstring::npos)values_[entry.substr(0,equal)]=entry.substr(equal+1);Wipe(entry);}
            FreeEnvironmentStringsW(raw);raw=nullptr;Rebuild();
        }catch(...){if(raw)FreeEnvironmentStringsW(raw);for(auto& pair:values_)Wipe(pair.second);throw;}
    }
    ~ChildEnvironment() noexcept {for(auto& pair:values_)Wipe(pair.second);if(!block_.empty())SecureZeroMemory(block_.data(),block_.size()*sizeof(wchar_t));}
    ChildEnvironment(const ChildEnvironment&)=delete;
    ChildEnvironment& operator=(const ChildEnvironment&)=delete;
    ChildEnvironment(ChildEnvironment&&)=delete;
    ChildEnvironment& operator=(ChildEnvironment&&)=delete;
    void Set(const std::wstring& name,const std::wstring& value) {
        Validate(name);if(value.find(L'\0')!=std::wstring::npos)throw std::invalid_argument("environment_invalid");
        auto& previous=values_[name];Wipe(previous);previous=value;Rebuild();
    }
    void Erase(const std::wstring& name) {Validate(name);const auto found=values_.find(name);if(found!=values_.end()){Wipe(found->second);values_.erase(found);Rebuild();}}
    const wchar_t* data() const noexcept {return block_.data();}
};
}
