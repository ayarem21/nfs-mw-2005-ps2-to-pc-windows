param(
    [switch]$QuickRace,
    [string]$ExePath
)

$ErrorActionPreference = 'Stop'
. (Join-Path $PSScriptRoot 'common.ps1')

$work = Get-NfsWorkDir
if ($ExePath) {
    if (-not (Test-Path -LiteralPath $ExePath)) {
        throw "Specified -ExePath does not exist: $ExePath"
    }
    $exe = Get-Item -LiteralPath (Resolve-Path -LiteralPath $ExePath).Path
} else {
    $bld = Join-Path $work 'PS2Recomp\out\build'
    $candidates = @(Get-ChildItem $bld -Recurse -Filter 'ps2EntryRunner.exe' -ErrorAction SilentlyContinue)
    if ($candidates.Count -eq 0) {
        throw "Compiled ps2EntryRunner.exe not found in $bld."
    }
    $exe = $candidates[0]
}

$elf = Get-NfsElf
$gamedir = Get-NfsGameDir
$PortRoot = Split-Path -Parent $PSScriptRoot
$LogsDir = Join-Path $PortRoot 'logs'
$TmpDir = Join-Path $LogsDir 'tmp'
New-Item -ItemType Directory -Path $LogsDir, $TmpDir -Force | Out-Null

$env:NFSMW_ELF = $elf
if ($gamedir) { $env:NFSMW_GAME_DIR = $gamedir }
$env:TEMP = $TmpDir
$env:TMP = $TmpDir

foreach ($v in @(
    'NFSMW_DIAG', 'NFSMW_DIAG_MEM', 'NFSMW_DUMP_FRAMES', 'NFSMW_VU1_VERIFY_TRACE',
    'NFSMW_BENCH_MAIN_MENU', 'NFSMW_AUTO_INPUT', 'NFSMW_AUTO_LEFT', 'NFSMW_TEST_QUICK_RACE',
    'NFSMW_VU1_CAPTURE_DIR'
)) {
    Remove-Item "Env:$v" -ErrorAction SilentlyContinue
}

if ($QuickRace) {
    $env:NFSMW_TEST_QUICK_RACE = '1'
}

$env:NFSMW_PERF = '1'

$logOut = Join-Path $LogsDir 'jugar_stdout.log'
$logErr = Join-Path $LogsDir 'jugar_stderr.log'

Write-Host "=== Clean smooth launch NFS Most Wanted (file-buffered logs, no auto-input) ===" -ForegroundColor Cyan
Write-Host "Binary: $($exe.FullName)"
Write-Host "ELF:    $elf"
Write-Host "Logs:   $logOut"

Push-Location (Split-Path -Parent $exe.FullName)
try {
    $proc = Start-Process -FilePath $exe.FullName -ArgumentList "`"$elf`"" -PassThru -Wait -RedirectStandardOutput $logOut -RedirectStandardError $logErr
    if ($proc.ExitCode -ne 0) {
        Write-Warning "Process exited with code $($proc.ExitCode)"
    }
} finally {
    Pop-Location
}
