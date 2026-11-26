# 历史 4b-lite 本机辅助，固定路径/账号/任务/端口代表当时环境，不能当作新设备通用默认或当前产品规范。
# 供任务控制器点源的共享函数；生产读取器投影 listen，再校验任务动作和监听进程归属，返回固定状态快照。
# Shared task control logic. No raw config or exceptions are returned.
function Read-GatewayListen {
    param([Parameter(Mandatory=$true)][string]$Config, [string]$Node = 'node')
    $reader = Join-Path $PSScriptRoot '..\..\..\src\pipeline\L3_3-Proxy\L4_3_2-GatewayConfig.mjs'
    $result = & $Node $reader $Config 2>$null | ConvertFrom-Json
    if ($LASTEXITCODE -ne 0 -or -not $result.ok) { throw 'config_invalid' }
    return [string]$result.listen
}
# 默认 Status；Start/Stop 要求唯一动作精确匹配 runner/config，避免控制同名但不属于本辅助安装器的任务。
function Invoke-GatewayTaskControl {
    param([ValidateSet('Status','Start','Stop')][string]$Operation = 'Status',
          [Parameter(Mandatory=$true)][string]$Config,
          [string]$TaskName = 'CredLedger-Gateway')
    $snapshot = [ordered]@{ code='config_invalid'; port=0; running=$false; managed=$false; automatic=$false; last_result=0 }
    try {
        $listen = Read-GatewayListen -Config $Config
        if ($listen -notmatch '^127\.0\.0\.1:([0-9]{1,5})$') { throw 'config_invalid' }
        $port = [int]$Matches[1]
        if ($port -lt 1 -or $port -gt 65535) { throw 'config_invalid' }
        $snapshot.port = $port
        $task = Get-ScheduledTask -TaskName $TaskName -TaskPath '\' -ErrorAction SilentlyContinue
        $runner = Join-Path $PSScriptRoot 'Run-GatewayTask.ps1'
        $resolvedConfig = [IO.Path]::GetFullPath($Config)
        if ($null -ne $task) {
            $actions = @($task.Actions)
            # Only control the exact foreground runner/config installed by our installer.
            # Reject extra actions, powershell commands or an unrelated similarly named task.
            $pattern = '^\s*-NoProfile -ExecutionPolicy Bypass -WindowStyle Hidden -File "' +
                [regex]::Escape($runner) + '" -Node "[^"\r\n]+" -Config "' +
                [regex]::Escape($resolvedConfig) + '" -LogDir "[^"\r\n]+"\s*$'
            $expectedExe = "$env:SystemRoot\System32\WindowsPowerShell\v1.0\powershell.exe"
            $snapshot.managed = $actions.Count -eq 1 -and $actions[0].Execute -ieq $expectedExe -and $actions[0].Arguments -match $pattern
            $snapshot.automatic = @($task.Triggers | Where-Object { $null -ne $_ }).Count -gt 0
            if ($snapshot.managed) {
                if($actions[0].Arguments -match '-Node "([^"\r\n]+)"') {
                    if(-not (Test-Path -LiteralPath $Matches[1] -PathType Leaf)) {
                        $snapshot.code='node_missing'
                        return [pscustomobject]$snapshot
                    }
                }
                $info = Get-ScheduledTaskInfo -InputObject $task
                $snapshot.last_result = [long]$info.LastTaskResult
            }
        }
        $snapshot.code = 'stopped'
        if (Test-AiGatewayPort $port) {
            $snapshot.code = 'port_conflict'
            Assert-AiGatewayListener -Port $port -ExpectedConfig $resolvedConfig
            $snapshot.running = $true
            $snapshot.code = 'running'
        }
        if ($Operation -ne 'Status' -and -not $snapshot.managed) {
            $snapshot.code = 'task_missing_or_mismatch'
        } elseif ($Operation -eq 'Start') {
            $snapshot.code = 'start_failed'
            Ensure-AiGateway -Port $port -TaskName $TaskName
            Assert-AiGatewayListener -Port $port -ExpectedConfig $resolvedConfig
            $snapshot.running = $true
            $snapshot.code = 'running'
        # 停止由任务计划程序管理的前台进程树，并有限等待端口关闭；stop_incomplete 明示仍监听，不伪报停止成功。
        } elseif ($Operation -eq 'Stop') {
            # Stop only the known task. Task Scheduler owns its foreground process tree.
            $snapshot.code = 'stop_failed'
            Stop-ScheduledTask -InputObject $task
            for ($attempt=0; $attempt -lt 20; $attempt++) {
                if (-not (Test-AiGatewayPort $port)) { break }
                Start-Sleep -Milliseconds 250
            }
            $snapshot.running = Test-AiGatewayPort $port
            $snapshot.code = if ($snapshot.running) { 'stop_incomplete' } else { 'stopped' }
        }
    } catch { }
    return [pscustomobject]$snapshot
}
