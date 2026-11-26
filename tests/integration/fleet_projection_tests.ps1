# 公开 fleet 投影的 PowerShell 入口集成测试，真实运行生成/校验脚本，但只读仓内虚构样例。
# 将样例复制到临时目录后注入秘密哨兵，验证公开字段白名单、确定字节及失败保全。
# 结构校验与 artifact 完整性/新鲜度是不同模式，不能把前者当成摘要或时间已验证。
# 所有生成物留在临时根，finally 先核对路径边界再清理，不修改原样例或真实凭证。
# 仅合成输入；验证正式 PowerShell 入口、失败保全、固定诊断及可复现字节。
[CmdletBinding()]
param()

$ErrorActionPreference = 'Stop'
$repo = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
$demo = Join-Path $repo 'examples\creds-demo'
$generator = Join-Path $repo 'scripts\setup\project-fleet-public.ps1'
$validator = Join-Path $repo 'scripts\checks\verify-fleet-public.ps1'
$temp = Join-Path $env:TEMP ('cred-fleet-projection-' + [guid]::NewGuid().ToString('N'))
$output = Join-Path $temp 'fleet.json'

function Check([bool]$Condition, [string]$Message) {
    if (-not $Condition) { throw "FAIL: $Message" }
}

# 子进程运行正式包装器并返回其退出码；丢弃普通输出，错误场景另行捕获精确诊断。
function Run-Script([string]$Path, [string[]]$Arguments) {
    $all = @('-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', $Path) + $Arguments
    & powershell.exe @all | Out-Null
    return $LASTEXITCODE
}

try {
    New-Item -ItemType Directory -Force $temp | Out-Null
    Copy-Item -Path (Join-Path $demo '*') -Destination $temp -Recurse -Force

    $generatorExit = Run-Script $generator @('-Folder', $temp, '-Out', $output)
    Check ($generatorExit -eq 0) "generator exit $generatorExit"

    $projection = Get-Content -LiteralPath $output -Raw -Encoding UTF8 | ConvertFrom-Json
    Check ($projection.schema -eq 'credledger/fleet-public/v0') 'schema'
    Check ($null -ne $projection.devices) 'devices'
    Check ($null -ne $projection.ai_identities) 'ai_identities'
    Check ($null -ne $projection.services) 'services'

# 逐集合比较完整字段集合，既要防漏字段，也要防把内部元数据意外公开。
    $allowed = @{
        devices = @('id', 'name', 'os', 'role', 'tailnet_ip', 'capabilities')
        ai_identities = @('id', 'models', 'capabilities', 'allowed_devices')
        services = @('id', 'name', 'kind', 'base_url')
    }
    foreach ($collection in $allowed.Keys) {
        foreach ($item in @($projection.$collection)) {
            $fields = @($item.PSObject.Properties.Name)
            $actual = (($fields | Sort-Object) -join ',')
            $expected = (($allowed[$collection] | Sort-Object) -join ',')
            Check ($actual -eq $expected) "$collection field set: $actual"
        }
    }

    $text = Get-Content -LiteralPath $output -Raw -Encoding UTF8
    foreach ($forbidden in @('auth_key', 'email', 'phone', 'fingerprint', 'login_user', 'hostname', 'api.auth')) {
        Check ($text -notmatch ('"'+[regex]::Escape($forbidden)+'"\s*:')) "forbidden field $forbidden"
    }

    $validatorExit = Run-Script $validator @('-Folder', $temp, '-PublicFile', $output)
    Check ($validatorExit -eq 0) "validator should pass, exit $validatorExit"

    # 在 demo 副本加入哨兵，验证不进入生成物。
    $credentialsPath = Join-Path $temp 'L0_1-Credentials.jsonl'
    $rows = @()
    foreach ($line in Get-Content -LiteralPath $credentialsPath -Encoding UTF8) {
        if ([string]::IsNullOrWhiteSpace($line)) { continue }
        $row = $line | ConvertFrom-Json
        $row | Add-Member -NotePropertyName secret -NotePropertyValue 'PROJECTION-LEAK-SENTINEL-9137' -Force
        $rows += ($row | ConvertTo-Json -Compress)
    }
    [IO.File]::WriteAllLines($credentialsPath, $rows, (New-Object System.Text.UTF8Encoding($false)))

    $generatorExit = Run-Script $generator @('-Folder', $temp, '-Out', $output)
    Check ($generatorExit -eq 0) "generator after sentinel exit $generatorExit"
    $text = Get-Content -LiteralPath $output -Raw -Encoding UTF8
    Check ($text.IndexOf('PROJECTION-LEAK-SENTINEL-9137', [StringComparison]::Ordinal) -lt 0) 'generator leaked sentinel'

    $poisoned = Get-Content -LiteralPath $output -Raw -Encoding UTF8 | ConvertFrom-Json
    $poisoned.source = 'PROJECTION-LEAK-SENTINEL-9137'
    [IO.File]::WriteAllText($output, ($poisoned | ConvertTo-Json -Depth 8),
        (New-Object System.Text.UTF8Encoding($false)))
    $validatorExit = Run-Script $validator @('-Folder', $temp, '-PublicFile', $output)
    Check ($validatorExit -ne 0) 'validator must reject the sentinel'

# 固定 SourceId/UTC 令投影字节可重现；两次运行还需与已保存的合成参考字节相同。
    $fixture = Join-Path $repo 'tests\fixtures\fleet-public'
    $fixed = @('-Folder', $fixture, '-Out', $output, '-SourceId', 'credledger-synthetic-v1', '-GeneratedAtUtc', '2026-11-17T00:00:00Z')
    Check ((Run-Script $generator $fixed) -eq 0) 'fixed generation'
    $first = [IO.File]::ReadAllBytes($output)
    $expected = [IO.File]::ReadAllBytes((Join-Path $fixture 'fleet.synthetic.json'))
    Check ([Convert]::ToBase64String($first) -ceq [Convert]::ToBase64String($expected)) 'fixture exact bytes'
    Check ((Run-Script $generator $fixed) -eq 0) 'second generation'
    Check ([Convert]::ToBase64String($first) -ceq [Convert]::ToBase64String([IO.File]::ReadAllBytes($output))) 'reproducible bytes'
    $digest = (Get-FileHash -LiteralPath $output -Algorithm SHA256).Hash.ToLowerInvariant()
    $policy = Join-Path $fixture 'policy.synthetic.json'
    $artifact = @('-Folder', $fixture, '-PublicFile', $output, '-ArtifactCheck', '-ExpectedSha256', $digest, '-PolicyFile', $policy, '-NowUtc', '2026-11-17T00:30:00Z')
    Check ((Run-Script $validator $artifact) -eq 0) 'artifact check'
# 请求 artifact 模式却缺摘要/策略必须失败，不能自动降级成结构模式。
    $missingArtifact = @('-Folder', $fixture, '-PublicFile', $output, '-ArtifactCheck')
    $result = @(& powershell.exe -NoProfile -ExecutionPolicy Bypass -File $validator @missingArtifact 2>&1)
    Check ($LASTEXITCODE -eq 1) 'missing artifact inputs exit'
    Check (($result -join [Environment]::NewLine).Trim() -eq 'FAIL code=artifact_inputs_required') 'missing artifact fixed diagnostic'
    $structure = @(& powershell.exe -NoProfile -ExecutionPolicy Bypass -File $validator -Folder $fixture -PublicFile $output 2>&1)
    Check ($LASTEXITCODE -eq 0) 'structure exit'
    Check (($structure -join '').Contains('integrity=not_checked freshness=not_checked')) 'structure mode limits'
    foreach ($field in @('schema', 'generated_at', 'source', 'devices', 'ai_identities', 'services')) {
        $bad = Get-Content -LiteralPath $output -Raw -Encoding UTF8 | ConvertFrom-Json
        $bad.PSObject.Properties.Remove($field)
        $badFile = Join-Path $temp 'bad.json'
        [IO.File]::WriteAllText($badFile, ($bad | ConvertTo-Json -Depth 16), (New-Object System.Text.UTF8Encoding($false)))
        $result = @(& powershell.exe -NoProfile -ExecutionPolicy Bypass -File $validator -Folder $fixture -PublicFile $badFile 2>&1)
        Check ($LASTEXITCODE -eq 1) 'missing required field exit'
        Check (($result -join [Environment]::NewLine).Trim() -eq 'FAIL code=field_set') 'missing required field diagnostic'
    }
# 无效来源 ID 的错误不回显哨兵，并且不能覆盖上一次有效输出。
    $badSource = @('-Folder', $fixture, '-Out', $output, '-SourceId', 'PATH-SECRET-SENTINEL/invalid')
    $result = @(& powershell.exe -NoProfile -ExecutionPolicy Bypass -File $generator @badSource 2>&1)
    Check ($LASTEXITCODE -eq 1) 'invalid source exit'
    Check (($result -join [Environment]::NewLine).Trim() -eq 'FAIL code=invalid_source') 'source diagnostic redacted'
    Check ([Convert]::ToBase64String($first) -ceq [Convert]::ToBase64String([IO.File]::ReadAllBytes($output))) 'failure preserved output'
    Write-Output 'fleet_projection_tests: all passed (demo, sentinel, reproducibility, artifact/structure, required fields, failure preservation)'

} finally {
    # 删除前确认绝对目标仍是本测试建立的临时目录。
    $resolvedTemp = [IO.Path]::GetFullPath($temp)
    $tempRoot = [IO.Path]::GetFullPath($env:TEMP).TrimEnd('\') + '\'
    if (-not $resolvedTemp.StartsWith($tempRoot, [StringComparison]::OrdinalIgnoreCase)) { throw 'Temporary path boundary' }
    if (Test-Path -LiteralPath $resolvedTemp) { Remove-Item -LiteralPath $resolvedTemp -Recurse -Force }
}
