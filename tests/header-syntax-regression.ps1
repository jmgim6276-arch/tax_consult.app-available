$ErrorActionPreference = 'Stop'

$repoRoot = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
$invalidIncludes = [Collections.Generic.List[string]]::new()

foreach ($file in Get-ChildItem -File -LiteralPath $repoRoot | Where-Object { $_.Extension -in @('.cpp', '.h') }) {
    $lineNumber = 0
    foreach ($line in Get-Content -LiteralPath $file.FullName) {
        $lineNumber++
        if ($line -match '^\s*#include\s+<[^>\r\n]+>>') {
            $invalidIncludes.Add("$($file.Name):$lineNumber")
        }
    }
}

if ($invalidIncludes.Count -ne 0) {
    throw "Malformed angle-bracket include(s): $($invalidIncludes -join ', ')"
}

Write-Output 'PASS: public source files contain no doubled angle bracket in include directives.'
