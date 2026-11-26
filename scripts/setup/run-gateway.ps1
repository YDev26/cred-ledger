# 按配置运行控制的 CLI 薄包装；默认 status，只把显式 start/stop/startup 委托给产品 GatewayProcess。
# RuntimeRoot 默认当前用户 LocalAppData；stdout 透传结构化结果，start/startup 未达到目标状态时返回 2。
# CLI 与 GUI 使用同一份按配置管理的运行实现。
[CmdletBinding()]
param(
    [ValidateSet('start','stop','status','startup')][string]$Action = 'status',
    [Parameter(Mandatory = $true)][string]$Config,
    [string]$Node,
    [string]$CredPath,
    [string]$HostPath,
    [string]$RuntimeRoot = (Join-Path $env:LOCALAPPDATA 'CredLedger\proxy')
)
$arguments = @{ Operation = $Action; Config = $Config; RuntimeRoot = $RuntimeRoot; HostPath = $HostPath }
if ($Node) { $arguments.Node = $Node }
if ($CredPath) { $arguments.CredPath = $CredPath }
$output = & (Join-Path $PSScriptRoot '..\..\src\pipeline\L3_3-Proxy\L4_3_3-GatewayProcess.ps1') @arguments
$output
if ($Action -eq 'start' -and ($output | ConvertFrom-Json).code -ne 'running') { exit 2 }
if ($Action -eq 'startup' -and ($output | ConvertFrom-Json).code -ne 'startup_configured') { exit 2 }
