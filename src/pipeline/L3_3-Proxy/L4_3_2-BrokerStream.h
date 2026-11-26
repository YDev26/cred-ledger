// Broker 流输出的同步端口：业务层写结构化帧，管道/测试实现负责实际交付。
// 写入只借用 message，到返回前完成消费；此接口不保存消息，也不拥有调用者的 sink。
// false 或异常意味着连接不再可用，业务层应终止本次流并禁止补帧重试。
#pragma once
#include <nlohmann/json.hpp>
namespace cred {
// 虚析构允许通过接口释放实现；对象生命周期由创建它的入口或测试掌握。
class BrokerStreamSink {
public:
    virtual ~BrokerStreamSink() = default;
    // 同步写帧；false/异常表示不可再写，本次流零重试。
    virtual bool Write(const nlohmann::ordered_json& message) = 0;
};

}
