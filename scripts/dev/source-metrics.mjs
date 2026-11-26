// 只读规模盘点：完整产品、打包 JSONL、功能归属及可选全自有代码分别计量。
// 物理行包含注释／空行；nonblank 仅排除空行，也不等于可执行行。目录搬迁不能用来缩小预算。
// --features 用唯一归属映射，新增模块若未登记会明确失败，而不是默默漏计。

// 产品预算包含所有自有层；测试、工具、构建和第三方不计入，物理行含注释。
import fs from 'node:fs';
import path from 'node:path';
import {fileURLToPath} from 'node:url';
const root=fileURLToPath(new URL('../../',import.meta.url));
const groups=new Map();
const stages=new Map();
const files=[];
const supplementary=[];
const productCode=/\.(?:c|cc|cpp|cxx|h|hh|hpp|hxx|mjs|cjs|js|ts|tsx|jsx|py|ps1|psm1|psd1|bat|cmd|sh|inc|rc)$/i;
function addCount(groups,key,record){
  const count=groups.get(key)||{files:0,physical:0,nonblank:0};
  count.files++;count.physical+=record.physical;count.nonblank+=record.nonblank;
  groups.set(key,count);
}
// 产品只扫描 src，vendor 整支排除；inc／rc 同样属于产品，资源 JSONL 在后面另列。
function walk(directory){
  for(const entry of fs.readdirSync(path.join(root,directory),{withFileTypes:true})){
    const file=directory+'/'+entry.name;
    if(file==='src/vendor')continue;
    if(entry.isDirectory()){walk(file);continue;}
    if(!productCode.test(file))continue;
    const segments=file.split('/');
    const group=segments[1]==='pipeline'?segments[2]:segments[1];
    const stage=segments[1]==='pipeline'?segments[2]+'/'+(entry.name.match(/^(L\d+(?:_\d+)*)-/)?.[1]||'assets'):directory.slice(4);
    const source=fs.readFileSync(path.join(root,file),'utf8');
    const lines=source?source.replace(/\r\n/g,'\n').replace(/\n$/,'').split('\n'):[];
    const record={path:file,physical:lines.length,nonblank:lines.filter(line=>line.trim()).length};
    if(/\.(inc|rc)$/.test(file))supplementary.push(record);
    files.push(record);
    addCount(groups,group,record);addCount(stages,stage,record);
  }
}
walk('src');
const totals=(names)=>names.reduce((sum,name)=>{
  const count=groups.get(name);for(const key of Object.keys(sum))sum[key]+=count?.[key]||0;return sum;
},{files:0,physical:0,nonblank:0});
const report={scope:'All self-owned product source under src; excludes src/vendor, tests, scripts and build; physical lines include comments and inc/rc',groups:Object.fromEntries(groups),stages:Object.fromEntries(stages),total:totals([...groups.keys()]),supplementary};
report.product_budget={scope:'All self-owned product source, including UI, adapters, host, legacy and inc/rc; excludes third-party, tests, tools and build code',target_less_than:10000,
  physical:report.total.physical,nonblank:report.total.nonblank};
// 文本迁入 JSONL 是数据化，不把扩展名变化当成等量业务删减。
const dataRoot='src/pipeline/L2-Common/assets';
const productData=fs.readdirSync(path.join(root,dataRoot),{recursive:true}).filter(file=>file.endsWith('.jsonl')).map(file=>{
  const dataPath=dataRoot+'/'+file.replaceAll('\\','/');
  const source=fs.readFileSync(path.join(root,dataPath),'utf8');
  const lines=source?source.replace(/\r\n/g,'\n').replace(/\n$/,'').split('\n'):[];
  return {path:dataPath,physical:lines.length,nonblank:lines.filter(line=>line.trim()).length,bytes:Buffer.byteLength(source)};
});
report.product_data={scope:'Packaged self-owned JSONL configuration and UI text, separate from executable code',files:productData,physical:productData.reduce((n,file)=>n+file.physical,0)};
report.product_with_data={scope:'Executable source plus packaged JSONL data; prevents code-to-data migration from being reported as deletion',physical:report.product_budget.physical+report.product_data.physical};
if(process.argv.includes('--features')){
  // 按模块主要职责唯一归属；共享与混合入口单列，不平均摊入四功能。
  const owners={
    credentials:new Set(['CredEntityWrite','CredAuthResolver','CredFolderValidation','CredNetworkView',
      'CredFolderUi','CredFolderViewState','CredFolderViewLayout','CredFolderController','CredFolderCommands',
      'CredFolderLayout','CredFolderDialogs','CredRecordDialog','CredHistoryDialog','CredRawDialog','CredNetworkDialog']),
    permissions:new Set(['CredAiBindings','CredGrantUseCase','CredGrantTypes','CredGrantVocabulary','CredGrants',
      'CredGrantEvaluation','CredGrantWrite','CredHumanGrant','CredPlacements','CredRouteReadiness',
      'CredPermissionDialog','CredPermissionProjection','CredPermissionForms','CredPermissionHelp','CredPermissionDuration',
      'CredGrantScopeDialog','CredRouteRequirementDialog','CredIssuanceNavigation','CredAiHttpDialog']),
    proxy:new Set(['CredConfiguredHttpUseCase','CredBrokerHttpUseCase','CredConfiguredAccess','CredConfiguredHttpPolicy',
      'CredGatewayConfig','CredHttpAccessPolicy','CredHttpTransport','CredHttpTransportPolicy','CredModelPolicy',
      'CredProxyState','CredServiceApi','CredStreamRedactor','CredBrokerProtocol','CredBrokerStream','GatewayProcess',
      'CredBroker','CredBrokerCli','CredBrokerAuth','CredNativeEndpoint','CredNativeRequest','CredGatewayDialog','CredGatewayEditor',
      'CredServiceApiDialog','GatewayController','ProxyRuntime','ProxyProjection','AiAccessTray']),
    git:new Set(['CredGitUseCase','CredGitTypes','CredHostPolicy','CredGitConfig','CredGitCredential','GitHelperUi','GitProjection']),
    migration:new Set(['CredFolderMigrateV3']),
    ssh:new Set(['CredSshKey','CredAuthCli']),
    shared:new Set(['CredAppContext','CredAuditView','CredEditorDraft','CredEditCommands','CredEvents',
      'CredFolderAudit','CredFolderModel','CredFolderProjection','CredFolderRepository','CredFolderSupport','CredLog','CredResult','CredText','CredUtc','JsonlReader','SnapshotQuery',
      'pch_core','AppWindow','AppIcon','AppCommands','AppActions','CredAuditDialog','CredFolderPicker',
      'WelcomeUi','InitializationGuide','UserConfig','UserSettingsPage','WorkspaceFields','WorkspaceContract','WorkspaceSession','WorkspaceSeed','WorkspaceUi','pch_ui'])
  };
  const classify=file=>{
    if(file==='src/pipeline/L0-Pre/L0-Cli.cpp'||file==='src/pipeline/L0-Pre/L0-Gui.cpp')return 'mixed_host';
    if(file.startsWith('src/pipeline/L2-Common/assets/'))return 'resources';
    if(file.startsWith('src/pipeline/L3_6-Isolation/'))return 'isolation';
    if(file.startsWith('src/pipeline/L3_3-Proxy/')&&file.endsWith('.mjs'))return 'proxy';
    let stem=path.basename(file).replace(/\.[^.]+$/,'').replace(/^L\d+(?:_\d+)*-/,'');
    if(stem==='WinHttpTransport')stem='HttpTransport';
    for(const [owner,names] of Object.entries(owners))if(names.has(stem)||names.has('Cred'+stem))return owner;
    if(file.startsWith('src/pipeline/L2-Common/')||file.startsWith('src/pipeline/L1-Core/'))return 'shared';
    throw Error('Unassigned source: '+file);
  };
  report.features={};
  report.files=files.map(file=>({...file,owner:classify(file.path)}));
  for(const file of report.files){
    const owner=report.features[file.owner]??={};
    const layer=file.path.split('/')[2];
    const count=owner[layer]??={files:0,physical:0,nonblank:0};
    count.files++;count.physical+=file.physical;count.nonblank+=file.nonblank;
  }
}
// 此视图额外包含测试／工具／构建源码，避免读者把产品预算误当整个项目的维护体量。
if(process.argv.includes('--all-owned')){
  // 全部自有代码单列产品、测试与工具；不以目录重分类缩小预算口径。
  const inventory=[];
  const code=/\.(c|cc|cpp|cxx|h|hh|hpp|hxx|mjs|cjs|js|ts|tsx|jsx|py|ps1|psm1|psd1|bat|cmd|sh|cmake|inc|rc)$/i;
  function collect(directory){
    for(const entry of fs.readdirSync(path.join(root,directory),{withFileTypes:true})){
      const file=directory+'/'+entry.name;
      if(file==='src/vendor'||entry.name==='__pycache__'||entry.name==='node_modules')continue;
      if(entry.isDirectory()){collect(file);continue;}
      if(!code.test(file)&&entry.name!=='CMakeLists.txt')continue;
      const source=fs.readFileSync(path.join(root,file),'utf8').replaceAll('\r\n','\n').replace(/\n$/,'');
      const lines=source?source.split('\n'):[];
      inventory.push({path:file,physical:lines.length,nonblank:lines.filter(line=>line.trim()).length});
    }
  }
  for(const directory of ['src','tests','scripts','examples'])collect(directory);
  const cmake=fs.readFileSync(path.join(root,'CMakeLists.txt'),'utf8').replaceAll('\r\n','\n').replace(/\n$/,'').split('\n');
  inventory.push({path:'CMakeLists.txt',physical:cmake.length,nonblank:cmake.filter(line=>line.trim()).length});
  const groups={};
  for(const file of inventory){
    const key=file.path.split('/')[0];
    const group=groups[key]??={files:0,physical:0,nonblank:0};
    ++group.files;group.physical+=file.physical;group.nonblank+=file.nonblank;
  }
  report.all_owned={scope:'Own executable/source code in src, tests, scripts, examples and root CMakeLists.txt; excludes vendor, build, caches, data and documentation',groups,
    total:inventory.reduce((sum,file)=>({files:sum.files+1,physical:sum.physical+file.physical,nonblank:sum.nonblank+file.nonblank}),{files:0,physical:0,nonblank:0}),files:inventory};
}
console.log(JSON.stringify(report,null,2));
