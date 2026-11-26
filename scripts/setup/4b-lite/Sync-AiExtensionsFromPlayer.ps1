# 历史 4b-lite 本机辅助，固定路径/账号/任务/端口代表当时环境，不能当作新设备通用默认或当前产品规范。
# 复制管理者已安装扩展到共享树，减少下载；显式 Source/Destination/AiAccount 可以覆盖历史默认值。
# Copy already-installed human operator extensions into a shared folder for the AI window.
# Run in the human operator window; this avoids downloading ~2 GB from the Marketplace.
[CmdletBinding()]
param(
    [string]$Source = (Join-Path $env:USERPROFILE '.vscode\extensions'),
    [Parameter(Mandatory=$true)][string]$Destination,
    [string]$AiAccount = 'CredLedgerAI'
)

$ErrorActionPreference = 'Stop'

if ((whoami) -match 'credledgerai') {
    throw 'Run this in the human operator window, not the AI window.'
}
if (-not (Test-Path -LiteralPath $Source)) { throw "Source not found: $Source" }

New-Item -ItemType Directory -Force $Destination | Out-Null

$patterns = @(
    'openai.chatgpt-*',
    'sst-dev.opencode-*',
    'anthropic.claude-code-*',
    'ms-vscode.cpptools-[0-9]*',
    'ms-vscode.cpptools-themes-*',
    'ms-vscode.cpp-devtools-*',
    'ms-vscode.cmake-tools-*',
    'ms-vscode.powershell-*',
    'yzhang.markdown-all-in-one-*'
)

# 按模式选择目录并用 seen 去重；robocopy /E 复制内容，退出码 0–7 不是失败，>=8 立即终止且保留已复制对象。
$copied = @()
$missing = @()
$seen = @{}
foreach ($pattern in $patterns) {
    $dirs = @(Get-ChildItem -LiteralPath $Source -Directory | Where-Object { $_.Name -like $pattern })
    if ($dirs.Count -eq 0) { $missing += $pattern; continue }
    foreach ($dir in $dirs) {
        if ($seen.ContainsKey($dir.FullName)) { continue }
        $seen[$dir.FullName] = $true
        $target = Join-Path $Destination $dir.Name
        Write-Output ("copy: " + $dir.Name)
        & robocopy $dir.FullName $target /E /NFL /NDL /NJH /NJS /NP | Out-Null
        if ($LASTEXITCODE -ge 8) { throw "robocopy failed for $($dir.Name): $LASTEXITCODE" }
        $copied += $dir.Name
    }
}

# 复制后添加 AI 账号继承 RX；该命令会修改目标 ACL，不是仅存在性检查。
icacls $Destination /grant "${AiAccount}:(OI)(CI)RX" | Out-Null

[pscustomobject]@{
    source = $Source
    destination = $Destination
    copied = $copied
    missing = $missing
    ai_account = $AiAccount
    note = 'restart the AI window so --extensions-dir picks this up'
} | ConvertTo-Json -Depth 3
