// 桌面账号记录请求；默认只查询元数据，read_secret/store_secret 显式区分秘密读取与写入。
// password 是调用者拥有的明文输入，接口不自动擦除调用方副本；调用者须限制其寿命和输出。
#pragma once
#include <filesystem>
#include <string>
#include <nlohmann/json.hpp>

namespace cred {
struct DesktopAccountRequest {
    std::filesystem::path folder;
    std::string id, device, file, account, ai_id;
    bool read_secret = false, store_secret = false;
    std::string password;
};
// 默认仅返回元数据；秘密读取必须由受信任的本机管理入口显式请求。
nlohmann::json desktop_account(const DesktopAccountRequest& request);
// 首次配置的设备和 AI 元数据：默认只预览，apply 才持锁追加；不签发权限或创建系统账号。
nlohmann::json prepare_desktop_references(const std::filesystem::path& folder,
                                         const std::string& device,const std::string& ai,bool apply);
}
