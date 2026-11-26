# 历史 4b-lite 本机辅助，固定路径/账号/任务/端口代表当时环境，不能当作新设备通用默认或当前产品规范。
# 原生界面的任务控制适配，结果写入显式 Result 文件；默认 Status，Start/Stop 会委托任务控制产生副作用。
# JSON 只含固定码/布尔/数字，不转印配置或异常；结果文件本身也属于写入副作用。
# Fixed-code status/control adapter for the native UI. Never emit config/exception text.
[CmdletBinding()]
param(
    [ValidateSet('Status','Start','Stop')][string]$Operation = 'Status',
    [Parameter(Mandatory=$true)][string]$Config,
    [Parameter(Mandatory=$true)][string]$Result,
    [string]$TaskName = 'CredLedger-Gateway'
)
$ErrorActionPreference = 'Stop'
. (Join-Path $PSScriptRoot 'AiSessionSupport.ps1')
. (Join-Path $PSScriptRoot 'GatewayTaskSupport.ps1')
$snapshot = Invoke-GatewayTaskControl -Operation $Operation -Config $Config -TaskName $TaskName
# Contains only fixed status codes, booleans and numbers. No route, secret or raw log.
$snapshot | ConvertTo-Json -Compress | Set-Content -LiteralPath $Result -Encoding UTF8
