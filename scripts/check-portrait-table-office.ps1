param(
    [Parameter(Mandatory=$true)][string]$InputRoot,
    [Parameter(Mandatory=$true)][string]$OutputRoot,
    [ValidateSet('Word','WPS')][string]$Provider='Word',
    [switch]$SkipPdf
)
$ErrorActionPreference='Stop'
$InputRoot=[IO.Path]::GetFullPath($InputRoot)
$OutputRoot=[IO.Path]::GetFullPath($OutputRoot)
if(Test-Path -LiteralPath $OutputRoot){throw 'Evidence output exists'}
[void][IO.Directory]::CreateDirectory($OutputRoot)
$manifest=Get-Content -LiteralPath (Join-Path $InputRoot 'sample-manifest.json') -Encoding UTF8 -Raw | ConvertFrom-Json
Add-Type -TypeDefinition 'using System;using System.Runtime.InteropServices;public class PortraitOfficePid{[DllImport("user32.dll")]public static extern uint GetWindowThreadProcessId(IntPtr h,out uint p);}'
$before=@(Get-Process -Name $(if($Provider -eq 'Word'){'WINWORD'}else{'wps'}) -ErrorAction SilentlyContinue | Select-Object -ExpandProperty Id)
$application=$null;$document=$null;$owned=$false;$applicationPid=0
function Stage([string]$name){[IO.File]::AppendAllText((Join-Path $OutputRoot 'stages.log'),((Get-Date).ToString('o')+' '+$name+"`n"))}
try {
    Stage 'create native provider'
    $application=New-Object -ComObject $(if($Provider -eq 'Word'){'Word.Application'}else{'KWPS.Application'})
    [uint32]$pidValue=0
    try{if($application.Hwnd){[void][PortraitOfficePid]::GetWindowThreadProcessId([IntPtr]$application.Hwnd,[ref]$pidValue)}}catch{}
    $applicationPid=$pidValue;$owned=$applicationPid -gt 0 -and $applicationPid -notin $before
    # Office may return an existing application. Only document copies belong to
    # this task; do not change application settings or quit a shared instance.
    if($owned){
        $application.Visible=$false;$application.DisplayAlerts=0
        try{$application.AutomationSecurity=3}catch{}
    }
    $providerPath=[string]$application.Path
    if($Provider -eq 'Word' -and $providerPath -notmatch 'Microsoft Office'){throw 'Not actual Microsoft Word'}
    if($Provider -eq 'WPS' -and $providerPath -notmatch 'Kingsoft|WPS'){throw 'Not actual WPS'}
    $records=@()
    foreach($sample in $manifest.samples){
        $source=Join-Path $InputRoot $sample.file
        if((Get-FileHash -LiteralPath $source).Hash.ToLowerInvariant() -ne $sample.sha256){throw 'Input hash mismatch'}
        $path=Join-Path $OutputRoot ($sample.kind+'.docx')
        Copy-Item -LiteralPath $source -Destination $path
        Stage ('open '+$sample.kind)
        $document=$application.Documents.Open($path,$false,$false,$false)
        if($document.ReadOnly){throw 'Sample opened read-only'}
        if($document.Tables.Count -ne 1 -or $document.InlineShapes.Count -ne 0){throw 'Expected a single editable native table and no images'}
        $table=$document.Tables.Item(1)
        if($table.Rows.Count -ne $sample.rows -or $table.Rows.Item(1).Cells.Count -ne $sample.columns){throw 'Grid dimensions changed'}
        if(-not [bool]$table.Rows.Item(1).HeadingFormat){throw 'Repeating business header is missing'}
        foreach($section in $document.Sections){
            if([int]$section.PageSetup.Orientation -ne 0){throw 'Not entirely portrait'}
            if([Math]::Abs([double]$section.PageSetup.PageWidth-595.3) -gt 1){throw 'Not A4 width'}
        }
        # Exercise actual native cell editing, then restore its exact original text.
        $range=$table.Cell(2,1).Range.Duplicate;$range.End=$range.End-1
        $original=[string]$range.Text;$range.Text=$original+' EDIT_CHECK'
        if(-not ([string]$table.Cell(2,1).Range.Text).Contains('EDIT_CHECK')){throw 'Native editing failed'}
        $range=$table.Cell(2,1).Range.Duplicate;$range.End=$range.End-1;$range.Text=$original
        $document.Repaginate();$null=$document.Fields.Update()
        $initialPages=[int]$document.ComputeStatistics(2)
        $pages=$initialPages
        if($pages -lt 2){throw 'Long table did not paginate'}
        $rowPages=@()
        foreach($r in @(1,2,3,[int]$sample.rows)){
            $a=$table.Rows.Item($r).Range.Duplicate;$a.Collapse(1)
            $z=$table.Rows.Item($r).Range.Duplicate;$z.End=$z.End-1;$z.Collapse(0)
            $rowPages+=@{row=$r;startPage=[int]$a.Information(3);endPage=[int]$z.Information(3)}
        }
        Stage ('save '+$sample.kind)
        $document.Save();$document.Repaginate();$savedPages=[int]$document.ComputeStatistics(2)
        $document.Close(0);[void][Runtime.InteropServices.Marshal]::ReleaseComObject($document);$document=$null
        $document=$application.Documents.Open($path,$false,$false,$false);$document.Repaginate()
        $reopenedPages=[int]$document.ComputeStatistics(2)
        $pagination=@{initial=$initialPages;saved=$savedPages;reopened=$reopenedPages}
        [IO.File]::WriteAllText((Join-Path $OutputRoot ($sample.kind+'-pagination.json')),(ConvertTo-Json $pagination),(New-Object Text.UTF8Encoding($false)))
        if($document.Tables.Item(1).Rows.Count -ne $sample.rows){throw 'Save/reopen changed rows'}
        # Native Office can normalize imported OOXML on first save. Verify that
        # the actual saved artifact is stable over another save/close/reopen.
        $pages=$reopenedPages;$document.Save();$document.Close(0)
        [void][Runtime.InteropServices.Marshal]::ReleaseComObject($document);$document=$null
        $document=$application.Documents.Open($path,$false,$false,$false);$document.Repaginate()
        if([int]$document.ComputeStatistics(2) -ne $pages -or $document.Tables.Item(1).Rows.Count -ne $sample.rows){throw 'Normalized saved artifact changed on second save/reopen'}
        $pdf=Join-Path $OutputRoot ($sample.kind+'.pdf')
        if(-not $SkipPdf){Stage ('export '+$sample.kind+' PDF');$document.ExportAsFixedFormat($pdf,17)}
        $document.Close(0);[void][Runtime.InteropServices.Marshal]::ReleaseComObject($document);$document=$null
        if((Get-FileHash -LiteralPath $source).Hash.ToLowerInvariant() -ne $sample.sha256){throw 'Original sample changed'}
        $pdfHash=$null;if(-not $SkipPdf){$pdfHash=(Get-FileHash -LiteralPath $pdf).Hash.ToLowerInvariant()}
        $records+=@{kind=$sample.kind;path=$path;pdfPath=$(if($SkipPdf){$null}else{$pdf});pages=$pages;initialPagination=$pagination;rows=[int]$sample.rows;columns=[int]$sample.columns;nativeEditable=$true;savedAndReopened=$true;portrait=$true;rowPages=$rowPages;docxSha256=(Get-FileHash -LiteralPath $path).Hash.ToLowerInvariant();pdfSha256=$pdfHash}
    }
    $result=@{provider=$Provider;providerPath=$providerPath;providerVersion=[string]$application.Version;providerPid=$applicationPid;ownedInstance=$owned;records=$records;passed=$true;screenshots=0}
    [IO.File]::WriteAllText((Join-Path $OutputRoot 'result.json'),(ConvertTo-Json -InputObject $result -Depth 10),(New-Object Text.UTF8Encoding($false)))
    Stage 'passed'
} finally {
    if($document){try{$document.Close(0)}catch{};[void][Runtime.InteropServices.Marshal]::ReleaseComObject($document)}
    if($application){if($owned){try{$application.Quit()}catch{}};[void][Runtime.InteropServices.Marshal]::ReleaseComObject($application)}
}
