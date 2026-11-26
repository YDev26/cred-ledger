// 核对职责覆盖、源码/规则摘要和离线检索；不启动浏览器，不执行产品代码。
import fs from 'node:fs';
import path from 'node:path';
import vm from 'node:vm';
import assert from 'node:assert/strict';
import crypto from 'node:crypto';
import {fileURLToPath} from 'node:url';
const root=fileURLToPath(new URL('../../',import.meta.url));
const read=file=>fs.readFileSync(path.join(root,file),'utf8');
const data=JSON.parse(read('docs/guide/function-similarity.json'));
const inventory=JSON.parse(read('docs/guide/function-index.json'));
const hash=text=>crypto.createHash('sha256').update(text.replace(/\r\n/g,'\n')).digest('hex');
for(const [file,expected] of Object.entries(data.inputs))assert.equal(hash(read(file)),expected,'Stale similarity input: '+file);
// 即使索引和清单一起陈旧，也必须拒绝当前源码与索引摘要不符。
for(const file of inventory.files.filter(f=>/\.(cpp|h|mjs|js|ps1)$/.test(f.file)))assert.equal(hash(read(file.file)),file.sha256,'Stale source: '+file.file);
const definitions=inventory.symbols.filter(s=>!['declaration','callable-type','embedded-declaration'].includes(s.kind));
const known=new Map(definitions.map(s=>[s.id,s]));
const grouped=new Set();
for(const group of data.groups){
  assert(group.members.length>=2);
  for(const field of ['title','decision','shared','differences','target','verify'])assert(group[field]);
  assert.equal(new Set(group.members.map(m=>m.id)).size,group.members.length);
  for(const member of group.members){
    assert(known.has(member.id)); grouped.add(member.id);
    assert(member.role&&member.specs.length);
    assert.equal(member.bodyFingerprint,crypto.createHash('sha256').update(Buffer.from(read(member.file).replace(/\r\n/g,'\n')).subarray(member.start,member.end)).digest('hex'));
  }
}
const ungrouped=new Set(data.ungrouped.map(s=>s.id));
assert.deepEqual([...new Set([...grouped,...ungrouped])].sort(),[...known.keys()].sort());
assert([...grouped].every(id=>!ungrouped.has(id)));
assert.equal(data.counts.uniqueGroupedFunctions,grouped.size);
assert.equal(data.counts.allFunctionDefinitions,definitions.length);
assert.equal(data.counts.ungroupedFunctions,ungrouped.size);
assert.equal(data.counts.responsibilityGroups,data.groups.length);
assert.equal(data.counts.memberships,data.groups.reduce((n,g)=>n+g.members.length,0));
assert.equal(data.counts.retrievalPairs,data.retrievalPairs.length);
assert.equal(Object.values(data.layerCoverage).reduce((n,v)=>n+v.definitions,0),definitions.length);
for(const pair of data.retrievalPairs){assert(known.has(pair.left)&&known.has(pair.right));assert(pair.shapeScore>=.78);}
const html=read('docs/guide/function-similarity.html');
const payload=html.match(/<script type="application\/json" id="data">([\s\S]*?)<\/script>/)?.[1];
const code=html.match(/<\/script><script>([\s\S]*?)<\/script>/)?.[1];
assert.deepEqual(JSON.parse(payload),data);
const elements=new Map(['data','summary','query','mode','content'].map(id=>[id,{value:id==='mode'?'groups':'',textContent:id==='data'?payload:'',innerHTML:''}]));
vm.runInNewContext(code,{document:{getElementById:id=>elements.get(id)}},{timeout:3000});
assert(elements.get('content').innerHTML.includes('S01'));
elements.get('query').value='nonexistent-similarity-92851';elements.get('query').oninput();
assert.equal(elements.get('content').innerHTML,'');
elements.get('query').value='';elements.get('mode').value='pairs';elements.get('mode').onchange();
assert(elements.get('content').innerHTML.includes('待语义审阅'));
elements.get('mode').value='ungrouped';elements.get('query').value=data.ungrouped.at(-1).id;elements.get('query').oninput();
assert(elements.get('content').innerHTML.includes(data.ungrouped.at(-1).name.replaceAll('&','&amp;').replaceAll('<','&lt;').replaceAll('>','&gt;')));
const markdown=read('docs/design/engineering/CRED-FUNCTION-SIMILARITY.md');
for(const group of data.groups)assert(markdown.includes('### '+group.id+' '+group.title));
assert.equal((markdown.match(/\| <code>/g)||[]).length,data.counts.memberships);
console.log('PASS semantic similarity: source/rule fingerprints, complete partition, grouped membership, candidates and offline search');
