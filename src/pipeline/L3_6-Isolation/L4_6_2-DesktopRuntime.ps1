# 管理侧桌面CLI的私有进程壳；仅捕获固定JSON，stderr不回显，领域包装决定输入。
function Invoke-DesktopJsonProcess([string]$Executable,[string[]]$Arguments,[ValidateSet('account','reference')][string]$ErrorPrefix,[bool]$RedirectInput,[scriptblock]$WriteInput=$null){
    foreach($argument in $Arguments){if($argument.Contains('"') -or $argument.Contains("`r") -or $argument.Contains("`n")){throw ($ErrorPrefix+'_arguments_invalid')}}
    $start=[Diagnostics.ProcessStartInfo]::new();$start.FileName=$Executable;$start.UseShellExecute=$false;$start.CreateNoWindow=$true
    $start.RedirectStandardOutput=$true;$start.RedirectStandardError=$true;$start.RedirectStandardInput=$RedirectInput
    $start.StandardOutputEncoding=[Text.UTF8Encoding]::new($false)
    $start.Arguments=($Arguments | ForEach-Object {'"'+$_.TrimEnd('\')+'"'}) -join ' '
    $process=[Diagnostics.Process]::new();$process.StartInfo=$start
    try {
        [void]$process.Start()
        if($RedirectInput){if($WriteInput){& $WriteInput $process};$process.StandardInput.Close()}
        $outputTask=$process.StandardOutput.ReadToEndAsync();$errorTask=$process.StandardError.ReadToEndAsync()
        $process.WaitForExit();$output=$outputTask.GetAwaiter().GetResult();$errorOutput=$errorTask.GetAwaiter().GetResult()
        try {$result=$output | ConvertFrom-Json} catch {throw ($ErrorPrefix+'_cli_invalid_response')}
        if(-not $result -or ($process.ExitCode -ne 0 -and $result.ok)){throw ($ErrorPrefix+'_cli_failed')}
        return $result
    } finally {$process.Dispose();$output=$null;$errorOutput=$null}
}
function Invoke-DesktopAccount([string]$Executable,[hashtable]$Record,[ValidateSet('Metadata','Read','Store')][string]$Mode='Metadata',[Security.SecureString]$Password){
    $arguments=@('desktop-account','--folder',$Record.folder,'--id',$Record.id,'--device',$Record.device)
    foreach($pair in @(@('file','--file'),@('account','--account'),@('ai','--ai-id'))){if($Record[$pair[0]]){$arguments+=@($pair[1],[string]$Record[$pair[0]])}}
    if($Mode -eq 'Read'){$arguments+='--read-secret'}
    if($Mode -eq 'Store'){$arguments+='--store-secret'}
    $writer=$null
    if($Mode -eq 'Store'){$writer={param($process)
        $pointer=[Runtime.InteropServices.Marshal]::SecureStringToBSTR($Password)
        try {$plain=[Runtime.InteropServices.Marshal]::PtrToStringBSTR($pointer);$inputBytes=[Text.UTF8Encoding]::new($false).GetBytes((@{password=$plain}|ConvertTo-Json -Compress)+"`n");$process.StandardInput.BaseStream.Write($inputBytes,0,$inputBytes.Length);$process.StandardInput.BaseStream.Flush()}
        finally {$plain=$null;if($inputBytes){[Array]::Clear($inputBytes,0,$inputBytes.Length)};[Runtime.InteropServices.Marshal]::ZeroFreeBSTR($pointer)}
    }}
    Invoke-DesktopJsonProcess $Executable $arguments 'account' $true $writer
}
function Invoke-DesktopReferencePrepare([string]$Executable,[string]$Folder,[string]$Device,[string]$Ai,[switch]$Apply){
    $arguments=@('desktop-reference-prepare','--folder',$Folder,'--device',$Device,'--ai-id',$Ai)
    if($Apply){$arguments+='--apply'}
    Invoke-DesktopJsonProcess $Executable $arguments 'reference' $false
}

function Convert-DesktopPassword([string]$Value){
    if(-not $Value){throw 'account_password_missing'}
    return ConvertTo-SecureString -String $Value -AsPlainText -Force
}

# 新建本机账号时生成一次性强口令，只在内存中的 SecureString 与受控 CLI 标准输入之间传递。
# 随机字节和字符缓冲区在构造后清零；此函数不写日志，也不向结果对象返回口令。
function New-DesktopPassword {
    $alphabet='ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnopqrstuvwxyz23456789!@#$%_-'
    $bytes=New-Object byte[] 48
    $random=[Security.Cryptography.RandomNumberGenerator]::Create()
    $password=[Security.SecureString]::new()
    try {
        $random.GetBytes($bytes)
        # 首四位分别覆盖 Windows 常见复杂度类别，其余位使用完整字符集。
        $groups=@('ABCDEFGHJKLMNPQRSTUVWXYZ','abcdefghijkmnopqrstuvwxyz','23456789','!@#$%_-')
        for($index=0;$index -lt $bytes.Length;$index++){
            $group=if($index -lt $groups.Count){$groups[$index]}else{$alphabet}
            $password.AppendChar($group[[int]($bytes[$index] % $group.Length)])
        }
        $password.MakeReadOnly()
        return $password
    } catch {$password.Dispose();throw}
    finally {[Array]::Clear($bytes,0,$bytes.Length);$random.Dispose()}
}

# 使用完整路径、尾部分隔符和不区分大小写比较，避免把 C:\data2 误判为 C:\data 的子目录；不解析符号链接。
function Test-DesktopChild([string]$Path,[string]$Parent){
    return [IO.Path]::GetFullPath($Path).StartsWith([IO.Path]::GetFullPath($Parent).TrimEnd('\')+'\',[StringComparison]::OrdinalIgnoreCase)
}
