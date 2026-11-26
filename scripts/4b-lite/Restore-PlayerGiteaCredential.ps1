# 历史 4b-lite 本机辅助，固定路径/账号/任务/端口代表当时环境，不能当作新设备通用默认或当前产品规范。
# 一次性恢复旧管理者 Gitea 的 Windows 凭据条目：从旧 credential helper 捕获 token，验证 username，再 CredWrite 持久化。
# 本入口没有 dry-run，实际改 Credential Manager 并做远端读检查；不是常规产品部署步骤，不应在本轮执行。
# Restore an explicitly selected Gitea credential target for the human operator.
# Legacy recovery helper; review the target before any Credential Manager write.
# This script reads the existing live helper token and writes it back to GCM
# without printing or writing the token to disk.

param(
    [Parameter(Mandatory=$true)][string]$CredExe,
    [Parameter(Mandatory=$true)][string]$Folder,
    [Parameter(Mandatory=$true)][string]$GiteaUrl,
    [Parameter(Mandatory=$true)][string]$ExpectedUserName,
    [Parameter(Mandatory=$true)][string]$CredentialFile,
    [Parameter(Mandatory=$true)][string]$CredentialKey,
    [Parameter(Mandatory=$true)][string]$Repository
)

$ErrorActionPreference = "Stop"

$identity = [Security.Principal.WindowsIdentity]::GetCurrent().Name
if ($identity -match 'CredLedgerAI$') {
    throw "Run this as the human account, not CredLedgerAI."
}

# 必须指定本次目标和凭证记录；不从开发者机器路径或身份推断。
$uri = [Uri]$GiteaUrl
if (-not $uri.IsAbsoluteUri -or $uri.Scheme -notin @('http','https') -or $uri.UserInfo) { throw 'Provide an HTTP(S) Gitea URL without embedded credentials.' }
$baseUrl = $uri.GetLeftPart([UriPartial]::Authority)

if (-not (Test-Path -LiteralPath $CredExe)) {
    throw "cred.exe not found: $CredExe"
}

# 凭证文件、键名和目标均由参数指定；这是历史恢复入口，不是自动修复命令。
# Read the existing selected token only into memory. The helper expects a
# git-credential request (protocol/host) on stdin.
$credentialRequest = "protocol=$($uri.Scheme)`nhost=$($uri.Authority)`n`n"
$raw = $credentialRequest | & $CredExe folder-git-credential --folder $Folder `
    --file $CredentialFile --key $CredentialKey 2>$null
if ($LASTEXITCODE -ne 0 -or -not $raw) {
    throw "folder-git-credential failed."
}

$username = $null
$password = $null
foreach ($line in $raw) {
    if ($line -match '^username=(.*)$') { $username = $Matches[1] }
    elseif ($line -match '^password=(.*)$') { $password = $Matches[1] }
}
if ($username -ne $ExpectedUserName -or [string]::IsNullOrEmpty($password)) {
    throw "Unexpected helper identity; refusing to write GCM."
}

Add-Type @"
using System;
using System.Runtime.InteropServices;
public static class CredApi {
    [StructLayout(LayoutKind.Sequential, CharSet = CharSet.Unicode)]
    public struct CREDENTIAL {
        public uint Flags;
        public uint Type;
        public string TargetName;
        public string Comment;
        public System.Runtime.InteropServices.ComTypes.FILETIME LastWritten;
        public uint CredentialBlobSize;
        public IntPtr CredentialBlob;
        public uint Persist;
        public uint AttributeCount;
        public IntPtr Attributes;
        public string TargetAlias;
        public string UserName;
    }
    [DllImport("advapi32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
    public static extern bool CredWrite(ref CREDENTIAL credential, uint flags);
}
"@

$target = "git:$baseUrl"
# token 转为 UTF-16 字节和非托管内存传给 CredWrite；finally 清空托管字节但 FreeHGlobal 不擦除非托管块，不能宣称彻底清零。
$blob = [System.Text.Encoding]::Unicode.GetBytes($password)
$blobPtr = [System.Runtime.InteropServices.Marshal]::AllocHGlobal($blob.Length)
try {
    [System.Runtime.InteropServices.Marshal]::Copy($blob, 0, $blobPtr, $blob.Length)
    $cred = New-Object CredApi+CREDENTIAL
    $cred.Type = 1                 # CRED_TYPE_GENERIC
    $cred.TargetName = $target
    $cred.UserName = $ExpectedUserName
    $cred.CredentialBlobSize = [uint32]$blob.Length
    $cred.CredentialBlob = $blobPtr
    $cred.Persist = 2              # CRED_PERSIST_LOCAL_MACHINE
    if (-not [CredApi]::CredWrite([ref]$cred, 0)) {
        throw "CredWrite failed: $([System.Runtime.InteropServices.Marshal]::GetLastWin32Error())"
    }
} finally {
    if ($blobPtr -ne [IntPtr]::Zero) {
        [System.Runtime.InteropServices.Marshal]::FreeHGlobal($blobPtr)
    }
    [Array]::Clear($blob, 0, $blob.Length)
}

$password = $null
$credentialInput = $null
$raw = $null

# 只列目标/用户名并做 ls-remote；token 已按请求写入 Credential Manager，后续验证失败也不会回滚该持久化修改。
Write-Host "GCM target check:"
cmdkey "/list:$target" | Select-String "Target:|User:" | ForEach-Object { $_.Line }

Write-Host "Human read check:"
git ls-remote --heads "$baseUrl/$Repository.git" | Select-Object -First 2
if ($LASTEXITCODE -ne 0) { throw "Human git ls-remote failed." }

Write-Host "Restored the selected Gitea GCM target. No token was printed or written."
