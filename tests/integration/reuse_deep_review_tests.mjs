// 验证深审记录覆盖原始未决项，保留设计问题和实际证据缺口。
import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
import {fileURLToPath} from 'node:url';
import {reviewSnapshot} from '../../scripts/dev/reuse-snapshot.mjs';
const root=fileURLToPath(new URL('../../',import.meta.url));
const read=p=>fs.readFileSync(path.join(root,p),'utf8').replace(/\r\n/g,'\n');
const hash=p=>crypto.createHash('sha256').update(read(p)).digest('hex');
const data=JSON.parse(read('docs/guide/reuse-deep-review.json'));
const snapshot=reviewSnapshot(root);
const initial=JSON.parse(snapshot.read('docs/guide/reuse-complete-review.json'));
for(const [p,expected] of Object.entries(data.inputs)){
  assert.equal(snapshot.hash(p),expected,'Stale deep review: '+p);
  if(p.startsWith('src/')||p.startsWith('tests/'))snapshot.verify(p,expected);
}
const expected=[...initial.pairReviews.filter(r=>r.verdict==='uncertain').map(r=>'pair:'+r.id),
  ...initial.zeroHitReviews.filter(r=>r.status==='needs-deeper-review').map(r=>'function:'+r.id)].sort();
assert.deepEqual(data.resolutions.map(r=>r.kind+':'+r.id).sort(),expected);
const matrices=new Map(data.matrices.map(m=>[m.id,m]));
assert.equal(matrices.size,data.matrices.length);
for(const r of data.resolutions){
  assert(['shared-core','keep-domain','design-choice','runtime-evidence'].includes(r.decision));
  const ids=new Set(r.matrixIds.flatMap(id=>{assert(matrices.has(id));return matrices.get(id).symbolIds;}));
  const needed=r.kind==='pair'?[data.pairs[r.id].left,data.pairs[r.id].right]:[r.id];
  for(const id of needed)assert(ids.has(id));
  if(r.decision==='runtime-evidence')assert(r.remainingEvidence.length);
  if(r.decision==='design-choice')assert(data.designQuestions.some(q=>q.reviewer===r.reviewer&&q.affectedIds.includes(r.id)));
}
for(const m of data.matrices){
  assert(m.branches.length&&m.evidence.length);
  for(const b of m.branches)for(const k of ['trigger','reads','writes','lifetime','error','common','separate'])assert(String(b[k]).trim());
}
assert.equal(data.counts.records,expected.length);
assert.equal(data.counts.withRemainingEvidence,data.resolutions.filter(r=>r.remainingEvidence.length).length);
const doc=read('docs/design/engineering/CRED-REUSE-DEEP-REVIEW.md');
for(const m of data.matrices)assert(doc.includes('### '+m.id+' '));
console.log(`PASS deep reuse review: ${expected.length} records, ${matrices.size} matrices, ${data.counts.withRemainingEvidence} explicit evidence gaps`);
