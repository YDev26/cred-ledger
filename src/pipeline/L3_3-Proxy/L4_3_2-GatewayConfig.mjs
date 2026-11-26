// Node 与控制脚本共用的代理 JSONL 回放/路径适配；只读文件，不保存配置。
// 要求单文件一个 id、连续 rev 与合法 create/update/delete/restore，坏历史不回退旧版本。
// 导入时只提供函数；直接运行时输出状态视图，可按 --route 显式返回该路由的占位令牌。
import fs from 'node:fs';
import {pathToFileURL,fileURLToPath} from 'node:url';
import path from 'node:path';

// 原始记录保持不变；只有执行快照按所属JSONL解析路径。
// 浅复制配置并解析 folder/cred/audit/grants；拒绝依赖当前盘符的部分根路径。
// 返回副本不写回 JSONL，找不到有效配置时由调用方处理抛出的异常。
export function resolveGatewayPaths(config,file,credExecutable='') {
  const result={...config},base=path.dirname(path.resolve(file));
  for(const key of ['folder','cred','audit','grants'])if(typeof result[key]==='string'&&result[key]){
    const root=path.parse(result[key]).root;
    if(root&&(!path.isAbsolute(result[key])||(process.platform==='win32'&&/^[\\/]$/.test(root))))throw Error('config_invalid');
    result[key]=path.resolve(base,result[key]);
  }
  if(!result.cred){
    const bundled=fileURLToPath(new URL('../../../cred.exe',import.meta.url));
    const adjacent=path.join(path.dirname(process.execPath),process.platform==='win32'?'cred.exe':'cred');
    result.cred=credExecutable?path.resolve(credExecutable):fs.existsSync(bundled)?bundled:adjacent;
  }
  return result;
}

// 实现与 C++ 编辑器对应的修订模型；跨语言各自回放，一个代理文件只承载一个实例。
// 同步读取至多 1 MiB；返回最新未删除记录，否则抛 config_invalid 或文件系统异常。
export function loadGatewayConfig(file) {
  if (fs.statSync(file).size > 1024 * 1024) throw Error('config_invalid');
  let current;
  for (const line of fs.readFileSync(file, 'utf8').replace(/^\uFEFF/, '').split(/\r?\n/)) {
    if (!line.trim()) continue;
    let row;
    try { row = JSON.parse(line); } catch { throw Error('config_invalid'); }
// 连续回放整段历史，不能只取最后一行；删除之后只允许 restore，且 id 不得中途切换。
    if (!row || Array.isArray(row) || typeof row !== 'object' || row.v !== 3 ||
        typeof row.id !== 'string' || !row.id || !Number.isSafeInteger(row.rev) ||
        row.rev !== (current ? current.rev + 1 : 1) ||
        (current && row.id !== current.id) || typeof row.updated_ts !== 'string' || !row.updated_ts ||
        !(current ? ['update', 'delete', 'restore'] : ['create']).includes(row.op) ||
        ((current?.op === 'delete' || current?.state === 'deleted') ? row.op !== 'restore' : row.op === 'restore')) throw Error('config_invalid');
    current = row;
  }
  if (!current || current.op === 'delete' || current.state === 'deleted') throw Error('config_invalid');
  for (const key of ['auto_start', 'stop_on_app_exit'])
    if (key in current && typeof current[key] !== 'boolean') throw Error('config_invalid');
  return current;
}

// 直接执行通常供控制脚本读取监听/生命周期；显式 --route 分支还会返回 placeholder。
if (process.argv[1] && import.meta.url === pathToFileURL(process.argv[1]).href) {
  try {
    const config = resolveGatewayPaths(loadGatewayConfig(process.argv[2]),process.argv[2]);
    if (typeof config.listen !== 'string' || !/^127\.0\.0\.1:[0-9]{1,5}$/.test(config.listen)) throw Error('config_invalid');
    const port = Number(config.listen.slice(10));
    if (port < 1 || port > 65535) throw Error('config_invalid');
    const view = {ok: true, listen: config.listen, auto_start: config.auto_start ?? false, stop_on_app_exit: config.stop_on_app_exit ?? true};
// 适配配置生成器时只允许唯一且 enforce_auth=true 的路由；placeholder 是敏感配置，不应打印到日志。
    if (process.argv[3] === '--route') {
      const matches = config.routes?.filter(route => route.prefix === process.argv[4]);
      if (matches?.length !== 1 || matches[0].enforce_auth !== true || typeof matches[0].placeholder !== 'string' || !matches[0].placeholder) throw Error('config_invalid');
      view.route = {prefix: matches[0].prefix, placeholder: matches[0].placeholder};
      if (matches[0].subject_id !== undefined) {
        if (typeof matches[0].subject_id !== 'string' || !matches[0].subject_id) throw Error('config_invalid');
        view.route.subject_id = matches[0].subject_id;
      }
      if (typeof config.folder !== 'string' || !config.folder) throw Error('config_invalid');
      view.folder = config.folder;
    }
    console.log(JSON.stringify(view));
  } catch {
    console.log(JSON.stringify({ok: false, code: 'config_invalid'}));
    process.exitCode = 2;
  }
}
