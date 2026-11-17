; Issue121: per-user offline installer. Generated includes contain only verified files.
Unicode true
RequestExecutionLevel user
!include "MUI2.nsh"
!include "LogicLib.nsh"
!include "x64.nsh"
!include "WinVer.nsh"
!include "WordFunc.nsh"
!ifndef AppVersion
  !error "AppVersion must come from the product release configuration"
!endif
!ifndef ProductId
  !define ProductId "CaishuiExpertTest"
!endif
!ifndef AppName
  !define AppName "税参谋2.0"
!endif
!ifndef AppChannel
  !define AppChannel "test"
!endif
!if "${AppChannel}" == "stable"
  !define AppEdition ""
!else
  !define AppEdition "（测试版）"
!endif
!ifndef IncludeDir
  !error "IncludeDir is required"
!endif
!ifndef InstallerOutput
  !error "InstallerOutput is required"
!endif
Name "${AppName}${AppEdition}"
OutFile "${InstallerOutput}"
InstallDir "$LOCALAPPDATA\Programs\Caishui\Test\${AppVersion}"
SetCompressor /SOLID lzma
SetCompressorDictSize 32
ShowInstDetails show
ShowUninstDetails show
VIProductVersion "${AppVersion}"
VIAddVersionKey /LANG=2052 "ProductName" "${AppName}${AppEdition}"
VIAddVersionKey /LANG=2052 "FileDescription" "完整离线安装程序"
VIAddVersionKey /LANG=2052 "FileVersion" "${AppVersion}"
VIAddVersionKey /LANG=2052 "LegalCopyright" "Caishui Analysis 2026"
!define APPKEY "Software\Microsoft\Windows\CurrentVersion\Uninstall\${ProductId}-${AppVersion}"
!define APPSTATE "Software\CaishuiAnalysis\Desktop\${ProductId}"
Var PreviousLocation
Var PreviousVersion
!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES
!define MUI_FINISHPAGE_RUN "$INSTDIR\税参谋2.0.exe"
!define MUI_FINISHPAGE_RUN_TEXT "运行${AppName}"
!insertmacro MUI_PAGE_FINISH
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_LANGUAGE "SimpChinese"

Function .onInit
  SetShellVarContext current
  ${IfNot} ${RunningX64}
    MessageBox MB_ICONSTOP "本程序需要64位Windows 10或Windows 11。" /SD IDOK
    SetErrorLevel 10
    Quit
  ${EndIf}
  ReadRegStr $PreviousLocation HKCU "${APPSTATE}" "InstallLocation"
  ReadRegStr $PreviousVersion HKCU "${APPSTATE}" "DisplayVersion"
  !if "${ProductId}" == "CaishuiExpertTest"
    ${If} $PreviousLocation == ""
      ReadRegStr $PreviousLocation HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\CaishuiUnifiedTest0421104" "InstallLocation"
      ${If} $PreviousLocation != ""
        StrCpy $PreviousVersion "0.4.2.1104"
      ${EndIf}
    ${EndIf}
  !endif
  ${If} $PreviousVersion != ""
    ${VersionCompare} "$PreviousVersion" "${AppVersion}" $0
    ${If} $0 == 1
      MessageBox MB_ICONSTOP "已安装更高版本 $PreviousVersion。旧安装包未修改现有版本。" /SD IDOK
      SetErrorLevel 18
      Quit
    ${EndIf}
  ${EndIf}
  ${IfNot} ${AtLeastWin10}
    MessageBox MB_ICONSTOP "本程序需要Windows 10或Windows 11。" /SD IDOK
    SetErrorLevel 10
    Quit
  ${EndIf}
  ReadRegStr $0 HKCU "${APPKEY}" "UninstallString"
  ${If} $0 != ""
    MessageBox MB_ICONINFORMATION "版本 ${AppVersion} 已安装，请使用桌面入口。需要修复时，可卸载此版本后重新安装；请保留自行保存的报告。" /SD IDOK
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
  ; Shortcut working directory is deliberate, not the last extracted subfolder.
  SetOutPath "$INSTDIR"
  CreateShortcut "$DESKTOP\${AppName}.lnk" "$INSTDIR\税参谋2.0.exe" "" "$INSTDIR\税参谋2.0.exe"
  CreateDirectory "$SMPROGRAMS\${AppName}"
  CreateShortcut "$SMPROGRAMS\${AppName}\启动.lnk" "$INSTDIR\税参谋2.0.exe"
  CreateShortcut "$SMPROGRAMS\${AppName}\测试说明.lnk" "$INSTDIR\测试说明.txt"
  CreateShortcut "$SMPROGRAMS\${AppName}\卸载.lnk" "$INSTDIR\卸载测试版.exe"
  WriteRegStr HKCU "${APPKEY}" "DisplayName" "${AppName}${AppEdition} ${AppVersion}"
  WriteRegStr HKCU "${APPKEY}" "DisplayVersion" "${AppVersion}"
  WriteRegStr HKCU "${APPKEY}" "InstallLocation" "$INSTDIR"
  WriteRegStr HKCU "${APPKEY}" "UninstallString" '$\"$INSTDIR\卸载测试版.exe$\"'
  WriteRegDWORD HKCU "${APPKEY}" "NoModify" 1
  WriteRegDWORD HKCU "${APPKEY}" "NoRepair" 1
  WriteRegStr HKCU "${APPSTATE}" "PreviousInstallLocation" "$PreviousLocation"
  WriteRegStr HKCU "${APPSTATE}" "PreviousVersion" "$PreviousVersion"
  WriteRegStr HKCU "${APPSTATE}" "InstallLocation" "$INSTDIR"
  WriteRegStr HKCU "${APPSTATE}" "DisplayVersion" "${AppVersion}"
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
  ; Removing a retained old version must never remove the active new shortcuts.
  ReadRegStr $0 HKCU "${APPSTATE}" "InstallLocation"
  ${If} $0 == $INSTDIR
    Delete "$DESKTOP\${AppName}.lnk"
    Delete "$SMPROGRAMS\${AppName}\启动.lnk"
    Delete "$SMPROGRAMS\${AppName}\测试说明.lnk"
    Delete "$SMPROGRAMS\${AppName}\卸载.lnk"
    RMDir "$SMPROGRAMS\${AppName}"
    DeleteRegKey HKCU "${APPSTATE}"
  ${EndIf}
  DeleteRegKey HKCU "${APPKEY}"
SectionEnd
