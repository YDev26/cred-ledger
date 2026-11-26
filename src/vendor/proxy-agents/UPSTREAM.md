# 代理运行依赖来源

CredLedger 使用 socks-proxy-agent 10.1.0，来源：https://github.com/TooTallNate/proxy-agents/tree/main/packages/socks-proxy-agent ，许可证 MIT。

以下完整发布运行包原样保存在 node_modules，含各包 LICENSE；未执行安装脚本。package-lock.json 固定所有版本、官方 registry URL 和 SHA-512 integrity。克隆后可离线运行，无需 npm install；要求 Node 20 或更高版本。

| Package | Version | License |
|---|---|---|
| socks-proxy-agent | 10.1.0 | MIT |
| agent-base | 9.0.0 | MIT |
| debug | 4.4.3 | MIT |
| ms | 2.1.3 | MIT |
| socks | 2.8.10 | MIT |
| ip-address | 10.7.6 | MIT |
| smart-buffer | 4.2.0 | MIT |

归档来自 https://registry.npmjs.org/ ，每个归档均先验证 SHA-512 再解包。依赖图通过 npm ls --all --offline 检查；不安装开发依赖和可选 peer。根 package.json、锁文件和本文为项目打包元数据，上游运行代码未修改；Git 属性固定发布文件字节。

网关限制及上游 issue #437 的 IPv6 host 修正留在 src/adapters/gateway/gateway-transport.mjs，计入自有产品代码。调用入口只接受显式 SOCKS5/SOCKS5h、远程目标 DNS 和无认证代理；未启用 PAC、环境代理发现、SOCKS4 或代理密码功能。
