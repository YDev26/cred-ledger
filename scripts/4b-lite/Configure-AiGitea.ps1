# 历史 4b-lite 本机辅助，固定路径/账号/任务/端口代表当时环境，不能当作新设备通用默认或当前产品规范。
# 在专用 AI 身份配置全局 Git helper/用户名/邮箱，再逐仓 ls-remote 验证；-VerifyOnly 跳过配置但仍可能触发 GCM 认证和网络读取。
# Configure Git/GCM for the dedicated Gitea account used by CredLedgerAI.
# Run this inside the AI window (do not run as the human account).
# It never accepts or prints a token; Git Credential Manager prompts securely.

param(
    [Parameter(Mandatory=$true)][string]$GiteaUrl,
    [Parameter(Mandatory=$true)][string[]]$Repositories,
    [string]$GitUserName = "",
    [string]$GitUserEmail = "",
    [switch]$VerifyOnly
)

$ErrorActionPreference = "Stop"

$identity = [Security.Principal.WindowsIdentity]::GetCurrent().Name
if ($identity -notmatch 'CredLedgerAI$') {
    throw "Run this script as CredLedgerAI (current: $identity)."
}

$git = (Get-Command git -ErrorAction Stop).Source
$gcm = Get-Command git-credential-manager -ErrorAction SilentlyContinue
if (-not $gcm) {
    throw "Git Credential Manager is not available on PATH."
}

# 公开入口不预置个人仓库清单；修改身份配置时需显式提供名称和邮箱。
$uri = [Uri]$GiteaUrl
if (-not $uri.IsAbsoluteUri -or $uri.Scheme -notin @('http','https') -or $uri.UserInfo) { throw 'Provide an HTTP(S) Gitea URL without embedded credentials.' }
if (-not $VerifyOnly -and (-not $GitUserName -or -not $GitUserEmail)) { throw 'Provide GitUserName and GitUserEmail before changing Git configuration.' }
$repos = $Repositories


# 修改的是当前 Windows 用户的全局 Git 配置；用户名后缀检查只是前置防误用，不代表已核实真实 Gitea 权限。
if (-not $VerifyOnly) {
    & $git config --global credential.helper manager
    & $git config --global user.name $GitUserName
    & $git config --global user.email $GitUserEmail
    Write-Host "Configured GCM for the AI account. No token was read or written."
}

# helper／URL 配置值可能嵌入秘密；这里不回显现有用户配置。
Write-Host "Checking explicitly selected repositories; existing credential configuration is not printed."

# 仓库和 Gitea 地址由调用方明确提供；只验证读取，不实际推送，后面的 push dry-run 仅打印建议命令。
$failed = @()
foreach ($repo in $repos) {
    $url = "$GiteaUrl/$repo.git"
    Write-Host "== $repo"
    try {
        & $git ls-remote $url | Select-Object -First 3 | Out-Host
        if ($LASTEXITCODE -ne 0) { $failed += $repo }
    } catch {
        $failed += $repo
    }
}

if ($failed.Count -gt 0) {
    Write-Host ""
    Write-Host "Failed: $($failed -join ', ')"
    Write-Host "First run may prompt for the dedicated Gitea username + token."
    Write-Host "Enter it in the GCM window; never paste the token into chat, a repo, or a log."
    exit 1
}

Write-Host ""
Write-Host "Read access OK for all selected repositories."
Write-Host "Push check (dry-run) from a clone: git push --dry-run origin HEAD"
Write-Host "Create-repo permission must be confirmed in Gitea with the dedicated account."
Write-Host "Keep unrelated human credentials and configuration untouched."
