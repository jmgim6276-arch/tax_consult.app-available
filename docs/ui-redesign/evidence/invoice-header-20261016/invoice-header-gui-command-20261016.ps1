$env:INVOICE_GUI_START_ID='I68-NOCAP-20261016-B01'
$ErrorActionPreference='Stop'
$repo='C:/Users/10255/.codex/worktrees/caishui-next-68-invoice-tax'
Set-Location $repo
if ((git rev-parse HEAD) -ne 'd9330da5975ba505dcab6611a2eab83159d0c805') { throw 'HEAD changed' }
git diff --exit-code HEAD -- app tests
if ($LASTEXITCODE -ne 0) { throw 'Source changed' }
$exe=Join-Path $repo 'build/invoice-tax-panel-test/release/invoice-tax-panel-test.exe'
if ((Get-FileHash $exe).Hash -ne '1351F86DD091E49E6851EB480089501B2961E7834E4BFF2D1579AFDEC319C221') { throw 'EXE changed' }
$log=Join-Path $repo 'build/invoice-tax-panel-test/header-gui-20261016.txt'
$json=Join-Path $repo 'build/invoice-tax-panel-test/header-gui-20261016.json'
if ((Test-Path $log) -or (Test-Path $json)) { throw 'Preserve existing evidence' }
Get-ChildItem Env: | Where-Object {$_.Name -match 'CAPTURE|SCREENSHOT'} | ForEach-Object { [Environment]::SetEnvironmentVariable($_.Name,$null,'Process') }
$env:QT_QPA_PLATFORM='windows'
$env:SYY_SKIP_CAPTURE='1'
$env:QT_PLUGIN_PATH='C:/Users/10255/Qt/5.9/mingw53_32/plugins'
$env:QT_QPA_PLATFORM_PLUGIN_PATH='C:/Users/10255/Qt/5.9/mingw53_32/plugins/platforms'
$env:PATH='C:/Users/10255/Qt/5.9/mingw53_32/bin;C:/Windows/System32;C:/Windows'
$si=New-Object Diagnostics.ProcessStartInfo
$si.FileName=$exe
$si.Arguments='originalNumbersAndUnits originalFullText interactionAndLifecycle validationHelpAndExpiry layoutAndOptionalCapture -o '+$log+',txt'
$si.WorkingDirectory=$repo
$si.UseShellExecute=$false
$si.CreateNoWindow=$true
$si.WindowStyle=[Diagnostics.ProcessWindowStyle]::Hidden
$p=New-Object Diagnostics.Process
$p.StartInfo=$si
$result=@{source='d9330da5975ba505dcab6611a2eab83159d0c805';pid=$null;exit=$null;captures=0;timeout=$false;error=$null;released=$false;startId=$env:INVOICE_GUI_START_ID;utcStart=[DateTime]::UtcNow.ToString('o');exeSha256=(Get-FileHash $exe).Hash}
$ownedId=$null
try {
 if (!$result.startId) { throw 'Coordinator start ID required' }
 if (!$p.Start()) { throw 'Start failed' }
 $ownedId=$p.Id
 $result.pid=$ownedId
 if (!$p.WaitForExit(120000)) { $result.timeout=$true;throw 'Timeout' }
 $result.exit=$p.ExitCode
 Get-Content $log -Tail 12
 if ($p.ExitCode -ne 0) { throw 'Test failed' }
} catch {
 $result.error=$_.Exception.Message
} finally {
 try {
  if ($ownedId -and !$p.HasExited) { $p.Kill();if (!$p.WaitForExit(5000)) { throw 'Owned child not reaped' } }
  $result.released=(!$ownedId -or $p.HasExited)
  if ($ownedId -and $p.HasExited) { $result.exit=$p.ExitCode }
 } catch { $result.error=([string]$result.error)+'; cleanup: '+$_.Exception.Message }
 try { $p.Dispose() } catch { $result.error=([string]$result.error)+'; dispose: '+$_.Exception.Message }
 $result.utcEnd=[DateTime]::UtcNow.ToString('o')
 if (Test-Path $log) { $result.logSha256=(Get-FileHash $log).Hash }
 $result | ConvertTo-Json | Set-Content $json -Encoding UTF8
}
if ($result.error -or $null -eq $result.exit -or $result.exit -ne 0 -or !$result.released) { throw 'GUI batch failed; see JSON' }

