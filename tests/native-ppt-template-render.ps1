param([Parameter(Mandatory=$true)][string]$Templates, [Parameter(Mandatory=$true)][string]$Output, [Parameter(Mandatory=$true)][string]$Visual)
$ErrorActionPreference='Stop'
$Templates=(Resolve-Path -LiteralPath $Templates).Path
$Output=(Resolve-Path -LiteralPath $Output).Path
New-Item -ItemType Directory -Force $Visual | Out-Null
$Visual=(Resolve-Path -LiteralPath $Visual).Path

$ppt=New-Object -ComObject PowerPoint.Application
$holder=$ppt.Presentations.Add(0)
try {
 foreach($kind in @('cw','sw')) { foreach($theme in @('commercial','dark','red','green','white')) {
  $name=$kind+'_'+$theme
  foreach($variant in @('source','edited')) {
   $path=if($variant -eq 'source'){"$Templates/$name.pptx"}else{"$Output/$name-edited.pptx"}
   $deck=$ppt.Presentations.Open($path,-1,0,0)
   try {
    $out="$Visual/$name/$variant"; New-Item -ItemType Directory -Force $out | Out-Null
    $table=if($kind -eq 'cw'){38}else{105}; if($variant -eq 'edited'){$table-=2}
    $slides=@(1,2,$table)
    foreach($index in $slides){$deck.Slides.Item($index).Export("$out/page-$index.png",'PNG',1280,720)}
    Write-Output "$name $variant : $($deck.Slides.Count) visible slides; cover/chart/table rendered"
   } finally {$deck.Close()}
  }
 } }
} finally {$holder.Close(); try {$ppt.Quit()} catch {}}
