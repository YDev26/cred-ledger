# 生成公开 fleet 投影的 PowerShell 入口，默认读取虚构示例并写 build/fleet-public。
# 这不是 dry-run；仅路径预检和 Node 合约调用，固定诊断不引用源值；产物字段过滤由共用合约实现。
# 公开投影由共用 Node 合约生成；固定诊断不包含源值或路径。
[CmdletBinding()]
param(
    [string]$Folder = '',
    [string]$Out = '',
    [string]$SourceId = 'credledger',
    [string]$GeneratedAtUtc = ''
)
$ErrorActionPreference = 'Stop'
try {
    $repo = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
    if (-not $Folder) { $Folder = Join-Path $repo 'examples\creds-demo' }
    if (-not $Out) { $Out = Join-Path $repo 'build\fleet-public\fleet.json' }
    $nodeCommand = Get-Command node -CommandType Application -ErrorAction SilentlyContinue | Select-Object -First 1
    if ($null -eq $nodeCommand) { Write-Output 'FAIL code=node_unavailable'; exit 1 }
    # LiteralPath 检查输出及现存祖先的全部 reparse 属性，不改 ACL。
    $outputPath = [IO.Path]::GetFullPath($Out)
    # 沿输出及全部现存祖先检查重解析点，避免目标经链接跳出预期树；只读检查，不改变 ACL。
    $probePath = $outputPath
    while ($probePath) {
        if (Test-Path -LiteralPath $probePath) {
            $item = Get-Item -LiteralPath $probePath -Force
            if (($item.Attributes -band [IO.FileAttributes]::ReparsePoint) -ne 0) { Write-Output 'FAIL code=path_rejected'; exit 1 }
        }
        $parentPath = Split-Path -Parent $probePath
        if ($parentPath -eq $probePath) { break }
        $probePath = $parentPath
    }
    $module = Join-Path $repo 'scripts\checks\fleet-public-contract.mjs'
    $arguments = @($module, 'generate', '--folder', $Folder, '--out', $Out, '--source-id', $SourceId)
    if ($PSBoundParameters.ContainsKey('GeneratedAtUtc')) { $arguments += @('--generated-at-utc', $GeneratedAtUtc) }
    # 外部生成器负责投影规则/写入；保留它的真实退出码，不把有输出误判为成功。
    & $nodeCommand.Source @arguments
    exit $LASTEXITCODE
} catch { Write-Output 'FAIL code=operation_failed'; exit 1 }
