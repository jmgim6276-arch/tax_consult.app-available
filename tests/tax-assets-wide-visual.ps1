param([Parameter(Mandatory=$true)][string]$BeforeDirectory,[Parameter(Mandatory=$true)][string]$AfterDirectory,[Parameter(Mandatory=$true)][string]$LargeDirectory,[Parameter(Mandatory=$true)][string]$OutputDirectory)
$ErrorActionPreference='Stop'
$before=(Resolve-Path $BeforeDirectory).Path;$after=(Resolve-Path $AfterDirectory).Path;$large=(Resolve-Path $LargeDirectory).Path
$destination=[IO.Path]::GetFullPath($OutputDirectory);New-Item -ItemType Directory -Force -Path $destination | Out-Null
$app=New-Object -ComObject PowerPoint.Application;$holder=$app.Presentations.Add(0)
$records=New-Object 'System.Collections.Generic.List[object]';$screens=0
try {
 $caseInputs=New-Object 'System.Collections.Generic.List[object]'
 foreach($theme in 6..10) {
  foreach($sample in @('1-1-1','2-1-1','5-1-1','6-1-1','10-1-1','15-1-1','6-0-0','15-0-0')) {
   foreach($kind in @('native','original')) {
    foreach($phase in @('before','after')) {
     $root=if($phase -eq 'before'){$before}else{$after};$case="case-$sample-$theme"
     $caseInputs.Add(@{path=(Join-Path (Join-Path $root $case) "$kind.pptx");name="$phase-$case-$kind";phase=$phase})
    }
   }
  }
 }
 foreach($theme in @('commercial','dark','red','green','white')) {
  foreach($sign in @('positive','negative')) {
   foreach($kind in @('native','original')) {$caseInputs.Add(@{path=(Join-Path (Join-Path $large $sign) "$theme-$kind.pptx");name="large-$sign-$theme-$kind";phase='after'})}
  }
 }
 foreach($caseInput in $caseInputs) {
  $deck=$app.Presentations.Open($caseInput.path,-1,0,0)
  try {
   for($page=1;$page -le $deck.Slides.Count;$page++) {
    $slide=$deck.Slides.Item($page)
    for($s=1;$s -le $slide.Shapes.Count;$s++) {
     $shape=$slide.Shapes.Item($s)
     if($shape.HasTable -ne -1){continue}
     $table=$shape.Table
     if($table.Cell(1,1).Shape.TextFrame.TextRange.Text.Trim() -ne '资产项目'){continue}
     if($table.Cell(1,4).Shape.TextFrame.TextRange.Text.Trim() -ne '变动金额'){continue}
     # Force actual layout: WPS returns stale line counts until the page is rendered.
     $slide.Export((Join-Path $destination "$($caseInput.name)-$page.png"),'PNG',1280,720);$screens++
     for($row=2;$row -le $table.Rows.Count;$row++) {
      for($column=2;$column -le 5;$column++) {
       $cell=$table.Cell($row,$column).Shape;$text=$cell.TextFrame.TextRange
       $lines=$text.Lines().Count;$available=$cell.Width-$cell.TextFrame.MarginLeft-$cell.TextFrame.MarginRight
       $records.Add([pscustomobject]@{file=$caseInput.name;phase=$caseInput.phase;page=$page;row=$row;column=$column;text=$text.Text;lines=$lines;font=$text.Font.Size;width=$text.BoundWidth;available=$available;failed=($lines -ne 1 -or $text.Font.Size -ne 12 -or $text.BoundWidth -gt $available+0.1)})
      }
     }
    }
   }
  } finally {$deck.Close()}
 }
} finally {$holder.Close();try{$app.Quit()}catch{}}
$old=@($records | Where-Object {$_.phase -eq 'before'});$new=@($records | Where-Object {$_.phase -eq 'after'})
$oldFailures=@($old | Where-Object failed);$newFailures=@($new | Where-Object failed)
@{renderer='WPS Kingsoft COM';screens=$screens;beforeCount=$old.Count;afterCount=$new.Count;beforeFailures=$oldFailures.Count;afterFailures=$newFailures.Count;records=$records.ToArray()} | ConvertTo-Json -Depth 8 | Set-Content (Join-Path $destination 'numeric-cell-layout.json') -Encoding UTF8
Write-Output "Rendered $screens pages; numeric cells before=$($old.Count), after=$($new.Count); failures $($oldFailures.Count) -> $($newFailures.Count)"
if($screens -ne 360 -or $old.Count -ne 2400 -or $new.Count -ne 3600 -or $oldFailures.Count -eq 0 -or $newFailures.Count -ne 0){throw 'Asset numeric layout acceptance failed'}
