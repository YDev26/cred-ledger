// 为 Node 网关集成测试写最小 folder-contract，令真实 placement/实体读取器找到合成集合。
// 仅写调用者指定临时 folder 的契约，不写业务记录、秘密或 grant 事件；调用者负责其余夹具及清理。
// includeGrantFile 控制是否登记同目录 grant 文件，分区权限目录场景可关闭此选项。
import fs from 'node:fs';
import path from 'node:path';
// 使用生产 placement 读取器要求的最小公开集合声明；它不是全部业务字段的完整 schema。
// 覆盖临时契约文件而非追加；只能传测试拥有的目录，不能对用户凭证夹调用。
export function writeGatewayContracts(folder, includeGrantFile = true) {
  const collections={'ai-identities':'ai-identity','ai-bindings':'ai-binding',credentials:'credential',services:'service',devices:'device',placements:'placement'};
  fs.writeFileSync(path.join(folder,'folder-contract.jsonl'),Object.entries(collections).map(([name,identity])=>JSON.stringify({
    v:1,kind:'folder-contract',file:name+'.jsonl',label:name,identity,key_fields:['id'],
    secret_fields:name==='credentials'?['secret']:[],hidden_fields:[],readonly_fields:[],
  })).concat(includeGrantFile?[JSON.stringify({v:1,kind:'folder-contract',file:'grants.jsonl',label:'Grants',identity:'grant',
    key_fields:['event_id'],secret_fields:[],hidden_fields:[],readonly_fields:[],read_only_collection:true})]:[]).join('\n')+'\n');
}
