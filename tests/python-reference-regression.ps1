$ErrorActionPreference = 'Stop'

$sourcePath = Join-Path $PSScriptRoot '..\cjxxtj.cpp'
$source = Get-Content -Raw -LiteralPath $sourcePath

$duplicateRelease = [regex]::new(
    'Py_DECREF\(pResult\);[\s\S]{0,400}?Py_XDECREF\(pResult\);',
    [System.Text.RegularExpressions.RegexOptions]::CultureInvariant
)

$matches = $duplicateRelease.Matches($source)
if ($matches.Count -ne 0) {
    throw "Detected $($matches.Count) path(s) that release pResult twice."
}

$resultReleaseCount = [regex]::Matches($source, 'Py_XDECREF\(pResult\);').Count
if ($resultReleaseCount -ne 2) {
    throw "Expected one pResult cleanup in each Excel import path; found $resultReleaseCount."
}

$callFailureGateCount = [regex]::Matches($source, 'if\s*\(!bReturn\)').Count
if ($callFailureGateCount -ne 2) {
    throw "Expected both Excel import paths to return the Python call result; found $callFailureGateCount guard(s)."
}

Write-Output 'PASS: both Excel import paths have one pResult release and propagate Python call failure.'
