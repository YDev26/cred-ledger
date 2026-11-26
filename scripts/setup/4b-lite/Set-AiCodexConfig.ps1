# 历史 4b-lite 本机辅助，固定路径/账号/任务/端口代表当时环境，不能当作新设备通用默认或当前产品规范。
# 为当前 AI 会话目标写占位 token 配置；连接必须显式给定，home 空时依次取 CODEX_HOME 与当前用户 .codex。
# Write a placeholder-only Codex config for the current (AI) account.
# Never writes a real key and never touches another user's profile.
# The connection must come from the selected gateway route; nothing is hardcoded.
[CmdletBinding()]
param(
    [string]$CodexHome = '',
    [string]$BaseUrl,
    [string]$Placeholder,
    [string]$Model,
    [string]$Node = 'node',
    [string]$WindowsSandbox = 'unelevated'
)

$ErrorActionPreference = 'Stop'

if (-not $CodexHome) {
    if ($env:CODEX_HOME) { $CodexHome = $env:CODEX_HOME }
    else { $CodexHome = Join-Path $env:USERPROFILE '.codex' }
}
$CodexHome = [IO.Path]::GetFullPath($CodexHome)

if ($Model -notmatch '^[a-zA-Z0-9._-]{1,100}$' -or
    $Placeholder -notmatch '^[a-zA-Z0-9._~-]+$' -or
    $BaseUrl -notmatch '^https?://[^\s"\\]+$' -or
    $WindowsSandbox -notmatch '^(elevated|unelevated|mxc)$') {
    Write-Error -ErrorAction Continue 'Explicit BaseUrl, Placeholder and Model are required'
    exit 2
}

$configure = @(
    (Join-Path $PSScriptRoot 'configure-codex.ps1'),
    (Join-Path (Split-Path $PSScriptRoot -Parent) 'configure-codex.ps1')
) | Where-Object { Test-Path -LiteralPath $_ -PathType Leaf } | Select-Object -First 1
if (-not $configure) {
    Write-Error -ErrorAction Continue 'configure-codex.ps1 is missing'
    exit 2
}

# 直接委托通用配置器并传 -Apply -NoWrapper，因此本入口会写配置及备份，没有自己的预览模式。
& $configure -CodexHome $CodexHome -BaseUrl $BaseUrl -Placeholder $Placeholder `
    -Model $Model -Node $Node -WindowsSandbox $WindowsSandbox -Apply -NoWrapper
exit $LASTEXITCODE
