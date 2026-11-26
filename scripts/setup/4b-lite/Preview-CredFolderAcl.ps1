# 历史 4b-lite 本机辅助，固定路径/账号/任务/端口代表当时环境，不能当作新设备通用默认或当前产品规范。
# 只读显示当前 ACL 并打印建议命令，不执行打印出来的收权/备份/恢复动作。
# 输出包含路径、SID 和 SDDL；不读秘密正文，打印命令不表示用户已同意应用。
# Read-only preview for 4b-lite. Prints current ACLs and the exact icacls
# commands to run manually. This script never changes permissions.
[CmdletBinding()]
param(
    [Parameter(Mandatory=$true)][string]$Folder,
    [Parameter(Mandatory=$true)][string]$AuditFolder,
    [Parameter(Mandatory=$true)][string]$SnapshotRoot,
    [string]$AiAccount = 'CredLedgerAI'
)

$ErrorActionPreference = 'Stop'

function Show-Target([string]$Path) {
    if (-not (Test-Path -LiteralPath $Path)) {
        Write-Output "MISSING: $Path"
        return
    }
    Write-Output "=== $Path ==="
    $acl = Get-Acl -LiteralPath $Path
    Write-Output ("Owner: " + $acl.Owner)
    Write-Output ("SDDL : " + $acl.Sddl)
    icacls $Path
}

$targets = @($Folder, $AuditFolder, $SnapshotRoot)
foreach ($target in $targets) { Show-Target $target }

$ai = Get-LocalUser -Name $AiAccount -ErrorAction SilentlyContinue
if ($null -eq $ai) {
    Write-Output "AI account '$AiAccount' does not exist yet."
} else {
    Write-Output ("AI account: " + $ai.Name + " enabled=" + $ai.Enabled + " sid=" + $ai.SID.Value)
}

$owner = "$env:USERDOMAIN\$env:USERNAME"
$admin = '*S-1-5-32-544'
$system = '*S-1-5-18'
$authUsers = '*S-1-5-11'
$users = '*S-1-5-32-545'

# plan 仅保存字符串；Write-Output 展示后由人另行评估和执行，本脚本不据这些字符串改权限。
$plan = @()
foreach ($target in $targets) {
    if (-not (Test-Path -LiteralPath $target)) { continue }
    $plan += "icacls `"$target`" /inheritance:r"
    $plan += "icacls `"$target`" /grant:r `"${owner}:(OI)(CI)F`" `"${admin}:(OI)(CI)F`" `"${system}:(OI)(CI)F`""
    $plan += "icacls `"$target`" /remove:g `"$authUsers`" `"$users`""
}

Write-Output ''
Write-Output 'Planned commands (run manually after backup; not executed by this script):'
$plan | ForEach-Object { Write-Output ("  " + $_) }

Write-Output ''
Write-Output 'Backup first:'
foreach ($target in $targets) {
    if (-not (Test-Path -LiteralPath $target)) { continue }
    $name = ($target -replace '[\\:]', '_')
    Write-Output ('  icacls "{0}" /save "<backup>\{1}.acl" /t /c /q' -f $target, $name)
}
Write-Output 'Rollback:'
foreach ($target in $targets) {
    if (-not (Test-Path -LiteralPath $target)) { continue }
    $name = ($target -replace '[\\:]', '_')
    Write-Output ('  icacls "{0}" /restore "<backup>\{1}.acl"' -f (Split-Path -Parent $target), $name)
}
