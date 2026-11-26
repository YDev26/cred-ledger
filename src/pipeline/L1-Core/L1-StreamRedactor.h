// 单个同步响应的有状态字节流脱敏器；同一响应的块必须复用同一实例。
// 模式由上层依据秘密及编码变体提供，类本身不发现未知秘密、不解释 HTTP 编码。
// Push 输出已安全确定的前缀，Finish 输出剩余尾部，Abort 放弃未输出内容。
#pragma once
#include <cstddef>
#include <deque>
#include <functional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace cred {
// 单次同步响应的字节流替换器；sink 的视图仅在调用期间有效。
class StreamRedactor {
public:
// 视图只在回调期间有效；返回 false 表示下游不再接收，不能自动重试已发送内容。
    using Sink = std::function<bool(std::string_view)>;
    explicit StreamRedactor(std::vector<std::string> patterns);
    StreamRedactor(const StreamRedactor&) = delete;
    StreamRedactor& operator=(const StreamRedactor&) = delete;
// 连续调用保留跨块匹配状态；单次块大小不能被当作秘密匹配边界。
    bool Push(std::string_view bytes, const Sink& sink);
    bool Finish(const Sink& sink);
// 结束当前实例并清掉逻辑缓冲；标准容器清空不保证所有已分配字节被安全擦除。
    void Abort() noexcept;
private:
    struct Pattern { std::string bytes; std::vector<size_t> prefix; size_t matched=0; };
    bool Emit(const Sink& sink);
    bool DrainOne(const Sink& sink);
    std::vector<Pattern> patterns_;
    std::deque<char> pending_;
    std::deque<std::pair<size_t,size_t>> covered_;
    std::string output_;
    size_t longest_=1, received_=0, emitted_=0;
    bool previous_covered_=false, closed_=false;
};
}  // namespace cred
