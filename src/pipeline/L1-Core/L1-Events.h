// 变更总线只表达“资料或审计可能过期”，不搬运秘密或记录。
// 写入线程递增代次；UI 在线程自己的消息循环中派发通知。
// 通知可能合并，因此只能触发重读，不能承担授权、写入确认或审计持久化。
#pragma once
#include <algorithm>
#include <array>
#include <atomic>
#include <functional>
#include <memory>
#include <mutex>
#include <vector>

namespace cred {
// Invalidation only: no record, path, secret or audit payload crosses this bus.
enum class ChangeKind { Folder, Audit };
class ChangeBus {
    struct Listener {
        std::function<void(ChangeKind)> callback;
        std::array<unsigned long long, 2> seen{};
    };
public:
// 订阅句柄拥有监听器；调用方释放句柄后，总线只剩弱引用，不延长页面寿命。
    using Subscription = std::shared_ptr<Listener>;
    Subscription Subscribe(std::function<void(ChangeKind)> callback) {
        auto listener = std::make_shared<Listener>();
        listener->callback = std::move(callback);
        for (size_t i=0;i<2;++i) listener->seen[i]=generation_[i].load();
        std::lock_guard<std::mutex> lock(mutex_);
        listeners_.push_back(listener);
        return listener;
    }
    // Safe under a writer lock. Bursts coalesce without dropping invalidation.
// 写锁内只递增原子计数，避免同步回调又请求同一把锁造成重入。
    void Publish(ChangeKind kind) noexcept { ++generation_[static_cast<size_t>(kind)]; }
    // Call on the consuming UI thread, never on a writer's call stack.
// 先复制弱引用清单再回调，避免持有总线 mutex 调用未知 UI 代码。
// 每类变化按代次比较；多次发布可合并为一次失效提示，不是逐条事件队列。
    void Dispatch() {
        std::vector<std::weak_ptr<Listener>> snapshot;
        {
            std::lock_guard<std::mutex> lock(mutex_);
            listeners_.erase(std::remove_if(listeners_.begin(), listeners_.end(),
                [](const auto& item){return item.expired();}), listeners_.end());
            snapshot=listeners_;
        }
        for (const auto& weak : snapshot) if (auto listener=weak.lock()) {
            for(size_t i=0;i<2;++i) {
                const auto current=generation_[i].load();
                if(current==listener->seen[i]) continue;
                listener->seen[i]=current;
                try { listener->callback(static_cast<ChangeKind>(i)); } catch (...) {}
                if(listener.use_count()==1) break;
            }
        }
    }
private:
    std::array<std::atomic<unsigned long long>,2> generation_{};
    std::mutex mutex_;
    std::vector<std::weak_ptr<Listener>> listeners_;
};
inline ChangeBus& Changes() { static ChangeBus bus; return bus; }
} // namespace cred
