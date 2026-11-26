// 测试专用 git.exe 替身，由 CMake 输出到独立目录并由 Broker 测试临时放入 PATH 首位。
// 它只检查虚构环境口令、askpass 设置和 ls-remote 参数，再打印固定 refs，不发网络请求。
// 退出3/4/5分别定位秘密传递、askpass 和操作参数错误；禁止把该程序作为真实 Git 分发。
// 只用于测试的 Git 替身：检查环境/askpass 参数并返回固定 refs，不连接任何远端。

#include <cstdio>
#include <cstdlib>
#include <string>

namespace {
constexpr const char* kExpectedMarker = "FAKE-GIT-MARKER-9137";
}

// 这里不执行 askpass 文件，只确认环境变量存在；测试证据限于 Broker 给子进程传递了所需上下文。
int main(int argc, char** argv) {
    const char* secret = std::getenv("CRED_GIT_PASSWORD");
    if (!secret || std::string(secret) != kExpectedMarker) return 3;

    const char* askpass = std::getenv("GIT_ASKPASS");
    if (!askpass || !*askpass) return 4;

    bool saw_ls_remote = false;
    for (int i = 1; i < argc; ++i) {
        if (std::string(argv[i]) == "ls-remote") saw_ls_remote = true;
    }
    if (!saw_ls_remote) return 5;

    // 大输出专门验证 stdout/stderr 的截断标志不会互相覆盖，不访问任何仓库。
    for (int i = 1; i < argc; ++i) {
        const std::string argument(argv[i]);
        if (argument.find("/oversized-stdout.git") != std::string::npos) {
            const std::string large(64 * 1024 + 1, 'x');
            std::fwrite(large.data(), 1, large.size(), stdout);
            std::fputs("short diagnostic\n", stderr);
            return 0;
        }
        if (argument.find("/oversized-stderr.git") != std::string::npos) {
            const std::string large(16 * 1024 + 1, 'y');
            std::fwrite(large.data(), 1, large.size(), stderr);
        }
    }
    std::puts("0123456789abcdef0123456789abcdef01234567\trefs/heads/main");
    return 0;
}
