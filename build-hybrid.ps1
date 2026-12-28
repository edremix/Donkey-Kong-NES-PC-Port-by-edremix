Attempting to perform the InitializeDefaultDrives operation on the 'FileSystem' provider failed.
param(
    [string]$BuildDirectory = (Join-Path $PSScriptRoot 'build\hybrid'),
    [string]$CompilerBuildDirectory = (Join-Path $PSScriptRoot 'build\compiler'),
    [string]$OriginalEditionRom = (Join-Path (Split-Path $PSScriptRoot -Parent) 'roms\dkoe.nes'),
    [switch]$Windowed,
    [switch]$CompilerOnly
)

$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest

$engineRoot = Join-Path $PSScriptRoot 'tools\source-checkout\nesrecomp-master'
$recompUiRoot = Join-Path $PSScriptRoot 'tools\recomp-ui'
$projectPatch = Join-Path $PSScriptRoot 'tools\apply-project-patches.ps1'
if (Test-Path -LiteralPath $projectPatch) { & $projectPatch -EngineRoot $engineRoot -RecompUiRoot $recompUiRoot }
$compilerSource = Join-Path $engineRoot 'recompiler'
$recompiler = Join-Path $CompilerBuildDirectory 'Release\NESRecomp.exe'
if (-not (Test-Path -LiteralPath (Join-Path $compilerSource 'CMakeLists.txt') -PathType Leaf)) {
    throw "NESRecomp source not found: $compilerSource. Extract it and initialize shared cores first."
}
& cmake -S $compilerSource -B $CompilerBuildDirectory
if ($LASTEXITCODE -ne 0) { throw "NESRecomp compiler configure failed ($LASTEXITCODE)" }
& cmake --build $CompilerBuildDirectory --config Release --target NESRecomp --parallel 4
if ($LASTEXITCODE -ne 0) { throw "NESRecomp compiler build failed ($LASTEXITCODE)" }
if ($CompilerOnly) {
    Write-Host "Built the NESRecomp host compiler at $recompiler"
    return
}

$cmakeArgs = @(
    '-S', $PSScriptRoot,
    '-B', $BuildDirectory,
    "-DNESRECOMP_ENGINE_ROOT=$engineRoot",
    "-DNESRECOMP_HOST_COMPILER=$recompiler",
    "-DDK_ORIGINAL_EDITION_ROM=$OriginalEditionRom",
    "-DDK_HEADLESS=$(-not $Windowed)"
)

& cmake @cmakeArgs
if ($LASTEXITCODE -ne 0) { throw "Hybrid CMake configure failed ($LASTEXITCODE)" }

& cmake --build $BuildDirectory --config Release --parallel 4
if ($LASTEXITCODE -ne 0) { throw "Hybrid runner build failed ($LASTEXITCODE)" }

Write-Host "Built the two-image runner in $BuildDirectory"

