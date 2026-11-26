# 综合验收编排器：可构建产品、在build建合成夹具、启动Broker／GUI并收集命令退出码。
# 合成验收使用SkipLive；真实验收必须显式指定目录和仓外用例，不内置个人凭证标识。
# 每项PASS只代表对应断言；finally恢复审计环境并收尾本次子进程，不把合成结果当provider实测。

param(
    [string]$CredFolder = '',
    [string]$LiveCasesPath = '',
    [string]$BuildDir = '',
    [switch]$SkipBuild,
    [switch]$SkipCTest,
    [switch]$SkipLive,
    [ValidateSet('Debug', 'Release')]
    [string]$Configuration = 'Debug'
)

$ErrorActionPreference = 'Stop'
# 在构建或读取任何真实资料之前检查真实验收参数。
if (-not $SkipLive -and ([string]::IsNullOrWhiteSpace($CredFolder) -or [string]::IsNullOrWhiteSpace($LiveCasesPath))) {
    throw 'Live acceptance requires -CredFolder and -LiveCasesPath; use -SkipLive for synthetic checks.'
}
$liveCases = if (-not $SkipLive) { Get-Content -LiteralPath $LiveCasesPath -Raw | ConvertFrom-Json } else { $null }
$root = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
Set-Location $root
# PowerShell 5.1 默认按 ANSI/GBK 解码原生命令输出；cred.exe 输出 UTF-8。
try { [Console]::OutputEncoding = [System.Text.Encoding]::UTF8 } catch {}

if ([string]::IsNullOrWhiteSpace($BuildDir)) {
    if (Test-Path (Join-Path $root 'build\vs\CMakeCache.txt')) {
        $BuildDir = 'build\vs'
    } elseif (Test-Path (Join-Path $root 'build\CMakeCache.txt')) {
        $BuildDir = 'build'
    } else {
        $BuildDir = 'build'
    }
}
$buildPath = if ([System.IO.Path]::IsPathRooted($BuildDir)) {
    $BuildDir
} else {
    Join-Path $root $BuildDir
}
$cred = Join-Path $buildPath "bin\$Configuration\cred.exe"
$gui = Join-Path $buildPath "bin\$Configuration\CredLedger.exe"
$demoFolder = Join-Path $root 'examples\creds-demo'
$stamp = Get-Date -Format 'yyyyMMdd-HHmmss'
$nowUtc = [DateTime]::UtcNow
$issuedAt = $nowUtc.AddHours(-1).ToString('yyyy-MM-ddTHH:mm:ssZ')
$expiresAt = $nowUtc.AddHours(1).ToString('yyyy-MM-ddTHH:mm:ssZ')
$revokedAt = $nowUtc.ToString('yyyy-MM-ddTHH:mm:ssZ')
$nowIso = $nowUtc.ToString('yyyy-MM-ddTHH:mm:ssZ')
$work = Join-Path $root "build\acceptance-$stamp"
$audit = Join-Path $work 'audit'
New-Item -ItemType Directory -Force $work | Out-Null
New-Item -ItemType Directory -Force $audit | Out-Null

$oldAuditDir = $env:CRED_AUDIT_DIR
$env:CRED_AUDIT_DIR = $audit

$results = New-Object System.Collections.Generic.List[object]

function Add-Result {
    param([string]$Name, [string]$Status, [string]$Detail = '')
    $results.Add([pscustomobject]@{
        Check = $Name
        Status = $Status
        Detail = $Detail
    })
    Write-Host ("[{0}] {1} {2}" -f $Status, $Name, $Detail)
}

 # 只比较动作实际退出码；预期拒绝码也可以是PASS，避免把“命令失败”与“反例验证失败”混淆。
function Check-Exit {
    param([string]$Name, [int]$Expected, [scriptblock]$Action)
    & $Action
    $code = $LASTEXITCODE
    if ($code -eq $Expected) {
        Add-Result $Name 'PASS' "exit=$code"
        return
    }
    Add-Result $Name 'FAIL' "exit=$code expected=$Expected"
}

 # 构造虚构授权事件，时间相对本轮now生成；不读取或复制真实grant作为测试数据。
function New-GrantIssue {
    [ordered]@{
        schema_version = 1
        event_id = 'e1'
        id = 'g1'
        rev = 1
        prev_event_id = $null
        op = 'issue'
        authority_id = 'taishi'
        authority_epoch = 1
        subject_type = 'ai'
        subject_id = 'ai-test'
        run_id = 'run-1'
        execution_node_id = 'seoul-02'
        resource_type = 'credential'
        resource_id = 'cred-1'
        actions = @('proxy_exec')
        constraints = [ordered]@{
            operation_ids = @('mock.status', 'mock.echo')
        }
        issued_by = [ordered]@{
            subject_type = 'human'
            subject_id = 'idn-player'
        }
        issued_at = $issuedAt
        not_before = $issuedAt
        expires_at = $expiresAt
        state = 'active'
        reason = 'acceptance'
    }
}

try {
    if ($SkipBuild) {
        Add-Result 'build' 'SKIP' $buildPath
    } else {
        if (-not (Test-Path (Join-Path $buildPath 'CMakeCache.txt'))) {
            & cmake -S $root -B $buildPath -G "Visual Studio 17 2022" -A x64 | Out-Null
            if ($LASTEXITCODE -ne 0) {
                Add-Result 'configure' 'FAIL' "cmake exit=$LASTEXITCODE"
                throw 'configure failed'
            }
            Add-Result 'configure' 'PASS' $buildPath
        }
        & cmake --build $buildPath --config $Configuration | Out-Null
        if ($LASTEXITCODE -ne 0) {
            Add-Result 'build' 'FAIL' "cmake exit=$LASTEXITCODE"
            throw 'build failed'
        }
        Add-Result 'build' 'PASS' "$buildPath ($Configuration)"
    }

    if (-not (Test-Path $cred)) {
        Add-Result 'build/cred.exe' 'FAIL' $cred
        throw 'cred.exe missing'
    }

    $helpText = (& $cred --help 2>&1 | Out-String)
    $requiredTools = @('credential-upsert', 'service-upsert', 'placement-upsert')
    $missingTools = @($requiredTools | Where-Object {
        $helpText -notmatch [regex]::Escape($_)
    })
    if ($missingTools.Count -eq 0) {
        Add-Result 'tools write' 'PASS' 'credential/service/placement'
    } else {
        Add-Result 'tools write' 'FAIL' ("missing: " + ($missingTools -join ','))
    }

    # 全量CTest可由外部按所需权限分别执行；跳过必须显式记录，不能将其写成PASS。
    if ($SkipCTest) {
        Add-Result 'ctest' 'SKIP' 'Run separately; this report does not certify CTest coverage.'
    } else {
        $ctestLog = Join-Path $work 'ctest.log'
        & ctest --test-dir $buildPath -C $Configuration --output-on-failure *> $ctestLog
        $ctestCode = $LASTEXITCODE
        $ctestText = Get-Content $ctestLog -Raw -ErrorAction SilentlyContinue
        $ctestTotal = 0
        if ($ctestText -match 'out of (\d+)') {
            $ctestTotal = [int]$Matches[1]
        }
        if ($ctestCode -eq 0 -and $ctestTotal -gt 0) {
            Add-Result 'ctest' 'PASS' "$ctestTotal/$ctestTotal"
        } else {
            Add-Result 'ctest' 'FAIL' "exit=$ctestCode total=$ctestTotal see $ctestLog"
        }
    }

    # Fake grants for broker acceptance.
    $issueJsonPath = $work + '\grants.jsonl'
    $issue = New-GrantIssue
    $issue | ConvertTo-Json -Depth 10 -Compress | Set-Content $issueJsonPath -Encoding utf8

    $revokeJsonPath = $work + '\revoked.jsonl'
    $revoke = New-GrantIssue
    $revoke.event_id = 'e1r'
    $revoke.rev = 2
    $revoke.op = 'revoke'
    $revoke.prev_event_id = 'e1'
    $revoke.state = 'revoked'
    $revoke.revoked_at = $revokedAt
    $revoke.revoked_by = [ordered]@{
        subject_type = 'human'
        subject_id = 'idn-player'
    }
    $revoke.revoke_reason = 'acceptance'
    @($issue, $revoke) |
        ForEach-Object { $_ | ConvertTo-Json -Depth 10 -Compress } |
        Set-Content $revokeJsonPath -Encoding utf8

    function New-Request {
        param([string]$Path, [string]$Id, [string]$Operation, $Payload = @{})
        [ordered]@{
            request_id = $Id
            run_id = 'run-1'
            subject_type = 'ai'
            subject_id = 'ai-test'
            execution_node_id = 'seoul-02'
            resource_type = 'credential'
            resource_id = 'cred-1'
            action = 'proxy_exec'
            operation_id = $Operation
            input = $Payload
        } | ConvertTo-Json -Depth 5 -Compress | Set-Content $Path -Encoding utf8
    }

    $reqStatus = Join-Path $work 'req-status.json'
    $reqBadOp = Join-Path $work 'req-bad-op.json'
    $reqReadSecret = Join-Path $work 'req-read-secret.json'
    $reqEcho = Join-Path $work 'req-echo.json'
    New-Request $reqStatus 'r1' 'mock.status'
    New-Request $reqBadOp 'r2' 'mock.nope'
    New-Request $reqEcho 'r3' 'mock.echo' @{ text = 'hello' }
    [ordered]@{
        request_id = 'r4'
        run_id = 'run-1'
        subject_type = 'ai'
        subject_id = 'ai-test'
        execution_node_id = 'seoul-02'
        resource_type = 'credential'
        resource_id = 'cred-1'
        action = 'read_secret'
        input = @{}
    } | ConvertTo-Json -Depth 5 -Compress | Set-Content $reqReadSecret -Encoding utf8

    function Wait-BrokerReady {
        param([string]$OutFile, [System.Diagnostics.Process]$Process, [string]$Name)
        for ($i = 0; $i -lt 30; ++$i) {
            if (Test-Path $OutFile) {
                $text = Get-Content $OutFile -Raw -ErrorAction SilentlyContinue
                if ($text -match 'broker ready') { return $true }
            }
            if ($Process.HasExited) { return $false }
            Start-Sleep -Milliseconds 100
        }
        return $false
    }

    $pipe = "CredLedgerAcceptance$PID"
    $serverOut = Join-Path $work 'broker.out'
    $serverErr = Join-Path $work 'broker.err'
    $server = Start-Process -FilePath $cred -ArgumentList @(
        'broker-serve', '--grants', $issueJsonPath,
        '--authority-id', 'taishi', '--authority-epoch', '1',
        '--pipe', $pipe, '--max-requests', '4'
    ) -RedirectStandardOutput $serverOut -RedirectStandardError $serverErr `
      -PassThru -WindowStyle Hidden

    if (Wait-BrokerReady $serverOut $server 'broker') {
        Add-Result 'broker ready' 'PASS' $pipe
        $statusText = & $cred broker-call --pipe $pipe --request $reqStatus
        $statusCode = $LASTEXITCODE
        if ($statusCode -eq 0 -and $statusText -match '"broker":"ok"') {
            Add-Result 'broker mock.status' 'PASS' "exit=$statusCode"
        } else {
            Add-Result 'broker mock.status' 'FAIL' "exit=$statusCode"
        }

        Check-Exit 'broker bad operation' 13 { & $cred broker-call --pipe $pipe --request $reqBadOp | Out-Null }
        $readSecretText = & $cred broker-call --pipe $pipe --request $reqReadSecret
        $readSecretCode = $LASTEXITCODE
        if ($readSecretCode -eq 13 -and $readSecretText -notmatch '"output"') {
            Add-Result 'broker read_secret denied' 'PASS' "exit=$readSecretCode"
        } else {
            Add-Result 'broker read_secret denied' 'FAIL' "exit=$readSecretCode"
        }
        $echoText = & $cred broker-call --pipe $pipe --request $reqEcho
        $echoCode = $LASTEXITCODE
        if ($echoCode -eq 0 -and $echoText -match '"text":"hello"') {
            Add-Result 'broker mock.echo' 'PASS' "exit=$echoCode"
        } else {
            Add-Result 'broker mock.echo' 'FAIL' "exit=$echoCode"
        }
        $server.WaitForExit(5000) | Out-Null
    } else {
        Add-Result 'broker ready' 'FAIL' "see $serverErr"
    }

    $pipe2 = "CredLedgerAcceptanceRevoked$PID"
    $server2Out = Join-Path $work 'broker-revoked.out'
    $server2Err = Join-Path $work 'broker-revoked.err'
    $server2 = Start-Process -FilePath $cred -ArgumentList @(
        'broker-serve', '--grants', $revokeJsonPath,
        '--authority-id', 'taishi', '--authority-epoch', '1',
        '--pipe', $pipe2, '--once'
    ) -RedirectStandardOutput $server2Out -RedirectStandardError $server2Err `
      -PassThru -WindowStyle Hidden
    if (Wait-BrokerReady $server2Out $server2 'broker revoked') {
        & $cred broker-call --pipe $pipe2 --request $reqStatus | Out-Null
        $revokedCode = $LASTEXITCODE
        if ($revokedCode -eq 12) {
            Add-Result 'broker revoked' 'PASS' "exit=$revokedCode"
        } else {
            Add-Result 'broker revoked' 'FAIL' "exit=$revokedCode"
        }
        $server2.WaitForExit(5000) | Out-Null
    } else {
        Add-Result 'broker revoked ready' 'FAIL' "see $server2Err"
    }

    $brokerAudit = Join-Path $audit 'audit.jsonl'
    if ((Test-Path $brokerAudit) -and
        ((Get-Content $brokerAudit -Raw) -match '"caller":"broker"')) {
        Add-Result 'broker audit' 'PASS' $brokerAudit
    } else {
        Add-Result 'broker audit' 'FAIL' $brokerAudit
    }

    $liveMode = (-not $SkipLive) -and (Test-Path $CredFolder)
    $checkFolder = if ($liveMode) { $CredFolder } else {
        # 合成验收只在临时副本读取/练习，源码示例保持不变。
        $demoCopy = Join-Path $work 'demo'
        Copy-Item -LiteralPath $demoFolder -Destination $demoCopy -Recurse
        $demoCopy
    }
    $scope = if ($liveMode) { 'live' } else { 'demo' }
    if (-not $liveMode) {
        Add-Result 'live placement' 'SKIP' $CredFolder
        Add-Result 'live ssh' 'SKIP' $CredFolder
    } else {
        # 仓外用例提供明确的凭证／机器标识及预期退出码，公开源码不内置个人部署数据。
        foreach ($case in @($liveCases.placements)) {
            if (-not $case.credential -or -not $case.machine -or $null -eq $case.expected_exit) {
                throw 'Each live placement case requires credential, machine and expected_exit.'
            }
            Check-Exit 'live placement case' ([int]$case.expected_exit) {
                & $cred placement-check --folder $CredFolder --credential $case.credential --machine $case.machine | Out-Null
            }
        }
        if ($liveCases.ssh) {
            if (-not $liveCases.ssh.key -or -not $liveCases.ssh.expected_host) { throw 'Live SSH case requires key and expected_host.' }
            $sshOut = & $cred folder-ssh --folder $CredFolder --key $liveCases.ssh.key --print host
            $sshCode = $LASTEXITCODE
            if ($sshCode -eq 0 -and $sshOut.Trim() -eq $liveCases.ssh.expected_host) {
                Add-Result 'live ssh' 'PASS' "exit=$sshCode"
            } else { Add-Result 'live ssh' 'FAIL' "exit=$sshCode" }
            $sshAudit = Join-Path $audit 'audit.jsonl'
            $matched = @(Get-Content -LiteralPath $sshAudit | ForEach-Object { $_ | ConvertFrom-Json } | Where-Object { $_.credential_id -eq $liveCases.ssh.key })
            if ($matched.Count -gt 0) { Add-Result 'live ssh audit' 'PASS' $sshAudit }
            else { Add-Result 'live ssh audit' 'FAIL' $sshAudit }
        } else { Add-Result 'live ssh' 'SKIP' 'No SSH case provided.' }
    }

    if (-not (Test-Path $checkFolder)) {
        Add-Result "$scope folder-check" 'SKIP' $checkFolder
        Add-Result "$scope ai-plan" 'SKIP' $checkFolder
        Add-Result "$scope list --folder" 'SKIP' $checkFolder
    } else {
        $aiPlanPath = Join-Path $work 'ai-plan.jsonl'
        & $cred ai-plan --folder $checkFolder --out $aiPlanPath --now $nowIso | Out-Null
        $aiPlanCode = $LASTEXITCODE
        $aiPlanCount = 0
        if (Test-Path $aiPlanPath) {
            $aiPlanCount = @(Get-Content $aiPlanPath |
                Where-Object { $_.Trim() -ne '' }).Count
        }
        if ($aiPlanCode -eq 0 -and $aiPlanCount -gt 0) {
            Add-Result "$scope ai-plan" 'PASS' "grants=$aiPlanCount"
        } else {
            Add-Result "$scope ai-plan" 'FAIL' "exit=$aiPlanCode grants=$aiPlanCount"
        }

        & $cred folder-check --folder $checkFolder | Out-Null
        $folderCheckCode = $LASTEXITCODE
        if ($folderCheckCode -eq 0) {
            Add-Result "$scope folder-check" 'PASS' 'no errors'
        } else {
            Add-Result "$scope folder-check" 'FAIL' "exit=$folderCheckCode"
        }

        $listText = & $cred list --folder $checkFolder --json
        $listCode = $LASTEXITCODE
        $listCount = 0
        if ($listCode -eq 0) {
            try {
                $listJson = ($listText -join "`n") | ConvertFrom-Json
                $listCount = @($listJson.items).Count
            } catch {
                $listCount = 0
            }
        }
        if ($listCode -eq 0 -and $listCount -gt 0) {
            Add-Result "$scope list --folder" 'PASS' "items=$listCount"
        } else {
            Add-Result "$scope list --folder" 'FAIL' "exit=$listCode items=$listCount"
        }
    }

    if (Test-Path $gui) {
        $guiOk = $false
        $lastExit = $null
        for ($attempt = 1; $attempt -le 3; ++$attempt) {
            $guiProc = Start-Process -WindowStyle Hidden -FilePath $gui -PassThru
            Start-Sleep -Seconds 2
            if (-not $guiProc.HasExited) {
                $guiOk = $true
                Stop-Process -Id $guiProc.Id -Force -ErrorAction SilentlyContinue
                break
            }
            $lastExit = $guiProc.ExitCode
            Start-Sleep -Milliseconds 500
        }
        if ($guiOk) {
            Add-Result 'gui startup' 'PASS' 'running'
        } else {
            Add-Result 'gui startup' 'FAIL' "3 attempts, last exit=$lastExit"
        }
    } else {
        Add-Result 'gui startup' 'SKIP' $gui
    }
}
catch {
    $line = $_.InvocationInfo.ScriptLineNumber
    Add-Result 'acceptance' 'FAIL' ("line {0}: {1}" -f $line, $_.Exception.Message)
}
finally {
    # 保留work目录／报告作证据，只停止本脚本记录的进程并恢复原环境变量。
    foreach ($p in @($server, $server2, $guiProc)) {
        if ($null -ne $p -and -not $p.HasExited) {
            Stop-Process -Id $p.Id -Force -ErrorAction SilentlyContinue
        }
    }
    if ($null -eq $oldAuditDir) {
        Remove-Item Env:CRED_AUDIT_DIR -ErrorAction SilentlyContinue
    } else {
        $env:CRED_AUDIT_DIR = $oldAuditDir
    }

    $reportPath = Join-Path $root 'build\acceptance-report.txt'
    $header = "CredLedger acceptance $stamp`nwork=$work`nbuild=$buildPath`ncred=$CredFolder`n"
    $body = ($results | Format-Table -AutoSize | Out-String)
    ($header + "`n" + $body) | Set-Content $reportPath -Encoding utf8
    Write-Host ""
    Write-Host "report: $reportPath"
    $failed = @($results | Where-Object { $_.Status -eq 'FAIL' }).Count
    if ($failed -gt 0) {
        exit 1
    }
    exit 0
}
