# 隔离操作的确定性脚本：默认 Plan 只验证并输出计划；显式 Apply 还要求管理员与交互输入 APPLY。
# 检查重解析点/路径重叠/账号身份后，按阶段记录新建对象和原 ACL；失败保留部分修改，不自动冒险回滚。
# 从JSONL生成计划；只有显式Apply才修改标准子账号、目标目录ACL与新客户端目录。
[CmdletBinding()]
param([ValidateSet('Plan','Apply')][string]$Operation='Plan',[Parameter(Mandatory=$true)][string]$Config,[string]$CredPath,[switch]$NonInteractive,[switch]$GuiConfirmed,[string]$ResultPath)
$ErrorActionPreference='Stop'
$code='config_invalid';$changed=0;$backup=$null;$created=[Collections.Generic.List[string]]::new();$stage='validation';$receipt=$null
. (Join-Path $PSScriptRoot 'L4_6_2-DesktopRuntime.ps1')
# 结果只包含原有计划/阶段元数据，供 GUI 在异步进程退出后读取。
function Write-IsolationResult($Value){
    $Value | Add-Member -NotePropertyName protocol -NotePropertyValue 1 -Force
    $Value | Add-Member -NotePropertyName ok -NotePropertyValue ($Value.code -in @('planned','applied')) -Force
    $json=$Value | ConvertTo-Json -Depth 8 -Compress
    if($script:resultWritable){[IO.File]::WriteAllText($ResultPath,$json,[Text.UTF8Encoding]::new($false))}
    Write-Output $json
}
function Fail([string]$reason){$script:code=$reason;throw $reason}
# GUI 参数只选择确认方式，不能凭命令行开关跳过人工确认。提权后的本进程显示原生确认框，
# 用户明确点“是”后才允许账号、ACL 或文件写入；取消与关窗均返回稳定的 cancelled。
function Confirm-GuiApply([string]$Account,[string]$Folder,[string]$Profile,[int]$Objects){
    if(-not ('CredLedgerIsolationConfirmation' -as [type])){
        Add-Type -TypeDefinition @'
using System;
using System.Runtime.InteropServices;
public static class CredLedgerIsolationConfirmation {
    [DllImport("user32.dll", CharSet=CharSet.Unicode, SetLastError=true)]
    public static extern int MessageBox(IntPtr hwnd, string text, string caption, uint type);
}
'@
    }
    $message="确认应用 CredLedger 隔离配置？ / Apply CredLedger isolation?`n`n账号 / Account: $Account`n凭证目录 / Credential folder: $Folder`nACL 对象 / ACL objects: $Objects`n新客户端资料 / New client profile: $Profile`n`n将更改 Windows 账号和文件权限。 / This changes a Windows account and file permissions."
    return [CredLedgerIsolationConfirmation]::MessageBox([IntPtr]::Zero,$message,'CredLedger - 确认隔离配置 / Confirm isolation setup',0x00000124) -eq 6
}
function Check-Path([string]$path){
    if(-not [IO.Path]::IsPathRooted($path) -or $path -notmatch '^[a-zA-Z]:[\\/]'){Fail 'absolute_local_paths_required'}
    $current=[IO.Path]::GetFullPath($path)
    while($current){
        if(Test-Path -LiteralPath $current){if((Get-Item -LiteralPath $current -Force).Attributes -band [IO.FileAttributes]::ReparsePoint){Fail 'reparse_point_unsupported'}}
        $current=[IO.Path]::GetDirectoryName($current)
    }
}
try {
    if($ResultPath){
        Check-Path $ResultPath
        if($ResultPath -match '["\r\n]' -or [IO.Path]::GetFullPath($ResultPath) -ieq [IO.Path]::GetFullPath($Config)){Fail 'result_path_invalid'}
        $script:resultWritable=$true
    }
    if($Operation -eq 'Apply' -and $NonInteractive){Fail 'interactive_confirmation_required'}
    if($GuiConfirmed -and ($Operation -ne 'Apply' -or -not $ResultPath)){Fail 'gui_confirmation_invalid'}
    Check-Path ([IO.Path]::GetFullPath($Config))
    $reader=Join-Path $PSScriptRoot '..\L3_3-Proxy\L4_3_2-GatewayConfig.mjs'
    $module=([uri]([IO.Path]::GetFullPath($reader))).AbsoluteUri
    $read='const m=await import(process.argv[1]);try{console.log(JSON.stringify(m.loadGatewayConfig(process.argv[2])))}catch{process.exit(2)}'
    $node=Join-Path $PSScriptRoot '..\..\node.exe';if(-not [IO.File]::Exists($node)){$node='node'}
    $options=& $node --input-type=module -e $read $module ([IO.Path]::GetFullPath($Config)) 2>$null | ConvertFrom-Json
    if($LASTEXITCODE -ne 0){throw 'config_invalid'}
    foreach($key in @('create_account','desktop_shortcut')){if($options.$key -isnot [bool]){Fail 'boolean_required'}}
    foreach($key in @('folder','project','editor','gateway_config')){
        $path=[string]$options.$key;if(-not $path){Fail 'paths_invalid'}
        if([IO.Path]::IsPathRooted($path) -and $path -notmatch '^[a-zA-Z]:[\\/]'){Fail 'absolute_local_paths_required'}
        if(-not [IO.Path]::IsPathRooted($path)){$path=Join-Path ([IO.Path]::GetDirectoryName([IO.Path]::GetFullPath($Config))) $path}
        $options.$key=[IO.Path]::GetFullPath($path);Check-Path ([string]$options.$key)
    }
    foreach($key in @('owner_desktop','owner_data')){
        if($options.$key){$ownerPath=[string]$options.$key;if([IO.Path]::IsPathRooted($ownerPath) -and $ownerPath -notmatch '^[a-zA-Z]:[\\/]'){Fail 'absolute_local_paths_required'};if(-not [IO.Path]::IsPathRooted($ownerPath)){$ownerPath=Join-Path ([IO.Path]::GetDirectoryName([IO.Path]::GetFullPath($Config))) $ownerPath};$options.$key=[IO.Path]::GetFullPath($ownerPath);Check-Path ([string]$options.$key)}
    }
    if($options.owner_sid -and $options.owner_sid -notmatch '^S-1-[0-9-]+$'){Fail 'owner_sid_invalid'}
    $code='account_invalid'
    if($options.account -notmatch '^[a-zA-Z][a-zA-Z0-9_.-]{0,19}$' -or $options.account.EndsWith('.')){throw 'account_invalid'}
    $folder=[IO.Path]::GetFullPath([string]$options.folder);$project=[IO.Path]::GetFullPath([string]$options.project)
    $ownerSid=if($options.owner_sid){[Security.Principal.SecurityIdentifier]::new([string]$options.owner_sid)}else{[Security.Principal.WindowsIdentity]::GetCurrent().User}
    # 无桌面目录的新账号也能预览计划；仅解析系统配置路径，不在预览时创建目录。
    $ownerDesktop=if($options.owner_desktop){[IO.Path]::GetFullPath([string]$options.owner_desktop)}else{[Environment]::GetFolderPath('DesktopDirectory','DoNotVerify')}
    $ownerData=if($options.owner_data){[IO.Path]::GetFullPath([string]$options.owner_data)}else{[Environment]::GetFolderPath('LocalApplicationData')}
    $source=if($options.credential_source){[string]$options.credential_source}else{'CredentialFolder'}
    if($source -notin @('CredentialFolder','Prompt')){Fail 'credential_source_invalid'}
    if($GuiConfirmed -and $source -ne 'CredentialFolder'){Fail 'gui_credential_source_unsupported'}
    $code='paths_invalid'
    if(-not [IO.Directory]::Exists($folder) -or -not [IO.File]::Exists((Join-Path $folder 'folder-contract.jsonl')) -or
        -not [IO.Directory]::Exists($project) -or -not [IO.File]::Exists([string]$options.editor) -or
        $folder -eq [IO.Path]::GetPathRoot($folder)){throw 'paths_invalid'}
    $trustedRoot=Join-Path $ownerData 'CredLedger\isolated-launchers'
    foreach($protected in @($folder,$ownerData,$ownerDesktop,$trustedRoot)){
        if($project -ieq $protected -or (Test-DesktopChild $protected $project)){Fail 'project_protected_overlap'}
    }
    if(Test-DesktopChild $project $trustedRoot){Fail 'project_protected_overlap'}
    # 不沿链接改动目录以外的对象，也不把客户端资料写进凭证目录。
    $profile=Join-Path $project ('.credledger-client-'+$options.account)
    if($profile.StartsWith($folder.TrimEnd('\')+'\',[StringComparison]::OrdinalIgnoreCase) -or
        $folder.StartsWith($profile.TrimEnd('\')+'\',[StringComparison]::OrdinalIgnoreCase) -or $profile -ieq $folder){Fail 'paths_overlap'}
    if(Test-Path -LiteralPath $profile){Fail 'profile_exists'}
    $items=[Collections.Generic.List[object]]::new();$pending=[Collections.Generic.Stack[string]]::new();$pending.Push($folder)
    while($pending.Count){
        $item=Get-Item -LiteralPath $pending.Pop() -Force
        if($item.Attributes -band [IO.FileAttributes]::ReparsePoint){Fail 'reparse_point_unsupported'}
        $items.Add($item)
        if($item.PSIsContainer){foreach($child in Get-ChildItem -LiteralPath $item.FullName -Force){$pending.Push($child.FullName)}}
    }
    $templates=Get-Content -LiteralPath (Join-Path $PSScriptRoot '..\L2-Common\assets\setup-guide.jsonl') -Encoding UTF8 | ForEach-Object { $_ | ConvertFrom-Json }
    $clients=@($templates | Where-Object { $_.kind -eq 'client' -and $_.id -eq $options.client })
    if($clients.Count -ne 1 -or $options.model -notmatch '^[a-zA-Z0-9._:/-]+$'){Fail 'client_invalid'}
    foreach($name in $clients[0].files.PSObject.Properties.Name){if($name -notmatch '^[a-zA-Z0-9_-]+\.(json|toml)$' -or $name -eq 'launch.json'){Fail 'client_path_invalid'}}
    $gateway=& $node $reader ([string]$options.gateway_config) --route ([string]$options.route_prefix) 2>$null | ConvertFrom-Json
    if($LASTEXITCODE -ne 0 -or -not $gateway.ok -or $gateway.route.prefix -notmatch '^/[a-zA-Z0-9_./-]+$' -or $gateway.route.prefix.Contains('..') -or $gateway.route.placeholder -notmatch '^[a-zA-Z0-9._~-]+$'){Fail 'gateway_invalid'}
    if([IO.Path]::GetFullPath($gateway.folder).TrimEnd('\') -ine $folder.TrimEnd('\')){Fail 'gateway_folder_mismatch'}
    $ai=[string]$options.ai_identity_id
    if($gateway.route.subject_id){if($ai -and $ai -cne $gateway.route.subject_id){Fail 'route_identity_mismatch'};$ai=[string]$gateway.route.subject_id}
    $record=@{folder=$folder;id=[string]$options.account_id;device=[string]$options.device_id;file=[string]$options.account_file;account=[string]$options.account;ai=$ai}
    $metadata=$null;$references=$null
    if($source -eq 'CredentialFolder'){
        if(-not $record.id -or -not $record.device -or -not $ai){Fail 'account_binding_required'}
        if(-not $CredPath){$CredPath=Join-Path $PSScriptRoot '..\..\..\cred.exe'}
        $CredPath=[IO.Path]::GetFullPath($CredPath);Check-Path $CredPath
        if(-not [IO.File]::Exists($CredPath)){Fail 'account_cli_missing'}
        $code='reference_prepare_failed';$references=Invoke-DesktopReferencePrepare $CredPath $folder $record.device $ai
        if(-not $references.ok){Fail ([string]$references.code)}
        $code='account_lookup_failed';$metadata=Invoke-DesktopAccount $CredPath $record
        if(-not $metadata.ok -and $metadata.code -ne 'account_record_missing'){Fail ([string]$metadata.code)}
        if(-not $metadata.ok -and -not $record.file){Fail 'account_file_required'}
    }
    $launcher=Join-Path $PSScriptRoot 'L4_6_3-IsolatedClient.ps1';if(-not [IO.File]::Exists($launcher)){Fail 'launcher_missing'}
    $shortcut=Join-Path $ownerDesktop ('CredLedger-'+$options.account+'-'+$options.client+'.lnk')
    if($options.desktop_shortcut -and (Test-Path -LiteralPath $shortcut)){Fail 'shortcut_exists'}
    $user=Get-LocalUser -Name $options.account -ErrorAction SilentlyContinue
    if($null -eq $user -and $options.create_account -ne $true){Fail 'account_missing'}
    if($null -ne $user){
        if(-not $user.Enabled){Fail 'account_disabled'}
        if($user.SID.Value -eq [Security.Principal.WindowsIdentity]::GetCurrent().User.Value -or $user.SID.Value -eq $ownerSid.Value){Fail 'account_is_current_user'}
        $admins=@(Get-LocalGroupMember -SID 'S-1-5-32-544')
        if(@($admins | Where-Object { $_.SID.Value -eq $user.SID.Value }).Count){Fail 'account_is_admin'}
        foreach($item in $items){if((Get-Acl -LiteralPath $item.FullName).GetOwner([Security.Principal.SecurityIdentifier]).Value -eq $user.SID.Value){Fail 'account_owns_target'}}
    }
    # Plan 在任何账号创建、密码读取/保存与 ACL 写入之前退出；计划中的 password_required 只是元数据事实。
    if($Operation -eq 'Plan'){
        $passwordAction=if($source -eq 'Prompt'){'prompt_on_start'}elseif($metadata.has_password){'reuse_stored'}elseif($null -eq $user){'generate_on_apply'}else{'existing_password_missing'}
        Write-IsolationResult ([pscustomobject]@{code='planned';account=$options.account;create_account=($null -eq $user);folder=$folder;acl_objects=$items.Count;profile=$profile;client=$options.client;desktop_shortcut=$options.desktop_shortcut;owner_sid=$ownerSid.Value;owner_desktop=$ownerDesktop;owner_data=$ownerData;credential_source=$source;account_id=$record.id;device_id=$record.device;ai_identity_id=$ai;references=$references;password_action=$passwordAction;password_required=($source -eq 'CredentialFolder' -and -not $metadata.has_password)})
        exit 0
    }
    # 在任何提权后的修改前确认运行组件齐全，避免账号和 ACL 已变更才发现分发包缺文件。
    $managedName='L4_6_3-ManagedWorkspace.ps1';$managedSource=Join-Path $PSScriptRoot $managedName
    $code='managed_runtime_missing';if(-not [IO.File]::Exists($managedSource)){Fail 'managed_runtime_missing'}
    $hostBin=if($CredPath){[IO.Path]::GetFullPath($CredPath)}else{[IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..\..\..\cred.exe'))}
    $hostSource=Join-Path (Split-Path -Path $hostBin -Parent) 'CredWorkspaceHost.exe'
    $code='managed_host_missing';if(-not [IO.File]::Exists($hostSource)){Fail 'managed_host_missing'}
    $code='administrator_required'
    if(-not ([Security.Principal.WindowsPrincipal][Security.Principal.WindowsIdentity]::GetCurrent()).IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)){throw 'administrator_required'}
    # 提权后仍以计划文件原拥有者为管理用户，不把入口写进管理员自己的桌面。
    $code='owner_invalid'
    if((Get-Acl -LiteralPath $Config).GetOwner([Security.Principal.SecurityIdentifier]).Value -ne $ownerSid.Value){Fail 'config_owner_mismatch'}
    $ownerProfile=if($ownerSid.Value -eq [Security.Principal.WindowsIdentity]::GetCurrent().User.Value){[Environment]::GetFolderPath('UserProfile')}else{[Environment]::ExpandEnvironmentVariables((Get-ItemProperty -LiteralPath ('Registry::HKEY_LOCAL_MACHINE\SOFTWARE\Microsoft\Windows NT\CurrentVersion\ProfileList\'+$ownerSid.Value) -Name ProfileImagePath).ProfileImagePath)}
    if(-not $ownerProfile -or -not (Test-DesktopChild $ownerData $ownerProfile) -or -not (Test-DesktopChild $ownerDesktop $ownerProfile)){Fail 'owner_paths_invalid'}
    Check-Path $ownerData;Check-Path $ownerDesktop
    $folderAcl=Get-Acl -LiteralPath $folder
    if($folderAcl.GetOwner([Security.Principal.SecurityIdentifier]).Value -notin @($ownerSid.Value,'S-1-5-18','S-1-5-32-544')){Fail 'credential_owner_invalid'}
    foreach($rule in $folderAcl.GetAccessRules($true,$true,[Security.Principal.SecurityIdentifier])){
        if($rule.AccessControlType -eq 'Allow' -and $rule.IdentityReference.Value -in @('S-1-1-0','S-1-5-11','S-1-5-32-545') -and ([int]$rule.FileSystemRights -band 0x000D0156)){Fail 'credential_folder_public_write'}
    }
    if($GuiConfirmed){
        $code='confirmation_failed'
        if(-not (Confirm-GuiApply $options.account $folder $profile $items.Count)){Fail 'cancelled'}
    } else {
        Write-Host ('Account: '+$options.account+'; create: '+($null -eq $user))
        Write-Host ('Deny credential-folder access: '+$folder+'; objects: '+$items.Count)
        Write-Host ('Create client profile: '+$profile+'; client: '+$options.client)
        Write-Host ('Desktop entry: '+$options.desktop_shortcut)
        if((Read-Host 'Type APPLY to apply this plan') -cne 'APPLY'){Fail 'cancelled'}
    }
    # 确认后立即创建阶段回执，后续每一步保存进度。该流程不是跨文件/账号事务，重试前应先检查已有回执。
    $receipt=([IO.Path]::GetFullPath($Config))+'.apply-'+[guid]::NewGuid().ToString('N')+'.json'
    function Save-Receipt {param([string]$State) [IO.File]::WriteAllText($receipt,(@{stage=$State;created_objects=@($created);changed_objects=$script:changed;acl_backup=$script:backup;account=$options.account} | ConvertTo-Json -Depth 6),[Text.UTF8Encoding]::new($false))}
    Save-Receipt 'confirmed'
    if($source -eq 'CredentialFolder'){
        $stage='reference_preparation';$code='reference_prepare_failed'
        $prepared=Invoke-DesktopReferencePrepare $CredPath $folder $record.device $ai -Apply
        if(-not $prepared.ok){Fail ([string]$prepared.code)}
        foreach($entry in @($prepared.created)){$created.Add('reference:'+$entry)}
        $changed+=@($prepared.created).Count;Save-Receipt 'references_prepared'
        $code='account_lookup_failed';$metadata=Invoke-DesktopAccount $CredPath $record
        if(-not $metadata.ok -and $metadata.code -ne 'account_record_missing'){Fail ([string]$metadata.code)}
    }
    $password=$null
    try {
        if($source -eq 'CredentialFolder'){
            $stage='account_password';$code='account_password_failed'
            if($metadata.has_password){$secret=Invoke-DesktopAccount $CredPath $record 'Read';if(-not $secret.ok){Fail ([string]$secret.code)};$password=Convert-DesktopPassword ([string]$secret.password);$secret.password=$null}
            elseif($GuiConfirmed){
                # 既有 Windows 账号不可由 GUI 猜测或重设密码；只为本次新建的账号生成口令。
                if($null -ne $user){Fail 'account_password_missing'}
                $password=New-DesktopPassword
            } else {$password=Read-Host 'Dedicated Windows account password (saved in protected credential folder)' -AsSecureString;$stored=Invoke-DesktopAccount $CredPath $record 'Store' $password;if(-not $stored.ok){Fail ([string]$stored.code)};if(-not $metadata.ok){$created.Add('record:'+$stored.file+'#'+$record.id)};$changed++;Save-Receipt 'account_password_saved'}
        }
        if($null -eq $user){
            $stage='account_creation';$code='account_creation_failed'
            if($null -eq $password){$password=if($GuiConfirmed){New-DesktopPassword}else{Read-Host 'New standard account password' -AsSecureString}}
            $user=New-LocalUser -Name $options.account -Password $password -Description 'CredLedger isolated AI client';$created.Add('account:'+ $user.SID.Value);$changed++;Save-Receipt 'account_created'
            # 只为本次新建账号确保标准 Users 身份；已存在账号的组成员身份保持原样。
            $stage='account_group';$code='account_group_failed'
            $usersGroup=Get-LocalGroup -SID 'S-1-5-32-545';Add-LocalGroupMember -Group $usersGroup -Member $user
            $changed++;Save-Receipt 'account_standard_group_added'
        }
        if($GuiConfirmed -and $source -eq 'CredentialFolder' -and -not $metadata.has_password){
            # OS 账号创建成功后再写凭证记录；失败保留账号与回执供人工检查，绝不静默重置既有账号。
            $stage='account_password';$code='account_password_failed'
            $stored=Invoke-DesktopAccount $CredPath $record 'Store' $password
            if(-not $stored.ok){Fail ([string]$stored.code)}
            if(-not $metadata.ok){$created.Add('record:'+$stored.file+'#'+$record.id)}
            $changed++;Save-Receipt 'account_password_saved'
        }
    } finally {if($null -ne $password){$password.Dispose()};$secret=$null}
    $code='profile_exists';if(Test-Path -LiteralPath $profile){throw 'profile_exists'}
    # 写入账号可能新建JSONL；重新取树，确保新文件也进入SDDL备份与拒绝规则。
    $items.Clear();$pending.Push($folder)
    while($pending.Count){$item=Get-Item -LiteralPath $pending.Pop() -Force;if($item.Attributes -band [IO.FileAttributes]::ReparsePoint){Fail 'reparse_point_unsupported'};$items.Add($item);if($item.PSIsContainer){foreach($child in Get-ChildItem -LiteralPath $item.FullName -Force){$pending.Push($child.FullName)}}}
    $backup=([IO.Path]::GetFullPath($Config))+'.acl-'+[guid]::NewGuid().ToString('N')+'.jsonl'
    # 保存原SDDL供人工恢复；不删除其他用户权限，增加指定标准子账号的拒绝规则。
    @($items | ForEach-Object { @{path=$_.FullName;sddl=(Get-Acl -LiteralPath $_.FullName).Sddl} | ConvertTo-Json -Compress })+(@{path=$project;sddl=(Get-Acl -LiteralPath $project).Sddl} | ConvertTo-Json -Compress) | Set-Content -LiteralPath $backup -Encoding UTF8
    Save-Receipt 'acl_backed_up';$stage='credential_acl'
    $code='acl_apply_failed'
    foreach($item in $items){
        $acl=Get-Acl -LiteralPath $item.FullName
        if($item.PSIsContainer){$rule=[Security.AccessControl.FileSystemAccessRule]::new($user.SID,'FullControl','ContainerInherit,ObjectInherit','None','Deny')}
        else {$rule=[Security.AccessControl.FileSystemAccessRule]::new($user.SID,'FullControl','Deny')}
        $acl.AddAccessRule($rule);Set-Acl -LiteralPath $item.FullName -AclObject $acl;$changed++
    }
    Save-Receipt 'credential_acl_applied'
    $stage='client_generation';$code='client_generation_failed';[IO.Directory]::CreateDirectory($profile) | Out-Null;$created.Add('directory:'+$profile);Save-Receipt 'profile_created'
    $client=$clients[0];$base='http://'+$gateway.listen+$gateway.route.prefix
    $values=@{BASE_URL=$base;TOKEN=$gateway.route.placeholder;MODEL=[string]$options.model;PROFILE=$profile.Replace('\','/');PROJECT=$project;EDITOR=[string]$options.editor}
    function Expand-Value($value){
        if($value -is [string]){foreach($key in $values.Keys){$value=$value.Replace('@'+$key+'@',$values[$key])};return $value}
        if($value -is [array]){return ,@($value | ForEach-Object { Expand-Value $_ })}
        if($value -is [pscustomobject]){$out=[ordered]@{};foreach($property in $value.PSObject.Properties){$out[(Expand-Value $property.Name)]=Expand-Value $property.Value};return $out}
        return $value
    }
    $clientFiles=Expand-Value $client.files
    foreach($entry in $clientFiles.GetEnumerator()){
        if([IO.Path]::GetFileName($entry.Key) -ne $entry.Key){throw 'client_path_invalid'}
        $path=Join-Path $profile $entry.Key;$bytes=if($entry.Value -is [string]){$entry.Value}else{$entry.Value | ConvertTo-Json -Depth 12}
        [IO.File]::WriteAllText($path,$bytes,[Text.UTF8Encoding]::new($false))
        $created.Add('file:'+$path)
    }
    $launch=@{editor=[string]$options.editor;project=$project;environment=(Expand-Value $client.environment);profile=$profile;account=$options.account;sid=$user.SID.Value}
    $launch | ConvertTo-Json -Depth 8 | Set-Content -LiteralPath (Join-Path $profile 'launch.json') -Encoding UTF8
    $created.Add('file:'+(Join-Path $profile 'launch.json'));Save-Receipt 'client_files_created'
    # 受限账号能编辑客户端资料，但不能修改主管理器启动时执行的脚本。
    $code='launcher_install_failed'
    $trusted=Join-Path $trustedRoot ([guid]::NewGuid().ToString('N'))
    Check-Path $trusted
    [IO.Directory]::CreateDirectory($trusted) | Out-Null
    $created.Add('directory:'+$trusted);Save-Receipt 'launcher_directory_created'
    # 管理侧启动脚本/CLI 放入受保护目录，受限账号只读执行；与允许客户端修改的 profile/project 明确分开。
    $trustedAcl=[Security.AccessControl.DirectorySecurity]::new();$trustedAcl.SetAccessRuleProtection($true,$false)
    foreach($sid in @($ownerSid,[Security.Principal.SecurityIdentifier]::new('S-1-5-18'),[Security.Principal.SecurityIdentifier]::new('S-1-5-32-544'))){
        $trustedAcl.AddAccessRule([Security.AccessControl.FileSystemAccessRule]::new($sid,'FullControl','ContainerInherit,ObjectInherit','None','Allow'))
    }
    $trustedAcl.AddAccessRule([Security.AccessControl.FileSystemAccessRule]::new($user.SID,'ReadAndExecute','ContainerInherit,ObjectInherit','None','Allow'))
    Set-Acl -LiteralPath $trusted -AclObject $trustedAcl
    $trustedLauncher=Join-Path $trusted 'Start-Client.ps1';Copy-Item -LiteralPath $launcher -Destination $trustedLauncher
    $created.Add('file:'+$trustedLauncher)
    $runtimeName='L4_6_3-WorkspaceRuntime.ps1'
    Copy-Item -LiteralPath (Join-Path $PSScriptRoot $runtimeName) -Destination (Join-Path $trusted $runtimeName)
    $created.Add('file:'+(Join-Path $trusted $runtimeName))
    Copy-Item -LiteralPath $managedSource -Destination (Join-Path $trusted $managedName)
    $created.Add('file:'+(Join-Path $trusted $managedName))
    $trustedHost=Join-Path $trusted 'CredWorkspaceHost.exe'
    Copy-Item -LiteralPath $hostSource -Destination $trustedHost
    $created.Add('file:'+$trustedHost)
    Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'L4_6_2-DesktopRuntime.ps1') -Destination (Join-Path $trusted 'L4_6_2-DesktopRuntime.ps1')
    $created.Add('file:'+(Join-Path $trusted 'L4_6_2-DesktopRuntime.ps1'))
    $trustedCred=$null
    if($source -eq 'CredentialFolder'){$trustedCred=Join-Path $trusted 'cred.exe';Copy-Item -LiteralPath $CredPath -Destination $trustedCred;$created.Add('file:'+$trustedCred)}
    $manifest=Join-Path $trusted 'manager.json';@{runtime_protocol=2;profile=$profile;account=$options.account;sid=$user.SID.Value;owner_sid=$ownerSid.Value;owner_desktop=$ownerDesktop;desktop_shortcut=[bool]$options.desktop_shortcut;shortcut=$shortcut;credential_source=$source;cred=$trustedCred;record=$record} | ConvertTo-Json -Depth 6 | Set-Content -LiteralPath $manifest -Encoding UTF8
    $created.Add('file:'+$manifest);Save-Receipt 'launcher_installed'
    # 管理侧脚本与CLI先复制到受保护目录，再给执行账号项目写权限。
    $projectAcl=Get-Acl -LiteralPath $project;$projectAcl.AddAccessRule([Security.AccessControl.FileSystemAccessRule]::new($user.SID,'Modify','ContainerInherit,ObjectInherit','None','Allow'));Set-Acl -LiteralPath $project -AclObject $projectAcl;$changed++;Save-Receipt 'project_acl_applied'
    $acl=Get-Acl -LiteralPath $profile;$rule=[Security.AccessControl.FileSystemAccessRule]::new($user.SID,'Modify','ContainerInherit,ObjectInherit','None','Allow');$acl.AddAccessRule($rule);Set-Acl -LiteralPath $profile -AclObject $acl
    # 快捷方式的用户选择写入 manager 清单；首次成功打开窗口后由运行时创建，Apply 不提前生成。
    Save-Receipt 'applied'
    Write-IsolationResult ([pscustomobject]@{code='applied';changed_objects=$changed;profile=$profile;launcher=$trustedLauncher;manifest=$manifest;account=$options.account;account_sid=$user.SID.Value;desktop_shortcut=[bool]$options.desktop_shortcut;shortcut=$shortcut;acl_backup=$backup;receipt=$receipt})
} catch {
    if($receipt -and (Get-Command Save-Receipt -ErrorAction SilentlyContinue)){Save-Receipt ('failed:'+ $stage)}
    $note=if($changed -gt 0){'Partial changes are retained; inspect the receipt and ACL backup before retrying'}else{'No account, ACL, or profile changes were applied'}
    Write-IsolationResult ([pscustomobject]@{code=$code;stage=$stage;changed_objects=$changed;created_objects=@($created);acl_backup=$backup;receipt=$receipt;note=$note});exit 2
}
finally {if($Operation -eq 'Apply' -and -not $NonInteractive -and -not $GuiConfirmed){Read-Host 'Press Enter to close' | Out-Null}}
