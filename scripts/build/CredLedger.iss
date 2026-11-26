; Inno 安装定义：只复制经外部审查的 PayloadDir，创建本用户入口，保留用户业务工作区。
; 编译前要求显式载荷／输出目录；PrivilegesRequired=lowest 不替用户创建隔离账号或应用 ACL。
; [Code] 的安装后步骤仅清理“与新模板字节一致”的旧模板，不是业务数据迁移器。
#ifndef PayloadDir
  #error PayloadDir must point to the staged Release distribution
#endif
#ifndef OutputDir
  #error OutputDir must point to the installer output directory
#endif
#ifndef ReleaseVersion
  #error ReleaseVersion must come from scripts/build/version.json
#endif
#ifndef WindowsVersion
  #error WindowsVersion must come from scripts/build/version.json
#endif

; 安装只管理产品文件；用户选择的工作区由应用生成，卸载保留。
[Setup]
AppId={{8741C140-52A2-4B96-8CBC-E864A5930B8C}
AppName=CredLedger
AppVersion={#WindowsVersion}
AppVerName=CredLedger {#ReleaseVersion}
VersionInfoVersion={#WindowsVersion}
VersionInfoTextVersion={#ReleaseVersion}
DefaultDirName={localappdata}\Programs\CredLedger
DefaultGroupName=CredLedger
PrivilegesRequired=lowest
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
OutputDir={#OutputDir}
OutputBaseFilename=CredLedger-{#ReleaseVersion}-windows-x64-setup
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
UninstallDisplayIcon={app}\CredLedger.exe
CloseApplications=yes
RestartApplications=no
DisableProgramGroupPage=yes

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "desktopicon"; Description: "Create a desktop shortcut"

; 递归复制整份暂存目录；内容是否完整和无本机秘密由打包阶段负责，本定义没有额外白名单扫描。
[Files]
Source: "{#PayloadDir}\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{userprograms}\CredLedger"; Filename: "{app}\CredLedger.exe"; WorkingDir: "{app}"
Name: "{userdesktop}\CredLedger"; Filename: "{app}\CredLedger.exe"; WorkingDir: "{app}"; Tasks: desktopicon

; 不在安装完成时自动运行，更不默认启用代理或登录启动。

[Code]
// 只响应安装后阶段：先比较旧／新模板摘要再删除旧副本，RemoveDir 仅能移除空目录。
// 人工修改文件和额外内容会留下；删除／目录移除失败不在此升级为安装失败。
procedure CurStepChanged(CurStep: TSetupStep);
var
  Features: TArrayOfString;
  Files: TArrayOfString;
  FeatureIndex, FileIndex: Integer;
  OldPath, TemplatePath, OldDirectory: String;
  Found: TFindRec;
begin
  if CurStep <> ssPostInstall then Exit;
  Features := ['permissions_management', 'credential_proxy', 'git_assistant'];
  Files := ['folder-contract.jsonl', 'definition.jsonl', 'proxy.jsonl', 'helpers.jsonl'];
  { 只清除与新模板逐字节相同的旧安装模板，人工修改与业务文件一律保留。 }
  for FeatureIndex := 0 to GetArrayLength(Features) - 1 do begin
    OldDirectory := ExpandConstant('{app}\workspaces\') + Features[FeatureIndex];
    for FileIndex := 0 to GetArrayLength(Files) - 1 do begin
      OldPath := OldDirectory + '\' + Files[FileIndex];
      TemplatePath := ExpandConstant('{app}\templates\workspaces\') + Features[FeatureIndex] + '\' + Files[FileIndex];
      if FileExists(OldPath) and FileExists(TemplatePath) then
        if GetSHA256OfFile(OldPath) = GetSHA256OfFile(TemplatePath) then DeleteFile(OldPath);
    end;
    RemoveDir(OldDirectory);
  end;
  RemoveDir(ExpandConstant('{app}\workspaces'));
  OldDirectory := ExpandConstant('{app}\examples\creds-demo');
  // FindFirst 成功后由 finally 保证 FindClose；目录项过滤后才尝试逐个模板比较。
  if FindFirst(OldDirectory + '\*', Found) then begin
    try
      repeat
        if Found.Attributes and FILE_ATTRIBUTE_DIRECTORY = 0 then begin
          OldPath := OldDirectory + '\' + Found.Name;
          TemplatePath := ExpandConstant('{app}\templates\demo\') + Found.Name;
          if FileExists(TemplatePath) then
            if GetSHA256OfFile(OldPath) = GetSHA256OfFile(TemplatePath) then DeleteFile(OldPath);
        end;
      until not FindNext(Found);
    finally
      FindClose(Found);
    end;
  end;
  RemoveDir(OldDirectory);
  RemoveDir(ExpandConstant('{app}\examples'));
end;
