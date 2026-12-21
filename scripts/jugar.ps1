param(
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
        throw "Не знайдено скомпільований ps2EntryRunner.exe у $bld."
    }
    $exe = $candidates[0]
}

$elf = Get-NfsElf
$gamedir = Get-NfsGameDir

$env:NFSMW_ELF = $elf
if ($gamedir) { $env:NFSMW_GAME_DIR = $gamedir }

# Очистити діагностичні та автопілот-прапорці, як у чистому бенчмарку, але БЕЗ автокнопок
foreach ($v in @(
    'NFSMW_DIAG', 'NFSMW_DIAG_MEM', 'NFSMW_DUMP_FRAMES', 'NFSMW_VU1_VERIFY_TRACE',
    'NFSMW_BENCH_MAIN_MENU', 'NFSMW_AUTO_INPUT', 'NFSMW_AUTO_LEFT', 'NFSMW_TEST_QUICK_RACE',
    'NFSMW_VU1_CAPTURE_DIR', 'NFSMW_PERF'
)) {
    Remove-Item "Env:$v" -ErrorAction SilentlyContinue
}

Write-Host "=== Чистий запуск NFS Most Wanted (без автокнопок та діагностики) ===" -ForegroundColor Cyan
Write-Host "Бінарник: $($exe.FullName)"
Write-Host "ELF:      $elf"

Push-Location (Split-Path -Parent $exe.FullName)
try {
    $proc = Start-Process -FilePath $exe.FullName -ArgumentList "`"$elf`"" -PassThru
    $proc.WaitForExit()
} finally {
    Pop-Location
}
