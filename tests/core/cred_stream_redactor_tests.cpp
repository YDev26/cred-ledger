// 字节流脱敏的独立参考测试，用完整输入枚举覆盖区间，与增量实现不同算法。
// 遍历分块边界、随机可复现输入和 sink 失败，检查不会因秘密跨块而泄漏前后半段。
#include "pipeline/L1-Core/L1-StreamRedactor.h"
#include <algorithm>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>
namespace {
int failures=0;
#define CHECK(x) do{if(!(x)){++failures;std::cerr<<"FAIL "<<__LINE__<<": "<<#x<<'\n';}}while(0)
// 独立离线参考：枚举完整原文命中区间，逐位置渲染，与增量实现无共享算法。
std::string Reference(const std::string& input,const std::vector<std::string>& patterns){
    std::vector<bool> covered(input.size());
    for(const auto& p:patterns)if(!p.empty())for(size_t i=0;i+p.size()<=input.size();++i)
        if(input.compare(i,p.size(),p)==0)for(size_t j=i;j<i+p.size();++j)covered[j]=true;
    std::string result;bool previous=false;
    for(size_t i=0;i<input.size();++i){if(covered[i]){if(!previous)result+="***";}else result+=input[i];previous=covered[i];}
    return result;
}
// 同一原文以不同块长输入，最终结果与完整枚举参考比对，并检查关闭后拒绝再次发送。
void Case(const std::string& input,const std::vector<std::string>& patterns,size_t chunk){
    cred::StreamRedactor redactor(patterns);std::string output;size_t max_batch=0;
    const auto sink=[&](std::string_view s){CHECK(!s.empty());max_batch=std::max(max_batch,s.size());output.append(s);return true;};
    for(size_t i=0;i<input.size();i+=chunk)CHECK(redactor.Push(std::string_view(input).substr(i,chunk),sink));
    CHECK(redactor.Finish(sink));CHECK(output==Reference(input,patterns));CHECK(max_batch<=16384);
    const auto before=output;CHECK(!redactor.Finish(sink));CHECK(!redactor.Push("later",sink));CHECK(output==before);redactor.Abort();redactor.Abort();
}
}
int main(){
    for(const auto& item:std::vector<std::pair<std::string,std::vector<std::string>>>{
        {"abab",{"aba","bab"}},{"ababa",{"aba"}},{"abcabc",{"abc"}},{"xabcabcy",{"abc","bc","abc",""}},
        {"aaa",{"a"}},{"***",{"*"}},{"nomatch",{}},{"",{"secret"}},{"secre",{"secret"}},{"secret",{"secret"}},
        {std::string("a\0b\0cx",7),{std::string("\0b",2),std::string("\0c",2)}},{u8"前秘密后秘密",{u8"秘密"}}}){
        for(size_t c=1;c<=item.first.size()+2;++c)Case(item.first,item.second,c);
        for(size_t split=0;split<=item.first.size();++split){
            cred::StreamRedactor r(item.second);std::string out;auto sink=[&](std::string_view s){out+=s;return true;};
            CHECK(r.Push(std::string_view(item.first).substr(0,split),sink));CHECK(r.Push(std::string_view(item.first).substr(split),sink));CHECK(r.Finish(sink));CHECK(out==Reference(item.first,item.second));
        }
    }
// 固定随机种子让失败可重现；不是靠多次重跑随机通过。
    std::mt19937 rng(9137);
    for(int trial=0;trial<600;++trial){
        std::string input;for(int i=0;i<100;++i)input+=static_cast<char>('a'+rng()%3);
        std::vector<std::string> patterns;for(int j=0;j<3;++j){std::string p;for(unsigned i=0,n=rng()%9;i<n;++i)p+=static_cast<char>('a'+rng()%3);patterns.push_back(p);}
        Case(input,patterns,1+rng()%35);
    }
    Case(std::string(250000,'a')+"b",{std::string(8192,'a')+"b"},300000);
    Case(std::string(200000,'x'),{"secret"},300000);
    Case(std::string(65536,'q'),{std::string(65536,'q')},70000);
// 分别模拟下游返回 false 与抛异常；只允许一次失败回调，后续 Push/Finish 不能继续发送。
    for(bool throwing:{false,true}){
        cred::StreamRedactor r({"secret"});int calls=0;
        auto fail=[&](std::string_view)->bool{++calls;if(throwing)throw std::runtime_error("sink");return false;};
        CHECK(!r.Push("ordinary long body",fail));CHECK(calls==1);CHECK(!r.Push("more",fail));CHECK(!r.Finish(fail));CHECK(calls==1);
        cred::StreamRedactor tail({"secret"});CHECK(tail.Push("sec",fail));CHECK(!tail.Finish(fail));CHECK(calls==2);CHECK(!tail.Finish(fail));CHECK(calls==2);
    }
    {cred::StreamRedactor r({"secret"});std::string out;auto sink=[&](std::string_view s){out+=s;return true;};CHECK(r.Push("sec",sink));r.Abort();CHECK(!r.Finish(sink));CHECK(out.empty());}
    if(failures)return 1;std::cout<<"cred_stream_redactor_tests: all passed\n";return 0;
}
