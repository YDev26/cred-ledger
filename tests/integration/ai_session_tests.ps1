# AI 会话启动辅助的离线编排测试，服务、任务、端口与等待均用本脚本函数替身。
# 计数断言证明只请求匹配的受管任务，已运行/缺任务/端口冲突不重复启动。
# 不启动真实服务或编辑器，不接触凭证；末尾仅解析 4b-lite 脚本语法。
# 函数替身作用于本测试 PowerShell 进程，测试退出后消失，不修改系统任务定义。
# No real credentials, tasks, services or ports are used.
$ErrorActionPreference = 'Stop'
. (Join-Path $PSScriptRoot '..\..\scripts\setup\4b-lite\AiSessionSupport.ps1')
function Assert($ok, [string]$message) { if (-not $ok) { throw $message } }
function MustFail([scriptblock]$operation, [string]$expected) {
    $message = ''
    try { & $operation } catch { $message = $_.Exception.Message }
    Assert ($message.Contains($expected)) "Expected failure containing: $expected"
}
# 模拟 Secondary Logon 的停止/运行状态；这里只验证提示与前置条件，不更改服务状态。
$script:serviceStatus = 'Stopped'
function Get-Service { param($Name, $ErrorAction) [pscustomobject]@{Status=$script:serviceStatus} }
MustFail { Assert-AiSecondaryLogon } 'administrator Player'
$script:serviceStatus = 'Running'
Assert-AiSecondaryLogon
$script:probes = 0
$script:readyAfter = 100
$script:taskPresent = $false
$script:starts = 0
$script:listenerValid = $true
function Assert-AiGatewayListener { param($Port) if (-not $script:listenerValid) { throw 'port conflict' } }
function Test-AiGatewayPort { param($Port) $script:probes++; return $script:probes -ge $script:readyAfter }
# 任务查询/启动/等待全部替换，starts 是本用例的观察计数，不是真实启动记录。
function Get-ScheduledTask { param($TaskName, $TaskPath, $ErrorAction) if ($script:taskPresent) { [pscustomobject]@{TaskName=$TaskName} } }
function Start-ScheduledTask { param($InputObject, $ErrorAction) $script:starts++ }
function Start-Sleep { param($Milliseconds) }
MustFail { Ensure-AiGateway -Attempts 1 } 'task missing'
Assert ($script:starts -eq 0) 'Missing task must not spawn a gateway'
$script:taskPresent = $true
MustFail { Ensure-AiGateway -Attempts 1 } 'did not open'
Assert ($script:starts -eq 1) 'Managed task should be requested once'
$script:probes = 0
# 端口延迟就绪允许一次受管启动；已经就绪的下一组应保持 starts 不变。
$script:readyAfter = 2
Ensure-AiGateway -Attempts 2
Assert ($script:starts -eq 2) 'Stopped gateway must start through its task'
$script:probes = 0
$script:readyAfter = 1
Ensure-AiGateway
Assert ($script:starts -eq 2) 'Running gateway must not start another task'
$script:listenerValid = $false
MustFail { Ensure-AiGateway } 'port conflict'
Assert ($script:starts -eq 2) 'Port conflicts must not start another task'

# 语法解析只证明脚本可解析，不能作为账号切换、权限或真实客户端启动通过的证据。
foreach ($file in Get-ChildItem (Join-Path $PSScriptRoot '..\..\scripts\setup\4b-lite') -Filter '*.ps1') {
    $tokens = $null; $errors = $null
    [System.Management.Automation.Language.Parser]::ParseFile($file.FullName, [ref]$tokens, [ref]$errors) | Out-Null
    Assert ($errors.Count -eq 0) "PowerShell parse error: $($file.Name)"
}
Write-Output 'AI launcher tests passed: stopped service, missing task, failed startup, managed startup, already running, script parsing.'
