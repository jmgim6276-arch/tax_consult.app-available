param([Parameter(Mandatory=$true)][string]$StartId)
$ErrorActionPreference='Stop'
$root='C:/Users/10255/.codex/worktrees/caishui-invoice-uplift-20261014'
$exe="$root/build/invoice-uplift-panel-test/release/invoice-uplift-panel-test.exe"
$destination="$root/build/invoice-uplift-evidence/visual-vat-20261016"
if(Test-Path -LiteralPath $destination){throw 'Preserve existing evidence; no repeat captures'}
if((Get-FileHash -LiteralPath $exe -Algorithm SHA256).Hash.ToLower() -ne '7ecddc8888753e501cfab064f259d1aa28c17217c7c118fa626077e8ed076624'){throw 'Test identity changed'}
if((& git -C $root rev-parse HEAD) -ne '17e4a15dd602c2d0f679ef87d6134d5b922d6c5e'){throw 'Source identity changed'}
if((& git -C $root status --porcelain -- app tests)){throw 'Uncommitted app/tests inputs'}
New-Item -ItemType Directory -Path $destination | Out-Null
$record=[ordered]@{startId=$StartId;startedUtc=[DateTime]::UtcNow.ToString('o');endedUtc=$null;pid=$null;exitCode=$null;error=$null;released=$false;actualPngCount=0;expectedGrabCalls=8;sourceGrabLines='406,411,414 each twice;417,419 once'}
$original=@{}
$names=@('PATH','QT_QPA_PLATFORM','SYY_REDUCE_MOTION','SYY_LIBRARY_PATH','SYY_INVOICE_UPLIFT_CAPTURE')
$names+=@(Get-ChildItem Env: | Where-Object {$_.Name -match '(?i)^SYY_.*(CAPTURE|SCREENSHOT)'} | ForEach-Object {$_.Name})
foreach($name in ($names | Select-Object -Unique)){$original[$name]=[Environment]::GetEnvironmentVariable($name,'Process')}
foreach($name in $original.Keys){if($name -match '(?i)^SYY_.*(CAPTURE|SCREENSHOT)'){[Environment]::SetEnvironmentVariable($name,$null,'Process')}}
$process=$null
try {
$env:PATH='C:/Users/10255/Qt/5.9/mingw53_32/bin;C:/Users/10255/Qt/Tools/mingw530_32/bin;'+$env:PATH
$env:QT_QPA_PLATFORM='windows'
$env:SYY_REDUCE_MOTION='1'
$env:SYY_INVOICE_UPLIFT_CAPTURE=$destination
$env:SYY_LIBRARY_PATH='C:/Users/10255/Documents/财税分析工具验收/开票加点测算_内部候选_20261016_05/program/library'
$process=Start-Process -FilePath $exe -ArgumentList 'capture','-o',"$destination/qt-test.txt,txt" -WorkingDirectory $root -WindowStyle Hidden -PassThru
$handle=$process.Handle
$record.pid=$process.Id
$process.Id | Set-Content -LiteralPath "$destination/owned-pid.txt"
    if(-not $process.WaitForExit(180000)){throw 'Capture batch exceeded 180 seconds'}
    $process.Refresh()
    $exitCode=$process.ExitCode
    $record.exitCode=$exitCode
    if($null -eq $exitCode){throw 'Null ExitCode is not success'}
    $images=@(Get-ChildItem -LiteralPath $destination -Filter '*.png')
    if($images.Count -ne 8){throw "Expected exactly 8 actual grabs; found $($images.Count)"}
    if($exitCode -ne 0){throw "QtTest exit $exitCode"}
    Get-Content -LiteralPath "$destination/qt-test.txt" -Tail 10
    Write-Output 'Capture exit 0; exactly 8 images; visual judgement pending'
} catch {$record.error=$_.Exception.Message} finally {
    try {
        if($process -and -not $process.HasExited){$process.Kill();if(-not $process.WaitForExit(5000)){throw 'Owned PID cleanup timed out'}}
        $record.released=(!$process -or $process.HasExited)
    } catch {$record.error=([string]$record.error)+'; cleanup: '+$_.Exception.Message;$record.released=$false}
    foreach($name in $original.Keys){[Environment]::SetEnvironmentVariable($name,$original[$name],'Process')}
    $record.actualPngCount=@(Get-ChildItem -LiteralPath $destination -Filter '*.png').Count
    $record.endedUtc=[DateTime]::UtcNow.ToString('o')
    $record | ConvertTo-Json -Depth 4 | Set-Content -LiteralPath "$destination/batch.json" -Encoding UTF8
}
$record | ConvertTo-Json -Depth 4
if($record.error -or -not $record.released){exit 1}
exit 0
