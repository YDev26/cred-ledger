// 离线指南生成流水线：Markdown／模板／配置 → 转义与编排 → 产品清单／摘要 → HTML 与 manifest。
// 原 Markdown 仍是可编辑正文；--check 重算并比较，不写文件，不替人工审阅作结论。
// 渲染器只支持本项目需要的 Markdown 子集；新增语法要核对转义、相对链接和组合页锚点。

// 由 Markdown 源编排离线页；生成摘要覆盖生成器、模板、来源和实际源码统计。
import fs from 'node:fs';
import path from 'node:path';
import crypto from 'node:crypto';
import {fileURLToPath} from 'node:url';
const hash=value=>crypto.createHash('sha256').update(value).digest('hex');
export const escapeHtml=s=>String(s).replaceAll('&','&amp;').replaceAll('<','&lt;').replaceAll('>','&gt;').replaceAll('"','&quot;').replaceAll("'",'&#39;');
export function headingId(s){return s.toLowerCase().replace(/<[^>]*>/g,'').replace(/[^\p{L}\p{N}_\-\s]/gu,'').trim().replace(/\s/g,'-');}
// 先把代码／链接保存成片段，再转义剩余正文，防止原文被浏览器当作标签执行。
// 相对链接从来源文档换算到 docs/guide；同节锚点附加来源前缀，避免多篇 h2 重名。
function inline(text,source,prefix=''){
 const fragments=[];
 const token=value=>`\u0000${fragments.push(value)-1}\u0000`;
 let s=text.replace(/`([^`]+)`/g,(_,code)=>token(`<code>${escapeHtml(code)}</code>`));
 s=s.replace(/(!?)\[([^\]]+)\]\(([^\s)]+)\)/g,(_,image,label,url)=>{
  if(!/^(?:https?:|mailto:|#)/.test(url)){
   const [target,anchor]=url.split('#');
   url=path.posix.relative('docs/guide',path.posix.normalize(path.posix.join(path.posix.dirname(source),target)))+(anchor?'#'+anchor:'');
  }
  if(url.startsWith('#'))url='#'+prefix+url.slice(1);
  if(!/^(?:https?:|mailto:|#|\.{0,2}\/|[\w%\-])/i.test(url)||/^(?:javascript|data):/i.test(url))return escapeHtml(label);
  return token(image?`<img alt="${escapeHtml(label)}" src="${escapeHtml(url)}">`:`<a href="${escapeHtml(url)}">${escapeHtml(label)}</a>`);
 });
 s=escapeHtml(s).replace(/\*\*([^*]+)\*\*/g,'<strong>$1</strong>');
 return s.replace(/\u0000(\d+)\u0000/g,(_,i)=>fragments[Number(i)]);
}
// 单次逐行渲染：状态区分代码围栏、段落、列表、表格；每次换块先关闭上个块。
// 不读取文件；source 只用于相对链接，prefix 只用于组合页面中唯一的标题 ID。
export function renderMarkdown(markdown,source,prefix=''){
 const references=new Map([...markdown.matchAll(/^\[([^\]]+)\]:\s*(\S+)/gm)].map(m=>[m[1].toLowerCase(),m[2]]));
 const lines=markdown.replace(/^\uFEFF/,'').split(/\r?\n/),out=[];
 let code=null,paragraph=[],list=false,table=false;
 const flush=()=>{if(paragraph.length){out.push(`<p>${inline(paragraph.join(' '),source,prefix)}</p>`);paragraph=[];}};
 const close=()=>{if(list){out.push('</ul>');list=false;}if(table){out.push('</tbody></table>');table=false;}};
 for(let i=0;i<lines.length;i++){
  let line=lines[i];
  if(code===null&&!/^```/.test(line))line=line.replace(/\[([^\]]+)\]\[([^\]]*)\]/g,(_,label,id)=>{const url=references.get((id||label).toLowerCase());return url?'['+label+']('+url+')':'['+label+']';});
  if(/^```/.test(line)){flush();close();if(code!==null){out.push(`<pre><code>${escapeHtml(code.join('\n'))}</code></pre>`);code=null;}else code=[];continue;}
  if(code!==null){code.push(line);continue;}
  const heading=/^(#{1,6})\s+(.+)$/.exec(line);
  if(heading){flush();close();out.push(`<h${heading[1].length} id="${prefix+headingId(heading[2])}">${inline(heading[2],source,prefix)}</h${heading[1].length}>`);continue;}
  if(/^\s*\|/.test(line)){
   flush();if(list){out.push('</ul>');list=false;}
   const cells=line.trim().replace(/^\||\|$/g,'').split('|').map(c=>c.trim());
   if(cells.every(c=>/^:?-+:?$/.test(c)))continue;
   if(!table){out.push('<table><tbody>');table=true;}
   out.push('<tr>'+cells.map(c=>`<td>${inline(c,source,prefix)}</td>`).join('')+'</tr>');continue;
  }
  if(/^\s*[-*]\s+/.test(line)){flush();if(table){out.push('</tbody></table>');table=false;}if(!list){out.push('<ul>');list=true;}out.push(`<li>${inline(line.replace(/^\s*[-*]\s+/,''),source,prefix)}</li>`);continue;}
  if(!line.trim()){flush();close();continue;}
  if(/^\[[^\]]+\]:/.test(line))continue;
  if(line.startsWith('>')){flush();close();out.push(`<blockquote>${inline(line.replace(/^>\s?/,''),source,prefix)}</blockquote>`);continue;}
  paragraph.push(line);
 }
 flush();close();if(code!==null)out.push(`<pre><code>${escapeHtml(code.join('\n'))}</code></pre>`);
 return out.join('\n');
}
// 从真实源码树构建当前快照，排除 vendor／INDEX；文本按 LF 哈希，二进制按字节哈希。
// 返回值留给调用方决定写入；摘要可发现内容漂移，不能证明安全、功能或人工已经确认。
export function buildGuide(root){
 const configPath='docs/guide/sources.json',config=JSON.parse(fs.readFileSync(path.join(root,configPath),'utf8'));
 const inputs=[configPath,'scripts/dev/generate-guide.mjs','scripts/dev/guide-template.html',...config.sources.map(s=>s.path)];
 // Git 在不同设备转换文本换行时，内容摘要与生成页面仍保持一致。
 const read=f=>fs.readFileSync(path.join(root,f),'utf8').replace(/\r\n/g,'\n');
 const sections=config.sources.map((s,i)=>{
  const rendered=renderMarkdown(read(s.path),s.path,`section-${i}-`);
  const headings=[...rendered.matchAll(/<h2 id="([^"]+)">([\s\S]*?)<\/h2>/g)];
  const contents=headings.length?`<div class="section-toc" aria-label="本节目录">${headings.map(m=>`<a href="#${m[1]}">${m[2].replace(/<[^>]*>/g,'')}</a>`).join(' ')}</div>`:'';
  return `<section id="section-${i}"><details${s.collapsed?'':' open'}><summary>${escapeHtml(s.title)}</summary><p class="source">权威来源：<a href="${escapeHtml(path.posix.relative('docs/guide',s.path))}">${escapeHtml(s.path)}</a></p>${contents}${rendered}</details></section>`;
 }).join('\n');
 const ownedFiles=[];
 function walk(dir){if(!fs.existsSync(path.join(root,dir)))return;for(const e of fs.readdirSync(path.join(root,dir),{withFileTypes:true})){const f=`${dir}/${e.name}`;if(f==='src/vendor')continue;if(e.isDirectory())walk(f);else if(e.isFile()&&!/^INDEX_\d+\.md$/.test(e.name))ownedFiles.push(f);}}
 walk('src');ownedFiles.sort();
 const codePattern=/\.(?:c|cc|cpp|cxx|h|hh|hpp|hxx|mjs|cjs|js|ts|tsx|jsx|py|ps1|psm1|psd1|bat|cmd|sh|inc|rc)$/i;
 const sourceFiles=ownedFiles.filter(f=>codePattern.test(f));
 const dataDirectory='src/pipeline/L2-Common/assets';
 const dataFiles=fs.readdirSync(path.join(root,dataDirectory),{recursive:true}).filter(f=>f.endsWith('.jsonl')).sort().map(f=>dataDirectory+'/'+f.replaceAll('\\','/'));
 const lineCount=f=>{const source=read(f).toString('utf8');return source?source.replace(/\r\n/g,'\n').replace(/\n$/,'').split('\n').length:0;};
 const dataLines=dataFiles.reduce((n,f)=>n+lineCount(f),0);
 const manifest={version:2,inputs:Object.fromEntries(inputs.map(f=>[f,hash(read(f))])),sourceFiles:Object.fromEntries(sourceFiles.map(f=>[f,hash(read(f))])),statistics:{files:sourceFiles.length,lines:sourceFiles.reduce((n,f)=>n+lineCount(f),0)}};
 manifest.productData=Object.fromEntries(dataFiles.map(f=>[f,hash(read(f))]));manifest.statistics.dataLines=dataLines;
 // 审阅清单包括代码、声明式契约及二进制资源，不把目录移动或资源遗漏当作减负。
 manifest.reviewFiles=Object.fromEntries(ownedFiles.map(f=>{
  const text=codePattern.test(f)||/\.(?:jsonl?|svg|xml|manifest|md|txt|cmake)$/i.test(f);
  return [f,{sha256:hash(text?read(f):fs.readFileSync(path.join(root,f))),hashMode:text?'normalized-text':'bytes',lines:text?lineCount(f):null}];
 }));
 manifest.reviewSnapshot=hash(JSON.stringify(manifest.reviewFiles));
 const groups=new Map();
 for(const f of ownedFiles){
  const group=f.startsWith(dataDirectory+'/')?dataDirectory:f.startsWith('src/pipeline/')?f.split('/').slice(0,3).join('/'):path.posix.dirname(f);
  if(!groups.has(group))groups.set(group,[]);groups.get(group).push(f);
 }
 // 每个分支只链接其直接职责索引；行数／摘要从文件读取，不维护另一套手写文件清单。
 const review=[...groups].map(([group,files])=>{
  const index=`${group}/INDEX_${group.split('/').length}.md`;
  const map=fs.existsSync(path.join(root,index))?` · <a href="${escapeHtml(path.posix.relative('docs/guide',index))}">职责与下一跳</a>`:'';
  const rows=files.map(f=>{const item=manifest.reviewFiles[f];return `<tr><td><a href="${escapeHtml(path.posix.relative('docs/guide',f))}">${escapeHtml(f)}</a></td><td>${item.lines===null?'二进制':item.lines}</td><td><code title="${item.sha256}">${item.sha256.slice(0,12)}</code></td></tr>`;}).join('\n');
  return `<details class="review-group"><summary>${escapeHtml(group)} · ${files.length} 文件${map}</summary><table><thead><tr><th scope="col">文件</th><th scope="col">物理行</th><th scope="col">SHA256 前 12 位</th></tr></thead><tbody>${rows}</tbody></table></details>`;
 }).join('\n');
 const navigation=config.sources.map((s,i)=>`<a href="#section-${i}">${escapeHtml(s.title)}</a>`).join(' ');
 const html=read('scripts/dev/guide-template.html').toString('utf8').replace('{{NAVIGATION}}',navigation).replace('{{STATISTICS}}',`自有产品源码 ${manifest.statistics.files} 文件 / ${manifest.statistics.lines} 行；打包 JSONL ${dataLines} 行；合计 ${manifest.statistics.lines+dataLines} 行（排除 vendor）`).replace('{{CONTENT}}',sections).replace('{{REVIEW}}',review).replace('{{REVIEW_COUNT}}',String(ownedFiles.length)).replace('{{REVIEW_SNAPSHOT}}',manifest.reviewSnapshot);
 return {html,manifest:JSON.stringify(manifest,null,2)+'\n'};
}
// 检查模式严格只读；缺文件和真实内容差异都报 GENERATED_STALE，CRLF 转换本身不算漂移。
export function checkGuide(root){
 const expected=buildGuide(root),errors=[];
 for(const [file,content] of [['docs/guide/index.html',expected.html],['docs/guide/manifest.json',expected.manifest]])if(!fs.existsSync(path.join(root,file))||fs.readFileSync(path.join(root,file),'utf8').replace(/\r\n/g,'\n')!==content)errors.push(`GENERATED_STALE ${file}`);
 return errors;
}
if(process.argv[1]&&path.resolve(process.argv[1])===fileURLToPath(import.meta.url)){
 try{
  const at=process.argv.indexOf('--root'),root=at>=0?path.resolve(process.argv[at+1]):fileURLToPath(new URL('../../',import.meta.url));
  if(process.argv.includes('--check')){const errors=checkGuide(root);for(const e of errors)console.error(e);if(errors.length)process.exitCode=1;else console.log('PASS guide: sources, generator, template and output agree');}
  else {const result=buildGuide(root);fs.writeFileSync(path.join(root,'docs/guide/index.html'),result.html);fs.writeFileSync(path.join(root,'docs/guide/manifest.json'),result.manifest);console.log('Generated docs/guide/index.html and manifest.json');}
 }catch(error){console.error(`GUIDE_ERROR ${error.message}`);process.exitCode=1;}
}
