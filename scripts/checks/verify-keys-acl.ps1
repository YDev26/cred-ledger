# 只读读取指定目录DACL，检查是否关闭继承且ACE仅限当前用户／管理员／SYSTEM。
# 不修复ACL、不创建密钥、不读取私钥；检查路径必须显式指定，不使用个人机器上的默认目录。
# 输出描述当前ACL检查，不能替代目标AI账号的真实访问／拒绝测试。

[CmdletBinding()]
param(
    [string]$KeysPath = '',
    [switch]$Json
)

$ErrorActionPreference = 'Stop'

 # 优先比较稳定SID，避免本地化账号显示名不同；无法转换时保留原名作不匹配处理。
function Get-SidString {
    param($IdentityReference)
    try {
        return $IdentityReference.Translate(
            [System.Security.Principal.SecurityIdentifier]).Value
    } catch {
        return $IdentityReference.Value
    }
}

$result = [ordered]@{
    ok = $false
    keys_path = $KeysPath
    inheritance_protected = $false
    allowed_sids = @()
    bad_aces = @()
    error = $null
}

try {
    if ([string]::IsNullOrWhiteSpace($KeysPath)) { throw 'KeysPath is required.' }
    if (-not (Test-Path -LiteralPath $KeysPath -PathType Container)) {
        throw "not a directory: $KeysPath"
    }

    $acl = Get-Acl -LiteralPath $KeysPath
    $result.inheritance_protected = [bool]$acl.AreAccessRulesProtected
    $currentSid = [System.Security.Principal.WindowsIdentity]::GetCurrent().User.Value
    $allowed = @('S-1-5-32-544', 'S-1-5-18', $currentSid)
    $bad = @()

    foreach ($ace in $acl.Access) {
        $sid = Get-SidString $ace.IdentityReference
        if ($allowed -notcontains $sid) {
            $bad += [ordered]@{
                sid = $sid
                identity = $ace.IdentityReference.Value
                access = $ace.AccessControlType.ToString()
                rights = $ace.FileSystemRights.ToString()
                inherited = [bool]$ace.IsInherited
            }
        }
    }

    $result.allowed_sids = $allowed
    $result.bad_aces = $bad
    $result.ok = $result.inheritance_protected -and ($bad.Count -eq 0)

    if (-not $result.inheritance_protected) {
        $result.error = 'inheritance is enabled; keys directory must use explicit ACEs'
    } elseif ($bad.Count -gt 0) {
        $result.error = 'unexpected ACEs on keys directory'
    }
} catch {
    $result.error = $_.Exception.Message
}

if ($Json) {
    $result | ConvertTo-Json -Depth 6
} else {
    if ($result.ok) {
        Write-Output "PASS keys ACL: $KeysPath"
    } else {
        Write-Output "FAIL keys ACL: $KeysPath"
        Write-Output "  error: $($result.error)"
        Write-Output "  inheritance_protected: $($result.inheritance_protected)"
        foreach ($ace in $result.bad_aces) {
            Write-Output "  bad ACE: $($ace.identity) ($($ace.sid)) $($ace.access) $($ace.rights) inherited=$($ace.inherited)"
        }
    }
}

if ($result.ok) { exit 0 } else { exit 1 }
