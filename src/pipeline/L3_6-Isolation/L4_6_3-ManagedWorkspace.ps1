# 双状态原生适配：管理侧读取已有账号凭据，只用安全凭据对象创建持久宿主。
# 宿主存活才代表账号会话存在；此文件不创建账号、不修改 ACL、不向参数写密码。
function Get-ManagedWorkspaceBinary {
    $root=[IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..\..\..'))
    foreach($path in @((Join-Path $PSScriptRoot 'CredWorkspaceHost.exe'),(Join-Path $root 'CredWorkspaceHost.exe'),(Join-Path $root 'build\vs\bin\Debug\CredWorkspaceHost.exe'),(Join-Path $root 'build\vs\bin\Release\CredWorkspaceHost.exe'))){
        if(Test-Path -LiteralPath $path){return Assert-WorkspacePath $path}
    }
    throw 'native_host_missing'
}
function New-ManagedWorkspaceFailure([string]$Code,$Context) {
    return [pscustomobject]@{protocol=2;ok=$false;manifest=$Context.manifest;session_kind='managed_logon';account_state='unknown';window_state='unknown';state='unknown';code=$Code;can_start=$false;can_close=$false;can_account_start=$false;can_account_stop=$false;affected_windows=@()}
}
function Invoke-ManagedWorkspaceNative($Context,[string]$Action) {
    $binary=if($Context.helper_ready){Join-Path $Context.runtime_dir 'CredWorkspaceHost.exe'}else{Get-ManagedWorkspaceBinary}
    if(-not (Test-Path -LiteralPath $binary)){throw 'native_host_missing'}
    $info=[Diagnostics.ProcessStartInfo]::new();$info.FileName=$binary;$info.UseShellExecute=$false;$info.CreateNoWindow=$true
    $info.RedirectStandardOutput=$true;$info.RedirectStandardError=$true
    $info.StandardOutputEncoding=[Text.UTF8Encoding]::new($false)
    $info.Arguments='--operation '+$Action+' "'+$Context.manifest+'"'
    $process=[Diagnostics.Process]::new();$process.StartInfo=$info
    try {
        [void]$process.Start();$output=$process.StandardOutput.ReadToEndAsync();$errorOutput=$process.StandardError.ReadToEndAsync()
        # 超时只停止观察；未完成账号/保存操作不被强杀。
        if(-not $process.WaitForExit(20000)){throw 'native_operation_timeout'}
        $value=$output.GetAwaiter().GetResult() | ConvertFrom-Json
        if($value.protocol -ne 2 -or $value.manifest -ine $Context.manifest -or ($process.ExitCode -ne 0 -and $value.ok)){throw 'native_response_invalid'}
        return $value
    } finally {$process.Dispose()}
}
function Start-ManagedWorkspaceAccount($Context) {
    . (Join-Path $PSScriptRoot 'L4_6_2-DesktopRuntime.ps1')
    $record=@{};foreach($property in $Context.manager.record.PSObject.Properties){$record[$property.Name]=[string]$property.Value}
    $secret=Invoke-DesktopAccount ([string]$Context.manager.cred) $record 'Read'
    if(-not $secret.ok){throw 'account_password_unavailable'}
    $password=$null;$credential=$null;$process=$null
    try {
        $password=Convert-DesktopPassword ([string]$secret.password);$secret.password=$null;$secret=$null
        $credential=[Management.Automation.PSCredential]::new(($env:COMPUTERNAME+'\'+$Context.manager.account),$password)
        $binary=Join-Path $Context.runtime_dir 'CredWorkspaceHost.exe'
        $process=Start-Process -FilePath $binary -ArgumentList ('--host AccountStart "'+$Context.manifest+'"') -Credential $credential -LoadUserProfile -WorkingDirectory $Context.runtime_dir -WindowStyle Hidden -PassThru
        for($attempt=0;$attempt -lt 60;$attempt++){
            $result=Invoke-ManagedWorkspaceNative $Context 'Status'
            if($result.account_state -eq 'signed_in'){return $result}
            if($process.HasExited){throw 'account_logon_failed'}
            Start-Sleep -Milliseconds 100
        }
        throw 'account_logon_unconfirmed'
    } finally {if($process){$process.Dispose()};if($password){$password.Dispose()};$credential=$null;$secret=$null}
}
function New-ManagedWorkspaceShortcut($Context) {
    if(-not $Context.manager.desktop_shortcut){return 'disabled'}
    $path=Assert-WorkspacePath ([string]$Context.manager.shortcut)
    if([IO.Path]::GetExtension($path) -ine '.lnk'){throw 'shortcut_path_invalid'}
    if(Test-Path -LiteralPath $path){return 'existing'}
    $shell=New-Object -ComObject WScript.Shell
    try {
        $link=$shell.CreateShortcut($path)
        $link.TargetPath=Join-Path $PSHOME 'powershell.exe'
        $link.Arguments='-NoProfile -ExecutionPolicy Bypass -File "'+(Join-Path $Context.runtime_dir 'L4_6_3-WorkspaceRuntime.ps1')+'" -Operation OpenShortcut -Manifest "'+$Context.manifest+'"'
        $link.WorkingDirectory=$Context.runtime_dir;$link.WindowStyle=7;$link.Save()
    } finally {if($link){[void][Runtime.InteropServices.Marshal]::ReleaseComObject($link)};[void][Runtime.InteropServices.Marshal]::ReleaseComObject($shell)}
    return 'created'
}
function Invoke-ManagedWorkspaceOperation([string]$Action,[string]$Path) {
    $context=$null
    try {
        $context=Read-WorkspaceContext $Path
        if((Get-WorkspaceCurrentSid) -cne $context.manager.owner_sid){throw 'management_user_required'}
        if($context.manager.credential_source -ne 'CredentialFolder'){throw 'query_requires_login'}
        $status=Invoke-ManagedWorkspaceNative $context 'Status'
        if(-not $status.ok -or $Action -eq 'Status'){return $status}
        if($Action -in @('AccountStart','OpenShortcut') -and $status.account_state -eq 'signed_out'){
            if(-not $context.helper_ready){Install-WorkspaceRuntime $context}
            $status=Start-ManagedWorkspaceAccount $context
        }
        if($Action -eq 'AccountStart'){return $status}
        if($Action -eq 'OpenShortcut'){$Action='WindowStart'}
        if($status.account_state -ne 'signed_in'){
            if($Action -eq 'AccountStop' -and $status.account_state -eq 'signed_out'){return $status}
            $status.code='account_start_required';return $status
        }
        if($Action -eq 'WindowStart' -and -not $context.helper_ready){Install-WorkspaceRuntime $context}
        $result=Invoke-ManagedWorkspaceNative $context $Action
        if($Action -eq 'WindowStart' -and $result.window_state -eq 'running'){
            try {$shortcut=New-ManagedWorkspaceShortcut $context;$result | Add-Member NoteProperty shortcut_state $shortcut -Force}
            catch {$result | Add-Member NoteProperty shortcut_state 'failed' -Force;$result | Add-Member NoteProperty shortcut_code 'shortcut_creation_failed' -Force}
        }
        return $result
    } catch {
        $code=if($_.Exception.Message -match '^[a-z_]+$'){$_.Exception.Message}else{'managed_runtime_unavailable'}
        return New-ManagedWorkspaceFailure $code $context
    }
}
