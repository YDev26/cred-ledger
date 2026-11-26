// 集中修复反例：资源上限、子进程等待、Bearer 默认值、畸形 Host 与累计响应限制。
// 纯阶段使用注入结果；HTTP 部分只启动本测试拥有的回环服务与临时 Node 配置，不访问 provider。
import assert from 'node:assert/strict';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import http from 'node:http';
import {spawn} from 'node:child_process';
import {fileURLToPath} from 'node:url';
import {createAuthorizationStages} from '../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs';
import {prepareUpstream} from '../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayPreparation.mjs';

const route={prefix:'/test',mode:'direct',service_id:'service',credential_id:'key',placeholder:'synthetic',
  enforce_auth:true,subject_id:'ai',binding_id:'binding',run_id:'run',node:'device'};
const originalBinding={ai_id:'ai',device_id:'device',run_id:'run',scope:'placed',profile:'use_only',
  operation_ids:['http.request'],expires_at:'2099-01-01T00:00:00Z'};
let binding=originalBinding, calls=[], denial, failGrant=false;
const authorize=createAuthorizationStages('synthetic',process.execPath,'synthetic','authority',1,
  ()=>binding,()=>({}),()=>({allowed_devices:['device'],capabilities:['proxy_exec']}),()=>{},
  (_res,status,body)=>{denial={status,...body};},(_exe,args,options)=>{
    calls.push({operation:args[0],options});
    assert.equal(options.windowsHide,true);
    assert.ok(options.timeout>0 && options.timeout<=10000,'every authorization subprocess has a bounded wait');
    if(args[0]==='placement-check')return {status:0,stdout:'{"allowed":true,"enforce":true}'};
    if(failGrant)return {error:Object.assign(new Error('synthetic timeout'),{code:'ETIMEDOUT'}),status:null,stdout:'{"allow":true}'};
    return {status:0,stdout:'{"allow":true}'};
  });
const check=()=>{calls=[];denial=undefined;return authorize({},route,{rev:1},'model','POST',new URL('http://localhost/test'),0);};
for(const resources of [undefined,[],['key']]){
  binding={...originalBinding,...(resources===undefined?{}:{resource_ids:resources})};
  assert.equal(check(),true,'placed accepts omitted/empty upper bound or included resource');
  assert.deepEqual(calls.map(call=>call.operation),['placement-check','grant-check']);
}
for(const resources of [['other'],['*'],[''],['key','key'],['key',1],null,'key']){
  binding={...originalBinding,resource_ids:resources};
  assert.equal(check(),false);assert.equal(denial.error,'binding_resource');assert.deepEqual(calls,[],'resource rejection precedes subprocesses');
}
binding={...originalBinding,scope:'explicit',resource_ids:[]};assert.equal(check(),false);
binding=originalBinding;failGrant=true;assert.equal(check(),false);assert.equal(denial.code,'grant_spawn');
assert.equal(denial.status,403);failGrant=false;assert.equal(check(),true,'timeout does not grant or poison the next request');

const service={network:{endpoints:[{id:'endpoint',kind:'url',url:'https://example.invalid/v1'}]}};
for(const [scheme,expected] of [[undefined,'Bearer secret'],['','secret'],['Custom','Custom secret']]){
  const auth={model:'bearer',...(scheme===undefined?{}:{scheme})};
  const built=prepareUpstream({headers:{}},{},route,'/responses',new URL('http://localhost/test'),service,
    {secret:'secret'},{endpoint_id:'endpoint',allowed_path_prefixes:['/v1/responses'],auth},Buffer.from('{}'),()=>assert.fail('valid request'));
  assert.equal(built.headers.Authorization,expected);
}

const root=fs.mkdtempSync(path.join(os.tmpdir(),'cred-gateway-regressions-'));
const gateway=fileURLToPath(new URL('../../src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs',import.meta.url));
let child, output='ok', hits=0;
const upstream=http.createServer((req,res)=>{++hits;req.resume();req.on('end',()=>{
  res.writeHead(200,{'Content-Type':'text/plain'});res.write(output.slice(0,4));
  setTimeout(()=>res.end(output.slice(4)),10);
});});
const listen=server=>new Promise((resolve,reject)=>{server.once('error',reject);server.listen(0,'127.0.0.1',()=>resolve(server.address().port));});
const close=server=>new Promise(resolve=>server.close(resolve));
const write=(file,value)=>fs.writeFileSync(path.join(root,file),JSON.stringify(value)+'\n');
try{
  const upstreamPort=await listen(upstream),reservation=http.createServer(),port=await listen(reservation);await close(reservation);
  fs.writeFileSync(path.join(root,'folder-contract.jsonl'),[
    {v:1,kind:'folder-contract',file:'services.jsonl',identity:'service',key_fields:['id']},
    {v:1,kind:'folder-contract',file:'credentials.jsonl',identity:'credential',key_fields:['id']}
  ].map(value=>JSON.stringify(value)).join('\n')+'\n');
  write('credentials.jsonl',{id:'key',service_id:'service',state:'active',rev:1});
  const updateCap=cap=>write('services.jsonl',{id:'service',state:'active',rev:1,
    api:{allowed_methods:['POST'],max_response_bytes:cap,timeout_seconds:2}});
  updateCap(8);
  write('gateway.jsonl',{v:3,id:'gateway',rev:1,op:'create',updated_ts:'2026-11-26T00:00:00Z',
    folder:root,listen:`127.0.0.1:${port}`,audit:path.join(root,'audit.log'),routes:[{...route,enforce_auth:false,
      mode:'proxy',upstream:`http://127.0.0.1:${upstreamPort}`,upstream_placeholder:'synthetic'}]});
  child=spawn(process.execPath,[gateway,'--config',path.join(root,'gateway.jsonl')],{windowsHide:true,stdio:['ignore','pipe','pipe']});
  let errors='';child.stderr.on('data',chunk=>{errors+=chunk;});
  await new Promise((resolve,reject)=>{const timer=setTimeout(()=>reject(new Error('gateway_start_timeout')),5000);
    child.once('error',error=>{clearTimeout(timer);reject(error);});
    child.once('exit',()=>{clearTimeout(timer);reject(new Error('gateway_exit_before_ready'));});
    child.stdout.on('data',chunk=>{if(chunk.toString().includes('listening')){clearTimeout(timer);resolve();}});
  });
  const request=(host='127.0.0.1')=>new Promise((resolve,reject)=>{
    const req=http.request({hostname:'127.0.0.1',port,path:'/test',method:'POST',
      headers:{Host:host,Authorization:'Bearer synthetic','Content-Type':'application/json'}},res=>{
      let body='';res.on('data',chunk=>{body+=chunk;});res.on('error',reject);
      res.on('end',()=>resolve({status:res.statusCode,body}));
    });req.on('error',reject);req.setTimeout(3000,()=>req.destroy(new Error('request_timeout')));req.end('{}');
  });
  assert.deepEqual(await request(),{status:200,body:'ok'});
  const before=hits;
  for(const host of ['[',']','localhost:bad']){
    const denied=await request(host);assert.equal(denied.status,400);
    assert.equal(JSON.parse(denied.body).code,'request_host_invalid');
  }
  assert.equal(hits,before,'bad Host never reaches the upstream');
  assert.deepEqual(await request(),{status:200,body:'ok'});assert.equal(child.exitCode,null,'Host rejection keeps listener alive');
  output='12345678';assert.deepEqual(await request(),{status:200,body:output},'exact response limit is complete');
  output='123456789';await assert.rejects(request(),/aborted|reset|socket hang up/i,'over-limit response cannot appear complete');
  const events=fs.readFileSync(path.join(root,'audit.log'),'utf8').trim().split('\n').map(line=>JSON.parse(line));
  assert.ok(events.some(event=>event.result==='error'&&event.note==='response_too_large'&&event.bytes<=8));
  output='ok';assert.deepEqual(await request(),{status:200,body:'ok'},'overflow does not stop listener');
  assert.ok(!errors.includes('Unhandled'),'no unhandled Host rejection');
  console.log('PASS gateway regressions: placed bounds, timeout denial, Bearer defaults, bad Host survival, exact/overflow response limits');
}finally{
  if(child&&child.exitCode===null){const exited=new Promise(resolve=>child.once('exit',resolve));child.kill();await exited;}
  if(upstream.listening)await close(upstream);
  fs.rmSync(root,{recursive:true,force:true});
}
