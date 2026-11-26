// 可复用的 Node direct 路由安全集成矩阵，使用真实网关子进程、CLI、临时目录和回环上游。
// HTTPS 经测试预载转向 HTTP，验证 secret 注入/跨块脱敏/拒绝不发送，不证明供应商 TLS 可用。
// H1-H4 覆盖响应/目标/active/期限，M1-M3 覆盖 binding/placement、当前修订及模型审计边界。
// 每个反例 reset 有效基线；finally 等待子进程退出、关服务器并删除独占目录。
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import http from 'node:http';
import net from 'node:net';
import {spawn} from 'node:child_process';
import {pathToFileURL} from 'node:url';
import assert from 'node:assert/strict';
import {responseRedactor} from '../../src/pipeline/L3_3-Proxy/L4_3_2-GatewayResponseRedactor.mjs';
import {writeGatewayContracts} from './gateway_synthetic_ledger.mjs';
// repo/credExe 指向待验证实现；调用者不得传真实凭证目录，函数自行创建虚构资料。
export async function testGatewaySecurity(repo,credExe){
  // 遍历每个字节分割点，包含 UTF-8 边界、模式前缀重叠与 EOF 尾部，非秘密字节应完整保留。
  for(const [input,patterns,expected] of [
    ['凭证: abcdef / abc / tail',['abc','abcdef'],'凭证: [redacted] / [redacted] / tail'],
    ['x1234123412',['1234'],'x[redacted][redacted]12'],
    ['未限制 - 保留',['absent'],'未限制 - 保留'],['plain',[],'plain']]) {
    const bytes=Buffer.from(input);
    for(let split=0;split<=bytes.length;++split) {
      const redact=responseRedactor(patterns);
      assert.equal(Buffer.concat([redact(bytes.subarray(0,split)),redact(bytes.subarray(split)),redact(Buffer.alloc(0),true)]).toString(),expected);
    }
  }
  const root=fs.mkdtempSync(path.join(os.tmpdir(),'cred-gateway-security-'));
  fs.mkdirSync(path.join(root,'configuration'));
  const marker='SYNTHETIC-ECHO-9137+/=',basic=Buffer.from('demo:'+marker).toString('base64'),encoded=encodeURIComponent(marker);
  const write=(file,obj)=>fs.writeFileSync(path.join(root,file),JSON.stringify(obj)+'\n');
  let hits=0,authModel='bearer',upstreamStatus=200,child,logs='';const failures=[];
  const check=(value,label)=>{if(!value)failures.push(label);};
  const listen=server=>new Promise((resolve,reject)=>{server.once('error',reject);server.listen(0,'127.0.0.1',()=>resolve(server.address().port));});
// 上游主动回显已注入的合成秘密并逐字节发送，放大跨块脱敏和响应头过滤缺陷。
  const upstream=http.createServer((req,res)=>{
    ++hits;req.resume();req.on('end',()=>{
      const token=authModel==='basic'?basic:authModel==='query'?encoded:marker;
      const injected=authModel==='query'?new URL(req.url,'http://local').searchParams.get('key'):
        authModel==='header'?req.headers['x-api-key']:req.headers.authorization;
      check(injected===(authModel==='basic'?'Basic '+basic:authModel==='bearer'?'Bearer '+marker:marker),'direct injection '+authModel);
      res.writeHead(upstreamStatus,{'Content-Type':'text/event-stream; reflected='+token,'Set-Cookie':'synthetic-cookie'});
      const response=Buffer.from('data: '+token+' | '+marker+'\n\n');let i=0;
      const emit=()=>{if(i===response.length){res.end();return;}res.write(response.subarray(i,i+1));++i;setImmediate(emit);};emit();
    });
  });
  const identity={id:'ai-opencode',state:'active',allowed_devices:['demo-node'],capabilities:['proxy_exec']};
  const binding={id:'bind-opencode',state:'active',ai_id:identity.id,device_id:'demo-node',run_id:'demo-run',
    profile:'use_only',scope:'explicit',resource_ids:['demo-key'],operation_ids:['http.request'],expires_at:'2099-01-01T00:00:00Z'};
  const credential={id:'demo-key',state:'active',rev:1,service_id:'demo-service',username:'demo',secret:marker};
  const device={id:'demo-node',state:'active'};
  const service=()=>({id:'demo-service',state:'active',network:{endpoints:[{id:'api',kind:'url',url:'https://synthetic.invalid'}]},
    api:{endpoint_id:'api',auth:{model:authModel,scheme:authModel==='bearer'?'Bearer':'',header:authModel==='header'?'x-api-key':'Authorization',query_param:'key'},
      allowed_methods:['POST'],allowed_path_prefixes:['/v1'],timeout_seconds:5}});
  const grant={schema_version:1,event_id:'e1',id:'g1',rev:1,prev_event_id:null,op:'issue',authority_id:'taishi',authority_epoch:1,
    subject_type:'ai',subject_id:identity.id,run_id:binding.run_id,execution_node_id:device.id,resource_type:'credential',resource_id:credential.id,
    actions:['proxy_exec'],constraints:{operation_ids:['http.request'],models:['demo-model'],resource_revision:'1'},
    issued_by:{subject_type:'human',subject_id:'demo-player'},issued_at:'2026-01-01T00:00:00Z',not_before:'2026-01-01T00:00:00Z',expires_at:'2099-01-01T00:00:00Z',state:'active',reason:'synthetic'};
  const placement={id:'demo-placement',credential_id:credential.id,device_id:device.id,usable_on:[device.id],backup_only:[],state:'present',rev:1};
// 复位全部实体和授权，避免一个过期或 disabled 行遮住下一项真正测试的限制。
  const reset=()=>{writeGatewayContracts(root);write('placements.jsonl',placement);write('ai-identities.jsonl',identity);write('ai-bindings.jsonl',binding);write('credentials.jsonl',credential);write('services.jsonl',service());write('devices.jsonl',device);write('grants.jsonl',grant);};
  try{
    const upstreamPort=await listen(upstream),reservation=net.createServer(),port=await listen(reservation);await new Promise(resolve=>reservation.close(resolve));reset();
    write('configuration/gateway.jsonl',{v:3,id:'security-proxy',rev:1,op:'create',updated_ts:'2026-11-20T00:00:00Z',folder:root,grants:path.join(root,'grants.jsonl'),audit:path.join(root,'audit','audit.jsonl'),cred:credExe,listen:`127.0.0.1:${port}`,
      routes:[{prefix:'/cred/opencode',service_id:service().id,credential_id:credential.id,placeholder:'cred-local-opencode',enforce_auth:true,
        subject_id:identity.id,binding_id:binding.id,run_id:binding.run_id,node:device.id,mode:'direct',resource_revision:'1'}]});
    child=spawn(process.execPath,['--import',pathToFileURL(path.join(repo,'tests/fixtures/gateway_loopback_transport.mjs')).href,path.join(repo,'src/pipeline/L3_3-Proxy/L4_3_2-Gateway.mjs'),'--config',path.join(root,'configuration/gateway.jsonl')],
      {windowsHide:true,env:{...process.env,CRED_TEST_UPSTREAM:`http://127.0.0.1:${upstreamPort}`},stdio:['ignore','pipe','pipe']});
    await new Promise((resolve,reject)=>{const timer=setTimeout(()=>reject(Error('test_start_timeout')),5000);
      child.once('error',reject);child.once('exit',()=>{clearTimeout(timer);reject(Error('test_gateway_exit'));});
      child.stdout.on('data',data=>{logs+=data.toString();if(logs.includes('listening')){clearTimeout(timer);resolve();}});child.stderr.on('data',data=>{logs+=data.toString();});});
    // 原始 http.request 保留编码穿越样本，避免 fetch/URL 提前规范化后根本没有测试到攻击输入。
    const request=(suffix='/v1/chat/completions',model='demo-model')=>new Promise((resolve,reject)=>{
      const req=http.request({hostname:'127.0.0.1',port,path:'/cred/opencode'+suffix,method:'POST',headers:{Authorization:'Bearer cred-local-opencode','Content-Type':'application/json'}},res=>{
        const chunks=[];res.on('data',data=>chunks.push(data));res.on('end',()=>resolve({status:res.statusCode,headers:res.headers,body:Buffer.concat(chunks).toString('utf8')}));res.on('error',reject);});
      req.setTimeout(5000,()=>req.destroy(Error('test_request_timeout')));req.on('error',reject);req.end(JSON.stringify({model,messages:[]}));
    });
    for(const model of ['bearer','header','query','basic'])for(const status of [200,400,500]){
      authModel=model;upstreamStatus=status;reset();const response=await request();
      check(response.status===status,'direct status '+model+' '+status);
      check(![marker,basic,encoded].some(value=>response.body.includes(value))&&response.body.includes('[redacted]'),'H1 split response '+model+' '+status);
      check(response.body==='data: [redacted] | [redacted]\n\n','H1 suffix/content preserved '+model+' '+status);
      check(![marker,basic,encoded].some(value=>JSON.stringify(response.headers).includes(value)),'H1 response headers '+model+' '+status);
    }
    authModel='bearer';upstreamStatus=200;reset();
    for(const target of ['/v1/%2e%2e%2fadmin','/v1/%2Fadmin','/v1/%5cadmin','/v1/%252e%252e%252fadmin','/v1/../admin','/v1/chat/completions?unexpected=x']){
      const before=hits,response=await request(target);check(response.status>=400&&hits===before,'H2 '+target);
    }
// 每次实体失活都需 status>=400 且 hits 不变；拒绝信息正确但已发上游仍算失败。
    for(const [file,obj] of [['ai-identities.jsonl',identity],['ai-bindings.jsonl',binding],['credentials.jsonl',credential],['services.jsonl',service()],['devices.jsonl',device]]){
      for(const state of ['suspended','retired','disabled','revoked','archived','']){reset();write(file,{...obj,state});const before=hits,response=await request();check(response.status>=400&&hits===before,'H3 '+file+' '+state);}
    }
    reset();fs.rmSync(path.join(root,'devices.jsonl'));{const before=hits,response=await request();check(response.status===403&&hits===before,'H3 missing device');}
    for(const expires of [undefined,'bad-date','2099-02-30T00:00:00Z','2020-01-01T00:00:00Z']){
      reset();const changed={...binding,expires_at:expires};write('ai-bindings.jsonl',changed);const before=hits,response=await request();check(response.status===403&&hits===before&&JSON.parse(response.body).fields.includes('expires_at'),'H4 missing/invalid/expired binding');
    }
    for(const [change,field] of [[{run_id:'other-run'},'run_id'],[{execution_node_id:'other-device'},'execution_node_id'],
      [{constraints:{...grant.constraints,operation_ids:['mock.status']}},'operation_id'],
      [{constraints:{...grant.constraints,models:['other-model']}},'model'],
      [{expires_at:'2026-01-02T00:00:00Z'},'expires_at']]) {
      reset();write('grants.jsonl',{...grant,...change});const before=hits,response=await request();
      check(response.status===403&&hits===before&&JSON.parse(response.body).fields.includes(field),'denial identifies '+field);
    }
    for(const change of [{profile:'metadata_only'},{profile:'unknown'},{profile:undefined},{scope:'unknown'},{scope:undefined},
      {scope:'explicit',resource_ids:[]},{scope:'explicit',resource_ids:['other']},{models:['other-model']},
      ...['demo-model',['demo-model',42],[''],['*'],['demo-model','demo-model'],['bad\nmodel']].map(models=>({models}))]) {
      reset();write('ai-bindings.jsonl',{...binding,...change});const before=hits,response=await request();
      check(response.status===403&&hits===before,'M1 binding policy '+JSON.stringify(change));
    }
    for(const change of [{state:'missing'},{state:'retired'},{usable_on:[],device_id:'other'}]) {
      reset();write('placements.jsonl',{...placement,...change});const before=hits,response=await request();
      check(response.status===403&&hits===before,'M1 placement '+JSON.stringify(change));
    }
    reset();write('ai-bindings.jsonl',{...binding,scope:'placed'});fs.rmSync(path.join(root,'placements.jsonl'));
    {const before=hits,response=await request();check(response.status===403&&hits===before,'M1 placed requires placement');}
    // 旧路由的修订值不能覆盖当前凭证修订：应由现行 grant 再次匹配。
// 轮换后 grant 要跟随当前凭证修订，旧 route 参数不能固定住旧版本授权。
    reset();write('credentials.jsonl',{...credential,rev:2});
    {const before=hits,response=await request();check(response.status===403&&hits===before&&JSON.parse(response.body).fields.includes('resource_revision'),'M2 stale route revision');}
    write('grants.jsonl',{...grant,constraints:{...grant.constraints,resource_revision:'2'}});
    check((await request()).status===200,'M2 fresh grant after credential rotation');
    for(const model of ['x'.repeat(161),'x\ny','x\u007fy','x?key=y','x&key','*','',42]) {
      reset();const before=hits,response=await request('/v1/chat/completions',model);
      check(response.status===400&&hits===before,'M3 unsafe model rejected');
      const audit=fs.readFileSync(path.join(root,'audit','audit.jsonl'),'utf8');
      check(typeof model!=='string'||!model||!audit.includes(JSON.stringify(model).slice(1,-1)),'M3 unsafe model absent from audit');
    }
    for(const models of [undefined,[],['demo-model']]) {
      reset();write('ai-bindings.jsonl',{...binding,scope:'placed',models});check((await request()).status===200,'M1 valid placed/models');
    }
    // placed 的非空清单仍是上限，不能因设备上存在另一个 placement 就扩大 binding。
    for(const resources of [['other-key'],['*'],[''],['demo-key','demo-key'],['demo-key',1],null,'demo-key']) {
      reset();write('ai-bindings.jsonl',{...binding,scope:'placed',resource_ids:resources});
      const before=hits,response=await request();
      check(response.status===403&&hits===before,'F08 placed resource upper bound '+JSON.stringify(resources));
    }
    for(const resources of [undefined,[],['demo-key']]) {
      reset();write('ai-bindings.jsonl',{...binding,scope:'placed',resource_ids:resources});
      check((await request()).status===200,'F08 valid placed resource upper bound');
    }
    for(const profile of ['full','manage','use_only']) {
      reset();write('ai-bindings.jsonl',{...binding,profile});check((await request()).status===200,'M1 allowed profile '+profile);
    }
    for(const rev of [undefined,0,-1,1.5,'1']) {
      reset();write('credentials.jsonl',{...credential,rev});const before=hits,response=await request();
      check(response.status===503&&hits===before,'M2 malformed credential revision');
    }
    reset();
    fs.writeFileSync(path.join(root,'placements.jsonl'),JSON.stringify(placement)+'\n'+JSON.stringify({...placement,rev:2,state:'missing'})+'\n');
    {const before=hits,response=await request();check(response.status===403&&hits===before,'M1 placement latest revision denies');}
    // 当前显式 scope 同样要求有效 placement；删除集合后预期403，不保留历史兼容旁路。
    reset();
    const contracts=fs.readFileSync(path.join(root,'folder-contract.jsonl'),'utf8').split('\n').filter(line=>line&&!line.includes('placements.jsonl'));
    fs.writeFileSync(path.join(root,'folder-contract.jsonl'),contracts.join('\n')+'\n');fs.rmSync(path.join(root,'placements.jsonl'));
    check((await request()).status===403,'M1 explicit still requires placement');
    reset();const valid=await request();check(valid.status===200,'direct valid after denials');
    const audit=fs.readFileSync(path.join(root,'audit','audit.jsonl'),'utf8');check(![marker,basic,encoded].some(value=>audit.includes(value)||logs.includes(value)),'secret absent audit/logs');
// 矩阵收集细项失败后统一报告；成功消息只在所有预期拒绝和脱敏断言完成后输出。
    if(failures.length)throw Error('Gateway security failures: '+failures.join('; '));
    console.log('Gateway H1-H4 + M1-M3: direct split/error redaction, traversal/query, active/expiry, binding profile/scope/models, placement, current revision and model audit bounds PASS');
  }finally{
    if(child&&child.exitCode===null){const done=new Promise(resolve=>child.once('exit',resolve));child.kill();await done;}
    await new Promise(resolve=>upstream.close(resolve));fs.rmSync(root,{recursive:true,force:true});
  }
}
