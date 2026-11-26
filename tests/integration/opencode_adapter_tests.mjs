// OpenCode 配置适配器的临时文件集成：预览零写入、显式确认、CAS、备份和无关设置保留。
// 使用虚构路由和占位令牌，不运行 OpenCode、网关或供应商请求。
// Windows 分支真实读取本测试配置及备份 DACL，验证原访问规则/继承保护在替换中保持。
// finally 删除独占临时目录；DACL 结论仅限夹具文件，不能当作真实用户 home 权限审计。
import assert from 'node:assert/strict';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import {spawnSync} from 'node:child_process';
import { preview,apply } from '../../scripts/setup/configure-opencode.mjs';
const root=fs.mkdtempSync(path.join(os.tmpdir(),'cred-opencode-test-'));
try{
  const config=path.join(root,'proxy.jsonl');
  fs.writeFileSync(config,JSON.stringify({v:3,id:'proxy-synthetic',rev:1,op:'create',updated_ts:'2026-01-01T00:00:00Z',
    listen:'127.0.0.1:45991',folder:root,routes:[{prefix:'/synthetic/opencode/v1',enforce_auth:true,placeholder:'SYNTHETIC-LOCAL'}]})+'\n');
  const connection={config,prefix:'/synthetic/opencode/v1'};
  const target=path.join(root,'opencode.json'),draft=preview(target,'demo-model',connection);
  assert.equal(draft.expected,'absent');assert(!fs.existsSync(target));
  assert.equal(draft.provider.options.apiKey,'SYNTHETIC-LOCAL');
  assert.equal(draft.provider.options.baseURL,'http://127.0.0.1:45991/synthetic/opencode/v1');
  assert.equal(draft.provider.npm,'@ai-sdk/openai-compatible');assert(draft.provider.models['demo-model']);
  assert.equal(preview(target,'demo-model',{...connection,port:45992}).provider.options.baseURL,'http://127.0.0.1:45992/synthetic/opencode/v1');
  assert.throws(()=>preview(target,'demo-model'),/invalid_arguments/);
  assert.throws(()=>preview(target,'demo-model',{...connection,prefix:'/missing'}),/config_invalid/);
// 没有明确确认不得写，且同一 absent 预期不能在文件已存在后重复应用。
  assert.throws(()=>apply(draft,'absent',false));
  apply(draft,'absent',true);
  assert.throws(()=>apply(draft,'absent',true),/config_conflict/);
  const otherPlaceholder='SYNTHETIC-OTHER';
  let value=JSON.parse(fs.readFileSync(target));value.theme='system';value.provider.other={options:{apiKey:otherPlaceholder}};
  fs.writeFileSync(target,JSON.stringify(value));
  let originalAcl;
// PowerShell 只读夹具的 DACL，路径通过 stdin 传递；这里不修改系统目录权限。
  const acl=target=> {
    const command='[Console]::InputEncoding=[Text.UTF8Encoding]::new($false); $p=[Console]::In.ReadToEnd(); '+
      '$s=[IO.File]::GetAccessControl($p,[Security.AccessControl.AccessControlSections]::Access); '+
      '[pscustomobject]@{protected=$s.AreAccessRulesProtected; rules=@($s.GetAccessRules($true,$true,[Security.Principal.SecurityIdentifier]) | '+
      'ForEach-Object { $_.IdentityReference.Value+":"+$_.FileSystemRights+":"+$_.AccessControlType+":"+$_.IsInherited+":"+$_.InheritanceFlags+":"+$_.PropagationFlags })} | ConvertTo-Json -Compress';
    const result=spawnSync('powershell.exe',['-NoProfile','-NonInteractive','-Command',command],{input:target,encoding:'utf8',windowsHide:true});
    assert.equal(result.status,0,'synthetic ACL inspection');return JSON.parse(result.stdout);
  };
  if(process.platform==='win32')originalAcl=acl(target);
  const update=preview(target,'demo-model',connection),result=apply(update,update.expected,true);
  assert.deepEqual(JSON.parse(fs.readFileSync(result.backup)),value);
  if(process.platform==='win32') {
    assert.deepEqual(acl(target),originalAcl,'Atomic replacement must preserve DACL rules and inheritance protection');
    assert.deepEqual(acl(result.backup),originalAcl,'Backup must preserve original DACL rules and inheritance protection');
    assert(originalAcl.protected,'New config must disable broad inherited access');
  }
// 制造锁文件后必须 lock_busy，原文件字节保持；清锁后再检查其他 provider 没被覆盖或泄漏。
  const lockedDraft=preview(target,'demo-model',connection);fs.writeFileSync(target+'.cred-ledger.lock','synthetic lock');
  const beforeLocked=fs.readFileSync(target);
  assert.throws(()=>apply(lockedDraft,lockedDraft.expected,true),/lock_busy/);
  assert.deepEqual(fs.readFileSync(target),beforeLocked,'Blocked transaction must preserve original');
  fs.rmSync(target+'.cred-ledger.lock');
  value=JSON.parse(fs.readFileSync(target));assert.equal(value.theme,'system');assert.equal(value.provider.other.options.apiKey,'SYNTHETIC-OTHER');
  assert(!JSON.stringify(update.provider).includes('SYNTHETIC-OTHER'));
  fs.writeFileSync(target,'bad json');assert.throws(()=>preview(target,'demo-model',connection),/config_invalid/);
  assert.throws(()=>preview(target,'model\nkey',connection),/invalid_arguments/);
// 样例路由/身份/binding/run 关联需自洽，但这些静态检查不证明实际上游支持该模型。
  const spec=JSON.parse(fs.readFileSync(new URL('../../examples/opencode-draft.json',import.meta.url)));
  assert.equal(spec.route.subject_id,spec.identity.id);assert.equal(spec.route.binding_id,spec.binding.id);
  assert.equal(spec.route.run_id,spec.binding.run_id);assert(spec.route.enforce_auth);
  console.log('opencode adapter: preview, placeholder schema, confirmation, CAS, backup, settings and DACL preservation PASS');
}finally{fs.rmSync(root,{recursive:true,force:true});}
