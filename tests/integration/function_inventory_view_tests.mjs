// 验证离线函数索引脚本与搜索交互；VM内只有最小DOM替身，不启动浏览器或执行产品脚本。
import fs from 'node:fs';
import path from 'node:path';
import vm from 'node:vm';
import assert from 'node:assert/strict';
import crypto from 'node:crypto';
import {fileURLToPath} from 'node:url';
const root=fileURLToPath(new URL('../../',import.meta.url));
const html=fs.readFileSync(path.join(root,'docs/guide/function-index.html'),'utf8');
const payload=html.match(/<script type="application\/json" id="data">([\s\S]*?)<\/script>/)?.[1];
const code=html.match(/<\/script><script>([\s\S]*?)<\/script>/)?.[1];
assert(payload&&code);
const data=JSON.parse(payload),elements=new Map();
const markdown=fs.readFileSync(path.join(root,'Index_1-All.md'),'utf8');
assert.deepEqual([...markdown.matchAll(/<!-- symbol:(.*?) -->/g)].map(match=>match[1]),data.symbols.map(symbol=>symbol.id),'Full Markdown index must include every current symbol in order');
assert.deepEqual(data,JSON.parse(fs.readFileSync(path.join(root,'docs/guide/function-index.json'),'utf8')),'HTML and machine inventory must match');
const actual=[];
function walk(directory){for(const entry of fs.readdirSync(path.join(root,directory),{withFileTypes:true})){const file=directory+'/'+entry.name;if(entry.isDirectory())walk(file);else if(entry.isFile()&&!/^INDEX_\d+\.md$/.test(entry.name))actual.push(file);}}
walk('src/pipeline');
assert.deepEqual(data.files.map(file=>file.file).sort(),actual.sort(),'Every current source/resource file must appear exactly once');
const hash=bytes=>crypto.createHash('sha256').update(bytes).digest('hex');
for(const item of data.files){
  let bytes=fs.readFileSync(path.join(root,item.file));
  if(/\.(cpp|h|mjs|js|ps1|jsonl|json|svg|manifest|rc|txt)$/.test(item.file))bytes=Buffer.from(bytes.toString('utf8').replace(/\r\n/g,'\n'));
  assert.equal(item.sha256,hash(bytes),'Stale function inventory: '+item.file);
}
for(const [file,expected] of Object.entries(data.extractor))assert.equal(hash(Buffer.from(fs.readFileSync(path.join(root,file),'utf8').replace(/\r\n/g,'\n'))),expected,'Stale extractor: '+file);
for(const id of ['data','counts','query','kind','group','status','rows'])elements.set(id,{value:'',textContent:id==='data'?payload:'',innerHTML:'',options:[],add(value){this.options.push(value);}});
const context={document:{getElementById:id=>elements.get(id)},Option:function(text,value){this.text=text;this.value=value;}};
vm.runInNewContext(code,context,{timeout:3000});
assert(elements.get('status').textContent.includes(String(data.symbols.length)));
assert(elements.get('rows').innerHTML.includes('<tr>'));
elements.get('query').value='json_string';elements.get('query').oninput();
assert(elements.get('rows').innerHTML.includes('json_string'));
elements.get('query').value='no-such-symbol-89321';elements.get('query').oninput();
assert.equal(elements.get('rows').innerHTML,'');
elements.get('query').value='';elements.get('group').value='F25';elements.get('kind').value='definition';elements.get('group').onchange();
assert(elements.get('rows').innerHTML.includes('gateway_config_files'));
assert(!elements.get('rows').innerHTML.includes('SaveRow'));
assert.equal(data.errors.length,0);
console.log('PASS function inventory: source/extractor hashes, full file coverage, view syntax, search, group/type filters and parse status');
