param([Parameter(Mandatory=$true)][string]$ReportDirectory,[Parameter(Mandatory=$true)][string]$OutputDirectory)
$ErrorActionPreference='Stop'
$reports=(Resolve-Path -LiteralPath $ReportDirectory).Path
$destination=[IO.Path]::GetFullPath($OutputDirectory)
New-Item -ItemType Directory -Force -Path $destination | Out-Null
$cases=@(Get-ChildItem -LiteralPath $reports -Filter 'case-*-native.pptx' | ForEach-Object {
    $name=$_.BaseName -replace '-native$',''
    $stem=$name -replace '-(commercial|dark|red|green|white)$',''
    $metadata=Get-Content (Join-Path $reports "$stem.json") -Raw -Encoding UTF8 | ConvertFrom-Json
    $kept=@(61..74 | Where-Object {$metadata.deleted -notcontains $_})
    [pscustomobject]@{case=$name;native=$_.FullName;pages=1+$kept.Count+$metadata.continuations.Count}
})
if($cases.Count -ne 80){throw 'Expected 80 verified asset chapters'}
$application=New-Object -ComObject PowerPoint.Application
$servers=@()
foreach($view in @([Microsoft.Win32.RegistryView]::Registry32,[Microsoft.Win32.RegistryView]::Registry64)) {
    $registry=[Microsoft.Win32.RegistryKey]::OpenBaseKey([Microsoft.Win32.RegistryHive]::ClassesRoot,$view)
    try {
        $key=$registry.OpenSubKey('CLSID\{91493441-5A91-11CF-8700-00AA0060263B}\LocalServer32')
        if($key){try{$servers+=@{view=$view.ToString();command=$key.GetValue('')}}finally{$key.Dispose()}}
    } finally {$registry.Dispose()}
}
@{progId='PowerPoint.Application';registeredServers=$servers;capturedAt=(Get-Date).ToString('o')} |
    ConvertTo-Json -Depth 5 | Set-Content (Join-Path $destination 'visual-renderer.json') -Encoding UTF8
$holder=$application.Presentations.Add(0);$count=0;$records=New-Object System.Collections.Generic.List[object]
$frames=New-Object System.Collections.Generic.List[object]
try {
    foreach($case in $cases) {
        foreach($kind in @('native')) {
            $path=$case.native
            $deck=$application.Presentations.Open($path,-1,0,0)
            try {
                if($deck.Slides.Count -ne $case.pages){throw "Unexpected page count: $path"}
                for($page=1;$page -le $deck.Slides.Count;$page++) {
                    $slide=$deck.Slides.Item($page)
                    $hasTable=$false
                    for($index=1;$index -le $slide.Shapes.Count;$index++){if($slide.Shapes.Item($index).HasTable -eq -1){$hasTable=$true}}
                    if(!$hasTable){continue}
                    $file=Join-Path $destination "$($case.case)-$kind-$page.png"
                    $slide.Export($file,'PNG',1280,720)
                    if(!(Test-Path -LiteralPath $file)){throw "Missing export: $file"};$count++
                    if($kind -ne 'native'){continue}
                    for($index=1;$index -le $slide.Shapes.Count;$index++) {
                        $shape=$slide.Shapes.Item($index)
                        if($shape.HasTable -ne -1){continue}
                        $table=$shape.Table
                        $totalHeight=0.0;$totalWidth=0.0
                        for($row=1;$row -le $table.Rows.Count;$row++){$totalHeight+=$table.Rows.Item($row).Height}
                        for($column=1;$column -le $table.Columns.Count;$column++){$totalWidth+=$table.Columns.Item($column).Width}
                        $right=$shape.Left+$totalWidth;$bottom=$shape.Top+$totalHeight
                        $frames.Add([pscustomobject]@{file=$case.case;page=$page;shape=$index;top=$shape.Top;left=$shape.Left;
                            right=$right;bottom=$bottom;pageWidth=$deck.PageSetup.SlideWidth;pageHeight=$deck.PageSetup.SlideHeight;
                            failed=($shape.Left -lt -0.5 -or $shape.Top -lt -0.5 -or $right -gt $deck.PageSetup.SlideWidth+0.5 -or $bottom -gt $deck.PageSetup.SlideHeight+0.5)})
                        for($row=1;$row -le $table.Rows.Count;$row++){for($column=1;$column -le $table.Columns.Count;$column++) {
                            $cell=$table.Cell($row,$column).Shape;$frame=$cell.TextFrame;$text=$frame.TextRange
                            $availableHeight=$cell.Height-$frame.MarginTop-$frame.MarginBottom
                            $availableWidth=$cell.Width-$frame.MarginLeft-$frame.MarginRight
                            $records.Add([pscustomobject]@{file=$case.case;page=$page;shape=$index;row=$row;column=$column;text=$text.Text;
                                height=$text.BoundHeight;availableHeight=$availableHeight;width=$text.BoundWidth;availableWidth=$availableWidth;
                                failed=($text.BoundHeight -gt $availableHeight+0.5 -or $text.BoundWidth -gt $availableWidth+0.5)})
                        }}
                    }
                }
            } finally {$deck.Close()}
        }
        Write-Output "Measured asset chapter: $($case.case), $($case.pages) pages each"
    }
} finally {$holder.Close();try{$application.Quit()}catch{}}
$failures=@($records | Where-Object failed)
$frameFailures=@($frames | Where-Object failed)
@{reports=$cases.Count;tables=$frames.Count;failures=$frameFailures.Count;records=$frames.ToArray()} | ConvertTo-Json -Depth 6 |
    Set-Content (Join-Path $destination 'table-frames.json') -Encoding UTF8
@{screens=$count;cells=$records.Count;failures=$failures.Count;records=$records.ToArray()} | ConvertTo-Json -Depth 8 |
    Set-Content (Join-Path $destination 'table-layout.json') -Encoding UTF8
if($count -eq 0 -or $frames.Count -eq 0){throw 'No asset tables were measured'}
Write-Output "Rendered $count asset table pages; $($failures.Count) cell-bound findings in $($records.Count) cells."
Write-Output "$($frameFailures.Count) off-page table frames in $($frames.Count) tables."
