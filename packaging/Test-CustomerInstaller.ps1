param(
    [string]$InstallerPath = '',
    [string]$UpgradeFromInstaller = '',
    [string]$EvidenceRoot = '',
    [switch]$CleanMachine
)
$ErrorActionPreference = 'Stop'
. (Join-Path $PSScriptRoot 'WindowProbe.ps1')
if (-not [Environment]::Is64BitOperatingSystem) { throw 'This build requires 64-bit Windows.' }
if (-not $InstallerPath) { $InstallerPath = Join-Path $PSScriptRoot '..\CaishuiAnalysis-Preview-20260914-Fix1-Setup.exe' }
$InstallerPath = [IO.Path]::GetFullPath($InstallerPath)
if (-not (Test-Path -LiteralPath $InstallerPath -PathType Leaf)) { throw 'Installer not found.' }
$uninstallKey = 'HKCU:\Software\Microsoft\Windows\CurrentVersion\Uninstall\CaishuiAnalysisCustomerPreview_is1'
if (Test-Path -LiteralPath $uninstallKey) { throw 'The preview is already installed. Uninstall that preview before running the full install/uninstall verification. Existing installations were not changed.' }
if (-not $EvidenceRoot) {
    $EvidenceRoot = Join-Path ([Environment]::GetFolderPath('Desktop')) ('财税安装验收结果_' + (Get-Date -Format 'yyyyMMdd_HHmmss'))
}
$EvidenceRoot = [IO.Path]::GetFullPath($EvidenceRoot)
if (Test-Path -LiteralPath $EvidenceRoot) { throw 'Choose a new evidence directory.' }
[void](New-Item -ItemType Directory -Path $EvidenceRoot)
$testParent = [IO.Path]::GetFullPath((Join-Path $env:LOCALAPPDATA ('CaishuiInstallerValidation\' + [Guid]::NewGuid().ToString('N'))))
$installDir = Join-Path $testParent '财税安装 测试'
$registryBefore = @()
foreach ($registryPath in @('HKLM:\Software\Microsoft\Windows\CurrentVersion\Uninstall\*', 'HKLM:\Software\WOW6432Node\Microsoft\Windows\CurrentVersion\Uninstall\*', 'HKCU:\Software\Microsoft\Windows\CurrentVersion\Uninstall\*')) {
    $registryBefore += @(Get-ItemProperty -Path $registryPath -ErrorAction SilentlyContinue | Where-Object { $_.DisplayName -match 'Python|Qt |MinGW|Rust|Visual Studio' } | Select-Object -ExpandProperty DisplayName)
}
$originalEnvironment = @{}
Get-ChildItem Env: | ForEach-Object { $originalEnvironment[$_.Name] = $_.Value }
$developerCommands = @(Get-Command python.exe,qmake.exe,gcc.exe,cargo.exe -ErrorAction SilentlyContinue | Where-Object { $_.Source -notmatch '\\Microsoft\\WindowsApps\\' } | Select-Object -ExpandProperty Name)
$result = [ordered]@{ schemaVersion = 1; status = 'running'; cleanMachineDeclared = [bool]$CleanMachine; developerCommandsBefore = $developerCommands; developerAppsBefore = $registryBefore; environmentIsolated = $false; installed = $false; desktopShortcut = $false; uiResponsive = $false; analysisAndExports = $false; manifestAndFormats = $false; uninstalled = $false; reportsRetained = $false }
$result.operatingSystem = (Get-CimInstance Win32_OperatingSystem | Select-Object Caption,Version,OSArchitecture)
$utf8 = New-Object System.Text.UTF8Encoding($false)
function Save-Result { [IO.File]::WriteAllText((Join-Path $EvidenceRoot 'installer-result.json'), ($result | ConvertTo-Json -Depth 8), $utf8) }
if ($CleanMachine -and ($developerCommands.Count -gt 0 -or $registryBefore.Count -gt 0)) {
    $result.status = 'precondition-failed'
    $result.error = 'Developer tools were detected. Use a clean Windows machine, or run without -CleanMachine for a local isolated test.'
    Save-Result
    Write-Host $result.error -ForegroundColor Red
    exit 2
}
function Run-Quiet([string]$File, [string[]]$Arguments, [int]$Seconds = 600) {
    $logId = [Guid]::NewGuid().ToString('N').Substring(0, 8)
    $startInfo = New-Object System.Diagnostics.ProcessStartInfo
    $startInfo.FileName = $File
    $startInfo.Arguments = $Arguments -join ' '
    $startInfo.WorkingDirectory = $EvidenceRoot
    $startInfo.UseShellExecute = $false
    $startInfo.CreateNoWindow = $true
    $startInfo.WindowStyle = [System.Diagnostics.ProcessWindowStyle]::Hidden
    $startInfo.RedirectStandardOutput = $true
    $startInfo.RedirectStandardError = $true
    $process = New-Object System.Diagnostics.Process
    $process.StartInfo = $startInfo
    try {
        [void]$process.Start()
        $stdout = $process.StandardOutput.ReadToEndAsync()
        $stderr = $process.StandardError.ReadToEndAsync()
        if (-not $process.WaitForExit($Seconds * 1000)) { $process.Kill(); throw 'Verification process timed out.' }
        [IO.File]::WriteAllText((Join-Path $EvidenceRoot ($logId + '-stdout.txt')), $stdout.Result, $utf8)
        [IO.File]::WriteAllText((Join-Path $EvidenceRoot ($logId + '-stderr.txt')), $stderr.Result, $utf8)
        if ($process.ExitCode -ne 0) { throw ('Process failed, exit=' + $process.ExitCode + ': ' + [IO.Path]::GetFileName($File)) }
    }
    finally { $process.Dispose() }
}
$mainProcess = $null
$exportedReports = @()
try {
    Save-Result
    Write-Host '1/6 Installing the preview into an isolated Chinese/space path...'
    if ($UpgradeFromInstaller) {
        Run-Quiet ([IO.Path]::GetFullPath($UpgradeFromInstaller)) @('/VERYSILENT','/SUPPRESSMSGBOXES','/NORESTART',('/DIR="' + $installDir + '"'))
        # Reproduce an older client's ANSI config before the upgrade overwrites it.
        $legacyConfig = "[runtime]`npythonPath=Z:/旧电脑/python.exe`ntemplateDirectory=Z:/旧电脑/templates`n[themes]`nfinancial=color`ntax=color`n"
        [IO.File]::WriteAllBytes((Join-Path $installDir 'legacy-ppt.ini'), [Text.Encoding]::GetEncoding(936).GetBytes($legacyConfig))
        $result.upgradeFrom = (Get-ItemProperty -LiteralPath $uninstallKey).DisplayVersion
    }
    Run-Quiet $InstallerPath @('/VERYSILENT','/SUPPRESSMSGBOXES','/NORESTART',('/DIR="' + $installDir + '"'),('/LOG="' + (Join-Path $EvidenceRoot 'install.log') + '"'))
    if (-not (Test-Path -LiteralPath (Join-Path $installDir 'caishui-ui-shell.exe'))) { throw 'Installed EXE missing.' }
    $result.installed = $true
    $result.installedVersion = (Get-ItemProperty -LiteralPath $uninstallKey).DisplayVersion
    $pptConfig = [IO.File]::ReadAllText((Join-Path $installDir 'legacy-ppt.ini'))
    if ($pptConfig -notmatch '(?m)^pythonPath=runtime/python/python.exe\r?$' -or $pptConfig -notmatch '(?m)^templateDirectory=templates/ppt\r?$') { throw 'Installer did not write portable PPT paths.' }
    $result.relativePptPaths = $true
    $shortcutPath = Join-Path ([Environment]::GetFolderPath('Desktop')) '财税分析工具（客户验证版）.lnk'
    $shortcut = (New-Object -ComObject WScript.Shell).CreateShortcut($shortcutPath)
    if ($shortcut.TargetPath -ne (Join-Path $installDir 'caishui-ui-shell.exe')) { throw 'Desktop shortcut does not point to the installed EXE.' }
    $result.desktopShortcut = $true
    # Only child processes inherit this sanitized environment. The user's system
    # environment, developer installs and old application directories are untouched.
    Get-ChildItem Env: | Where-Object { $_.Name -match '^(SYY_|PYTHON|QT_|QML|VIRTUAL_ENV|CONDA|MPL)' } | ForEach-Object { Remove-Item -LiteralPath ('Env:' + $_.Name) }
    $env:Path = "$env:WINDIR\System32;$env:WINDIR;$env:WINDIR\System32\Wbem;$env:WINDIR\System32\WindowsPowerShell\v1.0"
    $result.environmentIsolated = $true
    Save-Result
    Write-Host '2/6 Starting the installed application and checking its runtime DLLs...'
    $mainProcess = Start-Process -FilePath (Join-Path $installDir 'caishui-ui-shell.exe') -WorkingDirectory $EvidenceRoot -WindowStyle Hidden -PassThru
    [void]$mainProcess.WaitForInputIdle(15000)
    Start-Sleep -Seconds 2
    $mainProcess.Refresh()
    if ($mainProcess.HasExited -or [CaishuiWindowProbe]::Check($mainProcess.Id, $false) -lt 1) { throw 'Installed GUI failed to start responsively.' }
    $modules = @([CaishuiWindowProbe]::ModulePaths($mainProcess.Id) | Where-Object { [IO.Path]::GetFileName($_) -match '^(Qt5|libgcc|libstdc|libwinpthread)' })
    if ($modules.Count -lt 3) { throw 'Cannot verify deployed Qt runtime modules.' }
    foreach ($module in $modules) {
        if (-not $module.StartsWith($installDir + '\', [StringComparison]::OrdinalIgnoreCase)) { throw 'An application runtime DLL loaded from outside the install directory.' }
    }
    $result.uiResponsive = $true
    [void][CaishuiWindowProbe]::Check($mainProcess.Id, $true)
    if (-not $mainProcess.WaitForExit(10000)) { $mainProcess.Kill() }
    $mainProcess = $null
    Save-Result
    Write-Host '3/6 Checking every installed file and the PDF parser...'
    $python = Join-Path $installDir 'runtime\python\python.exe'
    $checker = Join-Path $PSScriptRoot 'verify-installed-files.py'
    Run-Quiet $python @('-I','-B',('"'+$checker+'"'),'--program',('"'+$installDir+'"'),'--result',('"'+(Join-Path $EvidenceRoot 'files-before.json')+'"'))
    Write-Host '4/6 Running real Excel analysis and four HTML/PPTX exports (may take several minutes)...'
    $reportResult = Join-Path $EvidenceRoot 'analysis-result.json'
    Run-Quiet (Join-Path $installDir 'caishui-ui-shell.exe') @('--verify-install',('"'+(Join-Path $PSScriptRoot 'synthetic-financial.xlsx')+'"'),('"'+$reportResult+'"')) 600
    $analysis = Get-Content -LiteralPath $reportResult -Raw -Encoding UTF8 | ConvertFrom-Json
    if ($analysis.status -ne 'passed') { throw 'Application analysis verification did not pass.' }
    $exportedReports = @($analysis.reports | Select-Object -ExpandProperty path)
    $result.analysisAndExports = $true
    Save-Result
    Write-Host '5/6 Checking PPTX structure, offline HTML assets and library hashes...'
    Run-Quiet $python @('-I','-B',('"'+$checker+'"'),'--program',('"'+$installDir+'"'),'--reports',('"'+$reportResult+'"'),'--result',('"'+(Join-Path $EvidenceRoot 'formats-result.json')+'"'))
    $result.manifestAndFormats = $true
}
catch {
    $result.status = 'failed'
    $result.error = $_.Exception.Message
    Write-Host ('FAILED: ' + $result.error) -ForegroundColor Red
}
finally {
    if ($mainProcess -and -not $mainProcess.HasExited) { [void][CaishuiWindowProbe]::Check($mainProcess.Id, $true); if (-not $mainProcess.WaitForExit(5000)) { $mainProcess.Kill() } }
    Write-Host '6/6 Uninstalling the test installation; generated reports will be preserved...'
    $uninstaller = Join-Path $installDir 'unins000.exe'
    if (Test-Path -LiteralPath $uninstaller) {
        try { Run-Quiet $uninstaller @('/VERYSILENT','/SUPPRESSMSGBOXES','/NORESTART',('/LOG="'+(Join-Path $EvidenceRoot 'uninstall.log')+'"')) } catch { $result.status = 'failed'; $result.uninstallError = $_.Exception.Message }
    }
    Start-Sleep -Seconds 2
    $result.uninstalled = (-not (Test-Path -LiteralPath (Join-Path $installDir 'caishui-ui-shell.exe'))) -and (-not (Test-Path -LiteralPath $uninstallKey)) -and (-not (Test-Path -LiteralPath (Join-Path ([Environment]::GetFolderPath('Desktop')) '财税分析工具（客户验证版）.lnk')))
    $result.reportsRetained = $exportedReports.Count -eq 4 -and @($exportedReports | Where-Object { -not (Test-Path -LiteralPath $_) }).Count -eq 0
    if ($result.status -ne 'failed') { $result.status = if ($result.uninstalled -and $result.reportsRetained) { 'passed' } else { 'failed' } }
    foreach ($name in $originalEnvironment.Keys) { [Environment]::SetEnvironmentVariable($name, $originalEnvironment[$name], 'Process') }
    Save-Result
}
Write-Host ('Results: ' + $EvidenceRoot)
if ($result.status -ne 'passed') { exit 1 }
Write-Host 'PASS: install, standalone runtime, analysis, reports, library and uninstall. Install the setup normally when ready to use it.' -ForegroundColor Green
