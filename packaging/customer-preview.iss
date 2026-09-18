; Issue #10. Build from an allowlisted payload produced by stage-preview-package.py.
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
AppId=CaishuiAnalysisCustomerPreview
AppName=财税分析工具（客户验证版）
AppVersion=0.1.1.914
AppVerName=财税分析工具 客户修复版 2026.09.14
AppPublisher=Caishui Analysis
DefaultDirName={localappdata}\Programs\CaishuiAnalysisPreview
DefaultGroupName=财税分析工具（客户验证版）
PrivilegesRequired=lowest
ArchitecturesAllowed=x64os
MinVersion=10.0
UsePreviousAppDir=yes
UsePreviousTasks=no
DisableProgramGroupPage=yes
OutputDir={#OutputDir}
OutputBaseFilename=CaishuiAnalysis-Preview-20260914-Fix1-Setup
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
UninstallDisplayIcon={app}\caishui-ui-shell.exe
VersionInfoVersion=0.1.1.914
VersionInfoDescription=财税分析工具客户验证版安装程序
CloseApplications=yes
RestartApplications=no
SetupLogging=yes

[Languages]
Name: "zhcn"; MessagesFile: "{#ChineseMessages}"

[Files]
Source: "{#PayloadDir}\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[INI]
Filename: "{app}\legacy-ppt.ini"; Section: "runtime"; Key: "pythonPath"; String: "runtime/python/python.exe"; Flags: uninsdeleteentry
Filename: "{app}\legacy-ppt.ini"; Section: "runtime"; Key: "templateDirectory"; String: "templates/ppt"; Flags: uninsdeleteentry
Filename: "{app}\legacy-ppt.ini"; Section: "themes"; Key: "financial"; String: "color"; Flags: uninsdeleteentry
Filename: "{app}\legacy-ppt.ini"; Section: "themes"; Key: "tax"; String: "color"; Flags: uninsdeleteentry

[Icons]
Name: "{autodesktop}\财税分析工具（客户验证版）"; Filename: "{app}\caishui-ui-shell.exe"; WorkingDir: "{app}"
Name: "{group}\财税分析工具（客户验证版）"; Filename: "{app}\caishui-ui-shell.exe"; WorkingDir: "{app}"
Name: "{group}\使用说明"; Filename: "{app}\使用说明.txt"
Name: "{group}\卸载客户验证版"; Filename: "{uninstallexe}"

[Run]
Filename: "{app}\caishui-ui-shell.exe"; Description: "启动财税分析工具"; Flags: nowait postinstall skipifsilent unchecked

[UninstallDelete]
Type: files; Name: "{app}\legacy-ppt.ini"
Type: filesandordirs; Name: "{app}\syylog"
Type: filesandordirs; Name: "{app}\runtime\python\Lib\site-packages\__pycache__"
Type: dirifempty; Name: "{app}"
