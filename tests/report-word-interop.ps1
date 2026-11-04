param([string]$InputPath,[string]$OutputRoot,[ValidateSet('Word','WPS')][string]$Provider='Word',[string]$Marker='互通新增标题')
$ErrorActionPreference='Stop';$InputPath=[IO.Path]::GetFullPath($InputPath);$OutputRoot=[IO.Path]::GetFullPath($OutputRoot)
if(Test-Path -LiteralPath $OutputRoot){throw 'Existing evidence output'}
[IO.Directory]::CreateDirectory($OutputRoot)|Out-Null;$path=Join-Path $OutputRoot 'interop.docx';Copy-Item -LiteralPath $InputPath -Destination $path
$application=$null;$document=$null
try{
    $application=New-Object -ComObject $(if($Provider -eq 'Word'){'Word.Application'}else{'KWPS.Application'});$application.Visible=$false;$application.DisplayAlerts=0
    $providerPath=[string]$application.Path
    if($Provider -eq 'Word' -and $providerPath -notmatch 'Microsoft Office'){throw 'Wrong Word provider'}
    if($Provider -eq 'WPS' -and $providerPath -notmatch 'Kingsoft|WPS'){throw 'Wrong WPS provider'}
    $document=$application.Documents.Open($path,$false,$false,$false)
    if([string]$document.Content.Text -notmatch '已完成编辑核对'){throw 'Other provider body edit was lost'}
    if([string]$document.Tables.Item(1).Cell(2,2).Range.Text -notmatch '12345.68'){throw 'Other provider cell edit was lost'}
    $style=$null;foreach($p in $document.Paragraphs){if([int]$p.OutlineLevel -eq 2){$style=$p.Range.Style;break}}
    if(-not $style){throw 'No native heading2 style'}
    $range=$document.Range($document.Content.End-1,$document.Content.End-1);$range.InsertBefore($Marker+"`r")
    $search=$document.Content.Duplicate;if(-not $search.Find.Execute($Marker)){throw 'Heading insertion failed'}
    $search.Paragraphs.Item(1).Range.Style=$style
    $document.TablesOfContents.Item(1).Update();$null=$document.Fields.Update();$document.Repaginate()
    $number=[string]$search.Paragraphs.Item(1).Range.ListFormat.ListString
    $diagnostic=@{provider=$Provider;style=[string]$search.Paragraphs.Item(1).Range.Style.NameLocal;outline=[int]$search.Paragraphs.Item(1).OutlineLevel;number=$number;referenceStyle=[string]$style.NameLocal}
    [IO.File]::WriteAllText((Join-Path $OutputRoot 'heading-diagnostic.json'),($diagnostic|ConvertTo-Json),(New-Object Text.UTF8Encoding($false)))
    if($number -eq ''){throw 'Inserted native heading did not inherit numbering'}
    if([string]$document.TablesOfContents.Item(1).Range.Text -notmatch [regex]::Escape($Marker)){throw 'Inserted heading missing from updated TOC'}
    $document.Save();$document.Close(0);[void][Runtime.InteropServices.Marshal]::ReleaseComObject($document)
    $document=$application.Documents.Open($path,$false,$false,$false)
    if([string]$document.Content.Text -notmatch [regex]::Escape($Marker)){throw 'New heading not preserved on reopen'}
    if($document.Tables.Count -ne 4 -or $document.InlineShapes.Count -ne 1){throw 'Interop changed native table/image counts'}
    $record=@{passed=$true;provider=$Provider;providerPath=$providerPath;marker=$Marker;insertedNumber=$number;sourceSha256=(Get-FileHash -LiteralPath $InputPath).Hash.ToLowerInvariant();scope='Actual provider reopen of other-provider edited sample; inserted native heading inherited numbering and updated TOC; body/cell edits and table/image counts preserved';screenshots=0}
    [IO.File]::WriteAllText((Join-Path $OutputRoot 'result.json'),($record|ConvertTo-Json -Depth 5),(New-Object Text.UTF8Encoding($false)))
}finally{
    if($document){try{$document.Close(0)}catch{};[void][Runtime.InteropServices.Marshal]::ReleaseComObject($document)}
    if($application){try{$application.Quit()}catch{};[void][Runtime.InteropServices.Marshal]::ReleaseComObject($application)}
}
