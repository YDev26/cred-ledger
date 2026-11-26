# 同一个启动器按当前 SID 分成管理侧与受限账号侧：管理者取得专用凭据并切换账号，目标账号只读自己的客户端配置再启动编辑器。
# manager 清单应来自受保护目录；用户名必须与原 SID 对应，防止账号删除重建后误用同名身份。
# 客户端资料不含上游真实密钥；入口核对账号后才启动编辑器。
[CmdletBinding()]
param([Parameter(Mandatory=$true)][string]$Manifest,[string]$SessionToken,[ValidateSet('Start','Status','Close')][string]$Operation='Start',[string]$ResultPath)
# CRED_WORKSPACE_PROTOCOL=1
$ErrorActionPreference='Stop'
try {
if($Manifest.Contains('"') -or -not [IO.Path]::IsPathRooted($Manifest)){throw 'manifest_invalid'}
if($SessionToken -and $SessionToken -notmatch '^[a-f0-9]{32}$'){throw 'session_token_invalid'}
$manager=Get-Content -LiteralPath $Manifest -Raw -Encoding UTF8 | ConvertFrom-Json
$identity=[Security.Principal.WindowsIdentity]::GetCurrent()
$expected=([Security.Principal.NTAccount]::new($env:COMPUTERNAME,[string]$manager.account)).Translate([Security.Principal.SecurityIdentifier])
if($expected.Value -ne $manager.sid){throw 'account_sid_changed'}
if($manager.runtime_protocol -eq 2){
    if($identity.User.Value -ne $manager.owner_sid){throw 'management_user_required'}
    . (Join-Path $PSScriptRoot 'L4_6_3-WorkspaceRuntime.ps1')
    . (Join-Path $PSScriptRoot 'L4_6_3-ManagedWorkspace.ps1')
    $action=if($Operation -eq 'Start'){'OpenShortcut'}elseif($Operation -eq 'Close'){'WindowClose'}else{'Status'}
    $result=Invoke-ManagedWorkspaceOperation $action $Manifest
    if($ResultPath){Write-WorkspaceJson $ResultPath $result}
    $result | ConvertTo-Json -Compress -Depth 8
    if(-not $result.ok){exit 2};exit 0
}
if($Operation -ne 'Start'){
    . (Join-Path $PSScriptRoot 'L4_6_3-WorkspaceRuntime.ps1') -Operation $Operation -Manifest $Manifest -ResultPath $ResultPath
    $resultFull=Assert-WorkspacePath $ResultPath
    if([IO.Path]::GetDirectoryName($resultFull) -ine [IO.Path]::GetFullPath([string]$manager.profile) -or [IO.Path]::GetFileName($resultFull) -notmatch '^workspace-control-[a-f0-9]{32}\.json$'){throw 'result_path_invalid'}
}
# 只有 owner_sid 可代表管理者发起切换；受限侧后续分支不点源管理模块，也不读取凭证夹密码。
if($identity.User.Value -ne $expected.Value){
    if($identity.User.Value -ne $manager.owner_sid){throw 'management_user_required'}
    if($manager.credential_source -eq 'CredentialFolder'){
        . (Join-Path $PSScriptRoot 'L4_6_2-DesktopRuntime.ps1')
        $record=@{};foreach($property in $manager.record.PSObject.Properties){$record[$property.Name]=[string]$property.Value}
        $secret=Invoke-DesktopAccount ([string]$manager.cred) $record 'Read'
        if(-not $secret.ok){throw 'account_password_unavailable'}
        try {$password=Convert-DesktopPassword ([string]$secret.password);$credential=[Management.Automation.PSCredential]::new(($env:COMPUTERNAME+'\'+$manager.account),$password)} finally {$secret.password=$null;$secret=$null}
    } elseif($manager.credential_source -eq 'Prompt'){
        $credential=Get-Credential -UserName ($env:COMPUTERNAME+'\'+$manager.account) -Message 'Start isolated AI editor'
        if($null -eq $credential){exit 2}
    } else {throw 'credential_source_invalid'}
    $sessionArgument=if($SessionToken){' -SessionToken '+$SessionToken}else{''}
    if($Operation -ne 'Start'){$sessionArgument+=' -Operation '+$Operation+' -ResultPath "'+$resultFull+'"'}
    try {Start-Process -FilePath (Join-Path $PSHOME 'powershell.exe') -ArgumentList ('-NoProfile -ExecutionPolicy Bypass -File "'+$PSCommandPath+'" -Manifest "'+$Manifest+'"'+$sessionArgument) -Credential $credential -LoadUserProfile -WindowStyle Hidden}
    finally {if($credential){$credential.Password.Dispose()};$credential=$null}
    exit 0
}
# 状态/关闭在目标账号中执行，不设置客户端环境，也不启动编辑器。
if($Operation -ne 'Start'){
    $result=Invoke-WorkspaceOperation $Operation $Manifest
    Write-WorkspaceJson $resultFull $result
    if(-not $result.ok){exit 2};exit 0
}
# 此分支已确认目标本地账号；不导入CLI模块，也不读取凭证夹。
$Profile=[string]$manager.profile
$config=Get-Content -LiteralPath (Join-Path $Profile 'launch.json') -Raw -Encoding UTF8 | ConvertFrom-Json
if($config.sid -ne $expected.Value -or $config.account -ne $manager.account -or $config.profile -ne $Profile){throw 'client_identity_mismatch'}
foreach($value in @($Profile,[string]$config.editor,[string]$config.project)){if($value.Contains('"') -or $value.Contains("`r") -or $value.Contains("`n")){throw 'client_path_invalid'}}
# 环境只写 Process 作用域，随后由编辑器子进程继承，不改用户/系统级环境；客户端资料持有代理占位 token 而非上游密钥。
foreach($property in $config.environment.PSObject.Properties){[Environment]::SetEnvironmentVariable($property.Name,[string]$property.Value,'Process')}
# 使用独立VS Code用户资料；插件安装由用户在此隔离窗口明确完成。
. (Join-Path $PSScriptRoot 'L4_6_3-WorkspaceRuntime.ps1') -Operation $Operation -Manifest $Manifest -ResultPath $ResultPath
Start-WorkspaceEditor (Read-WorkspaceContext $Manifest) $config $SessionToken
} catch {[Console]::Error.WriteLine('Isolated client startup failed; verify account password, protected launcher and client profile.');exit 2}
