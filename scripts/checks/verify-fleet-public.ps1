# 公开投影验证的 PowerShell 薄入口；结构／工件两种模式委托唯一 Node 契约模块。
# 默认只检查示例与本机build工件；显式Folder可能读源夹秘密作比对，故不把它当作无敏感读取的扫描器。
# ArtifactCheck需外部可信摘要与策略；不会联网验证发布者身份，也不修改来源或工件。

# 两种验证模式共用同一读取与合约；自算摘要不是来源认证。
[CmdletBinding()]
param(
    [string]$Folder = '',
    [string]$PublicFile = '',
    [switch]$ArtifactCheck,
    [string]$ExpectedSha256 = '',
    [string]$PolicyFile = '',
    [string]$NowUtc = ''
)
$ErrorActionPreference = 'Stop'
try {
    $repo = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
    if (-not $Folder) { $Folder = Join-Path $repo 'examples\creds-demo' }
    if (-not $PublicFile) { $PublicFile = Join-Path $repo 'build\fleet-public\fleet.json' }
    $nodeCommand = Get-Command node -CommandType Application -ErrorAction SilentlyContinue | Select-Object -First 1
    if ($null -eq $nodeCommand) { Write-Output 'FAIL code=node_unavailable'; exit 1 }
    $module = Join-Path $repo 'scripts\checks\fleet-public-contract.mjs'
    $arguments = @($module, 'verify', '--folder', $Folder, '--public-file', $PublicFile)
    if ($ArtifactCheck) { $arguments += '--artifact-check' }
    if ($PSBoundParameters.ContainsKey('ExpectedSha256')) { $arguments += @('--expected-sha256', $ExpectedSha256) }
    if ($PSBoundParameters.ContainsKey('PolicyFile')) { $arguments += @('--policy-file', $PolicyFile) }
    if ($PSBoundParameters.ContainsKey('NowUtc')) { $arguments += @('--now-utc', $NowUtc) }
    & $nodeCommand.Source @arguments
    exit $LASTEXITCODE
} catch { Write-Output 'FAIL code=operation_failed'; exit 1 }
