// OpenCode 示例配置接入真实 Node 网关的回环测试，真实 cred CLI 检查临时 placement/grant。
// proxy 模式转到本测试 HTTP 上游，不持有供应商真实密钥；不使用真实客户端 home。
// 覆盖 placeholder、身份/设备、binding/run、模型、凭证修订和 grant 过期的拒绝链。
// 关子进程/服务器后清理临时目录，再执行独立 direct 安全夹具，二者覆盖范围不混称 TLS 验证。
// 合成回环上游与临时目录；有真实本机 socket/子进程，无外网、真实业务配置或真实密钥。
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import http from 'node:http';
import net from 'node:net';
import assert from 'node:assert/strict';
import {spawn,spawnSync} from 'node:child_process';
import {fileURLToPath} from 'node:url';
import {writeGatewayContracts} from '../fixtures/gateway_synthetic_ledger.mjs';
const repo=fileURLToPath(new URL('../../',import.meta.url));
const credExe=path.resolve(process.argv[2]||path.join(repo,'build/vs/bin/Debug/cred.exe'));
const root=fs.mkdtempSync(path.join(os.tmpdir(),'cred-opencode-gateway-'));
const write=(file,value)=>fs.writeFileSync(path.join(root,file),JSON.stringify(value)+'\n');
const permissions=path.join(root,'permissions');fs.mkdirSync(permissions);
const spec=JSON.parse(fs.readFileSync(new URL('../../examples/opencode-draft.json',import.meta.url)));
const upstream=http.createServer((req,res)=>{req.resume();req.on('end',()=>{res.setHeader('Content-Type','application/json');res.end(JSON.stringify({id:'synthetic',model:'gpt-6-sol'}));});});
const listen=server=>new Promise((resolve,reject)=>{server.once('error',reject);server.listen(0,'127.0.0.1',()=>resolve(server.address().port));});
const close=server=>new Promise(resolve=>server.close(resolve));
let child;
try{
// 先创建上游和保留端口，释放保留者后启动测试网关；启动成功仍需等真实 listening 标记。
  const upstreamPort=await listen(upstream),reservation=net.createServer();
  const port=await listen(reservation);await close(reservation);
  const credential={id:spec.route.credential_id,service_id:spec.route.service_id,rev:1,state:'active'};
  write('credentials.jsonl',credential);write('services.jsonl',{id:spec.route.service_id,state:'active',api:{allowed_methods:['POST']}});
  write('ai-identities.jsonl',spec.identity);write('ai-bindings.jsonl',spec.binding);
  write('devices.jsonl',{id:spec.binding.device_id,state:'active'});
  writeGatewayContracts(root,false);
  write('placements.jsonl',{id:'demo-placement',credential_id:credential.id,device_id:spec.binding.device_id,
    usable_on:[spec.binding.device_id],backup_only:[],state:'present',rev:1});
// 固定虚构时间窗避免依赖即时授权签发；资源修订锁定到夹具 credential.rev。
  const grant={schema_version:1,event_id:'opencode-event-1',id:'opencode-grant-1',rev:1,prev_event_id:null,op:'issue',authority_id:'taishi',authority_epoch:1,
    subject_type:'ai',subject_id:spec.identity.id,run_id:spec.binding.run_id,execution_node_id:spec.binding.device_id,
    resource_type:'credential',resource_id:credential.id,actions:['proxy_exec'],
    constraints:{operation_ids:['http.request'],models:['gpt-6-sol'],resource_revision:'1'},
    issued_by:{subject_type:'human',subject_id:'demo-player'},issued_at:'2026-01-01T00:00:00Z',not_before:'2026-01-01T00:00:00Z',
    expires_at:'2099-01-01T00:00:00Z',state:'active',reason:'synthetic'};
  const writeGrant=value=>fs.writeFileSync(path.join(permissions,'device-'+Buffer.from(spec.binding.device_id,'utf8').toString('hex')+'.jsonl'),JSON.stringify(value)+'\n');
  writeGrant(grant);
  const placement=spawnSync(credExe,['placement-check','--folder',root,'--credential',credential.id,'--machine',spec.binding.device_id,'--json'],{encoding:'utf8'});
  assert.equal(placement.status,0,'synthetic placement fixture: '+placement.stderr);
  fs.mkdirSync(path.join(root,'configuration'));
  write('configuration/gateway.jsonl',{v:3,id:'opencode-proxy',rev:1,op:'create',updated_ts:'2026-11-20T00:00:00Z',folder:root,audit:path.join(root,'audit','audit.jsonl'),
    cred:credExe,listen:`127.0.0.1:${port}`,routes:[{...spec.route,mode:'proxy',upstream:`http://127.0.0.1:${upstreamPort}`} ]});
  child=spawn(process.execPath,[path.join(repo,'src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs'),'--config',path.join(root,'configuration/gateway.jsonl')],{windowsHide:true,stdio:['ignore','pipe','pipe']});
  await new Promise((resolve,reject)=>{
    const timer=setTimeout(()=>reject(Error('synthetic_gateway_start_timeout')),5000);
    child.once('error',error=>{clearTimeout(timer);reject(error);});
    child.once('exit',()=>{clearTimeout(timer);reject(Error('synthetic_gateway_exited'));});
    child.stdout.on('data',chunk=>{if(chunk.toString().includes('listening')){clearTimeout(timer);resolve();}});
    child.stderr.resume();
  });
  let rejection='';
  const request=async(model='gpt-6-sol',placeholder='cred-local-opencode')=>{
    const res=await fetch(`http://127.0.0.1:${port}/cred/opencode/v1/chat/completions`,{method:'POST',
      headers:{Authorization:`Bearer ${placeholder}`,'Content-Type':'application/json'},body:JSON.stringify({model,messages:[]}),signal:AbortSignal.timeout(5000)});
    const body=await res.json();rejection=body.code||body.error||'';return res.status;
  };
// 先有成功路径再变异各维度，避免“所有请求都被拒绝”的实现碰巧通过反例。
  const initialStatus=await request();assert.equal(initialStatus,200,rejection);assert.equal(await request('gpt-6-sol','wrong'),401);
  assert.equal(await request('denied-model'),403);
  write('ai-bindings.jsonl',{...spec.binding,run_id:'wrong'});assert.equal(await request(),403);write('ai-bindings.jsonl',spec.binding);
  write('ai-identities.jsonl',{...spec.identity,allowed_devices:[]});assert.equal(await request(),403);write('ai-identities.jsonl',spec.identity);
  write('credentials.jsonl',{...credential,rev:2});assert.equal(await request(),403);write('credentials.jsonl',credential);
  writeGrant({...grant,constraints:{...grant.constraints,models:['other-model']}});assert.equal(await request(),403);
  writeGrant({...grant,expires_at:'2026-01-02T00:00:00Z'});assert.equal(await request(),403);
  console.log('opencode gateway: placeholder, identity/device, binding/run, model, revision and expired grant PASS (synthetic loopback)');
// 先等待子进程退出再删除其目录，防止后台仍读配置或持有文件。
}finally{
  if(child && child.exitCode===null){const ended=new Promise(resolve=>child.once('exit',resolve));child.kill();await ended;}
  await close(upstream);fs.rmSync(root,{recursive:true,force:true});
}
// 独立 direct 安全矩阵另外拥有服务和凭证哨兵；它使用测试 HTTPS 预载，不访问外网。
await (await import('../fixtures/gateway_security_cases.mjs')).testGatewaySecurity(repo,credExe);
