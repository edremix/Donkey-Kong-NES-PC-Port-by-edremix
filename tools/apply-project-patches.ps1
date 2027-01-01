param(
    [Parameter(Mandatory=$true)][string]$EngineRoot,
    [Parameter(Mandatory=$true)][string]$RecompUiRoot
)

$ErrorActionPreference = 'Stop'
Set-StrictMode -Version Latest

$projectRoot = Split-Path -Parent $PSScriptRoot
$patches = @(
    @{ Root = $EngineRoot; Path = Join-Path $projectRoot 'patches\nesrecomp-c254e7e455b6937635afc0dc90866f6c28247891.patch'; Name = 'NESRecomp' },
    @{ Root = $EngineRoot; Path = Join-Path $projectRoot 'patches\nesrecomp-text-fields.patch'; Name = 'NESRecomp text fields' },
    @{ Root = $RecompUiRoot; Path = Join-Path $projectRoot 'patches\recomp-ui-78206efd99cda2f9e1345377c4e5421dfdc61906.patch'; Name = 'recomp-ui' }
)

foreach ($patch in $patches) {
    if (-not (Test-Path -LiteralPath $patch.Root -PathType Container)) {
        throw "$($patch.Name) checkout not found: $($patch.Root)"
    }
    if (-not (Test-Path -LiteralPath $patch.Path -PathType Leaf)) {
        throw "$($patch.Name) project patch not found: $($patch.Path)"
    }

    $reverseOutput = & git -C $patch.Root apply --reverse --check $patch.Path 2>&1
    $reverseExitCode = $LASTEXITCODE
    if ($reverseExitCode -eq 0) {
        Write-Host "The complete $($patch.Name) project patch is already applied."
        continue
    }

    $checkOutput = & git -C $patch.Root apply --check $patch.Path 2>&1
    $checkExitCode = $LASTEXITCODE
    if ($checkExitCode -eq 0) {
        & git -C $patch.Root apply --whitespace=nowarn $patch.Path
        if ($LASTEXITCODE -ne 0) { throw "Could not apply the $($patch.Name) project patch." }
        Write-Host "Applied the complete $($patch.Name) project patch."
        continue
    }

    throw "The $($patch.Name) source does not match the pinned patch base or has conflicting local edits. No patch was applied. $checkOutput"
}
