# 隔离配置仅 Plan 的合成测试，替换账号查询并禁止 ACL/建账号等真实副作用。
# 使用临时凭证目录、空 editor 文件和虚构代理路由，验证三种客户端计划与路径/类型边界。
# 每组既检查稳定错误码和退出码，也检查没有生成客户端资料；planned 不等于 Apply 已验收。
# 子进程参数 Fixture 选择测试适配分支，未传 Apply；临时资料当前保留，注释不增加清理逻辑。
# 只验证Plan，账号查询替换为不存在的合成账号；不执行Apply或真实ACL查询。
[CmdletBinding()]
param([string]$Fixture,[string]$ResultPath,[string]$FakeCred,[switch]$RejectGuiApply,[switch]$RejectNonInteractiveApply)
$ErrorActionPreference='Stop'
$repository=Split-Path (Split-Path $PSScriptRoot -Parent) -Parent
$adapter=Join-Path $repository 'src\pipeline\L3_6-Isolation\L4_6_2-IsolationApply.ps1'
# 生产脚本若意外进入真实账号/ACL 分支，替身直接抛错，而不是给出伪造成功结果。
if($Fixture){
    function Get-LocalUser {param($Name,$ErrorAction) return $null}
    function Get-LocalGroupMember {throw 'Real group query forbidden'}
    function Get-Acl {throw 'Real ACL query forbidden'}
    function Set-Acl {throw 'ACL mutation forbidden'}
    function New-LocalUser {throw 'Account creation forbidden'}
    if($RejectGuiApply){& $adapter -Operation Plan -Config $Fixture -GuiConfirmed -ResultPath $ResultPath}
    elseif($RejectNonInteractiveApply){& $adapter -Operation Apply -Config $Fixture -NonInteractive -GuiConfirmed -ResultPath $ResultPath}
    elseif($FakeCred){& $adapter -Config $Fixture -CredPath $FakeCred -NonInteractive -ResultPath $ResultPath}
    else {& $adapter -Config $Fixture -NonInteractive -ResultPath $ResultPath}
    exit $LASTEXITCODE
}
$root=Join-Path ([IO.Path]::GetTempPath()) ('cred-isolation-plan-'+[guid]::NewGuid().ToString('N'))
$folder=Join-Path $root 'credentials';$project=Join-Path $root 'project';$editor=Join-Path $root 'Code.exe';$gateway=Join-Path $root 'gateway.jsonl';$plan=Join-Path $root 'plan.jsonl'
[IO.Directory]::CreateDirectory($folder) | Out-Null;[IO.Directory]::CreateDirectory($project) | Out-Null
[IO.File]::WriteAllText((Join-Path $folder 'folder-contract.jsonl'),'');[IO.File]::WriteAllText($editor,'')
$options=@{v=3;id='setup';rev=1;op='create';updated_ts='2026-11-22T00:00:00Z';account='SyntheticAI';credential_source='Prompt';create_account=$true;desktop_shortcut=$false;folder=$folder;project=$project;editor=$editor;gateway_config=$gateway;route_prefix='/cred/test';model='synthetic-model';client='codex'}
$route=@{prefix='/cred/test';placeholder='SYNTHETIC-TOKEN';enforce_auth=$true}
$proxy=@{v=3;id='proxy';rev=1;op='create';updated_ts='2026-11-22T00:00:00Z';listen='127.0.0.1:49999';folder=$folder;routes=@($route)}
$checks=0
# 每次重写夹具到本组候选；planned 应 exit0，其余拒绝 exit2，并始终不写项目客户端目录。
function Check-Plan([string]$expected){
    $options | ConvertTo-Json -Depth 8 -Compress | Set-Content -LiteralPath $plan -Encoding UTF8
    $proxy | ConvertTo-Json -Depth 8 -Compress | Set-Content -LiteralPath $gateway -Encoding UTF8
    $resultFile=Join-Path $root 'plan-result.json'
    $raw=& powershell -NoProfile -ExecutionPolicy Bypass -File $PSCommandPath -Fixture $plan -ResultPath $resultFile
    $result=$raw | ConvertFrom-Json
    if($result.code -ne $expected -or ($expected -eq 'planned' -and $LASTEXITCODE -ne 0) -or ($expected -ne 'planned' -and $LASTEXITCODE -ne 2)){throw ('Unexpected plan result: '+$result.code+'; expected: '+$expected)}
    # GUI 读取的文件必须与标准输出一致，失败也不能遗留上次成功结果。
    if((Get-Content -LiteralPath $resultFile -Raw -Encoding UTF8).Trim() -cne ([string]$raw).Trim()){throw 'Plan result file differs from stdout'}
    if(Test-Path -LiteralPath (Join-Path $project '.credledger-client-SyntheticAI')){throw 'Plan wrote client profile'}
    $script:checks++
}
# 先证明有效三客户端及相对路径计划能通过，再逐一注入错误，避免全拒绝的假安全实现。
foreach($client in @('codex','claude-code','opencode')){$options.client=$client;Check-Plan 'planned'}
$options.editor=$editor.Replace('\','/');Check-Plan 'planned';$options.editor=$editor
$options.folder='credentials';$options.project='project';$options.editor='Code.exe';$options.gateway_config='gateway.jsonl';$proxy.folder='credentials';Check-Plan 'planned'
$options.folder=$folder;$options.project=$project;$options.editor=$editor;$options.gateway_config=$gateway;$proxy.folder=$folder
$options.folder='C:credentials';Check-Plan 'absolute_local_paths_required';$options.folder=$folder
# 字符串 true 不能代替 JSON 布尔；后续每个字段变异都恢复到基线后再进入下一组。
$options.create_account='true';Check-Plan 'boolean_required';$options.create_account=$true
$options.account='bad/name';Check-Plan 'account_invalid';$options.account='SyntheticAI'
$options.client='unknown';Check-Plan 'client_invalid';$options.client='codex'
$route.enforce_auth=$false;Check-Plan 'gateway_invalid';$route.enforce_auth=$true
$proxy.folder=$project;Check-Plan 'gateway_folder_mismatch';$proxy.folder=$folder
# 项目目录与受保护凭证目录重叠/包含时应拒绝，防止未来 Apply 授予错误目录访问权。
$options.project=$folder;Check-Plan 'project_protected_overlap';$options.project=$project
$options.project=$root;Check-Plan 'project_protected_overlap';$options.project=$project
$options.credential_source='Unknown';Check-Plan 'credential_source_invalid'
$options.Remove('credential_source');Check-Plan 'account_binding_required'
$options.device_id='device-test';$options.account_id='account-test';$options.ai_identity_id='ai-test';Check-Plan 'account_cli_missing'
$route.subject_id='other-ai';Check-Plan 'route_identity_mismatch'
$options.Remove('ai_identity_id');Check-Plan 'account_cli_missing';$route.Remove('subject_id')
$options.credential_source='Prompt'
# 独立假 CLI 只回传 Plan 所需的引用候选和缺失账号，避免测试碰真实账号/ACL 或写凭证。
$fakeCred=Join-Path $root 'cred-plan-stub.exe'
$fakeSource=@'
using System;
public static class SyntheticCredPlan {
    public static int Main(string[] args) {
        if (args.Length == 0) return 2;
        if (args[0] == "desktop-reference-prepare") {
            Console.WriteLine("{\"ok\":true,\"code\":\"planned\",\"proposed\":[{\"id\":\"device-test\",\"entity\":\"device\",\"file\":\"devices.jsonl\"},{\"id\":\"ai-test\",\"entity\":\"ai-identity\",\"file\":\"assistants.jsonl\"}],\"created\":[],\"reused\":[]}");
            return 0;
        }
        if (args[0] == "desktop-account") {
            Console.WriteLine("{\"ok\":false,\"code\":\"account_record_missing\"}");
            return 1;
        }
        return 2;
    }
}
'@
Add-Type -TypeDefinition $fakeSource -OutputAssembly $fakeCred -OutputType ConsoleApplication
$options.device_id='device-test';$options.account_id='account-test';$options.account_file='accounts.jsonl';$options.ai_identity_id='ai-test';$options.credential_source='CredentialFolder'
$options | ConvertTo-Json -Depth 8 -Compress | Set-Content -LiteralPath $plan -Encoding UTF8
$proxy | ConvertTo-Json -Depth 8 -Compress | Set-Content -LiteralPath $gateway -Encoding UTF8
$resultFile=Join-Path $root 'first-user-plan.json'
$raw=& powershell -NoProfile -ExecutionPolicy Bypass -File $PSCommandPath -Fixture $plan -ResultPath $resultFile -FakeCred $fakeCred
$first=$raw | ConvertFrom-Json
if($LASTEXITCODE -ne 0 -or -not $first.ok -or $first.code -ne 'planned' -or $first.password_action -ne 'generate_on_apply' -or
    $first.references.proposed.Count -ne 2 -or $first.references.created.Count -ne 0 -or $first.account_id -ne 'account-test'){
    throw 'First-user CredentialFolder Plan did not preview proposed references and generated password'
}
if((Get-Content -LiteralPath $resultFile -Raw -Encoding UTF8).Trim() -cne ([string]$raw).Trim()){throw 'First-user Plan result file differs from stdout'}
if(Test-Path -LiteralPath (Join-Path $project '.credledger-client-SyntheticAI')){throw 'First-user Plan wrote client profile'}
$checks++
$options.credential_source='Prompt'
foreach($case in @(@('RejectGuiApply','gui_confirmation_invalid'),@('RejectNonInteractiveApply','interactive_confirmation_required'))){
    $resultFile=Join-Path $root ('reject-'+$case[0]+'.json')
    if($case[0] -eq 'RejectGuiApply'){$raw=& powershell -NoProfile -ExecutionPolicy Bypass -File $PSCommandPath -Fixture $plan -ResultPath $resultFile -RejectGuiApply}
    else {$raw=& powershell -NoProfile -ExecutionPolicy Bypass -File $PSCommandPath -Fixture $plan -ResultPath $resultFile -RejectNonInteractiveApply}
    $result=$raw | ConvertFrom-Json
    if($LASTEXITCODE -ne 2 -or $result.code -ne $case[1]){throw ('Unsafe Apply gate accepted: '+$case[0])}
    if((Get-Content -LiteralPath $resultFile -Raw -Encoding UTF8).Trim() -cne ([string]$raw).Trim()){throw 'Gate result file differs from stdout'}
    $checks++
}
Write-Output ('isolation synthetic Plan checks passed: '+$checks)
