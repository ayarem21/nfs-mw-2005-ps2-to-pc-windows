# ==============================================================================
# Need for Speed: Most Wanted — PowerShell Build Entry Point
# Usage: ./scripts/build.ps1 [-ForceRebuild] [-Trazas]
# ==============================================================================
param(
    [switch]$Trazas,
    [switch]$ForceRebuild
)
& (Join-Path $PSScriptRoot 'compilar.ps1') @PSBoundParameters
