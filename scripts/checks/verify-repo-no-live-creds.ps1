# 仓内凭证布局的只读启发检查，不是内容级秘密扫描器；只识别既定危险目录／文件名。
# build等本机输出和明确示例按规则跳过，未命中不保证不存在改名后的秘密；不会删除文件。

# Read-only guard: the repository must not contain a live credential folder.
# The only allowed credential-shaped fixture is examples/creds-demo.
[CmdletBinding()]
param(
    [string]$Repo = ''
)

$ErrorActionPreference = 'Stop'
if (-not $Repo) {
    $Repo = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
}
$Repo = [IO.Path]::GetFullPath($Repo)
$failures = @()

if (Test-Path -LiteralPath (Join-Path $Repo 'creds')) {
    $failures += "repo root creds/ exists: $(Join-Path $Repo 'creds')"
}

$rootRf = Join-Path $Repo 'RF.jsonl'
if (Test-Path -LiteralPath $rootRf) { $failures += "RF.jsonl exists: $rootRf" }

$allowed = [IO.Path]::GetFullPath((Join-Path $Repo 'examples\creds-demo'))
$skip = @('.git', 'build', 'out', 'bin', 'bin-int', 'vendor', '.vs')
Get-ChildItem -LiteralPath $Repo -Recurse -File -Filter 'credentials.jsonl' -ErrorAction SilentlyContinue |
    Where-Object {
        $full = [IO.Path]::GetFullPath($_.FullName)
        $relative = $full.Substring($Repo.Length).TrimStart('\')
        $top = ($relative -split '\\')[0]
        $skip -notcontains $top -and
        -not $full.StartsWith($allowed + '\', [StringComparison]::OrdinalIgnoreCase)
    } |
    ForEach-Object { $failures += "unexpected credentials.jsonl: $($_.FullName)" }

if ($failures.Count -gt 0) {
    $failures | ForEach-Object { Write-Output "FAIL $_" }
    exit 1
}
Write-Output 'PASS: no live credential folder in repository (examples/creds-demo allowed).'
