; Issue #10: isolated phase-A rehearsal, not the production/server-connected release.
#ifndef PayloadDir
  #error PayloadDir is required
#endif
#ifndef OutputDir
  #error OutputDir is required
#endif
#ifndef ChineseMessages
  #error ChineseMessages is required
#endif
[Setup]
AppId=CaishuiAnalysisUpdateRehearsal
AppName=财税分析工具（自动更新验证版）
AppVersion=0.2.0.914
AppPublisher=Caishui Analysis
DefaultDirName={localappdata}\Programs\CaishuiAnalysisUpdateRehearsal
DefaultGroupName=财税分析工具（自动更新验证版）
PrivilegesRequired=lowest
ArchitecturesAllowed=x64os
MinVersion=10.0
UsePreviousAppDir=yes
DisableProgramGroupPage=yes
OutputDir={#OutputDir}
OutputBaseFilename=CaishuiAnalysis-AutoUpdate-Rehearsal-20260914-Setup
Compression=lzma2
SolidCompression=yes
CloseApplications=yes
RestartApplications=no
UninstallDisplayIcon={app}\Launcher.exe
[Languages]
Name: chinesesimp; MessagesFile: "{#ChineseMessages}"
[Files]
Source: "{#PayloadDir}\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs; Excludes: "state\current.json"
Source: "{#PayloadDir}\state\current.json"; DestDir: "{app}\state"; Flags: onlyifdoesntexist uninsneveruninstall
[Icons]
Name: "{autodesktop}\财税分析工具（自动更新验证版）"; Filename: "{app}\Launcher.exe"; WorkingDir: "{app}"
Name: "{group}\财税分析工具（自动更新验证版）"; Filename: "{app}\Launcher.exe"; WorkingDir: "{app}"
[UninstallRun]
Filename: "{app}\Launcher.exe"; Parameters: "uninstall"; Flags: runhidden waituntilterminated; RunOnceId: "RemoveVerifiedVersions"
[UninstallDelete]
Type: files; Name: "{app}\state\current.json"
Type: files; Name: "{app}\state\current.tmp"
Type: files; Name: "{app}\state\operation.lock"
Type: files; Name: "{app}\state\running.lock"
Type: files; Name: "{app}\state\launcher.lock"
Type: dirifempty; Name: "{app}\state"
Type: dirifempty; Name: "{app}"
[Code]
function InitializeUninstall(): Boolean;
var
  ResultCode: Integer;
begin
  Result := Exec(ExpandConstant('{app}\Launcher.exe'), 'can-uninstall', '', SW_HIDE, ewWaitUntilTerminated, ResultCode) and (ResultCode = 0);
  if not Result then
    MsgBox('请先关闭财税分析工具，等待更新任务结束后再卸载。', mbInformation, MB_OK);
end;
