# Broker HTTP 调用包装：验证显式主体/run/设备/凭证与相对路径，构造请求 → 核心签名 → broker-call，最终透传退出码。
# 此脚本实际发送请求，没有 dry-run；正文可从文件或 stdin 二选一，临时请求/签名文件在 finally 删除。
[CmdletBinding()]
param(
    [Parameter(Mandatory = $true)][string]$Folder,
    [Parameter(Mandatory = $true)][string]$Cred,
    [string]$Pipe = 'CredLedgerBroker',
    [string]$BrokerId = 'CredLedgerBroker',
    [Parameter(Mandatory = $true)][string]$SubjectId,
    [Parameter(Mandatory = $true)][string]$RunId,
    [Parameter(Mandatory = $true)][string]$Node,
    [Parameter(Mandatory = $true)][string]$Credential,
    [ValidateSet('GET', 'POST', 'PUT', 'PATCH', 'DELETE')]
    [string]$Method = 'GET',
    [Parameter(Mandatory = $true)][string]$Path,
    [string]$BodyFile = '',
    [switch]$BodyStdin,
    [string]$RequestId = '',
    [int]$ResourceRevision = 1,
    [string]$ContentType = 'application/json',
    [string]$Accept = 'application/json',
    [switch]$Stream,
    [switch]$Frames,
    [int]$TimeoutMs = 5000
)

$ErrorActionPreference = 'Stop'

if (-not (Test-Path -LiteralPath $Cred -PathType Leaf)) {
    Write-Error -ErrorAction Continue "cred.exe not found: $Cred"
    exit 2
}
if (-not (Test-Path -LiteralPath $Folder -PathType Container)) {
    Write-Error -ErrorAction Continue "folder not found: $Folder"
    exit 2
}
if ([string]::IsNullOrWhiteSpace($SubjectId) -or
    [string]::IsNullOrWhiteSpace($RunId) -or
    [string]::IsNullOrWhiteSpace($Node) -or
    [string]::IsNullOrWhiteSpace($Credential)) {
    Write-Error -ErrorAction Continue 'SubjectId/RunId/Node/Credential are required'
    exit 2
}
if ($Path.StartsWith('/') -or $Path.Contains('\') -or
    $Path.Contains('..') -or $Path.Contains('?') -or $Path.Contains('#')) {
    Write-Error -ErrorAction Continue 'Path must be a relative broker path without /, \\, .., ? or #'
    exit 2
}
if (-not [string]::IsNullOrWhiteSpace($BodyFile) -and $BodyStdin) {
    Write-Error -ErrorAction Continue 'BodyFile and BodyStdin are mutually exclusive'
    exit 2
}
if ($TimeoutMs -le 0) {
    Write-Error -ErrorAction Continue 'TimeoutMs must be positive'
    exit 2
}
if ($ResourceRevision -lt 1) {
    Write-Error -ErrorAction Continue 'ResourceRevision must be positive'
    exit 2
}

$methodUpper = $Method.ToUpperInvariant()
$streamMode = [bool]$Stream -or [bool]$Frames
$body = ''
if (-not [string]::IsNullOrWhiteSpace($BodyFile)) {
    if (-not (Test-Path -LiteralPath $BodyFile -PathType Leaf)) {
        Write-Error -ErrorAction Continue "body file not found: $BodyFile"
        exit 2
    }
    $body = [IO.File]::ReadAllText($BodyFile, [Text.Encoding]::UTF8)
} elseif ($BodyStdin) {
    $body = [Console]::In.ReadToEnd()
}

if ([string]::IsNullOrWhiteSpace($RequestId)) {
    $RequestId = 'req-' + [DateTime]::UtcNow.ToString('yyyyMMddHHmmss') + '-' +
                 [Guid]::NewGuid().ToString('N').Substring(0, 8)
}

$headers = @{}
if (-not [string]::IsNullOrWhiteSpace($ContentType)) {
    $headers['Content-Type'] = $ContentType
}
if (-not [string]::IsNullOrWhiteSpace($Accept)) {
    $headers['Accept'] = $Accept
}

$inputObject = [ordered]@{
    method = $methodUpper
    path   = $Path
}
if ($headers.Count -gt 0) {
    $inputObject.headers = $headers
}
if (-not [string]::IsNullOrEmpty($body)) {
    $inputObject.body = $body
}
$inputObject.stream = $streamMode

# operation/action 为固定协议值，resource_revision 由调用者明确提供；包装器不自行授予 grant，签名和 Broker 仍按核心验证。
$requestObject = [ordered]@{
    request_id         = $RequestId
    run_id             = $RunId
    subject_type       = 'ai'
    subject_id         = $SubjectId
    execution_node_id  = $Node
    resource_type      = 'credential'
    resource_id        = $Credential
    action             = 'proxy_exec'
    operation_id       = 'http.request'
    resource_revision  = [string]$ResourceRevision
    input              = $inputObject
}

$tempRoot = [IO.Path]::GetTempPath()
$requestPath = Join-Path $tempRoot ('cred-broker-http-' + [Guid]::NewGuid().ToString('N') + '.json')
$signedPath = Join-Path $tempRoot ('cred-broker-http-' + [Guid]::NewGuid().ToString('N') + '.signed.json')

# 请求正文和已签名请求只写本次随机临时文件；清理不等于安全擦除磁盘，也不能把子进程响应原文当作无秘密日志。
try {
    $requestText = $requestObject | ConvertTo-Json -Depth 20 -Compress
    [IO.File]::WriteAllText($requestPath, $requestText + "`n",
                            (New-Object Text.UTF8Encoding($false)))

    & $Cred broker-sign --folder $Folder --request $requestPath --out $signedPath --broker-id $BrokerId | Out-Null
    if ($LASTEXITCODE -ne 0) {
        Write-Error -ErrorAction Continue "broker-sign failed (exit=$LASTEXITCODE)"
        exit 2
    }

    $callArgs = @('broker-call', '--pipe', $Pipe, '--request', $signedPath,
                  '--timeout-ms', [string]$TimeoutMs)
    if ($streamMode) { $callArgs += '--stream' }
    if ($Frames) { $callArgs += '--frames' }
    & $Cred @callArgs
    exit $LASTEXITCODE
} finally {
    Remove-Item -LiteralPath $requestPath -Force -ErrorAction SilentlyContinue
    Remove-Item -LiteralPath $signedPath -Force -ErrorAction SilentlyContinue
}
