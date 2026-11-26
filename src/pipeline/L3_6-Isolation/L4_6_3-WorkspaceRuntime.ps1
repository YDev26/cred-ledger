# 工作区运行时只管理已配置客户端会话，不创建账号或改 ACL。身份资料只是线索，每次操作都重查进程。
# 可点源复用函数；直接调用输出一条 JSON，ResultPath 可用于 GUI 异步读取，无密码或环境令牌输出。
[CmdletBinding()]
param([ValidateSet('Status','Start','Close','AccountStart','AccountStop','WindowStart','WindowClose','Focus','OpenShortcut')][string]$Operation='Status',[string]$Manifest,[string]$ResultPath)
$ErrorActionPreference='Stop'

function Assert-WorkspacePath([string]$Path) {
    if(-not $Path -or -not [IO.Path]::IsPathRooted($Path) -or $Path -match '["\r\n]'){throw 'path_invalid'}
    $full=[IO.Path]::GetFullPath($Path)
    for($part=$full;$part;$part=[IO.Path]::GetDirectoryName($part)){
        if((Test-Path -LiteralPath $part) -and ((Get-Item -LiteralPath $part -Force).Attributes -band [IO.FileAttributes]::ReparsePoint)){throw 'reparse_point_unsupported'}
    }
    return $full
}
function Get-WorkspaceCurrentSid { return [Security.Principal.WindowsIdentity]::GetCurrent().User.Value }
function Get-WorkspaceAccountSid([string]$Account) {
    return ([Security.Principal.NTAccount]::new($env:COMPUTERNAME,$Account)).Translate([Security.Principal.SecurityIdentifier]).Value
}
function Get-WorkspaceRuntimeFiles {
    foreach($name in @('L4_6_3-IsolatedClient.ps1','L4_6_3-WorkspaceRuntime.ps1','L4_6_2-DesktopRuntime.ps1')){
        $path=Join-Path $PSScriptRoot $name
        if(-not (Test-Path -LiteralPath $path) -and $name -eq 'L4_6_3-IsolatedClient.ps1'){$path=Join-Path $PSScriptRoot 'Start-Client.ps1'}
        $path=Assert-WorkspacePath $path
        [pscustomobject]@{name=$name;path=$path;hash=(Get-FileHash -LiteralPath $path -Algorithm SHA256).Hash}
    }
    $managed=Join-Path $PSScriptRoot 'L4_6_3-ManagedWorkspace.ps1'
    if(Test-Path -LiteralPath $managed){
        [pscustomobject]@{name='L4_6_3-ManagedWorkspace.ps1';path=$managed;hash=(Get-FileHash -LiteralPath $managed -Algorithm SHA256).Hash}
        . $managed
        try {$native=Get-ManagedWorkspaceBinary;[pscustomobject]@{name='CredWorkspaceHost.exe';path=$native;hash=(Get-FileHash -LiteralPath $native -Algorithm SHA256).Hash}}catch{if($_.Exception.Message -ne 'native_host_missing'){throw}}
    }
}
function Install-WorkspaceRuntime($Context) {
    # 只在明确 Start 时追加当前代码副本。目录继承既有受保护 ACL，不覆盖旧入口或修改权限。
    $parent=[IO.Path]::GetDirectoryName($Context.manifest)
    $acl=Get-Acl -LiteralPath $parent
    $trusted=@($Context.manager.owner_sid,'S-1-5-18','S-1-5-32-544')
    if($acl.GetOwner([Security.Principal.SecurityIdentifier]).Value -notin $trusted){throw 'launcher_directory_untrusted'}
    foreach($rule in $acl.GetAccessRules($true,$true,[Security.Principal.SecurityIdentifier])){
        if($rule.AccessControlType -ne 'Allow'){continue}
        if($rule.IdentityReference.Value -in $trusted){continue}
        if($rule.IdentityReference.Value -cne $Context.manager.sid -or ([int]$rule.FileSystemRights -band 0x000D0156)){throw 'launcher_directory_untrusted'}
    }
    if(Test-Path -LiteralPath $Context.runtime_dir){throw 'runtime_copy_mismatch'}
    $staging=Join-Path $parent ('workspace-stage-'+[guid]::NewGuid().ToString('N'))
    [IO.Directory]::CreateDirectory($staging) | Out-Null
    foreach($file in $Context.runtime_files){[IO.File]::Copy($file.path,(Join-Path $staging $file.name),$false)}
    [IO.Directory]::Move($staging,$Context.runtime_dir)
    $Context.launcher=Join-Path $Context.runtime_dir 'L4_6_3-IsolatedClient.ps1'
    $Context.helper_ready=$true
}
function Read-WorkspaceContext([string]$Path) {
    $path=Assert-WorkspacePath $Path
    $manager=Get-Content -LiteralPath $path -Raw -Encoding UTF8 | ConvertFrom-Json
    if((Get-WorkspaceAccountSid $manager.account) -ne $manager.sid){throw 'account_sid_changed'}
    if((Get-WorkspaceCurrentSid) -notin @($manager.owner_sid,$manager.sid)){throw 'management_user_required'}
    $profile=Assert-WorkspacePath ([string]$manager.profile)
    # 当前应用提供受信任代码，旧清单只提供账号/资料关系；不覆盖其历史安装副本。
    $launcher=Join-Path $PSScriptRoot 'L4_6_3-IsolatedClient.ps1'
    if(-not (Test-Path -LiteralPath $launcher)){$launcher=Join-Path $PSScriptRoot 'Start-Client.ps1'}
    $launcher=Assert-WorkspacePath $launcher
    $files=@(Get-WorkspaceRuntimeFiles)
    $hash=[Security.Cryptography.SHA256]::Create()
    try{$version=([BitConverter]::ToString($hash.ComputeHash([Text.Encoding]::UTF8.GetBytes(($files.hash -join ''))))).Replace('-','').Substring(0,16)}finally{$hash.Dispose()}
    $runtime=Join-Path ([IO.Path]::GetDirectoryName($path)) ('workspace-runtime-'+$version)
    $ready=Test-Path -LiteralPath $runtime
    if($ready){
        foreach($file in $files){$copy=Assert-WorkspacePath (Join-Path $runtime $file.name);if(-not (Test-Path -LiteralPath $copy) -or (Get-FileHash -LiteralPath $copy -Algorithm SHA256).Hash -cne $file.hash){throw 'runtime_copy_mismatch'}}
        $launcher=Join-Path $runtime 'L4_6_3-IsolatedClient.ps1'
    }
    $clientPath=Join-Path $profile 'launch.json'
    $editor=if(Test-Path -LiteralPath $clientPath){[string](Get-Content -LiteralPath (Assert-WorkspacePath $clientPath) -Raw -Encoding UTF8 | ConvertFrom-Json).editor}else{''}
    return [pscustomobject]@{manifest=$path;manager=$manager;profile=$profile;editor=$editor;launcher=$launcher;runtime_dir=$runtime;runtime_files=$files;helper_ready=$ready;session=(Join-Path $profile 'workspace-session.json');user_data=(Join-Path $profile 'vscode')}
}
function Write-WorkspaceJson([string]$Path,$Value) {
    $path=Assert-WorkspacePath $Path
    $temporary=$path+'.'+[guid]::NewGuid().ToString('N')+'.tmp'
    try {
        [IO.File]::WriteAllText($temporary,($Value | ConvertTo-Json -Depth 8 -Compress),[Text.UTF8Encoding]::new($false))
        Move-Item -LiteralPath $temporary -Destination $path -Force
    } finally {if(Test-Path -LiteralPath $temporary){Remove-Item -LiteralPath $temporary -Force}}
}
function New-WorkspaceResult([string]$State,[string]$Code,$Context) {
    return [pscustomobject]@{ok=($State -notin @('unknown','needs_update'));protocol=1;state=$State;code=$Code;can_start=($State -in @('stopped','needs_preparation'));can_close=($State -in @('running','closing','still_running'));manifest=$Context.manifest;session_file=$Context.session}
}
function Get-WorkspaceProcesses([string]$UserData,[int]$ProcessId=0,[string]$Executable='') {
    # CommandLine 不可读时无法证明没有此工作区，因此保持 unknown，不将权限失败降为 stopped。
    $filter=if($Executable){"Name = '"+[IO.Path]::GetFileName($Executable).Replace("'","''")+"'"}else{"Name = 'Code.exe' OR Name = 'Code - Insiders.exe' OR Name = 'VSCodium.exe'"}
    $rows=if($ProcessId){@(Get-CimInstance Win32_Process -Filter ('ProcessId='+$ProcessId) -ErrorAction Stop)}else{@(Get-CimInstance Win32_Process -Filter $filter -ErrorAction Stop)}
    foreach($row in $rows){
        if(-not $row.CommandLine){
            # 其他账号的编辑器可能隐藏命令行；只有已证明不属于观察账号时才能跳过。
            $other=Invoke-CimMethod -InputObject $row -MethodName GetOwnerSid -ErrorAction Stop
            if(-not $ProcessId -and $other.ReturnValue -eq 0 -and $other.Sid -and $other.Sid -cne (Get-WorkspaceCurrentSid)){continue}
            throw 'process_identity_unreadable'
        }
        $escaped=[regex]::Escape($UserData)
        $pattern='(?:^|\s)--user-data-dir(?:\s+|=)(?:"'+$escaped+'"|'+$escaped+')(?=\s|$)'
        $matchesWorkspace=$row.CommandLine -match $pattern -and $row.CommandLine -notmatch '(?:^|\s)--type(?:=|\s)'
        if(-not $matchesWorkspace -and -not $ProcessId){continue}
        $owner=Invoke-CimMethod -InputObject $row -MethodName GetOwnerSid -ErrorAction Stop
        if($owner.ReturnValue -ne 0 -or -not $owner.Sid -or -not $row.ExecutablePath){throw 'process_identity_unreadable'}
        [pscustomobject]@{pid=[int]$row.ProcessId;created_utc=$row.CreationDate.ToUniversalTime().ToString('o');owner_sid=[string]$owner.Sid;user_data=$(if($matchesWorkspace){$UserData}else{''});executable=[string]$row.ExecutablePath}
    }
}
function Test-WorkspaceIdentity($Actual,$Saved,$Context) {
    return $Actual -and $Actual.pid -eq $Saved.pid -and $Actual.created_utc -ceq $Saved.created_utc -and $Actual.owner_sid -ceq $Context.manager.sid -and $Saved.owner_sid -ceq $Context.manager.sid -and $Actual.user_data -ieq $Context.user_data -and $Saved.user_data -ieq $Context.user_data -and $Actual.executable -ieq $Saved.executable
}
function Get-WorkspaceStatus($Context) {
    $module=Join-Path ([IO.Path]::GetDirectoryName($Context.launcher)) 'L4_6_3-WorkspaceRuntime.ps1'
    if(-not (Test-Path -LiteralPath $Context.launcher) -or -not (Test-Path -LiteralPath $module) -or (Get-Content -LiteralPath $Context.launcher -Raw -Encoding UTF8) -notmatch '# CRED_WORKSPACE_PROTOCOL=1'){
        return New-WorkspaceResult 'needs_update' 'launcher_protocol_missing' $Context
    }
    $saved=if(Test-Path -LiteralPath $Context.session){Get-Content -LiteralPath (Assert-WorkspacePath $Context.session) -Raw -Encoding UTF8 | ConvertFrom-Json}else{$null}
    if($saved -and ($saved.protocol -ne 1 -or $saved.manifest -ine $Context.manifest -or $saved.user_data -ine $Context.user_data -or $saved.owner_sid -cne $Context.manager.sid)){return New-WorkspaceResult 'unknown' 'session_identity_mismatch' $Context}
    $actual=@(Get-WorkspaceProcesses $Context.user_data 0 $Context.editor)
    if($actual.Count -gt 1){return New-WorkspaceResult 'unknown' 'ambiguous_processes' $Context}
    if(-not $saved){if($actual.Count){return New-WorkspaceResult 'unknown' 'untracked_process' $Context};return New-WorkspaceResult 'stopped' 'no_session' $Context}
    if($saved.state -eq 'starting'){
        if($actual.Count){return New-WorkspaceResult 'unknown' 'startup_not_registered' $Context}
        if(([DateTime]::UtcNow-[DateTime]::Parse($saved.started_utc).ToUniversalTime()).TotalSeconds -gt 60){return New-WorkspaceResult 'unknown' 'startup_unconfirmed' $Context}
        return New-WorkspaceResult 'starting' 'launch_pending' $Context
    }
    if(-not $saved.pid -or -not $saved.created_utc -or -not $saved.executable){return New-WorkspaceResult 'unknown' 'session_invalid' $Context}
    # 单独按 PID 查一次，区分原进程退出与 PID 被别的进程重用。
    $byId=@(Get-WorkspaceProcesses $Context.user_data ([int]$saved.pid) $Context.editor)
    if($actual.Count -eq 0 -and $byId.Count -eq 0){return New-WorkspaceResult 'stopped' 'process_exited' $Context}
    if($actual.Count -ne 1 -or $byId.Count -ne 1 -or -not (Test-WorkspaceIdentity $actual[0] $saved $Context)){return New-WorkspaceResult 'unknown' 'process_identity_mismatch' $Context}
    if($saved.state -eq 'closing'){return New-WorkspaceResult 'closing' 'close_pending' $Context}
    return New-WorkspaceResult 'running' 'process_verified' $Context
}
function Invoke-WorkspaceLauncher($Context,[string]$Token) {
    Start-Process -FilePath (Join-Path $PSHOME 'powershell.exe') -ArgumentList ('-NoProfile -ExecutionPolicy Bypass -File "'+$Context.launcher+'" -Manifest "'+$Context.manifest+'" -SessionToken '+$Token) -WindowStyle Hidden | Out-Null
}
function Get-WorkspaceAccountResult($Context,[string]$Action) {
    # 跨账号的 CIM/窗口权限常不足；固定操作经既有凭据链切换身份，在编辑器所属账号执行。
    # Prompt 不在状态轮询时弹出登录框，也不承诺启动一次后保留登录会话。
    if($Context.manager.credential_source -eq 'Prompt'){return New-WorkspaceResult 'unknown' 'query_requires_login' $Context}
    if(-not $Context.helper_ready){
        return New-WorkspaceResult 'needs_preparation' 'helper_preparation_required' $Context
    }
    $reply=Join-Path $Context.profile ('workspace-control-'+[guid]::NewGuid().ToString('N')+'.json')
    $process=$null
    try {
        $arguments='-NoProfile -ExecutionPolicy Bypass -File "'+$Context.launcher+'" -Manifest "'+$Context.manifest+'" -Operation '+$Action+' -ResultPath "'+$reply+'"'
        $process=Start-Process -FilePath (Join-Path $PSHOME 'powershell.exe') -ArgumentList $arguments -WindowStyle Hidden -PassThru
        for($attempt=0;$attempt -lt 100;$attempt++){
            if([IO.File]::Exists($reply)){
                $result=Get-Content -LiteralPath (Assert-WorkspacePath $reply) -Raw -Encoding UTF8 | ConvertFrom-Json
                if($result.protocol -ne 1 -or $result.manifest -ine $Context.manifest){throw 'response_identity_mismatch'}
                Remove-Item -LiteralPath $reply -Force
                return $result
            }
            Start-Sleep -Milliseconds 100
        }
        return New-WorkspaceResult 'unknown' 'account_query_timeout' $Context
    } finally {if($process){$process.Dispose()}}
}
function Request-WorkspaceClose($Context,$Saved) {
    # 使用持有的 Process 对象再核对创建时间；仅请求主窗口正常关闭，保存提示由编辑器保留。
    $process=Get-Process -Id ([int]$Saved.pid) -ErrorAction Stop
    try {
        $null=$process.Handle
        # CIM 时间精度为微秒，Process 为 100ns；只容忍最后一位截断，再以同源 CIM 精确复核。
        if([Math]::Abs(($process.StartTime.ToUniversalTime()-[DateTime]::Parse($Saved.created_utc).ToUniversalTime()).Ticks) -ge 10){throw 'process_identity_mismatch'}
        $now=@(Get-WorkspaceProcesses $Context.user_data ([int]$Saved.pid) $Context.editor)
        if($now.Count -ne 1 -or -not (Test-WorkspaceIdentity $now[0] $Saved $Context)){throw 'process_identity_mismatch'}
        return $process.CloseMainWindow()
    } finally {$process.Dispose()}
}
function Invoke-WorkspaceOperation([string]$Action,[string]$Path) {
    $context=$null;$lock=$null
    try {
        $context=Read-WorkspaceContext $Path
        $management=(Get-WorkspaceCurrentSid) -cne $context.manager.sid
        if($management -and $Action -in @('Status','Close')){return Get-WorkspaceAccountResult $context $Action}
        if($Action -eq 'Status'){return Get-WorkspaceStatus $context}
        if($Action -eq 'Start' -and $management -and -not $context.helper_ready){Install-WorkspaceRuntime $context}
        # 同一 profile 的控制与受限启动端共用文件锁，避免重复启动或关闭同时改写会话。
        $lockPath=Assert-WorkspacePath (Join-Path $context.profile 'workspace-session.lock')
        $lock=[IO.File]::Open($lockPath,[IO.FileMode]::OpenOrCreate,[IO.FileAccess]::ReadWrite,[IO.FileShare]::None)
        $status=if($management -and $context.manager.credential_source -ne 'Prompt'){Get-WorkspaceAccountResult $context 'Status'}else{Get-WorkspaceStatus $context}
        if($Action -eq 'Status' -or $status.state -in @('unknown','needs_update')){return $status}
        if($Action -eq 'Start'){
            if((Get-WorkspaceCurrentSid) -cne $context.manager.owner_sid){throw 'management_user_required'}
            if($status.state -ne 'stopped'){return $status}
            $token=[guid]::NewGuid().ToString('N')
            $pending=@{protocol=1;manifest=$context.manifest;user_data=$context.user_data;owner_sid=$context.manager.sid;state='starting';started_utc=[DateTime]::UtcNow.ToString('o');token=$token}
            Write-WorkspaceJson $context.session $pending
            Invoke-WorkspaceLauncher $context $token
            return New-WorkspaceResult 'starting' 'launch_requested' $context
        }
        if($status.state -eq 'stopped'){return $status}
        if($status.state -eq 'starting'){return New-WorkspaceResult 'unknown' 'startup_unconfirmed' $context}
        $saved=Get-Content -LiteralPath $context.session -Raw -Encoding UTF8 | ConvertFrom-Json
        if(-not (Request-WorkspaceClose $context $saved)){return New-WorkspaceResult 'still_running' 'close_window_unavailable' $context}
        $saved.state='closing';Write-WorkspaceJson $context.session $saved
        return Get-WorkspaceStatus $context
    } catch {
        $code=if($_.Exception.Message -match '^[a-z_]+$'){$_.Exception.Message}else{'runtime_unavailable'}
        return New-WorkspaceResult 'unknown' $code $context
    } finally {if($lock){$lock.Dispose()}}
}
function Start-WorkspaceEditor($Context,$Config,[string]$Token) {
    $lock=$null
    try {
        $lockPath=Assert-WorkspacePath (Join-Path $Context.profile 'workspace-session.lock')
        # 管理端释放锁后受限端才可继续；等待有界，不隐藏永久失败。
        for($attempt=0;$attempt -lt 50 -and -not $lock;$attempt++){try{$lock=[IO.File]::Open($lockPath,[IO.FileMode]::OpenOrCreate,[IO.FileAccess]::ReadWrite,[IO.FileShare]::None)}catch{Start-Sleep -Milliseconds 100}}
        if(-not $lock){throw 'session_busy'}
        if((Get-WorkspaceCurrentSid) -cne $Context.manager.sid){throw 'client_identity_mismatch'}
        $existing=if(Test-Path -LiteralPath $Context.session){Get-Content -LiteralPath $Context.session -Raw -Encoding UTF8 | ConvertFrom-Json}else{$null}
        if($Token){
            if(-not $existing -or $existing.state -ne 'starting' -or $existing.token -cne $Token -or $existing.manifest -ine $Context.manifest -or $existing.owner_sid -cne $Context.manager.sid -or $existing.user_data -ine $Context.user_data){throw 'session_identity_mismatch'}
        } else {
            # 兼容原快捷方式；直接启动也不能绕过已有会话的真实性检查。
            $status=Get-WorkspaceStatus $Context
            if($status.state -ne 'stopped'){throw 'session_not_stopped'}
        }
        if(@(Get-WorkspaceProcesses $Context.user_data 0 $Config.editor).Count){throw 'untracked_process'}
        Start-Process -FilePath $Config.editor -ArgumentList ('--new-window --user-data-dir "'+$Context.user_data+'" --extensions-dir "'+(Join-Path $Context.profile 'extensions')+'" "'+$Config.project+'"') -WindowStyle Normal | Out-Null
        # VS Code 的初始进程可能转交窗口；按实际工作区参数寻找主进程，不保存启动器 PID。
        $actual=@()
        for($attempt=0;$attempt -lt 50;$attempt++){
            $actual=@(Get-WorkspaceProcesses $Context.user_data 0 $Config.editor)
            if($actual.Count){break};Start-Sleep -Milliseconds 100
        }
        if($actual.Count -ne 1 -or $actual[0].owner_sid -cne $Context.manager.sid -or $actual[0].executable -ine $Config.editor){throw 'editor_identity_unconfirmed'}
        $record=@{protocol=1;manifest=$Context.manifest;state='running';user_data=$Context.user_data;owner_sid=$actual[0].owner_sid;pid=$actual[0].pid;created_utc=$actual[0].created_utc;executable=$actual[0].executable}
        Write-WorkspaceJson $Context.session $record
    } finally {if($lock){$lock.Dispose()}}
}
if($MyInvocation.InvocationName -ne '.'){
    $managed=$Operation -in @('AccountStart','AccountStop','WindowStart','WindowClose','Focus','OpenShortcut')
    if(-not $managed -and $Manifest){try{$currentManager=Get-Content -LiteralPath (Assert-WorkspacePath $Manifest) -Raw -Encoding UTF8 | ConvertFrom-Json;$managed=$currentManager.runtime_protocol -eq 2 -or $Operation -eq 'Status'}catch{}}
    if($managed){
        . (Join-Path $PSScriptRoot 'L4_6_3-ManagedWorkspace.ps1')
        if($Operation -eq 'Start'){$Operation='OpenShortcut'}elseif($Operation -eq 'Close'){$Operation='WindowClose'}
        $result=Invoke-ManagedWorkspaceOperation $Operation $Manifest
    }else{$result=Invoke-WorkspaceOperation $Operation $Manifest}
    if($ResultPath){try{
        $resultFull=Assert-WorkspacePath $ResultPath
        if($resultFull -ieq $result.manifest -or $resultFull -ieq $result.session_file){throw 'result_path_invalid'}
        Write-WorkspaceJson $resultFull $result
    }catch{[Console]::Error.WriteLine('Workspace result could not be written.');exit 2}}
    $result | ConvertTo-Json -Compress
    if(-not $result.ok){exit 2}
}
