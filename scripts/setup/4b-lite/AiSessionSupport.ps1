# 历史 4b-lite 本机辅助，固定路径/账号/任务/端口代表当时环境，不能当作新设备通用默认或当前产品规范。
# 点源后仅定义检查/错误呈现函数；Ensure 会按需启动已登记任务，ShowError 会写固定诊断日志并尝试显示窗口。
# Shared checks. No credentials are read here; safe to dot-source in tests.
function Test-AiGatewayPort([int]$Port) {
    $client = New-Object System.Net.Sockets.TcpClient
    try {
        $pending = $client.BeginConnect('127.0.0.1', $Port, $null, $null)
        if (-not $pending.AsyncWaitHandle.WaitOne(500)) { return $false }
        $client.EndConnect($pending)
        return $true
    } catch { return $false } finally { $client.Dispose() }
}
function Assert-AiSecondaryLogon {
    $service = Get-Service -Name seclogon -ErrorAction SilentlyContinue
    if ($null -eq $service -or $service.Status -ne 'Running') {
        throw 'Secondary Logon is unavailable. In an administrator human window run: Set-Service seclogon -StartupType Automatic; Start-Service seclogon.'
    }
}
# 端口通不代表属于本程序：核对 loopback、Node 脚本及可选配置路径，不因端口冲突停止未知进程。
function Assert-AiGatewayListener([int]$Port, [string]$ExpectedConfig = '') {
    $listeners = @(Get-NetTCPConnection -LocalPort $Port -State Listen -ErrorAction SilentlyContinue)
    foreach ($listener in $listeners) {
        if ($listener.LocalAddress -ne '127.0.0.1') { continue }
        $process = Get-CimInstance Win32_Process -Filter ("ProcessId={0}" -f $listener.OwningProcess) -ErrorAction SilentlyContinue
        if ($null -ne $process -and $process.Name -eq 'node.exe' -and
            $process.CommandLine -match '(?i)(?:^|[\\/])(?:cred-gateway|L4_3_2-Gateway)\.mjs(?:"|\s|$)') {
            if ($ExpectedConfig) {
                $escapedConfig = [regex]::Escape([IO.Path]::GetFullPath($ExpectedConfig))
                if ($process.CommandLine -notmatch ('(?i)(?:^|\s)--config\s+(?:"' + $escapedConfig + '"|' + $escapedConfig + ')(?:\s|$)')) { continue }
            }
            return
        }
    }
    throw 'Gateway port is owned by another or unverifiable process. Check the loopback listener and human process permissions; no foreign process was stopped.'
}
# 历史默认 4010 与固定任务名；不存在监听时可启动任务并有限等待。此函数不是纯只读状态查询。
function Ensure-AiGateway {
    param([int]$Port = 4010, [string]$TaskName = 'CredLedger-Gateway',
          [ValidateRange(1,60)][int]$Attempts = 20)
    if (Test-AiGatewayPort $Port) { Assert-AiGatewayListener $Port; return }
    $task = Get-ScheduledTask -TaskName $TaskName -TaskPath '\' -ErrorAction SilentlyContinue
    if ($null -eq $task) { throw 'Gateway task missing. Install scripts\setup\4b-lite\Install-GatewayTask.ps1 from the human window.' }
    Start-ScheduledTask -InputObject $task -ErrorAction Stop
    for ($attempt = 0; $attempt -lt $Attempts; $attempt++) {
        if (Test-AiGatewayPort $Port) { Assert-AiGatewayListener $Port; return }
        Start-Sleep -Milliseconds 500
    }
    throw 'Gateway task did not open its loopback port. Check Task Scheduler and the configured gateway log; configuration, Node or port may be unavailable.'
}
# 只允许调用者传入固定诊断，不传原配置、凭据或子进程 stderr；日志保存在当前用户 TEMP。
function Show-AiSessionError([string]$Code, [string]$Message) {
    # Caller supplies fixed messages, never raw exceptions/config/child stderr.
    $logged = $false
    foreach ($path in @((Join-Path $env:TEMP 'credledger-ai-session.log'))) {
        try {
            New-Item -ItemType Directory -Force (Split-Path -Parent $path) | Out-Null
            Add-Content -LiteralPath $path -Encoding UTF8 -Value ("[{0}] {1}: {2}" -f (Get-Date).ToString('s'), $Code, $Message)
            $logged = $true
            break
        } catch { }
    }
    try {
        Add-Type -AssemblyName PresentationFramework
        [System.Windows.MessageBox]::Show("$Code`: $Message", 'CredLedger AI', 'OK', 'Error') | Out-Null
    } catch {
        try {
            $shell = New-Object -ComObject WScript.Shell
            $shell.Popup("$Code`: $Message", 0, 'CredLedger AI', 16) | Out-Null
        } catch { }
    }
    Write-Error -ErrorAction Continue "$Code`: $Message (log written: $logged)"
}
