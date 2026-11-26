// Node 路由授权阶段：校验模型、身份/设备、binding，再调用 cred 做 placement 与 grant 判定。
// 工厂只捕获目录/CLI/查询与输出回调；返回函数失败时自行回复并返回 false，成功返回 true。
// 每次判断读取当前行并调用 CLI，不缓存 allow；Node 配置主体来源与 Broker HMAC 认证不同。
import fs from "node:fs";
import {spawnSync} from "node:child_process";
import {validModelId} from "./L4_3_2-GatewayModelPolicy.mjs";
import {bindingExpiry} from "./L4_3_2-GatewayRequest.mjs";
// 纯结果解码：进程成功与显式业务allow必须同时成立；不转发原始输出或stderr。
export function decodeGrantProcessResult(result) {
  if(result.error)return {ok:false,code:'grant_spawn'};
  let parsed;
  try {parsed=JSON.parse(String(result.stdout||'').trim());}catch{return {ok:false,code:'grant_output'};}
  if(!parsed||typeof parsed!=='object'||Array.isArray(parsed)||typeof parsed.allow!=='boolean')return {ok:false,code:'grant_output'};
  for(const key of ['code','grant_id','event_id','message'])if(Object.hasOwn(parsed,key)&&typeof parsed[key]!=='string')return {ok:false,code:'grant_output'};
  const completed=Number.isInteger(result.status)&&result.status===0;
  return {
    ok:completed&&parsed.allow,
    code:!completed&&parsed.allow?'grant_process_failed':parsed.code||(parsed.allow?'allow':'grant_denied'),
    grant_id:parsed.grant_id||'',event_id:parsed.event_id||'',
    fields:['run_id','execution_node_id','operation_id','model','expires_at','resource_revision','authority_epoch'].filter(field=>(parsed.message||'').includes(field))
  };
}
// 每次调用仍按原点借用最新行；placement/grant 判定每请求执行，不缓存认证结论。
// load* 回调提供 active 行；sendJson/appendAudit 由入口提供，本模块不直接持有 HTTP 服务器。
export function createAuthorizationStages(folder, credExe, grants, authorityId, authorityEpoch, loadBinding, loadDevice, loadIdentity, appendAudit, sendJson, runProcess = spawnSync) {
// 同步运行 cred；placed scope 还要求 enforce=true，避免“无规则默认允许”扩大 placed 语义。
const placementAllows = (route, scope) => {
  // 复用 core 的精确设备与最新 placement 判定，不读取秘密或追加审计。
  const result=runProcess(credExe,['placement-check','--folder',folder,'--credential',route.credential_id,
    '--machine',route.node,'--json'],{encoding:'utf8',windowsHide:true,timeout:10000});
  if(result.error)return false;
  try {
    const decision=JSON.parse(result.stdout);
    return result.status===0 && decision.allowed===true &&
      typeof decision.enforce==='boolean' && (scope!=='placed'||decision.enforce);
  }catch{return false;}
};
// 主体、设备和 run 必须精确等于配置路由；模型/操作/资源集合只用于收窄。
const bindingAllows = (route, credentialId, model, now) => {
  const binding = loadBinding(route.binding_id);
  if (!binding) return { ok: false, code: "binding_missing" };
  if (String(binding.ai_id || "") !== route.subject_id) {
    return { ok: false, code: "binding_subject" };
  }
  if (String(binding.device_id || "") !== route.node) {
    return { ok: false, code: "binding_device" };
  }
  if (String(binding.run_id || "") !== route.run_id) {
    return { ok: false, code: "binding_run" };
  }
  const expires=bindingExpiry(binding.expires_at);
  if (!Number.isFinite(expires)) return { ok: false, code: "binding_expiry_invalid" };
  if (expires <= now) {
    return { ok: false, code: "binding_expired" };
  }
  if (!['full','manage','use_only'].includes(binding.profile)) return {ok:false,code:'binding_profile'};
  if (!['explicit','placed'].includes(binding.scope)) return {ok:false,code:'binding_scope'};
  if (Object.hasOwn(binding,'models')) {
    if (!Array.isArray(binding.models)||binding.models.some(value=>!validModelId(value))||
        new Set(binding.models).size!==binding.models.length||
        (binding.models.length&&!binding.models.includes(model))) return {ok:false,code:'binding_model'};
  }
  const operations = Array.isArray(binding.operation_ids)
    ? binding.operation_ids : [];
  if (!operations.includes("http.request")) {
    return { ok: false, code: "binding_operation" };
  }
  if (Object.hasOwn(binding,'resource_ids') && (!Array.isArray(binding.resource_ids) ||
      binding.resource_ids.some(id => typeof id !== 'string' || !id || id.includes('*')) ||
      new Set(binding.resource_ids).size !== binding.resource_ids.length)) {
    return { ok: false, code: "binding_resource" };
  }
  const resources = binding.resource_ids || [];
  // placed 的非空清单同样是资源上限；只有省略/空清单才完全按 placement 判定。
  if ((binding.scope==='explicit' || resources.length>0) && !resources.includes(credentialId)) {
    return { ok: false, code: "binding_resource" };
  }
  if (!placementAllows(route,binding.scope)) return {ok:false,code:'placement_denied'};
  return { ok: true, code: "allow", binding };
};

// device 与 identity 均须由 loader 给出有效行，且 identity 明确允许设备及 proxy_exec 能力。
const identityAllows = (route) => {
  if (!loadDevice(route.node)) return { ok: false, code: "device_inactive_or_missing" };
  const identity = loadIdentity(route.subject_id);
  if (!identity) return { ok: false, code: "identity_missing" };
  const devices = Array.isArray(identity.allowed_devices)
    ? identity.allowed_devices : [];
  if (!devices.includes(route.node)) {
    return { ok: false, code: "identity_device" };
  }
  const capabilities = Array.isArray(identity.capabilities)
    ? identity.capabilities : [];
  if (!capabilities.includes("proxy_exec")) {
    return { ok: false, code: "identity_capability" };
  }
  return { ok: true, code: "allow" };
};

// grant CLI 携带具体 credential.rev，防止轮换后的凭证继续使用旧授权约束。
// 只解析机器输出，不把子进程 stderr 或完整错误输入发回客户端。
const grantCheck = (route, credential, model) => {
  if (!fs.existsSync(credExe)) {
    return { ok: false, code: "cred_missing" };
  }
  const args = ["grant-check", "--grants", grants,
    "--authority-id", authorityId,
    "--authority-epoch", String(authorityEpoch),
    "--subject-type", "ai", "--subject-id", route.subject_id,
    "--run-id", route.run_id, "--node", route.node,
    "--resource-type", "credential", "--resource-id", route.credential_id,
    "--action", "proxy_exec", "--operation-id", "http.request",
    "--resource-revision", String(credential.rev),
    "--json"];
  if (model) args.push("--model", model);
  // 与 placement 使用同一有界等待，防止一个失去响应的 CLI 卡住整个 Node 事件循环。
  const result = runProcess(credExe, args, { encoding: "utf8", windowsHide: true, timeout: 10000 });
  return decodeGrantProcessResult(result);
};


// enforce_auth=false 保留配置的兼容路径；true 才执行以下限制，不能宣称所有路由都受 run 授权。
return function authorizeRoute(res, route, credential, model, method, requestUrl, started) {
  if (route.enforce_auth) {
    if (Array.isArray(route.allowed_models) && route.allowed_models.length > 0 &&
        !route.allowed_models.includes(model)) {
      sendJson(res, 403, { error: "model not allowed", code: "route_model", fields: ['model'] });
      return false;
    }
    const identity = identityAllows(route);
    if (!identity.ok) {
      sendJson(res, 403, { error: identity.code, fields:
        identity.code.includes('device') ? ['execution_node_id'] : ['subject_id', 'capabilities'] });
      return false;
    }
    const binding = bindingAllows(route, route.credential_id, model, Date.now());
    if (!binding.ok) {
      const field={binding_subject:'subject_id',binding_device:'execution_node_id',binding_run:'run_id',
        binding_expiry_invalid:'expires_at',binding_expired:'expires_at',binding_operation:'operation_id',binding_resource:'resource_id',
        binding_profile:'profile',binding_scope:'scope',binding_model:'model',placement_denied:'placement'}[binding.code];
      sendJson(res, 403, { error: binding.code, fields: [field || 'binding_id'] });
      return false;
    }
    const grant = grantCheck(route, credential, model);
    if (!grant.ok) {
      appendAudit({
        ts: new Date().toISOString(), action: "gateway_http", route: route.name,
        service_id: route.service_id, credential_id: route.credential_id,
        subject_id: route.subject_id, binding_id: route.binding_id,
        model, result: "denied", status: 403, method, path: requestUrl.pathname,
        duration_ms: Date.now() - started, note: grant.code,
        grant_id: grant.grant_id, event_id: grant.event_id,
      });
      sendJson(res, 403, { error: "grant denied", code: grant.code, grant_id: grant.grant_id,
        event_id: grant.event_id, fields: grant.fields, expected: {
          run_id: route.run_id, execution_node_id: route.node, operation_id: "http.request", model,
        } });
      return false;
    }
  }


  return true;
};
}
