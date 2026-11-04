; Issue121: per-user offline installer. Generated includes contain only verified files.
Unicode true
RequestExecutionLevel user
!include "MUI2.nsh"
!include "LogicLib.nsh"
!include "x64.nsh"
!include "WinVer.nsh"
!ifndef IncludeDir
  !error "IncludeDir is required"
!endif
!ifndef InstallerOutput
  !error "InstallerOutput is required"
!endif
Name "财税专家（统一测试版）"
OutFile "${InstallerOutput}"
InstallDir "$LOCALAPPDATA\Programs\CaishuiUnifiedTest\0.4.2.1104"
SetCompressor /SOLID lzma
SetCompressorDictSize 32
ShowInstDetails show
ShowUninstDetails show
VIProductVersion "0.4.2.1104"
VIAddVersionKey /LANG=2052 "ProductName" "财税专家统一测试版"
VIAddVersionKey /LANG=2052 "FileDescription" "完整离线安装程序"
VIAddVersionKey /LANG=2052 "FileVersion" "0.4.2.1104"
VIAddVersionKey /LANG=2052 "LegalCopyright" "Caishui Analysis 2026"
!define APPKEY "Software\Microsoft\Windows\CurrentVersion\Uninstall\CaishuiUnifiedTest0421104"
!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_LANGUAGE "SimpChinese"

Function .onInit
  SetShellVarContext current
  ${IfNot} ${RunningX64}
    MessageBox MB_ICONSTOP "本测试版需要64位Windows 10或Windows 11。"
    SetErrorLevel 10
    Quit
  ${EndIf}
  ${IfNot} ${AtLeastWin10}
    MessageBox MB_ICONSTOP "本测试版需要Windows 10或Windows 11。"
    SetErrorLevel 10
    Quit
  ${EndIf}
  ReadRegStr $0 HKCU "${APPKEY}" "UninstallString"
  ${If} $0 != ""
    MessageBox MB_ICONSTOP "本版本已安装，请先卸载此测试版或直接使用已有入口。"
    SetErrorLevel 11
    Quit
  ${EndIf}
FunctionEnd

Section "统一运行环境" Main
  ; Never overlay an existing product or a user's populated directory.
  IfFileExists "$INSTDIR\*.*" 0 empty
    MessageBox MB_ICONSTOP "请选择空目录。现有文件没有被修改。"
    SetErrorLevel 12
    Abort
  empty:
  SetOverwrite off
  !include "${IncludeDir}\payload-files.nsh"
  WriteUninstaller "$INSTDIR\卸载测试版.exe"
  CreateShortcut "$DESKTOP\财税专家（统一测试版）.lnk" "$INSTDIR\program\caishui-ui-shell.exe" "" "$INSTDIR\program\caishui-ui-shell.exe"
  CreateDirectory "$SMPROGRAMS\财税专家（统一测试版）"
  CreateShortcut "$SMPROGRAMS\财税专家（统一测试版）\启动.lnk" "$INSTDIR\program\caishui-ui-shell.exe"
  CreateShortcut "$SMPROGRAMS\财税专家（统一测试版）\测试说明.lnk" "$INSTDIR\测试说明.txt"
  CreateShortcut "$SMPROGRAMS\财税专家（统一测试版）\卸载.lnk" "$INSTDIR\卸载测试版.exe"
  WriteRegStr HKCU "${APPKEY}" "DisplayName" "财税专家（统一测试版）"
  WriteRegStr HKCU "${APPKEY}" "DisplayVersion" "0.4.2.1104"
  WriteRegStr HKCU "${APPKEY}" "InstallLocation" "$INSTDIR"
  WriteRegStr HKCU "${APPKEY}" "UninstallString" '$\"$INSTDIR\卸载测试版.exe$\"'
  WriteRegDWORD HKCU "${APPKEY}" "NoModify" 1
  WriteRegDWORD HKCU "${APPKEY}" "NoRepair" 1
SectionEnd

Section "Uninstall"
  SetShellVarContext current
  !include "${IncludeDir}\payload-remove.nsh"
  Delete "$INSTDIR\卸载测试版.exe"
  RMDir "$INSTDIR"
  Delete "$DESKTOP\财税专家（统一测试版）.lnk"
  Delete "$SMPROGRAMS\财税专家（统一测试版）\启动.lnk"
  Delete "$SMPROGRAMS\财税专家（统一测试版）\测试说明.lnk"
  Delete "$SMPROGRAMS\财税专家（统一测试版）\卸载.lnk"
  RMDir "$SMPROGRAMS\财税专家（统一测试版）"
  DeleteRegKey HKCU "${APPKEY}"
SectionEnd
