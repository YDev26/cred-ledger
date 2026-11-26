# 历史 4b-lite 本机辅助，固定路径/账号/任务/端口代表当时环境，不能当作新设备通用默认或当前产品规范。
# 安装按需任务，使用当前管理用户的交互令牌且不保存密码、不自动启动；已有同名任务拒绝覆盖。
# Human-user-only, on-demand task. No stored password, ACL or live config changes.
[CmdletBinding(SupportsShouldProcess=$true)]
param(
    [string]$TaskName = 'CredLedger-Gateway',
    [Parameter(Mandatory=$true)][string]$Config,
    [string]$Node = 'node',
    [Parameter(Mandatory=$true)][string]$LogDir
)
$ErrorActionPreference = 'Stop'
$owner = [System.Security.Principal.WindowsIdentity]::GetCurrent().Name
if ($owner -match '\\CredLedgerAI$') { throw 'Install from the human window, not the isolated AI account.' }
$nodeCommand = Get-Command $Node -CommandType Application -ErrorAction Stop
$Config = [IO.Path]::GetFullPath($Config)
$LogDir = [IO.Path]::GetFullPath($LogDir)
$runner = Join-Path $PSScriptRoot 'Run-GatewayTask.ps1'
foreach ($path in @($runner, $nodeCommand.Source, $Config, $LogDir)) {
    if ($path -match '["\r\n]') { throw 'Paths must not contain quotes or newlines.' }
}
$arguments = '-NoProfile -ExecutionPolicy Bypass -WindowStyle Hidden -File "' + $runner + '" -Node "' + $nodeCommand.Source + '" -Config "' + $Config + '" -LogDir "' + $LogDir + '"'
$action = New-ScheduledTaskAction -Execute "$env:SystemRoot\System32\WindowsPowerShell\v1.0\powershell.exe" -Argument $arguments -WorkingDirectory ([IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..\..\..')))
# Interactive/Limited 要求对应用户会话；不是系统服务，不能由注释推断用户未登录也能常驻。
$principal = New-ScheduledTaskPrincipal -UserId $owner -LogonType Interactive -RunLevel Limited
$settings = New-ScheduledTaskSettingsSet -ExecutionTimeLimit ([TimeSpan]::Zero) -MultipleInstances IgnoreNew -AllowStartIfOnBatteries -DontStopIfGoingOnBatteries
$task = New-ScheduledTask -Action $action -Principal $principal -Settings $settings -Description 'CredLedger on-demand Gateway; interactive human-user token, no stored password.'
if (Get-ScheduledTask -TaskName $TaskName -TaskPath '\' -ErrorAction SilentlyContinue) {
    throw 'Task already exists. Inspect it before replacing it; this installer does not overwrite existing tasks.'
}
# 仅这一注册动作遵循 ShouldProcess/-WhatIf；任务定义无 trigger，因此默认按需，不是开机自启。
if ($PSCmdlet.ShouldProcess($TaskName, 'Register on-demand Gateway task (does not start it)')) {
    Register-ScheduledTask -TaskName $TaskName -TaskPath '\' -InputObject $task | Select-Object TaskName,State
}
