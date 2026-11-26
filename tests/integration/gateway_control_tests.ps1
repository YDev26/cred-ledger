# 保留的计划任务控制适配测试：mock Scheduler、端口、Node 存在性和启动/停止动作。
# 检查任务身份匹配、缺依赖、端口冲突及固定脱敏错误；这里不会操作真实任务或监听器。
# 仅在 build 写入 PID 独占合成 JSONL，finally 删除；最后独立作用域验证监听命令绑定确切配置。
# 这是旧任务适配的覆盖，不代表当前 GatewayProcess 真实进程控制已经在本测试执行。
# Synthetic config and mocked Scheduler/ports; never accesses real tasks or credentials.
$ErrorActionPreference = 'Stop'
. (Join-Path $PSScriptRoot '..\..\scripts\setup\4b-lite\GatewayTaskSupport.ps1')
function Assert($ok, [string]$message) { if (-not $ok) { throw $message } }
$buildRoot = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..\..\build'))
$config = [IO.Path]::GetFullPath((Join-Path $buildRoot ("gateway-control-tests-" + $PID + '.jsonl')))
$runner = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..\..\scripts\setup\4b-lite\Run-GatewayTask.ps1'))
@{v=3;id='control-proxy';rev=1;op='create';updated_ts='2026-11-20T00:00:00Z';listen='127.0.0.1:4010';placeholder='CONTROL-SECRET-SENTINEL'} | ConvertTo-Json -Compress | Set-Content -LiteralPath $config -Encoding UTF8
$script:running = $false
$script:validListener = $true
$script:taskPresent = $false
$script:correctTask = $true
$script:starts = 0
$script:stops = 0
$script:nodePresent = $true
# 返回可切换的合成任务动作，故意错误命令用于验证“有同名任务”不等于可接管。
function Get-ScheduledTask {
    param($TaskName,$TaskPath,$ErrorAction)
    if (-not $script:taskPresent) { return }
    $arguments = '-NoProfile -ExecutionPolicy Bypass -WindowStyle Hidden -File "' + $runner + '" -Node "demo-node.exe" -Config "' + $config + '" -LogDir "demo-log"'
    if (-not $script:correctTask) { $arguments = '-Command unrelated-command' }
    [pscustomobject]@{Actions=@([pscustomobject]@{Execute="$env:SystemRoot\System32\WindowsPowerShell\v1.0\powershell.exe";Arguments=$arguments});Triggers=@()}
}
function Get-ScheduledTaskInfo { param($InputObject) [pscustomobject]@{LastTaskResult=0} }
function Test-Path { param($LiteralPath,$PathType) return $script:nodePresent }
function Test-AiGatewayPort { param($Port) return $script:running }
function Assert-AiGatewayListener { param($Port,$ExpectedConfig) if (-not $script:validListener) { throw 'synthetic conflict' } }
function Ensure-AiGateway { param($Port,$TaskName) $script:starts++; $script:running=$true }
function Stop-ScheduledTask { param($InputObject) $script:stops++; $script:running=$false }
function Start-Sleep { param($Milliseconds) }
# 用 starts/stops 计数核对拒绝没有副作用，不能只看返回状态码。
try {
    $state=Invoke-GatewayTaskControl -Config $config
    Assert ($state.code -eq 'stopped' -and -not $state.managed) 'Missing task should remain stopped'
    $state=Invoke-GatewayTaskControl -Operation Start -Config $config
    Assert ($state.code -eq 'task_missing_or_mismatch' -and $script:starts -eq 0) 'Must not start an absent task'
    $script:taskPresent=$true
    $script:correctTask=$false
    $state=Invoke-GatewayTaskControl -Operation Stop -Config $config
    Assert ($state.code -eq 'task_missing_or_mismatch' -and $script:stops -eq 0) 'Must not stop an unrelated task'
    $script:correctTask=$true
    $script:nodePresent=$false
    $state=Invoke-GatewayTaskControl -Operation Start -Config $config
    Assert ($state.code -eq 'node_missing' -and $script:starts -eq 0) 'Missing Node must fail before startup'
    $script:nodePresent=$true
    $state=Invoke-GatewayTaskControl -Operation Start -Config $config
    Assert ($state.code -eq 'running' -and $state.managed -and $script:starts -eq 1 -and -not $state.automatic) 'Managed startup failed'
    $state=Invoke-GatewayTaskControl -Operation Stop -Config $config
    Assert ($state.code -eq 'stopped' -and $script:stops -eq 1) 'Managed stop failed'
    $script:running=$true
    $script:validListener=$false
    $state=Invoke-GatewayTaskControl -Operation Stop -Config $config
    Assert ($state.code -eq 'port_conflict' -and $script:stops -eq 1) 'Conflict must never stop another listener'
    Assert (($state | ConvertTo-Json -Compress) -notmatch 'CONTROL-SECRET-SENTINEL') 'Status must not contain config secrets'
    '{invalid CONTROL-SECRET-SENTINEL' | Set-Content -LiteralPath $config -Encoding UTF8
    $state=Invoke-GatewayTaskControl -Config $config
    Assert ($state.code -eq 'config_invalid') 'Parse failure must use a fixed code'
    Assert (($state | ConvertTo-Json -Compress) -notmatch 'CONTROL-SECRET-SENTINEL') 'Parse failure must not quote raw input'
    Write-Output 'Gateway control tests passed: missing task, task mismatch, managed start/stop, port conflict, redaction.'
} finally { Remove-Item -LiteralPath $config -Force }

# 重新在子作用域加载会话辅助，以不同配置路径模拟同一 Node 名称，要求拒绝错误归属。
& {
    . (Join-Path $PSScriptRoot '..\..\scripts\setup\4b-lite\AiSessionSupport.ps1')
    function Get-NetTCPConnection { param($LocalPort,$State,$ErrorAction) [pscustomobject]@{LocalAddress='127.0.0.1';OwningProcess=1234} }
    function Get-CimInstance { param($ClassName,$Filter,$ErrorAction)
        [pscustomobject]@{Name='node.exe';CommandLine='node.exe "D:\demo\cred-gateway.mjs" --config "D:\demo\config.json"'}
    }
    Assert-AiGatewayListener -Port 4010 -ExpectedConfig 'D:\demo\config.json'
    $rejected=$false
    try { Assert-AiGatewayListener -Port 4010 -ExpectedConfig 'D:\other\config.json' } catch { $rejected=$true }
    Assert $rejected 'Listener must match the selected config, not only the Node script name'
}
