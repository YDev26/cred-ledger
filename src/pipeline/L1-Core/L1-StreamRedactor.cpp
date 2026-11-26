// 按字节匹配秘密模式并合并覆盖区间，连续命中只输出一次掩码。
// 保留最长模式所需尾部，防止秘密横跨 transport 回调时泄漏一半。
// 脱敏后流不能回滚；sink 拒绝/抛异常会关闭状态，调用方应终止发送。
#include "pipeline/L1-Core/L1-StreamRedactor.h"
#include <algorithm>
#include <limits>
#include <stdexcept>

namespace cred {
StreamRedactor::StreamRedactor(std::vector<std::string> patterns){
    output_.reserve(16384);
    for(auto& bytes:patterns){
        if(bytes.empty()||std::any_of(patterns_.begin(),patterns_.end(),[&](const auto& p){return p.bytes==bytes;}))continue;
        Pattern p;p.bytes=std::move(bytes);p.prefix.resize(p.bytes.size());
        for(size_t i=1,j=0;i<p.bytes.size();++i){
            while(j&&p.bytes[i]!=p.bytes[j])j=p.prefix[j-1];
            if(p.bytes[i]==p.bytes[j])++j;p.prefix[i]=j;
        }
        longest_=std::max(longest_,p.bytes.size());patterns_.push_back(std::move(p));
    }
}
void StreamRedactor::Abort() noexcept {
    closed_=true;pending_.clear();covered_.clear();output_.clear();patterns_.clear();
}
bool StreamRedactor::Emit(const Sink& sink){
    if(output_.empty())return true;
    try{if(!sink(output_)){Abort();return false;}}catch(...){Abort();return false;}
    output_.clear();return true;
}
// 只释放已不可能被未来字节命中的位置；covered 区间在全流偏移下比较，不随输入块重置。
bool StreamRedactor::DrainOne(const Sink& sink){
    while(!covered_.empty()&&covered_.front().second<=emitted_)covered_.pop_front();
    const bool covered=!covered_.empty()&&covered_.front().first<=emitted_;
    if(output_.size()>16381&&!Emit(sink))return false;
    if(covered){if(!previous_covered_)output_+="***";}
    else output_+=pending_.front();
    previous_covered_=covered;pending_.pop_front();++emitted_;return true;
}
bool StreamRedactor::Push(std::string_view bytes,const Sink& sink){
    if(closed_)return false;
    for(char byte:bytes){
        if(received_==std::numeric_limits<size_t>::max()){Abort();throw std::length_error("stream length");}
        pending_.push_back(byte);++received_;
        for(auto& p:patterns_){
            while(p.matched&&byte!=p.bytes[p.matched])p.matched=p.prefix[p.matched-1];
            if(byte==p.bytes[p.matched])++p.matched;
            if(p.matched==p.bytes.size()){
                // 命中结束位置单调；只合并区间，不按模式长度逐字节涂写。
                size_t begin=received_-p.bytes.size();
                while(!covered_.empty()&&covered_.back().second>=begin){begin=std::min(begin,covered_.back().first);covered_.pop_back();}
                covered_.emplace_back(begin,received_);p.matched=p.prefix[p.matched-1];
            }
        }
        // 当前最长模式已不可能再覆盖更早位置；跨调用保留至多 L-1 字节。
        if(pending_.size()>=longest_&&!DrainOne(sink))return false;
    }
    return Emit(sink);
}
// 只有正常结束才冲刷尾部；发生上游或下游失败应走 Abort，不能把未知尾部当完成响应。
bool StreamRedactor::Finish(const Sink& sink){
    if(closed_)return false;
    while(!pending_.empty())if(!DrainOne(sink))return false;
    if(!Emit(sink))return false;
    Abort();return true;
}
}  // namespace cred
