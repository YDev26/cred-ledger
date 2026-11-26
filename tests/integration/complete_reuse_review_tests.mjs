// 全量核对集合与派生物一致性；计数通过不是语义等价证明。
import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {fileURLToPath} from 'node:url';
import {reviewSnapshot} from '../../scripts/dev/reuse-snapshot.mjs';
const root=fileURLToPath(new URL('../../',import.meta.url));
const read=p=>fs.readFileSync(path.join(root,p),'utf8').replace(/\r\n/g,'\n');
const hash=p=>crypto.createHash('sha256').update(read(p)).digest('hex');
const data=JSON.parse(read('docs/guide/reuse-complete-review.json'));
const snapshot=reviewSnapshot(root);
const assignment=JSON.parse(read('docs/guide/reuse-complete-assignment.json'));
const scan=JSON.parse(snapshot.read('docs/guide/reuse-candidates.json'));
const inventory=JSON.parse(snapshot.read('docs/guide/function-index.json'));
for(const [p,expected] of Object.entries(data.inputs))assert.equal(snapshot.hash(p),expected,'Stale full review: '+p);
for(const [p,expected] of Object.entries(assignment.inputs))assert.equal(snapshot.hash(p),expected,'Stale assignment: '+p);
for(const f of inventory.files.filter(f=>f.language!=='resource'))snapshot.verify(f.file,f.sha256);
const pairs=new Map(scan.pairs.map(p=>[p.id,p]));
assert.equal(data.pairReviews.length,pairs.size);
assert.equal(new Set(data.pairReviews.map(r=>r.id)).size,pairs.size);
for(const r of data.pairReviews){
  const p=pairs.get(r.id);assert(p);assert.equal(r.left,p.left);assert.equal(r.right,p.right);
  assert(['direct','partial','retain','uncertain'].includes(r.verdict));assert(r.reason.length>=12);
  assert(r.evidenceIds.includes(r.left)&&r.evidenceIds.includes(r.right));
}
const zero=scan.functions.filter(s=>!s.pairIds.length).map(s=>s.id).sort();
assert.deepEqual(data.zeroHitReviews.map(r=>r.id).sort(),zero);
for(const r of data.zeroHitReviews){
  assert(['possible-reuse','distinct-role','needs-deeper-review'].includes(r.status));assert(r.reason.length>=8);
  for(const id of r.relatedIds)assert(data.symbols[id]&&id!==r.id);
  if(r.status==='possible-reuse')assert(r.relatedIds.length);
}
assert.equal(data.counts.sourceDefinitions,scan.functions.length);
assert.equal(data.counts.needsDeeperReview,data.pairReviews.filter(r=>r.verdict==='uncertain').length+data.zeroHitReviews.filter(r=>r.status==='needs-deeper-review').length);
assert.equal(data.counts.opportunityProposals,data.opportunities.length);
assert.equal(data.counts.workstreams,data.workstreams.length);
const assigned=data.workstreams.flatMap(w=>w.opportunityIds);
assert.equal(new Set(assigned).size,assigned.length);
assert.deepEqual([...assigned].sort(),data.opportunities.map(p=>p.id).sort());
for(const p of data.opportunities){assert.equal(p.status,'design-candidate-not-implemented');assert(new Set(p.memberIds).size>=2);}
const doc=read('docs/design/engineering/CRED-REUSE-COMPLETE-REVIEW.md');
for(const r of data.pairReviews)assert(doc.includes(r.id));
for(const p of data.opportunities)assert(doc.includes('### '+p.id+' '));
console.log(`PASS complete reuse coverage: ${data.pairReviews.length} pairs, ${data.zeroHitReviews.length} zero-hit functions; ${data.counts.needsDeeperReview} explicitly unresolved`);
