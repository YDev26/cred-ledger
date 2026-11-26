// 只读核对功能清单覆盖，防止新模块遗漏；不判断函数正确性或测试是否通过。
// 从磁盘枚举而非读取生成manifest，以便新文件尚未更新指南时也能发现。
import fs from 'node:fs';
import path from 'node:path';
import {fileURLToPath} from 'node:url';
const document='docs/design/engineering/CRED-FUNCTION-REUSE-MAP.md';
// root由显式CLI或合成测试提供；仅返回诊断，不写源文件或生成物。
export function checkFunctionMap(root){
const text=fs.readFileSync(path.join(root,document),'utf8');
const failures=[],files=[],owners=new Map(),ids=new Set();
function walk(directory){
  for(const entry of fs.readdirSync(path.join(root,directory),{withFileTypes:true})){
    const file=directory+'/'+entry.name;
    if(entry.isDirectory())walk(file);
    else if(entry.isFile()&&!/^INDEX_\d+\.md$/.test(entry.name))files.push(file);
  }
}
walk('src/pipeline');
// *只匹配当前目录；**可匹配资源子目录。表达式来自版本库清单，不执行文档代码。
function glob(pattern){
  return new RegExp('^'+pattern.split('**').map(part=>part.split('*').map(s=>s.replace(/[.+?^${}()|[\]\\]/g,'\\$&')).join('[^/]*')).join('.*')+'$');
}
const references=new Set([...text.matchAll(/^\[([^\]]+)\]:\s+(.+)$/gm)].map(match=>match[1]));
let base='',count=0;
const start=text.indexOf('<!-- inventory:start -->'),end=text.indexOf('<!-- inventory:end -->');
const section=start>=0&&end>start?text.slice(start+'<!-- inventory:start -->'.length,end):'';
if(!section)failures.push('inventory markers missing');
for(const line of (section||'').split(/\r?\n/)){
  const marker=line.match(/^<!-- source-root: (src\/pipeline\/[\w-]+) -->$/);
  if(marker){base=marker[1];continue;}
  if(!/^\| F\d+ \|/.test(line))continue;
  const cells=line.split('|').slice(1,-1).map(s=>s.trim());
  const [id,,spec,sources,,tests]=cells;
  if(cells.length!==6||!base||ids.has(id)){failures.push(`invalid row ${id}`);continue;}
  ids.add(id);++count;
  for(const [name,cell] of [['spec',spec],['tests',tests]]){
    const links=[...cell.matchAll(/\[([^\]]+)\]/g)];
    if(!links.length||links.some(match=>!references.has(match[1])))failures.push(`${id}: missing ${name} reference`);
  }
  const patterns=[...sources.matchAll(/`([^`]+)`/g)].map(match=>base+'/'+match[1]);
  if(!patterns.length)failures.push(`${id}: no source patterns`);
  for(const pattern of patterns){
    const matcher=glob(pattern),matches=files.filter(file=>matcher.test(file));
    if(!matches.length)failures.push(`${id}: empty pattern ${pattern}`);
    for(const file of matches){if(owners.has(file))failures.push(`${file}: duplicate ${owners.get(file)}/${id}`);else owners.set(file,id);}
  }
}
for(const file of files)if(!owners.has(file))failures.push(`unmapped ${file}`);
for(const match of text.matchAll(/^\[([^\]]+)\]:\s+([^\s]+)$/gm)){
  if(!fs.existsSync(path.resolve(root,path.dirname(document),match[2].split('#')[0])))failures.push(`missing reference ${match[1]}`);
}
return {failures,groups:count,mapped:owners.size,total:files.length};
}
if(process.argv[1]&&path.resolve(process.argv[1])===fileURLToPath(import.meta.url)){
  try{
    const at=process.argv.indexOf('--root');
    const root=at>=0?path.resolve(process.argv[at+1]):path.resolve(path.dirname(fileURLToPath(import.meta.url)),'../..');
    const result=checkFunctionMap(root);
    for(const failure of result.failures)console.error(failure);
    console.log(`${result.failures.length?'FAIL':'PASS'} function map: ${result.groups} groups, ${result.mapped}/${result.total} product files, ${result.failures.length} errors`);
    process.exitCode=result.failures.length?1:0;
  }catch(error){console.error('FAIL function map: '+error.message);process.exitCode=1;}
}
