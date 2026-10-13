param(
    [Parameter(Mandatory=$true)][string]$QtRoot,
    [Parameter(Mandatory=$true)][string]$MingwRoot,
    [ValidateSet('1', '1.25', '1.5')][string]$Scale = '1'
)
$ErrorActionPreference = 'Stop'
$taskRepo = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
$taskBuild = Join-Path $taskRepo 'build\reading-view-test'
New-Item -ItemType Directory -Force -Path $taskBuild | Out-Null
$taskOldPath = $env:PATH
$taskOldScale = $env:QT_SCALE_FACTOR
try {
    $env:PATH = "$(Join-Path $QtRoot 'bin');$(Join-Path $MingwRoot 'bin');$taskOldPath"
    $env:QT_SCALE_FACTOR = $Scale
    Push-Location -LiteralPath $taskBuild
    try {
        & (Join-Path $QtRoot 'bin\qmake.exe') (Join-Path $taskRepo 'tests\reading-view-test.pro') CONFIG+=release
        if ($LASTEXITCODE -ne 0) { throw 'qmake failed' }
        & (Join-Path $MingwRoot 'bin\mingw32-make.exe') -j2
        if ($LASTEXITCODE -ne 0) { throw 'Reading test compilation failed' }
        $taskProcess = Start-Process -FilePath "$taskBuild\release\reading-view-test.exe" -WorkingDirectory $taskBuild -WindowStyle Hidden -Wait -PassThru -RedirectStandardOutput "$taskBuild\test-$Scale.log" -RedirectStandardError "$taskBuild\test-$Scale-errors.log"
        Get-Content "$taskBuild\test-$Scale.log"
        Get-Content "$taskBuild\test-$Scale-errors.log"
        if ($taskProcess.ExitCode -ne 0) { throw "Reading tests failed: $($taskProcess.ExitCode)" }
    } finally { Pop-Location }
} finally {
    $env:PATH = $taskOldPath
    $env:QT_SCALE_FACTOR = $taskOldScale
}
