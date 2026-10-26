param([string]$InputPath,[string]$OutputRoot,[ValidateSet('Word','WPS')][string]$Provider='Word',[switch]$NoPdf)
$ErrorActionPreference='Stop'
$InputPath=[IO.Path]::GetFullPath($InputPath);$OutputRoot=[IO.Path]::GetFullPath($OutputRoot)
if(Test-Path -LiteralPath $OutputRoot){throw 'Evidence output exists'}
[IO.Directory]::CreateDirectory($OutputRoot) | Out-Null
$path=Join-Path $OutputRoot 'opened.docx';Copy-Item -LiteralPath $InputPath -Destination $path
$application=$null;$document=$null
function Stage([string]$name){[IO.File]::AppendAllText((Join-Path $OutputRoot 'stages.log'),((Get-Date).ToString('o')+' '+$name+"`n"))}
try{
    $application=New-Object -ComObject $(if($Provider -eq 'Word'){'Word.Application'}else{'KWPS.Application'})
    $application.Visible=$false;$application.DisplayAlerts=0;try{$application.AutomationSecurity=3}catch{}
    $providerPath=[string]$application.Path
    if($Provider -eq 'Word' -and $providerPath -notmatch 'Microsoft Office'){throw 'Not Microsoft Word'}
    if($Provider -eq 'WPS' -and $providerPath -notmatch 'Kingsoft|WPS'){throw 'Not WPS'}
    Stage 'open'
    $document=$application.Documents.Open($path,$false,$false,$false)
    if($document.ReadOnly){throw 'Unexpected read only'}
    if($document.TablesOfContents.Count -ne 1){throw 'Native TOC missing'}
    $document.TablesOfContents.Item(1).Update();$null=$document.Fields.Update();$document.Repaginate()
    $toc=$document.TablesOfContents.Item(1).Range.Duplicate;$toc.Collapse(1);$tocPage=[int]$toc.Information(3)
    if($tocPage -ne 2){throw 'TOC page is not 2'}
    $headings=@();foreach($p in $document.Paragraphs){if([int]$p.OutlineLevel -eq 1){$headings+=@{text=([string]$p.Range.Text).Trim();number=[string]$p.Range.ListFormat.ListString;page=[int]$p.Range.Information(3)}}}
    if($headings.Count -ne 8){throw 'Expected eight native chapters'}
    foreach($p in $document.Paragraphs){if([int]$p.OutlineLevel -lt 10 -and [string]$p.Range.ListFormat.ListString -eq ''){throw 'Unnumbered native heading'}}
    $pages=[int]$document.ComputeStatistics(2);$tables=[int]$document.Tables.Count;$images=[int]$document.InlineShapes.Count
    if($tables -lt 34 -or $images -ne 29){throw 'Native tables or images missing'}
    $document.Save();Stage 'updated and saved'
    $document.Close(0);[void][Runtime.InteropServices.Marshal]::ReleaseComObject($document);$document=$application.Documents.Open($path,$false,$false,$false)
    if($document.TablesOfContents.Count -ne 1 -or $document.InlineShapes.Count -ne 29){throw 'Save/reopen lost content'}
    Stage 'reopened'
    $pdf=Join-Path $OutputRoot 'rendered.pdf'
    if(-not $NoPdf){$document.ExportAsFixedFormat($pdf,17);if(-not (Test-Path -LiteralPath $pdf)){throw 'No PDF'};Stage 'exported PDF'}
    $record=@{passed=$true;provider=$Provider;providerPath=$providerPath;version=[string]$application.Version;tocPage=$tocPage;pages=$pages;tables=$tables;images=$images;chapters=$headings;pdf=if($NoPdf){$null}else{$pdf};screenshots=0;sourceSha256=(Get-FileHash -LiteralPath $InputPath).Hash.ToLowerInvariant();scope='Real provider native eight chapter structure, numbering, TOC, save/reopen. PDF only when path present; no visual claim.'}
    [IO.File]::WriteAllText((Join-Path $OutputRoot 'result.json'),($record|ConvertTo-Json -Depth 7),(New-Object Text.UTF8Encoding($false)))
}finally{
    if($document){try{$document.Close(0)}catch{};[void][Runtime.InteropServices.Marshal]::ReleaseComObject($document)}
    if($application){try{$application.Quit()}catch{};[void][Runtime.InteropServices.Marshal]::ReleaseComObject($application)}
}
