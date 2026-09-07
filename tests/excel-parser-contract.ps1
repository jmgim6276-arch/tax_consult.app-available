param(
    [string]$ParserPath = "",
    [string]$SamplePath = "",
    [string]$EncryptedSamplePath = "",
    [int]$TimeoutMilliseconds = 10000
)

$ErrorActionPreference = "Stop"

$repoRoot = Split-Path -Parent $PSScriptRoot
if ([string]::IsNullOrWhiteSpace($ParserPath)) {
    $candidates = @(
        (Join-Path $repoRoot "excel-parser\target\i686-pc-windows-gnu\release\excel-parser.exe"),
        (Join-Path $repoRoot "excel-parser\target\release\excel-parser.exe"),
        (Join-Path $repoRoot "excel-parser\target\debug\excel-parser.exe")
    )
    $ParserPath = $candidates | Where-Object { Test-Path -LiteralPath $_ -PathType Leaf } | Select-Object -First 1
}

if ([string]::IsNullOrWhiteSpace($ParserPath) -or -not (Test-Path -LiteralPath $ParserPath -PathType Leaf)) {
    throw "Calamine parser worker is missing. Build excel-parser before running this contract test."
}

$tempRoot = Join-Path ([System.IO.Path]::GetTempPath()) ("caishui-parser-contract-" + [Guid]::NewGuid().ToString("N"))
$fixturePath = Join-Path $tempRoot "anonymous-four-statements.xlsx"
$sparseFixturePath = Join-Path $tempRoot "oversized-sparse-range.xlsx"
$corruptFixturePath = Join-Path $tempRoot "corrupt.xlsx"
$encryptedContainerPath = Join-Path $tempRoot "encrypted-container.xlsx"

function Invoke-ParserRequest {
    param(
        [string]$Path,
        [string]$RequestId
    )

    $request = @{
        schemaVersion = 1
        requestId = $RequestId
        path = $Path
    } | ConvertTo-Json -Compress

    $startInfo = New-Object System.Diagnostics.ProcessStartInfo
    $startInfo.FileName = (Resolve-Path -LiteralPath $ParserPath).Path
    $startInfo.UseShellExecute = $false
    $startInfo.CreateNoWindow = $true
    $startInfo.RedirectStandardInput = $true
    $startInfo.RedirectStandardOutput = $true
    $startInfo.RedirectStandardError = $true
    $startInfo.StandardOutputEncoding = New-Object System.Text.UTF8Encoding($false)
    $startInfo.StandardErrorEncoding = New-Object System.Text.UTF8Encoding($false)

    $process = New-Object System.Diagnostics.Process
    $process.StartInfo = $startInfo
    try {
        if (-not $process.Start()) {
            throw "Unable to start parser worker."
        }
        # Read both streams concurrently so a large valid response cannot block the worker.
        $stdoutTask = $process.StandardOutput.ReadToEndAsync()
        $stderrTask = $process.StandardError.ReadToEndAsync()
        $requestBytes = (New-Object System.Text.UTF8Encoding($false)).GetBytes($request + "`n")
        $process.StandardInput.BaseStream.Write($requestBytes, 0, $requestBytes.Length)
        $process.StandardInput.BaseStream.Flush()
        $process.StandardInput.Close()

        if (-not $process.WaitForExit($TimeoutMilliseconds)) {
            $process.Kill()
            throw "Parser worker exceeded the contract timeout."
        }

        $stdout = $stdoutTask.Result
        $stderr = $stderrTask.Result
        if ($process.ExitCode -ne 0) {
            throw "Parser worker exited with code $($process.ExitCode)."
        }
        if ([string]::IsNullOrWhiteSpace($stdout)) {
            throw "Parser worker returned an empty response."
        }

        return [PSCustomObject]@{
            Response = ($stdout | ConvertFrom-Json)
            Stderr = $stderr
        }
    }
    finally {
        $process.Dispose()
    }
}

function Add-ZipTextEntry {
    param(
        [System.IO.Compression.ZipArchive]$Archive,
        [string]$EntryName,
        [string]$Content
    )

    $entry = $Archive.CreateEntry($EntryName)
    $stream = $entry.Open()
    try {
        $writer = New-Object System.IO.StreamWriter(
            $stream,
            (New-Object System.Text.UTF8Encoding($false)))
        try {
            $writer.Write($Content)
        }
        finally {
            $writer.Dispose()
        }
    }
    finally {
        $stream.Dispose()
    }
}

function New-AnonymousWorkbookFixture {
    param(
        [string]$Path,
        [string]$FirstSheetDimension = 'A1:B2'
    )

    Add-Type -AssemblyName System.IO.Compression
    Add-Type -AssemblyName System.IO.Compression.FileSystem

    $stream = [System.IO.File]::Open($Path, [System.IO.FileMode]::CreateNew)
    try {
        $archive = New-Object System.IO.Compression.ZipArchive(
            $stream,
            [System.IO.Compression.ZipArchiveMode]::Create,
            $false)
        try {
            Add-ZipTextEntry $archive "[Content_Types].xml" @'
<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<Types xmlns="http://schemas.openxmlformats.org/package/2006/content-types">
  <Default Extension="rels" ContentType="application/vnd.openxmlformats-package.relationships+xml"/>
  <Default Extension="xml" ContentType="application/xml"/>
  <Override PartName="/xl/workbook.xml" ContentType="application/vnd.openxmlformats-officedocument.spreadsheetml.sheet.main+xml"/>
  <Override PartName="/xl/styles.xml" ContentType="application/vnd.openxmlformats-officedocument.spreadsheetml.styles+xml"/>
  <Override PartName="/xl/worksheets/sheet1.xml" ContentType="application/vnd.openxmlformats-officedocument.spreadsheetml.worksheet+xml"/>
  <Override PartName="/xl/worksheets/sheet2.xml" ContentType="application/vnd.openxmlformats-officedocument.spreadsheetml.worksheet+xml"/>
  <Override PartName="/xl/worksheets/sheet3.xml" ContentType="application/vnd.openxmlformats-officedocument.spreadsheetml.worksheet+xml"/>
  <Override PartName="/xl/worksheets/sheet4.xml" ContentType="application/vnd.openxmlformats-officedocument.spreadsheetml.worksheet+xml"/>
</Types>
'@
            Add-ZipTextEntry $archive "_rels/.rels" @'
<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships">
  <Relationship Id="rId1" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/officeDocument" Target="xl/workbook.xml"/>
</Relationships>
'@
            Add-ZipTextEntry $archive "xl/workbook.xml" @'
<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<workbook xmlns="http://schemas.openxmlformats.org/spreadsheetml/2006/main" xmlns:r="http://schemas.openxmlformats.org/officeDocument/2006/relationships">
  <sheets>
    <sheet name="资产负债表" sheetId="1" r:id="rId1"/>
    <sheet name="利润表" sheetId="2" r:id="rId2"/>
    <sheet name="现金流量表" sheetId="3" r:id="rId3"/>
    <sheet name="利润表季报" sheetId="4" r:id="rId4"/>
  </sheets>
</workbook>
'@
            Add-ZipTextEntry $archive "xl/_rels/workbook.xml.rels" @'
<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships">
  <Relationship Id="rId1" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/worksheet" Target="worksheets/sheet1.xml"/>
  <Relationship Id="rId2" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/worksheet" Target="worksheets/sheet2.xml"/>
  <Relationship Id="rId3" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/worksheet" Target="worksheets/sheet3.xml"/>
  <Relationship Id="rId4" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/worksheet" Target="worksheets/sheet4.xml"/>
  <Relationship Id="rId5" Type="http://schemas.openxmlformats.org/officeDocument/2006/relationships/styles" Target="styles.xml"/>
</Relationships>
'@
            Add-ZipTextEntry $archive "xl/styles.xml" @'
<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<styleSheet xmlns="http://schemas.openxmlformats.org/spreadsheetml/2006/main">
  <fonts count="1"><font/></fonts><fills count="1"><fill/></fills><borders count="1"><border/></borders>
  <cellStyleXfs count="1"><xf/></cellStyleXfs><cellXfs count="1"><xf/></cellXfs>
</styleSheet>
'@

            $sheetNames = @('资产负债表', '利润表', '现金流量表', '利润表季报')
            for ($index = 0; $index -lt $sheetNames.Count; $index++) {
                $dimension = if ($index -eq 0) { $FirstSheetDimension } else { 'A1:B2' }
                $sheetXml = @"
<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<worksheet xmlns="http://schemas.openxmlformats.org/spreadsheetml/2006/main">
  <dimension ref="$dimension"/>
  <sheetData>
    <row r="1"><c r="A1" t="inlineStr"><is><t>$($sheetNames[$index])</t></is></c><c r="B1"><v>123.45</v></c></row>
    <row r="2"><c r="A2" t="inlineStr"><is><t>匿名科目</t></is></c><c r="B2"><v>-6.5</v></c></row>
  </sheetData>
</worksheet>
"@
                Add-ZipTextEntry $archive ("xl/worksheets/sheet{0}.xml" -f ($index + 1)) $sheetXml
            }
        }
        finally {
            $archive.Dispose()
        }
    }
    finally {
        $stream.Dispose()
    }
}

New-Item -ItemType Directory -Path $tempRoot | Out-Null
try {
    New-AnonymousWorkbookFixture $fixturePath
    New-AnonymousWorkbookFixture $sparseFixturePath -FirstSheetDimension 'A1:XFD1048576'
    [System.IO.File]::WriteAllText(
        $corruptFixturePath,
        'not an OOXML workbook',
        (New-Object System.Text.UTF8Encoding($false)))
    $encryptedContainer = New-Object byte[] 512
    [byte[]]$oleHeader = @(0xD0, 0xCF, 0x11, 0xE0, 0xA1, 0xB1, 0x1A, 0xE1)
    [Array]::Copy($oleHeader, $encryptedContainer, $oleHeader.Length)
    [System.IO.File]::WriteAllBytes($encryptedContainerPath, $encryptedContainer)

    $requestId = [Guid]::NewGuid().ToString("N")
    $result = Invoke-ParserRequest -Path $fixturePath -RequestId $requestId
    $response = $result.Response
    if ($response.schemaVersion -ne 1) { throw "Unexpected schemaVersion." }
    if ($response.requestId -ne $requestId) { throw "Response requestId does not match." }
    if ($response.status -ne "ok") { throw "Parser returned error status: $($response.error.code)" }

    $expectedNames = @('资产负债表', '利润表', '现金流量表', '利润表季报')
    $actualNames = @($response.workbook.sheets | ForEach-Object { $_.name })
    if (($actualNames -join '|') -ne ($expectedNames -join '|')) {
        throw "Worksheet order or names differ from the contract."
    }

    $firstSheet = $response.workbook.sheets[0]
    if ($firstSheet.lastRow -ne 2 -or $firstSheet.lastColumn -ne 2) {
        throw "Worksheet dimensions do not use one-based contract values."
    }
    $titleCell = $firstSheet.cells | Where-Object { $_.row -eq 1 -and $_.column -eq 1 } | Select-Object -First 1
    $numberCell = $firstSheet.cells | Where-Object { $_.row -eq 1 -and $_.column -eq 2 } | Select-Object -First 1
    if ($titleCell.type -ne "text" -or $titleCell.text -ne '资产负债表') {
        throw "Text cell mapping differs from the contract."
    }
    if ($numberCell.type -ne "number" -or [Math]::Abs([double]$numberCell.number - 123.45) -gt 0.000001) {
        throw "Numeric cell mapping differs from the contract."
    }
    if (-not [string]::IsNullOrWhiteSpace($result.Stderr)) {
        throw "Successful parser run must not write workbook data or diagnostics to stderr."
    }

    $corruptResult = Invoke-ParserRequest -Path $corruptFixturePath -RequestId 'corrupt-fixture'
    if ($corruptResult.Response.status -ne 'error' -or
            $corruptResult.Response.error.code -ne 'INVALID_WORKBOOK') {
        throw 'Corrupt workbook did not fail with INVALID_WORKBOOK.'
    }

    $sparseResult = Invoke-ParserRequest -Path $sparseFixturePath -RequestId 'sparse-fixture'
    if ($sparseResult.Response.status -ne 'error' -or
            $sparseResult.Response.error.code -ne 'RESOURCE_LIMIT') {
        throw 'Oversized sparse workbook did not fail with RESOURCE_LIMIT.'
    }

    $encryptedContainerResult = Invoke-ParserRequest `
        -Path $encryptedContainerPath `
        -RequestId 'encrypted-container-fixture'
    if ($encryptedContainerResult.Response.status -ne 'error' -or
            $encryptedContainerResult.Response.error.code -ne 'ENCRYPTED_WORKBOOK') {
        throw 'Encrypted OOXML container signature was not rejected explicitly.'
    }

    if ($EncryptedSamplePath) {
        $resolvedEncryptedSamplePath = [IO.Path]::GetFullPath($EncryptedSamplePath)
        $encryptedResult = Invoke-ParserRequest `
            -Path $resolvedEncryptedSamplePath `
            -RequestId 'encrypted-fixture'
        if ($encryptedResult.Response.status -ne 'error') {
            throw 'Encrypted workbook must be rejected without returning partial data.'
        }
    }

    if ($SamplePath) {
        $resolvedSamplePath = [IO.Path]::GetFullPath($SamplePath)
        $sampleResult = Invoke-ParserRequest -Path $resolvedSamplePath -RequestId 'local-four-sheet-sample'
        if ($sampleResult.Response.status -ne 'ok') {
            throw "Local four-sheet sample failed: $($sampleResult.Response.error.code)"
        }
        $sampleNames = @($sampleResult.Response.workbook.sheets | ForEach-Object { $_.name })
        foreach ($requiredSheet in @('资产负债表', '利润表', '现金流量表', '利润表季报')) {
            if ($requiredSheet -notin $sampleNames) {
                throw "Local sample is missing required worksheet: $requiredSheet"
            }
        }
        if (-not [string]::IsNullOrWhiteSpace($sampleResult.Stderr)) {
            throw 'Local sample parse wrote unexpected data to stderr.'
        }
    }

    Write-Host "Excel parser process contract passed, including corrupt, encrypted-container, and resource-limit cases."
}
finally {
    if (Test-Path -LiteralPath $tempRoot) {
        Remove-Item -LiteralPath $tempRoot -Recurse -Force
    }
}
