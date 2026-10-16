# Executed stage-5 probe snapshot: 32-bit PowerShell; requires prior passing stage-2/3 evidence in the original build/invoice-delivery directory.
param([Parameter(Mandatory=$true)][string]$SourceCommit,[Parameter(Mandatory=$true)][string]$ExpectedExeHash)
$ErrorActionPreference='Stop'
if ($SourceCommit -notmatch '^[a-f0-9]{40}$' -or $ExpectedExeHash -notmatch '^[a-f0-9]{64}$') { throw 'Explicit source and executable identities are required.' }
$candidateRoot='C:/Users/10255/Documents/财税分析工具验收/财税工资_开票缴税_20261014_01'
$candidateProgram=[IO.Path]::GetFullPath((Join-Path $candidateRoot 'program'))
$candidateExe=Join-Path $candidateProgram 'caishui-ui-shell.exe'
$evidenceRoot=$PSScriptRoot
$runtimeEvidence=Join-Path $evidenceRoot 'runtime-verification-5.json'
$installEvidence=Join-Path $evidenceRoot 'install-verification-3.json'
if (Test-Path -LiteralPath $runtimeEvidence) { throw 'Preserve existing runtime evidence; choose a new check name.' }
if (!(Test-Path -LiteralPath $installEvidence)) { throw 'Prior completed install evidence is required.' }
$exeHash=(Get-FileHash -LiteralPath $candidateExe -Algorithm SHA256).Hash.ToLowerInvariant()
if ($exeHash -ne $ExpectedExeHash) { throw 'Wrong candidate executable.' }
$env:Path=$candidateProgram+';C:/Windows/System32;C:/Windows'
$env:QT_PLUGIN_PATH=$candidateProgram
$env:QT_QPA_PLATFORM_PLUGIN_PATH=Join-Path $candidateProgram 'platforms'
$env:QT_QPA_PLATFORM='windows'
foreach($name in @('PYTHONHOME','PYTHONPATH','SYY_LIBRARY_PATH','SYY_EXCEL_PARSER_PATH','SYY_PDF_PARSER_PATH')) { [Environment]::SetEnvironmentVariable($name,$null,'Process') }
$result=[ordered]@{schemaVersion=1;sourceCommit=$SourceCommit;exeSha256=$exeHash;candidate=$candidateRoot;pathScope='candidate program and Windows only';healthExit=$null;installExit=$null;windowCreated=$false;windowResponded=$false;windowExit=$null;captures=0;status='running'}
function Save-Evidence { $result | ConvertTo-Json -Depth 7 | Set-Content -LiteralPath $runtimeEvidence -Encoding UTF8 }
function Run-Candidate([string[]]$runtimeArguments,[string]$label,[int]$timeout) {
    $startInfo=New-Object Diagnostics.ProcessStartInfo
    $startInfo.FileName=$candidateExe
    $startInfo.Arguments=[string]::Join(' ',$runtimeArguments)
    $startInfo.WorkingDirectory=$candidateProgram
    $startInfo.UseShellExecute=$false
    $startInfo.CreateNoWindow=$true
    $startInfo.WindowStyle=[Diagnostics.ProcessWindowStyle]::Hidden
    $startInfo.RedirectStandardOutput=$true
    $startInfo.RedirectStandardError=$true
    $ownedProcess=New-Object Diagnostics.Process
    $ownedProcess.StartInfo=$startInfo
    $ownedProcess.EnableRaisingEvents=$true
    if (!$ownedProcess.Start()) { throw 'Failed to start owned verification child.' }
    $stdoutTask=$ownedProcess.StandardOutput.ReadToEndAsync()
    $stderrTask=$ownedProcess.StandardError.ReadToEndAsync()
    $operationDeadline=[DateTime]::UtcNow.AddMilliseconds($timeout)
    while (!$ownedProcess.WaitForExit(1000)) {
        if ([DateTime]::UtcNow -ge $operationDeadline) { $ownedProcess.Kill();$ownedProcess.WaitForExit();throw ($label+' timed out; only the owned child was stopped.') }
    }
    $exitCode=$ownedProcess.ExitCode
    [IO.File]::WriteAllText((Join-Path $evidenceRoot ($label+'3.stdout.log')),$stdoutTask.Result)
    [IO.File]::WriteAllText((Join-Path $evidenceRoot ($label+'3.stderr.log')),$stderrTask.Result)
    $ownedProcess.Dispose()
    return $exitCode
}
Add-Type @'
using System;
using System.Runtime.InteropServices;
using System.Text;
public static class InvoiceRuntimeWindow {
 [StructLayout(LayoutKind.Sequential)] public struct RECT { public int Left,Top,Right,Bottom; }
 [DllImport("user32.dll")] public static extern uint GetWindowThreadProcessId(IntPtr h,out uint owner);
 [DllImport("user32.dll")] public static extern bool GetClientRect(IntPtr h,out RECT rect);
 [DllImport("user32.dll",SetLastError=true)] public static extern IntPtr SendMessageTimeout(IntPtr h,uint msg,IntPtr w,IntPtr l,uint flags,uint timeout,out IntPtr reply);
 [DllImport("user32.dll")] public static extern bool PostMessage(IntPtr h,uint msg,IntPtr w,IntPtr l);
 public delegate bool WindowCallback(IntPtr h,IntPtr l);
 [DllImport("user32.dll")] public static extern bool EnumWindows(WindowCallback callback,IntPtr l);
 [DllImport("user32.dll",CharSet=CharSet.Unicode)] public static extern int GetWindowText(IntPtr h,StringBuilder text,int count);
 public static string Title(IntPtr h) { var text=new StringBuilder(512);GetWindowText(h,text,text.Capacity);return text.ToString(); }
 public static IntPtr FindMain(uint pid) {
  IntPtr found=IntPtr.Zero;
  EnumWindows(delegate(IntPtr h,IntPtr l) {
   uint owner;GetWindowThreadProcessId(h,out owner);if(owner!=pid)return true;
   RECT rect;if(!GetClientRect(h,out rect) || rect.Right-rect.Left<1000)return true;
   if(!Title(h).Contains("0.2.0.914"))return true;
   found=h;return false;
  },IntPtr.Zero);
  return found;
 }
}
'@
try {
    $priorHealth=Get-Content -LiteralPath (Join-Path $evidenceRoot 'runtime-verification-2.json') -Raw | ConvertFrom-Json
    if ($priorHealth.sourceCommit -ne $SourceCommit -or $priorHealth.exeSha256 -ne $exeHash -or $priorHealth.healthExit -ne 0) { throw 'Prior passing health identity mismatch.' }
    $result.healthExit=0
    $result.healthEvidence='runtime-verification-2.json, explicit exit0; not rerun'
    Save-Evidence
    Write-Output ('HealthExit='+$result.healthExit)
    if ($result.healthExit -ne 0) { throw 'Package health failed.' }
    $priorInstall=Get-Content -LiteralPath (Join-Path $evidenceRoot 'runtime-verification-3.json') -Raw | ConvertFrom-Json
    $completedInstall=Get-Content -LiteralPath $installEvidence -Raw | ConvertFrom-Json
    if ($priorInstall.sourceCommit -ne $SourceCommit -or $priorInstall.exeSha256 -ne $exeHash -or $priorInstall.installExit -ne 0 -or $completedInstall.status -ne 'passed') { throw 'Prior passing install identity mismatch.' }
    $result.installExit=0
    $result.installEvidence='runtime-verification-3.json / install-verification-3.json, explicit exit0; not rerun'
    Save-Evidence
    Write-Output ('InstallExit='+$result.installExit)
    if ($result.installExit -ne 0) { throw 'Package install/export verification failed.' }
    $ownedWindow=Start-Process -FilePath $candidateExe -WorkingDirectory $candidateProgram -WindowStyle Hidden -PassThru
    [void]$ownedWindow.Handle
    try {
        $result.windowPid=$ownedWindow.Id
        $result.windowPath=$ownedWindow.Path
        $deadline=[DateTime]::UtcNow.AddSeconds(15)
        do { Start-Sleep -Milliseconds 100;$ownedWindow.Refresh();$mainHwnd=[InvoiceRuntimeWindow]::FindMain($ownedWindow.Id) } while (!$ownedWindow.HasExited -and $mainHwnd -eq [IntPtr]::Zero -and [DateTime]::UtcNow -lt $deadline)
        if ($ownedWindow.HasExited -or $mainHwnd -eq [IntPtr]::Zero) { throw 'Owned candidate did not create a main window with expected title and bounds.' }
        [uint32]$ownerId=0
        [void][InvoiceRuntimeWindow]::GetWindowThreadProcessId($mainHwnd,[ref]$ownerId)
        if ($ownerId -ne $ownedWindow.Id) { throw 'Window ownership mismatch.' }
        $result.windowPid=$ownedWindow.Id
        $result.windowTitle=[InvoiceRuntimeWindow]::Title($mainHwnd)
        $result.windowPath=$ownedWindow.Path
        if ($result.windowPath -ne $candidateExe -or $result.windowTitle -notlike '*财税*' -or $result.windowTitle -notlike '*0.2.0.914*') { throw 'Main window path or title mismatch.' }
        $rect=New-Object InvoiceRuntimeWindow+RECT
        if (![InvoiceRuntimeWindow]::GetClientRect($mainHwnd,[ref]$rect) -or ($rect.Right-$rect.Left) -lt 1000) { throw 'The owned handle is not the application main window.' }
        $result.windowCreated=$true
        $result.windowClient=@{width=($rect.Right-$rect.Left);height=($rect.Bottom-$rect.Top)}
        $result.loadedQtFromCandidate=@($ownedWindow.Modules | Where-Object { $_.ModuleName -like 'Qt5*.dll' } | ForEach-Object { $_.FileName.StartsWith($candidateProgram.TrimEnd('\')+'\',[StringComparison]::OrdinalIgnoreCase) })
        if ($result.loadedQtFromCandidate.Count -lt 3 -or $result.loadedQtFromCandidate -contains $false) { throw 'Qt module origin check failed.' }
        [IntPtr]$reply=[IntPtr]::Zero
        $response=[InvoiceRuntimeWindow]::SendMessageTimeout($mainHwnd,0,[IntPtr]::Zero,[IntPtr]::Zero,2,1000,[ref]$reply)
        $result.windowResponded=$response -ne [IntPtr]::Zero
        if (!$result.windowResponded) { throw 'Owned main window did not respond.' }
        [void][InvoiceRuntimeWindow]::PostMessage($mainHwnd,16,[IntPtr]::Zero,[IntPtr]::Zero)
        if (!$ownedWindow.WaitForExit(10000)) { throw 'Owned main window failed to close normally.' }
        $ownedWindow.Refresh();$result.windowExit=$ownedWindow.ExitCode
        if ($result.windowExit -ne 0) { throw 'Owned main window returned failure.' }
    } finally { if (!$ownedWindow.HasExited) { $ownedWindow.CloseMainWindow() | Out-Null;if (!$ownedWindow.WaitForExit(3000)) { $ownedWindow.Kill();$ownedWindow.WaitForExit() } } }
    $result.status='passed-local-with-inherited-resource-deviations'
} catch { $result.status='failed';$result.failure=$_.Exception.Message;throw } finally { Save-Evidence }
$result | ConvertTo-Json -Depth 7
