// 验证全量粗筛覆盖与专项核对快照，不能代替语义审查。
import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {fileURLToPath} from 'node:url';
import {reviewSnapshot} from '../../scripts/dev/reuse-snapshot.mjs';
const root=fileURLToPath(new URL('../../',import.meta.url));
const read=p=>fs.readFileSync(path.join(root,p),'utf8').replace(/\r\n/g,'\n');
const hash=p=>crypto.createHash('sha256').update(read(p)).digest('hex');
const data=JSON.parse(read('docs/guide/reuse-candidates.json'));
const baseline=JSON.parse(read('docs/guide/reuse-review-baseline.json'));
const implementation=JSON.parse(read('docs/design/engineering/CRED-REUSE-IMPLEMENTATION.json'));
const snapshot=reviewSnapshot(root);
assert.equal(hash(implementation.baselineFile),implementation.baselineSha256,'Frozen review evidence was changed');
const baselinePairs=new Map(baseline.pairs.map(p=>[p.id,p]));
for(const [p,expected] of Object.entries(data.inputs))assert.equal(hash(p),expected,'Stale scan input: '+p);
const inventory=JSON.parse(read('docs/guide/function-index.json'));
for(const file of inventory.files.filter(f=>f.language!=='resource'))assert.equal(hash(file.file),file.sha256,'Stale product source: '+file.file);
for(const [p,expected] of Object.entries(inventory.extractor))assert.equal(hash(p),expected,'Stale extractor: '+p);
const defs=inventory.symbols.filter(s=>!['declaration','callable-type','embedded-declaration'].includes(s.kind));
assert.deepEqual(data.functions.map(s=>s.id).sort(),defs.map(s=>s.id).sort());
const functions=new Map(data.functions.map(s=>[s.id,s]));
const pairs=new Map(data.pairs.map(p=>[p.id,p]));
assert.equal(pairs.size,data.pairs.length);
const pairKeys=new Set();
for(const p of data.pairs){
  assert(functions.has(p.left)&&functions.has(p.right)&&p.left!==p.right);
  const key=[p.left,p.right].sort().join('\0');assert(!pairKeys.has(key));pairKeys.add(key);
  assert(p.evidence.length&&p.status==='待逐对语义核对');
  assert.equal(p.id,'P-'+crypto.createHash('sha256').update(key).digest('hex').slice(0,16));
  assert(functions.get(p.left).pairIds.includes(p.id)&&functions.get(p.right).pairIds.includes(p.id));
}
for(const f of data.functions)for(const id of f.pairIds){assert(pairs.has(id));assert([pairs.get(id).left,pairs.get(id).right].includes(f.id));}
assert.equal(data.counts.comparedPairs,defs.length*(defs.length-1)/2);
assert.equal(data.counts.candidatePairs,pairs.size);
assert.equal(data.counts.functionsWithCandidates,data.functions.filter(f=>f.pairIds.length).length);
assert.equal(data.counts.functionsWithoutCandidates,data.functions.filter(f=>!f.pairIds.length).length);
const groups=new Set(),reviewed=new Set(),proposals=new Map(),cross=[];
function checkEvidence(value){
  if(!value||typeof value!=='object')return;
  if(typeof value.file==='string'&&Number.isInteger(value.line)){
    assert(!path.isAbsolute(value.file)&&!value.file.split('/').includes('..'));
    assert(value.line>0&&value.line<=(baseline.sourceLineCounts[value.file]||read(value.file).split('\n').length),'Invalid baseline evidence line '+value.file);
  }
  for(const child of Object.values(value))if(child&&typeof child==='object'){
    if(Array.isArray(child))child.forEach(checkEvidence);else checkEvidence(child);
  }
}
for(const area of ['FOUNDATION','UI','RUNTIME']){
  const review=JSON.parse(read(`docs/design/engineering/CRED-REUSE-${area}-REVIEW.json`));
  assert(review.reviewSnapshot);
  for(const [p,expected] of Object.entries(review.reviewSnapshot))assert.equal(baseline.reviewSnapshot[p],expected,'Review must reference its preserved baseline');
  for(const g of review.reviewedGroups){assert(!groups.has(g.id));groups.add(g.id);assert(g.reason&&g.evidence.length);}
  for(const p of review.reviewedPairs){assert(baselinePairs.has(p.id)&&!reviewed.has(p.id));reviewed.add(p.id);assert(p.reason&&p.evidence.length);}
  for(const p of review.proposals){
    assert(!proposals.has(p.id));proposals.set(p.id,area);
    assert.equal(p.status,'proposed-not-implemented');assert(p.members.length>=2);
    for(const field of ['interface','owner'])assert(p[field]);
    for(const field of ['migration','preserve','tests'])assert(p[field].length);
  }
  for(const c of review.crossReviews||[])cross.push({area,proposal:c.proposal||c.proposalId,verdict:c.verdict});
  checkEvidence(review);
}
assert.deepEqual([...groups].sort(),Array.from({length:50},(_,i)=>'S'+String(i+1).padStart(2,'0')));
for(const c of cross)assert(proposals.has(c.proposal)&&proposals.get(c.proposal)!==c.area);
for(const id of proposals.keys())assert(cross.some(c=>c.proposal===id),'No independent review: '+id);
const plan=read('docs/design/engineering/CRED-REUSE-REPLACEMENT-PLAN.md');
for(const id of proposals.keys())assert(plan.includes('### '+id+' '));
assert(plan.includes(String(baseline.pairs.length-reviewed.size)+'对未逐对核对'));
assert(plan.includes('历史计数不代表当前积压量'));
for(const entry of implementation.corrections||[]){
  assert.equal(entry.kind,'bug-fix');assert.equal(entry.status,'verified');
  assert(entry.id.startsWith('UIFIX')&&entry.reason&&entry.verification.length&&entry.sources);
  for(const [p,expected] of Object.entries(entry.sources))snapshot.verify(p,expected);
}
for(const entry of implementation.maintenance||[]){
  assert.equal(entry.kind,'test-harness');assert.equal(entry.status,'verified');
  assert(entry.verification.length&&entry.sources&&entry.id.startsWith('REL'));
  for(const [p,expected] of Object.entries(entry.sources)){
    assert(p==='CMakeLists.txt'||p.startsWith('tests/'),'Test maintenance cannot authorize product source changes');
    snapshot.verify(p,expected);
  }
}
for(const entry of implementation.entries){
  const stages=JSON.parse(read('docs/design/engineering/CRED-REUSE-DELIVERY-ORDER.json')).stages;
  assert(proposals.has(entry.id)||stages.some(s=>s.id===entry.id));
  assert(['verified','implemented-awaiting-verification'].includes(entry.status));
  if(entry.status==='verified')assert(entry.verification.length&&entry.sources);
  // 后续阶段可再次修改同一文件，必须由完整的已验证迁移链解释，不能改写早期回执。
  for(const [p,expected] of Object.entries(entry.sources||{}))snapshot.verify(p,expected);
}
console.log(`PASS full scan/review: ${defs.length} current definitions, ${pairs.size} current candidates, ${reviewed.size} baseline pairs reviewed, ${implementation.entries.filter(e=>e.status==='verified').length} verified implementations`);
