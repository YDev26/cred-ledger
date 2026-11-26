# 安装器编译包装：必须提供已审 Release PayloadDir，可选 ReferenceBinDir 核对三个 EXE 摘要，寻找 Inno 编译器后生成安装包。
# 本脚本没有安装/卸载动作或 dry-run；仅创建输出目录并调用编译器，输出不能位于载荷内部以免被打包进自身。
# 复用CMake Release分发目录，只编译安装器，不安装到本机。
[CmdletBinding()]
param([Parameter(Mandatory=$true)][string]$PayloadDir,[string]$Compiler,[string]$OutputDir,[string]$ReferenceBinDir)
$ErrorActionPreference='Stop'
try {
    $repo=[IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..\..'))
    $version=Get-Content -LiteralPath (Join-Path $PSScriptRoot 'version.json') -Raw | ConvertFrom-Json
    if($version.version -notmatch '^[0-9A-Za-z.+-]+$' -or $version.windowsVersion -notmatch '^\d+\.\d+\.\d+\.\d+$'){throw 'release_version_invalid'}
    if(-not $OutputDir){$OutputDir=Join-Path $repo 'build\packages'}
    $payload=$ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($PayloadDir)
    $output=$ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($OutputDir)
    if($output -ieq $payload -or $output.StartsWith($payload.TrimEnd('\')+'\',[StringComparison]::OrdinalIgnoreCase)){throw 'installer_output_inside_payload'}
    foreach($notice in @('LICENSE','THIRD-PARTY-NOTICES.md','licenses\nlohmann-json-LICENSE.MIT','licenses\WIL-LICENSE.MIT','licenses\WIL-ThirdPartyNotices.txt','release-info.json')){
        if(-not [IO.File]::Exists((Join-Path $payload $notice))){throw 'release_notice_or_version_missing'}
    }
    $payloadVersion=Get-Content -LiteralPath (Join-Path $payload 'release-info.json') -Raw | ConvertFrom-Json
    if($payloadVersion.version -ne $version.version -or $payloadVersion.windowsVersion -ne $version.windowsVersion){throw 'release_payload_version_mismatch'}
    foreach($file in @('CredLedger.exe','cred.exe','CredWorkspaceHost.exe','runtime\pipeline\L3_3-Proxy\L4_3_3-GatewayProcess.ps1','runtime\pipeline\L3_6-Isolation\L4_6_2-IsolationApply.ps1','runtime\pipeline\L3_6-Isolation\L4_6_2-DesktopRuntime.ps1','runtime\pipeline\L3_6-Isolation\L4_6_3-IsolatedClient.ps1','runtime\pipeline\L3_6-Isolation\L4_6_3-WorkspaceRuntime.ps1','runtime\pipeline\L3_6-Isolation\L4_6_3-ManagedWorkspace.ps1','templates\credential-folder.jsonl','templates\workspaces\credential_proxy\folder-contract.jsonl','templates\workspaces\git_assistant\folder-contract.jsonl','templates\workspaces\permissions_management\folder-contract.jsonl','templates\workspaces\permissions_management\definition.jsonl')){
        if(-not [IO.File]::Exists((Join-Path $payload $file))){throw 'release_payload_missing'}
    }
    # 拒绝只更新版本清单却沿用旧EXE；可选ReferenceBinDir另校验字节来源。
    foreach($file in @('CredLedger.exe','cred.exe','CredWorkspaceHost.exe')){
        if([Diagnostics.FileVersionInfo]::GetVersionInfo((Join-Path $payload $file)).ProductVersion -ne $version.version){throw 'release_binary_version_mismatch'}
    }
    foreach($package in @('socks-proxy-agent','agent-base','debug','socks','ip-address','smart-buffer')){
        if(-not [IO.File]::Exists((Join-Path $payload ('runtime\vendor\proxy-agents\node_modules\'+$package+'\LICENSE')))){throw 'runtime_package_license_missing'}
    }
    if(-not [IO.File]::Exists((Join-Path $payload 'runtime\vendor\proxy-agents\node_modules\ms\license.md'))){throw 'runtime_package_license_missing'}
    if([IO.File]::Exists((Join-Path $payload 'runtime\node.exe')) -and -not [IO.File]::Exists((Join-Path $payload 'runtime\LICENSE.node.txt'))){throw 'node_license_missing'}
    # 本机构建打包时显式指定刚完成的输出目录，拒绝把旧暂存二进制编进新安装器。
    # 外部分发者仍可仅提供已审查的PayloadDir，不强依赖本机CMake目录布局。
    # 可选本机刚构建目录用于拒绝旧暂存二进制；未提供时仍只依赖显式 payload，不能把编译成功等同已验证载荷来源。
    if($ReferenceBinDir){
        $reference=$ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($ReferenceBinDir)
        foreach($file in @('CredLedger.exe','cred.exe','CredWorkspaceHost.exe')){
            $built=Join-Path $reference $file
            if(-not [IO.File]::Exists($built)){throw 'reference_binary_missing'}
            if((Get-FileHash -LiteralPath (Join-Path $payload $file) -Algorithm SHA256).Hash -ne (Get-FileHash -LiteralPath $built -Algorithm SHA256).Hash){throw ('release_payload_outdated_'+$file)}
        }
    }
    if(-not $Compiler){
        $command=Get-Command ISCC.exe -CommandType Application -ErrorAction SilentlyContinue | Select-Object -First 1
        if($command){$Compiler=$command.Source}else{
            $candidates=@((Join-Path $env:LOCALAPPDATA 'Programs\Inno Setup 6\ISCC.exe'))
            if(${env:ProgramFiles(x86)}){$candidates+=(Join-Path ${env:ProgramFiles(x86)} 'Inno Setup 6\ISCC.exe')}
            $Compiler=$candidates|Where-Object {[IO.File]::Exists($_)}|Select-Object -First 1
        }
    }
    if($Compiler){$Compiler=$ExecutionContext.SessionState.Path.GetUnresolvedProviderPathFromPSPath($Compiler)}
    if(-not $Compiler -or -not [IO.File]::Exists($Compiler)){throw 'inno_compiler_missing_or_inaccessible'}
    [IO.Directory]::CreateDirectory($output)|Out-Null
    # 编译器退出码原样返回；失败可留下输出目录或编译器部分产物，不自动删除整个用户载荷/包目录。
    & $Compiler ('/DPayloadDir='+$payload) ('/DOutputDir='+$output) ('/DReleaseVersion='+$version.version) ('/DWindowsVersion='+$version.windowsVersion) (Join-Path $PSScriptRoot 'CredLedger.iss')
    exit $LASTEXITCODE
}catch{
    Write-Error -ErrorAction Continue $_.Exception.Message
    exit 2
}
