// 建立 Node 上游请求的传输适配，支持直连以及显式无认证 SOCKS5(h) 代理。
// 返回 ClientRequest 给入口写 body/end；本函数不决定授权、重写 URL 或替调用方发请求体。
// 代理路径等待 socket/TLS 就绪后才返回，建立失败抛异常；普通异步错误由入口监听。
import http from "node:http";
import https from "node:https";
import { SocksProxyAgent } from "../../vendor/proxy-agents/node_modules/socks-proxy-agent/dist/index.js";

// route/upstreamUrl/headers 应已通过前序策略；onUpstreamResponse 消费响应，不在此缓存秘密。
export async function openUpstream(route, upstreamUrl, method, headers, timeoutMs, onUpstreamResponse) {
  let agent;
  if (route.proxy) {
    if (upstreamUrl.protocol !== "https:") throw new Error("socks5 proxy requires HTTPS upstream");
    const proxy = new URL(route.proxy);
    if (proxy.protocol !== "socks5:" && proxy.protocol !== "socks5h:") {
      throw new Error("only socks5h:// proxy is supported");
    }
    if (!proxy.port) throw new Error("socks5 proxy port missing");
    // 原两种写法均由代理解析目标域名，且只做无认证握手。
    proxy.protocol = "socks5h:";
    proxy.username = proxy.password = "";
    agent = new SocksProxyAgent(proxy, { keepAlive: false, timeout: timeoutMs });
    // 上游 issue #437：URL.hostname 保留 IPv6 方括号，套接字 host 需要去掉。
    agent.proxy.host = agent.proxy.host.replace(/^\[|\]$/g, "");
  }
// 直连按 URL 协议选择 http/https；不能将这里误述为全部路径均 HTTPS-only。
  const client = upstreamUrl.protocol === "https:" ? https : http;
  const request = client.request(upstreamUrl, { method, headers, timeout: timeoutMs, agent }, onUpstreamResponse);
  if (agent) {
    // 保留原边界：代理/TLS 建立失败先交给调用者的连接失败分支。
// 建立阶段的临时 error 监听在连接就绪时移除，随后把 request 生命周期交还调用方。
    await new Promise((resolve, reject) => {
      const failed = error => reject(error);
      request.once("error", failed);
      request.once("socket", socket => {
        const ready = () => { request.removeListener("error", failed); resolve(); };
        if (socket.secureConnecting) socket.once("secureConnect", ready);
        else ready();
      });
    });
  }
  return request;
}
