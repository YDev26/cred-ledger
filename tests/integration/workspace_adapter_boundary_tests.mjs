// 独占副本验证共享主表／装配层不会重新引入领域实现；不编译或执行被检查源码。
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import assert from 'node:assert/strict';
import {fileURLToPath} from 'node:url';
import {checkApplication} from '../../scripts/checks/application-boundaries.mjs';
const repo=fileURLToPath(new URL('../../',import.meta.url));
const root=fs.mkdtempSync(path.join(os.tmpdir(),'cred-adapter-boundary-'));
try{
 fs.cpSync(path.join(repo,'src/pipeline'),path.join(root,'src/pipeline'),{recursive:true});
 fs.copyFileSync(path.join(repo,'CMakeLists.txt'),path.join(root,'CMakeLists.txt'));
 assert.deepEqual(checkApplication(root),[]);
 const cases=[
  ['src/pipeline/L3_1-Credentials/L4_1_3-FolderUi.cpp','#include "pipeline/L3_3-Proxy/L4_3_4-ProxyProjection.h"\n','FOLDER_DOMAIN_INCLUDE'],
  ['src/pipeline/L3_1-Credentials/L4_1_3-FolderController.cpp','void Regress(){ShowGatewayEditor();}\n','FOLDER_DOMAIN_CALL'],
  ['src/pipeline/L5-Workspace/L5-WorkspaceSeed.cpp','void Regress(){broker_random_hex();}\n','SEED_DOMAIN_CALL']];
 for(const [file,addition,rule] of cases){const target=path.join(root,file),before=fs.readFileSync(target,'utf8');fs.writeFileSync(target,addition+before);assert(checkApplication(root).some(error=>error.startsWith(rule+' ')),rule);fs.writeFileSync(target,before);}
 console.log('PASS workspace adapter boundaries: baseline and three rejected regressions');
}finally{
 assert(path.resolve(root).startsWith(path.resolve(os.tmpdir())+path.sep)&&path.basename(root).startsWith('cred-adapter-boundary-'));
 fs.rmSync(root,{recursive:true,force:true});
}
