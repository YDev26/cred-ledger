# 临时工作区与进程/账号替身覆盖会话状态机；不调用真实账号、ACL、编辑器或窗口关闭。
$ErrorActionPreference='Stop'
$repository=Split-Path (Split-Path $PSScriptRoot -Parent) -Parent
. (Join-Path $repository 'src\pipeline\L3_6-Isolation\L4_6_3-WorkspaceRuntime.ps1')
$realProcessQuery=${function:Get-WorkspaceProcesses};$realAccountQuery=${function:Get-WorkspaceAccountResult};$realInstaller=${function:Install-WorkspaceRuntime};$realClose=${function:Request-WorkspaceClose}
$root=Join-Path ([IO.Path]::GetTempPath()) ('cred-workspace-runtime-'+[guid]::NewGuid().ToString('N'))
[IO.Directory]::CreateDirectory($root) | Out-Null
$manifest=Join-Path $root 'manager.json';$session=Join-Path $root 'workspace-session.json'
$script:rows=@();$script:launches=0;$script:closes=0;$script:checks=0;$script:denyQuery=$false;$script:allowClose=$false
function Get-WorkspaceCurrentSid { 'S-1-5-21-1-2-3-1001' }
function Get-WorkspaceAccountSid([string]$Account) { 'S-1-5-21-1-2-3-1002' }
function Get-WorkspaceProcesses([string]$UserData,[int]$ProcessId=0) {
    if($script:denyQuery){throw 'process_identity_unreadable'}
    if($ProcessId){return @($script:rows | Where-Object {$_.pid -eq $ProcessId})}
    return $script:rows
}
function Invoke-WorkspaceLauncher($Context,[string]$Token){$script:launches++;$script:token=$Token}
function Install-WorkspaceRuntime($Context){$Context.helper_ready=$true}
function Get-WorkspaceAccountResult($Context,[string]$Action){
    if($Action -eq 'Status'){return Get-WorkspaceStatus $Context}
    function Get-WorkspaceCurrentSid { 'S-1-5-21-1-2-3-1002' }
    return Invoke-WorkspaceOperation $Action $Context.manifest
}
function Request-WorkspaceClose($Context,$Saved){$script:closes++;return $script:allowClose}
function Start-Process {param($FilePath,$ArgumentList,$WindowStyle)
    if($FilePath -ne 'SYNTHETIC-EDITOR' -or $ArgumentList -notmatch '--new-window --user-data-dir' -or $WindowStyle -ne 'Normal'){throw 'real_process_forbidden'}
    $script:rows=@([pscustomobject]@{pid=4242;created_utc='2026-11-25T10:00:00.0000000Z';owner_sid='S-1-5-21-1-2-3-1002';user_data=(Join-Path $root 'vscode');executable='SYNTHETIC-EDITOR'})
}
function Check([string]$Action,[string]$State,[string]$Code){
    $result=Invoke-WorkspaceOperation $Action $manifest
    if($result.state -ne $State -or $result.code -ne $Code){throw "Expected $Action $State/$Code; got $($result | ConvertTo-Json -Compress)"}
    if($result.can_start -ne ($State -eq 'stopped') -or $result.can_close -ne ($State -in @('running','closing','still_running'))){throw 'capability_mismatch'}
    $script:checks++;return $result
}
try {
    # 旧 manifest 无协议字段仍可创建新会话；旧安装入口从不被改写。
    Write-WorkspaceJson $manifest @{profile=$root;account='synthetic';sid='S-1-5-21-1-2-3-1002';owner_sid='S-1-5-21-1-2-3-1001';credential_source='CredentialFolder'}
    Check Status stopped no_session | Out-Null
    Check Start starting launch_requested | Out-Null
    if($script:launches -ne 1){throw 'launch_count'}
    Check Start starting launch_pending | Out-Null
    $pending=Get-Content -LiteralPath $session -Raw -Encoding UTF8 | ConvertFrom-Json
    $pending.started_utc='2000-01-01T00:00:00Z';Write-WorkspaceJson $session $pending
    Check Status unknown startup_unconfirmed | Out-Null
    $pending.started_utc=[DateTime]::UtcNow.ToString('o');Write-WorkspaceJson $session $pending
    $context=Read-WorkspaceContext $manifest
    function Get-WorkspaceCurrentSid { 'S-1-5-21-1-2-3-1002' }
    try {Start-WorkspaceEditor $context @{editor='SYNTHETIC-EDITOR';project=$root} ('0'*32);throw 'bad_token_accepted'}catch{if($_.Exception.Message -ne 'session_identity_mismatch'){throw}}
    Start-WorkspaceEditor $context @{editor='SYNTHETIC-EDITOR';project=$root} $script:token
    function Get-WorkspaceCurrentSid { 'S-1-5-21-1-2-3-1001' }
    $running=Check Status running process_verified
    Check Start running process_verified | Out-Null
    if($script:launches -ne 1){throw 'duplicate_launch'}
    Check Close still_running close_window_unavailable | Out-Null
    $script:allowClose=$true;Check Close closing close_pending | Out-Null
    $script:rows[0].created_utc='2026-11-25T11:00:00.0000000Z';Check Close unknown process_identity_mismatch | Out-Null
    if($script:closes -ne 2){throw 'mismatch_closed'}
    $script:rows[0].created_utc='2026-11-25T10:00:00.0000000Z'
    $script:rows[0].owner_sid='S-1-5-21-1-2-3-9999';Check Status unknown process_identity_mismatch | Out-Null
    $script:rows[0].owner_sid='S-1-5-21-1-2-3-1002'
    $script:rows=@($script:rows[0],$script:rows[0]);Check Status unknown ambiguous_processes | Out-Null
    $script:rows=@();Check Status stopped process_exited | Out-Null
    $script:denyQuery=$true;Check Status unknown process_identity_unreadable | Out-Null;$script:denyQuery=$false
    $record=Get-Content -LiteralPath $session -Raw -Encoding UTF8 | ConvertFrom-Json
    $record.user_data=Join-Path $root 'another-profile';Write-WorkspaceJson $session $record
    Check Start unknown session_identity_mismatch | Out-Null
    Remove-Item -LiteralPath $session
    Start-Process -FilePath 'SYNTHETIC-EDITOR' -ArgumentList '--new-window --user-data-dir' -WindowStyle Normal
    Check Start unknown untracked_process | Out-Null
    $resultPath=Join-Path $root 'result.json';Write-WorkspaceJson $resultPath $running
    $written=Get-Content -LiteralPath $resultPath -Raw -Encoding UTF8 | ConvertFrom-Json
    if($written.state -ne 'running' -or -not $written.can_close -or $written.PSObject.Properties.Name -contains 'password'){throw 'result_contract'}
    $script:checks++
    # 保留真实查询函数，仅替换 CIM 系统边界，覆盖参数匹配与不可读所有者。
    function Get-CimInstance {param($ClassName,$Filter,$ErrorAction) return $script:cimRows}
    function Invoke-CimMethod {param($InputObject,$MethodName,$ErrorAction) return [pscustomobject]@{ReturnValue=$script:ownerResult;Sid=$script:ownerSid}}
    $probeData='C:\synthetic\profile';$script:ownerResult=0;$script:ownerSid='S-1-5-21-1-2-3-1002'
    $script:cimRows=@([pscustomobject]@{ProcessId=1234;CreationDate=[DateTime]::UtcNow;ExecutablePath='C:\synthetic\Code.exe';CommandLine='Code.exe --user-data-dir "C:\synthetic\profile"'})
    foreach($arguments in @('--user-data-dir "C:\synthetic\profile"','--user-data-dir=C:\synthetic\profile','--user-data-dir C:\synthetic\profile')){
        $script:cimRows[0].CommandLine='Code.exe '+$arguments
        if(@(& $realProcessQuery $probeData).Count -ne 1){throw 'argument_match_failed'};$script:checks++
    }
    foreach($arguments in @('--user-data-dir C:\synthetic\profile-other','--user-data-dir "C:\synthetic\profile-other"','--user-data-dir C:\synthetic\profile --type=renderer')){
        $script:cimRows[0].CommandLine='Code.exe '+$arguments
        if(@(& $realProcessQuery $probeData).Count -ne 0){throw 'argument_lookalike_accepted'};$script:checks++
    }
    $script:cimRows[0].CommandLine='Code.exe --user-data-dir C:\synthetic\profile';$script:ownerResult=2
    try {& $realProcessQuery $probeData;throw 'owner_query_failure_accepted'}catch{if($_.Exception.Message -ne 'process_identity_unreadable'){throw}};$script:checks++
    $script:ownerResult=0;$script:cimRows[0].CommandLine=$null
    if(@(& $realProcessQuery $probeData).Count -ne 0){throw 'unrelated_owner_not_skipped'};$script:checks++
    $script:ownerSid='S-1-5-21-1-2-3-1001'
    try {& $realProcessQuery $probeData;throw 'own_unreadable_process_accepted'}catch{if($_.Exception.Message -ne 'process_identity_unreadable'){throw}};$script:checks++
    $context=Read-WorkspaceContext $manifest
    $preparation=& $realAccountQuery $context Status
    if($preparation.state -ne 'needs_preparation' -or -not $preparation.can_start -or $preparation.can_close){throw 'preparation_contract'};$script:checks++
    $context.manager.credential_source='Prompt';$prompt=& $realAccountQuery $context Status
    if($prompt.state -ne 'unknown' -or $prompt.code -ne 'query_requires_login' -or $prompt.can_start -or $prompt.can_close){throw 'prompt_query_contract'};$script:checks++
    # 模拟 ACL 读取，但实际只把当前脚本复制到本测试临时目录，验证不改原入口与完整性校验。
    function Get-Acl {
        param($LiteralPath)
        $acl=[pscustomobject]@{}
        $acl | Add-Member ScriptMethod GetOwner {param($Type) [pscustomobject]@{Value='S-1-5-21-1-2-3-1001'}}
        $acl | Add-Member ScriptMethod GetAccessRules {param($Explicit,$Inherited,$Type) return $script:aclRules}
        return $acl
    }
    $script:aclRules=@([pscustomobject]@{AccessControlType='Allow';IdentityReference=[pscustomobject]@{Value='S-1-1-0'};FileSystemRights=2})
    try {& $realInstaller $context;throw 'untrusted_acl_accepted'}catch{if($_.Exception.Message -ne 'launcher_directory_untrusted'){throw}};$script:checks++
    $script:aclRules=@();& $realInstaller $context
    $context=Read-WorkspaceContext $manifest
    if(-not $context.helper_ready -or -not $context.launcher.StartsWith($context.runtime_dir)){throw 'runtime_install_invalid'};$script:checks++
    function Start-Process {
        param($FilePath,$ArgumentList,$WindowStyle,[switch]$PassThru)
        if(-not $PassThru -or $WindowStyle -ne 'Hidden' -or $ArgumentList -notmatch '-Operation Status -ResultPath "([^"]+)"'){throw 'unexpected_delegate'}
        $reply=$Matches[1];Write-WorkspaceJson $reply (New-WorkspaceResult 'running' 'process_verified' $context)
        $handle=[pscustomobject]@{};$handle | Add-Member ScriptMethod Dispose {};return $handle
    }
    $delegated=& $realAccountQuery $context Status
    if($delegated.state -ne 'running' -or -not $delegated.can_close){throw 'delegate_result_invalid'};$script:checks++
    [IO.File]::AppendAllText($context.launcher,"`r`n# synthetic alteration")
    try {Read-WorkspaceContext $manifest;throw 'modified_helper_accepted'}catch{if($_.Exception.Message -ne 'runtime_copy_mismatch'){throw}};$script:checks++
    function Get-Process {
        param($Id,$ErrorAction)
        $process=[pscustomobject]@{StartTime=[DateTime]::Parse('2026-11-25T10:00:00.0000000Z')}
        $process | Add-Member ScriptProperty Handle {$script:handlePinned=$true;return 123}
        $process | Add-Member ScriptMethod CloseMainWindow {if(-not $script:handlePinned){throw 'handle_not_pinned'};return $true}
        $process | Add-Member ScriptMethod Dispose {}
        return $process
    }
    $script:rows=@([pscustomobject]@{pid=4242;created_utc='2026-11-25T10:00:00.0000000Z';owner_sid='S-1-5-21-1-2-3-1002';user_data=$context.user_data;executable='SYNTHETIC-EDITOR'})
    $script:handlePinned=$false
    if(-not (& $realClose $context $script:rows[0]) -or -not $script:handlePinned){throw 'graceful_close_not_pinned'};$script:checks++
    Write-Output ('workspace runtime synthetic checks passed: '+$script:checks)
} finally {
    # root 是本测试创建的绝对临时路径；只删除此目录，不触及安装资料。
    if([IO.Path]::GetFullPath($root).StartsWith([IO.Path]::GetFullPath([IO.Path]::GetTempPath()),[StringComparison]::OrdinalIgnoreCase)){Remove-Item -LiteralPath $root -Recurse -Force}
}
