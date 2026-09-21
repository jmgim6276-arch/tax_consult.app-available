param([Parameter(Mandatory=$true)][string]$BeforeDirectory,[Parameter(Mandatory=$true)][string]$AfterDirectory,[Parameter(Mandatory=$true)][string]$OutputDirectory)
$ErrorActionPreference='Stop'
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
$holder=$application.Presentations.Add(0)
try {
    foreach($pair in @(@('before',$BeforeDirectory),@('after',$AfterDirectory))) {
        $path=(Resolve-Path -LiteralPath (Join-Path $pair[1] 'tax.pptx')).Path
        $deck=$application.Presentations.Open($path,-1,0,0)
        try {
            if($deck.Slides.Count -lt 3){throw 'Incomplete tax report'}
            $output=Join-Path $destination ($pair[0]+'.png')
            $deck.Slides.Item(2).Export($output,'PNG',1920,1080)
            if(!(Test-Path -LiteralPath $output)){throw 'Missing tax-rate overview export'}
        } finally {$deck.Close()}
    }
} finally {$holder.Close();try{$application.Quit()}catch{}}
Write-Output 'Rendered before/after tax-rate overview from full dark reports; inspect both labels.'
