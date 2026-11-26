// 只编译当前后台结果类型的移动性质；不启动线程，不证明全部并发路径安全。
#include "pipeline/L3_1-Credentials/L4_1_3-FolderViewState.h"
#include "pipeline/L2-Common/L2_1-AuditView.h"
#include "pipeline/L1-Core/L1-ProxyState.h"
#include <type_traits>
static_assert(std::is_nothrow_move_constructible_v<cred::Result<cred::FolderLoad>>);
static_assert(std::is_nothrow_move_constructible_v<cred::Result<cred::ui::folder::FolderReadSnapshot>>);
static_assert(std::is_nothrow_move_constructible_v<cred::Result<cred::ProxyObservation>>);
static_assert(std::is_nothrow_move_constructible_v<cred::Result<cred::RequestAuditPage>>);
struct ThrowingMove { ThrowingMove(ThrowingMove&&) noexcept(false); };
static_assert(!std::is_nothrow_move_constructible_v<cred::Result<ThrowingMove>>);
