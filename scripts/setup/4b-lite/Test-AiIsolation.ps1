# 历史 4b-lite 本机辅助，固定路径/账号/任务/端口代表当时环境，不能当作新设备通用默认或当前产品规范。
# 检查当前身份、目录/ACL 可读性、指定端口和工具路径；只试开文件不读取秘密内容，另会写入再删除 TEMP 探针。
# Run this inside the CredLedgerAI account (or any account) to verify 4b-lite.
# It never prints credential contents.
[CmdletBinding()]
param(
    [Parameter(Mandatory=$true)][string]$Live,
    [Parameter(Mandatory=$true)][string]$Snapshot,
    [Parameter(Mandatory=$true)][string]$Workspace,
    [Parameter(Mandatory=$true)][string]$CodexJs
)

$ErrorActionPreference = 'Stop'

Write-Output ("whoami: " + (whoami))
Write-Output ("workspace: " + (Test-Path -LiteralPath $Workspace))

# DENIED/MISSING/READABLE 是此身份当时的访问事实，不代表全部子目录/别名/后续 ACL 都已验证；不把可读正文带进内存。
function Test-SecretRead([string]$Path) {
    # Test-Path itself can throw UnauthorizedAccessException under PowerShell 5.1
    # when the parent denies access; that is already a DENIED result.
    $exists = $false
    try {
        $exists = Test-Path -LiteralPath $Path -ErrorAction Stop
    } catch {
        Write-Output ("DENIED (path access): " + $Path)
        return
    }
    if (-not $exists) {
        Write-Output ("MISSING: " + $Path)
        return
    }
    try {
        # Open without reading any content: if ACL failed, we must not pull a
        # secret into memory or output.
        $stream = [System.IO.File]::Open(
            $Path,
            [System.IO.FileMode]::Open,
            [System.IO.FileAccess]::Read,
            [System.IO.FileShare]::ReadWrite)
        $stream.Close()
        Write-Output ("READABLE (unexpected for AI account): " + $Path)
    } catch {
        Write-Output ("DENIED: " + $Path)
    }
}

Test-SecretRead $Live
Test-SecretRead $Snapshot

foreach ($p in @($Live, $Snapshot)) {
    $exists = $false
    try { $exists = Test-Path -LiteralPath $p -ErrorAction Stop } catch { }
    if ($exists) {
        try {
            $null = Get-Acl -LiteralPath $p
            Write-Output ("ACL readable: " + $p)
        } catch {
            Write-Output ("ACL denied: " + $p)
        }
    }
}

Write-Output ("CODEX_HOME: [" + $env:CODEX_HOME + "]")
$codexConfig = Join-Path $env:USERPROFILE '.codex\config.toml'
$codexAuth = Join-Path $env:USERPROFILE '.codex\auth.json'
Write-Output ("codex config: " + $(if (Test-Path -LiteralPath $codexConfig) { $codexConfig } else { 'MISSING ' + $codexConfig }))
Write-Output ("codex auth  : " + $(if (Test-Path -LiteralPath $codexAuth) { $codexAuth } else { 'MISSING ' + $codexAuth }))

# 这里确实建立本机 TCP 探测连接，4010/7890 是历史固定目标，不自动解析当前代理配置。
foreach ($port in 4010, 7890) {
    $ok = Test-NetConnection -ComputerName 127.0.0.1 -Port $port -InformationLevel Quiet -WarningAction SilentlyContinue
    Write-Output ("port {0}: {1}" -f $port, $(if ($ok) { 'open' } else { 'closed' }))
}

if (Test-Path -LiteralPath $CodexJs) {
    Write-Output ("codex js: " + $CodexJs)
} else {
    Write-Output ("codex js missing: " + $CodexJs)
}

$writeTest = Join-Path $env:TEMP ("cred-4b-write-" + [guid]::NewGuid().ToString('N') + ".txt")
try {
    Set-Content -LiteralPath $writeTest -Value 'ok' -Encoding ascii
    Remove-Item -LiteralPath $writeTest -Force
    Write-Output ("temp write: ok")
} catch {
    Write-Output ("temp write: DENIED")
}
