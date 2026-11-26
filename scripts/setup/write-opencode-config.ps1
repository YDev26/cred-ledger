# Windows 配置写入器从标准输入读取 target/expected/content，不把配置内容放到命令行。
# 目标存在时继承其访问 DACL，新目标限制到当前用户/SYSTEM/管理员；临时文件创建时就带 DACL，成功返回备份路径。
# Windows-only adapter transaction. Config content arrives on stdin, never argv.
# Temporary files receive a DACL at creation, before any provider data is written.
$ErrorActionPreference = 'Stop'
[Console]::InputEncoding = New-Object System.Text.UTF8Encoding($false)
[Console]::OutputEncoding = New-Object System.Text.UTF8Encoding($false)
$temp = $null
try {
    $request = [Console]::In.ReadToEnd() | ConvertFrom-Json
    if (-not [IO.Path]::IsPathRooted([string]$request.target)) { throw 'target_invalid' }
    $target = [IO.Path]::GetFullPath([string]$request.target)
    $exists = [IO.File]::Exists($target)
    if ($exists) {
        if (([IO.File]::GetAttributes($target) -band [IO.FileAttributes]::ReparsePoint) -ne 0) { throw 'target_invalid' }
        $bytes = [IO.File]::ReadAllBytes($target)
        $sha = [Security.Cryptography.SHA256]::Create()
        try { $actual = ([BitConverter]::ToString($sha.ComputeHash($bytes))).Replace('-', '').ToLowerInvariant() }
        finally { $sha.Dispose() }
        if ($actual -ne [string]$request.expected) { throw 'config_conflict' }
        $security = [IO.File]::GetAccessControl($target, [Security.AccessControl.AccessControlSections]::Access)
    } else {
        if ([string]$request.expected -ne 'absent') { throw 'config_conflict' }
        $security = New-Object Security.AccessControl.FileSecurity
        $security.SetAccessRuleProtection($true, $false)
        $user = [Security.Principal.WindowsIdentity]::GetCurrent().User
        foreach ($sid in @($user, [Security.Principal.SecurityIdentifier]'S-1-5-18', [Security.Principal.SecurityIdentifier]'S-1-5-32-544')) {
            $security.AddAccessRule([Security.AccessControl.FileSystemAccessRule]::new($sid, 'FullControl', 'Allow'))
        }
    }
    # 使用同目录唯一临时/备份名称；先写并 Flush，再次核对原字节摘要，最后 Replace/Move。比较与替换之间仍存在外部竞态窗口。
    $suffix = [Guid]::NewGuid().ToString('N')
    $temp = $target + '.tmp-' + $suffix
    $backup = $target + '.bak-' + $suffix
    $stream = [IO.FileStream]::new($temp, [IO.FileMode]::CreateNew, [Security.AccessControl.FileSystemRights]::Write,
        [IO.FileShare]::None, 4096, [IO.FileOptions]::WriteThrough, $security)
    try {
        $content = (New-Object Text.UTF8Encoding($false)).GetBytes([string]$request.content)
        $stream.Write($content, 0, $content.Length)
        $stream.Flush($true)
    # FileStream 在异常路径也必须 Dispose，释放临时文件写句柄后才能替换或清理。
    } finally { $stream.Dispose() }
    if ($exists) {
        if (([IO.File]::GetAttributes($target) -band [IO.FileAttributes]::ReparsePoint) -ne 0) { throw 'target_invalid' }
        $sha = [Security.Cryptography.SHA256]::Create()
        try { $current = ([BitConverter]::ToString($sha.ComputeHash([IO.File]::ReadAllBytes($target)))).Replace('-', '').ToLowerInvariant() }
        finally { $sha.Dispose() }
        if ($current -ne [string]$request.expected) { throw 'config_conflict' }
        # ReplaceFile preserves the destination DACL and moves the original,
        # including its permissions, to the backup. No copy with inherited ACL.
        [IO.File]::Replace($temp, $target, $backup, $false)
    } else {
        [IO.File]::Move($temp, $target)
        $backup = $null
    }
    @{code='saved'; target=$target; backup=$backup} | ConvertTo-Json -Compress
} catch {
    $code = if ($_.Exception.Message -in @('target_invalid','config_conflict')) { $_.Exception.Message } else { 'secure_replace_failed' }
    [Console]::Error.WriteLine($code)
    exit 2
# 仅删除仍存在的本次临时文件；成功时保留旧文件备份，失败不截断或删除原目标。
} finally {
    if ($temp -and [IO.File]::Exists($temp)) { [IO.File]::Delete($temp) }
}
