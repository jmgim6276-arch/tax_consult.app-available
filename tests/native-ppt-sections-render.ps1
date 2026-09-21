param([Parameter(Mandatory=$true)][string]$Output, [Parameter(Mandatory=$true)][string]$Visual)
$ErrorActionPreference='Stop'
$Output=(Resolve-Path -LiteralPath $Output).Path
New-Item -ItemType Directory -Force $Visual | Out-Null
$Visual=(Resolve-Path -LiteralPath $Visual).Path
$ppt=New-Object -ComObject PowerPoint.Application
$holder=$ppt.Presentations.Add(0)
try {
 foreach($kind in @('cw','sw')) { foreach($theme in @('commercial','dark','red','green','white')) {
  foreach($sample in @(1,4)) { foreach($side in @('original','native')) {
   $name="${kind}_${theme}_${sample}-$side"
   $deck=$ppt.Presentations.Open("$Output/$name.pptx",-1,0,0)
   try {
    if($deck.Slides.Count -ne 3){throw "Unexpected slide count: $name"}
    $folder="$Visual/$name"; New-Item -ItemType Directory -Force $folder | Out-Null
    foreach($page in 1..3){$deck.Slides.Item($page).Export("$folder/page-$page.png",'PNG',1280,720)}
    Write-Output "Rendered $name (three pages)"
   } finally {$deck.Close()}
  } }
 } }
} finally {$holder.Close(); try {$ppt.Quit()} catch {}}
