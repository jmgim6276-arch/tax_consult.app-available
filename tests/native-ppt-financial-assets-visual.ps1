param([string]$Root,[string]$Visual)
$ErrorActionPreference='Stop'
$Root=(Resolve-Path -LiteralPath $Root).Path
New-Item -ItemType Directory -Force $Visual | Out-Null
$Visual=(Resolve-Path -LiteralPath $Visual).Path
$app=New-Object -ComObject PowerPoint.Application
$holder=$app.Presentations.Add(0)
try {
 foreach($file in Get-ChildItem -LiteralPath $Root -Filter '*.pptx') {
  $deck=$app.Presentations.Open($file.FullName,-1,0,0)
  try {
   if($deck.Slides.Count -ne 2){throw 'Expected two chapter pages'}
   for($i=1;$i -le $deck.Slides.Count;$i++) {
    $deck.Slides.Item($i).Export((Join-Path $Visual "$($file.BaseName)-$i.png"),'PNG',1280,720)
   }
   Write-Output "$($file.Name): both pages exported"
  } finally {$deck.Close()}
 }
} finally {$holder.Close(); try{$app.Quit()}catch{}}
