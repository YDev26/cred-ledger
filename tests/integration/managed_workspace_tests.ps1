# 固定操作适配测试：替换账号/原生边界，不读取真实凭据、创建账号或改变 ACL。
$ErrorActionPreference='Stop'
$repository=Split-Path (Split-Path $PSScriptRoot -Parent) -Parent
. (Join-Path $repository 'src/pipeline/L3_6-Isolation/L4_6_3-WorkspaceRuntime.ps1')
. (Join-Path $repository 'src/pipeline/L3_6-Isolation/L4_6_3-ManagedWorkspace.ps1')
$script:account='signed_out';$script:window='stopped';$script:opens=0;$script:starts=0;$script:shortcuts=0;$script:cancel=$false;$script:unknown=$false
$context=[pscustomobject]@{manifest='C:\synthetic\manager.json';runtime_dir='C:\synthetic\runtime';helper_ready=$true;manager=[pscustomobject]@{owner_sid='manager';runtime_protocol=2;credential_source='CredentialFolder';desktop_shortcut=$true}}
function Read-WorkspaceContext {param($Path) return $script:context}
function Get-WorkspaceCurrentSid {return 'manager'}
function Install-WorkspaceRuntime {param($Context) throw 'unexpected_install'}
function Start-ManagedWorkspaceAccount {param($Context) $script:starts++;$script:account='signed_in';return Invoke-ManagedWorkspaceNative $Context Status}
function New-ManagedWorkspaceShortcut {param($Context) $script:shortcuts++;return 'created'}
function Invoke-ManagedWorkspaceNative {
    param($Context,$Action)
    if($script:unknown){return New-ManagedWorkspaceFailure 'unmanaged_account_logon' $Context}
    switch($Action){
        WindowStart {$script:opens++;$script:window='running'}
        WindowClose {if(-not $script:cancel){$script:window='stopped'}}
        AccountStop {if(-not $script:cancel){$script:window='stopped';$script:account='signed_out'}}
    }
    return [pscustomobject]@{protocol=2;ok=$true;account_state=$script:account;window_state=$script:window;state=$script:window;code='session_verified';can_start=($script:window -eq 'stopped');can_close=($script:window -eq 'running')}
}
$checks=0
function Check($Value,[string]$Message){if(-not $Value){throw $Message};$script:checks++}
$result=Invoke-ManagedWorkspaceOperation WindowStart $context.manifest
Check ($script:starts -eq 0 -and $script:opens -eq 0 -and $result.code -eq 'account_start_required') 'window_started_without_account_consent'
$result=Invoke-ManagedWorkspaceOperation AccountStart $context.manifest
Check ($script:starts -eq 1 -and $script:opens -eq 0 -and $result.account_state -eq 'signed_in') 'account_on_opened_window'
$result=Invoke-ManagedWorkspaceOperation WindowStart $context.manifest
Check ($result.window_state -eq 'running' -and $script:shortcuts -eq 1) 'window_shortcut_missing'
$script:cancel=$true;$result=Invoke-ManagedWorkspaceOperation WindowClose $context.manifest
Check ($result.window_state -eq 'running' -and $result.account_state -eq 'signed_in') 'save_cancel_lost_state'
$result=Invoke-ManagedWorkspaceOperation AccountStop $context.manifest
Check ($result.window_state -eq 'running' -and $result.account_state -eq 'signed_in') 'signout_cancel_lost_state'
$script:cancel=$false;$result=Invoke-ManagedWorkspaceOperation WindowClose $context.manifest
Check ($result.window_state -eq 'stopped' -and $result.account_state -eq 'signed_in') 'window_close_signed_out'
$result=Invoke-ManagedWorkspaceOperation AccountStop $context.manifest
Check ($result.account_state -eq 'signed_out') 'account_not_signed_out'
$script:unknown=$true;$result=Invoke-ManagedWorkspaceOperation AccountStart $context.manifest
Check (-not $result.ok -and $script:starts -eq 1) 'unknown_started_account'
$script:unknown=$false;$context.manager.credential_source='Prompt';$result=Invoke-ManagedWorkspaceOperation AccountStart $context.manifest
Check ($result.code -eq 'query_requires_login' -and $script:starts -eq 1) 'prompt_started_account'
Write-Output ('managed workspace synthetic checks passed: '+$checks)
