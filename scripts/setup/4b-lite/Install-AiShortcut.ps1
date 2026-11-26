# 历史 4b-lite 本机辅助，固定路径/账号/任务/端口代表当时环境，不能当作新设备通用默认或当前产品规范。
# 在当前用户桌面写自动启动快捷方式，实际密码由 Start-AiSession -Auto 在运行时取得，快捷方式不含密码。
# Create a human-desktop shortcut that starts the AI window without prompting.
# The password is read at runtime from identities.jsonl by Start-AiSession.ps1 -Auto;
# the shortcut itself contains no secret.
[CmdletBinding()]
param(
    [string]$ShortcutName = 'CredLedger AI.lnk',
    [string]$Repo = (Split-Path -Parent (Split-Path -Parent (Split-Path -Parent $PSScriptRoot))),
    [Parameter(Mandatory=$true)][string]$Folder,
    [string]$Icon = '',
    [string]$Workspace = ''
)

$ErrorActionPreference = 'Stop'

$script = Join-Path $Repo 'scripts\setup\4b-lite\Start-AiSession.ps1'
if (-not (Test-Path -LiteralPath $script)) { throw "Missing script: $script" }

$workspacePath = if ([string]::IsNullOrWhiteSpace($Workspace)) { $Repo } else {
    if ($Workspace -match '["\r\n]') { throw 'Invalid workspace path' }
    [IO.Path]::GetFullPath($Workspace)
}
if (-not (Test-Path -LiteralPath $workspacePath -PathType Container)) {
    throw "Missing workspace folder: $workspacePath"
}

$desktop = [Environment]::GetFolderPath('Desktop')
$linkPath = Join-Path $desktop $ShortcutName
if (-not $desktop) { throw 'Desktop folder not found' }

$powershell = Join-Path $env:SystemRoot 'System32\WindowsPowerShell\v1.0\powershell.exe'
$arguments = '-NoProfile -ExecutionPolicy Bypass -WindowStyle Hidden -File "' + $script + '" -Auto -Folder "' + $Folder + '" -Workspace "' + $workspacePath + '"'

# CreateShortcut/Save 会写或更新同名 .lnk，没有 dry-run；仓库从当前脚本定位，图标仅在调用方提供时设置。
$shell = New-Object -ComObject WScript.Shell
$link = $shell.CreateShortcut($linkPath)
$link.TargetPath = $powershell
$link.Arguments = $arguments
$link.WorkingDirectory = $workspacePath
if ($Icon) { $link.IconLocation = $Icon }
$link.Description = 'Start the CredLedgerAI VS Code window'
$link.Save()

[pscustomobject]@{
    shortcut = $linkPath
    target = $powershell
    arguments = $arguments
    working_directory = $workspacePath
    note = 'password is read at runtime from idn-CredLedgerAI-01; not stored in the shortcut'
} | ConvertTo-Json
