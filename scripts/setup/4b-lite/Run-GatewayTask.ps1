# 历史 4b-lite 本机辅助，固定路径/账号/任务/端口代表当时环境，不能当作新设备通用默认或当前产品规范。
# 任务前台监督 Node，-Wait 让任务寿命跟随进程；写固定阶段日志并将 stdout/stderr 各重定向到文件。
# Foreground Node keeps the task alive; shortcut lifetime is independent.
# 原始 stderr 重定向到独立日志而非控制台；JSON 错误可能引用配置内容，日志仍须受保护。
[CmdletBinding()]
param(
    [Parameter(Mandatory=$true)][string]$Node,
    [Parameter(Mandatory=$true)][string]$Config,
    [Parameter(Mandatory=$true)][string]$LogDir
)
$ErrorActionPreference = 'Stop'
$code = 'preflight_failed'
try {
    New-Item -ItemType Directory -Force -Path $LogDir | Out-Null
    $log = Join-Path $LogDir 'gateway-task.log'
    $code = 'node_missing'
    if (-not (Test-Path -LiteralPath $Node -PathType Leaf)) { throw $code }
    $code = 'config_missing'
    if (-not (Test-Path -LiteralPath $Config -PathType Leaf)) { throw $code }
    $script = Join-Path $PSScriptRoot '..\..\..\src\pipeline\L3_3-Proxy\L4_3_2-Gateway.mjs'
    $code = 'script_missing'
    if (-not (Test-Path -LiteralPath $script -PathType Leaf)) { throw $code }
    Add-Content -LiteralPath $log -Encoding UTF8 -Value "[$((Get-Date).ToString('s'))] starting"
    $code = 'node_failed'
    $outLog = Join-Path $LogDir 'gateway.out.log'
    $errLog = Join-Path $LogDir 'gateway.err.log'
    # Start-Process keeps native stderr out of PowerShell's error stream.
    # A transient upstream error must not terminate the gateway supervisor.
    # 这里将原始子进程 stderr 重定向到 gateway.err.log 而非丢弃；不在 PowerShell 错误流回显，但日志仍需按潜在敏感文件管理。
    $process = Start-Process -FilePath $Node `
        -ArgumentList @($script, '--config', $Config) `
        -NoNewWindow -Wait -PassThru `
        -RedirectStandardOutput $outLog `
        -RedirectStandardError $errLog
    $result = $process.ExitCode
    Add-Content -LiteralPath $log -Encoding UTF8 -Value "[$((Get-Date).ToString('s'))] exited code=$result"
    exit $result
# 异常只写已选定的固定阶段码并返回 2，已创建目录和日志保留，不自动重启或清空配置。
} catch {
    try { Add-Content -LiteralPath (Join-Path $LogDir 'gateway-task.log') -Encoding UTF8 -Value "[$((Get-Date).ToString('s'))] $code; check configuration, Node and listening port" } catch { }
    exit 2
}
