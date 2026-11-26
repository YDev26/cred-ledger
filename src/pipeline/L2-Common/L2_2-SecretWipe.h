// 仅暴露借用字符串的清理责任，不向业务用例引入进程、路径或剪贴板接口。
#pragma once
#include <string>
namespace cred {
// 析构擦除当前size内字节；调用方保证字符串对象存活，不保证历史分配或其它副本。
class ScopedSecretWipe final {
    std::string& value_;
public:
    explicit ScopedSecretWipe(std::string& value) noexcept : value_(value) {}
    ~ScopedSecretWipe() noexcept;
    ScopedSecretWipe(const ScopedSecretWipe&)=delete;
    ScopedSecretWipe& operator=(const ScopedSecretWipe&)=delete;
    ScopedSecretWipe(ScopedSecretWipe&&)=delete;
    ScopedSecretWipe& operator=(ScopedSecretWipe&&)=delete;
};
}
