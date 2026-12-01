# ==============================================================================
# Need for Speed: Most Wanted — Запуск скомпільованого порту
# ==============================================================================
param(
    [switch]$Diag,
    [int]$Segundos = 0,
    [string[]]$ArgsAdicionales,
    [switch]$RecordRun,
    [switch]$MainMenuBenchmark,
    [switch]$Vu1Capture
)
$ErrorActionPreference = 'Stop'
. (Join-Path $PSScriptRoot 'common.ps1')

$work = Get-NfsWorkDir
$bld  = Join-Path $work 'PS2Recomp\out\build'
$exe  = Get-ChildItem $bld -Recurse -Filter 'ps2EntryRunner.exe' -ErrorAction SilentlyContinue | Select-Object -First 1

if (-not $exe -or -not (Test-Path $exe.FullName)) {
    throw "Не знайдено скомпільований ps2EntryRunner.exe. Спочатку виконайте збірку через scripts\compilar.ps1"
}

$elf     = Get-NfsElf
$gamedir = Get-NfsGameDir
Write-Host "=== Запуск Need for Speed Most Wanted PC Port ===" -ForegroundColor Cyan
Write-Host "Бінарник: $($exe.FullName)"
Write-Host "ELF:      $elf"
Write-Host "Ресурси:  $gamedir"

if (($MainMenuBenchmark -or $Vu1Capture) -and -not $RecordRun) {
    throw '-MainMenuBenchmark і -Vu1Capture потребують -RecordRun.'
}
if ($RecordRun) {
    if ($Segundos -le 0 -or ($MainMenuBenchmark -and $Diag)) {
        throw 'Потрібен додатний -Segundos. -MainMenuBenchmark і -Diag взаємовиключні.'
    }
    $report = Join-Path $PSScriptRoot 'run_report.py'
    $recordArgs = @('capture', '--exe', $exe.FullName, '--elf', $elf,
                    '--logs', $LogsDir, '--seconds', "$Segundos")
    if ($gamedir) { $recordArgs += @('--game-dir', $gamedir) }
    if ($MainMenuBenchmark) { $recordArgs += '--main-menu' }
    if ($Diag) { $recordArgs += '--diag' }
    if ($Vu1Capture) { $recordArgs += '--vu1-capture' }
    $recordArgs += '--'
    if ($ArgsAdicionales) { $recordArgs += $ArgsAdicionales }
    & python -B $report @recordArgs
    exit $LASTEXITCODE
}

if ($Diag) {
    $env:NFSMW_DIAG = "1"
    Write-Host "Увімкнено режим діагностики: NFSMW_DIAG=1" -ForegroundColor Yellow
}

$logOut = Join-Path $LogsDir 'ejecutar.log'
$logErr = Join-Path $LogsDir 'ejecutar_err.log'

Push-Location (Split-Path -Parent $exe.FullName)
try {
    $runArgs = @($elf)
    if ($ArgsAdicionales) {
        $runArgs += $ArgsAdicionales
    }
    $prevEAP = $ErrorActionPreference
    $ErrorActionPreference = 'Continue'
    
    if ($Segundos -gt 0) {
        Write-Host "Запуск на $Segundos секунд для перевірки..." -ForegroundColor Yellow
        $cmdLine = "`"$elf`""
        if ($ArgsAdicionales) {
            $cmdLine += " " + ($ArgsAdicionales -join " ")
        }
        $proc = Start-Process -FilePath $exe.FullName -ArgumentList $cmdLine -PassThru -RedirectStandardOutput $logOut -RedirectStandardError $logErr
        Start-Sleep -Seconds $Segundos
        if (-not $proc.HasExited) {
            Stop-Process -Id $proc.Id -Force
            Write-Host "Процес зупинено після $Segundos секунд." -ForegroundColor Green
        }
    } else {
        & $exe.FullName @runArgs 2>&1 | Tee-Object -FilePath $logOut
        $exitCode = $LASTEXITCODE
        if ($exitCode -ne 0) {
            Write-Warning "Процес завершився з кодом $exitCode"
        }
    }
} finally {
    $ErrorActionPreference = $prevEAP
    Pop-Location
}
