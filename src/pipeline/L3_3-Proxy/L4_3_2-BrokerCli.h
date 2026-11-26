// Broker 命令行适配接口：L0 完成分词后将 CliOptions 传入，不在这里另设解析器。
// serve 持有进程内认证状态，call 处理管道协议，sign 从显式目录读取身份认证材料。
// 返回进程退出码，stdout 为协议结果，stderr 为诊断；调用会产生管道/文件等 I/O。
#pragma once
#include "pipeline/L2-Common/L2_2-CliSupport.h"

namespace cred {
// Broker 的 CLI 适配：只接收 L0 已解析输入，保留各协议/认证边界。
// 阻塞服务循环；once/max-requests 控制正常退出，创建/读写管道失败返回非零。
int broker_cli_serve(const CliOptions& options);
// 读取 request 文件并调用管道；流断开而无 end/error 终态返回 2，error 帧保留其退出码。
int broker_cli_call(const CliOptions& options);
// 仅签 AI 请求；清除输入旧 proof 后重新签名，输出 stdout 或显式 out 文件，不执行请求。
int broker_cli_sign(const CliOptions& options);
}
