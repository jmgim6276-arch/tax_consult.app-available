param(
    [Parameter(Mandatory=$true)][string]$InstallerPath,
    [Parameter(Mandatory=$true)][string]$EvidenceRoot,
    [string]$Python = 'python'
)

$ErrorActionPreference = 'Stop'
. (Join-Path $PSScriptRoot '..\packaging\WindowProbe.ps1')
if (-not [Environment]::Is64BitOperatingSystem) { throw 'The installer requires 64-bit Windows.' }
$repoRoot = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
$installer = [IO.Path]::GetFullPath($InstallerPath)
$evidence = [IO.Path]::GetFullPath($EvidenceRoot)
$uninstallKey = 'HKCU:\Software\Microsoft\Windows\CurrentVersion\Uninstall\CaishuiAnalysisHostedPreview_is1'
$shortcutPath = Join-Path ([Environment]::GetFolderPath('Desktop')) '财税分析工具（账号试用版）.lnk'
if (-not (Test-Path -LiteralPath $installer -PathType Leaf)) { throw 'Installer missing.' }
if (Test-Path -LiteralPath $evidence) { throw 'Use a new evidence directory.' }
if ((Test-Path -LiteralPath $uninstallKey) -or (Test-Path -LiteralPath $shortcutPath)) {
    throw 'An existing hosted preview installation or shortcut was found; it was not changed.'
}

$localData = [IO.Path]::GetFullPath($env:LOCALAPPDATA).TrimEnd('\')
$testParent = [IO.Path]::GetFullPath((Join-Path $localData ('CaishuiHostedTest\' + [Guid]::NewGuid().ToString('N').Substring(0, 8))))
if (-not $testParent.StartsWith($localData + '\', [StringComparison]::OrdinalIgnoreCase)) {
    throw 'The test install target is outside LocalAppData.'
}
$installDir = Join-Path $testParent '财税 安装'
[void](New-Item -ItemType Directory -Path $evidence)
$result = [ordered]@{
    schemaVersion = 1
    status = 'running'
    installerSha256 = (Get-FileHash -Algorithm SHA256 -LiteralPath $installer).Hash
    testKind = 'local isolated install/uninstall'
    cleanWindowsTested = $false
    installDirectory = $installDir
    installed = $false
    desktopShortcut = $false
    installedFiles = $false
    bundledPython = $false
    uiResponsive = $false
    runtimeModulesBundled = $false
    unauthenticatedGate = $false
    uninstalled = $false
}
$utf8 = [Text.UTF8Encoding]::new($false)
function Save-Result {
    [IO.File]::WriteAllText((Join-Path $evidence 'installer-result.json'), ($result | ConvertTo-Json -Depth 5), $utf8)
}
function Run-Quiet([string]$File, [string[]]$Arguments) {
    $process = Start-Process -FilePath $File -ArgumentList $Arguments -WorkingDirectory $evidence -WindowStyle Hidden -Wait -PassThru
    if ($process.ExitCode -ne 0) { throw ([IO.Path]::GetFileName($File) + ' failed with exit ' + $process.ExitCode) }
}
$mainProcess = $null

try {
    Save-Result
    Run-Quiet $installer @('/VERYSILENT', '/SUPPRESSMSGBOXES', '/NORESTART', ('/DIR="' + $installDir + '"'), ('/LOG="' + (Join-Path $evidence 'install.log') + '"'))
    $app = Join-Path $installDir 'program\caishui-ui-shell.exe'
    $manifest = Join-Path $installDir 'manifest.json'
    if (-not (Test-Path -LiteralPath $app -PathType Leaf) -or -not (Test-Path -LiteralPath $manifest -PathType Leaf)) {
        throw 'The complete program layout was not installed.'
    }
    if (-not (Test-Path -LiteralPath $uninstallKey)) { throw 'The uninstall registration is missing.' }
    $result.installed = $true
    $result.installedVersion = (Get-ItemProperty -LiteralPath $uninstallKey).DisplayVersion
    $shortcut = (New-Object -ComObject WScript.Shell).CreateShortcut($shortcutPath)
    if ($shortcut.TargetPath -ne $app) { throw 'The desktop shortcut does not launch the installed program.' }
    $result.desktopShortcut = $true
    Save-Result

    & $Python (Join-Path $repoRoot 'tests\verify-smart-tax-internal.py') `
        --package $installDir --workbook (Join-Path $installDir 'samples\synthetic-financial.xlsx') `
        --evidence (Join-Path $evidence 'installed-files-and-health') --platform windows --account-gated
    if ($LASTEXITCODE -ne 0) { throw 'Installed files or Qt health check failed.' }
    $result.installedFiles = $true
    $bundledPython = Join-Path $installDir 'program\runtime\python\python.exe'
    & $bundledPython -I -B -c 'import sys; print(sys.version)' *> (Join-Path $evidence 'bundled-python.log')
    if ($LASTEXITCODE -ne 0) { throw 'Bundled Python runtime failed to start.' }
    $result.bundledPython = $true
    Save-Result

    $mainProcess = Start-Process -FilePath $app -WorkingDirectory $evidence -WindowStyle Hidden -PassThru
    [void]$mainProcess.WaitForInputIdle(15000)
    Start-Sleep -Seconds 3
    $mainProcess.Refresh()
    if ($mainProcess.HasExited -or [CaishuiWindowProbe]::Check($mainProcess.Id, $false) -lt 1) {
        throw 'Installed login window did not become responsive.'
    }
    $result.uiResponsive = $true
    $runtimeModules = @([CaishuiWindowProbe]::ModulePaths($mainProcess.Id) | Where-Object {
        [IO.Path]::GetFileName($_) -match '^(Qt5|libgcc|libstdc|libwinpthread)'
    })
    if ($runtimeModules.Count -lt 3) { throw 'Qt runtime modules were not visible in the installed process.' }
    foreach ($module in $runtimeModules) {
        if (-not $module.StartsWith($installDir + '\', [StringComparison]::OrdinalIgnoreCase)) {
            throw 'An application runtime module loaded from outside the installation.'
        }
    }
    $result.runtimeModulesBundled = $true
    [void][CaishuiWindowProbe]::Check($mainProcess.Id, $true)
    if (-not $mainProcess.WaitForExit(10000)) { $mainProcess.Kill(); [void]$mainProcess.WaitForExit(5000) }
    $mainProcess = $null
    Save-Result

    & $Python (Join-Path $repoRoot 'tests\verify-hosted-gate.py') `
        --package $installDir --evidence (Join-Path $evidence 'installed-login-gate')
    if ($LASTEXITCODE -ne 0) { throw 'Installed login gate check failed.' }
    $result.unauthenticatedGate = $true
    $result.status = 'passed_pending_uninstall'
}
catch {
    $result.status = 'failed'
    $result.error = $_.Exception.Message
}
finally {
    if ($mainProcess -and -not $mainProcess.HasExited) {
        [void][CaishuiWindowProbe]::Check($mainProcess.Id, $true)
        if (-not $mainProcess.WaitForExit(5000)) { $mainProcess.Kill(); [void]$mainProcess.WaitForExit(5000) }
    }
    $uninstaller = Join-Path $installDir 'unins000.exe'
    if (Test-Path -LiteralPath $uninstaller -PathType Leaf) {
        try {
            Run-Quiet $uninstaller @('/VERYSILENT', '/SUPPRESSMSGBOXES', '/NORESTART', ('/LOG="' + (Join-Path $evidence 'uninstall.log') + '"'))
        }
        catch {
            $result.status = 'failed'
            $result.uninstallError = $_.Exception.Message
        }
    }
    $result.uninstalled = (-not (Test-Path -LiteralPath (Join-Path $installDir 'program\caishui-ui-shell.exe'))) -and
        (-not (Test-Path -LiteralPath $uninstallKey)) -and (-not (Test-Path -LiteralPath $shortcutPath))
    if ($result.status -eq 'passed_pending_uninstall') {
        $result.status = if ($result.uninstalled) { 'passed' } else { 'failed' }
    }
    Save-Result
}

Write-Output ('Installer test: ' + $result.status + '; evidence: ' + $evidence)
if ($result.status -ne 'passed') { exit 1 }
