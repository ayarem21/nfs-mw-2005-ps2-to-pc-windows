# ==============================================================================
# Need for Speed: Most Wanted — Запуск скомпільованого порту
# ==============================================================================
param(
    [switch]$Diag,
    [string[]]$ArgsAdicionales
)
$ErrorActionPreference = 'Stop'
. (Join-Path $PSScriptRoot 'common.ps1')

$work = Get-NfsWorkDir
$bld  = Join-Path $work 'PS2Recomp\out\build'
$exe  = Get-ChildItem $bld -Recurse -Filter 'ps2EntryRunner.exe' -ErrorAction SilentlyContinue | Select-Object -First 1

if (-not $exe -or -not (Test-Path $exe.FullName)) {
    throw "Не знайдено скомпільований ps2EntryRunner.exe. Спочатку виконайте збірку через scripts\2_compilar.cmd"
}

$gamedir = Get-NfsGameDir
Write-Host "=== Запуск Need for Speed Most Wanted PC Port ===" -ForegroundColor Cyan
Write-Host "Бінарник: $($exe.FullName)"
Write-Host "Ресурси:  $gamedir"

if ($Diag) {
    $env:NFSMW_DIAG = "1"
    Write-Host "Увімкнено режим діагностики: NFSMW_DIAG=1" -ForegroundColor Yellow
}

$logOut = Join-Path $LogsDir 'ejecutar.log'
$logErr = Join-Path $LogsDir 'ejecutar_err.log'

Push-Location (Split-Path -Parent $exe.FullName)
try {
    & $exe.FullName @ArgsAdicionales 2>&1 | Tee-Object -FilePath $logOut
} finally {
    Pop-Location
}
