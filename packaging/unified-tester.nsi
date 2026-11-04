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
    MessageBox MB_ICONSTOP "本测试版需要64位Windows 10或Windows 11。" /SD IDOK
    SetErrorLevel 10
    Quit
  ${EndIf}
  ${IfNot} ${AtLeastWin10}
    MessageBox MB_ICONSTOP "本测试版需要Windows 10或Windows 11。" /SD IDOK
    SetErrorLevel 10
    Quit
  ${EndIf}
  ReadRegStr $0 HKCU "${APPKEY}" "UninstallString"
  ${If} $0 != ""
    MessageBox MB_ICONSTOP "本版本已安装，请先卸载此测试版或直接使用已有入口。" /SD IDOK
    SetErrorLevel 11
    Quit
  ${EndIf}
FunctionEnd

Function un.onInit
  SetShellVarContext current
  ReadRegStr $0 HKCU "${APPKEY}" "InstallLocation"
  ${If} $0 != $INSTDIR
    MessageBox MB_ICONSTOP "卸载位置与本版本登记不一致，未删除文件。" /SD IDOK
    SetErrorLevel 13
    Quit
  ${EndIf}
  ; Opening for write without writing detects a running image before any deletion.
  IfFileExists "$INSTDIR\program\caishui-ui-shell.exe" 0 unlocked
  System::Call 'kernel32::CreateFileW(w "$INSTDIR\program\caishui-ui-shell.exe", i 0x40000000, i 7, p 0, i 3, i 0, p 0) p.r0'
  ${If} $0 == -1
    MessageBox MB_ICONSTOP "请先关闭本版本软件，再运行卸载。文件和卸载入口均已保留。" /SD IDOK
    SetErrorLevel 14
    Quit
  ${EndIf}
  System::Call 'kernel32::CloseHandle(p r0)'
  unlocked:
FunctionEnd

Section "统一运行环境" Main
  StrLen $0 $INSTDIR
  ${If} $0 > ${MaxInstallDirLength}
    MessageBox MB_ICONSTOP "安装路径过长，请选择较短的目录，例如 D:\CaishuiTest。未修改该目录。" /SD IDOK
    SetErrorLevel 17
    Abort
  ${EndIf}
  ; Never overlay an existing product or a user's populated directory.
  IfFileExists "$INSTDIR\*.*" 0 empty
    MessageBox MB_ICONSTOP "请选择空目录。现有文件没有被修改。" /SD IDOK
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
  StrCpy $R9 "0"
  !include "${IncludeDir}\payload-remove.nsh"
  ${If} $R9 != "0"
    MessageBox MB_ICONSTOP "部分文件仍被占用或无法删除。卸载入口已保留，请关闭相关程序后重试。" /SD IDOK
    SetErrorLevel 15
    Abort
  ${EndIf}
  Delete "$INSTDIR\卸载测试版.exe"
  RMDir "$INSTDIR"
  Delete "$DESKTOP\财税专家（统一测试版）.lnk"
  Delete "$SMPROGRAMS\财税专家（统一测试版）\启动.lnk"
  Delete "$SMPROGRAMS\财税专家（统一测试版）\测试说明.lnk"
  Delete "$SMPROGRAMS\财税专家（统一测试版）\卸载.lnk"
  RMDir "$SMPROGRAMS\财税专家（统一测试版）"
  DeleteRegKey HKCU "${APPKEY}"
SectionEnd
