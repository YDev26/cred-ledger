# 历史 4b-lite 本机辅助，固定路径/账号/任务/端口代表当时环境，不能当作新设备通用默认或当前产品规范。
# 管理用户侧按明确路由解析连接、确保 gateway、获取专用 Windows 凭据，再以该账号启动 VS Code 包装。
# -Auto 读取旧 identities.jsonl 秘密；未指定 -Auto 则由系统凭据提示取得，日志仅输出固定阶段诊断。
# Run from the human operator window. The shortcut contains no password.
[CmdletBinding()]
param(
    [string]$Account = "$env:COMPUTERNAME\CredLedgerAI",
    [string]$Launcher = '',
    [switch]$Auto,
    [string]$IdentityId = 'idn-CredLedgerAI-01',
    [Parameter(Mandatory=$true)][string]$Folder,
    [Parameter(Mandatory=$true)][string]$Workspace,
    [string]$GatewayTaskName = 'CredLedger-Gateway',
    [ValidateRange(1,65535)][int]$GatewayPort = 4010,
    [string]$RouteConfig = '',
    [string]$RoutePrefix = '',
    [string]$Model = '',
    [string]$RouteReader = '',
    [string]$RouteFile = '',
    [string]$WindowsSandbox = '',
    [string]$Node = 'node'
)
$ErrorActionPreference = 'Stop'
$scriptRoot = $PSScriptRoot
if ([string]::IsNullOrWhiteSpace($scriptRoot)) {
    $scriptRoot = Split-Path -Parent $MyInvocation.MyCommand.Path
}
if ([string]::IsNullOrWhiteSpace($Launcher)) {
    $Launcher = Join-Path $scriptRoot 'launch-vscode-ai.cmd'
}
. (Join-Path $scriptRoot 'AiSessionSupport.ps1')
$stage = 'preflight'
$message = 'Cannot check launch prerequisites. Check the human operator account permissions.'
$cred = $null
$secure = $null
$secret = $null
$best = $null
try {
    $message = 'Secondary Logon is unavailable. In an administrator human operator window run: Set-Service seclogon -StartupType Automatic; Start-Service seclogon.'
    Assert-AiSecondaryLogon
    $message = 'The VS Code launcher is missing. Restore scripts\setup\4b-lite\launch-vscode-ai.cmd.'
    if (-not (Test-Path -LiteralPath $Launcher -PathType Leaf)) { throw 'launcher_missing' }
    $message = 'The workspace folder is missing or invalid. Choose an existing project folder.'
    if ([string]::IsNullOrWhiteSpace($Workspace) -or $Workspace -match '["\r\n]' -or
        -not (Test-Path -LiteralPath $Workspace -PathType Container)) { throw 'workspace_missing' }
    $Workspace = [IO.Path]::GetFullPath($Workspace)
    if (-not $RouteFile) { $RouteFile = Join-Path $scriptRoot 'client-route.json' }
    if (Test-Path -LiteralPath $RouteFile -PathType Leaf) {
        try { $route = Get-Content -LiteralPath $RouteFile -Raw | ConvertFrom-Json } catch { throw 'route_config_invalid' }
        if (-not $RouteConfig) { $RouteConfig = [string]$route.proxy_config }
        if (-not $RoutePrefix) { $RoutePrefix = [string]$route.route_prefix }
        if (-not $Model) { $Model = [string]$route.model }
        if (-not $RouteReader) { $RouteReader = [string]$route.reader }
        if (-not $WindowsSandbox) { $WindowsSandbox = [string]$route.windows_sandbox }
    }
    if (-not $WindowsSandbox) { $WindowsSandbox = 'unelevated' }
    $client = $null
    if ($RouteConfig -or $RoutePrefix -or $Model -or $RouteReader) {
        $stage = 'client'
        $message = 'Cannot resolve the selected gateway route. Check client-route.json, the proxy JSONL and the route reader.'
        if (-not $RouteConfig -or -not $RoutePrefix -or -not $Model -or -not $RouteReader) { throw 'route_config_incomplete' }
        $RouteConfig = [IO.Path]::GetFullPath($RouteConfig)
        $RouteReader = [IO.Path]::GetFullPath($RouteReader)
        if (-not (Test-Path -LiteralPath $RouteConfig -PathType Leaf) -or
            -not (Test-Path -LiteralPath $RouteReader -PathType Leaf)) { throw 'route_config_missing' }
        if ($RoutePrefix -notmatch '^/[a-zA-Z0-9_./-]+$' -or $RoutePrefix.Contains('..')) { throw 'route_prefix_invalid' }
        if ($Model -notmatch '^[a-zA-Z0-9._-]{1,100}$') { throw 'route_model_invalid' }
        if ($WindowsSandbox -notmatch '^(elevated|unelevated|mxc)$') { throw 'route_sandbox_invalid' }
        $view = & $Node $RouteReader $RouteConfig --route $RoutePrefix 2>$null | ConvertFrom-Json
        if ($LASTEXITCODE -ne 0 -or -not $view.ok -or $view.route.prefix -cne $RoutePrefix -or
            $view.route.placeholder -notmatch '^[a-zA-Z0-9._~-]+$') { throw 'route_config_invalid' }
        $client = @{
            base_url = 'http://' + $view.listen + $view.route.prefix
            placeholder = [string]$view.route.placeholder
            model = $Model
        }
    }
    $stage = 'gateway'
    $message = 'Gateway is unavailable or its port belongs to another/unverifiable process. Install its managed task with scripts\setup\4b-lite\Install-GatewayTask.ps1 in the human operator window, then check Task Scheduler and the configured gateway log. Check Node, configuration and port conflicts.'
    Ensure-AiGateway -Port $GatewayPort -TaskName $GatewayTaskName
    $stage = 'credentials'
    $message = 'Cannot obtain the AI account credential. Check its active identity, stored Windows password and human operator access to the credential folder. No password is written to this log.'
    # 按 IdentityId 选择最高 rev 的活动记录，不是当前 desktop-account 契约；只在历史管理身份和已核实权限下使用。
    if ($Auto) {
        $identityFile = Join-Path $Folder 'identities.jsonl'
        foreach ($line in Get-Content -LiteralPath $identityFile -Encoding UTF8) {
            if ([string]::IsNullOrWhiteSpace($line)) { continue }
            try { $row = $line | ConvertFrom-Json -ErrorAction Stop } catch { throw 'identity_json_invalid' }
            if ($row.id -ne $IdentityId) { continue }
            if ($null -eq $best -or [int]$row.rev -ge [int]$best.rev) { $best = $row }
        }
        if ($null -eq $best -or $best.state -ne 'active' -or $best.op -eq 'delete') { throw 'identity_unavailable' }
        $secret = [string]$best.secret
        if ([string]::IsNullOrEmpty($secret)) { throw 'identity_empty' }
        $secure = ConvertTo-SecureString -String $secret -AsPlainText -Force
        $cred = New-Object System.Management.Automation.PSCredential($Account, $secure)
        $secret = $null
        $best = $null
        $row = $null
        $line = $null
    } else {
        $cred = Get-Credential -UserName $Account -Message 'CredLedgerAI'
        if ($null -eq $cred) { return }
    }
    $stage = 'launch'
    $message = 'Cannot start the AI window. Check the Windows account password, Secondary Logon and the VS Code launcher. See the temporary ai-session log.'
    # 连接值只经受限文件传给 AI 账号；命令行不携带占位符，也不依赖跨账号参数引用。
    # 路由占位值写入旁侧 active.cmd 供跨账号包装读取；本函数不建立该文件 ACL，不应单靠注释认定已受保护。
    $activeFile = Join-Path $scriptRoot 'client-route.active.cmd'
    if ($null -ne $client) {
        $lines = @(
            '@echo off',
            ('set "CRED_BASE_URL=' + $client.base_url + '"'),
            ('set "CRED_PLACEHOLDER=' + $client.placeholder + '"'),
            ('set "CRED_MODEL=' + $client.model + '"'),
            ('set "CRED_WINDOWS_SANDBOX=' + $WindowsSandbox + '"')
        )
        [IO.File]::WriteAllText($activeFile, ($lines -join "`r`n") + "`r`n",
            (New-Object Text.UTF8Encoding($false)))
    } elseif (Test-Path -LiteralPath $activeFile) {
        Remove-Item -LiteralPath $activeFile -Force
    }
    # Start-Process 的 Credential 决定子进程身份；密码不嵌入命令文本。成功仅表示进程已启动，非编辑器/扩展完成验收。
    $launcherCommand = '""' + $Launcher + '" "' + $Workspace + '""'
    $process = Start-Process -FilePath "$env:SystemRoot\System32\cmd.exe" `
        -ArgumentList '/c', $launcherCommand -WindowStyle Hidden `
        -Credential $cred -PassThru
    [pscustomobject]@{ action='start'; account=$Account; workspace=$Workspace; cmd_pid=$process.Id;
        mode=$(if ($Auto) { 'auto-identity' } else { 'prompt' });
        client_refreshed = ($null -ne $client); client_base_url = $(if ($null -ne $client) { $client.base_url } else { $null }) } | ConvertTo-Json
} catch {
    Show-AiSessionError -Code $stage -Message $message
    exit 2
} finally {
    $secret = $null; $best = $null; $row = $null; $line = $null; $cred = $null
    if ($null -ne $secure) { $secure.Dispose() }
}
