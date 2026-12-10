param([Parameter(Mandatory)][string]$Document, [Parameter(Mandatory)][string]$Markers,
      [Parameter(Mandatory)][string]$Receipt)
$ErrorActionPreference = 'Stop'
$existing = @(Get-Process WINWORD -ErrorAction SilentlyContinue | Select-Object -ExpandProperty Id)
Add-Type -Namespace ReportGate -Name ProcessId -MemberDefinition @'
[System.Runtime.InteropServices.DllImport("user32.dll")]
public static extern uint GetWindowThreadProcessId(IntPtr hwnd, out uint processId);
'@
$word = $null
$doc = $null
$owned = $false
try {
    $before = (Get-FileHash -LiteralPath $Document).Hash
    $word = New-Object -ComObject Word.Application
    [uint32]$instance = 0
    $added = @(Get-Process WINWORD -ErrorAction SilentlyContinue | Where-Object { $_.Id -notin $existing })
    [void][ReportGate.ProcessId]::GetWindowThreadProcessId([IntPtr][int]$word.Hwnd, [ref]$instance)
    if (!$instance -and $added.Count -eq 1) {$instance = $added[0].Id}
    if (!$instance -or $instance -in $existing) {throw 'A private Microsoft Word instance could not be verified'}
    $owned = $true
    if ($word.Path -notmatch 'Microsoft Office') {throw 'Unexpected Office provider'}
    $word.Visible = $false
    $word.DisplayAlerts = 0
    $word.AutomationSecurity = 3
    $doc = $word.Documents.OpenNoRepairDialog($Document, $false, $true, $false)
    if (!$doc) {throw 'Microsoft Word could not open the synthetic test document'}
    $tables = [int]$doc.Tables.Count
    $images = [int]$doc.InlineShapes.Count
    $expected = @(Get-Content -Raw -LiteralPath $Markers -Encoding UTF8 | ConvertFrom-Json)
    if (!$doc.ReadOnly -or $tables -lt $expected.Count -or $images -lt 1) {throw "Unexpected Word readback: readOnly=$($doc.ReadOnly), tables=$tables, media=$images"}
    $allTables = @(for ($i=1; $i -le $tables; $i++) {[string]$doc.Tables.Item($i).Range.Text})
    foreach ($sheet in $expected) {
        $matches = @($allTables | Where-Object { $table = $_; @($sheet | Where-Object { !$table.Contains($_) }).Count -eq 0 })
        if ($matches.Count -ne 1) {throw 'Original sheet markers did not map to exactly one native Word table'}
    }
    $version = [string]$word.Version
    $doc.Close(0)
    [void][Runtime.InteropServices.Marshal]::FinalReleaseComObject($doc)
    $doc = $null
    if ($before -ne (Get-FileHash -LiteralPath $Document).Hash) {throw 'Reader modified the verified package'}
    $result = @{provider='Microsoft Word';version=$version;readOnly=$true;unchanged=$true;tables=$tables;images=$images;originals=$expected.Count}
    [IO.File]::WriteAllText($Receipt, ($result | ConvertTo-Json), [Text.UTF8Encoding]::new($false))
} finally {
    if ($doc) {try {$doc.Close(0)} finally {[void][Runtime.InteropServices.Marshal]::FinalReleaseComObject($doc)}}
    if ($owned -and $word) {try {$word.Quit(0)} finally {[void][Runtime.InteropServices.Marshal]::FinalReleaseComObject($word)}}
}
