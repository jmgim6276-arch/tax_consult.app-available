param([Parameter(Mandatory=$true)][string]$ReportDirectory,[Parameter(Mandatory=$true)][string]$OutputDirectory)
$ErrorActionPreference='Stop'
$reports=(Resolve-Path -LiteralPath $ReportDirectory).Path
$destination=[IO.Path]::GetFullPath($OutputDirectory)
New-Item -ItemType Directory -Force -Path $destination | Out-Null
$cases=Get-Content (Join-Path $reports 'composition.json') -Raw -Encoding UTF8 | ConvertFrom-Json
if($cases.Count -ne 20){throw 'Expected 20 reports'}
$application=New-Object -ComObject PowerPoint.Application
$holder=$application.Presentations.Add(0);$records=New-Object System.Collections.Generic.List[object]
try {
    foreach($case in $cases) {
        $deck=$application.Presentations.Open((Join-Path (Join-Path $reports $case.case) 'native.pptx'),-1,0,0)
        try {
            if($deck.Slides.Count -ne $case.pages){throw 'Page count changed'}
            for($page=1;$page -le $deck.Slides.Count;$page++) {
                $slide=$deck.Slides.Item($page);$rendered=$false
                for($index=1;$index -le $slide.Shapes.Count;$index++) {
                    $shape=$slide.Shapes.Item($index)
                    if($shape.HasTable -ne -1){continue}
                    if(!$rendered){$slide.Export((Join-Path $destination "$($case.case)-$page.png"),'PNG',1280,720);$rendered=$true}
                    $height=0.0;$width=0.0
                    for($row=1;$row -le $shape.Table.Rows.Count;$row++){$height+=$shape.Table.Rows.Item($row).Height}
                    for($column=1;$column -le $shape.Table.Columns.Count;$column++){$width+=$shape.Table.Columns.Item($column).Width}
                    $right=$shape.Left+$width;$bottom=$shape.Top+$height
                    $records.Add([pscustomobject]@{file=$case.case;page=$page;shape=$index;top=$shape.Top;left=$shape.Left;
                        right=$right;bottom=$bottom;pageWidth=$deck.PageSetup.SlideWidth;pageHeight=$deck.PageSetup.SlideHeight;
                        failed=($shape.Left -lt -0.5 -or $shape.Top -lt -0.5 -or $right -gt $deck.PageSetup.SlideWidth+0.5 -or $bottom -gt $deck.PageSetup.SlideHeight+0.5)})
                }
            }
        } finally {$deck.Close()}
        Write-Output "Measured full table frames: $($case.case)"
    }
} finally {$holder.Close();try{$application.Quit()}catch{}}
$failures=@($records | Where-Object failed)
@{reports=$cases.Count;tables=$records.Count;failures=$failures.Count;records=$records.ToArray()} | ConvertTo-Json -Depth 6 |
    Set-Content (Join-Path $destination 'table-frames.json') -Encoding UTF8
Write-Output "$($failures.Count) off-page table frames in $($records.Count) tables."
if($failures.Count){exit 1}
