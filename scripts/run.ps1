# ==============================================================================
# Need for Speed: Most Wanted — PowerShell Run Entry Point
# Usage: ./scripts/run.ps1 [-Diag]
# ==============================================================================
param(
    [switch]$Diag,
    [string[]]$ArgsAdicionales
)
& (Join-Path $PSScriptRoot 'ejecutar.ps1') @PSBoundParameters
