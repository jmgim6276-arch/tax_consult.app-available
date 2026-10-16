param([Parameter(Mandatory=$true)][ValidatePattern('^GUI-80-[A-Za-z0-9-]+$')][string]$StartId)
$ErrorActionPreference='Stop'
Add-Type @'
using System;
using System.Text;
using System.Collections.Generic;
using System.Runtime.InteropServices;
public static class LoanWindowProbe {
 [StructLayout(LayoutKind.Sequential,CharSet=CharSet.Unicode)] struct ModuleEntry {
  public uint dwSize,th32ModuleID,th32ProcessID,GlblcntUsage,ProccntUsage;
  public IntPtr modBaseAddr; public uint modBaseSize; public IntPtr hModule;
  [MarshalAs(UnmanagedType.ByValTStr,SizeConst=256)] public string szModule;
  [MarshalAs(UnmanagedType.ByValTStr,SizeConst=260)] public string szExePath;
 }
 [DllImport("kernel32.dll",SetLastError=true)] static extern IntPtr CreateToolhelp32Snapshot(uint flags,uint pid);
 [DllImport("kernel32.dll",CharSet=CharSet.Unicode,SetLastError=true)] static extern bool Module32FirstW(IntPtr snapshot,ref ModuleEntry entry);
 [DllImport("kernel32.dll",CharSet=CharSet.Unicode,SetLastError=true)] static extern bool Module32NextW(IntPtr snapshot,ref ModuleEntry entry);
 [DllImport("kernel32.dll")] static extern bool CloseHandle(IntPtr handle);
 public static string[] Modules(uint pid){
  IntPtr snapshot=CreateToolhelp32Snapshot(0x8|0x10,pid);
  if(snapshot==new IntPtr(-1))throw new System.ComponentModel.Win32Exception(Marshal.GetLastWin32Error());
  try {var found=new List<string>();var entry=new ModuleEntry();entry.dwSize=(uint)Marshal.SizeOf(typeof(ModuleEntry));
   if(!Module32FirstW(snapshot,ref entry))throw new System.ComponentModel.Win32Exception(Marshal.GetLastWin32Error());
   do{found.Add(entry.szExePath);}while(Module32NextW(snapshot,ref entry));return found.ToArray();
  }finally{CloseHandle(snapshot);}
 }
 public delegate bool Callback(IntPtr window, IntPtr value);
 [DllImport("user32.dll")] static extern bool EnumWindows(Callback callback,IntPtr value);
 [DllImport("user32.dll")] static extern uint GetWindowThreadProcessId(IntPtr window,out uint pid);
 [DllImport("user32.dll",CharSet=CharSet.Unicode)] public static extern int GetWindowText(IntPtr window,StringBuilder text,int count);
 [DllImport("user32.dll",CharSet=CharSet.Unicode)] public static extern int GetClassName(IntPtr window,StringBuilder text,int count);
 [DllImport("user32.dll")] public static extern bool IsWindowVisible(IntPtr window);
 [DllImport("user32.dll")] public static extern IntPtr SendMessageTimeout(IntPtr window,uint message,IntPtr w,IntPtr l,uint flags,uint timeout,out IntPtr result);
 [DllImport("user32.dll")] public static extern bool PostMessage(IntPtr window,uint message,IntPtr w,IntPtr l);
 public static IntPtr[] Windows(uint pid){var found=new List<IntPtr>();EnumWindows((w,v)=>{uint owner;GetWindowThreadProcessId(w,out owner);if(owner==pid)found.Add(w);return true;},IntPtr.Zero);return found.ToArray();}
 public static string Title(IntPtr w){var b=new StringBuilder(512);GetWindowText(w,b,512);return b.ToString();}
 public static string Class(IntPtr w){var b=new StringBuilder(256);GetClassName(w,b,256);return b.ToString();}
}
'@

$tree='C:/Users/10255/.paseo/worktrees/1j4cssp1/sticky-shrimp/build/loan-interest-80'
$candidate='C:/Users/10255/Documents/财税分析工具验收/财税工资_借款利息候选_20261014_02'
$expected=[IO.Path]::GetFullPath((Join-Path $candidate 'program/caishui-ui-shell.exe'))
$source='a79e210ada0599ab0ddf19fb9e680b3e489fbef1'
$head='8d1ec98b7b39db3e9deb45b463371749dacb92e2'
$exeHash='04ea7d559ee0bb918d7c199b7a3445b8efe609baf5c339191fd123c642c4a169'
$manifestHash='0ebdf3730ae7e5d994b501411aeb1ae6704c910656ca41dcc88d8186fbde4c72'
if((git -C $tree rev-parse HEAD) -ne $head){throw 'HEAD changed'}
if((git -C $tree branch --show-current) -ne 'codex/next-80-loan-interest'){throw 'Branch changed'}
if(@(git -C $tree status --porcelain --untracked-files=no).Count){throw 'Tracked working tree changed'}
git -C $tree diff --quiet $source HEAD -- app
if($LASTEXITCODE -ne 0){throw 'Runtime application source changed'}
if((Get-FileHash -LiteralPath $expected).Hash -ne $exeHash){throw 'EXE changed'}
$manifestPath=Join-Path $candidate 'manifest.json'
if((Get-FileHash -LiteralPath $manifestPath).Hash -ne $manifestHash){throw 'Manifest changed'}
$manifest=Get-Content -LiteralPath $manifestPath -Raw -Encoding UTF8 | ConvertFrom-Json
if($manifest.sourceCommit -ne $source){throw 'Runtime source changed'}
$pluginPath=[IO.Path]::GetFullPath((Join-Path $candidate 'program/platforms/qwindows.dll'))
$pluginEntry=@($manifest.files | Where-Object {$_.path -eq 'program/platforms/qwindows.dll'})
if($pluginEntry.Count -ne 1){throw 'Missing or duplicate manifest plugin'}
$pluginHash=$pluginEntry[0].sha256
if((Get-FileHash -LiteralPath $pluginPath).Hash -ne $pluginHash){throw 'Plugin does not match manifest'}
$runnerPath=Join-Path $tree 'build/verify-loan-window-B03.ps1'
$evidencePath=Join-Path (Join-Path $tree 'build') ($StartId+'.json')
$stream=[IO.File]::Open($evidencePath,[IO.FileMode]::CreateNew,[IO.FileAccess]::Write,[IO.FileShare]::Read)
$receipt=[ordered]@{startedUtc=[DateTime]::UtcNow.ToString('o');startId=$StartId;source=$source;head=$head;exeSha256=$exeHash;manifestSha256=$manifestHash;runnerSha256=(Get-FileHash -LiteralPath $runnerPath).Hash;entry=$expected;launchMode='Direct EXE with START.cmd program working directory';captureCount=0;status='failed';exitCode=$null;forcedTermination=$false}
$owned=$null
$watch=[Diagnostics.Stopwatch]::StartNew()
try {
    $owned=Start-Process -FilePath $expected -WorkingDirectory (Split-Path $expected) -WindowStyle Normal -PassThru
    $retainedHandle=$owned.Handle
    $receipt.pid=$owned.Id
    $receipt.retainedProcessHandle=$retainedHandle.ToInt64()
    while($watch.ElapsedMilliseconds -lt 40000) {
        $owned.Refresh()
        if($owned.HasExited){throw 'Candidate exited before main window'}
        $windows=@([LoanWindowProbe]::Windows($owned.Id) | Where-Object {[LoanWindowProbe]::IsWindowVisible($_) -and [LoanWindowProbe]::Class($_).StartsWith('Qt5QWindow') -and [LoanWindowProbe]::Title($_).StartsWith('凯旋创智财税专家v3.')})
        if($windows.Count -gt 1){throw 'Multiple formal candidate windows'}
        if($windows.Count -gt 0) {
            $window=$windows[0]
            $receipt.windowTitle=[LoanWindowProbe]::Title($window)
            $receipt.windowClass=[LoanWindowProbe]::Class($window)
            $receipt.visible=[LoanWindowProbe]::IsWindowVisible($window)
            $reply=[IntPtr]::Zero
            $receipt.responding=[LoanWindowProbe]::SendMessageTimeout($window,0,[IntPtr]::Zero,[IntPtr]::Zero,2,1000,[ref]$reply) -ne [IntPtr]::Zero
            if(-not $receipt.responding){throw 'No WM_NULL response'}
            $plugin=@([LoanWindowProbe]::Modules($owned.Id) | Where-Object {[IO.Path]::GetFileName($_) -eq 'qwindows.dll'})
            if($plugin.Count -ne 1){throw 'Windows plugin module not found'}
            $receipt.windowsPlugin=$plugin[0]
            if([IO.Path]::GetFullPath($plugin[0]) -ne $pluginPath){throw 'Plugin outside candidate'}
            if((Get-FileHash -LiteralPath $plugin[0]).Hash -ne $pluginHash){throw 'Plugin changed'}
            $receipt.pluginSha256=$pluginHash
            if(-not [LoanWindowProbe]::PostMessage($window,0x10,[IntPtr]::Zero,[IntPtr]::Zero)){throw 'WM_CLOSE failed'}
            if(-not $owned.WaitForExit(8000)){throw 'Normal exit timeout'}
            $receipt.exitCode=$owned.ExitCode
            if($null -eq $receipt.exitCode -or $receipt.exitCode -ne 0){throw 'Missing or nonzero process exit'}
            $receipt.status='passed'
            break
        }
        Start-Sleep -Milliseconds 250
    }
    if($receipt.status -ne 'passed'){throw 'Main window timeout'}
} catch {
    $receipt.error=$_.Exception.Message
    $receipt.status='failed'
} finally {
    try {
        if($owned -and -not $owned.HasExited){
            [void]$owned.CloseMainWindow()
            if(-not $owned.WaitForExit(3000)){
                $owned.Kill()
                $receipt.forcedTermination=$true
                $receipt.status='failed'
                [void]$owned.WaitForExit(3000)
            }
        }
        $receipt.ownedProcessExited=($null -eq $owned -or $owned.HasExited)
        if($owned -and $owned.HasExited){$receipt.exitCode=$owned.ExitCode}
        if(-not $receipt.ownedProcessExited){$receipt.status='failed'}
    } catch {$receipt.cleanupError=$_.Exception.Message;$receipt.status='failed'}
    $receipt.finishedUtc=[DateTime]::UtcNow.ToString('o')
    $receipt.elapsedMilliseconds=$watch.ElapsedMilliseconds
    $bytes=[Text.UTF8Encoding]::new($false).GetBytes(($receipt|ConvertTo-Json -Depth 5))
    $stream.Write($bytes,0,$bytes.Length)
    $stream.Dispose()
    $receipt|ConvertTo-Json -Depth 5
}
if($receipt.status -ne 'passed'){exit 1}
