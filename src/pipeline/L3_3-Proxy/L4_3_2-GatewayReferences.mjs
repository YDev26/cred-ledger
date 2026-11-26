// 把 model-service 目录引用解析为实际模型、HTTPS 端点以及 credential/service 关联。
// 这里只验证引用与记录事实，不执行 grant，也不发网络请求；load 由快照模块提供。
// 成功结果含借用的凭证记录，可能带 secret；facts 排除秘密，只用于异步间隙的一致性比较。
import {validModelId} from './L4_3_2-GatewayModelPolicy.mjs';

// 引用路由必须 direct 且强制授权，不允许又声明另一套 service_id/credential_id。
export const referenceRouteValid = route =>
  typeof route.model_service_id === 'string' && !!route.model_service_id.trim() &&
  route.mode === 'direct' && route.enforce_auth === true &&
  !Object.hasOwn(route, 'credential_id') && !Object.hasOwn(route, 'service_id');

// 只解析引用与运行事实，不主动提取 secret；loader 返回的 credential 仍可能含秘密，目录不是授权。
// 严格读取相关集合；返回 {code} 表示不可用，成功返回执行路由副本和需复查的事实串。
export function resolveReferenceRoute(route, load) {
  const unavailable = {code: 'model_service_unavailable'};
  if (!referenceRouteValid(route)) return {code: 'model_service_route_invalid'};
  const catalog = load('model-service', route.model_service_id, true);
  if (!catalog) return unavailable;
  if (catalog.request_profile !== 'json-model') return {code: 'model_service_profile_unsupported'};
  if (!validModelId(catalog.model_id) || /[<>]/.test(catalog.model_id)) return {code: 'model_service_model_unconfigured'};
  let endpoint;
  try {
    endpoint = new URL(catalog.api_base_url);
    if (endpoint.protocol !== 'https:' || endpoint.username || endpoint.password || endpoint.search || endpoint.hash ||
        typeof catalog.api_base_url !== 'string' || /[\s\x00-\x1f\x7f\\]/.test(catalog.api_base_url)) return {code: 'model_service_endpoint_invalid'};
  } catch { return {code: 'model_service_endpoint_invalid'}; }
  if (typeof catalog.credential_id !== 'string' || !catalog.credential_id) return {code: 'model_service_credential_required'};
  const credential = load('credential', catalog.credential_id, true);
  const service = credential && typeof credential.service_id === 'string' && load('service', credential.service_id, true);
  if (!credential || !Number.isSafeInteger(credential.rev) || credential.rev < 1 || !service ||
      !service.api || typeof service.api !== 'object' || Array.isArray(service.api)) return unavailable;
  // 只比较跨 await 使用的非秘密事实；凭证修订仍由现有 grant-check 绑定。
// facts 比较关键版本和端点/模型，避免 await 前后悄悄更换服务；不提供跨文件原子事务保证。
  const facts = JSON.stringify([catalog.id, catalog.rev, catalog.model_id, catalog.request_profile, endpoint.href,
    credential.id, credential.rev, credential.service_id, credential.username, service.id, service.rev, service.api]);
  return {route: {...route, credential_id: credential.id, service_id: service.id}, credential, service,
    api: service.api, endpoint: endpoint.href, model: catalog.model_id, facts};
}
