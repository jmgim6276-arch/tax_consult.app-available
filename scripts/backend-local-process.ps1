# Issue #10: a Windows venv Python launcher can delegate the listener to its
# base-interpreter child. Validate the saved parent identity before trusting it.
function Get-OwnedBackendProcesses {
    param([string]$Repo, $Receipt)
    $expected = [IO.Path]::GetFullPath((Join-Path $Repo 'build\backend-venv\Scripts\python.exe'))
    $parent = Get-Process -Id $Receipt.process_id -ErrorAction SilentlyContinue
    if (-not $parent) { return @() }
    $command = Get-CimInstance Win32_Process -Filter ('ProcessId = ' + $parent.Id)
    $scriptPattern = '(?:^|\s|"|\\)run_local\.py(?:"|\s|$)'
    if ($Receipt.executable -ine $expected -or $parent.Path -ine $expected -or
        $parent.StartTime.ToUniversalTime().ToString('o') -ne $Receipt.started_at -or
        $Receipt.script -ne 'run_local.py' -or $command.CommandLine -notmatch $scriptPattern) {
        throw 'Process identity changed; refusing to trust an unrelated process.'
    }
    $owned = @($parent)
    $config = Get-Content -LiteralPath (Join-Path $Repo 'build\backend-venv\pyvenv.cfg')
    $baseHome = @($config | Where-Object { $_ -match '^home\s*=' })
    if ($baseHome.Count -eq 1) {
        $basePython = [IO.Path]::GetFullPath((Join-Path (($baseHome[0] -split '=', 2)[1].Trim()) 'python.exe'))
        $children = Get-CimInstance Win32_Process -Filter ('ParentProcessId = ' + $parent.Id)
        foreach ($child in $children) {
            if ($child.ExecutablePath -ine $basePython -or $child.CommandLine -notmatch $scriptPattern) { continue }
            $process = Get-Process -Id $child.ProcessId -ErrorAction SilentlyContinue
            if ($process -and $process.Path -ieq $basePython -and $process.StartTime -ge $parent.StartTime) {
                $owned += $process
            }
        }
    }
    return $owned
}
