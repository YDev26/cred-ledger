// 审阅基线与当前实现分别验证，避免通过重新盖章旧结论掩盖源码变化。
import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
import assert from 'node:assert/strict';
export function reviewSnapshot(root){
  const current=p=>fs.readFileSync(path.join(root,p),'utf8').replace(/\r\n/g,'\n');
  const digest=text=>crypto.createHash('sha256').update(text).digest('hex');
  const ledger=JSON.parse(current('docs/design/engineering/CRED-REUSE-IMPLEMENTATION.json'));
  const raw=current(ledger.analysisBaselineFile);
  assert.equal(digest(raw),ledger.analysisBaselineSha256,'Review baseline changed');
  const baseline=JSON.parse(raw);
  const read=p=>baseline.artifacts[p]??current(p);
  const hash=p=>baseline.sourceHashes[p]??digest(read(p));
  const verify=(p,expected)=>{
    const actual=digest(current(p));let head=expected;
    for(const change of ledger.sourceTransitions||[]){
      if(change.file===p&&change.before===head){
        const entry=ledger.entries.find(e=>e.id===change.stage&&e.status==='verified')||
          (ledger.maintenance||[]).find(e=>e.id===change.stage&&e.status==='verified'&&e.kind==='test-harness'&&(p==='CMakeLists.txt'||p.startsWith('tests/')))||
          (ledger.corrections||[]).find(e=>e.id===change.stage&&e.status==='verified'&&e.kind==='bug-fix'&&e.reason&&e.verification?.length);
        assert(entry,'Unverified source transition');
        assert.equal(entry.sources?.[p],change.after,'Source transition evidence mismatch');
        head=change.after;
      }
    }
    assert.equal(actual,head,'Source changed without verified transition: '+p);
  };
  return {read,hash,verify,baseline};
}
