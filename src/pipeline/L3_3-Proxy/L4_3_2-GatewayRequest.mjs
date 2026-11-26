// Node HTTP 输入的词法与读取辅助：路由匹配、placeholder、有限 body 和模型解释。
// 这些函数不发上游请求；readBody 异步消费客户端流，其余多为纯内存检查。
// 返回空模型、非法模型和未知请求形式具有不同含义，调用方必须按 enforce_auth 决定拒绝。
import { validModelId } from "./L4_3_2-GatewayModelPolicy.mjs";
// 在 URL 规范化前检查原始 target，拒绝 query/fragment、编码路径绕过和点路径段。
export const safeRequestTarget = (target) => {
  // WHATWG URL 会先规范化点路径，因此必须在构造 URL 之前检查原始 target。
  if (!target.startsWith('/') || target.startsWith('//') || /[?#\\\s\x00-\x1f\x7f]/.test(target) ||
      /%(?:2e|2f|5c|25)/i.test(target) || /%(?![0-9a-f]{2})/i.test(target)) return false;
  return !target.split('/').some(part => part === '.' || part === '..');
};

// 只认秒级 UTC Z 格式并做往返比较；NaN 表示无效日期，不能当作无限有效。
export const bindingExpiry = (value) => {
  if (typeof value !== 'string' || !/^\d{4}-\d{2}-\d{2}T\d{2}:\d{2}:\d{2}Z$/.test(value)) return NaN;
  const epoch=Date.parse(value);
  return Number.isFinite(epoch) && new Date(epoch).toISOString() === value.slice(0,-1)+'.000Z' ? epoch : NaN;
};

// 按 api.endpoint_id 选择 HTTPS URL 元数据；返回 null 时不得猜测第一个端点。
export const endpointFor = (service, api) => {
  const endpoints = service?.network?.endpoints;
  if (!Array.isArray(endpoints)) return null;
  return endpoints.find((item) => item && item.id === api.endpoint_id &&
                                item.kind === "url" &&
                                typeof item.url === "string" &&
                                item.url.startsWith("https://")) || null;
};

// 按完整路径段匹配前缀，避免 /v1/a 与 /v1/ab 的歧义。
export const pathAllowed = (finalPath, prefixes) => {
  if (!Array.isArray(prefixes)) return false;
  return prefixes.some((prefix) => {
    if (typeof prefix !== "string" || !prefix.startsWith("/")) return false;
    return finalPath === prefix || finalPath.startsWith(prefix + "/");
  });
};

// routes 由入口按长前缀排序；返回原 route 引用及剩余路径，不修改配置。
export const matchRoute = (routes, pathname) => {
  for (const route of routes) {
    if (pathname === route.prefix) return { route, suffix: "/" };
    if (pathname.startsWith(route.prefix + "/")) {
      return { route, suffix: pathname.slice(route.prefix.length) };
    }
  }
  return null;
};

// 只比较本地 placeholder 的 Bearer 或 x-api-key；不校验操作权限或 run 签名。
export const authOk = (req, route) => {
  const auth = String(req.headers.authorization || "");
  const apiKey = String(req.headers["x-api-key"] || "");
  return auth === `Bearer ${route.placeholder}` ||
         apiKey === route.placeholder;
};

// 累积至 maxBytes，超限 reject(413) 并销毁 req；成功 resolve 拥有完整内容的 Buffer。
export const readBody = (req, maxBytes) => new Promise((resolve, reject) => {
  const chunks = [];
  let size = 0;
  req.on("data", (chunk) => {
    size += chunk.length;
    if (size > maxBytes) {
      reject(Object.assign(new Error("request too large"), { status: 413 }));
      req.destroy();
      return;
    }
    chunks.push(chunk);
  });
  req.on("end", () => resolve(Buffer.concat(chunks)));
  req.on("error", reject);
});

// 有效 model 返回字符串；存在但类型/词法错误返回 null，空或无法解析的 body 返回空串。
export const parseModel = (body) => {
  if (!body || body.length === 0) return "";
  try {
    const parsed = JSON.parse(body.toString("utf8"));
    if (!Object.hasOwn(parsed || {}, 'model')) return '';
    return validModelId(parsed.model) ? parsed.model : null;
  } catch {
    return "";
  }
};
