$ErrorActionPreference = 'Stop'

$repoRoot = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
$failures = [Collections.Generic.List[string]]::new()

$cmakePath = Join-Path $repoRoot 'CMakeLists.txt'
$qmakeProjects = @(
    Get-ChildItem -File -LiteralPath (Join-Path $repoRoot 'app') -Filter '*.pro' -ErrorAction SilentlyContinue
)
if (-not (Test-Path -LiteralPath $cmakePath) -and $qmakeProjects.Count -eq 0) {
    $failures.Add('Repository has no CMakeLists.txt or qmake .pro build definition.')
}

if (-not (Test-Path -LiteralPath (Join-Path $repoRoot 'docs\build-windows.md'))) {
    $failures.Add('docs/build-windows.md is missing.')
}

$sourceFiles = @(
    Get-ChildItem -File -LiteralPath (Join-Path $repoRoot 'app') |
        Where-Object { $_.Extension -in @('.cpp', '.h') }
)
$activeLegacyInputs = @(
    'analysishelpers.cpp', 'analysishelpers.h',
    'cwtjbase.cpp', 'cwtjbase.h',
    'cwtjms.cpp', 'cwtjms.h',
    'parsecwtj.cpp', 'parsecwtj.h',
    'swtjzb.cpp', 'swtjzb.h'
)
$sourceFiles += @($activeLegacyInputs | ForEach-Object { Get-Item -LiteralPath (Join-Path $repoRoot $_) })
$hasEntryPoint = $false
foreach ($file in $sourceFiles) {
    $content = Get-Content -Raw -LiteralPath $file.FullName
    if ($content -match '\bint\s+(?:q?main|WinMain)\s*\(') {
        $hasEntryPoint = $true
    }
    foreach ($match in [regex]::Matches($content, '#include\s+"([^"]+)"')) {
        $include = $match.Groups[1].Value.Replace('/', [IO.Path]::DirectorySeparatorChar)
        $includeCandidates = @(
            (Join-Path $file.DirectoryName $include),
            (Join-Path $repoRoot $include),
            (Join-Path (Join-Path $repoRoot 'app') $include)
        )
        if (-not ($includeCandidates | Where-Object { Test-Path -LiteralPath $_ -PathType Leaf })) {
            $failures.Add("Active direct include is unresolved: $($include.Replace([IO.Path]::DirectorySeparatorChar, '/'))")
        }
    }
}

if (-not $hasEntryPoint) {
    $failures.Add('Application entry point is missing (main/qmain/WinMain).')
}

if (-not (Get-Command cmake.exe -ErrorAction SilentlyContinue) -and
        -not (Get-Command qmake.exe -ErrorAction SilentlyContinue)) {
    $failures.Add('Neither cmake.exe nor qmake.exe is available on PATH.')
}

if (-not (Get-Command cl.exe -ErrorAction SilentlyContinue) -and
        -not (Get-Command g++.exe -ErrorAction SilentlyContinue) -and
        -not (Get-Command clang++.exe -ErrorAction SilentlyContinue)) {
    $failures.Add('No supported C++ compiler is available on PATH.')
}

if ($failures.Count -ne 0) {
    $message = "Build readiness failed:`n - " + ($failures -join "`n - ")
    throw $message
}

Write-Output 'PASS: repository and host satisfy the initial Windows build-readiness gate.'
