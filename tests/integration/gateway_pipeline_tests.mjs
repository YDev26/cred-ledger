// Node 网关窄阶段契约测试：路由词法、授权拒绝顺序、proxy/direct 秘密归属和配置回放。
// 以 getter 抛错证明 proxy 分支没有碰 direct secret，用回调读取顺序证明更早拒绝不越过后续检查。
// 不启动监听器或访问上游；直接运行配置 reader 的子进程仅消费临时 JSONL。
// 末组检查契约选集合、删改/重命名后快照刷新及歧义拒绝；临时树在 finally 清理。
// 仅窄阶段与合成对象；生产调用图另外由回环专项覆盖。
import assert from 'node:assert/strict';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import {spawnSync} from 'node:child_process';
import {fileURLToPath} from 'node:url';
import {loadGatewayConfig,resolveGatewayPaths} from '../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayConfig.mjs';
import {createFolderSnapshot} from '../../src/pipeline/L3_3-Proxy/L4_3_2-GatewaySnapshot.mjs';
import {safeRequestTarget, matchRoute, parseModel} from '../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayRequest.mjs';
import {prepareUpstream} from '../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayPreparation.mjs';
import {createAuthorizationStages,decodeGrantProcessResult} from '../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayAuthorization.mjs';
const route={prefix:'/cred/test',mode:'proxy',upstream:'http://127.0.0.1:1/base',upstream_placeholder:'synthetic-placeholder',
  service_id:'synthetic-service',credential_id:'synthetic-credential',enforce_auth:true,
  subject_id:'synthetic-ai',node:'synthetic-node',run_id:'synthetic-run',allowed_models:['allowed']};
for(const target of ['/x/../y','//other','/x%2fy','/x%252ey','/x?url=https://other','/x#fragment'])assert.equal(safeRequestTarget(target),false);
assert.equal(matchRoute([route],'/cred/test-evil/responses'),null);
assert.equal(parseModel(Buffer.from('{"model":3}')),null);
// 让未授权读取立即失败，比只检查最后返回值更能捕捉秘密被提前提取的回归。
const credential={rev:1,get secret(){throw Error('proxy must not access direct secret');}};
const request={headers:{'content-type':'application/json'}};
const prepared=prepareUpstream(request,{},route,'/responses',new URL('http://local/cred/test/responses'),{},credential,{},Buffer.from('{}'),()=>assert.fail('valid proxy preparation'));
assert.equal(prepared.upstreamUrl.href,'http://127.0.0.1:1/base/responses');
assert.equal(prepared.headers.Authorization,'Bearer synthetic-placeholder');
assert.equal(prepared.directSecret,'');
let code,reads=[];
const send=(_res,status,body)=>{code={status,...body};};
let device=null;
const identity={allowed_devices:['synthetic-node'],capabilities:['proxy_exec']};
let binding={ai_id:'synthetic-ai',device_id:'synthetic-node',run_id:'wrong'};
const authorize=createAuthorizationStages('synthetic-folder','not-an-executable','synthetic-grants','synthetic',1,
  ()=>{reads.push('binding');return binding;},()=>{reads.push('device');return device;},
  ()=>{reads.push('identity');return identity;},()=>assert.fail('no grant audit before grant'),send);
const check=model=>authorize({},route,credential,model,'POST',new URL('http://local/cred/test/responses'),0);
// 路由模型先于设备，设备先于身份/binding；拒绝时 reads 必须停在对应阶段。
assert.equal(check('denied'),false);assert.deepEqual(reads,[]);assert.equal(code.code,'route_model');
assert.equal(check('allowed'),false);assert.deepEqual(reads,['device']);assert.equal(code.error,'device_inactive_or_missing');
reads=[];device={state:'active'};
assert.equal(check('allowed'),false);assert.deepEqual(reads,['device','identity','binding']);assert.equal(code.error,'binding_run');
reads=[];
assert.equal(authorize({},{...route,enforce_auth:false},credential,'','POST',new URL('http://local/'),0),true);
assert.deepEqual(reads,[]);
// 直接模式正例核对端点和认证注入，路径反例须在触碰抛错 secret 前拒绝。
const direct={...route,mode:'direct'};
const service={network:{endpoints:[{id:'synthetic-endpoint',kind:'url',url:'https://example.invalid/v1'}]}};
const api={endpoint_id:'synthetic-endpoint',allowed_path_prefixes:['/v1/responses'],auth:{model:'bearer',scheme:'Bearer'}};
const built=prepareUpstream(request,{},direct,'/responses',new URL('http://local/'),service,{secret:'test'},api,Buffer.from('{}'),send);
assert.equal(built.upstreamUrl.href,'https://example.invalid/v1/responses');
assert.equal(built.headers.Authorization,'Bearer test');
assert.equal(prepareUpstream(request,{},direct,'/other',new URL('http://local/'),service,credential,api,Buffer.from('{}'),send),undefined);
assert.equal(code.status,403);
// 临时配置按连续修订构造；检查 delete/restore 与坏历史，不通过覆盖末行绕过 replay。
const configRoot=fs.mkdtempSync(path.join(os.tmpdir(),'cred-config-jsonl-'));
try {
  const file=path.join(configRoot,'proxy.jsonl');
  const original={v:3,id:'test-proxy',rev:1,op:'create',updated_ts:'2026-11-20T00:00:00Z',listen:'127.0.0.1:4010',placeholder:'CONFIG-SECRET-SENTINEL'};
  const write=rows=>fs.writeFileSync(file,rows.map(row=>JSON.stringify(row)).join('\n')+'\n');
  const updated={...original,rev:2,op:'update',listen:'127.0.0.1:4011'};
  write([original,updated]);assert.equal(loadGatewayConfig(file).listen,updated.listen);
  const reader=fileURLToPath(new URL('../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayConfig.mjs',import.meta.url));
  let checked=spawnSync(process.execPath,[reader,file],{encoding:'utf8'});
  assert.equal(checked.status,0);assert.deepEqual(JSON.parse(checked.stdout),{ok:true,listen:updated.listen,auto_start:false,stop_on_app_exit:true});
  const relative={...updated,folder:'../credentials',grants:'../permissions',audit:'requests.log',cred:'../bin/cred.exe'};
  const resolved=resolveGatewayPaths(relative,file);
  assert.equal(resolved.folder,path.resolve(configRoot,'../credentials'));assert.equal(resolved.cred,path.resolve(configRoot,'../bin/cred.exe'));assert.equal(relative.folder,'../credentials');
  const other=path.join(configRoot,'relocated','config','proxy.jsonl');
  assert.equal(resolveGatewayPaths(relative,other).folder,path.join(configRoot,'relocated','credentials'));
  const removed={...updated,rev:3,op:'delete'};
  write([original,updated,removed]);assert.throws(()=>loadGatewayConfig(file),/config_invalid/);
  write([original,updated,removed,{...updated,rev:4,op:'restore'}]);assert.equal(loadGatewayConfig(file).rev,4);
  for(const rows of [[{listen:original.listen}], [original,{...updated,rev:3}], [original,{...updated,id:'other'}], [original,{...updated,op:'restore'}], [original,updated,removed,{...updated,rev:4}]]) {
    write(rows);assert.throws(()=>loadGatewayConfig(file),/config_invalid/);
  }
  fs.writeFileSync(file,'{CONFIG-SECRET-SENTINEL\n');checked=spawnSync(process.execPath,[reader,file],{encoding:'utf8'});
  assert.equal(checked.status,2);assert.deepEqual(JSON.parse(checked.stdout),{ok:false,code:'config_invalid'});assert.ok(!(checked.stdout+checked.stderr).includes('CONFIG-SECRET-SENTINEL'));
// 集合名称由 folder-contract 决定，不能依赖历史固定 credentials.jsonl 文件名。
  const folder=path.join(configRoot,'folder');fs.mkdirSync(folder);
  const writeRows=(name,rows)=>fs.writeFileSync(path.join(folder,name),rows.map(row=>JSON.stringify(row)).join('\n')+'\n');
  const contract=(file,identity)=>({v:1,kind:'folder-contract',file,identity,label:identity,key_fields:['id']});
  let contracts=[contract('01-accounts.jsonl','credential'),contract('02-services.jsonl','service'),contract('03-*.jsonl','ai-identity')];
  writeRows('folder-contract.jsonl',contracts);
  const account={id:'account',rev:1,state:'active',secret:'DEMO1'};
  writeRows('01-accounts.jsonl',[account]);writeRows('02-services.jsonl',[{id:'service',rev:1,state:'active'}]);
  writeRows('03-agents.jsonl',[{id:'agent',rev:1,state:'active'}]);
  const load=createFolderSnapshot(folder);
  assert.equal(load('credential','account').secret,account.secret);assert.equal(load('service','service').id,'service');
  assert.equal(load('ai-identity','agent').id,'agent');assert.equal(load('credentials.jsonl','account'),null);
  writeRows('01-accounts.jsonl',[account,{...account,rev:2,op:'delete'}]);assert.equal(load('credential','account'),null);
  writeRows('01-accounts.jsonl',[account,{...account,rev:3,op:'restore',secret:'DEMO2'}]);assert.equal(load('credential','account').secret,'DEMO2');
  writeRows('01-accounts.jsonl',[{...account,state:'disabled'}]);assert.equal(load('credential','account'),null);
  writeRows('01-accounts.jsonl',[account]);contracts.push(contract('04-other.jsonl','credential'));
// 跨集合重复 ID 即使另一行 disabled 也要拒绝，避免过滤掉坏候选后暗中选一条。
  writeRows('04-other.jsonl',[{...account,state:'disabled'}]);writeRows('folder-contract.jsonl',contracts);assert.equal(load('credential','account'),null);
  writeRows('04-other.jsonl',[]);assert.equal(load('credential','account').id,'account');
  fs.renameSync(path.join(folder,'01-accounts.jsonl'),path.join(folder,'05-renamed.jsonl'));
  contracts[0].file='05-renamed.jsonl';writeRows('folder-contract.jsonl',contracts);assert.equal(load('credential','account').id,'account');
  writeRows('03-more.jsonl',[{id:'agent',state:'active'}]);assert.equal(load('ai-identity','agent'),null);
  fs.rmSync(path.join(folder,'03-more.jsonl'));assert.equal(load('ai-identity','agent').id,'agent');
  writeRows('folder-contract.jsonl',[...contracts,contract('03-a*.jsonl','device')]);assert.equal(load('ai-identity','agent'),null);
  writeRows('folder-contract.jsonl',[contract('../outside.jsonl','credential')]);assert.equal(load('credential','account'),null);
  fs.rmSync(path.join(folder,'folder-contract.jsonl'));assert.equal(load('credential','account'),null);
} finally {fs.rmSync(configRoot,{recursive:true,force:true});}
console.log('PASS gateway stages: source isolation, early denial order, proxy/direct secret ownership, route boundaries, revisioned configuration, contract-selected snapshots');

// 两个消费者读取同一向量，但分别锁定当前语义，不伪称坏JSON/重复键已经一致。
const modelVectors=JSON.parse(fs.readFileSync(new URL('../fixtures/reuse-model-vectors.json',import.meta.url),'utf8'));
for(const vector of modelVectors)assert.equal(parseModel(Buffer.from(vector.body)),vector.nodeModel);
const decode=(status,value)=>decodeGrantProcessResult({status,stdout:JSON.stringify(value)});
assert.equal(decode(0,{allow:true}).ok,true);
for(const status of [13,2,null,undefined])assert.equal(decode(status,{allow:true}).code,'grant_process_failed');
for(const status of [0,11,13])assert.equal(decode(status,{allow:false,code:'constraint_model'}).code,'constraint_model');
for(const value of [null,[],1,{}, {allow:'true'}, {allow:1}, {allow:true,code:{}}, {allow:false,message:3}])assert.equal(decode(0,value).code,'grant_output');
assert.equal(decodeGrantProcessResult({status:0,stdout:'bad'}).code,'grant_output');
assert.equal(decodeGrantProcessResult({error:new Error('synthetic'),stdout:'{"allow":true}'}).code,'grant_spawn');
assert.deepEqual(decode(13,{allow:false,code:'constraint_model',message:'model SYNTHETIC-PRIVATE'}).fields,['model']);
console.log('PASS shared model vectors and grant process matrix');
