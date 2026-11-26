# 人工设备验收前置盘点：程序路径／服务／桌面入口等检查与正式清单分开报告。
# 默认不启动账号、不改ACL／计划任务；RunLiveAcceptance显式调用另一脚本并读取真实目录。
# WARN／SKIP保留未验证事实；预检通过不能代签真人登录、客户端或真实隔离验收。

# Player-side acceptance preflight. Read-only by default.
# Does not read credential values, start the AI window, change ACLs/tasks, or call a model.
[CmdletBinding()]
param(
    [string]$BuildDir = 'build/vs',
    [string]$LiveFolder = '',
    [string]$AuditFolder = '',
    [string]$SnapshotFolder = '',
    [string]$LiveCasesPath = '',
    [switch]$RunLiveAcceptance
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
$results = New-Object System.Collections.Generic.List[object]

function Add-Check([string]$Name, [string]$Status, [string]$Detail = '') {
    $results.Add([pscustomobject]@{ Check = $Name; Status = $Status; Detail = $Detail })
    Write-Host ("[{0}] {1} {2}" -f $Status, $Name, $Detail)
}

function Resolve-RepoPath([string]$value) {
    if ([IO.Path]::IsPathRooted($value)) { return [IO.Path]::GetFullPath($value) }
    return [IO.Path]::GetFullPath((Join-Path $root $value))
}

$buildPath = Resolve-RepoPath $BuildDir
$desktop = [Environment]::GetFolderPath('Desktop')

# Identity / repository state.
$who = ''
try { $who = (whoami).Trim() } catch { }
if ($who -match '(?i)CredLedgerAI') {
    Add-Check 'account' 'FAIL' 'Run this preflight in the human owner account, not CredLedgerAI.'
} else {
    Add-Check 'account' 'PASS' $who
}

try {
    $branch = (git -C $root branch --show-current).Trim()
    $head = (git -C $root rev-parse --short HEAD).Trim()
    $dirty = @(git -C $root status --porcelain)
    Add-Check 'branch' 'PASS' "$branch @ $head"
    if ($dirty.Count -gt 0) { Add-Check 'worktree' 'WARN' "$($dirty.Count) modified/untracked path(s)" }
    else { Add-Check 'worktree' 'PASS' 'clean' }
} catch {
    Add-Check 'git' 'WARN' 'git or repository state unavailable'
}

# Binaries.
foreach ($name in @('cred.exe', 'CredLedger.exe')) {
    $path = Join-Path $buildPath ("bin\Debug\" + $name)
    if (Test-Path -LiteralPath $path -PathType Leaf) { Add-Check $name 'PASS' $path }
    else { Add-Check $name 'FAIL' $path }
}

# Local service and managed gateway task.
try {
    $svc = Get-Service -Name seclogon -ErrorAction Stop
    if ($svc.Status -eq 'Running' -and $svc.StartType -eq 'Automatic') {
        Add-Check 'seclogon' 'PASS' 'Running/Automatic'
    } else {
        Add-Check 'seclogon' 'FAIL' ("{0}/{1}" -f $svc.Status, $svc.StartType)
    }
} catch { Add-Check 'seclogon' 'FAIL' 'service unavailable' }

try {
    $task = Get-ScheduledTask -TaskName 'CredLedger-Gateway' -TaskPath '\' -ErrorAction Stop
    Add-Check 'gateway task' 'PASS' ([string]$task.State)
} catch { Add-Check 'gateway task' 'WARN' 'CredLedger-Gateway task not found' }

# Loopback listener ownership; do not stop anything.
try {
    $listeners = @(Get-NetTCPConnection -LocalPort 4010 -State Listen -ErrorAction SilentlyContinue)
    if ($listeners.Count -eq 0) {
        Add-Check 'gateway 4010' 'WARN' 'no listener'
    } else {
        $owned = $false
        foreach ($listener in $listeners) {
            if ($listener.LocalAddress -ne '127.0.0.1') { continue }
            $proc = Get-CimInstance Win32_Process -Filter ("ProcessId={0}" -f $listener.OwningProcess) -ErrorAction SilentlyContinue
            if ($null -ne $proc -and $proc.Name -eq 'node.exe' -and
                $proc.CommandLine -match '(?i)(?:^|[\\/])cred-gateway\.mjs(?:"|\s|$)') {
                $owned = $true
                break
            }
        }
        if ($owned) { Add-Check 'gateway 4010' 'PASS' '127.0.0.1 owned by cred-gateway.mjs' }
        else { Add-Check 'gateway 4010' 'FAIL' 'port is not owned by the expected gateway' }
    }
} catch { Add-Check 'gateway 4010' 'WARN' 'listener check unavailable' }

# Live paths and ACL metadata only; never read file contents.
foreach ($path in @($LiveFolder, $AuditFolder, $SnapshotFolder) | Where-Object { -not [string]::IsNullOrWhiteSpace($_) }) {
    try {
        if (Test-Path -LiteralPath $path) {
            $null = Get-Acl -LiteralPath $path
            Add-Check ("path " + (Split-Path -Leaf $path)) 'PASS' "$path (ACL metadata readable)"
        } else {
            Add-Check ("path " + (Split-Path -Leaf $path)) 'WARN' 'not found'
        }
    } catch { Add-Check ("path " + (Split-Path -Leaf $path)) 'WARN' 'existence/ACL unavailable' }
}

# Desktop shortcuts: inspect target and workspace argument only.
if ($desktop) {
    $shell = New-Object -ComObject WScript.Shell
    $shortcutNames = @('CredLedger AI.lnk')
    foreach ($file in @(Get-ChildItem -LiteralPath $desktop -Filter 'AIDM*AI.lnk' -File -ErrorAction SilentlyContinue)) {
        $shortcutNames += $file.Name
    }
    foreach ($name in $shortcutNames) {
        $path = Join-Path $desktop $name
        if (-not (Test-Path -LiteralPath $path)) {
            Add-Check ("shortcut " + $name) 'WARN' 'missing'
            continue
        }
        try {
            $link = $shell.CreateShortcut($path)
            if ($link.TargetPath -match '(?i)powershell\.exe$' -and
                $link.Arguments -match '(?i)Start-AiWorkspace\.ps1' -and
                $link.Arguments -match '(?i)-Workspace') {
                Add-Check ("shortcut " + $name) 'PASS' $link.WorkingDirectory
            } else {
                Add-Check ("shortcut " + $name) 'WARN' 'not using the stable workspace launcher'
            }
        } catch { Add-Check ("shortcut " + $name) 'WARN' 'shortcut unreadable' }
    }
} else {
    Add-Check 'desktop' 'WARN' 'Desktop path unavailable'
}

Write-Host ''
$fails = @($results | Where-Object { $_.Status -eq 'FAIL' }).Count
$warns = @($results | Where-Object { $_.Status -eq 'WARN' }).Count
Write-Host ("Preflight: {0} PASS, {1} WARN, {2} FAIL" -f (@($results | Where-Object { $_.Status -eq 'PASS' }).Count), $warns, $fails)
Write-Host 'This is preflight only. Gates A-G require the human owner acceptance checklist.'
Write-Host 'Live credential/grants/ACL/desktop/client checks cannot be replaced by synthetic tests.'

if ($RunLiveAcceptance) {
    if (-not $LiveFolder -or -not $LiveCasesPath) { throw 'Provide -LiveFolder and -LiveCasesPath for live acceptance.' }
    Write-Host ''
    Write-Host 'Running live acceptance (explicitly requested). This reads the live credential folder.'
    & powershell.exe -NoProfile -ExecutionPolicy Bypass -File (Join-Path $root 'scripts\checks\acceptance.ps1') `
        -SkipBuild -BuildDir $buildPath -CredFolder $LiveFolder -LiveCasesPath $LiveCasesPath
    $liveExit = $LASTEXITCODE
    Write-Host ("Live acceptance exit: {0}" -f $liveExit)
    if ($liveExit -ne 0) { exit $liveExit }
}

if ($fails -gt 0) { exit 1 }
exit 0
