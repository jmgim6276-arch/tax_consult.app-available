param([Parameter(Mandatory=$true)][string]$ReportDirectory,[Parameter(Mandatory=$true)][string]$OutputDirectory)
$ErrorActionPreference='Stop'
$reports=(Resolve-Path -LiteralPath $ReportDirectory).Path
$destination=[IO.Path]::GetFullPath($OutputDirectory)
New-Item -ItemType Directory -Force -Path $destination | Out-Null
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
try {
    foreach($theme in @('commercial','dark','red','green','white')) {
        foreach($case in @('case-0-0-0-0','case-1-0-0-0','case-7-0-0-0','case-15-0-0-0','case-63-0-0-0','case-127-0-0-0','case-127-1-0-0','case-127-0-1-0')) {
            $name="$case-$theme";$metadata=Get-Content (Join-Path $reports "$case.json") -Raw -Encoding UTF8 | ConvertFrom-Json
            $kept=@(88..100 | Where-Object {$metadata.deleted -notcontains $_});$expected=1+$kept.Count+$metadata.continuations.Count
            foreach($kind in @('native','reference')) {
                $deck=$application.Presentations.Open((Join-Path $reports "$name-$kind.pptx"),-1,0,0)
                try {
                    if($deck.Slides.Count -ne $expected){throw "Unexpected chapter count: $name"}
                    $first=if($expected -eq 1){1}else{2}
                    for($page=$first;$page -le $expected;$page++) {
                        $file=Join-Path $destination "$name-$kind-$page.png"
                        $deck.Slides.Item($page).Export($file,'PNG',1280,720)
                        if(!(Test-Path $file)){throw "Missing export: $file"};$count++
                        $slide=$deck.Slides.Item($page)
                        for($index=1;$index -le $slide.Shapes.Count;$index++) {
                            $shape=$slide.Shapes.Item($index)
                            if($shape.HasTable -ne -1){continue}
                            $table=$shape.Table
                            for($row=1;$row -le $table.Rows.Count;$row++) {for($column=1;$column -le $table.Columns.Count;$column++) {
                                $cell=$table.Cell($row,$column).Shape;$frame=$cell.TextFrame;$text=$frame.TextRange
                                $availableHeight=$cell.Height-$frame.MarginTop-$frame.MarginBottom
                                $availableWidth=$cell.Width-$frame.MarginLeft-$frame.MarginRight
                                $records.Add([pscustomobject]@{file="$name-$kind";page=$page;row=$row;column=$column;text=$text.Text;
                                    height=$text.BoundHeight;availableHeight=$availableHeight;width=$text.BoundWidth;availableWidth=$availableWidth;
                                    failed=($text.BoundHeight -gt $availableHeight+0.5 -or $text.BoundWidth -gt $availableWidth+0.5)})
                            }}
                        }
                    }
                } finally {$deck.Close()}
            }
        }
        Write-Output "Rendered profit text pages: $theme"
    }
} finally {$holder.Close();try{$application.Quit()}catch{}}
$failures=@($records | Where-Object failed)
@{screens=$count;cells=$records.Count;failures=$failures.Count;records=$records.ToArray()} | ConvertTo-Json -Depth 8 | Set-Content (Join-Path $destination 'table-layout.json') -Encoding UTF8
Write-Output "Rendered $count profit text/reference pages; $($failures.Count) cell overflow findings in $($records.Count) cells. Chart rendering remains pending."
