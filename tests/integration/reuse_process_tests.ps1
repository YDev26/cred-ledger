# 仅启动本测试编译的假CLI；不访问账号、ACL或真实凭证，验证共享进程壳的输入与错误契约。
$ErrorActionPreference='Stop'
$repository=Split-Path (Split-Path $PSScriptRoot -Parent) -Parent
. (Join-Path $repository 'src/pipeline/L3_6-Isolation/L4_6_2-DesktopRuntime.ps1')
$root=Join-Path ([IO.Path]::GetTempPath()) ('cred-process-fixture-'+[guid]::NewGuid().ToString('N'))
[IO.Directory]::CreateDirectory($root)|Out-Null
$executable=Join-Path $root 'fixture.exe'
$source=@'
using System;
public class Fixture {
    public static int Main(string[] args) {
        Console.Error.Write("SYNTHETIC-STDERR");
        if(args[0]=="bad") {Console.Write("not-json");return 0;}
        if(args[0]=="fail") {Console.Write("{\"ok\":true}");return 2;}
        if(args[0]=="deny") {Console.Write("{\"ok\":false}");return 2;}
        if(args[0]=="desktop-account") {
            string input=Console.In.ReadToEnd();
            bool store=Array.IndexOf(args,"--store-secret")>=0;
            Console.Write("{\"ok\":true,\"stored\":"+(store&&input.Contains("password")?"true":"false")+",\"empty\":"+(input.Length==0?"true":"false")+"}");
        } else Console.Write("{\"ok\":true}");
        return 0;
    }
}
'@
function Check($condition,[string]$message){if(-not $condition){throw $message}}
try {
    Add-Type -TypeDefinition $source -OutputAssembly $executable -OutputType ConsoleApplication
    $record=@{folder='synthetic';id='account';device='device'}
    $metadata=Invoke-DesktopAccount $executable $record
    Check ($metadata.ok -and $metadata.empty) 'metadata_input_not_closed'
    $password=ConvertTo-SecureString 'synthetic-only' -AsPlainText -Force
    $stored=Invoke-DesktopAccount $executable $record Store $password
    Check ($stored.ok -and $stored.stored -and -not $stored.empty) 'store_input_missing'
    Check ((Invoke-DesktopReferencePrepare $executable synthetic device ai).ok) 'reference_failed'
    Check (-not (Invoke-DesktopJsonProcess $executable @('deny') account $true).ok) 'business_deny_lost'
    foreach($case in @(@('bad','account_cli_invalid_response'),@('fail','account_cli_failed'))){
        $caught=$false;try {Invoke-DesktopJsonProcess $executable @($case[0]) account $true|Out-Null}catch{$caught=$_.Exception.Message -eq $case[1]}
        Check $caught 'invalid_process_result_accepted'
    }
    $caught=$false;try {Invoke-DesktopJsonProcess $executable @('bad"argument') reference $false|Out-Null}catch{$caught=$_.Exception.Message -eq 'reference_arguments_invalid'}
    Check $caught 'invalid_arguments_accepted'
    'PASS shared desktop process: 7 scenarios'
} finally {
    $absolute=[IO.Path]::GetFullPath($root)
    $temporary=[IO.Path]::GetFullPath([IO.Path]::GetTempPath())
    if(-not $absolute.StartsWith($temporary,[StringComparison]::OrdinalIgnoreCase)){throw 'fixture_cleanup_outside_temp'}
    Remove-Item -LiteralPath $absolute -Recurse -Force
}
