param(
    [Parameter(Mandatory=$true)][string]$ProgramDirectory,
    [Parameter(Mandatory=$true)][string]$LibraryDirectory,
    [Parameter(Mandatory=$true)][string]$TemplateDirectory,
    [Parameter(Mandatory=$true)][string]$PythonRuntime,
    [Parameter(Mandatory=$true)][string]$BuildPython,
    [Parameter(Mandatory=$true)][string]$InnoCompiler,
    [Parameter(Mandatory=$true)][string]$ChineseMessages,
    [Parameter(Mandatory=$true)][string]$QtRoot,
    [Parameter(Mandatory=$true)][string]$MingwRoot,
    [Parameter(Mandatory=$true)][string]$PdfNotices,
    [Parameter(Mandatory=$true)][string]$SyntheticWorkbook,
    [Parameter(Mandatory=$true)][string]$OutputRoot
)
$ErrorActionPreference = 'Stop'
$repo = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
$output = [IO.Path]::GetFullPath($OutputRoot)
if (Test-Path -LiteralPath $output) { throw 'Use a new output directory; existing packages are never deleted.' }
[void](New-Item -ItemType Directory -Path $output)
& $BuildPython (Join-Path $PSScriptRoot 'collect-preview-notices.py') --repo $repo --output (Join-Path $output 'notices')
if ($LASTEXITCODE -ne 0) { throw 'Dependency notice collection failed.' }
& $BuildPython (Join-Path $PSScriptRoot 'stage-preview-package.py') --repo $repo --program $ProgramDirectory --runtime $PythonRuntime --templates $TemplateDirectory --library $LibraryDirectory --output (Join-Path $output 'payload') --qt $QtRoot --mingw $MingwRoot --pdf-notices $PdfNotices --notices (Join-Path $output 'notices')
if ($LASTEXITCODE -ne 0) { throw 'Payload staging failed.' }
$delivery = Join-Path $output 'delivery'
$verification = Join-Path $delivery 'verification'
[void](New-Item -ItemType Directory -Path $verification -Force)
foreach ($name in @('Test-CustomerInstaller.ps1','WindowProbe.ps1','verify-installed-files.py','verify-local.cmd','verify-clean-windows.cmd')) {
    Copy-Item -LiteralPath (Join-Path $repo ('packaging\' + $name)) -Destination $verification
}
Copy-Item -LiteralPath $SyntheticWorkbook -Destination (Join-Path $verification 'synthetic-financial.xlsx')
Copy-Item -LiteralPath (Join-Path $repo 'packaging\preview-user-guide.txt') -Destination (Join-Path $delivery '使用说明.txt')
& $InnoCompiler ('/DPayloadDir=' + (Join-Path $output 'payload')) ('/DOutputDir=' + $delivery) ('/DChineseMessages=' + [IO.Path]::GetFullPath($ChineseMessages)) (Join-Path $repo 'packaging\customer-preview.iss')
if ($LASTEXITCODE -ne 0) { throw 'Installer compilation failed.' }
Get-FileHash -Algorithm SHA256 -LiteralPath (Join-Path $delivery 'CaishuiAnalysis-Preview-20260914-Fix1-Setup.exe')
Write-Output ('Installer ready for verification: ' + $delivery)
