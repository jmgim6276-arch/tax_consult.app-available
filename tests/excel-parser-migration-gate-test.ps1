$ErrorActionPreference = 'Stop'

$repoRoot = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
$gatePath = Join-Path $PSScriptRoot 'excel-parser-migration-gate.ps1'
$evidencePath = [IO.Path]::GetTempFileName()
$insufficientEvidencePath = [IO.Path]::GetTempFileName()
$missingSourceEvidencePath = [IO.Path]::GetTempFileName()
$mismatchEvidencePath = [IO.Path]::GetTempFileName()
$unresponsiveEvidencePath = [IO.Path]::GetTempFileName()
$releaseEvidencePath = [IO.Path]::GetTempFileName()
$artifactPath = Join-Path ([IO.Path]::GetTempPath()) ("syy-parser-gate-" + [Guid]::NewGuid().ToString('N'))

try {
    $samples = [Collections.Generic.List[object]]::new()
    $samples.Add([ordered]@{
        id = 'reference-four-statements'
        source = 'reference'
        format = 'xlsx'
        anonymized = $true
        singleWorkbook = $true
        statements = @('balance-sheet', 'income-statement', 'cash-flow-statement', 'quarterly-income-statement')
        referenceStatus = 'approved'
        parserStatus = 'success'
        comparison = [ordered]@{
            companyName = 'match'
            reportPeriod = 'match'
            sheetRecognition = 'match'
            keyAccounts = 'match'
            totals = 'match'
        }
    })

    foreach ($index in 1..10) {
        $source = if ($index -le 4) { 'kingdee' } elseif ($index -le 7) { 'yunzhangfang' } else { 'legacy-xls' }
        $samples.Add([ordered]@{
            id = "additional-$index"
            source = $source
            format = if ($source -eq 'legacy-xls') { 'xls' } else { 'xlsx' }
            anonymized = $true
            singleWorkbook = $true
            statements = @('balance-sheet', 'income-statement')
            referenceStatus = 'approved'
            parserStatus = 'success'
            comparison = [ordered]@{
                companyName = 'match'
                reportPeriod = 'match'
                sheetRecognition = 'match'
                keyAccounts = 'match'
                totals = 'match'
            }
        })
    }

    $evidence = [ordered]@{
        schemaVersion = 2
        issue = 12
        parser = 'calamine'
        referenceOracle = 'accounting-approved-manifest'
        validSamples = $samples
        resilienceCases = @(
            [ordered]@{ kind = 'corrupted'; parserStatus = 'rejected'; uiResponsive = $true; errorMessageShown = $true },
            [ordered]@{ kind = 'encrypted'; parserStatus = 'rejected'; uiResponsive = $true; errorMessageShown = $true },
            [ordered]@{ kind = 'oversized'; parserStatus = 'rejected'; uiResponsive = $true; errorMessageShown = $true }
        )
    }

    $evidence | ConvertTo-Json -Depth 8 | Set-Content -LiteralPath $evidencePath -Encoding UTF8
    $output = & powershell.exe -NoProfile -ExecutionPolicy Bypass -File $gatePath -EvidencePath $evidencePath -Stage Verification 2>&1
    if ($LASTEXITCODE -ne 0) {
        throw "A complete verification evidence set was rejected:`n$($output -join "`n")"
    }
    if (($output -join "`n") -notmatch 'PASS: Calamine replacement-permission gate') {
        throw 'The verification gate did not emit the expected PASS marker.'
    }

    $evidence.validSamples = @($samples | Select-Object -First 10)
    $evidence | ConvertTo-Json -Depth 8 | Set-Content -LiteralPath $insufficientEvidencePath -Encoding UTF8
    $previousErrorActionPreference = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    $output = & powershell.exe -NoProfile -ExecutionPolicy Bypass -File $gatePath -EvidencePath $insufficientEvidencePath -Stage Verification 2>&1
    $insufficientExitCode = $LASTEXITCODE
    $ErrorActionPreference = $previousErrorActionPreference
    if ($insufficientExitCode -eq 0) {
        throw 'The verification gate accepted fewer than 11 valid samples.'
    }
    if (($output -join "`n") -notmatch 'at least 11 valid samples') {
        throw 'The insufficient-sample failure did not explain the required minimum.'
    }

    $evidence.validSamples = $samples
    foreach ($sample in $evidence.validSamples | Where-Object { $_.source -ne 'reference' }) {
        $sample.source = 'kingdee'
    }
    $evidence | ConvertTo-Json -Depth 8 | Set-Content -LiteralPath $missingSourceEvidencePath -Encoding UTF8
    $ErrorActionPreference = 'Continue'
    $output = & powershell.exe -NoProfile -ExecutionPolicy Bypass -File $gatePath -EvidencePath $missingSourceEvidencePath -Stage Verification 2>&1
    $missingSourceExitCode = $LASTEXITCODE
    $ErrorActionPreference = $previousErrorActionPreference
    if ($missingSourceExitCode -eq 0) {
        throw 'The verification gate accepted a corpus without every required source category.'
    }
    if (($output -join "`n") -notmatch 'kingdee, yunzhangfang, legacy-xls') {
        throw 'The source-coverage failure did not list the required categories.'
    }

    $mismatchEvidence = Get-Content -Raw -LiteralPath $evidencePath | ConvertFrom-Json
    $mismatchEvidence.validSamples[1].comparison.totals = 'mismatch'
    $mismatchEvidence | ConvertTo-Json -Depth 8 | Set-Content -LiteralPath $mismatchEvidencePath -Encoding UTF8
    $ErrorActionPreference = 'Continue'
    $output = & powershell.exe -NoProfile -ExecutionPolicy Bypass -File $gatePath -EvidencePath $mismatchEvidencePath -Stage Verification 2>&1
    $mismatchExitCode = $LASTEXITCODE
    $ErrorActionPreference = $previousErrorActionPreference
    if ($mismatchExitCode -eq 0) {
        throw 'The verification gate accepted a normalized financial-statement mismatch.'
    }
    if (($output -join "`n") -notmatch 'exact match') {
        throw 'The comparison failure did not explain the exact-match requirement.'
    }

    $unresponsiveEvidence = Get-Content -Raw -LiteralPath $evidencePath | ConvertFrom-Json
    $unresponsiveEvidence.resilienceCases[0].uiResponsive = $false
    $unresponsiveEvidence | ConvertTo-Json -Depth 8 | Set-Content -LiteralPath $unresponsiveEvidencePath -Encoding UTF8
    $ErrorActionPreference = 'Continue'
    $output = & powershell.exe -NoProfile -ExecutionPolicy Bypass -File $gatePath -EvidencePath $unresponsiveEvidencePath -Stage Verification 2>&1
    $unresponsiveExitCode = $LASTEXITCODE
    $ErrorActionPreference = $previousErrorActionPreference
    if ($unresponsiveExitCode -eq 0) {
        throw 'The verification gate accepted a resilience case that blocked the UI.'
    }
    if (($output -join "`n") -notmatch 'UI responsive') {
        throw 'The resilience failure did not explain the UI-responsiveness requirement.'
    }

    $releaseEvidence = Get-Content -Raw -LiteralPath $evidencePath | ConvertFrom-Json
    $releaseEvidence | Add-Member -NotePropertyName release -NotePropertyValue ([ordered]@{
        defaultParser = 'calamine'
        cleanWindowsSmokePassed = $true
        calamineLicenseNoticeIncluded = $true
        releasedExecutablesSigned = $true
    })
    $releaseEvidence | ConvertTo-Json -Depth 8 | Set-Content -LiteralPath $releaseEvidencePath -Encoding UTF8
    [void](New-Item -ItemType Directory -Path $artifactPath)
    Set-Content -LiteralPath (Join-Path $artifactPath 'excel-parser.exe') -Value 'required test payload'
    Set-Content -LiteralPath (Join-Path $artifactPath 'libxl.dll') -Value 'forbidden test payload'
    $ErrorActionPreference = 'Continue'
    $output = & powershell.exe -NoProfile -ExecutionPolicy Bypass -File $gatePath -EvidencePath $releaseEvidencePath -Stage Release -ArtifactPath $artifactPath 2>&1
    $forbiddenArtifactExitCode = $LASTEXITCODE
    $ErrorActionPreference = $previousErrorActionPreference
    if ($forbiddenArtifactExitCode -eq 0) {
        throw 'The customer-release gate accepted an artifact containing libxl.dll.'
    }
    if (($output -join "`n") -notmatch 'forbidden parser runtime') {
        throw 'The customer-release failure did not identify the forbidden parser runtime.'
    }

    Remove-Item -LiteralPath (Join-Path $artifactPath 'libxl.dll') -Force
    Set-Content -LiteralPath (Join-Path $artifactPath 'python38.dll') -Value 'forbidden test payload'
    $ErrorActionPreference = 'Continue'
    $output = & powershell.exe -NoProfile -ExecutionPolicy Bypass -File $gatePath -EvidencePath $releaseEvidencePath -Stage Release -ArtifactPath $artifactPath 2>&1
    $pythonArtifactExitCode = $LASTEXITCODE
    $ErrorActionPreference = $previousErrorActionPreference
    if ($pythonArtifactExitCode -eq 0) {
        throw 'The customer-release gate accepted an embedded Python runtime.'
    }

    Remove-Item -LiteralPath (Join-Path $artifactPath 'python38.dll') -Force
    $output = & powershell.exe -NoProfile -ExecutionPolicy Bypass -File $gatePath -EvidencePath $releaseEvidencePath -Stage Release -ArtifactPath $artifactPath 2>&1
    if ($LASTEXITCODE -ne 0 -or ($output -join "`n") -notmatch 'PASS: Calamine customer-release gate') {
        throw "A clean customer artifact was rejected:`n$($output -join "`n")"
    }
}
finally {
    Remove-Item -LiteralPath $evidencePath -Force -ErrorAction SilentlyContinue
    Remove-Item -LiteralPath $insufficientEvidencePath -Force -ErrorAction SilentlyContinue
    Remove-Item -LiteralPath $missingSourceEvidencePath -Force -ErrorAction SilentlyContinue
    Remove-Item -LiteralPath $mismatchEvidencePath -Force -ErrorAction SilentlyContinue
    Remove-Item -LiteralPath $unresponsiveEvidencePath -Force -ErrorAction SilentlyContinue
    Remove-Item -LiteralPath $releaseEvidencePath -Force -ErrorAction SilentlyContinue
    $resolvedTempPath = [IO.Path]::GetFullPath([IO.Path]::GetTempPath())
    $resolvedArtifactPath = [IO.Path]::GetFullPath($artifactPath)
    if ($resolvedArtifactPath.StartsWith($resolvedTempPath, [StringComparison]::OrdinalIgnoreCase)) {
        Remove-Item -LiteralPath $resolvedArtifactPath -Recurse -Force -ErrorAction SilentlyContinue
    }
}

Write-Output 'PASS: Excel parser migration gate enforces verification evidence and release dependency removal.'
