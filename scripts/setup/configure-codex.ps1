# Codex 配置适配：必须明确目标 home/模型/代理连接；默认 dry-run，-Apply 才逐文件备份并写 config、auth 和可选包装器。
# auth 写入的是代理占位 token；此脚本不会读取原 auth，但会覆盖目标 auth，不能对未经核实的真实用户 home 随意执行。
[CmdletBinding()]
param(
    [string]$CodexHome,
    [string]$ProxyConfig,
    [string]$RoutePrefix,
    [string]$BaseUrl,
    [string]$Placeholder,
    [string]$Model,
    [string]$Node = 'node',
    [switch]$Apply,
    [switch]$NoWrapper,
    [string]$WindowsSandbox
)

$ErrorActionPreference = 'Stop'
if ([string]::IsNullOrWhiteSpace($CodexHome) -or $Model -notmatch '^[a-zA-Z0-9._-]{1,100}$') {
    Write-Error -ErrorAction Continue 'Explicit CodexHome and Model are required'
    exit 2
}
if ($WindowsSandbox -and $WindowsSandbox -notmatch '^(elevated|unelevated|mxc)$') {
    Write-Error -ErrorAction Continue 'WindowsSandbox must be elevated, unelevated or mxc'
    exit 2
}
$connectionArgs = @((Join-Path $PSScriptRoot 'proxy-connection.mjs'))
foreach ($entry in @(@('--proxy-config', $ProxyConfig), @('--route-prefix', $RoutePrefix),
                    @('--base-url', $BaseUrl), @('--placeholder', $Placeholder))) {
    if (-not [string]::IsNullOrEmpty($entry[1])) { $connectionArgs += $entry }
}
$connectionJson = & $Node @connectionArgs
if ($LASTEXITCODE -ne 0) { exit 2 }
try { $connection = $connectionJson | ConvertFrom-Json } catch { exit 2 }
$BaseUrl = $connection.base_url
$Placeholder = $connection.placeholder
$CodexHome = [IO.Path]::GetFullPath($CodexHome)
if ([string]::IsNullOrWhiteSpace($BaseUrl) -or [string]::IsNullOrWhiteSpace($Placeholder) -or
    $Model -notmatch '^[a-zA-Z0-9._-]{1,100}$' -or $Placeholder -notmatch '^[a-zA-Z0-9._~-]+$') {
    Write-Error -ErrorAction Continue 'Explicit connection or ProxyConfig/RoutePrefix is required'
    exit 2
}

$configPath = Join-Path $CodexHome 'config.toml'
$authPath = Join-Path $CodexHome 'auth.json'
$wrapperPath = Join-Path $CodexHome 'codex-cred.cmd'
# 仅删除首个 TOML section 之前的托管顶层键，避免误删同名嵌套配置；这是按行适配而非完整 TOML 语法解析器。
function Remove-TopLevelKeys($lines, $keys) {
    $firstSection = $lines.Count
    for ($i = 0; $i -lt $lines.Count; $i++) { if ($lines[$i] -match '^\s*\[') { $firstSection = $i; break } }
    for ($i = $firstSection - 1; $i -ge 0; $i--) {
        foreach ($key in $keys) {
            if ($lines[$i] -match ('^\s*' + [regex]::Escape($key) + '\s*=')) { $lines.RemoveAt($i); break }
        }
    }
}
# 只更新指定 section 内列出的键，其余行原样保留；找不到 section 时追加，不复制第二套 provider 配置。
function Update-SectionKeys($lines, [string]$name, $pairs) {
    $header = '[' + $name + ']'
    $start = -1
    for ($i = 0; $i -lt $lines.Count; $i++) { if ($lines[$i].Trim() -eq $header) { $start = $i; break } }
    if ($start -lt 0) {
        if ($lines.Count -and $lines[$lines.Count - 1] -ne '') { $lines.Add('') }
        $lines.Add($header)
        foreach ($entry in $pairs.GetEnumerator()) { $lines.Add($entry.Value) }
        return
    }
    $end = $lines.Count
    for ($j = $start + 1; $j -lt $lines.Count; $j++) { if ($lines[$j] -match '^\s*\[') { $end = $j; break } }
    for ($i = $end - 1; $i -gt $start; $i--) {
        foreach ($entry in $pairs.GetEnumerator()) {
            if ($lines[$i] -match ('^\s*' + [regex]::Escape($entry.Key) + '\s*=')) { $lines.RemoveAt($i); break }
        }
    }
    $insert = $start + 1
    foreach ($entry in $pairs.GetEnumerator()) { $lines.Insert($insert, $entry.Value); $insert++ }
}
$headerLine = '# managed by CredLedger - remove this file to restore your own provider'
$existing = ''
if (Test-Path -LiteralPath $configPath) { $existing = [IO.File]::ReadAllText($configPath) }
$eol = if ($existing -match "`r`n") { "`r`n" } else { "`n" }
$lines = [Collections.Generic.List[string]]::new()
foreach ($line in ($existing -split "`r?`n")) { $lines.Add($line) }
while ($lines.Count -gt 0 -and $lines[$lines.Count - 1] -eq '') { $lines.RemoveAt($lines.Count - 1) }
for ($i = $lines.Count - 1; $i -ge 0; $i--) { if ($lines[$i] -eq $headerLine) { $lines.RemoveAt($i) } }
Remove-TopLevelKeys $lines @('model', 'model_provider')
while ($lines.Count -gt 0 -and $lines[0].Trim() -eq '') { $lines.RemoveAt(0) }
$managed = [string[]]@(
    $headerLine,
    ('model = ' + (ConvertTo-Json -InputObject $Model -Compress)),
    'model_provider = "local_proxy"',
    ''
)
$lines.InsertRange(0, $managed)
Update-SectionKeys $lines 'model_providers.local_proxy' ([ordered]@{
    name = 'name = "local_proxy"'
    base_url = 'base_url = ' + (ConvertTo-Json -InputObject $BaseUrl -Compress)
    wire_api = 'wire_api = "responses"'
    requires_openai_auth = 'requires_openai_auth = true'
})
if ($WindowsSandbox) {
    Update-SectionKeys $lines 'windows' ([ordered]@{
        sandbox = 'sandbox = ' + (ConvertTo-Json -InputObject $WindowsSandbox -Compress)
    })
}
$config = ($lines -join $eol) + $eol
$auth = @{
    OPENAI_API_KEY = $Placeholder
} | ConvertTo-Json
$wrapper = @"
@echo off
set "CODEX_HOME=%~dp0"
codex %*
"@

$targets = @(
    [pscustomobject]@{ path = $configPath; text = $config },
    [pscustomobject]@{ path = $authPath; text = $auth + "`n" }
)
if (-not $NoWrapper) {
    $targets += [pscustomobject]@{ path = $wrapperPath; text = $wrapper + "`r`n" }
}

if (-not $Apply) {
    [pscustomobject]@{
        mode = 'dry-run'
        codex_home = $CodexHome
        base_url = $BaseUrl
        model = $Model
        placeholder_set = $true
        config_path = $configPath
        auth_path = $authPath
        wrapper_path = $(if ($NoWrapper) { $null } else { $wrapperPath })
    } | ConvertTo-Json
    exit 0
}

New-Item -ItemType Directory -Force -Path $CodexHome | Out-Null
$utf8 = New-Object Text.UTF8Encoding($false)
$changed = @()
# Apply 按目标逐个比较，内容相同不写；变化先保留时间戳备份再写 UTF-8。跨三个文件不是事务，中途失败可留下部分已更新状态。
foreach ($target in $targets) {
    $current = $null
    if (Test-Path -LiteralPath $target.path) {
        $current = [IO.File]::ReadAllText($target.path)
    }
    if ($null -ne $current -and $current -ceq $target.text) { continue }
    if ($null -ne $current) {
        $stamp = Get-Date -Format 'yyyyMMdd-HHmmss'
        Copy-Item -LiteralPath $target.path -Destination ($target.path + '.bak-' + $stamp) -Force
    }
    [IO.File]::WriteAllText($target.path, $target.text, $utf8)
    $changed += $target.path
}
[pscustomobject]@{
    mode = $(if ($changed.Count) { 'applied' } else { 'unchanged' })
    codex_home = $CodexHome
    base_url = $BaseUrl
    model = $Model
    placeholder_set = $true
    config_path = $configPath
    auth_path = $authPath
    wrapper_path = $(if ($NoWrapper) { $null } else { $wrapperPath })
    changed = @($changed)
} | ConvertTo-Json
