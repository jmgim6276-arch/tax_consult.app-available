$env:INVOICE_GUI_START_ID='I68-PACKAGE-20261016-B01'
$ErrorActionPreference='Stop'
$repo='C:/Users/10255/.codex/worktrees/caishui-next-68-invoice-tax'
$candidate='C:/Users/10255/Documents/财税分析工具验收/财税工资_开票缴税_20261016_01'
$program=Join-Path $candidate 'program'
$exe=Join-Path $program 'caishui-ui-shell.exe'
$evidence=Join-Path $repo 'build/invoice-delivery/header-runtime-20261016.json'
$install=Join-Path $repo 'build/invoice-delivery/header-install-20261016.json'
if ((Test-Path $evidence) -or (Test-Path $install)) { throw 'Preserve evidence' }
Set-Location $repo
if ((git rev-parse HEAD) -ne 'd9330da5975ba505dcab6611a2eab83159d0c805') { throw 'HEAD changed' }
git diff --exit-code HEAD -- app tests
if ($LASTEXITCODE -ne 0) { throw 'Source changed' }
if ((Get-FileHash $exe).Hash -ne '8AFFBA8D2F7EA5D77628FFF0552BB8337B9F87DD6E99DE644A6F9728B0161C43') { throw 'EXE changed' }
$manifestPath=Join-Path $candidate 'manifest.json'
if ((Get-FileHash $manifestPath).Hash -ne '671266C19F27ECB3A0806700E51C2D069E1914C31C1FA78F58EA3E74D326A55C') {throw 'Manifest changed'}
$manifest=Get-Content $manifestPath -Raw -Encoding UTF8 | ConvertFrom-Json
if ($manifest.sourceCommit -ne 'd9330da5975ba505dcab6611a2eab83159d0c805') {throw 'Manifest source mismatch'}
$sample=Join-Path $candidate '匿名示例.xlsx'
$sampleEntry=@($manifest.auxiliaryFiles | Where-Object {$_.path -eq '匿名示例.xlsx'})
if ($sampleEntry.Count -ne 1 -or $sampleEntry[0].sha256 -ne 'ec0485edc85203e673ab49d99e0529b7d458bc4e2dcab4b62e37a0589168259f' -or (Get-FileHash $sample).Hash -ne $sampleEntry[0].sha256) {throw 'Sample mismatch'}
Get-ChildItem Env: | Where-Object {$_.Name -match 'CAPTURE|SCREENSHOT|^PYTHONHOME$|^PYTHONPATH$|^SYY_LIBRARY_PATH$|^SYY_EXCEL_PARSER_PATH$|^SYY_PDF_PARSER_PATH$'} | ForEach-Object {[Environment]::SetEnvironmentVariable($_.Name,$null,'Process')}
$env:PATH=$program+';C:/Windows/System32;C:/Windows'
$env:QT_QPA_PLATFORM='windows'
$env:QT_PLUGIN_PATH=$program
$env:QT_QPA_PLATFORM_PLUGIN_PATH=Join-Path $program 'platforms'
$result=@{source='d9330da5975ba505dcab6611a2eab83159d0c805';exeSha256=(Get-FileHash $exe).Hash;startId=$env:INVOICE_GUI_START_ID;utcStart=[DateTime]::UtcNow.ToString('o');error=$null;captures=0;operations=@()}
function Run-Owned([string]$name,[string]$arguments,[int]$timeout) {
 $op=@{name=$name;pid=$null;exit=$null;timeout=$false;released=$false;error=$null;utcStart=[DateTime]::UtcNow.ToString('o')}
 $si=New-Object Diagnostics.ProcessStartInfo
 $si.FileName=$exe;$si.Arguments=$arguments;$si.WorkingDirectory=$program;$si.UseShellExecute=$false;$si.CreateNoWindow=$true;$si.WindowStyle=[Diagnostics.ProcessWindowStyle]::Hidden
 $p=New-Object Diagnostics.Process;$p.StartInfo=$si
 try {
  if (!$p.Start()) { throw 'Start failed' };$op.pid=$p.Id
  if (!$p.WaitForExit($timeout)) {$op.timeout=$true;throw 'Timeout'}
  $op.exit=$p.ExitCode
  if ($op.exit -ne 0) {throw 'Nonzero exit'}
 } catch {$op.error=$_.Exception.Message} finally {
  try {
   if ($op.pid -and !$p.HasExited) {
    $cleanupDeadline=[DateTime]::UtcNow.AddSeconds(5)
    $killInfo=New-Object Diagnostics.ProcessStartInfo
    $killInfo.FileName='C:/Windows/System32/taskkill.exe';$killInfo.Arguments='/PID '+$op.pid+' /T /F';$killInfo.UseShellExecute=$false;$killInfo.CreateNoWindow=$true;$killInfo.WindowStyle=[Diagnostics.ProcessWindowStyle]::Hidden
    $killer=New-Object Diagnostics.Process;$killer.StartInfo=$killInfo
    try {if (!$killer.Start()) {throw 'Cleanup start failed'};if (!$killer.WaitForExit(3000)) {$killer.Kill();throw 'Cleanup timeout'}} finally {$killer.Dispose()}
    $remaining=[Math]::Max(0,[int]($cleanupDeadline-[DateTime]::UtcNow).TotalMilliseconds)
    if (!$p.WaitForExit($remaining)) {throw 'Child not reaped'}
   }
   $op.released=(!$op.pid -or $p.HasExited)
   if ($op.pid -and $p.HasExited) {$op.exit=$p.ExitCode}
  } catch {$op.error=([string]$op.error)+'; cleanup: '+$_.Exception.Message}
  try {$p.Dispose()} catch {$op.error=([string]$op.error)+'; dispose: '+$_.Exception.Message}
  $op.utcEnd=[DateTime]::UtcNow.ToString('o');$result.operations+=,$op
 }
 if ($op.error -or $null -eq $op.exit -or $op.exit -ne 0 -or !$op.released) {throw ($name+' failed')}
}

try {
 if (!$result.startId) {throw 'Coordinator start ID required'}
 Run-Owned 'health' '--update-health-check 0.2.0.914' 45000
 Run-Owned 'install' ('--verify-install "'+(Join-Path $candidate '匿名示例.xlsx')+'" "'+$install+'"') 180000
 if ((Get-Content $install -Raw | ConvertFrom-Json).status -ne 'passed') {throw 'Install evidence failed'}

} catch {$result.error=$_.Exception.Message} finally {
 $result.utcEnd=[DateTime]::UtcNow.ToString('o')
 $result | ConvertTo-Json -Depth 8 | Set-Content $evidence -Encoding UTF8
}
if ($result.error) {throw $result.error}
$result | ConvertTo-Json -Depth 8
