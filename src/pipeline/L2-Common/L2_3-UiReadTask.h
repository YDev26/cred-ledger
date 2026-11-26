// 为 UI 提供不持有窗口指针的后台只读任务槽；线程通过共享邮箱交付 Result，UI 轮询 Take。
// Cancel 只丢弃结果，不终止阻塞的文件读取；全局最多四个 worker，最终进程退出才等待它们结束。
#pragma once
#include "pipeline/L1-Core/L1-Result.h"
#include <memory>
#include <mutex>
#include <optional>
#include <thread>
#include <condition_variable>
#include <type_traits>
#include <utility>

namespace cred::ui {
// 进程级票据限制并发读取；唯一Lease析构归还名额，线程创建失败也不会漏计。
class ReadWorkers {
    std::mutex mutex_;
    std::condition_variable done_;
    size_t count_=0;
public:
    static ReadWorkers& Instance() {static ReadWorkers workers;return workers;}
    class Lease {
        friend class ReadWorkers;
        ReadWorkers* owner_;
        explicit Lease(ReadWorkers* owner) noexcept : owner_(owner) {}
    public:
        Lease(Lease&& other) noexcept : owner_(std::exchange(other.owner_,nullptr)) {}
        Lease& operator=(Lease&&)=delete;
        Lease(const Lease&)=delete;
        Lease& operator=(const Lease&)=delete;
        ~Lease() noexcept {if(owner_)owner_->End();}
    };
    std::optional<Lease> Acquire() {
        std::lock_guard<std::mutex> lock(mutex_);
        if(count_>=4)return {};
        ++count_;return Lease(this);
    }
private:
    void End() {
        std::lock_guard<std::mutex> lock(mutex_);--count_;done_.notify_all();
    }
public:
    // 仅用于最终进程收尾；阻塞直到所有已登记线程返回，不在普通关页路径调用，以免阻塞 UI。
    void Drain() {
        std::unique_lock<std::mutex> lock(mutex_);done_.wait(lock,[this]{return count_==0;});
    }
    // Final process teardown waits before core/log statics disappear. Closing a
    // page never joins an outstanding filesystem read.
    ~ReadWorkers() {Drain();}
};
// One read worker per slot. Workers own their inputs and mailbox, never an HWND
// or view pointer. Cancellation discards a result without blocking the UI.
template<class T> class ReadTask {
    static_assert(std::is_nothrow_move_constructible_v<cred::Result<T>>, "ReadTask requires a nonthrowing result move");
    // 邮箱由 UI 槽与后台线程共享所有权；mutex 同时保护 cancelled/done/result，不直接保存 HWND 或页面 State。
    struct Mailbox {
        std::mutex mutex;
        bool cancelled=false;
        bool done=false;
        std::optional<cred::Result<T>> result;
    };
    std::shared_ptr<Mailbox> mailbox_;
public:
    ReadTask()=default;
    ReadTask(const ReadTask&)=delete;
    ReadTask& operator=(const ReadTask&)=delete;
    ~ReadTask() { Cancel(); }
    // Busy 表示槽还持有邮箱，完成但尚未 Take 或已取消未回收时仍可为真；不是“线程一定正在运行”。
    bool Busy() const { return mailbox_!=nullptr; }
    // read 按值移动到线程；调用者闭包须只捕获拥有的路径/参数，不能捕获页面 HWND 或即将销毁的 State。
    template<class Read> bool Start(Read read) {
        if(Busy()) return false;
        auto mailbox=std::make_shared<Mailbox>();
        auto lease=ReadWorkers::Instance().Acquire();
        if(!lease) return false;
        try {
            std::thread([mailbox,read=std::move(read),lease=std::move(*lease)]() mutable {
                auto result=[&]() -> cred::Result<T> {
                    try { return read(); }
                    catch(...) { return cred::Err<T>("background_failed","Background read failed"); }
                }();
                {
                    std::lock_guard<std::mutex> lock(mailbox->mutex);
                    if(!mailbox->cancelled) mailbox->result.emplace(std::move(result));
                    mailbox->done=true;
                }
            }).detach();
        } catch(...) {return false; }
        mailbox_=std::move(mailbox); return true;
    }
    // 只有 done 才移出结果并释放本槽邮箱；空 optional 既可能未完成，也可能完成但被取消，调用者不能据此展示成功。
    std::optional<cred::Result<T>> Take() {
        if(!mailbox_) return {};
        auto mailbox=mailbox_;
        std::lock_guard<std::mutex> lock(mailbox->mutex);
        if(!mailbox->done) return {};
        auto result=std::move(mailbox->result); mailbox_.reset(); return result;
    }
    // 取消后保留邮箱，完成前 Busy 仍为真，防止同一个槽重复启动。
    // 已取消任务的 Take 返回空结果并释放槽；调用方不能把它当作成功数据。
    void Cancel() {
        if(!mailbox_) return;
        auto mailbox=mailbox_;
        std::lock_guard<std::mutex> lock(mailbox->mutex);
        mailbox->cancelled=true; mailbox->result.reset();
    }
};
} // namespace cred::ui
