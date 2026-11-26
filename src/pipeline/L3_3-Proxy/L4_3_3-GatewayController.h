// GUI 到 PowerShell 进程控制适配：Begin 派发一次操作，定时 Poll 回收固定 JSON 状态。
// 持有的是控制脚本进程与临时结果文件，不是代理 Node 进程；销毁不会直接代表代理已停。
// 所有方法由 UI 线程调用；test_adapter 同步替代后端，仅用于合成测试。
#pragma once
#include <windows.h>
#include <wil/resource.h>
#include <filesystem>
#include <functional>
#include <nlohmann/json.hpp>
namespace cred::ui {
// 状态视图不是配置内容或授权结论；CanStart/CanStop 只依据已确认的管理状态。
struct GatewaySnapshot {
    std::string code="unknown";
    bool running=false,managed=false,automatic=false;
    long long last_result=0;
    bool CanStart() const {return managed&&!running&&code=="stopped";}
    bool CanStop() const {return managed&&running&&code=="running";}
};
// 解析固定字段和已知 code；格式异常回 status_invalid，原 JSON 不用于界面回显。
GatewaySnapshot ParseGatewaySnapshot(const nlohmann::json& value);
// 将稳定状态码映射为本地化说明；未知码显示通用未知，不能推断已停止。
std::wstring ExplainGateway(const std::string& code);
// 拥有 process_ 句柄/result_ 临时文件；禁复制避免重复终止/关闭同一控制脚本。
class GatewayController {
public:
    GatewayController()=default;
    GatewayController(const GatewayController&)=delete;
    GatewayController& operator=(const GatewayController&)=delete;
    ~GatewayController();
// 忙或操作前置条件不满足返回 false；成功可能已同步完成，需再看 Busy/snapshot。
    bool Begin(const std::filesystem::path& config,const std::string& operation);
// 无阻塞查询；完成或超过 20 秒时回收并更新 snapshot，返回 true 表示结果可刷新。
    bool Poll();
    bool Busy()const{return bool(process_);}
    GatewaySnapshot snapshot;
    // Synthetic tests can inject the same state source as the task adapter.
    std::function<GatewaySnapshot(const std::filesystem::path&,const std::string&)> test_adapter;
private:
    wil::unique_handle process_;
    ULONGLONG started_=0;
    std::filesystem::path result_;
};
}
