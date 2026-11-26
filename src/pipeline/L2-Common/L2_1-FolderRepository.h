// 只读的一次性目录加载门面，把 FolderLoad 失败统一成 Result<FolderLoad>。
// 它不缓存、不加锁、不校验跨文件引用；调用方不能把 Load 当作一致性事务或授权判定。
#pragma once

#include <filesystem>

#include "pipeline/L2-Common/L2_1-FolderModel.h"
#include "pipeline/L1-Core/L1-Result.h"

namespace cred {

// Read-only, one-shot access to a v3 credential folder.
// It deliberately does not cache, lock, retry, validate references, or write
// audit; callers that need those policies keep their existing code paths.
class CredFolderRepository final {
public:
    explicit CredFolderRepository(std::filesystem::path folder);

// 成功返回拥有内容的快照；失败保留稳定错误码，调用者先检查 Result 再取值。
    Result<FolderLoad> Load() const;

private:
    std::filesystem::path folder_;
};

}  // namespace cred
