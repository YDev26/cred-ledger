#!/usr/bin/env node
// Node 本地 HTTP 网关入口：placeholder→路由/目录→请求体→授权→准备上游→传输/脱敏响应。
// 配置来自显式 JSONL；direct 注入管理侧秘密，proxy 交给另一桥接持有上游秘密。
// 这里有真实文件、子进程及网络 I/O；placeholder 只匹配配置，不等于 Broker 的 run HMAC 或 OS 身份。
// Local API gateway: target apps use a placeholder key + localhost base_url.
// It can either inject a CredLedger credential directly, or enforce
// binding/grant/model and proxy to an API bridge that owns the upstream key.

import fs from "node:fs";
import http from "node:http";
import path from "node:path";
import {safeRequestTarget, matchRoute, authOk, readBody, parseModel} from "./L4_3_2-GatewayRequest.mjs";
import {createAuthorizationStages} from "./L4_3_2-GatewayAuthorization.mjs";
import {prepareUpstream} from "./L4_3_2-GatewayPreparation.mjs";
import {createResponseHandler} from "./L4_3_2-GatewayResponse.mjs";
import {openUpstream} from "./L4_3_2-GatewayTransport.mjs";
import {createFolderSnapshot} from "./L4_3_2-GatewaySnapshot.mjs";
import {loadGatewayConfig,resolveGatewayPaths} from "./L4_3_2-GatewayConfig.mjs";
import {referenceRouteValid, resolveReferenceRoute} from "./L4_3_2-GatewayReferences.mjs";

const opt = (name, fallback = "") => {
  const args = process.argv.slice(2);
  const i = args.indexOf(name);
  return i >= 0 && i + 1 < args.length ? args[i + 1] : fallback;
};

const configPath = opt("--config");
if(!configPath){console.error("config_required");process.exit(2);}
if (!fs.existsSync(configPath)) {
  console.error(`config not found: ${configPath}`);
  process.exit(2);
}
let config;
try {
  config = resolveGatewayPaths(loadGatewayConfig(configPath),configPath,opt('--cred-executable'));
} catch {
  console.error("config_invalid");
  process.exit(2);
}

const folder = config.folder || "";
const auditPath = config.audit || "";
const listen = config.listen || "127.0.0.1:4011";
const credExe = config.cred;
const grants = config.grants || path.join(folder, "permissions");
const authorityId = config.authority_id || "taishi";
const authorityEpoch = Number(config.authority_epoch || 1);
const routes = Array.isArray(config.routes) ? config.routes : [];
if (!folder || !listen || routes.length === 0) {
  console.error("config requires folder, listen and routes");
  process.exit(2);
}
for (const route of routes) {
  if (!route.prefix || !route.placeholder || (Object.hasOwn(route, 'model_service_id')
      ? !referenceRouteValid(route) : !route.service_id || !route.credential_id)) {
    console.error("route requires prefix/service_id/credential_id/placeholder");
    process.exit(2);
  }
  if (route.mode === "proxy" && !route.upstream) {
    console.error("proxy route requires upstream");
    process.exit(2);
  }
  if (route.enforce_auth &&
      (!route.subject_id || !route.binding_id || !route.run_id || !route.node)) {
    console.error("enforce_auth route requires subject_id/binding_id/run_id/node");
    process.exit(2);
  }
}
// 最长前缀优先，再按路径段匹配；防止短路由抢先截走更具体路由。
routes.sort((a, b) => b.prefix.length - a.prefix.length);

// 快照缓存行数据并检测文件变化；授权判断仍每请求执行，多个文件不构成原子快照。
const loadRow = createFolderSnapshot(folder);

const loadCredential = (id) => loadRow("credential", id);
const loadService = (id) => loadRow("service", id);
const loadIdentity = (id) => loadRow("ai-identity", id);
const loadBinding = (id) => loadRow("ai-binding", id);
const loadDevice = (id) => loadRow("device", id);

// 审计回调仅记元数据；缺 auditPath 或追加失败当前不会阻断请求。
const appendAudit = (event) => {
  if (!auditPath) return;
  try {
    fs.mkdirSync(path.dirname(auditPath), { recursive: true });
    fs.appendFileSync(auditPath, JSON.stringify(event) + "\n", "utf8");
  } catch {
    // 当前审计是尽力追加；异常不回显秘密，也不使本请求失败。
  }
};

const sendJson = (res, status, value) => {
  const body = JSON.stringify(value);
  res.writeHead(status, {
    "Content-Type": "application/json",
    "Content-Length": Buffer.byteLength(body),
  });
  res.end(body);
};

const authorizeRoute = createAuthorizationStages(folder, credExe, grants, authorityId, authorityEpoch, loadBinding, loadDevice, loadIdentity, appendAudit, sendJson);

// 异步读取 body 会让出事件循环；模型服务引用在 await 后必须重查非秘密事实。
const server = http.createServer(async (req, res) => {
  const started = Date.now();
  if (!safeRequestTarget(req.url || '')) {
    sendJson(res, 400, { error: "path/query not allowed", code: "request_target_invalid" }); return;
  }
  let requestUrl;
  try {
    requestUrl = new URL(req.url || "/", `http://${req.headers.host || "localhost"}`);
  } catch {
    // Host 也是不可信输入；固定拒绝本次请求，不能让异步回调拒绝终止整个服务。
    sendJson(res, 400, {error: "invalid request host", code: "request_host_invalid"}); return;
  }
  const matched = matchRoute(routes, requestUrl.pathname);
  if (!matched) {
    sendJson(res, 404, { error: "route not found" });
    return;
  }
  const { suffix } = matched;
  let { route } = matched;
  if (!authOk(req, route)) {
    appendAudit({
      ts: new Date().toISOString(), action: "gateway_http", route: route.name,
      result: "denied", status: 401, method: req.method,
      path: requestUrl.pathname, duration_ms: Date.now() - started,
      note: "placeholder",
    });
    sendJson(res, 401, { error: "invalid placeholder token" });
    return;
  }

  let reference;
  if (Object.hasOwn(route, 'model_service_id')) {
    reference = resolveReferenceRoute(route, loadRow);
    if (reference.code) {
      sendJson(res, 503, {error: 'model service unavailable', code: reference.code}); return;
    }
    route = reference.route;
  }
  let service = reference ? reference.service : loadService(route.service_id);
  let credential = reference ? reference.credential : loadCredential(route.credential_id);
  let api = service?.api;
  if (!service || !credential || !api || !Number.isSafeInteger(credential.rev) || credential.rev<1 ||
      credential.service_id !== route.service_id) {
    sendJson(res, 503, { error: "route credential/service unavailable" });
    return;
  }
  const method = String(req.method || "GET").toUpperCase();
  if (!Array.isArray(api.allowed_methods) ||
      !api.allowed_methods.map((m) => String(m).toUpperCase()).includes(method)) {
    sendJson(res, 405, { error: "method not allowed" });
    return;
  }

  let body;
  try {
    body = await readBody(req, Number(api.max_request_bytes || 262144));
  } catch (error) {
    sendJson(res, error.status || 400, { error: error.message });
    return;
  }
  const model = parseModel(body);
  if (model===null || (route.enforce_auth&&!model)) {
    sendJson(res,400,{error:'invalid model identifier',code:'model_invalid',fields:['model']});return;
  }

// 目录引用可在收 body 时改变；重查失败/事实变化就拒绝，不能静默切换模型或凭证。
  if (reference) {
    const current = resolveReferenceRoute(matched.route, loadRow);
    if (current.code || current.facts !== reference.facts) {
      sendJson(res, 503, {error: 'model service changed or unavailable', code: 'model_service_changed'}); return;
    }
    if (model !== current.model) {
      sendJson(res, 403, {error: 'model does not match configured service', code: 'model_service_model', fields: ['model']}); return;
    }
    reference = current; route = current.route;
    service = current.service; credential = current.credential; api = current.api;
  }

// 授权通过后才准备携秘密的请求，不能用路由 placeholder 代替 binding/placement/grant。
  if (!authorizeRoute(res, route, credential, model, method, requestUrl, started)) return;
  if (reference) {
    const current = resolveReferenceRoute(matched.route, loadRow);
    if (current.code || current.facts !== reference.facts) {
      sendJson(res, 503, {error: 'model service changed or unavailable', code: 'model_service_changed'}); return;
    }
    credential = current.credential;
  }
// direct 与 proxy 的秘密归属不同；预备阶段失败已写 HTTP 错误，不能继续建立连接。
  const prepared = prepareUpstream(req, res, route, suffix, requestUrl, service, credential, api, body, sendJson, reference?.endpoint);
  if (!prepared) return;
  const {upstreamUrl,headers,requestBody,directSecret,auth} = prepared;
  const timeoutMs = Math.max(1, Number(api.timeout_seconds || 120)) * 1000;

  const onUpstreamResponse = createResponseHandler(res, route, credential, model, method, started, upstreamUrl, directSecret, auth, appendAudit, api.max_response_bytes);
  let upstream;
  try {
    upstream = await openUpstream(route, upstreamUrl, method, headers, timeoutMs, onUpstreamResponse);
  } catch (error) {
    console.error("proxy connection failed");
    if (!res.headersSent) {
      sendJson(res, 502, { error: "proxy connection failed" });
    } else {
      res.destroy();
    }
    appendAudit({
      ts: new Date().toISOString(), action: "gateway_http", route: route.name,
      service_id: route.service_id, credential_id: route.credential_id,
      subject_id: route.subject_id, binding_id: route.binding_id, model,
      result: "error", status: 0, method, path: upstreamUrl.pathname,
      duration_ms: Date.now() - started, note: "proxy",
    });
    return;
  }
  upstream.on("timeout", () => upstream.destroy(new Error("upstream timeout")));
// 响应头已发送后不能再改为 JSON 错误，只能销毁连接，客户端须识别不完整响应。
  upstream.on("error", (error) => {
    console.error("upstream request failed");
    if (!res.headersSent) sendJson(res, 502, { error: "upstream request failed" });
    else res.destroy();
    appendAudit({
      ts: new Date().toISOString(), action: "gateway_http", route: route.name,
      service_id: route.service_id, credential_id: route.credential_id,
      subject_id: route.subject_id, binding_id: route.binding_id, model,
      result: "error", status: 0, method, path: upstreamUrl.pathname,
      duration_ms: Date.now() - started,
      note: error.message.includes("timeout") ? "timeout" : "upstream",
    });
  });
  if (requestBody.length > 0) upstream.write(requestBody);
  upstream.end();
});

server.on("error", (error) => {
  console.error(`gateway error: ${error.message}`);
  process.exit(1);
});

const index = listen.lastIndexOf(":");
const host = index > 0 ? listen.slice(0, index) : "127.0.0.1";
const port = Number(index > 0 ? listen.slice(index + 1) : listen);
// 监听使用配置主机/端口；本文件不创建登录启动入口或接管已占用端口。
server.listen(port, host, () => {
  console.log(`cred-gateway listening on http://${host}:${port} routes=${routes.length}`);
});
