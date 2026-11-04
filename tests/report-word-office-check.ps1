param([Parameter(Mandatory=$true)][string]$InputPath,[Parameter(Mandatory=$true)][string]$OutputRoot,[ValidateSet('Word','WPS')][string]$Provider='Word',[switch]$NoPdf)
$ErrorActionPreference='Stop'
$InputPath=[IO.Path]::GetFullPath($InputPath)
$OutputRoot=[IO.Path]::GetFullPath($OutputRoot)
if(Test-Path -LiteralPath $OutputRoot){throw 'Evidence output already exists'}
[IO.Directory]::CreateDirectory($OutputRoot) | Out-Null
$documentPath=Join-Path $OutputRoot 'edited.docx'
Copy-Item -LiteralPath $InputPath -Destination $documentPath
$beforeHash=(Get-FileHash -LiteralPath $InputPath -Algorithm SHA256).Hash.ToLowerInvariant()
$application=$null;$document=$null
function Stage([string]$Name){[IO.File]::AppendAllText((Join-Path $OutputRoot 'stages.log'),((Get-Date).ToString('o')+' '+$Name+"`n"))}
try {
    Stage 'create application'
    $application=New-Object -ComObject $(if($Provider -eq 'Word'){'Word.Application'}else{'KWPS.Application'})
    $application.Visible=$false
    $application.DisplayAlerts=0
    try {$application.AutomationSecurity=3} catch {}
    $applicationPath=[string]$application.Path
    $version=[string]$application.Version
    if($Provider -eq 'Word' -and $applicationPath -notmatch 'Microsoft Office'){throw "Not the actual Microsoft Word provider: $applicationPath"}
    if($Provider -eq 'WPS' -and $applicationPath -notmatch 'Kingsoft|WPS'){throw "Not the actual WPS provider: $applicationPath"}
    $document=$application.Documents.Open($documentPath,$false,$false,$false)
    Stage 'opened document'
    if($document.ReadOnly){throw 'Document unexpectedly read-only'}
    if($document.TablesOfContents.Count -ne 1){throw 'Native TOC field not recognized'}
    $document.TablesOfContents.Item(1).Update()
    $null=$document.Fields.Update()
    $range=$document.Content.Duplicate
    $found=$range.Find.Execute('合成测试正文')
    if(-not $found){throw 'Editable body text was not found'}
    $range.Text='已完成编辑核对'
    if($document.Tables.Count -lt 2){throw 'Native editable tables not recognized'}
    $cell=$document.Tables.Item(1).Cell(2,2).Range
    $cell.End=$cell.End-1
    $cell.Text='12345.68'
    $document.TablesOfContents.Item(1).Update()
    $null=$document.Fields.Update()
    $document.Repaginate()
    $tocRange=$document.TablesOfContents.Item(1).Range.Duplicate
    $tocRange.Collapse(1)
    $tocPage=[int]$tocRange.Information(3)
    if($tocPage -ne 2){throw "TOC must start on physical page 2, observed $tocPage"}
    $headings=@()
    foreach($p in $document.Paragraphs){
        $level=[int]$p.OutlineLevel
        if($level -ge 1 -and $level -le 4){$headings+=@{level=$level;text=([string]$p.Range.Text).Trim();number=[string]$p.Range.ListFormat.ListString}}
    }
    if(@($headings | Where-Object {$_.level -eq 1}).Count -ne 2){throw 'Chapter headings not recognized'}
    $third=@($headings | Where-Object {$_.level -eq 3})
    [IO.File]::WriteAllText((Join-Path $OutputRoot 'heading-diagnostic.json'),($headings | ConvertTo-Json -Depth 5),(New-Object Text.UTF8Encoding($false)))
    if($third.Count -ne 2 -or $third[0].number -ne '1.' -or $third[1].number -ne '1.'){throw 'Multilevel heading restart failed'}
    Stage 'numbering passed'
    $pages=[int]$document.ComputeStatistics(2)
    Stage 'page count read'
    $tables=[int]$document.Tables.Count
    $images=[int]$document.InlineShapes.Count
    if($images -ne 1){throw 'Inline chart image missing'}
    $document.Save()
    Stage 'saved edits'
    $document.Close(0);[void][Runtime.InteropServices.Marshal]::ReleaseComObject($document);$document=$null
    $document=$application.Documents.Open($documentPath,$false,$false,$false)
    Stage 'reopened edits'
    if([string]$document.Content.Text -notmatch '已完成编辑核对'){throw 'Body edit not preserved on reopen'}
    if([string]$document.Tables.Item(1).Cell(2,2).Range.Text -notmatch '12345.68'){throw 'Cell edit not preserved on reopen'}
    $document.TablesOfContents.Item(1).Update()
    $document.Repaginate()
    $pdf=Join-Path $OutputRoot 'rendered.pdf'
    if(-not $NoPdf){
        Stage 'export PDF'
        $document.ExportAsFixedFormat($pdf,17)
        Stage 'exported PDF'
        if(-not (Test-Path -LiteralPath $pdf)){throw 'PDF render was not produced'}
    }
    $document.Close(0);[void][Runtime.InteropServices.Marshal]::ReleaseComObject($document);$document=$null
    $record=[ordered]@{passed=$true;provider=$Provider;applicationPath=$applicationPath;version=$version;source=$InputPath;sourceSha256=$beforeHash;edited=$documentPath;editedSha256=(Get-FileHash -LiteralPath $documentPath -Algorithm SHA256).Hash.ToLowerInvariant();tocPage=$tocPage;pages=$pages;tables=$tables;images=$images;headings=$headings;pdf=if($NoPdf){$null}else{$pdf};screenshots=0;method='Actual provider COM, native body/cell edit, save/reopen and real TOC update; PDF field is null when deliberately skipped, no screenshot yet'}
    [IO.File]::WriteAllText((Join-Path $OutputRoot 'result.json'),($record | ConvertTo-Json -Depth 8),(New-Object Text.UTF8Encoding($false)))
    $record | Select-Object passed,provider,version,tocPage,pages,tables,images | ConvertTo-Json -Compress
} finally {
    Stage 'cleanup'
    if($document){try{$document.Close(0)}catch{};[void][Runtime.InteropServices.Marshal]::ReleaseComObject($document)}
    if($application){try{$application.Quit()}catch{};[void][Runtime.InteropServices.Marshal]::ReleaseComObject($application)}
}
