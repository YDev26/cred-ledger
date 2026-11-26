// 检查最终规格的来源、迁移类型、阶段依赖和10个工作组覆盖；不是产品行为测试。
import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
import os from 'node:os';
import assert from 'node:assert/strict';
import {fileURLToPath} from 'node:url';
import {reviewSnapshot} from '../../scripts/dev/reuse-snapshot.mjs';
const root=fileURLToPath(new URL('../../',import.meta.url));
const read=p=>fs.readFileSync(path.join(root,p),'utf8').replace(/\r\n/g,'\n');
const hash=p=>crypto.createHash('sha256').update(read(p)).digest('hex');
const snapshot=reviewSnapshot(root);
const groups=new Map();let migrations=0,vectors=0;
for(const area of ['DATA','UI','RUNTIME']){
  const file=`docs/design/engineering/CRED-REUSE-SPEC-${area}.json`;
  const spec=JSON.parse(read(file));
  assert(Object.keys(spec.sources).length);
  for(const [p,expected] of Object.entries(spec.sources))snapshot.verify(p,expected);
  for(const g of spec.groups){
    assert(!groups.has(g.id));groups.set(g.id,g);assert(g.decision&&g.interfaces.length&&g.migrations.length&&g.vectors.length);
    for(const i of g.interfaces)for(const f of ['name','signature','owner','contract'])assert(i[f]);
    for(const m of g.migrations){
      assert(['equivalent','correction'].includes(m.behavior));assert(m.functions.length&&m.replacement);assert(fs.existsSync(path.join(root,m.file)));
    }
    migrations+=g.migrations.length;vectors+=g.vectors.length;
  }
}
assert.deepEqual([...groups.keys()].sort(),['A','B','C','D','E']);
const plan=JSON.parse(read('docs/design/engineering/CRED-REUSE-DELIVERY-ORDER.json'));
const ledger=JSON.parse(read('docs/design/engineering/CRED-REUSE-IMPLEMENTATION.json'));
const verified=new Set(ledger.entries.filter(entry=>entry.status==='verified').map(entry=>entry.id));
assert.equal(plan.status,plan.stages.every(stage=>verified.has(stage.id))?'implemented-verified':'design-selected-implementation-pending');
const seen=new Set(),coverage=new Set();
for(const s of plan.stages){
  assert(!seen.has(s.id));assert(s.dependsOn.every(d=>seen.has(d)));seen.add(s.id);
  assert(s.groups.every(g=>groups.has(g)));s.workstreams.forEach(g=>coverage.add(g));
  assert(s.scope&&s.equivalent&&s.checks.length&&s.exitCriteria);
}
const worklist=JSON.parse(read('docs/design/engineering/CRED-REUSE-UNIFIED-WORKLIST.json'));
assert.deepEqual([...coverage].sort(),worklist.workstreams.map(g=>g.id).sort());
const doc=read('docs/design/engineering/CRED-REUSE-EXECUTION-SPEC.md');
for(const s of plan.stages){
  const section=doc.split('### '+s.id+' ')[1]?.split('\n### ')[0];
  assert(section&&section.includes(verified.has(s.id)?'状态：已实施并验证':'状态：未执行'));
}
for(const id of groups.keys())assert(doc.includes('### '+id+' '));
assert(doc.includes('实际验证：'));
// 独立临时夹具验证审阅快照的失败边界，不触碰生产源码或真实数据。
const fixture=fs.mkdtempSync(path.join(os.tmpdir(),'cred-reuse-snapshot-'));
try{
  const digest=value=>crypto.createHash('sha256').update(value).digest('hex');
  const write=(p,value)=>{const target=path.join(fixture,p);fs.mkdirSync(path.dirname(target),{recursive:true});fs.writeFileSync(target,value);};
  const source='src/pipeline/test.cpp',before=digest('before\n'),after=digest('after\n');
  const baselinePath='docs/guide/reuse-analysis-baseline.json';
  const ledgerPath='docs/design/engineering/CRED-REUSE-IMPLEMENTATION.json';
  const raw=JSON.stringify({artifacts:{'inventory.json':'{"old":true}\n'},sourceHashes:{[source]:before}});
  const ledger={analysisBaselineFile:baselinePath,analysisBaselineSha256:digest(raw),
    entries:[{id:'R01',status:'verified',sources:{[source]:after}}],
    sourceTransitions:[{stage:'R01',file:source,before,after}]};
  const save=()=>write(ledgerPath,JSON.stringify(ledger));
  write(baselinePath,raw);write(source,'after\n');save();
  const valid=reviewSnapshot(fixture);valid.verify(source,before);
  assert.equal(valid.hash(source),before);assert.deepEqual(JSON.parse(valid.read('inventory.json')),{old:true});
  const final=digest('final\n');
  ledger.entries.push({id:'R02',status:'verified',sources:{[source]:final}});
  ledger.sourceTransitions.push({stage:'R02',file:source,before:after,after:final});
  write(source,'final\n');save();
  reviewSnapshot(fixture).verify(source,before);reviewSnapshot(fixture).verify(source,after);
  const first=ledger.sourceTransitions.shift();save();
  assert.throws(()=>reviewSnapshot(fixture).verify(source,before),/without verified transition/);
  ledger.sourceTransitions.unshift(first);ledger.sourceTransitions.pop();ledger.entries.pop();write(source,'after\n');save();
  ledger.sourceTransitions=[];save();
  assert.throws(()=>reviewSnapshot(fixture).verify(source,before),/without verified transition/);
  ledger.sourceTransitions=[{stage:'R01',file:source,before,after}];ledger.entries[0].status='pending';save();
  assert.throws(()=>reviewSnapshot(fixture).verify(source,before),/Unverified/);
  ledger.entries[0].status='verified';ledger.entries[0].sources[source]=before;save();
  assert.throws(()=>reviewSnapshot(fixture).verify(source,before),/evidence mismatch/);
  ledger.entries[0].sources[source]=after;save();write(source,'unexpected\n');
  assert.throws(()=>reviewSnapshot(fixture).verify(source,before),/without verified transition/);
  const testSource='tests/ui/synthetic.cpp';write(testSource,'after\n');
  ledger.maintenance=[{id:'REL07',kind:'test-harness',status:'verified',sources:{[testSource]:after,[source]:after}}];
  ledger.sourceTransitions.push({stage:'REL07',file:testSource,before,after});save();
  reviewSnapshot(fixture).verify(testSource,before);
  ledger.maintenance[0].status='pending';save();
  assert.throws(()=>reviewSnapshot(fixture).verify(testSource,before),/Unverified/);
  ledger.maintenance[0].status='verified';ledger.sourceTransitions=[{stage:'REL07',file:source,before,after}];save();
  assert.throws(()=>reviewSnapshot(fixture).verify(source,before),/Unverified/);
  ledger.corrections=[{id:'REL07',kind:'bug-fix',status:'verified',reason:'synthetic defect',verification:['focused check'],sources:{[source]:after}}];
  write(source,'after\n');save();reviewSnapshot(fixture).verify(source,before);
  ledger.corrections[0].verification=[];save();
  assert.throws(()=>reviewSnapshot(fixture).verify(source,before),/Unverified/);
  write(baselinePath,'{}');
  assert.throws(()=>reviewSnapshot(fixture),/baseline changed/);
}finally{fs.rmSync(fixture,{recursive:true,force:true});}
console.log(`PASS execution specification: ${groups.size} groups, ${seen.size} stages, ${migrations} migration entries and ${vectors} future test vectors`);
