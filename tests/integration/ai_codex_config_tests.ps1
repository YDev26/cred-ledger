# 验证路由 JSONL 经生产读取器生成 Codex 配置的完整离线链路，不启动 Codex 或请求供应商。
# 每次使用独占临时 home/凭证目录和合成占位令牌，子进程只运行仓内配置脚本。
# 覆盖首次生成、幂等、路由变化备份、非法输入零写入，以及合并时保留用户其他段落。
# finally 只删除本测试的临时根；用例中的 TOML here-string 是原始夹具，不能当作真实用户配置。
# Synthetic: route JSONL -> production reader -> Set-AiCodexConfig.
# Temporary folders only; no real account, ACL, network or provider request.
[CmdletBinding()]
param()
$ErrorActionPreference = 'Stop'
$repository = Split-Path (Split-Path $PSScriptRoot -Parent) -Parent
$reader = Join-Path $repository 'src\pipeline\L3_3-Proxy\L4_3_2-GatewayConfig.mjs'
$setter = Join-Path $repository 'scripts\setup\4b-lite\Set-AiCodexConfig.ps1'
$configure = Join-Path $repository 'scripts\setup\configure-codex.ps1'
$node = (Get-Command node -ErrorAction SilentlyContinue).Source
if (-not $node) { throw 'node_missing' }
if (-not (Test-Path -LiteralPath $setter) -or -not (Test-Path -LiteralPath $reader)) { throw 'fixture_missing' }

$root = Join-Path ([IO.Path]::GetTempPath()) ('cred-codex-config-' + [guid]::NewGuid().ToString('N'))
$gateway = Join-Path $root 'proxy.jsonl'
$codexHome = Join-Path $root 'home'
$folder = Join-Path $root 'creds'
[IO.Directory]::CreateDirectory($codexHome) | Out-Null
[IO.Directory]::CreateDirectory($folder) | Out-Null
$checks = 0
function Assert([bool]$condition, [string]$what) {
    if (-not $condition) { throw ('assert failed: ' + $what) }
    $script:checks++
}
# 按真实 create/update 修订追加，而非覆盖最新对象，确保路径跟随检查确实经过生产回放器。
function Write-Route([string]$prefix, [string]$token, [int]$rev) {
    $route = @{ prefix = $prefix; placeholder = $token; enforce_auth = $true }
    $row = @{
        v = 3; id = 'proxy'; rev = $rev; op = $(if ($rev -eq 1) { 'create' } else { 'update' })
        updated_ts = '2026-11-23T00:00:00Z'; listen = '127.0.0.1:49998'; folder = $folder; routes = @($route)
    }
    $text = ($row | ConvertTo-Json -Depth 8 -Compress) + "`n"
    $utf8 = New-Object Text.UTF8Encoding($false)
    if ($rev -eq 1) { [IO.File]::WriteAllText($gateway, $text, $utf8) }
    else { [IO.File]::AppendAllText($gateway, $text, $utf8) }
}
function Get-Route([string]$prefix) {
    $raw = & $node $reader $gateway --route $prefix 2>$null
    if ($LASTEXITCODE -ne 0) { throw 'reader_failed' }
    return ($raw | ConvertFrom-Json)
}
# 子脚本失败以退出码返回供反例断言；临时放宽 ErrorActionPreference 后立即恢复。
function Set-Config([string]$base, [string]$token, [string]$model, [string]$sandbox = '') {
    $previous = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    $arguments = @('-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', $setter,
        '-CodexHome', $codexHome, '-BaseUrl', $base, '-Placeholder', $token, '-Model', $model, '-Node', $node)
    if ($sandbox) { $arguments += @('-WindowsSandbox', $sandbox) }
    $null = & powershell @arguments 2>$null
    $code = $LASTEXITCODE
    $ErrorActionPreference = $previous
    return $code
}

try {
    Write-Route '/cred/synthetic' 'SYNTHETIC-TOKEN' 1
    $view = Get-Route '/cred/synthetic'
    Assert ($view.ok -and $view.listen -eq '127.0.0.1:49998') 'reader listen'
    Assert ($view.route.prefix -eq '/cred/synthetic') 'reader prefix'
    Assert ($view.route.placeholder -eq 'SYNTHETIC-TOKEN') 'reader placeholder'
    $base = 'http://' + $view.listen + $view.route.prefix
    Assert ($base -eq 'http://127.0.0.1:49998/cred/synthetic') 'derived base_url'

    Assert ((Set-Config $base 'SYNTHETIC-TOKEN' 'synthetic-model') -eq 0) 'first apply'
    $config = Get-Content -LiteralPath (Join-Path $codexHome 'config.toml') -Raw
    $auth = Get-Content -LiteralPath (Join-Path $codexHome 'auth.json') -Raw | ConvertFrom-Json
    Assert ($config.Contains('base_url = "http://127.0.0.1:49998/cred/synthetic"')) 'config base_url'
    Assert ($config.Contains('model = "synthetic-model"')) 'config model'
    Assert ($config.Contains('model_provider = "local_proxy"')) 'config provider'
    Assert ($config.Contains('[windows]')) 'windows section present'
    Assert ($config.Contains('sandbox = "unelevated"')) 'unelevated sandbox default'
    Assert (-not $config.Contains('/cred/codex')) 'no legacy prefix'
    Assert ($auth.OPENAI_API_KEY -eq 'SYNTHETIC-TOKEN') 'auth token matches route'
    Assert (@(Get-ChildItem -LiteralPath $codexHome -Filter '*.bak-*').Count -eq 0) 'no backup on create'

# 相同输入再次应用不应制造备份；后续变更只有实际文件内容变化才备份。
    Assert ((Set-Config $base 'SYNTHETIC-TOKEN' 'synthetic-model') -eq 0) 'second apply'
    Assert (@(Get-ChildItem -LiteralPath $codexHome -Filter '*.bak-*').Count -eq 0) 'idempotent write'

    Write-Route '/cred/synthetic-v2' 'SYNTHETIC-TOKEN-V2' 2
    $view2 = Get-Route '/cred/synthetic-v2'
    $base2 = 'http://' + $view2.listen + $view2.route.prefix
    Assert ((Set-Config $base2 'SYNTHETIC-TOKEN-V2' 'synthetic-model') -eq 0) 'apply after route change'
    $config2 = Get-Content -LiteralPath (Join-Path $codexHome 'config.toml') -Raw
    $auth2 = Get-Content -LiteralPath (Join-Path $codexHome 'auth.json') -Raw | ConvertFrom-Json
    Assert ($config2.Contains('base_url = "http://127.0.0.1:49998/cred/synthetic-v2"')) 'config follows route'
    Assert ($auth2.OPENAI_API_KEY -eq 'SYNTHETIC-TOKEN-V2') 'auth follows route'
    Assert (@(Get-ChildItem -LiteralPath $codexHome -Filter '*.bak-*').Count -eq 2) 'backup only on real change'

# 非法 placeholder、缺模型和非法 sandbox 都应在落盘前失败，原配置字节需保持。
    Assert ((Set-Config $base2 'bad token' 'synthetic-model') -eq 2) 'invalid token rejected'
    Assert ((Get-Content -LiteralPath (Join-Path $codexHome 'config.toml') -Raw) -ceq $config2) 'invalid input writes nothing'

    $previous = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    $null = & powershell -NoProfile -ExecutionPolicy Bypass -File $setter -CodexHome $codexHome `
        -BaseUrl $base2 -Placeholder 'SYNTHETIC-TOKEN-V2' 2>$null
    $missing = $LASTEXITCODE
    $ErrorActionPreference = $previous
    Assert ($missing -eq 2) 'missing model rejected'

    Assert ((Set-Config $base2 'SYNTHETIC-TOKEN-V2' 'synthetic-model' 'bogus') -eq 2) 'invalid sandbox rejected'
    Assert ((Get-Content -LiteralPath (Join-Path $codexHome 'config.toml') -Raw) -ceq $config2) 'invalid sandbox writes nothing'

    $plainHome = Join-Path $root 'home-plain'
    $ErrorActionPreference = 'Continue'
    $null = & powershell -NoProfile -ExecutionPolicy Bypass -File $configure -CodexHome $plainHome `
        -BaseUrl $base -Placeholder 'SYNTHETIC-TOKEN' -Model 'synthetic-model' -Node $node -Apply -NoWrapper 2>$null
    $plainCode = $LASTEXITCODE
    $ErrorActionPreference = $previous
    Assert ($plainCode -eq 0) 'configure-codex without sandbox applies'
    $plain = Get-Content -LiteralPath (Join-Path $plainHome 'config.toml') -Raw
    Assert (-not $plain.Contains('[windows]')) 'no windows section when omitted'

# 合并用例把无关 features/windows/project 项保留为人工配置，不能以重建覆盖其他设置。
    $mergeHome = Join-Path $root 'home-merge'
    [IO.Directory]::CreateDirectory($mergeHome) | Out-Null
    $fixture = @'
model = "stale-model"
model_provider = "stale"
model_reasoning_effort = "high"

[model_providers.local_proxy]
name = "stale"
base_url = "http://stale"

[features]
guardian_approval = true

[windows]
sandbox = "elevated"
keep_me = "yes"

[projects.'d:\synthetic']
trust_level = "trusted"
'@
    [IO.File]::WriteAllText((Join-Path $mergeHome 'config.toml'), $fixture, (New-Object Text.UTF8Encoding($false)))
    $ErrorActionPreference = 'Continue'
    $null = & powershell -NoProfile -ExecutionPolicy Bypass -File $configure -CodexHome $mergeHome `
        -BaseUrl $base -Placeholder 'SYNTHETIC-TOKEN' -Model 'synthetic-model' -WindowsSandbox 'unelevated' -Node $node -Apply -NoWrapper 2>$null
    $mergeCode = $LASTEXITCODE
    $ErrorActionPreference = $previous
    Assert ($mergeCode -eq 0) 'merge apply succeeds'
    $merged = Get-Content -LiteralPath (Join-Path $mergeHome 'config.toml') -Raw
    Assert ($merged.Contains('base_url = "http://127.0.0.1:49998/cred/synthetic"')) 'merge updates base_url'
    Assert ($merged.Contains('model = "synthetic-model"')) 'merge updates model'
    Assert ($merged.Contains('sandbox = "unelevated"')) 'merge updates sandbox'
    Assert ($merged.Contains('guardian_approval = true')) 'merge keeps features section'
    Assert ($merged.Contains('keep_me = "yes"')) 'merge keeps windows keys'
    Assert ($merged.Contains('model_reasoning_effort = "high"')) 'merge keeps top-level keys'
    Assert ($merged.Contains("trust_level = `"trusted`"")) 'merge keeps projects section'
    $ErrorActionPreference = 'Continue'
    $null = & powershell -NoProfile -ExecutionPolicy Bypass -File $configure -CodexHome $mergeHome `
        -BaseUrl $base -Placeholder 'SYNTHETIC-TOKEN' -Model 'synthetic-model' -WindowsSandbox 'unelevated' -Node $node -Apply -NoWrapper 2>$null
    $ErrorActionPreference = $previous
    Assert ((Get-Content -LiteralPath (Join-Path $mergeHome 'config.toml') -Raw) -ceq $merged) 'merge is idempotent'

    Write-Output ('ai codex config synthetic checks passed: ' + $checks)
} finally {
    Remove-Item -LiteralPath $root -Recurse -Force -ErrorAction SilentlyContinue
}
