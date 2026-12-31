; Issue121: per-user offline installer. Generated includes contain only verified files.
Unicode true
RequestExecutionLevel user
!ifdef UninstSignCommand
  !uninstfinalize '${UninstSignCommand}' = 0
!endif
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
!ifdef ModernShellNames
  !define GuideName "使用说明.txt"
  !define UninstallerName "卸载税参谋2.0.exe"
!else
  !define GuideName "测试说明.txt"
  !define UninstallerName "卸载测试版.exe"
!endif
!define MUI_ICON "${__FILEDIR__}\..\app\assets\caishui.ico"
!define MUI_UNICON "${__FILEDIR__}\..\app\assets\caishui.ico"
Name "${AppName}${AppEdition}"
OutFile "${InstallerOutput}"
!ifndef DefaultInstallDir
  !define DefaultInstallDir "$LOCALAPPDATA\Programs\Caishui\Test\${AppVersion}"
!endif
; Keep /D= distinguishable from the default until the previous root has been verified.
InstallDir ""
; Solid NSIS streams spool the entire decompressed payload to the Windows temp drive.
SetCompressor lzma
SetCompressorDictSize 32
ShowInstDetails show
ShowUninstDetails show
VIProductVersion "${AppVersion}"
VIAddVersionKey /LANG=2052 "ProductName" "${AppName}${AppEdition}"
VIAddVersionKey /LANG=2052 "FileDescription" "${AppName} 安装与卸载程序"
VIAddVersionKey /LANG=2052 "FileVersion" "${AppVersion}"
VIAddVersionKey /LANG=2052 "LegalCopyright" "Caishui Analysis 2026"
!define APPKEY "Software\Microsoft\Windows\CurrentVersion\Uninstall\${ProductId}-${AppVersion}"
!define APPSTATE "Software\CaishuiAnalysis\Desktop\${ProductId}"
Var PreviousLocation
Var PreviousVersion
Var CopyIndex
Var CopyKey
Var PendingKey
Var CopyLabel
Var AutomaticUpdate
Var PreviousOperation
Var RecoveredRoot
Var DeferredClassic
Var OriginalPrevious
!macro HoldPreviousOperation Root
  ; Lock the same byte range as fs2::try_lock_exclusive. The handle stays
  ; open until the default install decision and shortcut writes are complete.
  System::Call 'kernel32::CreateFileW(w "${Root}\state\operation.lock",i 0xC0000000,i 7,p 0,i 3,i 0x80,p 0)p.R0'
  StrCpy $PreviousOperation 0
  ${If} $R0 != -1
    System::Call 'kernel32::LockFile(p R0,i 0,i 0,i -1,i -1)i.R1'
    ${If} $R1 != 0
      StrCpy $PreviousOperation $R0
    ${Else}
      System::Call 'kernel32::CloseHandle(p R0)'
    ${EndIf}
  ${EndIf}
!macroend
!macro ShellFamilyGate
  System::Call 'kernel32::CreateMutexW(p 0,i 0,w "Local\CaishuiShell-${AppName}") p.r1 ?e'
  Pop $0
  ${If} $1 == 0
  ${OrIf} $0 == 183
    SetErrorLevel 19
    Quit
  ${EndIf}
!macroend

!macro RestorePrior Source Prefix Field
  ClearErrors
  ReadRegStr $R3 HKCU "${Source}" "${Prefix}${Field}"
  ${If} ${Errors}
    DeleteRegValue HKCU "${APPSTATE}" "${Field}"
  ${Else}
    WriteRegStr HKCU "${APPSTATE}" "${Field}" "$R3"
  ${EndIf}
!macroend
!ifdef ManagedGuideFile
  Var OwnsManagedGuide
!endif
!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES
!define MUI_FINISHPAGE_RUN "$INSTDIR\税参谋2.0.exe"
!define MUI_FINISHPAGE_RUN_TEXT "运行${AppName}"
!insertmacro MUI_PAGE_FINISH
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_LANGUAGE "SimpChinese"
; NSIS otherwise includes the full output path in its file-write error dialogs.
LangString ^FileError ${LANG_SIMPCHINESE} "无法写入安装文件。请关闭可能占用文件的程序，检查安装位置的写入权限后选择“重试”。如仍失败，请选择“中止”并联系客服，请勿忽略。"
LangString ^FileError_NoIgnore ${LANG_SIMPCHINESE} "无法写入安装文件。请关闭可能占用文件的程序，检查安装位置的写入权限后选择“重试”。如仍失败，请选择“取消”并联系客服。"

Function .onInit
  SetShellVarContext current
  ${IfNot} ${RunningX64}
    MessageBox MB_ICONSTOP "本程序需要64位Windows 10或Windows 11。" /SD IDOK
    SetErrorLevel 10
    Quit
  ${EndIf}
  ${IfNot} ${AtLeastWin10}
    MessageBox MB_ICONSTOP "本程序需要Windows 10或Windows 11。" /SD IDOK
    SetErrorLevel 10
    Quit
  ${EndIf}
  InitPluginsDir
  File /oname=$PLUGINSDIR\installer-verify.exe "${IncludeDir}\installer-verify.exe"
  ; Serialize manual and automatic installs so directory and registry allocation agree.
  System::Call 'kernel32::CreateMutexW(p 0,i 0,w "Local\Install-${ProductId}") p.r1 ?e'
  Pop $0
  ${If} $1 == 0
  ${OrIf} $0 == 183
    MessageBox MB_ICONSTOP "已有安装程序正在运行，请在完成后再安装。" /SD IDOK
    SetErrorLevel 19
    Quit
  ${EndIf}
  !insertmacro ShellFamilyGate
  ${GetParameters} $0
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
  StrCpy $PreviousOperation 0
  StrCpy $AutomaticUpdate "0"
  ClearErrors
  ${GetOptions} $0 "/AUTOUPDATE" $1
  ${IfNot} ${Errors}
    StrCpy $AutomaticUpdate "1"
    !ifdef ManagedBootstrapFile
      ${If} $PreviousLocation != ""
      ${AndIf} ${FileExists} "$PreviousLocation\state\current.json"
        !insertmacro HoldPreviousOperation "$PreviousLocation"
        ${If} $PreviousOperation == 0
          SetErrorLevel 19
          Quit
        ${EndIf}
        ; A frozen pre-bridge install may still advertise its installer version in HKCU.
        ; Read its signed active release using the reader shipped in this installer.
        File "/oname=$PLUGINSDIR\release-reader.exe" "${ManagedBootstrapFile}"
        nsExec::ExecToStack /TIMEOUT=30000 '"$PLUGINSDIR\release-reader.exe" --root "$PreviousLocation" installed-version'
        Pop $0
        Pop $1
        ${If} $0 != "0"
        ${OrIf} $1 == ""
          SetErrorLevel 25
          Quit
        ${EndIf}
        StrCpy $PreviousVersion $1
      ${EndIf}
    !endif
    ${VersionCompare} "$PreviousVersion" "${AppVersion}" $0
    ${If} $PreviousVersion != ""
    ${AndIf} $0 != 2
      IfFileExists "$PreviousLocation\税参谋2.0.exe" 0 +3
      SetErrorLevel 0
      Quit
    ${EndIf}
  ${EndIf}
  ${If} $INSTDIR == ""
    StrCpy $INSTDIR "${DefaultInstallDir}"
    !ifdef ManagedBootstrapFile
      ${If} $AutomaticUpdate == "1"
      ${AndIf} ${Silent}
        ; Only inherit the registered parent after a locked, signed installed-version read.
        ; Missing or invalid state cannot silently redirect a full update to the system drive.
        GetFullPathName $0 "$PreviousLocation"
        StrCpy $1 "$0" 2 1
        StrCpy $2 "$0" 1 3
        ${If} $PreviousOperation == 0
        ${OrIf} $0 != "$PreviousLocation"
        ${OrIf} $1 != ":\"
        ${OrIf} $2 == ""
          SetErrorLevel 25
          Quit
        ${EndIf}
        ${GetParent} "$0" $1
        StrCpy $INSTDIR "$1\${AppVersion}"
      ${EndIf}
    !endif
  ${EndIf}
  StrCpy $CopyIndex 1
  StrCpy $CopyKey "${APPKEY}"
  StrCpy $CopyLabel "${AppVersion}"
  allocate_key:
    ${GetFileName} "$CopyKey" $R2
    StrCpy $PendingKey "Software\Microsoft\Windows\CurrentVersion\Uninstall\PendingShell-$R2"
    ClearErrors
    ReadRegStr $0 HKCU "$CopyKey" "InstallLocation"
    IfErrors 0 key_taken
    ReadRegStr $0 HKCU "$PendingKey" "InstallLocation"
    IfErrors key_ready
    key_taken:
    IntOp $CopyIndex $CopyIndex + 1
    StrCpy $CopyKey "${APPKEY}-copy-$CopyIndex"
    StrCpy $CopyLabel "${AppVersion} 副本 $CopyIndex"
    Goto allocate_key
  key_ready:
  Call ChooseEmptyDirectory
FunctionEnd

Function ChooseEmptyDirectory
  StrCpy $1 "$INSTDIR"
  StrCpy $2 1
  directory_check:
    ; A sibling named after the version may also be a file. Never write through it.
    IfFileExists "$INSTDIR\*.*" directory_taken 0
    IfFileExists "$INSTDIR" 0 directory_ready
  directory_taken:
    IntOp $2 $2 + 1
    StrCpy $INSTDIR "$1-copy-$2"
    Goto directory_check
  directory_ready:
FunctionEnd

Function un.onInit
  SetShellVarContext current
  InitPluginsDir
  File "/oname=$PLUGINSDIR\shortcut-reader.exe" "${IncludeDir}\installer-verify.exe"
  System::Call 'kernel32::CreateMutexW(p 0,i 0,w "Local\Install-${ProductId}") p.r1 ?e'
  Pop $0
  ${If} $1 == 0
  ${OrIf} $0 == 183
    SetErrorLevel 19
    Quit
  ${EndIf}
  !insertmacro ShellFamilyGate
  ReadINIStr $CopyIndex "$INSTDIR\installation.ini" "copy" "index"
  IntOp $1 $CopyIndex + 0
  ${If} $1 != $CopyIndex
  ${OrIf} $1 < 1
    SetErrorLevel 13
    Quit
  ${EndIf}
  StrCpy $CopyKey "${APPKEY}"
  StrCpy $CopyLabel "${AppVersion}"
  ${If} $1 > 1
    StrCpy $CopyKey "${APPKEY}-copy-$1"
    StrCpy $CopyLabel "${AppVersion} 副本 $1"
  ${EndIf}
  ReadRegStr $0 HKCU "$CopyKey" "InstallLocation"
  ${If} $0 != $INSTDIR
    ${GetFileName} "$CopyKey" $R2
    StrCpy $CopyKey "Software\Microsoft\Windows\CurrentVersion\Uninstall\PendingShell-$R2"
    ReadRegStr $0 HKCU "$CopyKey" "InstallLocation"
    ${If} $0 != $INSTDIR
      MessageBox MB_ICONSTOP "卸载位置与本版本登记不一致，未删除文件。" /SD IDOK
      SetErrorLevel 13
      Quit
    ${EndIf}
  ${EndIf}
  ${GetParameters} $0
  ClearErrors
  ${GetOptions} $0 "/REPAIRSHORTCUTS" $1
  ${IfNot} ${Errors}
    Call un.RepairShortcuts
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
  !ifdef ManagedReleaseId
    ReadINIStr $R3 "$INSTDIR\installation.ini" "shell" "cleanupPending"
    ${If} $R3 == "1"
    ${AndIfNot} ${FileExists} "$INSTDIR\税参谋2.0.exe"
      Return
    ${EndIf}
    nsExec::ExecToStack '"$INSTDIR\税参谋2.0.exe" can-uninstall'
    Pop $0
    Pop $1
    ${If} $0 != "0"
      MessageBox MB_ICONSTOP "请先关闭本安装的所有窗口，再运行卸载。" /SD IDOK
      SetErrorLevel 14
      Quit
    ${EndIf}
  !endif
FunctionEnd

Function un.RepairShortcuts
  ReadRegStr $0 HKCU "${APPSTATE}" "InstallLocation"
  ReadRegStr $1 HKCU "$CopyKey" "ShellInstallState"
  ${If} $0 != $INSTDIR
  ${OrIf} $1 != "complete"
    MessageBox MB_ICONINFORMATION "请在 Windows 应用列表中选择当前正在使用的安装副本进行修复。" /SD IDOK
    SetErrorLevel 13
    Return
  ${EndIf}
  !ifdef ManagedBootstrapFile
    !insertmacro HoldPreviousOperation "$INSTDIR"
    ${If} $PreviousOperation == 0
      MessageBox MB_ICONINFORMATION "更新正在进行，请稍后重试。" /SD IDOK
      SetErrorLevel 19
      Return
    ${EndIf}
    File "/oname=$PLUGINSDIR\release-reader.exe" "${ManagedBootstrapFile}"
    nsExec::ExecToStack '"$PLUGINSDIR\release-reader.exe" --root "$INSTDIR" installed-identity'
  !else
    nsExec::ExecToStack '"$PLUGINSDIR\shortcut-reader.exe" "$INSTDIR"'
  !endif
  Pop $0
  Pop $1
  ${If} $0 != "0"
    MessageBox MB_ICONSTOP "安装文件校验失败，请重新运行完整安装包。" /SD IDOK
    SetErrorLevel 21
    Return
  ${EndIf}
  ${GetFileName} "$CopyKey" $R2
  nsExec::Exec '"$PLUGINSDIR\shortcut-reader.exe" --repair-links "$R2" "${ProductId}" "${AppName}" "$INSTDIR" "$DESKTOP" "$SMPROGRAMS" "$CopyLabel"'
  Pop $0
  ${If} $0 != "0"
    MessageBox MB_ICONSTOP "未能修复快捷方式。请关闭税参谋后重试，仍有问题请联系客服。" /SD IDOK
    SetErrorLevel 20
    Return
  ${EndIf}
  MessageBox MB_ICONINFORMATION "已核对当前副本的快捷方式，并补回缺失的入口。" /SD IDOK
  SetErrorLevel 0
FunctionEnd

Section "统一运行环境" Main
  Call ChooseEmptyDirectory
  StrLen $0 $INSTDIR
  ${If} $0 > ${MaxInstallDirLength}
    MessageBox MB_ICONSTOP "安装路径过长，请选择位置更靠近磁盘根目录的空文件夹。原文件夹未修改。" /SD IDOK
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
  ${If} $0 == "error"
    MessageBox MB_ICONSTOP "未能运行安装校验工具。请检查安全软件的拦截记录，并联系客服。" /SD IDOK
    SetErrorLevel 21
    Abort
  ${ElseIf} $0 != "0"
    ; Match only fixed categories, never display untrusted child output.
    ${If} $1 == "file-missing"
      MessageBox MB_ICONSTOP "安装文件缺失。请检查安全软件的拦截记录，重新下载安装包后重试。" /SD IDOK
    ${ElseIf} $1 == "file-locked"
      MessageBox MB_ICONSTOP "安装文件正在使用中。请保存工作并关闭占用文件的程序后重试。" /SD IDOK
    ${ElseIf} $1 == "file-access"
      MessageBox MB_ICONSTOP "无法访问安装文件。请选择有读写权限的空文件夹后重试。" /SD IDOK
    ${ElseIf} $1 == "file-mismatch"
      MessageBox MB_ICONSTOP "安装文件不完整或已发生变化。请重新下载完整安装包后重试。" /SD IDOK
    ${Else}
      MessageBox MB_ICONSTOP "未能完成安装文件校验。请重新运行完整安装包，仍有问题请联系客服。" /SD IDOK
    ${EndIf}
    SetErrorLevel 21
    Abort
  ${EndIf}
  !ifdef ManagedReleaseId
    nsExec::Exec '"$INSTDIR\税参谋2.0.exe" init-install "${ManagedReleaseId}"'
    Pop $0
    ${If} $0 == "error"
      MessageBox MB_ICONSTOP "未能运行税参谋启动器。请检查安全软件的拦截记录，并联系客服。" /SD IDOK
      SetErrorLevel 24
      Abort
    ${ElseIf} $0 != "0"
      MessageBox MB_ICONSTOP "安装后的启动检查未通过。请保留已有版本，重新下载完整安装包后重试，仍有问题请联系客服。" /SD IDOK
      SetErrorLevel 24
      Abort
    ${EndIf}
  !endif
  !ifdef ManagedGuideFile
    ; Use the signed version's instructions for a stable shortcut after retirement.
    StrCpy $OwnsManagedGuide 0
    IfFileExists "$INSTDIR\${GuideName}" managed_guide_ready
    ClearErrors
    CopyFiles /SILENT /FILESONLY "$INSTDIR\versions\${ManagedReleaseId}\${GuideName}" "$INSTDIR\${GuideName}"
    ${If} ${Errors}
      SetErrorLevel 22
      Abort
    ${EndIf}
    StrCpy $OwnsManagedGuide 1
    managed_guide_ready:
  !endif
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
  WriteINIStr "$INSTDIR\installation.ini" "copy" "index" "$CopyIndex"
  !ifdef ManagedBootstrapFile
    WriteINIStr "$INSTDIR\installation.ini" "managed" "product" "${ProductId}"
    WriteINIStr "$INSTDIR\installation.ini" "managed" "guideName" "${GuideName}"
    WriteINIStr "$INSTDIR\installation.ini" "managed" "installerVersion" "${AppVersion}"
    !ifdef ManagedGuideSha256
      WriteINIStr "$INSTDIR\installation.ini" "managed" "initialGuideSha256" "${ManagedGuideSha256}"
    !endif
  !endif
  !ifdef ManagedGuideFile
    WriteINIStr "$INSTDIR\installation.ini" "installer" "ownsManagedGuide" "$OwnsManagedGuide"
  !endif
  WriteUninstaller "$INSTDIR\${UninstallerName}"
  ${If} ${Errors}
    SetErrorLevel 22
    Abort
  ${EndIf}
  ClearErrors
  ; Historic uninstallers enumerate every <ProductId>-... entry. Keep the copy
  ; outside that namespace until its links and its default record are complete.
  StrCpy $CopyKey $PendingKey
  WriteRegStr HKCU "$CopyKey" "ShellInstallState" "pending"
  !ifdef ManagedBootstrapFile
    WriteRegStr HKCU "$CopyKey" "DisplayName" "${AppName}${AppEdition}（初装 $CopyLabel）"
  !else
    WriteRegStr HKCU "$CopyKey" "DisplayName" "${AppName}${AppEdition} $CopyLabel"
  !endif
  WriteRegStr HKCU "$CopyKey" "DisplayIcon" '$\"$INSTDIR\税参谋2.0.exe$\",0'
  WriteRegStr HKCU "$CopyKey" "DisplayVersion" "${AppVersion}"
  WriteRegStr HKCU "$CopyKey" "PreviousInstallLocation" "$PreviousLocation"
  WriteRegStr HKCU "$CopyKey" "PreviousVersion" "$PreviousVersion"
  WriteRegStr HKCU "$CopyKey" "InstallLocation" "$INSTDIR"
  WriteRegStr HKCU "$CopyKey" "ShortcutFamily" "${AppName}"
  WriteRegStr HKCU "$CopyKey" "UninstallString" '$\"$INSTDIR\${UninstallerName}$\"'
  WriteRegStr HKCU "$CopyKey" "ModifyPath" '$\"$INSTDIR\${UninstallerName}$\" /REPAIRSHORTCUTS'
  WriteRegDWORD HKCU "$CopyKey" "NoModify" 0
  WriteRegDWORD HKCU "$CopyKey" "NoRepair" 1
  ${If} ${Errors}
    SetErrorLevel 23
    Abort
  ${EndIf}
  ; Preserve absence and exact data of any prior default-chain fields.
  ClearErrors
  ReadRegStr $R3 HKCU "${APPSTATE}" "PreviousInstallLocation"
  ${IfNot} ${Errors}
    WriteRegStr HKCU "$CopyKey" "ShellEarlier-PreviousInstallLocation" "$R3"
  ${EndIf}
  ClearErrors
  ReadRegStr $R3 HKCU "${APPSTATE}" "PreviousVersion"
  ${IfNot} ${Errors}
    WriteRegStr HKCU "$CopyKey" "ShellEarlier-PreviousVersion" "$R3"
  ${EndIf}
  ; The verifier journals each real, per-user Shell link before taking ownership.
  ${GetFileName} "$CopyKey" $R2
  nsExec::Exec '"$PLUGINSDIR\installer-verify.exe" --install-links "$R2" "${ProductId}" "${AppName}" "$INSTDIR" "$DESKTOP" "$SMPROGRAMS" "$CopyLabel"'
  Pop $R4
  ${If} $R4 != "0"
    WriteRegStr HKCU "$CopyKey" "DisplayName" "${AppName}${AppEdition}（安装未完成，可卸载）"
    DeleteRegValue HKCU "$CopyKey" "ModifyPath"
    WriteRegDWORD HKCU "$CopyKey" "NoModify" 1
    DeleteRegKey /ifempty HKCU "${APPSTATE}"
    MessageBox MB_ICONSTOP "未能创建快捷方式，本次安装未完成。请在系统应用列表中卸载本次未完成的安装后重试。" /SD IDOK
    SetErrorLevel 20
    Quit
  ${EndIf}
SectionEnd

Section "Uninstall"
  SetShellVarContext current
  ReadINIStr $R3 "$INSTDIR\installation.ini" "shell" "cleanupPending"
  ${If} $R3 == "1"
  ${AndIfNot} ${FileExists} "$INSTDIR\税参谋2.0.exe"
    Goto recover_shell
  ${EndIf}
  StrCpy $R9 "0"
  !ifdef ManagedReleaseId
    nsExec::Exec '"$INSTDIR\税参谋2.0.exe" uninstall'
    Pop $0
    ${If} $0 != "0"
      MessageBox MB_ICONSTOP "卸载未完成。请先保存工作并关闭税参谋的所有窗口，再重试卸载。" /SD IDOK
      SetErrorLevel 15
      Abort
    ${EndIf}
    Delete "$INSTDIR\state\current.json"
    Delete "$INSTDIR\state\operation.lock"
    Delete "$INSTDIR\state\running.lock"
    RMDir "$INSTDIR\state"
  !endif
  !include "${IncludeDir}\payload-remove.nsh"
  ${If} $R9 != "0"
    MessageBox MB_ICONSTOP "部分文件仍被占用或无法删除。卸载入口已保留，请关闭相关程序后重试。" /SD IDOK
    SetErrorLevel 15
    Abort
  ${EndIf}
  !ifdef ManagedGuideFile
  !ifndef ManagedGuideSha256
    ReadINIStr $0 "$INSTDIR\installation.ini" "installer" "ownsManagedGuide"
    ${If} $0 == "1"
    ${AndIf} ${FileExists} "$INSTDIR\${GuideName}"
      InitPluginsDir
      File "/oname=$PLUGINSDIR\original-guide.txt" "${ManagedGuideFile}"
      nsExec::Exec /TIMEOUT=5000 '"$PLUGINSDIR\shortcut-reader.exe" --compare-file "$INSTDIR\${GuideName}" "$PLUGINSDIR\original-guide.txt"'
      Pop $0
      ${If} $0 == "0"
        Delete "$INSTDIR\${GuideName}"
      ${EndIf}
    ${EndIf}
  !endif
  !endif
  ; Retain the real uninstaller and its registration until shell recovery succeeds.
  WriteINIStr "$INSTDIR\installation.ini" "shell" "cleanupPending" "1"
  recover_shell:
  ; Removing a retained old version must never remove the active new shortcuts.
  ReadRegStr $0 HKCU "${APPSTATE}" "InstallLocation"
  ${If} $0 == $INSTDIR
    ReadRegStr $1 HKCU "$CopyKey" "PreviousInstallLocation"
    StrCpy $8 $1
    StrCpy $OriginalPrevious $1
    StrCpy $DeferredClassic ""
    StrCpy $RecoveredRoot ""
    ; Prefer the immediate predecessor only while it still owns an uninstall entry.
    ; If removed, use another surviving registered copy.
    StrCpy $3 0
    StrLen $4 "${ProductId}-"
    scan_registered:
      EnumRegKey $5 HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall" $3
      ${If} $5 == ""
        ; The nominated alternate may have disappeared or failed its health check.
        ; In that case restore the classic using the normal eligibility checks.
        ${If} $DeferredClassic != ""
        ${AndIf} $8 != ""
        ${AndIf} $8 != $DeferredClassic
          StrCpy $8 $DeferredClassic
          StrCpy $3 0
          Goto scan_registered
        ${EndIf}
        StrCmp $8 "" no_previous
        StrCpy $8 ""
        StrCpy $3 0
        Goto scan_registered
      ${EndIf}
      IntOp $3 $3 + 1
      StrCpy $6 $5 $4
      StrCmp $6 "${ProductId}-" 0 scan_registered
      ReadRegStr $1 HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\$5" "InstallLocation"
      StrCmp $1 $INSTDIR scan_registered
      ${If} $8 != ""
      ${AndIf} $8 != $1
        Goto scan_registered
      ${EndIf}
      IfFileExists "$1\税参谋2.0.exe" 0 skip_unavailable
      ReadRegStr $2 HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\$5" "DisplayVersion"
      !if "${ProductId}" == "Shuicanmou2Acceptance"
        ; Frozen 1125/1126 destroy shared shortcuts and erase the product's entire
        ; default key on uninstall if promoted. Prefer their own recorded predecessor
        ; only if the ordinary registered-copy/payload/health checks below succeed.
        ${If} $2 == "2.0.0.1125"
        ${OrIf} $2 == "2.0.0.1126"
          ReadRegStr $R3 HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\$5" "ShortcutFamily"
          ReadRegStr $R4 HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\$5" "UninstallString"
          ${If} $R3 == ""
          ${AndIf} $R4 == '$\"$1\卸载测试版.exe$\"'
            ${If} $DeferredClassic != ""
            ${AndIf} $8 != ""
            ${AndIf} $1 != $DeferredClassic
              Goto scan_registered
            ${EndIf}
            ${If} $DeferredClassic == ""
            ${AndIf} $1 == $OriginalPrevious
            ${AndIf} $8 == $1
              ReadRegStr $R3 HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\$5" "PreviousInstallLocation"
              ${If} $R3 != ""
              ${AndIf} $R3 != $1
              ${AndIf} $R3 != $INSTDIR
                StrCpy $DeferredClassic $1
                StrCpy $8 $R3
                StrCpy $3 0
                Goto scan_registered
              ${EndIf}
            ${EndIf}
          ${EndIf}
        ${EndIf}
      !endif
      ; Compare the actual predecessor, which may have activated or rolled back
      ; after this copy was installed. Its signed id is ASCII by contract.
      StrCpy $7 ""
      !ifdef ManagedBootstrapFile
        ${If} ${FileExists} "$1\state\current.json"
          !insertmacro HoldPreviousOperation "$1"
          ${If} $PreviousOperation == 0
            Goto skip_unavailable
          ${EndIf}
          InitPluginsDir
          File "/oname=$PLUGINSDIR\release-reader.exe" "${ManagedBootstrapFile}"
          nsExec::ExecToStack /TIMEOUT=240000 '"$PLUGINSDIR\release-reader.exe" --root "$1" installed-identity'
          Pop $R2
          Pop $R3
          ${If} $R2 != "0"
          ${OrIf} $R3 == ""
            StrCpy $R0 $PreviousOperation
            System::Call 'kernel32::CloseHandle(p R0)'
            Goto skip_unavailable
          ${EndIf}
          ${WordFind} "$R3" "|" "+1" $2
          ${WordFind} "$R3" "|" "+2" $R4
          ${If} $R4 != ""
          ${AndIf} ${FileExists} "$1\versions\$R4\使用说明.txt"
            StrCpy $7 "$1\versions\$R4\使用说明.txt"
          ${ElseIf} ${FileExists} "$1\versions\$R4\测试说明.txt"
            StrCpy $7 "$1\versions\$R4\测试说明.txt"
          ${EndIf}
        ${ElseIf} ${FileExists} "$1\versions\*.*"
          ; A managed copy missing current.json is damaged, not a flat predecessor.
          Goto skip_unavailable
        ${Else}
          nsExec::ExecToStack /TIMEOUT=120000 '"$1\税参谋2.0.exe" --launcher-health-check'
          Pop $R2
          Pop $R3
          StrCmp $R2 "0" 0 skip_unavailable
        ${EndIf}
      !endif
      ${If} $DeferredClassic != ""
      ${AndIf} $DeferredClassic != $1
        ; This copy retains its registration until every independent link has
        ; been processed. A retry gets a new PLUGINSDIR, so journal the elected
        ; successor before committing the new default.
        ClearErrors
        WriteRegStr HKCU "$CopyKey" "ShellHandoffSuccessor" "$5"
        ${If} ${Errors}
          SetErrorLevel 20
          Abort
        ${EndIf}
      ${EndIf}
      WriteRegStr HKCU "${APPSTATE}" "InstallLocation" "$1"
      WriteRegStr HKCU "${APPSTATE}" "DisplayVersion" "$2"
      StrCpy $RecoveredRoot $1
      ${If} $1 == $OriginalPrevious
        !insertmacro RestorePrior "$CopyKey" "ShellEarlier-" PreviousInstallLocation
        !insertmacro RestorePrior "$CopyKey" "ShellEarlier-" PreviousVersion
      ${Else}
        !insertmacro RestorePrior "Software\Microsoft\Windows\CurrentVersion\Uninstall\$5" "" PreviousInstallLocation
        !insertmacro RestorePrior "Software\Microsoft\Windows\CurrentVersion\Uninstall\$5" "" PreviousVersion
      ${EndIf}
      Goto no_previous
    skip_unavailable:
      WriteINIStr "$PLUGINSDIR\unavailable.ini" "roots" "$1" "1"
      Goto scan_registered
    no_previous:
    ${If} $RecoveredRoot == ""
      DeleteRegValue HKCU "${APPSTATE}" "InstallLocation"
      DeleteRegValue HKCU "${APPSTATE}" "DisplayVersion"
      DeleteRegValue HKCU "${APPSTATE}" "PreviousInstallLocation"
      DeleteRegValue HKCU "${APPSTATE}" "PreviousVersion"
      DeleteRegKey /ifempty HKCU "${APPSTATE}"
    ${EndIf}
  ${EndIf}
  ; Honor the journal only while its registered successor remains the healthy
  ; current default. It authorizes exclusion of the recorded predecessor only.
  !if "${ProductId}" == "Shuicanmou2Acceptance"
    ReadRegStr $R3 HKCU "$CopyKey" "ShellHandoffSuccessor"
    ${If} $R3 != ""
      ReadRegStr $R4 HKCU "Software\Microsoft\Windows\CurrentVersion\Uninstall\$R3" "InstallLocation"
      ReadRegStr $R5 HKCU "${APPSTATE}" "InstallLocation"
      ${If} $R4 != ""
      ${AndIf} $R4 == $R5
      ${AndIf} ${FileExists} "$R4\税参谋2.0.exe"
        ${If} ${FileExists} "$R4\卸载测试版.exe"
        ${OrIf} ${FileExists} "$R4\卸载税参谋2.0.exe"
          ReadRegStr $R6 HKCU "$CopyKey" "PreviousInstallLocation"
          ${If} $R6 != ""
            ClearErrors
            WriteINIStr "$PLUGINSDIR\unavailable.ini" "roots" "$R6" "1"
            ${If} ${Errors}
              SetErrorLevel 20
              Abort
            ${EndIf}
          ${EndIf}
        ${EndIf}
      ${EndIf}
    ${EndIf}
  !endif
  ${GetFileName} "$CopyKey" $R2
  nsExec::Exec '"$PLUGINSDIR\shortcut-reader.exe" --remove-links "$R2" "${ProductId}" "${AppName}" "$INSTDIR" "$DESKTOP" "$SMPROGRAMS" "$CopyLabel" "$PLUGINSDIR\unavailable.ini" "$RecoveredRoot" "$7"'
  Pop $R4
  ${If} $R4 != "0"
    MessageBox MB_ICONSTOP "未能恢复原有快捷方式。请关闭税参谋后重试卸载，仍有问题请联系客服。" /SD IDOK
    SetErrorLevel 20
    Abort
  ${EndIf}
  DeleteRegKey HKCU "$CopyKey"
  Delete "$INSTDIR\installation.ini"
  Delete "$INSTDIR\${UninstallerName}"
  RMDir "$INSTDIR"
SectionEnd
