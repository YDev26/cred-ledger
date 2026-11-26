// 从审计文件尾部读取有限数据，按允许字段投影、排序、过滤并导出。
// “看见元数据”不证明请求已可靠审计；坏行被计数，尾部截断和分页均显式报告。
// 保存导出前钉住来源身份、锁目标、比较旧快照，避免导出反写原始证据。
#include "pipeline/L2-Common/L2_1-AuditView.h"
#include "pipeline/L2-Common/L2_1-FolderSupport.h"
#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include <windows.h>
#include <fstream>
#include <algorithm>
#include <set>
#include <cwctype>
#include <nlohmann/json.hpp>
namespace cred {
namespace {
std::string Clean(const std::string& value){
    if(value.size()>160)return "[redacted]";
    for(unsigned char ch:value)if(ch<32||ch==127||ch=='?'||ch=='='||ch=='&')return "[redacted]";
    return value;
}
std::string Text(const nlohmann::json& j,const char* name){
    return j.contains(name)&&j[name].is_string()?Clean(j[name].get<std::string>()):std::string();
}
long long Number(const nlohmann::json& j,const char* name){
    if(!j.contains(name)||!j[name].is_number_integer())return 0;
    try{return std::max(0LL,j[name].get<long long>());}catch(...){return 0;}
}
bool Timestamp(const std::string& text,int64_t& value){
    if(text.size()<20||text.size()>35)return false;
    size_t zone=text.size()-1;int offset=0;
    if(text.back()!='Z'&&text.back()!='z') {
        if(text.size()<25)return false;
        zone=text.size()-6;
        if((text[zone]!='+'&&text[zone]!='-')||text[zone+3]!=':')return false;
        const auto digits=text.substr(zone+1,2)+text.substr(zone+4,2);
        if(digits.find_first_not_of("0123456789")!=std::string::npos)return false;
        const int hours=std::stoi(digits.substr(0,2)),minutes=std::stoi(digits.substr(2));
        if(hours>23||minutes>59)return false;
        offset=(hours*60+minutes)*60*(text[zone]=='+'?1:-1);
    }
    if(zone<19)return false;
    int64_t seconds=0;if(!parse_utc_rfc3339(text.substr(0,19)+"Z",seconds))return false;
    int millis=0;
    if(zone!=19){
        if(text[19]!='.'||zone<21||zone>29)return false;
        const auto fraction=text.substr(20,zone-20);
        if(fraction.find_first_not_of("0123456789")!=std::string::npos)return false;
        for(size_t i=0;i<3;++i)millis=millis*10+(i<fraction.size()?fraction[i]-'0':0);
    }
    value=(seconds-offset)*1000+millis;return true;
}
bool Match(const RequestAuditRow& row,const RequestAuditFilter& filter){
    if((!filter.result.empty()&&row.result!=filter.result)||(!filter.subject.empty()&&row.subject!=filter.subject)||
       (!filter.resource.empty()&&row.resource!=filter.resource)||(!filter.service.empty()&&row.service!=filter.service)||
       (!filter.model.empty()&&row.model!=filter.model))return false;
    const auto text=row.ts+" "+row.subject+" "+row.resource+" "+row.service+" "+row.action+" "+row.model+" "+row.grant+" "+row.request;
    return filter.text.empty()||text.find(filter.text)!=std::string::npos;
}
struct Candidate{int64_t time;size_t sequence;RequestAuditRow row;};
struct Latest{bool operator()(const Candidate& a,const Candidate& b)const{return a.time!=b.time?a.time>b.time:a.sequence<b.sequence;}};
}
// 每个来源最多扫描末尾 4 MiB，最多保留 20000 个匹配项；这不是全历史精确查询。
// 截断起点若在行中间，丢弃不完整第一行，避免把碎片当成合法事件。
RequestAuditPage read_request_audits(const std::vector<std::filesystem::path>& paths,const RequestAuditFilter& filter,size_t page,size_t page_size){
    RequestAuditPage out;out.code="audit_unreadable";
    if(page_size==0||page_size>200||page>100000){out.code="page_invalid";return out;}
    if(paths.empty()||paths.size()>16){out.code="file_count_invalid";return out;}
    constexpr size_t max_rows=20000;
    std::multiset<Candidate,Latest> selected;size_t sequence=0;
    std::set<std::filesystem::path> seen;
    for(const auto& path:paths){
        std::error_code ec;auto canonical=std::filesystem::weakly_canonical(path,ec);
        if(ec||!std::filesystem::is_regular_file(path,ec))return out;
        auto folded=canonical.wstring();for(auto& ch:folded)ch=static_cast<wchar_t>(towlower(ch));
        if(!seen.insert(std::filesystem::path(folded)).second)continue;
        std::ifstream input(path,std::ios::binary|std::ios::ate);if(!input)return out;
        const auto end=input.tellg();if(end<0)return out;
        const std::streamoff start=std::max(std::streamoff(0),static_cast<std::streamoff>(end)-4*1024*1024);
        out.truncated=out.truncated||start>0;input.seekg(start);
        std::string raw(static_cast<size_t>(static_cast<std::streamoff>(end)-start),'\0');
        if(!raw.empty())input.read(raw.data(),static_cast<std::streamsize>(raw.size()));
        if(input.bad()||(!raw.empty()&&input.gcount()!=static_cast<std::streamsize>(raw.size())))return out;
        size_t cursor=raw.size();
        while(cursor>0){
            while(cursor>0&&(raw[cursor-1]=='\n'||raw[cursor-1]=='\r'))--cursor;
            const size_t finish=cursor;const auto newline=cursor?raw.rfind('\n',cursor-1):std::string::npos;
            const size_t begin=newline==std::string::npos?0:newline+1;cursor=begin?begin-1:0;
            if(begin==0&&start>0)break;if(finish<=begin)continue;
            if(finish-begin>65536){++out.malformed;continue;}
            const auto j=nlohmann::json::parse(raw.begin()+begin,raw.begin()+finish,nullptr,false);
            if(!j.is_object()){++out.malformed;continue;}
            RequestAuditRow row;row.ts=Text(j,"ts");row.subject=Text(j,"subject_id");if(row.subject.empty())row.subject=Text(j,"ai_id");
            row.resource=Text(j,"credential_id");row.service=Text(j,"service_id");row.action=Text(j,"action");row.result=Text(j,"result");
            row.model=Text(j,"model");row.grant=Text(j,"grant_id");row.request=Text(j,"request_id");
            row.status=static_cast<int>(std::min(999LL,Number(j,j.contains("status")?"status":"http_status")));
            row.bytes=Number(j,"bytes");row.duration_ms=Number(j,"duration_ms");if(row.status>=400&&row.result=="ok")row.result="error";
            int64_t time=0;if(row.action.empty()||!Timestamp(row.ts,time)){++out.malformed;continue;}
            row.timestamp_ms=time;
            if(!Match(row,filter))continue;
            selected.insert({time,sequence++,std::move(row)});
            if(selected.size()>max_rows){selected.erase(std::prev(selected.end()));out.truncated=true;}
        }
    }
    size_t index=0;
    for(const auto& candidate:selected){if(index++<page*page_size)continue;if(out.rows.size()==page_size){out.more=true;break;}out.rows.push_back(candidate.row);}
    out.ok=true;out.code="loaded";return out;
}
RequestAuditPage read_request_audit(const std::filesystem::path& path,const std::string& filter,const std::string& result,size_t page,size_t page_size){
    RequestAuditFilter fields;fields.text=filter;fields.result=result;return read_request_audits({path},fields,page,page_size);
}
std::string export_request_audit(const std::vector<RequestAuditRow>& rows){
    std::string result;
    for(const auto& row:rows){
        nlohmann::json j={{"ts",Clean(row.ts)},{"subject_id",Clean(row.subject)},{"credential_id",Clean(row.resource)},
            {"service_id",Clean(row.service)},{"action",Clean(row.action)},{"result",Clean(row.result)},{"model",Clean(row.model)},
            {"grant_id",Clean(row.grant)},{"request_id",Clean(row.request)},{"status",std::clamp(row.status,0,999)},
            {"bytes",std::max(0LL,row.bytes)},{"duration_ms",std::max(0LL,row.duration_ms)}};
        result+=j.dump()+"\n";
    }return result;
}
// 只接受绝对目标路径和有限大小；无法读取的现有目标不能被当成“空文件”覆盖。
AuditExportSnapshot inspect_audit_export_target(const std::filesystem::path& path){
    AuditExportSnapshot out;std::error_code ec;
    if(!path.is_absolute())return out;
    out.exists=std::filesystem::exists(path,ec);if(ec)return out;
    if(!out.exists){out.valid=true;return out;}
    const auto size=std::filesystem::file_size(path,ec);if(ec||size>4*1024*1024)return out;
    std::ifstream input(path,std::ios::binary);if(!input)return out;
    out.content.assign(std::istreambuf_iterator<char>(input),{});out.valid=!input.bad();return out;
}
bool save_request_audit_export(const std::filesystem::path& path,const AuditExportSnapshot& original,
    const std::vector<RequestAuditRow>& rows,const std::vector<std::filesystem::path>& sources,
    std::filesystem::path& backup,std::string& code){
    backup.clear();code="target_invalid";if(!original.valid||!path.is_absolute())return false;
    if(sources.empty()||sources.size()>16){code="sources_required";return false;}
    // Pin each selected source against replacement while allowing its writer to
    // append. File identity catches hardlinks, symlinks and case/path aliases.
    struct SourceHandles {
        std::vector<HANDLE> values;
        ~SourceHandles(){for(auto value:values)CloseHandle(value);}
    } pinned;
    std::vector<BY_HANDLE_FILE_INFORMATION> identities;
    for(const auto& source:sources) {
        if(!source.is_absolute()){code="source_unavailable";return false;}
        HANDLE handle=CreateFileW(source.c_str(),FILE_READ_ATTRIBUTES,FILE_SHARE_READ|FILE_SHARE_WRITE,
            nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
        if(handle==INVALID_HANDLE_VALUE){code="source_unavailable";return false;}
        pinned.values.push_back(handle);BY_HANDLE_FILE_INFORMATION identity{};
        if(!GetFileInformationByHandle(handle,&identity)||(identity.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY)) {
            code="source_unavailable";return false;
        }
        identities.push_back(identity);
    }
    const auto protected_target=[&] {
        HANDLE handle=CreateFileW(path.c_str(),FILE_READ_ATTRIBUTES,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
            nullptr,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,nullptr);
        if(handle==INVALID_HANDLE_VALUE)return false;
        BY_HANDLE_FILE_INFORMATION target{};const bool known=GetFileInformationByHandle(handle,&target)!=FALSE;CloseHandle(handle);
        if(!known)return true; // Cannot establish a distinct target: fail closed.
        return std::any_of(identities.begin(),identities.end(),[&](const auto& source){
            return source.dwVolumeSerialNumber==target.dwVolumeSerialNumber&&source.nFileIndexHigh==target.nFileIndexHigh&&
                source.nFileIndexLow==target.nFileIndexLow;
        });
    };
    if(protected_target()){code="source_protected";return false;}
    FolderWriteSession lock;std::string ignored;if(!lock.Acquire(path,ignored)){code="lock_busy";return false;}
// 获得目标锁后再次核对确认时的字节快照；发现外部修改就拒绝，不静默覆盖。
    const auto current=inspect_audit_export_target(path);
    if(!current.valid||current.exists!=original.exists||current.content!=original.content){code="export_conflict";return false;}
    if(protected_target()){code="source_protected";return false;}
    if(current.exists){
        backup=path.wstring()+L".bak-"+std::to_wstring(GetCurrentProcessId())+L"-"+std::to_wstring(GetTickCount64());
        if(!CopyFileW(path.c_str(),backup.c_str(),TRUE)){backup.clear();code="backup_failed";return false;}
    }
    if(!write_text_atomic(path,export_request_audit(rows),ignored)){code="replace_failed_original_preserved";return false;}
    code="saved";return true;
}
}
