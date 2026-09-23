; Issue #10 / #40: self-contained installer for the hosted, single-session trial.
#ifndef PayloadDir
  #error PayloadDir is required
#endif
#ifndef OutputDir
  #error OutputDir is required
#endif
#ifndef ChineseMessages
  #error ChineseMessages is required
#endif
#ifndef AppVersion
  #error AppVersion is required
#endif
#ifndef GuideFile
  #error GuideFile is required
#endif

[Setup]
AppId=CaishuiAnalysisHostedPreview
AppName=财税分析工具（账号试用版）
AppVersion={#AppVersion}
AppVerName=财税分析工具 账号试用版 {#AppVersion}
AppPublisher=Caishui Analysis
DefaultDirName={localappdata}\Programs\CaishuiAnalysisHostedPreview
DefaultGroupName=财税分析工具（账号试用版）
PrivilegesRequired=lowest
ArchitecturesAllowed=x64os
MinVersion=10.0
UsePreviousAppDir=no
DisableDirPage=yes
DisableProgramGroupPage=yes
OutputDir={#OutputDir}
OutputBaseFilename=CaishuiAnalysis-Hosted-Preview-20260923-Setup
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
UninstallDisplayIcon={app}\program\caishui-ui-shell.exe
VersionInfoVersion={#AppVersion}
VersionInfoDescription=财税分析工具账号试用版安装程序
CloseApplications=yes
RestartApplications=no
SetupLogging=yes

[Languages]
Name: "zhcn"; MessagesFile: "{#ChineseMessages}"

[Files]
Source: "{#PayloadDir}\program\*"; DestDir: "{app}\program"; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "{#PayloadDir}\manifest.json"; DestDir: "{app}"; Flags: ignoreversion
Source: "{#PayloadDir}\samples\purchase.xlsx"; DestDir: "{app}\samples"; Flags: ignoreversion
Source: "{#PayloadDir}\samples\sales.xlsx"; DestDir: "{app}\samples"; Flags: ignoreversion
Source: "{#PayloadDir}\samples\synthetic-financial.xlsx"; DestDir: "{app}\samples"; Flags: ignoreversion
Source: "{#GuideFile}"; DestDir: "{app}"; DestName: "使用说明.txt"; Flags: ignoreversion

[Icons]
Name: "{autodesktop}\财税分析工具（账号试用版）"; Filename: "{app}\program\caishui-ui-shell.exe"; WorkingDir: "{app}\program"
Name: "{group}\财税分析工具（账号试用版）"; Filename: "{app}\program\caishui-ui-shell.exe"; WorkingDir: "{app}\program"
Name: "{group}\使用说明"; Filename: "{app}\使用说明.txt"
Name: "{group}\卸载账号试用版"; Filename: "{uninstallexe}"

[Run]
Filename: "{app}\program\caishui-ui-shell.exe"; Description: "启动财税分析工具"; WorkingDir: "{app}\program"; Flags: nowait postinstall skipifsilent unchecked
