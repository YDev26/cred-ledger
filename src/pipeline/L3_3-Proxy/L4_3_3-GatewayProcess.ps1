# GUI/CLI 共用的代理进程控制脚本；输入显式配置与 Status/Start/Stop/Startup，输出固定状态 JSON。
# 按配置绝对路径摘要隔离运行记录，并用独占 control.lock 串行化；目录记录不是业务配置副本。
# Start/Stop 会操作真实本机进程，Startup 会改当前用户登录快捷方式；不做 grant 或 provider 验证。
# 每份配置拥有独立的运行记录；只控制本模块启动且身份仍匹配的进程。
[CmdletBinding()]
param(
    [ValidateSet('Status','Start','Stop','Startup')][string]$Operation = 'Status',
    [Parameter(Mandatory=$true)][string]$Config,
    [string]$Result,
    [string]$RuntimeRoot = (Join-Path $env:LOCALAPPDATA 'CredLedger\proxy'),
    [string]$Node = 'node',
    [string]$CredPath,
    [string]$HostPath,
    [string]$StartupDirectory = [Environment]::GetFolderPath('Startup')
)
$ErrorActionPreference = 'Stop'
$snapshot = [ordered]@{code='config_invalid';port=0;running=$false;managed=$false;automatic=$false;last_result=0}
$lock = $null
try {
    $configPath = [IO.Path]::GetFullPath($Config)
    if($CredPath){$CredPath=[IO.Path]::GetFullPath($CredPath)}
    $gatewayPath = Join-Path $PSScriptRoot 'L4_3_2-Gateway.mjs'
    $reader = Join-Path $PSScriptRoot 'L4_3_2-GatewayConfig.mjs'
    $bundledNode=Join-Path $PSScriptRoot '..\..\node.exe'
    if($Node -eq 'node' -and [IO.File]::Exists($bundledNode)){$Node=[IO.Path]::GetFullPath($bundledNode)}
    $sha = [Security.Cryptography.SHA256]::Create()
    try { $key = -join ($sha.ComputeHash([Text.Encoding]::UTF8.GetBytes($configPath.ToLowerInvariant())) | ForEach-Object { $_.ToString('x2') }) } finally { $sha.Dispose() }
    $directory = Join-Path $RuntimeRoot $key
    [IO.Directory]::CreateDirectory($directory) | Out-Null
    $lock = [IO.File]::Open((Join-Path $directory 'control.lock'), 'OpenOrCreate', 'ReadWrite', 'None')
    $statePath = Join-Path $directory 'process.json'
    $state = if (Test-Path -LiteralPath $statePath) { Get-Content -LiteralPath $statePath -Raw -Encoding UTF8 | ConvertFrom-Json } else { $null }
# PID 可能被复用，必须同时核对创建时间、可执行文件、配置路径及完整命令尾部才认领。
    function Find-OwnedProcess {
        if ($null -eq $state) { return $null }
        $candidate = Get-CimInstance Win32_Process -Filter ('ProcessId=' + [int]$state.pid) -ErrorAction SilentlyContinue
        if ($null -eq $candidate) { return $null }
        $created = ([datetime]$candidate.CreationDate).ToUniversalTime().ToString("yyyy-MM-ddTHH:mm:ss.ffffff'Z'")
        $recorded = ([datetime]$state.created).ToUniversalTime().ToString("yyyy-MM-ddTHH:mm:ss.ffffff'Z'")
        $expected = [regex]::Escape('"' + $gatewayPath + '"') + '\s+--config\s+' + [regex]::Escape('"' + $configPath + '"')
        if($state.PSObject.Properties.Name -contains 'cred' -and $state.cred){$expected+='\s+--cred-executable\s+'+[regex]::Escape('"'+$state.cred+'"')}
        $expected+='\s*$'
        if ($state.config -ine $configPath -or $created -ne $recorded -or
            $candidate.ExecutablePath -ine $state.node -or $candidate.CommandLine -notmatch $expected) { throw 'process_mismatch' }
        return $candidate
    }
    function Listening([int]$port) {
        return @(Get-NetTCPConnection -State Listen -LocalPort $port -ErrorAction SilentlyContinue)
    }
# 端口有人监听只说明占用，不能据此认领或终止对方；只有已核对记录才可停止。
    $snapshot.code = 'port_conflict'
    if ($Operation -eq 'Startup') {
        # Windows 的当前用户登录启动适配；不创建系统服务或计划任务。
        $snapshot.code = 'startup_failed'
        $nodeCommand = Get-Command $Node -CommandType Application -ErrorAction Stop | Select-Object -First 1
        $view = & $nodeCommand.Source $reader $configPath 2>$null | ConvertFrom-Json
        if ($LASTEXITCODE -ne 0 -or -not $view.ok) { throw 'config_invalid' }
        $hostFile = [IO.Path]::GetFullPath($HostPath)
        if (-not [IO.File]::Exists($hostFile) -or [IO.Path]::GetExtension($hostFile) -ine '.exe' -or
            -not [IO.Path]::IsPathRooted($StartupDirectory) -or $configPath.Contains('"')) { throw 'startup_invalid' }
# 快捷方式名称绑定配置摘要；发现同名但目标/参数不匹配时拒绝覆盖。
        $shortcutPath = Join-Path $StartupDirectory ('CredLedger-' + $key + '.lnk')
        $arguments = '--proxy-config "' + $configPath + '" --proxy-only --startup'
        $shell = New-Object -ComObject WScript.Shell
        try {
            if (Test-Path -LiteralPath $shortcutPath) {
                $shortcut = $shell.CreateShortcut($shortcutPath)
                if ($shortcut.TargetPath -ine $hostFile -or $shortcut.Arguments -cne $arguments) { throw 'startup_mismatch' }
            }
            if ($view.auto_start) {
                [IO.Directory]::CreateDirectory($StartupDirectory) | Out-Null
                $shortcut = $shell.CreateShortcut($shortcutPath)
                $shortcut.TargetPath = $hostFile; $shortcut.Arguments = $arguments
                $shortcut.WorkingDirectory = [IO.Path]::GetDirectoryName($hostFile)
                $shortcut.Description = 'CredLedger credential proxy'
                $shortcut.Save()
            } elseif (Test-Path -LiteralPath $shortcutPath) { Remove-Item -LiteralPath $shortcutPath }
            $snapshot.automatic = [bool]$view.auto_start
            $snapshot.code = 'startup_configured'
        } finally { [Runtime.InteropServices.Marshal]::ReleaseComObject($shell) | Out-Null }
    } else {
# 先按启动记录识别原进程，所以 JSONL 后来删除或改端口仍能停止原实例。
    $owned = Find-OwnedProcess
    if ($null -ne $owned) {
        # 配置已编辑或删除时，仍依据启动记录停止原实例，不误认新端口。
        $snapshot.port = [int]$state.port
        $snapshot.managed = $true
        $snapshot.running = $true
        $snapshot.code = 'running'
        if ($Operation -eq 'Stop') {
            $snapshot.code = 'stop_failed'
            $process = Get-Process -Id $owned.ProcessId -ErrorAction Stop
            if ($process.StartTime.ToUniversalTime().ToString('o') -ne $state.created) { throw 'process_mismatch' }
            $process.Kill()
            $process.WaitForExit(3000) | Out-Null
            $snapshot.running = -not $process.HasExited
            $snapshot.code = if ($snapshot.running) { 'stop_incomplete' } else { 'stopped' }
            if (-not $snapshot.running) { Remove-Item -LiteralPath $statePath -Force }
        }
    } elseif ($Operation -eq 'Stop') {
        $snapshot.code = 'stopped'
        if ($null -ne $state) { Remove-Item -LiteralPath $statePath -Force }
    } else {
        if ($null -ne $state) { Remove-Item -LiteralPath $statePath -Force }
        $snapshot.code = 'node_missing'
        $nodeCommand = Get-Command $Node -CommandType Application -ErrorAction Stop | Select-Object -First 1
        $snapshot.code = 'config_invalid'
        $view = & $nodeCommand.Source $reader $configPath 2>$null | ConvertFrom-Json
        if ($LASTEXITCODE -ne 0 -or -not $view.ok) { throw 'config_invalid' }
        $snapshot.port = [int](([string]$view.listen).Split(':')[-1])
        $listeners = @(Listening $snapshot.port)
        if ($listeners.Count -gt 0) {
            $snapshot.code = 'port_conflict'
        } elseif ($Operation -eq 'Status') {
            $snapshot.code = 'stopped'
            $snapshot.managed = $true
        } else {
            $snapshot.code = 'start_failed'
            $arguments = '"' + $gatewayPath + '" --config "' + $configPath + '"'
            if($CredPath){if($CredPath.Contains('"')){throw 'config_invalid'};$arguments+=' --cred-executable "'+[IO.Path]::GetFullPath($CredPath)+'"'}
            $process = Start-Process -FilePath $nodeCommand.Source -ArgumentList $arguments -WindowStyle Hidden -PassThru -WorkingDirectory ([IO.Path]::GetDirectoryName($configPath)) -RedirectStandardOutput (Join-Path $directory 'stdout.log') -RedirectStandardError (Join-Path $directory 'stderr.log')
# 先保存本次 PID/创建时间与启动参数，再确认监听端口归本进程；保存失败就终止刚启动者。
            $record = @{pid=$process.Id;created=$process.StartTime.ToUniversalTime().ToString('o');config=$configPath;node=$nodeCommand.Source;port=$snapshot.port;cred=$CredPath}
            try { $record | ConvertTo-Json -Compress | Set-Content -LiteralPath $statePath -Encoding UTF8 } catch { $process.Kill(); throw }
# 最多等待约 3 秒端口就绪；同端口若被别的 PID 抢占，不当作本实例启动成功。
            for ($attempt=0; $attempt -lt 30; $attempt++) {
                $process.Refresh()
                if ($process.HasExited) { break }
                $listeners = @(Listening $snapshot.port)
                if ($listeners.Count -gt 0) {
                    if (@($listeners | Where-Object { $_.OwningProcess -ne $process.Id }).Count) { break }
                    $snapshot.running = $true; $snapshot.managed = $true; $snapshot.code = 'running'; break
                }
                Start-Sleep -Milliseconds 100
            }
            if (-not $snapshot.running) {
                $process.Refresh()
                if (-not $process.HasExited) { $process.Kill(); $process.WaitForExit(3000) | Out-Null }
                Remove-Item -LiteralPath $statePath -Force
            }
        }
    }
    }
# 异常不回显含配置的文本，保留当前阶段固定状态；finally 释放控制锁，供下次明确操作。
} catch { } finally { if ($null -ne $lock) { $lock.Dispose() } }
# 只返回固定状态，不回显配置、命令行、异常或密钥。
$output = $snapshot | ConvertTo-Json -Compress
if ($Result) { [IO.File]::WriteAllText($Result, $output, [Text.UTF8Encoding]::new($false)) } else { $output }
