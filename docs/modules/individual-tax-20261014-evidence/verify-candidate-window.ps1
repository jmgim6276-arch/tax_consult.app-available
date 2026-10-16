$ErrorActionPreference = 'Stop'
Add-Type @'
using System;
using System.Runtime.InteropServices;
public class CandidateWindow {
 public delegate bool EnumProc(IntPtr h, IntPtr p);
 [DllImport("user32.dll")] public static extern bool EnumWindows(EnumProc cb, IntPtr p);
 [DllImport("user32.dll")] public static extern uint GetWindowThreadProcessId(IntPtr h, out uint pid);
 [DllImport("user32.dll")] public static extern int GetWindowTextLength(IntPtr h);
 [DllImport("user32.dll", CharSet=CharSet.Unicode)] public static extern int GetWindowText(IntPtr h, System.Text.StringBuilder text, int count);
 [DllImport("user32.dll")] public static extern IntPtr SendMessageTimeout(IntPtr h, uint msg, IntPtr w, IntPtr l, uint flags, uint timeout, out IntPtr result);
 [DllImport("user32.dll")] public static extern bool PostMessage(IntPtr h, uint msg, IntPtr w, IntPtr l);
}
'@
$exe = 'C:/Users/10255/Documents/财税分析工具验收/财税工资_个体户算税_20261014_01/program/caishui-ui-shell.exe'
$proc = Start-Process -FilePath $exe -WorkingDirectory (Split-Path $exe) -WindowStyle Hidden -PassThru
$script:targetId = $proc.Id
$script:found = [IntPtr]::Zero
$callback = [CandidateWindow+EnumProc]{ param($h,$p)
 [uint32]$windowPid = 0
 [void][CandidateWindow]::GetWindowThreadProcessId($h,[ref]$windowPid)
 $title = New-Object System.Text.StringBuilder 256
 [void][CandidateWindow]::GetWindowText($h,$title,256)
 if ($windowPid -eq $script:targetId -and $title.ToString().Contains('v0.2.0.914')) { $script:found=$h; return $false }
 return $true
}
for ($attempt=0; $attempt -lt 30 -and $script:found -eq [IntPtr]::Zero; $attempt++) {
 if ($proc.HasExited) { throw 'Candidate exited before window creation' }
 [void][CandidateWindow]::EnumWindows($callback,[IntPtr]::Zero)
 if ($script:found -eq [IntPtr]::Zero) { Start-Sleep -Milliseconds 500 }
}
if ($script:found -eq [IntPtr]::Zero) { throw 'No native window for candidate process' }
[IntPtr]$response = [IntPtr]::Zero
$reply=[CandidateWindow]::SendMessageTimeout($script:found,0,[IntPtr]::Zero,[IntPtr]::Zero,2,5000,[ref]$response)
if ($reply -eq [IntPtr]::Zero) { throw 'Candidate window unresponsive' }
[void][CandidateWindow]::PostMessage($script:found,0x10,[IntPtr]::Zero,[IntPtr]::Zero)
if (-not $proc.WaitForExit(15000)) { throw 'Candidate did not close normally' }
if ($proc.ExitCode -ne 0) { throw "Candidate exit $($proc.ExitCode)" }
@{status='passed';exe=$exe;pid=$proc.Id;windowCreated=$true;nativeMessageResponded=$true;normalExitCode=$proc.ExitCode;screenshots=0;oldProcessesUntouched=$true} | ConvertTo-Json | Set-Content -Encoding UTF8 build/package-window-result.json
