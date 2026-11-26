// 真实本机命名管道的 Broker CLI 适配回归：每场景一个 PID/序号唯一管道和虚构请求文件。
// 覆盖普通/frames 输出、对端直接退出导致的缺终态、错误/非法帧和非流式退出码。
// 没有真实认证材料或网络请求；对端只发送固定测试帧，输出暂存在内存流。
// 服务器线程 join 后才读取其异常；成功路径清理临时目录，异常路径保留目录便于排查。
#include "pipeline/L3_3-Proxy/L4_3_2-BrokerCli.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <thread>
#include <windows.h>

namespace {
void require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}

// 范围内临时替换标准流缓冲，析构恢复；只在客户端调用线程使用，不并发修改缓冲指针。
struct OutputCapture {
    std::ostringstream out, error;
    std::streambuf* old_out = std::cout.rdbuf(out.rdbuf());
    std::streambuf* old_error = std::cerr.rdbuf(error.rdbuf());
    ~OutputCapture() {
        std::cout.rdbuf(old_out);
        std::cerr.rdbuf(old_error);
    }
};

struct Result { int code; std::string out, error; };

// 只在独占临时目录和 PID 命名管道中交互；对端实际关闭连接以覆盖 EOF。
// 函数拥有服务器句柄/线程，所有消息发送后直接 CloseHandle 模拟真实进程断开。
// 不使用 DisconnectNamedPipe，后者产生另一种已被旧实现拒绝的错误码，不能证明 EOF 回归。
Result call(const std::filesystem::path& request,
            const std::vector<std::string>& messages, bool stream = true,
            bool frames = false) {
    static unsigned sequence = 0;
    const auto name = "cred-broker-cli-test-" + std::to_string(GetCurrentProcessId()) +
        "-" + std::to_string(++sequence);
    const auto pipe_name = L"\\\\.\\pipe\\" + std::wstring(name.begin(), name.end());
    HANDLE pipe = CreateNamedPipeW(pipe_name.c_str(), PIPE_ACCESS_DUPLEX,
        PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_WAIT, 1,
        1024 * 1024, 1024 * 1024, 0, nullptr);
    require(pipe != INVALID_HANDLE_VALUE, "create synthetic pipe");
    std::exception_ptr server_error;
    std::thread server([&] {
        try {
            const BOOL connected = ConnectNamedPipe(pipe, nullptr);
            require(connected || GetLastError() == ERROR_PIPE_CONNECTED, "connect synthetic pipe");
            char buffer[4096]; DWORD read = 0;
            require(ReadFile(pipe, buffer, sizeof(buffer), &read, nullptr) && read > 0,
                "read synthetic request");
            for (const auto& message : messages) {
                DWORD written = 0;
                require(WriteFile(pipe, message.data(), static_cast<DWORD>(message.size()),
                    &written, nullptr) && written == message.size(), "write synthetic frame");
                FlushFileBuffers(pipe);
            }
        } catch (...) { server_error = std::current_exception(); }
        // 模拟对端进程退出时直接关闭句柄，而非主动 DisconnectNamedPipe 的 ERROR_PIPE_NOT_CONNECTED。
        CloseHandle(pipe);
    });
    cred::CliOptions options;
    options.values = {{"request", request.u8string()}, {"pipe", name}, {"timeout-ms", "1000"}};
    if (stream) options.flags.insert("stream");
    if (frames) options.flags.insert("frames");
    Result result;
    {
        OutputCapture captured;
        result.code = cred::broker_cli_call(options);
        result.out = captured.out.str();
        result.error = captured.error.str();
    }
// 先等待服务线程结束再读 server_error，避免测试自身引入数据竞争。
    server.join();
    if (server_error) std::rethrow_exception(server_error);
    return result;
}
}

int main() {
    const auto root = std::filesystem::temp_directory_path() /
        ("cred-broker-cli-" + std::to_string(GetCurrentProcessId()) + "-" + std::to_string(GetTickCount64()));
    try {
        require(std::filesystem::create_directory(root), "create exclusive fixture directory");
        const auto request = root / "request.json";
        { std::ofstream file(request); file << "{}\n"; }
        const std::string start = R"({"type":"start","status":200})";
        const std::string chunk = R"({"type":"chunk","data":"aGVsbG8="})";
        const std::string end = R"({"type":"end","bytes":5,"truncated":false})";

        auto result = call(request, {start, chunk, end});
        require(result.code == 0 && result.out == "hello", "complete stream body");
        require(result.error.find("stream start status=200") != std::string::npos &&
            result.error.find("stream end bytes=5 truncated=false") != std::string::npos,
            "complete stream diagnostics");

        result = call(request, {start, chunk, end}, true, true);
        const auto line = [](const std::string& value) { return nlohmann::json::parse(value).dump() + "\n"; };
        require(result.code == 0 && result.out == line(start) + line(chunk) + line(end) &&
            result.error.empty(), "frame output preserved");

// 关键回归：已经收到 hello 仍不算完成，缺 end/error 必须退出2且保留明确诊断。
        result = call(request, {start, chunk});
        require(result.code == 2 && result.out == "hello" &&
            result.error.find("broker 流缺少终态帧") != std::string::npos,
            ("EOF after chunk: code=" + std::to_string(result.code) + " out=" + result.out + " error=" + result.error).c_str());
        result = call(request, {}, true, true);
        require(result.code == 2 && result.out.empty() &&
            result.error.find("broker 流缺少终态帧") != std::string::npos, "EOF before first frame is failure");

// error 是协议终态，应保留服务指定退出码而非改写成缺终态错误。
        result = call(request, {R"({"type":"error","exit_code":13,"code":"synthetic_denial"})"});
        require(result.code == 13 && result.out.empty() &&
            result.error.find("synthetic_denial") != std::string::npos &&
            result.error.find("缺少终态") == std::string::npos, "terminal error preserves exit code");
        result = call(request, {"not-json"});
        require(result.code == 2 && result.error.find("broker 流帧不是 JSON 对象") != std::string::npos,
            "bad JSON preserves diagnostic");
        result = call(request, {R"({"type":"chunk","data":"?"})"});
        require(result.code == 2 && result.error.find("流帧 base64 非法") != std::string::npos,
            "bad base64 preserves diagnostic");
        result = call(request, {R"({"type":"unknown"})"});
        require(result.code == 2 && result.error.find("未知流帧") != std::string::npos,
            "unknown frame preserves diagnostic");

// 非流式分支仍使用原响应 JSON 的 exit_code；没有该字段沿用默认拒绝11。
        result = call(request, {R"({"exit_code":13,"code":"synthetic_denial"})"}, false);
        require(result.code == 13 && result.error.empty() &&
            nlohmann::json::parse(result.out).value("code", "") == "synthetic_denial",
            "nonstream response exit preserved");
        result = call(request, {R"({"ok":true})"}, false);
        require(result.code == 11 && result.error.empty(), "nonstream default exit preserved");

// 流式入口也必须识别服务在 start 前返回的普通响应，不把真实拒绝改成传输错误。
        for (bool frames : {false, true}) {
            for (const auto& response : {
                std::string(R"({"allow":false,"exit_code":13,"code":"auth_required"})"),
                std::string(R"({"allow":false,"exit_code":12,"code":"grant_revoked"})"),
                std::string(R"({"allow":true,"exit_code":0,"code":"allow","output":{"ok":true}})")}) {
                result = call(request, {response}, true, frames);
                const auto parsed = nlohmann::json::parse(response);
                require(result.code == parsed["exit_code"].get<int>() &&
                    nlohmann::json::parse(result.out) == parsed && result.error.empty(),
                    "ordinary response through stream entry preserves payload and exit");
            }
        }
        result = call(request, {start, R"({"allow":true,"exit_code":0})"});
        require(result.code == 2, "ordinary response cannot replace terminal frame after start");
        result = call(request, {chunk, R"({"allow":true,"exit_code":0})"});
        require(result.code == 2, "ordinary response cannot complete partial stream data");
        result = call(request, {start, chunk, end}, false, true);
        require(result.code == 0 && result.out == line(start) + line(chunk) + line(end),
            "frames alone selects frame reader");

        std::filesystem::remove_all(root);
        std::cout << "cred_broker_cli_tests: ordinary/stream response scenarios passed\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "cred_broker_cli_tests: " << error.what() << "\n";
        return 1;
    }
}
