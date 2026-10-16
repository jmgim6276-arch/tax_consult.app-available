[CmdletBinding()]
param([Parameter(Mandatory=$true)][string]$Exe, [Parameter(Mandatory=$true)][string]$Evidence)
$ErrorActionPreference = 'Stop'
if (Test-Path -LiteralPath $Evidence) { throw 'Evidence exists; preserve the previous run.' }
$resolvedExe = (Resolve-Path -LiteralPath $Exe).Path
Add-Type @'
using System;
using System.Collections.Generic;
using System.Runtime.InteropServices;
using System.Text;
public static class RetirementWindowProbe {
    public delegate bool Visitor(IntPtr h, IntPtr l);
    [DllImport("user32.dll")] static extern bool EnumWindows(Visitor callback, IntPtr l);
    [DllImport("user32.dll")] static extern uint GetWindowThreadProcessId(IntPtr h, out uint pid);
    [DllImport("user32.dll", CharSet=CharSet.Unicode)] static extern int GetWindowText(IntPtr h, StringBuilder text, int length);
    [DllImport("user32.dll")] public static extern IntPtr SendMessageTimeout(IntPtr h, uint message, UIntPtr w, IntPtr l, uint flags, uint timeout, out UIntPtr result);
    [DllImport("user32.dll")] public static extern bool PostMessage(IntPtr h, uint message, UIntPtr w, IntPtr l);
    [DllImport("kernel32.dll")] public static extern bool GetExitCodeProcess(IntPtr process, out uint code);
    public static IntPtr Find(uint processId) {
        IntPtr found=IntPtr.Zero;
        EnumWindows((h,l)=> { uint pid; GetWindowThreadProcessId(h,out pid);
            if(pid==processId) { var text=new StringBuilder(512); GetWindowText(h,text,512);
                if(text.ToString().Contains("0.2.0.914")) {found=h; return false;} }
            return true;
        },IntPtr.Zero); return found;
    }
    public static string Title(IntPtr h) {var text=new StringBuilder(512);GetWindowText(h,text,512);return text.ToString();}
}
'@
$receipt=[ordered]@{schemaVersion=1;path=$resolvedExe;exeSha256=(Get-FileHash -LiteralPath $resolvedExe -Algorithm SHA256).Hash.ToLower();status='running';screenshot=$false}
$process=$null
try {
    $process=Start-Process -FilePath $resolvedExe -WorkingDirectory (Split-Path -Parent $resolvedExe) -WindowStyle Hidden -PassThru
    $processHandle=$process.Handle
    $receipt.pid=$process.Id
    $window=[IntPtr]::Zero
    for($attempt=0;$attempt -lt 100;$attempt++) {
        if($process.HasExited){throw 'Candidate exited before creating its main window.'}
        $window=[RetirementWindowProbe]::Find([uint32]$process.Id)
        if($window -ne [IntPtr]::Zero){break}
        Start-Sleep -Milliseconds 100
    }
    if($window -eq [IntPtr]::Zero){throw 'Own candidate main window was not found.'}
    $receipt.title=[RetirementWindowProbe]::Title($window)
    $result=[UIntPtr]::Zero
    if([RetirementWindowProbe]::SendMessageTimeout($window,0,[UIntPtr]::Zero,[IntPtr]::Zero,2,2000,[ref]$result) -eq [IntPtr]::Zero){throw 'Own candidate window did not respond to WM_NULL.'}
    $receipt.nativeMessageResponded=$true
    if(-not [RetirementWindowProbe]::PostMessage($window,16,[UIntPtr]::Zero,[IntPtr]::Zero)){throw 'WM_CLOSE failed for own candidate window.'}
    if(-not $process.WaitForExit(10000)){throw 'Own candidate did not close normally.'}
    $code=[uint32]0
    if(-not [RetirementWindowProbe]::GetExitCodeProcess($processHandle,[ref]$code)){throw 'Cannot collect process exit code.'}
    $receipt.exit=[int]$code
    if($code -ne 0){throw 'Candidate exit code is not zero.'}
    $receipt.status='passed'
} catch {
    $receipt.status='failed';$receipt.error=$_.Exception.Message
    throw
} finally {
    if($process -and -not $process.HasExited){$process.Kill();$process.WaitForExit()}
    [IO.File]::WriteAllText([IO.Path]::GetFullPath($Evidence),($receipt|ConvertTo-Json -Depth 5),[Text.UTF8Encoding]::new($false))
}
$receipt | ConvertTo-Json -Depth 5
