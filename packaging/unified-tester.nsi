; Issue121: per-user offline installer. Generated includes contain only verified files.
Unicode true
RequestExecutionLevel user
!include "MUI2.nsh"
!include "LogicLib.nsh"
!include "x64.nsh"
!include "WinVer.nsh"
!include "WordFunc.nsh"
!include "FileFunc.nsh"
!include "nsDialogs.nsh"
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
!ifndef DefaultInstallDir
  !define DefaultInstallDir "$LOCALAPPDATA\Programs\Caishui\Test\${AppVersion}"
!endif
InstallDir "${DefaultInstallDir}"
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
Var ExistingLocation
Var ExistingHealthy
Var RepairRequested
Var RecoveryRecord
Var RecoveryDialog
Var RecoveryOpen
Var AutomaticUpdate
!insertmacro MUI_PAGE_WELCOME
Page custom RecoveryPage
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
      IfFileExists "$PreviousLocation\program\caishui-ui-shell.exe" 0 stale_higher_record
      MessageBox MB_ICONSTOP "已安装更高版本 $PreviousVersion。旧安装包未修改现有版本。" /SD IDOK
      SetErrorLevel 18
      Quit
      stale_higher_record:
    ${EndIf}
  ${EndIf}
  ${IfNot} ${AtLeastWin10}
    MessageBox MB_ICONSTOP "本程序需要Windows 10或Windows 11。" /SD IDOK
    SetErrorLevel 10
    Quit
  ${EndIf}
  InitPluginsDir
  File /oname=$PLUGINSDIR\installer-verify.exe "${IncludeDir}\installer-verify.exe"
  StrCpy $ExistingHealthy "1"
  StrCpy $RecoveryRecord "0"
  StrCpy $RepairRequested "0"
  ${GetParameters} $0
  StrCpy $AutomaticUpdate "0"
  ClearErrors
  ${GetOptions} $0 "/AUTOUPDATE" $1
  ${IfNot} ${Errors}
    StrCpy $AutomaticUpdate "1"
  ${EndIf}
  ClearErrors
  ${GetOptions} $0 "/REPAIR" $1
  ${IfNot} ${Errors}
    StrCpy $RepairRequested "1"
  ${EndIf}
  ReadRegStr $ExistingLocation HKCU "${APPKEY}" "InstallLocation"
  ReadRegStr $0 HKCU "${APPKEY}" "UninstallString"
  ${If} $ExistingLocation != ""
  ${OrIf} $0 != ""
    StrCpy $RecoveryRecord "1"
  ${ElseIf} $PreviousVersion == "${AppVersion}"
    StrCpy $ExistingLocation $PreviousLocation
    StrCpy $RecoveryRecord "1"
  ${EndIf}
  ${If} $ExistingLocation != ""
    nsExec::ExecToStack '"$PLUGINSDIR\installer-verify.exe" "$ExistingLocation"'
    Pop $ExistingHealthy
    Pop $0
  ${EndIf}
  ${If} $ExistingHealthy == "0"
    IfFileExists "$ExistingLocation\卸载测试版.exe" existing_uninstaller_present
    StrCpy $ExistingHealthy "1"
    existing_uninstaller_present:
  ${EndIf}
  ${If} $ExistingHealthy == "0"
  ${AndIf} $RepairRequested == "0"
    IfSilent 0 prepare_repair
    StrCpy $INSTDIR $ExistingLocation
    Call CreateShortcuts
    SetErrorLevel 0
    Quit
  ${EndIf}
  prepare_repair:
  ; Never overwrite a retained installation or user reports. Find an empty sibling.
  ${If} $RecoveryRecord == "1"
  ${OrIf} $INSTDIR == "${DefaultInstallDir}"
    ${If} $INSTDIR == "${DefaultInstallDir}"
    ${OrIf} $INSTDIR == $ExistingLocation
      IfFileExists "$INSTDIR\*.*" 0 repair_directory_ready
      StrCpy $2 "${DefaultInstallDir}"
      StrCpy $3 0
      repair_directory:
      IntOp $3 $3 + 1
      StrCpy $INSTDIR "$2-repair-$3"
      IfFileExists "$INSTDIR\*.*" repair_directory
      repair_directory_ready:
    ${EndIf}
  ${EndIf}
FunctionEnd

Function RecoveryPage
  ${If} $RecoveryRecord != "1"
    Abort
  ${EndIf}
  !insertmacro MUI_HEADER_TEXT "恢复程序与桌面入口" "修复将安装到新目录，原目录和用户报告保留。"
  nsDialogs::Create 1018
  Pop $RecoveryDialog
  ${If} $RecoveryDialog == error
    Abort
  ${EndIf}
  ${If} $ExistingHealthy == "0"
    ${NSD_CreateLabel} 0 0 100% 36u "已核验当前版本的程序文件。点击“立即打开”可恢复桌面入口并启动；点击“下一步”可重新安装修复。"
    Pop $0
    ${NSD_CreateButton} 0 45u 90u 22u "立即打开"
    Pop $RecoveryOpen
    ${NSD_OnClick} $RecoveryOpen OpenExisting
  ${Else}
    ${NSD_CreateLabel} 0 0 100% 45u "检测到安装记录，但程序文件已缺失或不完整。点击“下一步”重新安装即可恢复，无需手动删除安装记录。"
    Pop $0
  ${EndIf}
  nsDialogs::Show
FunctionEnd

Function OpenExisting
  ; Recheck before executing; never launch an unchecked registered binary.
  nsExec::ExecToStack '"$PLUGINSDIR\installer-verify.exe" "$ExistingLocation"'
  Pop $0
  Pop $1
  ${If} $0 != "0"
    MessageBox MB_ICONEXCLAMATION "程序文件已发生变化，请选择下一步修复安装。"
    Return
  ${EndIf}
  StrCpy $2 $INSTDIR
  StrCpy $INSTDIR $ExistingLocation
  Call CreateShortcuts
  StrCpy $INSTDIR $2
  ClearErrors
  Exec '"$ExistingLocation\税参谋2.0.exe"'
  ${If} ${Errors}
    MessageBox MB_ICONEXCLAMATION "程序未能启动，可能受到系统权限或应用控制限制。请检查系统提示，或选择下一步修复安装。程序位置：$ExistingLocation"
    Return
  ${EndIf}
  SetErrorLevel 0
  Quit
FunctionEnd

Function CreateShortcuts
  SetOutPath "$INSTDIR"
  ClearErrors
  CreateShortcut "$DESKTOP\${AppName}.lnk" "$INSTDIR\税参谋2.0.exe" "" "$INSTDIR\税参谋2.0.exe"
  CreateDirectory "$SMPROGRAMS\${AppName}"
  CreateShortcut "$SMPROGRAMS\${AppName}\启动.lnk" "$INSTDIR\税参谋2.0.exe"
  CreateShortcut "$SMPROGRAMS\${AppName}\测试说明.lnk" "$INSTDIR\测试说明.txt"
  CreateShortcut "$SMPROGRAMS\${AppName}\卸载.lnk" "$INSTDIR\卸载测试版.exe"
  ${If} ${Errors}
    MessageBox MB_ICONEXCLAMATION "程序文件位于 $INSTDIR，但无法创建快捷方式。请检查桌面写入权限后重新运行本安装包恢复入口。" /SD IDOK
    SetErrorLevel 20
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
  nsExec::ExecToStack '"$PLUGINSDIR\installer-verify.exe" "$INSTDIR"'
  Pop $0
  Pop $1
  ${If} $0 != "0"
    MessageBox MB_ICONSTOP "安装文件校验未通过，可能被拦截或写入不完整。原版本保留，请选择新的空目录重试。" /SD IDOK
    SetErrorLevel 21
    Abort
  ${EndIf}
  ${If} $AutomaticUpdate == "1"
    nsExec::ExecToStack /TIMEOUT=90000 '"$INSTDIR\税参谋2.0.exe" --launcher-health-check'
    Pop $0
    Pop $1
    ${If} $0 != "0"
      SetErrorLevel 24
      Abort
    ${EndIf}
  ${EndIf}
  ClearErrors
  WriteUninstaller "$INSTDIR\卸载测试版.exe"
  ${If} ${Errors}
    SetErrorLevel 22
    Abort
  ${EndIf}
  ClearErrors
  WriteRegStr HKCU "${APPKEY}" "DisplayName" "${AppName}${AppEdition}"
  WriteRegStr HKCU "${APPKEY}" "DisplayVersion" "${AppVersion}"
  WriteRegStr HKCU "${APPKEY}" "InstallLocation" "$INSTDIR"
  WriteRegStr HKCU "${APPKEY}" "UninstallString" '$\"$INSTDIR\卸载测试版.exe$\"'
  WriteRegDWORD HKCU "${APPKEY}" "NoModify" 1
  WriteRegDWORD HKCU "${APPKEY}" "NoRepair" 1
  WriteRegStr HKCU "${APPSTATE}" "PreviousInstallLocation" "$PreviousLocation"
  WriteRegStr HKCU "${APPSTATE}" "PreviousVersion" "$PreviousVersion"
  WriteRegStr HKCU "${APPSTATE}" "InstallLocation" "$INSTDIR"
  WriteRegStr HKCU "${APPSTATE}" "DisplayVersion" "${AppVersion}"
  ${If} ${Errors}
    MessageBox MB_ICONSTOP "无法写入安装记录，请检查当前Windows账号的权限后重试。" /SD IDOK
    SetErrorLevel 23
    Abort
  ${EndIf}
  Call CreateShortcuts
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
