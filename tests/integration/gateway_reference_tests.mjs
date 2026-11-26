// model-service 引用路由的真实 Node 管线集成，合成目录/授权/凭证与回环上游均由测试拥有。
// HTTPS 通过仅测试预载转向本地 HTTP，因此验证请求内容、授权、变更拒绝和脱敏，不验证真实 TLS。
// 先用 secret getter 证明引用解析不提前提取秘密，再启动子进程验证两条前缀与目录模型/URL。
// 异步上传期间改目录必须 fail closed 且上游 hits 不增；finally 终止子进程、关服务器并清理目录。
// 全部使用合成目录与回环上游；测试预载替换 HTTPS 套接字，不验证真实 TLS。
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import http from 'node:http';
import assert from 'node:assert/strict';
import {spawn,spawnSync} from 'node:child_process';
import {fileURLToPath, pathToFileURL} from 'node:url';
import {writeGatewayContracts} from '../fixtures/gateway_synthetic_ledger.mjs';
import {resolveReferenceRoute, referenceRouteValid} from '../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayReferences.mjs';

const repo=fileURLToPath(new URL('../../',import.meta.url));
const cred=path.resolve(process.argv[2]||path.join(repo,'build/vs/bin/Debug/cred.exe'));
const root=fs.mkdtempSync(path.join(os.tmpdir(),'cred-reference-'));
const marker='SYNTHETIC-REFERENCE-KEY-9137';
const route={prefix:'/models/first',model_service_id:'catalog',placeholder:'local-test',mode:'direct',enforce_auth:true,
  subject_id:'ai',binding_id:'binding',run_id:'run',node:'device'};
const catalog={id:'catalog',state:'active',rev:1,request_profile:'json-model',model_id:'test-model',
  api_base_url:'https://synthetic.invalid/catalog/v1',credential_id:'key'};
const credential={id:'key',rev:1,state:'active',service_id:'provider',secret:marker};
const service={id:'provider',state:'active',rev:1,api:{allowed_methods:['POST'],allowed_path_prefixes:['/catalog/v1'],
  max_request_bytes:4096,timeout_seconds:3,auth:{model:'bearer',scheme:'Bearer'}}};
const identity={id:'ai',state:'active',allowed_devices:['device'],capabilities:['proxy_exec']};
const binding={id:'binding',state:'active',ai_id:'ai',device_id:'device',run_id:'run',profile:'use_only',scope:'explicit',
  resource_ids:['key'],operation_ids:['http.request'],expires_at:'2099-01-01T00:00:00Z',models:['test-model']};
const grant={schema_version:1,event_id:'event',id:'grant',rev:1,prev_event_id:null,op:'issue',authority_id:'taishi',authority_epoch:1,
  subject_type:'ai',subject_id:'ai',run_id:'run',execution_node_id:'device',resource_type:'credential',resource_id:'key',actions:['proxy_exec'],
  constraints:{operation_ids:['http.request'],models:['test-model'],resource_revision:'1'},issued_by:{subject_type:'human',subject_id:'owner'},
  issued_at:'2026-01-01T00:00:00Z',not_before:'2026-01-01T00:00:00Z',expires_at:'2099-01-01T00:00:00Z',state:'active',reason:'synthetic'};
const write=(file,value)=>fs.writeFileSync(path.join(root,file),JSON.stringify(value)+'\n');
// 每个反例恢复同一有效基线并清除重复文件，让错误只来自本组变异。
const reset=()=>{
  writeGatewayContracts(root);fs.appendFileSync(path.join(root,'folder-contract.jsonl'),JSON.stringify({v:1,kind:'folder-contract',
    file:'models*.jsonl',label:'Models',identity:'model-service',key_fields:['id']})+'\n');
  write('models.jsonl',catalog);write('credentials.jsonl',credential);write('services.jsonl',service);
  write('ai-identities.jsonl',identity);write('ai-bindings.jsonl',binding);write('devices.jsonl',{id:'device',state:'active'});
  write('placements.jsonl',{id:'placement',credential_id:'key',device_id:'device',state:'present',rev:1});write('grants.jsonl',grant);
  for(const file of ['models-duplicate.jsonl','keys-duplicate.jsonl'])fs.rmSync(path.join(root,file),{force:true});
};
let child,hits=0,logs='',observed=[];
const listen=server=>new Promise((resolve,reject)=>{server.once('error',reject);server.listen(0,'127.0.0.1',()=>resolve(server.address().port));});
const close=server=>new Promise(resolve=>server.close(resolve));
const upstream=http.createServer((req,res)=>{
  ++hits;const chunks=[];req.on('data',chunk=>chunks.push(chunk));req.on('end',()=>{
    observed.push({path:req.url,auth:req.headers.authorization,body:Buffer.concat(chunks).toString()});
    res.writeHead(200,{'Content-Type':'text/event-stream'});res.write('data: '+marker.slice(0,9));
    setImmediate(()=>res.end(marker.slice(9)+'\n\n'));
  });
});
try{
  // 解析过程禁止读取秘密；默认字段、模式与双重来源都不能悄悄接受。
// getter 只测试“主动读取 secret 属性”，不代表返回的真实 credential 记录天然不含秘密。
  const noSecret={...credential};Object.defineProperty(noSecret,'secret',{get(){throw Error('secret_read_before_authorization');}});
  const load=(entity)=>({'model-service':catalog,credential:noSecret,service}[entity]);
  assert.equal(resolveReferenceRoute(route,load).endpoint,catalog.api_base_url);
  for(const changed of [{credential_id:'key'},{service_id:'provider'},{mode:'proxy'},{enforce_auth:false},{model_service_id:''}])
    assert.equal(referenceRouteValid({...route,...changed}),false);
  assert.equal(resolveReferenceRoute(route,entity=>entity==='model-service'?{...catalog,request_profile:'anthropic-convert'}:load(entity)).code,'model_service_profile_unsupported');
  assert.equal(resolveReferenceRoute(route,entity=>entity==='model-service'?{...catalog,model_id:'<set-actual-model-id>'}:load(entity)).code,'model_service_model_unconfigured');
  for(const api_base_url of ['http://synthetic.invalid','https://user@synthetic.invalid','https://synthetic.invalid/?key=x','https://synthetic.invalid/#fragment'])
    assert.equal(resolveReferenceRoute(route,entity=>entity==='model-service'?{...catalog,api_base_url}:load(entity)).code,'model_service_endpoint_invalid');
  const upstreamPort=await listen(upstream),reservation=http.createServer(),port=await listen(reservation);await close(reservation);
  reset();fs.mkdirSync(path.join(root,'configuration'));
  const placement=spawnSync(cred,['placement-check','--folder',root,'--credential','key','--machine','device','--json'],{encoding:'utf8',windowsHide:true});
  assert.equal(placement.status,0,'fixture placement: '+placement.stdout+placement.stderr);
  write('configuration/proxy.jsonl',{v:3,id:'proxy',rev:1,op:'create',updated_ts:'2026-11-20T00:00:00Z',folder:root,cred,
    grants:path.join(root,'grants.jsonl'),audit:path.join(root,'audit/requests.jsonl'),listen:`127.0.0.1:${port}`,
    routes:[route,{...route,prefix:'/models/second'}]});
// --import 限定测试预载到该子进程，生产网关本身没有关闭 TLS 校验的开关。
  child=spawn(process.execPath,['--import',pathToFileURL(path.join(repo,'tests/fixtures/gateway_loopback_transport.mjs')).href,
    path.join(repo,'src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs'),'--config',path.join(root,'configuration/proxy.jsonl')],
    {windowsHide:true,env:{...process.env,CRED_TEST_UPSTREAM:`http://127.0.0.1:${upstreamPort}`},stdio:['ignore','pipe','pipe']});
  await new Promise((resolve,reject)=>{
    const timer=setTimeout(()=>reject(Error('gateway_start_timeout')),5000);
    child.once('error',error=>{clearTimeout(timer);reject(error);});child.once('exit',()=>{clearTimeout(timer);reject(Error('gateway_exited: '+logs));});
    child.stdout.on('data',data=>{logs+=data;if(logs.includes('listening')){clearTimeout(timer);resolve();}});child.stderr.on('data',data=>{logs+=data;});
  });
  const request=(options={})=>new Promise((resolve,reject)=>{
    const body=JSON.stringify({model:options.model||'test-model',messages:[]});
    const req=http.request({hostname:'127.0.0.1',port,path:(options.prefix||route.prefix)+(options.suffix||'/chat/completions'),method:'POST',
      headers:{Authorization:'Bearer local-test','Content-Type':'application/json','Content-Length':Buffer.byteLength(body)}},res=>{
        const chunks=[];res.on('data',chunk=>chunks.push(chunk));res.on('end',()=>resolve({status:res.statusCode,body:Buffer.concat(chunks).toString()}));
      });
    req.setTimeout(5000,()=>req.destroy(Error('request_timeout')));req.on('error',reject);
// 拆分请求体并延后结束，让生产 await readBody 期间发生目录变更，验证后续事实重查。
    if(options.mutate){req.write(body.slice(0,8));setTimeout(()=>{options.mutate();req.end(body.slice(8));},100);}else req.end(body);
  });
  for(const prefix of [route.prefix,'/models/second']){
    const response=await request({prefix});assert.equal(response.status,200,response.body);
    assert.equal(response.body,'data: [redacted]\n\n');
  }
  assert.deepEqual(observed[0],{path:'/catalog/v1/chat/completions',auth:'Bearer '+marker,body:JSON.stringify({model:'test-model',messages:[]})});
// 拒绝不仅要看 status/code，还要上游调用数保持不变且返回体没有秘密哨兵。
  const deny=async(mutate,status,code,options={})=>{
    reset();mutate();const before=hits,response=await request(options);assert.equal(response.status,status,response.body);
    if(code)assert.equal(JSON.parse(response.body).code,code,response.body);assert.equal(hits,before,'denial sent upstream');
    assert(!response.body.includes(marker));
  };
  await deny(()=>{},403,'model_service_model',{model:'other-model'});
  await deny(()=>write('models.jsonl',{...catalog,state:'draft'}),503,'model_service_unavailable');
  await deny(()=>write('models.jsonl',{...catalog,op:'delete',deleted:true}),503,'model_service_unavailable');
  await deny(()=>write('models-duplicate.jsonl',{...catalog,state:'retired'}),503,'model_service_unavailable');
  await deny(()=>write('models.jsonl',{...catalog,credential_id:''}),503,'model_service_credential_required');
  await deny(()=>write('models.jsonl',{...catalog,credential_id:'missing'}),503,'model_service_unavailable');
  await deny(()=>write('credentials.jsonl',{...credential,state:'disabled'}),503,'model_service_unavailable');
  await deny(()=>write('credentials.jsonl',{...credential,deleted:true,op:'delete'}),503,'model_service_unavailable');
  await deny(()=>{
    fs.appendFileSync(path.join(root,'folder-contract.jsonl'),JSON.stringify({v:1,kind:'folder-contract',file:'keys-duplicate.jsonl',label:'Duplicate keys',identity:'credential',key_fields:['id']})+'\n');
    write('keys-duplicate.jsonl',{...credential,state:'disabled'});
  },503,'model_service_unavailable');
  await deny(()=>fs.appendFileSync(path.join(root,'models.jsonl'),'{broken\n'),503,'model_service_unavailable');
  await deny(()=>write('services.jsonl',{...service,api:{...service.api,allowed_path_prefixes:['/other']}}),403);
  await deny(()=>write('grants.jsonl',{...grant,constraints:{...grant.constraints,models:['other']}}),403);
  await deny(()=>write('credentials.jsonl',{...credential,rev:2}),403);
  await deny(()=>{},503,'model_service_changed',{mutate:()=>write('models.jsonl',{...catalog,api_base_url:'https://synthetic.invalid/changed'})});
  await deny(()=>{},503,'model_service_changed',{mutate:()=>write('credentials.jsonl',{...credential,rev:2})});
  assert(!logs.includes(marker));assert(!fs.readFileSync(path.join(root,'audit/requests.jsonl'),'utf8').includes(marker));
  console.log('reference gateway PASS: real Node pipeline, two routes, catalog URL/model/key, authorization, mutation, missing/deleted/ambiguous refs, stream redaction; synthetic loopback transport, TLS unverified');
}finally{
  if(child&&child.exitCode===null){const ended=new Promise(resolve=>child.once('exit',resolve));child.kill();await ended;}
  await close(upstream);fs.rmSync(root,{recursive:true,force:true});
}
