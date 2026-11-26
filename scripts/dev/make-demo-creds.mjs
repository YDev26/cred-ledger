#!/usr/bin/env node
// 教学副本工具：复制仓内虚构样例到独占新目录，不生成另一套业务字段或真实凭证。
// 可选 --out 是明确目标；拒绝源目录及其内部、拒绝非空目标，保留用户已有材料。
// 示例 JSONL 是唯一数据源；这里只复制副本，不重复维护另一套生成数据。
import fs from 'node:fs';
import path from 'node:path';
import {fileURLToPath} from 'node:url';
const repository=fileURLToPath(new URL('../../',import.meta.url));
const args=process.argv.slice(2);
if(args.length && (args.length!==2 || args[0]!=='--out' || !args[1])) {
  console.error('Usage: node scripts/dev/make-demo-creds.mjs [--out DIRECTORY]');process.exit(2);
}
const source=path.join(repository,'examples/creds-demo');
const destination=path.resolve(args[1]||path.join(repository,'build/demo-creds'));
const relative=path.relative(source,destination);
if(relative==='' || (!relative.startsWith('..'+path.sep) && relative!=='..' && !path.isAbsolute(relative))) {
  console.error('Choose a destination outside the source demo.');process.exit(2);
}
if(fs.existsSync(destination) && (!fs.statSync(destination).isDirectory() || fs.readdirSync(destination).length)) {
  console.error('Destination must be new or empty. Existing files are preserved.');process.exit(2);
}
// force=false 与 errorOnExist 保证遇冲突停下，不把再次运行当成更新／迁移工具。
fs.cpSync(source,destination,{recursive:true,errorOnExist:true,force:false});
console.log(`Demo copied: ${destination}`);
