// 把已匹配且获准的 Node 请求转换为上游 URL/headers/body；此函数本身不发网络请求。
// proxy 使用桥接占位令牌，不提取本地 credential.secret；direct 从目录记录取真实 secret 后注入。
// 失败向 res 写错误并返回 undefined；成功对象含秘密，调用方只能传输和构建脱敏模式，禁止日志化。
import {endpointFor, pathAllowed} from "./L4_3_2-GatewayRequest.mjs";
// 借用 req/res 和配置对象，body 保持原 Buffer；catalogEndpoint 仅由已验证目录引用提供。
export function prepareUpstream(req, res, route, suffix, requestUrl, service, credential, api, body, sendJson, catalogEndpoint) {
  let upstreamUrl;
  let headers = {};
  let requestBody = body;
  let directSecret = "";
// 桥接路径沿用 route.upstream 与 suffix；direct 才检查本地服务端点与最终路径白名单。
  if (route.mode === "proxy") {
    upstreamUrl = new URL(route.upstream);
    upstreamUrl.pathname = (upstreamUrl.pathname.replace(/\/+$/, "") + suffix)
      .replace(/\/+/g, "/");
    if (requestUrl.search) upstreamUrl.search = requestUrl.search;
    headers["Authorization"] = `Bearer ${route.upstream_placeholder || ""}`;
  } else {
    const endpoint = catalogEndpoint ? {url: catalogEndpoint} : endpointFor(service, api);
    if (!endpoint) {
      sendJson(res, 503, { error: "service endpoint unavailable" });
      return;
    }
    const endpointUrl = new URL(endpoint.url);
    const basePath = endpointUrl.pathname.replace(/\/+$/, "");
    const finalPath = (basePath + suffix).replace(/\/+/g, "/");
    if (!pathAllowed(finalPath, api.allowed_path_prefixes)) {
      sendJson(res, 403, { error: "path not allowed" });
      return;
    }
    upstreamUrl = new URL(endpoint.url);
    upstreamUrl.pathname = finalPath;
    if (requestUrl.search) upstreamUrl.search = requestUrl.search;
    directSecret = String(credential.secret || "");
    if (!directSecret) {
      sendJson(res, 503, { error: "credential secret missing" });
      return;
    }
  }
// 只转发 Content-Type/Accept，不把客户端原始 Authorization 或 Cookie 透传给上游。
  for (const name of ["content-type", "accept"]) {
    if (req.headers[name]) headers[name] = req.headers[name];
  }
// 真实认证值来自目录配置；不能从 HTTP 请求头选择 secret 或改变认证模式。
  const auth = api.auth || {};
  if (route.mode !== "proxy") {
    if (auth.model === "bearer") {
      // 缺失 scheme 采用 bearer 的默认值；显式空串仍保留原有“无前缀”配置含义。
      const scheme = auth.scheme ?? "Bearer";
      headers[auth.header || "Authorization"] =
        (scheme ? scheme + " " : "") + directSecret;
    } else if (auth.model === "header") {
      headers[auth.header || "x-api-key"] =
        (auth.scheme ? auth.scheme + " " : "") + directSecret;
    } else if (auth.model === "query") {
      upstreamUrl.searchParams.set(auth.query_param || "key", directSecret);
    } else if (auth.model === "basic") {
      const username = credential.username || "";
      headers[auth.header || "Authorization"] =
        "Basic " + Buffer.from(`${username}:${directSecret}`, "utf8").toString("base64");
    } else if (auth.model !== "none") {
      sendJson(res, 503, { error: "unsupported auth model" });
      return;
    }
  }

  return {upstreamUrl,headers,requestBody,directSecret,auth};
}
