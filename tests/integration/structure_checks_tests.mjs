// 结构/离线指南检查器的合成仓库回归，每组先建合法完整夹具再故意破坏一条约束。
// 断言非零退出码同时核对具体错误集合，防止无关坏链接导致“预期反例”假通过。
// 还验证审阅文件/二进制摘要、增删漂移、CRLF 稳定、片段唯一性和 --check 只读行为。
// 所有文件在独占临时根，复制的是仓内生成工具/模板；不检查或修改真实用户的 .gitconfig 内容。
// 独立虚构仓库验证检查器，逐项破坏并核对明确原因，避免另一错误造成假通过。
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import assert from 'node:assert/strict';
import crypto from 'node:crypto';
import {spawnSync} from 'node:child_process';
import {fileURLToPath} from 'node:url';
import {buildGuide,checkGuide,renderMarkdown} from '../../scripts/dev/generate-guide.mjs';
import {checkRepository} from '../../scripts/checks/structure-check.mjs';
const repo=fileURLToPath(new URL('../../',import.meta.url));
const temp=fs.mkdtempSync(path.join(os.tmpdir(),'cred-structure-'));
const put=(root,file,text)=>{fs.mkdirSync(path.dirname(path.join(root,file)),{recursive:true});fs.writeFileSync(path.join(root,file),text);};
// 按当前真实布局创建最小可通过结构的虚构树，生成前后索引有序建立，作为每个反例的干净基线。
function fixture(name){
 const root=path.join(temp,name);fs.mkdirSync(root);
 const dirs=['src','src/pipeline','src/pipeline/L2-Common','src/pipeline/L2-Common/assets','tests','docs','examples','scripts','scripts/checks','scripts/dev','docs/guide','docs/design'];
 for(const d of dirs)fs.mkdirSync(path.join(root,d),{recursive:true});
 put(root,'README.md','# 测试入口\n\n[文档](docs/design/demo.md)\n');put(root,'AGENTS.md','# Fixture contract\n');
 put(root,'docs/design/demo.md','# 中文示例\n\n> 文件版号：v1 · 状态：虚构 · 来源：本测试\n\n## 数据流\n\n`<secret>` & 文本。\n');
 put(root,'scripts/checks/structure-registry.json',JSON.stringify({directories:dirs,exemptDirectories:[],optionalExternalRoots:['../DevelopmentExample/']}));
 for(const file of ['scripts/dev/generate-guide.mjs','scripts/dev/guide-template.html'])put(root,file,fs.readFileSync(path.join(repo,file)));
 put(root,'docs/guide/sources.json',JSON.stringify({sources:[{title:'中文说明',path:'docs/design/demo.md'}]}));
 put(root,'src/pipeline/L2-Common/assets/demo.jsonl','{"title":"示例"}\n');
 put(root,'src/pipeline/L2-Common/demo.cpp','// synthetic product\nint example = 1;\n');
 put(root,'src/pipeline/L2-Common/assets/demo.svg','<svg xmlns="http://www.w3.org/2000/svg"></svg>\n');
 put(root,'src/pipeline/L2-Common/assets/demo.ico',Buffer.from([0,0,1,0,255]));
 const generated=buildGuide(root);put(root,'docs/guide/index.html',generated.html);put(root,'docs/guide/manifest.json',generated.manifest);
 const manifest=JSON.parse(generated.manifest);
 assert.deepEqual(Object.keys(manifest.productData),['src/pipeline/L2-Common/assets/demo.jsonl']);
 assert.equal(manifest.statistics.dataLines,1);
 assert.equal(manifest.version,2);
 assert.deepEqual(Object.keys(manifest.reviewFiles),[
  'src/pipeline/L2-Common/assets/demo.ico','src/pipeline/L2-Common/assets/demo.jsonl',
  'src/pipeline/L2-Common/assets/demo.svg','src/pipeline/L2-Common/demo.cpp'
 ]);
 assert.equal(manifest.reviewFiles['src/pipeline/L2-Common/demo.cpp'].lines,2);
 assert.equal(manifest.reviewFiles['src/pipeline/L2-Common/assets/demo.ico'].lines,null);
 assert.equal(manifest.reviewFiles['src/pipeline/L2-Common/assets/demo.ico'].hashMode,'bytes');
 assert.equal(manifest.reviewFiles['src/pipeline/L2-Common/assets/demo.ico'].sha256,crypto.createHash('sha256').update(Buffer.from([0,0,1,0,255])).digest('hex'));
 assert.match(manifest.reviewSnapshot,/^[a-f0-9]{64}$/);
 for(const f of Object.keys(manifest.reviewFiles))assert(generated.html.includes(`href="${path.posix.relative('docs/guide',f)}"`),f+': review file must be linked');
 assert(generated.html.includes('没有自动勾选的“已审阅”'));
 for(const d of dirs){const index=`INDEX_${d.split('/').length}.md`;const children=fs.readdirSync(path.join(root,d));put(root,`${d}/${index}`,'# 测试导航\n\n'+children.map(c=>`[${c}](${c})`).join('\n'));}
 // 清单中的“职责与下一跳”链接以实际索引为准，待夹具索引就绪再生成最终页面。
 const indexed=buildGuide(root);put(root,'docs/guide/index.html',indexed.html);put(root,'docs/guide/manifest.json',indexed.manifest);
 assert.deepEqual(checkRepository(root).errors,[],`${name}: baseline must be valid`);return root;
}
// 不仅需要期望错误出现，还限制允许附带的相关错误码，避免检查器完全失效仍被认为通过。
function mustFail(name,mutate,expected){
 const root=fixture(name);mutate(root);
 const result=spawnSync(process.execPath,[path.join(repo,'scripts/checks/structure-check.mjs'),'--root',root],{encoding:'utf8',windowsHide:true});
 assert.equal(result.status,1,`${name}: must return nonzero`);
 const errors=(result.stderr||'').trim().split(/\r?\n/).map(e=>e.split(' ')[0]);
 assert(errors.includes(expected),`${name}: expected ${expected}, got ${errors}`);
 const allowed={UNREGISTERED_ROOT:['UNREGISTERED_ROOT'],ROOT_BUDGET:['ROOT_BUDGET','UNREGISTERED_ROOT'],DIRECTORY_UNREGISTERED:['DIRECTORY_UNREGISTERED','INDEX_MISSING','INDEX_INVENTORY'],LINK_BROKEN:['LINK_BROKEN'],INDEX_DEPTH:['INDEX_DEPTH','INDEX_MISSING'],GENERATED_STALE:['GENERATED_STALE'],DOCUMENT_METADATA:['DOCUMENT_METADATA','GENERATED_STALE']};
 assert(errors.every(code=>allowed[expected].includes(code)),name+': unrelated failures '+errors);
 console.log(`PASS ${name}: exit=1 ${expected}`);
}
try{
 // Windows 克隆可转换生成文件行尾；检查应只读接受，仍拒绝真实内容漂移。
 const windows=fixture('windows-line-endings');
 for(const file of ['docs/guide/index.html','docs/guide/manifest.json']){
  const full=path.join(windows,file);fs.writeFileSync(full,fs.readFileSync(full,'utf8').replace(/\n/g,'\r\n'));
 }
 assert.deepEqual(checkRepository(windows).errors,[]);
 const windowsBefore=fs.readFileSync(path.join(windows,'docs/guide/index.html'));
 const windowsCheck=spawnSync(process.execPath,[path.join(repo,'scripts/dev/generate-guide.mjs'),'--root',windows,'--check'],{encoding:'utf8',windowsHide:true});
 assert.equal(windowsCheck.status,0);assert.deepEqual(fs.readFileSync(path.join(windows,'docs/guide/index.html')),windowsBefore);
 console.log('PASS Windows CRLF: generated outputs remain valid and --check stays read-only');
 // 审阅范围独立于扩展名代码统计：文件增删、源码和二进制资源变化都应令旧快照失效。
// 审阅快照覆盖 owned 代码/数据/资源；改变 binary 的一个字节也必须失效，vendor 则排除。
 const inventory=fixture('review-inventory');
 const beforeInventory=JSON.parse(buildGuide(inventory).manifest);
 const add='src/pipeline/L2-Common/added.h';put(inventory,add,'// new owned file\n');
 const added=JSON.parse(buildGuide(inventory).manifest);
 assert(added.reviewFiles[add]);assert.notEqual(added.reviewSnapshot,beforeInventory.reviewSnapshot);
 assert.deepEqual(checkGuide(inventory),['GENERATED_STALE docs/guide/index.html','GENERATED_STALE docs/guide/manifest.json']);
 fs.rmSync(path.join(inventory,add));
 assert.deepEqual(checkGuide(inventory),[]);
 const removed='src/pipeline/L2-Common/demo.cpp';fs.rmSync(path.join(inventory,removed));
 const missing=JSON.parse(buildGuide(inventory).manifest);
 assert(!missing.reviewFiles[removed]);assert.notEqual(missing.reviewSnapshot,beforeInventory.reviewSnapshot);assert.equal(checkGuide(inventory).length,2);
 put(inventory,removed,'// synthetic product\nint example = 2;\n');
 assert.notEqual(JSON.parse(buildGuide(inventory).manifest).reviewFiles[removed].sha256,beforeInventory.reviewFiles[removed].sha256);
 assert.equal(checkGuide(inventory).length,2);
 put(inventory,removed,'// synthetic product\r\nint example = 1;\r\n');
 assert.deepEqual(checkGuide(inventory),[]);
 put(inventory,'src/pipeline/L2-Common/assets/demo.ico',Buffer.from([0,0,1,0,254]));
 const resource=JSON.parse(buildGuide(inventory).manifest);
 assert.notEqual(resource.reviewSnapshot,beforeInventory.reviewSnapshot);assert.equal(checkGuide(inventory).length,2);
 put(inventory,'src/pipeline/L2-Common/assets/demo.ico',Buffer.from([0,0,1,0,255]));
 put(inventory,'src/vendor/upstream.cpp','// upstream fixture\n');
 assert.deepEqual(checkGuide(inventory),[]);
 assert(!Object.keys(JSON.parse(buildGuide(inventory).manifest).reviewFiles).some(f=>f.startsWith('src/vendor/')));
 console.log('PASS review inventory: every owned code/data/resource linked; add/remove/content/binary drift detected; CRLF stable; vendor excluded');
// 同文档重复编排时用节命名空间避免重复 id，检查每个本地片段链接都有目标。
 const sections=fixture('section-fragments');
 put(sections,'docs/guide/sources.json',JSON.stringify({sources:[
  {title:'First',path:'docs/design/demo.md'},
  {title:'Second',path:'docs/design/demo.md',collapsed:true}
 ]}));
 fs.appendFileSync(path.join(sections,'docs/design/demo.md'),'\n[本节](#数据流)\n');
 const sectionHtml=buildGuide(sections).html;
 assert.match(sectionHtml,/<section id="section-0"><details open>/);
 assert.match(sectionHtml,/<section id="section-1"><details>/);
 for(const id of ['section-0-数据流','section-1-数据流']){
  assert(sectionHtml.includes(`id="${id}"`));assert(sectionHtml.includes(`href="#${id}"`));
 }
 const ids=[...sectionHtml.matchAll(/\bid="([^"]+)"/g)].map(m=>m[1]);
 assert.equal(new Set(ids).size,ids.length,'combined sources must not duplicate heading IDs');
 for(const m of sectionHtml.matchAll(/href="#([^"]+)"/g))assert(ids.includes(m[1]),'missing local fragment '+m[1]);
 console.log('PASS source navigation: namespaced heading fragments resolve and collapsed sections retain content');
 // 精确可选本机项：无此文件、准确文件名、未知近似名与 16 项预算分别验证。
// 只准准确的可选本机文件名；近似名仍算未登记项，不能借忽略模式绕过根预算。
 const optional=fixture('optional-config');
 assert.deepEqual(checkRepository(optional).errors,[]);
 const fixed=['CMakeLists.txt','CMakePresets.json','build','.git','.vscode','.gitattributes','.gitignore'];
 for(const item of fixed)put(optional,item,'fixture');
 assert.equal(fs.readdirSync(optional).length,14);
 put(optional,'.gitconfig','synthetic configuration; do not inspect');
 assert.equal(fs.readdirSync(optional).length,15);
 assert.deepEqual(checkRepository(optional).errors,[]);
 assert(checkRepository(optional).notes.some(n=>n.startsWith('OPTIONAL_LOCAL .gitconfig')));
 put(optional,'.gitconfig-other','fixture');
 const extra=checkRepository(optional).errors;
 assert(extra.some(e=>e.startsWith('ROOT_BUDGET')));
 assert(extra.some(e=>e.startsWith('UNREGISTERED_ROOT .gitconfig-other')));
 mustFail('unknown-root',r=>put(r,'.unknown','fixture'),'UNREGISTERED_ROOT');
 console.log('PASS optional .gitconfig: absent/15 accepted, unknown name rejected, 16-item budget retained');
 mustFail('root-budget',r=>{for(let i=0;i<9;i++)put(r,`extra-${i}.txt`,'fixture');},'ROOT_BUDGET');
 mustFail('unregistered-directory',r=>fs.mkdirSync(path.join(r,'docs/unregistered')),'DIRECTORY_UNREGISTERED');
 mustFail('broken-link',r=>fs.appendFileSync(path.join(r,'README.md'),'\n[missing](docs/missing.md)\n'),'LINK_BROKEN');
 mustFail('wrong-depth',r=>fs.renameSync(path.join(r,'docs/design/INDEX_2.md'),path.join(r,'docs/design/INDEX_8.md')),'INDEX_DEPTH');
 mustFail('stale-source',r=>fs.appendFileSync(path.join(r,'docs/design/demo.md'),'\n新增来源内容\n'),'GENERATED_STALE');
 mustFail('stale-product-data',r=>fs.appendFileSync(path.join(r,'src/pipeline/L2-Common/assets/demo.jsonl'),'{"field":"新增"}\n'),'GENERATED_STALE');
 mustFail('missing-metadata',r=>put(r,'docs/design/demo.md','# 不完整文档\n'),'DOCUMENT_METADATA');
// 故意制造漂移后运行 --check，旧生成物字节必须保持，不能让检查器偷偷修复后声称通过。
 const root=fixture('read-only');const before=fs.readFileSync(path.join(root,'docs/guide/index.html'));
 fs.appendFileSync(path.join(root,'scripts/dev/guide-template.html'),'\n<!-- changed -->');
 const check=spawnSync(process.execPath,[path.join(repo,'scripts/dev/generate-guide.mjs'),'--root',root,'--check'],{encoding:'utf8',windowsHide:true});
 assert.equal(check.status,1);assert.match(check.stderr,/GENERATED_STALE/);assert.deepEqual(fs.readFileSync(path.join(root,'docs/guide/index.html')),before);
 const html=renderMarkdown('# 中文 <标题>\n\n[返回](../README.md)\n\n```text\n<script>&秘密\n```','docs/guide/demo.md');
 assert.match(html,/中文 &lt;标题&gt;/);assert.match(html,/&lt;script&gt;&amp;秘密/);assert.match(html,/href="..\/README.md"/);assert(!html.includes('<script>'));
 assert.match(renderMarkdown('[注册表][registry]\n\n[registry]: ../README.md','docs/guide/demo.md'), /href="..\/README.md"/);
 console.log('PASS rendering: Chinese, code escaping, local links; --check leaves outputs unchanged');
}finally{fs.rmSync(temp,{recursive:true,force:true});}
