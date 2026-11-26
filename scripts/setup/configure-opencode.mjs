#!/usr/bin/env node
// OpenCode 配置的预览/应用适配：仅替换 cred-ledger provider，保留其他 provider 和设置。
// 默认预览返回摘要而不输出占位 token；显式 --apply、--expected、--confirm 才写文件，Windows 交给带 DACL 的专用写入器。
// Preview first. Never reads auth.json, environment keys, or ledger secrets.
import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
import { fileURLToPath } from 'node:url';
import {spawnSync} from 'node:child_process';
import {resolveProxyConnection} from './proxy-connection.mjs';
const digest = bytes => crypto.createHash('sha256').update(bytes).digest('hex');
// 预览读取目标并计算原字节 SHA256，候选只含代理地址与占位 token；不读取 auth.json、环境 API key 或账本秘密。
export function preview(target, model, connection) {
  if (typeof target !== 'string' || !path.isAbsolute(target) || typeof model !== 'string' || !/^[a-zA-Z0-9._-]{1,100}$/.test(model))
    throw Error('invalid_arguments');
  const {base_url, placeholder} = resolveProxyConnection(connection);
  const exists=fs.existsSync(target);
  if(exists && (!fs.lstatSync(target).isFile() || fs.statSync(target).size>1024*1024))throw Error('target_invalid');
  const bytes=exists?fs.readFileSync(target):Buffer.alloc(0);
  let value;
  try {value=exists?JSON.parse(bytes.toString('utf8')):{};}catch {throw Error('config_invalid');}
  if(!value || typeof value!=='object' || Array.isArray(value))throw Error('config_invalid');
  if(value.provider!==undefined && (!value.provider || typeof value.provider!=='object' || Array.isArray(value.provider)))throw Error('providers_invalid');
  const provider={npm:'@ai-sdk/openai-compatible',name:'CredLedger (local)',
    options:{baseURL:base_url,apiKey:placeholder},
    models:{[model]:{name:model}}};
  // Only the dedicated provider is replaced. Other providers/settings survive.
  value.provider={...value.provider,'cred-ledger':provider};
  return {target,expected:exists?digest(bytes):'absent',provider,content:JSON.stringify(value,null,2)+'\n'};
}
// 排他锁保护本工具并发；摘要不匹配拒绝。已存在目标保留备份，失败只清理自己的 temp/lock，不删除原目标。
// 摘要比较与替换仍有时间间隙，不能宣称对任意外部写入者具备原子 CAS。
export function apply(draft, expected, confirmed) {
  if(!confirmed || expected!==draft.expected)throw Error('confirmation_or_snapshot_required');
  fs.mkdirSync(path.dirname(draft.target),{recursive:true});
  const lock=draft.target+'.cred-ledger.lock';
  let handle;
  try {handle=fs.openSync(lock,'wx');}catch {throw Error('lock_busy');}
  const suffix=crypto.randomUUID(),temp=draft.target+'.tmp-'+suffix,backup=draft.target+'.bak-'+suffix;
  try {
    const current=fs.existsSync(draft.target)?digest(fs.readFileSync(draft.target)):'absent';
    if(current!==expected)throw Error('config_conflict');
    if(process.platform==='win32') {
      const script=fileURLToPath(new URL('./write-opencode-config.ps1',import.meta.url));
      const written=spawnSync('powershell.exe',['-NoProfile','-NonInteractive','-ExecutionPolicy','Bypass','-File',script],
        {input:JSON.stringify({target:draft.target,expected,content:draft.content}),encoding:'utf8',windowsHide:true,timeout:15000});
      if(written.error||written.status!==0) {
        const code=String(written.stderr||'').trim();
        throw Error(['target_invalid','config_conflict'].includes(code)?code:'secure_replace_failed');
      }
      try{return JSON.parse(written.stdout);}catch{throw Error('secure_replace_failed');}
    }
    // POSIX backup and replacement are owner-only before content is copied.
    if(current!=='absent') {
      const saved=fs.openSync(backup,'wx',0o600);
      try{fs.writeFileSync(saved,fs.readFileSync(draft.target));fs.fsyncSync(saved);}finally{fs.closeSync(saved);}
    }
    const output=fs.openSync(temp,'wx',0o600);
    try{fs.writeFileSync(output,draft.content);fs.fsyncSync(output);}finally{fs.closeSync(output);}
    // Same-directory rename; no truncate/delete of the original on failure.
    fs.renameSync(temp,draft.target);
    return {code:'saved',target:draft.target,backup:current==='absent'?null:backup};
  } finally {
    fs.rmSync(temp,{force:true});fs.closeSync(handle);fs.rmSync(lock,{force:true});
  }
}
if(process.argv[1] && path.resolve(process.argv[1])===fileURLToPath(import.meta.url)){
  try{
    const args=process.argv.slice(2),arg=(name,fallback)=>{const i=args.indexOf(name);return i<0?fallback:args[i+1];};
    if(!arg('--target'))throw Error('explicit_target_required');
    const target=path.resolve(arg('--target'));
    const draft=preview(target,arg('--model'),{config:arg('--proxy-config'),prefix:arg('--route-prefix'),
      port:arg('--port')===undefined?undefined:Number(arg('--port')),baseUrl:arg('--base-url'),placeholder:arg('--placeholder')});
    if(args.includes('--apply')){
      if(!args.includes('--target'))throw Error('explicit_target_required');
      console.log(JSON.stringify(apply(draft,arg('--expected',''),args.includes('--confirm')),null,2));
    }else console.log(JSON.stringify({mode:'preview',target,expected:draft.expected,provider:{...draft.provider,
      options:{baseURL:draft.provider.options.baseURL,placeholder_set:true}},
      note:'Only this provider will change. Existing settings are preserved. Apply requires --expected and --confirm.'},null,2));
  }catch(error){console.error(['invalid_arguments','target_invalid','config_invalid','providers_invalid','confirmation_or_snapshot_required','lock_busy','config_conflict','explicit_target_required'].includes(error.message)?error.message:'adapter_failed');process.exitCode=2;}
}
