// fleet-public 公开投影契约的分层测试：内存 schema/策略/字节验证与真实 CLI 失败诊断相互核对。
// 涵盖字段白名单、重复键、严格 UTF-8、摘要/新鲜度、来源归一化、失败保全和路径别名拒绝。
// 只读仓内虚构基准，再在独占临时目录变异；无网络、真实凭证或用户配置读取。
// 结构模式不承诺完整性/新鲜度；artifact 模式缺参数必须失败，不能静默降级。
import assert from 'node:assert/strict';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { spawnSync } from 'node:child_process';
import { SCHEMA, MAX_BYTES, FIELDS, parseJson, validateDocument, validatePolicy, verifyBytes, canonicalBytes, sha256, generate, writeGenerated, verifyFile, readBounded, ContractError } from '../../scripts/checks/fleet-public-contract.mjs';

const repo = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '../..');
const fixture = path.join(repo, 'tests/fixtures/fleet-public');
const modulePath = path.join(repo, 'scripts/checks/fleet-public-contract.mjs');
const base = JSON.parse(fs.readFileSync(path.join(fixture, 'fleet.synthetic.json')));
const policy = JSON.parse(fs.readFileSync(path.join(fixture, 'policy.synthetic.json')));
const opts = { source: 'credledger-synthetic-v1', generatedAtUtc: '2026-11-17T00:00:00Z' };
const marker = 'SYNTHETIC-DIAGNOSTIC-SECRET-9137';
// 运行时生成虚构 userinfo，保留拒绝用例，避免与提交钩子的凭证字面量规则混淆。
const userInfoUrl = value => {
  const url = new URL('https://example.invalid');
  url.username = 'synthetic-user'; url.password = value; return url.href;
};
const negativeDirectory = fs.mkdtempSync(path.join(os.tmpdir(), 'cred-fleet-negative-'));
const negativeFile = path.join(negativeDirectory, 'input.json');
let checks = 0, skips = [];
const results = [];
function test(name, fn) { try { fn(); } catch (e) { console.error('FAIL case_index=' + (checks + 1)); throw e; } checks++; results.push(name); }
function reject(code, fn) { assert.throws(fn, e => e instanceof ContractError && e.code === code); }
const bytes = doc => canonicalBytes(doc);
function change(fn) { const d = structuredClone(base); fn(d); return d; }
const artifact = (raw, extra = {}) => verifyBytes(raw, { artifactCheck: true, policy, expectedSha256: sha256(raw), nowUtc: '2026-11-17T00:30:00Z', ...extra });
let negativeExits = 0;
// 每个语义反例再走正式 CLI，期望固定退出1和精确 code，同时证明 stdout 不泄漏夹具路径/哨兵。
function cliReject(raw, code, extra = []) {
  fs.writeFileSync(negativeFile, raw);
  const args = ['verify', '--folder', fixture, '--public-file', negativeFile, '--artifact-check', '--expected-sha256', sha256(raw), '--policy-file', path.join(fixture, 'policy.synthetic.json'), '--now-utc', '2026-11-17T00:30:00Z', ...extra];
  const r = spawnSync(process.execPath, [modulePath, ...args], { encoding: 'utf8' });
  assert.equal(r.status, 1); assert.equal(r.stdout.trim(), 'FAIL code=' + code); assert.equal(r.stderr, '');
  assert.ok(!r.stdout.includes(marker) && !r.stdout.includes(negativeDirectory)); negativeExits++;
}
// 重算变异文档摘要，确保测试到目标 schema 错误，而不是被更早摘要不匹配挡住。
function invalid(name, code, fn) { test(name, () => { const raw = bytes(change(fn)); reject(code, () => artifact(raw)); cliReject(raw, code); }); }
test('canonical fixture and structure', () => { assert.deepEqual(validateDocument(base), base); assert.equal(base.schema, SCHEMA); assert.deepEqual(generate(fixture, opts).raw, bytes(base)); });
test('artifact baseline', () => assert.equal(artifact(bytes(base)).source, base.source));
for (const root of [null, [], true, 1, 'bad']) test('root ' + JSON.stringify(root), () => reject('invalid_type', () => artifact(bytes(root))));
for (const key of Object.keys(base)) invalid('missing top ' + key, 'field_set', d => delete d[key]);
invalid('extra top', 'field_set', d => d[marker] = 'x');
invalid('both identity spellings', 'field_set', d => d['ai-identities'] = []);
invalid('unknown schema', 'unsupported_schema', d => d.schema = marker);
for (const [collection, fields] of Object.entries(FIELDS)) {
  for (const field of fields) {
    invalid('missing ' + collection + '.' + field, 'field_set', d => delete d[collection][0][field]);
    for (const value of [null, 7, true, {}]) invalid('type ' + collection + '.' + field + ':' + JSON.stringify(value), 'invalid_type', d => d[collection][0][field] = value);
    if (['models', 'capabilities', 'allowed_devices'].includes(field)) {
      for (const value of ['bad', [null], [{}], [''], ['  ']]) invalid('array ' + collection + '.' + field + ':' + JSON.stringify(value), 'invalid_type', d => d[collection][0][field] = value);
    }
  }
  invalid('extra ' + collection, 'field_set', d => d[collection][0][marker] = marker);
  invalid('null row ' + collection, 'invalid_type', d => d[collection][0] = null);
  invalid('array shape ' + collection, 'invalid_type', d => d[collection] = {});
  invalid('duplicate id ' + collection, 'duplicate_id', d => d[collection].push(structuredClone(d[collection][0])));
  for (const value of ['', ' ', ' x', 'x ']) invalid('id ' + collection + JSON.stringify(value), 'invalid_id', d => d[collection][0].id = value);
  test('case sensitive id ' + collection, () => { const d = change(d => { const r = structuredClone(d[collection][0]); r.id = r.id.toUpperCase(); d[collection].push(r); }); artifact(bytes(d)); });
  test('empty collection ' + collection, () => artifact(bytes(change(d => d[collection] = []))));
  test('single collection ' + collection, () => artifact(bytes(change(d => d[collection] = [d[collection][0]]))));
}
for (const address of ['100.64.0.0', '100.127.255.255', '']) test('valid IP ' + address, () => artifact(bytes(change(d => d.devices[0].tailnet_ip = address))));
for (const address of ['100.63.255.255', '100.128.0.0']) invalid('outside IP ' + address, 'non_tailnet_ip', d => d.devices[0].tailnet_ip = address);
for (const address of ['100.64.999.1', '100.64.1', '100.64.1.1.2', '100.064.1.1', ' 100.64.1.1', '100.64.1.1 ', '100.64.1.1:80', '100.64.1.1/32', '::1', '100.64.1.1suffix']) invalid('invalid IP ' + address, 'invalid_ip', d => d.devices[0].tailnet_ip = address);
for (const url of ['', 'http://example.invalid', 'https://example.invalid/path', 'https://[::1]:443/path']) test('valid URL ' + url, () => artifact(bytes(change(d => d.services[0].base_url = url))));
for (const url of [userInfoUrl('synthetic-password'), 'https://example.invalid?', 'https://example.invalid?q='+marker, 'https://example.invalid#', 'https://example.invalid\\path', 'https://example.invalid/\npath', 'https://example.invalid/a b', 'https://example.invalid:0', 'https://example.invalid:65536', 'https://example.invalid:', 'https://', '/relative', 'ftp://example.invalid', 'https://-bad.invalid', 'https://127.1', 'https://0x7f000001', 'https:///example.invalid']) invalid('bad URL ' + JSON.stringify(url), 'invalid_url', d => d.services[0].base_url = url);
for (const time of ['2026-11-17T00:00:00', '2026-02-30T00:00:00Z', '2026-13-01T00:00:00Z', '2026-11-17T24:00:00Z', '2026-11-17T00:00:00.1Z']) invalid('invalid time ' + time, 'invalid_timestamp', d => d.generated_at = time);
for (const source of ['', '/path', 'x/y', 'x\\y', ' x', 'x y', 'https://host', 'x'.repeat(65)]) invalid('bad source ' + source, 'invalid_source', d => d.source = source);
for (const [raw, code] of [
  ['{"x":1,"x":2}', 'duplicate_key'], ['{"x":1,"\\u0078":2}', 'duplicate_key'],
  ['[{"x":[{"a":1,"a":2}]}]', 'duplicate_key'], ['{"a":}', 'invalid_json'],
  ['{"x":"\\q"}', 'invalid_json'], ['{"x":1} trailing', 'invalid_json'], ['\uFEFF{}', 'invalid_json'],
  ['['.repeat(65)+'0'+']'.repeat(65), 'document_too_deep'],
]) test('JSON ' + code + raw.slice(0, 20), () => { reject(code, () => parseJson(Buffer.from(raw))); cliReject(Buffer.from(raw), code); });
test('strict UTF8', () => { const raw=Buffer.from([0x7b,0xff,0x7d]);reject('invalid_utf8',()=>parseJson(raw));cliReject(raw,'invalid_utf8'); });
test('bounded bytes', () => { const raw=Buffer.alloc(MAX_BYTES+1);reject('document_too_large',()=>parseJson(raw));cliReject(raw,'document_too_large'); });
test('nested escaped strings', () => assert.deepEqual(parseJson(Buffer.from('{"a":[{"quote":"\\\"","slash":"\\\\","unicode":"\\u4e2d"}]}')), {a:[{quote:'"',slash:'\\',unicode:'中'}]}));
test('64 deep allowed', () => parseJson(Buffer.from('['.repeat(64)+'0'+']'.repeat(64))));
test('missing artifact inputs', () => reject('artifact_inputs_required', () => verifyBytes(bytes(base), {artifactCheck:true})));
test('missing artifact policy', () => reject('artifact_inputs_required', () => artifact(bytes(base), {policy:undefined})));
for (const digest of ['', null, marker, 'g'.repeat(64)]) test('invalid digest '+digest, () => reject('invalid_digest', () => artifact(bytes(base), {expectedSha256:digest})));
test('digest mismatch', () => reject('integrity_mismatch', () => artifact(bytes(base), {expectedSha256:'0'.repeat(64)})));
test('single byte tamper', () => { const raw=bytes(base); const d=Buffer.from(raw);d[10]^=1;reject('integrity_mismatch',()=>artifact(d,{expectedSha256:sha256(raw)})); });
// 有错误摘要时必须先报告完整性失败；顺序决定不可信内容是否进入解析路径。
test('hash before JSON', () => reject('integrity_mismatch', () => artifact(Buffer.from('not-json'), {expectedSha256:'0'.repeat(64)})));
test('no implicit mode downgrade', () => reject('artifact_mode_required', () => verifyBytes(bytes(base), {expectedSha256:sha256(bytes(base))})));
for (const [now, code] of [['2026-11-17T01:00:00Z',null],['2026-11-17T01:00:01Z','stale_projection'],['2026-11-17T00:00:00Z',null],['2026-11-16T23:59:59Z','future_projection']]) test('age boundary '+now,()=>code?reject(code,()=>artifact(bytes(base),{nowUtc:now})):artifact(bytes(base),{nowUtc:now}));
test('future skew equality',()=>artifact(bytes(base),{policy:{...policy,max_future_skew_seconds:1},nowUtc:'2026-11-16T23:59:59Z'}));
test('future skew overflow',()=>reject('future_projection',()=>artifact(bytes(base),{policy:{...policy,max_future_skew_seconds:1},nowUtc:'2026-11-16T23:59:58Z'})));
for(const field of Object.keys(policy)) test('missing policy '+field,()=>{const p={...policy};delete p[field];reject('invalid_policy',()=>validatePolicy(p));});
for(const [field,value] of [['unknown',1],['tailnet_ipv4_cidr','0.0.0.0/0'],['tailnet_ipv4_cidr','100.64.0.1/10'],['tailnet_ipv4_cidr','100.64.0.0/9'],['service_url_schemes',[]],['service_url_schemes',['ftp']],['max_age_seconds',-1],['max_age_seconds',true],['max_age_seconds',0.5],['max_future_skew_seconds','0'],['max_document_bytes',0]]) test('bad policy '+field+JSON.stringify(value),()=>reject('invalid_policy',()=>validatePolicy({...policy,[field]:value})));
test('policy subnet narrowing',()=>reject('non_tailnet_ip',()=>artifact(bytes(base),{policy:{...policy,tailnet_ipv4_cidr:'100.64.0.0/24'}})));
test('policy protocol narrowing',()=>reject('invalid_url',()=>artifact(bytes(change(d=>d.services[0].base_url='http://example.invalid')),{policy:{...policy,service_url_schemes:['https']}})));
test('policy size narrowing',()=>reject('document_too_large',()=>artifact(bytes(base),{policy:{...policy,max_document_bytes:10}})));
// 尾部 CR/LF 不能被正则末尾宽松语义吞掉，摘要、地址和时间都需完整字符串匹配。
for(const suffix of ['\n','\r','\r\n']) {
  invalid('IP trailing newline '+JSON.stringify(suffix),'invalid_ip',d=>d.devices[0].tailnet_ip='100.64.0.1'+suffix);
  invalid('source trailing newline '+JSON.stringify(suffix),'invalid_source',d=>d.source='credledger'+suffix);
  invalid('time trailing newline '+JSON.stringify(suffix),'invalid_timestamp',d=>d.generated_at='2026-11-17T00:00:00Z'+suffix);
  test('digest trailing newline '+JSON.stringify(suffix),()=>reject('invalid_digest',()=>artifact(bytes(base),{expectedSha256:sha256(bytes(base))+suffix})));
  test('CIDR trailing newline '+JSON.stringify(suffix),()=>reject('invalid_policy',()=>validatePolicy({...policy,tailnet_ipv4_cidr:'100.64.0.0/10'+suffix})));
}
// 策略/时间/摘要反例也经过实际 CLI；变异结构时始终重算合成预期摘要。
for(const [name,code,options]of [
  ['digest omitted','artifact_inputs_required',{omitDigest:true}],
  ['digest invalid','invalid_digest',{digest:'not-a-digest'}],
  ['digest mismatched','integrity_mismatch',{digest:'0'.repeat(64)}],
  ['digest trailing newline','invalid_digest',{digest:sha256(bytes(base))+'\n'}],
  ['policy omitted','artifact_inputs_required',{omitPolicy:true}],
  ['policy unknown field','invalid_policy',{policy:{...policy,unknown:1}}],
  ['policy negative age','invalid_policy',{policy:{...policy,max_age_seconds:-1}}],
  ['policy broad CIDR','invalid_policy',{policy:{...policy,tailnet_ipv4_cidr:'0.0.0.0/0'}}],
  ['policy CIDR newline','invalid_policy',{policy:{...policy,tailnet_ipv4_cidr:'100.64.0.0/10\n'}}],
  ['policy zero bytes','invalid_policy',{policy:{...policy,max_document_bytes:0}}],
  ['policy narrowed bytes','document_too_large',{policy:{...policy,max_document_bytes:10}}],
  ['stale','stale_projection',{now:'2026-11-17T01:00:01Z'}],
  ['future','future_projection',{now:'2026-11-16T23:59:59Z'}],
  ['clock invalid date','invalid_timestamp',{now:'2026-02-30T00:00:00Z'}],
  ['clock no timezone','invalid_timestamp',{now:'2026-11-17T00:30:00'}],
])test('artifact CLI '+name,()=>{
  const raw=bytes(base),p=path.join(negativeDirectory,'policy.json');fs.writeFileSync(negativeFile,raw);fs.writeFileSync(p,bytes(options.policy??policy));
  const args=[modulePath,'verify','--folder',fixture,'--public-file',negativeFile,'--artifact-check','--now-utc',options.now??'2026-11-17T00:30:00Z'];
  if(!options.omitDigest)args.push('--expected-sha256',options.digest??sha256(raw));if(!options.omitPolicy)args.push('--policy-file',p);
  const r=spawnSync(process.execPath,args,{encoding:'utf8'});assert.equal(r.status,1);assert.equal(r.stdout.trim(),'FAIL code='+code);assert.equal(r.stderr,'');negativeExits++;
});

const temp=fs.mkdtempSync(path.join(os.tmpdir(),'cred-fleet-contract-'));
const source=path.join(temp,'BASENAME-'+marker);fs.mkdirSync(source);
const sourceNames=['devices.jsonl','ai-identities.jsonl','services.jsonl','folder-contract.jsonl'];
// 恢复固定四份来源后再做每项变异；不会修改仓内原始 fixture。
const reset=()=>{for(const f of sourceNames)fs.copyFileSync(path.join(fixture,f),path.join(source,f));};
const readRows=f=>fs.readFileSync(path.join(source,f),'utf8').trim().split('\n').map(JSON.parse);
const writeRows=(f,rows)=>fs.writeFileSync(path.join(source,f),rows.map(r=>JSON.stringify(r)).join('\n')+'\n');
const out=path.join(temp,'fleet.json');
try {
  reset(); const canonical=generate(source,opts).raw;
  test('contract-selected renamed collections',()=>{
    const contracts=readRows('folder-contract.jsonl');
    for(const contract of contracts){const renamed='Renamed-'+contract.file;fs.renameSync(path.join(source,contract.file),path.join(source,renamed));contract.file=renamed;}
    writeRows('folder-contract.jsonl',contracts);
    assert.deepEqual(generate(source,opts).raw,canonical);
    for(const contract of contracts)fs.unlinkSync(path.join(source,contract.file));
  });reset();
  test('wildcard secret fields fail closed',()=>{
    const contracts=readRows('folder-contract.jsonl');contracts[0].secret_fields.push('secret-*');writeRows('folder-contract.jsonl',contracts);
    const rows=readRows('devices.jsonl');rows[0]['secret-1']=marker;writeRows('devices.jsonl',rows);
    fs.writeFileSync(out,bytes(change(d=>d.devices[0].name=marker)));
    reject('secret_detected',()=>verifyFile(source,out));
  });reset();
  test('cross-collection duplicate identity rejected',()=>{
    const contracts=readRows('folder-contract.jsonl');contracts.push({file:'other-devices.jsonl',identity:'device',secret_fields:[]});writeRows('folder-contract.jsonl',contracts);
    writeRows('other-devices.jsonl',[{...readRows('devices.jsonl')[0],rev:99}]);
    reject('revision_conflict',()=>generate(source,opts));fs.unlinkSync(path.join(source,'other-devices.jsonl'));
  });reset();
  test('reproducible bytes',()=>{assert.deepEqual(canonical,generate(source,opts).raw);assert.deepEqual(canonical,bytes(base));assert.ok(!canonical.includes(Buffer.from(marker)));});
  test('default source does not disclose basename',()=>assert.equal(JSON.parse(generate(source).raw).source,'credledger'));
  test('row permutation invariance',()=>{for(const f of sourceNames.slice(0,3))writeRows(f,readRows(f).reverse());assert.deepEqual(generate(source,opts).raw,canonical);});reset();
  test('source query stripping',()=>assert.equal(JSON.parse(generate(source,opts).raw).services.find(r=>r.id==='service-fixture').base_url,'https://gateway.example.invalid/cred/aidm-chat/v1'));
  for(const candidate of [userInfoUrl(marker),'https://example.invalid:0','https://example.invalid\\x','bad','https://example.invalid/\npath']) test('unusable source URL '+JSON.stringify(candidate),()=>{reset();const rows=readRows('services.jsonl');rows[0].url=candidate;writeRows('services.jsonl',rows);assert.equal(JSON.parse(generate(source,opts).raw).services.find(r=>r.id==='service-fixture').base_url,'');});reset();
  test('endpoint URL fallback path',()=>{writeRows('services.jsonl',[{id:'s',url:'bad',network:{endpoints:[{kind:'url',url:'https://example.invalid/original/path/?q=x#f'}]}}]);assert.equal(JSON.parse(generate(source,opts).raw).services[0].base_url,'https://example.invalid/original/path');});reset();
  test('array ordinal dedup',()=>{writeRows('ai-identities.jsonl',[{id:'i',model:'a',models_by_device:{x:'Z'},capabilities:['z','A','z'],allowed_devices:['outside','outside']}]);const d=JSON.parse(generate(source,opts).raw);assert.deepEqual(d.ai_identities[0],{id:'i',models:['Z','a'],capabilities:['A','z'],allowed_devices:['outside']});});reset();
  test('latest archived delete filtered disabled retained',()=>{writeRows('devices.jsonl',[{id:'d',rev:0},{id:'d',rev:1,state:'archived'},{id:'e',op:'delete'},{id:'f',state:'disabled'}]);assert.deepEqual(JSON.parse(generate(source,opts).raw).devices.map(r=>r.id),['f']);});reset();
  test('identical duplicate source rows merge',()=>{const rows=readRows('devices.jsonl');rows.push(rows[0]);writeRows('devices.jsonl',rows);assert.deepEqual(generate(source,opts).raw,canonical);});reset();
  test('first address follows endpoint order',()=>{writeRows('devices.jsonl',[{id:'d',network:{endpoints:[{kind:'domain',address:'not-ip'},{kind:'address',family:'ipv6',address:'::1'},{kind:'address',address:'100.64.0.1'},{kind:'address',address:'100.64.0.2'}]}}]);assert.equal(JSON.parse(generate(source,opts).raw).devices[0].tailnet_ip,'100.64.0.1');});reset();
  test('valid non-tailnet ignored',()=>{writeRows('devices.jsonl',[{id:'d',network:{endpoints:[{kind:'address',address:'192.0.2.1'}]}}]);assert.equal(JSON.parse(generate(source,opts).raw).devices[0].tailnet_ip,'');});reset();
  for(const [name,code,mutate]of [
    ['invalid row','invalid_json',()=>fs.writeFileSync(path.join(source,'devices.jsonl'),'not-json\n')],
    ['missing source','file_unavailable',()=>fs.unlinkSync(path.join(source,'devices.jsonl'))],
    ['duplicate source key','duplicate_key',()=>fs.writeFileSync(path.join(source,'devices.jsonl'),'{"id":"d","id":"e"}\n')],
    ['conflicting rev','revision_conflict',()=>writeRows('devices.jsonl',[{id:'d',rev:1},{id:'d',rev:1,name:'different'}])],
    ['missing id','invalid_type',()=>writeRows('devices.jsonl',[{}])],
    ['negative rev','invalid_revision',()=>writeRows('devices.jsonl',[{id:'d',rev:-1}])],
    ['string rev','invalid_revision',()=>writeRows('devices.jsonl',[{id:'d',rev:'1'}])],
    ['fraction rev','invalid_revision',()=>writeRows('devices.jsonl',[{id:'d',rev:0.5}])],
    ['null name','invalid_type',()=>writeRows('devices.jsonl',[{id:'d',name:null}])],
    ['null network','invalid_type',()=>writeRows('devices.jsonl',[{id:'d',network:null}])],
    ['null models','invalid_type',()=>writeRows('ai-identities.jsonl',[{id:'i',models_by_device:null}])],
    ['invalid contract','invalid_json',()=>fs.writeFileSync(path.join(source,'folder-contract.jsonl'),'not-json\n')],
    ['contract traversal','invalid_contract',()=>writeRows('folder-contract.jsonl',[{file:'../'+marker,secret_fields:['secret']}])],
  ])test('failure preserves output '+name,()=>{reset();fs.writeFileSync(out,canonical);mutate();reject(code,()=>writeGenerated(source,out,opts));
    const r=spawnSync(process.execPath,[modulePath,'generate','--folder',source,'--out',out,'--source-id',opts.source,'--generated-at-utc',opts.generatedAtUtc],{encoding:'utf8'});
    assert.equal(r.status,1);assert.equal(r.stdout.trim(),'FAIL code='+code);assert.equal(r.stderr,'');assert.ok(!r.stdout.includes(marker));negativeExits++;
    assert.deepEqual(fs.readFileSync(out),canonical);assert.ok(!fs.readdirSync(temp).some(f=>f.includes('.tmp-')));});reset();
  for(const address of ['100.64.999.1','100.64.1','100.064.1.1',' 100.64.1.1','100.64.1.1/32'])test('bad source candidate '+address,()=>{reset();writeRows('devices.jsonl',[{id:'d',network:{endpoints:[{kind:'address',scope:'tailnet',address}]}}]);reject('invalid_ip',()=>generate(source,opts));});reset();
// 输出不得指向任何来源文件，硬链接/junction 也不能绕过；失败要保全原文件字节。
  test('source path cannot be output',()=>{const p=path.join(source,'devices.jsonl'),before=fs.readFileSync(p);reject('output_is_source',()=>writeGenerated(source,p,opts));assert.deepEqual(fs.readFileSync(p),before);});
  test('hardlink cannot be output',()=>{const p=path.join(temp,'hardlink.json');fs.linkSync(path.join(source,'devices.jsonl'),p);reject('output_is_source',()=>writeGenerated(source,p,opts));fs.unlinkSync(p);});
  test('junction path rejected',()=>{const p=path.join(temp,'redirect');try{fs.symlinkSync(source,p,'junction');}catch(e){if(['EPERM','EACCES'].includes(e.code)){skips.push('junction privilege');return;}throw e;}reject('path_rejected',()=>writeGenerated(source,path.join(p,'out.json'),opts));fs.unlinkSync(p);});
  test('empty sources generate arrays',()=>{for(const f of sourceNames.slice(0,3))fs.writeFileSync(path.join(source,f),'');const d=JSON.parse(generate(source,opts).raw);assert.deepEqual([d.devices,d.ai_identities,d.services],[[],[],[]]);});reset();
  test('bounded file input',()=>{fs.writeFileSync(out,Buffer.alloc(MAX_BYTES+1));reject('document_too_large',()=>readBounded(out));});
  test('secret sentinel scan fail closed',()=>{const d=change(d=>d.devices[0].name='SYNTHETIC-DEVICE-SECRET-9137');fs.writeFileSync(out,bytes(d));reject('secret_detected',()=>verifyFile(source,out));});
  for(const [name,args,code]of [
    ['unknown arguments',['verify','--'+marker], 'invalid_arguments'],
    ['bad output input',['verify','--folder',source,'--public-file',path.join(temp,marker)],'file_unavailable'],
    ['artifact missing input',['verify','--folder',source,'--public-file',out,'--artifact-check'],'artifact_inputs_required'],
  ])test('CLI fixed diagnostic '+name,()=>{fs.writeFileSync(out,canonical);const r=spawnSync(process.execPath,[modulePath,...args],{encoding:'utf8'});assert.equal(r.status,1);assert.equal(r.stdout.trim(),'FAIL code='+code);assert.equal(r.stderr,'');assert.ok(!r.stdout.includes(marker));assert.ok(!r.stdout.includes(temp));});
  test('structure mode states limits',()=>{fs.writeFileSync(out,canonical);const r=spawnSync(process.execPath,[modulePath,'verify','--folder',source,'--public-file',out],{encoding:'utf8'});assert.equal(r.status,0);assert.match(r.stdout,/mode=structure.*integrity=not_checked freshness=not_checked/);assert.doesNotMatch(r.stdout,/mode=artifact/);});
// 隔离子进程 PATH 模拟 Node 缺失，包装器必须固定失败而非误执行其他程序。
  if(process.platform==='win32') for(const script of ['scripts/setup/project-fleet-public.ps1','scripts/checks/verify-fleet-public.ps1']) test('Node missing fails closed '+script,()=>{
    const powershell=path.join(process.env.SystemRoot,'System32/WindowsPowerShell/v1.0/powershell.exe');
    const r=spawnSync(powershell,['-NoProfile','-ExecutionPolicy','Bypass','-File',path.join(repo,script)],{encoding:'utf8',env:{...process.env,PATH:temp}});
    assert.equal(r.status,1);assert.equal(r.stdout.trim(),'FAIL code=node_unavailable');assert.equal(r.stderr,'');
  });
} finally { fs.rmSync(temp,{recursive:true,force:true}); fs.rmSync(negativeDirectory,{recursive:true,force:true}); }
console.log(JSON.stringify({test:'fleet_public_contract_tests',checks,failures:0,negativeExits,skips,cases:results.map((_,i)=>'C'+String(i+1).padStart(3,'0'))}));
