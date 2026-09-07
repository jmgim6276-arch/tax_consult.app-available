param(
    [Parameter(Mandatory = $true)]
    [string]$EvidencePath,

    [ValidateSet('Verification', 'Release')]
    [string]$Stage = 'Verification',

    [string]$ArtifactPath
)

$ErrorActionPreference = 'Stop'

if (-not (Test-Path -LiteralPath $EvidencePath -PathType Leaf)) {
    throw "Evidence file does not exist: $EvidencePath"
}

try {
    $evidence = Get-Content -Raw -LiteralPath $EvidencePath | ConvertFrom-Json
}
catch {
    throw "Evidence file is not valid JSON: $($_.Exception.Message)"
}

if ($Stage -in @('Verification', 'Release')) {
    if ($evidence.schemaVersion -ne 2 -or $evidence.issue -ne 12) {
        throw 'Verification evidence must use schemaVersion 2 and reference Issue #12.'
    }
    if ($evidence.parser -ne 'calamine' -or
            $evidence.referenceOracle -ne 'accounting-approved-manifest') {
        throw 'Verification evidence must compare Calamine with an accounting-approved reference manifest.'
    }

    $validSamples = @($evidence.validSamples)
    if ($validSamples.Count -lt 11) {
        throw 'Verification requires at least 11 valid samples: the approved reference workbook plus 10 additional samples.'
    }
    $sampleSources = @($validSamples | ForEach-Object { $_.source })
    $requiredSources = @('kingdee', 'yunzhangfang', 'legacy-xls')
    $additionalSamples = @($validSamples | Where-Object { $_.source -in $requiredSources })
    if ($additionalSamples.Count -lt 10) {
        throw 'Verification requires at least 10 additional Kingdee, Yunzhangfang, or legacy XLS samples.'
    }
    $missingSources = @($requiredSources | Where-Object { $_ -notin $sampleSources })
    if ($missingSources.Count -ne 0) {
        throw 'Verification sample sources must include kingdee, yunzhangfang, legacy-xls.'
    }
    if (@($validSamples | Where-Object { $_.source -eq 'legacy-xls' -and $_.format -ne 'xls' }).Count -ne 0) {
        throw 'Every legacy-xls sample must use the XLS format.'
    }

    $requiredStatements = @('balance-sheet', 'income-statement', 'cash-flow-statement', 'quarterly-income-statement')
    $referenceSamples = @($validSamples | Where-Object {
        $candidateSample = $_
        $candidateSample.source -eq 'reference' -and
        $candidateSample.format -eq 'xlsx' -and
        $candidateSample.singleWorkbook -eq $true -and
        (@($requiredStatements | Where-Object { $_ -notin @($candidateSample.statements) }).Count -eq 0)
    })
    if ($referenceSamples.Count -lt 1) {
        throw 'Verification requires the approved single-workbook XLSX reference with all four financial statements.'
    }

    $requiredComparisonFields = @('companyName', 'reportPeriod', 'sheetRecognition', 'keyAccounts', 'totals')
    foreach ($sample in $validSamples) {
        if ($sample.anonymized -ne $true) {
            throw "Sample '$($sample.id)' is not marked as anonymized."
        }
        if ($sample.referenceStatus -ne 'approved' -or $sample.parserStatus -ne 'success') {
            throw "Sample '$($sample.id)' lacks an approved reference or a successful Calamine parse."
        }
        foreach ($field in $requiredComparisonFields) {
            if ($sample.comparison.$field -ne 'match') {
                throw "Sample '$($sample.id)' requires an exact match for $field."
            }
        }
    }

    $resilienceCases = @($evidence.resilienceCases)
    foreach ($kind in @('corrupted', 'encrypted', 'oversized')) {
        $matchingCases = @($resilienceCases | Where-Object { $_.kind -eq $kind })
        if ($matchingCases.Count -ne 1) {
            throw "Verification requires exactly one '$kind' resilience case."
        }
        $case = $matchingCases[0]
        if ($case.parserStatus -ne 'rejected' -or $case.errorMessageShown -ne $true) {
            throw "The '$kind' workbook must be rejected with a visible error message."
        }
        if ($case.uiResponsive -ne $true) {
            throw "The '$kind' workbook must leave the UI responsive."
        }
    }
    if ($Stage -eq 'Verification') {
        Write-Output 'PASS: Calamine replacement-permission gate.'
        exit 0
    }
}

if ($evidence.release.defaultParser -ne 'calamine' -or
    $evidence.release.cleanWindowsSmokePassed -ne $true -or
    $evidence.release.calamineLicenseNoticeIncluded -ne $true -or
    $evidence.release.releasedExecutablesSigned -ne $true) {
    throw 'Release evidence must select Calamine, pass clean-Windows smoke, include notices, and sign released executables.'
}

if ([string]::IsNullOrWhiteSpace($ArtifactPath) -or
    -not (Test-Path -LiteralPath $ArtifactPath -PathType Container)) {
    throw 'Release verification requires an existing artifact directory.'
}

if (-not (Get-ChildItem -LiteralPath $ArtifactPath -Recurse -File | Where-Object {
            $_.Name -ieq 'excel-parser.exe'
        })) {
    throw 'Customer artifact does not contain excel-parser.exe.'
}

$forbiddenRuntimeItems = @(Get-ChildItem -LiteralPath $ArtifactPath -Recurse -Force | Where-Object {
    if ($_.PSIsContainer) {
        $_.Name -in @('3810', 'python', 'python38', '.venv')
    }
    else {
        $_.Name -ieq 'libxl.dll' -or
        $_.Name -imatch '^python(?:\d+)?(?:_d)?\.dll$' -or
        $_.Name -imatch '^pythonw?\.exe$'
    }
})
if ($forbiddenRuntimeItems.Count -ne 0) {
    $relativeItems = @($forbiddenRuntimeItems | ForEach-Object { $_.FullName.Substring([IO.Path]::GetFullPath($ArtifactPath).Length).TrimStart('\') })
    throw "Customer artifact contains a forbidden parser runtime: $($relativeItems -join ', ')"
}

Write-Output 'PASS: Calamine customer-release gate.'
