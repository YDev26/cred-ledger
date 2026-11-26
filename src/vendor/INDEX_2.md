# src/vendor 导航

> 文件版号：v1 · 状态：当前导航 · 读者：人 / AI · 来源：本目录实际文件；职责依据为结构执行计划。

内置第三方依赖；实际使用 nlohmann/json、WIL 所有权包装，以及 Node SOCKS 传输的 socks-proxy-agent。Glad、GLFW、glm、ImGui、spdlog 为历史保留，当前 CMake 未链接，不删除。内部沿用上游导航。

| 直接子项 | 内容 / 下一跳 |
|---|---|
| [Glad/](Glad/) | Glad |
| [GLFW/](GLFW/) | GLFW |
| [glm/](glm/) | glm |
| [ImGui/](ImGui/) | ImGui |
| [nlohmann/](nlohmann/) | nlohmann |
| [spdlog/](spdlog/) | spdlog |
| [wil/](wil/) | Windows Implementation Library 1.0.250325.1；仅 resource.h 的依赖闭包，MIT 与上游包摘要见 UPSTREAM.md |
| [proxy-agents/](proxy-agents/) | socks-proxy-agent 10.1.0及锁定运行依赖；MIT、SHA512与离线包来源见 UPSTREAM.md |
