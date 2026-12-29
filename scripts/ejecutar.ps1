# ==============================================================================
# Need for Speed: Most Wanted — Запуск скомпільованого порту
# ==============================================================================
param(
    [switch]$Diag,
    [int]$Segundos = 0,
    [string[]]$ArgsAdicionales,
    [switch]$RecordRun,
    [switch]$MainMenuBenchmark,
    [switch]$Vu1Capture,
    [switch]$QuickRace,
    [string]$ExePath
)
$ErrorActionPreference = 'Stop'
. (Join-Path $PSScriptRoot 'common.ps1')

$work = Get-NfsWorkDir
if ($ExePath) {
    if (-not (Test-Path -LiteralPath $ExePath)) {
        throw "Вказаний -ExePath не існує: $ExePath"
    }
    $exe = Get-Item -LiteralPath (Resolve-Path -LiteralPath $ExePath).Path
} else {
    $bld = Join-Path $work 'PS2Recomp\out\build'
    $candidates = @(Get-ChildItem $bld -Recurse -Filter 'ps2EntryRunner.exe' -ErrorAction SilentlyContinue)
    if ($candidates.Count -eq 0) {
        throw "Не знайдено скомпільований ps2EntryRunner.exe у $bld. Спочатку виконайте збірку через scripts\compilar.ps1 або передайте -ExePath."
    }
    if ($candidates.Count -gt 1) {
        $list = ($candidates | ForEach-Object { "  $($_.FullName)" }) -join "`n"
        throw "Знайдено кілька кандидатів ps2EntryRunner.exe. Вкажіть точний -ExePath:`n$list"
    }
    $exe = $candidates[0]
}

$exeSha = (Get-FileHash -LiteralPath $exe.FullName -Algorithm SHA256).Hash.ToLowerInvariant()
$elf     = Get-NfsElf
$gamedir = Get-NfsGameDir
Write-Host "=== Запуск Need for Speed Most Wanted PC Port ===" -ForegroundColor Cyan
Write-Host "Бінарник: $($exe.FullName)"
Write-Host "EXE SHA:  $exeSha"
Write-Host "ELF:      $elf"
Write-Host "Ресурси:  $gamedir"

if ($QuickRace) {
    $env:NFSMW_TEST_QUICK_RACE = "1"
    Write-Host "Увімкнено автоперехід у Quick Race: NFSMW_TEST_QUICK_RACE=1" -ForegroundColor Yellow
}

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
        $cmdLine = "`"$elf`""
        if ($ArgsAdicionales) {
            $cmdLine += " " + ($ArgsAdicionales -join " ")
        }
        $proc = Start-Process -FilePath $exe.FullName -ArgumentList $cmdLine -Wait -PassThru -RedirectStandardOutput $logOut -RedirectStandardError $logErr
        $exitCode = $proc.ExitCode
        if ($exitCode -ne 0) {
            Write-Warning "Процес завершився з кодом $exitCode"
        }
    }
} finally {
    $ErrorActionPreference = $prevEAP
    Pop-Location
}
