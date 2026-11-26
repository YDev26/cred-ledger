// 包装原 load_folder 并记录耗时/数量等诊断，避免复制另一份加载器。
// 错误沿用稳定 code；日志只记目录末级名和计数，不序列化含秘密的完整快照。
#include "pipeline/L2-Common/L2_1-FolderRepository.h"

#include <utility>
#include "pipeline/L2-Common/L2_2-Log.h"

namespace cred {

CredFolderRepository::CredFolderRepository(std::filesystem::path folder)
    : folder_(std::move(folder)) {}

Result<FolderLoad> CredFolderRepository::Load() const {
    ScopedLogTimer timer("repository.folder_load");
    timer.Field("folder", folder_.filename().u8string());
// 这是本次独立读取；如果需要锁、引用检查或审计策略，应由用例显式编排。
    FolderLoad load = load_folder(folder_);
    if (!load.ok) {
        const std::string code =
            load.code.empty() ? std::string("folder_invalid") : load.code;
        timer.Result(code); return Err<FolderLoad>(code, load.error);
    }
    timer.Field("collections", std::to_string(load.files.size()));
    timer.Result("ok");
    return Ok(std::move(load));
}

}  // namespace cred
