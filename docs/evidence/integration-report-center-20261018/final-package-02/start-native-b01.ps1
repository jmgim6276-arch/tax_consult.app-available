$ErrorActionPreference='Stop'
$root='C:\Users\22865\Documents\CaishuiDev\packages\Caishui_20261018_integrated_report_center_02'
$exe=Join-Path $root 'program\caishui-ui-shell.exe'
$expectedTitle='凯旋创智财税专家v3.  v0.2.0.914'
$plugin=Join-Path $root 'program\platforms\qwindows.dll'
$output=Join-Path $PSScriptRoot 'start-native-b01.json'
if(Test-Path -LiteralPath $output){throw 'Evidence exists'}
$expected='d27197de1ac9ebdb7aa6e9ef4cbbb11dabfbd95cf9b65f3a8a4901014e142d7a'
$manifestHash='bd0ece29bb154ed228e05b239d492fe1654bd929199401777da3225715972f03'
if((Get-FileHash -LiteralPath $exe).Hash.ToLowerInvariant() -ne $expected){throw 'EXE mismatch'}
if((Get-FileHash -LiteralPath (Join-Path $root 'manifest.json')).Hash.ToLowerInvariant() -ne $manifestHash){throw 'Manifest mismatch'}
if((Get-FileHash -LiteralPath $plugin).Hash.ToLowerInvariant() -ne '1e8bee94796446160d2f038cc4d3530fb878d86ae0d1864e13ade762be1a5d4f'){throw 'Plugin mismatch'}
if(Get-Process | Where-Object {$_.Path -eq $exe}){throw 'Candidate already running'}
$watch=[Diagnostics.Stopwatch]::StartNew()
$started=Get-Date
$owned=$null
$launcher=$null
$record=[ordered]@{entry=(Join-Path $root 'START_ABSOLUTE.cmd');manifestSha256=$manifestHash;exeSha256=$expected;pid=$null;wrapperPid=$null;wrapperReleased=$false;responsive=$false;title='';qtWindowsPlugin=$false;forced=$false;released=$false;exitCode=$null;error='';screenshots=0}
function Claim-Candidate {
    if(-not $script:owned){
        $found=@(Get-Process | Where-Object {$_.Path -eq $exe -and $_.StartTime -ge $started.AddSeconds(-1)})
        if($found.Count -eq 1){$script:owned=$found[0];$null=$script:owned.Handle;$record.pid=$script:owned.Id}
        elseif($found.Count -gt 1){throw 'Ambiguous candidate processes'}
    }
}
try {
    $launcher=Start-Process -FilePath $env:ComSpec -ArgumentList @('/d','/c',('"'+$record.entry+'" --no-pause')) -WindowStyle Hidden -PassThru
    $null=$launcher.Handle
    $record.wrapperPid=$launcher.Id
    while($watch.ElapsedMilliseconds -lt 10000){
        Claim-Candidate
        if($owned){$owned.Refresh();$record.title=$owned.MainWindowTitle;$record.lastObservedHandle=$owned.MainWindowHandle.ToInt64();if($owned.MainWindowHandle -ne 0 -and $record.title -eq $expectedTitle){break}}
        Start-Sleep -Milliseconds 100
    }
    if(-not $owned -or $owned.MainWindowHandle -eq 0 -or $record.title -ne $expectedTitle){throw 'Main window readiness timeout'}
    if(-not $launcher.HasExited -or $launcher.ExitCode -ne 0){throw 'Launcher failed'}
    $record.responsive=$owned.Responding
    $record.title=$owned.MainWindowTitle
    $record.qtWindowsPlugin=@($owned.Modules | Where-Object {$_.FileName -eq $plugin}).Count -eq 1
    if(-not $record.responsive -or $record.title -ne $expectedTitle -or -not $record.qtWindowsPlugin){throw 'Window/plugin check failed'}
    [void]$owned.CloseMainWindow()
    if(-not $owned.WaitForExit([Math]::Max(0,[Math]::Min(3000,18000-$watch.ElapsedMilliseconds)))){throw 'Close timeout'}
} catch {$record.error=$_.Exception.Message}
finally {
    # Even launcher failures can have started the exact, previously absent candidate.
    try {Claim-Candidate} catch {$record.error += '; '+$_.Exception.Message}
    foreach($process in @($owned,$launcher)){
        if($process){
            $process.Refresh()
            if(-not $process.HasExited){
                $record.forced=$true
                try {$process.Kill($true);[void]$process.WaitForExit([Math]::Max(0,[Math]::Min(2000,23000-$watch.ElapsedMilliseconds)))} catch {$record.error += '; '+$_.Exception.Message}
            }
        }
    }
    if($owned){$record.released=$owned.HasExited;if($owned.HasExited){$record.exitCode=$owned.ExitCode}}
    if($launcher){$record.wrapperReleased=$launcher.HasExited}
    $record.elapsedMs=$watch.ElapsedMilliseconds
    $record | ConvertTo-Json | Set-Content -LiteralPath $output -Encoding UTF8
    $record | ConvertTo-Json -Compress
}
if($record.error -or -not $record.released -or -not $record.wrapperReleased -or $record.forced -or $null -eq $record.exitCode -or $record.exitCode -ne 0 -or $record.elapsedMs -gt 25000){exit 1}
