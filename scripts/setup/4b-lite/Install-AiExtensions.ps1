# 历史 4b-lite 本机辅助，固定路径/账号/任务/端口代表当时环境，不能当作新设备通用默认或当前产品规范。
# 管理侧 Marketplace 安装后备入口，默认会联网安装/强制更新列出的扩展并给 AI 扩展树 RX；-List 仅列出。
# Marketplace fallback: install the development extensions into the shared
# AI extensions folder. Run in the human window; prefer
# Sync-AiExtensionsFromPlayer.ps1 first (local copy, no large downloads).
[CmdletBinding()]
param(
    [string]$Code = 'code',
    [Parameter(Mandatory=$true)][string]$ExtensionsDir,
    [Parameter(Mandatory=$true)][string]$UserData,
    [switch]$List
)

$ErrorActionPreference = 'Stop'

if ((whoami) -match 'credledgerai') {
    throw 'Run this in the human window; the AI window only gets read-only access to the selected extensions directory.'
}

$code = (Get-Command $Code -CommandType Application -ErrorAction Stop).Source
if (-not (Test-Path -LiteralPath $code)) { throw "VS Code CLI not found: $code" }

New-Item -ItemType Directory -Force $extensionsDir | Out-Null
New-Item -ItemType Directory -Force $userData | Out-Null

$extensions = @(
    'openai.chatgpt',
    'sst-dev.opencode',
    'anthropic.claude-code',
    'ms-vscode.cpptools',
    'ms-vscode.cmake-tools',
    'ms-vscode.powershell',
    'yzhang.markdown-all-in-one'
)

# List 分支不安装扩展，但前面的目录创建已执行；不要把它描述成完全无文件副作用。
if ($List) {
    & $code --list-extensions "--user-data-dir=$userData" "--extensions-dir=$extensionsDir"
    exit $LASTEXITCODE
}

Write-Output "extensions  : $extensionsDir"
Write-Output "user data   : $userData"
Write-Output ''

# 逐个安装，失败累积；即使某扩展失败，已安装内容保留，后续仍尝试赋权，最后返回 1 报告部分失败。
$failed = @()
foreach ($id in $extensions) {
    Write-Output "installing: $id"
    & $code --install-extension $id --force "--user-data-dir=$userData" "--extensions-dir=$extensionsDir"
    if ($LASTEXITCODE -ne 0) { $failed += $id }
}

icacls $extensionsDir /grant "CredLedgerAI:(OI)(CI)RX" | Out-Null

Write-Output ''
if ($failed.Count -gt 0) {
    Write-Output ("FAILED: " + ($failed -join ', '))
    exit 1
}
Write-Output 'All requested extensions installed. Restart the AI window.'
