# 真实本机进程生命周期集成：启动两份合成 Node 代理和回环冲突监听器，不调用上游。
# 每配置独立运行目录；检查改端口后仍能停旧实例、停止互不干扰、外来端口不接管。
# 登录快捷方式仅写临时 Startup 目录；还启动真实隐藏宿主验证 proxy-only 与退出停止策略。
# finally 停止本次实例并恢复审计环境；build 夹具/日志保留作排错，不修改既有 4010 监听者。
# 只启动本轮虚构代理和本地监听器，不调用上游或改变计划任务。
param([string]$CredPath,[string]$HostPath)
$ErrorActionPreference = 'Stop'
$repo = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..\..'))
$control = Join-Path $repo 'src\pipeline\L3_3-Proxy\L4_3_3-GatewayProcess.ps1'
if(-not $CredPath){$CredPath=Join-Path $repo 'build\vs\bin\Debug\cred.exe'}
if(-not $HostPath){$HostPath=Join-Path $repo 'build\vs\bin\Debug\CredLedger.exe'}
$CredPath=[IO.Path]::GetFullPath($CredPath)
$HostPath=[IO.Path]::GetFullPath($HostPath)
$root = Join-Path $repo ('build\gateway-process-' + $PID)
[IO.Directory]::CreateDirectory($root) | Out-Null
$runtime = Join-Path $root 'runtime'
$configs = @((Join-Path $root 'first proxy.jsonl'),(Join-Path $root 'second proxy.jsonl'))
function Check($ok,[string]$message) { if (-not $ok) { throw $message }; $script:checks++ }
# 使用系统分配的回环端口后释放；随后启动仍可能被抢占，因此脚本状态必须验证真实 PID 归属。
function Free-Port { $socket=[Net.Sockets.TcpListener]::new([Net.IPAddress]::Loopback,0);$socket.Start();try { return $socket.LocalEndpoint.Port } finally { $socket.Stop() } }
function Control([string]$operation,[string]$config) { $text=& $control -Operation $operation -Config $config -RuntimeRoot $runtime;return ($text | ConvertFrom-Json) }
function Old-Listener { return @((Get-NetTCPConnection -State Listen -LocalPort 4010 -ErrorAction SilentlyContinue) | ForEach-Object { $_.OwningProcess } | Sort-Object -Unique) -join ',' }
# 对既有 4010 只读记录进程集合，前后比较证明本测试没有停止或接管它。
$old = Old-Listener
$ports = @((Free-Port),(Free-Port));while ($ports[0] -eq $ports[1]) { $ports[1]=Free-Port }
$rows = @()
foreach ($index in 0..1) {
    $row=@{v=3;id=('synthetic-'+$index);rev=1;op='create';updated_ts='2026-11-22T00:00:00Z';listen=('127.0.0.1:'+$ports[$index]);folder=(Join-Path $repo 'examples\creds-demo');cred=$CredPath;routes=@(@{prefix='/test';placeholder='SYNTHETIC-ONLY';service_id='synthetic-service';credential_id='synthetic-credential';mode='direct';enforce_auth=$true;subject_id='synthetic-ai';binding_id='synthetic-binding';run_id='synthetic-run';node='synthetic-node'})}
    $rows += $row
    $row | ConvertTo-Json -Depth 8 -Compress | Set-Content -LiteralPath $configs[$index] -Encoding UTF8
}
$conflict = $null
try {
    $first=Control Start $configs[0];Write-Output ($first | ConvertTo-Json -Compress);Check ($first.code -eq 'running' -and $first.managed -and $first.port -eq $ports[0]) 'First JSONL must start on its configured port'
    $second=Control Start $configs[1];Check ($second.code -eq 'running' -and $second.managed -and $second.port -eq $ports[1]) 'Second JSONL must start independently'
    Check ((Old-Listener) -eq $old) 'Existing 4010 listener must remain unchanged'
    $state=Control Status $configs[0];Check ($state.code -eq 'running' -and $state.managed) 'Independent status must recognize its own process'
# 运行中修改 JSONL 不应热切换端口；必须先停原实例再明确启动，验证配置/运行事实分离。
    $newPort=Free-Port;$rows[0].rev=2;$rows[0].op='update';$rows[0].listen='127.0.0.1:'+$newPort
    $rows[0] | ConvertTo-Json -Depth 8 -Compress | Add-Content -LiteralPath $configs[0] -Encoding UTF8
    $state=Control Status $configs[0];Check ($state.code -eq 'running' -and $state.port -eq $ports[0]) 'Editing listen must retain the actually running old address until restart'
    $state=Control Stop $configs[0];Check ($state.code -eq 'stopped' -and -not $state.running) 'Stop must target the retained instance after config edit'
    Check ((Control Status $configs[1]).code -eq 'running') 'Stopping first must preserve second'
    $state=Control Start $configs[0];Check ($state.code -eq 'running' -and $state.port -eq $newPort) 'Explicit restart must use updated JSONL listen'
    Control Stop $configs[0] | Out-Null
# 用本测试拥有的 TcpListener 制造竞争者，Stop 必须保留该外来进程的监听。
    $conflict=[Net.Sockets.TcpListener]::new([Net.IPAddress]::Loopback,$newPort);$conflict.Start()
    $state=Control Start $configs[0];Check ($state.code -eq 'port_conflict' -and -not $state.managed) 'Unrelated listener must not be adopted'
    $state=Control Stop $configs[0];Check (-not $state.running -and $conflict.Server.IsBound) 'Stop without ownership must leave unrelated listener untouched'
    $conflict.Stop();$conflict=$null
    # 启动项只写本轮临时目录，绝不写真实用户 Startup 或计划任务。
    $startupDirectory=Join-Path $root 'synthetic-startup'
    $hostFile=$HostPath
    $rows[0].rev=3;$rows[0].auto_start=$true
    $rows[0] | ConvertTo-Json -Depth 8 -Compress | Add-Content -LiteralPath $configs[0] -Encoding UTF8
    $startup=& $control -Operation Startup -Config $configs[0] -RuntimeRoot $runtime -HostPath $hostFile -StartupDirectory $startupDirectory | ConvertFrom-Json
    $links=@(Get-ChildItem -LiteralPath $startupDirectory -Filter '*.lnk')
    Check ($startup.code -eq 'startup_configured' -and $startup.automatic -and $links.Count -eq 1) 'Opt-in JSONL must create one per-config shortcut in the synthetic Startup directory'
# 下面的 C# here-string 仅声明窗口枚举接口，测试可读取隐藏宿主窗口并发送正常关闭消息。
    Add-Type @'
using System;
using System.Runtime.InteropServices;
public static class CredProxyHostProbe {
    public delegate bool WindowVisitor(IntPtr window, IntPtr data);
    [DllImport("user32.dll")] public static extern bool EnumWindows(WindowVisitor visit, IntPtr data);
    [DllImport("user32.dll")] public static extern uint GetWindowThreadProcessId(IntPtr window, out uint pid);
    [DllImport("user32.dll")] public static extern bool IsWindowVisible(IntPtr window);
    [DllImport("user32.dll")] public static extern bool PostMessage(IntPtr window, uint message, IntPtr w, IntPtr l);
}
'@
# 实际宿主审计重定向到夹具；关闭后还检查所属代理停止，不能只用宿主进程退出作结论。
    $priorAudit=$env:CRED_AUDIT_DIR;$env:CRED_AUDIT_DIR=Join-Path $root 'host-audit'
    $hostProcess=Start-Process -FilePath $hostFile -ArgumentList ('--proxy-config "'+$configs[0]+'" --proxy-only --startup') -WindowStyle Hidden -PassThru
    try {
        $deadline=[datetime]::UtcNow.AddSeconds(10)
        do { Start-Sleep -Milliseconds 100; $hostProcess.Refresh(); $listening=@(Get-NetTCPConnection -State Listen -LocalPort $newPort -ErrorAction SilentlyContinue) } while (-not $listening.Count -and -not $hostProcess.HasExited -and [datetime]::UtcNow -lt $deadline)
        # 端口开始监听后宿主仍可能持有控制锁；等待可验证的归属状态，而非固定延时。
        do {
            Start-Sleep -Milliseconds 100
            $hostProcess.Refresh()
            $hostState=& $control -Operation Status -Config $configs[0] | ConvertFrom-Json
        } while (-not ($hostState.running -and $hostState.managed) -and -not $hostProcess.HasExited -and [datetime]::UtcNow -lt $deadline)
        if(-not ($hostState.running -and $hostState.managed -and -not $hostProcess.HasExited)){
            Write-Output ('Host startup diagnostic: '+($hostState|ConvertTo-Json -Compress)+' exited='+$hostProcess.HasExited)
            if($hostProcess.HasExited){Write-Output ('Host exit code: '+$hostProcess.ExitCode)}
        }
        Check ($hostState.running -and $hostState.managed -and -not $hostProcess.HasExited) 'Actual startup host must load its JSONL and keep the owned proxy alive'
        $script:hostWindows=@();$script:visibleHost=$false
        [CredProxyHostProbe]::EnumWindows({param($window,$data) [uint32]$ownerId=0;[CredProxyHostProbe]::GetWindowThreadProcessId($window,[ref]$ownerId) | Out-Null;if($ownerId -eq $hostProcess.Id){$script:hostWindows+= $window;if([CredProxyHostProbe]::IsWindowVisible($window)){$script:visibleHost=$true}};return $true},[IntPtr]::Zero) | Out-Null
        Check (-not $visibleHost -and $hostWindows.Count -gt 0) 'Proxy-only startup must not expose the management window'
        foreach($window in $hostWindows){[CredProxyHostProbe]::PostMessage($window,0x10,[IntPtr]::Zero,[IntPtr]::Zero) | Out-Null}
        Check ($hostProcess.WaitForExit(8000) -and -not ((& $control -Operation Status -Config $configs[0] | ConvertFrom-Json).running)) 'Default close policy must stop the owned proxy and exit the hidden host'
    } finally { & $control -Operation Stop -Config $configs[0] | Out-Null;$hostProcess.Refresh();if(-not $hostProcess.HasExited){$hostProcess.Kill();$hostProcess.WaitForExit(3000) | Out-Null};$env:CRED_AUDIT_DIR=$priorAudit }
    $shell=New-Object -ComObject WScript.Shell
    try {
        $shortcut=$shell.CreateShortcut($links[0].FullName)
        Check ($shortcut.TargetPath -ieq $hostFile -and $shortcut.Arguments -eq ('--proxy-config "'+$configs[0]+'" --proxy-only --startup')) 'Startup must target the same host in hidden proxy-only mode with the exact config path'
        $rows[0].rev=4;$rows[0].auto_start=$false
        $rows[0] | ConvertTo-Json -Depth 8 -Compress | Add-Content -LiteralPath $configs[0] -Encoding UTF8
# 同名快捷方式内容已被改成外来入口后必须保留；恢复身份才允许 opt-out 删除。
        $shortcut.Arguments='--foreign-entry';$shortcut.Save()
        $startup=& $control -Operation Startup -Config $configs[0] -RuntimeRoot $runtime -HostPath $hostFile -StartupDirectory $startupDirectory | ConvertFrom-Json
        Check ($startup.code -eq 'startup_failed' -and [IO.File]::Exists($links[0].FullName)) 'Disabling must preserve a shortcut whose ownership no longer matches'
        $shortcut.Arguments='--proxy-config "'+$configs[0]+'" --proxy-only --startup';$shortcut.Save()
        $startup=& $control -Operation Startup -Config $configs[0] -RuntimeRoot $runtime -HostPath $hostFile -StartupDirectory $startupDirectory | ConvertFrom-Json
        Check ($startup.code -eq 'startup_configured' -and -not $startup.automatic -and -not [IO.File]::Exists($links[0].FullName)) 'Opt-out must remove only the matching owned synthetic shortcut'
    } finally { [Runtime.InteropServices.Marshal]::ReleaseComObject($shell) | Out-Null }
    '{invalid SYNTHETIC-SECRET-SENTINEL' | Set-Content -LiteralPath $configs[1] -Encoding UTF8
    $state=Control Stop $configs[1];Check ($state.code -eq 'stopped') 'Owned process must remain stoppable after config becomes unreadable'
    $text=& $control -Operation Start -Config $configs[1] -RuntimeRoot $runtime
    Check (($text | ConvertFrom-Json).code -eq 'config_invalid' -and $text -notmatch 'SYNTHETIC-SECRET-SENTINEL') 'Invalid config must return fixed redacted status'
    Check ((Old-Listener) -eq $old) 'Existing 4010 listener must remain unchanged at completion'
    Write-Output ('Gateway process checks passed: '+$checks)
} finally {
    foreach ($config in $configs) { Control Stop $config | Out-Null }
    if ($null -ne $conflict) { $conflict.Stop() }
}
