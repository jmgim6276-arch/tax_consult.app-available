param([Parameter(Mandatory=$true)][string]$ReportDirectory,[Parameter(Mandatory=$true)][string]$VisualDirectory)
$ErrorActionPreference='Stop'
$reports=(Resolve-Path -LiteralPath $ReportDirectory).Path
$visual=(Resolve-Path -LiteralPath $VisualDirectory).Path
$layout=Get-Content (Join-Path $visual 'table-layout.json') -Raw -Encoding UTF8 | ConvertFrom-Json
$output=Join-Path $visual 'ink-probes';New-Item -ItemType Directory -Force $output | Out-Null
$app=New-Object -ComObject PowerPoint.Application;$holder=$app.Presentations.Add(0)
try {
    foreach($group in ($layout.records | Where-Object failed | Group-Object file)) {
        $path=Join-Path (Join-Path $reports $group.Name) 'native.pptx'
        if(!(Test-Path -LiteralPath $path)){$path=Join-Path $reports "$($group.Name)-native.pptx"}
        $deck=$app.Presentations.Open($path,-1,0,0)
        try {
            $rendered=@{}
            foreach($record in $group.Group) {
                $slide=$deck.Slides.Item($record.page)
                if(!$rendered.ContainsKey($record.page)) {
                    $slide.Export((Join-Path $output "$($record.file)-$($record.page).png"),'PNG',1280,720)
                    $rendered[$record.page]=$true
                }
                $text=$slide.Shapes.Item($record.shape).Table.Cell($record.row,$record.column).Shape.TextFrame.TextRange
                if($text.Text -cne $record.text){throw 'Probe report text differs from original measurement'}
                $left=[double]::PositiveInfinity;$right=[double]::NegativeInfinity;$lines=@()
                for($index=1;$index -le $text.Lines().Count;$index++) {
                    $line=$text.Lines($index,1);$length=$line.Text.TrimEnd().Length
                    if($length -eq 0){continue}
                    $ink=$line.Characters(1,$length)
                    $left=[Math]::Min($left,$ink.BoundLeft);$right=[Math]::Max($right,$ink.BoundLeft+$ink.BoundWidth)
                    $lines+=@{text=$line.Text;rawWidth=$line.BoundWidth;visibleWidth=$ink.BoundWidth;trimmedCharacters=$line.Text.Length-$length}
                }
                $width=if([double]::IsInfinity($left)){0}else{$right-$left}
                $record | Add-Member -NotePropertyName inkWidth -NotePropertyValue $width -Force
                $record | Add-Member -NotePropertyName lineEvidence -NotePropertyValue $lines -Force
            }
        } finally {$deck.Close()}
    }
} finally {$holder.Close();try{$app.Quit()}catch{}}
$failures=@($layout.records | Where-Object {
    $width=if($_.PSObject.Properties.Name -contains 'inkWidth'){$_.inkWidth}else{$_.width}
    $width -gt $_.availableWidth+0.5 -or $_.height -gt $_.availableHeight+0.5
})
$layout | Add-Member -NotePropertyName inkFailures -NotePropertyValue $failures.Count -Force
$layout | ConvertTo-Json -Depth 10 | Set-Content (Join-Path $visual 'table-ink-layout.json') -Encoding UTF8
Write-Output "$($layout.failures) raw range findings; $($failures.Count) visible text failures after retaining trailing-space evidence."
if($failures.Count){exit 1}
