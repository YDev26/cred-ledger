// 认证基础组件的独立测试，不构造真实目录或连接 Broker 管道。
// 覆盖标准 HMAC 向量、签名规范对 auth 字段的覆盖、系统随机数的格式边界以及严格 UTC 解析。
// 随机值只验证长度/字符及两次样本不等，不能据此宣称完成随机数强度统计测试。
// CHECK 失败只显示表达式和位置，不输出生成的认证值；main 汇总失败计数。
// 独立测试：HMAC/规范原文/随机 nonce；不读取真实凭证。

#include <iostream>
#include <string>

#include <nlohmann/json.hpp>

#include "pipeline/L3_3-Proxy/L4_3_2-BrokerAuth.h"
#include "pipeline/L2-Common/L2_1-FolderSupport.h"

namespace {

int g_failures = 0;

#define CHECK(condition)                                                     \
    do {                                                                     \
        if (!(condition)) {                                                  \
            std::cerr << "FAIL " << __FILE__ << ":" << __LINE__ << "  "      \
                      << #condition << "\n";                                 \
            ++g_failures;                                                    \
        }                                                                    \
    } while (0)

// 使用公开确定向量验证 HMAC 实现，同时检查空 key 失败会清空输出。
void test_hmac_vector() {
    std::string proof;
    std::string error;
    CHECK(cred::hmac_sha256_hex("Jefe", "what do ya want for nothing?",
                                proof, error));
    CHECK(proof ==
          "5bdcc146bf60754e6a042426089575c75a003f089d2739839dec58b964ec3843");
    CHECK(error.empty());

    CHECK(!cred::hmac_sha256_hex("", "message", proof, error));
    CHECK(proof.empty());
}

// proof 本身不进入签名原文；nonce/time/version 改动必须改变原文，防止可篡改认证声明。
void test_canonical_message_covers_auth_claims() {
    nlohmann::json request = {
        {"request_id", "req-1"},
        {"run_id", "run-1"},
        {"subject_type", "ai"},
        {"subject_id", "ai-test"},
        {"execution_node_id", "seoul-02"},
        {"resource_type", "credential"},
        {"resource_id", "cred-1"},
        {"action", "proxy_exec"},
        {"operation_id", "git.ls_remote"},
        {"input", {{"remote", "https://git.example.com/owner/repo.git"}}},
        {"auth",
         {{"version", 1},
          {"timestamp", 1760000000},
          {"nonce", "nonce-0123456789abcdef0123456789"},
          {"audience", "CredLedgerBroker"},
          {"proof", std::string(64, 'a')}}}};

    const std::string first = cred::broker_auth_message(request);
    CHECK(first.find("cred-broker-auth-v1\n") == 0);
    CHECK(first.find("proof") == std::string::npos);

    request["auth"]["proof"] = std::string(64, 'b');
    CHECK(cred::broker_auth_message(request) == first);

    request["auth"]["nonce"] = "nonce-ffffffffffffffffffffffffffff";
    const std::string second = cred::broker_auth_message(request);
    CHECK(second != first);

    request["auth"]["timestamp"] = 1760000001;
    const std::string third = cred::broker_auth_message(request);
    CHECK(third != second);

    request["auth"]["version"] = 2;
    const std::string fourth = cred::broker_auth_message(request);
    CHECK(fourth != third);
}

void test_nonce() {
    std::string nonce;
    std::string error;
    CHECK(cred::broker_random_nonce(nonce, error));
    CHECK(nonce.size() == 32);
    CHECK(error.empty());

    std::string second;
    CHECK(cred::broker_random_nonce(second, error));
    CHECK(second.size() == 32);
    CHECK(second != nonce);
}

// 系统随机输出应满足 hex 编码，零字节/超限请求必须失败并清除旧输出。
void test_random_hex() {
    std::string key;
    std::string error;
    CHECK(cred::broker_random_hex(32, key, error));
    CHECK(key.size() == 64);
    CHECK(error.empty());
    for (char c : key) {
        CHECK((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f'));
    }

    std::string second;
    CHECK(cred::broker_random_hex(32, second, error));
    CHECK(second.size() == 64);
    CHECK(second != key);

    CHECK(!cred::broker_random_hex(0, key, error));
    CHECK(key.empty());
    CHECK(!cred::broker_random_hex(4097, key, error));
    CHECK(key.empty());
}

// 无时区或不存在日期不能被宽松标准库归一化成有效授权时间。
void test_parse_utc() {
    int64_t epoch = 0;
    CHECK(cred::parse_utc_rfc3339("2026-11-13T12:00:00Z", epoch));
    CHECK(epoch == 1794571200);
    CHECK(!cred::parse_utc_rfc3339("2026-11-13T12:00:00", epoch));
    CHECK(!cred::parse_utc_rfc3339("2026-02-30T00:00:00Z", epoch));
}

}  // namespace

int main() {
    test_hmac_vector();
    test_canonical_message_covers_auth_claims();
    test_nonce();
    test_random_hex();
    test_parse_utc();

    if (g_failures == 0) {
        std::cout << "cred_broker_auth_tests: all passed\n";
        return 0;
    }
    std::cerr << "cred_broker_auth_tests: " << g_failures << " failure(s)\n";
    return 1;
}
