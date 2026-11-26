// 仓库导航检查流水线：根项 → 目录登记／深度 → Markdown 链接 → 指南漂移／离线资源。
// 现行规则来自本项目；历史字面路径和明确可选参考只作说明，不自动删除或改写用户材料。
// 它证明可定位与生成一致性，不证明文档语义正确、模型遵守阅读顺序或功能已经验收。

// 规则来自本项目执行计划：只检查，不修改；历史字面路径与可选外部文献单独报告。
import fs from 'node:fs';
import path from 'node:path';
import {fileURLToPath} from 'node:url';
import {checkGuide,headingId} from '../dev/generate-guide.mjs';
const rootItems=['README.md','AGENTS.md','Index_1-All.md','CMakeLists.txt','CMakePresets.json','LICENSE','src','tests','docs','examples','scripts','build','.git','.vscode','.gitattributes','.gitignore'];
// 只读取 root 下文件，汇总 errors 与去重 notes；调用方必须检查 errors，不能只看有输出。
export function checkRepository(root){
 const errors=[],notes=[];
 const fail=(code,detail)=>errors.push(`${code} ${detail}`);
 const read=f=>fs.readFileSync(path.join(root,f),'utf8');
 const exists=f=>fs.existsSync(path.join(root,f));
 const roots=fs.readdirSync(root);
 if(roots.length>=16)fail('ROOT_BUDGET',`${roots.length} direct items, required <16`);
 // 仅登记准确的本机可选文件；不读取内容，仍计入根预算。
 if(roots.includes('.gitconfig'))notes.push('OPTIONAL_LOCAL .gitconfig (content not inspected)');
 for(const item of roots.filter(x=>!rootItems.includes(x)&&x!=='.gitconfig'))fail('UNREGISTERED_ROOT',`${item} (local material: report, do not delete automatically)`);
 let config;
 try{config=JSON.parse(read('scripts/checks/structure-registry.json'));}catch(e){fail('REGISTRY_MISSING',e.message);return {errors,notes};}
 const dirs=[];
 function walk(dir){
  dirs.push(dir);
  for(const e of fs.readdirSync(path.join(root,dir),{withFileTypes:true}))if(e.isDirectory()){
   const child=`${dir}/${e.name}`;
   if((config.generatedDirectoryNames||[]).includes(e.name)){notes.push(`LOCAL_GENERATED ${child}`);continue;}
   if(!config.exemptDirectories.includes(child))walk(child);
  }
 }
 for(const dir of ['src','tests','docs','examples','scripts'])if(exists(dir))walk(dir);else fail('DIRECTORY_MISSING',dir);
 for(const dir of dirs){
  const index=`INDEX_${dir.split('/').length}.md`,indexFile=`${dir}/${index}`;
  if(!config.directories.includes(dir))fail('DIRECTORY_UNREGISTERED',dir);
  for(const name of fs.readdirSync(path.join(root,dir)).filter(n=>/^INDEX_\d+\.md$/.test(n)))if(name!==index)fail('INDEX_DEPTH',`${dir}/${name}, expected ${index}`);
  if(!exists(indexFile)){fail('INDEX_MISSING',indexFile);continue;}
  const text=read(indexFile);
  for(const entry of fs.readdirSync(path.join(root,dir)))if(entry!==index&&!(config.generatedDirectoryNames||[]).includes(entry)&&!text.includes(`[${entry}`))fail('INDEX_INVENTORY',`${dir}/${entry}`);
 }
 for(const dir of config.directories)if(!exists(dir))fail('DIRECTORY_MISSING',dir);
 // 索引清单和任务直达链接职责不同：前者按目录核对直接子项，后者允许跨层定位。
 const markdown=['README.md','AGENTS.md'];
 if(exists('Index_1-All.md'))markdown.push('Index_1-All.md');
 for(const dir of dirs)for(const e of fs.readdirSync(path.join(root,dir),{withFileTypes:true}))if(e.isFile()&&e.name.endsWith('.md'))markdown.push(`${dir}/${e.name}`);
 for(const file of markdown){
  if(!exists(file)){fail('FILE_MISSING',file);continue;}
  const raw=read(file);
  if(file.startsWith('docs/design/')&&!path.basename(file).startsWith('INDEX_')&&!/文件版号：v\d+[\s\S]*状态：[\s\S]*来源：/.test(raw))fail('DOCUMENT_METADATA',file);
  // 代码围栏／行内代码里的示例字面值不当成导航；正文链接才检查存在性和 Markdown 标题。
  const text=raw.replace(/```[^\n]*\n[\s\S]*?```/g,'').replace(/`[^`\n]*`/g,'');
  const references=new Map([...text.matchAll(/^\[([^\]]+)\]:\s*(\S+)/gm)].map(m=>[m[1].toLowerCase(),m[2]]));
  const urls=[...text.matchAll(/!?\[[^\]]*\]\(([^\s)]+)(?:\s+"[^"]*")?\)/g)].map(m=>m[1]);
  for(const m of text.matchAll(/!?\[([^\]]+)\]\[([^\]]*)\]/g)){
   const label=(m[2]||m[1]).toLowerCase();if(!references.has(label))fail('LINK_REFERENCE',`${file}: ${label}`);else urls.push(references.get(label));
  }
  for(const url of urls){
   if(/^(https?:|mailto:)/i.test(url))continue;
   if(/^[a-z]+:/i.test(url)){fail('LINK_SCHEME',`${file}: ${url}`);continue;}
   const [target,fragment]=url.split('#');
   let decoded;
   try{decoded=decodeURIComponent(target);}catch{fail('LINK_ENCODING',`${file}: ${url}`);continue;}
   const full=path.resolve(root,path.posix.dirname(file),decoded);
   const relative=path.relative(root,full).replaceAll('\\','/');
   if(relative==='..'||relative.startsWith('../')){
    if(config.optionalExternalRoots.some(prefix=>relative.startsWith(prefix))){notes.push(`OPTIONAL_EXTERNAL ${file}: ${relative}`);continue;}
    fail('LINK_OUTSIDE',`${file}: ${url}`);continue;
   }
   if(!fs.existsSync(full)){fail('LINK_BROKEN',`${file}: ${url}`);continue;}
   if(fragment&&full.endsWith('.md')){
    const anchors=[...fs.readFileSync(full,'utf8').matchAll(/^#{1,6}\s+(.+)$/gm)].map(m=>headingId(m[1]));
    if(!anchors.includes(decodeURIComponent(fragment)))fail('LINK_ANCHOR',`${file}: ${url}`);
   }
  }
  if(file.startsWith('docs/log/history/'))notes.push(`HISTORICAL_LITERAL ${file}: original commands and paths interpreted by migration receipt`);
 }
 try{errors.push(...checkGuide(root));}catch(e){fail('GENERATED_ERROR',e.message);}
 if(exists('docs/guide/index.html')){
  const html=read('docs/guide/index.html');
  for(const match of html.matchAll(/(?:href|src)="([^"]+)"/g)){
   const url=match[1].replaceAll('&amp;','&');
   if(/^(?:https?:|mailto:|#)/.test(url))continue;
   const target=path.resolve(root,'docs/guide',decodeURIComponent(url.split('#')[0]));
   const relative=path.relative(root,target).replaceAll('\\','/');
   if(relative.startsWith('../')){if(!config.optionalExternalRoots.some(prefix=>relative.startsWith(prefix)))fail('HTML_LINK_OUTSIDE',url);}
   else if(!fs.existsSync(target))fail('HTML_LINK_BROKEN',url);
  }
  if(/<(?:script|link)\b[^>]*(?:src|href)\s*=\s*["']https?:/i.test(html)||/<img\b[^>]*src=["']https?:/i.test(html))fail('OFFLINE_DEPENDENCY','docs/guide/index.html');
 }
 return {errors,notes:[...new Set(notes)]};
}
if(process.argv[1]&&path.resolve(process.argv[1])===fileURLToPath(import.meta.url)){
 try{const at=process.argv.indexOf('--root'),root=at>=0?path.resolve(process.argv[at+1]):fileURLToPath(new URL('../../',import.meta.url));const result=checkRepository(root);for(const note of result.notes)console.log(note);for(const error of result.errors)console.error(error);console.log(`${result.errors.length?'FAIL':'PASS'} structure: ${result.errors.length} errors, ${result.notes.length} historical/external notes`);process.exitCode=result.errors.length?1:0;}catch(e){console.error(`CHECK_ERROR ${e.message}`);process.exitCode=1;}
}
