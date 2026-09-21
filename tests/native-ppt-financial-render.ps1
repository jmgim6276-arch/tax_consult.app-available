param([Parameter(Mandatory=$true)][string]$Output, [Parameter(Mandatory=$true)][string]$Visual)
$ErrorActionPreference='Stop'
$Output=(Resolve-Path -LiteralPath $Output).Path
New-Item -ItemType Directory -Force $Visual | Out-Null
$Visual=(Resolve-Path -LiteralPath $Visual).Path
$ppt=New-Object -ComObject PowerPoint.Application
$holder=$ppt.Presentations.Add(0)
try {
 foreach($theme in @('commercial','dark','red','green','white')) {
  $names=@("summary_${theme}_1","summary_${theme}_7","summary_${theme}_9", "table_${theme}_4_9", "table_${theme}_4_13", "table_${theme}_6_11", "table_${theme}_6_13")
  foreach($name in $names) { foreach($side in @('original','native')) {
   $deck=$ppt.Presentations.Open("$Output/$name-$side.pptx",-1,0,0)
   try {
    if($deck.Slides.Count -ne 2){throw "Unexpected slide count: $name"}
    $deck.Slides.Item(1).Export("$Visual/$name-$side.png",'PNG',1280,720)
    Write-Output "Rendered $name-$side"
   } finally {$deck.Close()}
  } }
 }
} finally {$holder.Close(); try {$ppt.Quit()} catch {}}
