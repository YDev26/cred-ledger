// 用独占临时仓库反向检验覆盖检查，避免“清单为空也绿”的假通过；不改真实产品。
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import assert from 'node:assert/strict';
import {spawnSync} from 'node:child_process';
import {fileURLToPath} from 'node:url';
import {checkFunctionMap} from '../../scripts/checks/function-map-check.mjs';
const root=fs.mkdtempSync(path.join(os.tmpdir(),'cred-function-map-'));
const document='docs/design/engineering/CRED-FUNCTION-REUSE-MAP.md';
const put=(file,value)=>{const target=path.join(root,file);fs.mkdirSync(path.dirname(target),{recursive:true});fs.writeFileSync(target,value);};
const row='| F01 | synthetic | [SPEC] | `example.cpp`, `assets/**` | shared | [TEST] |';
const draft=lines=>`<!-- inventory:start -->\n<!-- source-root: src/pipeline/L2-Common -->\n${lines}\n<!-- inventory:end -->\n[SPEC]: spec.md\n[TEST]: spec.md\n`;
try{
  put('src/pipeline/L2-Common/example.cpp','// fixture\n');put('src/pipeline/L2-Common/assets/demo.jsonl','{}\n');
  put('docs/design/engineering/spec.md','# fixture\n');put(document,draft(row));
  const before=fs.readFileSync(path.join(root,document));
  assert.deepEqual(checkFunctionMap(root),{failures:[],groups:1,mapped:2,total:2});
  assert.deepEqual(fs.readFileSync(path.join(root,document)),before);
  put('src/pipeline/L2-Common/new.cpp','// deliberately unmapped\n');
  assert(checkFunctionMap(root).failures.some(error=>error==='unmapped src/pipeline/L2-Common/new.cpp'));
  fs.unlinkSync(path.join(root,'src/pipeline/L2-Common/new.cpp'));
  put(document,draft(row+'\n'+row.replace('F01','F02')));
  assert(checkFunctionMap(root).failures.some(error=>error.includes('duplicate F01/F02')));
  put(document,draft(row.replace('example.cpp','missing.cpp')));
  assert(checkFunctionMap(root).failures.some(error=>error.includes('empty pattern')));
  put(document,draft(row.replace('[SPEC]','[ABSENT]')));
  assert(checkFunctionMap(root).failures.some(error=>error==='F01: missing spec reference'));
  put(document,'<!-- inventory:start -->\n<!-- inventory:end -->\n');
  assert.equal(checkFunctionMap(root).failures.filter(error=>error.startsWith('unmapped ')).length,2);
  put(document,draft(row).replace('<!-- inventory:end -->',''));
  assert(checkFunctionMap(root).failures.includes('inventory markers missing'));
  put(document,'<!-- inventory:start -->\n<!-- inventory:end -->\n');
  const cli=fileURLToPath(new URL('../../scripts/checks/function-map-check.mjs',import.meta.url));
  const result=spawnSync(process.execPath,[cli,'--root',root],{encoding:'utf8',windowsHide:true});
  assert.equal(result.status,1);assert(result.stderr.includes('unmapped'));
  console.log('PASS function map regression: coverage, resources, read-only, omissions, duplicates, stale patterns, missing references, empty map and CLI failure');
}finally{
  // root是mkdtemp创建的独占目录，仅删除本测试夹具。
  assert(path.resolve(root).startsWith(path.resolve(os.tmpdir())+path.sep)&&path.basename(root).startsWith('cred-function-map-'));
  fs.rmSync(root,{recursive:true,force:true});
}
