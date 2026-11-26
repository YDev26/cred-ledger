// 显式成功值或错误的轻量返回类型，帮助调用方先检查再取值。
// 它不捕获函数内部异常，也不自动清理或脱敏 T；错误内容的安全性由生产者负责。
// 现有 bool+error 接口继续有效，无须为了统一外观强行迁移。
#pragma once

// A small no-exception result type for new core code.
// Existing bool + std::string& APIs are intentionally not migrated wholesale.

#include <cassert>
#include <optional>
#include <string>
#include <utility>

namespace cred {

// code 是稳定分支标识，message 面向显示；把输入原文拼进 message 会破坏“无秘密”约定。
struct Error {
    std::string code;     // stable snake_case code, empty on success
    std::string message;  // safe for UI/log; never contains a secret

    bool empty() const noexcept { return code.empty() && message.empty(); }
};

template <typename T>
// 成功由 value_ 是否存在决定，不由 error.code 是否为空决定；构造错误时不得继续解引用。
class Result {
public:
    Result(T value) : value_(std::move(value)) {}
    Result(Error error) : error_(std::move(error)) {}

    bool ok() const noexcept { return value_.has_value(); }
    explicit operator bool() const noexcept { return ok(); }

// assert 是开发期约束；调用者在发布构建也必须主动检查 ok，不能依赖断言保护。
    T& operator*() & {
        assert(ok());
        return *value_;
    }
    const T& operator*() const& {
        assert(ok());
        return *value_;
    }
    T&& operator*() && {
        assert(ok());
        return std::move(*value_);
    }

    T* operator->() {
        assert(ok());
        return &*value_;
    }
    const T* operator->() const {
        assert(ok());
        return &*value_;
    }

    const T& value() const& {
        assert(ok());
        return *value_;
    }
    T&& value() && {
        assert(ok());
        return std::move(*value_);
    }

    const Error& error() const noexcept { return error_; }

    // value_or is intentionally rvalue-qualified in the move form so a
    // move-only T never needs a copy. The const& form requires copyable T.
    T value_or(T fallback) const& {
        return ok() ? *value_ : std::move(fallback);
    }
    T value_or(T fallback) && {
        return ok() ? std::move(*value_) : std::move(fallback);
    }

private:
    std::optional<T> value_;
    Error error_;
};

template <typename T>
Result<T> Ok(T value) {
    return Result<T>(std::move(value));
}

template <typename T>
Result<T> Err(std::string code, std::string message) {
    return Result<T>(Error{std::move(code), std::move(message)});
}

}  // namespace cred
