param([string]$PackageRoot = 'C:\Users\22865\Desktop\Caishui_20261016_02_transfer_02\Caishui_20261016_02')
$ErrorActionPreference = 'Stop'
$evidenceRoot = $PSScriptRoot
$appExe = Join-Path $PackageRoot 'program\caishui-ui-shell.exe'
function Invoke-Verification([string]$Name, [string]$Arguments, [int]$TimeoutSeconds) {
    $started = [DateTimeOffset]::Now
    $info = New-Object System.Diagnostics.ProcessStartInfo
    $info.FileName = $appExe
    $info.Arguments = $Arguments
    $info.WorkingDirectory = $evidenceRoot
    $info.UseShellExecute = $false
    $info.CreateNoWindow = $true
    $info.RedirectStandardOutput = $true
    $info.RedirectStandardError = $true
    $info.EnvironmentVariables['QT_QPA_PLATFORM'] = 'offscreen'
    $info.EnvironmentVariables['PYTHONDONTWRITEBYTECODE'] = '1'
    $info.EnvironmentVariables['MPLCONFIGDIR'] = Join-Path $evidenceRoot 'matplotlib-cache'
    $info.EnvironmentVariables['PATH'] = "$env:SystemRoot\System32;$env:SystemRoot;$env:SystemRoot\System32\Wbem"
    $proc = New-Object System.Diagnostics.Process
    $proc.StartInfo = $info
    [void]$proc.Start()
    $ownedProcessId = $proc.Id
    $stdoutTask = $proc.StandardOutput.ReadToEndAsync()
    $stderrTask = $proc.StandardError.ReadToEndAsync()
    $timedOut = -not $proc.WaitForExit($TimeoutSeconds * 1000)
    if ($timedOut) { & "$env:SystemRoot\System32\taskkill.exe" /PID $ownedProcessId /T /F | Out-Null; $proc.WaitForExit() }
    $stdout = $stdoutTask.GetAwaiter().GetResult()
    $stderr = $stderrTask.GetAwaiter().GetResult()
    [IO.File]::WriteAllText((Join-Path $evidenceRoot "$Name.stdout.txt"), $stdout, [Text.Encoding]::UTF8)
    [IO.File]::WriteAllText((Join-Path $evidenceRoot "$Name.stderr.txt"), $stderr, [Text.Encoding]::UTF8)
    $record = [ordered]@{name=$Name;started=$started.ToString('o');finished=[DateTimeOffset]::Now.ToString('o');pid=$ownedProcessId;exitCode=$proc.ExitCode;timedOut=$timedOut;released=$proc.HasExited;platform='offscreen';systemPathOnly=$true;arguments=$Arguments;exeSha256=(Get-FileHash -LiteralPath $appExe -Algorithm SHA256).Hash.ToLowerInvariant()}
    $record | ConvertTo-Json | Set-Content -LiteralPath (Join-Path $evidenceRoot "$Name.process.json") -Encoding UTF8
    $proc.Dispose()
    Write-Output ($record | ConvertTo-Json -Compress)
    if ($timedOut -or $record.exitCode -ne 0) { throw "$Name failed; see local evidence" }
}
Invoke-Verification 'health' '--update-health-check 0.2.0.914' 50
$sample = Join-Path $PackageRoot '匿名示例.xlsx'
$installEvidence = Join-Path $evidenceRoot 'install-result.json'
if (Test-Path -LiteralPath $installEvidence) { throw 'Evidence already exists; do not overwrite a previous run.' }
Invoke-Verification 'install' ('--verify-install "' + $sample + '" "' + $installEvidence + '"') 150
Get-Content -LiteralPath $installEvidence -Encoding UTF8
