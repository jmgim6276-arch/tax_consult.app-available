param([Parameter(Mandatory=$true)][string]$ExpectedExeHash,
      [Parameter(Mandatory=$true)][string]$CaptureDirectory)
$ErrorActionPreference='Stop'
$repoRoot=[IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
$devRoot=[IO.Path]::GetFullPath((Join-Path $repoRoot '../..'))
$exe=Join-Path $repoRoot 'build/invoice-processing-main/release/invoice-processing-main-test.exe'
$hash=(Get-FileHash -LiteralPath $exe -Algorithm SHA256).Hash.ToLowerInvariant()
if($hash -ne $ExpectedExeHash){throw 'EXE identity differs from coordinated native slot'}
$evidence=[IO.Path]::GetFullPath($CaptureDirectory)
if(Test-Path -LiteralPath $evidence){throw 'Evidence directory exists; no automatic rerun'}
[void](New-Item -ItemType Directory -Path $evidence)
$info=New-Object Diagnostics.ProcessStartInfo
$info.FileName=$exe
$info.Arguments='actualQueuedImportAndGeometry'
$info.WorkingDirectory=$repoRoot
$info.UseShellExecute=$false
$info.CreateNoWindow=$true
$info.RedirectStandardOutput=$true
$info.RedirectStandardError=$true
$info.EnvironmentVariables['PATH']=(Join-Path $devRoot 'toolchains/Qt/5.9/mingw53_32/bin')+';'+(Join-Path $devRoot 'toolchains/Qt/Tools/mingw530_32/bin')+';'+$env:PATH
$info.EnvironmentVariables['QT_PLUGIN_PATH']=Join-Path $devRoot 'toolchains/Qt/5.9/mingw53_32/plugins'
$info.EnvironmentVariables['QT_QPA_PLATFORM']='windows'
$info.EnvironmentVariables['QT_LOGGING_TO_CONSOLE']='1'
$info.EnvironmentVariables['INVOICE_MAIN_CAPTURE_DIR']=$evidence
$info.EnvironmentVariables['INVOICE_TEST_FIXTURES']=Join-Path $repoRoot 'build/invoice-processing-data/fixtures'
$info.EnvironmentVariables['SYY_EXCEL_PARSER_PATH']=Join-Path $devRoot 'packages/Caishui_20261017_invoice_stage1_03/program/excel-parser.exe'
$info.EnvironmentVariables['SYY_LIBRARY_PATH']=Join-Path $devRoot 'packages/Caishui_20261017_invoice_stage1_03/program/library'
$proc=New-Object Diagnostics.Process
$proc.StartInfo=$info
$started=[DateTimeOffset]::Now
$clock=[Diagnostics.Stopwatch]::StartNew()
$ownedProcessId=0
$timedOut=$false
$forced=$false
$released=$false
$exitCode=$null
$errors=@()
$stdout=$null
$stderr=$null
function Remaining([int]$maximum) { return [Math]::Max(0,[Math]::Min($maximum,19000-[int]$clock.ElapsedMilliseconds)) }
try {
    [void]$proc.Start();$ownedProcessId=$proc.Id
    $stdout=$proc.StandardOutput.ReadToEndAsync();$stderr=$proc.StandardError.ReadToEndAsync()
    $timedOut=-not $proc.WaitForExit((Remaining 14000))
} catch {
    $errors += $_.Exception.Message
} finally {
    if($ownedProcessId -and -not $proc.HasExited){
        $forced=$true
        $killer=New-Object Diagnostics.Process
        $killer.StartInfo.FileName="$env:SystemRoot/System32/taskkill.exe"
        $killer.StartInfo.Arguments="/PID $ownedProcessId /T /F"
        $killer.StartInfo.UseShellExecute=$false
        $killer.StartInfo.CreateNoWindow=$true
        try {
            if((Remaining 1) -gt 0){
                [void]$killer.Start()
                if(-not $killer.WaitForExit((Remaining 2000))){$killer.Kill();$errors+='taskkill helper timed out'}
            } else {$errors+='no remaining cleanup budget'}
            [void]$proc.WaitForExit((Remaining 2000))
        } catch {$errors += $_.Exception.Message}
        finally {$killer.Dispose()}
    }
    $released=$ownedProcessId -and $proc.HasExited
    if($released){$exitCode=$proc.ExitCode}else{$errors+='owned test process was not released'}
    foreach($channel in @('stdout','stderr')) {
        $task=if($channel -eq 'stdout'){$stdout}else{$stderr}
        $content='Output unavailable before deadline'
        try {
            if($task -and $task.IsCompleted){$content=$task.GetAwaiter().GetResult()}
            else {$errors += "$channel read incomplete; did not block"}
            [IO.File]::WriteAllText((Join-Path $evidence ($channel+'.log')),$content)
        } catch {$errors += $_.Exception.Message}
    }
    $imageCount=@(Get-ChildItem -LiteralPath $evidence -Filter '*.png').Count
    if($imageCount -ne 4){$errors+='expected exactly four screenshots'}
    if($clock.ElapsedMilliseconds -gt 20000){$errors+='total deadline exceeded'}
    $record=[ordered]@{slot='I92-SUPPLEMENT-20261018-R1';exe=$exe;sha256=$hash;pid=$ownedProcessId;exitCode=$exitCode;timedOut=$timedOut;released=$released;forced=$forced;elapsedMs=$clock.ElapsedMilliseconds;error=($errors -join '; ');platform='windows';started=$started.ToString('o');finished=[DateTimeOffset]::Now.ToString('o');imageCount=$imageCount}
    $record | ConvertTo-Json | Set-Content -LiteralPath (Join-Path $evidence 'process.json') -Encoding UTF8
    Write-Output ($record | ConvertTo-Json -Compress)
    $proc.Dispose()
}
if($timedOut -or -not $released -or $exitCode -ne 0 -or $errors.Count){exit 1}
