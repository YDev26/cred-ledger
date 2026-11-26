# 隔离客户端启动器的 SID/资料一致性测试，读取当前身份只用于合成匹配元数据。
# 子进程替换 Start-Process，任何真实账号凭证或非合成编辑器启动都会抛错。
# 覆盖资料一致成功、client SID 错误和 manager SID 错误；不读取真实凭证或进行账号切换。
# 仅用当前SID合成客户端资料；禁止真正启动编辑器或切换账号。
[CmdletBinding()]
param([string]$Fixture,[string]$Expected,[ValidateSet('Start','Status','Close')][string]$SessionOperation='Start')
$ErrorActionPreference='Stop'
$repository=Split-Path (Split-Path $PSScriptRoot -Parent) -Parent
$launcher=Join-Path $repository 'src\pipeline\L3_6-Isolation\L4_6_3-IsolatedClient.ps1'
# 同一脚本兼作子进程入口；先安装进程替身，再调用生产 launcher，确保只观察启动参数。
if($Fixture){
    $script:started=$false
    function Start-Process {
        param($FilePath,$ArgumentList,$WindowStyle,$Credential,[switch]$LoadUserProfile)
        if($Credential -or $FilePath -ne 'SYNTHETIC-EDITOR' -or $ArgumentList -notmatch '\-\-user-data-dir'){throw 'Unexpected process launch'}
        $script:started=$true
        Write-Output 'synthetic-editor-started'
    }
    function Get-CimInstance {
        param($ClassName,$Filter,$ErrorAction)
        if($script:started){[pscustomobject]@{ProcessId=4242;CreationDate=[DateTime]::UtcNow.Date;CommandLine=('"SYNTHETIC-EDITOR" --user-data-dir "'+(Join-Path (Split-Path $Fixture -Parent) 'vscode')+'"');ExecutablePath='SYNTHETIC-EDITOR'}}
    }
    function Invoke-CimMethod {param($InputObject,$MethodName,$ErrorAction) [pscustomobject]@{ReturnValue=0;Sid=[Security.Principal.WindowsIdentity]::GetCurrent().User.Value}}
    if($SessionOperation -eq 'Start'){& $launcher -Manifest $Fixture}
    else {& $launcher -Manifest $Fixture -Operation $SessionOperation -ResultPath (Join-Path (Split-Path $Fixture -Parent) ('workspace-control-'+('a'*32)+'.json'))}
    exit $LASTEXITCODE
}
$root=Join-Path ([IO.Path]::GetTempPath()) ('cred-isolated-client-'+[guid]::NewGuid().ToString('N'))
[IO.Directory]::CreateDirectory($root) | Out-Null
$identity=[Security.Principal.WindowsIdentity]::GetCurrent();$account=$identity.Name.Split('\')[-1]
$manifest=Join-Path $root 'manager.json';$launch=Join-Path $root 'launch.json'
$manager=@{profile=$root;account=$account;sid=$identity.User.Value;owner_sid=$identity.User.Value;credential_source='CredentialFolder';cred='FORBIDDEN-CLI';record=@{folder='FORBIDDEN-CREDENTIAL-FOLDER'}}
$client=@{profile=$root;account=$account;sid=$identity.User.Value;editor='SYNTHETIC-EDITOR';project=$root;environment=@{CREDLEDGER_SYNTHETIC='1'}}
# 每组写完整独立 manifest/launch，再从退出码和合成启动标记两方面判定，不能把未启动误当成功。
function Check-Launch([int]$Exit,[bool]$Started){
    $manager | ConvertTo-Json -Depth 5 | Set-Content -LiteralPath $manifest -Encoding UTF8
    $client | ConvertTo-Json -Depth 5 | Set-Content -LiteralPath $launch -Encoding UTF8
    $ErrorActionPreference='Continue'
    $output=& powershell -NoProfile -ExecutionPolicy Bypass -File $PSCommandPath -Fixture $manifest 2>&1
    $actualExit=$LASTEXITCODE;$ErrorActionPreference='Stop'
    $didStart=Test-Path -LiteralPath (Join-Path $root 'workspace-session.json')
    if($actualExit -ne $Exit -or $didStart -ne $Started){throw ('Unexpected launcher result: exit '+$actualExit+' expected '+$Exit+'; started '+$didStart+' expected '+$Started)}
    if($didStart){Remove-Item -LiteralPath (Join-Path $root 'workspace-session.json')}
}
Check-Launch 0 $true
# 错误 SID 用非当前身份标识，预期 exit2 且不得触发替身启动。
$client.sid='S-1-0-0';Check-Launch 2 $false;$client.sid=$identity.User.Value
$manager.sid='S-1-0-0';Check-Launch 2 $false
$manager.sid=$identity.User.Value;$manager | ConvertTo-Json -Depth 5 | Set-Content -LiteralPath $manifest -Encoding UTF8
# 固定 Status/Close 从目标账号运行；client 故意保持错误 SID，证明未执行编辑器启动分支。
foreach($action in @('Status','Close')){
    $reply=Join-Path $root ('workspace-control-'+('a'*32)+'.json')
    $output=& powershell -NoProfile -ExecutionPolicy Bypass -File $PSCommandPath -Fixture $manifest -SessionOperation $action 2>&1
    if($LASTEXITCODE -ne 0){throw ('Control operation failed: '+$action+' '+$output)}
    $result=Get-Content -LiteralPath $reply -Raw -Encoding UTF8 | ConvertFrom-Json
    if($result.state -ne 'stopped' -or -not $result.can_start -or $result.can_close){throw 'control_result_invalid'}
    Remove-Item -LiteralPath $reply
}
Write-Output 'isolated client synthetic checks passed: 5'
if([IO.Path]::GetFullPath($root).StartsWith([IO.Path]::GetFullPath([IO.Path]::GetTempPath()),[StringComparison]::OrdinalIgnoreCase)){Remove-Item -LiteralPath $root -Recurse -Force}
