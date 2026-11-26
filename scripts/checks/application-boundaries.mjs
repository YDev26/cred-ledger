// 只读依赖约束：源码逐层 include／少量平台调用检查 + 已定用例白名单 + CMake 登记。
// 这是文本检查器，不是编译器或完整传递依赖图；白名单变更需要核对实际边界，不能为过绿泛放行。
// 返回结构化错误码，CLI 再以0／1表示是否存在错误，不改产品或任何系统配置。

// 仅验证本批源码/构建规则；不是完整 C++ 调用图、链接或平台隔离证明。
import fs from 'node:fs';
import path from 'node:path';
import {fileURLToPath} from 'node:url';
const applicationHeaders=new Map([
 ['src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.h',new Set(['pipeline/L3_2-Permissions/L4_2_1-AiBindings.h','pipeline/L3_2-Permissions/L4_2_2-GrantWrite.h','pipeline/L2-Common/L2_1-FolderModel.h','functional'])],
 ['src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.cpp',new Set(['pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.h','pipeline/L3_2-Permissions/L4_2_2-HumanGrant.h','algorithm'])],
 ['src/pipeline/L3_4-Git/L4_4_1-GitUseCase.h',new Set(['pipeline/L1-Core/L1-GitTypes.h','functional'])],
 ['src/pipeline/L3_4-Git/L4_4_1-GitUseCase.cpp',new Set(['pipeline/L3_4-Git/L4_4_1-GitUseCase.h'])],
 ['src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.h',new Set(['pipeline/L2-Common/L2_1-FolderModel.h','pipeline/L2-Common/L2_1-FolderAudit.h','pipeline/L1-Core/L1-GrantTypes.h','pipeline/L1-Core/L1-HttpTransport.h','cstdint','functional'])],
 ['src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp',new Set(['pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.h','pipeline/L3_3-Proxy/L4_3_2-BrokerProtocol.h','pipeline/L3_3-Proxy/L4_3_2-BrokerStream.h','pipeline/L3_3-Proxy/L4_3_1-HttpTransportPolicy.h','pipeline/L3_1-Credentials/L4_1_1-AuthResolver.h','pipeline/L3_3-Proxy/L4_3_1-ServiceApi.h','pipeline/L3_3-Proxy/L4_3_1-HttpAccessPolicy.h','pipeline/L3_2-Permissions/L4_2_1-Placements.h','pipeline/L1-Core/L1-StreamRedactor.h','pipeline/L1-Core/L1-Text.h','pipeline/L2-Common/L2_2-SecretWipe.h','memory','stdexcept'])],
]);
const ownedTypes=new Map([
 ['src/pipeline/L3_2-Permissions/L4_2_2-GrantUseCase.h',new Set(['FolderLoad'])],
 ['src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.h',new Set(['Execute','HandleBrokerRequestInternal'])],
 ['src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.cpp',new Set(['Execute','ReplaceAll','HttpSecretPatterns','RedactHttpSecret','ResponseHeaderAllowed','UrlPathForAudit','FilterResponseHeaders','StreamFailureCode','StreamFailureMessage','HandleHttpStream','SecretZero','SecureZeroMemory'])],
]);
// Broker用例仅借用窄SecretWipe接口；实现层负责平台清零，不开放整套平台能力。
// 新依赖需逐项审阅，不能扩大为整个目录或任意 Windows API。
const productCode=/\.(?:c|cc|cpp|cxx|h|hh|hpp|hxx|mjs|cjs|js|ts|tsx|jsx|py|ps1|psm1|psd1|bat|cmd|sh|inc|rc)$/i;
function withoutComments(text){return text.replace(/\/\*[\s\S]*?\*\/|\/\/[^\r\n]*|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'/g,m=>m.startsWith('/')?' ':m);}
function codeOnly(text){return withoutComments(text).replace(/"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'/g,'""');}
// 输入仓根，输出所有发现；扫描仅本项目自有 src，第三方保持其原始依赖和命名。
export function checkApplication(root){
 const errors=[];const fail=(rule,detail)=>errors.push(rule+' '+detail);
 const read=file=>fs.readFileSync(path.join(root,file),'utf8');
 const exists=file=>fs.existsSync(path.join(root,file));
 const files=[];
 function walk(dir){if(!exists(dir))return;for(const e of fs.readdirSync(path.join(root,dir),{withFileTypes:true})){
  const f=dir+'/'+e.name;if(e.isDirectory()){if(f!=='src/vendor')walk(f);}else if(productCode.test(f))files.push(f);
 }}walk('src');
 for(const file of files){
  const source=withoutComments(read(file));
  const includes=[...source.matchAll(/^\s*#\s*include\s*[<"]([^>"]+)[>"]/gm)].map(m=>m[1]);
  if(!file.startsWith('src/pipeline/'))fail('PRODUCT_OUTSIDE_PIPELINE',file);
  if(file.startsWith('src/pipeline/')&&!file.startsWith('src/pipeline/L2-Common/assets/')){
   if(file.split('/').length!==4)fail('PRODUCT_DIRECTORY_DEPTH',file);
   if(!/^L\d+(?:_\d+)*-/.test(path.posix.basename(file)))fail('PRODUCT_STAGE_NAME',file);
  }
  const layer=file.split('/')[2];
  if(/L4_1_3-Folder(?:Ui|Controller)\.cpp$/.test(file)){
   for(const header of includes)if(/pipeline\/L3_[234]-/.test(header)&&header!=='pipeline/L3_4-Git/L4_4_2-SshKey.h')fail('FOLDER_DOMAIN_INCLUDE',file+': '+header);
   if(/\b(?:ProjectPermissionFolder|ProjectProxyFolder|ProjectProxyStatus|ProjectGitFolder|ShowGatewayEditor|ShowPermissionDialog)\s*\(/.test(source))fail('FOLDER_DOMAIN_CALL',file);
  }
  if(file.endsWith('/L5-WorkspaceSeed.cpp')&&/\b(?:broker_random_hex|grant_partition|credential_auth_url)\s*\(/.test(source))fail('SEED_DOMAIN_CALL',file);
  for(const header of includes){
   const local=path.posix.normalize(path.posix.join(path.posix.dirname(file),header));
   const dependencyPath=header.startsWith('pipeline/')?'src/'+header:exists(local)?local:undefined;
   const dependency=dependencyPath?.startsWith('src/pipeline/')?dependencyPath.split('/')[2]:undefined;
   if(/^(?:core|ui|host|application|adapters)\//.test(header))fail('STALE_SOURCE_INCLUDE',file+': '+header);
   if(layer==='L1-Core'){
    if(dependency&&dependency!=='L1-Core')fail('CORE_REVERSE_INCLUDE',file+': '+header);
    if(/^(?:windows\.h|winhttp\.h|winsock2\.h|fstream|iostream|cstdio|stdio\.h|wil\/)/i.test(header))fail('PIPELINE_LOW_PLATFORM',file+': '+header);
   }
   if(layer==='L2-Common'&&dependency&&!['L1-Core','L2-Common'].includes(dependency))fail('COMMON_REVERSE_INCLUDE',file+': '+header);
   if((layer==='L1-Core'||layer==='L2-Common'||layer?.startsWith('L3_'))&&['L0-Pre','L5-Workspace'].includes(dependency))fail('PIPELINE_ENTRY_INCLUDE',file+': '+header);
   if(layer==='L5-Workspace'&&dependency==='L0-Pre')fail('WORKSPACE_ENTRY_INCLUDE',file+': '+header);
  }
  if(layer==='L1-Core'&&/\b(?:ifstream|ofstream|fstream|fopen|fread|fwrite|socket|CreateFile\w*|ReadFile|WriteFile|CreateProcess\w*|GetSystemTime\w*|GetTickCount64|Sleep)\b|filesystem\s*::\s*(?!path\b)\w+/.test(codeOnly(source)))fail('CORE_DIRECT_IO',file);
  // 对明确已抽离的应用用例再施加更窄约束；其他功能也仍受前面的层级／入口反向依赖检查。
  if(!applicationHeaders.has(file))continue;
  const allowed=applicationHeaders.get(file)||new Set();
  for(const header of includes)if(!allowed.has(header))fail('APPLICATION_INCLUDE',file+': '+header);
  const code=codeOnly(source);
  // 只准两个私有文本 helper、两个清零析构名和 GrantStore 回调返回类型；不泛准 Windows API。
  for(const call of code.matchAll(/(?<![.>\w])([A-Z]\w*)\s*\(/g))if(!ownedTypes.get(file)?.has(call[1]))fail('PLATFORM_CALL',file+': '+call[1]);
  if(/(?<![.\w])(?:load_folder|load_grants|now_iso8601_utc)\s*\(/.test(code)||/\b(?:CredFolderRepository|WinHttp\w*|socket|WSA\w*|CreateProcess\w*|ShellExecute\w*|CreateFile\w*|ReadFile|WriteFile|GetSystemTime\w*|GetCurrentProcessId|Sleep|LoadLibrary\w*|GetProcAddress|fopen|fread|fwrite|system|_popen)\s*\(/.test(code)||/\b(?:ifstream|ofstream|fstream|filesystem\s*::\s*(?:exists|status|create_directories|remove|rename|copy_file))\b/.test(code))fail('DIRECT_IO',file);
 }
 if(exists('src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.h')){
  const boundary=codeOnly(read('src/pipeline/L3_3-Proxy/L4_3_2-BrokerHttpUseCase.h'));
  if(/\bpublic\s*:/.test(boundary)||!boundary.includes('friend nlohmann::ordered_json HandleBrokerRequestInternal'))fail('BROKER_TRUST_BOUNDARY','HTTP execution must remain private to the authenticated adapter sequence');
 }
 for(const file of ['src/pipeline/L1-Core/L1-ProxyState.h','src/pipeline/L1-Core/L1-ProxyState.cpp'])if(exists(file)){
  const source=withoutComments(read(file));
  const permitted=new Set(['cstdint','string','pipeline/L1-Core/L1-ProxyState.h']);
  for(const include of source.matchAll(/^\s*#\s*include\s*[<"]([^>"]+)[>"]/gm))if(!permitted.has(include[1]))fail('PROXY_MODEL_INCLUDE',file+': '+include[1]);
  if(/\b(?:HWND|GatewayController|NativeEndpoint|GetTickCount64|ReadTask|Sleep)\b/.test(codeOnly(source)))fail('PROXY_MODEL_PLATFORM',file);
 }
 if(!exists('CMakeLists.txt'))fail('CMAKE_MISSING','CMakeLists.txt');else{
  const cm=read('CMakeLists.txt').replace(/^\s*#.*$/gm,'');
  const match=cm.match(/add_library\(cred_folder_core\s+([\s\S]*?)\)/);
  for(const file of [...[...applicationHeaders.keys()].filter(f=>f.endsWith('.cpp'))])if(!match||!match[1].split(/\s+/).includes(file))fail('CMAKE_SOURCE',file);
  if(cm.includes('src/core/CredConfiguredHttp.cpp'))fail('CMAKE_OLD_SOURCE','src/core/CredConfiguredHttp.cpp');

 }
 return errors;
}
if(process.argv[1]&&path.resolve(process.argv[1])===fileURLToPath(import.meta.url)){
 const at=process.argv.indexOf('--root');const root=at>=0?path.resolve(process.argv[at+1]):fileURLToPath(new URL('../../',import.meta.url));
 try{const errors=checkApplication(root);for(const e of errors)console.error(e);console.log((errors.length?'FAIL':'PASS')+' Application boundaries: '+errors.length+' errors');process.exitCode=errors.length?1:0;}
 catch{console.error('BOUNDARY_CHECK_ERROR');process.exitCode=1;}
}
