# ==============================================================================
# Перевірка встановлених інструментів розробки (C++, CMake, Ninja, Git, Python)
# ==============================================================================

. (Join-Path $PSScriptRoot 'common.ps1')

Write-Host "=== Перевірка середовища розробки для NFS Most Wanted PC Port ===" -ForegroundColor Cyan

# 1. Перевірка ROM гри
Write-Host "`n[1/5] Перевірка ROM гри:"
try {
    $elf = Get-NfsElf
    Write-Host "  [OK] SLES_538.57 знайдено: $elf" -ForegroundColor Green
} catch {
    Write-Host "  [ПОМИЛКА] $($_.Exception.Message)" -ForegroundColor Red
}

$gamedir = Get-NfsGameDir
if ($gamedir) {
    Write-Host "  [OK] Папка ресурсів NFS знайдена: $gamedir" -ForegroundColor Green
} else {
    Write-Host "  [ПОПЕРЕДЖЕННЯ] Папка ресурсів NFS/ не знайдена в $WorkspaceRoot" -ForegroundColor Yellow
}

# 2. Перевірка Git
Write-Host "`n[2/5] Перевірка Git:"
$gitCmd = Get-Command git -ErrorAction SilentlyContinue
if ($gitCmd) {
    $gitVer = & git --version
    Write-Host "  [OK] $gitVer ($($gitCmd.Source))" -ForegroundColor Green
} else {
    Write-Host "  [ПОМИЛКА] Git не знайдено в PATH!" -ForegroundColor Red
}

# 3. Перевірка CMake та Ninja
Write-Host "`n[3/5] Перевірка CMake та Ninja:"
$cmakeCmd = Get-Command cmake -ErrorAction SilentlyContinue
if ($cmakeCmd) {
    $cmakeVer = (& cmake --version | Select-Object -First 1)
    Write-Host "  [OK] $cmakeVer ($($cmakeCmd.Source))" -ForegroundColor Green
} else {
    Write-Host "  [ПОМИЛКА] CMake не знайдено!" -ForegroundColor Red
}

$ninjaCmd = Get-Command ninja -ErrorAction SilentlyContinue
if ($ninjaCmd) {
    $ninjaVer = & ninja --version
    Write-Host "  [OK] Ninja v$ninjaVer ($($ninjaCmd.Source))" -ForegroundColor Green
} else {
    Write-Host "  [ПОМИЛКА] Ninja не знайдено!" -ForegroundColor Red
}

# 4. Перевірка Python
Write-Host "`n[4/5] Перевірка Python:"
$pyCmd = Get-Command python -ErrorAction SilentlyContinue
if ($pyCmd) {
    $pyVer = & python --version
    Write-Host "  [OK] $pyVer ($($pyCmd.Source))" -ForegroundColor Green
} else {
    Write-Host "  [ПОМИЛКА] Python не знайдено!" -ForegroundColor Red
}

# 5. Перевірка Visual Studio (MSVC)
Write-Host "`n[5/5] Перевірка Visual Studio (MSVC):"
try {
    Enter-VsEnvironment
    $clCmd = Get-Command cl -ErrorAction SilentlyContinue
    if ($clCmd) {
        Write-Host "  [OK] cl.exe успішно ініціалізовано в PowerShell: $($clCmd.Source)" -ForegroundColor Green
    } else {
        Write-Host "  [ПОМИЛКА] cl.exe не знайдено після завантаження середовища!" -ForegroundColor Red
    }
} catch {
    Write-Host "  [ПОМИЛКА] $($_.Exception.Message)" -ForegroundColor Red
}

Write-Host "`nПеревірку завершено." -ForegroundColor Cyan
