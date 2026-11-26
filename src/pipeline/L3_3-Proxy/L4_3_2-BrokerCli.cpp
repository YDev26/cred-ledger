// serve/call/sign 的命名管道及命令行适配；授权仍由 Broker 业务入口处理。
// 一个 serve 循环复用 auth_state；客户端按消息帧读取，成功流必须收到显式 end 终态。
// CLI 诊断与退出码保持原接口；签名 key 只暂存内存，sign 不等同于获得业务授权。
#include "pipeline/L3_3-Proxy/L4_3_2-BrokerCli.h"
#include "pipeline/L3_3-Proxy/L4_3_2-Broker.h"
#include "pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.h"
#include "pipeline/L3_3-Proxy/L4_3_1-ServiceApi.h"
#include "pipeline/L2-Common/L2_1-FolderSupport.h"
#include "pipeline/L2-Common/L2_2-Platform.h"
#include <cctype>
#include <cstdint>
#include <ctime>
#include <filesystem>
#include <iostream>
#include <limits>
#include <windows.h>

namespace cred {
static std::wstring broker_pipe_path(const std::string& name) {
    const std::wstring prefix = L"\\\\.\\pipe\\";
    std::wstring path = cred::utf8_to_wide(name);
    if (path.rfind(prefix, 0) == 0) return path;
    return prefix + path;
}

// 借用 serve 创建的管道句柄，按消息边界同步写帧；不拥有也不关闭该句柄。
class PipeStreamSink : public cred::BrokerStreamSink {
public:
    explicit PipeStreamSink(HANDLE pipe) : pipe_(pipe) {}
    bool Write(const nlohmann::ordered_json& message) override {
        const std::string text = message.dump();
        if (text.size() > 1024 * 1024) return false;
        DWORD written = 0;
        const BOOL ok = WriteFile(pipe_, text.data(),
                                  static_cast<DWORD>(text.size()), &written,
                                  nullptr);
        FlushFileBuffers(pipe_);
        return ok && written == static_cast<DWORD>(text.size());
    }

private:
    HANDLE pipe_;
};

// 先验证本地参数，再创建单实例消息管道；循环同步处理请求，不是并行服务器。
int broker_cli_serve(const CliOptions& options) {
    const std::string grants = options.value("grants");
    const std::string authority_id = options.value("authority-id");
    const std::string epoch_text = options.value("authority-epoch");
    if (grants.empty() || authority_id.empty() || epoch_text.empty()) {
        std::cerr << "需要 --grants、--authority-id 和 --authority-epoch\n";
        return 2;
    }
    int authority_epoch = 0;
    if (!parse_integer_option(options, "authority-epoch", authority_epoch, 0,
        std::numeric_limits<int>::max(), "authority-epoch 必须是非负整数")) return 2;

    int max_requests = 0;
    if (!parse_integer_option(options, "max-requests", max_requests, 0,
        std::numeric_limits<int>::max(), "max-requests 必须是非负整数")) return 2;
    int run_ttl_seconds = 3600;
    if (!parse_integer_option(options, "run-ttl-seconds", run_ttl_seconds, 1, 86400,
        "run-ttl-seconds 必须在 1..86400", "run-ttl-seconds 必须是整数")) return 2;
    int auth_skew_seconds = 300;
    if (!parse_integer_option(options, "auth-skew-seconds", auth_skew_seconds, 1, 300,
        "auth-skew-seconds 必须在 1..300", "auth-skew-seconds 必须是整数")) return 2;
    const bool run_auth = options.has_flag("run-auth");
    if (run_auth && options.value("folder").empty()) {
        std::cerr << "--run-auth 需要 --folder\n";
        return 2;
    }
    const std::string broker_id =
        options.value("broker-id", "CredLedgerBroker");
    if (broker_id.empty()) {
        std::cerr << "broker-id 不能为空\n";
        return 2;
    }
    const bool once = options.has_flag("once");
    const std::string pipe_name =
        options.value("pipe", "CredLedgerBroker");
    const std::string http_proxy = options.value("http-proxy");
    if (!http_proxy.empty()) {
        const size_t colon = http_proxy.rfind(':');
        bool valid = colon != std::string::npos && colon > 0 &&
                     colon + 1 < http_proxy.size();
        int proxy_port = 0;
        if (valid) {
            try {
                std::size_t used = 0;
                proxy_port = std::stoi(http_proxy.substr(colon + 1), &used);
                valid = used == http_proxy.size() - colon - 1 &&
                        proxy_port >= 1 && proxy_port <= 65535;
            } catch (...) {
                valid = false;
            }
        }
        for (unsigned char c : http_proxy) {
            if (c < 0x20 || c == 0x7f || c == ' ' || c == '/' ||
                c == '\\' || c == '@') {
                valid = false;
            }
        }
        if (!valid) {
            std::cerr << "http-proxy 必须是 host:port，且无 scheme/userinfo\n";
            return 2;
        }
    }
    const std::wstring pipe_path = broker_pipe_path(pipe_name);
    cred::BrokerConfig config;
    config.grants = std::filesystem::u8path(grants);
    if (!options.value("folder").empty()) {
        config.folder = std::filesystem::u8path(options.value("folder"));
    }
    config.authority_id = authority_id;
    config.authority_epoch = authority_epoch;
    config.require_run_auth = run_auth;
    config.run_ttl_seconds = run_ttl_seconds;
    config.auth_skew_seconds = auth_skew_seconds;
    config.broker_id = broker_id;
    config.http_proxy = http_proxy;
    cred::BrokerAuthState auth_state;

    HANDLE pipe = CreateNamedPipeW(
        pipe_path.c_str(), PIPE_ACCESS_DUPLEX,
        PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_WAIT, 1,
        1024 * 1024, 1024 * 1024, 0, nullptr);
    if (pipe == INVALID_HANDLE_VALUE) {
        std::cerr << "无法创建 broker 管道 (GetLastError=" << GetLastError()
                  << ")\n";
        return 1;
    }
    std::cout << "broker ready pipe=" << pipe_name << "\n";
    std::cout.flush();

    int served = 0;
    int exit_code = 0;
    std::vector<char> buffer(1024 * 1024);
    while (true) {
        const BOOL connected = ConnectNamedPipe(pipe, nullptr);
        if (!connected && GetLastError() != ERROR_PIPE_CONNECTED) {
            std::cerr << "broker 连接失败 (GetLastError=" << GetLastError()
                      << ")\n";
            exit_code = 1;
            break;
        }

        DWORD read = 0;
        const BOOL read_ok = ReadFile(pipe, buffer.data(),
                                      static_cast<DWORD>(buffer.size()),
                                      &read, nullptr);
        if (!read_ok) {
            DisconnectNamedPipe(pipe);
            if (once) {
                std::cerr << "broker 读取失败 (GetLastError=" << GetLastError()
                          << ")\n";
                exit_code = 1;
                break;
            }
            continue;
        }

        const std::string request_text(buffer.data(), read);
        nlohmann::json request =
            nlohmann::json::parse(request_text, nullptr, false);
        if (request.is_discarded()) request = nlohmann::json(nullptr);
        PipeStreamSink sink(pipe);
// streamed=true 表示响应已由 sink 发帧，不能再追加一份普通 JSON 响应破坏协议。
        const nlohmann::ordered_json response =
            cred::handle_broker_request_stream(
                config, request, cred::now_iso8601_utc(), auth_state, sink);
        const bool streamed = response.value("streamed", false);
        BOOL write_ok = TRUE;
        DWORD written = 0;
        if (!streamed) {
            const std::string response_text = response.dump();
            write_ok = WriteFile(pipe, response_text.data(),
                                 static_cast<DWORD>(response_text.size()),
                                 &written, nullptr);
            FlushFileBuffers(pipe);
        }
        DisconnectNamedPipe(pipe);
        if (!streamed &&
            (!write_ok ||
             written != static_cast<DWORD>(response.dump().size()))) {
            std::cerr << "broker 响应写入失败\n";
            exit_code = 1;
            break;
        }
        ++served;
        if (once || (max_requests > 0 && served >= max_requests)) break;
    }

    CloseHandle(pipe);
    return exit_code;
}

// timeout_ms 用于管道忙时等待，不是所有同步 ReadFile 的总时限。
// 默认把 chunk 解码到 stdout；frames 模式保留 JSON 帧供其他程序消费。
static int broker_call_stream(const std::wstring& pipe_path,
                       const std::string& request_text, int timeout_ms,
                       bool frames) {
    HANDLE pipe = CreateFileW(pipe_path.c_str(), GENERIC_READ | GENERIC_WRITE, 0,
                              nullptr, OPEN_EXISTING, 0, nullptr);
    if (pipe == INVALID_HANDLE_VALUE && GetLastError() == ERROR_PIPE_BUSY) {
        if (!WaitNamedPipeW(pipe_path.c_str(), static_cast<DWORD>(timeout_ms))) {
            std::cerr << "broker 不可用 (等待超时)\n";
            return 2;
        }
        pipe = CreateFileW(pipe_path.c_str(), GENERIC_READ | GENERIC_WRITE, 0,
                           nullptr, OPEN_EXISTING, 0, nullptr);
    }
    if (pipe == INVALID_HANDLE_VALUE) {
        std::cerr << "broker 不可用 (GetLastError=" << GetLastError() << ")\n";
        return 2;
    }
    DWORD mode = PIPE_READMODE_MESSAGE;
    if (!SetNamedPipeHandleState(pipe, &mode, nullptr, nullptr)) {
        std::cerr << "无法设置管道消息模式\n";
        CloseHandle(pipe);
        return 2;
    }
    DWORD written = 0;
    if (!WriteFile(pipe, request_text.data(),
                   static_cast<DWORD>(request_text.size()), &written,
                   nullptr) ||
        written != static_cast<DWORD>(request_text.size())) {
        std::cerr << "broker 请求写入失败\n";
        CloseHandle(pipe);
        return 2;
    }
    FlushFileBuffers(pipe);

    std::vector<char> buffer(1024 * 1024);
// 终态与传输 EOF 分开：收到部分数据并不证明操作完整，错误/断开必须保留失败。
    bool terminal = false, stream_started = false;
    int exit_code = 0;
    while (!terminal) {
        DWORD read = 0;
        if (!ReadFile(pipe, buffer.data(), static_cast<DWORD>(buffer.size()),
                      &read, nullptr)) {
            const DWORD last = GetLastError();
            if (last == ERROR_BROKEN_PIPE) break;
            std::cerr << "broker 流读取失败 (GetLastError=" << last << ")\n";
            exit_code = 2;
            break;
        }
        if (read == 0) break;
        nlohmann::json frame =
            nlohmann::json::parse(std::string(buffer.data(), read), nullptr,
                                  false);
        if (frame.is_discarded() || !frame.is_object()) {
            std::cerr << "broker 流帧不是 JSON 对象\n";
            exit_code = 2;
            break;
        }
        const std::string type = frame.value("type", "");
        // 前置拒绝或非流式请求会返回普通响应；仅在尚未收到流帧时按原协议交付。
        if (!frame.contains("type") && !stream_started &&
            frame.contains("allow") && frame["allow"].is_boolean() &&
            frame.contains("exit_code") && frame["exit_code"].is_number_integer()) {
            std::cout << frame.dump() << "\n";
            exit_code = frame["exit_code"].get<int>();
            terminal = true;
            continue;
        }
        // 任何流帧之后都不能切回普通响应，否则部分正文可能被伪装成完整成功。
        stream_started = true;
        if (frames) {
            std::cout << frame.dump() << "\n";
            std::cout.flush();
        }
        if (type == "start") {
            if (!frames) {
                std::cerr << "stream start status="
                          << frame.value("status", 0) << "\n";
            }
        } else if (type == "chunk") {
            if (!frames) {
                std::string bytes;
                if (!cred::base64_decode(frame.value("data", ""), bytes)) {
                    std::cerr << "流帧 base64 非法\n";
                    exit_code = 2;
                    break;
                }
                std::cout.write(bytes.data(),
                                static_cast<std::streamsize>(bytes.size()));
                std::cout.flush();
            }
        } else if (type == "end") {
            if (!frames) {
                std::cerr << "stream end bytes=" << frame.value("bytes", 0)
                          << " truncated="
                          << (frame.value("truncated", false) ? "true" : "false")
                          << "\n";
            }
            terminal = true;
        } else if (type == "error") {
            std::cerr << frame.dump() << "\n";
            exit_code = frame.value("exit_code", 13);
            terminal = true;
        } else {
            std::cerr << "未知流帧\n";
            exit_code = 2;
            break;
        }
    }
    CloseHandle(pipe);
    // 管道关闭不代表成功；流必须有 end 或 error 终态。
    if (!terminal && exit_code == 0) {
        std::cerr << "broker 流缺少终态帧\n";
        return 2;
    }
    return exit_code;
}

// stream 标志可来自 CLI 或 request.input；非流式响应优先采用服务返回 exit_code。
int broker_cli_call(const CliOptions& options) {
    const std::string request_file = options.value("request");
    if (request_file.empty()) {
        std::cerr << "需要 --request FILE\n";
        return 2;
    }
    nlohmann::json request;
    std::string error;
    if (!read_json_object_file(request_file, request, error)) {
        std::cerr << error << "\n";
        return 2;
    }
    int timeout_ms = 5000;
    if (!parse_integer_option(options, "timeout-ms", timeout_ms, 1,
        std::numeric_limits<int>::max(), "timeout-ms 必须是正整数")) return 2;
    const std::string pipe_name =
        options.value("pipe", "CredLedgerBroker");
    const std::wstring pipe_path = broker_pipe_path(pipe_name);
    const std::string request_text = request.dump();
    if (request_text.size() > 1024 * 1024) {
        std::cerr << "请求超过 1MB\n";
        return 2;
    }
    const bool input_stream =
        request.contains("input") && request["input"].is_object() &&
        request["input"].contains("stream") &&
        request["input"]["stream"].is_boolean() &&
        request["input"]["stream"].get<bool>();
    if (options.has_flag("stream") || options.has_flag("frames") || input_stream) {
        return broker_call_stream(pipe_path, request_text, timeout_ms,
                                  options.has_flag("frames"));
    }
    std::vector<char> response(1024 * 1024);
    DWORD read = 0;
    const BOOL ok = CallNamedPipeW(
        pipe_path.c_str(),
        const_cast<char*>(request_text.data()),
        static_cast<DWORD>(request_text.size()), response.data(),
        static_cast<DWORD>(response.size()), &read,
        static_cast<DWORD>(timeout_ms));
    if (!ok) {
        std::cerr << "broker 不可用 (GetLastError=" << GetLastError() << ")\n";
        return 2;
    }
    nlohmann::json parsed =
        nlohmann::json::parse(std::string(response.data(), read), nullptr,
                              false);
    if (parsed.is_discarded() || !parsed.is_object()) {
        std::cerr << "broker 响应不是 JSON 对象\n";
        return 2;
    }
    std::cout << parsed.dump() << "\n";
    if (parsed.contains("exit_code") && parsed["exit_code"].is_number_integer()) {
        return parsed["exit_code"].get<int>();
    }
    return 11;
}

// 只构造签名请求副本；identity key 使用范围守卫清零，输出内容不会附带 key。
int broker_cli_sign(const CliOptions& options) {
    const std::string folder = options.value("folder");
    const std::string request_file = options.value("request");
    if (folder.empty() || request_file.empty()) {
        std::cerr << "需要 --folder DIR 和 --request FILE\n";
        return 2;
    }
    nlohmann::json request;
    std::string error;
    if (!read_json_object_file(request_file, request, error)) {
        std::cerr << error << "\n";
        return 2;
    }
    if (request.value("subject_type", "") != "ai") {
        std::cerr << "broker-sign 只支持 subject_type=ai\n";
        return 2;
    }
    const std::string subject_id = request.value("subject_id", "");
    const std::string run_id = request.value("run_id", "");
    const std::string node = request.value("execution_node_id", "");
    const std::string operation_id = request.value("operation_id", "");
    if (subject_id.empty() || run_id.empty() || node.empty() ||
        operation_id.empty()) {
        std::cerr << "请求缺少 subject_id/run_id/execution_node_id/operation_id\n";
        return 2;
    }
    const cred::FolderLoad load =
        cred::load_folder(std::filesystem::u8path(folder));
    if (!load.ok) {
        std::cerr << "凭证夹不可读\n";
        return 2;
    }
    std::string key;
    std::string code;
    std::string message;
    if (!cred::find_ai_auth_key(load, subject_id, key, code, message)) {
        std::cerr << "无法使用身份认证: " << code << " " << message << "\n";
        return 2;
    }
    cred::ScopedSecretWipe key_clear{key};

    int64_t timestamp = 0;
    if (!options.value("timestamp").empty()) {
        try {
            std::size_t used = 0;
            timestamp = std::stoll(options.value("timestamp"), &used);
            if (used != options.value("timestamp").size() || timestamp <= 0) {
                std::cerr << "timestamp 必须是正整数\n";
                return 2;
            }
        } catch (...) {
            std::cerr << "timestamp 必须是整数\n";
            return 2;
        }
    } else {
        timestamp = static_cast<int64_t>(std::time(nullptr));
    }

    std::string nonce = options.value("nonce");
    if (nonce.empty()) {
        if (!cred::broker_random_nonce(nonce, error)) {
            std::cerr << error << "\n";
            return 2;
        }
    } else {
        bool valid = nonce.size() >= 16 && nonce.size() <= 64;
        for (unsigned char c : nonce) {
            if (!(std::isalnum(c) || c == '_' || c == '-')) valid = false;
        }
        if (!valid) {
            std::cerr << "nonce 必须是 16..64 位 [A-Za-z0-9_-]\n";
            return 2;
        }
    }
    const std::string broker_id =
        options.value("broker-id", "CredLedgerBroker");
    if (broker_id.empty()) {
        std::cerr << "broker-id 不能为空\n";
        return 2;
    }

// 输入自带 auth 不作为可信证据；以本次受众、时间、nonce 重建并签入整个请求。
    request.erase("auth");
    request["auth"] = {{"version", 1},
                       {"timestamp", timestamp},
                       {"nonce", nonce},
                       {"audience", broker_id}};
    const std::string signed_text = cred::broker_auth_message(request);
    std::string proof;
    if (!cred::hmac_sha256_hex(key, signed_text, proof, error)) {
        std::cerr << error << "\n";
        return 2;
    }
    request["auth"]["proof"] = proof;

    const std::string out = options.value("out");
    if (out.empty()) {
        std::cout << request.dump() << "\n";
        return 0;
    }
    if (!cred::write_text_atomic(std::filesystem::u8path(out),
                                 request.dump() + "\n", error)) {
        std::cerr << error << "\n";
        return 2;
    }
    std::cout << "signed: " << out << "\n";
    return 0;
}

}
