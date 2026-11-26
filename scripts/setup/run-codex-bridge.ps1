# 历史 Codex bridge 运行辅助：明确 BridgeDir/Port 后从指定旧格式凭证行取 secret，临时注入子进程环境并隐藏启动 Node。
# 这不是当前按代理 JSONL 管理的统一入口；启动会写 PID/日志，-Stop 只核对记录的进程路径和启动时间后停止该实例。
[CmdletBinding()]
param(
    [string]$CredentialFile,
    [string]$CredentialId,
    [string]$ServiceId,
    [string]$ProxyKey,
    [int]$Port,
    [string]$BridgeDir,
    [string]$Models,
    [string]$LogDir,
    [string]$Node = 'node',
    [switch]$Stop
)

$ErrorActionPreference = 'Stop'
if ([string]::IsNullOrWhiteSpace($BridgeDir) -or $Port -lt 1 -or $Port -gt 65535) {
    Write-Error -ErrorAction Continue 'Explicit BridgeDir and Port are required'
    exit 2
}
$BridgeDir = [IO.Path]::GetFullPath($BridgeDir)
$hash = [Security.Cryptography.SHA256]::Create()
try { $scope = ([BitConverter]::ToString($hash.ComputeHash([Text.Encoding]::UTF8.GetBytes("$BridgeDir|$Port")))).Replace('-', '').ToLowerInvariant() }
finally { $hash.Dispose() }
$pidFile = Join-Path $env:TEMP ("cred-codex-bridge-$scope.json")

# PID 可能被系统复用，因此先同时验证 executable 和 started_ticks；不匹配就报错，不盲停同 PID 的其他程序。
if ($Stop) {
    if (Test-Path -LiteralPath $pidFile) {
        $record = Get-Content -LiteralPath $pidFile -Raw | ConvertFrom-Json
        $oldPid = [int]$record.pid
        $owned = Get-Process -Id $oldPid -ErrorAction SilentlyContinue
        if ($owned) {
            if ($owned.StartTime.ToUniversalTime().Ticks.ToString() -ne [string]$record.started_ticks -or
                $owned.Path -ne $record.executable) { throw 'bridge process identity mismatch' }
            Stop-Process -Id $oldPid -Force
        }
        Remove-Item -LiteralPath $pidFile -Force -ErrorAction SilentlyContinue
        "stopped pid=$oldPid"
    } else {
        'no pid file'
    }
    exit 0
}

foreach ($value in @($CredentialFile, $CredentialId, $ServiceId, $ProxyKey, $Models, $LogDir)) {
    if ([string]::IsNullOrWhiteSpace($value)) {
        Write-Error -ErrorAction Continue 'Explicit CredentialFile/CredentialId/ServiceId/ProxyKey/Models/LogDir are required'
        exit 2
    }
}
$CredentialFile = [IO.Path]::GetFullPath($CredentialFile)
$LogDir = [IO.Path]::GetFullPath($LogDir)
if (-not (Test-Path -LiteralPath (Join-Path $BridgeDir 'proxy.mjs') -PathType Leaf)) {
    Write-Error -ErrorAction Continue "codex-bridge proxy.mjs not found: $BridgeDir"
    exit 2
}
if (-not (Test-Path -LiteralPath $CredentialFile -PathType Leaf)) {
    Write-Error -ErrorAction Continue "credential file not found: $CredentialFile"
    exit 2
}
$listener = Get-NetTCPConnection -State Listen -LocalPort $Port -ErrorAction SilentlyContinue
if ($listener) {
    Write-Error -ErrorAction Continue "port $Port is already listening"
    exit 2
}

$rows = @([IO.File]::ReadAllLines($CredentialFile,
                                 [Text.Encoding]::UTF8) |
    ForEach-Object { try { $_ | ConvertFrom-Json } catch {} })
$current = $null
foreach ($row in $rows) {
    if ($row.id -ne $CredentialId) { continue }
    if (-not $current -or [int]$row.rev -ge [int]$current.rev) { $current = $row }
}
if (-not $current -or $current.state -eq 'archived' -or $current.deleted -or
    [string]::IsNullOrEmpty([string]$current.secret)) {
    Write-Error -ErrorAction Continue "active credential with secret not found: $CredentialId"
    exit 2
}
if ($current.service_id -ne $ServiceId) {
    Write-Error -ErrorAction Continue "credential is not linked to requested ServiceId: $CredentialId"
    exit 2
}

New-Item -ItemType Directory -Force -Path $LogDir | Out-Null
$outLog = Join-Path $LogDir 'codex-bridge.out.log'
$errLog = Join-Path $LogDir 'codex-bridge.err.log'

# 真实 secret 只在进程内存/子进程环境传递，不作为参数打印；finally 恢复父进程原有环境，不表示子进程不再持有它。
$bridgeEnvironment = @{ DEEPSEEK_API_KEY = [string]$current.secret; PROXY_AUTH_KEY = $ProxyKey;
    PROXY_PORT = [string]$Port; DEEPSEEK_MODELS = $Models; ACCESS_LOG = '0'; LOG_LEVEL = 'warn' }
$previousEnvironment = @{}
foreach ($name in $bridgeEnvironment.Keys) {
    $previousEnvironment[$name] = [Environment]::GetEnvironmentVariable($name, 'Process')
    [Environment]::SetEnvironmentVariable($name, $bridgeEnvironment[$name], 'Process')
}
try {
    $process = Start-Process -FilePath $Node -ArgumentList @('proxy.mjs') `
        -WorkingDirectory $BridgeDir -PassThru -WindowStyle Hidden `
        -RedirectStandardOutput $outLog -RedirectStandardError $errLog
} finally {
    foreach ($name in $bridgeEnvironment.Keys) {
        [Environment]::SetEnvironmentVariable($name, $previousEnvironment[$name], 'Process')
    }
}

# 仅记录身份/路径等运行元数据；Start-Process 成功不等于服务已监听或 provider 请求成功。
@{ pid = $process.Id; started_ticks = $process.StartTime.ToUniversalTime().Ticks.ToString(); executable = $process.Path } |
    ConvertTo-Json -Compress | Set-Content -LiteralPath $pidFile -Encoding ASCII
[pscustomobject]@{
    pid = $process.Id
    url = "http://127.0.0.1:$Port/v1"
    out_log = $outLog
    err_log = $errLog
    credential = $CredentialId
    placeholder_set = $true
} | ConvertTo-Json
