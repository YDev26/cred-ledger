# CredLedger third party notices

CredLedger is distributed under Apache License 2.0; its complete license is in `LICENSE` at the package root. Third-party components retain their own licenses and copyright notices. This inventory covers the current product payload, not unused libraries retained in the source repository.

| Component | Version | Source | License in the installed package |
|---|---|---|---|
| JSON for Modern C++ | 3.12.0 | https://github.com/nlohmann/json/tree/v3.12.0 | MIT: `licenses/nlohmann-json-LICENSE.MIT` |
| Windows Implementation Library | 1.0.250325.1 | https://www.nuget.org/packages/Microsoft.Windows.ImplementationLibrary/1.0.250325.1 | MIT: `licenses/WIL-LICENSE.MIT`; upstream third-party notices: `licenses/WIL-ThirdPartyNotices.txt` |
| socks-proxy-agent | 10.1.0 | https://registry.npmjs.org/socks-proxy-agent | MIT: `runtime/vendor/proxy-agents/node_modules/socks-proxy-agent/LICENSE` |
| agent-base | 9.0.0 | https://registry.npmjs.org/agent-base | MIT: `runtime/vendor/proxy-agents/node_modules/agent-base/LICENSE` |
| debug | 4.4.3 | https://registry.npmjs.org/debug | MIT: `runtime/vendor/proxy-agents/node_modules/debug/LICENSE` |
| ms | 2.1.3 | https://registry.npmjs.org/ms | MIT: `runtime/vendor/proxy-agents/node_modules/ms/license.md` |
| socks | 2.8.10 | https://registry.npmjs.org/socks | MIT: `runtime/vendor/proxy-agents/node_modules/socks/LICENSE` |
| ip-address | 10.7.6 | https://registry.npmjs.org/ip-address | MIT: `runtime/vendor/proxy-agents/node_modules/ip-address/LICENSE` |
| smart-buffer | 4.2.0 | https://registry.npmjs.org/smart-buffer | MIT: `runtime/vendor/proxy-agents/node_modules/smart-buffer/LICENSE` |

When Node.js is included, its executable is `runtime/node.exe` and the complete license and bundled dependency notices from the same distribution are in `runtime/LICENSE.node.txt`. Its version must be recorded in the package verification report; the CMake configuration does not download Node or select a version automatically. A package without Node requires a compatible Node installation on the target machine.

Windows system libraries are provided by the operating system. The product uses the static Microsoft C/C++ runtime selected by the Visual Studio toolchain; that runtime remains subject to Microsoft's applicable redistribution terms and is not relicensed under Apache-2.0. This repository does not distribute Visual Studio or the Windows SDK.

The source repository retains unused historical vendor trees (Glad, GLFW, glm, ImGui and spdlog), with their upstream notices. They are not compiled or copied by the current product packaging rules.
