// 代理连接的统一解析器：配置模式用生产 GatewayConfig 读取明确路由，或接受显式 base URL/placeholder。
// 不猜默认身份或端口；拒绝 URL 凭据、查询/片段和控制字符，但该语法校验不证明远端服务可信。
import path from 'node:path';
import {fileURLToPath} from 'node:url';
import {spawnSync} from 'node:child_process';

// 连接信息沿用生产配置读取器；不另行解析 JSONL 修订或猜测使用身份。
// 有 config 必须同时指定 prefix；port 可显式覆盖 listen，baseUrl 可显式提供，placeholder 否则取已选路由。
// 返回值含实际占位 token，供配置适配器消费，调用方不能把整个结果当作无敏感元数据随意日志输出。
export function resolveProxyConnection({config, prefix, port, baseUrl, placeholder} = {}) {
  let view;
  if (config) {
    if (typeof prefix !== 'string' || !prefix) throw Error('invalid_arguments');
    const reader = fileURLToPath(new URL('../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayConfig.mjs', import.meta.url));
    const result = spawnSync(process.execPath, [reader, path.resolve(config), '--route', prefix],
      {encoding: 'utf8', windowsHide: true, timeout: 15000});
    if (result.error || result.status !== 0) throw Error('config_invalid');
    try { view = JSON.parse(result.stdout); } catch { throw Error('config_invalid'); }
    if (!view.ok || !view.route) throw Error('config_invalid');
  }
  if (port !== undefined && (!Number.isInteger(port) || port < 1 || port > 65535)) throw Error('invalid_arguments');
  if (!baseUrl) {
    const listen = port === undefined ? view?.listen : `127.0.0.1:${port}`;
    if (!listen || typeof prefix !== 'string' || !/^\/[a-zA-Z0-9/_-]+$/.test(prefix)) throw Error('invalid_arguments');
    baseUrl = `http://${listen}${prefix.replace(/\/$/, '')}`;
  }
  placeholder ??= view?.route.placeholder;
  let url;
  try { url = new URL(baseUrl); } catch { throw Error('invalid_arguments'); }
  if (!['http:', 'https:'].includes(url.protocol) || url.username || url.password || url.search || url.hash ||
      /[\x00-\x20\x7f]/.test(baseUrl) || typeof placeholder !== 'string' || !placeholder ||
      /[\x00-\x1f\x7f]/.test(placeholder)) throw Error('invalid_arguments');
  return {base_url: baseUrl, placeholder};
}

if (process.argv[1] && path.resolve(process.argv[1]) === fileURLToPath(import.meta.url)) {
  try {
    const args = process.argv.slice(2), arg = name => {const i = args.indexOf(name); return i < 0 ? undefined : args[i + 1];};
    console.log(JSON.stringify(resolveProxyConnection({config: arg('--proxy-config'), prefix: arg('--route-prefix'),
      port: arg('--port') === undefined ? undefined : Number(arg('--port')), baseUrl: arg('--base-url'), placeholder: arg('--placeholder')})));
  } catch (error) {
    console.error(error.message === 'config_invalid' ? 'config_invalid' : 'invalid_arguments');
    process.exitCode = 2;
  }
}
