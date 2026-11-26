// grant-check 的真实 CLI 输出契约回归：使用 CTest 传入的活动配置程序和固定 UTC。
// 四组覆盖允许、模型约束拒绝、默认拒绝及 usage 映射，同时比对完整 JSON 与进程退出码。
// 哨兵仅为虚构输入，任何 stdout/stderr 回显都算失败；不执行签发、网络或真实权限变更。
// 独占临时目录在 finally 清理，测试通过只证明本命令的约定，不替代上游执行验收。
// 每次只验证 CTest 传入的当前配置程序；临时目录独占，固定时间，不读取真实凭证。
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import assert from 'node:assert/strict';
import {spawnSync} from 'node:child_process';

assert.equal(process.argv.length,3,'CTest must pass the active cred executable');
const exe=path.resolve(process.argv[2]);
assert.ok(fs.statSync(exe).isFile(),'cred executable must exist');
const root=fs.mkdtempSync(path.join(os.tmpdir(),'cred-grant-cli-contract-'));
try {
    const file=path.join(root,'grants.jsonl');
    const sentinel='CLI-SENTINEL-9137';
    const grant={schema_version:1,event_id:'cli-event-1',id:'cli-grant-1',rev:1,prev_event_id:null,op:'issue',authority_id:'synthetic-authority',authority_epoch:1,subject_type:'ai',subject_id:'synthetic-ai',run_id:'synthetic-run',execution_node_id:'synthetic-node',resource_type:'credential',resource_id:'synthetic-credential',actions:['proxy_exec'],constraints:{operation_ids:['mock.echo'],models:['synthetic-model']},issued_by:{subject_type:'human',subject_id:'synthetic-human'},issued_at:'2026-11-17T00:00:00Z',not_before:'2026-11-17T00:00:00Z',expires_at:'2026-11-18T00:00:00Z',state:'active',reason:'synthetic test',note:sentinel};
    const args=['grant-check','--grants',file,'--authority-id','synthetic-authority','--authority-epoch','1','--subject-type','ai','--subject-id','synthetic-ai','--run-id','synthetic-run','--node','synthetic-node','--resource-type','credential','--resource-id','synthetic-credential','--action','proxy_exec','--operation-id','mock.echo','--model','synthetic-model','--now','2026-11-17T12:00:00Z','--json'];
// 每组覆盖完整 grants 夹具但不改产品文件；使用超时防止 CLI 卡住而测试无限等待。
    const check=(name,rows,overrides,expected)=>{
        fs.writeFileSync(file,rows.map(x=>JSON.stringify(x)).join('\n')+'\n');
        const cliArgs=[...args];
        for(const [flag,value] of Object.entries(overrides))cliArgs[cliArgs.indexOf(flag)+1]=value;
        const result=spawnSync(exe,cliArgs,{encoding:'utf8',timeout:5000,windowsHide:true,maxBuffer:1024*1024});
        assert.ifError(result.error);
        assert.equal(result.signal,null,name);
        assert.equal(result.status,expected.exit_code,name);
        assert.deepEqual(JSON.parse(result.stdout),expected,name);
        assert.ok(!(result.stdout+result.stderr).includes(sentinel),`${name}: sentinel must not leak`);
    };
// 有匹配 grant 的允许/拒绝应保留追踪 ID；默认拒绝不输出空 ID，防止响应形态漂移。
    const ids={grant_id:grant.id,event_id:grant.event_id};
    check('allow six fields',[grant],{},{allow:true,code:'allow',exit_code:0,...ids,message:'grant matched'});
    check('model denial six fields',[grant],{'--model':sentinel},{allow:false,code:'constraint_model',exit_code:13,...ids,message:'model 不在白名单'});
    check('default deny omits empty IDs',[],{},{allow:false,code:'default_deny',exit_code:11,message:'没有完整匹配的 grant'});
    check('usage mapping',[grant],{'--now':'bad-time'},{allow:false,code:'usage',exit_code:2,message:'now 必须是 RFC3339 UTC'});
    console.log('cred_grant_cli_contract_tests: 4 passed');
} finally {
    // root 由 mkdtemp 创建且不再改写；仅清理本测试拥有的目录。
    fs.rmSync(root,{recursive:true,force:true});
}
