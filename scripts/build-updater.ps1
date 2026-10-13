param(
    [Parameter(Mandatory=$true)][string]$LlvmBin,
    [string]$Cargo = "$env:USERPROFILE/.cargo/bin/cargo.exe",
    [switch]$LocalPreview,
    [switch]$Test
)
$ErrorActionPreference = 'Stop'
$repoRoot = [IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
$dlltool = Join-Path $LlvmBin 'llvm-dlltool.exe'
if (-not (Test-Path -LiteralPath $dlltool -PathType Leaf)) { throw 'LLVM llvm-dlltool.exe is required.' }
$rustGnuBin = Join-Path $env:USERPROFILE '.rustup/toolchains/stable-x86_64-pc-windows-gnu/lib/rustlib/x86_64-pc-windows-gnu/bin/self-contained'
$linker = Join-Path $rustGnuBin 'x86_64-w64-mingw32-gcc.exe'
if (-not (Test-Path -LiteralPath $linker -PathType Leaf)) { throw 'Install the Rust x86_64-pc-windows-gnu toolchain first.' }
$originalFlags = $env:RUSTFLAGS
$originalEncodedFlags = $env:CARGO_ENCODED_RUSTFLAGS
$originalLinker = $env:CARGO_TARGET_X86_64_PC_WINDOWS_GNU_LINKER
try {
    # Cargo's encoded form preserves spaces in a standard Program Files path.
    $env:RUSTFLAGS = $null
    $env:CARGO_ENCODED_RUSTFLAGS = '-C' + [char]31 + 'dlltool=' + $dlltool.Replace('\','/')
    $env:CARGO_TARGET_X86_64_PC_WINDOWS_GNU_LINKER = $linker
    $targetDirectory = Join-Path $repoRoot ('build/updater-' + $(if ($LocalPreview) { 'local' } else { 'production' }))
    $arguments = @($(if ($Test) { 'test' } else { 'build' }), '--locked', '--target-dir', $targetDirectory)
    if (-not $Test) { $arguments += '--release' }
    if ($LocalPreview) { $arguments += @('--features', 'local-source') }
    Push-Location (Join-Path $repoRoot 'updater')
    try {
        & $Cargo @arguments
        if ($LASTEXITCODE -ne 0) { throw 'Updater build/test failed.' }
    } finally { Pop-Location }
} finally {
    $env:RUSTFLAGS = $originalFlags
    $env:CARGO_ENCODED_RUSTFLAGS = $originalEncodedFlags
    $env:CARGO_TARGET_X86_64_PC_WINDOWS_GNU_LINKER = $originalLinker
}
